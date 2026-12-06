/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "ScriptMgr.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "SpawnData.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include <set>

// Keep the native GOOBER credit and player-cast summon. Retail 71263 sends
// the interacted Alliance cocoon's exact destination.
namespace
{
struct PitCocoonSummonDestination
{
    uint32 CocoonEntry;
    WorldLocation Destination;
};

void ConfigurePitCocoonSummonDestination(GameObject const* cocoon, Unit* user, uint32 spellId, CastSpellExtraArgs& args)
{
    if (!user || !user->IsPlayer() || cocoon->GetMapId() != 2175
        || cocoon->GetEntry() != 339568 || spellId != 313324)
        return;

    // Copy the exact interacting GO's location into this cast. A value avoids
    // retaining a GO pointer across spell events or sharing per-player state.
    args.SetCustomArg(PitCocoonSummonDestination{
        cocoon->GetEntry(), WorldLocation(cocoon->GetMapId(), cocoon->GetPosition()) });
}

class spell_pit_freed_member_destination : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        SpellEffectInfo const& effect = spellInfo->GetEffect(EFFECT_0);
        return effect.IsEffect(SPELL_EFFECT_SUMMON) && effect.MiscValueB == 4227;
    }

    bool Load() override
    {
        PitCocoonSummonDestination const* data = std::any_cast<PitCocoonSummonDestination>(&GetSpell()->m_customArg);
        return data && GetCaster()->IsPlayer() && GetCaster()->GetMapId() == 2175
            && data->Destination.GetMapId() == 2175
            && data->CocoonEntry == 339568 && GetSpellInfo()->Id == 313324;
    }

    void SetPacketDestination()
    {
        // OnCast runs after implicit target selection. InitExplicitTargets can
        // discard a destination not requested by the local spell target mask.
        // Restore the copied destination here for the outgoing SPELL_GO.
        if (PitCocoonSummonDestination const* data = std::any_cast<PitCocoonSummonDestination>(&GetSpell()->m_customArg))
            GetSpell()->m_targets.SetDst(SpellDestination(data->Destination));
    }

    void SetSummonDestination(SpellEffIndex /*effectIndex*/)
    {
        // Native EffectSummonType consumes this effect destination at launch;
        // retain its player owner, group visibility and SummonProperties 4227.
        if (PitCocoonSummonDestination const* data = std::any_cast<PitCocoonSummonDestination>(&GetSpell()->m_customArg))
            if (WorldLocation* destination = GetHitDest())
                *destination = data->Destination;
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_pit_freed_member_destination::SetPacketDestination);
        OnEffectLaunch += SpellEffectFn(spell_pit_freed_member_destination::SetSummonDestination, EFFECT_0, SPELL_EFFECT_SUMMON);
    }
};
} // namespace

// The core persists per-spawn objective progress in the quest status. Keep
// cocoon interaction on that native lifecycle, including abandonment/relogin.
namespace
{
struct PitCocoonQuestData
{
    uint32 Quest;
    uint32 Objective;
    TeamId Team;
};

PitCocoonQuestData const PitCocoonAlliance = { 55639, 391939, TEAM_ALLIANCE };

bool CanReceivePitCocoonCredit(Player const* player, GameObject const* cocoon)
{
    PitCocoonQuestData const& data = PitCocoonAlliance;
    if (!player || !player->IsInWorld() || player->GetMapId() != 2175
        || cocoon->GetMapId() != 2175 || player->GetTeamId() != data.Team
        || player->GetQuestStatus(data.Quest) != QUEST_STATUS_INCOMPLETE
        || player->GetQuestObjectiveData(data.Quest, data.Objective) >= 5)
        return false;

    SpawnMetadata const* metadata = sObjectMgr->GetSpawnMetadata(SPAWN_TYPE_GAMEOBJECT, cocoon->GetSpawnId());
    return metadata && metadata->spawnTrackingData
        && player->GetSpawnTrackingStateByObjective(metadata->spawnTrackingData->SpawnTrackingId, data.Objective) == SpawnTrackingState::Active;
}

void ClearPitCocoonUseState(Player* player)
{
    if (!player->IsInWorld() || player->GetMapId() != 2175)
        return;

    for (auto const& [spawnId, cocoon] : player->GetMap()->GetGameObjectBySpawnIdStore())
        if (cocoon->GetEntry() == 339568)
            cocoon->DespawnForPlayer(player, 0s);
}

struct go_pit_once_per_attempt_cocoon : public GameObjectAI
{
    explicit go_pit_once_per_attempt_cocoon(GameObject* go) : GameObjectAI(go) { }

    void ModifyUseSpellCast(Unit* user, uint32 spellId, CastSpellExtraArgs& args) override
    {
        ConfigurePitCocoonSummonDestination(me, user, spellId, args);
    }

    bool OnGossipHello(Player* player) override
    {
        return !CanReceivePitCocoonCredit(player, me);
    }

    bool OnQuestObjectiveCredit(Player* player) override
    {
        // Native GOOBER credit visits every eligible group member. Check each
        // recipient's tracked spawn, not only the player opening the cocoon.
        if (!CanReceivePitCocoonCredit(player, me))
            return false;
        _refreshVisibility.insert(player->GetGUID());
        return true;
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        // The core records the tracked spawn after the credit callback. Refresh
        // on the next update, using its native per-player completed visibility.
        std::set<ObjectGuid> refresh;
        refresh.swap(_refreshVisibility);
        for (ObjectGuid guid : refresh)
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                player->UpdateVisibilityOf(me);
    }

private:
    std::set<ObjectGuid> _refreshVisibility;
};
} // namespace


namespace
{
class quest_pit_cocoon_tracking : public QuestScript
{
public:
    quest_pit_cocoon_tracking() : QuestScript("quest_pit_cocoon_tracking") { }

    void OnQuestStatusChange(Player* player, Quest const*, QuestStatus oldStatus, QuestStatus status) override
    {
        if (status == QUEST_STATUS_NONE || (oldStatus == QUEST_STATUS_NONE && status == QUEST_STATUS_INCOMPLETE))
            ClearPitCocoonUseState(player);
    }
};
}

void AddSC_exiles_reach_cocoons()
{
    RegisterGameObjectAI(go_pit_once_per_attempt_cocoon);
    RegisterSpellScript(spell_pit_freed_member_destination);
    new quest_pit_cocoon_tracking();
}

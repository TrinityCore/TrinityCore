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
#include "Conversation.h"
#include "Creature.h"
#include "ExilesReachHunterPets.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "PhasingHandler.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include <cmath>
#include <list>

namespace
{
namespace HunterHunt
{
constexpr uint32 Quest = 59356;
constexpr uint32 Trap = 164986;
constexpr uint32 Companion = 164989;
constexpr uint32 Stalker = 164990;
constexpr uint32 FactionCheck = 325749;
constexpr uint32 Override = 321163;
constexpr uint32 LinkedSummons = 321174;
constexpr uint32 Frozen = 321177;
constexpr uint32 PointTrap = 593560;
constexpr uint32 PointEscape = 593561;
constexpr int32 ActionCaught = 593560;
constexpr Position CompanionHome = { 183.237854f, -2295.26904f, 82.2442169f, 0.230253175f };

bool Eligible(Player const* player, bool allowComplete = false)
{
    if (!player || !player->IsInWorld() || !player->IsAlive() || player->GetMapId() != 2175
        || player->GetClass() != CLASS_HUNTER || player->GetTeam() != ALLIANCE)
        return false;
    QuestStatus status = player->GetQuestStatus(Quest);
    return status == QUEST_STATUS_INCOMPLETE || (allowComplete && status == QUEST_STATUS_COMPLETE);
}

bool Owned(Creature const* creature, Player const* owner)
{
    if (creature->GetPrivateObjectOwner() == owner->GetGUID() || creature->GetOwnerGUID() == owner->GetGUID())
        return true;
    if (TempSummon const* summon = creature->ToTempSummon())
        return summon->GetSummonerGUID() == owner->GetGUID();
    return false;
}

Creature* FindOwned(Player* owner, uint32 entry)
{
    std::list<Creature*> creatures;
    owner->GetCreatureListWithEntryInGrid(creatures, entry, 120.0f);
    Creature* nearest = nullptr;
    for (Creature* creature : creatures)
        if (creature->IsAlive() && Owned(creature, owner)
            && (!nearest || owner->GetDistance(creature) < owner->GetDistance(nearest)))
            nearest = creature;
    return nearest;
}

// UpdateEntry changes the current entry to a racial pet. Only the private
// summon created as the stalker belongs to this hunt.
Creature* FindStalker(Player* owner, float range = 120.0f)
{
    std::list<Creature*> summons;
    owner->GetCreatureListWithOptionsInGrid(summons, range, { .IsSummon = true, .PrivateObjectOwnerGuid = owner->GetGUID() });
    for (Creature* summon : summons)
        if (summon->GetOriginalEntry() == Stalker && summon->IsAlive() && !summon->IsDestroyedObject())
            return summon;
    return nullptr;
}

Milliseconds PlayBound(Player* owner, Creature* actor, uint32 conversationId, int32 actorId)
{
    if (!owner || !actor)
        return 0ms;
    if (Conversation* conversation = Conversation::CreateConversation(conversationId, owner,
        owner->GetPosition(), owner->GetGUID(), nullptr, false))
    {
        conversation->AddActor(actorId, 0, actor->GetGUID());
        if (!conversation->Start())
        {
            delete conversation;
            return 0ms;
        }
        // Content duration in this player's locale. GetDuration also includes
        // ten seconds of object cleanup and must not pace spoken dialogue.
        return conversation->GetLastLineEndTime(conversation->GetPrivateObjectOwnerLocale());
    }
    return 0ms;
}

Position InspectPosition(Creature* trap, Creature* actor)
{
    float angle = trap->GetAbsoluteAngle(actor);
    return Position(trap->GetPositionX() + std::cos(angle) * 3.0f,
        trap->GetPositionY() + std::sin(angle) * 3.0f, trap->GetPositionZ(), angle + float(M_PI));
}
}

// 164986: 321164 -> native missile 321165 already summons this private trap.
struct npc_hunter_trap_q59356 : ScriptedAI
{
    npc_hunter_trap_q59356(Creature* creature) : ScriptedAI(creature) { }
    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* owner = summoner->ToPlayer();
        if (!HunterHunt::Eligible(owner)) { me->DespawnOrUnsummon(); return; }
        _owner = owner->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        me->DespawnOrUnsummon(60s);
        _events.ScheduleEvent(1, 3s); // Observed arm interval ~3.245s, not a quest-credit timer.
    }
    void UpdateAI(uint32 diff) override
    {
        Player* owner = ObjectAccessor::GetPlayer(*me, _owner);
        if (!HunterHunt::Eligible(owner, true)) { me->DespawnOrUnsummon(); return; }
        _events.Update(diff);
        while (_events.ExecuteEvent())
            if (HunterHunt::Eligible(owner) && !HunterHunt::FindStalker(owner))
                owner->CastSpell(owner, HunterHunt::FactionCheck, true);
    }
private:
    ObjectGuid _owner;
    EventMap _events;
};

// 325749 is two dummy effects, not a native summon. Alliance is the observed branch.
class spell_hunter_hunt_faction_q59356 : public SpellScript
{
    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({ HunterHunt::LinkedSummons }); }
    void HandleDummy(SpellEffIndex)
    {
        Player* owner = GetCaster()->ToPlayer();
        if (!HunterHunt::Eligible(owner) || !HunterHunt::FindOwned(owner, HunterHunt::Trap)
            || HunterHunt::FindStalker(owner))
            return;
        // A relog may retain the aura after its old summons disappeared.
        owner->RemoveAurasDueToSpell(HunterHunt::LinkedSummons);
        owner->CastSpell(owner, HunterHunt::LinkedSummons, true);
    }
    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_hunter_hunt_faction_q59356::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// Preserve native destination/radius handling, but never select another player's trap.
class spell_hunter_stalker_destination_q59356 : public SpellScript
{
    void SelectTrap(WorldObject*& target)
    {
        Player* owner = GetCaster()->ToPlayer();
        target = HunterHunt::Eligible(owner) ? HunterHunt::FindOwned(owner, HunterHunt::Trap) : nullptr;
    }
    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_hunter_stalker_destination_q59356::SelectTrap,
            EFFECT_0, TARGET_DEST_NEARBY_ENTRY);
    }
};

// Capture91: public Austin161666 disappears during linked aura321174 and
// reappears when that aura ends. Its CREATE contains no SmoothPhasing block.
// Phase15017 is refreshed by the native linked-aura hook below.
struct npc_huxworth_hunt_q59356 : ScriptedAI
{
    npc_huxworth_hunt_q59356(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* owner = summoner ? summoner->ToPlayer() : nullptr;
        if (!HunterHunt::Eligible(owner) || !HunterHunt::Owned(me, owner))
        {
            me->DespawnOrUnsummon();
            return;
        }
        _owner = owner->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        me->DespawnOrUnsummon(65s);
        _events.ScheduleEvent(1, 1s);
        _events.ScheduleEvent(4, 60s);
    }

    void DoAction(int32 action) override
    {
        if (action != HunterHunt::ActionCaught || _caught || _finished || !me->IsInWorld())
            return;
        Player* owner = ObjectAccessor::GetPlayer(*me, _owner);
        if (!HunterHunt::Eligible(owner, true) || !HunterHunt::Owned(me, owner))
            return;
        _caught = true;
        if (Creature* trap = HunterHunt::FindOwned(owner, HunterHunt::Trap))
            me->GetMotionMaster()->MovePoint(1, HunterHunt::InspectPosition(trap, me));
        _events.ScheduleEvent(2, 7s);
        _events.CancelEvent(4);
        _events.ScheduleEvent(4, 30s);
    }

    void MovementInform(uint32 type, uint32 point) override
    {
        if (type != POINT_MOTION_TYPE || point != 2 || !_returning || _finished || !me->IsInWorld())
            return;
        if (me->GetExactDist(HunterHunt::CompanionHome) <= 2.0f)
            Finish();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_finished || !me->IsInWorld())
            return;
        Player* owner = ObjectAccessor::GetPlayer(*me, _owner);
        if (!HunterHunt::Eligible(owner, true) || owner->GetMap() != me->GetMap()
            || !HunterHunt::Owned(me, owner))
        {
            Finish();
            return;
        }
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == 1 && !_caught)
            {
                if (Creature* trap = HunterHunt::FindOwned(owner, HunterHunt::Trap))
                    me->GetMotionMaster()->MovePoint(1, HunterHunt::InspectPosition(trap, me));
            }
            else if (eventId == 2)
            {
                _returning = true;
                me->GetMotionMaster()->MovePoint(2, HunterHunt::CompanionHome);
            }
            else if (eventId == 4)
            {
                Finish();
                return;
            }
        }
    }

private:
    void Finish()
    {
        if (_finished)
            return;
        _finished = true;
        _events.Reset();
        if (!me->IsInWorld())
            return;
        Player* owner = ObjectAccessor::GetPlayer(*me, _owner);
        me->SetVisible(false);
        if (owner && HunterHunt::Owned(me, owner))
            owner->RemoveAurasDueToSpell(HunterHunt::LinkedSummons);
        me->DespawnOrUnsummon();
    }

    ObjectGuid _owner;
    EventMap _events;
    bool _caught = false;
    bool _returning = false;
    bool _finished = false;
};

// Native321174 EFFECT0/1 are SPELL_AURA_LINKED_SUMMON(428), not dummy effects.
// Unit aura apply/remove does not refresh Source26 aura conditions automatically.
class spell_hunter_hunt_linked_phase_q59356 : public AuraScript
{
    void RefreshPhase(AuraEffect const*, AuraEffectHandleModes)
    {
        if (Player* owner = GetTarget()->ToPlayer())
            if (owner->IsInWorld() && owner->GetClass() == CLASS_HUNTER && owner->GetTeam() == ALLIANCE)
                PhasingHandler::OnConditionChange(owner, true);
    }

    void HandleRemove(AuraEffect const* effect, AuraEffectHandleModes mode)
    {
        // The linked summon handler searches by the spell's original entry
        // and misses a stalker whose entry has changed.
        if (Player* owner = GetTarget()->ToPlayer(); owner && owner->IsInWorld())
            if (Creature* stalker = HunterHunt::FindStalker(owner, 250.0f); stalker && stalker->GetEntry() != HunterHunt::Stalker)
                stalker->DespawnOrUnsummon();

        RefreshPhase(effect, mode);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_hunter_hunt_linked_phase_q59356::RefreshPhase,
            EFFECT_0, SPELL_AURA_LINKED_SUMMON, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_hunter_hunt_linked_phase_q59356::HandleRemove,
            EFFECT_0, SPELL_AURA_LINKED_SUMMON, AURA_EFFECT_HANDLE_REAL);
    }
};

struct npc_hunter_stalker_q59356 : ScriptedAI
{
    npc_hunter_stalker_q59356(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        TempSummon* summon = me->ToTempSummon();
        Player* owner = summon ? ObjectAccessor::GetPlayer(*me, summon->GetSummonerGUID()) : nullptr;
        if (!HunterHunt::Eligible(owner) || me->GetPrivateObjectOwner() != owner->GetGUID())
            return;

        // The summon is private. Select its template before the initial CREATE
        // while retaining the original GUID and summoned level.
        if (uint32 entry = ExilesReachHunter::PetEntry(owner); entry && !me->UpdateEntry(entry, nullptr, false))
            return;

        _owner = owner->GetGUID();
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* owner = summoner ? summoner->ToPlayer() : nullptr;
        Creature* trap = HunterHunt::Eligible(owner) && _owner == owner->GetGUID()
            ? HunterHunt::FindOwned(owner, HunterHunt::Trap) : nullptr;
        if (!trap)
        {
            me->DespawnOrUnsummon();
            return;
        }

        _trap = trap->GetGUID();
        me->SetReactState(REACT_PASSIVE);
        me->DespawnOrUnsummon(60s);
        float angle = me->GetAbsoluteAngle(trap);
        _escape.Relocate(trap->GetPositionX() + std::cos(angle) * 20.0f,
            trap->GetPositionY() + std::sin(angle) * 20.0f, trap->GetPositionZ(), angle);
        // The active CREATE spline is 30 yards / 9.232 seconds, matching 3.25 yd/s.
        me->GetMotionMaster()->MovePoint(HunterHunt::PointTrap, trap->GetPosition(), true, {}, 3.25f);
        _events.ScheduleEvent(99, 55s); // Also fires when path generation never reports arrival.
    }
    void MovementInform(uint32 type, uint32 point) override
    {
        if (type != POINT_MOTION_TYPE)
            return;
        if (point == HunterHunt::PointTrap && !_caught)
        {
            Player* owner = ObjectAccessor::GetPlayer(*me, _owner);
            Creature* trap = ObjectAccessor::GetCreature(*me, _trap);
            // A partial navmesh path can finish without reaching its destination.
            // CONTACT_DISTANCE is the core arrival tolerance, not a trap-placement boundary.
            if (!CanCatch(owner, trap))
                return;
            _caught = true;
            me->CastSpell(me, HunterHunt::Frozen, true);
            if (HunterHunt::Eligible(owner) && trap && HunterHunt::Owned(trap, owner))
                if (Creature* companion = HunterHunt::FindOwned(owner, HunterHunt::Companion))
                    companion->AI()->DoAction(HunterHunt::ActionCaught);
            _events.ScheduleEvent(1, 250ms);
            _events.ScheduleEvent(2, 7500ms);
        }
        else if (point == HunterHunt::PointEscape)
            me->DespawnOrUnsummon();
    }
    void UpdateAI(uint32 diff) override
    {
        Player* owner = ObjectAccessor::GetPlayer(*me, _owner);
        if (!HunterHunt::Eligible(owner, true)) { me->DespawnOrUnsummon(); return; }
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == 1)
            {
                Creature* trap = ObjectAccessor::GetCreature(*me, _trap);
                if (!_credited && CanCatch(owner, trap) && me->HasAura(HunterHunt::Frozen))
                {
                    _credited = true;
                    owner->KilledMonsterCredit(HunterHunt::Stalker, me->GetGUID());
                    trap->DespawnOrUnsummon();
                }
            }
            else if (eventId == 99)
            {
                owner->RemoveAurasDueToSpell(HunterHunt::LinkedSummons);
                if (!me->IsDestroyedObject())
                    me->DespawnOrUnsummon();
                return;
            }
            else if (eventId == 2)
            {
                // Release the attached trap visual before starting the escape movement.
                me->RemoveAurasDueToSpell(HunterHunt::Frozen);
                me->GetMotionMaster()->MovePoint(HunterHunt::PointEscape, _escape, true, {}, {},
                    MovementWalkRunSpeedSelectionMode::Default, {}, MovementFadeObject(1s));
                me->DespawnOrUnsummon(4s); // Bounded actor cleanup; packet removal is not assumed to mean despawn.
            }
        }
    }
private:
    bool CanCatch(Player const* owner, Creature const* trap) const
    {
        return HunterHunt::Eligible(owner) && trap && trap->IsInWorld()
            && trap->GetMap() == me->GetMap() && HunterHunt::Owned(trap, owner)
            && me->GetExactDist(trap) <= CONTACT_DISTANCE;
    }

    ObjectGuid _owner, _trap;
    Position _escape;
    EventMap _events;
    bool _caught = false, _credited = false;
};

class quest_hunting_stalker_q59356 : public QuestScript
{
public:
    quest_hunting_stalker_q59356() : QuestScript("quest_hunting_stalker_q59356") { }
    void OnQuestStatusChange(Player* player, Quest const*, QuestStatus oldStatus, QuestStatus status) override
    {
        if (oldStatus == QUEST_STATUS_NONE && status == QUEST_STATUS_INCOMPLETE && HunterHunt::Eligible(player))
            if (Creature* austin = player->FindNearestCreature(161666, 50.0f))
                HunterHunt::PlayBound(player, austin, 13707, 74936);
        if (status != QUEST_STATUS_NONE && status != QUEST_STATUS_REWARDED)
            return;
        player->RemoveAurasDueToSpell(HunterHunt::Override);
        player->RemoveAurasDueToSpell(HunterHunt::LinkedSummons);
        std::list<Creature*> traps;
        player->GetCreatureListWithEntryInGrid(traps, HunterHunt::Trap, 120.0f);
        for (Creature* trap : traps)
            if (HunterHunt::Owned(trap, player))
                trap->DespawnOrUnsummon();
    }
};

// The quest does not set the native RECAST_ACCEPT_SPELL_ON_LOGIN flag. Restore
// only its missing override; never replay a hunt, conversation or credit on load.
class player_hunter_hunt_recovery_q59356 : public PlayerScript
{
public:
    player_hunter_hunt_recovery_q59356() : PlayerScript("player_hunter_hunt_recovery_q59356") { }
    void OnLogin(Player* player, bool) override { Reconcile(player); }
    void OnLogout(Player* player) override { player->RemoveAurasDueToSpell(HunterHunt::LinkedSummons); }
    void OnMapChanged(Player* player) override { Reconcile(player); }
private:
    static void Reconcile(Player* player)
    {
        if (player->IsInWorld() && player->GetMapId() == 2175
            && player->GetClass() == CLASS_HUNTER && player->GetTeam() == ALLIANCE
            && player->HasAura(HunterHunt::LinkedSummons)
            && !HunterHunt::FindOwned(player, HunterHunt::Companion)
            && !HunterHunt::FindStalker(player))
            // Private hunt actors are not persistent. Clear only an orphaned
            // aura, so its static Austin phase cannot remain hidden after load.
            player->RemoveAurasDueToSpell(HunterHunt::LinkedSummons);
        if (HunterHunt::Eligible(player))
        {
            if (!player->HasAura(HunterHunt::Override))
                player->CastSpell(player, HunterHunt::Override, true);
        }
        else if (!HunterHunt::Eligible(player, true))
        {
            player->RemoveAurasDueToSpell(HunterHunt::Override);
            player->RemoveAurasDueToSpell(HunterHunt::LinkedSummons);
        }
    }
};
} // namespace

void AddSC_exiles_reach_hunting_the_stalker()
{
    RegisterCreatureAI(npc_hunter_trap_q59356);
    RegisterCreatureAI(npc_huxworth_hunt_q59356);
    RegisterCreatureAI(npc_hunter_stalker_q59356);
    RegisterSpellScript(spell_hunter_hunt_faction_q59356);
    RegisterSpellScript(spell_hunter_stalker_destination_q59356);
    RegisterSpellScript(spell_hunter_hunt_linked_phase_q59356);
    new quest_hunting_stalker_q59356();
    new player_hunter_hunt_recovery_q59356();
}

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
#include "EventProcessor.h"
#include "GossipDef.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "QuestDef.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "TemporarySummon.h"
#include <G3D/Vector3.h>
#include <algorithm>
#include <map>
#include <vector>

namespace
{
// 60168 - The Art of Taming
namespace ArtOfTaming
{
constexpr uint32 QuestId = 60168;
constexpr uint32 Austin = 161666;
constexpr uint32 DismissObjective = 397751;
constexpr uint32 TameObjective = 397752;
constexpr uint32 StableObjective = 397753;
constexpr uint32 MenuId = 24886;
constexpr uint32 SummonMarker = 325857;
constexpr uint32 CallConversation = 14334;
constexpr uint32 StableConversation = 14333;

bool IsActive(Player const* player)
{
    return player->IsInWorld() && player->IsAlive() && player->GetTeam() == ALLIANCE
        && player->GetMapId() == 2175 && player->GetClass() == CLASS_HUNTER
        && player->GetQuestStatus(QuestId) == QUEST_STATUS_INCOMPLETE;
}

bool HasAbsentPet(Player const* player)
{
    // Saved pets in inactive slots are fine; a current or temporarily hidden pet is not dismissed.
    return player->GetPetGUID().IsEmpty() && player->GetCharmedGUID().IsEmpty()
        && player->GetTemporaryUnsummonedPetNumber() == 0
        && (!player->GetPetStable() || !player->GetPetStable()->CurrentPetIndex.has_value());
}

struct PracticeRouteSegment
{
    uint32 Offset;
    uint32 Duration;
    std::vector<G3D::Vector3> Points;
};

void LaunchPracticeRoute(Creature* actor, PracticeRouteSegment const& segment)
{
    std::vector<G3D::Vector3> path;
    for (G3D::Vector3 const& point : segment.Points)
        if (path.empty() || (point - path.back()).squaredLength() >= 0.01f)
            path.push_back(point);
    if (path.size() < 2)
        return;
    float length = 0.0f;
    for (std::size_t i = 1; i < path.size(); ++i)
        length += (path[i] - path[i - 1]).length();
    Movement::MoveSplineInit movement(actor);
    movement.MovebyPath(path);
    movement.SetWalk(false);
    movement.SetVelocity(length / std::max(0.001f, float(segment.Duration) / 1000.0f));
    movement.Launch();
}

std::vector<PracticeRouteSegment> const PracticeRoutes = {
    { 947, 2492, {
        { 181.259994507f, -2283.979980469f, 81.848396301f },
        { 188.670799255f, -2282.860717773f, 82.021072388f },
        { 188.670799255f, -2282.610717773f, 82.021072388f },
        { 190.670799255f, -2281.110717773f, 81.771072388f },
        { 191.170799255f, -2280.610717773f, 82.271072388f },
        { 192.420799255f, -2278.860717773f, 82.021072388f },
        { 194.670799255f, -2276.860717773f, 82.021072388f },
        { 196.170799255f, -2276.360717773f, 82.021072388f },
        { 196.420799255f, -2276.110717773f, 81.771072388f },
        { 196.670799255f, -2276.360717773f, 81.521072388f },
        { 197.581604004f, -2277.241455078f, 81.193748474f },
    } },
    { 2245, 2146, {
        { 190.040252686f, -2281.688476562f, 81.727340698f },
        { 190.839569092f, -2281.282592773f, 81.917079926f },
        { 191.339569092f, -2280.782592773f, 82.167079926f },
        { 192.589569092f, -2279.032592773f, 82.167079926f },
        { 195.089569092f, -2276.782592773f, 81.917079926f },
        { 196.089569092f, -2276.282592773f, 81.917079926f },
        { 196.589569092f, -2276.282592773f, 81.667079926f },
        { 196.589569092f, -2276.282592773f, 81.417079926f },
        { 197.589569092f, -2277.282592773f, 81.417079926f },
        { 198.339569092f, -2277.532592773f, 81.167079926f },
        { 198.839569092f, -2278.032592773f, 81.167079926f },
        { 200.089569092f, -2279.282592773f, 81.167079926f },
        { 201.589569092f, -2281.282592773f, 81.417079926f },
        { 201.638885498f, -2281.876708984f, 81.106819153f },
    } },
    { 3442, 2404, {
        { 196.852203369f, -2276.540283203f, 81.188819885f },
        { 197.918289185f, -2277.178100586f, 81.463325500f },
        { 198.668289185f, -2277.678100586f, 80.963325500f },
        { 199.168289185f, -2278.178100586f, 80.963325500f },
        { 199.918289185f, -2279.178100586f, 80.963325500f },
        { 201.668289185f, -2281.178100586f, 81.213325500f },
        { 201.668289185f, -2281.928100586f, 81.213325500f },
        { 200.418289185f, -2282.928100586f, 80.963325500f },
        { 199.418289185f, -2284.178100586f, 80.963325500f },
        { 198.918289185f, -2285.678100586f, 80.963325500f },
        { 201.484375000f, -2291.815917969f, 80.737831116f },
    } },
    { 4718, 1601, {
        { 200.210235596f, -2283.278808594f, 80.737564087f },
        { 199.566925049f, -2284.278320312f, 80.987735748f },
        { 199.066925049f, -2286.028320312f, 80.987735748f },
        { 201.566925049f, -2291.528320312f, 80.987735748f },
        { 198.923614502f, -2293.777832031f, 80.737907410f },
    } },
};

class PracticeMovementEvent : public BasicEvent
{
public:
    PracticeMovementEvent(Creature* pet, ObjectGuid owner, uint32 segment)
        : _pet(pet), _owner(owner), _segment(segment) { }
    bool Execute(uint64, uint32) override
    {
        Player* owner = ObjectAccessor::GetPlayer(*_pet, _owner);
        if (!owner || !IsActive(owner) || !HasAbsentPet(owner)
            || _pet->GetPrivateObjectOwner() != _owner || _pet->GetEntry() != ExilesReachHunter::PetEntry(owner))
        {
            _pet->DespawnOrUnsummon();
            return true;
        }
        if (_pet->HasAura(1515))
        {
            _pet->GetMotionMaster()->Clear();
            _pet->StopMoving();
            return true;
        }
        if (_segment < PracticeRoutes.size())
            LaunchPracticeRoute(_pet, PracticeRoutes[_segment]);
        else
        {
            _pet->GetMotionMaster()->Clear();
            _pet->StopMoving();
        }
        return true;
    }
private:
    Creature* _pet;
    ObjectGuid _owner;
    uint32 _segment;
};

void PlayLesson(Player* player, Creature* austin, uint32 conversationId)
{
    if (Conversation* conversation = Conversation::CreateConversation(conversationId, player,
        player->GetPosition(), player->GetGUID(), nullptr, false))
    {
        conversation->AddActor(74936, 0, austin->GetGUID());
        conversation->AddActor(76082, 1, ObjectGuid::Empty);
        if (!conversation->Start())
            delete conversation;
    }
}
}

// 161666 - Austin Huxworth. Stablemaster selection keeps its generic core action.
struct npc_austin_huxworth_art_of_taming : ScriptedAI
{
    npc_austin_huxworth_art_of_taming(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipSelect(Player* player, uint32 menuId, uint32 gossipListId) override
    {
        if (menuId != ArtOfTaming::MenuId || player->PlayerTalkClass->GetGossipMenu().GetMenuId() != menuId)
            return false;

        GossipMenuItem const* item = player->PlayerTalkClass->GetGossipMenu().GetItemByIndex(gossipListId);
        if (!item)
            return false;

        if (gossipListId == 0 && item->OptionNpc == GossipOptionNpc::Stablemaster)
        {
            if (ArtOfTaming::IsActive(player)
                && player->IsQuestObjectiveComplete(ArtOfTaming::QuestId, ArtOfTaming::DismissObjective)
                && player->IsQuestObjectiveComplete(ArtOfTaming::QuestId, ArtOfTaming::TameObjective)
                && !player->IsQuestObjectiveComplete(ArtOfTaming::QuestId, ArtOfTaming::StableObjective))
                player->KilledMonsterCredit(ArtOfTaming::Austin);

            return false; // Player::OnGossipSelect opens the stable UI and sets the stable master.
        }

        if (gossipListId != 2 || item->OptionNpc != GossipOptionNpc::None)
            return false;

        CloseGossipMenuFor(player);
        if (!ArtOfTaming::IsActive(player)
            || !player->IsQuestObjectiveComplete(ArtOfTaming::QuestId, ArtOfTaming::DismissObjective)
            || player->IsQuestObjectiveComplete(ArtOfTaming::QuestId, ArtOfTaming::TameObjective)
            || !ArtOfTaming::HasAbsentPet(player) || player->HasUnitState(UNIT_STATE_CASTING))
            return true;

        uint32 entry = ExilesReachHunter::PetEntry(player);
        if (!entry)
            return true;

        // A retry replaces only this player's old practice beast. Other hunters are unaffected.
        ClearPracticeBeast(player->GetGUID());
        Position const spawn = { 174.527786f, -2281.864502f, 82.460983f, 5.978723f };
        if (TempSummon* pet = me->SummonCreature(entry, spawn, TEMPSUMMON_TIMED_DESPAWN, 4min,
            0, ArtOfTaming::SummonMarker, player->GetGUID()))
        {
            _practiceBeasts[player->GetGUID()] = pet->GetGUID();
            // Neutral yellow, attackable by1515; scope this to the private practice creature.
            pet->SetFaction(7);
            pet->SetReactState(REACT_PASSIVE);
            Position const landing = { 181.259994f, -2283.979980f, 81.848396f, 5.978723f };
            pet->GetMotionMaster()->MoveJump(1, landing, 886ms);
            // The jump ends beside the fire. Retail then sends four overlapping move commands.
            for (uint32 i = 0; i < ArtOfTaming::PracticeRoutes.size(); ++i)
                pet->m_Events.AddEvent(new ArtOfTaming::PracticeMovementEvent(pet, player->GetGUID(), i),
                    pet->m_Events.CalculateTime(Milliseconds(ArtOfTaming::PracticeRoutes[i].Offset)));
            pet->m_Events.AddEvent(new ArtOfTaming::PracticeMovementEvent(pet, player->GetGUID(), ArtOfTaming::PracticeRoutes.size()),
                pet->m_Events.CalculateTime(6291ms));
            player->CastSpell(player, ArtOfTaming::SummonMarker, true);
            ArtOfTaming::PlayLesson(player, me, ArtOfTaming::CallConversation);
        }
        return true;
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        for (auto itr = _practiceBeasts.begin(); itr != _practiceBeasts.end();)
            if (itr->second == summon->GetGUID())
                itr = _practiceBeasts.erase(itr);
            else
                ++itr;
    }

    void ClearPracticeBeast(ObjectGuid playerGuid)
    {
        auto itr = _practiceBeasts.find(playerGuid);
        if (itr == _practiceBeasts.end())
            return;
        ObjectGuid creatureGuid = itr->second;
        _practiceBeasts.erase(itr); // Despawn callback can reenter this map.
        if (Creature* creature = ObjectAccessor::GetCreature(*me, creatureGuid))
            creature->DespawnOrUnsummon();
    }

private:
    std::map<ObjectGuid, ObjectGuid> _practiceBeasts;
};

class quest_art_of_taming : public QuestScript
{
public:
    quest_art_of_taming() : QuestScript("quest_art_of_taming") { }

    void OnQuestObjectiveChange(Player* player, Quest const* quest, QuestObjective const& objective,
        int32 oldAmount, int32 newAmount) override
    {
        // The generic CastSpell criterion for 13481 awards this objective. No synthetic tame credit.
        if (quest->GetQuestId() != ArtOfTaming::QuestId || objective.ID != ArtOfTaming::TameObjective
            || oldAmount != 0 || newAmount <= 0 || !ArtOfTaming::IsActive(player))
            return;

        player->RemoveAurasDueToSpell(ArtOfTaming::SummonMarker);
        if (Creature* austin = player->FindNearestCreature(ArtOfTaming::Austin, 50.0f))
            ArtOfTaming::PlayLesson(player, austin, ArtOfTaming::StableConversation);
    }

    void OnQuestStatusChange(Player* player, Quest const* quest, QuestStatus /*oldStatus*/,
        QuestStatus newStatus) override
    {
        if (quest->GetQuestId() != ArtOfTaming::QuestId)
            return;
        if (newStatus != QUEST_STATUS_NONE && newStatus != QUEST_STATUS_REWARDED)
            return;

        player->RemoveAurasDueToSpell(ArtOfTaming::SummonMarker);
        if (Creature* austin = player->FindNearestCreature(ArtOfTaming::Austin, 100.0f))
            if (austin->GetScriptName() == "npc_austin_huxworth_art_of_taming")
                static_cast<npc_austin_huxworth_art_of_taming*>(austin->AI())->ClearPracticeBeast(player->GetGUID());
    }
};
} // namespace

void AddSC_exiles_reach_art_of_taming()
{
    RegisterCreatureAI(npc_austin_huxworth_art_of_taming);
    new quest_art_of_taming();
}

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
#include "GossipDef.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"

namespace
{
// q59355: capture6607bf3419655f5e5e74f714c9be94bd67f73aa380a74ad30a95538efb953d45.
// Select #13378 (menu25321/global51803/order1), self321160 #13380,
// Conversation13699 #13387/block99: line34151/BT191035, actor74932/idx0/NPC156886.

struct npc_meredy_ice_mote_q59355 : ScriptedAI
{
    explicit npc_meredy_ice_mote_q59355(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipSelect(Player* player, uint32 menuId, uint32 orderIndex) override
    {
        if (menuId != 25321 || orderIndex != 1
            || player->PlayerTalkClass->GetGossipMenu().GetMenuId() != menuId)
            return false;

        GossipMenuItem const* option = player->PlayerTalkClass->GetGossipMenu().GetItemByIndex(orderIndex);
        if (!option || option->GossipOptionID != 51803 || option->OptionNpc != GossipOptionNpc::None)
            return false;

        CloseGossipMenuFor(player);
        if (!player->IsInWorld() || !player->IsAlive() || player->GetMapId() != 2175
            || player->GetClass() != CLASS_HUNTER || player->GetTeam() != ALLIANCE
            || player->GetQuestStatus(59355) != QUEST_STATUS_INCOMPLETE
            || player->IsQuestObjectiveComplete(59355, 396411))
            return true;

        // Objective396411 Flags2=QUEST_BOUND_ITEM: native StoreNewItem increments
        // its quest counter without putting175979 in inventory. Check the actual
        // grant transition, including when it completes59355 during this cast.
        if (player->CastSpell(player, 321160, true) != SPELL_CAST_OK
            || !player->IsQuestObjectiveComplete(59355, 396411))
            return true;

        if (Conversation* conversation = Conversation::CreateConversation(13699, player,
            player->GetPosition(), player->GetGUID(), nullptr, false))
        {
            conversation->AddActor(74932, 0, me->GetGUID());
            if (!conversation->Start())
                delete conversation;
        }
        return true;
    }
};
} // namespace

void AddSC_exiles_reach_hunters_trap()
{
    RegisterCreatureAI(npc_meredy_ice_mote_q59355);
}

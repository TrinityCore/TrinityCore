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
#include "Bag.h"
#include "Item.h"
#include "Player.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include <array>

namespace
{
constexpr uint32 RepairYourselfPeriodicSpell = 470045;

struct RepairYourselfProfile
{
    uint32 Quest;
    uint32 Credit;
};

constexpr std::array<RepairYourselfProfile, 2> RepairYourselfProfiles = {{
    { 85678, 156800 }, // Alliance: Quartermaster Richter
    { 85679, 167213 }, // Horde repair objective
}};

bool RepairYourselfHasActiveQuest(Player const* player)
{
    for (RepairYourselfProfile const& profile : RepairYourselfProfiles)
        if (player->GetQuestStatus(profile.Quest) == QUEST_STATUS_INCOMPLETE)
            return true;

    return false;
}

bool RepairYourselfInventoryIsRepaired(Player const* player)
{
    auto damaged = [](Item const* item)
    {
        return item && *item->m_itemData->Durability < *item->m_itemData->MaxDurability;
    };

    // Match the inventory positions visited by native Player::DurabilityRepairAll.
    // Bank, buyback and keys are outside this repair inventory.
    uint8 inventoryEnd = INVENTORY_SLOT_ITEM_START + player->GetInventorySlotCount();
    for (uint8 slot = EQUIPMENT_SLOT_START; slot < inventoryEnd; ++slot)
        if (damaged(player->GetItemByPos((INVENTORY_SLOT_BAG_0 << 8) | slot)))
            return false;

    for (uint8 bag = INVENTORY_SLOT_BAG_START; bag < INVENTORY_SLOT_BAG_END; ++bag)
        for (uint8 slot = 0; slot < MAX_BAG_SIZE; ++slot)
            if (damaged(player->GetItemByPos((bag << 8) | slot)))
                return false;

    return true;
}

void RepairYourselfSyncAura(Player* player)
{
    if (RepairYourselfHasActiveQuest(player))
    {
        if (!player->HasAura(RepairYourselfPeriodicSpell))
            player->CastSpell(player, RepairYourselfPeriodicSpell, true);
    }
    else
        player->RemoveAurasDueToSpell(RepairYourselfPeriodicSpell);
}

// Retail applies 470045 on acceptance. Its native 500 ms periodic check also
// completes a reaccepted quest when the inventory is already fully repaired.
class spell_repair_yourself_periodic : public AuraScript
{
public:
    void CheckInventory(AuraEffect const*)
    {
        PreventDefaultAction();

        Player* player = GetTarget()->ToPlayer();
        if (!player || !RepairYourselfHasActiveQuest(player))
        {
            Remove();
            return;
        }
        if (!RepairYourselfInventoryIsRepaired(player))
            return;

        for (RepairYourselfProfile const& profile : RepairYourselfProfiles)
            if (player->GetQuestStatus(profile.Quest) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(profile.Credit);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_repair_yourself_periodic::CheckInventory,
            EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

class quest_repair_yourself : public QuestScript
{
public:
    quest_repair_yourself() : QuestScript("quest_repair_yourself") { }

    void OnQuestStatusChange(Player* player, Quest const*, QuestStatus, QuestStatus) override
    {
        RepairYourselfSyncAura(player);
    }
};

class player_repair_yourself_recovery : public PlayerScript
{
public:
    player_repair_yourself_recovery() : PlayerScript("player_repair_yourself_recovery") { }

    void OnLogin(Player* player, bool) override
    {
        RepairYourselfSyncAura(player);
    }
};
}

void AddSC_exiles_reach_repair()
{
    RegisterSpellScript(spell_repair_yourself_periodic);
    new quest_repair_yourself();
    new player_repair_yourself_recovery();
}

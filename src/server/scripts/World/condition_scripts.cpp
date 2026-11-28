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

#include "CommonHelpers.h"
#include "ConditionMgr.h"
#include "Object.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "World.h"

namespace Scripts::World::ConditionScripts
{
    class condition_player_dual_talent_specialization : public ConditionScript
    {
    public:
        condition_player_dual_talent_specialization() : ConditionScript("condition_player_dual_talent_specialization") { }

        bool OnConditionCheck(Condition const* condition, ConditionSourceInfo& sourceInfo) override
        {
            Player const* player = Object::ToPlayer(sourceInfo.mConditionTargets[condition->ConditionTarget]);
            if (!player)
                return false;

            uint8 dualSpecMinLevel = static_cast<uint8>(::sWorld->getIntConfig(CONFIG_MIN_DUALSPEC_LEVEL));
            if (player->GetLevel() < dualSpecMinLevel)
                return false;

            return player->GetTalentGroupCount() < 2;
        }
    };

    class condition_player_armor_specialization : public ConditionScript
    {
    public:
        condition_player_armor_specialization(char const* scriptName, PlayerSpecializations primarySpec, ShapeshiftForm shapeshiftForm = FORM_NONE) :
            ConditionScript(scriptName), _primarySpec(primarySpec), _shapeshiftForm(shapeshiftForm)
        {
        }

        bool OnConditionCheck(Condition const* condition, ConditionSourceInfo& sourceInfo) override
        {
            Player const* player = Object::ToPlayer(sourceInfo.mConditionTargets[condition->ConditionTarget]);
            if (!player)
                return false;

            if (!player->GetPrimaryTalentTree() || Trinity::Helpers::Entity::GetPlayerSpecialization(player) != _primarySpec)
                return false;

            if (_shapeshiftForm != FORM_NONE && player->GetShapeshiftForm() != _shapeshiftForm)
                return false;

            return true;
        }

    private:
        PlayerSpecializations _primarySpec;
        ShapeshiftForm _shapeshiftForm;
    };
}

void AddSC_condition_scripts()
{
    using namespace Scripts::World::ConditionScripts;
    new condition_player_dual_talent_specialization();

    new condition_player_armor_specialization("condition_plate_specialization_warrior_arms", SPEC_WARRIOR_ARMS);
    new condition_player_armor_specialization("condition_plate_specialization_warrior_fury", SPEC_WARRIOR_FURY);
    new condition_player_armor_specialization("condition_plate_specialization_warrior_protection", SPEC_WARRIOR_PROTECTION);

    new condition_player_armor_specialization("condition_plate_specialization_paladin_holy", SPEC_PALADIN_HOLY);
    new condition_player_armor_specialization("condition_plate_specialization_paladin_protection", SPEC_PALADIN_PROTECTION);
    new condition_player_armor_specialization("condition_plate_specialization_paladin_retribution", SPEC_PALADIN_RETRIBUTION);

    new condition_player_armor_specialization("condition_plate_specialization_death_knight_blood", SPEC_DEATH_KNIGHT_BLOOD);
    new condition_player_armor_specialization("condition_plate_specialization_death_knight_frost", SPEC_DEATH_KNIGHT_FROST);
    new condition_player_armor_specialization("condition_plate_specialization_death_knight_unholy", SPEC_DEATH_KNIGHT_UNHOLY);

    new condition_player_armor_specialization("condition_mail_specialization_shaman_elemental", SPEC_SHAMAN_ELEMENTAL);
    new condition_player_armor_specialization("condition_mail_specialization_shaman_enhancement", SPEC_SHAMAN_ENHANCEMENT);
    new condition_player_armor_specialization("condition_mail_specialization_shaman_restoration", SPEC_SHAMAN_RESTORATION);

    new condition_player_armor_specialization("condition_mail_specialization_druid_balance", SPEC_DRUID_BALANCE);
    new condition_player_armor_specialization("condition_mail_specialization_druid_feral_cat", SPEC_DRUID_FERAL, FORM_CAT_FORM);
    new condition_player_armor_specialization("condition_mail_specialization_druid_feral_bear", SPEC_DRUID_FERAL, FORM_BEAR_FORM);
    new condition_player_armor_specialization("condition_mail_specialization_druid_restoration", SPEC_DRUID_RESTORATION);
}

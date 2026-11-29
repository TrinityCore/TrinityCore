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

/*
 * Scripts for spells with SPELLFAMILY_SHAMAN and SPELLFAMILY_GENERIC spells used by shaman players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_sha_".
 */

#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "Unit.h"

namespace Scripts::Spells::Shaman
{
    enum ShamanSpells
    {
        SPELL_SHAMAN_LIGHTNING_BOLT                 = 403,
        SPELL_SHAMAN_LIGHTNING_BOLT_TRIGGERED       = 45284,
        SPELL_SHAMAN_CHAIN_LIGHTNING                = 421,
        SPELL_SHAMAN_CHAIN_LIGHTNING_TRIGGERED      = 45297,
        SPELL_SHAMAN_LAVA_BURST                     = 51505,
        SPELL_SHAMAN_LAVA_BURST_TRIGGERED           = 77451,
    };

    // 51505 - Lava Burst
    class spell_sha_lava_burst : public SpellScript
    {
        void CalcCritChance(Unit const* victim, float& critChance)
        {
            // The crit chance against targets effected by the caster's Flame Shock spell is 100%
            if (victim->GetAuraEffect(SPELL_AURA_PERIODIC_DAMAGE, SPELLFAMILY_SHAMAN, flag128(0x10000000), GetCaster()->GetGUID()))
                critChance = 100.0f;
        }

        void Register() override
        {
            OnCalcCritChance += SpellOnCalcCritChanceFn(spell_sha_lava_burst::CalcCritChance);
        }
    };

    // 77222 - Elemental Overload
    class spell_sha_elemental_overload : public AuraScript
    {
        PrepareAuraScript(spell_sha_elemental_overload);

        bool Validate(SpellInfo const* spellInfo) override
        {

            return ValidateSpellEffect({{ spellInfo->Id, EFFECT_0}}) &&
                ValidateSpellInfo(
                {
                    SPELL_SHAMAN_LIGHTNING_BOLT,
                    SPELL_SHAMAN_LIGHTNING_BOLT_TRIGGERED,
                    SPELL_SHAMAN_CHAIN_LIGHTNING,
                    SPELL_SHAMAN_CHAIN_LIGHTNING_TRIGGERED,
                    SPELL_SHAMAN_LAVA_BURST,
                    SPELL_SHAMAN_LAVA_BURST_TRIGGERED
                });
        }

        bool CheckProc(ProcEventInfo& eventInfo)
        {
            if (!eventInfo.GetSpellInfo() || !eventInfo.GetActionTarget())
                return false;

            return roll_chance(GetEffect(EFFECT_0)->GetAmount());
        }

        void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
        {
            switch (eventInfo.GetSpellInfo()->Id)
            {
                case SPELL_SHAMAN_LIGHTNING_BOLT:
                    eventInfo.GetActor()->CastSpell(eventInfo.GetActionTarget(), SPELL_SHAMAN_LIGHTNING_BOLT_TRIGGERED, aurEff);
                    break;
                case SPELL_SHAMAN_CHAIN_LIGHTNING:
                    eventInfo.GetActor()->CastSpell(eventInfo.GetActionTarget(), SPELL_SHAMAN_CHAIN_LIGHTNING_TRIGGERED, aurEff);
                    break;
                case SPELL_SHAMAN_LAVA_BURST:
                    eventInfo.GetActor()->CastSpell(eventInfo.GetActionTarget(), SPELL_SHAMAN_LAVA_BURST_TRIGGERED, aurEff);
                    break;
                default:
                    break;
            }
        }

        void Register() override
        {
            DoCheckProc += AuraCheckProcFn(spell_sha_elemental_overload::CheckProc);
            AfterEffectProc += AuraEffectProcFn(spell_sha_elemental_overload::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };
}

void AddSC_shaman_spell_scripts()
{
    using namespace Scripts::Spells::Shaman;
    RegisterSpellScript(spell_sha_elemental_overload);
    RegisterSpellScript(spell_sha_lava_burst);
}

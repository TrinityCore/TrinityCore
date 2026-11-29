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
 * Scripts for spells with SPELLFAMILY_ROGUE and SPELLFAMILY_GENERIC spells used by rogue players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_rog_".
 */

#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "Unit.h"

namespace Scripts::Spells::Rogue
{
    enum RogueSpells
    {
        SPELL_ROGUE_MAIN_GAUCHE_TRIGGERED = 86392
    };

    // 2098 - Eviscerate
    class spell_rog_eviscerate : public SpellScript
    {
        bool Validate(SpellInfo const* spellInfo) override
        {
            return ValidateSpellEffect({ { spellInfo->Id, EFFECT_0 } });
        }

        // Damage: effectValue + (comboBonus * Combo) + (AP * 0.091 * Combo)
        void CalculateDamage(SpellEffectInfo const& spellEffectInfo, Unit* /*victim*/, int32& /*damage*/, int32& flatMod, float& /*pctMod*/) const
        {
            int32 combo = GetSpell()->m_spentComboPoints;
            SpellEffectValue comboDamage = spellEffectInfo.CalcPointsPerResource(GetCaster());
            flatMod += static_cast<int32>(comboDamage * combo + GetCaster()->GetTotalAttackPowerValue(BASE_ATTACK) * 0.091f * combo);
        }

        void Register() override
        {
            CalcDamage += SpellCalcDamageFn(spell_rog_eviscerate::CalculateDamage);
        }
    };

    // 76806 - Main Gauche
    class spell_rog_main_gauche : public AuraScript
    {
        bool Validate(SpellInfo const* spellInfo) override
        {
            return ValidateSpellEffect({{ spellInfo->Id, EFFECT_0}}) &&
                ValidateSpellInfo({ SPELL_ROGUE_MAIN_GAUCHE_TRIGGERED });
        }

        bool CheckProc(ProcEventInfo& eventInfo)
        {
            if (!eventInfo.GetDamageInfo() || eventInfo.GetDamageInfo()->GetAttackType() != BASE_ATTACK)
                return false;

            if (!eventInfo.GetActionTarget())
                return false;

            if (eventInfo.GetSpellInfo() && eventInfo.GetSpellInfo()->Id == SPELL_ROGUE_MAIN_GAUCHE_TRIGGERED)
                return false;

            return roll_chance(GetEffect(EFFECT_0)->GetAmount());
        }

        void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
        {
            eventInfo.GetActor()->CastSpell(eventInfo.GetActionTarget(), SPELL_ROGUE_MAIN_GAUCHE_TRIGGERED, aurEff);
        }

        void Register() override
        {
            DoCheckProc += AuraCheckProcFn(spell_rog_main_gauche::CheckProc);
            AfterEffectProc += AuraEffectProcFn(spell_rog_main_gauche::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };
}

void AddSC_rogue_spell_scripts()
{
    using namespace Scripts::Spells::Rogue;
    RegisterSpellScript(spell_rog_eviscerate);
    RegisterSpellScript(spell_rog_main_gauche);
}

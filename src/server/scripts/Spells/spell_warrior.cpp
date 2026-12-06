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
 * Scripts for spells with SPELLFAMILY_WARRIOR and SPELLFAMILY_GENERIC spells used by warrior players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_warr_".
 */

#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "Unit.h"

namespace Scripts::Spells::Warrior
{
    enum WarriorSpells
    {
        SPELL_WARRIOR_CHARGE_STUN       = 7922,
        SPELL_WARRIOR_CHARGE_ENERGIZE   = 34846,
        SPELL_WARRIOR_BLOODTHIRST       = 23881,
        SPELL_WARRIOR_BLOODTHIRST_PROC  = 23885,
    };

    // 78 - Heroic Strike
    class spell_warr_heroic_strike : public SpellScript
    {
        // Damage = {8+$ap*60/100}
        void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit* /*victim*/, int32& damage, int32& /*flatMod*/, float& /*pctMod*/)
        {
            damage = static_cast<int32>(8 + GetCaster()->GetTotalAttackPowerValue(BASE_ATTACK) * 0.6f);
        }

        void Register() override
        {
            CalcDamage += SpellCalcDamageFn(spell_warr_heroic_strike::CalculateDamage);
        }
    };

    // 6544 - Heroic Leap
    class spell_warr_heroic_leap : public SpellScript
    {
        SpellCastResult CheckCast()
        {
            Position const* dest = GetExplTargetDest();
            if (!dest)
                return SPELL_FAILED_NOPATH;

            // The client shows an area as unreachable once the target destination is 4 yards above your position
            if (dest->GetPositionZ() - GetCaster()->GetPositionZ() > 4.f)
                return SPELL_FAILED_NOPATH;

            return SPELL_CAST_OK;
        }

        void Register() override
        {
            OnCheckCast += SpellCheckCastFn(spell_warr_heroic_leap::CheckCast);
        }
    };

    // 94009 - Rend
    class spell_warr_rend : public AuraScript
    {
        void CalculateDamage(AuraEffect const* /*aurEff*/, Unit* /*victim*/, int32& damage, int32& /*flatMod*/, float& /*pctMod*/)
        {
            Unit* caster = GetCaster();
            if (!caster)
                return;

            float apBonus = caster->GetTotalAttackPowerValue(BASE_ATTACK) / 14.0f;
            float apMultiplier = caster->GetAPMultiplier(BASE_ATTACK, false);
            float mwbMin = caster->GetWeaponDamageRange(BASE_ATTACK, MINDAMAGE);
            float mwbMax = caster->GetWeaponDamageRange(BASE_ATTACK, MAXDAMAGE);
            float bonus = ((mwbMin + mwbMax) / 2 + apBonus * apMultiplier) * 0.25f;

            damage += bonus;
        }

        void Register() override
        {
            DoEffectCalcDamageAndHealing += AuraEffectCalcDamageFn(spell_warr_rend::CalculateDamage, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
        }
    };

    // 100 - Charge
    class spell_warr_charge : public SpellScript
    {
        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            return ValidateSpellInfo({ SPELL_WARRIOR_CHARGE_STUN, SPELL_WARRIOR_CHARGE_ENERGIZE });
        }

        void HandleChargeStun(SpellEffIndex /*effIndex*/)
        {
            GetCaster()->CastSpell(GetHitUnit(), SPELL_WARRIOR_CHARGE_STUN, TRIGGERED_FULL_MASK);
        }

        void HandleDummyEffect(SpellEffIndex /*effIndex*/)
        {
            GetCaster()->CastSpell(nullptr, SPELL_WARRIOR_CHARGE_ENERGIZE, CastSpellExtraArgs(TRIGGERED_FULL_MASK).AddSpellBP0(GetEffectValue()));
        }

        void Register() override
        {
            OnEffectLaunchTarget += SpellEffectFn(spell_warr_charge::HandleChargeStun, EFFECT_0, SPELL_EFFECT_CHARGE);
            OnEffectHitTarget += SpellEffectFn(spell_warr_charge::HandleDummyEffect, EFFECT_1, SPELL_EFFECT_DUMMY);
        }
    };

    // 5308 - Execute
    class spell_warr_execute : public SpellScript
    {
        bool Validate(SpellInfo const* spellInfo) override
        {
            return ValidateSpellEffect({{ spellInfo->Id, EFFECT_1 }});
        }

        void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit* /*victim*/, int32& damage, int32& /*flatMod*/, float& /*pctMod*/)
        {
            float attackPower = GetCaster()->GetTotalAttackPowerValue(BASE_ATTACK);
            float multiplier = damage / 100.0f;

            damage = static_cast<int32>(10 + attackPower * 0.437f * multiplier);

            int32 maxAdditionalRage = GetSpellInfo()->GetEffect(EFFECT_1).CalcValueAsInt() * 10;
            int32 additionalRage = std::min(GetCaster()->GetPower(POWER_RAGE), maxAdditionalRage);
            if (additionalRage && maxAdditionalRage)
            {
                float pct = static_cast<float>(additionalRage) / maxAdditionalRage;
                damage += static_cast<int32>((attackPower * 0.874f * multiplier - 1) * pct);
                GetCaster()->ModifyPower(POWER_RAGE, -additionalRage);
            }
        }

        void Register() override
        {
            CalcDamage += SpellCalcDamageFn(spell_warr_execute::CalculateDamage);
        }
    };

    // 23881 - Bloodthirst
    class spell_warr_bloodthirst : public SpellScript
    {
        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            return ValidateSpellInfo({ SPELL_WARRIOR_BLOODTHIRST_PROC });
        }

        void CalculateDamage(SpellEffectInfo const& /*spellEffectInfo*/, Unit* /*victim*/, int32& damage, int32& /*flatMod*/, float& /*pctMod*/)
        {
            damage = GetCaster()->GetTotalAttackPowerValue(BASE_ATTACK) * damage / 100;
        }

        void HandleProcAura()
        {
            GetCaster()->CastSpell(nullptr, SPELL_WARRIOR_BLOODTHIRST_PROC, CastSpellExtraArgs(TRIGGERED_FULL_MASK));
        }

        void Register() override
        {
            CalcDamage += SpellCalcDamageFn(spell_warr_bloodthirst::CalculateDamage);
            AfterCast += SpellCastFn(spell_warr_bloodthirst::HandleProcAura);
        }
    };

    // 23880 - Bloodthirst
    class spell_warr_bloodthirst_heal : public SpellScript
    {
        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            return ValidateSpellInfo({ SPELL_WARRIOR_BLOODTHIRST }) &&
                ValidateSpellEffect({{ SPELL_WARRIOR_BLOODTHIRST, EFFECT_1 }});
        }

        void CalculateHeal(SpellEffectInfo const& /*spellEffectInfo*/, Unit* /*victim*/, int32& heal, int32& /*flatMod*/, float& /*pctMod*/)
        {
            SpellEffectValue healthPct =  sSpellMgr->GetSpellInfo(SPELL_WARRIOR_BLOODTHIRST, DIFFICULTY_NONE)->GetEffect(EFFECT_1).CalcValue(GetCaster()) / 1000;
            heal = GetCaster()->CountPctFromMaxHealth(healthPct);
        }

        void Register() override
        {
            CalcHealing += SpellCalcHealingFn(spell_warr_bloodthirst_heal::CalculateHeal);
        }
    };
}

void AddSC_warrior_spell_scripts()
{
    using namespace Scripts::Spells::Warrior;
    RegisterSpellScript(spell_warr_bloodthirst);
    RegisterSpellScript(spell_warr_bloodthirst_heal);
    RegisterSpellScript(spell_warr_charge);
    RegisterSpellScript(spell_warr_execute);
    RegisterSpellScript(spell_warr_heroic_leap);
    RegisterSpellScript(spell_warr_heroic_strike);
    RegisterSpellScript(spell_warr_rend);
}

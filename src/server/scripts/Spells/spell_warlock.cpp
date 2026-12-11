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
 * Scripts for spells with SPELLFAMILY_WARLOCK and SPELLFAMILY_GENERIC spells used by warlock players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_warl_".
 */

#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "Unit.h"

namespace Scripts::Spells::Warlock
{
    enum WarlockSpells
    {
        SPELL_WARLOCK_SHADOWFLAME_PERIODIC_DAMAGE   = 47960,
        SPELL_WARLOCK_DRAIN_LIFE_HEALTH_ENERGIZE    = 89653,
        SPELL_WARLOCK_LIFE_TAP_ENERGIZE             = 31818,
    };

    // 17962 - Conflagrate
    class spell_warl_conflagrate : public SpellScript
    {
        bool Validate(SpellInfo const* spellInfo) override
        {
            return ValidateSpellEffect({{ spellInfo->Id, EFFECT_1 }});
        }

        void CalculateDamage(SpellEffectInfo const& /*effectInfo*/, Unit* victim, int32& damage, int32& /*flatMod*/, float& /*pctMod*/)
        {
            if (AuraEffect const* immolate = victim->GetAuraEffect(SPELL_AURA_PERIODIC_DAMAGE, SPELLFAMILY_WARLOCK, flag128(0x4), GetCaster()->GetGUID()))
                damage = static_cast<int32>(CalculatePct(immolate->GetAmount() * immolate->GetTotalTicks(), GetSpellInfo()->GetEffect(EFFECT_1).CalcValue()));
        }

        void Register() override
        {
            CalcDamage += SpellCalcDamageFn(spell_warl_conflagrate::CalculateDamage);
        }
    };

    // 47897 - Shadowflame
    class spell_warl_shadowflame : public SpellScript
    {
        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            return ValidateSpellInfo({SPELL_WARLOCK_SHADOWFLAME_PERIODIC_DAMAGE});
        }

        void HandlePeriodicEffect(SpellEffIndex /*effIndex*/)
        {
            GetCaster()->CastSpell(GetHitUnit(), SPELL_WARLOCK_SHADOWFLAME_PERIODIC_DAMAGE, TRIGGERED_FULL_MASK);
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_warl_shadowflame::HandlePeriodicEffect, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

    // 29722 - Incinerate
    class spell_warl_incinerate : public SpellScript
    {
        void HandleDamageBonus(SpellEffIndex /*effIndex*/)
        {
            if (GetHitUnit()->GetAuraEffect(SPELL_AURA_PERIODIC_DAMAGE, SPELLFAMILY_WARLOCK, flag128(0x4)))
            {
                int32 damage = GetHitDamage();
                SetHitDamage(damage + damage / 6);
            }
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_warl_incinerate::HandleDamageBonus, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

    // 689 - Drain Life
    // 89420 - Drain Life (Soulburn)
    class spell_warl_drain_life : public AuraScript
    {
        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            return ValidateSpellInfo({ SPELL_WARLOCK_DRAIN_LIFE_HEALTH_ENERGIZE });
        }

        void HandlePeriodicHeal(AuraEffect const* aurEff)
        {
            GetCaster()->CastSpell(nullptr, SPELL_WARLOCK_DRAIN_LIFE_HEALTH_ENERGIZE, aurEff);
        }

        void Register() override
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(spell_warl_drain_life::HandlePeriodicHeal, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
        }
    };

    // 1454 - Life Tap
    class spell_warl_life_tap : public SpellScript
    {
        bool Validate(SpellInfo const* spellInfo) override
        {
            return ValidateSpellInfo({SPELL_WARLOCK_LIFE_TAP_ENERGIZE}) &&
                ValidateSpellEffect(
                {
                    { spellInfo->Id, EFFECT_1 },
                    { spellInfo->Id, EFFECT_2 }
                });
        }

        bool Load() override
        {
            _takenHealth = GetCaster()->CountPctFromMaxHealth(GetSpellInfo()->GetEffect(EFFECT_2).CalcValue(GetCaster()));
            _restoredMana = CalculatePct(_takenHealth, GetSpellInfo()->GetEffect(EFFECT_1).CalcValue(GetCaster()));
            return true;
        }

        SpellCastResult CheckCast()
        {
            if (static_cast<int64>(GetCaster()->GetHealth()) <= _takenHealth)
                return SPELL_FAILED_FIZZLE;

            return SPELL_CAST_OK;
        }

        void HandleDummyEffect(SpellEffIndex /*effIndex*/)
        {
            GetCaster()->CastSpell(nullptr, SPELL_WARLOCK_LIFE_TAP_ENERGIZE, CastSpellExtraArgs(TRIGGERED_FULL_MASK).AddSpellBP0(_restoredMana));
            GetCaster()->ModifyHealth(-_takenHealth);
        }

        void Register() override
        {
            OnCheckCast += SpellCheckCastFn(spell_warl_life_tap::CheckCast);
            OnEffectHitTarget += SpellEffectFn(spell_warl_life_tap::HandleDummyEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    private:
        int64 _takenHealth = 0;
        uint64 _restoredMana = 0;
    };
}

void AddSC_warlock_spell_scripts()
{
    using namespace Scripts::Spells::Warlock;
    RegisterSpellScript(spell_warl_conflagrate);
    RegisterSpellScript(spell_warl_drain_life);
    RegisterSpellScript(spell_warl_incinerate);
    RegisterSpellScript(spell_warl_life_tap);
    RegisterSpellScript(spell_warl_shadowflame);
}

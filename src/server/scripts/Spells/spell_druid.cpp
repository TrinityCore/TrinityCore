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
 * Scripts for spells with SPELLFAMILY_DRUID and SPELLFAMILY_GENERIC spells used by druid players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_dru_".
 */

#include "ScriptMgr.h"
#include "Player.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellInfo.h"
#include "Unit.h"

namespace Scripts::Spells::Druid
{
    enum DruidSpells
    {
        SPELL_DRUID_ECLIPSE_ENERGY                      = 89265,
        SPELL_DRUID_REGROWTH                            = 8936,
        SPELL_DRUID_REJUVENATION                        = 774,
        SPELL_DRUID_GLYPH_OF_SWIFTMEND                  = 54824,
        SPELL_DRUID_STARSURGE_ENERGIZE                  = 86605,
        SPELL_DRUID_ECLIPSE_MARKER_0                    = 67483, // points towards Solar Power
        SPELL_DRUID_ECLIPSE_MARKER_1                    = 67484, // points towards Lunar Power
        SPELL_DRUID_ECLIPSE_SOLAR                       = 48517,
        SPELL_DRUID_ECLIPSE_LUNAR                       = 48518,
        SPELL_DRUID_ECLIPSE_SOLAR_OVERRIDE_ACTION_BAR   = 94338,
        SPELL_DRUID_SUNFIRE                             = 93402,
        SPELL_DRUID_HARMONY_TRIGGERED                   = 100977,
        SPELL_DRUID_STARSURGE                           = 78674
    };

    namespace EclipseHelper
    {
        static void AwardEclipsePower(int32 effectValue, Unit* caster, bool solarPower, bool starsurge = false)
        {
            if (!caster->HasSpell(SPELL_DRUID_STARSURGE))
                return;

            int32 energy = solarPower ? effectValue : -effectValue;

            if (starsurge)
            {
                if (caster->HasAura(SPELL_DRUID_ECLIPSE_MARKER_1, caster->GetGUID()))
                    energy *= -1;

                if (energy)
                    caster->CastSpell(nullptr, SPELL_DRUID_STARSURGE_ENERGIZE, CastSpellExtraArgs(TRIGGERED_FULL_MASK).AddSpellBP0(energy));

                return;
            }

            if ((solarPower && caster->HasAura(SPELL_DRUID_ECLIPSE_MARKER_1, caster->GetGUID())) || (!solarPower && caster->HasAura(SPELL_DRUID_ECLIPSE_MARKER_0, caster->GetGUID())))
                energy = 0;

            if (energy)
                caster->CastSpell(nullptr, SPELL_DRUID_ECLIPSE_ENERGY, CastSpellExtraArgs(TRIGGERED_FULL_MASK).AddSpellBP0(energy));
        }
    }

    // 5176 - Wrath
    class spell_dru_wrath : public SpellScript
    {
        bool Validate(SpellInfo const* spellInfo) override
        {
            return ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
        }

        void HandleEclipsePower(SpellEffIndex /*effIndex*/)
        {
            EclipseHelper::AwardEclipsePower(GetSpellInfo()->GetEffect(EFFECT_1).CalcValue(GetCaster()), GetCaster(), false);
        }

        void Register() override
        {
            OnEffectLaunchTarget += SpellEffectFn(spell_dru_wrath::HandleEclipsePower, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

    // 2912 - Starfire
    class spell_dru_starfire : public SpellScript
    {
        bool Validate(SpellInfo const* spellInfo) override
        {
            return ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
        }

        void HandleEclipsePower(SpellEffIndex /*effIndex*/)
        {
            EclipseHelper::AwardEclipsePower(GetSpellInfo()->GetEffect(EFFECT_1).CalcValue(GetCaster()), GetCaster(), true);
        }

        void Register() override
        {
            OnEffectLaunchTarget += SpellEffectFn(spell_dru_starfire::HandleEclipsePower, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

    // 78674 - Starsurge
    class spell_dru_starsurge : public SpellScript
    {
        bool Validate(SpellInfo const* spellInfo) override
        {
            return ValidateSpellEffect({ { spellInfo->Id, EFFECT_1 } });
        }

        void HandleEclipsePower(SpellEffIndex /*effIndex*/)
        {
            EclipseHelper::AwardEclipsePower(GetSpellInfo()->GetEffect(EFFECT_1).CalcValue(GetCaster()), GetCaster(), true, true);
        }

        void Register() override
        {
            OnEffectLaunchTarget += SpellEffectFn(spell_dru_starsurge::HandleEclipsePower, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

    // 48517 - Eclipse (Solar)
    class spell_dru_eclipse_solar : public AuraScript
    {
        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            return ValidateSpellInfo(
                {
                    SPELL_DRUID_ECLIPSE_SOLAR_OVERRIDE_ACTION_BAR,
                    SPELL_DRUID_SUNFIRE,
                    SPELL_DRUID_ECLIPSE_MARKER_0,
                    SPELL_DRUID_ECLIPSE_MARKER_1,
                });
        }

        void AfterApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
        {
            GetTarget()->CastSpell(nullptr, SPELL_DRUID_ECLIPSE_SOLAR_OVERRIDE_ACTION_BAR, CastSpellExtraArgs(aurEff).AddSpellBP0(SPELL_DRUID_SUNFIRE));

            GetTarget()->RemoveAurasDueToSpell(SPELL_DRUID_ECLIPSE_MARKER_0, GetCasterGUID());
            GetTarget()->CastSpell(nullptr, SPELL_DRUID_ECLIPSE_MARKER_1, aurEff);
        }

        void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            GetTarget()->RemoveAurasDueToSpell(SPELL_DRUID_ECLIPSE_SOLAR_OVERRIDE_ACTION_BAR, GetCasterGUID());
        }

        void Register() override
        {
            AfterEffectApply += AuraEffectApplyFn(spell_dru_eclipse_solar::AfterApply, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
            AfterEffectRemove += AuraEffectApplyFn(spell_dru_eclipse_solar::AfterRemove, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
        }
    };

    // 48518 - Eclipse (Lunar)
    class spell_dru_eclipse_lunar : public AuraScript
    {
        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            return ValidateSpellInfo(
                {
                    SPELL_DRUID_ECLIPSE_MARKER_0,
                    SPELL_DRUID_ECLIPSE_MARKER_1,
                });
        }

        void AfterApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
        {
            GetTarget()->RemoveAurasDueToSpell(SPELL_DRUID_ECLIPSE_MARKER_1, GetCasterGUID());
            GetTarget()->CastSpell(nullptr, SPELL_DRUID_ECLIPSE_MARKER_0, aurEff);
        }

        void Register() override
        {
            AfterEffectApply += AuraEffectApplyFn(spell_dru_eclipse_lunar::AfterApply, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
        }
    };

    // 79577 - Eclipse Mastery Driver Passive
    class spell_dru_eclipse_mastery_driver_passive : public AuraScript
    {
        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            return ValidateSpellInfo(
                {
                    SPELL_DRUID_ECLIPSE_MARKER_0,
                    SPELL_DRUID_ECLIPSE_MARKER_1,
                });
        }

        void HandleEclipseRemoval(ProcEventInfo& /*eventInfo*/)
        {
            int32 power = GetTarget()->GetPower(POWER_BALANCE);

            if (power <= 0)
                GetTarget()->RemoveAurasDueToSpell(SPELL_DRUID_ECLIPSE_SOLAR, GetCasterGUID());
            else if (power >= 0)
                GetTarget()->RemoveAurasDueToSpell(SPELL_DRUID_ECLIPSE_LUNAR, GetCasterGUID());
        }

        void Register() override
        {
            AfterProc += AuraProcFn(spell_dru_eclipse_mastery_driver_passive::HandleEclipseRemoval);
        }
    };

    // 40121 - Swift Flight Form (Passive)
    class spell_dru_swift_flight_form_passive : public AuraScript
    {
        bool Load() override
        {
            return GetCaster()->GetTypeId() == TYPEID_PLAYER;
        }

        void CalculateAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool & /*canBeRecalculated*/)
        {
            if (Unit* caster = GetCaster())
                if (Player* player = caster->ToPlayer())
                    if (player->GetSkillValue(SKILL_RIDING) >= 375)
                        amount = 310;
        }

        void Register() override
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dru_swift_flight_form_passive::CalculateAmount, EFFECT_1, SPELL_AURA_MOD_INCREASE_FLIGHT_SPEED);
        }
    };

    // 77495 - Harmony
    class spell_dru_harmony : public AuraScript
    {
        PrepareAuraScript(spell_dru_harmony);

        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            return ValidateSpellInfo({ SPELL_DRUID_HARMONY_TRIGGERED });
        }

        void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
        {
            eventInfo.GetActor()->CastSpell(nullptr, SPELL_DRUID_HARMONY_TRIGGERED, CastSpellExtraArgs(aurEff).AddSpellBP0(aurEff->GetAmount()));
        }

        void Register() override
        {
            AfterEffectProc += AuraEffectProcFn(spell_dru_harmony::HandleProc, EFFECT_0, SPELL_AURA_ADD_PCT_MODIFIER);
        }
    };

    // 18562 - Swiftmend
    class spell_dru_swiftmend : public SpellScript
    {
        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            return ValidateSpellInfo({ SPELL_DRUID_REGROWTH, SPELL_DRUID_REJUVENATION });
        }

        void HandleHoTRemoval(SpellEffIndex /*effIndex*/)
        {
            // Glyph of Swiftmend prevents the consumption of Heal over Time effects
            if (GetCaster()->HasAura(SPELL_DRUID_GLYPH_OF_SWIFTMEND))
                return;

            Aura* rejuvenation = GetHitUnit()->GetAura(SPELL_DRUID_REJUVENATION, GetCaster()->GetGUID());
            Aura* regrowth = GetHitUnit()->GetAura(SPELL_DRUID_REGROWTH, GetCaster()->GetGUID());
            if (!rejuvenation && !regrowth)
                return;

            if (rejuvenation && !regrowth)
            {
                rejuvenation->Remove();
                return;
            }

            if (!rejuvenation && regrowth)
            {
                regrowth->Remove();
                return;
            }

            // If both heal over time effects are active on the target we prioritize the one that got applied first
            if (rejuvenation->GetApplyTime() < regrowth->GetApplyTime())
                rejuvenation->Remove();
            else
                regrowth->Remove();
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_dru_swiftmend::HandleHoTRemoval, EFFECT_0, SPELL_EFFECT_HEAL);
        }
    };
}

void AddSC_druid_spell_scripts()
{
    using namespace Scripts::Spells::Druid;
    RegisterSpellScript(spell_dru_wrath);
    RegisterSpellScript(spell_dru_starfire);
    RegisterSpellScript(spell_dru_starsurge);
    RegisterSpellScript(spell_dru_swiftmend);
    RegisterSpellScript(spell_dru_eclipse_solar);
    RegisterSpellScript(spell_dru_eclipse_lunar);
    RegisterSpellScript(spell_dru_eclipse_mastery_driver_passive);
    RegisterSpellScript(spell_dru_harmony);
    RegisterSpellScript(spell_dru_swift_flight_form_passive);
}

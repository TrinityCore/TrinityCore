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
 * Scripts for spells with SPELLFAMILY_PRIEST and SPELLFAMILY_GENERIC spells used by priest players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_pri_".
 */

#include "CommonHelpers.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "Unit.h"

namespace Scripts::Spells::Priest
{
    enum PriestSpells
    {
        SPELL_PRIEST_ECHO_OF_LIGHT_TRIGGERED            = 77489,
        SPELL_PRIEST_EMPOWERED_SHADOW                   = 95799,
        SPELL_PRIEST_IMPROVED_POWER_WORD_SHIELD_R1      = 14748,
        SPELL_PRIEST_GLYPH_OF_POWER_WORLD_SHIELD        = 55672,
        SPELL_PRIEST_GLYPH_OF_POWER_WORLD_SHIELD_HEAL   = 56160,
        SPELL_PRIEST_PENANCE_PERIODIC_DAMAGE            = 47758,
        SPELL_PRIEST_PENANCE_PERIODIC_HEAL              = 47757,
        SPELL_PRIEST_SHADOW_ORB_STACK_MARKER            = 93683,
        SPELL_PRIEST_SHIELD_DISCIPLINE                  = 77484,
        SPELL_PRIEST_SPIRITUAL_HEALING                  = 87336,
        SPELL_PRIEST_TWIN_DISCIPLINES_R1                = 47586,
        SPELL_PRIEST_WEAKENED_SOUL                      = 6788,
    };

    // 77485 - Echo of Light
    class spell_pri_echo_of_light : public AuraScript
    {
        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            return ValidateSpellInfo({ SPELL_PRIEST_ECHO_OF_LIGHT_TRIGGERED }) &&
                ValidateSpellEffect({{ SPELL_PRIEST_ECHO_OF_LIGHT_TRIGGERED, EFFECT_0 }});
        }

        bool Load() override
        {
            _tickCount = sSpellMgr->AssertSpellInfo(SPELL_PRIEST_ECHO_OF_LIGHT_TRIGGERED, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount();
            return _tickCount > 0;
        }

        bool CheckProc(ProcEventInfo& eventInfo)
        {
            return eventInfo.GetHealInfo() && eventInfo.GetActionTarget();
        }

        void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
        {
            SpellEffectValue healAmount = CalculatePct(eventInfo.GetHealInfo()->GetHeal() / _tickCount, aurEff->GetAmount());
            eventInfo.GetActor()->CastSpell(eventInfo.GetActionTarget(), SPELL_PRIEST_ECHO_OF_LIGHT_TRIGGERED, CastSpellExtraArgs(aurEff).AddSpellBP0(healAmount));
        }

        void Register() override
        {
            DoCheckProc += AuraCheckProcFn(spell_pri_echo_of_light::CheckProc);
            AfterEffectProc += AuraEffectProcFn(spell_pri_echo_of_light::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    private:
        uint32 _tickCount = 0;
    };

    // 77486 - Shadow Orb Power
    class spell_pri_shadow_orb_power : public AuraScript
    {
        bool Load() override
        {
            return GetCaster()->IsPlayer();
        }

        bool CheckProc(ProcEventInfo& eventInfo)
        {
            if (Player* player = eventInfo.GetActor()->ToPlayer())
            {
                // Shadow Orbs are only available for Shadow Priests
                if (!player->GetPrimaryTalentTree() || Trinity::Helpers::Entity::GetPlayerSpecialization(player) != SPEC_PRIEST_SHADOW)
                    return false;

                return true;
            }

            return false;
        }

        void Register() override
        {
            DoCheckProc += AuraCheckProcFn(spell_pri_shadow_orb_power::CheckProc);
        }
    };

    // 77487 - Shadow Orb
    class spell_pri_shadow_orb : public AuraScript
    {
        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            return ValidateSpellInfo(
            {
                SPELL_PRIEST_EMPOWERED_SHADOW,
                SPELL_PRIEST_SHADOW_ORB_STACK_MARKER
            });
        }

        void HandleEffectApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
        {
            if (GetStackAmount() == GetSpellInfo()->StackAmount)
                GetTarget()->CastSpell(nullptr, SPELL_PRIEST_SHADOW_ORB_STACK_MARKER, CastSpellExtraArgs(aurEff));
        }

        void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            GetTarget()->RemoveAurasDueToSpell(SPELL_PRIEST_SHADOW_ORB_STACK_MARKER);
        }

        void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
        {
            SpellEffectValue pctBonus = 10;
            if (AuraEffect const* masteryBonus = eventInfo.GetActor()->GetAuraEffect(SPELL_AURA_PROC_TRIGGER_SPELL, SPELLFAMILY_PRIEST, flag128(0, 0, 0x00100000)))
                pctBonus += masteryBonus->GetAmount();

            pctBonus *= aurEff->GetBase()->GetStackAmount();

            eventInfo.GetActor()->CastSpell(nullptr, SPELL_PRIEST_EMPOWERED_SHADOW, CastSpellExtraArgs(aurEff)
                .AddSpellMod(SPELLVALUE_BASE_POINT0, pctBonus)
                .AddSpellMod(SPELLVALUE_BASE_POINT1, pctBonus));
        }

        void Register() override
        {
            AfterEffectApply += AuraEffectApplyFn(spell_pri_shadow_orb::HandleEffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            AfterEffectRemove += AuraEffectRemoveFn(spell_pri_shadow_orb::HandleEffectRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            AfterEffectProc += AuraEffectProcFn(spell_pri_shadow_orb::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

    // 17 - Power Word: Shield
    class spell_pri_power_word_shield : public AuraScript
    {
        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            return ValidateSpellInfo(
                {
                    SPELL_PRIEST_SHIELD_DISCIPLINE,
                    SPELL_PRIEST_IMPROVED_POWER_WORD_SHIELD_R1,
                    SPELL_PRIEST_TWIN_DISCIPLINES_R1,
                    SPELL_PRIEST_SPIRITUAL_HEALING,
                    SPELL_PRIEST_WEAKENED_SOUL,
                    SPELL_PRIEST_GLYPH_OF_POWER_WORLD_SHIELD,
                    SPELL_PRIEST_GLYPH_OF_POWER_WORLD_SHIELD_HEAL
                });
        }

        // $shield=${((($SP*0.87)+$m1)*$<mastery>*$<spirit>*$<twin3>*$<ipws2>)}
        void CalcAbsorbAmount(AuraEffect const* /*aurEff*/, SpellEffectValue& amount, bool& /*canBeRecalculated*/)
        {
            Unit* caster = GetCaster();
            if (!caster)
                return;

            // Spellpower bonus
             amount += caster->SpellBaseDamageBonusDone(GetSpellInfo()->GetSchoolMask()) * 0.87;

            // Mastery bonus
            if (AuraEffect const* masteryEffect = caster->GetAuraEffect(SPELL_PRIEST_SHIELD_DISCIPLINE, EFFECT_0, GetCasterGUID()))
                AddPct(amount, masteryEffect->GetAmount());

            // Spiritual Healing passive bonus
            if (AuraEffect const* bonusEffect = caster->GetAuraEffect(SPELL_PRIEST_SPIRITUAL_HEALING, EFFECT_0, GetCasterGUID()))
                AddPct(amount, bonusEffect->GetAmount());

            // Twin Discipline
            if (AuraEffect const* bonusEffect = caster->GetAuraEffectOfRankedSpell(SPELL_PRIEST_TWIN_DISCIPLINES_R1, EFFECT_1, GetCasterGUID()))
                AddPct(amount, bonusEffect->GetAmount());

            // Improved Power Word: Shield bonus
            if (AuraEffect const* bonusEffect = caster->GetAuraEffectOfRankedSpell(SPELL_PRIEST_IMPROVED_POWER_WORD_SHIELD_R1, EFFECT_0, GetCasterGUID()))
                AddPct(amount, bonusEffect->GetAmount());
        }

        void AfterApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
        {
            if (Unit* caster = GetCaster())
            {
                caster->CastSpell(GetTarget(), SPELL_PRIEST_WEAKENED_SOUL, aurEff);

                // The Glyph of Power Word: Shield triggers a heal effect that heals by 20% of the shield amount
                if (AuraEffect const* glyphEffect = caster->GetAuraEffect(SPELL_PRIEST_GLYPH_OF_POWER_WORLD_SHIELD, EFFECT_0, GetCasterGUID()))
                {
                    SpellEffectValue healAmount = CalculatePct(aurEff->GetAmount(), glyphEffect->GetAmount());
                    caster->CastSpell(GetTarget(), SPELL_PRIEST_GLYPH_OF_POWER_WORLD_SHIELD_HEAL, CastSpellExtraArgs(glyphEffect).AddSpellBP0(healAmount));
                }
            }
        }

        void Register() override
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_pri_power_word_shield::CalcAbsorbAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
            AfterEffectApply += AuraEffectApplyFn(spell_pri_power_word_shield::AfterApply, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
        }
    };

    // 47540 - Penance
    class spell_pri_penance : public SpellScript
    {
        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            return ValidateSpellInfo({ SPELL_PRIEST_PENANCE_PERIODIC_DAMAGE, SPELL_PRIEST_PENANCE_PERIODIC_HEAL });
        }

        SpellCastResult CheckCast()
        {
            Unit* caster = GetCaster();
            Unit* target = GetExplTargetUnit();
            if (!target)
                return SPELL_FAILED_BAD_TARGETS;

            if (caster->IsValidAttackTarget(target, sSpellMgr->AssertSpellInfo(SPELL_PRIEST_PENANCE_PERIODIC_DAMAGE, DIFFICULTY_NONE)))
            {
                if (!caster->isInFront(target))
                    return SPELL_FAILED_UNIT_NOT_INFRONT;

                return SPELL_CAST_OK;
            }

            if (caster->IsValidAssistTarget(target, sSpellMgr->AssertSpellInfo(SPELL_PRIEST_PENANCE_PERIODIC_HEAL, DIFFICULTY_NONE)))
            {
                _healTarget = true;
                return SPELL_CAST_OK;
            }

            return SPELL_FAILED_BAD_TARGETS;
        }

        void HandleDummy(SpellEffIndex /*effIndex*/)
        {
            if (_healTarget)
                GetCaster()->CastSpell(GetHitUnit(), SPELL_PRIEST_PENANCE_PERIODIC_HEAL, CastSpellExtraArgs(GetSpell()));
            else
                GetCaster()->CastSpell(GetHitUnit(), SPELL_PRIEST_PENANCE_PERIODIC_DAMAGE, CastSpellExtraArgs(GetSpell()));
        }

        void Register() override
        {
            OnCheckCast += SpellCheckCastFn(spell_pri_penance::CheckCast);
            OnEffectHitTarget += SpellEffectFn(spell_pri_penance::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }

    private:
        bool _healTarget = false;
    };
}

void AddSC_priest_spell_scripts()
{
    using namespace Scripts::Spells::Priest;
    RegisterSpellScript(spell_pri_echo_of_light);
    RegisterSpellScript(spell_pri_penance);
    RegisterSpellScript(spell_pri_power_word_shield);
    RegisterSpellScript(spell_pri_shadow_orb);
    RegisterSpellScript(spell_pri_shadow_orb_power);
}

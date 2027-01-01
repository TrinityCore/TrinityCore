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

#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "Containers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "de_other_side.h"

namespace Scripts::Shadowlands::DeOtherSide::DealerXyexa
{
namespace Spells
{
    static constexpr uint32 ExplosiveContrivanceEnergyBar            = 323815;
    static constexpr uint32 DealerGexaPlayerTester                   = 324007;
    static constexpr uint32 DisplacementTrapSelector                 = 319619;
    static constexpr uint32 DisplacementTrapMissile                  = 319627;
    static constexpr uint32 DisplacementTrapVisual                   = 320183;
    static constexpr uint32 DisplacementTrapAreaTrigger              = 319636;
    static constexpr uint32 DisplacementTrapCharge                   = 334199;
    static constexpr uint32 DisplacedBlastwaveSelector               = 324090;
    static constexpr uint32 DisplacedBlastwaveSummonFront            = 320326;
    static constexpr uint32 DisplacedBlastwaveSummon                 = 320327;
    static constexpr uint32 ExplosiveContrivanceAreaTrigger          = 320230;
    static constexpr uint32 ExplosiveContrivanceDamage               = 320232;
    static constexpr uint32 LocalizedExplosiveContrivance            = 321948;
    static constexpr uint32 LocalizedExplosiveContrivanceDamage      = 342961;
    static constexpr uint32 LocalizedExplosiveContrivanceAreaTrigger = 342962;
    static constexpr uint32 ContrivanceProtection                    = 345518;
    static constexpr uint32 ArcaneLightning                          = 323687;
    static constexpr uint32 ArcaneLightningAllySelector              = 323722;
    static constexpr uint32 ArcaneLightningAllyLightning             = 323688;
    static constexpr uint32 ArcaneLightningPeriodicMarker            = 323690;
    static constexpr uint32 ArcaneLightningDamage                    = 323732;
    static constexpr uint32 ArcaneVulnerability                      = 323692;
}

namespace Texts
{
    static constexpr uint8 Aggro                       = 0;
    static constexpr uint8 DisplacementTrap            = 1;
    static constexpr uint8 DisplacedBlastwave          = 2;
    static constexpr uint8 LocalizedExplosive          = 3;
    static constexpr uint8 LocalizedExplosiveWarning   = 4;
    static constexpr uint8 ExplosiveContrivanceWarning = 5;
    static constexpr uint8 ExplosiveContrivance        = 6;
    static constexpr uint8 Death                       = 7;
    static constexpr uint8 Wipe                        = 8;
    static constexpr uint8 Slay                        = 9;
}

namespace Events
{
    static constexpr uint8 DisplacementTrap   = 1;
    static constexpr uint8 DisplacedBlastwave = 2;
    static constexpr uint8 CheckEnergy        = 3;
    static constexpr uint8 LocalizedExplosive = 4;
    static constexpr uint8 ArcaneLightning    = 5;
}

// 164450 - Dealer Xy'exa
struct boss_dealer_xyexa : public BossAI
{
    boss_dealer_xyexa(Creature* creature) : BossAI(creature, DATA_DEALER_XYEXA) { }

    void JustAppeared() override
    {
        me->SetPower(me->GetPowerType(), 0);
    }

    void RemoveArcaneLightning()
    {
        instance->DoRemoveAurasDueToSpellOnPlayers(Spells::ArcaneLightning);
        instance->DoRemoveAurasDueToSpellOnPlayers(Spells::ArcaneLightningPeriodicMarker);
        instance->DoRemoveAurasDueToSpellOnPlayers(Spells::ArcaneLightningAllySelector);
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(Texts::Death);
        _JustDied();
        me->RemoveAllAreaTriggers();
        RemoveArcaneLightning();
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        switch (spell->Id)
        {
            case Spells::DisplacementTrapSelector:
                Talk(Texts::DisplacementTrap);
                break;
            case Spells::DisplacedBlastwaveSelector:
                Talk(Texts::DisplacedBlastwave);
                break;
            case Spells::ExplosiveContrivanceAreaTrigger:
            case Spells::LocalizedExplosiveContrivanceAreaTrigger:
                for (AreaTrigger* displacementTraps : me->GetAreaTriggers(Spells::DisplacementTrapAreaTrigger))
                    displacementTraps->Remove();
                break;
            default:
                break;
        }
    }

    void OnSpellStart(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == Spells::ExplosiveContrivanceAreaTrigger)
        {
            Talk(Texts::ExplosiveContrivance);
            Talk(Texts::ExplosiveContrivanceWarning);
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(Texts::Wipe);
        _EnterEvadeMode();
        _DespawnAtEvade();
        me->RemoveAllAreaTriggers();
        RemoveArcaneLightning();
    }

    void KilledUnit(Unit* victim) override
    {
        if (!victim->IsPlayer())
            return;

        Talk(Texts::Slay);
    }

    void SpellHitTarget(WorldObject* target, SpellInfo const* spellInfo) override
    {
        switch (spellInfo->Id)
        {
            case Spells::LocalizedExplosiveContrivance:
            {
                Talk(Texts::LocalizedExplosiveWarning, target);
                Talk(Texts::LocalizedExplosive);
                break;
            }
            case Spells::ArcaneLightningDamage:
                me->CastSpell(target, Spells::ArcaneLightning, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                break;
            default:
                break;
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(Texts::Aggro);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);

        DoCastSelf(Spells::ExplosiveContrivanceEnergyBar);
        DoCastSelf(Spells::DealerGexaPlayerTester);

        events.ScheduleEvent(Events::DisplacementTrap, 4500ms);
        events.ScheduleEvent(Events::DisplacedBlastwave, 9400ms);
        events.ScheduleEvent(Events::LocalizedExplosive, 14300ms);
        events.ScheduleEvent(Events::CheckEnergy, 1s);

        if (IsMythic() || IsMythicPlus())
            events.ScheduleEvent(Events::ArcaneLightning, 7200ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case Events::DisplacementTrap:
                {
                    DoCastSelf(Spells::DisplacementTrapSelector);
                    events.Repeat(17s);
                    break;
                }
                case Events::DisplacedBlastwave:
                {
                    DoCastSelf(Spells::DisplacedBlastwaveSelector);
                    events.Repeat(17s);
                    break;
                }
                case Events::LocalizedExplosive:
                {
                    Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true, false);
                    if (!target)
                        target = me->GetVictim();
                    DoCast(target, Spells::LocalizedExplosiveContrivance);
                    events.Repeat(35100ms);
                    break;
                }
                case Events::ArcaneLightning:
                {
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, NonTankTargetSelector(me)))
                        DoCast(target, Spells::ArcaneLightning);
                    else
                        events.Repeat(500ms);
                    break;
                }
                case Events::CheckEnergy:
                {
                    if (me->GetPower(me->GetPowerType()) >= 100)
                        DoCastSelf(Spells::ExplosiveContrivanceAreaTrigger);
                    events.Repeat(500ms);
                    break;
                }
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }
    }
};

// 323815 Explosive Contrivance Energy Bar
class spell_dealer_xyexa_explosive_contrivance_energy_bar : public AuraScript
{
    static constexpr std::array<uint8, 31> XyexaEnergizeCycle = { 3, 3, 4, 3, 3, 4, 3, 3, 3, 4, 3, 4, 3, 3, 4, 3, 3, 4, 3, 3, 4, 3, 3, 4, 3, 3, 3, 4, 3, 3, 4 };

    void PeriodicTick(AuraEffect const* aurEff) const
    {
        uint8 cycleIdx = (aurEff->GetTickNumber() - 1) % XyexaEnergizeCycle.size();
        GetTarget()->ModifyPower(POWER_ENERGY, XyexaEnergizeCycle[cycleIdx]);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dealer_xyexa_explosive_contrivance_energy_bar::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 319619 - Displacement Trap
class spell_dealer_xyexa_displacement_trap_selector : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::DisplacementTrapMissile });
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        caster->m_Events.AddEventAtOffset([caster, targetGuid = GetHitUnit()->GetGUID()]
        {
            if (!caster->IsInCombat())
                return;

            if (Unit* target = ObjectAccessor::GetUnit(*caster, targetGuid))
                caster->CastSpell(target, Spells::DisplacementTrapMissile, CastSpellExtraArgsInit{
                    .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR
                });
        }, 340ms);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dealer_xyexa_displacement_trap_selector::HandleHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 334199 - Displacement Trap
class spell_dealer_xyexa_displacement_trap_charge : public SpellScript
{
    static constexpr Position JumpOffset = { 0.0f, 0.1f, 25.0f };

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::ContrivanceProtection });
    }

    static void SetDestTarget(SpellScript const&, SpellDestination& dest)
    {
        dest.RelocateOffset(JumpOffset);
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), Spells::ContrivanceProtection, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_dealer_xyexa_displacement_trap_charge::SetDestTarget, EFFECT_8, TARGET_DEST_CASTER);
        OnEffectHitTarget += SpellEffectFn(spell_dealer_xyexa_displacement_trap_charge::HandleHitTarget, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
    }
};

// 320183 - Displacement Trap
class spell_dealer_xyexa_displacement_trap_visual : public SpellScript
{
    static constexpr Position JumpOffset = { 0.0f, 0.0f, 28.0f };

    static void SetDestTarget(SpellScript const&, SpellDestination& dest)
    {
        dest.RelocateOffset(JumpOffset);
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_dealer_xyexa_displacement_trap_visual::SetDestTarget, EFFECT_0, TARGET_DEST_CASTER);
    }
};

// 324090 - Displaced Blastwave
class spell_dealer_xyexa_displaced_blastwave_selector : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::DisplacedBlastwaveSummonFront });
    }

    void HandleHit(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetCaster()->GetPosition(), Spells::DisplacedBlastwaveSummonFront, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_dealer_xyexa_displaced_blastwave_selector::HandleHit, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 320326 - Displaced Blastwave
class spell_dealer_xyexa_displaced_blastwave_summon : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::DisplacedBlastwaveSummon });
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        Unit* target = GetHitUnit();
        target->CastSpell(target, Spells::DisplacedBlastwaveSummon, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dealer_xyexa_displaced_blastwave_summon::HandleHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 321948 - Localized Explosive Contrivance
class spell_dealer_xyexa_localized_explosive_contrivance : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        Unit* explTarget = GetExplTargetUnit();
        targets.remove_if([explTarget](WorldObject const* target)
        {
            return target != explTarget;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_dealer_xyexa_localized_explosive_contrivance::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

class spell_dealer_xyexa_localized_explosive_contrivance_aura : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::LocalizedExplosiveContrivanceAreaTrigger });
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        if (Unit* caster = GetCaster())
            caster->CastSpell(GetTarget(), Spells::LocalizedExplosiveContrivanceAreaTrigger, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dealer_xyexa_localized_explosive_contrivance_aura::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 323687 - Arcane Lightning
class spell_dealer_xyexa_arcane_lightning : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::ArcaneVulnerability, Spells::ArcaneLightningDamage, Spells::ArcaneLightningAllyLightning, Spells::ArcaneLightningPeriodicMarker, Spells::ArcaneLightningAllySelector });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/) const
    {
        Unit* target = GetTarget();
        target->CastSpell(target, Spells::ArcaneVulnerability, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* caster = GetCaster();
        if (!caster || !caster->IsAlive() || !caster->IsInCombat())
            return;

        Unit* target = GetTarget();
        Player* marked = nullptr;
        std::vector<Player*> targets;
        for (MapReference const& ref : target->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || player == target->ToPlayer() || !player->IsAlive())
                continue;

            if (player->HasAura(Spells::ArcaneLightningAllySelector))
            {
                marked = player;
                break;
            }

            targets.push_back(player);
        }

        if (!marked && !targets.empty())
            marked = Trinity::Containers::SelectRandomContainerElement(targets);

        if (!marked)
            return;

        caster->CastSpell(marked, Spells::ArcaneLightningDamage, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
        target->CastSpell(marked, Spells::ArcaneLightningAllyLightning, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
        target->CastSpell(marked, Spells::ArcaneLightningPeriodicMarker, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dealer_xyexa_arcane_lightning::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
        AfterEffectRemove += AuraEffectRemoveFn(spell_dealer_xyexa_arcane_lightning::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 323688 - Arcane Lightning
class spell_dealer_xyexa_arcane_lightning_remove_marker : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::ArcaneLightningAllySelector });
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        GetHitUnit()->RemoveAurasDueToSpell(Spells::ArcaneLightningAllySelector);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dealer_xyexa_arcane_lightning_remove_marker::HandleHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 323690 - Arcane Lightning
class spell_dealer_xyexa_arcane_lightning_ally_periodic_marker : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::ArcaneLightningAllySelector });
    }

    void PeriodicTick(AuraEffect const* /*aurEff*/) const
    {
        Unit* target = GetTarget();
        target->CastSpell(target, Spells::ArcaneLightningAllySelector, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dealer_xyexa_arcane_lightning_ally_periodic_marker::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 323722 - Arcane Lightning
class spell_dealer_xyexa_arcane_lightning_ally_selector : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        targets.remove_if([](WorldObject* target) -> bool
        {
            Unit* unit = target->ToUnit();
            if (!unit)
                return true;

            return (!unit->IsPlayer());
        });

        auto closestTargetItr = std::ranges::min_element(targets, std::ranges::less(), [caster = GetCaster()](WorldObject const* obj)
        {
            return caster->GetExactDist2dSq(obj->GetPosition());
        });

        if (closestTargetItr == targets.end())
            return;

        WorldObject* closestTarget = *closestTargetItr;
        targets.clear();
        targets.push_back(closestTarget);
    }

    void HandleAfterHit() const
    {
        Unit* caster = GetCaster();
        Unit* newTarget = GetHitUnit();
        if (!caster || !newTarget)
            return;

        uint32 const auraId = GetSpellInfo()->Id;
        ObjectGuid const casterGuid = caster->GetGUID();

        for (MapReference const& ref : caster->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || player == newTarget)
                continue;

            if (player->HasAura(auraId, casterGuid))
                player->RemoveAurasDueToSpell(auraId, casterGuid);
        }
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_dealer_xyexa_arcane_lightning_ally_selector::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ALLY);
        AfterHit += SpellHitFn(spell_dealer_xyexa_arcane_lightning_ally_selector::HandleAfterHit);
    }
};

// 319636 - Displacement Trap
struct at_dealer_xyexa_displacement_trap : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    static constexpr uint32 ArmingTimeMs = 1600;

    void OnUpdate(uint32 /*diff*/) override
    {
        if (_trapArmed || at->GetTimeSinceCreated() < ArmingTimeMs)
            return;

        _trapArmed = true;

        for (ObjectGuid const& guid : at->GetInsideUnits())
            if (Unit* unit = ObjectAccessor::GetUnit(*at, guid))
                TrapUnit(unit);
    }

    void OnUnitEnter(Unit* unit) override
    {
        if (_trapArmed)
            TrapUnit(unit);
    }

    void TrapUnit(Unit* unit)
    {
        if (!unit->IsPlayer())
            return;

        unit->CastSpell(unit, Spells::DisplacementTrapVisual, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
        unit->m_Events.AddEventAtOffset([unit]
        {
            if (unit->IsAlive())
                unit->CastSpell(unit, Spells::DisplacementTrapCharge, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
        }, 160ms);
        at->Remove();
    }

private:
    bool _trapArmed = false;
};

// 320230 - Explosive Contrivance
struct at_dealer_xyexa_explosive_contrivance : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Unit* caster = at->GetCaster();
        if (!caster)
            return;

        if (!unit->IsPlayer() || unit->HasAura(Spells::ContrivanceProtection))
            return;

        caster->CastSpell(unit, Spells::ExplosiveContrivanceDamage, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }
};

// 342962 - Localized Explosive Contrivance
struct at_dealer_xyexa_localized_explosive_contrivance : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Unit* caster = at->GetCaster();
        if (!caster)
            return;

        if (!unit->IsPlayer() || unit->HasAura(Spells::ContrivanceProtection))
            return;

        caster->CastSpell(unit, Spells::LocalizedExplosiveContrivanceDamage, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }
};
}

void AddSC_boss_dealer_xyexa()
{
    using namespace Scripts::Shadowlands::DeOtherSide::DealerXyexa;

    RegisterDeOtherSideCreatureAI(boss_dealer_xyexa);

    RegisterSpellScript(spell_dealer_xyexa_explosive_contrivance_energy_bar);
    RegisterSpellScript(spell_dealer_xyexa_displacement_trap_selector);
    RegisterSpellScript(spell_dealer_xyexa_displacement_trap_charge);
    RegisterSpellScript(spell_dealer_xyexa_displacement_trap_visual);
    RegisterSpellScript(spell_dealer_xyexa_displaced_blastwave_selector);
    RegisterSpellScript(spell_dealer_xyexa_displaced_blastwave_summon);
    RegisterSpellAndAuraScriptPair(spell_dealer_xyexa_localized_explosive_contrivance, spell_dealer_xyexa_localized_explosive_contrivance_aura);
    RegisterSpellScript(spell_dealer_xyexa_arcane_lightning);
    RegisterSpellScript(spell_dealer_xyexa_arcane_lightning_remove_marker);
    RegisterSpellScript(spell_dealer_xyexa_arcane_lightning_ally_periodic_marker);
    RegisterSpellScript(spell_dealer_xyexa_arcane_lightning_ally_selector);

    RegisterAreaTriggerAI(at_dealer_xyexa_displacement_trap);
    RegisterAreaTriggerAI(at_dealer_xyexa_explosive_contrivance);
    RegisterAreaTriggerAI(at_dealer_xyexa_localized_explosive_contrivance);
}

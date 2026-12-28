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
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "PathGenerator.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "blackrock_foundry.h"
#include <algorithm>
#include <array>
#include <span>

namespace Scripts::Draenor::BlackrockFoundry::Gruul
{
namespace Spells
{
    static constexpr uint32 ZeroEnergyZeroRegen  = 72242;
    static constexpr uint32 RageRegeneration     = 155534;
    static constexpr uint32 InfernoSlice         = 155080;
    static constexpr uint32 InfernoStrike        = 162322;
    static constexpr uint32 CaveIn               = 173195;
    static constexpr uint32 CaveInAreaTrigger    = 173191;
    static constexpr uint32 CaveInDamage         = 173192;
    static constexpr uint32 GronnsRage           = 155097;  // Looks like a leftover, it does nothing
    static constexpr uint32 Flare                = 165303;
    static constexpr uint32 FlareAreaTrigger     = 165302;
    static constexpr uint32 FlareDamage          = 165298;
    static constexpr uint32 FlareVisual          = 165299;
    static constexpr uint32 OverheadSmash        = 155299;
    static constexpr uint32 OverheadSmashRampage = 158631;
    static constexpr uint32 OverheadSmashCone    = 155301;
    static constexpr uint32 OverheadSmashDamage  = 173190;
    static constexpr uint32 OverheadSmashPing    = 173361;
    static constexpr uint32 DestructiveRampage   = 155539;
    static constexpr uint32 PetrifyingSlamArea   = 155326;
    static constexpr uint32 PetrifyingSlamDummy  = 155798;
    static constexpr uint32 Petrify              = 155330;
    static constexpr uint32 ShatteringRoar       = 158866;
    static constexpr uint32 Petrified            = 155506;
    static constexpr uint32 Berserk              = 26662;
    // static constexpr uint32 DummyNuke            = 172499;  // Unk purpose, appears during destructive rampage
}

namespace Texts
{
    static constexpr uint8 Aggro                     = 0;
    static constexpr uint8 PetrifyingSlam            = 1;
    static constexpr uint8 Slay                      = 2;
    static constexpr uint8 DestructiveRampage        = 3;
    static constexpr uint8 DestructiveRampageWarning = 4;
    static constexpr uint8 DestructiveRampageEnds    = 5;
    static constexpr uint8 Death                     = 6;
}

namespace Events
{
    static constexpr uint8 PetrifyingSlam        = 1;
    static constexpr uint8 OverheadSmash         = 2;
    static constexpr uint8 CheckEnergy           = 3;
    static constexpr uint8 DestructiveRampage    = 4;
    static constexpr uint8 ShatteringRoar        = 5;
    static constexpr uint8 Berserk               = 6;
    static constexpr uint8 CaveIn                = 7;
    static constexpr uint8 Flare                 = 8;
    static constexpr uint8 OverheadSmashRampage  = 9;
}

namespace Misc
{
    static constexpr uint8 PhaseCombat = 1;
    static constexpr uint8 PointRampage = 0;
    static constexpr uint32 CaveIn = 86596;
}

// 76877 - Gruul
struct boss_gruul_brf : public BossAI
{
    boss_gruul_brf(Creature* creature) : BossAI(creature, DATA_GRUUL_BRF) { }

    void JustAppeared() override
    {
        me->SetPower(me->GetPowerType(), 0);
    }

    void RemoveAreaTriggers()
    {
        std::vector<Creature*> caveInCreatures;
        me->GetCreatureListWithEntryInGrid(caveInCreatures, Misc::CaveIn, 200.0f);

        for (Creature* caveInCreature : caveInCreatures)
            caveInCreature->RemoveAurasDueToSpell(Spells::CaveInAreaTrigger);
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        RemoveAreaTriggers();
        Talk(Texts::Death);
        _JustDied();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        RemoveAreaTriggers();
        _EnterEvadeMode();
        _DespawnAtEvade();
    }

    void KilledUnit(Unit* victim) override
    {
        if (!victim->IsPlayer())
            return;

        Talk(Texts::Slay);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == Spells::PetrifyingSlamArea)
        {
            Talk(Texts::PetrifyingSlam);
            DoCastSelf(Spells::PetrifyingSlamDummy, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
        }
    }

    void SpellHit(WorldObject* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == Spells::DestructiveRampage)
        {
            me->SetPower(me->GetPowerType(), 0);
            Talk(Texts::DestructiveRampage);
            Talk(Texts::DestructiveRampageWarning);
            me->AttackStop();
            me->SetReactState(REACT_PASSIVE);
            me->GetMotionMaster()->MovePoint(Misc::PointRampage, me->GetHomePosition());
            events.CancelEventGroup(Misc::PhaseCombat);
        }
    }

    void OnAuraRemoved(AuraApplication const* aurApp) override
    {
        if (aurApp->GetBase()->GetId() != Spells::DestructiveRampage)
            return;

        if (aurApp->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Talk(Texts::DestructiveRampageEnds);
        me->SetControlled(false, UNIT_STATE_ROOT);
        me->SetReactState(REACT_AGGRESSIVE);

        events.ScheduleEvent(Events::PetrifyingSlam, 1min, Misc::PhaseCombat);
        events.ScheduleEvent(Events::CaveIn, 6500ms, Misc::PhaseCombat);
        events.ScheduleEvent(Events::OverheadSmash, 20500ms, Misc::PhaseCombat);
        events.ScheduleEvent(Events::DestructiveRampage, 1min + 49s, Misc::PhaseCombat);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == Misc::PointRampage)
        {
            me->SetControlled(true, UNIT_STATE_ROOT);
            events.ScheduleEvent(Events::OverheadSmashRampage, 3s);
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(Texts::Aggro);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);

        DoCastSelf(Spells::RageRegeneration);
        DoCastSelf(Spells::ZeroEnergyZeroRegen);

        if (IsMythic())
        {
            DoCastSelf(Spells::GronnsRage);
            events.ScheduleEvent(Events::Flare, 11s);
        }

        events.ScheduleEvent(Events::PetrifyingSlam, 1min, Misc::PhaseCombat);
        events.ScheduleEvent(Events::CaveIn, 6500ms, Misc::PhaseCombat);
        events.ScheduleEvent(Events::OverheadSmash, 20500ms, Misc::PhaseCombat);
        events.ScheduleEvent(Events::DestructiveRampage, 1min + 49s, Misc::PhaseCombat);
        events.ScheduleEvent(Events::Berserk, 6min);
        events.ScheduleEvent(Events::CheckEnergy, 1s);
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
                case Events::PetrifyingSlam:
                {
                    DoCast(Spells::PetrifyingSlamArea);
                    events.ScheduleEvent(Events::ShatteringRoar, 8s);
                    events.Repeat(60s);
                    break;
                }
                case Events::Berserk:
                {
                    DoCastSelf(Spells::Berserk);
                    break;
                }
                case Events::CaveIn:
                {
                    DoCast(Spells::CaveIn);
                    events.Repeat(16500ms);
                    break;
                }
                case Events::OverheadSmash:
                {
                    DoCast(Spells::OverheadSmash);
                    events.Repeat(15s);
                    break;
                }
                case Events::OverheadSmashRampage:
                {
                    DoCast(Spells::OverheadSmashRampage);
                    events.Repeat(3s);
                    break;
                }
                case Events::DestructiveRampage:
                {
                    DoCastSelf(Spells::DestructiveRampage);
                    break;
                }
                case Events::Flare:
                {
                    DoCast(Spells::Flare);
                    events.Repeat(11s);
                    break;
                }
                case Events::ShatteringRoar:
                {
                    DoCast(Spells::ShatteringRoar);
                    break;
                }
                case Events::CheckEnergy:
                {
                    if (me->GetPower(me->GetPowerType()) >= 100)
                        DoCastVictim(Spells::InfernoSlice);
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

// 155534 - Rage Regeneration
class spell_gruul_rage_regeneration : public AuraScript
{
    static constexpr std::array<uint8, 29> GruulEnergizeCycle = { 10, 3, 3, 3, 4, 3, 3, 4, 3, 4, 3, 3, 4, 3, 3, 4, 3, 3, 4, 3, 3, 4, 3, 3, 3, 4, 3, 3, 4 };
    static constexpr std::array<uint8, 19> GruulMythicEnergizeCycle = { 10, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5 };

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::InfernoSlice });
    }

    void PeriodicTick(AuraEffect const* aurEff)
    {
        Unit* target = GetTarget();

        if (target->FindCurrentSpellBySpellId(Spells::InfernoSlice))
            return;

        std::span<uint8 const> cycle = GruulEnergizeCycle;
        if (target->GetMap()->IsMythic())
            cycle = GruulMythicEnergizeCycle;

        std::size_t tick = aurEff->GetTickNumber() - 1;
        std::size_t cycleIdx = tick < cycle.size() ? tick : 1 + (tick - cycle.size()) % (cycle.size() - 1);
        target->ModifyPower(target->GetPowerType(), cycle[cycleIdx]);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_gruul_rage_regeneration::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 155080 - Inferno Slice
class spell_gruul_inferno_slice : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::InfernoStrike });
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetExplTargetUnit(), Spells::InfernoStrike, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void HandleAfterCast() const
    {
        Unit* caster = GetCaster();

        if (caster->GetMap()->IsMythic() && GetUnitTargetCountForEffect(EFFECT_0) < 4)
            caster->ModifyPower(caster->GetPowerType(), 50);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gruul_inferno_slice::HandleHitTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        AfterCast += SpellCastFn(spell_gruul_inferno_slice::HandleAfterCast);
    }
};

// 155299 - Overhead Smash
// 158631 - Overhead Smash
class spell_gruul_overhead_smash_selector : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ static_cast<uint32>(spellInfo->GetEffect(EFFECT_0).CalcValueAsInt()) });
    }

    void HandleScript(SpellEffIndex /*effIndex*/) const
    {
        GetHitUnit()->CastSpell(GetHitUnit(), GetEffectValueAsInt(), CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell(),
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gruul_overhead_smash_selector::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 155301 - Overhead Smash
class spell_gruul_overhead_smash_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::OverheadSmashDamage });
    }

    void HandleHit() const
    {
        GetCaster()->CastSpell(GetCaster(), Spells::OverheadSmashDamage, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_gruul_overhead_smash_damage::HandleHit);
    }
};

// 173361 - Overhead Smash Ping
class spell_gruul_overhead_smash_ping : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::OverheadSmashCone });
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();

        target->SetInFront(caster);
        target->SetFacingToObject(caster);

        target->CastSpell(GetHitUnit(), Spells::OverheadSmashCone, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gruul_overhead_smash_ping::HandleHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 173196 - Cave In
class spell_gruul_cave_in_selector : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        targets.sort(Trinity::ObjectDistanceOrderPred(GetCaster()));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_gruul_cave_in_selector::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 155323 - Petrifying Slam
class spell_gruul_petrifying_slam : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::Petrify, Spells::Petrified });
    }

    void HandlePeriodicEffect(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        target->CastSpell(target, Spells::Petrify, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Unit* target = GetTarget();
        target->CastSpell(target, Spells::Petrified, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_gruul_petrifying_slam::HandlePeriodicEffect, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_gruul_petrifying_slam::OnRemove, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 158866 - Shattering Roar
class spell_gruul_shattering_roar : public SpellScript
{
    bool Validate(SpellInfo const* spellInfo) override
    {
        return ValidateSpellInfo({ static_cast<uint32>(spellInfo->GetEffect(EFFECT_0).CalcValueAsInt()) });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit()->GetPosition(), GetEffectValueAsInt(), CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell(),
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gruul_shattering_roar::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 165300 - Flare
class spell_gruul_flare : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::FlareAreaTrigger });
    }

    void HandleAfterCast()
    {
        Creature* caster = GetCaster()->ToCreature();
        if (!caster)
            return;

        float homeOrientation = caster->GetHomePosition().GetOrientation();
        float orientation = Position::NormalizeOrientation(homeOrientation + frand(-0.7f, 0.7f));

        caster->SetFacingTo(orientation);
        caster->SetOrientation(orientation);

        caster->CastSpell(caster, Spells::FlareAreaTrigger, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell(),
        });

        caster->m_Events.AddEventAtOffset([caster, homeOrientation]()
        {
            caster->SetFacingTo(homeOrientation);
        }, 1s);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_gruul_flare::HandleAfterCast);
    }
};

// 173191 - Cave In
struct at_gruul_cave_in : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Unit* caster = at->GetCaster();
        if (!caster)
            return;

        if (!unit->IsPlayer())
            return;

        caster->CastSpell(unit, Spells::CaveInDamage, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void OnUnitExit(Unit* unit, AreaTriggerExitReason /*reason*/) override
    {
        unit->RemoveAurasDueToSpell(Spells::CaveInDamage);
    }
};

// 165302 - Flare
struct at_gruul_flare : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnInitialize() override
    {
        Position destPos = at->GetPosition();
        at->MovePositionToFirstCollision(destPos, 100.0f, 0.0f);

        PathGenerator path(at);
        path.CalculatePath(destPos.GetPositionX(), destPos.GetPositionY(), destPos.GetPositionZ(), true);

        at->InitSplines(path.GetPath());
    }

    void OnRemove() override
    {
        if (Unit* caster = at->GetCaster())
            caster->CastSpell(at->GetPosition(), Spells::FlareVisual, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void OnUnitEnter(Unit* unit) override
    {
        if (!unit->IsPlayer())
            return;

        unit->CastSpell(unit, Spells::FlareDamage, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void OnUnitExit(Unit* unit, AreaTriggerExitReason /*reason*/) override
    {
        unit->RemoveAurasDueToSpell(Spells::FlareDamage);
    }
};
}

void AddSC_boss_gruul_brf()
{
    using namespace Scripts::Draenor::BlackrockFoundry::Gruul;

    RegisterBlackrockFoundryCreatureAI(boss_gruul_brf);

    RegisterSpellScript(spell_gruul_rage_regeneration);
    RegisterSpellScript(spell_gruul_inferno_slice);
    RegisterSpellScript(spell_gruul_overhead_smash_selector);
    RegisterSpellScript(spell_gruul_overhead_smash_damage);
    RegisterSpellScript(spell_gruul_overhead_smash_ping);
    RegisterSpellScript(spell_gruul_cave_in_selector);
    RegisterSpellScript(spell_gruul_petrifying_slam);
    RegisterSpellScript(spell_gruul_shattering_roar);
    RegisterSpellScript(spell_gruul_flare);

    RegisterAreaTriggerAI(at_gruul_cave_in);
    RegisterAreaTriggerAI(at_gruul_flare);
}

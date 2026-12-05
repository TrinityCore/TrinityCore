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

#include "CellImpl.h"
#include "Containers.h"
#include "Creature.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "dragon_soul.h"

namespace Scripts::Kalimdor::DragonSoul::Morchok
{
namespace Spells
{
    static constexpr uint32 MorchokSiegeMissile       = 107541;
    static constexpr uint32 CrushArmor                = 103687;
    static constexpr uint32 Furious                   = 103846;
    static constexpr uint32 Stomp                     = 103414;
    static constexpr uint32 ResonatingCrystal         = 103640;
    static constexpr uint32 EarthenVortex             = 103821;
    static constexpr uint32 EarthsVengeance           = 103176;
    static constexpr uint32 EarthsVengeanceDamage     = 103178;
    static constexpr uint32 EarthsVengeanceMissile    = 103177;
    static constexpr uint32 BlackBloodOfTheEarth      = 103851;
    static constexpr uint32 Burrow                    = 108246;
    static constexpr uint32 SummonKohcrom             = 109017;
    static constexpr uint32 ResonatingCrystalSelector = 103642; // Serverside
    static constexpr uint32 Safe                      = 103541;
    static constexpr uint32 Warning                   = 103536;
    static constexpr uint32 Danger                    = 103534;
    static constexpr uint32 TargetSelection           = 103528;
    static constexpr uint32 CreateRing                = 103172; // Serverside
}

namespace Texts
{
    static constexpr uint8 Aggro                    = 0;
    static constexpr uint8 Split                    = 1;
    static constexpr uint8 EarthenVortex            = 2;
    static constexpr uint8 BlackBloodOfTheEarth     = 3;
    static constexpr uint8 ResonatingCrystalWarning = 4;
    static constexpr uint8 ResonatingCrystal        = 5;
    static constexpr uint8 Slay                     = 6;
    static constexpr uint8 Death                    = 7;
}

namespace Events
{
    static constexpr uint8 CrushArmor        = 1;
    static constexpr uint8 Stomp             = 2;
    static constexpr uint8 ResonatingCrystal = 3;
    static constexpr uint8 EarthenVortex     = 4;
}

namespace Misc
{
    static constexpr uint32 BlackBloodOfTheEarthVisual = 21700;
    static constexpr uint32 InnerWall = 209596;

    static constexpr Position SummonKohcromJump { -2019.11f, -2428.02f, 70.4221f };
    static constexpr Position KohcromSpawnJump { -2016.34f, -2391.29f, 70.8304f };
}

struct MorchokBaseEventsAI : public BossAI
{
    MorchokBaseEventsAI(Creature* creature, uint32 bossId) : BossAI(creature, bossId) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);

        events.ScheduleEvent(Events::Stomp, 12s);
        events.ScheduleEvent(Events::ResonatingCrystal, 19s);
        events.ScheduleEvent(Events::EarthenVortex, 54s);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);

        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case Events::Stomp:
                DoCastSelf(Spells::Stomp);
                events.Repeat(8s);
                break;
            case Events::ResonatingCrystal:
                DoCastSelf(Spells::ResonatingCrystalSelector);
                events.Repeat(12s);
                break;
            case Events::EarthenVortex:
            {
                DoCastSelf(Spells::EarthsVengeance, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                DoCastSelf(Spells::EarthenVortex, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);

                if (Creature* kohcrom = instance->GetCreature(DATA_KOHCROM))
                {
                    kohcrom->AI()->DoCastSelf(Spells::EarthsVengeance, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                    kohcrom->AI()->DoCastSelf(Spells::EarthenVortex, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                }
                events.Repeat(1min + 14ms);
                break;
            }
            default:
                break;
        }
    }
};

// 55265 - Morchok
struct boss_morchok : public MorchokBaseEventsAI
{
    boss_morchok(Creature* creature) : MorchokBaseEventsAI(creature, DATA_MORCHOK), _kohcrom(false), _isFurious(false) { }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(Texts::Death);
        _JustDied();

        if (Creature* kohcrom = instance->GetCreature(DATA_KOHCROM))
            kohcrom->SetUnkillable(false);

        instance->SetBossState(DATA_MORCHOK, DONE);

        DeleteWalls();
    }

    void JustAppeared() override
    {
        if (IsHeroic())
            me->SetUnkillable(true);

        scheduler.ClearValidator();
        scheduler.Schedule(2s, [this](TaskContext& task)
        {
            DoCast(Spells::MorchokSiegeMissile);
            task.Repeat(10s);
        });
    }

    void DeleteWalls()
    {
        std::list<GameObject*> goList;
        me->GetGameObjectListWithEntryInGrid(goList, Misc::InnerWall, 200.0f);
        if (goList.empty())
            return;

        for (GameObject* wall : goList)
            wall->DespawnOrUnsummon();
    }

    void OnSpellStart(SpellInfo const* spellInfo) override
    {
        switch (spellInfo->Id)
        {
            case Spells::EarthenVortex:
                Talk(Texts::EarthenVortex);
                break;
            case Spells::BlackBloodOfTheEarth:
                Talk(Texts::BlackBloodOfTheEarth);
                break;
            default:
                break;
        }
    }

    void SpellHitTarget(WorldObject* /*target*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == Spells::ResonatingCrystalSelector)
        {
            Talk(Texts::ResonatingCrystalWarning);
            Talk(Texts::ResonatingCrystal);
        }
    }

    void Reset() override
    {
        _Reset();
        _kohcrom = false;
        _isFurious = false;
    }

    void OnChannelFinished(SpellInfo const* spell) override
    {
        if (spell->Id != Spells::BlackBloodOfTheEarth)
            return;

        DeleteWalls();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _EnterEvadeMode();
        _DespawnAtEvade();

        if (Creature* kohcrom = instance->GetCreature(DATA_KOHCROM))
            kohcrom->AI()->EnterEvadeMode(why);

        instance->SetBossState(DATA_MORCHOK, FAIL);

        DeleteWalls();
    }

    void KilledUnit(Unit* victim) override
    {
        if (!victim->IsPlayer())
            return;

        Talk(Texts::Slay);
    }

    void JustEngagedWith(Unit* who) override
    {
        MorchokBaseEventsAI::JustEngagedWith(who);
        Talk(Texts::Aggro);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        instance->SetBossState(DATA_MORCHOK, IN_PROGRESS);
        
        if (IsNormal() || IsLFR())
            events.ScheduleEvent(Events::CrushArmor, 7s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (IsHeroic())
        {
            if (!_kohcrom && me->HealthBelowPctDamaged(90, damage))
            {
                _kohcrom = true;
                Talk(Texts::Split);
                DoCastSelf(Spells::SummonKohcrom);
                me->GetMotionMaster()->MoveJump(EVENT_JUMP, Misc::SummonKohcromJump, {}, 5.0f);
                me->SetUnkillable(false);
            }
        }
        if (!_isFurious && me->HealthBelowPctDamaged(20, damage))
        {
            _isFurious = true;
            DoCastSelf(Spells::Furious);
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case Events::CrushArmor:
            {
                DoCastVictim(Spells::CrushArmor);
                events.Repeat(20s);
                break;
            }
            default:
                MorchokBaseEventsAI::ExecuteEvent(eventId);
                break;
        }
    }

private:
    bool _kohcrom;
    bool _isFurious;
};

// 57773 - Kohcrom
struct boss_kohcrom : public MorchokBaseEventsAI
{
    boss_kohcrom(Creature* creature) : MorchokBaseEventsAI(creature, DATA_KOHCROM) { }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();
    }

    void JustAppeared() override
    {
        me->GetMotionMaster()->MoveJump(EVENT_JUMP, Misc::KohcromSpawnJump, {}, 5.0f);
        me->SetUnkillable(true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _EnterEvadeMode();
        _DespawnAtEvade();
    }

    void JustEngagedWith(Unit* who) override
    {
        MorchokBaseEventsAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
    }
};

// 55723 - Earthen Vortex
struct npc_morchok_earthen_vortex : public ScriptedAI
{
    npc_morchok_earthen_vortex(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        DoCastSelf(Spells::Burrow);

        Creature* vortex = me;
        me->m_Events.AddEventAtOffset([vortex]()
        {
            InstanceScript* instance = vortex->GetInstanceScript();
            if (!instance)
                return;

            Creature* morchok = instance->GetCreature(DATA_MORCHOK);
            Creature* kohcrom = instance->GetCreature(DATA_KOHCROM);

            if (kohcrom)
                if (vortex->GetExactDist2d(kohcrom) < vortex->GetExactDist2d(morchok))
                    morchok = kohcrom;

            if (!morchok)
                return;

            if (Unit* charmer = vortex->GetCharmer())
                if (Player* player = charmer->ToPlayer())
                    player->SetClientControl(vortex, false);

            vortex->StopMoving();

            Position const dest = morchok->GetPosition();

            Movement::MoveSplineInit init(vortex);
            init.MoveTo(dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ(), false);
            init.Launch();
        }, 2s);

        me->DespawnOrUnsummon(5s);
    }
};

// 103529 - Beam Selection (SERVERSIDE)
class spell_morchok_beam_selection : public SpellScript
{
    static constexpr std::array<uint32, 3> BeamSpells = { Spells::Safe, Spells::Warning, Spells::Danger };

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::Safe, Spells::Warning, Spells::Danger });
    }

    void HandleEffectHitTarget(SpellEffIndex /*effIndex*/) const
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        float const distance = caster->GetDistance2d(target);
        uint32 spellId;
        if (distance < 3.0f)
            spellId = Spells::Safe;
        else if (distance < 20.0f)
            spellId = Spells::Warning;
        else
            spellId = Spells::Danger;

        for (uint32 beamSpell : BeamSpells)
            if (beamSpell != spellId)
                target->RemoveAurasDueToSpell(beamSpell, caster->GetGUID());

        caster->CastSpell(target, spellId, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_morchok_beam_selection::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 103851 - Black Blood of the Earth
class spell_morchok_black_blood_of_the_earth : public AuraScript
{
    static constexpr std::array<uint8, 9> VisualCount = { 3, 10, 17, 21, 14, 2, 7, 8, 8 };

    void HandlePeriodicEffect(AuraEffect const* aurEff) const
    {
        uint8 tick = aurEff->GetTickNumber();
        if (tick < 1 || tick > VisualCount.size())
            return;

        Unit* caster = GetCaster();
        float radius = 4.0f + 8.0f * (tick - 1);
        float speed  = 15.0f - tick;

        for (uint8 i = 0; i < VisualCount[tick - 1]; ++i)
        {
            Position pos(caster->GetPositionX() + frand(-radius, radius), caster->GetPositionY() + frand(-radius, radius), caster->GetPositionZ());
            caster->SendPlaySpellVisual(pos, Misc::BlackBloodOfTheEarthVisual, 0, 0, speed, true);
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_morchok_black_blood_of_the_earth::HandlePeriodicEffect, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

class BehindObjectCheck
{
    public:
        BehindObjectCheck(Unit* caster, std::list<GameObject*> objectList) : caster(caster), objectList(objectList) { }

        bool operator()(WorldObject* unit)
        {
            for (std::list<GameObject*>::const_iterator itr = objectList.begin(); itr != objectList.end(); ++itr)
                if (!(*itr)->IsInvisibleDueToDespawn(unit) && (*itr)->IsInBetween(caster, unit, 1.5f))
                    return true;
            return false;
        }

    private:
        Unit* caster;
        std::list<GameObject*> objectList;
};

// 103785 - Black Blood of the Earth
class spell_morchok_black_blood_of_the_earth_damage : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();

        std::list<GameObject*> goList;
        caster->GetGameObjectListWithEntryInGrid(goList, Misc::InnerWall, 100.0f);
        if (goList.empty())
            return;

        targets.remove_if(BehindObjectCheck(caster, goList));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_morchok_black_blood_of_the_earth_damage::FilterTargets, EFFECT_ALL, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

// 103176 - Earth's Vengeance
class spell_morchok_earths_vengeance : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::EarthsVengeanceMissile });
    }

    void HandlePeriodicEffect(AuraEffect const* /*aurEff*/) const
    {
        Unit* target = GetTarget();
        SpellInfo const* ringInfo = sSpellMgr->AssertSpellInfo(Spells::CreateRing, GetCastDifficulty());
        SpellRange radius = ringInfo->GetEffect(EFFECT_0).CalcRadius(target);
        Position dest = target->GetNearPosition(radius.Max, frand(0.0f, 2.0f * float(M_PI)));

        for (uint8 i = 0; i < 4; ++i)
            target->CastSpell(dest, Spells::EarthsVengeanceMissile, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_morchok_earths_vengeance::HandlePeriodicEffect, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 109678 - Even Morchok Periodic HP Share (SERVERSIDE)
class spell_morchok_periodic_hp_share : public AuraScript
{
    void HandlePeriodic(AuraEffect const* /*aurEff*/) const
    {
        Unit* target = GetTarget();
        if (!target || !target->IsAlive())
            return;

        InstanceScript* instance = target->GetInstanceScript();
        if (!instance)
            return;

        Creature* morchok = ObjectAccessor::GetCreature(*target, instance->GetGuidData(DATA_MORCHOK));
        if (!morchok || !morchok->IsAlive())
            return;

        uint64 const morchokHealth = morchok->GetHealth();
        uint64 const kohcromHealth = std::min<uint64>(morchokHealth, target->GetMaxHealth());

        target->SetHealth(std::max<uint64>(kohcromHealth, 1));
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_morchok_periodic_hp_share::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 103494 - Resonating Crystal
class spell_morchok_resonating_crystal : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::TargetSelection });
    }

    void HandleEffectHitTarget(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetCaster(), Spells::TargetSelection, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_morchok_resonating_crystal::HandleEffectHitTarget, EFFECT_1, SPELL_EFFECT_APPLY_AURA);
    }
};

// 103545 - Resonating Crystal
class spell_morchok_resonating_crystal_damage : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::Safe, Spells::Warning, Spells::Danger });
    }

    void RemoveInvalidTargets(std::list<WorldObject*>& targets) const
    {
        targets.remove_if(Trinity::UnitAuraCheck(false, Spells::Safe));
        targets.remove_if(Trinity::UnitAuraCheck(false, Spells::Warning));
        targets.remove_if(Trinity::UnitAuraCheck(false, Spells::Danger));
    }

    void HandleDamage(SpellEffIndex /*effIndex*/)
    {
        float distance = GetCaster()->GetDistance2d(GetHitUnit());
        SetHitDamage(GetHitDamage() / distance);
    }

    void HandleHit() const
    {
        Unit* target = GetHitUnit();
        target->RemoveAurasDueToSpell(Spells::Safe);
        target->RemoveAurasDueToSpell(Spells::Warning);
        target->RemoveAurasDueToSpell(Spells::Danger);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_morchok_resonating_crystal_damage::RemoveInvalidTargets, EFFECT_ALL, TARGET_UNIT_DEST_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_morchok_resonating_crystal_damage::HandleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        AfterHit += SpellHitFn(spell_morchok_resonating_crystal_damage::HandleHit);
    }
};

// 103642 - Resonating Crystal (SERVERSIDE)
class spell_morchok_resonating_crystal_selector : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ Spells::ResonatingCrystal });
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), Spells::ResonatingCrystal, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_morchok_resonating_crystal_selector::HandleHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 103414 - Stomp
class spell_morchok_stomp : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets)
    {
        _victims.clear();

        Unit* victim = GetCaster()->GetVictim();
        if (!victim || std::find(targets.begin(), targets.end(), victim) == targets.end())
        {
            _targetCount = targets.size();
            return;
        }

        // Closest ally to current target
        auto closest = std::min_element(targets.begin(), targets.end(), [victim](WorldObject* targetA, WorldObject* targetB)
        {
            if (targetA == victim)
                return false;
            if (targetB == victim)
                return true;
            return victim->GetExactDistSq(targetA) < victim->GetExactDistSq(targetB);
        });

        _victims.push_back(victim->GetGUID());
        if (*closest != victim)
            _victims.push_back((*closest)->GetGUID());

        _targetCount = targets.size() + _victims.size();
    }

    void HandleDamage(SpellEffIndex /*effIndex*/)
    {
        if (!_targetCount)
            return;

        uint32 doubleDamage = std::count(_victims.begin(), _victims.end(), GetHitUnit()->GetGUID()) ? 2 : 1;
        SetHitDamage(GetHitDamage() * doubleDamage / _targetCount);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_morchok_stomp::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_morchok_stomp::HandleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }

    std::vector<ObjectGuid> _victims;
    uint32 _targetCount = 0;
};

// 103528 - Target Selection
class spell_morchok_target_selection : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets) const
    {
        uint8 maxSize = uint8(GetCaster()->GetMap()->Is25ManRaid() ? 7 : 3);
        if (targets.size() > maxSize)
            Trinity::Containers::RandomResize(targets, maxSize);

        Trinity::NearestPlayerInObjectRangeCheck check(GetCaster(), 100.0f);
        Trinity::PlayerListSearcher searcher(GetCaster(), targets, check);
        Cell::VisitWorldObjects(GetCaster(), searcher, 100.0f);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/) const
    {
        GetCaster()->CastSpell(GetHitUnit(), uint32(GetEffectValueAsInt()), TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_morchok_target_selection::FilterTargets, EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_morchok_target_selection::HandleDummy, EFFECT_1, SPELL_EFFECT_DUMMY);
    }
};
}

void AddSC_boss_morchok()
{
    using namespace Scripts::Kalimdor::DragonSoul::Morchok;

    RegisterDragonSoulCreatureAI(boss_morchok);
    RegisterDragonSoulCreatureAI(boss_kohcrom);
    RegisterDragonSoulCreatureAI(npc_morchok_earthen_vortex);

    RegisterSpellScript(spell_morchok_beam_selection);
    RegisterSpellScript(spell_morchok_black_blood_of_the_earth);
    RegisterSpellScript(spell_morchok_black_blood_of_the_earth_damage);
    RegisterSpellScript(spell_morchok_earths_vengeance);
    RegisterSpellScript(spell_morchok_periodic_hp_share);
    RegisterSpellScript(spell_morchok_resonating_crystal);
    RegisterSpellScript(spell_morchok_resonating_crystal_selector);
    RegisterSpellScript(spell_morchok_resonating_crystal_damage);
    RegisterSpellScript(spell_morchok_stomp);
    RegisterSpellScript(spell_morchok_target_selection);
    
}

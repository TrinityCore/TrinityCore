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

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "halls_of_infusion.h"

enum IrideusSpells
{
    SPELL_STATIC_SURGE        = 384014,
    SPELL_TITANIC_FIST        = 384524,
    SPELL_STATIC_ACCUMULATION = 384411,
    SPELL_THUNDEROUS_SQUALL   = 384622,
    SPELL_SPARK_VOLLEY        = 383935,
    SPELL_OVERLOAD            = 389179,
    SPELL_ABLATIVE_BARRIER    = 383840,
    SPELL_SIPHON_POWER        = 389056,
    SPELL_SIPHON_POWER_MYTHIC = 389490,
    SPELL_REACTIVE_SPARK      = 383952,
    SPELL_NULLIFYING_PULSE    = 389446
};

enum IrideusEvents
{
    EVENT_STATIC_SURGE        = 1,
    EVENT_TITANIC_FIST        = 2,
    EVENT_STATIC_ACCUMULATION = 3,
    EVENT_THUNDEROUS_SQUALL   = 4,
    EVENT_SPARK_VOLLEY        = 5,
    EVENT_OVERLOAD            = 6,
    EVENT_PHASE_TWO           = 7,
    EVENT_SUMMON_DEVICE       = 8
};

enum IrideusPhaseTwo
{
    PHASE_TWO_HEALTH_PCT = 15,
    NPC_NULLIFICATION_DEVICE = 196712,
    BARRIER_STACKS = 3
};

enum IrideusTexts
{
    TEXT_AGGRO            = 0, // More trespassers? I will not allow you through!
    TEXT_ORDER_OVERWHELM  = 1, // Order will overwhelm you.
    TEXT_OVERLOAD_EMOTE   = 2, // begins casting Power Overload
    TEXT_NOT_PASS         = 3, // I will not let you through!
    TEXT_BARRIER_EMOTE    = 4, // erects an Ablative Barrier
    TEXT_PHASE_TWO        = 5, // My sacrifice will keep these halls safe!
    TEXT_KILLED_PLAYER    = 6, // A small victory, I will eliminate you!
    TEXT_INTRO            = 7, // I will scour these halls of all intruders.
    TEXT_KILLED_PLAYER_2  = 8, // Your end was necessary.
    TEXT_DEATH            = 9  // Tyr... Forgive me... I could not... stop... them...
};

struct boss_watcher_irideus : public BossAI
{
    boss_watcher_irideus(Creature* creature) : BossAI(creature, DATA_WATCHER_IRIDEUS) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(TEXT_INTRO);
        Talk(TEXT_AGGRO);
        events.ScheduleEvent(EVENT_TITANIC_FIST, 8s);
        events.ScheduleEvent(EVENT_STATIC_SURGE, 16s);
        events.ScheduleEvent(EVENT_STATIC_ACCUMULATION, 5s);
        events.ScheduleEvent(EVENT_THUNDEROUS_SQUALL, 24s);
        events.ScheduleEvent(EVENT_SPARK_VOLLEY, 12s);
        events.ScheduleEvent(EVENT_OVERLOAD, 20s);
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
                case EVENT_TITANIC_FIST:
                    DoCastVictim(SPELL_TITANIC_FIST);
                    events.Repeat(14s);
                    break;
                case EVENT_STATIC_SURGE:
                    DoCastSelf(SPELL_STATIC_SURGE);
                    events.Repeat(20s);
                    break;
                case EVENT_STATIC_ACCUMULATION:
                    DoCastSelf(SPELL_STATIC_ACCUMULATION);
                    events.Repeat(18s);
                    break;
                case EVENT_THUNDEROUS_SQUALL:
                    Talk(TEXT_NOT_PASS);
                    DoCastSelf(SPELL_THUNDEROUS_SQUALL);
                    events.Repeat(26s);
                    break;
                case EVENT_SPARK_VOLLEY:
                    DoCastSelf(SPELL_SPARK_VOLLEY);
                    events.Repeat(18s);
                    break;
                case EVENT_OVERLOAD:
                    Talk(TEXT_OVERLOAD_EMOTE);
                    DoCastSelf(SPELL_OVERLOAD);
                    events.Repeat(22s);
                    break;
                case EVENT_SUMMON_DEVICE:
                    for (uint8 i = 0; i < 2; ++i)
                    {
                        Position pos = me->GetRandomNearPosition(10.0f);
                        if (Creature* device = me->SummonCreature(NPC_NULLIFICATION_DEVICE, pos, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 60s))
                            device->SetFaction(16);
                    }
                    events.Repeat(25s);
                    break;
                default:
                    break;
            }
        }

        me->DoMeleeAttackIfReady();
    }

    void KilledUnit(Unit* who) override
    {
        if (who->IsPlayer())
            Talk(TEXT_KILLED_PLAYER);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(TEXT_DEATH);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (_phaseTwo || me->HealthBelowPct(PHASE_TWO_HEALTH_PCT))
            EnterPhaseTwo();
    }

private:
    bool _phaseTwo = false;

    void EnterPhaseTwo()
    {
        if (_phaseTwo)
            return;

        _phaseTwo = true;

        Talk(TEXT_PHASE_TWO);
        Talk(TEXT_BARRIER_EMOTE);

        events.CancelEvent(EVENT_SPARK_VOLLEY);
        events.CancelEvent(EVENT_OVERLOAD);
        events.CancelEvent(EVENT_THUNDEROUS_SQUALL);
        events.CancelEvent(EVENT_STATIC_ACCUMULATION);
        events.CancelEvent(EVENT_STATIC_SURGE);

        for (uint8 i = 0; i < BARRIER_STACKS; ++i)
            DoCastSelf(SPELL_ABLATIVE_BARRIER, true);

        DoCastSelf(IsMythicPlus() ? SPELL_SIPHON_POWER_MYTHIC : SPELL_SIPHON_POWER);

        if (IsMythicPlus())
        {
            // 383952 Reactive Spark: dummy-эффект, снимается при рассеивании/потере барьера (эпоха+)
            DoCastSelf(SPELL_REACTIVE_SPARK, true);
            events.ScheduleEvent(EVENT_SUMMON_DEVICE, 4s);
        }
    }

    bool IsMythicPlus() const
    {
        auto difficulty = me->GetMap()->GetDifficultyID();
        return difficulty == DIFFICULTY_MYTHIC || difficulty == DIFFICULTY_MYTHIC_KEYSTONE;
    }
};

void AddSC_boss_watcher_irideus()
{
    RegisterHallsOfInfusionCreatureAI(boss_watcher_irideus);
}

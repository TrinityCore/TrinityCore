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

enum GoliathSpells
{
    SPELL_OVERWHELMING_CROAK = 385181,
    SPELL_BELLY_SLAM         = 385531,
    SPELL_TOXIC_EFFLUVIA     = 385442,
    SPELL_SWALLOW            = 385555
};

enum GoliathEvents
{
    EVENT_OVERWHELMING_CROAK = 1,
    EVENT_BELLY_SLAM         = 2,
    EVENT_TOXIC_EFFLUVIA     = 3,
    EVENT_SWALLOW            = 4
};

struct boss_gulping_goliath : public BossAI
{
    boss_gulping_goliath(Creature* creature) : BossAI(creature, DATA_GULPING_GOLIATH) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_BELLY_SLAM, 6s);
        events.ScheduleEvent(EVENT_TOXIC_EFFLUVIA, 12s);
        events.ScheduleEvent(EVENT_OVERWHELMING_CROAK, 18s);

        if (IsMythicPlusDifficulty())
            events.ScheduleEvent(EVENT_SWALLOW, 15s);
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
                case EVENT_BELLY_SLAM:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f))
                        DoCast(target, SPELL_BELLY_SLAM);
                    events.Repeat(8s);
                    break;
                case EVENT_TOXIC_EFFLUVIA:
                    DoCastSelf(SPELL_TOXIC_EFFLUVIA);
                    events.Repeat(14s);
                    break;
                case EVENT_OVERWHELMING_CROAK:
                    DoCastSelf(SPELL_OVERWHELMING_CROAK);
                    events.Repeat(22s);
                    break;
                case EVENT_SWALLOW:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 10.0f))
                        DoCast(target, SPELL_SWALLOW);
                    events.Repeat(25s);
                    break;
                default:
                    break;
            }
        }

        me->DoMeleeAttackIfReady();
    }

private:
    bool IsMythicPlusDifficulty() const
    {
        auto difficulty = me->GetMap()->GetDifficultyID();
        return difficulty == DIFFICULTY_MYTHIC || difficulty == DIFFICULTY_MYTHIC_KEYSTONE;
    }
};

void AddSC_boss_gulping_goliath()
{
    RegisterHallsOfInfusionCreatureAI(boss_gulping_goliath);
}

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

enum KhajinSpells : uint32
{
    SPELL_GLACIAL_SURGE        = 386559,
    SPELL_GLACIAL_SURGE_NORMAL = 454671,
    SPELL_HAILSTORM            = 386757,
    SPELL_HAILSTORM_NORMAL     = 454670,
    SPELL_FROST_SHOCK          = 385963,
    SPELL_ICE_BOULDER          = 386222,
    SPELL_AVALANCHE            = 386295,
    SPELL_POLAR_WINDS          = 386743,
    SPELL_FROST_VORTEX         = 390111
};

enum KhajinEvents : uint32
{
    EVENT_POLAR_WINDS   = 1,
    EVENT_GLACIAL_SURGE = 2,
    EVENT_HAILSTORM     = 3,
    EVENT_FROST_SHOCK   = 4,
    EVENT_FROST_VORTEX  = 5,
    EVENT_ICE_BOULDER   = 6
};

struct boss_khajin_the_unyielding : public BossAI
{
    boss_khajin_the_unyielding(Creature* creature) : BossAI(creature, DATA_KHAJIN_THE_UNYIELDING) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_POLAR_WINDS, 2s);
        events.ScheduleEvent(EVENT_FROST_SHOCK, 6s);
        events.ScheduleEvent(EVENT_GLACIAL_SURGE, 10s);
        events.ScheduleEvent(EVENT_HAILSTORM, 18s);

        if (IsMythicDifficulty())
            events.ScheduleEvent(EVENT_FROST_VORTEX, 14s);

        if (IsMythicPlusDifficulty())
            events.ScheduleEvent(EVENT_ICE_BOULDER, 12s);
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
                case EVENT_POLAR_WINDS:
                    DoCastSelf(SPELL_POLAR_WINDS);
                    break;
                case EVENT_FROST_SHOCK:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f))
                        DoCast(target, SPELL_FROST_SHOCK);
                    events.Repeat(10s);
                    break;
                case EVENT_GLACIAL_SURGE:
                    DoCastSelf(IsNormalDifficulty() ? SPELL_GLACIAL_SURGE_NORMAL : SPELL_GLACIAL_SURGE);
                    events.Repeat(16s);
                    break;
                case EVENT_HAILSTORM:
                    DoCastSelf(IsNormalDifficulty() ? SPELL_HAILSTORM_NORMAL : SPELL_HAILSTORM);
                    events.Repeat(12s);
                    break;
                case EVENT_FROST_VORTEX:
                    DoCastSelf(SPELL_FROST_VORTEX);
                    events.Repeat(22s);
                    break;
                case EVENT_ICE_BOULDER:
                    DoCastSelf(SPELL_ICE_BOULDER);
                    events.Repeat(20s);
                    break;
                default:
                    break;
            }
        }

        me->DoMeleeAttackIfReady();
    }

private:
    bool IsNormalDifficulty() const
    {
        return me->GetMap()->GetDifficultyID() == DIFFICULTY_NORMAL;
    }

    bool IsMythicDifficulty() const
    {
        return me->GetMap()->GetDifficultyID() == DIFFICULTY_MYTHIC;
    }

    bool IsMythicPlusDifficulty() const
    {
        auto difficulty = me->GetMap()->GetDifficultyID();
        return difficulty == DIFFICULTY_MYTHIC || difficulty == DIFFICULTY_MYTHIC_KEYSTONE;
    }
};

void AddSC_boss_khajin_the_unyielding()
{
    RegisterHallsOfInfusionCreatureAI(boss_khajin_the_unyielding);
}

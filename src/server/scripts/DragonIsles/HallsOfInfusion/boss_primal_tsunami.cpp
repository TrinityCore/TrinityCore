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

enum TsunamiSpells : uint32
{
    SPELL_INFUSED_GLOBULES  = 387559,
    SPELL_FOCUSED_DELUGE    = 387571,
    SPELL_TEMPESTS_FURY     = 388424,
    SPELL_SQUALL_BUFFET     = 387504,
    SPELL_UNDERTOW          = 389872,
    SPELL_CAST_AWAY         = 388420,
    SPELL_SUBMERGE          = 387585,
    SPELL_CRASHING_TSUNAMI  = 387357
};

enum TsunamiEvents : uint32
{
    EVENT_INFUSED_GLOBULES = 1,
    EVENT_TEMPESTS_FURY,
    EVENT_SQUALL_BUFFET,
    EVENT_FOCUSED_DELUGE,
    EVENT_CRASHING_TSUNAMI
};

enum TsunamiPhases : uint32
{
    PHASE_VIOLENT_SWELLS = 1,
    PHASE_INFUSED_WATERS = 2
};

struct boss_primal_tsunami : public BossAI
{
    boss_primal_tsunami(Creature* creature) : BossAI(creature, DATA_PRIMAL_TSUNAMI), _phase(PHASE_VIOLENT_SWELLS), _undertowTimer(3000) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        _phase = PHASE_VIOLENT_SWELLS;
        _undertowTimer = 3000;
        events.ScheduleEvent(EVENT_SQUALL_BUFFET, 8s);
        events.ScheduleEvent(EVENT_INFUSED_GLOBULES, 12s);
        events.ScheduleEvent(EVENT_FOCUSED_DELUGE, 18s);
        events.ScheduleEvent(EVENT_TEMPESTS_FURY, 24s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (_phase == PHASE_VIOLENT_SWELLS && me->HealthBelowPctDamaged(50, damage))
        {
            _phase = PHASE_INFUSED_WATERS;
            events.Reset();
            DoCastSelf(SPELL_CAST_AWAY);
            DoCastSelf(SPELL_SUBMERGE);
            events.ScheduleEvent(EVENT_INFUSED_GLOBULES, 6s);
            events.ScheduleEvent(EVENT_CRASHING_TSUNAMI, 14s);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            if (_phase == PHASE_VIOLENT_SWELLS && me->IsInCombat())
            {
                if (_undertowTimer <= diff)
                {
                    DoCastSelf(SPELL_UNDERTOW);
                    _undertowTimer = 4000;
                }
                else
                    _undertowTimer -= diff;
            }

            return;
        }

        _undertowTimer = 3000;
        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SQUALL_BUFFET:
                    DoCastVictim(SPELL_SQUALL_BUFFET);
                    events.Repeat(14s);
                    break;
                case EVENT_FOCUSED_DELUGE:
                    DoCastVictim(SPELL_FOCUSED_DELUGE);
                    events.Repeat(20s);
                    break;
                case EVENT_INFUSED_GLOBULES:
                    DoCastSelf(SPELL_INFUSED_GLOBULES);
                    events.Repeat(_phase == PHASE_VIOLENT_SWELLS ? 22s : 16s);
                    break;
                case EVENT_TEMPESTS_FURY:
                    DoCastSelf(SPELL_TEMPESTS_FURY);
                    events.Repeat(26s);
                    break;
                case EVENT_CRASHING_TSUNAMI:
                    DoCastSelf(SPELL_CRASHING_TSUNAMI);
                    events.Repeat(18s);
                    break;
                default:
                    break;
            }
        }

        me->DoMeleeAttackIfReady();
    }

private:
    uint32 _phase;
    uint32 _undertowTimer;
};

void AddSC_boss_primal_tsunami()
{
    RegisterHallsOfInfusionCreatureAI(boss_primal_tsunami);
}

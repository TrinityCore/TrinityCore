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
 * Timers requires to be revisited
 * SPELL_INJURED is guessed but its effect was sniffed (was used by another creature)
 * Blackwing Technicians should spawn when Razorgore encounter is successfully finished
 * Lord Victor Nefarius should spawn when player enters area trigger (Area Trigger Id: 3626)
 * When quest 'Nefarius's Corruption' is taken, an event should occur
 */

#include "ScriptMgr.h"
#include "blackwing_lair.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellScript.h"

enum VaelastraszTexts
{
    // Vaelastrasz
    SAY_LINE_1                             = 0,
    SAY_LINE_2                             = 1,
    SAY_LINE_3                             = 2,
    SAY_50_HEALTH                          = 3,
    SAY_SLAY                               = 4,

    // Nefarius
    SAY_INTRO_1                            = 14,
    SAY_INTRO_2                            = 15
};

enum VaelastraszSpells
{
    // Initial
    SPELL_INJURED                         = 22269,

    // Combat - Initial
    SPELL_ESSENCE_OF_THE_RED_1            = 23513,
    SPELL_ESSENCE_OF_THE_RED_2            = 55740,

    // Combat
    SPELL_TAIL_SWEEP                      = 15847,
    SPELL_CLEAVE                          = 19983,
    SPELL_FLAME_BREATH                    = 23461,
    SPELL_FIRE_NOVA                       = 23462,
    SPELL_BURNING_ADRENALINE_VICTIM       = 18173,
    SPELL_BURNING_ADRENALINE_RANDOM       = 23620,

    // Nefarius
    SPELL_CORRUPTION                      = 23642,
    SPELL_TELEPORT_VISUAL                 = 19484,

    // Scripts
    SPELL_BURNING_ADRENALINE_DMG          = 23478,
    SPELL_BURNING_ADRENALINE_KILL         = 23644
};

enum VaelastraszEvents
{
    // Intro
    EVENT_SPEECH_1                        = 1,
    EVENT_SPEECH_2,
    EVENT_SPEECH_3,
    EVENT_SPEECH_4,
    EVENT_SPEECH_5,

    // Combat
    EVENT_TAIL_SWEEP,
    EVENT_CLEAVE,
    EVENT_FLAME_BREATH,
    EVENT_FIRE_NOVA,
    EVENT_BURNING_ADRENALINE_VICTIM,
    EVENT_BURNING_ADRENALINE_RANDOM,
    EVENT_50_HEALTH
};

enum VaelastraszMisc
{
    GOSSIP_MENU_BEGIN_FIGHT               = 6101,
    DATA_VAELASTRASZ_INTRO                = 0,
    DATA_VAELASTRASZ_INTRO_VALUE          = 1
};

// 13020 - Vaelastrasz the Corrupt
struct boss_vaelastrasz : public BossAI
{
    boss_vaelastrasz(Creature* creature) : BossAI(creature, DATA_VAELASTRASZ) { }

    void JustAppeared() override
    {
        DoCastSelf(SPELL_INJURED);
        me->SetStandState(UNIT_STAND_STATE_DEAD);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);

        DoCastSelf(SPELL_ESSENCE_OF_THE_RED_1);
        DoCastSelf(SPELL_ESSENCE_OF_THE_RED_2);

        events.ScheduleEvent(EVENT_TAIL_SWEEP, 4s);
        events.ScheduleEvent(EVENT_CLEAVE, 0s, 5s);
        events.ScheduleEvent(EVENT_FLAME_BREATH, 5s);
        events.ScheduleEvent(EVENT_FIRE_NOVA, 2s, 5s);
        events.ScheduleEvent(EVENT_BURNING_ADRENALINE_VICTIM, 45s);
        events.ScheduleEvent(EVENT_BURNING_ADRENALINE_RANDOM, 15s);
        events.ScheduleEvent(EVENT_50_HEALTH, 400ms);
    }

    void KilledUnit(Unit* victim) override
    {
        Talk(SAY_SLAY, victim);
    }

    void JustReachedHome() override
    {
        BossAI::JustReachedHome();
        DoCastSelf(SPELL_INJURED);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (!UpdateVictim())
        {
            while (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SPEECH_1:
                        me->SetStandState(UNIT_STAND_STATE_STAND);
                        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
                        events.ScheduleEvent(EVENT_SPEECH_2, 3s);
                        break;
                    case EVENT_SPEECH_2:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                        Talk(SAY_LINE_1);
                        events.ScheduleEvent(EVENT_SPEECH_3, 13s);
                        break;
                    case EVENT_SPEECH_3:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                        Talk(SAY_LINE_2);
                        events.ScheduleEvent(EVENT_SPEECH_4, 19s);
                        break;
                    case EVENT_SPEECH_4:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                        Talk(SAY_LINE_3);
                        events.ScheduleEvent(EVENT_SPEECH_5, 10s);
                        break;
                    case EVENT_SPEECH_5:
                        me->SetFaction(FACTION_MONSTER);
                        DoZoneInCombat();
                        break;
                    default:
                        break;
                }
            }

            return;
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_TAIL_SWEEP:
                    DoCastSelf(SPELL_TAIL_SWEEP);
                    events.Repeat(4s);
                    break;
                case EVENT_CLEAVE:
                    DoCastVictim(SPELL_CLEAVE);
                    events.Repeat(7s);
                    break;
                case EVENT_FLAME_BREATH:
                    DoCastSelf(SPELL_FLAME_BREATH);
                    events.Repeat(6s, 8s);
                    break;
                case EVENT_FIRE_NOVA:
                    DoCastSelf(SPELL_FIRE_NOVA);
                    events.Repeat(2400ms);
                    break;
                case EVENT_BURNING_ADRENALINE_VICTIM:
                    DoCastVictim(SPELL_BURNING_ADRENALINE_VICTIM);
                    events.Repeat(45s);
                    break;
                case EVENT_BURNING_ADRENALINE_RANDOM:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 1, [](Unit const* unit) { return unit && !unit->IsPet() && unit->GetPowerType() == POWER_MANA && !unit->HasAura(SPELL_BURNING_ADRENALINE_RANDOM); }))
                        DoCast(target, SPELL_BURNING_ADRENALINE_RANDOM);
                    events.Repeat(15s);
                    break;
                case EVENT_50_HEALTH:
                {
                    if (HealthBelowPct(15))
                        Talk(SAY_50_HEALTH);
                    else
                        events.Repeat(400ms);
                    break;
                }
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    bool OnGossipSelect(Player* player, uint32 menuId, uint32 /*gossipListId*/) override
    {
        if (menuId == GOSSIP_MENU_BEGIN_FIGHT)
        {
            CloseGossipMenuFor(player);
            me->SetFacingToObject(player);
            events.ScheduleEvent(EVENT_SPEECH_1, 0s);
        }

        return false;
    }
};

// 10162 - Lord Victor Nefarius
struct npc_victor_nefarius_vaelastrasz : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void SetData(uint32 type, uint32 data) override
    {
        if (type == DATA_VAELASTRASZ_INTRO && data == DATA_VAELASTRASZ_INTRO_VALUE && !_isIntroInProgress)
        {
            _isIntroInProgress = true;

            _scheduler.Schedule(2s, [this](TaskContext task)
            {
                switch (task.GetRepeatCounter())
                {
                    case 0:
                        Talk(SAY_INTRO_1);
                        DoCastSelf(SPELL_CORRUPTION);
                        task.Repeat(13s);
                        break;
                    case 1:
                        Talk(SAY_INTRO_2);
                        task.Repeat(2s);
                        break;
                    case 2:
                        me->InterruptNonMeleeSpells(true, SPELL_CORRUPTION);
                        DoCastSelf(SPELL_TELEPORT_VISUAL);
                        task.Repeat(2s);
                        break;
                    case 3:
                        me->DespawnOrUnsummon();
                        break;
                    default:
                        break;
                }
            });
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    bool _isIntroInProgress = false;
};

// 18173 - Burning Adrenaline
// 23620 - Burning Adrenaline
class spell_vaelastrasz_burning_adrenaline : public AuraScript
{
    PrepareAuraScript(spell_vaelastrasz_burning_adrenaline);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BURNING_ADRENALINE_DMG, SPELL_BURNING_ADRENALINE_KILL });
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(nullptr, SPELL_BURNING_ADRENALINE_DMG, true);
        GetTarget()->CastSpell(nullptr, SPELL_BURNING_ADRENALINE_KILL, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_vaelastrasz_burning_adrenaline::AfterRemove, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_vaelastrasz()
{
    RegisterBlackwingLairCreatureAI(boss_vaelastrasz);
    RegisterBlackwingLairCreatureAI(npc_victor_nefarius_vaelastrasz);
    RegisterSpellScript(spell_vaelastrasz_burning_adrenaline);
}

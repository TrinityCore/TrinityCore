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
 * SAY_FREE is NYI, it is used according to Wowhead and movies, but the exact usage is unknown
 * SPELL_SUMMON_PLAYER is from Wowhead, timer and condition are guessed
 * Grethok for unknown reason doesn't have channeling anim
 * Some details may be missing or implemented wrongly
 * Razorgore should run while charmed, currently he walks
 */

#include "ScriptMgr.h"
#include "blackwing_lair.h"
#include "InstanceScript.h"
#include "GameObject.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"

enum RazorgoreTexts
{
    // Razorgore
    SAY_EGGS_BREAK                  = 0,
    SAY_DEATH                       = 1,
    SAY_FREE                        = 2,

    // Nefarian's Troops
    SAY_FLEE                        = 0
};

enum RazorgoreSpells
{
    // Razorgore - Combat
    SPELL_CLEAVE                    = 19632,
    SPELL_WAR_STOMP                 = 24375,
    SPELL_FIREBALL_VOLLEY           = 22425,
    SPELL_CONFLAGRATION             = 23023,
    SPELL_SUMMON_PLAYER             = 25104,

    // Razorgore - Combat - Misc
    SPELL_FIREBALL                  = 23024,
    SPELL_WARMING_FLAMES            = 23040,

    // Blackwing Orb Trigger
    SPELL_EXPLODE_ORB_EFFECT        = 20037,
    SPELL_USE_DRAGON_ORB            = 23018,
    SPELL_POSSESS_COSMETIC          = 23014,

    // Blackwing Spell Marker
    SPELL_CANCEL_BOB_POSSESSION     = 23031,
    SPELL_NEFARIANS_TROOPS_FLEE     = 23032,
    SPELL_EXPLOSION                 = 20038,

    // Scripts
    SPELL_DRAGON_ORB                = 23021,
    SPELL_POSSESS                   = 19832,
    SPELL_MIND_EXHAUSTION           = 23958
};

enum RazorgoreEvents
{
    EVENT_CLEAVE                    = 1,
    EVENT_WAR_STOMP,
    EVENT_FIREBALL_VOLLEY,
    EVENT_CONFLAGRATION,
    EVENT_SUMMON_PLAYER
};

// 12435 - Razorgore the Untamed
struct boss_razorgore : public BossAI
{
    boss_razorgore(Creature* creature) : BossAI(creature, DATA_RAZORGORE), _isUnkillable(true), _usedFireball(false) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);

        events.ScheduleEvent(EVENT_CLEAVE, 10s, 20s);
        events.ScheduleEvent(EVENT_WAR_STOMP, 40s, 55s);
        events.ScheduleEvent(EVENT_FIREBALL_VOLLEY, 25s, 40s);
        events.ScheduleEvent(EVENT_CONFLAGRATION, 10s, 15s);
        events.ScheduleEvent(EVENT_SUMMON_PLAYER, 5s);
    }

    void OnCharmed(bool /*isNew*/) override
    {
        if (me->IsCharmed())
        {
            if (Unit* charmer = me->GetCharmerOrOwner())
                me->EngageWithTarget(charmer);
        }
        else if (instance->GetBossState(DATA_RAZORGORE) == IN_PROGRESS)
            DoZoneInCombat();
    }

    void SpellHit(WorldObject* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_CANCEL_BOB_POSSESSION && _isUnkillable)
        {
            _isUnkillable = false;
            me->RemoveAurasDueToSpell(SPELL_POSSESS);
            DoCastSelf(SPELL_WARMING_FLAMES, true);
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (damage >= me->GetHealth() && _isUnkillable)
        {
            damage = me->GetHealth() - 1;

            if (instance->GetData(DATA_DESTROYED_EGGS) < MAX_BLACK_DRAGON_EGGS && !_usedFireball)
            {
                _usedFireball = true;
                DoCastSelf(SPELL_FIREBALL, true);
                Talk(SAY_DEATH);
                me->DespawnOrUnsummon(3s, 7_days);

                instance->SetBossState(DATA_RAZORGORE, FAIL);
            }
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        me->DespawnOrUnsummon(0s, 7_days);
        instance->SetBossState(DATA_RAZORGORE, FAIL);
    }

    void JustDied(Unit* killer) override
    {
        if (instance->GetData(DATA_DESTROYED_EGGS) < MAX_BLACK_DRAGON_EGGS)
        {
            me->RemoveDynamicFlag(UNIT_DYNFLAG_LOOTABLE);
            return;
        }

        BossAI::JustDied(killer);
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsCharmed() || !UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CLEAVE:
                    DoCastVictim(SPELL_CLEAVE);
                    events.Repeat(8s, 22s);
                    break;
                case EVENT_WAR_STOMP:
                    DoCastSelf(SPELL_WAR_STOMP);
                    events.Repeat(25s, 35s);
                    break;
                case EVENT_FIREBALL_VOLLEY:
                    DoCastSelf(SPELL_FIREBALL_VOLLEY);
                    events.Repeat(25s, 35s);
                    break;
                case EVENT_CONFLAGRATION:
                    DoCastSelf(SPELL_CONFLAGRATION);
                    events.Repeat(15s, 30s);
                    break;
                case EVENT_SUMMON_PLAYER:
                    if (me->GetVictim() && me->GetDistance(me->GetVictim()) > 10.0f)
                        DoCastVictim(SPELL_SUMMON_PLAYER);
                    events.Repeat(5s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    bool _isUnkillable;
    bool _usedFireball;
};

// 14459 - Nefarian's Troops
struct npc_nefarians_troops : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void DoAction(int32 action) override
    {
        if (action == ACTION_INFORM_NEFARIANS_TROOPS)
            Talk(SAY_FLEE);
    }
};

// 14449 - Blackwing Orb Trigger
struct npc_blackwing_orb_trigger : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void SpellHit(WorldObject* /*caster*/, SpellInfo const* spellInfo) override
    {
        switch (spellInfo->Id)
        {
            case SPELL_FIREBALL:
                DoCastSelf(SPELL_EXPLODE_ORB_EFFECT, true);
                me->DespawnOrUnsummon(5s);
                break;
            case SPELL_USE_DRAGON_ORB:
                DoCastSelf(SPELL_POSSESS_COSMETIC);
                break;
            default:
                break;
        }
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_TRIGGER_POSSESS_COSMETIC)
            DoCastSelf(SPELL_POSSESS_COSMETIC);
    }
};

// 16604 - Blackwing Spell Marker
struct npc_blackwing_spell_marker : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    // Spells are guessed, and the caster is unknown
    void DoAction(int32 action) override
    {
        if (action == ACTION_INFORM_SPELL_MARKERS)
        {
            DoCastSelf(SPELL_CANCEL_BOB_POSSESSION);
            DoCastSelf(SPELL_NEFARIANS_TROOPS_FLEE);
        }
    }

    void SpellHit(WorldObject* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_EXPLODE_ORB_EFFECT)
            DoCastSelf(SPELL_EXPLOSION);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }
};

// 19832 - Possess
class spell_razorgore_possess : public AuraScript
{
    PrepareAuraScript(spell_razorgore_possess);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MIND_EXHAUSTION, SPELL_DRAGON_ORB, SPELL_POSSESS_COSMETIC });
    }

    void AfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* caster = GetCaster())
            caster->CastSpell(caster, SPELL_MIND_EXHAUSTION);

        GetTarget()->CastSpell(nullptr, SPELL_DRAGON_ORB);
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_DRAGON_ORB);
        GetTarget()->RemoveAurasDueToSpell(SPELL_POSSESS_COSMETIC);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_razorgore_possess::AfterApply, EFFECT_0, SPELL_AURA_MOD_POSSESS, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_razorgore_possess::AfterRemove, EFFECT_0, SPELL_AURA_MOD_POSSESS, AURA_EFFECT_HANDLE_REAL);
    }
};

// 23014 - Possess
class spell_razorgore_possess_cosmetic : public AuraScript
{
    PrepareAuraScript(spell_razorgore_possess_cosmetic);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DRAGON_ORB });
    }

    void AfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(nullptr, SPELL_DRAGON_ORB);
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_DRAGON_ORB);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_razorgore_possess_cosmetic::AfterApply, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_razorgore_possess_cosmetic::AfterRemove, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 19869 - Dragon Orb
class spell_razorgore_dragon_orb : public SpellScript
{
    PrepareSpellScript(spell_razorgore_dragon_orb);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MIND_EXHAUSTION, SPELL_POSSESS });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (!GetHitUnit()->HasAura(SPELL_MIND_EXHAUSTION))
            GetHitUnit()->CastSpell(nullptr, SPELL_POSSESS);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_razorgore_dragon_orb::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 19872 - Calm Dragonkin
class spell_razorgore_calm_dragonkin : public SpellScript
{
    PrepareSpellScript(spell_razorgore_calm_dragonkin);

    SpellCastResult CheckCast()
    {
        if (GetExplTargetUnit() && GetExplTargetUnit() == GetCaster())
            return SPELL_FAILED_BAD_TARGETS;

        return SPELL_CAST_OK;
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_razorgore_calm_dragonkin::CheckCast);
    }
};

// 19873 - Destroy Egg
class spell_razorgore_destroy_egg : public SpellScript
{
    PrepareSpellScript(spell_razorgore_destroy_egg);

    void HandleOnEffectHit(SpellEffIndex /*effIndex*/)
    {
        /// @todo: This should be in gameobject script
        if (GameObject* go = GetHitGObj())
            go->DespawnOrUnsummon(1s);

        if (Creature* caster = GetCaster()->ToCreature())
            caster->AI()->Talk(SAY_EGGS_BREAK);

        if (InstanceScript* instance = GetCaster()->GetInstanceScript())
            instance->SetData(DATA_RAZORGORE_EGGS, SPECIAL);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_razorgore_destroy_egg::HandleOnEffectHit, EFFECT_0, SPELL_EFFECT_ACTIVATE_OBJECT);
    }
};

void AddSC_boss_razorgore()
{
    RegisterBlackwingLairCreatureAI(boss_razorgore);
    RegisterBlackwingLairCreatureAI(npc_nefarians_troops);
    RegisterBlackwingLairCreatureAI(npc_blackwing_orb_trigger);
    RegisterBlackwingLairCreatureAI(npc_blackwing_spell_marker);
    RegisterSpellScript(spell_razorgore_possess);
    RegisterSpellScript(spell_razorgore_possess_cosmetic);
    RegisterSpellScript(spell_razorgore_dragon_orb);
    RegisterSpellScript(spell_razorgore_calm_dragonkin);
    RegisterSpellScript(spell_razorgore_destroy_egg);
}

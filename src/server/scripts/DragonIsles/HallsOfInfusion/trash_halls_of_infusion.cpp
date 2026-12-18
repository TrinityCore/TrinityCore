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
#include "SpellInfo.h"
#include "GridNotifiers.h"
#include "halls_of_infusion.h"

// ============================================================
// Р§РµСЂС‚РѕРіРё РќР°СЃС‹С‰РµРЅРёСЏ (Halls of Infusion, map 2527) вЂ” С‚СЂРёС€-РјРѕР±С‹.
// РЎРїРѕСЃРѕР±РЅРѕСЃС‚Рё РІР·СЏС‚С‹ СЃРѕ СЃС‚РѕРєРѕРІРѕРіРѕ СЃРµСЂРІРµСЂР° (wowhead spell IDs).
// РЎРєСЂРёРїС‚ РЅРµР№С‚СЂР°Р»РµРЅ Рє СЂРµР¶РёРјСѓ: СЂР°Р±РѕС‚Р°РµС‚ РѕРґРёРЅР°РєРѕРІРѕ РІ РѕР±С‹С‡РЅРѕРј
// (stock) Рё РІ СЃРѕР»Рѕ-LFG. РќРµ С‚СЂРѕРіР°РµС‚ СѓСЂРѕРЅ/РҐРџ РёРіСЂРѕРєР° вЂ” СЌС‚Рѕ СЂРѕР»СЊ
// РјРѕРґСѓР»СЏ player_balance РёР· РІРµС‚РєРё solodungeon.
// ============================================================

// --- Refti Defender (190340): С„СЂРѕРЅС‚Р°Р»СЊРЅС‹Р№ РђРѕР• + РєСЂРѕРІРѕС‚РµС‡РµРЅРёРµ ---
enum ReftiDefenderSpells
{
    SPELL_SPEAR_FLURRY = 393432,
    SPELL_GUSHING_WOUND = 393174
};

enum ReftiDefenderTexts
{
    TEXT_REFTI_AGGRO = 0 // More outsiders? These Halls will never fall to mortal interference!
};

struct npc_hoi_refti_defender : public ScriptedAI
{
    npc_hoi_refti_defender(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(TEXT_REFTI_AGGRO);
        _spearTimer = 6000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_spearTimer <= diff)
        {
            if (Unit* victim = me->GetVictim())
            {
                DoCast(victim, SPELL_SPEAR_FLURRY);
                DoCast(victim, SPELL_GUSHING_WOUND, true);
            }
            _spearTimer = 16000;
        }
        else
            _spearTimer -= diff;

        me->DoMeleeAttackIfReady();
    }

private:
    uint32 _spearTimer{ };
};

// --- Primalist Geomancer (190345): Earth Shield + Seismic Slam ---
enum GeomancerSpells
{
    SPELL_EARTH_SHIELD = 374066,
    SPELL_SEISMIC_SLAM = 374073
};

struct npc_hoi_primalist_geomancer : public ScriptedAI
{
    npc_hoi_primalist_geomancer(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _shieldTimer = 4000;
        _slamTimer = 12000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_shieldTimer <= diff)
        {
            if (Unit* ally = DoSelectLowestHpFriendly(20.0f, 1))
                DoCast(ally, SPELL_EARTH_SHIELD);
            else
                DoCastSelf(SPELL_EARTH_SHIELD);
            _shieldTimer = 20000;
        }
        else
            _shieldTimer -= diff;

        if (_slamTimer <= diff)
        {
            if (Unit* target = me->GetVictim())
                DoCast(target, SPELL_SEISMIC_SLAM);
            _slamTimer = 20000;
        }
        else
            _slamTimer -= diff;

        me->DoMeleeAttackIfReady();
    }

private:
    uint32 _shieldTimer{ };
    uint32 _slamTimer{ };
};

// --- Primalist Ravager (190348): Blasting Gust + Tailwind (Р°СѓСЂР°) ---
enum RavagerSpells
{
    SPELL_BLASTING_GUST = 374080,
    SPELL_TAILWIND = 374149
};

struct npc_hoi_primalist_ravager : public ScriptedAI
{
    npc_hoi_primalist_ravager(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoCastSelf(SPELL_TAILWIND, true);
        _gustTimer = 8000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_gustTimer <= diff)
        {
            DoCastAOE(SPELL_BLASTING_GUST);
            _gustTimer = 16000;
        }
        else
            _gustTimer -= diff;

        me->DoMeleeAttackIfReady();
    }

private:
    uint32 _gustTimer{ };
};

// --- Skulking Zealot (190359): Stealth + Cheap Shot + Rising Squall ---
enum ZealotSpells
{
    SPELL_STEALTH = 374612,
    SPELL_CHEAP_SHOT = 374615,
    SPELL_RISING_SQUALL = 374617
};

struct npc_hoi_skulking_zealot : public ScriptedAI
{
    npc_hoi_skulking_zealot(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _cheapShotTimer = 3000;
        _squallTimer = 10000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_cheapShotTimer <= diff)
        {
            if (Unit* target = me->GetVictim())
            {
                if (me->HasAura(SPELL_STEALTH) || target->HasUnitState(UNIT_STATE_CASTING))
                {
                    DoCast(target, SPELL_CHEAP_SHOT);
                    me->RemoveAurasDueToSpell(SPELL_STEALTH);
                }
            }
            _cheapShotTimer = 15000;
        }
        else
            _cheapShotTimer -= diff;

        if (_squallTimer <= diff)
        {
            DoCastSelf(SPELL_RISING_SQUALL, true);
            _squallTimer = 12000;
        }
        else
            _squallTimer -= diff;

        me->DoMeleeAttackIfReady();
    }

private:
    uint32 _cheapShotTimer{ };
    uint32 _squallTimer{ };
};

// --- Dazzling Dragonfly (190362): Dazzle + Evasive Flutter ---
enum DragonflySpells
{
    SPELL_DAZZLE = 374563,
    SPELL_EVASIVE_FLUTTER = 374578
};

struct npc_hoi_dazzling_dragonfly : public ScriptedAI
{
    npc_hoi_dazzling_dragonfly(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _dazzleTimer = 6000;
        _flutterTimer = 10000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_dazzleTimer <= diff)
        {
            DoCastAOE(SPELL_DAZZLE);
            _dazzleTimer = 14000;
        }
        else
            _dazzleTimer -= diff;

        if (_flutterTimer <= diff)
        {
            DoCastSelf(SPELL_EVASIVE_FLUTTER, true);
            _flutterTimer = 16000;
        }
        else
            _flutterTimer -= diff;

        me->DoMeleeAttackIfReady();
    }

private:
    uint32 _dazzleTimer{ };
    uint32 _flutterTimer{ };
};

// --- Curious Swoglet (190366): Gulp Swog Toxin (СЃС‚Р°РєР°СЋС‰РёР№СЃСЏ СЏРґ) ---
enum SwogletSpells
{
    SPELL_GULP_SWOG_TOXIN = 374389
};

struct npc_hoi_curious_swoglet : public ScriptedAI
{
    npc_hoi_curious_swoglet(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _toxinTimer = 5000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_toxinTimer <= diff)
        {
            if (Unit* target = me->GetVictim())
                DoCast(target, SPELL_GULP_SWOG_TOXIN);
            _toxinTimer = 8000;
        }
        else
            _toxinTimer -= diff;

        me->DoMeleeAttackIfReady();
    }

private:
    uint32 _toxinTimer{ };
};

// --- Flamecaller Aymi (190368): Magma Crush + Molten Subduction + Pyretic Burst ---
enum AymiSpells
{
    SPELL_CAUTERIZE = 374699,
    SPELL_MAGMA_CRUSH = 374753,
    SPELL_MOLTEN_SUBDUCTION = 374724,
    SPELL_PYRETIC_BURST = 374706
};

struct npc_hoi_flamecaller_aymi : public ScriptedAI
{
    npc_hoi_flamecaller_aymi(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _magmaTimer = 5000;
        _subductionTimer = 12000;
        _pyreticTimer = 18000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_magmaTimer <= diff)
        {
            DoCastAOE(SPELL_MAGMA_CRUSH);
            _magmaTimer = 14000;
        }
        else
            _magmaTimer -= diff;

        if (_subductionTimer <= diff)
        {
            if (Unit* target = me->GetVictim())
                DoCast(target, SPELL_MOLTEN_SUBDUCTION);
            _subductionTimer = 20000;
        }
        else
            _subductionTimer -= diff;

        if (_pyreticTimer <= diff)
        {
            if (Unit* target = me->GetVictim())
                DoCast(target, SPELL_PYRETIC_BURST);
            _pyreticTimer = 24000;
        }
        else
            _pyreticTimer -= diff;

        me->DoMeleeAttackIfReady();
    }

private:
    uint32 _magmaTimer{ };
    uint32 _subductionTimer{ };
    uint32 _pyreticTimer{ };
};

// --- Squallbringer Cyraz (190370): Gale Force Charge + Whirling Fury + Zephyr's Call ---
enum CyrazSpells
{
    SPELL_GALE_FORCE_CHARGE = 374863,
    SPELL_WHIRLING_FURY = 375079,
    SPELL_ZEPHYRS_CALL = 374823
};

struct npc_hoi_squallbringer_cyraz : public ScriptedAI
{
    npc_hoi_squallbringer_cyraz(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _chargeTimer = 7000;
        _furyTimer = 13000;
        _zephyrTimer = 20000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_chargeTimer <= diff)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
            {
                DoCast(target, SPELL_GALE_FORCE_CHARGE);
                AttackStart(target);
            }
            _chargeTimer = 18000;
        }
        else
            _chargeTimer -= diff;

        if (_furyTimer <= diff)
        {
            DoCastAOE(SPELL_WHIRLING_FURY);
            _furyTimer = 18000;
        }
        else
            _furyTimer -= diff;

        if (_zephyrTimer <= diff)
        {
            DoCastSelf(SPELL_ZEPHYRS_CALL, true);
            _zephyrTimer = 40000;
        }
        else
            _zephyrTimer -= diff;

        me->DoMeleeAttackIfReady();
    }

private:
    uint32 _chargeTimer{ };
    uint32 _furyTimer{ };
    uint32 _zephyrTimer{ };
};

// --- Primalist Earthshaker (190371): Rumbling Earth ---
enum EarthshakerSpells
{
    SPELL_RUMBLING_EARTH = 375384
};

struct npc_hoi_primalist_earthshaker : public ScriptedAI
{
    npc_hoi_primalist_earthshaker(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _earthTimer = 6000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_earthTimer <= diff)
        {
            DoCastAOE(SPELL_RUMBLING_EARTH);
            _earthTimer = 16000;
        }
        else
            _earthTimer -= diff;

        me->DoMeleeAttackIfReady();
    }

private:
    uint32 _earthTimer{ };
};

// --- Primalist Galesinger (190373): Thunderstorm + Wind Buffet ---
enum GalesingerSpells
{
    SPELL_THUNDERSTORM = 385141,
    SPELL_WIND_BUFFET = 385036
};

struct npc_hoi_primalist_galesinger : public ScriptedAI
{
    npc_hoi_primalist_galesinger(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _buffetTimer = 5000;
        _stormTimer = 12000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_buffetTimer <= diff)
        {
            if (Unit* target = me->GetVictim())
                DoCast(target, SPELL_WIND_BUFFET);
            _buffetTimer = 8000;
        }
        else
            _buffetTimer -= diff;

        if (_stormTimer <= diff)
        {
            DoCastAOE(SPELL_THUNDERSTORM);
            _stormTimer = 20000;
        }
        else
            _stormTimer -= diff;

        me->DoMeleeAttackIfReady();
    }

private:
    uint32 _buffetTimer{ };
    uint32 _stormTimer{ };
};

// --- Primalist Icecaller (190377): Ice Shards ---
enum IcecallerSpells
{
    SPELL_ICE_SHARDS = 375950,
    SPELL_REFRESHING_TIDES = 376171
};

struct npc_hoi_primalist_icecaller : public ScriptedAI
{
    npc_hoi_primalist_icecaller(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _shardsTimer = 3000;
        _tidesTimer = 15000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_shardsTimer <= diff)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                DoCast(target, SPELL_ICE_SHARDS);
            _shardsTimer = 7000;
        }
        else
            _shardsTimer -= diff;

        if (me->HealthBelowPct(85) && _tidesTimer <= diff)
        {
            if (Unit* ally = DoSelectLowestHpFriendly(20.0f, 1))
                DoCast(ally, SPELL_REFRESHING_TIDES);
            _tidesTimer = 25000;
        }
        else
            _tidesTimer -= diff;

        me->DoMeleeAttackIfReady();
    }

private:
    uint32 _shardsTimer{ };
    uint32 _tidesTimer{ };
};

// --- Glacial Proto-Dragon (190403): Oceanic Breath + Deep Chill ---
enum ProtoDragonSpells
{
    SPELL_DEEP_CHILL = 391634,
    SPELL_OCEANIC_BREATH = 375351
};

struct npc_hoi_glacial_proto_dragon : public ScriptedAI
{
    npc_hoi_glacial_proto_dragon(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _breathTimer = 8000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_breathTimer <= diff)
        {
            if (Unit* victim = me->GetVictim())
            {
                DoCast(victim, SPELL_OCEANIC_BREATH);
                DoCast(victim, SPELL_DEEP_CHILL, true);
            }
            _breathTimer = 20000;
        }
        else
            _breathTimer -= diff;

        me->DoMeleeAttackIfReady();
    }

private:
    uint32 _breathTimer{ };
};

// --- Infuser Sariya (190405): Aqueous Barrier + Flash Flood + Inundate ---
enum SariyaSpells
{
    SPELL_AQUEOUS_BARRIER = 377402,
    SPELL_FLASH_FLOOD = 390290,
    SPELL_INUNDATE = 388882
};

struct npc_hoi_infuser_sariya : public ScriptedAI
{
    npc_hoi_infuser_sariya(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoCastSelf(SPELL_AQUEOUS_BARRIER, true);
        _floodTimer = 10000;
        _inundateTimer = 20000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_floodTimer <= diff)
        {
            DoCastAOE(SPELL_FLASH_FLOOD);
            _floodTimer = 18000;
        }
        else
            _floodTimer -= diff;

        if (_inundateTimer <= diff)
        {
            DoCastAOE(SPELL_INUNDATE);
            _inundateTimer = 30000;
        }
        else
            _inundateTimer -= diff;

        me->DoMeleeAttackIfReady();
    }

private:
    uint32 _floodTimer{ };
    uint32 _inundateTimer{ };
};

// --- Aqua Rager (190407): Tidal Divergence (РґРµР»РµРЅРёРµ РЅР° Aqualings) ---
enum AquaRagerSpells
{
    SPELL_TIDAL_DIVERGENCE = 377341
};

struct npc_hoi_aqua_rager : public ScriptedAI
{
    npc_hoi_aqua_rager(Creature* creature) : ScriptedAI(creature) { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (!_diverged && me->HealthBelowPctDamaged(20, damage))
        {
            _diverged = true;
            DoCastSelf(SPELL_TIDAL_DIVERGENCE, true);
            me->DespawnOrUnsummon(1s);
        }
    }

private:
    bool _diverged = false;
};

// --- Primalist Shocktrooper (199037): Elemental Focus + Lightning Blast ---
enum ShocktrooperSpells
{
    SPELL_ELEMENTAL_FOCUS = 395694,
    SPELL_LIGHTNING_BLAST = 395690,
    SPELL_INFUSED_LIGHTNING = 395691
};

struct npc_hoi_primalist_shocktrooper : public ScriptedAI
{
    npc_hoi_primalist_shocktrooper(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _lightningTimer = 5000;
        _focusTimer = 14000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_lightningTimer <= diff)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                DoCast(target, me->HasAura(SPELL_ELEMENTAL_FOCUS) ? SPELL_INFUSED_LIGHTNING : SPELL_LIGHTNING_BLAST);
            _lightningTimer = 8000;
        }
        else
            _lightningTimer -= diff;

        if (_focusTimer <= diff)
        {
            DoCastSelf(SPELL_ELEMENTAL_FOCUS, true);
            _focusTimer = 25000;
        }
        else
            _focusTimer -= diff;

        me->DoMeleeAttackIfReady();
    }

private:
    uint32 _lightningTimer{ };
    uint32 _focusTimer{ };
};

// --- Containment Apparatus (190342): Containment Beam + Expulse ---
enum ContainmentSpells
{
    SPELL_CONTAINMENT_BEAM = 374020,
    SPELL_EXPULSE = 374045
};

struct npc_hoi_containment_apparatus : public ScriptedAI
{
    npc_hoi_containment_apparatus(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _beamTimer = 5000;
        _expulseTimer = 15000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_beamTimer <= diff)
        {
            if (Unit* target = me->GetVictim())
                DoCast(target, SPELL_CONTAINMENT_BEAM);
            _beamTimer = 13000;
        }
        else
            _beamTimer -= diff;

        if (_expulseTimer <= diff)
        {
            DoCastAOE(SPELL_EXPULSE);
            _expulseTimer = 25000;
        }
        else
            _expulseTimer -= diff;
    }

private:
    uint32 _beamTimer{ };
    uint32 _expulseTimer{ };
};

void AddSC_trash_halls_of_infusion()
{
    RegisterHallsOfInfusionCreatureAI(npc_hoi_refti_defender);
    RegisterHallsOfInfusionCreatureAI(npc_hoi_primalist_geomancer);
    RegisterHallsOfInfusionCreatureAI(npc_hoi_primalist_ravager);
    RegisterHallsOfInfusionCreatureAI(npc_hoi_skulking_zealot);
    RegisterHallsOfInfusionCreatureAI(npc_hoi_dazzling_dragonfly);
    RegisterHallsOfInfusionCreatureAI(npc_hoi_curious_swoglet);
    RegisterHallsOfInfusionCreatureAI(npc_hoi_flamecaller_aymi);
    RegisterHallsOfInfusionCreatureAI(npc_hoi_squallbringer_cyraz);
    RegisterHallsOfInfusionCreatureAI(npc_hoi_primalist_earthshaker);
    RegisterHallsOfInfusionCreatureAI(npc_hoi_primalist_galesinger);
    RegisterHallsOfInfusionCreatureAI(npc_hoi_primalist_icecaller);
    RegisterHallsOfInfusionCreatureAI(npc_hoi_glacial_proto_dragon);
    RegisterHallsOfInfusionCreatureAI(npc_hoi_infuser_sariya);
    RegisterHallsOfInfusionCreatureAI(npc_hoi_aqua_rager);
    RegisterHallsOfInfusionCreatureAI(npc_hoi_primalist_shocktrooper);
    RegisterHallsOfInfusionCreatureAI(npc_hoi_containment_apparatus);
}

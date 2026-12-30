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

#ifndef TRINITYCORE_BLACKWING_LAIR_H
#define TRINITYCORE_BLACKWING_LAIR_H

#include "CreatureAIImpl.h"

uint32 constexpr EncounterCount         = 8;

#define BWLScriptName "instance_blackwing_lair"
#define DataHeader    "BWL"

enum BWLDataTypes
{
    // Encounter States/Boss GUIDs
    DATA_RAZORGORE                      = 0,
    DATA_VAELASTRAZ_THE_CORRUPT         = 1,
    DATA_BROODLORD_LASHLAYER            = 2,
    DATA_FIREMAW                        = 3,
    DATA_EBONROC                        = 4,
    DATA_FLAMEGOR                       = 5,
    DATA_CHROMAGGUS                     = 6,
    DATA_NEFARIAN                       = 7,

    // Additional Data
    DATA_LORD_VICTOR_NEFARIUS,
    DATA_NEFARIANS_TROOPS,
    DATA_BLACKWING_ORB_TRIGGER,
    DATA_GO_ORB_OF_DOMINATION,
    DATA_GO_CHROMAGGUS_DOOR,
    DATA_RAZORGORE_EGGS,
    DATA_DESTROYED_EGGS,
    DATA_DRAKONID_BONES
};

enum BWLCreatureIds
{
    NPC_RAZORGORE                       = 12435,
    NPC_VAELASTRAZ                      = 13020,
    NPC_BROODLORD                       = 12017,
    NPC_FIREMAW                         = 11983,
    NPC_EBONROC                         = 14601,
    NPC_FLAMEGOR                        = 11981,
    NPC_CHROMAGGUS                      = 14020,
    NPC_VICTOR_NEFARIUS                 = 10162,
    NPC_NEFARIAN                        = 11583,

    // Razorgore
    NPC_MONSTER_GENERATOR               = 12434,
    NPC_SPELL_MARKER                    = 16604,
    NPC_NEFARIANS_TROOPS                = 14459,
    NPC_BLACKWING_ORB_TRIGGER           = 14449
};

enum BWLGameObjectIds
{
    GO_PORTCULLIS_RAZORGORE_1           = 176964,
    GO_PORTCULLIS_RAZORGORE_2           = 176965,
    GO_PORTCULLIS_VAELASTRASZ           = 179364,
    GO_PORTCULLIS_BROODLORD             = 179365,
    GO_PORTCULLIS_THREEDRAGONS          = 179115,
    GO_PORTCULLIS_CHROMAGGUS            = 179117, // Door after you kill him, not the one for his room
    GO_CHROMAGGUS_LEVER                 = 179148,
    GO_CHROMAGGUS_DOOR                  = 179116,
    GO_PORTCULLIS_NEFARIAN              = 176966,
    GO_SUPPRESSION_DEVICE               = 179784,
    GO_DRAKONID_BONES                   = 179804,
    GO_ORB_OF_DOMINATION                = 177808
};

enum BWLEvents
{
    EVENT_SPAWN_EGGS_DEFENDERS          = 1,
    EVENT_RESET_RAZORGORE_ENCOUNTER     = 2,
    EVENT_RESPAWN_NEFARIUS              = 3,
    EVENT_TRIGGER_POSSESS_COSMETIC      = 8302
};

enum BWLSpawnGroups
{
    SPAWN_GROUP_RAZORGORE               = 423,
    SPAWN_GROUP_GRETHOK                 = 424,
    SPAWN_GROUP_GUARDSMAN_1             = 425,
    SPAWN_GROUP_GUARDSMAN_2             = 426,
    SPAWN_GROUP_ORB_TRIGGER             = 427,
    SPAWN_GROUP_RAZORGORE_EGGS          = 428,
    SPAWN_GROUP_ORB_OF_DOMINATION       = 429
};

enum BWLMisc
{
    ACTION_INFORM_NEFARIANS_TROOPS      = 1445900,
    ACTION_INFORM_SPELL_MARKERS         = 1660400,
    ACTION_TRIGGER_POSSESS_COSMETIC     = 1444900,
    MAX_BLACK_DRAGON_EGGS               = 30
};

enum BWLSpells
{
    SPELL_SUMMON_LEGIONNAIRE            = 19826,
    SPELL_SUMMON_MAGE                   = 19827,
    SPELL_SUMMON_DRAGONSPAWN            = 19828
};

template <class AI, class T>
inline AI* GetBlackwingLairAI(T* obj)
{
    return GetInstanceAI<AI>(obj, BWLScriptName);
}

#define RegisterBlackwingLairCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetBlackwingLairAI)
#define RegisterBlackwingLairGameObjectAI(ai_name) RegisterGameObjectAIWithFactory(ai_name, GetBlackwingLairAI)

#endif

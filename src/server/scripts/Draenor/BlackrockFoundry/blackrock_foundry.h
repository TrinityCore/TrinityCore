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

#ifndef _Blackrock_foundry_h__
#define _Blackrock_foundry_h__

#include "CreatureAIImpl.h"

constexpr char const* DataHeader = "BRF";
constexpr char const* BRFScriptName = "instance_blackrock_foundry";

constexpr uint32 EncounterCount = 10;

enum BlackrockFoundryDataTypes
{
    // Encounters
    DATA_OREGORGER_THE_DEVOURER        = 0,
    DATA_GRUUL_BRF                     = 1,
    DATA_HANSGAR_AND_FRANZOK           = 2,
    DATA_BEASTLORD_DARMAC              = 3,
    DATA_FLAMEBENDER_KAGRAZ            = 4,
    DATA_OPERATOR_THOGAR               = 5,
    DATA_BLAST_FURNACE                 = 6,
    DATA_KROMOG_LEGEND_OF_THE_MOUNTAIN = 7,
    DATA_THE_IRON_MAIDENS              = 8,
    DATA_BLACKHAND                     = 9
};

enum BlackrockFoundryCreatureIds
{
    // Bosses
    BOSS_OREGORGER_THE_DEVOURER        = 77182,
    BOSS_GRUUL_BRF                     = 76877,
    BOSS_HANSGAR                       = 76973,
    BOSS_FRANZOK                       = 76974,
    BOSS_BEASTLORD_DARMAC              = 76865,
    BOSS_FLAMEBENDER_KAGRAZ            = 76814,
    BOSS_OPERATOR_THOGAR               = 76906,
    BOSS_BLAST_FURNACE                 = 76809,
    BOSS_KROMOG_LEGEND_OF_THE_MOUNTAIN = 77692,
    BOSS_ADMIRAL_GARAN                 = 77557,
    BOSS_MARAK_THE_BLOODED             = 77477,
    BOSS_ENFORCER_SORKA                = 77231,
    BOSS_BLACKHAND                     = 77325
};

enum BlackrockFoundryGameObjectIds
{
    GO_SPIKE_DOOR = 230930
};

template <class AI, class T>
inline AI* GetBlackrockFoundryAI(T* obj)
{
    return GetInstanceAI<AI>(obj, BRFScriptName);
}

#define RegisterBlackrockFoundryCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetBlackrockFoundryAI)

#endif // _Blackrock_foundry_h__

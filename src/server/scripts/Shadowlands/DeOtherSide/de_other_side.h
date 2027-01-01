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

#ifndef _De_Other_Side_h__
#define _De_Other_Side_h__

#include "CreatureAIImpl.h"

constexpr char const* DataHeader = "DOS";
constexpr char const* DOSScriptName = "instance_de_other_side";

constexpr uint32 const EncounterCount = 4;

enum DOSDataTypes
{
    // Encounters
    DATA_HAKKAR_THE_SOULFLAYER = 0,
    DATA_THE_MANASTORMS        = 1,
    DATA_DEALER_XYEXA          = 2,
    DATA_MUEHZALA              = 3,

    DATA_MILLIFICENT_MANASTORM,
    DATA_MILLHOUSE_MANASTORM
};

enum DOSCreatureIds
{
    // Bosses
    BOSS_HAKKAR_THE_SOULFLAYER = 164558,
    BOSS_MILLIFICENT_MANASTORM = 164555,
    BOSS_MILLHOUSE_MANASTORM   = 164556,
    BOSS_DEALER_XYEXA          = 164450,
    BOSS_MUEHZALA              = 166608
};

template <class AI, class T>
inline AI* GetDeOtherSideAI(T* obj)
{
    return GetInstanceAI<AI>(obj, DOSScriptName);
}

#define RegisterDeOtherSideCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetDeOtherSideAI)

#endif // _De_Other_Side_h__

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

#include "AreaBoundary.h"
#include "ScriptMgr.h"
#include "de_other_side.h"
#include "InstanceScript.h"

BossBoundaryData const boundaries =
{
    { DATA_DEALER_XYEXA, new ZRangeBoundary(-47.0f, -40.0f) }
};

static constexpr ObjectData creatureData[] =
{
    { BOSS_HAKKAR_THE_SOULFLAYER, DATA_HAKKAR_THE_SOULFLAYER },
    { BOSS_MILLIFICENT_MANASTORM, DATA_MILLIFICENT_MANASTORM },
    { BOSS_MILLHOUSE_MANASTORM,   DATA_MILLHOUSE_MANASTORM   },
    { BOSS_DEALER_XYEXA,          DATA_DEALER_XYEXA          },
    { BOSS_MUEHZALA,              DATA_MUEHZALA              }
};

static constexpr DungeonEncounterData const encounters[] =
{
    { DATA_HAKKAR_THE_SOULFLAYER, {{ 2394 }} },
    { DATA_THE_MANASTORMS,        {{ 2395 }} },
    { DATA_DEALER_XYEXA,          {{ 2396 }} },
    { DATA_MUEHZALA,              {{ 2400 }} }
};

class instance_de_other_side : public InstanceMapScript
{
public:
    instance_de_other_side() : InstanceMapScript(DOSScriptName, 2291) { }

    struct instance_de_other_side_InstanceMapScript : public InstanceScript
    {
        instance_de_other_side_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadObjectData(creatureData, { });
            LoadBossBoundaries(boundaries);
            LoadDungeonEncounterData(encounters);
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_de_other_side_InstanceMapScript(map);
    }
};

void AddSC_instance_de_other_side()
{
    new instance_de_other_side();
}

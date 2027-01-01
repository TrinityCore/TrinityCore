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
#include "InstanceScript.h"
#include "ScriptMgr.h"
#include "blackrock_foundry.h"

BossBoundaryData const boundaries =
{
    { DATA_GRUUL_BRF, new CircleBoundary(Position(373.618f, 3583.098f, 279.754f), 65.0f) }
};

static constexpr ObjectData creatureData[] =
{
    { BOSS_GRUUL_BRF, DATA_GRUUL_BRF }
};

static constexpr DoorData doorData[] =
{
    { GO_SPIKE_DOOR, DATA_GRUUL_BRF,  EncounterDoorBehavior::OpenWhenNotInProgress },
};

static constexpr DungeonEncounterData encounters[] =
{
    { DATA_OREGORGER_THE_DEVOURER,        {{ 1696 }} },
    { DATA_GRUUL_BRF,                     {{ 1691 }} },
    { DATA_HANSGAR_AND_FRANZOK,           {{ 1693 }} },
    { DATA_BEASTLORD_DARMAC,              {{ 1694 }} },
    { DATA_FLAMEBENDER_KAGRAZ,            {{ 1689 }} },
    { DATA_OPERATOR_THOGAR,               {{ 1692 }} },
    { DATA_BLAST_FURNACE,                 {{ 1690 }} },
    { DATA_KROMOG_LEGEND_OF_THE_MOUNTAIN, {{ 1713 }} },
    { DATA_THE_IRON_MAIDENS,              {{ 1695 }} },
    { DATA_BLACKHAND,                     {{ 1704 }} }
};

class instance_blackrock_foundry : public InstanceMapScript
{
public:
    instance_blackrock_foundry() : InstanceMapScript("instance_blackrock_foundry", 1205) { }

    struct instance_blackrock_foundry_InstanceMapScript : public InstanceScript
    {
        instance_blackrock_foundry_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadObjectData(creatureData, { });
            LoadDoorData(doorData);
            LoadBossBoundaries(boundaries);
            LoadDungeonEncounterData(encounters);
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_blackrock_foundry_InstanceMapScript(map);
    }
};

void AddSC_instance_blackrock_foundry()
{
    new instance_blackrock_foundry();
}

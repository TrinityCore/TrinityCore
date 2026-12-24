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

#include "PremadeGroupsMgr.h"
#include "ConditionMgr.h"
#include "DB2Stores.h"
#include "DB2Structure.h"
#include "LFG.h"
#include "LFGPackets.h"
#include "Player.h"

/// Fills the LfgListUpdateBlacklist blacklist with activities which cannot be used by the player
/// @param blacklist The blacklist of the LfgListUpdateBlacklist packet that will be filled with the data
/// @param player The player for which the blacklist is being filled
void PremadeGroupsMgr::BuildLfgListBlacklistForPlayer(std::vector<WorldPackets::LFG::LfgListBlacklistActivity>& blacklist, Player const* player)
{
    if (!player)
        return;

    for (GroupFinderActivityEntry const* activity : sGroupFinderActivityStore)
    {
        // Check if the player's level is below the maximimum level
        if (activity->MaxLevel > 0 && player->GetLevel() > static_cast<uint32>(activity->MaxLevel))
        {
            blacklist.push_back({ .ActivityID = activity->ID, .Reason = lfg::LFG_LOCKSTATUS_TOO_HIGH_LEVEL });
            continue;
        }

        // @todo: there is currently no way to reliably determine the exact reason why a PlayerCondition has failed
        // (i.e. a seasonal dungeon is not in season). For now we resort to LFG_LOCKSTATUS_ATTUNEMENT_TOO_LOW_LEVEL as it
        // covers most cases according to sniffs

        // Check if the player condition is met
        if (!ConditionMgr::IsPlayerMeetingCondition(player, activity->PlayerConditionID))
        {
            blacklist.push_back({ .ActivityID = activity->ID, .Reason = lfg::LFG_LOCKSTATUS_ATTUNEMENT_TOO_LOW_LEVEL });
            continue;
        }

        // Check if the map difficulty conditions are met
        if (MapDifficultyEntry const* mapDifficulty = sDB2Manager.GetMapDifficultyData(activity->MapID, static_cast<Difficulty>(activity->DifficultyID)))
        {
            if (DB2Manager::MapDifficultyConditionsContainer const* mapDifficultyConditions = sDB2Manager.GetMapDifficultyConditions(mapDifficulty->ID))
            {
                for (auto&& itr : *mapDifficultyConditions)
                {
                    if (!ConditionMgr::IsPlayerMeetingCondition(player, itr.second->ID))
                    {
                        blacklist.push_back({ .ActivityID = activity->ID, .Reason = lfg::LFG_LOCKSTATUS_ATTUNEMENT_TOO_LOW_LEVEL });
                        break;
                    }
                }
            }
        }
    }
}

PremadeGroupsMgr* PremadeGroupsMgr::instance()
{
    static PremadeGroupsMgr instance;
    return &instance;
}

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

#ifndef TRINITYCORE_WARBAND_GROUP_MGR_H
#define TRINITYCORE_WARBAND_GROUP_MGR_H

#include "CharacterPackets.h"
#include "DatabaseEnvFwd.h"
#include <memory>
#include <span>
#include <string_view>

class WorldSession;
struct WarbandGroupState;

class TC_GAME_API WarbandGroupMgr
{
public:
    explicit WarbandGroupMgr(WorldSession* owner);

    void LoadAccountGroups(PreparedQueryResult groupsAndMembersResult, PreparedQueryResult accountsResult);
    void EnsureDefaultGroup(std::span<ObjectGuid const> characters, std::string_view defaultName);
    bool ReplaceGroups(std::vector<WorldPackets::Character::WarbandGroup> const& groups);
    std::vector<WorldPackets::Character::WarbandGroup> GetGroups() const;
    void RemoveInvalidCharacters();
    static void Update(uint32 diff);
    static bool Flush();

private:
    void PruneInvalidCharacters();
    void QueueSave();
    static void StartSave(std::shared_ptr<WarbandGroupState> const& state);

    WorldSession* _owner;
    std::shared_ptr<WarbandGroupState> _state;
};

#endif // TRINITYCORE_WARBAND_GROUP_MGR_H

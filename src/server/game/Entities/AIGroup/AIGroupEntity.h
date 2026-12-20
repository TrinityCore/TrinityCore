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

#ifndef TRINITYCORE_AI_GROUP_ENTITY_H
#define TRINITYCORE_AI_GROUP_ENTITY_H

#include "AIGroupScript.h"
#include "Object.h"

#include <unordered_map>
#include <unordered_set>
#include <vector>

class Creature;
class Map;

class TC_GAME_API AIGroup
{
    public:
        AIGroup();
        ~AIGroup() = default;

        static AIGroup* GetAIGroup(Creature* creature);
        static AIGroup* GetAIGroup(GameObject* gameObject);
        static AIGroup* GetAIGroupByMainMemberGuid(Map* map, ObjectGuid::LowType mainMemberGuid, AIGroupMemberType mainMemberType);

        static void AddAIGroup(std::unique_ptr<AIGroup> group);
        static void AddUnitToAIGroup(WorldObject* unit);
        static void RemoveUnitFromAIGroup(WorldObject* unit);

        bool Create(WorldObject* mainMember);
        void Update(uint32 diff);
        void SetMap(Map* map) { _map = map; }
        Map* GetMap() const { return _map; }
        bool IsEmpty() const { return _members.empty(); }
        void AddMember(WorldObject* member, AIGroupMemberType memberType);
        void RemoveMember(WorldObject* member, AIGroupMemberType memberType);

        static void TriggerSpawnEvents(WorldObject* unit, AIGroupScript* script);

        ObjectGuid::LowType GetMainMemberGuid() const { return _mainMemberGuid; }
        AIGroupMemberType GetMainMemberType() const { return _mainMemberType; }
        uint32 GetCurrentActionSet() const { return _currentActionSet; }
        AIGroupScript* GetScript() { return &_script; }
        std::vector<WorldObject*> GetMembers(AIGroupUnit unit, AIGroupMemberType memberType) const;

        void SetCurrentActionSet(uint32 actionSetId);

    private:
        struct AIGroupMemberInfo
        {
            Creature* Creature = nullptr;
            GameObject* GameObject = nullptr;
            ObjectGuid::LowType SpawnId = 0;
            AIGroupMemberType Type = AIGroupMemberType::Creature;
        };

        static AIGroupMemberInfo GetAIGroupMemberInfo(WorldObject* member);
        bool HasMember(WorldObject* member, AIGroupMemberType memberType) const;

        ObjectGuid::LowType _mainMemberGuid = 0;
        AIGroupMemberType _mainMemberType = AIGroupMemberType::Creature;
        uint32 _currentActionSet = 0;
        Map* _map = nullptr;
        AIGroupScript _script;
        std::unordered_map<AIGroupMemberType, std::unordered_set<WorldObject*>> _members;
};

#endif

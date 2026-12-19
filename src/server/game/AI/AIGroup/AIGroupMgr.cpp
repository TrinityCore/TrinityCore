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

#include "AIGroupMgr.h"
#include "DatabaseEnv.h"
#include "DBCStores.h"
#include "GameObject.h"
#include "Log.h"
#include "NamedPointMgr.h"
#include "ObjectMgr.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "WaypointManager.h"

#include <limits>

AIGroupMgr* AIGroupMgr::Instance()
{
    static AIGroupMgr instance;
    return &instance;
}

void AIGroupMgr::LoadAIGroupMembersFromDB()
{
    uint32 oldMSTime = getMSTime();

    _groupMembers.clear();
    _mainMemberGuidByMember.clear();

    WorldDatabasePreparedStatement* stmt = WorldDatabase.GetPreparedStatement(WORLD_SEL_AI_GROUP_MEMBERS);
    PreparedQueryResult result = WorldDatabase.Query(stmt);
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 AI group members. DB table `ai_group_members` is empty.");
        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();
        ObjectGuid::LowType mainMemberGuid = fields[0].GetUInt32();
        ObjectGuid::LowType memberGuid = fields[1].GetUInt32();
        uint8 memberType = fields[2].GetUInt8();
        uint8 unit = fields[3].GetUInt8();

        CreatureData const* mainMember = sObjectMgr->GetCreatureData(mainMemberGuid);
        if (!mainMember)
        {
            TC_LOG_ERROR("sql.sql", "Table `ai_group_members` references missing main creature spawn {}. Row skipped.", mainMemberGuid);
            continue;
        }

        AIGroupMemberType type;
        switch (memberType)
        {
            case uint8(AIGroupMemberType::Creature):
            {
                CreatureData const* memberData = sObjectMgr->GetCreatureData(memberGuid);
                if (!memberData)
                {
                    TC_LOG_ERROR("sql.sql", "Table `ai_group_members` references missing creature spawn {}. Row skipped.", memberGuid);
                    continue;
                }
                if (memberData->mapId != mainMember->mapId)
                {
                    TC_LOG_ERROR("sql.sql", "Table `ai_group_members` assigns creature spawn {} from map {} to main member {} on map {}. Row skipped.",
                        memberGuid, memberData->mapId, mainMemberGuid, mainMember->mapId);
                    continue;
                }
                type = AIGroupMemberType::Creature;
                break;
            }
            case uint8(AIGroupMemberType::GameObject):
            {
                GameObjectData const* memberData = sObjectMgr->GetGameObjectData(memberGuid);
                if (!memberData)
                {
                    TC_LOG_ERROR("sql.sql", "Table `ai_group_members` references missing gameobject spawn {}. Row skipped.", memberGuid);
                    continue;
                }
                if (memberData->mapId != mainMember->mapId)
                {
                    TC_LOG_ERROR("sql.sql", "Table `ai_group_members` assigns gameobject spawn {} from map {} to main member {} on map {}. Row skipped.",
                        memberGuid, memberData->mapId, mainMemberGuid, mainMember->mapId);
                    continue;
                }
                type = AIGroupMemberType::GameObject;
                break;
            }
            default:
                TC_LOG_ERROR("sql.sql", "Table `ai_group_members` has invalid member type {}. Row skipped.", memberType);
                continue;
        }

        if (unit == uint8(AIGroupUnit::RandomUnit) || unit == uint8(AIGroupUnit::AllUnits) || unit >= uint8(AIGroupUnit::Max))
        {
            TC_LOG_ERROR("sql.sql", "Table `ai_group_members` has invalid AIGroupUnit {}. Row skipped.", unit);
            continue;
        }

        _groupMembers[mainMemberGuid].push_back({ memberGuid, type, AIGroupUnit(unit) });
        _mainMemberGuidByMember[memberGuid].try_emplace(type, mainMemberGuid);
        ++count;
    } while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded {} AI group members in {} ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void AIGroupMgr::LoadSpawnEventListsFromDB()
{
    uint32 oldMSTime = getMSTime();

    _spawnEventList.clear();

    WorldDatabasePreparedStatement* stmt = WorldDatabase.GetPreparedStatement(WORLD_SEL_SPAWN_EVENT_LIST);
    PreparedQueryResult result = WorldDatabase.Query(stmt);
    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 spawn events. DB table `spawn_event_list` is empty.");
        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();

        SpawnEventListHolder event;

        event.MainMemberGuid = fields[0].GetUInt32();
        uint8 memberType = fields[1].GetUInt8();
        event.Index = fields[2].GetUInt8();
        event.Chance = fields[3].GetUInt8();
        uint8 eventType = fields[4].GetUInt8();
        event.EventParam1 = fields[5].GetUInt32();
        event.EventParam2 = fields[6].GetUInt32();
        event.ActionSetId = fields[7].GetUInt32();

        switch (memberType)
        {
            case uint8(AIGroupMemberType::Creature):
                if (!sObjectMgr->GetCreatureData(event.MainMemberGuid))
                {
                    TC_LOG_ERROR("sql.sql", "Table `spawn_event_list` references missing creature spawn {}. Row skipped.", event.MainMemberGuid);
                    continue;
                }
                event.MemberType = AIGroupMemberType::Creature;
                break;
            case uint8(AIGroupMemberType::GameObject):
                if (!sObjectMgr->GetGameObjectData(event.MainMemberGuid))
                {
                    TC_LOG_ERROR("sql.sql", "Table `spawn_event_list` references missing gameobject spawn {}. Row skipped.", event.MainMemberGuid);
                    continue;
                }
                event.MemberType = AIGroupMemberType::GameObject;
                break;
            default:
                TC_LOG_ERROR("sql.sql", "Table `spawn_event_list` has invalid member type {}. Row skipped.", memberType);
                continue;
        }

        if (!event.Chance || event.Chance > 100)
        {
            TC_LOG_ERROR("sql.sql", "Table `spawn_event_list` (MainMemberGUID: {}, Index: {}) has invalid Chance ({}). Row skipped.",
                event.MainMemberGuid, event.Index, event.Chance);
            continue;
        }

        if (eventType >= uint8(EventTypes::Max))
        {
            TC_LOG_ERROR("sql.sql", "Table `spawn_event_list` (MainMemberGUID: {}, Index: {}) has invalid EventType ({}). Row skipped.",
                event.MainMemberGuid, event.Index, eventType);
            continue;
        }
        event.EventType = EventTypes(eventType);

        if (!event.ActionSetId || _actionSetMap.find(event.ActionSetId) == _actionSetMap.end())
        {
            TC_LOG_ERROR("sql.sql", "Table `spawn_event_list` (MainMemberGUID: {}, Index: {}) references an invalid ActionSetId ({}). Row skipped.",
                event.MainMemberGuid, event.Index, event.ActionSetId);
            continue;
        }

        _spawnEventList[event.MainMemberGuid][event.MemberType].push_back(event);
        ++count;
    }
    while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded {} spawn events in {} ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void AIGroupMgr::LoadActionSetsFromDB()
{
    uint32 oldMSTime = getMSTime();

    _actionSetMap.clear();

    WorldDatabasePreparedStatement* stmt = WorldDatabase.GetPreparedStatement(WORLD_SEL_ACTION_SET);
    PreparedQueryResult result = WorldDatabase.Query(stmt);

    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 action sets. DB table `action_set` is empty!");
        return;
    }

    uint32 count = 0;

    do
    {
        ActionSetActionHolder actionHolder;

        Field* fields = result->Fetch();

        actionHolder.Id = fields[0].GetUInt32();
        actionHolder.Index = fields[1].GetUInt16();
        actionHolder.Type = fields[2].GetUInt16();
        actionHolder.Unit = fields[3].GetUInt8();
        actionHolder.Point = fields[4].GetUInt32();
        actionHolder.Path = fields[5].GetUInt32();
        actionHolder.TimeA = fields[6].GetUInt32();
        actionHolder.MoveSpeed = fields[7].GetUInt8();
        actionHolder.StringId = fields[8].GetString();
        actionHolder.TimeB = fields[9].GetUInt32();
        actionHolder.LinearPath = fields[10].GetUInt8();
        actionHolder.CircularPath = fields[11].GetUInt8();
        actionHolder.FlightPath = fields[12].GetUInt8();
        actionHolder.Extra0 = fields[13].GetDouble();
        actionHolder.Extra1 = fields[14].GetDouble();
        actionHolder.Extra2 = fields[15].GetDouble();
        actionHolder.Extra3 = fields[16].GetDouble();
        actionHolder.Extra4 = fields[17].GetDouble();
        actionHolder.Flags = fields[18].GetUInt32();
        actionHolder.TargetType = fields[19].GetUInt8();
        actionHolder.TargetParam1 = fields[20].GetUInt32();
        actionHolder.TargetParam2 = fields[21].GetUInt32();
        actionHolder.TargetParam3 = fields[22].GetUInt32();
        actionHolder.TargetParam4 = fields[23].GetUInt32();

        if (actionHolder.Unit && actionHolder.Unit >= uint8(AIGroupUnit::Max))
        {
            TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) has invalid Unit ({}), skipped.",
                actionHolder.Id, actionHolder.Index, actionHolder.Unit);
            continue;
        }

        if (actionHolder.Point && !sNamedPointMgr->GetNamedPoint(actionHolder.Point))
        {
            TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) has invalid Point ({}), skipped.",
                actionHolder.Id, actionHolder.Index, actionHolder.Point);
            continue;
        }

        if (actionHolder.Path && !sWaypointMgr->GetPath(actionHolder.Path))
        {
            TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) has invalid Path ({}), skipped.",
                actionHolder.Id, actionHolder.Index, actionHolder.Path);
            continue;
        }

        if (actionHolder.TimeB && actionHolder.TimeA > actionHolder.TimeB)
        {
            TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) has invalid TimeA ({}), greater than TimeB ({}), skipped.",
                actionHolder.Id, actionHolder.Index, actionHolder.TimeA, actionHolder.TimeB);
            continue;
        }

        if (actionHolder.MoveSpeed >= uint8(MoveSpeed::Max))
        {
            TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) has invalid MoveSpeed ({}), skipped.",
                actionHolder.Id, actionHolder.Index, actionHolder.MoveSpeed);
            continue;
        }

        if (!IsActionValid(actionHolder))
            continue;

        if (!IsActionFlagsValid(actionHolder))
            continue;

        AIGroupActionSet& actionSet = _actionSetMap[actionHolder.Id];
        if (actionSet.empty())
            ++count;
        actionSet.push_back(actionHolder);
    }
    while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded {} action sets in {} ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void AIGroupMgr::LoadActionSetsPropertiesFromDB()
{
    uint32 oldMSTime = getMSTime();

    _actionSets.clear();

    WorldDatabasePreparedStatement* stmt = WorldDatabase.GetPreparedStatement(WORLD_SEL_ACTION_SET_PROPERTIES);
    PreparedQueryResult result = WorldDatabase.Query(stmt);

    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 action set names. DB table `action_set_properties` is empty!");
        return;
    }

    uint32 count = 0;

    do
    {
        ActionSetHolder set;

        Field* fields = result->Fetch();

        set.Id = fields[0].GetUInt32();
        set.Flags = fields[1].GetUInt32();
        set.Priority = fields[2].GetUInt8();
        set.Name = fields[3].GetString();

        if (_actionSetMap.find(set.Id) == _actionSetMap.end())
        {
            TC_LOG_ERROR("sql.sql", "Table `action_set_properties` (Id: {}) has no corresponding entry in `action_set`, skipped.", set.Id);
            continue;
        }

        if (set.Flags & ~uint32(ActionSetFlags::ActionSetFlagsAll))
        {
            TC_LOG_ERROR("sql.sql", "Table `action_set_properties` (Id: {}) has invalid Flags ({}).",
                set.Id, set.Flags);
        }

        if (set.Priority >= uint8(ActionSetPriorityType::Max))
        {
            TC_LOG_ERROR("sql.sql", "Table `action_set_properties` (Id: {}) has invalid Priority ({}), skipped.",
                set.Id, set.Priority);
            continue;
        }

        _actionSets[set.Id] = std::move(set);

        ++count;
    }
    while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded {} action set names in {} ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void AIGroupMgr::LoadRandomActionSetsFromDB()
{
    uint32 oldMSTime = getMSTime();

    _randomActionSetMap.clear();

    WorldDatabasePreparedStatement* stmt = WorldDatabase.GetPreparedStatement(WORLD_SEL_RANDOM_ACTION_SET);
    PreparedQueryResult result = WorldDatabase.Query(stmt);

    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 random action sets. DB table `random_action_set` is empty!");
        return;
    }

    uint32 count = 0;

    do
    {
        Field* fields = result->Fetch();

        RandomActionSetHolder randomActionSetHolder;

        randomActionSetHolder.Id = fields[0].GetUInt32();
        randomActionSetHolder.Index = fields[1].GetUInt16();
        randomActionSetHolder.Probability = fields[2].GetFloat();
        randomActionSetHolder.ActionSetId = fields[3].GetUInt32();

        if (!randomActionSetHolder.ActionSetId || _actionSetMap.find(randomActionSetHolder.ActionSetId) == _actionSetMap.end())
        {
            TC_LOG_ERROR("sql.sql", "Table `random_action_set` (Id: {}, Index: {}) references an invalid ActionSetId ({}), skipped.",
                randomActionSetHolder.Id, randomActionSetHolder.Index, randomActionSetHolder.ActionSetId);
            continue;
        }

        AIGroupRandomActionSet& randomActionSet = _randomActionSetMap[randomActionSetHolder.Id];
        if (randomActionSet.empty())
            ++count;
        randomActionSet.push_back(randomActionSetHolder);
    }
    while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded {} random action sets in {} ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void AIGroupMgr::LoadActionTriggersFromDB()
{
    uint32 oldMSTime = getMSTime();

    _triggersMap.clear();

    WorldDatabasePreparedStatement* stmt = WorldDatabase.GetPreparedStatement(WORLD_SEL_ACTION_TRIGGERS);
    PreparedQueryResult result = WorldDatabase.Query(stmt);

    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 action triggers. DB table `action_triggers` is empty!");
        return;
    }

    uint32 count = 0;

    do
    {
        ActionTriggersHolder triggers;

        Field* fields = result->Fetch();

        triggers.Id = fields[0].GetUInt32();
        triggers.Index = fields[1].GetUInt16();
        triggers.Chance = fields[2].GetUInt8();
        triggers.Flags = fields[3].GetUInt32();
        triggers.CombatCondition = fields[4].GetInt32();
        triggers.TriggerId = fields[5].GetUInt8();
        triggers.TriggerParam1 = fields[6].GetUInt32();
        triggers.TriggerParam2 = fields[7].GetUInt32();
        triggers.ActionSetId = fields[8].GetUInt32();
        triggers.RepeatMin = fields[9].GetUInt32();
        triggers.RepeatMax = fields[10].GetUInt32();

        if (!IsTriggerAllowed(static_cast<ActionTriggers>(triggers.TriggerId)))
        {
            TC_LOG_ERROR("sql.sql", "Table `action_triggers` (Id: {}, Index: {}) has invalid TriggerId ({}), skipped.",
                triggers.Id, triggers.Index, triggers.TriggerId);
            continue;
        }

        ActionTriggerTypeInfo const& triggerType = StaticActionTriggerTypeData[triggers.TriggerId];

        if (!triggers.Chance || triggers.Chance > 100)
        {
            TC_LOG_ERROR("sql.sql", "Table `action_triggers` (Id: {}, Index: {}) with trigger {} has an invalid Chance ({}), skipped.",
                triggers.Id, triggers.Index, triggerType.Name, triggers.Chance);
            continue;
        }

        if (triggers.Flags & ~ActionTriggersFlagsAll)
        {
            TC_LOG_ERROR("sql.sql", "Table `action_triggers` (Id: {}, Index: {}) with trigger {} has invalid Flags ({}).",
                triggers.Id, triggers.Index, triggerType.Name, triggers.Flags);
        }

        if ((triggers.Flags & NotRepeatable) && IsTriggerNotRepeatable(ActionTriggers(triggers.TriggerId)))
        {
            TC_LOG_ERROR("sql.sql", "Table `action_triggers` (Id: {}, Index: {}) with trigger {} cannot use the NotRepeatable flag.",
                triggers.Id, triggers.Index, triggerType.Name);
        }

        switch (triggers.TriggerId)
        {
            case OnReaction:
                // Detection Type
                break;
            case OnHealthRange:
            case OnEnergyRange:
            case OnHealthRangeRandom:
            case OnEnergyRangeRandom:
                if (triggers.TriggerParam1 > 100)
                {
                    TC_LOG_ERROR("sql.sql", "Table `action_triggers` (Id: {}, Index: {}) with trigger {} has trigger param 1 higner than 100 {}, skipped.",
                        triggers.Id, triggers.Index, triggerType.Name, triggers.TriggerParam1);
                    continue;
                }
                if (triggers.TriggerParam2 > 100)
                {
                    TC_LOG_ERROR("sql.sql", "Table `action_triggers` (Id: {}, Index: {}) with trigger {} has trigger param 2 higner than 100 {}, skipped.",
                        triggers.Id, triggers.Index, triggerType.Name, triggers.TriggerParam2);
                    continue;
                }
                if (triggers.TriggerParam1 > triggers.TriggerParam2)
                {
                    TC_LOG_ERROR("sql.sql", "Table `action_triggers` (Id: {}, Index: {}) with trigger {} has trigger param 1 higner than trigger param 2, skipped.",
                        triggers.Id, triggers.Index, triggerType.Name);
                    continue;
                }
                if (triggers.RepeatMin == 0 && triggers.RepeatMax == 0 && !(triggers.Flags & NotRepeatable))
                {
                    triggers.Flags |= NotRepeatable;
                    TC_LOG_ERROR("sql.sql", "Table `action_triggers` (Id: {}, Index: {}) with trigger {} has missing NotRepeatable flag.",
                        triggers.Id, triggers.Index, triggerType.Name);
                }
                break;
            case OnEmote:
                if (!sEmotesTextStore.LookupEntry(triggers.TriggerParam1))
                {
                    TC_LOG_ERROR("sql.sql", "Table `action_triggers` (Id: {}, Index: {}) with trigger {} uses non-existent text emote {}, skipped.",
                        triggers.Id, triggers.Index, triggerType.Name, triggers.TriggerParam1);
                    continue;
                }
                break;
            case OnSpell:
            case OnSpellCast:
            case OnSpellFailed:
            case OnSpellStart:
            case OnAuraApplied:
            case OnAuraRemoved:
            case OnChannelStart:
            case OnChannelInterrupted:
            case OnChannelFinished:
                if (!sSpellMgr->GetSpellInfo(triggers.TriggerParam1))
                {
                    TC_LOG_ERROR("sql.sql", "Table `action_triggers` (Id: {}, Index: {}) with trigger {} uses non-existent spell {}, skipped.",
                        triggers.Id, triggers.Index, triggerType.Name, triggers.TriggerParam1);
                    continue;
                }
                break;
            case OnPassengerControlEnd:
            case OnVehicleReturn:
            case OnVehicleRide:
            case OnVehicleAbandon:
            case OnPassengerRide:
            case OnPassengerAbandon:
            case OnPassengerSpawn:
                if (triggers.TriggerParam1 >= MAX_VEHICLE_SEATS)
                {
                    TC_LOG_ERROR("sql.sql", "Table `action_triggers` (Id: {}, Index: {}) with trigger {} has invalid seat id {} (must be less than {}), skipped.",
                        triggers.Id, triggers.Index, triggerType.Name, triggers.TriggerParam1, MAX_VEHICLE_SEATS);
                    continue;
                }
                break;
            case OnLootLockReleased:
                // Loot Window
                break;
            case OnQuestAccept:
            case OnQuestReward:
                if (!sObjectMgr->GetQuestTemplate(triggers.TriggerParam1))
                {
                    TC_LOG_ERROR("sql.sql", "Table `action_triggers` (Id: {}, Index: {}) with trigger {} uses non-existent quest {}, skipped.",
                        triggers.Id, triggers.Index, triggerType.Name, triggers.TriggerParam1);
                    continue;
                }
                break;
            default:
                break;
        }

        if (triggers.TriggerParam1 && !triggerType.HasTriggerParam1)
            TC_LOG_ERROR("sql.sql", "Table `action_triggers` (Id: {}, Index: {}) with trigger {} has useless data in TriggerParam1 ({}).",
                triggers.Id, triggers.Index, triggerType.Name, triggers.TriggerParam1);

        if (triggers.TriggerParam2 && !triggerType.HasTriggerParam2)
            TC_LOG_ERROR("sql.sql", "Table `action_triggers` (Id: {}, Index: {}) with trigger {} has useless data in TriggerParam2 ({}).",
                triggers.Id, triggers.Index, triggerType.Name, triggers.TriggerParam2);

        if (!triggers.ActionSetId || _actionSetMap.find(triggers.ActionSetId) == _actionSetMap.end())
        {
            TC_LOG_ERROR("sql.sql", "Table `action_triggers` (Id: {}, Index: {}) with trigger {} references an invalid ActionSetId ({}), skipped.",
                triggers.Id, triggers.Index, triggerType.Name, triggers.ActionSetId);
            continue;
        }

        if (triggers.RepeatMax < triggers.RepeatMin)
        {
            TC_LOG_ERROR("sql.sql", "Table `action_triggers` (Id: {}, Index: {}) with trigger {} has invalid RepeatMax data, skipped.",
                triggers.Id, triggers.Index, triggerType.Name);
            continue;
        }

        _triggersMap[triggers.Id].push_back(triggers);
        ++count;
    }
    while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded {} action triggers in {} ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void AIGroupMgr::LoadActionTriggersPropertiesFromDB()
{
    uint32 oldMSTime = getMSTime();

    WorldDatabasePreparedStatement* stmt = WorldDatabase.GetPreparedStatement(WORLD_SEL_ACTION_TRIGGERS_PROPERTIES);
    PreparedQueryResult result = WorldDatabase.Query(stmt);

    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 action trigger names. DB table `action_triggers_properties` is empty!");
        return;
    }

    uint32 count = 0;

    do
    {
        Field* fields = result->Fetch();

        uint32 Id = fields[0].GetUInt32();
        std::string Name = fields[1].GetString();

        if (_triggersMap.find(Id) == _triggersMap.end())
        {
            TC_LOG_ERROR("sql.sql", "Table `action_triggers_properties` (Id: {}) has no corresponding entry in `action_triggers`, skipped.", Id);
            continue;
        }

        _actionTriggerNames[Id] = std::move(Name);
        ++count;
    }
    while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded {} action trigger names in {} ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void AIGroupMgr::LoadObjectTriggersFromDB()
{
    uint32 oldMSTime = getMSTime();

    _objectTriggersMap.clear();

    WorldDatabasePreparedStatement* stmt = WorldDatabase.GetPreparedStatement(WORLD_SEL_OBJECT_TRIGGERS);
    PreparedQueryResult result = WorldDatabase.Query(stmt);

    if (!result)
    {
        TC_LOG_INFO("server.loading", ">> Loaded 0 object triggers. DB table `object_triggers` is empty!");
        return;
    }

    uint32 count = 0;

    do
    {
        ObjectTriggersHolder triggers;

        Field* fields = result->Fetch();

        triggers.Id = fields[0].GetUInt32();
        triggers.Index = fields[1].GetUInt16();
        triggers.Chance = fields[2].GetUInt8();
        triggers.ActionId = fields[3].GetUInt32();
        triggers.ActionParam1 = fields[4].GetUInt32();
        triggers.ActionParam2 = fields[5].GetUInt32();
        triggers.ActionSetId = fields[6].GetUInt32();

        if (!triggers.Chance || triggers.Chance > 100)
        {
            TC_LOG_ERROR("sql.sql", "Table `object_triggers` (Id: {}, Index: {}) has invalid Chance ({}), skipped.",
                triggers.Id, triggers.Index, triggers.Chance);
            continue;
        }

        if (!GameObject::IsGameObjectActionTriggered(static_cast<GameObjectActions>(triggers.ActionId)))
        {
            TC_LOG_ERROR("sql.sql", "Table `object_triggers` (Id: {}, Index: {}) has invalid ActionId ({}), skipped.",
                triggers.Id, triggers.Index, triggers.ActionId);
            continue;
        }

        ActionTriggerTypeInfo const& actionType = StaticObjectActionTriggerTypeData[triggers.ActionId];

        switch (static_cast<GameObjectActions>(triggers.ActionId))
        {
            case GameObjectActions::QuestAccept:
            case GameObjectActions::QuestReward:
                if (triggers.ActionParam1 && !sObjectMgr->GetQuestTemplate(triggers.ActionParam1))
                {
                    TC_LOG_ERROR("sql.sql", "Table `object_triggers` (Id: {}, Index: {}) with action {} has invalid quest ({}), skipped.",
                        triggers.Id, triggers.Index, actionType.Name, triggers.ActionParam1);
                    continue;
                }
                break;
            default:
                break;
        }

        if (triggers.ActionParam1 && !actionType.HasTriggerParam1)
            TC_LOG_ERROR("sql.sql", "Table `object_triggers` (Id: {}, Index: {}) with action {} has useless data in ActionParam1 ({}).",
                triggers.Id, triggers.Index, actionType.Name, triggers.ActionParam1);

        if (triggers.ActionParam2 && !actionType.HasTriggerParam2)
            TC_LOG_ERROR("sql.sql", "Table `object_triggers` (Id: {}, Index: {}) with action {} has useless data in ActionParam2 ({}).",
                triggers.Id, triggers.Index, actionType.Name, triggers.ActionParam2);

        auto actionSetItr = _actionSetMap.find(triggers.ActionSetId);
        if (!triggers.ActionSetId || actionSetItr == _actionSetMap.end())
        {
            TC_LOG_ERROR("sql.sql", "Table `object_triggers` (Id: {}, Index: {}) references an invalid ActionSetId ({}), skipped.",
                triggers.Id, triggers.Index, triggers.ActionSetId);
            continue;
        }

        if (std::any_of(actionSetItr->second.begin(), actionSetItr->second.end(), [&triggers](ActionSetActionHolder const& action)
        {
            return AI_GROUP_ACTION(action.Type) == AI_GROUP_OBJECT_ACTIVATE && uint32(action.Extra2) == triggers.ActionId;
        }))
        {
            TC_LOG_ERROR("sql.sql", "Table `object_triggers` (Id: {}, Index: {}) action set {} activates its triggering action {} and would loop, skipped.",
                triggers.Id, triggers.Index, triggers.ActionSetId, triggers.ActionId);
            continue;
        }

        _objectTriggersMap[triggers.Id].push_back(triggers);
        ++count;
    }
    while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded {} object triggers in {} ms", count, GetMSTimeDiffToNow(oldMSTime));
}

bool AIGroupMgr::IsActionValid(ActionSetActionHolder const& action)
{
    if (!IsActionTypeValid(action))
        return false;

    if (!IsTargetTypeValid(action))
        return false;

    if (!IsActionPathMarksValid(action))
        return false;

    LogUselessActionParams(action);

    LogUselessTargetParams(action);

    return true;
}

void AIGroupMgr::LogUselessActionParams(ActionSetActionHolder const& action)
{
    ActionSetTypeInfo const& typeInfo = StaticActionSetTypeData[action.Type];

    auto LogIfUseless = [&action](bool isUsed, bool hasValue, char const* name, auto const& value)
    {
        if (hasValue && !isUsed)
            TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) has useless data in {} ({}).",
                action.Id, action.Index, GetActionName(action.Type), action.Type, name, value);
    };

    LogIfUseless(typeInfo.HasUnit, action.Unit != 0, "Unit", action.Unit);
    LogIfUseless(typeInfo.HasPoint, action.Point != 0, "Point", action.Point);
    LogIfUseless(typeInfo.HasPath, action.Path != 0, "Path", action.Path);
    LogIfUseless(typeInfo.HasTimeA, action.TimeA != 0, "TimeA", action.TimeA);
    LogIfUseless(typeInfo.HasMoveSpeed, action.MoveSpeed != 0, "MoveSpeed", action.MoveSpeed);
    LogIfUseless(typeInfo.HasStringId, !action.StringId.empty(), "StringId", action.StringId);
    LogIfUseless(typeInfo.HasTimeB, action.TimeB != 0, "TimeB", action.TimeB);
    LogIfUseless(typeInfo.HasLinearPath, action.LinearPath, "LinearPath", action.LinearPath);
    LogIfUseless(typeInfo.HasCircularPath, action.CircularPath, "CircularPath", action.CircularPath);
    LogIfUseless(typeInfo.HasFlightPath, action.FlightPath, "FlightPath", action.FlightPath);
    LogIfUseless(typeInfo.HasExtra0, action.Extra0 != 0, "Extra0", action.Extra0);
    LogIfUseless(typeInfo.HasExtra1, action.Extra1 != 0, "Extra1", action.Extra1);
    LogIfUseless(typeInfo.HasExtra2, action.Extra2 != 0, "Extra2", action.Extra2);
    LogIfUseless(typeInfo.HasExtra3, action.Extra3 != 0, "Extra3", action.Extra3);
    LogIfUseless(typeInfo.HasExtra4, action.Extra4 != 0, "Extra4", action.Extra4);
}

void AIGroupMgr::LogUselessTargetParams(ActionSetActionHolder const& action)
{
    TargetTypeInfo const& typeInfo = StaticTargetTypeData[action.TargetType];

    auto LogIfUseless = [&action, &typeInfo](bool isUsed, bool hasValue, char const* name, auto const& value)
    {
        if (hasValue && !isUsed)
            TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with target type {} has useless data in {} ({}).",
                action.Id, action.Index, typeInfo.Name, name, value);
    };

    LogIfUseless(typeInfo.HasTargetParam1, action.TargetParam1 != 0, "TargetParam1", action.TargetParam1);
    LogIfUseless(typeInfo.HasTargetParam2, action.TargetParam2 != 0, "TargetParam2", action.TargetParam2);
    LogIfUseless(typeInfo.HasTargetParam3, action.TargetParam3 != 0, "TargetParam3", action.TargetParam3);
    LogIfUseless(typeInfo.HasTargetParam4, action.TargetParam4 != 0, "TargetParam4", action.TargetParam4);
}

bool AIGroupMgr::IsActionTypeValid(ActionSetActionHolder const& action)
{
    if (action.Type >= AI_GROUP_MAX)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) has invalid action type {} ({}), skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type);
        return false;
    }

    switch (AI_GROUP_ACTION(action.Type))
    {
        case AI_GROUP_SPAWN:
            if (!IsDisplayIndexValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_IDLE:
            if (!IsNonOptionalTimeAFilled(action))
                return false;
            break;
        case AI_GROUP_MOVETO:
            if (!IsPointOrStringIdFilled(action))
                return false;
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsDistanceValid(action, action.Extra1, DistanceType::ApproachDist))
                return false;
            if (!IsSpellScriptValid(action, action.Extra2))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_TELEPORT:
            if (!IsPointOrStringIdFilled(action))
                return false;
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            break;
        case AI_GROUP_WANDER:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsDistanceValid(action, action.Extra1, DistanceType::WanderRadius))
                return false;
            if (!IsNonNegativeIntegerInUint8Range(action.Extra2) || action.Extra2 >= static_cast<uint8>(AI_WANDER_FACING::Max))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid AI_WANDER_FACING {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            break;
        case AI_GROUP_ATTACK_ALL:
            if (!IsDistanceValid(action, action.Extra0, DistanceType::AttackRadius))
                return false;
            break;
        case AI_GROUP_FOLLOW_GUID:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsDistanceValid(action, action.Extra1, DistanceType::CloseEnoughDist))
                return false;
            break;
        case AI_GROUP_FOLLOW_PATH:
            if (!IsPathFieldFilled(action))
                return false;
            if (!IsLinearPathFieldFilled(action))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_PATROL_LINE:
            if (!IsPathFieldFilled(action))
                return false;
            if (!IsLinearPathFieldFilled(action))
                return false;
            if (action.Extra0 < 0 || action.Extra1 < 0 || action.Extra0 > action.Extra1)
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Time at Ends range {}-{} secs (must be nonnegative and Min <= Max), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra0, action.Extra1);
                return false;
            }
            if (!IsNonNegativeIntegerInUint8Range(action.Extra2) || action.Extra2 >= static_cast<uint8>(AI_WANDER_FACING::Max))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid AI_WANDER_FACING {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            if (action.Extra4 != 0 && !IsDistanceValid(action, action.Extra4, DistanceType::WanderRadius))
                return false;
            break;
        case AI_GROUP_PATROL_CIRCLE:
            if (!IsPathFieldFilled(action))
                return false;
            if (!IsCircularPathFieldFilled(action))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_GUARD_GUID:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsDistanceValid(action, action.Extra1, DistanceType::GuardDist))
                return false;
            if (!IsStandardAngleValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_SET_FORMATION:
            if (action.Extra0 < 0 || action.Extra0 > 10 /* How much? */ || !IsIntegerDouble(action.Extra0))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Num Columns (Marching only) {} (must be between 0 and 10), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra0);
                return false;
            }
            if (!IsDistanceValid(action, action.Extra1, DistanceType::SpreadSpacing))
                return false;
            if (!IsNonNegativeIntegerInUint8Range(action.Extra2) || (static_cast<uint8>(action.Extra2) & ~static_cast<uint8>(AIFormationFlags::AIFormationFlagsAll)))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) has invalid AIFormationFlags {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            if (!IsNonNegativeIntegerInUint8Range(action.Extra4) || action.Extra4 >= static_cast<uint8>(g_aiFormations::Max))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid g_aiFormations {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra4);
                return false;
            }
            if (action.Extra0 && action.Extra4 != static_cast<uint8>(g_aiFormations::Marching))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses Num Columns but formation type is not Marching, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type);
                return false;
            }
            break;
        case AI_GROUP_UNIT_SAY:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            if (!IsBooleanValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_CAST:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsSpellValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_ACTIVATE_OBJECT:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsGameObjectActionValid(action, action.Extra2))
                return false;
            if (!IsBooleanValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_GENERATE_EVENT:
            if (!IsGameEventValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_SET_FACING:
            if (action.Extra2 < 0 || action.Extra2 > 2.0f * M_PI)
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid angle {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            break;
        case AI_GROUP_UNIT_FACE_GUID:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            break;
        case AI_GROUP_UNIT_EMOTE:
            if (!IsEmoteValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_MOVETO_GUID:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsDistanceValid(action, action.Extra1, DistanceType::ApproachDist))
                return false;
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_ATTACK_GUID:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_MOUNT:
            if (!IsCreatureValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_UNINTERACTIBLE:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_MODE:
            if (!IsCreatureValid(action, action.Extra2))
                return false;
            if (!IsNonNegativeIntegerInUint8Range(action.Extra4) || (static_cast<uint8>(action.Extra4) & ~static_cast<uint8>(AIActionUnitModeFlag::AIActionUnitModeFlagAll)))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) has invalid AIActionUnitModeFlag {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra4);
                return false;
            }
            break;
        case AI_GROUP_UNIT_FACTION:
            if (!IsFactionValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_RADIUS:
            /// @todo Extra2 field
            break;
        case AI_GROUP_UNIT_QUESTGIVER:
            /// @todo Extra2 field
            break;
        case AI_GROUP_UNIT_TRAINER:
            if (!IsNonNegativeIntegerInUint32Range(action.Extra2) || (action.Extra2 != 0 && !sObjectMgr->GetTrainerById(uint32(action.Extra2))))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses non-existent trainer ID {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            break;
        case AI_GROUP_SPLINE_PATH:
            if (!IsPathFieldFilled(action))
                return false;
            if (!IsLinearPathFieldFilled(action))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_UNIT_SAY_RANDOM:
            if (!IsRandomTextValid(action, action.Extra2))
                return false;
            if (!IsBooleanValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_YELL:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            if (!IsBooleanValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_YELL_RANDOM:
            if (!IsRandomTextValid(action, action.Extra2))
                return false;
            if (!IsBooleanValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_SET_ITEM_MAINHAND:
            if (!IsItemValid(action, action.Extra2))
                return false;
            if (!IsBooleanValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_UNIT_CHAT_EMOTE:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_CHAT_EMOTE_RANDOM:
            if (!IsRandomTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_GENERATE_EVENT:
            if (!IsGameEventValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_TRIGGERS:
            // Final validation is done during action execution
            if (!IsPositiveIntegerInUint32Range(action.Extra2))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) references non-existent TriggersId {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            break;
        case AI_GROUP_UNIT_LEAVE_COMBAT:
            if (!IsNonNegativeIntegerInUint8Range(action.Extra2) || action.Extra2 >= static_cast<uint8>(AIActionLeavecombatParam::Max))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid AIActionLeavecombatParam {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            break;
        case AI_GROUP_UNIT_IMMUNEPC:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_IMMUNENPC:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_UNKILLABLE:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_SPELLS:
            /// @todo Extra2 field
            break;
        case AI_GROUP_UNIT_SEND_LOCAL_EVENT:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsGameEventValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_BROADCAST_LOCAL_EVENT:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsGameEventValid(action, action.Extra2))
                return false;
            if (action.Extra4 < 1 || action.Extra4 > 10 /* How much? */ || !IsIntegerDouble(action.Extra4))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid receivers {} (must be between 0 and 10), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra4);
                return false;
            }
            break;
        case AI_GROUP_OBJECT_CHAT_EMOTE:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_OBJECT_CHAT_EMOTE_RANDOM:
            if (!IsRandomTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_AVOID:
            if (!IsPointOrStringIdFilled(action))
                return false;
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsDistanceValid(action, action.Extra1, DistanceType::ApproachDist))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_AVOID_GUID:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsDistanceValid(action, action.Extra1, DistanceType::ApproachDist))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_OBJECT_ACTIVATE:
            if (!IsGameObjectActionValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_ACTIVATE_OBJECTS:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsGameObjectActionValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_STRINGID:
            if (!IsStringIdFieldFilled(action))
                return false;
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_STRINGID_RESET:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_PERIODIC_EVENT:
            if (!IsGameEventValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_SET_ITEM_OFFHAND:
            if (!IsItemValid(action, action.Extra2))
                return false;
            if (!IsBooleanValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_UNIT_SET_ITEM_RANGED:
            if (!IsItemValid(action, action.Extra2))
                return false;
            if (!IsBooleanValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_UNIT_CANCEL_CAST:
            if (!IsSpellValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_CANCEL_AURA:
            if (!IsSpellValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_EMOTE_STATE:
            if (!IsNonOptionalTimeAFilled(action))
                return false;
            if (!IsEmoteValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_CALL_FOR_HELP:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            break;
        case AI_GROUP_FLIGHT_PATH:
            if (!IsPathFieldFilled(action))
                return false;
            if (!IsLinearOrFlightPathFieldFilled(action))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_UNIT_COMBAT_TRIGGER:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsTriggerValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_GOSSIP:
            /// @todo Extra2 field
            break;
        case AI_GROUP_UNIT_KILL_CREDIT:
            if (!IsCreatureValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_WHISPER:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_WHISPER_RANDOM:
            if (!IsRandomTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_NO_LOOT:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_NO_XP:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_PVP_ENABLING:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_PLAY_MUSIC:
            if (!IsSoundValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_PLAY_SOUND:
            if (!IsSoundValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_SET_LOOT:
            /// @todo Extra2 field
            break;
        case AI_GROUP_UNIT_FLOATING:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_OBJECT_PLAY_MUSIC:
            if (!IsSoundValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_OBJECT_PLAY_SOUND:
            if (!IsSoundValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_SPAWN_FORCED:
            if (!IsDisplayIndexValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_CHAT_EMOTE_ZONE:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            if (!IsZoneValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_CHAT_EMOTE_ZONE_RANDOM:
            if (!IsRandomTextValid(action, action.Extra2))
                return false;
            if (!IsZoneValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_YELL_ZONE:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            if (!IsZoneValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_YELL_ZONE_RANDOM:
            if (!IsRandomTextValid(action, action.Extra2))
                return false;
            if (!IsZoneValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_PLAY_MUSIC_ZONE:
            if (!IsSoundValid(action, action.Extra2))
                return false;
            if (!IsZoneValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_PLAY_SOUND_ZONE:
            if (!IsSoundValid(action, action.Extra2))
                return false;
            if (!IsZoneValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_OBJECT_CHAT_EMOTE_ZONE:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_OBJECT_CHAT_EMOTE_ZONE_RANDOM:
            if (!IsRandomTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_OBJECT_PLAY_MUSIC_ZONE:
            if (!IsSoundValid(action, action.Extra2))
                return false;
            if (!IsZoneValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_OBJECT_PLAY_SOUND_ZONE:
            if (!IsSoundValid(action, action.Extra2))
                return false;
            if (!IsZoneValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_IGNORE_COMBAT:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_RANDOM_ACTION_SET:
            // Final validation is done during action execution
            if (!IsPositiveIntegerInUint32Range(action.Extra2))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) references non-existent RandomActionSetId {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            break;
        case AI_GROUP_RESTART_ACTIONS_WSE:
            /// @todo Extra2 field
            break;
        case AI_GROUP_ABORT_ACTION_SET_WSE:
            /// @todo Extra2 field
            break;
        case AI_GROUP_UNIT_BOSS_EMOTE:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            if (!IsDisplayTimeValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_UNIT_BOSS_EMOTE_ZONE:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            if (!IsDisplayTimeValid(action, action.Extra3))
                return false;
            if (!IsZoneValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_TRIGGER_ACTIONS_NEAREST_UNIT_IC:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsTriggerValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_CAST_FAILURE:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsSpellValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_NO_REPUTATION:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_SPLINE_PATH_LOOP:
            if (!IsPathFieldFilled(action))
                return false;
            if (!IsLinearOrFlightPathFieldFilled(action))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_UNIT_VENDOR:
            /// @todo Extra2 field
            break;
        case AI_GROUP_TRIGGER_ACTIONS_UNITS:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsTriggerValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_TRIGGER_ACTIONS_NEAREST_UNIT:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsTriggerValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_SAY_ZONE:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            if (!IsZoneValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_SAY_ZONE_RANDOM:
            if (!IsRandomTextValid(action, action.Extra2))
                return false;
            if (!IsZoneValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_SEND_LOCAL_EVENT_SELF:
            if (!IsGameEventValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_SESSILE:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_RAID_LOCK:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_QUEST_COMPLETE_TRIGGERING_PLAYER:
            if (!IsQuestValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_QUEST_CLEARED_TRIGGERING_PLAYER:
            if (!IsQuestValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_CHAT_PARTY:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_PLAY_TARGETED_SOUND:
            if (!IsSoundValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_PLAY_TARGETED_MUSIC:
            if (!IsSoundValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_NO_MELEE:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_BOSS_WHISPER:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            if (!IsDisplayTimeValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_UNIT_BOSS_WHISPER_RANDOM:
            if (!IsRandomTextValid(action, action.Extra2))
                return false;
            if (!IsDisplayTimeValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_MOVE_RELATIVE_CURRENT_FACING:
            if (!IsExtendedAngleValid(action, action.Extra0))
                return false;
            if (!IsDistanceValid(action, action.Extra1, DistanceType::YardsToMove))
                return false;
            if (!IsStandardAngleValid(action, action.Extra2))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            if (!IsBooleanValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_KILL_CREDIT_TAP:
            if (!IsCreatureValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_CAST_WITH_POINTS:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsSpellValid(action, action.Extra2))
                return false;
            if (!IsBasePointValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_UNIT_RIDE_VEHICLE:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsSpellValid(action, action.Extra2))
                return false;
            if (!IsSeatIndexValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_VEHICLE_RECALL_OR_RESPAWN_PASSENGERS:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsDistanceValid(action, action.Extra1, DistanceType::CloseEnoughDist))
                return false;
            if (!IsSeatIndexValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_PLAY_MOVIE:
            if (!IsPositiveIntegerInUint32Range(action.Extra2) || !sMovieStore.LookupEntry(uint32(action.Extra2)))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses non-existent movie {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            break;
        case AI_GROUP_JUMP_POINT:
            if (!IsPointOrStringIdFilled(action))
                return false;
            if (!IsMaxJumpHeightValid(action, action.Extra0))
                return false;
            if (!IsMinJumpHeightValid(action, action.Extra1))
                return false;
            if (!IsSearchRadiusValid(action, action.Extra2))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_JUMP_GUID:
            if (!IsMaxJumpHeightValid(action, action.Extra0))
                return false;
            if (!IsMinJumpHeightValid(action, action.Extra1))
                return false;
            if (!IsSearchRadiusValid(action, action.Extra2))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_MOVETO_THEN_JUMP:
            if (!IsPathFieldFilled(action))
                return false;
            if (!IsLinearPathFieldFilled(action))
                return false;
            if (!IsMaxJumpHeightValid(action, action.Extra0))
                return false;
            if (!IsMinJumpHeightValid(action, action.Extra1))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_VEHICLE_RECALL_LIVING_PASSENGERS:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsDistanceValid(action, action.Extra1, DistanceType::CloseEnoughDist))
                return false;
            if (!IsSeatIndexValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_VEHICLE_RESPAWN_ALL_PASSENGERS:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsSeatIndexValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_UNIT_FATAL_FALL_DISTANCE:
            if (!IsDistanceValid(action, action.Extra1, DistanceType::FatalDistance))
                return false;
            break;
        case AI_GROUP_UNIT_SET_ANIMATION_TIER:
            if (!IsAnimTierValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_SEND_TAP_LIST:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            break;
        case AI_GROUP_UNIT_GET_TAP_LIST:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            break;
        case AI_GROUP_UNIT_HOVER_HEIGHT:
            if (!IsDistanceValid(action, action.Extra1, DistanceType::HoverHeight))
                return false;
            break;
        case AI_GROUP_TIER_TRANSITION_LAND:
            if (!IsAnimTierValid(action, action.Extra2))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_TIER_TRANSITION_TAKE_OFF:
            if (!IsDistanceValid(action, action.Extra1, DistanceType::VerticalDistance))
                return false;
            if (!IsAnimTierValid(action, action.Extra2))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_TIER_TRANSITION_MOVETO:
            if (!IsPointOrStringIdFilled(action))
                return false;
            if (!IsFlightPathFieldFilled(action))
                return false;
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsAnimTierValid(action, action.Extra2))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_TIER_TRANSITION_MOVETO_GUID:
            if (!IsFlightPathFieldFilled(action))
                return false;
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsDistanceValid(action, action.Extra1, DistanceType::CloseEnoughDist))
                return false;
            if (!IsAnimTierValid(action, action.Extra2))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_TIER_TRANSITION_FOLLOW_PATH:
            if (!IsPathFieldFilled(action))
                return false;
            if (!IsLinearOrFlightPathFieldFilled(action))
                return false;
            if (!IsAnimTierValid(action, action.Extra2))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_UNIT_KILL_CREDIT_PLAYER:
            if (!IsCreatureValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_SUSPEND_TRIGGER_ACTION:
            if (!IsNonOptionalTimeAFilled(action))
                return false;
            break;
        case AI_GROUP_UNIT_VEHICLE_RECORD:
            if (!IsPositiveIntegerInUint32Range(action.Extra2) || !sVehicleStore.LookupEntry(uint32(action.Extra2)))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses non-existent VehicleId {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            break;
        case AI_GROUP_UNIT_IMMUNITIES:
            /// @todo Extra2 field
            break;
        case AI_GROUP_UNIT_SAY_PLAYER:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            if (!IsBooleanValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_YELL_PLAYER:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            if (!IsBooleanValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_START_QUEST:
            if (!IsQuestValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_SAY_PLAYER_RANDOM:
            if (!IsRandomTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_YELL_PLAYER_RANDOM:
            if (!IsRandomTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_START_LOOPING_ANIM_KIT:
            if (!IsAnimKitValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_PLAY_ONESHOT_ANIM_KIT:
            if (!IsAnimKitValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_SET_MOVEMENT_ANIM_KIT:
            if (!IsAnimKitValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_SET_MELEE_ANIM_KIT:
            if (!IsAnimKitValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_INTERACT_SPELL:
            if (!IsSpellValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_INTERACT_SPELL_CONDITION:
            /// @todo Extra2 field
            break;
        case AI_GROUP_UNIT_NO_NPC_DAMAGE_BELOW_85_PTC:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_FACE_ANGLE_RELATIVE:
            if (!IsExtendedAngleValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_BOSS_UNIT_FRAMES_PRIORITY:
            if (action.Extra2 < 1 || action.Extra2 > 255 || !IsIntegerDouble(action.Extra2))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid value {} (must be between 1 and 255), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            break;
        case AI_GROUP_UNIT_NO_THREAT_FEEDBACK:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_CHAT_EMOTE_PLAYER:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_CHAT_EMOTE_PLAYER_RANDOM:
            if (!IsRandomTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_EMOTE_PLAYER:
            if (!IsEmoteValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_SET_QUEST_LOOT:
            /// @todo Extra2 field
            break;
        case AI_GROUP_UNIT_CAST_RANDOM_UNIT:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsSpellValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_CAST_RANDOM_PLAYER:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsSpellValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_CAST_OTHER_UNIT:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsSpellValid(action, action.Extra2))
                return false;
            /// @todo Extra4 field
            break;
        case AI_GROUP_MOVE_CIRCLE_RELATIVE:
            if (!IsDistanceValid(action, action.Extra0, DistanceType::CircleRadiusMin))
                return false;
            if (!IsDistanceValid(action, action.Extra1, DistanceType::ZOffset))
                return false;
            if (!IsNormalizedAngleValid(action, action.Extra2))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            if (!IsNonNegativeIntegerInUint8Range(action.Extra4) || (static_cast<uint8>(action.Extra4) & ~static_cast<uint8>(MoveCircleOptions::MoveCircleOptionsAll)))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) has invalid Move Circle Options {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra4);
                return false;
            }
            break;
        case AI_GROUP_ABORT_ACTION_SET_NO_STRINGID:
            if (!IsStringIdFieldFilled(action))
                return false;
            break;
        case AI_GROUP_ABORT_ACTION_SET_COMBAT_CONDITION_TRUE:
            /// @todo Extra2 field
            break;
        case AI_GROUP_FORCE_COMBAT:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsPercentValid(action, action.Extra1))
                return false;
            /// @todo Extra2 field
            /// @todo Extra3 field
            if (!IsNonNegativeIntegerInUint8Range(action.Extra4) || (static_cast<uint8>(action.Extra4) & ~static_cast<uint8>(SparringOptions::SparringOptionsAll)))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) has invalid Sparring Options {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra4);
                return false;
            }
            break;
        case AI_GROUP_UNIT_UNTARGETABLE_BY_CLIENT:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_NO_MELEE_APPROACH:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_RAID_LOCK_TAP_LIST:
            if (!IsDungeonEncounterValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_CANNOT_TURN:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_PREFER_NPCS_ENEMIES:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_OBJECT_FACTION:
            if (!IsFactionValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_PERFORM_SPELL_VISUAL_KIT:
            /// @todo Extra0 field
            /// @todo Extra1 field
            break;
        case AI_GROUP_UNIT_PERFORM_SPELL_VISUAL:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            /// @todo Extra2 field
            /// @todo Extra3 field
            break;
        case AI_GROUP_UNIT_PERFORM_SPELL_VISUAL_ACTIONS:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            /// @todo Extra2 field
            /// @todo Extra3 field
            if (!IsTriggerValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_NO_LEAVECOMBAT_STATE_RESTORE:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_OBJECT_STRINGID:
            if (!IsStringIdFieldFilled(action))
                return false;
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_OBJECT_STRINGID_RESET:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_DESPAWN_PERSISTENT_AURA_OBJECTS:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            break;
        case AI_GROUP_UNIT_DEFAULT_MOUNT:
            if (!IsCreatureValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_ABORT_ACTION_SET_FOUND_STRINGID:
            if (!IsStringIdFieldFilled(action))
                return false;
            break;
        case AI_GROUP_UNIT_CLEAR_BOSS_EMOTES_ZONE:
            if (!IsZoneValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_INTERACT_WHILE_HOSTILE:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_MODEL_HIGHLIGHT_SUPPRESSION:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_FOLLOW_TAXI_PATH:
            if (!IsLinearPathFieldFilled(action))
                return false;
            if (!IsTaxiPathValid(action, action.Extra2))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            /// @todo Extra4 field
            break;
        case AI_GROUP_FOLLOW_TAXI_PATH_RELATIVE:
            if (!IsLinearPathFieldFilled(action))
                return false;
            if (!IsStandardAngleValid(action, action.Extra0))
                return false;
            if (!IsStandardAngleValid(action, action.Extra1))
                return false;
            if (!IsTaxiPathValid(action, action.Extra2))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            /// @todo Extra4 field
            break;
        case AI_GROUP_START_DUNGEON_ENCOUNTER:
            if (!IsDungeonEncounterValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_END_DUNGEON_ENCOUNTER:
            if (!IsDungeonEncounterValid(action, action.Extra2))
                return false;
            if (!IsBooleanValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_UNIT_WILD_BATTLEPET_LEVEL:
            if (action.Extra2 < 1 || action.Extra2 > 25 || !IsIntegerDouble(action.Extra2))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Level value {} (must be between 1 and 25), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            break;
        case AI_GROUP_UNIT_TRACK_PLAYER_STAT:
            /// @todo Extra2 field
            /// @todo Extra4 field
            break;
        case AI_GROUP_UNIT_CANNOT_PENETRATE_WATER:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_DESPAWN_STRINGID:
            if (!IsStringIdFieldFilled(action))
                return false;
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            break;
        case AI_GROUP_UNIT_SET_SAFE_LOCATION:
            if (!IsStringIdFieldFilled(action))
                return false;
            break;
        case AI_GROUP_UNIT_TREAT_UNIT_AS_RAID_UNIT:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_DESPAWN_SUMMONED_AREA_TRIGGERS:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            break;
        case AI_GROUP_UNIT_ADD_PERMANENT_WORLD_EFFECT:
            /// @todo Extra2 field
            break;
        case AI_GROUP_UNIT_REMOVE_PERMANENT_WORLD_EFFECT:
            /// @todo Extra2 field
            break;
        case AI_GROUP_UNIT_CAST_WITH_POINTS_OTHER_UNIT:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsSpellValid(action, action.Extra2))
                return false;
            if (!IsBasePointValid(action, action.Extra3))
                return false;
            /// @todo Extra4 field
            break;
        case AI_GROUP_CIRCLE_UNIT:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsDistanceValid(action, action.Extra1, DistanceType::CircleRadiusMin))
                return false;
            if (!IsNonNegativeIntegerInUint8Range(action.Extra2) || (static_cast<uint8>(action.Extra2) & ~static_cast<uint8>(CircleUnitOptions::CircleUnitOptionsAll)))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) has invalid Circle Unit Options {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            if (!IsDistanceValid(action, action.Extra4, DistanceType::CircleRadiusMax))
                return false;
            break;
        case AI_GROUP_RUN_SPELL_SCRIPT:
            if (!IsSpellScriptValid(action, action.Extra2))
                return false;
            /// @todo Extra3 field
            break;
        case AI_GROUP_TURN_IN_PLACE_DEGREES:
            if (!IsNonNegativeIntegerInUint8Range(action.Extra2) || action.Extra2 >= static_cast<uint8>(TurnInPlaceOptions::Max))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Turn In Place Option {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            if (!IsPercentValid(action, action.Extra3))
                return false;
            if (!IsStandardAngleValid(action, action.Extra4))
                return false;
            break;
        case AI_GROUP_TURN_IN_PLACE_TIMED:
            if (!IsNonOptionalTimeAFilled(action))
                return false;
            if (!IsNonNegativeIntegerInUint8Range(action.Extra2) || action.Extra2 >= static_cast<uint8>(TurnInPlaceOptions::Max))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Turn In Place Option {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            if (!IsPercentValid(action, action.Extra3))
                return false;
            break;
        case AI_GROUP_UNIT_PREFER_UNENGAGED_TARGETS:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_GENERATE_SPAWNGROUP_EVENT:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsGameEventValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_PUSH_ACTIONSET:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            // Final validation should be done during action execution (master only)
            if (!IsPositiveIntegerInUint32Range(action.Extra2))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) references non-existent ActionSetId {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            break;
        case AI_GROUP_MOVE_ON_PATH_GRAPH_TO_POINT:
            if (!IsPointOrStringIdFilled(action))
                return false;
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsDistanceValid(action, action.Extra1, DistanceType::ApproachDist))
                return false;
            if (!IsSpellScriptValid(action, action.Extra2))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            /// @todo Extra4 field
            break;
        case AI_GROUP_TRIGGER_ACTIONS_ON_SELF:
            if (!IsTriggerValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_EJECT_PASSENGER:
            if (action.Extra2 < 0 || action.Extra2 > MAX_VEHICLE_SEATS || !IsIntegerDouble(action.Extra2))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Passenger Index {} (must be 0 for all passengers or between 1 and {}), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2, MAX_VEHICLE_SEATS);
                return false;
            }
            break;
        case AI_GROUP_PERFORM_ACTIONSET:
            // Final validation should be done during action execution (master only)
            if (!IsPositiveIntegerInUint32Range(action.Extra2))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) references non-existent ActionSetId {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            /// @todo Extra4 field
            break;
        case AI_GROUP_UNIT_TRIGGER_SPELL_CATEGORY_COOLDOWN:
            if (!IsPositiveIntegerInUint32Range(action.Extra2) || !sSpellCategoryStore.LookupEntry(uint32(action.Extra2)))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses non-existent Spell Category {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            /// @todo Extra3 field
            break;
        case AI_GROUP_UNIT_PLAY_SOUND_ON_ITSELF_SPEAKERBOT:
            if (!IsSoundValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_MOVE_ON_PATH_GRAPH_TO_GUID:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            if (!IsDistanceValid(action, action.Extra1, DistanceType::ApproachDist))
                return false;
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            /// @todo Extra4 field
            break;
        case AI_GROUP_MOVE_ON_PATH_GRAPH_MULTIPLE_POINTS:
            if (!IsPathFieldFilled(action))
                return false;
            if (!IsLinearPathFieldFilled(action))
                return false;
            if (!IsNonNegativeIntegerInUint8Range(action.Extra2) || action.Extra2 >= static_cast<uint8>(AIActionMovetomultiGraphParam::Max))
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid MovetomultiGraphParam {}, skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, action.Extra2);
                return false;
            }
            if (!IsSpeedMultiplierValid(action, action.Extra3))
                return false;
            /// @todo Extra4 field
            break;
        case AI_GROUP_UNIT_NEVER_EVADE:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_DONT_LEAVE_COMBAT:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_SAY_GAME_REGION:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_SAY_GAME_REGION_RANDOM:
            if (!IsRandomTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_YELL_GAME_REGION:
            if (!IsBroadcastTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_UNIT_YELL_GAME_REGION_RANDOM:
            if (!IsRandomTextValid(action, action.Extra2))
                return false;
            break;
        case AI_GROUP_COMBAT_POSITION:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            /// @todo Extra1 field
            /// @todo Extra2 field
            /// @todo Extra4 field
            break;
        case AI_GROUP_COMBAT_CHASE:
            if (!IsSearchRadiusValid(action, action.Extra0))
                return false;
            /// @todo Extra1 field
            /// @todo Extra2 field
            break;
        case AI_GROUP_UNIT_DONT_DISMISS_ON_FLYING_MOUNT:
            if (!IsBooleanValid(action, action.Extra2))
                return false;
            break;
        default:
            return true;
    }

    switch (AI_GROUP_ACTION(action.Type))
    {
        case AI_GROUP_WANDER_AREA:
        case AI_GROUP_GUARD_AREA:
        case AI_GROUP_UNIT_CHANGE_MODE_OBSOLETE:
        case AI_GROUP_SET_RADIUS_OBSOLETE:
        case AI_GROUP_SET_FACTION_OBSOLETE:
        case AI_GROUP_PLAYER_ACTION:
        case AI_GROUP_VENDOR_IDLE_OBSOLETE:
            // ^ Officially unused \ obsolete \ reused \ not yet implemented
        case AI_GROUP_UNIT_START_LOOPING_ANIM_KIT:
        case AI_GROUP_UNIT_STOP_LOOPING_ANIM_KIT:
        case AI_GROUP_UNIT_PLAY_ONESHOT_ANIM_KIT:
        case AI_GROUP_UNIT_SET_MOVEMENT_ANIM_KIT:
        case AI_GROUP_UNIT_SET_MELEE_ANIM_KIT:
        case AI_GROUP_UNIT_NO_NPC_DAMAGE_BELOW_85_PTC:
        case AI_GROUP_UNIT_NO_NPC_DAMAGE_BELOW_85_PTC_RESET:
        case AI_GROUP_UNIT_BOSS_UNIT_FRAMES_PRIORITY:
        case AI_GROUP_UNIT_BOSS_UNIT_FRAMES_PRIORITY_RESET:
            // ^ 3.3.5a (actions were added to client but were used only in next expansion)
        case AI_GROUP_UNIT_CAST_RANDOM_UNIT:
        case AI_GROUP_UNIT_CAST_RANDOM_PLAYER:
        case AI_GROUP_UNIT_CAST_OTHER_UNIT:
        case AI_GROUP_MOVE_CIRCLE_RELATIVE:
        case AI_GROUP_RETURN_HOME_INSTANTLY:
        case AI_GROUP_ABORT_ACTION_SET_NO_STRINGID:
        case AI_GROUP_ABORT_ACTION_SET_COMBAT_CONDITION_TRUE:
        case AI_GROUP_FORCE_COMBAT:
        case AI_GROUP_STOP_FORCE_COMBAT:
        case AI_GROUP_UNIT_UNTARGETABLE_BY_CLIENT:
        case AI_GROUP_UNIT_UNTARGETABLE_BY_CLIENT_RESET:
        case AI_GROUP_UNIT_NO_MELEE_APPROACH:
        case AI_GROUP_UNIT_NO_MELEE_APPROACH_RESET:
        case AI_GROUP_UNIT_RAID_LOCK_TAP_LIST:
        case AI_GROUP_UNIT_CANNOT_TURN:
        case AI_GROUP_UNIT_CANNOT_TURN_RESET:
        case AI_GROUP_UNIT_PREFER_NPCS_ENEMIES:
        case AI_GROUP_UNIT_PREFER_NPCS_ENEMIES_RESET:
        case AI_GROUP_OBJECT_FACTION:
        case AI_GROUP_OBJECT_FACTION_RESET:
        case AI_GROUP_UNIT_PERFORM_SPELL_VISUAL_KIT:
        case AI_GROUP_UNIT_PERFORM_SPELL_VISUAL:
        case AI_GROUP_UNIT_PERFORM_SPELL_VISUAL_ACTIONS:
        case AI_GROUP_UNIT_NO_LEAVECOMBAT_STATE_RESTORE:
        case AI_GROUP_OBJECT_STRINGID:
        case AI_GROUP_OBJECT_STRINGID_RESET:
        case AI_GROUP_UNIT_DESPAWN_PERSISTENT_AURA_OBJECTS:
        case AI_GROUP_UNIT_DEFAULT_MOUNT:
        case AI_GROUP_UNIT_DEFAULT_MOUNT_RESET:
        case AI_GROUP_ABORT_ACTION_SET_FOUND_STRINGID:
        case AI_GROUP_UNSUPPRESS_NPC_GREETINGS:
        case AI_GROUP_SUPPRESS_NPC_GREETINGS:
        case AI_GROUP_UNIT_CLEAR_BOSS_EMOTES:
        case AI_GROUP_UNIT_CLEAR_BOSS_EMOTES_ZONE:
        case AI_GROUP_UNIT_CLEAR_BOSS_EMOTES_PLAYER:
        case AI_GROUP_UNIT_INTERACT_WHILE_HOSTILE:
        case AI_GROUP_UNIT_INTERACT_WHILE_HOSTILE_RESET:
        case AI_GROUP_UNIT_MODEL_HIGHLIGHT_SUPPRESSION:
        case AI_GROUP_UNIT_MODEL_HIGHLIGHT_SUPPRESSION_RESET:
        case AI_GROUP_FOLLOW_TAXI_PATH:
        case AI_GROUP_FOLLOW_TAXI_PATH_RELATIVE:
        case AI_GROUP_START_DUNGEON_ENCOUNTER:
        case AI_GROUP_END_DUNGEON_ENCOUNTER:
            // ^ 4.3.4
        case AI_GROUP_UNIT_WILD_BATTLEPET_LEVEL:
        case AI_GROUP_UNIT_WILD_BATTLEPET_LEVEL_RESET:
        case AI_GROUP_UNIT_TRACK_PLAYER_STAT:
        case AI_GROUP_UNIT_CANNOT_PENETRATE_WATER:
        case AI_GROUP_UNIT_CANNOT_PENETRATE_WATER_RESET:
        case AI_GROUP_UNIT_DESPAWN_STRINGID:
        case AI_GROUP_UNIT_SET_SAFE_LOCATION:
        case AI_GROUP_UNIT_TREAT_UNIT_AS_RAID_UNIT:
        case AI_GROUP_UNIT_TREAT_UNIT_AS_RAID_UNIT_RESET:
        case AI_GROUP_UNIT_DESPAWN_SUMMONED_AREA_TRIGGERS:
        case AI_GROUP_UNIT_ADD_PERMANENT_WORLD_EFFECT:
        case AI_GROUP_UNIT_REMOVE_PERMANENT_WORLD_EFFECT:
        case AI_GROUP_UNIT_CAST_WITH_POINTS_OTHER_UNIT:
        case AI_GROUP_UNIT_SET_ANCHOR_POINT:
        case AI_GROUP_CIRCLE_UNIT:
        case AI_GROUP_RUN_SPELL_SCRIPT:
        case AI_GROUP_TURN_IN_PLACE_DEGREES:
        case AI_GROUP_TURN_IN_PLACE_TIMED:
        case AI_GROUP_UNIT_PREFER_UNENGAGED_TARGETS:
        case AI_GROUP_UNIT_GENERATE_SPAWNGROUP_EVENT:
        case AI_GROUP_PUSH_ACTIONSET:
            // ^ 6.0.1 Build 18125
        case AI_GROUP_MOVE_ON_PATH_GRAPH_TO_POINT:
        case AI_GROUP_TRIGGER_ACTIONS_ON_SELF:
        case AI_GROUP_UNIT_EJECT_PASSENGER:
        case AI_GROUP_PERFORM_ACTIONSET:
        case AI_GROUP_UNIT_PAUSE_SPELL_COOLDOWNS:
        case AI_GROUP_UNIT_RESUME_SPELL_COOLDOWNS:
        case AI_GROUP_UNIT_TRIGGER_SPELL_CATEGORY_COOLDOWN:
        case AI_GROUP_UNIT_PLAY_SOUND_ON_ITSELF_SPEAKERBOT:
        case AI_GROUP_UNIT_STOP_SPEAKERBOT_SOUND:
            // ^ 6.0.3 Build 19342
            // ^ 6.1.2 Build 19865
            // ^ 6.2.0 Build 20253
        case AI_GROUP_UNIT_BECOME_PERSONAL_INVIS_CLONE:
        case AI_GROUP_MOVE_ON_PATH_GRAPH_TO_GUID:
        case AI_GROUP_MOVE_ON_PATH_GRAPH_MULTIPLE_POINTS:
        case AI_GROUP_UNIT_NEVER_EVADE:
        case AI_GROUP_UNIT_NEVER_EVADE_RESET:
        case AI_GROUP_UNIT_DONT_LEAVE_COMBAT:
        case AI_GROUP_UNIT_CANCEL_CURRENT_SPELL:
        case AI_GROUP_UNIT_SAY_GAME_REGION:
        case AI_GROUP_UNIT_SAY_GAME_REGION_RANDOM:
        case AI_GROUP_UNIT_YELL_GAME_REGION:
        case AI_GROUP_UNIT_YELL_GAME_REGION_RANDOM:
        case AI_GROUP_COMBAT_POSITION:
        case AI_GROUP_COMBAT_CHASE:
        case AI_GROUP_UNIT_DONT_DISMISS_ON_FLYING_MOUNT:
        case AI_GROUP_UNIT_DONT_DISMISS_ON_FLYING_MOUNT_RES:
            // ^ 7.3.5 Build 25717
        case AI_GROUP_RESERVED_1:
        case AI_GROUP_RESERVED_2:
        case AI_GROUP_RESERVED_3:
        case AI_GROUP_RESERVED_4:
        case AI_GROUP_RESERVED_5:
        case AI_GROUP_RESERVED_6:
        case AI_GROUP_RESERVED_7:
        case AI_GROUP_RESERVED_8:
        case AI_GROUP_RESERVED_9:
        case AI_GROUP_RESERVED_10:
        case AI_GROUP_RESERVED_11:
        case AI_GROUP_RESERVED_12:
        case AI_GROUP_RESERVED_13:
        case AI_GROUP_RESERVED_14:
        case AI_GROUP_RESERVED_15:
        case AI_GROUP_RESERVED_16:
        case AI_GROUP_RESERVED_17:
        case AI_GROUP_RESERVED_18:
        case AI_GROUP_RESERVED_19:
        case AI_GROUP_RESERVED_20:
        case AI_GROUP_RESERVED_21:
        case AI_GROUP_RESERVED_22:
        case AI_GROUP_RESERVED_23:
        case AI_GROUP_RESERVED_24:
        case AI_GROUP_RESERVED_25:
        case AI_GROUP_RESERVED_26:
        case AI_GROUP_RESERVED_27:
        case AI_GROUP_RESERVED_28:
        case AI_GROUP_RESERVED_29:
        case AI_GROUP_RESERVED_30:
        case AI_GROUP_RESERVED_31:
        case AI_GROUP_RESERVED_32:
        case AI_GROUP_RESERVED_33:
        case AI_GROUP_RESERVED_34:
        case AI_GROUP_RESERVED_35:
        case AI_GROUP_RESERVED_36:
        case AI_GROUP_RESERVED_37:
        case AI_GROUP_RESERVED_38:
        case AI_GROUP_RESERVED_39:
        case AI_GROUP_RESERVED_40:
        case AI_GROUP_RESERVED_41:
        case AI_GROUP_RESERVED_42:
        case AI_GROUP_RESERVED_43:
        case AI_GROUP_RESERVED_44:
        case AI_GROUP_RESERVED_45:
        case AI_GROUP_RESERVED_46:
        case AI_GROUP_RESERVED_47:
        case AI_GROUP_RESERVED_48:
        case AI_GROUP_RESERVED_49:
        case AI_GROUP_RESERVED_50:
        case AI_GROUP_RESERVED_51:
        case AI_GROUP_RESERVED_52:
        case AI_GROUP_RESERVED_53:
        case AI_GROUP_RESERVED_54:
        case AI_GROUP_RESERVED_55:
        case AI_GROUP_RESERVED_56:
        case AI_GROUP_RESERVED_57:
        case AI_GROUP_RESERVED_58:
        case AI_GROUP_RESERVED_59:
        case AI_GROUP_RESERVED_60:
        case AI_GROUP_RESERVED_61:
        case AI_GROUP_RESERVED_62:
        case AI_GROUP_RESERVED_63:
        case AI_GROUP_RESERVED_64:
        case AI_GROUP_RESERVED_65:
        case AI_GROUP_RESERVED_66:
        case AI_GROUP_RESERVED_67:
        case AI_GROUP_RESERVED_68:
        case AI_GROUP_RESERVED_69:
        case AI_GROUP_RESERVED_70:
        case AI_GROUP_RESERVED_71:
        case AI_GROUP_RESERVED_72:
        case AI_GROUP_RESERVED_73:
        case AI_GROUP_RESERVED_74:
        case AI_GROUP_RESERVED_75:
        case AI_GROUP_RESERVED_76:
        case AI_GROUP_RESERVED_77:
        case AI_GROUP_RESERVED_78:
        case AI_GROUP_RESERVED_79:
        case AI_GROUP_RESERVED_80:
        case AI_GROUP_RESERVED_81:
        case AI_GROUP_RESERVED_82:
        case AI_GROUP_RESERVED_83:
        case AI_GROUP_RESERVED_84:
        case AI_GROUP_RESERVED_85:
        case AI_GROUP_RESERVED_86:
        case AI_GROUP_RESERVED_87:
        case AI_GROUP_RESERVED_88:
        case AI_GROUP_RESERVED_89:
        case AI_GROUP_RESERVED_90:
        case AI_GROUP_RESERVED_91:
        case AI_GROUP_RESERVED_92:
        case AI_GROUP_RESERVED_93:
        case AI_GROUP_RESERVED_94:
        case AI_GROUP_RESERVED_95:
        case AI_GROUP_RESERVED_96:
        case AI_GROUP_RESERVED_97:
        case AI_GROUP_RESERVED_98:
        case AI_GROUP_RESERVED_99:
        case AI_GROUP_RESERVED_100:
            // ^ Reserved
        case AI_GROUP_CU_1:
        case AI_GROUP_CU_2:
        case AI_GROUP_CU_3:
        case AI_GROUP_CU_4:
        case AI_GROUP_CU_5:
        case AI_GROUP_CU_6:
        case AI_GROUP_CU_7:
        case AI_GROUP_CU_8:
        case AI_GROUP_CU_9:
        case AI_GROUP_CU_10:
            // ^ Custom
            TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) has invalid action type {} ({}), skipped.",
                action.Id, action.Index, GetActionName(action.Type), action.Type);
            return false;
        default:
            return true;
    }
}

bool AIGroupMgr::IsTargetTypeValid(ActionSetActionHolder const& action)
{
    if (action.TargetType >= AIGROUP_TARGET_MAX)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) has invalid target type {}, skipped.",
            action.Id, action.Index, action.TargetType);
        return false;
    }

    switch (action.TargetType)
    {
        case AIGROUP_TARGET_CREATURE_GUID:
            if (!IsTargetSpawnValid(action, action.TargetParam1, true))
                return false;
            break;
        case AIGROUP_TARGET_CREATURE_DISTANCE:
            if (!IsTargetCreatureValid(action, action.TargetParam1))
                return false;
            if (!IsTargetSearchDistValid(action, action.TargetParam2))
                return false;
            break;
        case AIGROUP_TARGET_GAMEOBJECT_GUID:
            if (!IsTargetSpawnValid(action, action.TargetParam1, false))
                return false;
            break;
        case AIGROUP_TARGET_GAMEOBJECT_DISTANCE:
            if (!IsTargetGameObjectValid(action, action.TargetParam1))
                return false;
            if (!IsTargetSearchDistValid(action, action.TargetParam2))
                return false;
            break;
        case AIGROUP_TARGET_PLAYER_DISTANCE:
            if (!IsTargetSearchDistValid(action, action.TargetParam1))
                return false;
            break;
        case AIGROUP_TARGET_CLOSEST_CREATURE:
            if (!IsTargetCreatureValid(action, action.TargetParam1))
                return false;
            if (!IsTargetSearchDistValid(action, action.TargetParam2))
                return false;
            if (!IsTargetBooleanValid(action, action.TargetParam3))
                return false;
            break;
        case AIGROUP_TARGET_CLOSEST_GAMEOBJECT:
            if (!IsTargetGameObjectValid(action, action.TargetParam1))
                return false;
            if (!IsTargetSearchDistValid(action, action.TargetParam2))
                return false;
            break;
        case AIGROUP_TARGET_CLOSEST_PLAYER:
            if (!IsTargetSearchDistValid(action, action.TargetParam1))
                return false;
            break;
        case AIGROUP_TARGET_CLOSEST_ENEMY:
            if (!IsTargetSearchDistValid(action, action.TargetParam1))
                return false;
            if (!IsTargetBooleanValid(action, action.TargetParam2))
                return false;
            break;
        case AIGROUP_TARGET_CLOSEST_FRIENDLY:
            if (!IsTargetSearchDistValid(action, action.TargetParam1))
                return false;
            if (!IsTargetBooleanValid(action, action.TargetParam2))
                return false;
            break;
        case AIGROUP_TARGET_VEHICLE_PASSENGER:
            if (!IsTargetSeatIndexValid(action, action.TargetParam1))
                return false;
            break;
        default:
            break;
    }

    return true;
}

bool AIGroupMgr::IsActionPathMarksValid(ActionSetActionHolder const& action)
{
    if ((action.LinearPath && action.CircularPath) || (action.LinearPath && action.FlightPath) || (action.CircularPath && action.FlightPath))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) has multiple path marks set (LinearPath: {}, CircularPath: {}, FlightPath: {}), skipped.",
            action.Id, action.Index, action.LinearPath, action.CircularPath, action.FlightPath);
        return false;
    }

    if (action.LinearPath > 1)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid boolean value {} in LinearPath, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, action.LinearPath);
        return false;
    }

    if (action.CircularPath > 1)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid boolean value {} in CircularPath, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, action.CircularPath);
        return false;
    }

    if (action.FlightPath > 1)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid boolean value {} in FlightPath, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, action.FlightPath);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsSpellValid(ActionSetActionHolder const& action, double entry)
{
    if (!IsPositiveIntegerInUint32Range(entry) || !sSpellMgr->GetSpellInfo(uint32(entry)))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses non-existent spell {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, entry);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsBroadcastTextValid(ActionSetActionHolder const& action, double entry)
{
    if (!IsPositiveIntegerInUint32Range(entry) || !sObjectMgr->GetBroadcastText(uint32(entry)))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses non-existent broadcast text {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, entry);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsRandomTextValid(ActionSetActionHolder const& action, double entry)
{
    if (!IsPositiveIntegerInUint32Range(entry) || entry)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses Random Text {} (currently not supported), skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, entry);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsCreatureValid(ActionSetActionHolder const& action, double entry)
{
    if (!IsPositiveIntegerInUint32Range(entry) || !sObjectMgr->GetCreatureTemplate(uint32(entry)))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses non-existent creature entry {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, entry);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsAnimTierValid(ActionSetActionHolder const& action, double value)
{
    if (!IsNonNegativeIntegerInUint8Range(value) || value >= static_cast<uint8>(AnimTier::Max))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Anim Tier {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, value);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsEmoteValid(ActionSetActionHolder const& action, double entry)
{
    if (!IsNonNegativeIntegerInUint32Range(entry) || !sEmotesStore.LookupEntry(uint32(entry)))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses non-existent emote {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, entry);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsSoundValid(ActionSetActionHolder const& action, double entry)
{
    if (!IsPositiveIntegerInUint32Range(entry) || !sSoundEntriesStore.LookupEntry(uint32(entry)))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses non-existent sound {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, entry);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsQuestValid(ActionSetActionHolder const& action, double entry)
{
    if (!IsPositiveIntegerInUint32Range(entry) || !sObjectMgr->GetQuestTemplate(uint32(entry)))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses non-existent quest {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, entry);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsZoneValid(ActionSetActionHolder const& action, double entry)
{
    if (!IsNonNegativeIntegerInUint32Range(entry) || (entry != 0 && !sAreaTableStore.LookupEntry(uint32(entry))))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses non-existent zone {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, entry);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsItemValid(ActionSetActionHolder const& action, double entry)
{
    if (!IsPositiveIntegerInUint32Range(entry) || !sItemStore.LookupEntry(uint32(entry)))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses non-existent item {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, entry);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsFactionValid(ActionSetActionHolder const& action, double entry)
{
    if (!IsPositiveIntegerInUint32Range(entry) || !sFactionStore.LookupEntry(uint32(entry)))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses non-existent faction {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, entry);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsAnimKitValid(ActionSetActionHolder const& action, double entry)
{
    if (!IsPositiveIntegerInUint32Range(entry) || entry)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses AnimKitId {} (master only), skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, entry);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsDungeonEncounterValid(ActionSetActionHolder const& action, double entry)
{
    if (!IsPositiveIntegerInUint32Range(entry) || !sDungeonEncounterStore.LookupEntry(uint32(entry)))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses non-existent Dungeon Encounter {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, entry);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsBooleanValid(ActionSetActionHolder const& action, double value)
{
    if (value != 0 && value != 1)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid boolean value {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, value);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsPercentValid(ActionSetActionHolder const& action, double percent)
{
    if (percent < 1 || percent > 100)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid percent value {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, percent);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsSearchRadiusValid(ActionSetActionHolder const& action, double radius)
{
    if (radius < 0 || radius > 500)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid search radius {} (must be between 0 and 500), skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, radius);
        return false;
    }

    if (radius && action.StringId.empty())
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses search radius {} but has no StringId field filled, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, radius);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsDistanceValid(ActionSetActionHolder const& action, double distance, DistanceType type)
{
    switch (type)
    {
        case DistanceType::ApproachDist:
            if (distance < 0 || distance > 50)
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Approach Dist {} (must be between 0 and 50), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, distance);
                return false;
            }
            break;
        case DistanceType::WanderRadius:
            if (distance < 1 || distance > 50)
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Wander Radius {} (must be between 1 and 50), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, distance);
                return false;
            }
            break;
        case DistanceType::AttackRadius:
            if (distance < 10 || distance > 500)
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Attack Radius {} (must be between 10 and 500), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, distance);
                return false;
            }
            break;
        case DistanceType::CloseEnoughDist:
            if (distance < 1 || distance > 50)
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Close Enough Dist {} (must be between 1 and 50), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, distance);
                return false;
            }
            break;
        case DistanceType::GuardDist:
            if (distance < 1 || distance > 50)
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Guard Dist {} (must be between 1 and 50), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, distance);
                return false;
            }
            break;
        case DistanceType::SpreadSpacing:
            if (distance < 1 || distance > 30)
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Spread / Spacing {} (must be between 1 and 30), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, distance);
                return false;
            }
            break;
        case DistanceType::YardsToMove:
            if (distance < 1 || distance > 100)
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Yards to Move {} (must be between 1 and 100), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, distance);
                return false;
            }
            break;
        case DistanceType::FatalDistance:
            if (distance < 50 || distance > 200)
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Fatal Distance {} (must be between 50 and 200), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, distance);
                return false;
            }
            break;
        case DistanceType::HoverHeight:
            if (distance < 0 || distance > 50)
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Hover Height {} (must be between 0 and 50), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, distance);
                return false;
            }
            break;
        case DistanceType::VerticalDistance:
            if (distance < 1 || distance > 100)
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Vertical Distance {} (must be between 1 and 100), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, distance);
                return false;
            }
            break;
        case DistanceType::ZOffset:
            if (distance < 100 || distance > 100)
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Z Offset {} (must be between -100 and 100), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, distance);
                return false;
            }
            break;
        case DistanceType::CircleRadiusMin:
            if (distance < 1 || distance > 50)
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Radius Min {} (must be between 1 and 50), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, distance);
                return false;
            }
            break;
        case DistanceType::CircleRadiusMax:
            if (distance < 1 || distance > 50)
            {
                TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Radius Max {} (must be between 1 and 50), skipped.",
                    action.Id, action.Index, GetActionName(action.Type), action.Type, distance);
                return false;
            }
            break;
        default:
            return false;
    }

    return true;
}

bool AIGroupMgr::IsSpellScriptValid(ActionSetActionHolder const& action, double script)
{
    if (script)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses Spell Script {} (currently not supported), skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, script);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsSpeedMultiplierValid(ActionSetActionHolder const& action, double multiplier)
{
    if (multiplier < 0 || multiplier > 10)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Speed Multiplier {} (must be between 0 and 10), skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, multiplier);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsGameObjectActionValid(ActionSetActionHolder const& action, double gameObjectAction)
{
    GameObjectActions parsedAction = static_cast<GameObjectActions>(static_cast<uint32>(gameObjectAction));

    if (!GameObject::IsGameObjectActionAllowed(parsedAction))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Game Object Action {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, static_cast<uint32>(parsedAction));
        return false;
    }

    return true;
}

bool AIGroupMgr::IsDisplayIndexValid(ActionSetActionHolder const& action, double index)
{
    if (!IsNonNegativeIntegerInUint8Range(index) || index >= static_cast<uint8>(CreatureDisplayInfoIndex::Max))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses incorrect Display Index {} (must be between 0 and 4), skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, index);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsSeatIndexValid(ActionSetActionHolder const& action, double index)
{
    if (index < 0 || index >= MAX_VEHICLE_SEATS || !IsIntegerDouble(index))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses incorrect Seat Index {} (must be between 0 and {}), skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, index, MAX_VEHICLE_SEATS);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsTriggerValid(ActionSetActionHolder const& action, double trigger)
{
    if (trigger < 1 || trigger > 500 || !IsIntegerDouble(trigger))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Trigger Param {} (must be between 1 and 500), skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, trigger);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsStandardAngleValid(ActionSetActionHolder const& action, double angle)
{
    if (angle < 0 || angle > 360)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid angle {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, angle);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsExtendedAngleValid(ActionSetActionHolder const& action, double angle)
{
    if (angle < -360 || angle > 360)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid angle {} (must be between -360 and 360), skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, angle);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsNormalizedAngleValid(ActionSetActionHolder const& action, double angle)
{
    if (angle < -180 || angle > 180)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid angle {} (must be between -180 and 180), skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, angle);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsBasePointValid(ActionSetActionHolder const& action, double point)
{
    if (!IsIntegerDouble(point) || point < std::numeric_limits<int32>::min() || point > std::numeric_limits<int32>::max())
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Base Point ({}), skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, point);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsTaxiPathValid(ActionSetActionHolder const& action, double path)
{
    if (!IsPositiveIntegerInUint32Range(path) || !sTaxiPathStore.LookupEntry(uint32(path)))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses non-existent Taxi Path {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, path);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsDisplayTimeValid(ActionSetActionHolder const& action, double time)
{
    if (time || time < 0 || time > 300)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses Display Time {} (master only), skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, time);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsMaxJumpHeightValid(ActionSetActionHolder const& action, double height)
{
    if (!IsIntegerDouble(height) || height < 0 || height > 500)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Max Jump Height, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, height);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsMinJumpHeightValid(ActionSetActionHolder const& action, double height)
{
    if (!IsIntegerDouble(height) || height < 0 || height > 250)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses invalid Min Jump Height, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, height);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsGameEventValid(ActionSetActionHolder const& action, double event)
{
    if (!IsPositiveIntegerInUint32Range(event))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) uses non-existent GameEvent {}, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type, event);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsTargetBooleanValid(ActionSetActionHolder const& action, uint32 value)
{
    if (value > 1)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with target type {} ({}) uses invalid boolean value {}, skipped.",
            action.Id, action.Index, GetTargetName(action.TargetType), action.TargetType, value);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsTargetSearchDistValid(ActionSetActionHolder const& action, uint32 value)
{
    if (value > 500)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with target type {} ({}) uses invalid search radius {} (must be between 0 and 500), skipped.",
            action.Id, action.Index, GetTargetName(action.TargetType), action.TargetType, value);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsTargetCreatureValid(ActionSetActionHolder const& action, uint32 value)
{
    if (!sObjectMgr->GetCreatureTemplate(value))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with target type {} ({}) uses non-existent creature entry {}, skipped.",
            action.Id, action.Index, GetTargetName(action.TargetType), action.TargetType, value);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsTargetGameObjectValid(ActionSetActionHolder const& action, uint32 value)
{
    if (!sObjectMgr->GetGameObjectTemplate(value))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with target type {} ({}) uses non-existent object entry {}, skipped.",
            action.Id, action.Index, GetTargetName(action.TargetType), action.TargetType, value);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsTargetSpawnValid(ActionSetActionHolder const& action, uint32 value, bool creature)
{
    if (creature ? !sObjectMgr->GetCreatureData(value) : !sObjectMgr->GetGameObjectData(value))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with target type {} uses non-existing {} spawn {}, skipped.",
            action.Id, action.Index, GetTargetName(action.TargetType), creature ? "creature" : "gameobject", value);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsTargetSeatIndexValid(ActionSetActionHolder const& action, uint32 value)
{
    if (value > MAX_VEHICLE_SEATS)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with target type {} ({}) uses invalid seat index {} (must be 0 for all seats or between 1 and {}), skipped.",
            action.Id, action.Index, GetTargetName(action.TargetType), action.TargetType, value, MAX_VEHICLE_SEATS);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsPointOrStringIdFilled(ActionSetActionHolder const& action)
{
    if (!action.Point && action.StringId.empty())
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) requires either Point or StringId, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsPathFieldFilled(ActionSetActionHolder const& action)
{
    if (!action.Path)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) requires Path, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsNonOptionalTimeAFilled(ActionSetActionHolder const& action)
{
    if (!action.TimeA)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) requires TimeA, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsStringIdFieldFilled(ActionSetActionHolder const& action)
{
    if (action.StringId.empty())
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) requires StringId, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsLinearPathFieldFilled(ActionSetActionHolder const& action)
{
    if (!action.LinearPath)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) requires LinearPath mark, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsCircularPathFieldFilled(ActionSetActionHolder const& action)
{
    if (!action.CircularPath)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) requires CircularPath mark, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsFlightPathFieldFilled(ActionSetActionHolder const& action)
{
    if (!action.FlightPath)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) requires FlightPath mark, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsLinearOrFlightPathFieldFilled(ActionSetActionHolder const& action)
{
    if (!action.LinearPath && !action.FlightPath)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} ({}) requires LinearPath or FlightPath mark, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type);
        return false;
    }

    return true;
}

bool AIGroupMgr::IsActionFlagsValid(ActionSetActionHolder const& action)
{
    /// @todo: Not sure if this is handled correctly, maybe we should go with an list of actions instead of path-only actions
    if (!ActionHasPath(action) && (action.Flags & static_cast<uint32>(ActionFlags::PathFlagsMask)) != 0)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) has a movement flag on non-movement action type {} ({}), skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type);
        return false;
    }

    if (!ActionHasStringId(action) && (action.Flags & static_cast<uint32>(ActionFlags::StringIdFlagsMask)) != 0)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) has a flag requiring a StringId, but action type {} ({}) has no StringId field, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type);
        return false;
    }

    if (!ActionHasNamedPoint(action) && (action.Flags & static_cast<uint32>(ActionFlags::PauseIfCantFindNamedPoint)) != 0)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) uses PauseIfCantFindNamedPoint flag on action type {} ({}) which has no named point, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type);
        return false;
    }

    if (!ActionHasChatOutput(action) && (action.Flags & static_cast<uint32>(ActionFlags::HideChatOutput)) != 0)
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) uses HideChatOutput flag on action type {} ({}) which is not a chat action, skipped.",
            action.Id, action.Index, GetActionName(action.Type), action.Type);
        return false;
    }

    if ((action.Flags & static_cast<uint32>(ActionFlags::SteeringConflict)) == (static_cast<uint32>(ActionFlags::SteeringConflict)))
    {
        TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) has conflicting AI Steering flags enabled simultaneously, skipped.",
            action.Id, action.Index);
        return false;
    }

    /// @todo: More flags validation?

    return true;
}

bool AIGroupMgr::ActionHasPath(ActionSetActionHolder const& action)
{
    return StaticActionSetTypeData[action.Type].HasPath;
}

bool AIGroupMgr::ActionHasStringId(ActionSetActionHolder const& action)
{
    return StaticActionSetTypeData[action.Type].HasStringId;
}

bool AIGroupMgr::ActionHasNamedPoint(ActionSetActionHolder const& action)
{
    return StaticActionSetTypeData[action.Type].HasPoint;
}

bool AIGroupMgr::ActionHasChatOutput(ActionSetActionHolder const& action)
{
    switch (action.Type)
    {
        case AI_GROUP_UNIT_SAY:
        case AI_GROUP_UNIT_SAY_RANDOM:
        case AI_GROUP_UNIT_YELL:
        case AI_GROUP_UNIT_YELL_RANDOM:
        case AI_GROUP_UNIT_YELL_ZONE:
        case AI_GROUP_UNIT_YELL_ZONE_RANDOM:
        case AI_GROUP_UNIT_BOSS_EMOTE:
        case AI_GROUP_UNIT_BOSS_EMOTE_ZONE:
        case AI_GROUP_UNIT_SAY_ZONE:
        case AI_GROUP_UNIT_SAY_ZONE_RANDOM:
        case AI_GROUP_UNIT_SAY_PLAYER:
        case AI_GROUP_UNIT_SAY_PLAYER_RANDOM:
        case AI_GROUP_UNIT_YELL_PLAYER:
        case AI_GROUP_UNIT_YELL_PLAYER_RANDOM:
            return true;
        default:
            return false;
    }
}

AIGroupMgr::ObjectTypeMask AIGroupMgr::GetObjectTypeMask(AI_GROUP_ACTION action)
{
    switch (action)
    {
        case AI_GROUP_SPAWN:
        case AI_GROUP_MOVETO:
        case AI_GROUP_TELEPORT:
        case AI_GROUP_WANDER:
        case AI_GROUP_ATTACK_ALL:
        case AI_GROUP_WANDER_AREA:
        case AI_GROUP_FOLLOW_GUID:
        case AI_GROUP_FOLLOW_PATH:
        case AI_GROUP_PATROL_LINE:
        case AI_GROUP_PATROL_CIRCLE:
        case AI_GROUP_GUARD_GUID:
        case AI_GROUP_GUARD_AREA:
        case AI_GROUP_SET_FORMATION:
        case AI_GROUP_UNIT_CHANGE_MODE_OBSOLETE:
        case AI_GROUP_UNIT_SAY:
        case AI_GROUP_UNIT_CAST:
        case AI_GROUP_UNIT_ACTIVATE_OBJECT:
        case AI_GROUP_DESPAWN:
        case AI_GROUP_SET_RADIUS_OBSOLETE:
        case AI_GROUP_SET_FACTION_OBSOLETE:
        case AI_GROUP_UNIT_SET_FACING:
        case AI_GROUP_UNIT_FACE_GUID:
        case AI_GROUP_UNIT_EMOTE:
        case AI_GROUP_MOVETO_GUID:
        case AI_GROUP_ATTACK_GUID:
        case AI_GROUP_UNIT_MOUNT:
        case AI_GROUP_UNIT_DISMOUNT:
        case AI_GROUP_UNIT_UNINTERACTIBLE:
        case AI_GROUP_UNIT_UNINTERACTIBLE_RESET:
        case AI_GROUP_UNIT_MODE:
        case AI_GROUP_UNIT_MODE_RESET:
        case AI_GROUP_UNIT_FACTION:
        case AI_GROUP_UNIT_FACTION_RESET:
        case AI_GROUP_UNIT_RADIUS:
        case AI_GROUP_UNIT_RADIUS_RESET:
        case AI_GROUP_QUEST_COMPLETE:
        case AI_GROUP_UNIT_QUESTGIVER:
        case AI_GROUP_UNIT_TRAINER:
        case AI_GROUP_SPLINE_PATH:
        case AI_GROUP_PLAYER_ACTION:
        case AI_GROUP_RETURN_HOME:
        case AI_GROUP_UNIT_SAY_RANDOM:
        case AI_GROUP_UNIT_YELL:
        case AI_GROUP_UNIT_YELL_RANDOM:
        case AI_GROUP_UNIT_SET_ITEM_MAINHAND:
        case AI_GROUP_UNIT_RESET_ITEM_MAINHAND:
        case AI_GROUP_UNIT_CHAT_EMOTE:
        case AI_GROUP_UNIT_CHAT_EMOTE_RANDOM:
        case AI_GROUP_UNIT_GENERATE_EVENT:
        case AI_GROUP_VENDOR_IDLE_OBSOLETE:
        case AI_GROUP_QUEST_FAILED:
        case AI_GROUP_UNIT_TRIGGERS:
        case AI_GROUP_UNIT_TRIGGERS_RESET:
        case AI_GROUP_UNIT_LEAVE_COMBAT:
        case AI_GROUP_IDLE_COMBAT_START:
        case AI_GROUP_IDLE_COMBAT_STOP:
        case AI_GROUP_UNIT_IMMUNEPC:
        case AI_GROUP_UNIT_IMMUNEPC_RESET:
        case AI_GROUP_UNIT_IMMUNENPC:
        case AI_GROUP_UNIT_IMMUNENPC_RESET:
        case AI_GROUP_UNIT_UNKILLABLE:
        case AI_GROUP_UNIT_UNKILLABLE_RESET:
        case AI_GROUP_UNIT_SPELLS:
        case AI_GROUP_UNIT_SPELLS_RESET:
        case AI_GROUP_ATTACK_ALL_INSTANCE:
        case AI_GROUP_UNIT_SEND_LOCAL_EVENT:
        case AI_GROUP_UNIT_BROADCAST_LOCAL_EVENT:
        case AI_GROUP_UNIT_FLEE:
        case AI_GROUP_UNIT_RETREAT:
        case AI_GROUP_AVOID:
        case AI_GROUP_AVOID_GUID:
        case AI_GROUP_UNIT_ACTIVATE_OBJECTS:
        case AI_GROUP_UNIT_STRINGID:
        case AI_GROUP_UNIT_STRINGID_RESET:
        case AI_GROUP_UNIT_SET_ITEM_OFFHAND:
        case AI_GROUP_UNIT_RESET_ITEM_OFFHAND:
        case AI_GROUP_UNIT_SET_ITEM_RANGED:
        case AI_GROUP_UNIT_RESET_ITEM_RANGED:
        case AI_GROUP_UNIT_SHEATHE:
        case AI_GROUP_UNIT_UNSHEATHE:
        case AI_GROUP_UNIT_CANCEL_CAST:
        case AI_GROUP_UNIT_CANCEL_AURA:
        case AI_GROUP_UNIT_FINISH_CAST:
        case AI_GROUP_EMOTE_STATE:
        case AI_GROUP_UNIT_CALL_FOR_HELP:
        case AI_GROUP_FLIGHT_PATH:
        case AI_GROUP_UNIT_COMBAT_TRIGGER:
        case AI_GROUP_UNIT_GOSSIP:
        case AI_GROUP_UNIT_KILL_CREDIT:
        case AI_GROUP_UNIT_WHISPER:
        case AI_GROUP_UNIT_WHISPER_RANDOM:
        case AI_GROUP_UNIT_NO_LOOT:
        case AI_GROUP_UNIT_NO_LOOT_RESET:
        case AI_GROUP_UNIT_NO_XP:
        case AI_GROUP_UNIT_NO_XP_RESET:
        case AI_GROUP_UNIT_PVP_ENABLING:
        case AI_GROUP_UNIT_PVP_ENABLING_RESET:
        case AI_GROUP_UNIT_PLAY_MUSIC:
        case AI_GROUP_UNIT_PLAY_SOUND:
        case AI_GROUP_UNIT_SET_LOOT:
        case AI_GROUP_UNIT_FLOATING:
        case AI_GROUP_UNIT_FLOATING_RESET:
        case AI_GROUP_SPAWN_FORCED:
        case AI_GROUP_UNIT_UNSHEATHE_RANGE:
        case AI_GROUP_UNIT_CHAT_EMOTE_ZONE:
        case AI_GROUP_UNIT_CHAT_EMOTE_ZONE_RANDOM:
        case AI_GROUP_UNIT_YELL_ZONE:
        case AI_GROUP_UNIT_YELL_ZONE_RANDOM:
        case AI_GROUP_UNIT_PLAY_MUSIC_ZONE:
        case AI_GROUP_UNIT_PLAY_SOUND_ZONE:
        case AI_GROUP_UNIT_IGNORE_COMBAT:
        case AI_GROUP_UNIT_IGNORE_COMBAT_RESET:
        case AI_GROUP_RESTART_ACTIONS_WSE:
        case AI_GROUP_ABORT_ACTION_SET_WSE:
        case AI_GROUP_UNIT_BOSS_EMOTE:
        case AI_GROUP_UNIT_BOSS_EMOTE_ZONE:
        case AI_GROUP_TRIGGER_ACTIONS_NEAREST_UNIT_IC:
        case AI_GROUP_UNIT_CAST_FAILURE:
        case AI_GROUP_UNIT_NO_REPUTATION:
        case AI_GROUP_UNIT_NO_REPUTATION_RESET:
        case AI_GROUP_SPLINE_PATH_LOOP:
        case AI_GROUP_UNIT_VENDOR:
        case AI_GROUP_UNIT_RESET_VENDOR_LISTS:
        case AI_GROUP_TRIGGER_ACTIONS_UNITS:
        case AI_GROUP_TRIGGER_ACTIONS_NEAREST_UNIT:
        case AI_GROUP_UNIT_SAY_ZONE:
        case AI_GROUP_UNIT_SAY_ZONE_RANDOM:
        case AI_GROUP_UNIT_SEND_LOCAL_EVENT_SELF:
        case AI_GROUP_UNIT_SESSILE:
        case AI_GROUP_UNIT_SESSILE_RESET:
        case AI_GROUP_UNIT_RAID_LOCK:
        case AI_GROUP_UNIT_RAID_LOCK_RESET:
        case AI_GROUP_QUEST_COMPLETE_TRIGGERING_PLAYER:
        case AI_GROUP_QUEST_CLEARED_TRIGGERING_PLAYER:
        case AI_GROUP_UNIT_CHAT_PARTY:
        case AI_GROUP_UNIT_CLEAR_COOLDOWNS:
        case AI_GROUP_UNIT_PLAY_TARGETED_SOUND:
        case AI_GROUP_UNIT_PLAY_TARGETED_MUSIC:
        case AI_GROUP_UNIT_RESET_INITIAL_SPELL_COOLDOWNS:
        case AI_GROUP_UNIT_NO_MELEE:
        case AI_GROUP_UNIT_NO_MELEE_RESET:
        case AI_GROUP_FALL_TO_THE_GROUND:
        case AI_GROUP_UNIT_UPDATE_INTERACTION:
        case AI_GROUP_UNIT_BOSS_WHISPER:
        case AI_GROUP_UNIT_BOSS_WHISPER_RANDOM:
        case AI_GROUP_MOVE_RELATIVE_CURRENT_FACING:
        case AI_GROUP_UNIT_DONT_CLEAR_TAP:
        case AI_GROUP_UNIT_KILL_CREDIT_TAP:
        case AI_GROUP_UNIT_CAST_WITH_POINTS:
        case AI_GROUP_UNIT_RIDE_VEHICLE:
        case AI_GROUP_UNIT_ABANDON_VEHICLE:
        case AI_GROUP_PLAY_MOVIE:
        case AI_GROUP_JUMP_POINT:
        case AI_GROUP_JUMP_GUID:
        case AI_GROUP_MOVETO_THEN_JUMP:
        case AI_GROUP_UNIT_FATAL_FALL_DISTANCE:
        case AI_GROUP_UNIT_FATAL_FALL_DISTANCE_RESET:
        case AI_GROUP_UNIT_SET_ANIMATION_TIER:
        case AI_GROUP_UNIT_SEND_TAP_LIST:
        case AI_GROUP_UNIT_GET_TAP_LIST:
        case AI_GROUP_UNIT_HOVER_HEIGHT:
        case AI_GROUP_UNIT_HOVER_HEIGHT_RESET:
        case AI_GROUP_TIER_TRANSITION_LAND:
        case AI_GROUP_TIER_TRANSITION_TAKE_OFF:
        case AI_GROUP_TIER_TRANSITION_MOVETO:
        case AI_GROUP_TIER_TRANSITION_MOVETO_GUID:
        case AI_GROUP_TIER_TRANSITION_FOLLOW_PATH:
        case AI_GROUP_UNIT_KILL_CREDIT_PLAYER:
        case AI_GROUP_SUSPEND_TRIGGER_ACTION:
        case AI_GROUP_UNIT_VEHICLE_RECORD:
        case AI_GROUP_UNIT_VEHICLE_RECORD_RESET:
        case AI_GROUP_UNIT_IMMUNITIES:
        case AI_GROUP_UNIT_IMMUNITIES_RESET:
        case AI_GROUP_SEND_CONTENT_ALERT:
        case AI_GROUP_UNIT_SAY_PLAYER:
        case AI_GROUP_UNIT_YELL_PLAYER:
        case AI_GROUP_UNIT_START_QUEST:
        case AI_GROUP_UNIT_SAY_PLAYER_RANDOM:
        case AI_GROUP_UNIT_YELL_PLAYER_RANDOM:
        case AI_GROUP_UNIT_START_LOOPING_ANIM_KIT:
        case AI_GROUP_UNIT_STOP_LOOPING_ANIM_KIT:
        case AI_GROUP_UNIT_PLAY_ONESHOT_ANIM_KIT:
        case AI_GROUP_UNIT_SET_MOVEMENT_ANIM_KIT:
        case AI_GROUP_UNIT_SET_MELEE_ANIM_KIT:
        case AI_GROUP_UNIT_INTERACT_SPELL:
        case AI_GROUP_UNIT_INTERACT_SPELL_RESET:
        case AI_GROUP_UNIT_INTERACT_SPELL_CONDITION:
        case AI_GROUP_UNIT_INTERACT_SPELL_CONDITION_RESET:
        case AI_GROUP_UNIT_NO_NPC_DAMAGE_BELOW_85_PTC:
        case AI_GROUP_UNIT_NO_NPC_DAMAGE_BELOW_85_PTC_RESET:
        case AI_GROUP_UNIT_FACE_ANGLE_RELATIVE:
        case AI_GROUP_UNIT_BOSS_UNIT_FRAMES_PRIORITY:
        case AI_GROUP_UNIT_BOSS_UNIT_FRAMES_PRIORITY_RESET:
        case AI_GROUP_UNIT_NO_THREAT_FEEDBACK:
        case AI_GROUP_UNIT_NO_THREAT_FEEDBACK_RESET:
        case AI_GROUP_UNIT_CHAT_EMOTE_PLAYER:
        case AI_GROUP_UNIT_CHAT_EMOTE_PLAYER_RANDOM:
        case AI_GROUP_UNIT_EMOTE_PLAYER:
        case AI_GROUP_UNIT_SET_QUEST_LOOT:
        case AI_GROUP_UNIT_CAST_RANDOM_UNIT:
        case AI_GROUP_UNIT_CAST_RANDOM_PLAYER:
        case AI_GROUP_UNIT_CAST_OTHER_UNIT:
        case AI_GROUP_MOVE_CIRCLE_RELATIVE:
        case AI_GROUP_RETURN_HOME_INSTANTLY:
        case AI_GROUP_ABORT_ACTION_SET_NO_STRINGID:
        case AI_GROUP_ABORT_ACTION_SET_COMBAT_CONDITION_TRUE:
        case AI_GROUP_FORCE_COMBAT:
        case AI_GROUP_STOP_FORCE_COMBAT:
        case AI_GROUP_UNIT_UNTARGETABLE_BY_CLIENT:
        case AI_GROUP_UNIT_UNTARGETABLE_BY_CLIENT_RESET:
        case AI_GROUP_UNIT_NO_MELEE_APPROACH:
        case AI_GROUP_UNIT_NO_MELEE_APPROACH_RESET:
        case AI_GROUP_UNIT_RAID_LOCK_TAP_LIST:
        case AI_GROUP_UNIT_CANNOT_TURN:
        case AI_GROUP_UNIT_CANNOT_TURN_RESET:
        case AI_GROUP_UNIT_PREFER_NPCS_ENEMIES:
        case AI_GROUP_UNIT_PREFER_NPCS_ENEMIES_RESET:
        case AI_GROUP_UNIT_PERFORM_SPELL_VISUAL_KIT:
        case AI_GROUP_UNIT_PERFORM_SPELL_VISUAL:
        case AI_GROUP_UNIT_PERFORM_SPELL_VISUAL_ACTIONS:
        case AI_GROUP_UNIT_NO_LEAVECOMBAT_STATE_RESTORE:
        case AI_GROUP_UNIT_DESPAWN_PERSISTENT_AURA_OBJECTS:
        case AI_GROUP_UNIT_DEFAULT_MOUNT:
        case AI_GROUP_UNIT_DEFAULT_MOUNT_RESET:
        case AI_GROUP_ABORT_ACTION_SET_FOUND_STRINGID:
        case AI_GROUP_UNSUPPRESS_NPC_GREETINGS:
        case AI_GROUP_SUPPRESS_NPC_GREETINGS:
        case AI_GROUP_UNIT_CLEAR_BOSS_EMOTES:
        case AI_GROUP_UNIT_CLEAR_BOSS_EMOTES_ZONE:
        case AI_GROUP_UNIT_CLEAR_BOSS_EMOTES_PLAYER:
        case AI_GROUP_UNIT_INTERACT_WHILE_HOSTILE:
        case AI_GROUP_UNIT_INTERACT_WHILE_HOSTILE_RESET:
        case AI_GROUP_UNIT_MODEL_HIGHLIGHT_SUPPRESSION:
        case AI_GROUP_UNIT_MODEL_HIGHLIGHT_SUPPRESSION_RESET:
        case AI_GROUP_FOLLOW_TAXI_PATH:
        case AI_GROUP_FOLLOW_TAXI_PATH_RELATIVE:
        case AI_GROUP_START_DUNGEON_ENCOUNTER:
        case AI_GROUP_END_DUNGEON_ENCOUNTER:
        case AI_GROUP_UNIT_WILD_BATTLEPET_LEVEL:
        case AI_GROUP_UNIT_WILD_BATTLEPET_LEVEL_RESET:
        case AI_GROUP_UNIT_TRACK_PLAYER_STAT:
        case AI_GROUP_UNIT_CANNOT_PENETRATE_WATER:
        case AI_GROUP_UNIT_CANNOT_PENETRATE_WATER_RESET:
        case AI_GROUP_UNIT_DESPAWN_STRINGID:
        case AI_GROUP_UNIT_SET_SAFE_LOCATION:
        case AI_GROUP_UNIT_TREAT_UNIT_AS_RAID_UNIT:
        case AI_GROUP_UNIT_TREAT_UNIT_AS_RAID_UNIT_RESET:
        case AI_GROUP_UNIT_DESPAWN_SUMMONED_AREA_TRIGGERS:
        case AI_GROUP_UNIT_ADD_PERMANENT_WORLD_EFFECT:
        case AI_GROUP_UNIT_REMOVE_PERMANENT_WORLD_EFFECT:
        case AI_GROUP_UNIT_CAST_WITH_POINTS_OTHER_UNIT:
        case AI_GROUP_UNIT_SET_ANCHOR_POINT:
        case AI_GROUP_CIRCLE_UNIT:
        case AI_GROUP_RUN_SPELL_SCRIPT:
        case AI_GROUP_TURN_IN_PLACE_DEGREES:
        case AI_GROUP_TURN_IN_PLACE_TIMED:
        case AI_GROUP_UNIT_PREFER_UNENGAGED_TARGETS:
        case AI_GROUP_UNIT_GENERATE_SPAWNGROUP_EVENT:
        case AI_GROUP_PUSH_ACTIONSET:
        case AI_GROUP_MOVE_ON_PATH_GRAPH_TO_POINT:
        case AI_GROUP_TRIGGER_ACTIONS_ON_SELF:
        case AI_GROUP_UNIT_EJECT_PASSENGER:
        case AI_GROUP_PERFORM_ACTIONSET:
        case AI_GROUP_UNIT_PAUSE_SPELL_COOLDOWNS:
        case AI_GROUP_UNIT_RESUME_SPELL_COOLDOWNS:
        case AI_GROUP_UNIT_TRIGGER_SPELL_CATEGORY_COOLDOWN:
        case AI_GROUP_UNIT_PLAY_SOUND_ON_ITSELF_SPEAKERBOT:
        case AI_GROUP_UNIT_STOP_SPEAKERBOT_SOUND:
        case AI_GROUP_UNIT_BECOME_PERSONAL_INVIS_CLONE:
        case AI_GROUP_MOVE_ON_PATH_GRAPH_TO_GUID:
        case AI_GROUP_MOVE_ON_PATH_GRAPH_MULTIPLE_POINTS:
        case AI_GROUP_UNIT_NEVER_EVADE:
        case AI_GROUP_UNIT_NEVER_EVADE_RESET:
        case AI_GROUP_UNIT_DONT_LEAVE_COMBAT:
        case AI_GROUP_UNIT_CANCEL_CURRENT_SPELL:
        case AI_GROUP_UNIT_SAY_GAME_REGION:
        case AI_GROUP_UNIT_SAY_GAME_REGION_RANDOM:
        case AI_GROUP_UNIT_YELL_GAME_REGION:
        case AI_GROUP_UNIT_YELL_GAME_REGION_RANDOM:
        case AI_GROUP_COMBAT_POSITION:
        case AI_GROUP_COMBAT_CHASE:
        case AI_GROUP_UNIT_DONT_DISMISS_ON_FLYING_MOUNT:
        case AI_GROUP_UNIT_DONT_DISMISS_ON_FLYING_MOUNT_RES:
            return static_cast<ObjectTypeMask>(ObjectTypeMaskUnit | ObjectTypeMaskVehicle);
        case AI_GROUP_VEHICLE_RECALL_OR_RESPAWN_PASSENGERS:
        case AI_GROUP_VEHICLE_RECALL_LIVING_PASSENGERS:
        case AI_GROUP_VEHICLE_RESPAWN_ALL_PASSENGERS:
            return ObjectTypeMaskVehicle;
        case AI_GROUP_OBJECT_CHAT_EMOTE:
        case AI_GROUP_OBJECT_CHAT_EMOTE_RANDOM:
        case AI_GROUP_OBJECT_ACTIVATE:
        case AI_GROUP_OBJECT_PLAY_MUSIC:
        case AI_GROUP_OBJECT_PLAY_SOUND:
        case AI_GROUP_OBJECT_CHAT_EMOTE_ZONE:
        case AI_GROUP_OBJECT_CHAT_EMOTE_ZONE_RANDOM:
        case AI_GROUP_OBJECT_PLAY_MUSIC_ZONE:
        case AI_GROUP_OBJECT_PLAY_SOUND_ZONE:
        case AI_GROUP_OBJECT_FACTION:
        case AI_GROUP_OBJECT_FACTION_RESET:
        case AI_GROUP_OBJECT_STRINGID:
        case AI_GROUP_OBJECT_STRINGID_RESET:
            return ObjectTypeMaskObject;
        case AI_GROUP_IDLE:
        case AI_GROUP_GENERATE_EVENT:
        case AI_GROUP_PERIODIC_EVENT:
        case AI_GROUP_RANDOM_ACTION_SET:
            return ObjectTypeMaskAll;
        default:
            return static_cast<ObjectTypeMask>(0);
    }
}

AIGroupMgr::ActionSetTypeInfo const AIGroupMgr::StaticActionSetTypeData[AI_GROUP_MAX] =
{
    { "AI_GROUP_SPAWN", { FieldTimeA, FieldExtra2 } },
    { "AI_GROUP_IDLE", { FieldTimeA, FieldTimeB } },
    { "AI_GROUP_MOVETO", { FieldPoint, FieldMoveSpeed, FieldStringId, FieldExtra0, FieldExtra1, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_TELEPORT", { FieldPoint, FieldStringId, FieldExtra0 } },
    { "AI_GROUP_WANDER", { FieldPoint, FieldTimeA, FieldStringId, FieldExtra0, FieldExtra1, FieldExtra2 } },
    { "AI_GROUP_ATTACK_ALL", { FieldExtra0 } },
    { "AI_GROUP_WANDER_AREA", {  } },
    { "AI_GROUP_FOLLOW_GUID", { FieldTimeA, FieldStringId, FieldExtra0, FieldExtra1 } },
    { "AI_GROUP_FOLLOW_PATH", { FieldPath, FieldMoveSpeed, FieldLinearPath, FieldExtra3 } },
    { "AI_GROUP_PATROL_LINE", { FieldPath, FieldTimeA, FieldMoveSpeed, FieldLinearPath, FieldExtra0, FieldExtra1, FieldExtra2, FieldExtra3, FieldExtra4 } },
    { "AI_GROUP_PATROL_CIRCLE", { FieldPath, FieldTimeA, FieldMoveSpeed, FieldCircularPath, FieldExtra3 } },
    { "AI_GROUP_GUARD_GUID", { FieldTimeA, FieldStringId, FieldExtra0, FieldExtra1, FieldExtra3 } },
    { "AI_GROUP_GUARD_AREA", {  } },
    { "AI_GROUP_SET_FORMATION", { FieldExtra0, FieldExtra1, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_CHANGE_MODE_OBSOLETE", {  } },
    { "AI_GROUP_UNIT_SAY", { FieldUnit, FieldExtra0, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_CAST", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_UNIT_ACTIVATE_OBJECT", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_GENERATE_EVENT", { FieldExtra2 } },
    { "AI_GROUP_DESPAWN", {  } },
    { "AI_GROUP_SET_RADIUS_OBSOLETE", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_SET_FACTION_OBSOLETE", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_SET_FACING", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_FACE_GUID", { FieldUnit, FieldStringId, FieldExtra0 } },
    { "AI_GROUP_UNIT_EMOTE", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_MOVETO_GUID", { FieldTimeA, FieldMoveSpeed, FieldStringId, FieldExtra0, FieldExtra1, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_ATTACK_GUID", { FieldStringId, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_UNIT_MOUNT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_DISMOUNT", { FieldUnit } },
    { "AI_GROUP_UNIT_UNINTERACTIBLE", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_UNINTERACTIBLE_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_MODE", { FieldUnit, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_MODE_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_FACTION", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_FACTION_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_RADIUS", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_RADIUS_RESET", { FieldUnit } },
    { "AI_GROUP_QUEST_COMPLETE", {  } },
    { "AI_GROUP_UNIT_QUESTGIVER", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_TRAINER", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_SPLINE_PATH", { FieldPath, FieldMoveSpeed, FieldLinearPath, FieldExtra3 } },
    { "AI_GROUP_PLAYER_ACTION", { FieldExtra2 } },
    { "AI_GROUP_RETURN_HOME", { FieldTimeA, FieldMoveSpeed } },
    { "AI_GROUP_UNIT_SAY_RANDOM", { FieldUnit, FieldExtra0, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_YELL", { FieldUnit, FieldExtra0, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_YELL_RANDOM", { FieldUnit, FieldExtra0, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_SET_ITEM_MAINHAND", { FieldUnit, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_UNIT_RESET_ITEM_MAINHAND", { FieldUnit } },
    { "AI_GROUP_UNIT_CHAT_EMOTE", { FieldUnit, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_UNIT_CHAT_EMOTE_RANDOM", { FieldUnit, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_UNIT_GENERATE_EVENT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_VENDOR_IDLE_OBSOLETE", {  } },
    { "AI_GROUP_QUEST_FAILED", {  } },
    { "AI_GROUP_UNIT_TRIGGERS", { FieldUnit, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_TRIGGERS_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_LEAVE_COMBAT", { FieldExtra2 } },
    { "AI_GROUP_IDLE_COMBAT_START", { FieldTimeA, FieldTimeB } },
    { "AI_GROUP_IDLE_COMBAT_STOP", { FieldTimeA, FieldTimeB } },
    { "AI_GROUP_UNIT_IMMUNEPC", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_IMMUNEPC_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_IMMUNENPC", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_IMMUNENPC_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_UNKILLABLE", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_UNKILLABLE_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_SPELLS", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_SPELLS_RESET", { FieldUnit } },
    { "AI_GROUP_ATTACK_ALL_INSTANCE", {  } },
    { "AI_GROUP_UNIT_SEND_LOCAL_EVENT", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_UNIT_BROADCAST_LOCAL_EVENT", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_FLEE", { FieldTimeA } },
    { "AI_GROUP_UNIT_RETREAT", { FieldTimeA } },
    { "AI_GROUP_OBJECT_CHAT_EMOTE", { FieldUnit, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_OBJECT_CHAT_EMOTE_RANDOM", { FieldUnit, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_AVOID", { FieldPoint, FieldMoveSpeed, FieldStringId, FieldExtra0, FieldExtra1, FieldExtra3 } },
    { "AI_GROUP_AVOID_GUID", { FieldTimeA, FieldMoveSpeed, FieldStringId, FieldExtra0, FieldExtra1, FieldExtra3 } },
    { "AI_GROUP_OBJECT_ACTIVATE", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_ACTIVATE_OBJECTS", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_UNIT_STRINGID", { FieldUnit, FieldStringId, FieldExtra2 } },
    { "AI_GROUP_UNIT_STRINGID_RESET", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_PERIODIC_EVENT", { FieldTimeA, FieldExtra2 } },
    { "AI_GROUP_UNIT_SET_ITEM_OFFHAND", { FieldUnit, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_UNIT_RESET_ITEM_OFFHAND", { FieldUnit } },
    { "AI_GROUP_UNIT_SET_ITEM_RANGED", { FieldUnit, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_UNIT_RESET_ITEM_RANGED", { FieldUnit } },
    { "AI_GROUP_UNIT_SHEATHE", { FieldUnit } },
    { "AI_GROUP_UNIT_UNSHEATHE", { FieldUnit } },
    { "AI_GROUP_UNIT_CANCEL_CAST", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_CANCEL_AURA", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_FINISH_CAST", { FieldUnit, FieldTimeA, FieldTimeB } },
    { "AI_GROUP_EMOTE_STATE", { FieldTimeA, FieldTimeB, FieldExtra2 } },
    { "AI_GROUP_UNIT_CALL_FOR_HELP", { FieldStringId, FieldExtra0 } },
    { "AI_GROUP_FLIGHT_PATH", { FieldPath, FieldMoveSpeed, FieldLinearPath, FieldFlightPath, FieldExtra3 } },
    { "AI_GROUP_UNIT_COMBAT_TRIGGER", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_UNIT_GOSSIP", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_KILL_CREDIT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_WHISPER", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_WHISPER_RANDOM", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_NO_LOOT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_NO_LOOT_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_NO_XP", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_NO_XP_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_PVP_ENABLING", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_PVP_ENABLING_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_PLAY_MUSIC", { FieldUnit, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_UNIT_PLAY_SOUND", { FieldUnit, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_UNIT_SET_LOOT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_FLOATING", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_FLOATING_RESET", { FieldUnit } },
    { "AI_GROUP_OBJECT_PLAY_MUSIC", { FieldUnit, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_OBJECT_PLAY_SOUND", { FieldUnit, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_SPAWN_FORCED", { FieldTimeA, FieldExtra2 } },
    { "AI_GROUP_UNIT_UNSHEATHE_RANGE", { FieldUnit } },
    { "AI_GROUP_UNIT_CHAT_EMOTE_ZONE", { FieldUnit, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_CHAT_EMOTE_ZONE_RANDOM", { FieldUnit, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_YELL_ZONE", { FieldUnit, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_YELL_ZONE_RANDOM", { FieldUnit, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_PLAY_MUSIC_ZONE", { FieldUnit, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_PLAY_SOUND_ZONE", { FieldUnit, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_OBJECT_CHAT_EMOTE_ZONE", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_OBJECT_CHAT_EMOTE_ZONE_RANDOM", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_OBJECT_PLAY_MUSIC_ZONE", { FieldUnit, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_OBJECT_PLAY_SOUND_ZONE", { FieldUnit, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_IGNORE_COMBAT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_IGNORE_COMBAT_RESET", { FieldUnit } },
    { "AI_GROUP_RANDOM_ACTION_SET", { FieldExtra2 } },
    { "AI_GROUP_RESTART_ACTIONS_WSE", { FieldExtra2 } },
    { "AI_GROUP_ABORT_ACTION_SET_WSE", { FieldExtra2 } },
    { "AI_GROUP_UNIT_BOSS_EMOTE", { FieldUnit, FieldExtra0, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_UNIT_BOSS_EMOTE_ZONE", { FieldUnit, FieldExtra2, FieldExtra3, FieldExtra4 } },
    { "AI_GROUP_TRIGGER_ACTIONS_NEAREST_UNIT_IC", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_UNIT_CAST_FAILURE", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_UNIT_NO_REPUTATION", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_NO_REPUTATION_RESET", { FieldUnit } },
    { "AI_GROUP_SPLINE_PATH_LOOP", { FieldPath, FieldMoveSpeed, FieldLinearPath, FieldFlightPath, FieldExtra3 } },
    { "AI_GROUP_UNIT_VENDOR", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_RESET_VENDOR_LISTS", { FieldUnit } },
    { "AI_GROUP_TRIGGER_ACTIONS_UNITS", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_TRIGGER_ACTIONS_NEAREST_UNIT", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_UNIT_SAY_ZONE", { FieldUnit, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_SAY_ZONE_RANDOM", { FieldUnit, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_SEND_LOCAL_EVENT_SELF", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_SESSILE", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_SESSILE_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_RAID_LOCK", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_RAID_LOCK_RESET", { FieldUnit } },
    { "AI_GROUP_QUEST_COMPLETE_TRIGGERING_PLAYER", { FieldExtra2 } },
    { "AI_GROUP_QUEST_CLEARED_TRIGGERING_PLAYER", { FieldExtra2 } },
    { "AI_GROUP_UNIT_CHAT_PARTY", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_CLEAR_COOLDOWNS", { FieldUnit } },
    { "AI_GROUP_UNIT_PLAY_TARGETED_SOUND", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_PLAY_TARGETED_MUSIC", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_RESET_INITIAL_SPELL_COOLDOWNS", { FieldUnit } },
    { "AI_GROUP_UNIT_NO_MELEE", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_NO_MELEE_RESET", { FieldUnit } },
    { "AI_GROUP_FALL_TO_THE_GROUND", {  } },
    { "AI_GROUP_UNIT_UPDATE_INTERACTION", { FieldUnit } },
    { "AI_GROUP_UNIT_BOSS_WHISPER", { FieldUnit, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_UNIT_BOSS_WHISPER_RANDOM", { FieldUnit, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_MOVE_RELATIVE_CURRENT_FACING", { FieldTimeA, FieldMoveSpeed, FieldExtra0, FieldExtra1, FieldExtra2, FieldExtra3, FieldExtra4 } },
    { "AI_GROUP_UNIT_DONT_CLEAR_TAP", { FieldUnit } },
    { "AI_GROUP_UNIT_KILL_CREDIT_TAP", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_CAST_WITH_POINTS", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_UNIT_RIDE_VEHICLE", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_UNIT_ABANDON_VEHICLE", { FieldUnit } },
    { "AI_GROUP_VEHICLE_RECALL_OR_RESPAWN_PASSENGERS", { FieldUnit, FieldMoveSpeed, FieldStringId, FieldExtra0, FieldExtra1, FieldExtra3 } },
    { "AI_GROUP_PLAY_MOVIE", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_JUMP_POINT", { FieldPoint, FieldMoveSpeed, FieldStringId, FieldExtra0, FieldExtra1, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_JUMP_GUID", { FieldMoveSpeed, FieldStringId, FieldExtra0, FieldExtra1, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_MOVETO_THEN_JUMP", { FieldPath, FieldMoveSpeed, FieldLinearPath, FieldExtra0, FieldExtra1, FieldExtra3 } },
    { "AI_GROUP_VEHICLE_RECALL_LIVING_PASSENGERS", { FieldUnit, FieldMoveSpeed, FieldStringId, FieldExtra0, FieldExtra1, FieldExtra3 } },
    { "AI_GROUP_VEHICLE_RESPAWN_ALL_PASSENGERS", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra3 } },
    { "AI_GROUP_UNIT_FATAL_FALL_DISTANCE", { FieldUnit, FieldExtra1 } },
    { "AI_GROUP_UNIT_FATAL_FALL_DISTANCE_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_SET_ANIMATION_TIER", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_SEND_TAP_LIST", { FieldUnit, FieldStringId, FieldExtra0 } },
    { "AI_GROUP_UNIT_GET_TAP_LIST", { FieldUnit, FieldStringId, FieldExtra0 } },
    { "AI_GROUP_UNIT_HOVER_HEIGHT", { FieldUnit, FieldExtra1 } },
    { "AI_GROUP_UNIT_HOVER_HEIGHT_RESET", { FieldUnit } },
    { "AI_GROUP_TIER_TRANSITION_LAND", { FieldMoveSpeed, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_TIER_TRANSITION_TAKE_OFF", { FieldMoveSpeed, FieldExtra1, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_TIER_TRANSITION_MOVETO", { FieldPoint, FieldMoveSpeed, FieldStringId, FieldFlightPath, FieldExtra0, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_TIER_TRANSITION_MOVETO_GUID", { FieldMoveSpeed, FieldStringId, FieldFlightPath, FieldExtra0, FieldExtra1, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_TIER_TRANSITION_FOLLOW_PATH", { FieldPath, FieldMoveSpeed, FieldLinearPath, FieldFlightPath, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_UNIT_KILL_CREDIT_PLAYER", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_SUSPEND_TRIGGER_ACTION", { FieldTimeA, FieldTimeB } },
    { "AI_GROUP_UNIT_VEHICLE_RECORD", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_VEHICLE_RECORD_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_IMMUNITIES", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_IMMUNITIES_RESET", { FieldUnit } },
    { "AI_GROUP_SEND_CONTENT_ALERT", { FieldUnit } },
    { "AI_GROUP_UNIT_SAY_PLAYER", { FieldUnit, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_YELL_PLAYER", { FieldUnit, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_START_QUEST", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_SAY_PLAYER_RANDOM", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_YELL_PLAYER_RANDOM", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_START_LOOPING_ANIM_KIT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_STOP_LOOPING_ANIM_KIT", { FieldUnit } },
    { "AI_GROUP_UNIT_PLAY_ONESHOT_ANIM_KIT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_SET_MOVEMENT_ANIM_KIT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_SET_MELEE_ANIM_KIT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_INTERACT_SPELL", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_INTERACT_SPELL_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_INTERACT_SPELL_CONDITION", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_INTERACT_SPELL_CONDITION_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_NO_NPC_DAMAGE_BELOW_85_PTC", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_NO_NPC_DAMAGE_BELOW_85_PTC_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_FACE_ANGLE_RELATIVE", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_BOSS_UNIT_FRAMES_PRIORITY", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_BOSS_UNIT_FRAMES_PRIORITY_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_NO_THREAT_FEEDBACK", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_NO_THREAT_FEEDBACK_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_CHAT_EMOTE_PLAYER", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_CHAT_EMOTE_PLAYER_RANDOM", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_EMOTE_PLAYER", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_SET_QUEST_LOOT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_CAST_RANDOM_UNIT", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_UNIT_CAST_RANDOM_PLAYER", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_UNIT_CAST_OTHER_UNIT", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_MOVE_CIRCLE_RELATIVE", { FieldTimeA, FieldMoveSpeed, FieldExtra0, FieldExtra1, FieldExtra2, FieldExtra3, FieldExtra4 } },
    { "AI_GROUP_RETURN_HOME_INSTANTLY", {  } },
    { "AI_GROUP_ABORT_ACTION_SET_NO_STRINGID", { FieldStringId, FieldExtra0 } },
    { "AI_GROUP_ABORT_ACTION_SET_COMBAT_CONDITION_TRUE", { FieldExtra2 } },
    { "AI_GROUP_FORCE_COMBAT", { FieldStringId, FieldExtra0, FieldExtra1, FieldExtra2, FieldExtra3, FieldExtra4 } },
    { "AI_GROUP_STOP_FORCE_COMBAT", {  } },
    { "AI_GROUP_UNIT_UNTARGETABLE_BY_CLIENT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_UNTARGETABLE_BY_CLIENT_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_NO_MELEE_APPROACH", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_NO_MELEE_APPROACH_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_RAID_LOCK_TAP_LIST", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_CANNOT_TURN", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_CANNOT_TURN_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_PREFER_NPCS_ENEMIES", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_PREFER_NPCS_ENEMIES_RESET", { FieldUnit } },
    { "AI_GROUP_OBJECT_FACTION", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_OBJECT_FACTION_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_PERFORM_SPELL_VISUAL_KIT", { FieldUnit, FieldTimeA, FieldTimeB, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_UNIT_PERFORM_SPELL_VISUAL", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_UNIT_PERFORM_SPELL_VISUAL_ACTIONS", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2, FieldExtra3, FieldExtra4 } },
    { "AI_GROUP_UNIT_NO_LEAVECOMBAT_STATE_RESTORE", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_OBJECT_STRINGID", { FieldUnit, FieldStringId, FieldExtra2 } },
    { "AI_GROUP_OBJECT_STRINGID_RESET", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_DESPAWN_PERSISTENT_AURA_OBJECTS", { FieldUnit, FieldExtra0 } },
    { "AI_GROUP_UNIT_DEFAULT_MOUNT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_DEFAULT_MOUNT_RESET", { FieldUnit } },
    { "AI_GROUP_ABORT_ACTION_SET_FOUND_STRINGID", { FieldStringId, FieldExtra0 } },
    { "AI_GROUP_UNSUPPRESS_NPC_GREETINGS", {  } },
    { "AI_GROUP_SUPPRESS_NPC_GREETINGS", {  } },
    { "AI_GROUP_UNIT_CLEAR_BOSS_EMOTES", { FieldUnit, FieldExtra0 } },
    { "AI_GROUP_UNIT_CLEAR_BOSS_EMOTES_ZONE", { FieldUnit, FieldExtra4 } },
    { "AI_GROUP_UNIT_CLEAR_BOSS_EMOTES_PLAYER", { FieldUnit } },
    { "AI_GROUP_UNIT_INTERACT_WHILE_HOSTILE", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_INTERACT_WHILE_HOSTILE_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_MODEL_HIGHLIGHT_SUPPRESSION", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_MODEL_HIGHLIGHT_SUPPRESSION_RESET", { FieldUnit } },
    { "AI_GROUP_FOLLOW_TAXI_PATH", { FieldMoveSpeed, FieldLinearPath, FieldExtra2, FieldExtra3, FieldExtra4 } },
    { "AI_GROUP_FOLLOW_TAXI_PATH_RELATIVE", { FieldMoveSpeed, FieldLinearPath, FieldExtra0, FieldExtra1, FieldExtra2, FieldExtra3, FieldExtra4 } },
    { "AI_GROUP_START_DUNGEON_ENCOUNTER", { FieldExtra2 } },
    { "AI_GROUP_END_DUNGEON_ENCOUNTER", { FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_WILD_BATTLEPET_LEVEL", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_WILD_BATTLEPET_LEVEL_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_TRACK_PLAYER_STAT", { FieldUnit, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_CANNOT_PENETRATE_WATER", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_CANNOT_PENETRATE_WATER_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_DESPAWN_STRINGID", { FieldUnit, FieldStringId, FieldExtra0 } },
    { "AI_GROUP_UNIT_SET_SAFE_LOCATION", { FieldStringId } },
    { "AI_GROUP_UNIT_TREAT_UNIT_AS_RAID_UNIT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_TREAT_UNIT_AS_RAID_UNIT_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_DESPAWN_SUMMONED_AREA_TRIGGERS", { FieldUnit, FieldExtra0 } },
    { "AI_GROUP_UNIT_ADD_PERMANENT_WORLD_EFFECT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_REMOVE_PERMANENT_WORLD_EFFECT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_CAST_WITH_POINTS_OTHER_UNIT", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2, FieldExtra3, FieldExtra4 } },
    { "AI_GROUP_UNIT_SET_ANCHOR_POINT", { FieldUnit } },
    { "AI_GROUP_CIRCLE_UNIT", { FieldTimeA, FieldMoveSpeed, FieldStringId, FieldExtra0, FieldExtra1, FieldExtra2, FieldExtra3, FieldExtra4 } },
    { "AI_GROUP_RUN_SPELL_SCRIPT", { FieldPoint, FieldStringId, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_TURN_IN_PLACE_DEGREES", { FieldUnit, FieldExtra2, FieldExtra3, FieldExtra4 } },
    { "AI_GROUP_TURN_IN_PLACE_TIMED", { FieldUnit, FieldTimeA, FieldTimeB, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_UNIT_PREFER_UNENGAGED_TARGETS", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_GENERATE_SPAWNGROUP_EVENT", { FieldUnit, FieldStringId, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_PUSH_ACTIONSET", { FieldStringId, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_MOVE_ON_PATH_GRAPH_TO_POINT", { FieldPoint, FieldMoveSpeed, FieldStringId, FieldExtra0, FieldExtra1, FieldExtra2, FieldExtra3, FieldExtra4 } },
    { "AI_GROUP_TRIGGER_ACTIONS_ON_SELF", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_EJECT_PASSENGER", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_PERFORM_ACTIONSET", { FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_UNIT_PAUSE_SPELL_COOLDOWNS", { FieldUnit } },
    { "AI_GROUP_UNIT_RESUME_SPELL_COOLDOWNS", { FieldUnit } },
    { "AI_GROUP_UNIT_TRIGGER_SPELL_CATEGORY_COOLDOWN", { FieldUnit, FieldExtra2, FieldExtra3 } },
    { "AI_GROUP_UNIT_PLAY_SOUND_ON_ITSELF_SPEAKERBOT", { FieldUnit, FieldExtra0, FieldExtra2 } },
    { "AI_GROUP_UNIT_STOP_SPEAKERBOT_SOUND", { FieldUnit, FieldExtra0 } },
    { "AI_GROUP_UNIT_BECOME_PERSONAL_INVIS_CLONE", { FieldUnit } },
    { "AI_GROUP_MOVE_ON_PATH_GRAPH_TO_GUID", { FieldTimeA, FieldMoveSpeed, FieldStringId, FieldExtra0, FieldExtra1, FieldExtra2, FieldExtra3, FieldExtra4 } },
    { "AI_GROUP_MOVE_ON_PATH_GRAPH_MULTIPLE_POINTS", { FieldPath, FieldMoveSpeed, FieldLinearPath, FieldExtra2, FieldExtra3, FieldExtra4 } },
    { "AI_GROUP_UNIT_NEVER_EVADE", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_NEVER_EVADE_RESET", { FieldUnit } },
    { "AI_GROUP_UNIT_DONT_LEAVE_COMBAT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_CANCEL_CURRENT_SPELL", { FieldUnit } },
    { "AI_GROUP_UNIT_SAY_GAME_REGION", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_SAY_GAME_REGION_RANDOM", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_YELL_GAME_REGION", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_YELL_GAME_REGION_RANDOM", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_COMBAT_POSITION", { FieldStringId, FieldExtra0, FieldExtra1, FieldExtra2, FieldExtra4 } },
    { "AI_GROUP_COMBAT_CHASE", { FieldStringId, FieldExtra0, FieldExtra1, FieldExtra2 } },
    { "AI_GROUP_UNIT_DONT_DISMISS_ON_FLYING_MOUNT", { FieldUnit, FieldExtra2 } },
    { "AI_GROUP_UNIT_DONT_DISMISS_ON_FLYING_MOUNT_RES", { FieldUnit } },
    { "AI_GROUP_RESERVED_1", {  } },
    { "AI_GROUP_RESERVED_2", {  } },
    { "AI_GROUP_RESERVED_3", {  } },
    { "AI_GROUP_RESERVED_4", {  } },
    { "AI_GROUP_RESERVED_5", {  } },
    { "AI_GROUP_RESERVED_6", {  } },
    { "AI_GROUP_RESERVED_7", {  } },
    { "AI_GROUP_RESERVED_8", {  } },
    { "AI_GROUP_RESERVED_9", {  } },
    { "AI_GROUP_RESERVED_10", {  } },
    { "AI_GROUP_RESERVED_11", {  } },
    { "AI_GROUP_RESERVED_12", {  } },
    { "AI_GROUP_RESERVED_13", {  } },
    { "AI_GROUP_RESERVED_14", {  } },
    { "AI_GROUP_RESERVED_15", {  } },
    { "AI_GROUP_RESERVED_16", {  } },
    { "AI_GROUP_RESERVED_17", {  } },
    { "AI_GROUP_RESERVED_18", {  } },
    { "AI_GROUP_RESERVED_19", {  } },
    { "AI_GROUP_RESERVED_20", {  } },
    { "AI_GROUP_RESERVED_21", {  } },
    { "AI_GROUP_RESERVED_22", {  } },
    { "AI_GROUP_RESERVED_23", {  } },
    { "AI_GROUP_RESERVED_24", {  } },
    { "AI_GROUP_RESERVED_25", {  } },
    { "AI_GROUP_RESERVED_26", {  } },
    { "AI_GROUP_RESERVED_27", {  } },
    { "AI_GROUP_RESERVED_28", {  } },
    { "AI_GROUP_RESERVED_29", {  } },
    { "AI_GROUP_RESERVED_30", {  } },
    { "AI_GROUP_RESERVED_31", {  } },
    { "AI_GROUP_RESERVED_32", {  } },
    { "AI_GROUP_RESERVED_33", {  } },
    { "AI_GROUP_RESERVED_34", {  } },
    { "AI_GROUP_RESERVED_35", {  } },
    { "AI_GROUP_RESERVED_36", {  } },
    { "AI_GROUP_RESERVED_37", {  } },
    { "AI_GROUP_RESERVED_38", {  } },
    { "AI_GROUP_RESERVED_39", {  } },
    { "AI_GROUP_RESERVED_40", {  } },
    { "AI_GROUP_RESERVED_41", {  } },
    { "AI_GROUP_RESERVED_42", {  } },
    { "AI_GROUP_RESERVED_43", {  } },
    { "AI_GROUP_RESERVED_44", {  } },
    { "AI_GROUP_RESERVED_45", {  } },
    { "AI_GROUP_RESERVED_46", {  } },
    { "AI_GROUP_RESERVED_47", {  } },
    { "AI_GROUP_RESERVED_48", {  } },
    { "AI_GROUP_RESERVED_49", {  } },
    { "AI_GROUP_RESERVED_50", {  } },
    { "AI_GROUP_RESERVED_51", {  } },
    { "AI_GROUP_RESERVED_52", {  } },
    { "AI_GROUP_RESERVED_53", {  } },
    { "AI_GROUP_RESERVED_54", {  } },
    { "AI_GROUP_RESERVED_55", {  } },
    { "AI_GROUP_RESERVED_56", {  } },
    { "AI_GROUP_RESERVED_57", {  } },
    { "AI_GROUP_RESERVED_58", {  } },
    { "AI_GROUP_RESERVED_59", {  } },
    { "AI_GROUP_RESERVED_60", {  } },
    { "AI_GROUP_RESERVED_61", {  } },
    { "AI_GROUP_RESERVED_62", {  } },
    { "AI_GROUP_RESERVED_63", {  } },
    { "AI_GROUP_RESERVED_64", {  } },
    { "AI_GROUP_RESERVED_65", {  } },
    { "AI_GROUP_RESERVED_66", {  } },
    { "AI_GROUP_RESERVED_67", {  } },
    { "AI_GROUP_RESERVED_68", {  } },
    { "AI_GROUP_RESERVED_69", {  } },
    { "AI_GROUP_RESERVED_70", {  } },
    { "AI_GROUP_RESERVED_71", {  } },
    { "AI_GROUP_RESERVED_72", {  } },
    { "AI_GROUP_RESERVED_73", {  } },
    { "AI_GROUP_RESERVED_74", {  } },
    { "AI_GROUP_RESERVED_75", {  } },
    { "AI_GROUP_RESERVED_76", {  } },
    { "AI_GROUP_RESERVED_77", {  } },
    { "AI_GROUP_RESERVED_78", {  } },
    { "AI_GROUP_RESERVED_79", {  } },
    { "AI_GROUP_RESERVED_80", {  } },
    { "AI_GROUP_RESERVED_81", {  } },
    { "AI_GROUP_RESERVED_82", {  } },
    { "AI_GROUP_RESERVED_83", {  } },
    { "AI_GROUP_RESERVED_84", {  } },
    { "AI_GROUP_RESERVED_85", {  } },
    { "AI_GROUP_RESERVED_86", {  } },
    { "AI_GROUP_RESERVED_87", {  } },
    { "AI_GROUP_RESERVED_88", {  } },
    { "AI_GROUP_RESERVED_89", {  } },
    { "AI_GROUP_RESERVED_90", {  } },
    { "AI_GROUP_RESERVED_91", {  } },
    { "AI_GROUP_RESERVED_92", {  } },
    { "AI_GROUP_RESERVED_93", {  } },
    { "AI_GROUP_RESERVED_94", {  } },
    { "AI_GROUP_RESERVED_95", {  } },
    { "AI_GROUP_RESERVED_96", {  } },
    { "AI_GROUP_RESERVED_97", {  } },
    { "AI_GROUP_RESERVED_98", {  } },
    { "AI_GROUP_RESERVED_99", {  } },
    { "AI_GROUP_RESERVED_100", {  } },
    { "AI_GROUP_CU_1", {  } },
    { "AI_GROUP_CU_2", {  } },
    { "AI_GROUP_CU_3", {  } },
    { "AI_GROUP_CU_4", {  } },
    { "AI_GROUP_CU_5", {  } },
    { "AI_GROUP_CU_6", {  } },
    { "AI_GROUP_CU_7", {  } },
    { "AI_GROUP_CU_8", {  } },
    { "AI_GROUP_CU_9", {  } },
    { "AI_GROUP_CU_10", {  } },
};

char const* AIGroupMgr::GetActionName(uint16 actionType)
{
    if (actionType >= AI_GROUP_MAX)
        return "UNKNOWN";

    return StaticActionSetTypeData[actionType].Name;
}

AIGroupMgr::TargetTypeInfo const AIGroupMgr::StaticTargetTypeData[AIGROUP_TARGET_MAX] =
{
    { "AIGROUP_TARGET_NONE",                 false, false, false, false },
    { "AIGROUP_TARGET_SELF",                 false, false, false, false },
    { "AIGROUP_TARGET_ACTION_INVOKER",       false, false, false, false },
    { "AIGROUP_TARGET_CREATURE_GUID",        true,  false, false, false },
    { "AIGROUP_TARGET_CREATURE_DISTANCE",    true,  true,  false, false },
    { "AIGROUP_TARGET_GAMEOBJECT_GUID",      true,  false, false, false },
    { "AIGROUP_TARGET_GAMEOBJECT_DISTANCE",  true,  true,  false, false },
    { "AIGROUP_TARGET_INVOKER_PARTY",        false, false, false, false },
    { "AIGROUP_TARGET_PLAYER_DISTANCE",      true,  false, false, false },
    { "AIGROUP_TARGET_CLOSEST_CREATURE",     true,  true,  true,  false },
    { "AIGROUP_TARGET_CLOSEST_GAMEOBJECT",   true,  true,  false, false },
    { "AIGROUP_TARGET_CLOSEST_PLAYER",       true,  false, false, false },
    { "AIGROUP_TARGET_OWNER_OR_SUMMONER",    false, false, false, false },
    { "AIGROUP_TARGET_THREAT_LIST",          true,  false, false, false },
    { "AIGROUP_TARGET_CLOSEST_ENEMY",        true,  true,  false, false },
    { "AIGROUP_TARGET_CLOSEST_FRIENDLY",     true,  true,  false, false },
    { "AIGROUP_TARGET_LOOT_RECIPIENTS",      false, false, false, false },
    { "AIGROUP_TARGET_VEHICLE_PASSENGER",    true,  false, false, false }
};

char const* AIGroupMgr::GetTargetName(uint16 targetType)
{
    if (targetType >= AIGROUP_TARGET_MAX)
        return "UNKNOWN";

    return StaticTargetTypeData[targetType].Name;
}

AIGroupMgr::ActionTriggerTypeInfo const AIGroupMgr::StaticActionTriggerTypeData[ActionTriggers::Max] =
{
    { "None",                       false, false },
    { "OnReaction",                 true,  false },
    { "OnEnterCombat",              false, false },
    { "OnLeaveCombat",              false, false },
    { "OnCombatTick",               false, false },
    { "OnHealthRange",              true,  true  },
    { "OnEnergyRange",              true,  true  },
    { "OnDeath",                    false, false },
    { "OnSpell",                    true,  false },
    { "OnKill",                     false, false },
    { "OnSpawn",                    false, false },
    { "OnEmote",                    true,  false },
    { "OnMelee",                    false, false },
    { "OnInteract",                 false, false },
    { "OnCombatTrigger",            true,  false },
    { "OnSpellCast",                true,  false },
    { "OnPickPocket",               false, false },
    { "OnSkinned",                  false, false },
    { "OnCombatReturn",             false, false },
    { "OnPathFailing",              true,  false },
    { "OnHealthRangeRandom",        true,  true  },
    { "OnEnergyRangeRandom",        true,  true  },
    { "OnGeneralTrigger",           true,  false },
    { "OnDespawn",                  false, false },
    { "OnSpellFailed",              true,  false },
    { "OnCharmBreak",               false, false },
    { "OnPassengerControlEnd",      true,  false },
    { "OnVehicleReturn",            true,  false },
    { "OnVehicleRide",              true,  false },
    { "OnVehicleAbandon",           true,  false },
    { "OnSpellStart",               true,  false },
    { "OnAuraApplied",              true,  false },
    { "OnAuraRemoved",              true,  false },
    { "OnPassengerRide",            true,  false },
    { "OnPassengerAbandon",         true,  false },
    { "OnPassengerSpawn",           true,  false },
    { "OnLootLockReleased",         true,  false },
    { "OnChannelStart",             true,  false },
    { "OnChannelInterrupted",       true,  false },
    { "OnChannelFinished",          true,  false },
    { "OnHealthDepleted",           false, false },
    { "OnReserved1",                false, false },
    { "OnReserved2",                false, false },
    { "OnReserved3",                false, false },
    { "OnReserved4",                false, false },
    { "OnReserved5",                false, false },
    { "OnReserved6",                false, false },
    { "OnReserved7",                false, false },
    { "OnReserved8",                false, false },
    { "OnReserved9",                false, false },
    { "OnReserved10",               false, false },
    { "OnReserved11",               false, false },
    { "OnReserved12",               false, false },
    { "OnReserved13",               false, false },
    { "OnReserved14",               false, false },
    { "OnReserved15",               false, false },
    { "OnReserved16",               false, false },
    { "OnReserved17",               false, false },
    { "OnReserved18",               false, false },
    { "OnReserved19",               false, false },
    { "OnReserved20",               false, false },
    { "OnQuestAccept",              true,  false },
    { "OnQuestReward",              true,  false }
};

AIGroupMgr::ActionTriggerTypeInfo const AIGroupMgr::StaticObjectActionTriggerTypeData[static_cast<uint32>(GameObjectActions::Max)] =
{
    { "None",                        false, false },
    { "AnimateCustom0",              false, false },
    { "AnimateCustom1",              false, false },
    { "AnimateCustom2",              false, false },
    { "AnimateCustom3",              false, false },
    { "Disturb",                     false, false },
    { "Unlock",                      false, false },
    { "Lock",                        false, false },
    { "Open",                        false, false },
    { "OpenAndUnlock",               false, false },
    { "Close",                       false, false },
    { "ToggleOpen",                  false, false },
    { "Destroy",                     false, false },
    { "Rebuild",                     false, false },
    { "Creation",                    false, false },
    { "Despawn",                     false, false },
    { "MakeInert",                   false, false },
    { "MakeActive",                  false, false },
    { "CloseAndLock",                false, false },
    { "UseArtKit0",                  false, false },
    { "UseArtKit1",                  false, false },
    { "UseArtKit2",                  false, false },
    { "UseArtKit3",                  false, false },
    { "SetTapList",                  false, false },
    { "GoTo1stFloor",                false, false },
    { "GoTo2ndFloor",                false, false },
    { "GoTo3rdFloor",                false, false },
    { "GoTo4thFloor",                false, false },
    { "GoTo5thFloor",                false, false },
    { "GoTo6thFloor",                false, false },
    { "GoTo7thFloor",                false, false },
    { "GoTo8thFloor",                false, false },
    { "GoTo9thFloor",                false, false },
    { "GoTo10thFloor",               false, false },
    { "UseArtKit4",                  false, false },
    { "PlayAnimKit",                 false, false },
    { "OpenAndPlayAnimKit",          false, false },
    { "CloseAndPlayAnimKit",         false, false },
    { "PlayOneShotAnimKit",          false, false },
    { "StopAnimKit",                 false, false },
    { "OpenAndStopAnimKit",          false, false },
    { "CloseAndStopAnimKit",         false, false },
    { "PlaySpellVisual",             false, false },
    { "StopSpellVisual",             false, false },
    { "SetTappedToChallengePlayers", false, false },
    { "Reserved1",                   false, false },
    { "Reserved2",                   false, false },
    { "Reserved3",                   false, false },
    { "Reserved4",                   false, false },
    { "Reserved5",                   false, false },
    { "Reserved6",                   false, false },
    { "Reserved7",                   false, false },
    { "Reserved8",                   false, false },
    { "Reserved9",                   false, false },
    { "Reserved10",                  false, false },
    { "Reserved11",                  false, false },
    { "Reserved12",                  false, false },
    { "Reserved13",                  false, false },
    { "Reserved14",                  false, false },
    { "Reserved15",                  false, false },
    { "Reserved16",                  false, false },
    { "Reserved17",                  false, false },
    { "Reserved18",                  false, false },
    { "Reserved19",                  false, false },
    { "Reserved20",                  false, false },
    { "QuestAccept",                 true,  false },
    { "QuestReward",                 true,  false }
};

bool AIGroupMgr::IsTriggerNotRepeatable(ActionTriggers trigger)
{
    switch (trigger)
    {
        case OnEnterCombat:
        case OnLeaveCombat:
        case OnDeath:
        case OnSpawn:
        case OnPickPocket:
        case OnSkinned:
        case OnCombatReturn:
        case OnDespawn:
        case OnHealthDepleted:
            return true;
        default:
            return false;
    }
}

bool AIGroupMgr::IsTriggerAllowed(ActionTriggers trigger)
{
    switch (trigger)
    {
        case OnReaction:
        case OnEnterCombat:
        case OnLeaveCombat:
        case OnCombatTick:
        case OnHealthRange:
        case OnEnergyRange:
        case OnDeath:
        case OnSpell:
        case OnKill:
        case OnSpawn:
        case OnEmote:
        case OnMelee:
        case OnInteract:
        case OnCombatTrigger:
        case OnSpellCast:
        case OnPickPocket:
        case OnSkinned:
        case OnCombatReturn:
        case OnPathFailing:
        case OnHealthRangeRandom:
        case OnEnergyRangeRandom:
        case OnGeneralTrigger:
        case OnDespawn:
        case OnSpellFailed:
        case OnCharmBreak:
        case OnPassengerControlEnd:
        case OnVehicleReturn:
        case OnVehicleRide:
        case OnVehicleAbandon:
        case OnSpellStart:
        case OnAuraApplied:
        case OnAuraRemoved:
        case OnPassengerRide:
        case OnPassengerAbandon:
        case OnPassengerSpawn:
        case OnQuestAccept:
        case OnQuestReward:
            return true;
        default:
            return false;
    }
}

std::string AIGroupMgr::GetActionSetName(uint32 actionSetId) const
{
    auto itr = _actionSets.find(actionSetId);
    return itr != _actionSets.end() ? itr->second.Name : std::string();
}

uint32 AIGroupMgr::GetActionSetFlags(uint32 actionSetId) const
{
    auto itr = _actionSets.find(actionSetId);
    return itr != _actionSets.end() ? itr->second.Flags : 0;
}

uint8 AIGroupMgr::GetActionSetPriority(uint32 actionSetId) const
{
    auto itr = _actionSets.find(actionSetId);
    return itr != _actionSets.end() ? itr->second.Priority : uint8(ActionSetPriorityType::Any);
}

std::string AIGroupMgr::GetTriggersName(uint32 triggersId) const
{
    auto itr = _actionTriggerNames.find(triggersId);
    return itr != _actionTriggerNames.end() ? itr->second : std::string();
}

AIGroupTriggerList AIGroupMgr::GetScript(uint32 triggersId)
{
    auto itr = _triggersMap.find(triggersId);
    if (itr != _triggersMap.end())
        return itr->second;

    return AIGroupTriggerList();
}

AIGroupObjectTriggerList AIGroupMgr::GetObjectScript(uint32 triggersId)
{
    auto itr = _objectTriggersMap.find(triggersId);
    if (itr != _objectTriggersMap.end())
        return itr->second;

    return AIGroupObjectTriggerList();
}

AIGroupActionSet AIGroupMgr::GetActionSet(uint32 actionSetId)
{
    auto itr = _actionSetMap.find(actionSetId);
    if (itr != _actionSetMap.end())
        return itr->second;

    return AIGroupActionSet();
}

AIGroupRandomActionSet AIGroupMgr::GetRandomActionSet(uint32 randomActionSetId)
{
    auto itr = _randomActionSetMap.find(randomActionSetId);
    if (itr != _randomActionSetMap.end())
        return itr->second;

    return AIGroupRandomActionSet();
}

uint8 AIGroupMgr::GetPriorityPercentForPriorityType(ActionSetPriorityType type)
{
    switch (type)
    {
        case ActionSetPriorityType::Any:
            return 0;
        case ActionSetPriorityType::Low:
            return 20;
        case ActionSetPriorityType::LowToMid:
            return 49;
        case ActionSetPriorityType::MidToHigh:
            return 79;
        case ActionSetPriorityType::High:
            return 80;
        case ActionSetPriorityType::Medium:
            return 50;
        default:
            return 0;
    }
}

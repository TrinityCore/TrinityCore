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

#include "AIGroup.h"
#include "AIGroupScript.h"
#include "AIGroupEntity.h"
#include "Containers.h"
#include "GridNotifiersImpl.h"
#include "Group.h"
#include "Log.h"
#include "Map.h"
#include "MotionMaster.h"
#include "NamedPointMgr.h"
#include "Object.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Random.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "WaypointManager.h"

AIGroupScript::AIGroupScript()
{
    go = nullptr;
    me = nullptr;
    m_group = nullptr;
}

AIGroupScript::~AIGroupScript()
{
}

void AIGroupScript::OnInitialize(WorldObject* object)
{
    if (object)
    {
        switch (object->GetTypeId())
        {
            case TYPEID_UNIT:
                me = object->ToCreature();
                break;
            case TYPEID_GAMEOBJECT:
                go = object->ToGameObject();
                break;
            default:
                return;
        }
    }
    else
    {
        TC_LOG_ERROR("misc", "AIGroupScript::OnInitialize: Initialized objects are NULL.");
        return;
    }

    // Load copy of script
    GetScript();
}

void AIGroupScript::OnInitialize(AIGroup* group)
{
    if (!group)
    {
        TC_LOG_ERROR("misc", "AIGroupScript::OnInitialize: Initialized group is NULL.");
        return;
    }

    m_group = group;
}

void AIGroupScript::SetActor(WorldObject* object)
{
    me = object ? object->ToCreature() : nullptr;
    go = object ? object->ToGameObject() : nullptr;
}

void AIGroupScript::GetScript()
{
    AIGroupTriggerList triggerList;
    if (me)
    {
        triggerList = sAIGroupMgr->GetScript(me->GetCurrentTriggersId());
        FillScript(triggerList);
    }
    else if (go)
        mObjectTriggers = sAIGroupMgr->GetObjectScript(go->GetTriggersId());
}

void AIGroupScript::OnActionTriggered(uint32 action, WorldObject const* user, uint32 actionParam1, uint32 actionParam2)
{
    for (ObjectTriggersHolder const& trigger : mObjectTriggers)
        if (trigger.ActionId == action && (!trigger.ActionParam1 || trigger.ActionParam1 == actionParam1) &&
            (!trigger.ActionParam2 || trigger.ActionParam2 == actionParam2) && roll_chance_i(trigger.Chance))
            PerformActionSet(trigger.ActionSetId, user ? user->GetGUID() : ObjectGuid::Empty);
}

void AIGroupScript::FillScript(AIGroupTriggerList triggerList)
{
    for (AIGroupTriggerList::const_iterator it = triggerList.begin(); it != triggerList.end(); ++it)
    {
        auto existingTrigger = std::find_if(mTriggers.begin(), mTriggers.end(), [it](ActionTriggersHolder const& trigger)
        {
            return trigger.Id == it->Id && trigger.Index == it->Index;
        });
        if (existingTrigger != mTriggers.end())
            continue;

        mTriggers.push_back(*it);
        if (mTriggers.back().TriggerId == OnHealthRangeRandom)
            RandomizeHealthRange(mTriggers.back());
        else if (mTriggers.back().TriggerId == OnEnergyRangeRandom)
            RandomizeEnergyRange(mTriggers.back());
    }
}

void AIGroupScript::MovementInform(uint32 type, uint32 id)
{
    if (mActionSets.empty())
        return;

    if (type == WAYPOINT_MOTION_TYPE || type == POINT_MOTION_TYPE)
    {
        auto activeActionSet = std::max_element(mActionSets.begin(), mActionSets.end(), [this](AIGroupActiveActionSet const& left, AIGroupActiveActionSet const& right)
        {
            if (IsActionSetPaused(left))
                return !IsActionSetPaused(right);

            if (IsActionSetPaused(right))
                return false;

            return GetPriorityPercentForPriorityType(ActionSetPriorityType(GetActionSetPriority(left.Id))) <
                GetPriorityPercentForPriorityType(ActionSetPriorityType(GetActionSetPriority(right.Id)));
        });

        if (IsActionSetPaused(*activeActionSet))
            return;

        if (activeActionSet->CurrentAction >= activeActionSet->Actions.size() || !activeActionSet->ActionStarted)
            return;

        ActionSetActionHolder const& action = activeActionSet->Actions[activeActionSet->CurrentAction];

        if (type == WAYPOINT_MOTION_TYPE)
        {
            WaypointPath const* path = nullptr;
            switch (action.Type)
            {
                case AI_GROUP_PATROL_LINE:
                    path = action.RestartPath ? action.RestartPath.get() : sWaypointMgr->GetPath(action.Path);
                    break;
                case AI_GROUP_FOLLOW_PATH:
                case AI_GROUP_PATROL_CIRCLE:
                case AI_GROUP_SPLINE_PATH:
                case AI_GROUP_FLIGHT_PATH:
                case AI_GROUP_SPLINE_PATH_LOOP:
                case AI_GROUP_MOVETO_THEN_JUMP:
                case AI_GROUP_TIER_TRANSITION_FOLLOW_PATH:
                case AI_GROUP_MOVE_ON_PATH_GRAPH_MULTIPLE_POINTS:
                    path = action.RestartPath && action.PathStartNode ? action.RestartPath.get() : sWaypointMgr->GetPath(action.Path);
                    break;
                default:
                    return;
            }

            if (!path || path->nodes.empty() || id >= path->nodes.size())
                return;

            activeActionSet->LastPathNode = action.PathStartNode + id + 1;
            if (id != path->nodes.size() - 1)
                return;

            switch (action.Type)
            {
                case AI_GROUP_PATROL_LINE:
                {
                    ActionSetActionHolder& patrolAction = activeActionSet->Actions[activeActionSet->CurrentAction];
                    if (patrolAction.PathStage == LinearPathStage::Wander)
                        return;

                    WaypointPath const* originalPath = sWaypointMgr->GetPath(action.Path);
                    bool const reachedForthEnd = patrolAction.PathStage == LinearPathStage::Forth;
                    activeActionSet->LastPathNode = reachedForthEnd && originalPath ? uint32(originalPath->nodes.size()) : 0;
                    patrolAction.PreviousRestartPath = std::move(patrolAction.RestartPath);
                    patrolAction.PathStartNode = 0;

                    patrolAction.PathStage = LinearPathStage::Wander;
                    patrolAction.WanderTimer = urand(uint32(patrolAction.Extra0 * static_cast<double>(IN_MILLISECONDS)), uint32(patrolAction.Extra1 * static_cast<double>(IN_MILLISECONDS)));
                    activeActionSet->ActionStarted = false;
                    activeActionSet->ActionTimer = 0;
                    return;
                }
                case AI_GROUP_FOLLOW_PATH:
                case AI_GROUP_PATROL_CIRCLE:
                case AI_GROUP_SPLINE_PATH:
                case AI_GROUP_FLIGHT_PATH:
                case AI_GROUP_SPLINE_PATH_LOOP:
                case AI_GROUP_MOVETO_THEN_JUMP:
                case AI_GROUP_TIER_TRANSITION_FOLLOW_PATH:
                case AI_GROUP_MOVE_ON_PATH_GRAPH_MULTIPLE_POINTS:
                    activeActionSet->Actions[activeActionSet->CurrentAction].PathStartNode = 0;
                    break;
                default:
                    return;
            }
        }
        else if (type == POINT_MOTION_TYPE)
        {
            switch (action.Type)
            {
                case AI_GROUP_MOVETO:
                case AI_GROUP_MOVETO_GUID:
                case AI_GROUP_MOVE_RELATIVE_CURRENT_FACING:
                    break;
                default:
                    return;
            }

            if (id != action.Id)
                return;
        }

        activeActionSet->ActionTimer = 0;
        activeActionSet->ActionStarted = false;
        ++activeActionSet->CurrentAction;
    }
}

void AIGroupScript::PerformActionSet(uint32 actionSetId, ObjectGuid invokerGuid, bool triggerActions, bool allowWhileDead)
{
    AIGroupMemberType const actionMemberType = m_group ? m_group->GetMainMemberType() :
        (me ? AIGroupMemberType::Creature : AIGroupMemberType::GameObject);
    if (actionMemberType == AIGroupMemberType::Creature && me && !me->IsAlive() && !allowWhileDead &&
        !IsAllowsAllActionsWhileDead(actionSetId))
        return;

    AIGroupActionSet actionSet = sAIGroupMgr->GetActionSet(actionSetId);
    if (actionSet.empty())
        return;

    for (AIGroupActiveActionSet& activeActionSet : mActionSets)
        if (activeActionSet.Id == actionSetId)
            return;

    uint8 actionSetPriority = GetPriorityPercentForPriorityType(ActionSetPriorityType(GetActionSetPriority(actionSetId)));
    bool const preemptsActiveActionSets = !mActionSets.empty() && std::all_of(mActionSets.begin(), mActionSets.end(), [this, actionSetPriority](AIGroupActiveActionSet const& activeActionSet)
    {
        return actionSetPriority > GetPriorityPercentForPriorityType(ActionSetPriorityType(GetActionSetPriority(activeActionSet.Id)));
    });
    if (preemptsActiveActionSets)
    {
        for (AIGroupActiveActionSet& activeActionSet : mActionSets)
        {
            if (IsResumable(activeActionSet.Id) &&
                activeActionSet.ActionStarted && activeActionSet.CurrentAction < activeActionSet.Actions.size())
            {
                activeActionSet.ActionInterrupted = true;
                activeActionSet.InterruptedAction = activeActionSet.CurrentAction;
            }
        }

        CancelNonImmediateActionsForReason(ActionsCancelOrRestartReason::Priority);
    }

    mActionSets.erase(std::remove_if(mActionSets.begin(), mActionSets.end(), [this, actionSetPriority](AIGroupActiveActionSet const& activeActionSet)
    {
        if (IsResumable(activeActionSet.Id))
            return false;

        return actionSetPriority > GetPriorityPercentForPriorityType(ActionSetPriorityType(GetActionSetPriority(activeActionSet.Id)));
    }), mActionSets.end());

    mActionSets.emplace_back(actionSetId, std::move(actionSet), invokerGuid, triggerActions);
}

void AIGroupScript::PerformRandomActionSet(uint32 randomActionSetId, ObjectGuid invokerGuid)
{
    AIGroupRandomActionSet randomActionSet = sAIGroupMgr->GetRandomActionSet(randomActionSetId);
    if (randomActionSet.empty())
        return;

    auto actionSet = Trinity::Containers::SelectRandomWeightedContainerElement(randomActionSet, [](RandomActionSetHolder const& randomActionSetHolder)
    {
        return randomActionSetHolder.Probability;
    });

    PerformActionSet(actionSet->ActionSetId, invokerGuid);
}

void AIGroupScript::TerminateActionSets()
{
    mActionSets.erase(std::remove_if(mActionSets.begin(), mActionSets.end(), [this](AIGroupActiveActionSet const& actionSet)
    {
        return !IsAllowsAllActionsWhileDead(actionSet.Id);
    }), mActionSets.end());

    if (mActionSets.empty())
        SetCurrentRunningActionSet(0);
}

uint32 AIGroupScript::GetActionDuration(ActionSetActionHolder const& action) const
{
    if (action.TimeB > action.TimeA)
        return urand(action.TimeA, action.TimeB);

    return action.TimeA;
}

uint8 AIGroupScript::GetActionSetPriority(uint32 actionSetId) const
{
    return sAIGroupMgr->GetActionSetPriority(actionSetId);
}

uint8 AIGroupScript::GetPriorityPercentForPriorityType(ActionSetPriorityType type) const
{
    return sAIGroupMgr->GetPriorityPercentForPriorityType(type);
}

void AIGroupScript::CancelEmoteState()
{
    if (m_group)
    {
        for (WorldObject* member : m_group->GetMembers(AIGroupUnit::AllUnits, AIGroupMemberType::Creature))
            if (IsCreatureAndExists(member))
                member->ToCreature()->SetEmoteState(static_cast<Emote>(0));
    }
    else if (me)
        me->SetEmoteState(static_cast<Emote>(0));
}

void AIGroupScript::CancelCreatureMovement()
{
    auto StopMovement = [](Creature* creature)
    {
        creature->GetMotionMaster()->Clear(MOTION_SLOT_ACTIVE);
        creature->StopMoving();
        creature->GetMotionMaster()->MoveIdle();
    };

    if (m_group)
    {
        for (WorldObject* member : m_group->GetMembers(AIGroupUnit::AllUnits, AIGroupMemberType::Creature))
            if (IsCreatureAndExists(member))
                StopMovement(member->ToCreature());
    }
    else if (me)
        StopMovement(me);
}

float AIGroupScript::GetStringIdSearchRadius(ActionSetActionHolder const& action) const
{
    double searchRadius = 0;

    switch (AI_GROUP_ACTION(action.Type))
    {
        case AI_GROUP_MOVETO:
        case AI_GROUP_TELEPORT:
        case AI_GROUP_WANDER:
        case AI_GROUP_FOLLOW_GUID:
        case AI_GROUP_GUARD_GUID:
        case AI_GROUP_UNIT_CAST:
        case AI_GROUP_UNIT_ACTIVATE_OBJECT:
        case AI_GROUP_UNIT_FACE_GUID:
        case AI_GROUP_MOVETO_GUID:
        case AI_GROUP_ATTACK_GUID:
        case AI_GROUP_UNIT_SEND_LOCAL_EVENT:
        case AI_GROUP_UNIT_BROADCAST_LOCAL_EVENT:
        case AI_GROUP_AVOID:
        case AI_GROUP_AVOID_GUID:
        case AI_GROUP_UNIT_ACTIVATE_OBJECTS:
        case AI_GROUP_UNIT_CALL_FOR_HELP:
        case AI_GROUP_UNIT_COMBAT_TRIGGER:
        case AI_GROUP_TRIGGER_ACTIONS_NEAREST_UNIT_IC:
        case AI_GROUP_UNIT_CAST_FAILURE:
        case AI_GROUP_TRIGGER_ACTIONS_UNITS:
        case AI_GROUP_TRIGGER_ACTIONS_NEAREST_UNIT:
        case AI_GROUP_UNIT_CAST_WITH_POINTS:
        case AI_GROUP_UNIT_RIDE_VEHICLE:
        case AI_GROUP_VEHICLE_RECALL_OR_RESPAWN_PASSENGERS:
        case AI_GROUP_VEHICLE_RECALL_LIVING_PASSENGERS:
        case AI_GROUP_VEHICLE_RESPAWN_ALL_PASSENGERS:
        case AI_GROUP_UNIT_SEND_TAP_LIST:
        case AI_GROUP_UNIT_GET_TAP_LIST:
        case AI_GROUP_TIER_TRANSITION_MOVETO:
        case AI_GROUP_TIER_TRANSITION_MOVETO_GUID:
        case AI_GROUP_UNIT_CAST_RANDOM_UNIT:
        case AI_GROUP_UNIT_CAST_RANDOM_PLAYER:
        case AI_GROUP_UNIT_CAST_OTHER_UNIT:
        case AI_GROUP_FORCE_COMBAT:
        case AI_GROUP_UNIT_PERFORM_SPELL_VISUAL:
        case AI_GROUP_UNIT_PERFORM_SPELL_VISUAL_ACTIONS:
        case AI_GROUP_UNIT_DESPAWN_STRINGID:
        case AI_GROUP_UNIT_CAST_WITH_POINTS_OTHER_UNIT:
        case AI_GROUP_CIRCLE_UNIT:
        case AI_GROUP_PUSH_ACTIONSET:
        case AI_GROUP_MOVE_ON_PATH_GRAPH_TO_POINT:
        case AI_GROUP_MOVE_ON_PATH_GRAPH_TO_GUID:
        case AI_GROUP_COMBAT_POSITION:
        case AI_GROUP_COMBAT_CHASE:
            searchRadius = action.Extra0;
            break;
        case AI_GROUP_JUMP_POINT:
        case AI_GROUP_JUMP_GUID:
            searchRadius = action.Extra2;
            break;
        default:
            break;
    }

    return searchRadius == 0 ? 100.0f : float(searchRadius);
}

bool AIGroupScript::ExecuteAction(ActionSetActionHolder const& action, ObjectGuid const& invokerGuid)
{
    AIGroupMemberType const memberType = m_group ? m_group->GetMainMemberType() :
        (me ? AIGroupMemberType::Creature : AIGroupMemberType::GameObject);
    WorldObject* const fallbackActor = memberType == AIGroupMemberType::Creature ? static_cast<WorldObject*>(me) : static_cast<WorldObject*>(go);

    if (!m_group)
    {
        if (!fallbackActor)
        {
            TC_LOG_ERROR("sql.sql", "AIGroupScript::ExecuteAction: action type {} has no actor, action set {} index {}, skipped.",
                action.Type, action.Id, action.Index);
            return true;
        }

        return ExecuteActionForActor(action, invokerGuid);
    }

    bool actionFinished = true;

    std::vector<WorldObject*> members;
    if (IsActionGroupWide(action.Type))
        members = m_group->GetMembers(AIGroupUnit::AllUnits, memberType);
    else
        members = m_group->GetMembers(AIGroupUnit(action.Unit), memberType);

    if (members.empty() && fallbackActor && (action.Unit == uint8(AIGroupUnit::RandomUnit) || action.Unit == uint8(AIGroupUnit::AllUnits)) &&
        !sAIGroupMgr->HasGroupMembers(m_group->GetMainMemberGuid(), m_group->GetMainMemberType()))
        members.push_back(fallbackActor);

    for (WorldObject* member : members)
    {
        SetActor(member);
        actionFinished = ExecuteActionForActor(action, invokerGuid) && actionFinished;
    }

    SetActor(fallbackActor);
    return actionFinished;
}

bool AIGroupScript::ExecuteActionForActor(ActionSetActionHolder const& action, ObjectGuid const& invokerGuid)
{
    if (!me && !go)
    {
        TC_LOG_ERROR("sql.sql", "AIGroupScript::ExecuteActionForActor: action type {} has no actor, action set {} index {}, skipped.",
            action.Type, action.Id, action.Index);
        return true;
    }

    AIGroupMgr::ObjectTypeMask mask = AIGroupMgr::GetObjectTypeMask(AI_GROUP_ACTION(action.Type));

    if (mask == static_cast<AIGroupMgr::ObjectTypeMask>(0))
    {
        TC_LOG_ERROR("sql.sql", "AIGroupScript::ExecuteActionForActor: {} entry {} uses action type {} ({}) without ObjectTypeMask, action set {} index {}, skipped.",
            me ? "Unit" : "Object", me ? me->GetEntry() : go->GetEntry(), action.Type, AIGroupMgr::GetActionName(action.Type), action.Id, action.Index);
        return true;
    }

    if (mask == AIGroupMgr::ObjectTypeMaskVehicle && (!me || !me->IsVehicle()))
    {
        TC_LOG_ERROR("sql.sql", "AIGroupScript::ExecuteActionForActor: {} entry {} cannot use action type {} ({}), action requires a vehicle, action set {} index {}, skipped.",
            me ? "Unit" : "Object", me ? me->GetEntry() : go->GetEntry(), action.Type, AIGroupMgr::GetActionName(action.Type), action.Id, action.Index);
        return true;
    }

    uint8 objectTypeMask = me ? (me->IsVehicle() ? AIGroupMgr::ObjectTypeMaskVehicle : AIGroupMgr::ObjectTypeMaskUnit) : AIGroupMgr::ObjectTypeMaskObject;

    if (!(mask & objectTypeMask))
    {
        TC_LOG_ERROR("sql.sql", "AIGroupScript::ExecuteActionForActor: {} entry {} cannot use action type {} ({}), action set {} index {}, skipped.",
            me ? "Unit" : "Object", me ? me->GetEntry() : go->GetEntry(), action.Type, AIGroupMgr::GetActionName(action.Type), action.Id, action.Index);
        return true;
    }

    AIGroupObjectVector targets;
    NamedPoint const* namedPoint = nullptr;

    if (!action.StringId.empty())
    {
        if (WorldObject* baseObject = GetBaseObject())
        {
            AIGroupMgr::TargetTypeMask targetTypeMask = AIGroupMgr::TargetTypeMaskEntity;
            bool selectNearestTarget = false;

            /// @todo:
            // AI_GROUP_UNIT_CALL_FOR_HELP
            // AI_GROUP_UNIT_CAST_FAILURE
            // AI_GROUP_COMBAT_POSITION
            // AI_GROUP_COMBAT_CHASE

            switch (AI_GROUP_ACTION(action.Type))
            {
                case AI_GROUP_MOVETO:
                case AI_GROUP_TELEPORT:
                case AI_GROUP_WANDER:
                case AI_GROUP_AVOID:
                case AI_GROUP_JUMP_POINT:
                case AI_GROUP_TIER_TRANSITION_MOVETO:
                case AI_GROUP_MOVE_ON_PATH_GRAPH_TO_POINT:
                    targetTypeMask = AIGroupMgr::TargetTypeMaskNamedPoint;
                    selectNearestTarget = true;
                    break;
                case AI_GROUP_FOLLOW_GUID:
                case AI_GROUP_GUARD_GUID:
                case AI_GROUP_ATTACK_GUID:
                case AI_GROUP_TRIGGER_ACTIONS_NEAREST_UNIT_IC:
                case AI_GROUP_TRIGGER_ACTIONS_NEAREST_UNIT:
                case AI_GROUP_UNIT_RIDE_VEHICLE:
                case AI_GROUP_UNIT_SEND_TAP_LIST:
                case AI_GROUP_UNIT_GET_TAP_LIST:
                case AI_GROUP_UNIT_CAST_OTHER_UNIT:
                case AI_GROUP_FORCE_COMBAT:
                case AI_GROUP_UNIT_PERFORM_SPELL_VISUAL:
                case AI_GROUP_UNIT_PERFORM_SPELL_VISUAL_ACTIONS:
                case AI_GROUP_UNIT_CAST_WITH_POINTS_OTHER_UNIT:
                case AI_GROUP_CIRCLE_UNIT:
                case AI_GROUP_PUSH_ACTIONSET:
                    targetTypeMask = AIGroupMgr::TargetTypeMaskUnit;
                    selectNearestTarget = true;
                    break;
                case AI_GROUP_UNIT_CAST_RANDOM_UNIT:
                    targetTypeMask = AIGroupMgr::TargetTypeMaskUnitRandom;
                    break;
                case AI_GROUP_UNIT_CAST_RANDOM_PLAYER:
                    targetTypeMask = AIGroupMgr::TargetTypeMaskPlayerRandom;
                    break;
                case AI_GROUP_UNIT_ACTIVATE_OBJECT:
                    targetTypeMask = AIGroupMgr::TargetTypeMaskObject;
                    selectNearestTarget = true;
                    break;
                case AI_GROUP_UNIT_CAST:
                case AI_GROUP_UNIT_FACE_GUID:
                case AI_GROUP_MOVETO_GUID:
                case AI_GROUP_AVOID_GUID:
                case AI_GROUP_UNIT_SEND_LOCAL_EVENT:
                case AI_GROUP_JUMP_GUID:
                case AI_GROUP_TIER_TRANSITION_MOVETO_GUID:
                case AI_GROUP_UNIT_CAST_WITH_POINTS:
                case AI_GROUP_MOVE_ON_PATH_GRAPH_TO_GUID:
                    selectNearestTarget = true;
                    break;
                case AI_GROUP_UNIT_COMBAT_TRIGGER:
                case AI_GROUP_TRIGGER_ACTIONS_UNITS:
                case AI_GROUP_VEHICLE_RECALL_OR_RESPAWN_PASSENGERS:
                case AI_GROUP_VEHICLE_RECALL_LIVING_PASSENGERS:
                case AI_GROUP_VEHICLE_RESPAWN_ALL_PASSENGERS:
                    targetTypeMask = AIGroupMgr::TargetTypeMaskUnit;
                    break;
                case AI_GROUP_UNIT_ACTIVATE_OBJECTS:
                    targetTypeMask = AIGroupMgr::TargetTypeMaskObject;
                    break;
                case AI_GROUP_UNIT_BROADCAST_LOCAL_EVENT:
                case AI_GROUP_UNIT_DESPAWN_STRINGID:
                default:
                    break;
            }

            float searchRadius = GetStringIdSearchRadius(action);

            if (selectNearestTarget)
            {
                WorldObject* nearestTarget = nullptr;

                if (targetTypeMask & AIGroupMgr::TargetTypeMaskUnit)
                    nearestTarget = baseObject->FindNearestCreatureWithOptions(searchRadius, { .StringId = action.StringId });

                if (targetTypeMask & AIGroupMgr::TargetTypeMaskObject && (!nearestTarget))
                    nearestTarget = baseObject->FindNearestGameObjectWithOptions(searchRadius, { .StringId = action.StringId });

                /// @todo: StringId field for actions with Point field was added later (doesn't exist in Alpha)
                /// It is unclear how exactly named point selection should be handled, this is temporary implementation
                if (targetTypeMask & AIGroupMgr::TargetTypeMaskNamedPoint)
                    namedPoint = baseObject->FindNearestNamedPoint(action.StringId, searchRadius);

                if (nearestTarget)
                    targets.push_back(nearestTarget);
            }
            else
            {
                if (targetTypeMask & (AIGroupMgr::TargetTypeMaskUnit | AIGroupMgr::TargetTypeMaskUnitRandom))
                {
                    std::vector<Creature*> creatures;
                    baseObject->GetCreatureListWithOptionsInGrid(creatures, searchRadius, { .StringId = action.StringId });
                    if (targetTypeMask & AIGroupMgr::TargetTypeMaskUnitRandom)
                    {
                        if (!creatures.empty())
                            targets.push_back(Trinity::Containers::SelectRandomContainerElement(creatures));
                    }
                    else
                        for (Creature* creature : creatures)
                            targets.push_back(creature);
                }

                if (targetTypeMask & AIGroupMgr::TargetTypeMaskPlayerRandom)
                {
                    std::vector<Player*> players;
                    baseObject->GetPlayerListInGrid(players, searchRadius);
                    if (!players.empty())
                        targets.push_back(Trinity::Containers::SelectRandomContainerElement(players));
                }

                if (targetTypeMask & AIGroupMgr::TargetTypeMaskObject)
                {
                    std::vector<GameObject*> gameObjects;
                    baseObject->GetGameObjectListWithOptionsInGrid(gameObjects, searchRadius, { .StringId = action.StringId });
                    for (GameObject* gameObject : gameObjects)
                        targets.push_back(gameObject);
                }
            }
        }
    }
    else if (action.TargetType != AIGROUP_TARGET_NONE)
    {
        WorldObject* invoker = nullptr;
        if (WorldObject* baseObject = GetBaseObject())
            invoker = ObjectAccessor::GetWorldObject(*baseObject, invokerGuid);

        GetActionTargets(targets, action, invoker);
    }
    else if (WorldObject* baseObject = GetBaseObject())
        if (WorldObject* invoker = ObjectAccessor::GetWorldObject(*baseObject, invokerGuid))
            targets.push_back(invoker);

    if (targets.empty() && (action.Flags & uint32(ActionFlags::AbortActionSetIfTargetIsNotFound)))
    {
        AbortActionSet(action.Id);
        return true;
    }

    switch (AI_GROUP_ACTION(action.Type))
    {
        case AI_GROUP_SPAWN:
            /// AI_GROUP_SPAWN_FORCED has the same implementation currently, keep this in mind when editing this action
            /// @todo: TimeA param. Apparently it handles spawn time (0 - infinite)
            /// @todo: This action is quite tricky, it is unknown how exactly it is used and what is the purpose of it. But it
            /// definitely should not be executed in OnSpawn because OnSpawn is called after creature is created
            if (CreatureTemplate const* creatureInfo = sObjectMgr->GetCreatureTemplate(me->GetEntry()))
            {
                CreatureDisplayInfoIndex displayIndex = static_cast<CreatureDisplayInfoIndex>(action.Extra2);

                uint32 displayId = 0;

                if (displayIndex == CreatureDisplayInfoIndex::Random)
                    displayId = ObjectMgr::ChooseDisplayId(creatureInfo);
                else
                {
                    switch (displayIndex)
                    {
                        case CreatureDisplayInfoIndex::Index1:
                            displayId = creatureInfo->Modelid1;
                            break;
                        case CreatureDisplayInfoIndex::Index2:
                            displayId = creatureInfo->Modelid2;
                            break;
                        case CreatureDisplayInfoIndex::Index3:
                            displayId = creatureInfo->Modelid3;
                            break;
                        case CreatureDisplayInfoIndex::Index4:
                            displayId = creatureInfo->Modelid4;
                            break;
                        default:
                            break;
                    }
                }

                if (displayId)
                    me->SetDisplayId(displayId);
                else
                    TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} uses Creature Display Info Index {}, but creature has no model with that index, skipped.",
                        action.Id, action.Index, action.Type, action.Extra2);
            }
            return true;
        case AI_GROUP_IDLE:
            return false;
        case AI_GROUP_MOVETO:
            /// @todo: "MoveSpeed", "Spell Script", "Speed Multiplier" params
            if (!namedPoint)
                namedPoint = sNamedPointMgr->GetNamedPoint(action.Point);
            if (!namedPoint)
                return true;
            {
                float destinationX = namedPoint->PositionX;
                float destinationY = namedPoint->PositionY;
                float destinationZ = namedPoint->PositionZ;

                if (action.Extra1 > 0)
                {
                    float angle = std::atan2(me->GetPositionY() - destinationY, me->GetPositionX() - destinationX);
                    destinationX += float(action.Extra1) * std::cos(angle);
                    destinationY += float(action.Extra1) * std::sin(angle);
                    me->UpdateAllowedPositionZ(destinationX, destinationY, destinationZ);
                }

                me->GetMotionMaster()->MovePoint(action.Id, destinationX, destinationY, destinationZ);
            }
            return false;
        case AI_GROUP_TELEPORT:
            if (namedPoint)
                me->TeleportToNamedPoint(namedPoint->Id);
            else if (action.Point)
                me->TeleportToNamedPoint(action.Point);
            return true;
        case AI_GROUP_WANDER:
            me->GetMotionMaster()->MoveRandom(float(action.Extra1));
            return false;
        case AI_GROUP_ATTACK_ALL:
        {
            /// @todo: Move this to AttackAllPlayersWithinRadius
            std::vector<Player*> players;
            me->GetPlayerListInGrid(players, float(action.Extra0));
            for (Player* player : players)
            {
                if (!player || !player->IsAlive() || !CombatManager::CanBeginCombat(me, player))
                    continue;

                me->EngageWithTarget(player);

                for (Unit* pet : player->m_Controlled)
                    me->EngageWithTarget(pet);

                if (Unit* vehicle = player->GetVehicleBase())
                    me->EngageWithTarget(vehicle);
            }

            return true;
        }
        case AI_GROUP_FOLLOW_GUID:
            /// @todo
            return false;
        case AI_GROUP_FOLLOW_PATH:
            /// @todo "MoveSpeed, LinearPath, Speed Multiplier" params
            if (action.RestartPath && action.PathStartNode)
                me->GetMotionMaster()->MovePath(*action.RestartPath, false);
            else
                me->GetMotionMaster()->MovePath(action.Path, false);
            return false;
        case AI_GROUP_PATROL_LINE:
            if (action.PathStage == LinearPathStage::Wander)
            {
                if (action.Extra4 > 0)
                    me->GetMotionMaster()->MoveRandom(float(action.Extra4));
                return false;
            }

            if (action.RestartPath)
                me->GetMotionMaster()->MovePath(*action.RestartPath, false);
            else if (action.PathStage == LinearPathStage::Forth)
                me->GetMotionMaster()->MovePath(action.Path, false);
            return false;
        case AI_GROUP_PATROL_CIRCLE:
            /// @todo
            return false;
        case AI_GROUP_GUARD_GUID:
            /// @todo
            return false;
        case AI_GROUP_SET_FORMATION:
            /// @todo
            return true;
        case AI_GROUP_UNIT_SAY:
            me->Say(action.Extra2, targets.empty() ? nullptr : targets.front());
            return true;
        case AI_GROUP_UNIT_CAST:
            me->CastSpell(targets.empty() ? nullptr : targets.front(), uint32(action.Extra2));
            return true;
        case AI_GROUP_UNIT_ACTIVATE_OBJECT:
            if (targets.empty())
            {
                if (action.Extra4)
                    AbortActionSet(action.Id);
                return true;
            }

            if (GameObject* object = targets.front()->ToGameObject())
                object->ActivateObject(GameObjectActions(uint32(action.Extra2)), me);
            return true;
        case AI_GROUP_GENERATE_EVENT:
            /// @todo
            return true;
        case AI_GROUP_DESPAWN:
            me->DespawnOrUnsummon();
            return true;
        case AI_GROUP_UNIT_SET_FACING:
            me->SetFacingTo(float(action.Extra2));
            return true;
        case AI_GROUP_UNIT_FACE_GUID:
            if (!targets.empty())
                me->SetFacingToObject(targets.front());
            return true;
        case AI_GROUP_UNIT_EMOTE:
            me->PerformEmote(static_cast<Emote>(action.Extra2));
            return true;
        case AI_GROUP_MOVETO_GUID:
            /// @todo: "MoveSpeed", "Speed Multiplier" params
            /// @todo: Add "ignore target bounds" param to GetContactPoint
            if (!targets.empty())
            {
                WorldObject* target = targets.front();
                float destinationX, destinationY, destinationZ;

                if (action.Extra2)
                {
                    float angle = target->GetAbsoluteAngle(me);
                    destinationX = target->GetPositionX() + float(action.Extra1) * std::cos(angle);
                    destinationY = target->GetPositionY() + float(action.Extra1) * std::sin(angle);
                    destinationZ = target->GetPositionZ();
                    me->UpdateAllowedPositionZ(destinationX, destinationY, destinationZ);
                }
                else
                    target->GetContactPoint(me, destinationX, destinationY, destinationZ, float(action.Extra1));

                me->GetMotionMaster()->MovePoint(action.Id, destinationX, destinationY, destinationZ);
                return false;
            }
            return true;
        case AI_GROUP_ATTACK_GUID:
            /// @todo "require path check to target(1 or 0)" param
            if (!targets.empty())
                if (Unit* target = targets.front()->ToUnit())
                    me->AI()->AttackStart(target);
            return true;
        case AI_GROUP_UNIT_MOUNT:
            if (CreatureTemplate const* cInfo = sObjectMgr->GetCreatureTemplate(uint32(action.Extra2)))
                me->Mount(ObjectMgr::ChooseDisplayId(cInfo));
            return true;
        case AI_GROUP_UNIT_DISMOUNT:
            me->Dismount();
            return true;
        case AI_GROUP_UNIT_UNINTERACTIBLE:
            if (action.Extra2)
                me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
            else
                me->RemoveUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
            return true;
        case AI_GROUP_UNIT_UNINTERACTIBLE_RESET:
            /// @todo
            return true;
        case AI_GROUP_UNIT_MODE:
            /// @todo "Options (Change Mode)" param
            me->UpdateEntry(uint32(action.Extra2));
            return true;
        case AI_GROUP_UNIT_MODE_RESET:
            me->UpdateEntry(me->GetOriginalEntry());
            return true;
        case AI_GROUP_UNIT_FACTION:
            me->SetFaction(uint32(action.Extra2));
            return true;
        case AI_GROUP_UNIT_FACTION_RESET:
            if (CreatureTemplate const* cInfo = sObjectMgr->GetCreatureTemplate(me->GetEntry()))
                me->SetFaction(cInfo->faction);
            return true;
        case AI_GROUP_UNIT_RADIUS:
            /// @todo
            return true;
        case AI_GROUP_UNIT_RADIUS_RESET:
            /// @todo
            return true;
        case AI_GROUP_QUEST_COMPLETE:
            /// @todo
            return true;
        case AI_GROUP_UNIT_QUESTGIVER:
            /// @todo
            return true;
        case AI_GROUP_UNIT_TRAINER:
            /// @todo
            return true;
        case AI_GROUP_SPLINE_PATH:
            /// @todo
            return false;
        case AI_GROUP_RETURN_HOME:
            /// @todo "TimeA, MoveSpeed" params
            me->GetMotionMaster()->MoveTargetedHome();
            return false;
        case AI_GROUP_UNIT_SAY_RANDOM:
            /// @todo
            return true;
        case AI_GROUP_UNIT_YELL:
            me->Yell(action.Extra2, targets.empty() ? nullptr : targets.front());
            return true;
        case AI_GROUP_UNIT_YELL_RANDOM:
            /// @todo
            return true;
        case AI_GROUP_UNIT_SET_ITEM_MAINHAND:
            /// @todo "Default item: (0 = no, 1 = yes)" param
            me->SetVirtualItem(0, uint32(action.Extra2));
            return true;
        case AI_GROUP_UNIT_RESET_ITEM_MAINHAND:
            /// @todo
            return true;
        case AI_GROUP_UNIT_CHAT_EMOTE:
            me->TextEmote(action.Extra2, targets.empty() ? nullptr : targets.front());
            return true;
        case AI_GROUP_UNIT_CHAT_EMOTE_RANDOM:
            /// @todo
            return true;
        case AI_GROUP_UNIT_GENERATE_EVENT:
            /// @todo
            return true;
        case AI_GROUP_QUEST_FAILED:
            /// @todo
            return true;
        case AI_GROUP_UNIT_TRIGGERS:
            if (sAIGroupMgr->GetScript(uint32(action.Extra2)).empty())
            {
                TC_LOG_ERROR("sql.sql", "AIGroupScript::ExecuteActionForActor: action set {} index {} references non-existent TriggersId {}, skipped.",
                    action.Id, action.Index, action.Extra2);
                return true;
            }
            me->SetTriggersId(action.Extra2);
            return true;
        case AI_GROUP_UNIT_TRIGGERS_RESET:
            me->ResetTriggersId();
            return true;
        case AI_GROUP_UNIT_LEAVE_COMBAT:
            if (me->IsInCombat())
            {
                if (action.Extra2 == static_cast<uint8>(AIActionLeavecombatParam::DontReturn))
                    me->SetHomePosition(me->GetPosition());

                me->AI()->EnterEvadeMode();
            }
            return action.Extra2 != static_cast<uint8>(AIActionLeavecombatParam::ActionWaits);
        case AI_GROUP_IDLE_COMBAT_START:
            return false;
        case AI_GROUP_IDLE_COMBAT_STOP:
            return false;
        case AI_GROUP_UNIT_IMMUNEPC:
            me->SetImmuneToPC(static_cast<bool>(action.Extra2), true);
            return true;
        case AI_GROUP_UNIT_IMMUNEPC_RESET:
            /// @todo
            return true;
        case AI_GROUP_UNIT_IMMUNENPC:
            me->SetImmuneToNPC(static_cast<bool>(action.Extra2), true);
            return true;
        case AI_GROUP_UNIT_IMMUNENPC_RESET:
            /// @todo
            return true;
        case AI_GROUP_UNIT_UNKILLABLE:
            /// @todo
            return true;
        case AI_GROUP_UNIT_UNKILLABLE_RESET:
            /// @todo
            return true;
        case AI_GROUP_UNIT_SPELLS:
            /// @todo
            return true;
        case AI_GROUP_UNIT_SPELLS_RESET:
            /// @todo
            return true;
        case AI_GROUP_ATTACK_ALL_INSTANCE:
            me->AI()->DoZoneInCombat();
            return true;
        case AI_GROUP_UNIT_SEND_LOCAL_EVENT:
            /// @todo
            return true;
        case AI_GROUP_UNIT_BROADCAST_LOCAL_EVENT:
            /// @todo
            return true;
        case AI_GROUP_UNIT_FLEE:
            /// @todo "TimeA" param
            if (me->IsInCombat())
                me->DoFleeToGetAssistance();
            return true;
        case AI_GROUP_UNIT_RETREAT:
            /// @todo
            return true;
        case AI_GROUP_OBJECT_CHAT_EMOTE:
            /// @todo
            return true;
        case AI_GROUP_OBJECT_CHAT_EMOTE_RANDOM:
            /// @todo
            return true;
        case AI_GROUP_AVOID:
            /// @todo
            return false;
        case AI_GROUP_AVOID_GUID:
            /// @todo
            return false;
        case AI_GROUP_OBJECT_ACTIVATE:
            go->ActivateObject(GameObjectActions(uint32(action.Extra2)), go);
            return true;
        case AI_GROUP_UNIT_ACTIVATE_OBJECTS:
            for (WorldObject* target : targets)
                if (IsGameObjectAndExists(target))
                    target->ToGameObject()->ActivateObject(GameObjectActions(uint32(action.Extra2)), me);
            return true;
        case AI_GROUP_UNIT_STRINGID:
            /// @todo
            return true;
        case AI_GROUP_UNIT_STRINGID_RESET:
            /// @todo
            return true;
        case AI_GROUP_PERIODIC_EVENT:
            /// @todo
            return true;
        case AI_GROUP_UNIT_SET_ITEM_OFFHAND:
            /// @todo "Default item: (0 = no, 1 = yes)" param
            me->SetVirtualItem(1, uint32(action.Extra2));
            return true;
        case AI_GROUP_UNIT_RESET_ITEM_OFFHAND:
            /// @todo
            return true;
        case AI_GROUP_UNIT_SET_ITEM_RANGED:
            /// @todo "Default item: (0 = no, 1 = yes)" param
            me->SetVirtualItem(2, uint32(action.Extra2));
            return true;
        case AI_GROUP_UNIT_RESET_ITEM_RANGED:
            /// @todo
            return true;
        case AI_GROUP_UNIT_SHEATHE:
            me->SetSheath(SHEATH_STATE_UNARMED);
            return true;
        case AI_GROUP_UNIT_UNSHEATHE:
            me->SetSheath(SHEATH_STATE_MELEE);
            return true;
        case AI_GROUP_UNIT_CANCEL_CAST:
            me->InterruptNonMeleeSpells(true, uint32(action.Extra2), true);
            return true;
        case AI_GROUP_UNIT_CANCEL_AURA:
            me->RemoveAurasDueToSpell(uint32(action.Extra2));
            return true;
        case AI_GROUP_UNIT_FINISH_CAST:
            return false;
        case AI_GROUP_EMOTE_STATE:
            me->SetEmoteState(static_cast<Emote>(action.Extra2));
            return false;
        case AI_GROUP_UNIT_CALL_FOR_HELP:
            /// @todo
            return true;
        case AI_GROUP_FLIGHT_PATH:
            /// @todo
            return false;
        case AI_GROUP_UNIT_COMBAT_TRIGGER:
            for (WorldObject* target : targets)
                if (IsCreatureAndExists(target))
                    if (CreatureAI* ai = target->ToCreature()->AI())
                        ai->SendCombatTrigger(me, uint32(action.Extra2));
            return true;
        case AI_GROUP_UNIT_GOSSIP:
            /// @todo
            return true;
        case AI_GROUP_UNIT_KILL_CREDIT:
            for (WorldObject* target : targets)
                if (IsPlayerAndExists(target))
                    target->ToPlayer()->KilledMonsterCredit(uint32(action.Extra2));
            return true;
        case AI_GROUP_UNIT_WHISPER:
            if (!targets.empty())
                if (Player* player = targets.front()->ToPlayer())
                    me->Whisper(action.Extra2, player);
            return true;
        case AI_GROUP_UNIT_WHISPER_RANDOM:
            /// @todo
            return true;
        case AI_GROUP_UNIT_NO_LOOT:
            /// @todo
            return true;
        case AI_GROUP_UNIT_NO_LOOT_RESET:
            /// @todo
            return true;
        case AI_GROUP_UNIT_NO_XP:
            /// @todo
            return true;
        case AI_GROUP_UNIT_NO_XP_RESET:
            /// @todo
            return true;
        case AI_GROUP_UNIT_PVP_ENABLING:
            if (action.Extra2)
                me->SetPvpFlag(UNIT_BYTE2_FLAG_PVP);
            else
                me->RemovePvpFlag(UNIT_BYTE2_FLAG_PVP);
            return true;
        case AI_GROUP_UNIT_PVP_ENABLING_RESET:
            /// @todo
            return true;
        case AI_GROUP_UNIT_PLAY_MUSIC:
            /// @todo
            return true;
        case AI_GROUP_UNIT_PLAY_SOUND:
            /// @todo
            return true;
        case AI_GROUP_UNIT_SET_LOOT:
            /// @todo
            return true;
        case AI_GROUP_UNIT_FLOATING:
            me->SetDisableGravity(static_cast<bool>(action.Extra2));
            return true;
        case AI_GROUP_UNIT_FLOATING_RESET:
            /// @todo
            return true;
        case AI_GROUP_OBJECT_PLAY_MUSIC:
            /// @todo
            return true;
        case AI_GROUP_OBJECT_PLAY_SOUND:
            /// @todo
            return true;
        case AI_GROUP_SPAWN_FORCED:
            /// AI_GROUP_SPAWN has the same implementation currently, keep this in mind when editing this action
            /// @todo: TimeA param. Apparently it handles spawn time (0 - infinite)
            if (CreatureTemplate const* creatureInfo = sObjectMgr->GetCreatureTemplate(me->GetEntry()))
            {
                CreatureDisplayInfoIndex displayIndex = static_cast<CreatureDisplayInfoIndex>(action.Extra2);

                uint32 displayId = 0;

                if (displayIndex == CreatureDisplayInfoIndex::Random)
                    displayId = ObjectMgr::ChooseDisplayId(creatureInfo);
                else
                {
                    switch (displayIndex)
                    {
                        case CreatureDisplayInfoIndex::Index1:
                            displayId = creatureInfo->Modelid1;
                            break;
                        case CreatureDisplayInfoIndex::Index2:
                            displayId = creatureInfo->Modelid2;
                            break;
                        case CreatureDisplayInfoIndex::Index3:
                            displayId = creatureInfo->Modelid3;
                            break;
                        case CreatureDisplayInfoIndex::Index4:
                            displayId = creatureInfo->Modelid4;
                            break;
                        default:
                            break;
                    }
                }

                if (displayId)
                    me->SetDisplayId(displayId);
                else
                    TC_LOG_ERROR("sql.sql", "Table `action_set` (Id: {}, Index: {}) with action type {} uses Creature Display Info Index {}, but creature has no model with that index, skipped.",
                        action.Id, action.Index, action.Type, action.Extra2);
            }
            return true;
        case AI_GROUP_UNIT_UNSHEATHE_RANGE:
            me->SetSheath(SHEATH_STATE_RANGED);
            return true;
        case AI_GROUP_UNIT_CHAT_EMOTE_ZONE:
            /// @todo
            return true;
        case AI_GROUP_UNIT_CHAT_EMOTE_ZONE_RANDOM:
            /// @todo
            return true;
        case AI_GROUP_UNIT_YELL_ZONE:
            /// @todo
            return true;
        case AI_GROUP_UNIT_YELL_ZONE_RANDOM:
            /// @todo
            return true;
        case AI_GROUP_UNIT_PLAY_MUSIC_ZONE:
            /// @todo
            return true;
        case AI_GROUP_UNIT_PLAY_SOUND_ZONE:
            /// @todo
            return true;
        case AI_GROUP_OBJECT_CHAT_EMOTE_ZONE:
            /// @todo
            return true;
        case AI_GROUP_OBJECT_CHAT_EMOTE_ZONE_RANDOM:
            /// @todo
            return true;
        case AI_GROUP_OBJECT_PLAY_MUSIC_ZONE:
            /// @todo
            return true;
        case AI_GROUP_OBJECT_PLAY_SOUND_ZONE:
            /// @todo
            return true;
        case AI_GROUP_UNIT_IGNORE_COMBAT:
            /// @todo
            return true;
        case AI_GROUP_UNIT_IGNORE_COMBAT_RESET:
            /// @todo
            return true;
        case AI_GROUP_RANDOM_ACTION_SET:
            if (sAIGroupMgr->GetRandomActionSet(uint32(action.Extra2)).empty())
            {
                TC_LOG_ERROR("sql.sql", "AIGroupScript::ExecuteActionForActor: action set {} index {} references non-existent RandomActionSetId {}, skipped.",
                    action.Id, action.Index, action.Extra2);
                return true;
            }
            PerformRandomActionSet(uint32(action.Extra2), invokerGuid);
            return true;
        case AI_GROUP_RESTART_ACTIONS_WSE:
            /// @todo
            return true;
        case AI_GROUP_ABORT_ACTION_SET_WSE:
            /// @todo
            return true;
        case AI_GROUP_UNIT_BOSS_EMOTE:
            me->TextEmote(action.Extra2, targets.empty() ? nullptr : targets.front(), true);
            return true;
        case AI_GROUP_UNIT_BOSS_EMOTE_ZONE:
            /// @todo
            return true;
        case AI_GROUP_TRIGGER_ACTIONS_NEAREST_UNIT_IC:
            if (!targets.empty())
                if (Creature* creature = targets.front()->ToCreature())
                    if (CreatureAI* ai = creature->AI())
                        ai->SendCombatTrigger(me, uint32(action.Extra2));
            return true;
        case AI_GROUP_UNIT_CAST_FAILURE:
            /// @todo
            return true;
        case AI_GROUP_UNIT_NO_REPUTATION:
            /// @todo
            return true;
        case AI_GROUP_UNIT_NO_REPUTATION_RESET:
            /// @todo
            return true;
        case AI_GROUP_SPLINE_PATH_LOOP:
            /// @todo
            return false;
        case AI_GROUP_UNIT_VENDOR:
            /// @todo
            return true;
        case AI_GROUP_UNIT_RESET_VENDOR_LISTS:
            /// @todo
            return true;
        case AI_GROUP_TRIGGER_ACTIONS_UNITS:
            for (WorldObject* target : targets)
                if (IsCreatureAndExists(target))
                    if (CreatureAI* ai = target->ToCreature()->AI())
                        ai->SendGeneralTrigger(me, uint32(action.Extra2));
            return true;
        case AI_GROUP_TRIGGER_ACTIONS_NEAREST_UNIT:
            if (!targets.empty())
                if (Creature* creature = targets.front()->ToCreature())
                    if (CreatureAI* ai = creature->AI())
                        ai->SendGeneralTrigger(me, uint32(action.Extra2));
            return true;
        case AI_GROUP_UNIT_SAY_ZONE:
            /// @todo
            return true;
        case AI_GROUP_UNIT_SAY_ZONE_RANDOM:
            /// @todo
            return true;
        case AI_GROUP_UNIT_SEND_LOCAL_EVENT_SELF:
            /// @todo
            return true;
        case AI_GROUP_UNIT_SESSILE:
            me->SetControlled(static_cast<bool>(action.Extra2), UNIT_STATE_ROOT);
            return true;
        case AI_GROUP_UNIT_SESSILE_RESET:
            /// @todo
            return true;
        case AI_GROUP_UNIT_RAID_LOCK:
            /// @todo
            return true;
        case AI_GROUP_UNIT_RAID_LOCK_RESET:
            /// @todo
            return true;
        case AI_GROUP_QUEST_COMPLETE_TRIGGERING_PLAYER:
            if (!targets.empty())
                if (Player* player = targets.front()->ToPlayer())
                    player->AreaExploredOrEventHappens(uint32(action.Extra2));
            return true;
        case AI_GROUP_QUEST_CLEARED_TRIGGERING_PLAYER:
            /// @todo Make it work like in command and spell effect
            if (!targets.empty())
            {
                if (Player* player = targets.front()->ToPlayer())
                {
                    player->RemoveActiveQuest(uint32(action.Extra2), false);
                    player->RemoveRewardedQuest(uint32(action.Extra2));
                }
            }
            return true;
        case AI_GROUP_UNIT_CHAT_PARTY:
            /// @todo
            return true;
        case AI_GROUP_UNIT_CLEAR_COOLDOWNS:
            /// @todo
            return true;
        case AI_GROUP_UNIT_PLAY_TARGETED_SOUND:
            if (!targets.empty())
                if (Player* player = targets.front()->ToPlayer())
                    player->PlayDirectSound(uint32(action.Extra2), player);
            return true;
        case AI_GROUP_UNIT_PLAY_TARGETED_MUSIC:
            if (!targets.empty())
                if (Player* player = targets.front()->ToPlayer())
                    player->PlayDirectMusic(uint32(action.Extra2), player);
            return true;
        case AI_GROUP_UNIT_RESET_INITIAL_SPELL_COOLDOWNS:
            /// @todo
            return true;
        case AI_GROUP_UNIT_NO_MELEE:
            /// @todo
            return true;
        case AI_GROUP_UNIT_NO_MELEE_RESET:
            /// @todo
            return true;
        case AI_GROUP_FALL_TO_THE_GROUND:
            me->GetMotionMaster()->MoveFall();
            return true;
        case AI_GROUP_UNIT_UPDATE_INTERACTION:
            /// @todo
            return true;
        case AI_GROUP_UNIT_BOSS_WHISPER:
            /// @todo
            return true;
        case AI_GROUP_UNIT_BOSS_WHISPER_RANDOM:
            /// @todo
            return true;
        case AI_GROUP_MOVE_RELATIVE_CURRENT_FACING:
            /// @todo "MoveSpeed", "Speed Multiplier", "retry with shorter dist  (0 = 0ff, 1 = on)" params
            {
                constexpr float DegreesToRadians = float(M_PI) / 180.0f;
                float pitch = float(action.Extra0) * DegreesToRadians;
                float distance = float(action.Extra1);
                float moveAngle = me->ToAbsoluteAngle(float(action.Extra2) * DegreesToRadians);
                float destinationX = me->GetPositionX() + distance * std::cos(pitch) * std::cos(moveAngle);
                float destinationY = me->GetPositionY() + distance * std::cos(pitch) * std::sin(moveAngle);
                float destinationZ = me->GetPositionZ() + distance * std::sin(pitch);

                me->GetMotionMaster()->MovePoint(action.Id, destinationX, destinationY, destinationZ, true);
            }
            return false;
        case AI_GROUP_UNIT_DONT_CLEAR_TAP:
            /// @todo
            return true;
        case AI_GROUP_UNIT_KILL_CREDIT_TAP:
            if (Group* lootGroup = me->GetLootRecipientGroup())
            {
                for (GroupReference* it = lootGroup->GetFirstMember(); it != nullptr; it = it->next())
                    if (Player* recipient = it->GetSource())
                        if (recipient->IsInMap(me))
                            recipient->KilledMonsterCredit(uint32(action.Extra2));
            }
            else if (Player* recipient = me->GetLootRecipient())
                recipient->KilledMonsterCredit(uint32(action.Extra2));
            return true;
        case AI_GROUP_UNIT_CAST_WITH_POINTS:
            {
                int32 basePoints = int32(action.Extra3);
                me->CastSpell(targets.empty() ? nullptr : targets.front(), uint32(action.Extra2), CastSpellExtraArgs()
                    .AddSpellMod(SPELLVALUE_BASE_POINT0, basePoints)
                    .AddSpellMod(SPELLVALUE_BASE_POINT1, basePoints)
                    .AddSpellMod(SPELLVALUE_BASE_POINT2, basePoints));
            }
            return true;
        case AI_GROUP_UNIT_RIDE_VEHICLE:
            if (!targets.empty())
                me->CastSpell(targets.front(), uint32(action.Extra2), CastSpellExtraArgs()
                    .SetTriggerFlags(TRIGGERED_FULL_MASK)
                    .AddSpellMod(SPELLVALUE_BASE_POINT0, int32(action.Extra3) + 1));
            return true;
        case AI_GROUP_UNIT_ABANDON_VEHICLE:
            me->ExitVehicle();
            return true;
        case AI_GROUP_VEHICLE_RECALL_OR_RESPAWN_PASSENGERS:
            /// @todo
            return true;
        case AI_GROUP_PLAY_MOVIE:
            if (!targets.empty())
                if (Player* player = targets.front()->ToPlayer())
                    player->SendMovieStart(uint32(action.Extra2));
            return true;
        case AI_GROUP_JUMP_POINT:
            /// @todo
            return false;
        case AI_GROUP_JUMP_GUID:
            /// @todo
            return false;
        case AI_GROUP_MOVETO_THEN_JUMP:
            /// @todo
            return false;
        case AI_GROUP_VEHICLE_RECALL_LIVING_PASSENGERS:
            /// @todo
            return true;
        case AI_GROUP_VEHICLE_RESPAWN_ALL_PASSENGERS:
            /// @todo
            return true;
        case AI_GROUP_UNIT_FATAL_FALL_DISTANCE:
            /// @todo
            return true;
        case AI_GROUP_UNIT_FATAL_FALL_DISTANCE_RESET:
            /// @todo
            return true;
        case AI_GROUP_UNIT_SET_ANIMATION_TIER:
            me->SetAnimTier(AnimTier(uint8(action.Extra2)));
            return true;
        case AI_GROUP_UNIT_SEND_TAP_LIST:
            /// @todo
            return true;
        case AI_GROUP_UNIT_GET_TAP_LIST:
            /// @todo
            return true;
        case AI_GROUP_UNIT_HOVER_HEIGHT:
            me->SetHoverHeight(float(action.Extra1));
            return true;
        case AI_GROUP_UNIT_HOVER_HEIGHT_RESET:
            if (CreatureTemplate const* cInfo = sObjectMgr->GetCreatureTemplate(me->GetEntry()))
                me->SetHoverHeight(cInfo->HoverHeight);
            return true;
        case AI_GROUP_TIER_TRANSITION_LAND:
            /// @todo
            return true;
        case AI_GROUP_TIER_TRANSITION_TAKE_OFF:
            /// @todo
            return true;
        case AI_GROUP_TIER_TRANSITION_MOVETO:
            /// @todo
            return true;
        case AI_GROUP_TIER_TRANSITION_MOVETO_GUID:
            /// @todo
            return true;
        case AI_GROUP_TIER_TRANSITION_FOLLOW_PATH:
            /// @todo
            return true;
        case AI_GROUP_UNIT_KILL_CREDIT_PLAYER:
            if (!targets.empty())
                if (Player* player = targets.front()->ToPlayer())
                    player->KilledMonsterCredit(uint32(action.Extra2));
            return true;
        case AI_GROUP_SUSPEND_TRIGGER_ACTION:
        {
            uint32 currentActionSetId = m_group ? m_group->GetCurrentActionSet() : me ? me->currentRunningActionSet : 0;
            auto activeActionSet = std::find_if(mActionSets.begin(), mActionSets.end(), [currentActionSetId](AIGroupActiveActionSet const& candidate)
            {
                return candidate.Id == currentActionSetId && candidate.IsTriggerActions;
            });
            if (activeActionSet == mActionSets.end())
                activeActionSet = std::find_if(mActionSets.begin(), mActionSets.end(), [](AIGroupActiveActionSet const& candidate)
                {
                    return candidate.IsTriggerActions;
                });

            if (activeActionSet != mActionSets.end())
                activeActionSet->SuspendTimer = GetActionDuration(action);
            return true;
        }
        case AI_GROUP_UNIT_VEHICLE_RECORD:
            /// @todo
            return true;
        case AI_GROUP_UNIT_VEHICLE_RECORD_RESET:
            /// @todo
            return true;
        case AI_GROUP_UNIT_IMMUNITIES:
            /// @todo
            return true;
        case AI_GROUP_UNIT_IMMUNITIES_RESET:
            /// @todo
            return true;
        case AI_GROUP_SEND_CONTENT_ALERT:
            /// @todo
            return true;
        case AI_GROUP_UNIT_SAY_PLAYER:
            /// @todo
            return true;
        case AI_GROUP_UNIT_YELL_PLAYER:
            /// @todo
            return true;
        case AI_GROUP_UNIT_START_QUEST:
            /// @todo
            return true;
        case AI_GROUP_UNIT_SAY_PLAYER_RANDOM:
            /// @todo
            return true;
        case AI_GROUP_UNIT_YELL_PLAYER_RANDOM:
            /// @todo
            return true;
        case AI_GROUP_UNIT_INTERACT_SPELL:
            /// @todo
            return true;
        case AI_GROUP_UNIT_INTERACT_SPELL_RESET:
            /// @todo
            return true;
        case AI_GROUP_UNIT_INTERACT_SPELL_CONDITION:
            /// @todo
            return true;
        case AI_GROUP_UNIT_INTERACT_SPELL_CONDITION_RESET:
            /// @todo
            return true;
        case AI_GROUP_UNIT_FACE_ANGLE_RELATIVE:
        {
            int32 angleOffsetDeg = (int32)action.Extra2;
            float angleOffsetRad = (float)angleOffsetDeg * (float)M_PI / 180.f;
            float currentOrientation = me->GetOrientation();
            float newOrientation = Position::NormalizeOrientation(currentOrientation + angleOffsetRad);
            me->SetFacingTo(newOrientation);
            return true;
        }
        case AI_GROUP_UNIT_NO_THREAT_FEEDBACK:
            /// @todo
            return true;
        case AI_GROUP_UNIT_NO_THREAT_FEEDBACK_RESET:
            /// @todo
            return true;
        case AI_GROUP_UNIT_CHAT_EMOTE_PLAYER:
            /// @todo
            return true;
        case AI_GROUP_UNIT_CHAT_EMOTE_PLAYER_RANDOM:
            /// @todo
            return true;
        case AI_GROUP_UNIT_EMOTE_PLAYER:
            /// @todo
            return true;
        case AI_GROUP_UNIT_SET_QUEST_LOOT:
            /// @todo
            return true;
        default:
            return true;
    }
}

void AIGroupScript::FinishActionSet(AIGroupActiveActionSet& actionSet)
{
    if (IsLooping(actionSet.Id))
        actionSet.CurrentAction = 0;
    else
        actionSet.CurrentAction = actionSet.Actions.size();

    actionSet.ActionTimer = 0;
    actionSet.ActionStarted = false;
}

bool AIGroupScript::CanActionBeInfinite(uint16 action)
{
    switch (action)
    {
        case AI_GROUP_WANDER:
        case AI_GROUP_FOLLOW_GUID:
        case AI_GROUP_PATROL_LINE:
        case AI_GROUP_PATROL_CIRCLE:
        case AI_GROUP_GUARD_GUID:
            return true;
        default:
            return false;
    }
}

bool AIGroupScript::ShouldStopMovementForAction(uint16 action)
{
    switch (action)
    {
        case AI_GROUP_WANDER:
        case AI_GROUP_FOLLOW_GUID:
        case AI_GROUP_PATROL_LINE:
        case AI_GROUP_PATROL_CIRCLE:
        case AI_GROUP_GUARD_GUID:
        case AI_GROUP_MOVETO_GUID:
        case AI_GROUP_MOVE_RELATIVE_CURRENT_FACING:
            return true;
        default:
            return false;
    }
}

bool AIGroupScript::IsActionWaitable(ActionSetActionHolder const& action)
{
    switch (action.Type)
    {
        case AI_GROUP_FOLLOW_PATH:
        case AI_GROUP_MOVETO:
        case AI_GROUP_IDLE_COMBAT_START:
        case AI_GROUP_IDLE_COMBAT_STOP:
        case AI_GROUP_UNIT_FINISH_CAST:
            return true;
        case AI_GROUP_UNIT_LEAVE_COMBAT:
            return action.Extra2 == static_cast<uint8>(AIActionLeavecombatParam::ActionWaits);
        case AI_GROUP_MOVETO_GUID:
        case AI_GROUP_MOVE_RELATIVE_CURRENT_FACING:
            return action.TimeA == 0;
        default:
            return false;
    }
}

bool AIGroupScript::IsActionGroupWide(uint16 action)
{
    switch (action)
    {
        case AI_GROUP_SPAWN:
        case AI_GROUP_DESPAWN:
        case AI_GROUP_RETURN_HOME:
        case AI_GROUP_UNIT_LEAVE_COMBAT:
        case AI_GROUP_ATTACK_ALL_INSTANCE:
        case AI_GROUP_UNIT_RETREAT:
        case AI_GROUP_SPAWN_FORCED:
        case AI_GROUP_FALL_TO_THE_GROUND:
        case AI_GROUP_RETURN_HOME_INSTANTLY:
        case AI_GROUP_STOP_FORCE_COMBAT:
            return true;
        default:
            return false;
    }
}

bool AIGroupScript::IsCancelledOnCombatAndRestartedAtHome(uint16 action) const
{
    switch (action)
    {
        case AI_GROUP_MOVETO:
        case AI_GROUP_WANDER:
        case AI_GROUP_FOLLOW_GUID:
        case AI_GROUP_FOLLOW_PATH:
        case AI_GROUP_PATROL_LINE:
        case AI_GROUP_PATROL_CIRCLE:
        case AI_GROUP_GUARD_GUID:
        case AI_GROUP_MOVETO_GUID:
        case AI_GROUP_SPLINE_PATH:
        case AI_GROUP_AVOID:
        case AI_GROUP_AVOID_GUID:
        case AI_GROUP_EMOTE_STATE:
        case AI_GROUP_FLIGHT_PATH:
        case AI_GROUP_SPLINE_PATH_LOOP:
        case AI_GROUP_MOVE_RELATIVE_CURRENT_FACING:
        case AI_GROUP_JUMP_POINT:
        case AI_GROUP_JUMP_GUID:
        case AI_GROUP_MOVETO_THEN_JUMP:
        case AI_GROUP_TIER_TRANSITION_MOVETO:
        case AI_GROUP_TIER_TRANSITION_MOVETO_GUID:
        case AI_GROUP_TIER_TRANSITION_FOLLOW_PATH:
        case AI_GROUP_MOVE_CIRCLE_RELATIVE:
        case AI_GROUP_FOLLOW_TAXI_PATH:
        case AI_GROUP_FOLLOW_TAXI_PATH_RELATIVE:
        case AI_GROUP_CIRCLE_UNIT:
        case AI_GROUP_TURN_IN_PLACE_TIMED:
        case AI_GROUP_MOVE_ON_PATH_GRAPH_TO_POINT:
        case AI_GROUP_MOVE_ON_PATH_GRAPH_TO_GUID:
        case AI_GROUP_MOVE_ON_PATH_GRAPH_MULTIPLE_POINTS:
            return true;
        default:
            return false;
    }
}

ActionCancelOrRestartMethod AIGroupScript::GetActionCancelOrRestartMethod(uint16 action)
{
    switch (action)
    {
        case AI_GROUP_MOVETO:
        case AI_GROUP_MOVETO_GUID:
        case AI_GROUP_AVOID:
        case AI_GROUP_AVOID_GUID:
        case AI_GROUP_MOVE_RELATIVE_CURRENT_FACING:
        case AI_GROUP_TIER_TRANSITION_MOVETO:
        case AI_GROUP_TIER_TRANSITION_MOVETO_GUID:
        case AI_GROUP_MOVE_ON_PATH_GRAPH_TO_POINT:
        case AI_GROUP_MOVE_ON_PATH_GRAPH_TO_GUID:
            return ActionCancelOrRestartMethod::MovementPoint;
        case AI_GROUP_WANDER:
            return ActionCancelOrRestartMethod::MovementWander;
        case AI_GROUP_FOLLOW_GUID:
        case AI_GROUP_GUARD_GUID:
            return ActionCancelOrRestartMethod::MovementFollow;
        case AI_GROUP_PATROL_LINE:
            return ActionCancelOrRestartMethod::MovementLinearPath;
        case AI_GROUP_FOLLOW_PATH:
        case AI_GROUP_PATROL_CIRCLE:
        case AI_GROUP_SPLINE_PATH:
        case AI_GROUP_FLIGHT_PATH:
        case AI_GROUP_SPLINE_PATH_LOOP:
        case AI_GROUP_MOVETO_THEN_JUMP:
        case AI_GROUP_TIER_TRANSITION_FOLLOW_PATH:
        case AI_GROUP_MOVE_ON_PATH_GRAPH_MULTIPLE_POINTS:
            return ActionCancelOrRestartMethod::MovementPath;
        case AI_GROUP_JUMP_POINT:
        case AI_GROUP_JUMP_GUID:
            return ActionCancelOrRestartMethod::MovementJump;
        case AI_GROUP_FOLLOW_TAXI_PATH:
        case AI_GROUP_FOLLOW_TAXI_PATH_RELATIVE:
            return ActionCancelOrRestartMethod::MovementTaxiPath;
        case AI_GROUP_TURN_IN_PLACE_TIMED:
            return ActionCancelOrRestartMethod::MovementTurnInPlace;
        case AI_GROUP_CIRCLE_UNIT:
        case AI_GROUP_MOVE_CIRCLE_RELATIVE:
            return ActionCancelOrRestartMethod::MovementCircle;
        case AI_GROUP_EMOTE_STATE:
            return ActionCancelOrRestartMethod::MiscEmoteState;
        default:
            return ActionCancelOrRestartMethod::None;
    }
}

bool AIGroupScript::IsActionSetPaused(AIGroupActiveActionSet const& actionSet) const
{
    if (actionSet.SuspendTimer)
        return true;

    bool resumeAtHome = IsPausedForCombat(actionSet.Id) && IsResumable(actionSet.Id) && actionSet.CurrentAction < actionSet.Actions.size() &&
        IsCancelledOnCombatAndRestartedAtHome(actionSet.Actions[actionSet.CurrentAction].Type);

    if (m_group)
    {
        for (WorldObject* member : m_group->GetMembers(AIGroupUnit::AllUnits, AIGroupMemberType::Creature))
            if (IsCreatureAndExists(member))
                if ((member->ToCreature()->IsInCombat() && IsPausedForCombat(actionSet.Id)) ||
                    (member->ToCreature()->IsReturningHome() && (IsPausedUntilAllMembersAreDoneReturning(actionSet.Id) || resumeAtHome)))
                    return true;

        return false;
    }

    if (!me)
        return false;

    return (me->IsInCombat() && IsPausedForCombat(actionSet.Id)) ||
        (me->IsReturningHome() && (IsPausedUntilAllMembersAreDoneReturning(actionSet.Id) || resumeAtHome));
}

void AIGroupScript::UpdateActionSets(uint32 diff)
{
    for (AIGroupActiveActionSet& actionSet : mActionSets)
        if (actionSet.SuspendTimer)
            actionSet.SuspendTimer = actionSet.SuspendTimer > diff ? actionSet.SuspendTimer - diff : 0;

    if (mActionSets.empty())
    {
        SetCurrentRunningActionSet(0);
        return;
    }

    auto activeActionSet = std::max_element(mActionSets.begin(), mActionSets.end(), [this](AIGroupActiveActionSet const& left, AIGroupActiveActionSet const& right)
    {
        if (IsActionSetPaused(left))
            return !IsActionSetPaused(right);

        if (IsActionSetPaused(right))
            return false;

        return GetPriorityPercentForPriorityType(ActionSetPriorityType(GetActionSetPriority(left.Id))) <
            GetPriorityPercentForPriorityType(ActionSetPriorityType(GetActionSetPriority(right.Id)));
    });

    if (IsActionSetPaused(*activeActionSet))
    {
        SetCurrentRunningActionSet(0);
        return;
    }

    if (activeActionSet->ActionInterrupted)
        RestartNonImmediateActionsForReason(ActionsCancelOrRestartReason::Priority, activeActionSet->Id);

    SetCurrentRunningActionSet(activeActionSet->Id);

    enum class PauseReason
    {
        None,
        LeaveCombat,
        CombatStart,
        CombatStop,
        FinishCast
    };

    while (activeActionSet->CurrentAction < activeActionSet->Actions.size())
    {
        ActionSetActionHolder action = activeActionSet->Actions[activeActionSet->CurrentAction];

        if (activeActionSet->ActionStarted)
        {
            if (action.Type == AI_GROUP_PATROL_LINE)
            {
                ActionSetActionHolder& patrolAction = activeActionSet->Actions[activeActionSet->CurrentAction];
                if (patrolAction.PathStage != LinearPathStage::Wander)
                    return;

                if (patrolAction.WanderTimer > diff)
                {
                    patrolAction.WanderTimer -= diff;
                    return;
                }

                patrolAction.WanderTimer = 0;
                patrolAction.PathStage = activeActionSet->LastPathNode ? LinearPathStage::Back : LinearPathStage::Forth;
                activeActionSet->LastPathNode = 1;
                RestartLinearPathAtLastNode(*activeActionSet);
                continue;
            }

            PauseReason pauseReason = PauseReason::None;
            switch (action.Type)
            {
                case AI_GROUP_UNIT_LEAVE_COMBAT:
                    if (action.Extra2 == static_cast<uint8>(AIActionLeavecombatParam::ActionWaits))
                        pauseReason = PauseReason::LeaveCombat;
                    break;
                case AI_GROUP_IDLE_COMBAT_START:
                    pauseReason = PauseReason::CombatStart;
                    break;
                case AI_GROUP_IDLE_COMBAT_STOP:
                    pauseReason = PauseReason::CombatStop;
                    break;
                case AI_GROUP_UNIT_FINISH_CAST:
                    pauseReason = PauseReason::FinishCast;
                    break;
                default:
                    break;
            }

            if (pauseReason != PauseReason::None)
            {
                if (action.TimeA == 0 && action.TimeB == 0)
                {
                    auto shouldPause = [pauseReason](Creature const* creature)
                    {
                        switch (pauseReason)
                        {
                            case PauseReason::LeaveCombat:
                                return creature->IsReturningHome();
                            case PauseReason::CombatStart:
                                return !creature->IsInCombat();
                            case PauseReason::CombatStop:
                                // This will not work for summoned creatures, see CreatureAI::EnterEvadeMode. UNIT_STATE_EVADE is not applied, so IsInEvadeMode returns false
                                return creature->IsInCombat() || creature->IsEngaged() || creature->IsInEvadeMode();
                            case PauseReason::FinishCast:
                                return creature->HasUnitState(UNIT_STATE_CASTING);
                            default:
                                return false;
                        }
                    };

                    if (m_group)
                        for (WorldObject* member : m_group->GetMembers(AIGroupUnit::AllUnits, AIGroupMemberType::Creature))
                            if (IsCreatureAndExists(member))
                                if (shouldPause(member->ToCreature()))
                                    return;

                    if (me && shouldPause(me))
                        return;
                }
                else if (activeActionSet->ActionTimer > diff)
                {
                    activeActionSet->ActionTimer -= diff;
                    return;
                }

                activeActionSet->ActionTimer = 0;
                activeActionSet->ActionStarted = false;
                ++activeActionSet->CurrentAction;
                continue;
            }

            if (IsActionWaitable(action))
                return;

            if (CanActionBeInfinite(action.Type) && action.TimeA == 0)
                return;

            if (activeActionSet->ActionTimer > diff)
            {
                activeActionSet->ActionTimer -= diff;
                return;
            }

            if (action.Type == AI_GROUP_EMOTE_STATE)
                CancelEmoteState();

            if (ShouldStopMovementForAction(action.Type))
            {
                auto StopMovement = [actionType = action.Type](Creature* creature)
                {
                    MotionMaster* motionMaster = creature->GetMotionMaster();
                    switch (actionType)
                    {
                        case AI_GROUP_MOVETO_GUID:
                        case AI_GROUP_MOVE_RELATIVE_CURRENT_FACING:
                            motionMaster->Clear(MOTION_SLOT_ACTIVE);
                            creature->StopMoving();
                            break;
                        default:
                            break;
                    }

                    motionMaster->MoveIdle();
                };

                if (m_group)
                {
                    for (WorldObject* member : m_group->GetMembers(AIGroupUnit::AllUnits, AIGroupMemberType::Creature))
                        if (IsCreatureAndExists(member))
                            StopMovement(member->ToCreature());
                }
                else if (me)
                    StopMovement(me);
            }

            activeActionSet->ActionTimer = 0;
            activeActionSet->ActionStarted = false;
            ++activeActionSet->CurrentAction;
            continue;
        }

        if ((GetActionCancelOrRestartMethod(action.Type) == ActionCancelOrRestartMethod::MovementPath && !action.PathStartNode) ||
            (action.Type == AI_GROUP_PATROL_LINE && action.PathStage == LinearPathStage::Forth && !action.PathStartNode && !action.WanderTimer))
            activeActionSet->LastPathNode = 0;

        activeActionSet->ActionStarted = true;
        activeActionSet->ActionTimer = GetActionDuration(action);
        uint32 activeActionSetId = activeActionSet->Id;
        ObjectGuid invokerGuid = activeActionSet->InvokerGuid;
        bool actionFinished = ExecuteAction(action, invokerGuid);
        activeActionSet = std::find_if(mActionSets.begin(), mActionSets.end(), [activeActionSetId](AIGroupActiveActionSet const& actionSet)
        {
            return actionSet.Id == activeActionSetId;
        });
        if (activeActionSet == mActionSets.end())
        {
            SetCurrentRunningActionSet(0);
            return;
        }

        if (activeActionSet->CurrentAction >= activeActionSet->Actions.size())
        {
            mActionSets.erase(activeActionSet);
            SetCurrentRunningActionSet(0);
            return;
        }

        if (actionFinished ||
            (activeActionSet->ActionTimer == 0 && !CanActionBeInfinite(action.Type) && !IsActionWaitable(action)))
        {
            if (action.Type == AI_GROUP_EMOTE_STATE)
                CancelEmoteState();

            activeActionSet->ActionStarted = false;
            ++activeActionSet->CurrentAction;
        }

        if (activeActionSet->SuspendTimer)
            return;
    }

    FinishActionSet(*activeActionSet);
    mActionSets.erase(std::remove_if(mActionSets.begin(), mActionSets.end(), [](AIGroupActiveActionSet const& actionSet)
    {
        return actionSet.CurrentAction >= actionSet.Actions.size();
    }), mActionSets.end());

    uint32 currentActionSetId = 0;
    if (!mActionSets.empty())
    {
        auto nextActiveActionSet = std::max_element(mActionSets.begin(), mActionSets.end(), [this](AIGroupActiveActionSet const& left, AIGroupActiveActionSet const& right)
        {
            if (IsActionSetPaused(left))
                return !IsActionSetPaused(right);

            if (IsActionSetPaused(right))
                return false;

            return GetPriorityPercentForPriorityType(ActionSetPriorityType(GetActionSetPriority(left.Id))) <
                GetPriorityPercentForPriorityType(ActionSetPriorityType(GetActionSetPriority(right.Id)));
        });

        if (!IsActionSetPaused(*nextActiveActionSet))
            currentActionSetId = nextActiveActionSet->Id;
    }

    SetCurrentRunningActionSet(currentActionSetId);
}

void AIGroupScript::SetCurrentRunningActionSet(uint32 actionSetId)
{
    if (m_group)
        m_group->SetCurrentActionSet(actionSetId);

    if (me)
        me->currentRunningActionSet = actionSetId;
}

void AIGroupScript::AbortActionSet(uint32 actionSetId)
{
    auto actionSet = std::find_if(mActionSets.begin(), mActionSets.end(), [actionSetId](AIGroupActiveActionSet const& activeActionSet)
    {
        return activeActionSet.Id == actionSetId;
    });
    if (actionSet != mActionSets.end())
        actionSet->CurrentAction = actionSet->Actions.size();
}

void AIGroupScript::ReplaceActionTriggers()
{
    AIGroupTriggerList preservedTriggers;

    for (ActionTriggersHolder const& trigger : mTriggers)
    {
        if (trigger.Flags & Unremovable)
            preservedTriggers.push_back(trigger);
    }

    mTriggers = std::move(preservedTriggers);
    GetScript();
}

void AIGroupScript::ResetActionTriggers()
{
    AIGroupTriggerList currentTriggers = sAIGroupMgr->GetScript(me->GetCurrentTriggersId());
    mTriggers.erase(std::remove_if(mTriggers.begin(), mTriggers.end(), [&currentTriggers](ActionTriggersHolder const& holder)
    {
        if (!(holder.Flags & Unremovable))
            return false;

        return std::none_of(currentTriggers.begin(), currentTriggers.end(), [&holder](ActionTriggersHolder const& trigger)
        {
            return trigger.Id == holder.Id && trigger.Index == holder.Index;
        });
    }), mTriggers.end());

    for (ActionTriggersHolder& holder : mTriggers)
        holder.IsTriggerUsed = false;
}

WorldObject* AIGroupScript::GetBaseObject() const
{
    WorldObject* object = nullptr;

    if (me)
        object = me;
    else if (go)
        object = go;
    else if (m_group)
        if (Map* map = m_group->GetMap())
        {
            if (m_group->GetMainMemberType() == AIGroupMemberType::Creature)
                object = map->GetCreatureBySpawnId(m_group->GetMainMemberGuid());
            else
                object = map->GetGameObjectBySpawnId(m_group->GetMainMemberGuid());
        }

    return object;
}

bool AIGroupScript::IsUnitAndExists(WorldObject* object)
{
    return object && (object->GetTypeId() == TYPEID_UNIT || object->GetTypeId() == TYPEID_PLAYER);
}

bool AIGroupScript::IsPlayerAndExists(WorldObject* object)
{
    return object && object->GetTypeId() == TYPEID_PLAYER;
}

bool AIGroupScript::IsCreatureAndExists(WorldObject* object)
{
    return object && object->GetTypeId() == TYPEID_UNIT;
}

bool AIGroupScript::IsGameObjectAndExists(WorldObject* object)
{
    return object && object->GetTypeId() == TYPEID_GAMEOBJECT;
}

void AIGroupScript::GetWorldObjectsInDist(AIGroupObjectVector& objects, float distance) const
{
    WorldObject* object = GetBaseObject();
    if (!object)
        return;

    Trinity::AllWorldObjectsInRange checker(object, distance);
    Trinity::WorldObjectListSearcher<Trinity::AllWorldObjectsInRange> searcher(object, objects, checker);
    Cell::VisitAllObjects(object, searcher, distance);
}

void AIGroupScript::GetActionTargets(AIGroupObjectVector& targets, ActionSetActionHolder const& action, WorldObject* invoker /*= nullptr*/) const
{
    WorldObject* scriptTrigger = nullptr;
    if (invoker)
        scriptTrigger = invoker;

    WorldObject* baseObject = GetBaseObject();

    switch (AIGroupTargetType(action.TargetType))
    {
        case AIGROUP_TARGET_NONE:
            break;
        case AIGROUP_TARGET_SELF:
            if (baseObject)
                targets.push_back(baseObject);
            break;
        case AIGROUP_TARGET_ACTION_INVOKER:
            if (scriptTrigger)
                targets.push_back(scriptTrigger);
            break;
        case AIGROUP_TARGET_CREATURE_GUID:
        {
            if (!baseObject)
                break;

            if (Creature* creature = FindCreatureNear(baseObject, action.TargetParam1))
                targets.push_back(creature);
            break;
        }
        case AIGROUP_TARGET_CREATURE_DISTANCE:
        {
            AIGroupObjectVector units;
            GetWorldObjectsInDist(units, float(action.TargetParam2));

            for (WorldObject* unit : units)
            {
                if (!IsCreatureAndExists(unit))
                    continue;

                if (me && me->GetGUID() == unit->GetGUID())
                    continue;

                if (unit->ToCreature()->GetEntry() == action.TargetParam1)
                    targets.push_back(unit);

            }
            break;
        }
        case AIGROUP_TARGET_GAMEOBJECT_GUID:
        {
            if (!baseObject)
                break;

            if (GameObject* gameObject = FindGameObjectNear(baseObject, action.TargetParam1))
                targets.push_back(gameObject);
            break;
        }
        case AIGROUP_TARGET_GAMEOBJECT_DISTANCE:
        {
            AIGroupObjectVector units;
            GetWorldObjectsInDist(units, float(action.TargetParam2));

            for (WorldObject* unit : units)
            {
                if (!IsGameObjectAndExists(unit))
                    continue;

                if (go && go->GetGUID() == unit->GetGUID())
                    continue;

                if (unit->ToGameObject()->GetEntry() == action.TargetParam1)
                    targets.push_back(unit);
            }
            break;
        }
        case AIGROUP_TARGET_INVOKER_PARTY:
            if (scriptTrigger)
            {
                if (Player* player = scriptTrigger->ToPlayer())
                {
                    if (Group* group = player->GetGroup())
                    {
                        for (GroupReference* groupRef = group->GetFirstMember(); groupRef != nullptr; groupRef = groupRef->next())
                            if (Player* member = groupRef->GetSource())
                                if (member->IsInMap(player))
                                    targets.push_back(member);
                    }
                    // We still add the player to the list if there is no group. If we do
                    // this even if there is a group (thus the else-check), it will add the
                    // same player to the list twice. We don't want that to happen.
                    else
                        targets.push_back(scriptTrigger);
                }
            }
            break;
        case AIGROUP_TARGET_PLAYER_DISTANCE:
        {
            AIGroupObjectVector units;
            GetWorldObjectsInDist(units, float(action.TargetParam1));
            for (WorldObject* unit : units)
                if (IsPlayerAndExists(unit))
                    targets.push_back(unit);
            break;
        }
        case AIGROUP_TARGET_CLOSEST_CREATURE:
            if (baseObject)
                if (Creature* creature = baseObject->FindNearestCreature(action.TargetParam1, float(action.TargetParam2 ? action.TargetParam2 : 100), !action.TargetParam3))
                    targets.push_back(creature);
            break;
        case AIGROUP_TARGET_CLOSEST_GAMEOBJECT:
            if (baseObject)
                if (GameObject* gameObject = baseObject->FindNearestGameObject(action.TargetParam1, float(action.TargetParam2 ? action.TargetParam2 : 100)))
                    targets.push_back(gameObject);
            break;
        case AIGROUP_TARGET_CLOSEST_PLAYER:
            if (baseObject)
                if (Player* player = baseObject->SelectNearestPlayer(float(action.TargetParam1)))
                    targets.push_back(player);
            break;
        case AIGROUP_TARGET_OWNER_OR_SUMMONER:
        {
            if (me)
            {
                ObjectGuid charmerOrOwnerGuid = me->GetCharmerOrOwnerGUID();

                if (!charmerOrOwnerGuid)
                    if (TempSummon* tempSummon = me->ToTempSummon())
                        if (WorldObject* summoner = tempSummon->GetSummoner())
                            charmerOrOwnerGuid = summoner->GetGUID();

                if (!charmerOrOwnerGuid)
                    charmerOrOwnerGuid = me->GetCreatorGUID();

                if (WorldObject* owner = ObjectAccessor::GetWorldObject(*me, charmerOrOwnerGuid))
                    targets.push_back(owner);
            }
            else if (go)
            {
                if (Unit* owner = ObjectAccessor::GetUnit(*go, go->GetOwnerGUID()))
                    targets.push_back(owner);
            }
            break;
        }
        case AIGROUP_TARGET_THREAT_LIST:
        {
            if (me && me->CanHaveThreatList())
                for (auto* ref : me->GetThreatManager().GetUnsortedThreatList())
                    if (!action.TargetParam1 || me->IsWithinCombatRange(ref->GetVictim(), float(action.TargetParam1)))
                        targets.push_back(ref->GetVictim());
            break;
        }
        case AIGROUP_TARGET_CLOSEST_ENEMY:
        {
            if (me)
                if (Unit* selected = me->SelectNearestTarget(action.TargetParam1, action.TargetParam2 != 0))
                    targets.push_back(selected);
            break;
        }
        case AIGROUP_TARGET_CLOSEST_FRIENDLY:
        {
            if (!me)
                break;

            Unit* selected = nullptr;
            Trinity::AnyFriendlyUnitInObjectRangeCheck checker(me, me, action.TargetParam1, action.TargetParam2 != 0);
            Trinity::UnitLastSearcher<Trinity::AnyFriendlyUnitInObjectRangeCheck> searcher(me, selected, checker);
            Cell::VisitAllObjects(me, searcher, action.TargetParam1);
            if (selected)
                targets.push_back(selected);
            break;
        }
        case AIGROUP_TARGET_LOOT_RECIPIENTS:
        {
            if (me)
            {
                if (Group* lootGroup = me->GetLootRecipientGroup())
                {
                    for (GroupReference* it = lootGroup->GetFirstMember(); it != nullptr; it = it->next())
                        if (Player* recipient = it->GetSource())
                            if (recipient->IsInMap(me))
                                targets.push_back(recipient);
                }
                else
                {
                    if (Player* recipient = me->GetLootRecipient())
                        targets.push_back(recipient);
                }
            }
            break;
        }
        case AIGROUP_TARGET_VEHICLE_PASSENGER:
        {
            if (me && me->IsVehicle())
                for (std::pair<int8 const, VehicleSeat>& seat : me->GetVehicleKit()->Seats)
                    if (!action.TargetParam1 || action.TargetParam1 == uint32(seat.first) + 1)
                        if (Unit* unit = ObjectAccessor::GetUnit(*me, seat.second.Passenger.Guid))
                            targets.push_back(unit);
            break;
        }
        default:
            break;
    }
}

GameObject* AIGroupScript::FindGameObjectNear(WorldObject* searchObject, ObjectGuid::LowType guid) const
{
    auto bounds = searchObject->GetMap()->GetGameObjectBySpawnIdStore().equal_range(guid);
    if (bounds.first == bounds.second)
        return nullptr;

    return bounds.first->second;
}

Creature* AIGroupScript::FindCreatureNear(WorldObject* searchObject, ObjectGuid::LowType guid) const
{
    auto bounds = searchObject->GetMap()->GetCreatureBySpawnIdStore().equal_range(guid);
    if (bounds.first == bounds.second)
        return nullptr;

    auto creatureItr = std::find_if(bounds.first, bounds.second, [](Map::CreatureBySpawnIdContainer::value_type const& pair)
    {
        return pair.second->IsAlive();
    });

    return creatureItr != bounds.second ? creatureItr->second : bounds.first->second;
}

void AIGroupScript::CancelNonImmediateActionsForReason(ActionsCancelOrRestartReason reason)
{
    switch (reason)
    {
        case ActionsCancelOrRestartReason::EnterCombat:
            for (AIGroupActiveActionSet const& actionSet : mActionSets)
            {
                if (!IsPausedForCombat(actionSet.Id) ||
                    !actionSet.ActionStarted || actionSet.CurrentAction >= actionSet.Actions.size())
                    continue;

                switch (GetActionCancelOrRestartMethod(actionSet.Actions[actionSet.CurrentAction].Type))
                {
                    case ActionCancelOrRestartMethod::None:
                        break;
                    case ActionCancelOrRestartMethod::MovementPoint:
                    case ActionCancelOrRestartMethod::MovementWander:
                    case ActionCancelOrRestartMethod::MovementFollow:
                    case ActionCancelOrRestartMethod::MovementPath:
                    case ActionCancelOrRestartMethod::MovementLinearPath:
                    case ActionCancelOrRestartMethod::MovementJump:
                    case ActionCancelOrRestartMethod::MovementTaxiPath:
                    case ActionCancelOrRestartMethod::MovementTurnInPlace:
                    case ActionCancelOrRestartMethod::MovementCircle:
                        CancelCreatureMovement();
                        break;
                    case ActionCancelOrRestartMethod::MiscEmoteState:
                        CancelEmoteState();
                        break;
                }
            }
            break;
        case ActionsCancelOrRestartReason::Priority:
            for (AIGroupActiveActionSet& actionSet : mActionSets)
            {
                if (!actionSet.ActionStarted || actionSet.CurrentAction >= actionSet.Actions.size())
                    continue;

                switch (GetActionCancelOrRestartMethod(actionSet.Actions[actionSet.CurrentAction].Type))
                {
                    case ActionCancelOrRestartMethod::None:
                        break;
                    case ActionCancelOrRestartMethod::MovementPoint:
                    case ActionCancelOrRestartMethod::MovementWander:
                    case ActionCancelOrRestartMethod::MovementFollow:
                    case ActionCancelOrRestartMethod::MovementPath:
                    case ActionCancelOrRestartMethod::MovementLinearPath:
                    case ActionCancelOrRestartMethod::MovementJump:
                    case ActionCancelOrRestartMethod::MovementTaxiPath:
                    case ActionCancelOrRestartMethod::MovementTurnInPlace:
                    case ActionCancelOrRestartMethod::MovementCircle:
                        CancelCreatureMovement();
                        break;
                    case ActionCancelOrRestartMethod::MiscEmoteState:
                        CancelEmoteState();
                        break;
                }
            }
            break;
        default:
            break;
    }
}

void AIGroupScript::RestartNonImmediateActionsForReason(ActionsCancelOrRestartReason reason, uint32 actionSetId)
{
    for (AIGroupActiveActionSet& actionSet : mActionSets)
    {
        if (actionSetId && actionSet.Id != actionSetId)
            continue;

        switch (reason)
        {
            case ActionsCancelOrRestartReason::CombatReturn:
                if (!IsPausedForCombat(actionSet.Id))
                    continue;
                break;
            case ActionsCancelOrRestartReason::Priority:
            {
                bool const interruptedActionIsCurrent = actionSet.ActionInterrupted && actionSet.InterruptedAction == actionSet.CurrentAction;
                actionSet.ActionInterrupted = false;
                if (!interruptedActionIsCurrent || !actionSet.ActionStarted || actionSet.CurrentAction >= actionSet.Actions.size())
                    continue;
                break;
            }
            case ActionsCancelOrRestartReason::None:
            default:
                break;
        }

        if (!IsResumable(actionSet.Id) || actionSet.CurrentAction >= actionSet.Actions.size())
            continue;

        ActionSetActionHolder const& action = actionSet.Actions[actionSet.CurrentAction];
        switch (action.Type)
        {
            case AI_GROUP_FOLLOW_PATH:
            case AI_GROUP_PATROL_CIRCLE:
            case AI_GROUP_SPLINE_PATH:
            case AI_GROUP_FLIGHT_PATH:
            case AI_GROUP_SPLINE_PATH_LOOP:
            case AI_GROUP_MOVETO_THEN_JUMP:
            case AI_GROUP_TIER_TRANSITION_FOLLOW_PATH:
            case AI_GROUP_MOVE_ON_PATH_GRAPH_MULTIPLE_POINTS:
                RestartPathAtLastNode(actionSet);
                break;
            case AI_GROUP_PATROL_LINE:
                RestartLinearPathAtLastNode(actionSet);
                break;
            case AI_GROUP_MOVETO:
            case AI_GROUP_MOVETO_GUID:
            case AI_GROUP_AVOID:
            case AI_GROUP_AVOID_GUID:
            case AI_GROUP_MOVE_RELATIVE_CURRENT_FACING:
            case AI_GROUP_TIER_TRANSITION_MOVETO:
            case AI_GROUP_TIER_TRANSITION_MOVETO_GUID:
            case AI_GROUP_MOVE_ON_PATH_GRAPH_TO_POINT:
            case AI_GROUP_MOVE_ON_PATH_GRAPH_TO_GUID:
            case AI_GROUP_WANDER:
            case AI_GROUP_FOLLOW_GUID:
            case AI_GROUP_GUARD_GUID:
            case AI_GROUP_JUMP_POINT:
            case AI_GROUP_JUMP_GUID:
            case AI_GROUP_FOLLOW_TAXI_PATH:
            case AI_GROUP_FOLLOW_TAXI_PATH_RELATIVE:
            case AI_GROUP_TURN_IN_PLACE_TIMED:
            case AI_GROUP_CIRCLE_UNIT:
            case AI_GROUP_MOVE_CIRCLE_RELATIVE:
            case AI_GROUP_EMOTE_STATE:
                actionSet.ActionStarted = false;
                actionSet.ActionTimer = 0;
                break;
            default:
                continue;
        }

        actionSet.ActionInterrupted = false;
    }
}

void AIGroupScript::RestartPathAtLastNode(AIGroupActiveActionSet& actionSet)
{
    if (actionSet.CurrentAction >= actionSet.Actions.size() ||
        GetActionCancelOrRestartMethod(actionSet.Actions[actionSet.CurrentAction].Type) != ActionCancelOrRestartMethod::MovementPath)
        return;

    ActionSetActionHolder& action = actionSet.Actions[actionSet.CurrentAction];
    action.RestartPath.reset();
    action.PathStartNode = 0;

    if (actionSet.LastPathNode)
    {
        WaypointPath const* path = sWaypointMgr->GetPath(action.Path);
        uint32 nextPathNode = actionSet.LastPathNode;
        if (path && nextPathNode < path->nodes.size())
        {
            action.RestartPath = std::make_shared<WaypointPath>(*path);
            action.RestartPath->nodes.erase(action.RestartPath->nodes.begin(), action.RestartPath->nodes.begin() + nextPathNode);
            action.PathStartNode = nextPathNode;
        }
    }

    actionSet.ActionStarted = false;
    actionSet.ActionTimer = 0;
}

void AIGroupScript::RestartLinearPathAtLastNode(AIGroupActiveActionSet& actionSet)
{
    if (actionSet.CurrentAction >= actionSet.Actions.size() ||
        GetActionCancelOrRestartMethod(actionSet.Actions[actionSet.CurrentAction].Type) != ActionCancelOrRestartMethod::MovementLinearPath)
        return;

    ActionSetActionHolder& action = actionSet.Actions[actionSet.CurrentAction];
    if (action.RestartPath)
        action.PreviousRestartPath = std::move(action.RestartPath);
    action.PathStartNode = 0;

    if (action.PathStage != LinearPathStage::Wander)
    {
        WaypointPath const* path = sWaypointMgr->GetPath(action.Path);
        if (path && !path->nodes.empty())
        {
            action.RestartPath = std::make_shared<WaypointPath>(*path);
            if (action.PathStage == LinearPathStage::Back)
                std::reverse(action.RestartPath->nodes.begin(), action.RestartPath->nodes.end());

            uint32 nextPathNode = actionSet.LastPathNode;
            if (nextPathNode < action.RestartPath->nodes.size())
            {
                action.RestartPath->nodes.erase(action.RestartPath->nodes.begin(), action.RestartPath->nodes.begin() + nextPathNode);
                action.PathStartNode = nextPathNode;
            }
            else
                action.RestartPath.reset();
        }
    }

    actionSet.ActionStarted = false;
    actionSet.ActionTimer = 0;
}

void AIGroupScript::NotifyTriggers(ActionTriggers trigger, WorldObject* object, uint32 triggerParam1, uint32 triggerParam2)
{
    for (ActionTriggersHolder& holder : mTriggers)
    {
        ActionTriggers triggerType = ActionTriggers(holder.TriggerId);
        if (triggerType == trigger)
            TryPerformActionSet(holder, object, triggerParam1, triggerParam2);
    }
}

void AIGroupScript::TryPerformActionSet(ActionTriggersHolder& holder, WorldObject* object, uint32 triggerParam1, uint32 /*triggerParam2*/)
{
    if (!holder.IsTriggerActive || ((holder.Flags & NotRepeatable) && holder.IsTriggerUsed))
        return;

    bool shouldPerformActionSet = false;

    switch (holder.TriggerId)
    {
        case OnHealthRange:
            if (me && me->IsEngaged() && me->GetMaxHealth())
            {
                uint32 healthPercent = uint32(me->GetHealthPct());
                if (healthPercent >= holder.TriggerParam1 && healthPercent <= holder.TriggerParam2)
                {
                    shouldPerformActionSet = true;
                    RecalcTimer(holder);
                }
            }
            break;
        case OnEnergyRange:
            if (me && me->IsEngaged() && me->GetMaxPower(POWER_MANA))
            {
                uint32 manaPercent = uint32(me->GetPowerPct(POWER_MANA));
                if (manaPercent >= holder.TriggerParam1 && manaPercent <= holder.TriggerParam2)
                {
                    shouldPerformActionSet = true;
                    RecalcTimer(holder);
                }
            }
            break;
        case OnHealthRangeRandom:
            if (me && me->IsEngaged() && me->GetMaxHealth())
            {
                uint32 healthPercent = uint32(me->GetHealthPct());
                if ((!holder.HealthRangeMin || healthPercent >= *holder.HealthRangeMin) &&
                    (!holder.HealthRangeMax || healthPercent <= *holder.HealthRangeMax))
                {
                    shouldPerformActionSet = true;
                    RandomizeHealthRange(holder);
                    RecalcTimer(holder);
                }
            }
            break;
        case OnEnergyRangeRandom:
            if (me && me->IsEngaged() && me->GetMaxPower(POWER_MANA))
            {
                uint32 manaPercent = uint32(me->GetPowerPct(POWER_MANA));
                if ((!holder.EnergyRangeMin || manaPercent >= *holder.EnergyRangeMin) &&
                    (!holder.EnergyRangeMax || manaPercent <= *holder.EnergyRangeMax))
                {
                    shouldPerformActionSet = true;
                    RandomizeEnergyRange(holder);
                    RecalcTimer(holder);
                }
            }
            break;
        case OnEnterCombat:
        case OnLeaveCombat:
        case OnDeath:
        case OnSpawn:
        case OnCombatReturn:
        case OnDespawn:
            shouldPerformActionSet = true;
            break;
        case OnSpell:
        case OnEmote:
        case OnCombatTrigger:
        case OnSpellCast:
        case OnGeneralTrigger:
        case OnSpellFailed:
        case OnSpellStart:
        case OnAuraApplied:
        case OnAuraRemoved:
        case OnQuestAccept:
        case OnQuestReward:
            if (triggerParam1 == holder.TriggerParam1)
            {
                shouldPerformActionSet = true;
                RecalcTimer(holder);
            }
            break;
        case OnKill:
        case OnCharmBreak:
            shouldPerformActionSet = true;
            RecalcTimer(holder);
            break;
        default:
            break;
    }

    if (!shouldPerformActionSet || !roll_chance_i(holder.Chance))
        return;

    if (holder.Flags & NotRepeatable)
        holder.IsTriggerUsed = true;

    PerformActionSet(holder.ActionSetId, object ? object->GetGUID() : ObjectGuid::Empty,
        holder.TriggerId == OnCombatTrigger || holder.TriggerId == OnGeneralTrigger, holder.TriggerId == OnDeath);
}

void AIGroupScript::RecalcTimer(ActionTriggersHolder& holder)
{
    holder.RepeatTimer = urand(holder.RepeatMin, holder.RepeatMax);
    holder.IsTriggerActive = holder.RepeatTimer ? false : true;
}

void AIGroupScript::RandomizeHealthRange(ActionTriggersHolder& holder)
{
    holder.HealthRangeMin = urand(holder.TriggerParam1, holder.TriggerParam2);
    holder.HealthRangeMax = urand(holder.TriggerParam1, holder.TriggerParam2);
    if (*holder.HealthRangeMin > *holder.HealthRangeMax)
        std::swap(holder.HealthRangeMin, holder.HealthRangeMax);
}

void AIGroupScript::RandomizeEnergyRange(ActionTriggersHolder& holder)
{
    holder.EnergyRangeMin = urand(holder.TriggerParam1, holder.TriggerParam2);
    holder.EnergyRangeMax = urand(holder.TriggerParam1, holder.TriggerParam2);
    if (*holder.EnergyRangeMin > *holder.EnergyRangeMax)
        std::swap(holder.EnergyRangeMin, holder.EnergyRangeMax);
}

void AIGroupScript::UpdateTimer(ActionTriggersHolder& holder, uint32 const diff)
{
    if ((holder.Flags & NotRepeatable) && holder.IsTriggerUsed)
        return;

    if (holder.RepeatTimer < diff)
        holder.IsTriggerActive = true;
    else
        holder.RepeatTimer -= diff;

    switch (holder.TriggerId)
    {
        case OnHealthRange:
        case OnEnergyRange:
        case OnHealthRangeRandom:
        case OnEnergyRangeRandom:
            TryPerformActionSet(holder);
            break;
        default:
            break;
    }
}

void AIGroupScript::OnUpdate(uint32 const diff)
{
    for (ActionTriggersHolder& holder : mTriggers)
        UpdateTimer(holder, diff);

    UpdateActionSets(diff);
}

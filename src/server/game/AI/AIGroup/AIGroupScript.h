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

#ifndef TRINITYCORE_AI_GROUP_SCRIPT_H
#define TRINITYCORE_AI_GROUP_SCRIPT_H

#include "AIGroupMgr.h"
#include "Creature.h"
#include "Object.h"

class Creature;
class AIGroup;

enum class ActionCancelOrRestartMethod : uint8
{
    None                        = 0,
    MovementPoint               = 1,
    MovementWander              = 2,
    MovementFollow              = 3,
    MovementPath                = 4,
    MovementJump                = 5,
    MovementTaxiPath            = 6,
    MovementTurnInPlace         = 7,
    MovementCircle              = 8,
    MovementLinearPath          = 9,
    MiscEmoteState              = 10
};

enum class ActionsCancelOrRestartReason : uint8
{
    None                        = 0,
    EnterCombat                 = 1,
    CombatReturn                = 2,
    Priority                    = 3
};

class TC_GAME_API AIGroupScript
{
    public:
        AIGroupScript();
        ~AIGroupScript();

        void OnInitialize(WorldObject* object);
        void OnInitialize(AIGroup* group);
        void SetActor(WorldObject* object);
        void GetScript();
        void FillScript(AIGroupTriggerList triggerList);
        static void RecalcTimer(ActionTriggersHolder& holder);
        void UpdateTimer(ActionTriggersHolder& holder, uint32 const diff);
        void OnUpdate(const uint32 diff);
        void MovementInform(uint32 type, uint32 id);
        void CancelNonImmediateActionsForReason(ActionsCancelOrRestartReason reason);
        void RestartNonImmediateActionsForReason(ActionsCancelOrRestartReason reason, uint32 actionSetId = 0);
        void PerformActionSet(uint32 actionSetId, ObjectGuid invokerGuid = ObjectGuid::Empty, bool triggerActions = false, bool allowWhileDead = false);
        void PerformRandomActionSet(uint32 randomActionSetId, ObjectGuid invokerGuid = ObjectGuid::Empty);
        void TerminateActionSets();
        AIGroupActiveActionSetList const& GetActiveActionSets() const { return mActionSets; }
        void ReplaceActionTriggers();
        void ResetActionTriggers();
        void TryPerformActionSet(ActionTriggersHolder& holder, WorldObject* object = nullptr, uint32 triggerParam1 = 0, uint32 triggerParam2 = 0);
        void NotifyTriggers(ActionTriggers holder, WorldObject* object = nullptr, uint32 triggerParam1 = 0, uint32 triggerParam2 = 0);
        void OnActionTriggered(uint32 action, WorldObject const* user, uint32 actionParam1 = 0, uint32 actionParam2 = 0);

        void GetActionTargets(AIGroupObjectVector& targets, ActionSetActionHolder const& action, WorldObject* invoker = nullptr) const;
        GameObject* FindGameObjectNear(WorldObject* searchObject, ObjectGuid::LowType guid) const;
        Creature* FindCreatureNear(WorldObject* searchObject, ObjectGuid::LowType guid) const;

        WorldObject* GetBaseObject() const;
        static bool IsUnitAndExists(WorldObject* object);
        static bool IsPlayerAndExists(WorldObject* object);
        static bool IsCreatureAndExists(WorldObject* object);
        static bool IsGameObjectAndExists(WorldObject* object);
        void GetWorldObjectsInDist(AIGroupObjectVector& objects, float distance) const;

    private:
        void UpdateActionSets(uint32 diff);
        void SetCurrentRunningActionSet(uint32 actionSetId);
        void RestartPathAtLastNode(AIGroupActiveActionSet& actionSet);
        void RestartLinearPathAtLastNode(AIGroupActiveActionSet& actionSet);
        void RandomizeHealthRange(ActionTriggersHolder& holder);
        void RandomizeEnergyRange(ActionTriggersHolder& holder);
        bool ExecuteAction(ActionSetActionHolder const& action, ObjectGuid const& invokerGuid);
        bool ExecuteActionForActor(ActionSetActionHolder const& action, ObjectGuid const& invokerGuid);
        void FinishActionSet(AIGroupActiveActionSet& actionSet);
        void AbortActionSet(uint32 actionSetId);
        bool CanActionBeInfinite(uint16 action);
        bool ShouldStopMovementForAction(uint16 action);
        bool IsActionWaitable(ActionSetActionHolder const& action);
        bool IsActionGroupWide(uint16 action);
        bool IsCancelledOnCombatAndRestartedAtHome(uint16 action) const;
        static ActionCancelOrRestartMethod GetActionCancelOrRestartMethod(uint16 action);
        bool IsActionSetPaused(AIGroupActiveActionSet const& actionSet) const;

        bool IsLooping(uint32 actionSetId) const
        {
            return sAIGroupMgr->GetActionSetFlags(actionSetId) & uint32(ActionSetFlags::Looping);
        }

        bool IsResumable(uint32 actionSetId) const
        {
            return sAIGroupMgr->GetActionSetFlags(actionSetId) & uint32(ActionSetFlags::Resumable);
        }

        bool IsPausedForCombat(uint32 actionSetId) const
        {
            return sAIGroupMgr->GetActionSetFlags(actionSetId) & uint32(ActionSetFlags::PauseForCombat);
        }

        bool IsPausedUntilAllMembersAreDoneReturning(uint32 actionSetId) const
        {
            return sAIGroupMgr->GetActionSetFlags(actionSetId) & uint32(ActionSetFlags::PauseUntilAllMembersAreDoneReturning);
        }

        bool IsAllowsAllActionsWhileDead(uint32 actionSetId) const
        {
            return sAIGroupMgr->GetActionSetFlags(actionSetId) & uint32(ActionSetFlags::AllowAllActionsWhileDead);
        }

        uint8 GetActionSetPriority(uint32 actionSetId) const;
        uint8 GetPriorityPercentForPriorityType(ActionSetPriorityType type) const;

        uint32 GetActionDuration(ActionSetActionHolder const& action) const;
        float GetStringIdSearchRadius(ActionSetActionHolder const& action) const;

        void CancelEmoteState();
        void CancelCreatureMovement();

        AIGroupTriggerList mTriggers;
        AIGroupObjectTriggerList mObjectTriggers;
        AIGroupActiveActionSetList mActionSets;

        Creature* me;
        GameObject* go;
        AIGroup* m_group;
};

#endif

* [TO-DO List](#to-do-list)

--------------

* [What is... Action Triggers](#what-is-action-triggers)
* [What is... Object Triggers](#what-is-object-triggers)
* [What is... Action Set](#what-is-action-set)
* [What is... AI Group Members](#what-is-ai-group-members)
* [What is... Spawn Event List](#what-is-spawn-event-list)

--------------

* [Creating a New Action Trigger](#creating-a-new-action-trigger)
* [Creating a New Object Trigger](#creating-a-new-object-trigger)
* [Creating a New Action](#creating-a-new-action)
* [Creating a New Custom Target](#creating-a-new-custom-target)

--------------

* [Actions, Fields](#actions-fields)

--------------

## TO-DO List

* 'debug named point' command. It should spawn visible only to GM creatures on every named point within a given radius(by default 100)

## What is... Action Triggers

Action triggers is the base of AIGroup script, it is linked to creature using `TriggersId` in `creature_template` database table. Triggers are configured in the `action_triggers` database table and can respond to events such as spawning, entering combat, being hit by a spell, or reaching a health range. Each trigger links to an action set and can optionally filter on trigger parameters or control its chance and repeat behavior. When its condition is met, the AIGroup runs the linked action set.

An accompanying `action_triggers_properties` table is used solely to store action trigger names. When populated, currently active action triggers can be displayed using the `.npc_info` command.

## What is... Object Triggers

Object triggers are the base of the AIGroup script for game objects, and they are linked to a game object using `TriggersId` in the `gameobject_template` database table. Triggers are configured in the `object_triggers` database table and can respond to game object actions triggered by other scripts, specific events, or spells. When a game object action is received, the AIGroup runs the linked action set.

An accompanying `object_triggers_properties` table is used solely to store object trigger names.

## What is... Action Set

An action set is an ordered sequence of AI actions stored in the `action_set` table. Rows with the same `Id` belong to the same action set; `Index` determines the execution order. Each row defines one action and may contain target, location, movement, timing, and extra parameters. When an action is performed, those parameters control the affected units or objects and how the action behaves.

Action sets are named and configured through `action_set_properties`. This table assigns the action set a name, priority, and supported flags. A trigger or another script starts an action set by its `Id`; the AIGroup executes actions in order and starts the next action only after the current action has finished, as determined by its timing or movement completion. The action set may optionally loop, resume after interruption, pause in combat or until members return home, or continue to execute while the creature is dead.

The `random_action_set` table groups action sets into chance-based choices. Rows with the same `Id` are candidates in one random action set; each row's `Probability` is its relative selection chance, and `ActionSetId` identifies the action set to run if selected. Use the `AI_GROUP_RANDOM_ACTION_SET` action, with `Extra2` set to the random action set's `Id`, to choose and start one candidate at random.

Common fields in `action_set` include:

* `Id`: Identifies the action set.
* `Index`: Defines the action's position in the set.
* `Type`: Selects the AI action to execute.
* `Unit`: Selects all units, a random unit, or a specific member of the AI group.
* `Point`, `Path`, `TimeA`, `TimeB`, `MoveSpeed`, `StringId`, and the `LinearPath`, `CircularPath`, and `FlightPath` fields: Supply action-specific location, timing, movement, or string-identifier data.
* `Extra0` through `Extra4`: Supply additional numeric parameters whose meaning depends on `Type`.
* `Flags`: Configure behavior specific to the individual action.
* `TargetType` and `TargetParam1` through `TargetParam4`: Define a custom target for the action.
* `Comment`: Describes or identifies the row.

For the available actions and the fields used by each one, see [Actions, Fields](#actions-fields).

## What is... AI Group Members

The `ai_group_members` table associates creature and game object spawns with an AI group anchored by a main creature spawn (`MainMemberGUID`). Each row identifies a member by `MemberGUID` and `MemberType`, then assigns it an `AIGroupUnit` slot. Add one row for each member; rows with the same `MainMemberGUID` form the same group. In an action set, the `Unit` field can be used to force a member with the specified `AIGroupUnit` to perform an action.

## What is... Spawn Event List

The `spawn_event_list` table is used to assign specific event types to a specific `AIGroup`. Currently, only the `Spawn` event is available. Once configured, the group executes a specified action set on spawn.

--------------

## Creating a New Action Trigger

To create a new action trigger, follow these steps:

1. Add a new action trigger starting with 'On' to the `ActionTriggers` enum, placing it at the end of the enum (e.g., `OnQuestTaken`).
2. If your trigger is not repeatable, add it to `IsTriggerNotRepeatable`.
3. Add your trigger to `IsTriggerAllowed`.
4. Add your trigger to `AIGroupMgr::StaticActionTriggerTypeData`. The first parameter is the name of your trigger. If your trigger uses TriggerParam1, set the second parameter to 'true', otherwise 'false'. If your trigger uses TriggerParam2, set the third parameter to 'true', otherwise 'false'.
5. Add the appropriate callback in `AIGroup.cpp` and call `GetScript()->NotifyTriggers(...)`.
6. Implement trigger behavior in `AIGroupScript::TryPerformActionSet`.
7. If parameters need validation, add the checks to the `AIGroupMgr::LoadActionTriggersFromDB`.

## Creating a New Object Trigger

To create a new object trigger, follow these steps:

1. Add a new object trigger to the `GameObjectActions` enum, placing it at the end of the enum (e.g., `QuestAccept`).
2. Add your trigger to `IsGameObjectActionTriggered`.
3. Add your trigger to `GameObject::ActivateObject`.
4. Add your trigger to `AIGroupMgr::StaticObjectActionTriggerTypeData`. The first parameter is the name of your trigger. If your trigger uses ActionParam1, set the second parameter to 'true', otherwise 'false'. If your trigger uses ActionParam2, set the third parameter to 'true', otherwise 'false'.
5. Add `ActivateObject(GameObjectActions::...)` in the place where your trigger should be called.
6. If parameters need validation, add the checks to the `AIGroupMgr::LoadObjectTriggersFromDB`.

## Creating a New Action

To create a new action, follow these steps:

1. Add a new action to the `AI_GROUP_ACTION` enum using the last available AI_GROUP_CU_ slot (retain the CU_ prefix). Follow the standard naming conventions:
   - Unit-specific actions: Add the `UNIT_` prefix (e.g., `AI_GROUP_CU_UNIT_DISPLAYID`).
   - Object-specific actions: Add the `OBJECT_` prefix (e.g., `AI_GROUP_CU_OBJECT_DISPLAYID`).
   - Groupwide or main actor actions: Do not add a `UNIT_` or `OBJECT_` prefix (e.g., `AI_GROUP_CU_DISPLAYID`).
2. Add a short description explaining what your action does:
   - Unit actions: Mention that it applies to units (e.g. `Change display for unit(s)`).
   - Object actions: Mention that it applies to objects (e.g. `Change display for object(s)`).
   - Groupwide or main actor actions: Do not include a target mention (e.g. `Change display`).
3. Add your action to `AIGroupMgr::GetObjectTypeMask`. If the action is used by units only, specify `ObjectTypeMaskUnit`; if by objects only, specify `ObjectTypeMaskObject`; if by both units and objects, specify `ObjectTypeMaskAll`. This is needed for runtime validation to prevent game objects from executing unit-only actions and units from executing object-only actions.<br>
**IMPORTANT:** Skipping this step will cause AIGroup to throw an error during action execution, as executing an action without a type mask or with the wrong type mask may lead to unexpected behavior or crashes.
4. Add your action to the end of `AIGroupMgr::StaticActionSetTypeData` and specify which parameters it uses. The full list of parameters is specified in the `ActionTypeField` enum. This is required to throw an error if fields unused by the action are populated.<br>
**IMPORTANT:** If your action uses no fields, it requires an empty row, like the one below:

```cpp
    { "AI_GROUP_FALL_TO_THE_GROUND", {  } },
```

5. If needed, validate `extra` parameters in `IsActionTypeValid`. All other parameters are validated automatically and do not require any changes.<br>
**IMPORTANT:** If your `extra` parameter uses an integer, always use `IsIntegerDouble` or `IsNonNegativeInteger` or `IsPositiveInteger`.
6. Implement the action behavior in `AIGroupScript::ExecuteActionForActor`. If your action uses the `StringId` field, ensure you also add your action to the section where `StringId` target selection is handled. Additionally, add your action to `AIGroupScript::GetStringIdSearchRadius`.<br>
**IMPORTANT:** By default, the action targets both creatures and game objects with the specified `StringId` within a 100-yard range.

## Creating a New Custom Target

To create a new custom target, follow these steps:

1. Add a new custom target to the `AIGroupTargetType` enum.
2. Add your target to `AIGroupMgr::StaticTargetTypeData`. The first field is the name of your target, and all other fields are target parameters. Set each unused parameter field to `false` and each used one to `true`.
3. If parameters need validation, add the checks to `AIGroupMgr::IsTargetTypeValid`.
4. Implement your target in `AIGroupScript::GetActionTargets`.

## Actions, Fields

* **0 - AI_GROUP_SPAWN - (Spawn)**

**Description:**

`TimeA`

`Extra2`: Creature Display Info Index (0 = random)

* **1 - AI_GROUP_IDLE - (Idle)**

**Description:** Group waits for a specified time. The next action is executed only after the timer expires.

`TimeA`

Minimum wait time (in milliseconds).

`TimeB`

Maximum wait time (in milliseconds).

* **2 - AI_GROUP_MOVETO - (Move within distance of a point)**

**Description:** Group members move within a specified distance of a named point.

`Point`

`MoveSpeed`

`StringId`

`Extra0`: Named Point Search Dist

`Extra1`: Approach Dist(yds)

`Extra2`: (Spell Script) Position Script

`Extra3`: Speed Multiplier

* **3 - AI_GROUP_TELEPORT - (Teleport to a point in the world)**

**Description:** Group members teleport to a named point.

`Point`

`StringId`

`Extra0`: StringID Search Radius

* **4 - AI_GROUP_WANDER - (Wander)**

**Description:** Group members start wandering.

`Point`

`TimeA`

`StringId`

`Extra0`: StringID Search Radius

`Extra1`: wander radius

`Extra2`: (Wander)

* **5 - AI_GROUP_ATTACK_ALL - (Attack all players within a given radius)**

**Description:** Group members attack all players within a given radius.

`Extra0`: Attack Radius

* **7 - AI_GROUP_FOLLOW_GUID - (Follow a unit)**

**Description:** Group members follow a unit.

`TimeA`

`StringId`

`Extra0`: StringID Search Radius

`Extra1`: Close Enough Dist

* **8 - AI_GROUP_FOLLOW_PATH - (Follow a path)**

**Description:** Group members follow a linear path.

`Path`

`MoveSpeed`

`LinearPath`

`Extra3`: Speed Multiplier

* **9 - AI_GROUP_PATROL_LINE - (Patrol back and forth along a path)**

**Description:** Group members move back and forth along a linear path.

`Path`

`TimeA`

`MoveSpeed`

`LinearPath`

`Extra0`: Min Time at Ends (secs)

Wander duration if wandering is enabled, otherwise idle pause.

`Extra1`: Max Time at Ends (secs)

Wander duration if wandering is enabled, otherwise idle pause.

`Extra2`: (Wander) Wander at Ends (optional)

AI_WANDER_FACING

`Extra3`: Speed Multiplier

`Extra4`: Wander at end Radius (optional)

Enables wandering instead of idling.

* **10 - AI_GROUP_PATROL_CIRCLE - (Patrol in a circular path)**

**Description:** Group members follow a circular path.

`Path`

`TimeA`

`MoveSpeed`

`CircularPath`

`Extra3`: Speed Multiplier

* **11 - AI_GROUP_GUARD_GUID - (Guard a unit)**

**Description:** Group members follow a unit.

`TimeA`

`StringId`

`Extra0`: StringID Search Radius

`Extra1`: Guard Dist

`Extra3`: Angle : in degrees (0 = random)

* **13 - AI_GROUP_SET_FORMATION - (Set a specific formation and spread)**

**Description:** Sets the formation and spread for group members.

`Extra0`: Num Columns (Marching only)

`Extra1`: Spread / Spacing

`Extra2`: (Options (((#47)))) Options

`Extra4`: (Formation) Formation

* **15 - AI_GROUP_UNIT_SAY - (Unit(s) say something)**

**Description:** The specified unit sends a text using the say chat type.

`Unit`

`Extra0`

`Extra2`: (Text)

`Extra4`: 1 = ignore invisibility

* **16 - AI_GROUP_UNIT_CAST - (Unit(s) cast a spell)**

**Description:** The specified unit casts a spell.

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: (Spell)

* **17 - AI_GROUP_UNIT_ACTIVATE_OBJECT - (Unit(s) activate a game object)**

**Description:** The specified unit activates a game object using GameObjectActions.

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: (Game Object Action)

`Extra4`: +1 (to abort actionset if it fails)

* **18 - AI_GROUP_GENERATE_EVENT - (Generate an event)**

**Description:** Group sends a GameEvent.

`Extra2`: (Event)

* **19 - AI_GROUP_DESPAWN - (Despawn)**

**Description:** Group members despawn. Creature action only; for game objects, use GameObjectActions::Despawn (15).

*No parameters*

* **20 - AI_GROUP_SET_RADIUS_OBSOLETE - (Unit(s) start a conversation (public unless target is a player))**

**! DO NOT USE ON 3.3.5**

`Unit`

`Extra2`: (Conversation) Conversation ID

* **21 - AI_GROUP_SET_FACTION_OBSOLETE - (Unit(s) cancel a conversation (public unless target is a player))**

**! DO NOT USE ON 3.3.5**

`Unit`

`Extra2`: (Conversation) Conversation ID

* **22 - AI_GROUP_UNIT_SET_FACING - (Unit(s) face a particular angle)**

**Description:** The specified unit changes orientation.

`Unit`

`Extra2`: world angle (degs)

* **23 - AI_GROUP_UNIT_FACE_GUID - (Unit(s) face a unit or game object or point)**

**Description:** The specified unit changes orientation toward a unit or game object.

`Unit`

`StringId`

`Extra0`: StringID Search Radius

* **24 - AI_GROUP_UNIT_EMOTE - (Emote State - Set and Forget (formerly perform an emote))**

**Description:** The specified unit plays an emote.

`Unit`

`Extra2`: (Emote)

* **25 - AI_GROUP_MOVETO_GUID - (Move within distance of a unit or game object)**

**Description:** Group members move within a specified distance of a unit or game object.

`TimeA`

`MoveSpeed`

`StringId`

`Extra0`: StringID Search Radius

`Extra1`: Approach Dist(yds)

`Extra2`: +1 ignore target bounds

`Extra3`: Speed Multiplier

* **26 - AI_GROUP_ATTACK_GUID - (Attack unit)**

**Description:** Group members attack a specified unit.

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: require path check to target(1 or 0)

* **27 - AI_GROUP_UNIT_MOUNT - (Unit(s) mount a creature)**

**Description:** The specified unit mounts a creature.

`Unit`

`Extra2`: (Creature)

* **28 - AI_GROUP_UNIT_DISMOUNT - (Unit(s) dismount)**

**Description:** The specified unit dismounts.

`Unit`

* **29 - AI_GROUP_UNIT_UNINTERACTIBLE - (Set "Uninteractible" flag for unit(s))**

**Description:** The specified unit sets (1) or unsets (0) the "Uninteractible" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **30 - AI_GROUP_UNIT_UNINTERACTIBLE_RESET - (Reset "Uninteractible" flag for unit(s))**

**Description:** The specified unit resets the "Uninteractible" flag to its default value.

`Unit`

* **31 - AI_GROUP_UNIT_MODE - (Change mode for unit(s))**

**Description:** The specified unit changes its entry to the provided one.

`Unit`

`Extra2`: (Creature)

`Extra4`: (Options (Change Mode))

* **32 - AI_GROUP_UNIT_MODE_RESET - (Reset mode for unit(s))**

**Description:** The specified unit changes its entry to the original one.

`Unit`

* **33 - AI_GROUP_UNIT_FACTION - (Change faction template for unit(s))**

**Description:** The specified unit changes its faction to the provided one.

`Unit`

`Extra2`: (Faction)

* **34 - AI_GROUP_UNIT_FACTION_RESET - (Reset faction template for unit(s))**

**Description:** The specified unit changes its faction to the original one.

`Unit`

* **35 - AI_GROUP_UNIT_RADIUS - (Change radius record for unit(s))**

**Description:** The specified unit changes its radius record to the provided one.

`Unit`

`Extra2`: (Radius)

* **36 - AI_GROUP_UNIT_RADIUS_RESET - (Reset radius record for unit(s))**

**Description:** The specified unit changes its radius record to the original one.

`Unit`

* **37 - AI_GROUP_QUEST_COMPLETE - (Escort quest actions completed)**

**Description:**

*No parameters*

* **38 - AI_GROUP_UNIT_QUESTGIVER - (Unit(s) become a quest giver)**

**Description:**

`Unit`

`Extra2`: (Quest Giver)

* **39 - AI_GROUP_UNIT_TRAINER - (Unit(s) become a trainer)**

**Description:**

`Unit`

`Extra2`: (Trainer)

* **40 - AI_GROUP_SPLINE_PATH - (Follow a short path exactly (no pathing))**

**Description:**

`Path`

`MoveSpeed`

`LinearPath`

`Extra3`: Speed Multiplier

* **42 - AI_GROUP_RETURN_HOME - (Move everybody back to spawn positions)**

**Description:** Group members move to their spawn positions.

`TimeA`

`MoveSpeed`

* **43 - AI_GROUP_UNIT_SAY_RANDOM - (Unit(s) say something random)**

**Description:** The specified unit sends a random text using the say chat type.

`Unit`

`Extra0`

`Extra2`: (Random Text)

`Extra4`: 1 = ignore invisibility

* **44 - AI_GROUP_UNIT_YELL - (Unit(s) yell something)**

**Description:** The specified unit sends a text using the yell chat type.

`Unit`

`Extra0`

`Extra2`: (Text)

`Extra4`: 1 = ignore invisibility

* **45 - AI_GROUP_UNIT_YELL_RANDOM - (Unit(s) yell something random)**

**Description:** The specified unit sends a random text using the yell chat type.

`Unit`

`Extra0`

`Extra2`: (Random Text)

`Extra4`: 1 = ingore invisibility

* **46 - AI_GROUP_UNIT_SET_ITEM_MAINHAND - (Set the item in the mainhand slot for unit(s))**

**Description:** The specified unit sets a specified item in its mainhand slot.

`Unit`

`Extra2`: (Item)

`Extra3`: Default item: (0 = no, 1 = yes)

* **47 - AI_GROUP_UNIT_RESET_ITEM_MAINHAND - (Reset the item in the mainhand slot for unit(s))**

**Description:** The specified unit resets the item in its mainhand slot to its default.

`Unit`

* **48 - AI_GROUP_UNIT_CHAT_EMOTE - (Unit(s) chat emote something)**

**Description:** The specified unit sends a text using the chat emote type.

`Unit`

`Extra0`

`Extra2`: (Text)

* **49 - AI_GROUP_UNIT_CHAT_EMOTE_RANDOM - (Unit(s) chat emote something random)**

**Description:** The specified unit sends a random text using the chat emote type.

`Unit`

`Extra0`

`Extra2`: (Random Text)

* **50 - AI_GROUP_UNIT_GENERATE_EVENT - (Unit(s) in the group generates an event)**

**Description:** The specified unit sends a GameEvent.

`Unit`

`Extra2`: (Event)

* **52 - AI_GROUP_QUEST_FAILED - (Escort quest actions failed)**

**Description:**

*No parameters*

* **53 - AI_GROUP_UNIT_TRIGGERS - (Change action triggers for unit(s))**

**Description:** The specified unit changes its action triggers.

`Unit`

`Extra2`: (Triggers)

`Extra4`: (Triggers)

* **54 - AI_GROUP_UNIT_TRIGGERS_RESET - (Reset action triggers for unit(s))**

**Description:** The specified unit changes its action triggers to default value.

`Unit`

* **55 - AI_GROUP_UNIT_LEAVE_COMBAT - (Leave combat (combat action only))**

**Description:** Group members leave combat. Combat action only.

`Extra2`: (Options (((#45)))) options

```txt
1 - ActionWaits (action waits until return is complete)
2 - DontReturn (don't return, just leave combat)
```

* **56 - AI_GROUP_IDLE_COMBAT_START - (Idle until group goes into combat)**

**Description:** When no timers are provided, the group waits until all members enter combat. When timers are set, it waits for the timer to expire.

`TimeA`

`TimeB`

* **57 - AI_GROUP_IDLE_COMBAT_STOP - (Idle until group returns from combat)**

**Description:** When no timers are provided, the group waits until all members are out of combat, no longer engaged, and out of evade mode. When timers are set, it waits for the timer to expire.

`TimeA`

`TimeB`

* **58 - AI_GROUP_UNIT_IMMUNEPC - (Set "ImmunePC" flag for unit(s))**

**Description:** The specified unit sets (1) or unsets (0) the "ImmunePC" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **59 - AI_GROUP_UNIT_IMMUNEPC_RESET - (Reset "ImmunePC" flag for unit(s))**

**Description:** The specified unit resets the "ImmunePC" flag to its default value.

`Unit`

* **60 - AI_GROUP_UNIT_IMMUNENPC - (Set "ImmuneNPC" flag for unit(s))**

**Description:** The specified unit sets (1) or unsets (0) the "ImmuneNPC" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **61 - AI_GROUP_UNIT_IMMUNENPC_RESET - (Reset "ImmuneNPC" flag for unit(s))**

**Description:** The specified unit resets the "ImmuneNPC" flag to its default value.

`Unit`

* **62 - AI_GROUP_UNIT_UNKILLABLE - (Set "Unkillable" flag for unit(s))**

**Description:** The specified unit sets (1) or unsets (0) the "Unkillable" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **63 - AI_GROUP_UNIT_UNKILLABLE_RESET - (Reset "Unkillable" flag for unit(s))**

**Description:** The specified unit resets the "Unkillable" flag to its default value.

`Unit`

* **64 - AI_GROUP_UNIT_SPELLS - (Set the spells record for unit(s))**

**Description:** The specified unit changes its spells record to the provided one.

`Unit`

`Extra2`: (Spells)

* **65 - AI_GROUP_UNIT_SPELLS_RESET - (Reset the spells record for unit(s))**

**Description:** The specified unit changes its spells record to the original one.

`Unit`

* **66 - AI_GROUP_ATTACK_ALL_INSTANCE - (Attack everybody in the instance)**

**Description:** Group members enter combat with every player in the instance.

*No parameters*

* **67 - AI_GROUP_UNIT_SEND_LOCAL_EVENT - (Unit(s) send a local event)**

**Description:** The specified unit sends a GameEvent to a single nearest target.

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: (Event)

* **68 - AI_GROUP_UNIT_BROADCAST_LOCAL_EVENT - (Unit(s) broadcast a local event)**

**Description:** The specified unit sends a GameEvent to multiple targets in range.

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: (Event)

`Extra4`: The number of units to send event to. 0 = all (chosen randomly)

* **69 - AI_GROUP_UNIT_FLEE - (Flee combat (combat action only))**

**Description:** Group members flee combat (combat action only).

`TimeA`

* **70 - AI_GROUP_UNIT_RETREAT - (Retreat (combat action only))**

**Description:**

`TimeA`

* **71 - AI_GROUP_OBJECT_CHAT_EMOTE - (Object(s) chat emote something)**

**Description:** The specified object sends a text using the chat emote type.

`Unit`

`Extra0`

`Extra2`: (Text)

* **72 - AI_GROUP_OBJECT_CHAT_EMOTE_RANDOM - (Object(s) chat emote something random)**

**Description:** The specified object sends a random text using the chat emote type.

`Unit`

`Extra0`

`Extra2`: (Random Text)

* **73 - AI_GROUP_AVOID - (Move outside a certain distance of a point)**

**Description:** Group members move outside a certain distance of a point.

`Point`

`MoveSpeed`

`StringId`

`Extra0`: StringID Search Radius

`Extra1`

`Extra3`: Speed Multiplier

* **74 - AI_GROUP_AVOID_GUID - (Move outside a certain distance of a unit or game object)**

**Description:** Group members move outside a certain distance of a unit or game object.

`TimeA`

`MoveSpeed`

`StringId`

`Extra0`: StringID Search Radius

`Extra1`

`Extra3`: Speed Multiplier

* **75 - AI_GROUP_OBJECT_ACTIVATE - (Activate object(s) in the group)**

**Description:** The specified object activates a game object using GameObjectActions (works only on itself).

`Unit`

`Extra2`: (Game Object Action)

* **76 - AI_GROUP_UNIT_ACTIVATE_OBJECTS - (Unit(s) activate nearby game objects)**

**Description:** The specified unit activates game objects using GameObjectActions.

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: (Game Object Action)

* **77 - AI_GROUP_UNIT_STRINGID - (Set the string ID for unit(s))**

**Description:**

`Unit`

`StringId`

`Extra2`: StringID slot 0 or 3?

0 - 0, 1 - 3

* **78 - AI_GROUP_UNIT_STRINGID_RESET - (Reset the string ID for unit(s))**

**Description:**

`Unit`

`Extra2`: StringID slot 0 or 3?

0 - 0, 1 - 3

* **79 - AI_GROUP_PERIODIC_EVENT - (Set a periodic event for the group)**

**Description:** Set a periodic GameEvent for the group.

`TimeA`

`Extra2`: (Event)

* **80 - AI_GROUP_UNIT_SET_ITEM_OFFHAND - (Set the item in the offhand slot for unit(s))**

**Description:** The specified unit sets a specified item in its offhand slot.

`Unit`

`Extra2`: (Item)

`Extra3`: Default item: (0 = no, 1 = yes)

* **81 - AI_GROUP_UNIT_RESET_ITEM_OFFHAND - (Reset the item in the offhand slot for unit(s))**

**Description:** The specified unit resets the item in its offhand slot to its default.

`Unit`

* **82 - AI_GROUP_UNIT_SET_ITEM_RANGED - (Set the item in the ranged slot for unit(s))**

**Description:** The specified unit sets a specified item in its ranged slot.

`Unit`

`Extra2`: (Item)

`Extra3`: Default item: (0 = no, 1 = yes)

* **83 - AI_GROUP_UNIT_RESET_ITEM_RANGED - (Reset the item in the ranged slot for unit(s))**

**Description:** The specified unit resets the item in its ranged slot to its default.

`Unit`

* **84 - AI_GROUP_UNIT_SHEATHE - (Unit(s) sheathe their weapons)**

**Description:** The specified unit sheathes its weapons.

`Unit`

* **85 - AI_GROUP_UNIT_UNSHEATHE - (Unit(s) unsheathe their melee weapons)**

**Description:** The specified unit unsheathes its weapons.

`Unit`

* **86 - AI_GROUP_UNIT_CANCEL_CAST - (Unit(s) cancel casting a spell)**

**Description:** The specified unit cancels casting the provided spell.

`Unit`

`Extra2`: (Spell)

* **87 - AI_GROUP_UNIT_CANCEL_AURA - (Unit(s) cancel an aura on themselves)**

**Description:** The specified unit cancels the provided aura on itself.

`Unit`

`Extra2`: (Spell)

* **88 - AI_GROUP_UNIT_FINISH_CAST - (Unit(s) wait until they finish casting)**

**Description:** When no timers are provided, the group waits until all members finish casting. When timers are set, it waits for the timer to expire.

`Unit`

`TimeA`

`TimeB`

* **89 - AI_GROUP_EMOTE_STATE - (Emote State with Idle (formerly continually emote))**

**Description:** Group members set an emote state and wait until the timer expires; afterwards, the emote state is cleared and the next action starts.

`TimeA`

`TimeB`

`Extra2`: (Emote)

* **90 - AI_GROUP_UNIT_CALL_FOR_HELP - (Call for help (combat action only))**

**Description:** Group members call for help (combat action only).

`StringId`

`Extra0`: StringID Search Radius

* **91 - AI_GROUP_FLIGHT_PATH - (Follow a flight spline path exactly)**

**Description:**

`Path`

`MoveSpeed`

`LinearPath`

`FlightPath`

`Extra3`: Speed Multiplier

* **92 - AI_GROUP_UNIT_COMBAT_TRIGGER - (Trigger actions on units in combat)**

**Description:** `SendCombatTrigger` is called on all targets in combat with the specified `Trigger Param` value (1 to 500). This triggers `OnCombatTrigger` on each receiver's AI, which can be used to call an action set.

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: Trigger Param

**^ Alpha Build 3368**
---

* **93 - AI_GROUP_UNIT_GOSSIP - (Unit(s) become a gossip)**

**Description:**

`Unit`

`Extra2`: (Gossip)

* **94 - AI_GROUP_UNIT_KILL_CREDIT - (Unit(s) assign kill credit)**

**Description:** The specified unit assigns kill credit to all players in the target list.

`Unit`

`Extra2`: (Creature)

* **95 - AI_GROUP_UNIT_WHISPER - (Unit(s) whisper to a player)**

**Description:** The specified unit sends a text using the whisper chat type.

`Unit`

`Extra2`: (Text)

* **96 - AI_GROUP_UNIT_WHISPER_RANDOM - (Unit(s) whisper to a player something random)**

**Description:** The specified unit sends a random text using the whisper chat type.

`Unit`

`Extra2`: (Random Text)

* **97 - AI_GROUP_UNIT_NO_LOOT - (Set "No Loot" flag for unit(s) in the group)**

**Description:** The specified unit sets (1) or unsets (0) the "No Loot" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **98 - AI_GROUP_UNIT_NO_LOOT_RESET - (Reset "No Loot" flag for unit(s) in the group)**

**Description:** The specified unit resets the "No Loot" flag to its default value.

`Unit`

* **99 - AI_GROUP_UNIT_NO_XP - (Set "No XP" flag for unit(s) in the group)**

**Description:** The specified unit sets (1) or unsets (0) the "No XP" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **100 - AI_GROUP_UNIT_NO_XP_RESET - (Reset "No XP" flag for unit(s) in the group)**

**Description:** The specified unit resets the "No XP" flag to its default value.

`Unit`

* **101 - AI_GROUP_UNIT_PVP_ENABLING - (Set "PVP" flag for unit(s) in the group)**

**Description:** The specified unit sets (1) or unsets (0) the "PVP" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **102 - AI_GROUP_UNIT_PVP_ENABLING_RESET - (Reset "PVP" flag for unit(s) in the group)**

**Description:** The specified unit resets the "PVP" flag to its default value.

`Unit`

* **103 - AI_GROUP_UNIT_PLAY_MUSIC - (Unit(s) play music)**

**Description:** The specified unit plays music.

`Unit`

`Extra0`

`Extra2`: (Music)

* **104 - AI_GROUP_UNIT_PLAY_SOUND - (Unit(s) play a sound)**

**Description:** The specified unit plays a sound.

`Unit`

`Extra0`

`Extra2`: (Sound)

* **105 - AI_GROUP_UNIT_SET_LOOT - (Set the loot for a unit)**

**Description:** 

`Unit`

`Extra2`: (Loot)

* **106 - AI_GROUP_UNIT_FLOATING - (Set "Floating" flag for unit(s) in the group)**

**Description:** The specified unit sets (1) or unsets (0) the "Floating" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **107 - AI_GROUP_UNIT_FLOATING_RESET - (Reset "Floating" flag for unit(s) in the group)**

**Description:** The specified unit resets the "Floating" flag to its default value.

`Unit`

* **108 - AI_GROUP_OBJECT_PLAY_MUSIC - (Object(s) play music)**

**Description:** The specified object plays music.

`Unit`

`Extra0`

`Extra2`: (Music)

* **109 - AI_GROUP_OBJECT_PLAY_SOUND - (Object(s) play a sound)**

**Description:** The specified object plays a sound.

`Unit`

`Extra0`

`Extra2`: (Sound)

* **110 - AI_GROUP_SPAWN_FORCED - (Spawn (forced))**

**Description:**

`TimeA`

`Extra2`: DisplayID Index (0 = random)

* **111 - AI_GROUP_UNIT_UNSHEATHE_RANGE - (Unit(s) unsheathe their range weapons)**

**Description:** The specified unit unsheathes its ranged weapons.

`Unit`

* **112 - AI_GROUP_UNIT_CHAT_EMOTE_ZONE - (Unit(s) chat emote something to the zone)**

**Description:** The specified unit sends a text to the specified zone (0 = current) using the emote chat type.

`Unit`

`Extra2`: (Text)

`Extra4`: (Zone)

* **113 - AI_GROUP_UNIT_CHAT_EMOTE_ZONE_RANDOM - (Unit(s) chat emote something random to the zone)**

**Description:** The specified unit sends a random text to the specified zone (0 = current) using the emote chat type.

`Unit`

`Extra2`: (Random Text)

`Extra4`: (Zone)

* **114 - AI_GROUP_UNIT_YELL_ZONE - (Unit(s) yell something to the zone)**

**Description:** The specified unit sends a text to the specified zone (0 = current) using the yell chat type.

`Unit`

`Extra2`: (Text)

`Extra4`: (Zone)

* **115 - AI_GROUP_UNIT_YELL_ZONE_RANDOM - (Unit(s) yell something random to the zone)**

**Description:** The specified unit sends a random text to the specified zone (0 = current) using the yell chat type.

`Unit`

`Extra2`: (Random Text)

`Extra4`: (Zone)

* **116 - AI_GROUP_UNIT_PLAY_MUSIC_ZONE - (Unit(s) play music to the zone)**

**Description:** The specified unit plays music to the specified zone (0 = current).

`Unit`

`Extra2`: (Music)

`Extra4`: (Zone)

* **117 - AI_GROUP_UNIT_PLAY_SOUND_ZONE - (Unit(s) play a sound to the zone)**

**Description:** The specified unit plays a sound to the specified zone (0 = current).

`Unit`

`Extra2`: (Sound)

`Extra4`: (Zone)

* **118 - AI_GROUP_OBJECT_CHAT_EMOTE_ZONE - (Object(s) chat emote something to the zone)**

**Description:** The specified object sends a text to the specified zone (0 = current) using the emote chat type.

`Unit`

`Extra2`: (Text)

* **119 - AI_GROUP_OBJECT_CHAT_EMOTE_ZONE_RANDOM - (Object(s) chat emote something random to the zone)**

**Description:** The specified object sends a random text to the specified zone (0 = current) using the emote chat type.

`Unit`

`Extra2`: (Random Text)

* **120 - AI_GROUP_OBJECT_PLAY_MUSIC_ZONE - (Object(s) play music to the zone)**

**Description:** The specified object plays music to the specified zone (0 = current).

`Unit`

`Extra2`: (Music)

`Extra4`: (Zone)

* **121 - AI_GROUP_OBJECT_PLAY_SOUND_ZONE - (Object(s) play a sound to the zone)**

**Description:** The specified object plays a sound to the specified zone (0 = current).

`Unit`

`Extra2`: (Sound)

`Extra4`: (Zone)

* **122 - AI_GROUP_UNIT_IGNORE_COMBAT - (Set "Ignore combat" flag for unit(s))**

**Description:** The specified unit sets (1) or unsets (0) the "Ignore combat" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **123 - AI_GROUP_UNIT_IGNORE_COMBAT_RESET - (Reset "Ignore combat" flag for unit(s))**

**Description:** The specified unit resets the "Ignore combat" flag to its default value.

`Unit`

* **124 - AI_GROUP_RANDOM_ACTION_SET - (Perform a random set of actions)**

**Description:** Group members perform a random action set.

`Extra2`: (Random Action Set)

* **125 - AI_GROUP_RESTART_ACTIONS_WSE - (Restart the current actions if world state expression is true)**

**Description:**

`Extra2`: (Condition)

* **126 - AI_GROUP_ABORT_ACTION_SET_WSE - (Abort action set if world state expression is true)**

**Description:**

`Extra2`: (Condition)

* **127 - AI_GROUP_UNIT_BOSS_EMOTE - (Unit(s) boss emote something)**

**Description:** The specified unit sends a text using the boss emote chat type.

`Unit`

`Extra0`

`Extra2`: (Text)

`Extra3`: Display Time (Master only)

* **128 - AI_GROUP_UNIT_BOSS_EMOTE_ZONE - (Unit(s) boss emote something to the zone)**

**Description:** The specified unit sends a text to the specified zone (0 = current) using the boss emote chat type.

`Unit`

`Extra2`: (Text)

`Extra3`: Display Time (Master only)

`Extra4`: (Zone)

* **129 - AI_GROUP_TRIGGER_ACTIONS_NEAREST_UNIT_IC - (Trigger actions on nearest unit in combat)**

**Description:** `SendCombatTrigger` is called on the nearest unit in combat with the specified `Trigger Param` value (1 to 500). This triggers `OnCombatTrigger` on the receiver's AI, which can be used to call an action set.

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: Trigger Param

**^ 1.12.1**
---

* **130 - AI_GROUP_UNIT_CAST_FAILURE - (Unit(s) cast a spell and report failure to owner)**

**Description:**

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: (Spell)

* **131 - AI_GROUP_UNIT_NO_REPUTATION - (Set "No Reputation" flag for unit(s) in the group)**

**Description:** The specified unit sets (1) or unsets (0) the "No Reputation" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **132 - AI_GROUP_UNIT_NO_REPUTATION_RESET - (Reset "No Reputation" flag for unit(s) in the group)**

**Description:** The specified unit resets the "No Reputation" flag to its default value.

`Unit`

* **133 - AI_GROUP_SPLINE_PATH_LOOP - (Follow a flight spline path exactly, and loop forever)**

**Description:**

`Path`

`MoveSpeed`

`LinearPath`

`FlightPath`

`Extra3`: Speed Multiplier

* **134 - AI_GROUP_UNIT_VENDOR - (Unit(s) become a vendor)**

**Description:**

`Unit`

`Extra2`: (Vendor)

* **135 - AI_GROUP_UNIT_RESET_VENDOR_LISTS - (Reset vendor lists for unit(s) in the group)**

**Description:**

`Unit`

* **136 - AI_GROUP_TRIGGER_ACTIONS_UNITS - (Trigger actions on units)**

**Description:** `SendGeneralTrigger` is called on all targets with the specified `Trigger Param` value (1 to 500). This triggers `OnGeneralTrigger` on each receiver's AI, which can be used to call an action set.

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: Trigger Param

* **137 - AI_GROUP_TRIGGER_ACTIONS_NEAREST_UNIT - (Trigger actions on nearest unit)**

**Description:** `SendGeneralTrigger` is called on the specified nearest unit with the specified `Trigger Param` value (1 to 500). This triggers `OnGeneralTrigger` on the receiver's AI, which can be used to call an action set.

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: Trigger Param

* **138 - AI_GROUP_UNIT_SAY_ZONE - (Unit(s) say something to the zone)**

**Description:** The specified unit sends a text to the specified zone (0 = current) using the say chat type.

`Unit`

`Extra2`: (Text)

`Extra4`: (Zone)

* **139 - AI_GROUP_UNIT_SAY_ZONE_RANDOM - (Unit(s) say something random to the zone)**

**Description:** The specified unit sends a random text to the specified zone (0 = current) using the say chat type.

`Unit`

`Extra2`: (Random Text)

`Extra4`: (Zone)

* **140 - AI_GROUP_UNIT_SEND_LOCAL_EVENT_SELF - (Unit(s) send a local event to self (if outside of combat))**

**Description:** The specified unit sends a local event to itself (if outside of combat).

`Unit`

`Extra2`: (Event)

* **141 - AI_GROUP_UNIT_SESSILE - (Set "Sessile" flag for unit(s))**

**Description:** The specified unit sets (1) or unsets (0) the "Sessile" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **142 - AI_GROUP_UNIT_SESSILE_RESET - (Reset "Sessile" flag for unit(s))**

**Description:** The specified unit resets the "Sessile" flag to its default value.

`Unit`

* **143 - AI_GROUP_UNIT_RAID_LOCK - (Set "RAID_LOCK_ON_DEATH" flag for unit(s))**

**Description:** The specified unit sets (1) or unsets (0) the "RAID_LOCK_ON_DEATH" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **144 - AI_GROUP_UNIT_RAID_LOCK_RESET - (Reset "RAID_LOCK_ON_DEATH" flag for unit(s))**

**Description:** The specified unit resets the "RAID_LOCK_ON_DEATH" flag to its default value.

`Unit`

* **145 - AI_GROUP_QUEST_COMPLETE_TRIGGERING_PLAYER - (Quest complete for triggering player)**

**Description:** The quest is completed for the triggering player (action set invoker).

`Extra2`: (Quest)

* **146 - AI_GROUP_QUEST_CLEARED_TRIGGERING_PLAYER - (Quest cleared for triggering player)**

**Description:** The quest is cleared for the triggering player (action set invoker).

`Extra2`: (Quest)

* **147 - AI_GROUP_UNIT_CHAT_PARTY - (Unit(s) chat to a player's party)**

**Description:** The specified unit sends a text to a player's party.

`Unit`

`Extra2`: (Text)

* **148 - AI_GROUP_UNIT_CLEAR_COOLDOWNS - (Unit(s) clear cooldowns)**

**Description:** The specified unit clears cooldowns.

`Unit`

* **149 - AI_GROUP_UNIT_PLAY_TARGETED_SOUND - (Unit(s) play a targeted sound)**

**Description:** The specified unit plays targeted sound.

`Unit`

`Extra2`: (Sound)

* **150 - AI_GROUP_UNIT_PLAY_TARGETED_MUSIC - (Unit(s) play targeted music)**

**Description:** The specified unit plays targeted music.

`Unit`

`Extra2`: (Music)

* **151 - AI_GROUP_UNIT_RESET_INITIAL_SPELL_COOLDOWNS - (Unit(s) reset initial spell cooldowns)**

**Description:** The specified unit resets initial spell cooldowns.

`Unit`

* **152 - AI_GROUP_UNIT_NO_MELEE - (Set "No Melee" flag for unit(s) in the group)**

**Description:** The specified unit sets (1) or unsets (0) the "No Melee" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **153 - AI_GROUP_UNIT_NO_MELEE_RESET - (Reset "No Melee" flag for unit(s) in the group)**

**Description:** The specified unit resets the "No Melee" flag to its default value.

`Unit`

* **154 - AI_GROUP_FALL_TO_THE_GROUND - (Fall to the ground)**

**Description:** All group members fall to the ground.

*No parameters*

* **155 - AI_GROUP_UNIT_UPDATE_INTERACTION - (Unit(s) update interaction)**

**Description:**

`Unit`

* **156 - AI_GROUP_UNIT_BOSS_WHISPER - (Unit(s) boss whispers someone)**

**Description:** The specified unit sends a text using the boss whisper chat type.

`Unit`

`Extra2`: (Text)

`Extra3`: Display Time (Master only)

* **157 - AI_GROUP_UNIT_BOSS_WHISPER_RANDOM - (Unit(s) boss whispers someone randomly)**

**Description:** The specified unit sends a random text using the boss whisper chat type.

`Unit`

`Extra2`: (Random Text)

`Extra3`: Display Time (Master only)

* **158 - AI_GROUP_MOVE_RELATIVE_CURRENT_FACING - (Move relative to current facing)**

**Description:** Units move relative to their current facing (see examples below).

`TimeA`

`MoveSpeed`

`Extra0` (Pitch / Elevation): Controls the vertical angle (up/down) in degrees:

```txt
0 = Flat/Horizontal (ground level)
> 0 (Positive) = Aimed upward
< 0 (Negative) = Aimed downward
```

`Extra1` (Yards to Move): The total length/magnitude of the movement in yards.

`Extra2` (Move Angle / Direction): Controls the horizontal heading in degrees. The angle is relative to the creature's current facing direction:

```txt
0 = Directly ahead (forward)
180 = Directly behind (backward)
90 = Directly to the creature's left
270 = Directly to the creature's right
```

`Extra3`: Speed Multiplier

`Extra4`: retry with shorter dist  (0 = 0ff, 1 = on)

Reference Table for Common Behaviors:

| Movement Scenario | Extra0 (Pitch) | Extra2 (Move Angle) |
| :--- | :---: | :---: |
| **Straight Forward** | 0 | 0 |
| **Straight Backward** | 0 | 180 |
| **Strafe Left** | 0 | 90 |
| **Strafe Right** | 0 | 270 |
| **Diagonal Forward-Left** | 0 | 45 |
| **Diagonal Forward-Right** | 0 | 315 |
| **Diagonal Backward-Left** | 0 | 135 |
| **Diagonal Backward-Right** | 0 | 225 |
| **Straight Up** | 90 | 0 |
| **Straight Down** | -90 | 0 |
| **Backward Up** | 45 | 180 |
| **Strafe Left Up** | 45 | 90 |
| **Strafe Right Up** | 45 | 270 |
| **Diagonal Forward-Left Up** | 45 | 45 |
| **Diagonal Forward-Right Up** | 45 | 315 |
| **Backward-Left Up** | 45 | 135 |
| **Backward-Right Up** | 45 | 225 |
| **Backward Down** | -45 | 180 |
| **Strafe Left Down** | -45 | 90 |
| **Strafe Right Down** | -45 | 270 |
| **Diagonal Forward-Left Down** | -45 | 45 |
| **Diagonal Forward-Right Down** | -45 | 315 |
| **Backward-Left Down** | -45 | 135 |
| **Backward-Right Down** | -45 | 225 |

* **159 - AI_GROUP_UNIT_DONT_CLEAR_TAP - (Unit(s) don't clear tap when leaving combat)**

**Description:** If used, `me->SetLootRecipient(nullptr);` will not be called on evade.

`Unit`

* **160 - AI_GROUP_UNIT_KILL_CREDIT_TAP - (Unit(s) assign kill credit to tap list)**

**Description:** Loot recipients will receive kill credit.

`Unit`

`Extra2`: (Creature)

* **161 - AI_GROUP_UNIT_CAST_WITH_POINTS - (Unit(s) cast a spell with points)**

**Description:** The specified unit casts a spell using the provided Points (applied equally to all 3 spell effects).

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: (Spell)

`Extra3`: Points

* **162 - AI_GROUP_UNIT_RIDE_VEHICLE - (Unit(s) ride a vehicle)**

**Description:** The specified unit casts Ride Spell using the provided Seat Index. Valid Seat Indices range from 0 to 7.

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: (Spell) Ride Spell

`Extra3`: Seat Index

* **163 - AI_GROUP_UNIT_ABANDON_VEHICLE - (Unit(s) abandon their vehicles)**

**Description:** The specified unit exits vehicle.

`Unit`

* **164 - AI_GROUP_VEHICLE_RECALL_OR_RESPAWN_PASSENGERS - (Vehicle(s) recall or respawn each passenger)**

**Description:**

`Unit`

`MoveSpeed`

`StringId`

`Extra0`: StringID Search Radius

`Extra1`: Close Enough Dist

`Extra3`: Seat Index

* **165 - AI_GROUP_PLAY_MOVIE - (Target player plays a movie file)**

**Description:** Target player plays a movie file.

`Unit`

`Extra2`: (Movie)

**^ 2.4.3**
---

* **166 - AI_GROUP_JUMP_POINT - (Jump to a point)**

**Description:** Group members jump to a point.

`Point`

`MoveSpeed`

`StringId`

`Extra0`: max jump height(yards)

`Extra1`: min jump height(yards)

`Extra2`: StringID Search Radius

`Extra3`: Speed Multiplier

* **167 - AI_GROUP_JUMP_GUID - (Jump to an object or unit)**

**Description:** Group members jump to a specified object or unit.

`MoveSpeed`

`StringId`

`Extra0`: max jump height(yards)

`Extra1`: min jump height(yards)

`Extra2`: StringID Search Radius (0 = 100)

`Extra3`: Speed Multiplier

* **168 - AI_GROUP_MOVETO_THEN_JUMP - (Move to a point, then jump to end of path)**

**Description:**

`Path`

`MoveSpeed`

`LinearPath`

`Extra0`: max jump height(yards)

`Extra1`: min jump height(yards)

`Extra3`: Speed Multiplier

* **169 - AI_GROUP_VEHICLE_RECALL_LIVING_PASSENGERS - (Vehicle(s) recall each living passenger)**

**Description:**

`Unit`

`MoveSpeed`

`StringId`

`Extra0`: StringID Search Radius

`Extra1`: Close Enough Dist

`Extra3`: Seat Index

* **170 - AI_GROUP_VEHICLE_RESPAWN_ALL_PASSENGERS - (Vehicle(s) respawn all passengers)**

**Description:**

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra3`: Seat Index

* **171 - AI_GROUP_UNIT_FATAL_FALL_DISTANCE - (Unit(s) Set fatal fall distance)**

**Description:** The specified unit set fatal fall distance.

`Unit`

`Extra1`: Fatal Distance (usually 70)

* **172 - AI_GROUP_UNIT_FATAL_FALL_DISTANCE_RESET - (Unit(s) Reset fatal fall distance)**

**Description:** The specified unit reset fatal fall distance.

`Unit`

* **173 - AI_GROUP_UNIT_SET_ANIMATION_TIER - (Unit(s) Set Animation/Movement Tier)**

**Description:** The specified unit set anim tier.

`Unit`

`Extra2`: (Animation Tier)

* **174 - AI_GROUP_UNIT_SEND_TAP_LIST - (Unit(s) send their tap list to another unit)**

**Description:** The specified unit send their tap list to another unit.

`Unit`

`StringId`

`Extra0`: StringID Search Radius

* **175 - AI_GROUP_UNIT_GET_TAP_LIST - (Unit(s) get their tap list from another unit)**

**Description:** The specified unit get their tap list from another unit.

`Unit`

`StringId`

`Extra0`: StringID Search Radius

* **176 - AI_GROUP_UNIT_HOVER_HEIGHT - (Unit(s) set their hover height)**

**Description:** The specified unit set their hover height.

`Unit`

`Extra1`: Height(yards)

* **177 - AI_GROUP_UNIT_HOVER_HEIGHT_RESET - (Unit(s) Reset their hover height)**

**Description:** The specified unit reset their hover height to its default value.

`Unit`

* **178 - AI_GROUP_TIER_TRANSITION_LAND - (Tier Transition Land)**

**Description:**

`MoveSpeed`

`Extra2`: (Animation Tier) Anim Tier

`Extra3`: Speed Multiplier

* **179 - AI_GROUP_TIER_TRANSITION_TAKE_OFF - (Tier Transition Take off)**

**Description:**

`MoveSpeed`

`Extra1`: Vertical Distance

`Extra2`: (Animation Tier) Anim Tier

`Extra3`: Speed Multiplier

* **180 - AI_GROUP_TIER_TRANSITION_MOVETO - (Tier Transition Move To)**

**Description:**

`Point`

`MoveSpeed`

`StringId`

`FlightPath`

`Extra0`: String ID Search Radius

`Extra2`: (Animation Tier) Anim Tier

`Extra3`: Speed Multiplier

* **181 - AI_GROUP_TIER_TRANSITION_MOVETO_GUID - (Tier Transition Move To a Unit or Game Object)**

**Description:**

`MoveSpeed`

`StringId`

`FlightPath`

`Extra0`: String ID Search Radius

`Extra1`: Close Enough Dist

`Extra2`: (Animation Tier) Anim Tier

`Extra3`: Speed Multiplier

* **182 - AI_GROUP_TIER_TRANSITION_FOLLOW_PATH - (Tier Transition Follow Path)**

**Description:**

`Path`

`MoveSpeed`

`LinearPath`

`FlightPath`

`Extra2`: (Animation Tier) Anim Tier

`Extra3`: Speed Multiplier

* **183 - AI_GROUP_UNIT_KILL_CREDIT_PLAYER - (Unit(s) assign kill credit to player)**

**Description:** The specified unit assigns kill credit to a single player in the target list.

`Unit`

`Extra2`: (Creature)

* **184 - AI_GROUP_SUSPEND_TRIGGER_ACTION - (Suspend Trigger action (creature action only))**

**Description:** Actions triggered by `OnCombatTrigger` or `OnGeneralTrigger` are suspended for a given time.

`TimeA`

`TimeB`

* **185 - AI_GROUP_UNIT_VEHICLE_RECORD - (Unit(s) change their vehicle record ID)**

**Description:** The specified unit set their VehicleID.

`Unit`

`Extra2`: (Vehicle) Vehicle

* **186 - AI_GROUP_UNIT_VEHICLE_RECORD_RESET - (Unit(s) reset their vehicle record ID)**

**Description:** The specified unit reset their VehicleID to its default value.

`Unit`

* **187 - AI_GROUP_UNIT_IMMUNITIES - (Unit(s) change their creature immunity template ID)**

**Description:** The specified unit set their ImmunitiesID.

`Unit`

`Extra2`: (Creature Immunity) Creature Immunities

* **188 - AI_GROUP_UNIT_IMMUNITIES_RESET - (Unit(s) reset their creature immunity template ID)**

**Description:** The specified unit reset their ImmunitiesID to its default value.

`Unit`

* **189 - AI_GROUP_SEND_CONTENT_ALERT - (Send a content alert)**

**Description:**

`Unit`

* **190 - AI_GROUP_UNIT_SAY_PLAYER - (Unit(s) says something only to a player)**

**Description:** The specified unit sends a text using the say chat type only to the specified player.

`Unit`

`Extra2`: (Text)

`Extra4`: 0: Ignore Phase, 1: Match Phase

* **191 - AI_GROUP_UNIT_YELL_PLAYER - (Unit(s) yells something only to a player)**

**Description:** The specified unit sends a text using the yell chat type only to the specified player.

`Unit`

`Extra2`: (Text)

`Extra4`: 0: Ignore Phase, 1: Match Phase

* **192 - AI_GROUP_UNIT_START_QUEST - (Unit(s) starts a quest)**

**Description:** The specified unit starts a quest.

`Unit`

`Extra2`: (Quest)

* **193 - AI_GROUP_UNIT_SAY_PLAYER_RANDOM - (Unit(s) says something random only to a player)**

**Description:** The specified unit sends a random text using the say chat type only to the specified player.

`Unit`

`Extra2`: (Random Text)

* **194 - AI_GROUP_UNIT_YELL_PLAYER_RANDOM - (Unit(s) yells something random only to a player)**

**Description:** The specified unit sends a random text using the yell chat type only to the specified player.

`Unit`

`Extra2`: (Random Text)

* **195 - AI_GROUP_UNIT_START_LOOPING_ANIM_KIT - (Unit(s) start a looping anim kit)**

**Description:**

**! DO NOT USE ON 3.3.5**

`Unit`

`Extra2`: (Anim Kit)

* **196 - AI_GROUP_UNIT_STOP_LOOPING_ANIM_KIT - (Unit(s) stop their looping anim kit)**

**Description:**

**! DO NOT USE ON 3.3.5**

`Unit`

* **197 - AI_GROUP_UNIT_PLAY_ONESHOT_ANIM_KIT - (Unit(s) play a one-shot anim kit)**

**Description:**

**! DO NOT USE ON 3.3.5**

`Unit`

`Extra2`: (Anim Kit)

* **198 - AI_GROUP_UNIT_SET_MOVEMENT_ANIM_KIT - (Unit(s) set their movement anim kit)**

**Description:**

**! DO NOT USE ON 3.3.5**

`Unit`

`Extra2`: (Anim Kit)

* **199 - AI_GROUP_UNIT_SET_MELEE_ANIM_KIT - (Unit(s) set their melee anim kit)**

**Description:**

**! DO NOT USE ON 3.3.5**

`Unit`

`Extra2`: (Anim Kit)

* **200 - AI_GROUP_UNIT_INTERACT_SPELL - (Set InteractSpell for unit(s) in the group)**

**Description:** The specified unit set their InteractSpell.

`Unit`

`Extra2`: (Spell) Spell

* **201 - AI_GROUP_UNIT_INTERACT_SPELL_RESET - (Reset InteractSpell for unit(s) in the group)**

**Description:** The specified unit set their InteractSpell to its default value.

`Unit`

* **202 - AI_GROUP_UNIT_INTERACT_SPELL_CONDITION - (Set InteractSpellCondition for unit(s) in the group)**

**Description:** The specified unit set their InteractSpellCondition.

`Unit`

`Extra2`: (Player Condition)

* **203 - AI_GROUP_UNIT_INTERACT_SPELL_CONDITION_RESET - (Reset InteractSpellCondition for unit(s) in the group)**

**Description:** The specified unit set their InteractSpellCondition to its default value.

`Unit`

* **204 - AI_GROUP_UNIT_NO_NPC_DAMAGE_BELOW_85_PTC - (Set "No NPC damage below 85%" flag for unit(s))**

**Description:** The specified unit sets (1) or unsets (0) the "No NPC damage below 85%" flag.

**! DO NOT USE ON 3.3.5**

`Unit`

`Extra2`: 1 = set, 0 = unset

* **205 - AI_GROUP_UNIT_NO_NPC_DAMAGE_BELOW_85_PTC_RESET - (Reset "No NPC damage below 85%" flag for unit(s))**

**Description:** The specified unit resets the "No NPC damage below 85%" flag to its default value.

**! DO NOT USE ON 3.3.5**

`Unit`

* **206 - AI_GROUP_UNIT_FACE_ANGLE_RELATIVE - (Unit(s) face angle relative to current)**

**Description:** The specified unit changes orientation relative to their current orientation.

`Unit`

`Extra2`: +- angle (deg)

Reference Table for Common Behaviors:

| Facing Scenario | Extra2 (Relative Angle) |
| :--- | :---: |
| **Turn Slightly Left** | 45 |
| **Turn Left (90°)** | 90 |
| **Turn Back-Left** | 135 |
| **Turn Around (180°)** | 180 |
| **Turn Slightly Right** | -45 |
| **Turn Right (90°)** | -90 |
| **Turn Back-Right** | -135 |

* **207 - AI_GROUP_UNIT_BOSS_UNIT_FRAMES_PRIORITY - (Unit(s) sets his boss unit frames priority)**

**Description:**

**! DO NOT USE ON 3.3.5**

`Unit`

`Extra2`: Use number 1-255. 1 is highest

* **208 - AI_GROUP_UNIT_BOSS_UNIT_FRAMES_PRIORITY_RESET - (Unit(s) resets his boss unit frames priority)**

**Description:**

**! DO NOT USE ON 3.3.5**

`Unit`

* **209 - AI_GROUP_UNIT_NO_THREAT_FEEDBACK - (Set "No Threat Feedback" flag for unit(s))**

**Description:** The specified unit sets (1) or unsets (0) the "No Threat Feedback" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **210 - AI_GROUP_UNIT_NO_THREAT_FEEDBACK_RESET - (Reset "No Threat Feedback" flag for unit(s))**

**Description:** The specified unit resets the "No Threat Feedback" flag to its default value.

`Unit`

* **211 - AI_GROUP_UNIT_CHAT_EMOTE_PLAYER - (Unit(s) chat emote something to a player)**

**Description:** The specified unit sends a text using the chat emote type only to the specified player.

`Unit`

`Extra2`: (Text)

* **212 - AI_GROUP_UNIT_CHAT_EMOTE_PLAYER_RANDOM - (Unit(s) chat emote something random to a player)**

**Description:** The specified unit sends a random text using the chat emote type only to the specified player.

`Unit`

`Extra2`: (Random Text)

* **213 - AI_GROUP_UNIT_EMOTE_PLAYER - (Unit(s) perform an emote to a player)**

**Description:** The specified unit perform an emote only to the specified player.

`Unit`

`Extra2`: (Emote)

* **214 - AI_GROUP_UNIT_SET_QUEST_LOOT - (Set the quest loot for a unit)**

**Description:**

`Unit`

`Extra2`: (Loot)

**^ 3.3.5a**
---

* **215 - AI_GROUP_UNIT_CAST_RANDOM_UNIT - (Unit(s) cast a spell on a random unit)**

**Description:** The specified unit casts a spell on a random unit.

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: (Spell)

* **216 - AI_GROUP_UNIT_CAST_RANDOM_PLAYER - (Unit(s) cast a spell on a random player)**

**Description:** The specified unit casts a spell on a random player.

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: (Spell)

* **217 - AI_GROUP_UNIT_CAST_OTHER_UNIT - (Unit(s) tell some other unit to cast a spell)**

**Description:** The specified unit forces a target unit to cast a spell.

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: (Spell)

`Extra4`: (Options (AI Cast)) options

* **218 - AI_GROUP_MOVE_CIRCLE_RELATIVE - (Move in a circle relative to position)**

**Description:**

`TimeA`

`MoveSpeed`

`Extra0`: Radius of Circle

`Extra1`: Z Offset (-/+ yards)

`Extra2`: Circle Position Relative (-1 = none/center) or (-180 to 180 = angle)

`Extra3`: Speed Multiplier

`Extra4`: +1=time out return, +2=ctr clk, +4=rand dir, +8=high res

* **219 - AI_GROUP_RETURN_HOME_INSTANTLY - (Move everybody back to spawn positions instantly)**

**Description:**

*No parameters*

* **220 - AI_GROUP_ABORT_ACTION_SET_NO_STRINGID - (Abort action set if stringID is not found)**

**Description:** The action set is aborted if the StringID is not found.

`StringId`

`Extra0`

* **221 - AI_GROUP_ABORT_ACTION_SET_COMBAT_CONDITION_TRUE - (Abort action set if combat condition is true)**

**Description:** The action set is aborted if the combat condition is true.

`Extra2`: (Combat Condition) Combat Condition

* **222 - AI_GROUP_FORCE_COMBAT - (Force combat with a unit)**

**Description:**

`StringId`

`Extra0`: StringID Search Radius

`Extra1`: No damage below this percent

`Extra2`: (Combat Condition) Stop when Combat Condition is true

`Extra3`: Threat multiplier (%)

`Extra4`: add 1 to ignore faction, add 2 for bidirectional(sparring), add 4 to Lock Target

* **223 - AI_GROUP_STOP_FORCE_COMBAT - (Stop Force combat)**

**Description:**

*No parameters*

* **224 - AI_GROUP_UNIT_UNTARGETABLE_BY_CLIENT - (Unit(s) Set Untargetable By Client)**

**Description:** The specified unit sets (1) or unsets (0) the "Untargetable By Client" flag.

`Unit`

`Extra2`: on = 1, off = 0

* **225 - AI_GROUP_UNIT_UNTARGETABLE_BY_CLIENT_RESET - (Unit(s) Reset Untargetable By Client)**

**Description:** The specified unit resets the "Untargetable By Client" flag to its default value.

`Unit`

* **226 - AI_GROUP_UNIT_NO_MELEE_APPROACH - (Set "No Melee Approach" flag for unit(s) in the group)**

**Description:** The specified unit sets (1) or unsets (0) the "No Melee Approach" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **227 - AI_GROUP_UNIT_NO_MELEE_APPROACH_RESET - (Reset "No Melee Approach" flag for unit(s) in the group)**

**Description:** The specified unit resets the "No Melee Approach" flag to its default value.

`Unit`

* **228 - AI_GROUP_UNIT_RAID_LOCK_TAP_LIST - (Unit(s) Raid Lock everyone on their tap list)**

**Description:** The specified unit binds everyone on their tap list to the instance.

`Unit`

`Extra2`: (Dungeon Encounter) Dungeon Encounter

* **229 - AI_GROUP_UNIT_CANNOT_TURN - (Set "Cannot Turn" flag for unit(s) in the group)**

**Description:** The specified unit sets (1) or unsets (0) the "Cannot Turn" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **230 - AI_GROUP_UNIT_CANNOT_TURN_RESET - (Reset "Cannot Turn" flag for unit(s) in the group)**

**Description:** The specified unit resets the "Cannot Turn" flag to its default value.

`Unit`

* **231 - AI_GROUP_UNIT_PREFER_NPCS_ENEMIES - (Set "Prefer NPCs When Searching For Enemies" flag for unit(s) in the group)**

**Description:** The specified unit sets (1) or unsets (0) the "Prefer NPCs When Searching For Enemies" flag.

`Unit`

`Extra2`: on = 1, off = 0

* **232 - AI_GROUP_UNIT_PREFER_NPCS_ENEMIES_RESET - (Reset "Prefer NPCs When Searching For Enemies" flag for unit(s) in the group)**

**Description:** The specified unit resets the "Prefer NPCs When Searching For Enemies" flag to its default value.

`Unit`

* **233 - AI_GROUP_OBJECT_FACTION - (Change faction template for object(s))**

**Description:** The specified object changes its faction to the provided one.

`Unit`

`Extra2`: (Faction)

* **234 - AI_GROUP_OBJECT_FACTION_RESET - (Reset faction template for object(s))**

**Description:** The specified object changes its faction to the original one.

`Unit`

* **235 - AI_GROUP_UNIT_PERFORM_SPELL_VISUAL_KIT - (Unit(s) perform spell visual kit on self)**

**Description:**

`Unit`

`TimeA`

`TimeB`

`Extra0`: Duration (secs)

`Extra2`: (Spell Visual Kit) Spell Visual Kit

* **236 - AI_GROUP_UNIT_PERFORM_SPELL_VISUAL - (Unit(s) perform spell visual)**

**Description:**

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: (Spell Visual) Spell Visual

`Extra3`: Visual Speed/Time

* **237 - AI_GROUP_UNIT_PERFORM_SPELL_VISUAL_ACTIONS - (Unit(s) perform spell visual and trigger actions)**

**Description:**

`Unit`

`StringId`

`Extra0`: String ID Search Radius

`Extra2`: (Spell Visual) Spell Visual

`Extra3`: Speed/Time

`Extra4`: Trigger Param (on target)

* **238 - AI_GROUP_UNIT_NO_LEAVECOMBAT_STATE_RESTORE - (Unit(s) Set "No LeaveCombat State Restore" flag)**

**Description:** The specified unit sets (1) or unsets (0) the "No LeaveCombat State Restore" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **239 - AI_GROUP_OBJECT_STRINGID - (Set the string ID for object(s))**

**Description:**

`Unit`

`StringId`

`Extra2`: StringID slot 0 or 1?

* **240 - AI_GROUP_OBJECT_STRINGID_RESET - (Reset the string ID for object(s))**

**Description:**

`Unit`

`Extra2`: StringID slot 0 or 1?

* **241 - AI_GROUP_UNIT_DESPAWN_PERSISTENT_AURA_OBJECTS - (Unit(s) despawn persistent area aura objects)**

**Description:**

`Unit`

`Extra0`: Radius

* **242 - AI_GROUP_UNIT_DEFAULT_MOUNT - (Unit(s) set the default mount)**

**Description:** The specified unit changes its default mount to the provided one.

`Unit`

`Extra2`: (Creature) Mount Creature

* **243 - AI_GROUP_UNIT_DEFAULT_MOUNT_RESET - (Unit(s) reset the default mount)**

**Description:** The specified unit changes its default mount to the original one.

`Unit`

* **244 - AI_GROUP_ABORT_ACTION_SET_FOUND_STRINGID - (Abort action set if stringID is found)**

**Description:** The action set is aborted if the StringID is found.

`StringId`

`Extra0`

* **245 - AI_GROUP_UNSUPPRESS_NPC_GREETINGS - (NPC Greetings - Un-Suppress them)**

**Description:**

*No parameters*

* **246 - AI_GROUP_SUPPRESS_NPC_GREETINGS - (NPC Greetings - Suppress Them)**

**Description:**

*No parameters*

* **247 - AI_GROUP_UNIT_CLEAR_BOSS_EMOTES - (Unit(s) clears boss emotes)**

**Description:**

`Unit`

`Extra0`

* **248 - AI_GROUP_UNIT_CLEAR_BOSS_EMOTES_ZONE - (Unit(s) clears boss emotes for the zone)**

**Description:**

`Unit`

`Extra4`: (Zone)

* **249 - AI_GROUP_UNIT_CLEAR_BOSS_EMOTES_PLAYER - (Unit(s) clears boss emotes for a player)**

**Description:**

`Unit`

* **250 - AI_GROUP_UNIT_INTERACT_WHILE_HOSTILE - (Unit(s) Set Interact While Hostile)**

**Description:** The specified unit sets (1) or unsets (0) the "Interact While Hostile" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **251 - AI_GROUP_UNIT_INTERACT_WHILE_HOSTILE_RESET - (Unit(s) Reset Interact While Hostile)**

**Description:** The specified unit resets the "Interact While Hostile" flag to its default value.

`Unit`

* **252 - AI_GROUP_UNIT_MODEL_HIGHLIGHT_SUPPRESSION - (Unit(s) set the model highlight suppression)**

**Description:** The specified unit sets (1) or unsets (0) the "model highlight suppression" flag.

`Unit`

`Extra2`: 1 = set, 0 = unset

* **253 - AI_GROUP_UNIT_MODEL_HIGHLIGHT_SUPPRESSION_RESET - (Unit(s) reset the model highlight suppression)**

**Description:** The specified unit resets the "model highlight suppression" flag to its default value.

`Unit`

* **254 - AI_GROUP_FOLLOW_TAXI_PATH - (Follow a taxi path)**

**Description:**

`MoveSpeed`

`LinearPath`

`Extra2`: (Taxi Path)

`Extra3`: Speed Multiplier

`Extra4`: (Options) Options

* **255 - AI_GROUP_FOLLOW_TAXI_PATH_RELATIVE - (Follow a taxi path relative)**

**Description:**

`MoveSpeed`

`LinearPath`

`Extra0`: rotate angle (degs)

`Extra1`: rotate pitch (degs)

`Extra2`: (Taxi Path)

`Extra3`: Speed Multiplier

`Extra4`: (Options) Options

* **256 - AI_GROUP_START_DUNGEON_ENCOUNTER - (Start a Dungeon Encounter)**

**Description:**

`Extra2`: (Dungeon Encounter) Dungeon Encounter

* **257 - AI_GROUP_END_DUNGEON_ENCOUNTER - (End a Dungeon Encounter)**

**Description:**

`Extra2`: (Dungeon Encounter) Dungeon Encounter

`Extra4`: 1 = success, 0 = unsuccessful

**^ 4.3.4**
---

* **258 - AI_GROUP_UNIT_WILD_BATTLEPET_LEVEL - (Unit(s) set Wild BattlePet Level)**

`Unit`

`Extra2`: Level

* **259 - AI_GROUP_UNIT_WILD_BATTLEPET_LEVEL_RESET - (Unit(s) reset Wild BattlePet Level)**

`Unit`

* **260 - AI_GROUP_UNIT_TRACK_PLAYER_STAT - (Unit(s) track player stat)**

`Unit`

`Extra2`: WorldStateUI

`Extra4`: Value

* **261 - AI_GROUP_UNIT_CANNOT_PENETRATE_WATER - (Set "Cannot Penetrate Water" flag for unit(s) in the group)**

`Unit`

`Extra2`: 1 = set, 0 = unset

* **262 - AI_GROUP_UNIT_CANNOT_PENETRATE_WATER_RESET - (Reset "Cannot Penetrate Water" flag for unit(s) in the group)**

`Unit`

* **263 - AI_GROUP_UNIT_DESPAWN_STRINGID - (Unit(s) Despawn units/objects matching string ID)**

`Unit`

`StringId`

`Extra0`: StringID Search Radius

* **264 - AI_GROUP_UNIT_SET_SAFE_LOCATION - (Unit(s) Set Safe Location)**

`StringId`

* **265 - AI_GROUP_UNIT_TREAT_UNIT_AS_RAID_UNIT - (Set "Treat Unit As Raid Unit" flag for unit(s))**

`Unit`

`Extra2`: 1 = set, 0 = unset

* **266 - AI_GROUP_UNIT_TREAT_UNIT_AS_RAID_UNIT_RESET - (Reset "Treat Unit As Raid Unit" flag for unit(s))**

`Unit`

* **267 - AI_GROUP_UNIT_DESPAWN_SUMMONED_AREA_TRIGGERS - (Unit(s) Despawn all summoned area triggers)**

`Unit`

`Extra0`: Within a radius of

* **268 - AI_GROUP_UNIT_ADD_PERMANENT_WORLD_EFFECT - (Add permanent World Effect to unit(s))**

`Unit`

`Extra2`: (World Effect) World Effect ID

* **269 - AI_GROUP_UNIT_REMOVE_PERMANENT_WORLD_EFFECT - (Remove permanent World Effect from unit(s))**

`Unit`

`Extra2`: (World Effect) World Effect ID

* **270 - AI_GROUP_UNIT_CAST_WITH_POINTS_OTHER_UNIT - (Unit(s) tell some other unit to cast a spell with points)**

`Unit`

`StringId`

`Extra0`: StringID Search Radius

`Extra2`: (Spell) Spell

`Extra3`: Points

`Extra4`: (Options (AI Cast)) options

* **271 - AI_GROUP_UNIT_SET_ANCHOR_POINT - (Unit(s) Set Anchor Point)**

`Unit`

* **272 - AI_GROUP_CIRCLE_UNIT - (Circle a Unit)**

`TimeA`

`MoveSpeed`

`StringId`

`Extra0`: StringID Search Radius

`Extra1`: RadiusMin

`Extra2`: +1 cclock, +2 rand dir

`Extra3`: Speed Multiplier

`Extra4`: Max Radius (optional for randomness)

* **273 - AI_GROUP_RUN_SPELL_SCRIPT - (Run a spell script)**

`Point`

`StringId`

`Extra2`: (Spell Script) script

`Extra3`: param (passed to script)

* **274 - AI_GROUP_TURN_IN_PLACE_DEGREES - (Turn in Place(Degrees))**

`Unit`

`Extra2`: 0 = right, 1 = left, 2 = random

`Extra3`: Speed % ( 1 = slowest, 100 = fastest

`Extra4`: Total Degrees

* **275 - AI_GROUP_TURN_IN_PLACE_TIMED - (Turn in Place(Timed))**

`Unit`

`TimeA`

`TimeB`

`Extra2`: 0 = right, 1 = left, 2 = random

`Extra3`: Speed % ( 1 = slowest, 100 = fastest

* **276 - AI_GROUP_UNIT_PREFER_UNENGAGED_TARGETS - (Set "Prefer Unengaged Targets" flag for unit(s) in the group)**

`Unit`

`Extra2`: 1 = set, 0 = unset

* **277 - AI_GROUP_UNIT_GENERATE_SPAWNGROUP_EVENT - (Unit(s) in the group generates a spawngroup event)**

`Unit`

`StringId`

`Extra0`: Event radius

`Extra2`: (Event)

* **278 - AI_GROUP_PUSH_ACTIONSET - (Push Actionset)**

`StringId`

`Extra0`: Search radius

`Extra2`: (AIActionset) ActionSetID

**^ 6.0.1 Build 18125**
---

* **279 - AI_GROUP_MOVE_ON_PATH_GRAPH_TO_POINT - (Move on path graph to point)**

`Point`

`MoveSpeed`

`StringId`

`Extra0`: Named point search dist

`Extra1`: Approach dist(yds)

`Extra2`: (Spell Script) Position Script

`Extra3`: Speed Multiplier

`Extra4`: (AI Graph Props) GraphID 0=automatic

* **280 - AI_GROUP_TRIGGER_ACTIONS_ON_SELF - (Trigger actions on self)**

`Unit`

`Extra2`: Trigger Param

* **281 - AI_GROUP_UNIT_EJECT_PASSENGER - (Unit(s) eject passenger)**

`Unit`

`Extra2`: Passenger Index (1 based index, 0 for all)

* **282 - AI_GROUP_PERFORM_ACTIONSET - (Perform actionset)**

`Extra2`: (AIActionset)

`Extra4`: (Condition)

* **283 - AI_GROUP_UNIT_PAUSE_SPELL_COOLDOWNS - (Unit(s) Pause Spell Cooldowns)**

`Unit`

* **284 - AI_GROUP_UNIT_RESUME_SPELL_COOLDOWNS - (Unit(s) Resume Spell Cooldowns)**

`Unit`

* **285 - AI_GROUP_UNIT_TRIGGER_SPELL_CATEGORY_COOLDOWN - (Unit(s) Trigger a Spell Category Cooldown)**

`Unit`

`Extra2`: (Spell Category) Category

`Extra3`: Duration (sec)

* **286 - AI_GROUP_UNIT_PLAY_SOUND_ON_ITSELF_SPEAKERBOT - (Unit(s) Plays a sound on itself [Speakerbot])**

`Unit`

`Extra0`

`Extra2`: (Sound)

* **287 - AI_GROUP_UNIT_STOP_SPEAKERBOT_SOUND - (Unit(s) Stops the [Speakerbot] sound it is playing)**

`Unit`

`Extra0`

**^ 6.0.3 Build 19342**<br>
**^ 6.1.2 Build 19865**<br>
**^ 6.2.0 Build 20253**<br>
---

* **288 - AI_GROUP_UNIT_BECOME_PERSONAL_INVIS_CLONE - (Unit(s) Becomes a personal invis clone for triggering player)**

`Unit`

* **289 - AI_GROUP_MOVE_ON_PATH_GRAPH_TO_GUID - (Move on path graph to unit or game object)**

`TimeA`

`MoveSpeed`

`StringId`

`Extra0`: StringID Search Radius

`Extra1`: Approach Dist(yds)

`Extra2`: +1 ignore target bounds

`Extra3`: Speed Multiplier

`Extra4`: (AI Graph Props) AI Graph ID. 0=auto

* **290 - AI_GROUP_MOVE_ON_PATH_GRAPH_MULTIPLE_POINTS - (Move on path graph - multiple points)**

`Path`

`MoveSpeed`

`LinearPath`

`Extra2`: (Options (((#44)))) Options

`Extra3`: Speed Multiplier

`Extra4`: (AI Graph Props) AI Graph ID. 0=auto

* **291 - AI_GROUP_UNIT_NEVER_EVADE - (Unit(s) "Never Evade" flag)**

`Unit`

`Extra2`: 1 = set, 0 = unset

* **292 - AI_GROUP_UNIT_NEVER_EVADE_RESET - (Reset Unit(s) "Never Evade" flag)**

`Unit`

* **293 - AI_GROUP_UNIT_DONT_LEAVE_COMBAT - (Unit(s) Set "Don't leave combat" flag)**

`Unit`

`Extra2`: 1 = set, 0 = unset

* **294 - AI_GROUP_UNIT_CANCEL_CURRENT_SPELL - (Unit(s) Cancel Current Spell)**

`Unit`

* **295 - AI_GROUP_UNIT_SAY_GAME_REGION - (Unit(s) say something to the entire game region)**

`Unit`

`Extra2`: (Text)

* **296 - AI_GROUP_UNIT_SAY_GAME_REGION_RANDOM - (Unit(s) say something random to the entire game region)**

`Unit`

`Extra2`: (Random Text)

* **297 - AI_GROUP_UNIT_YELL_GAME_REGION - (Unit(s) yell something to the entire game region)**

`Unit`

`Extra2`: (Text)

* **298 - AI_GROUP_UNIT_YELL_GAME_REGION_RANDOM - (Unit(s) yell something random to the entire game region)**

`Unit`

`Extra2`: (Random Text)

* **299 - AI_GROUP_COMBAT_POSITION - (Combat Position)**

`StringId`

`Extra0`: StringID Search Radius

`Extra1`: Other Object Search Dist

`Extra2`: (Options (((#51))))

`Extra4`: (Combat Positioning)

* **300 - AI_GROUP_COMBAT_CHASE - (Combat Chase)**

`StringId`

`Extra0`: StringID Search Radius

`Extra1`

`Extra2`: (Options (((#49)))) options

* **301 - AI_GROUP_UNIT_DONT_DISMISS_ON_FLYING_MOUNT - (Set "Don't Dismiss On Flying Mount" for unit(s))**

`Unit`

`Extra2`: 1 = set, 0 = unset

* **302 - AI_GROUP_UNIT_DONT_DISMISS_ON_FLYING_MOUNT_RES - (Reset "Don't Dismiss On Flying Mount" for unit(s))**

`Unit`

**^ 7.3.5 Build 25717**
---

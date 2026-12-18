-- Quests 55639 (Alliance) and 59949 (Horde) "The Scarab Cocoons"

-- Quest starters & enders
DELETE FROM `creature_queststarter` WHERE `id` IN (156803, 167225) AND `quest` IN (55639, 59949);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(156803, 55639),
(167225, 59949);

DELETE FROM `creature_questender` WHERE `id` IN (156807, 245394, 167212) AND `quest` IN (55639, 59949);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(156807, 55639),
(245394, 55639),
(167212, 59949);

-- GameObject templates (Thick Cocoon)
UPDATE `gameobject_template` SET `Data1` = 55639, `ContentTuningId` = 0, `AIName` = 'SmartGameObjectAI' WHERE `entry` = 339568;
UPDATE `gameobject_template` SET `Data1` = 59949, `displayId` = 10461, `ContentTuningId` = 0, `AIName` = 'SmartGameObjectAI' WHERE `entry` = 350796;

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (339568, 350796);
INSERT INTO `gameobject_template_addon` (`entry`, `flags`) VALUES
(339568, 0),
(350796, 0);

-- Creature templates (Ralia & Crenna)
UPDATE `creature_template` SET `faction` = 35, `unit_flags` = 768, `unit_flags2` = 2048, `AIName` = '' WHERE `entry` = 156929;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 167254;

-- Spellclick spells for Ralia & Crenna
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (156929, 167254);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(156929, 312463, 1, 0),
(167254, 325531, 1, 0);

-- SmartAI: Hrun (156900) summon Ralia/Crenna on death
DELETE FROM `smart_scripts` WHERE `entryorguid` = 156900 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(156900, 0, 0, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 12, 156929, 1, 300000, 0, 0, 8, 0, 0, 0, 73, -2134, -30, 0, 'Hrun - On death - Summon Ralia (Alliance)'),
(156900, 0, 1, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 12, 167254, 1, 300000, 0, 0, 8, 0, 0, 0, 74, -2134, -30, 0, 'Hrun - On death - Summon Crenna (Horde)');

-- SmartScene: scenes 2379 (Alliance) and 2491 (Horde)
UPDATE `scene_template` SET `ScriptName` = 'SmartScene' WHERE `SceneId` IN (2379, 2491);

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (156929, 167254) AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (2379, 2491) AND `source_type` = 10;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2379, 10, 0, 1, 81, 0, 100, 0, 0, 0, 0, 0, 134, 312548, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Scene 2379 - On complete - Cast Teleport 312548 on invoker'),
(2379, 10, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 33, 156929, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Scene 2379 - Link - Give kill credit Ralia (156929)'),
(2379, 10, 2, 3, 80, 0, 100, 0, 0, 0, 0, 0, 134, 312548, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Scene 2379 - On cancel - Cast Teleport 312548 on invoker'),
(2379, 10, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 33, 156929, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Scene 2379 - Link - Give kill credit Ralia (156929)'),
(2491, 10, 0, 1, 81, 0, 100, 0, 0, 0, 0, 0, 134, 312548, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Scene 2491 - On complete - Cast Teleport 312548 on invoker'),
(2491, 10, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 33, 167254, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Scene 2491 - Link - Give kill credit Crenna (167254)'),
(2491, 10, 2, 3, 80, 0, 100, 0, 0, 0, 0, 0, 134, 312548, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Scene 2491 - On cancel - Cast Teleport 312548 on invoker'),
(2491, 10, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 33, 167254, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Scene 2491 - Link - Give kill credit Crenna (167254)');

-- SmartAI: Cocoons (339568, 350796)
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (339568, 350796) AND `source_type` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param_string`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `action_param7`, `action_param_string`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_param_string`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(339568, 1, 0, 0, 20, 0, 100, 0, 0, 0, 0, 0, 0, '', 12, 160964, 1, 30000, 0, 0, 0, 0, '', 1, 0, 0, 0, 0, '', 0, 0, 0, 0, 'Thick Cocoon (Alliance) - On Use - Summon Freed Expedition Member'),
(350796, 1, 0, 0, 20, 0, 100, 0, 0, 0, 0, 0, 0, '', 12, 167244, 1, 30000, 0, 0, 0, 0, '', 1, 0, 0, 0, 0, '', 0, 0, 0, 0, 'Thick Cocoon (Horde) - On Use - Summon Freed Expedition Member');

-- SmartAI: Freed Expedition Members (160964, 167244)
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (160964, 167244) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param_string`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `action_param7`, `action_param_string`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_param_string`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(160964, 0, 0, 0, 1, 0, 100, 0, 0, 0, 0, 0, 0, '', 1, 0, 0, 0, 0, 0, 0, 0, '', 1, 0, 0, 0, 0, '', 0, 0, 0, 0, 'Freed Expedition Member (Alliance) - On Spawn - Say Random Text'),
(160964, 0, 1, 0, 1, 0, 100, 0, 2000, 2000, 0, 0, 0, '', 5, 2, 0, 0, 0, 0, 0, 0, '', 1, 0, 0, 0, 0, '', 0, 0, 0, 0, 'Freed Expedition Member (Alliance) - 2s - Emote Bow'),
(160964, 0, 2, 0, 1, 0, 100, 0, 3000, 3000, 0, 0, 0, '', 41, 1000, 0, 0, 0, 0, 0, 0, '', 1, 0, 0, 0, 0, '', 0, 0, 0, 0, 'Freed Expedition Member (Alliance) - 3s - Despawn'),
(167244, 0, 0, 0, 1, 0, 100, 0, 0, 0, 0, 0, 0, '', 1, 0, 0, 0, 0, 0, 0, 0, '', 1, 0, 0, 0, 0, '', 0, 0, 0, 0, 'Freed Expedition Member (Horde) - On Spawn - Say Random Text'),
(167244, 0, 1, 0, 1, 0, 100, 0, 2000, 2000, 0, 0, 0, '', 5, 2, 0, 0, 0, 0, 0, 0, '', 1, 0, 0, 0, 0, '', 0, 0, 0, 0, 'Freed Expedition Member (Horde) - 2s - Emote Bow'),
(167244, 0, 2, 0, 1, 0, 100, 0, 3000, 3000, 0, 0, 0, '', 41, 1000, 0, 0, 0, 0, 0, 0, '', 1, 0, 0, 0, 0, '', 0, 0, 0, 0, 'Freed Expedition Member (Horde) - 3s - Despawn');

-- Conditions: faction checks for Hrun SmartAI and Ralia/Crenna spellclick
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 156900;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 0 AND `SourceEntry` IN (156929, 167254);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 156900, 0, 0, 6, 0, 469, 0, 0, '', 0, 0, 0, '', 'Hrun summon Ralia - Alliance only'),
(22, 2, 156900, 0, 0, 6, 0, 67, 0, 0, '', 0, 0, 0, '', 'Hrun summon Crenna - Horde only'),
(15, 0, 156929, 0, 0, 6, 0, 469, 0, 0, '', 0, 0, 0, '', 'Spellclick Ralia - Alliance only'),
(15, 0, 167254, 0, 0, 6, 0, 67, 0, 0, '', 0, 0, 0, '', 'Spellclick Crenna - Horde only');

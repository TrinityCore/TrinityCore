--
SET @SPAWN_GROUP_ID := 423; -- 7

--
-- Razorgore
--

DELETE FROM `spell_script_names` WHERE `ScriptName` IN (
'spell_razorgore_calm_dragonkin',
'spell_razorgore_dragon_orb',
'spell_razorgore_possess_cosmetic',
'spell_razorgore_possess');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(19872, 'spell_razorgore_calm_dragonkin'),
(19869, 'spell_razorgore_dragon_orb'),
(23014, 'spell_razorgore_possess_cosmetic'),
(19832, 'spell_razorgore_possess');

UPDATE `spell_script_names` SET `ScriptName` = 'spell_razorgore_destroy_egg' WHERE `ScriptName` = 'spell_egg_event';

DELETE FROM `creature_text` WHERE `CreatureID` = 12435;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(12435,0,0,"You'll pay for forcing me to do this!",14,0,100,0,0,8275,9961,0,"Razorgore SAY_EGGS_BREAK_1"),
(12435,0,1,"Fools! These eggs are more precious than you know!",14,0,100,0,0,8276,9962,0,"Razorgore SAY_EGGS_BREAK_2"),
(12435,0,2,"No - not another one! I'll have your heads for this atrocity!",14,0,100,0,0,8277,9963,0,"Razorgore SAY_EGGS_BREAK_3"),
(12435,1,0,"If I fall into the abyss, I'll take all of you mortals with me!",14,0,100,0,0,8278,9591,0,"Razorgore SAY_DEATH"),
(12435,2,0,"I'm free!  That device shall never torment me again!",14,0,100,0,0,0,7980,0,"Razorgore SAY_FREE");

DELETE FROM `creature_text` WHERE `CreatureID` = 14459;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(14459,0,0,"%s flee as the controlling power of the orb is drained.",16,0,100,0,0,0,9592,2,"Nefarian's Troops SAY_FLEE");

UPDATE `creature_template` SET `ScriptName` = 'npc_nefarians_troops' WHERE `entry` = 14459;

UPDATE `creature_template` SET `ScriptName` = 'npc_blackwing_orb_trigger' WHERE `entry` = 14449;

UPDATE `creature_template` SET `ScriptName` = 'npc_blackwing_spell_marker' WHERE `entry` = 16604;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (19873,19832,23031,23032,20037,20038,23018,23014,23024);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,3,19873,0,0,31,0,5,177807,0,0,0,0,"","Group 0: Spell 'Destroy Egg' (Effect 0, 1) targets object 'Black Dragon Egg'"),
(13,5,19832,0,0,31,0,3,12435,0,0,0,0,"","Group 0: Spell 'Possess' (Effect 0, 2) targets creature 'Razorgore the Untamed'"),
(13,1,23031,0,0,31,0,3,12435,0,0,0,0,"","Group 0: Spell 'Cancel Bob Possession' (Effect 0) targets creature 'Razorgore the Untamed'"),
(13,1,23032,0,0,31,0,3,12416,0,0,0,0,"","Group 0: Spell 'Nefarian's Troops Flee' (Effect 0) targets creature 'Blackwing Legionnaire'"),
(13,1,23032,0,1,31,0,3,12420,0,0,0,0,"","Group 1: Spell 'Nefarian's Troops Flee' (Effect 0) targets creature 'Blackwing Mage'"),
(13,1,23032,0,2,31,0,3,12422,0,0,0,0,"","Group 2: Spell 'Nefarian's Troops Flee' (Effect 0) targets creature 'Death Talon Dragonspawn'"),
(13,1,20037,0,0,31,0,3,16604,0,0,0,0,"","Group 0: Spell 'Explode Orb Effect' (Effect 0) targets creature 'Blackwing Spell Marker'"),
(13,2,20037,0,0,31,0,5,177808,0,0,0,0,"","Group 0: Spell 'Explode Orb Effect' (Effect 1) targets object 'Orb of Domination'"),
(13,1,20038,0,0,31,0,4,0,0,0,0,0,"","Group 0: Spell 'Explosion' (Effect 0) targets players"),
(13,1,20038,0,1,31,0,3,12416,0,0,0,0,"","Group 1: Spell 'Explosion' (Effect 0) targets creature 'Blackwing Legionnaire'"),
(13,1,20038,0,2,31,0,3,12420,0,0,0,0,"","Group 2: Spell 'Explosion' (Effect 0) targets creature 'Blackwing Mage'"),
(13,1,20038,0,3,31,0,3,12422,0,0,0,0,"","Group 3: Spell 'Explosion' (Effect 0) targets creature 'Death Talon Dragonspawn'"),
(13,2,20038,0,0,31,0,5,177807,0,0,0,0,"","Group 0: Spell 'Explosion' (Effect 1) targets object 'Black Dragon Egg'"),
(13,1,23018,0,0,31,0,3,14449,0,0,0,0,"","Group 0: Spell 'Use Dragon Orb' (Effect 0) targets creature 'Blackwing Orb Trigger'"),
(13,1,23014,0,0,31,0,3,12435,0,0,0,0,"","Group 0: Spell 'Possess' (Effect 0) targets creature 'Razorgore the Untamed'"),
(13,3,23024,0,0,31,0,3,14449,0,0,0,0,"","Group 0: Spell 'Fireball' (Effect 0, 1) targets creature 'Blackwing Orb Trigger'");

UPDATE `gameobject_template` SET `ScriptName` = '' WHERE `entry` = 177808;

UPDATE `gameobject` SET `spawntimesecs` = 604800 WHERE `id` IN (177807,177808);

UPDATE `creature` SET `spawntimesecs` = 604800 WHERE `id` = 14449;

DELETE FROM `instance_spawn_groups` WHERE `spawnGroupId` = 59;

DELETE FROM `spawn_group_template` WHERE `groupId` BETWEEN @SPAWN_GROUP_ID+0 AND @SPAWN_GROUP_ID+6;
INSERT INTO `spawn_group_template` (`groupId`, `groupName`, `groupFlags`) VALUES
(@SPAWN_GROUP_ID+0,"Blackwing Lair - Razorgore the Untamed",4), -- 423
(@SPAWN_GROUP_ID+1,"Blackwing Lair - Grethok the Controller",4), -- 424
(@SPAWN_GROUP_ID+2,"Blackwing Lair - Blackwing Guardsman 000",4), -- 425
(@SPAWN_GROUP_ID+3,"Blackwing Lair - Blackwing Guardsman 001",4), -- 426
(@SPAWN_GROUP_ID+4,"Blackwing Lair - Blackwing Orb Trigger",4), -- 427
(@SPAWN_GROUP_ID+5,"Blackwing Lair - Black Dragon Eggs",4), -- 428
(@SPAWN_GROUP_ID+6,"Blackwing Lair - Orb of Domination",4); -- 429

UPDATE `spawn_group` SET `groupId` = @SPAWN_GROUP_ID+0 WHERE `spawnId` = 84388 AND `spawnType` = 0;
UPDATE `spawn_group` SET `groupId` = @SPAWN_GROUP_ID+1 WHERE `spawnId` = 84567 AND `spawnType` = 0;
UPDATE `spawn_group` SET `groupId` = @SPAWN_GROUP_ID+2 WHERE `spawnId` = 128886 AND `spawnType` = 0;
UPDATE `spawn_group` SET `groupId` = @SPAWN_GROUP_ID+3 WHERE `spawnId` = 128887 AND `spawnType` = 0;

DELETE FROM `spawn_group` WHERE `spawnId` = 61706 AND `spawnType` = 0;
INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(@SPAWN_GROUP_ID+4,0,61706);

DELETE FROM `spawn_group` WHERE `spawnId` IN (74165,74166,74167,74168,74169,74170,74171,74172,74173,74174,74175,74176,74177,74178,74179,74180,74181,74182,74183,74184,74185,74186,74187,74188,74189,74190,74191,74192,74193,74194,67867) AND `spawnType` = 1;
INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(@SPAWN_GROUP_ID+5,1,74165),
(@SPAWN_GROUP_ID+5,1,74166),
(@SPAWN_GROUP_ID+5,1,74167),
(@SPAWN_GROUP_ID+5,1,74168),
(@SPAWN_GROUP_ID+5,1,74169),
(@SPAWN_GROUP_ID+5,1,74170),
(@SPAWN_GROUP_ID+5,1,74171),
(@SPAWN_GROUP_ID+5,1,74172),
(@SPAWN_GROUP_ID+5,1,74173),
(@SPAWN_GROUP_ID+5,1,74174),
(@SPAWN_GROUP_ID+5,1,74175),
(@SPAWN_GROUP_ID+5,1,74176),
(@SPAWN_GROUP_ID+5,1,74177),
(@SPAWN_GROUP_ID+5,1,74178),
(@SPAWN_GROUP_ID+5,1,74179),
(@SPAWN_GROUP_ID+5,1,74180),
(@SPAWN_GROUP_ID+5,1,74181),
(@SPAWN_GROUP_ID+5,1,74182),
(@SPAWN_GROUP_ID+5,1,74183),
(@SPAWN_GROUP_ID+5,1,74184),
(@SPAWN_GROUP_ID+5,1,74185),
(@SPAWN_GROUP_ID+5,1,74186),
(@SPAWN_GROUP_ID+5,1,74187),
(@SPAWN_GROUP_ID+5,1,74188),
(@SPAWN_GROUP_ID+5,1,74189),
(@SPAWN_GROUP_ID+5,1,74190),
(@SPAWN_GROUP_ID+5,1,74191),
(@SPAWN_GROUP_ID+5,1,74192),
(@SPAWN_GROUP_ID+5,1,74193),
(@SPAWN_GROUP_ID+5,1,74194),
(@SPAWN_GROUP_ID+6,1,67867);

DELETE FROM `creature_formations` WHERE `leaderGUID` = 84388;
INSERT INTO `creature_formations` (`leaderGUID`, `memberGUID`, `dist`, `angle`, `groupAI`, `point_1`, `point_2`) VALUES
(84388,84388,0,0,3,0,0),
(84388,84567,0,0,3,0,0),
(84388,128886,0,0,3,0,0),
(84388,128887,0,0,3,0,0);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 12557 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(12557,0,0,0,37,0,100,0,0,0,0,0,0,116,4,0,0,0,0,0,1,0,0,0,0,0,0,0,0,"Grethok the Controller - On AI Initialize - Set Corpse Delay"),
(12557,0,1,0,60,0,100,1,6000,6000,0,0,0,11,23018,0,0,0,0,0,1,0,0,0,0,0,0,0,0,"Grethok the Controller - On Update - Cast 'Use Dragon Orb' (No Repeat)"),
(12557,0,2,0,4,0,100,0,0,0,0,0,0,1,0,0,1,0,0,0,7,0,0,0,0,0,0,0,0,"Grethok the Controller - On Aggro - Say Line 0"),
(12557,0,3,0,0,0,100,0,10000,15000,15000,25000,0,11,13747,0,0,0,0,0,1,0,0,0,0,0,0,0,0,"Grethok the Controller - In Combat - Cast 'Slow'"),
(12557,0,4,0,0,0,100,0,5000,10000,20000,30000,0,11,14515,0,0,0,0,0,6,0,0,0,0,0,0,0,0,"Grethok the Controller - In Combat - Cast 'Dominate Mind'"),
(12557,0,5,0,0,0,100,0,0,5000,5000,10000,0,11,22272,0,0,0,0,0,2,0,0,0,0,0,0,0,0,"Grethok the Controller - In Combat - Cast 'Arcane Missiles'"),
(12557,0,6,0,0,0,100,0,15000,20000,25000,35000,0,11,22274,0,0,0,0,0,5,0,0,0,0,0,0,0,0,"Grethok the Controller - In Combat - Cast 'Greater Polymorph'");

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 14456;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 14456 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(14456,0,0,0,0,0,100,0,10000,15000,10000,15000,0,11,15284,0,0,0,0,0,2,0,0,0,0,0,0,0,0,"Blackwing Guardsman - In Combat - Cast 'Cleave'"),
(14456,0,1,0,0,0,100,0,5000,10000,10000,20000,0,11,15580,0,0,0,0,0,2,0,0,0,0,0,0,0,0,"Blackwing Guardsman - In Combat - Cast 'Strike'"),
(14456,0,2,0,0,0,100,0,5000,15000,20000,30000,0,11,23967,0,0,0,0,0,2,0,0,0,0,0,0,0,0,"Blackwing Guardsman - In Combat - Cast 'Dragonbane'");

UPDATE `creature_template` SET `speed_walk` = 1, `AIName` = 'SmartAI' WHERE `entry` = 12416;
UPDATE `creature_template` SET `speed_walk` = 1, `AIName` = 'SmartAI' WHERE `entry` = 12420;
UPDATE `creature_template` SET `speed_walk` = 0.8888879776, `AIName` = 'SmartAI' WHERE `entry` = 12422;

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (12416,12420,12422) AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 1241600 AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(12416,0,0,0,37,0,100,0,0,0,0,0,0,116,5,0,0,0,0,0,1,0,0,0,0,0,0,0,0,"Blackwing Legionnaire - On AI Initialize - Set Corpse Delay"),
(12416,0,1,0,11,0,100,0,0,0,0,0,0,38,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,"Blackwing Legionnaire - On Spawn - Set In Combat With Zone"),
(12416,0,2,0,0,0,100,0,10000,15000,10000,15000,0,11,15284,0,0,0,0,0,2,0,0,0,0,0,0,0,0,"Blackwing Legionnaire - In Combat - Cast 'Cleave'"),
(12416,0,3,0,0,0,100,0,5000,10000,10000,20000,0,11,15580,0,0,0,0,0,2,0,0,0,0,0,0,0,0,"Blackwing Legionnaire - In Combat - Cast 'Strike'"),
(12416,0,4,0,0,0,100,0,5000,15000,20000,30000,0,11,23967,0,0,0,0,0,2,0,0,0,0,0,0,0,0,"Blackwing Legionnaire - In Combat - Cast 'Dragonbane'"),
(12416,0,5,0,8,0,100,0,23032,0,0,0,0,80,1241600,2,0,0,0,0,1,0,0,0,0,0,0,0,0,"Blackwing Legionnaire - On Spellhit 'Nefarian's Troops Flee' - Run Script"),
(12416,0,6,0,7,0,100,0,0,0,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,"Blackwing Legionnaire - On Evade - Despawn"),

(12420,0,0,0,37,0,100,0,0,0,0,0,0,116,5,0,0,0,0,0,1,0,0,0,0,0,0,0,0,"Blackwing Mage - On AI Initialize - Set Corpse Delay"),
(12420,0,1,0,11,0,100,0,0,0,0,0,0,38,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,"Blackwing Mage - On Spawn - Set In Combat With Zone"),
(12420,0,2,0,0,0,100,0,0,0,3000,4000,0,11,17290,64,0,0,0,0,2,0,0,0,0,0,0,0,0,"Blackwing Mage - In Combat CMC - Cast 'Fireball'"),
(12420,0,3,0,0,0,100,0,10000,15000,10000,15000,0,11,22271,0,0,0,0,0,1,0,0,0,0,0,0,0,0,"Blackwing Mage - In Combat - Cast 'Arcane Explosion'"),
(12420,0,4,0,8,0,100,0,23032,0,0,0,0,80,1241600,2,0,0,0,0,1,0,0,0,0,0,0,0,0,"Blackwing Mage - On Spellhit 'Nefarian's Troops Flee' - Run Script"),
(12420,0,5,0,7,0,100,0,0,0,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,"Blackwing Mage - On Evade - Despawn"),

(12422,0,0,0,37,0,100,0,0,0,0,0,0,116,5,0,0,0,0,0,1,0,0,0,0,0,0,0,0,"Death Talon Dragonspawn - On AI Initialize - Set Corpse Delay"),
(12422,0,1,0,11,0,100,0,0,0,0,0,0,38,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,"Death Talon Dragonspawn - On Spawn - Set In Combat With Zone"),
(12422,0,2,0,0,0,100,0,10000,15000,10000,15000,0,11,15284,0,0,0,0,0,2,0,0,0,0,0,0,0,0,"Death Talon Dragonspawn - In Combat - Cast 'Cleave'"),
(12422,0,3,0,0,0,100,0,5000,10000,10000,20000,0,11,15580,0,0,0,0,0,2,0,0,0,0,0,0,0,0,"Death Talon Dragonspawn - In Combat - Cast 'Strike'"),
(12422,0,4,0,0,0,100,0,5000,15000,20000,30000,0,11,23967,0,0,0,0,0,2,0,0,0,0,0,0,0,0,"Death Talon Dragonspawn - In Combat - Cast 'Dragonbane'"),
(12422,0,5,0,8,0,100,0,23032,0,0,0,0,80,1241600,2,0,0,0,0,1,0,0,0,0,0,0,0,0,"Death Talon Dragonspawn - On Spellhit 'Nefarian's Troops Flee' - Run Script"),
(12422,0,6,0,7,0,100,0,0,0,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,"Death Talon Dragonspawn - On Evade - Despawn"),
-- Based on a movie, can't find the position in sniff
(1241600,9,0,0,0,0,100,0,0,0,0,0,0,8,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,"Blackwing Legionnaire - On Script - Set Reactstate Passive"),
(1241600,9,1,0,0,0,100,0,0,0,0,0,0,69,0,0,0,0,0,0,8,0,0,0,0,-7556.33,-1025.77,408.49,0,"Blackwing Legionnaire - On Script - Move To Position"),
(1241600,9,2,0,0,0,100,0,10000,10000,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,"Blackwing Legionnaire - On Script - Despawn");

UPDATE `creature_template` SET `mingold` = 0, `maxgold` = 0 WHERE `entry` IN (12557,14456,12416,12420);

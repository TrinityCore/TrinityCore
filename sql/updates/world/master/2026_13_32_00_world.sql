-- Alliance hunter introduction: A Hunter's Trap (59355), Hunting the Stalker
-- (59356) and The Art of Taming (60168).
-- Retail build71263, capture SHA2566607bf3419655f5e5e74f714c9be94bd67f73aa380a74ad30a95538efb953d45.
-- Preserve native quest objectives, reward spells321159/321186 and tame/dismiss criteria.

INSERT IGNORE INTO `quest_template_addon` (`ID`) VALUES (59355),(59356),(60168);
UPDATE `quest_template_addon` SET `AllowableClasses`=4,`PrevQuestID`=55882 WHERE `ID`=59355;
UPDATE `quest_template_addon` SET `AllowableClasses`=4,`PrevQuestID`=59355,`SourceSpellID`=321163,
 `ScriptName`='quest_hunting_stalker_q59356' WHERE `ID`=59356 AND `ScriptName` IN ('','quest_hunting_stalker_q59356');
UPDATE `quest_template_addon` SET `AllowableClasses`=4,`PrevQuestID`=59356,`ScriptName`='quest_art_of_taming'
WHERE `ID`=60168 AND `ScriptName` IN ('','quest_art_of_taming');
INSERT IGNORE INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES
(161666,59355,71263),(161666,59356,71263),(161666,60168,71263);
INSERT IGNORE INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES
(161666,59355,71263),(161666,59356,71263),(161666,60168,71263);

-- Final C++ bindings; no transient SmartAI implementation. Do not replace
-- another script or unrelated SmartAI actions on a target that has changed.
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_meredy_ice_mote_q59355'
WHERE `entry`=156886 AND `ScriptName` IN ('','npc_meredy_ice_mote_q59355')
 AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=156886 AND `source_type`=0)));
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_austin_huxworth_art_of_taming'
WHERE `entry`=161666 AND `ScriptName` IN ('','npc_austin_huxworth_art_of_taming')
 AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=161666 AND `source_type`=0)));
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_hunter_trap_q59356'
WHERE `entry`=164986 AND `ScriptName` IN ('','npc_hunter_trap_q59356')
 AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=164986 AND `source_type`=0)));
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_huxworth_hunt_q59356'
WHERE `entry`=164989 AND `ScriptName` IN ('','npc_huxworth_hunt_q59356')
 AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=164989 AND `source_type`=0)));
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_hunter_stalker_q59356'
WHERE `entry`=164990 AND `ScriptName` IN ('','npc_hunter_stalker_q59356')
 AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=164990 AND `source_type`=0)));

UPDATE `gossip_menu_option` SET `GossipOptionID`=51803 WHERE `MenuID`=25321 AND `OptionID`=1 AND `OptionNpc`=0;
INSERT INTO `gossip_menu_option_locale` (`MenuID`,`OptionID`,`Locale`,`OptionText`,`BoxText`) VALUES
(25321,1,'ruRU','Мереди, у тебя не найдется частицы льда?','')
ON DUPLICATE KEY UPDATE `OptionText`=VALUES(`OptionText`);

-- Objective396411 Flags2=QUEST_BOUND_ITEM:175979 is a counter, not inventory.
-- Remove only the obsolete guard owned by the previous version of this fix.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=25321
 AND `SourceEntry`=1 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTarget`=0
 AND `ConditionTypeOrReference`=2 AND `ConditionValue1`=175979 AND `ConditionValue2`=1
 AND `ConditionValue3`=0 AND `NegativeCondition`=1
 AND `Comment`='Meredy ice mote option: no existing mote';
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 15,25321,1,0,`g`.`ElseGroup`,47,0,59355,8,0,0,'Meredy ice mote option requires A Hunter''s Trap in progress'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=25321 AND `SourceEntry`=1 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=25321 AND `SourceEntry`=1 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 15,25321,1,0,`g`.`ElseGroup`,15,0,4,0,0,0,'Meredy ice mote option requires hunter'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=25321 AND `SourceEntry`=1 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=25321 AND `SourceEntry`=1 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 15,25321,1,0,`g`.`ElseGroup`,48,0,396411,0,0,0,'Meredy ice mote option requires uncredited quest-bound objective396411'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=25321 AND `SourceEntry`=1 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=25321 AND `SourceEntry`=1 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 15,24886,2,0,`g`.`ElseGroup`,48,0,397751,0,1,0,'Art of Taming: dismiss complete before practice summon'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=24886 AND `SourceEntry`=2 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=24886 AND `SourceEntry`=2 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 15,24886,2,0,`g`.`ElseGroup`,48,0,397752,0,0,0,'Art of Taming: no practice summon after successful tame'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=24886 AND `SourceEntry`=2 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=24886 AND `SourceEntry`=2 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 13,1,321176,0,`g`.`ElseGroup`,51,0,5,164986,0,0,'Stalker summon destination requires a Freezing Trap; C++ enforces owner'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=1 AND `SourceEntry`=321176 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=1 AND `SourceEntry`=321176 AND `SourceId`=0)) AS `g`;

-- Populate only the empty/dedicated loot pointers; retain another configured loot table.
-- Loot has a nonunique index, so INSERT IGNORE alone cannot prevent duplicate rows.
UPDATE `gameobject_template` SET `Data1`=346277,`size`=0.5 WHERE `entry`=346277 AND `type`=3 AND `Data1` IN (0,346277);
UPDATE `gameobject_template` SET `Data1`=346278,`size`=1.0 WHERE `entry`=346278 AND `type`=3 AND `Data1` IN (0,346278);
SET @HunterSpringLootExists := EXISTS (SELECT 1 FROM `gameobject_loot_template` WHERE `Entry`=346277 AND `ItemType`=0 AND `Item`=175980);
INSERT INTO `gameobject_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`)
SELECT 346277,0,175980,100,1,1,0,1,1,'A Hunter''s Trap - Old Spring'
WHERE NOT @HunterSpringLootExists
 AND EXISTS (SELECT 1 FROM `gameobject_template` WHERE `entry`=346277 AND `type`=3 AND `Data1`=346277)
 AND NOT EXISTS (SELECT 1 FROM `gameobject_template` WHERE `entry`<>346277 AND `type`=3 AND `Data1`=346277);
SET @HunterChainsLootExists := EXISTS (SELECT 1 FROM `gameobject_loot_template` WHERE `Entry`=346278 AND `ItemType`=0 AND `Item`=175981);
INSERT INTO `gameobject_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`)
SELECT 346278,0,175981,100,1,1,0,1,1,'A Hunter''s Trap - Rusted Chains'
WHERE NOT @HunterChainsLootExists
 AND EXISTS (SELECT 1 FROM `gameobject_template` WHERE `entry`=346278 AND `type`=3 AND `Data1`=346278)
 AND NOT EXISTS (SELECT 1 FROM `gameobject_template` WHERE `entry`<>346278 AND `type`=3 AND `Data1`=346278);

-- Allocate a currently free positive GUID only when the captured object is missing.
-- Serial world updates and natural-position checks make repeat application stable.
-- A maintainer may substitute an upstream-reserved @OGUID range before merge.
SET @OGUID := (SELECT COALESCE(MAX(`guid`),0)+1 FROM `gameobject`);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`position_x`,`position_y`,`position_z`,
 `orientation`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`StringId`,`VerifiedBuild`)
SELECT @OGUID,346277,2175,10424,10527,'0',270.03125,-2270.9931640625,80.87531280517578,4.715575218200684,0.705979379152,-0.708232388565,30,255,1,'exiles_reach_hunter_spring',71263
WHERE NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `StringId`='exiles_reach_hunter_spring')
 AND NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `id`=346277 AND `map`=2175
 AND ABS(`position_x`-(270.03125))<0.1 AND ABS(`position_y`-(-2270.9931640625))<0.1 AND ABS(`position_z`-(80.87531280517578))<0.1);
INSERT IGNORE INTO `gameobject_addon` (`guid`,`AIAnimKitID`)
SELECT `guid`,3737 FROM `gameobject` WHERE `id`=346277 AND `map`=2175 AND `StringId`='exiles_reach_hunter_spring';
SET @OGUID := (SELECT COALESCE(MAX(`guid`),0)+1 FROM `gameobject`);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`position_x`,`position_y`,`position_z`,
 `orientation`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`StringId`,`VerifiedBuild`)
SELECT @OGUID,346278,2175,10424,10527,'0',238.1770782470703,-2285.484375,80.8958511352539,3.9419426918029785,0.920992824246,-0.389579539616,30,255,1,'exiles_reach_hunter_chains',71263
WHERE NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `StringId`='exiles_reach_hunter_chains')
 AND NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `id`=346278 AND `map`=2175
 AND ABS(`position_x`-(238.1770782470703))<0.1 AND ABS(`position_y`-(-2285.484375))<0.1 AND ABS(`position_z`-(80.8958511352539))<0.1);
INSERT IGNORE INTO `gameobject_addon` (`guid`,`AIAnimKitID`)
SELECT `guid`,3737 FROM `gameobject` WHERE `id`=346278 AND `map`=2175 AND `StringId`='exiles_reach_hunter_chains';

-- Native summon321175 uses DB destination mode142;321176 derives its destination
-- from the owner's trap. No duplicate summon, reward or learning spell is added.
INSERT INTO `spell_target_position` (`ID`,`EffectIndex`,`OrderIndex`,`MapID`,`PositionX`,`PositionY`,`PositionZ`,`Orientation`,`VerifiedBuild`)
VALUES (321175,0,0,2175,183.237854,-2295.269043,82.244217,0.230253175,71263)
ON DUPLICATE KEY UPDATE `MapID`=VALUES(`MapID`),`PositionX`=VALUES(`PositionX`),`PositionY`=VALUES(`PositionY`),
 `PositionZ`=VALUES(`PositionZ`),`Orientation`=VALUES(`Orientation`),`VerifiedBuild`=VALUES(`VerifiedBuild`);
INSERT IGNORE INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(325749,'spell_hunter_hunt_faction_q59356'),(321176,'spell_hunter_stalker_destination_q59356'),
(321174,'spell_hunter_hunt_linked_phase_q59356');

-- Native phase15017 contains static Austin at the Alliance camp. Apply the
-- per-player linked-aura exclusion to every existing OR branch, retaining all
-- quest55879 requirements. Do not create or redefine another phase here.
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 26,15017,10424,0,`g`.`ElseGroup`,1,0,321174,0,0,1,'Austin original is hidden only for the player with linked hunt aura321174'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15017 AND `SourceEntry`=10424 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15017 AND `SourceEntry`=10424 AND `SourceId`=0)) AS `g`
WHERE EXISTS (SELECT 1 FROM `phase_area` WHERE `AreaId`=10424 AND `PhaseId`=15017) AND EXISTS (SELECT 1 FROM `creature` WHERE `id`=161666 AND `map`=2175 AND `PhaseId`=15017) AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `map`=2175 AND `PhaseId`=15017 AND `id`<>161666) AND NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `map`=2175 AND `PhaseId`=15017);

-- Native ConversationLine DB2 supplies BroadcastText, sounds and duration.
-- Selected/private actor GUIDs are bound by C++ before Start, never by spawn GUID.
INSERT INTO `conversation_template` (`Id`,`FirstLineId`,`TextureKitId`,`Flags`,`ScriptName`,`VerifiedBuild`) VALUES
(13699,34151,0,0,'',71263),(13707,34159,0,0,'',71263),(16330,41001,0,0,'',71263),
(16331,41003,0,0,'',71263),(16332,41005,0,0,'',71263),
(14334,35834,0,0,'',71263),(14333,35829,0,0,'',71263)
ON DUPLICATE KEY UPDATE `FirstLineId`=VALUES(`FirstLineId`),`TextureKitId`=VALUES(`TextureKitId`),
 `Flags`=VALUES(`Flags`),`VerifiedBuild`=VALUES(`VerifiedBuild`);
INSERT INTO `conversation_line_template` (`Id`,`UiCameraID`,`ActorIdx`,`Flags`,`ChatType`,`VerifiedBuild`) VALUES
(34151,0,0,0,0,71263),(34159,0,0,0,0,71263),
(41001,0,0,0,0,71263),(41003,0,0,0,0,71263),(41005,0,0,0,0,71263),
(41002,0,1,0,0,71263),(41004,0,1,0,0,71263),(41006,0,1,0,0,71263),
(35834,0,0,0,0,71263),(35829,0,0,0,0,71263),(35835,0,1,0,0,71263),(35830,0,1,0,0,71263)
ON DUPLICATE KEY UPDATE `UiCameraID`=VALUES(`UiCameraID`),`ActorIdx`=VALUES(`ActorIdx`),
 `Flags`=VALUES(`Flags`),`ChatType`=VALUES(`ChatType`),`VerifiedBuild`=VALUES(`VerifiedBuild`);

-- DB2 chains contain Alliance/Horde alternatives. Gate every existing OR branch;
-- retain other conditions and avoid playing a Horde line on the Alliance actor.
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 29,0,34151,0,`g`.`ElseGroup`,6,0,469,0,0,0,'Alliance hunter conversation line'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=34151 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=34151 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 29,0,34159,0,`g`.`ElseGroup`,6,0,469,0,0,0,'Alliance hunter conversation line'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=34159 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=34159 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 29,0,41001,0,`g`.`ElseGroup`,6,0,469,0,0,0,'Alliance hunter conversation line'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=41001 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=41001 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 29,0,41003,0,`g`.`ElseGroup`,6,0,469,0,0,0,'Alliance hunter conversation line'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=41003 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=41003 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 29,0,41005,0,`g`.`ElseGroup`,6,0,469,0,0,0,'Alliance hunter conversation line'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=41005 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=41005 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 29,0,35834,0,`g`.`ElseGroup`,6,0,469,0,0,0,'Alliance hunter conversation line'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=35834 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=35834 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 29,0,35829,0,`g`.`ElseGroup`,6,0,469,0,0,0,'Alliance hunter conversation line'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=35829 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=35829 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 29,0,41002,0,`g`.`ElseGroup`,6,0,67,0,0,0,'Horde alternate line excluded from Alliance hunter conversation'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=41002 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=41002 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 29,0,41004,0,`g`.`ElseGroup`,6,0,67,0,0,0,'Horde alternate line excluded from Alliance hunter conversation'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=41004 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=41004 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 29,0,41006,0,`g`.`ElseGroup`,6,0,67,0,0,0,'Horde alternate line excluded from Alliance hunter conversation'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=41006 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=41006 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 29,0,35835,0,`g`.`ElseGroup`,6,0,67,0,0,0,'Horde alternate line excluded from Alliance hunter conversation'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=35835 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=35835 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 29,0,35830,0,`g`.`ElseGroup`,6,0,67,0,0,0,'Horde alternate line excluded from Alliance hunter conversation'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=35830 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=35830 AND `SourceId`=0)) AS `g`;

-- Capture93 rejection:13706 ->34158 /BT191038, public Austin74936 at index0.
-- ConversationLine34158 has Next0; use native localized text/audio and duration.
INSERT INTO `conversation_template` (`Id`,`FirstLineId`,`TextureKitId`,`Flags`,`ScriptName`,`VerifiedBuild`) VALUES
(13706,34158,0,0,'',71263)
ON DUPLICATE KEY UPDATE `FirstLineId`=VALUES(`FirstLineId`),`TextureKitId`=VALUES(`TextureKitId`),
 `Flags`=VALUES(`Flags`),`VerifiedBuild`=VALUES(`VerifiedBuild`);
INSERT INTO `conversation_line_template` (`Id`,`UiCameraID`,`ActorIdx`,`Flags`,`ChatType`,`VerifiedBuild`) VALUES
(34158,0,0,0,0,71263)
ON DUPLICATE KEY UPDATE `UiCameraID`=VALUES(`UiCameraID`),`ActorIdx`=VALUES(`ActorIdx`),
 `Flags`=VALUES(`Flags`),`ChatType`=VALUES(`ChatType`),`VerifiedBuild`=VALUES(`VerifiedBuild`);

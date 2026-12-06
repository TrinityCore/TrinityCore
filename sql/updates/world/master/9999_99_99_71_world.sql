-- Hunting the Stalker (59356): owner-bound native summon and conversation bindings.

INSERT IGNORE INTO `quest_template_addon` (`ID`) VALUES (59356);

UPDATE `quest_template_addon` SET `AllowableClasses`=4,`SourceSpellID`=321163,
 `ScriptName`='quest_hunting_stalker_q59356' WHERE `ID`=59356 AND `ScriptName` IN ('','quest_hunting_stalker_q59356');

INSERT IGNORE INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (161666,59356,71263);

INSERT IGNORE INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (161666,59356,71263);

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_hunter_trap_q59356'
WHERE `entry`=164986 AND `ScriptName` IN ('','npc_hunter_trap_q59356')
 AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=164986 AND `source_type`=0)));

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_huxworth_hunt_q59356'
WHERE `entry`=164989 AND `ScriptName` IN ('','npc_huxworth_hunt_q59356')
 AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=164989 AND `source_type`=0)));

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_hunter_stalker_q59356'
WHERE `entry`=164990 AND `ScriptName` IN ('','npc_hunter_stalker_q59356')
 AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=164990 AND `source_type`=0)));

INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 13,1,321176,0,`g`.`ElseGroup`,51,0,5,164986,0,0,'Stalker summon destination requires a Freezing Trap; C++ enforces owner'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=1 AND `SourceEntry`=321176 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=1 AND `SourceEntry`=321176 AND `SourceId`=0)) AS `g`;

INSERT INTO `spell_target_position` (`ID`,`EffectIndex`,`OrderIndex`,`MapID`,`PositionX`,`PositionY`,`PositionZ`,`Orientation`,`VerifiedBuild`)
VALUES (321175,0,0,2175,183.237854,-2295.269043,82.244217,0.230253175,71263)
ON DUPLICATE KEY UPDATE `MapID`=VALUES(`MapID`),`PositionX`=VALUES(`PositionX`),`PositionY`=VALUES(`PositionY`),
 `PositionZ`=VALUES(`PositionZ`),`Orientation`=VALUES(`Orientation`),`VerifiedBuild`=VALUES(`VerifiedBuild`);

INSERT IGNORE INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(325749,'spell_hunter_hunt_faction_q59356'),(321176,'spell_hunter_stalker_destination_q59356'),
(321174,'spell_hunter_hunt_linked_phase_q59356');

INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 26,15017,10424,0,`g`.`ElseGroup`,1,0,321174,0,0,1,'Austin original is hidden only for the player with linked hunt aura321174'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15017 AND `SourceEntry`=10424 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15017 AND `SourceEntry`=10424 AND `SourceId`=0)) AS `g`
WHERE EXISTS (SELECT 1 FROM `phase_area` WHERE `AreaId`=10424 AND `PhaseId`=15017) AND EXISTS (SELECT 1 FROM `creature` WHERE `id`=161666 AND `map`=2175 AND `PhaseId`=15017) AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `map`=2175 AND `PhaseId`=15017 AND `id`<>161666) AND NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `map`=2175 AND `PhaseId`=15017);

INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 29,0,34159,0,`g`.`ElseGroup`,6,0,469,0,0,0,'Alliance hunter conversation line'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=34159 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=34159 AND `SourceId`=0)) AS `g`;

INSERT INTO `conversation_template` (`Id`,`FirstLineId`,`TextureKitId`,`Flags`,`ScriptName`,`VerifiedBuild`) VALUES
(13707,34159,0,0,'',71263)
ON DUPLICATE KEY UPDATE `FirstLineId`=VALUES(`FirstLineId`),`TextureKitId`=VALUES(`TextureKitId`),
 `Flags`=VALUES(`Flags`),`VerifiedBuild`=VALUES(`VerifiedBuild`);

INSERT INTO `conversation_line_template` (`Id`,`UiCameraID`,`ActorIdx`,`Flags`,`ChatType`,`VerifiedBuild`) VALUES
(34159,0,0,0,0,71263)
ON DUPLICATE KEY UPDATE `UiCameraID`=VALUES(`UiCameraID`),`ActorIdx`=VALUES(`ActorIdx`),
 `Flags`=VALUES(`Flags`),`ChatType`=VALUES(`ChatType`),`VerifiedBuild`=VALUES(`VerifiedBuild`);

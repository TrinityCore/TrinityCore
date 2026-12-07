-- Hunting the Stalker (59356): owner-bound native summon and conversation bindings.

-- Preserve existing prerequisites and the other addon fields.
UPDATE `quest_template_addon` SET `AllowableClasses`=4,`SourceSpellID`=321163,
 `ScriptName`='quest_hunting_stalker_q59356' WHERE `ID`=59356 AND `ScriptName` IN ('','quest_hunting_stalker_q59356');

INSERT INTO `quest_template_addon` (`ID`,`AllowableClasses`,`SourceSpellID`,`ScriptName`)
SELECT 59356,4,321163,'quest_hunting_stalker_q59356'
WHERE NOT EXISTS (SELECT 1 FROM `quest_template_addon` WHERE `ID`=59356);

DELETE FROM `creature_queststarter` WHERE `id`=161666 AND `quest`=59356;
INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (161666,59356,71263);

DELETE FROM `creature_questender` WHERE `id`=161666 AND `quest`=59356;
INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (161666,59356,71263);

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_hunter_trap_q59356'
WHERE `entry`=164986 AND `ScriptName` IN ('','npc_hunter_trap_q59356')
 AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=164986 AND `source_type`=0)));

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_huxworth_hunt_q59356'
WHERE `entry`=164989 AND `ScriptName` IN ('','npc_huxworth_hunt_q59356')
 AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=164989 AND `source_type`=0)));

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_hunter_stalker_q59356'
WHERE `entry`=164990 AND `ScriptName` IN ('','npc_hunter_stalker_q59356')
 AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=164990 AND `source_type`=0)));

-- Add the conjunct to every existing OR group without deleting its other conditions.
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 13,1,321176,0,`g`.`ElseGroup`,51,0,5,164986,0,0,'Stalker summon destination requires a Freezing Trap; C++ enforces owner'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=1 AND `SourceEntry`=321176 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=1 AND `SourceEntry`=321176 AND `SourceId`=0)) AS `g`
WHERE NOT EXISTS (SELECT 1 FROM `conditions` AS `existing`
 WHERE `existing`.`SourceTypeOrReferenceId`=13 AND `existing`.`SourceGroup`=1 AND `existing`.`SourceEntry`=321176 AND `existing`.`SourceId`=0
 AND `existing`.`ElseGroup`=`g`.`ElseGroup` AND `existing`.`ConditionTypeOrReference`=51 AND `existing`.`ConditionTarget`=0
 AND `existing`.`ConditionValue1`=5 AND `existing`.`ConditionValue2`=164986 AND `existing`.`ConditionValue3`=0 AND `existing`.`ConditionStringValue1`='');

DELETE FROM `spell_target_position` WHERE `ID`=321175 AND `EffectIndex`=0 AND `OrderIndex`=0;
INSERT INTO `spell_target_position` (`ID`,`EffectIndex`,`OrderIndex`,`MapID`,`PositionX`,`PositionY`,`PositionZ`,`Orientation`,`VerifiedBuild`)
VALUES (321175,0,0,2175,183.237854,-2295.269043,82.244217,0.230253175,71263);

DELETE FROM `spell_script_names` WHERE (`spell_id`=325749 AND `ScriptName`='spell_hunter_hunt_faction_q59356')
 OR (`spell_id`=321176 AND `ScriptName`='spell_hunter_stalker_destination_q59356')
 OR (`spell_id`=321174 AND `ScriptName`='spell_hunter_hunt_linked_phase_q59356');
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(325749,'spell_hunter_hunt_faction_q59356'),(321176,'spell_hunter_stalker_destination_q59356'),
(321174,'spell_hunter_hunt_linked_phase_q59356');

-- Preserve the native quest conjunct and OR groups; constrain only the Austin-only phase.
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 26,15017,10424,0,`g`.`ElseGroup`,1,0,321174,0,0,1,'Austin original is hidden only for the player with linked hunt aura321174'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15017 AND `SourceEntry`=10424 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15017 AND `SourceEntry`=10424 AND `SourceId`=0)) AS `g`
WHERE EXISTS (SELECT 1 FROM `phase_area` WHERE `AreaId`=10424 AND `PhaseId`=15017)
 AND EXISTS (SELECT 1 FROM `creature` WHERE `id`=161666 AND `map`=2175 AND `PhaseId`=15017)
 AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `map`=2175 AND `PhaseId`=15017 AND `id`<>161666)
 AND NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `map`=2175 AND `PhaseId`=15017)
 AND NOT EXISTS (SELECT 1 FROM `conditions` AS `existing`
 WHERE `existing`.`SourceTypeOrReferenceId`=26 AND `existing`.`SourceGroup`=15017 AND `existing`.`SourceEntry`=10424 AND `existing`.`SourceId`=0
 AND `existing`.`ElseGroup`=`g`.`ElseGroup` AND `existing`.`ConditionTypeOrReference`=1 AND `existing`.`ConditionTarget`=0
 AND `existing`.`ConditionValue1`=321174 AND `existing`.`ConditionValue2`=0 AND `existing`.`ConditionValue3`=0 AND `existing`.`ConditionStringValue1`='');

INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 29,0,34159,0,`g`.`ElseGroup`,6,0,469,0,0,0,'Alliance hunter conversation line'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=34159 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=34159 AND `SourceId`=0)) AS `g`
WHERE NOT EXISTS (SELECT 1 FROM `conditions` AS `existing`
 WHERE `existing`.`SourceTypeOrReferenceId`=29 AND `existing`.`SourceGroup`=0 AND `existing`.`SourceEntry`=34159 AND `existing`.`SourceId`=0
 AND `existing`.`ElseGroup`=`g`.`ElseGroup` AND `existing`.`ConditionTypeOrReference`=6 AND `existing`.`ConditionTarget`=0
 AND `existing`.`ConditionValue1`=469 AND `existing`.`ConditionValue2`=0 AND `existing`.`ConditionValue3`=0 AND `existing`.`ConditionStringValue1`='');

-- Only the conversation ScriptName is outside this change's captured fields.
SET @HuntingStalkerConversationScript := (SELECT `ScriptName` FROM `conversation_template` WHERE `Id`=13707);
DELETE FROM `conversation_template` WHERE `Id`=13707;
INSERT INTO `conversation_template` (`Id`,`FirstLineId`,`TextureKitId`,`Flags`,`ScriptName`,`VerifiedBuild`) VALUES
(13707,34159,0,0,COALESCE(@HuntingStalkerConversationScript,''),71263);

DELETE FROM `conversation_line_template` WHERE `Id`=34159;
INSERT INTO `conversation_line_template` (`Id`,`UiCameraID`,`ActorIdx`,`Flags`,`ChatType`,`VerifiedBuild`) VALUES
(34159,0,0,0,0,71263);

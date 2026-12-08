-- Hunting the Stalker (59356): native summons and conversation bindings.
UPDATE `quest_template_addon` SET `AllowableClasses`=4, `SourceSpellID`=321163, `ScriptName`='quest_hunting_stalker_q59356'
WHERE `ID`=59356 AND `ScriptName` IN ('', 'quest_hunting_stalker_q59356');
INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `SourceSpellID`, `ScriptName`)
SELECT 59356, 4, 321163, 'quest_hunting_stalker_q59356' WHERE NOT EXISTS (SELECT 1 FROM `quest_template_addon` WHERE `ID`=59356);

DELETE FROM `creature_queststarter` WHERE `id`=161666 AND `quest`=59356;
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES (161666, 59356, 71263);
DELETE FROM `creature_questender` WHERE `id`=161666 AND `quest`=59356;
INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES (161666, 59356, 71263);

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_hunter_trap_q59356'
WHERE `entry`=164986 AND `ScriptName` IN ('', 'npc_hunter_trap_q59356')
  AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=164986 AND `source_type`=0)));
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_huxworth_hunt_q59356'
WHERE `entry`=164989 AND `ScriptName` IN ('', 'npc_huxworth_hunt_q59356')
  AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=164989 AND `source_type`=0)));
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_hunter_stalker_q59356'
WHERE `entry`=164990 AND `ScriptName` IN ('', 'npc_hunter_stalker_q59356')
  AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=164990 AND `source_type`=0)));

-- Hide the public Austin only when this phase contains no other actors.
SET @AustinPhaseIsolated := EXISTS (SELECT 1 FROM `phase_area` WHERE `AreaId`=10424 AND `PhaseId`=15017)
    AND EXISTS (SELECT 1 FROM `creature` WHERE `id`=161666 AND `map`=2175 AND `PhaseId`=15017)
    AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `map`=2175 AND `PhaseId`=15017 AND `id`<>161666)
    AND NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `map`=2175 AND `PhaseId`=15017);

-- Add the target restrictions to every existing OR group, retaining its other conditions.
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`)
SELECT DISTINCT `data`.`SourceType`, `data`.`SourceGroup`, `data`.`SourceEntry`, 0, COALESCE(`groups`.`ElseGroup`, 0),
    `data`.`ConditionType`, 0, `data`.`Value1`, `data`.`Value2`, `data`.`Value3`, `data`.`Negative`, `data`.`Comment`
FROM (
    SELECT 13 AS `SourceType`, 1 AS `SourceGroup`, 321176 AS `SourceEntry`, 51 AS `ConditionType`, 5 AS `Value1`, 164986 AS `Value2`, 0 AS `Value3`, 0 AS `Negative`, 'Stalker summon destination requires a Freezing Trap; C++ enforces owner' AS `Comment`
    UNION ALL SELECT 26, 15017, 10424, 1, 321174, 0, 0, 1, 'Austin original is hidden only for the player with linked hunt aura321174' WHERE @AustinPhaseIsolated
    UNION ALL SELECT 29, 0, 34159, 6, 469, 0, 0, 0, 'Alliance hunter conversation line'
) AS `data`
LEFT JOIN `conditions` AS `groups`
    ON (`groups`.`SourceTypeOrReferenceId`, `groups`.`SourceGroup`, `groups`.`SourceEntry`, `groups`.`SourceId`)=(`data`.`SourceType`, `data`.`SourceGroup`, `data`.`SourceEntry`, 0)
LEFT JOIN `conditions` AS `existing`
    ON (`existing`.`SourceTypeOrReferenceId`, `existing`.`SourceGroup`, `existing`.`SourceEntry`, `existing`.`SourceId`, `existing`.`ElseGroup`,
        `existing`.`ConditionTypeOrReference`, `existing`.`ConditionTarget`, `existing`.`ConditionValue1`, `existing`.`ConditionValue2`, `existing`.`ConditionValue3`, `existing`.`ConditionStringValue1`)
    = (`data`.`SourceType`, `data`.`SourceGroup`, `data`.`SourceEntry`, 0, COALESCE(`groups`.`ElseGroup`, 0), `data`.`ConditionType`, 0, `data`.`Value1`, `data`.`Value2`, `data`.`Value3`, '')
WHERE `existing`.`SourceTypeOrReferenceId` IS NULL;

DELETE FROM `spell_target_position` WHERE `ID`=321175 AND `EffectIndex`=0 AND `OrderIndex`=0;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(321175, 0, 0, 2175, 183.237854, -2295.269043, 82.244217, 0.230253175, 71263);

DELETE FROM `spell_script_names` WHERE (`spell_id`=325749 AND `ScriptName`='spell_hunter_hunt_faction_q59356')
    OR (`spell_id`=321176 AND `ScriptName`='spell_hunter_stalker_destination_q59356')
    OR (`spell_id`=321174 AND `ScriptName`='spell_hunter_hunt_linked_phase_q59356');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(325749, 'spell_hunter_hunt_faction_q59356'),
(321176, 'spell_hunter_stalker_destination_q59356'),
(321174, 'spell_hunter_hunt_linked_phase_q59356');

UPDATE `conversation_template` SET `FirstLineId`=34159, `TextureKitId`=0, `Flags`=0, `VerifiedBuild`=71263 WHERE `Id`=13707;
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `TextureKitId`, `Flags`, `ScriptName`, `VerifiedBuild`)
SELECT 13707, 34159, 0, 0, '', 71263 WHERE NOT EXISTS (SELECT 1 FROM `conversation_template` WHERE `Id`=13707);

DELETE FROM `conversation_line_template` WHERE `Id` IN (34159);
INSERT INTO `conversation_line_template` (`Id`, `UiCameraID`, `ActorIdx`, `Flags`, `ChatType`, `VerifiedBuild`) VALUES
(34159, 0, 0, 0, 0, 71263);

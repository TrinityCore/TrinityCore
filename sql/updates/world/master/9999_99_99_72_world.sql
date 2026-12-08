-- The Art of Taming (60168): native lesson and criteria bindings.

INSERT INTO `quest_template_addon` (`ID`)
SELECT 60168 WHERE NOT EXISTS (SELECT 1 FROM `quest_template_addon` WHERE `ID`=60168);
UPDATE `quest_template_addon` SET `AllowableClasses`=4, `ScriptName`='quest_art_of_taming'
WHERE `ID`=60168 AND `ScriptName` IN ('', 'quest_art_of_taming');

INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`)
SELECT 161666, 60168, 71263 WHERE NOT EXISTS (SELECT 1 FROM `creature_queststarter` WHERE `id`=161666 AND `quest`=60168);
INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`)
SELECT 161666, 60168, 71263 WHERE NOT EXISTS (SELECT 1 FROM `creature_questender` WHERE `id`=161666 AND `quest`=60168);

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_austin_huxworth_art_of_taming'
WHERE `entry`=161666 AND `ScriptName` IN ('', 'npc_austin_huxworth_art_of_taming')
  AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=161666 AND `source_type`=0)));

-- Add the target restrictions to every existing OR group, retaining its other conditions.
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`)
SELECT DISTINCT `data`.`SourceType`, `data`.`SourceGroup`, `data`.`SourceEntry`, 0, COALESCE(`groups`.`ElseGroup`, 0),
    `data`.`ConditionType`, 0, `data`.`Value1`, `data`.`Value2`, `data`.`Value3`, `data`.`Negative`, `data`.`Comment`
FROM (
    SELECT 15 AS `SourceType`, 24886 AS `SourceGroup`, 2 AS `SourceEntry`, 48 AS `ConditionType`, 397751 AS `Value1`, 0 AS `Value2`, 1 AS `Value3`, 0 AS `Negative`, 'Art of Taming: dismiss complete before practice summon' AS `Comment`
    UNION ALL SELECT 15, 24886, 2, 48, 397752, 0, 0, 0, 'Art of Taming: no practice summon after successful tame'
    UNION ALL SELECT 29, 0, 35834, 6, 469, 0, 0, 0, 'Alliance hunter conversation line'
    UNION ALL SELECT 29, 0, 35829, 6, 469, 0, 0, 0, 'Alliance hunter conversation line'
    UNION ALL SELECT 29, 0, 35835, 6, 67, 0, 0, 0, 'Horde alternate line excluded from Alliance hunter conversation'
    UNION ALL SELECT 29, 0, 35830, 6, 67, 0, 0, 0, 'Horde alternate line excluded from Alliance hunter conversation'
) AS `data`
LEFT JOIN `conditions` AS `groups`
    ON (`groups`.`SourceTypeOrReferenceId`, `groups`.`SourceGroup`, `groups`.`SourceEntry`, `groups`.`SourceId`)=(`data`.`SourceType`, `data`.`SourceGroup`, `data`.`SourceEntry`, 0)
LEFT JOIN `conditions` AS `existing`
    ON (`existing`.`SourceTypeOrReferenceId`, `existing`.`SourceGroup`, `existing`.`SourceEntry`, `existing`.`SourceId`, `existing`.`ElseGroup`,
        `existing`.`ConditionTypeOrReference`, `existing`.`ConditionTarget`, `existing`.`ConditionValue1`, `existing`.`ConditionValue2`, `existing`.`ConditionValue3`, `existing`.`ConditionStringValue1`)
    = (`data`.`SourceType`, `data`.`SourceGroup`, `data`.`SourceEntry`, 0, COALESCE(`groups`.`ElseGroup`, 0), `data`.`ConditionType`, 0, `data`.`Value1`, `data`.`Value2`, `data`.`Value3`, '')
WHERE `existing`.`SourceTypeOrReferenceId` IS NULL;

UPDATE `conversation_template` SET `FirstLineId`=35834, `TextureKitId`=0, `Flags`=0, `VerifiedBuild`=71263 WHERE `Id`=14334;
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `TextureKitId`, `Flags`, `ScriptName`, `VerifiedBuild`)
SELECT 14334, 35834, 0, 0, '', 71263 WHERE NOT EXISTS (SELECT 1 FROM `conversation_template` WHERE `Id`=14334);
UPDATE `conversation_template` SET `FirstLineId`=35829, `TextureKitId`=0, `Flags`=0, `VerifiedBuild`=71263 WHERE `Id`=14333;
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `TextureKitId`, `Flags`, `ScriptName`, `VerifiedBuild`)
SELECT 14333, 35829, 0, 0, '', 71263 WHERE NOT EXISTS (SELECT 1 FROM `conversation_template` WHERE `Id`=14333);

DELETE FROM `conversation_line_template` WHERE `Id` IN (35834, 35829, 35835, 35830);
INSERT INTO `conversation_line_template` (`Id`, `UiCameraID`, `ActorIdx`, `Flags`, `ChatType`, `VerifiedBuild`) VALUES
(35834, 0, 0, 0, 0, 71263),
(35829, 0, 0, 0, 0, 71263),
(35835, 0, 1, 0, 0, 71263),
(35830, 0, 1, 0, 0, 71263);

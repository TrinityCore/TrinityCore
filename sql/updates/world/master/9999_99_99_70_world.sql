-- A Hunter's Trap (59355): ice-mote interaction and conversation bindings.

INSERT INTO `quest_template_addon` (`ID`)
SELECT 59355 WHERE NOT EXISTS (SELECT 1 FROM `quest_template_addon` WHERE `ID`=59355);
UPDATE `quest_template_addon` SET `AllowableClasses`=4 WHERE `ID`=59355;

INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`)
SELECT 161666, 59355, 71263 WHERE NOT EXISTS (SELECT 1 FROM `creature_queststarter` WHERE `id`=161666 AND `quest`=59355);
INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`)
SELECT 161666, 59355, 71263 WHERE NOT EXISTS (SELECT 1 FROM `creature_questender` WHERE `id`=161666 AND `quest`=59355);

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_meredy_ice_mote_q59355'
WHERE `entry`=156886 AND `ScriptName` IN ('', 'npc_meredy_ice_mote_q59355')
  AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=156886 AND `source_type`=0)));

UPDATE `gossip_menu_option` SET `GossipOptionID`=51803 WHERE `MenuID`=25321 AND `OptionID`=1 AND `OptionNpc`=0;

UPDATE `gossip_menu_option_locale` SET `OptionText`='Мереди, у тебя не найдется частицы льда?' WHERE `MenuID`=25321 AND `OptionID`=1 AND `Locale`='ruRU';
INSERT INTO `gossip_menu_option_locale` (`MenuID`, `OptionID`, `Locale`, `OptionText`, `BoxText`)
SELECT 25321, 1, 'ruRU', 'Мереди, у тебя не найдется частицы льда?', ''
WHERE NOT EXISTS (SELECT 1 FROM `gossip_menu_option_locale` WHERE `MenuID`=25321 AND `OptionID`=1 AND `Locale`='ruRU');

-- Add the target restrictions to every existing OR group, retaining its other conditions.
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`)
SELECT DISTINCT `data`.`SourceType`, `data`.`SourceGroup`, `data`.`SourceEntry`, 0, COALESCE(`groups`.`ElseGroup`, 0),
    `data`.`ConditionType`, 0, `data`.`Value1`, `data`.`Value2`, `data`.`Value3`, `data`.`Negative`, `data`.`Comment`
FROM (
    SELECT 15 AS `SourceType`, 25321 AS `SourceGroup`, 1 AS `SourceEntry`, 47 AS `ConditionType`, 59355 AS `Value1`, 8 AS `Value2`, 0 AS `Value3`, 0 AS `Negative`, 'Meredy ice mote option requires A Hunter''s Trap in progress' AS `Comment`
    UNION ALL SELECT 15, 25321, 1, 15, 4, 0, 0, 0, 'Meredy ice mote option requires hunter'
    UNION ALL SELECT 15, 25321, 1, 48, 396411, 0, 0, 0, 'Meredy ice mote option requires uncredited quest-bound objective396411'
    UNION ALL SELECT 29, 0, 34151, 6, 469, 0, 0, 0, 'Alliance hunter conversation line'
) AS `data`
LEFT JOIN `conditions` AS `groups`
    ON (`groups`.`SourceTypeOrReferenceId`, `groups`.`SourceGroup`, `groups`.`SourceEntry`, `groups`.`SourceId`)=(`data`.`SourceType`, `data`.`SourceGroup`, `data`.`SourceEntry`, 0)
LEFT JOIN `conditions` AS `existing`
    ON (`existing`.`SourceTypeOrReferenceId`, `existing`.`SourceGroup`, `existing`.`SourceEntry`, `existing`.`SourceId`, `existing`.`ElseGroup`,
        `existing`.`ConditionTypeOrReference`, `existing`.`ConditionTarget`, `existing`.`ConditionValue1`, `existing`.`ConditionValue2`, `existing`.`ConditionValue3`, `existing`.`ConditionStringValue1`)
    = (`data`.`SourceType`, `data`.`SourceGroup`, `data`.`SourceEntry`, 0, COALESCE(`groups`.`ElseGroup`, 0), `data`.`ConditionType`, 0, `data`.`Value1`, `data`.`Value2`, `data`.`Value3`, '')
WHERE `existing`.`SourceTypeOrReferenceId` IS NULL;

UPDATE `conversation_template` SET `FirstLineId`=34151, `TextureKitId`=0, `Flags`=0, `VerifiedBuild`=71263 WHERE `Id`=13699;
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `TextureKitId`, `Flags`, `ScriptName`, `VerifiedBuild`)
SELECT 13699, 34151, 0, 0, '', 71263 WHERE NOT EXISTS (SELECT 1 FROM `conversation_template` WHERE `Id`=13699);

DELETE FROM `conversation_line_template` WHERE `Id` IN (34151);
INSERT INTO `conversation_line_template` (`Id`, `UiCameraID`, `ActorIdx`, `Flags`, `ChatType`, `VerifiedBuild`) VALUES
(34151, 0, 0, 0, 0, 71263);

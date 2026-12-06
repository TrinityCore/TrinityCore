-- A Hunter's Trap (59355): captured ice-mote interaction. Native object/loot data is unchanged.

INSERT IGNORE INTO `quest_template_addon` (`ID`) VALUES (59355);

UPDATE `quest_template_addon` SET `AllowableClasses`=4 WHERE `ID`=59355;

INSERT IGNORE INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (161666,59355,71263);

INSERT IGNORE INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (161666,59355,71263);

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_meredy_ice_mote_q59355'
WHERE `entry`=156886 AND `ScriptName` IN ('','npc_meredy_ice_mote_q59355')
 AND (`AIName`='' OR (`AIName`='SmartAI' AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=156886 AND `source_type`=0)));

UPDATE `gossip_menu_option` SET `GossipOptionID`=51803 WHERE `MenuID`=25321 AND `OptionID`=1 AND `OptionNpc`=0;

INSERT INTO `gossip_menu_option_locale` (`MenuID`,`OptionID`,`Locale`,`OptionText`,`BoxText`) VALUES
(25321,1,'ruRU','Мереди, у тебя не найдется частицы льда?','')
ON DUPLICATE KEY UPDATE `OptionText`=VALUES(`OptionText`);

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
SELECT 29,0,34151,0,`g`.`ElseGroup`,6,0,469,0,0,0,'Alliance hunter conversation line'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=34151 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceGroup`=0 AND `SourceEntry`=34151 AND `SourceId`=0)) AS `g`;

INSERT INTO `conversation_template` (`Id`,`FirstLineId`,`TextureKitId`,`Flags`,`ScriptName`,`VerifiedBuild`) VALUES
(13699,34151,0,0,'',71263)
ON DUPLICATE KEY UPDATE `FirstLineId`=VALUES(`FirstLineId`),`TextureKitId`=VALUES(`TextureKitId`),
 `Flags`=VALUES(`Flags`),`VerifiedBuild`=VALUES(`VerifiedBuild`);

INSERT INTO `conversation_line_template` (`Id`,`UiCameraID`,`ActorIdx`,`Flags`,`ChatType`,`VerifiedBuild`) VALUES
(34151,0,0,0,0,71263)
ON DUPLICATE KEY UPDATE `UiCameraID`=VALUES(`UiCameraID`),`ActorIdx`=VALUES(`ActorIdx`),
 `Flags`=VALUES(`Flags`),`ChatType`=VALUES(`ChatType`),`VerifiedBuild`=VALUES(`VerifiedBuild`);

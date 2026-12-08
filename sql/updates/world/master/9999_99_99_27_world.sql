-- A Druid's Form: restrict both factions to druids without changing prerequisites.
UPDATE `quest_template_addon` SET `AllowableClasses`=1024 WHERE `ID` IN (59350,59951);

INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`)
SELECT 59350,1024 WHERE NOT EXISTS (SELECT 1 FROM `quest_template_addon` WHERE `ID`=59350);

INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`)
SELECT 59951,1024 WHERE NOT EXISTS (SELECT 1 FROM `quest_template_addon` WHERE `ID`=59951);

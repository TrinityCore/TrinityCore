-- Repair Yourself: captured native 470045 periodic inventory check.
-- Alliance 85678: Captain 245394, objective455347 MONSTER 156800 storage 2.
-- Horde 85679: Thrall 167212, objective455351 MONSTER 167213 storage 1.
-- Horde second acceptance completes without another RepairAll transaction.
START TRANSACTION;
INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`)
SELECT `id`,`quest`,71263 FROM (SELECT 245394 AS `id`,85678 AS `quest`
UNION ALL SELECT 167212,85679) AS `captured`
WHERE NOT EXISTS (SELECT 1 FROM `creature_queststarter` AS `existing`
WHERE `existing`.`id`=`captured`.`id` AND `existing`.`quest`=`captured`.`quest`);
INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`)
SELECT `id`,`quest`,71263 FROM (SELECT 245394 AS `id`,85678 AS `quest`
UNION ALL SELECT 167212,85679) AS `captured`
WHERE NOT EXISTS (SELECT 1 FROM `creature_questender` AS `existing`
WHERE `existing`.`id`=`captured`.`id` AND `existing`.`quest`=`captured`.`quest`);

INSERT INTO `quest_template_addon` (`ID`,`SourceSpellID`,`ScriptName`)
SELECT `Quest`,470045,'quest_repair_yourself'
FROM (SELECT 85678 AS `Quest` UNION ALL SELECT 85679) AS `captured`
WHERE NOT EXISTS (SELECT 1 FROM `quest_template_addon` WHERE `ID`=`captured`.`Quest`);
UPDATE `quest_template_addon` SET `SourceSpellID`=470045,`ScriptName`='quest_repair_yourself'
WHERE `ID` IN (85678,85679) AND `SourceSpellID` IN (0,470045)
AND `ScriptName` IN ('','quest_repair_yourself');
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`)
SELECT 470045,'spell_repair_yourself_periodic'
WHERE NOT EXISTS (SELECT 1 FROM `spell_script_names`
WHERE `spell_id`=470045 AND `ScriptName`='spell_repair_yourself_periodic');

-- Preserve existing service flags and restore the repair bit only if absent.
UPDATE `creature_template` SET `npcflag`=`npcflag`|4096
WHERE `entry` IN (156800,167213) AND (`npcflag`&4096)=0;
COMMIT;

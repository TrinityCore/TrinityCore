-- Purge the Totems: keep native per-spawn progress for the Alliance quest.
-- No additional spawns, phases, completion effects or objective counters.
UPDATE `gameobject_template` SET `ScriptName`='go_harpy_totem_once_per_attempt'
WHERE `entry`=327146 AND `ScriptName` IN ('','go_harpy_totem_once_per_attempt');

INSERT IGNORE INTO `quest_template_addon` (`ID`) VALUES (55881);
UPDATE `quest_template_addon` SET `ScriptName`='quest_alliance_totem_tracking'
WHERE `ID`=55881 AND `ScriptName` IN ('','quest_alliance_totem_tracking');

-- Captured ruRU object query fields; retain existing nonempty translations.
INSERT INTO `gameobject_template_locale` (`entry`,`locale`,`name`,`castBarCaption`,`VerifiedBuild`)
SELECT 327146,'ruRU','Тотем гарпий','Поджигание',71263
WHERE NOT EXISTS (SELECT 1 FROM `gameobject_template_locale` WHERE `entry`=327146 AND `locale`='ruRU');
UPDATE `gameobject_template_locale` SET `name`='Тотем гарпий',`VerifiedBuild`=71263
WHERE `entry`=327146 AND `locale`='ruRU' AND (`name` IS NULL OR `name`='');
UPDATE `gameobject_template_locale` SET `castBarCaption`='Поджигание',`VerifiedBuild`=71263
WHERE `entry`=327146 AND `locale`='ruRU' AND (`castBarCaption` IS NULL OR `castBarCaption`='');

-- Rescued-camp Jaina: retain other auras and refresh the native channel.
UPDATE `creature_addon` AS `addon`
INNER JOIN `creature` AS `spawn` ON `spawn`.`guid`=`addon`.`guid`
SET `addon`.`auras`=TRIM(CONCAT(TRIM(REPLACE(CONCAT(' ', COALESCE(`addon`.`auras`, ''), ' '), ' 1239042 ', ' ')), ' 1239042'))
WHERE `spawn`.`id`=156807 AND `spawn`.`map`=2175 AND `spawn`.`phaseId`=13835;

INSERT INTO `creature_addon` (`guid`, `auras`)
SELECT `spawn`.`guid`, '1239042' FROM `creature` AS `spawn`
LEFT JOIN `creature_addon` AS `addon` ON `addon`.`guid`=`spawn`.`guid`
WHERE `spawn`.`id`=156807 AND `spawn`.`map`=2175 AND `spawn`.`phaseId`=13835 AND `addon`.`guid` IS NULL;

-- Captured position; the aura supplies the visible lift.
UPDATE `creature` SET `position_x`=188.859375, `position_y`=-2290.2275390625,
 `position_z`=81.69564819335938, `orientation`=0.4517647922039032
WHERE `id`=156807 AND `map`=2175 AND `phaseId`=13835;

-- Spell 1239043 uses the fixed sky destination recorded in 295 packets.
DELETE FROM `spell_target_position` WHERE `ID`=1239043 AND `EffectIndex`=0;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(1239043,0,0,2175,846.4895629882812,-1609.8958740234375,593.677001953125,NULL,71263);

-- Austin's camp anchor, recorded across seven captures.
UPDATE `creature` SET `position_x`=183.23785400390625, `position_y`=-2295.26904296875,
 `position_z`=82.24421691894531, `orientation`=0.2302531749010086
WHERE `id`=161666 AND `map`=2175 AND `phaseId`=15017;

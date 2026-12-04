-- Retail 71240/71263: only the rescued camp phase has Jaina's channeling aura.
-- It provides the visual and natively triggers spell 1239043 every 2000 ms.
INSERT INTO `creature_addon` (`guid`, `auras`)
SELECT `guid`, '1239042' FROM `creature`
WHERE `id`=156807 AND `map`=2175 AND `phaseId`=13835
ON DUPLICATE KEY UPDATE `auras`=TRIM(CONCAT(
    TRIM(REPLACE(CONCAT(' ', COALESCE(`auras`, ''), ' '), ' 1239042 ', ' ')),
    ' 1239042'));

-- Recorded camp location; the visible lift is the aura, not movement/hover flags.
UPDATE `creature` SET
    `position_x`=188.859375, `position_y`=-2290.2275390625,
    `position_z`=81.69564819335938, `orientation`=0.4517647922039032
WHERE `id`=156807 AND `map`=2175 AND `phaseId`=13835;

-- 295 recorded spell 1239043 packets share this fixed sky destination.
DELETE FROM `spell_target_position` WHERE `ID`=1239043 AND `EffectIndex`=0;
INSERT INTO `spell_target_position`
    (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`)
VALUES
    (1239043, 0, 0, 2175, 846.4895629882812, -1609.8958740234375, 593.677001953125, NULL, 71263);

-- Austin camp anchor from14 observations across7 Retail captures.
UPDATE `creature` SET `position_x`=183.23785400390625,`position_y`=-2295.26904296875,`position_z`=82.24421691894531,`orientation`=0.2302531749010086
WHERE `id`=161666 AND `map`=2175 AND `phaseId`=15017;

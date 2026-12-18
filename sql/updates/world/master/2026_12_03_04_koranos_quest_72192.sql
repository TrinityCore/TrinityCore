-- =====================================================================
-- Halls of Infusion (map 2527): quest giver Watcher Koranos (191369)
-- Quest 72192 "Halls of Infusion: Entropy to Order"
-- Coords taken from in-game (.gps) - Seat of the Aspects, Valdrakken.
-- Map: 2444, Zone: 13862, Area: 14489
-- X: 305.998, Y: -1085.899, Z: 882.610, Orientation: 2.506
-- =====================================================================

-- 1) Spawn Watcher Koranos (191369) in Valdrakken (map 2444)
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`,
    `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`,
    `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`,
    `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`)
VALUES (3530000000004220, 191369, 2444, 13862, 14489, '0',
    0, 0, 0, -1, 0, 0,
    305.998, -1085.899, 882.610, 2.506, 300, 0,
    0, 100, 0, 0, 0, 0,
    0, '', NULL, 0);

-- 2) Quest 72192 provider - Watcher Koranos
INSERT IGNORE INTO `creature_queststarter` (`id`, `quest`) VALUES (191369, 72192);

-- 3) Quest 72192 ender - Watcher Koranos
INSERT IGNORE INTO `creature_questender` (`id`, `quest`) VALUES (191369, 72192);
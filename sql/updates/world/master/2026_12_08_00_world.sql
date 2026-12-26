-- Quest 9528 "A Cry For Help" (Azuremyst Isle): restore Magwin's escort path.
-- npc_magwin (src/server/scripts/Kalimdor/zone_azuremyst_isle.cpp) loads PATH_ESCORT_MAGWIN = 138498, which had
-- no points, so the escort never started ("EscortAI::Start: (script: npc_magwin) path is empty").
-- Points taken from AzerothCore's script_waypoint (entry 17312). The script reacts to node 17 (progress text),
-- 28 (quest credit) and 29 (hug), which match the waits below. Safe to run again.
SET @PATH := 138498;

DELETE FROM `waypoint_path` WHERE `PathId` = @PATH;
INSERT INTO `waypoint_path` (`PathId`, `MoveType`, `Flags`, `Velocity`, `Comment`) VALUES
(@PATH, 0, 0, NULL, 'Magwin - Escort (quest 9528 A Cry For Help)');

DELETE FROM `waypoint_path_node` WHERE `PathId` = @PATH;
INSERT INTO `waypoint_path_node` (`PathId`, `NodeId`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `Delay`) VALUES
(@PATH, 0, -4784.53, -11051.1, 3.48426, NULL, 0),
(@PATH, 1, -4805.51, -11037.3, 3.04394, NULL, 0),
(@PATH, 2, -4827.83, -11034.4, 1.74196, NULL, 0),
(@PATH, 3, -4852.63, -11033.7, 2.20866, NULL, 0),
(@PATH, 4, -4876.79, -11034.5, 3.17523, NULL, 0),
(@PATH, 5, -4895.49, -11038.3, 9.39089, NULL, 0),
(@PATH, 6, -4915.46, -11048.4, 12.3698, NULL, 0),
(@PATH, 7, -4937.29, -11067, 13.858, NULL, 0),
(@PATH, 8, -4966.58, -11067.5, 15.7548, NULL, 0),
(@PATH, 9, -4993.8, -11056.5, 19.1753, NULL, 0),
(@PATH, 10, -5017.84, -11052.6, 22.4766, NULL, 0),
(@PATH, 11, -5039.71, -11058.5, 25.8316, NULL, 0),
(@PATH, 12, -5057.29, -11045.5, 26.9725, NULL, 0),
(@PATH, 13, -5078.83, -11037.6, 29.0534, NULL, 0),
(@PATH, 14, -5104.16, -11039.2, 29.4402, NULL, 0),
(@PATH, 15, -5120.78, -11039.5, 30.1421, NULL, 0),
(@PATH, 16, -5140.83, -11039.8, 28.7881, NULL, 0),
(@PATH, 17, -5161.2, -11040.1, 27.8795, NULL, 4000),
(@PATH, 18, -5171.84, -11046.8, 27.1838, NULL, 0),
(@PATH, 19, -5186, -11056.4, 20.2349, NULL, 0),
(@PATH, 20, -5198.49, -11065.1, 18.8726, NULL, 0),
(@PATH, 21, -5214.06, -11074.7, 19.2157, NULL, 0),
(@PATH, 22, -5220.16, -11088.4, 19.8185, NULL, 0),
(@PATH, 23, -5233.65, -11098.8, 18.3494, NULL, 0),
(@PATH, 24, -5250.16, -11111.7, 16.439, NULL, 0),
(@PATH, 25, -5268.19, -11125.6, 12.6683, NULL, 0),
(@PATH, 26, -5286.27, -11130.7, 6.91225, NULL, 0),
(@PATH, 27, -5317.45, -11137.4, 4.96345, NULL, 0),
(@PATH, 28, -5334.85, -11154.4, 6.74266, NULL, 3000),
(@PATH, 29, -5353.87, -11171.6, 6.90391, NULL, 5000),
(@PATH, 30, -5354.24, -11171.9, 6.89, NULL, 0);

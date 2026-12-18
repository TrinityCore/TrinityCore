-- Old starting zones: spawn quest NPCs that had no spawn (approximate placement).
-- Positions: Wowhead map coordinates converted with UiMapAssignment.db2; Z from the server's terrain maps.
-- No phase set (PhaseId 0), so these NPCs are always visible. Refine with sniffs later.
-- See CONTENT-NOTES.md, Old starting zones: missing quest-giver spawns
SET @CGUID := (SELECT IFNULL(MAX(`guid`),0) FROM `creature` WHERE `guid` < 4000000000);
DELETE FROM `creature` WHERE `id` IN (13158,33166,34828,36335,36336,36337,36436,36676,36689,36745,36785,36921,43459,43461,43462,43508,43607,43611,43733,45228,45617,45878,45879,45880,46124,46125,48736) AND `guid` < 4000000000;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`MovementType`,`VerifiedBuild`) VALUES
(@CGUID+1,43733,0,0,0,'0',0,0,0,-1,0,0,-9139.65,-3033.26,107.87,5.0297,300,0,0,0,0), -- Colonel Troteman: 26708 AHHHHHHHHHHHH!
(@CGUID+2,43733,0,0,0,'0',0,0,0,-1,0,0,-9641.42,-3462.24,119.35,4.6161,300,0,0,0,0), -- Colonel Troteman: 26713, 26714, 26726
(@CGUID+3,43611,0,0,0,'0',0,0,0,-1,0,0,-9634.57,-3467.38,121.0,4.1711,300,0,0,0,0), -- John J. Keeshan: 26651, 26668, 26693, 26694
(@CGUID+4,43607,0,0,0,'0',0,0,0,-1,0,0,-9637.99,-3472.52,121.77,4.1977,300,0,0,0,0), -- Danforth: 26692 Shadowhide Extinction
(@CGUID+5,43459,0,0,0,'0',0,0,0,-1,0,0,-9463.32,-2825.19,65.33,5.4876,300,0,0,0,0), -- Messner: 26637 Field Kit: Chloroform
(@CGUID+6,43461,0,0,0,'0',0,0,0,-1,0,0,-9463.32,-2830.33,65.33,5.7233,300,0,0,0,0), -- Krakauer: 26636 Field Kit: Camouflage
(@CGUID+7,43462,0,0,0,'0',0,0,0,-1,0,0,-9466.74,-2827.76,65.33,5.7051,300,0,0,0,0), -- Danforth: 26638 Hunting the Hunters
(@CGUID+8,43508,0,0,0,'0',0,0,0,-1,0,0,-9670.53,-2838.04,52.36,2.5189,300,0,0,0,0), -- Brubaker: 26639, 26640
(@CGUID+9,45617,0,0,0,'0',0,0,0,-1,0,0,-153.33,1274.4,49.87,5.8291,300,0,0,0,0), -- Lady Sylvanas Windrunner: 27472-27601 (10 quests)
(@CGUID+10,45879,0,0,0,'0',0,0,0,-1,0,0,-164.53,1270.2,49.35,5.0925,300,0,0,0,0), -- Lord Walden: 27548, 27577
(@CGUID+11,45880,0,0,0,'0',0,0,0,-1,0,0,-161.73,1278.6,48.42,4.8489,300,0,0,0,0), -- Baron Ashbury: 27547 Of No Consequence
(@CGUID+12,45878,0,0,0,'0',0,0,0,-1,0,0,-157.53,1268.1,50.15,3.9298,300,0,0,0,0), -- Lord Godfrey: 27550, 27574, 27575, 27580, 27594
(@CGUID+13,45228,0,0,0,'0',0,0,0,-1,0,0,364.67,1106.4,106.26,0,300,0,0,0,0), -- Master Forteski: 27194, 27195
(@CGUID+14,46124,0,0,0,'0',0,0,0,-1,0,0,-699.33,1551.6,28.03,2.6979,300,0,0,0,0), -- Lady Sylvanas Windrunner: 27601 Cities in Dust (turn-in)
(@CGUID+15,46125,0,0,0,'0',0,0,0,-1,0,0,-697.93,1545.3,28.0,5.2373,300,0,0,0,0), -- High Warlord Cromush: 27322, 27510
(@CGUID+16,36335,1,0,0,'0',0,0,0,-1,0,0,4517.14,-5192.73,304.1,0,300,0,0,0,0), -- Image of Archmage Xylem: 14300 Trial of Fire
(@CGUID+17,36336,1,0,0,'0',0,0,0,-1,0,0,4609.06,-6802.99,212.01,0,300,0,0,0,0), -- Image of Archmage Xylem: 24478 Trial of Frost
(@CGUID+18,36337,1,0,0,'0',0,0,0,-1,0,0,4395.79,-5082.44,335.51,0,300,0,0,0,0), -- Image of Archmage Xylem: 24479 Trial of Shadow
(@CGUID+19,36436,1,0,0,'0',0,0,0,-1,0,0,3910.42,-4905.97,149.71,2.46,300,0,0,0,0), -- Spirit of Azuregos: 14389, 14390, 14391
(@CGUID+20,36676,1,0,0,'0',0,0,0,-1,0,0,4627.45,-7062.17,113.43,1.3253,300,0,0,0,0), -- Azuregos: 14392 Farewell, Minnow
(@CGUID+21,36689,1,0,0,'0',0,0,0,-1,0,0,4774.53,-7332.39,127.91,3.1358,300,0,0,0,0), -- Kalecgos: 24467 Fade to Black
(@CGUID+22,36745,1,0,0,'0',0,0,0,-1,0,0,3733.92,-5269.94,83.67,5.3615,300,0,0,0,0), -- Captain Tork: 14487, 24448, 24449
(@CGUID+23,36785,1,0,0,'0',0,0,0,-1,0,0,2605.05,-4172.53,158.33,5.7921,300,0,0,0,0), -- Bombardier Captain Smooks: 14475, 14476, 14477
(@CGUID+24,36921,1,0,0,'0',0,0,0,-1,0,0,3402.98,-5655.96,5.85,5.5,300,0,0,0,0), -- Sergeant Hort: 24436 Halo Drops
(@CGUID+25,33166,1,0,0,'0',0,0,0,-1,0,0,5765.98,-163.91,13.82,3.7191,300,0,0,0,0), -- Thessera: 13586, 13587, 13940
(@CGUID+26,48736,1,0,0,'0',0,0,0,-1,0,0,10315.66,2440.8,1330.15,2.8892,300,0,0,0,0), -- Genn Greymane: 26385 Breaking Waves of Change
(@CGUID+27,34828,1,0,0,'0',0,0,0,-1,0,0,-622.42,-3371.83,91.69,1.8054,300,0,0,0,0), -- Kala'ma: 14068 Waptor Twapping
(@CGUID+28,13158,0,0,0,'0',0,0,0,-1,0,0,2533.09,-920.58,56.32,0,300,0,0,0,0); -- Lieutenant Sanders: 25010, 25046

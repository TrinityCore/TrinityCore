-- Quilboar Treasures: missing Exile's Reach spawn, observed in Retail 71240.
-- Allocate/recheck @OGUID when integrating. This value is free at 2ce3ec2 + TDB1210.26091.
-- The 7200-second respawn follows existing Exile's Reach treasure spawn data;
-- it is not a respawn interval measured in the capture.
SET @OGUID := 11800005;
DELETE FROM `gameobject` WHERE `guid`=@OGUID AND `id`=329918;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`VerifiedBuild`) VALUES
(@OGUID,329918,2175,10424,10588,'0',0,0,0,-1,97.0590286254883,-2497.2744140625,95.8364028930664,2.08935594558716,-0.104234218597412,-0.0705690383911133,0.861006736755371,0.492770370208891,7200,255,1,71240);

DELETE FROM `gameobject_template_locale` WHERE `entry`=329918 AND `locale`='ruRU';
INSERT INTO `gameobject_template_locale` (`entry`,`locale`,`name`,`castBarCaption`,`unk1`,`VerifiedBuild`) VALUES
(329918,'ruRU','Сокровища свинобразов','Открывание','',71240);

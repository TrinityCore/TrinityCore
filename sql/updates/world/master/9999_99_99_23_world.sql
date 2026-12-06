-- Captured Exile's Reach positions and packed-rotation reconstructions.

-- GUIDs require the ordinary target-database allocation check on integration.

-- Respawn/phase columns use schema defaults; no Retail respawn interval is asserted.

DELETE FROM `gameobject` WHERE `guid`=11800005 AND `id`=329918;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`animprogress`,`state`,`VerifiedBuild`) VALUES
(11800005,329918,2175,10424,10588,'0',-1,97.0590286254883,-2497.2744140625,95.8364028930664,2.08935594558716,-0.104234218597412,-0.0705690383911133,0.861006736755371,0.492770370208891,255,1,71240);

DELETE FROM `gameobject_template_locale` WHERE `entry`=329918 AND `locale`='ruRU';
INSERT INTO `gameobject_template_locale` (`entry`,`locale`,`name`,`castBarCaption`,`unk1`,`VerifiedBuild`) VALUES
(329918,'ruRU','Сокровища свинобразов','Открывание','',71240);

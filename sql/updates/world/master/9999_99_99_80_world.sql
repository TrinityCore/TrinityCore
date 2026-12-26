-- Captured Exile's Reach positions and packed-rotation reconstructions.

-- GUIDs require the ordinary target-database allocation check on integration.

-- Respawn/phase columns use schema defaults; no Retail respawn interval is asserted.

DELETE FROM `gameobject` WHERE `guid`=11811020 AND `id`=329919;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`animprogress`,`state`,`VerifiedBuild`) VALUES
(11811020,329919,2175,10424,0,'0',-1,585.4617919921875,-2524.276123046875,157.1179656982422,0.6474065184593201,0.08806371688842773,-0.08600044250488281,0.3215293884277344,0.9388650371773604,255,1,71263);

DELETE FROM `gameobject` WHERE `guid`=11811021 AND `id`=339770;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`animprogress`,`state`,`VerifiedBuild`) VALUES
(11811021,339770,2175,10424,0,'0',-1,-108.31944274902344,-2448.069580078125,15.123478889465332,3.8863365650177,-0.010496139526367188,-0.01776885986328125,-0.9311933517456055,0.36394098469255587,255,1,71263);

DELETE FROM `gameobject_template_locale` WHERE `entry`=329919 AND `locale`='ruRU';
INSERT INTO `gameobject_template_locale` (`entry`,`locale`,`name`,`castBarCaption`,`unk1`,`VerifiedBuild`) VALUES
(329919,'ruRU','Украденные припасы','Открывание','',71263);

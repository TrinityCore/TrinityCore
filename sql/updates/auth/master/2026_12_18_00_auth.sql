DELETE FROM `build_info` WHERE `build` IN (71535);
INSERT INTO `build_info` (`build`,`majorVersion`,`minorVersion`,`bugfixVersion`,`hotfixVersion`) VALUES
(71535,12,1,7,NULL);

DELETE FROM `build_auth_key` WHERE `build`=71535 AND `platform`='Mac' AND `arch`='A64' AND `type`='WoW';
DELETE FROM `build_auth_key` WHERE `build`=71535 AND `platform`='Mac' AND `arch`='A64' AND `type`='WoWC';
DELETE FROM `build_auth_key` WHERE `build`=71535 AND `platform`='Mac' AND `arch`='x64' AND `type`='WoW';
DELETE FROM `build_auth_key` WHERE `build`=71535 AND `platform`='Mac' AND `arch`='x64' AND `type`='WoWC';
DELETE FROM `build_auth_key` WHERE `build`=71535 AND `platform`='Win' AND `arch`='A64' AND `type`='WoW';
DELETE FROM `build_auth_key` WHERE `build`=71535 AND `platform`='Win' AND `arch`='A64' AND `type`='WoWC';
DELETE FROM `build_auth_key` WHERE `build`=71535 AND `platform`='Win' AND `arch`='x64' AND `type`='WoW';
DELETE FROM `build_auth_key` WHERE `build`=71535 AND `platform`='Win' AND `arch`='x64' AND `type`='WoWC';
INSERT INTO `build_auth_key` (`build`,`platform`,`arch`,`type`,`key`) VALUES
(71535,'Mac','A64','WoW',0x905E1451A2812B225F2BE87CC8FF507B),
(71535,'Mac','A64','WoWC',0x985905B1C0040D74BB682121DD6B7E7E),
(71535,'Mac','x64','WoW',0xA304A6869DA696F75F61ECAE847936EE),
(71535,'Mac','x64','WoWC',0xC77882795DD9BD57A0A5A19B1F717880),
(71535,'Win','A64','WoW',0x39094555D0C85D9A6D836E15EE40C50C),
(71535,'Win','A64','WoWC',0x66C9134300B691725FD61A92ACCBE611),
(71535,'Win','x64','WoW',0xE8EB7E4497B37242107F90211EDB91BF),
(71535,'Win','x64','WoWC',0x0CA75DF534326095A16998AD696304A1);

UPDATE `realmlist` SET `gamebuild`=71535 WHERE `gamebuild`=71423;

ALTER TABLE `realmlist` CHANGE `gamebuild` `gamebuild` int unsigned NOT NULL DEFAULT '71535';

DELETE FROM `build_info` WHERE `build` IN (71423);
INSERT INTO `build_info` (`build`,`majorVersion`,`minorVersion`,`bugfixVersion`,`hotfixVersion`) VALUES
(71423,12,1,7,NULL);

DELETE FROM `build_auth_key` WHERE `build`=71423 AND `platform`='Mac' AND `arch`='A64' AND `type`='WoW';
DELETE FROM `build_auth_key` WHERE `build`=71423 AND `platform`='Mac' AND `arch`='A64' AND `type`='WoWC';
DELETE FROM `build_auth_key` WHERE `build`=71423 AND `platform`='Mac' AND `arch`='x64' AND `type`='WoW';
DELETE FROM `build_auth_key` WHERE `build`=71423 AND `platform`='Mac' AND `arch`='x64' AND `type`='WoWC';
DELETE FROM `build_auth_key` WHERE `build`=71423 AND `platform`='Win' AND `arch`='A64' AND `type`='WoWC';
DELETE FROM `build_auth_key` WHERE `build`=71423 AND `platform`='Win' AND `arch`='x64' AND `type`='WoW';
DELETE FROM `build_auth_key` WHERE `build`=71423 AND `platform`='Win' AND `arch`='x64' AND `type`='WoWC';
INSERT INTO `build_auth_key` (`build`,`platform`,`arch`,`type`,`key`) VALUES
(71423,'Mac','A64','WoW',0xCAB8C1B7DB5BD9611B8A324D7903D48E),
(71423,'Mac','A64','WoWC',0x4FB85B4CDE00FC0F03F0371A2E47CAFB),
(71423,'Mac','x64','WoW',0xAB2D1640DC1701FEA4D3A21DA4A1B0B4),
(71423,'Mac','x64','WoWC',0xF908B9B03CB6EFCD52EE208969ADB0FC),
(71423,'Win','A64','WoWC',0xC30A8BD82008BF5E5EE720975E3C0D4B),
(71423,'Win','x64','WoW',0x5E6799FBAFC28BBCD3455BD84BE75FB4),
(71423,'Win','x64','WoWC',0xE0AC880251D1040ED6A6766DA1345F5C);

UPDATE `realmlist` SET `gamebuild`=71423 WHERE `gamebuild`=70961;

ALTER TABLE `realmlist` CHANGE `gamebuild` `gamebuild` int unsigned NOT NULL DEFAULT '71423';

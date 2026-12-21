DELETE FROM `build_info` WHERE `build` IN (71586);
INSERT INTO `build_info` (`build`,`majorVersion`,`minorVersion`,`bugfixVersion`,`hotfixVersion`) VALUES
(71586,12,1,7,NULL);

DELETE FROM `build_auth_key` WHERE `build`=71586 AND `platform`='Mac' AND `arch`='A64' AND `type`='WoW';
DELETE FROM `build_auth_key` WHERE `build`=71586 AND `platform`='Mac' AND `arch`='A64' AND `type`='WoWC';
DELETE FROM `build_auth_key` WHERE `build`=71586 AND `platform`='Mac' AND `arch`='x64' AND `type`='WoW';
DELETE FROM `build_auth_key` WHERE `build`=71586 AND `platform`='Mac' AND `arch`='x64' AND `type`='WoWC';
DELETE FROM `build_auth_key` WHERE `build`=71586 AND `platform`='Win' AND `arch`='A64' AND `type`='WoW';
DELETE FROM `build_auth_key` WHERE `build`=71586 AND `platform`='Win' AND `arch`='A64' AND `type`='WoWC';
DELETE FROM `build_auth_key` WHERE `build`=71586 AND `platform`='Win' AND `arch`='x64' AND `type`='WoW';
DELETE FROM `build_auth_key` WHERE `build`=71586 AND `platform`='Win' AND `arch`='x64' AND `type`='WoWC';
INSERT INTO `build_auth_key` (`build`,`platform`,`arch`,`type`,`key`) VALUES
(71586,'Mac','A64','WoW',0x7C3AD8670CBD02106FD7ADCD0777CB03),
(71586,'Mac','A64','WoWC',0x7108E3B2BD88ED9FB1D1882160086416),
(71586,'Mac','x64','WoW',0xD037BE0081984148BFB878B6DE288F03),
(71586,'Mac','x64','WoWC',0xD4FE8D23C434C9C4BA3A443D03185275),
(71586,'Win','A64','WoW',0xF52B1C55D3314BB298933A6690729CD5),
(71586,'Win','A64','WoWC',0x0EC81D46F31007A32D3BED73297544A0),
(71586,'Win','x64','WoW',0x999BB845B5DA536AF4040CB2D245A3FF),
(71586,'Win','x64','WoWC',0x456163293FF112720D1879CD7A72751B);

UPDATE `realmlist` SET `gamebuild`=71586 WHERE `gamebuild`=71535;

ALTER TABLE `realmlist` CHANGE `gamebuild` `gamebuild` int unsigned NOT NULL DEFAULT '71586';

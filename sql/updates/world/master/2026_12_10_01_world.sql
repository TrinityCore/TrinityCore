-- Fix Hunter trainer gossip menus in Exile's Reach (Alliance: 24886, Horde: 25563)
DELETE FROM `gossip_menu` WHERE `MenuID` = 25563 AND `TextID` = 13557;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES
(25563, 13557, 69814);

UPDATE `gossip_menu_option` SET `OptionText` = NULL, `OptionBroadcastTextID` = 30181 WHERE `MenuID` IN (24886, 25563) AND `OptionID` = 0;

DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (24886, 25563) AND `OptionID` = 2;

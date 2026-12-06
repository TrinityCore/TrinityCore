-- WarbandScenePlacement.db2
CREATE TABLE IF NOT EXISTS `warband_scene_placement` (
  `PositionX` float NOT NULL DEFAULT '0',
  `PositionY` float NOT NULL DEFAULT '0',
  `PositionZ` float NOT NULL DEFAULT '0',
  `ID` int unsigned NOT NULL DEFAULT '0',
  `WarbandSceneID` int unsigned NOT NULL DEFAULT '0',
  `SlotType` int NOT NULL DEFAULT '0',
  `Rotation` float NOT NULL DEFAULT '0',
  `Scale` float NOT NULL DEFAULT '0',
  `Unknown1100_1` int unsigned NOT NULL DEFAULT '0',
  `Unknown1100_2` int unsigned NOT NULL DEFAULT '0',
  `Unknown1200_1` int NOT NULL DEFAULT '0',
  `SlotID` int NOT NULL DEFAULT '0',
  `Unknown1200_2` int NOT NULL DEFAULT '0',
  `VerifiedBuild` int NOT NULL DEFAULT '0',
  PRIMARY KEY (`ID`,`VerifiedBuild`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

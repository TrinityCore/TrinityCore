-- Character selection warband groups and their scene placements
CREATE TABLE `battlenet_account_warband_groups` (
  `battlenetAccountId` int unsigned NOT NULL,
  `groupId` bigint unsigned NOT NULL,
  `snapshotIndex` tinyint unsigned NOT NULL DEFAULT '0',
  `orderIndex` tinyint unsigned NOT NULL DEFAULT '0',
  `warbandSceneId` int unsigned NOT NULL DEFAULT '0',
  `flags` int unsigned NOT NULL DEFAULT '0',
  `contentSetId` int NOT NULL DEFAULT '0',
  `name` varchar(511) NOT NULL DEFAULT '',
  PRIMARY KEY (`battlenetAccountId`,`groupId`),
  CONSTRAINT `fk_battlenet_account_warband_groups` FOREIGN KEY (`battlenetAccountId`) REFERENCES `battlenet_accounts` (`id`) ON DELETE RESTRICT ON UPDATE RESTRICT
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE `battlenet_account_warband_group_members` (
  `battlenetAccountId` int unsigned NOT NULL,
  `groupId` bigint unsigned NOT NULL,
  `warbandScenePlacementId` int unsigned NOT NULL,
  `memberIndex` int unsigned NOT NULL DEFAULT '0',
  `type` int NOT NULL DEFAULT '0',
  `contentSetId` int NOT NULL DEFAULT '0',
  `characterGuidHigh` bigint unsigned NOT NULL,
  `characterGuidLow` bigint unsigned NOT NULL,
  `gameAccountId` int unsigned NOT NULL,
  PRIMARY KEY (`battlenetAccountId`,`groupId`,`warbandScenePlacementId`),
  CONSTRAINT `fk_battlenet_account_warband_group_members` FOREIGN KEY (`battlenetAccountId`,`groupId`) REFERENCES `battlenet_account_warband_groups` (`battlenetAccountId`,`groupId`) ON DELETE CASCADE ON UPDATE RESTRICT
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

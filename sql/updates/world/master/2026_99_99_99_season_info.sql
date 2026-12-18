DROP TABLE IF EXISTS `game_event_arena_seasons`;
DROP TABLE IF EXISTS `game_event_season_info`;
CREATE TABLE IF NOT EXISTS `game_event_season_info` (
  `SeasonType` tinyint unsigned NOT NULL,
  `SeasonId` int unsigned NOT NULL,
  `EventEntry` tinyint unsigned NOT NULL DEFAULT '0',
  `StartTime` timestamp NULL DEFAULT NULL,
  `EndTime` timestamp NULL DEFAULT NULL,
  `Comment` varchar(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci DEFAULT NULL,
  PRIMARY KEY (`SeasonType`,`SeasonId`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

DELETE FROM `game_event_season_info`;
INSERT INTO `game_event_season_info` (`SeasonType`, `SeasonId`, `EventEntry`, `StartTime`, `EndTime`, `Comment`) VALUES
(0, 41, 0, '2026-03-17 06:00:00', '2026-08-11 06:00:00', 'Arena Midnight Season 1'),
(0, 42, 0, '2026-08-18 06:00:00', NULL, 'Arena Midnight Season 2'),
(1, 37, 0, '2026-08-18 06:00:00', NULL, 'Mythic+ Midnight Season 2'),
(2, 120, 0, '2026-08-18 06:00:00', NULL, 'Mythic+ Midnight Season 2'),
(3, 40, 0, '2026-08-18 06:00:00', NULL, 'Pvp Midnight Season 2'),
(5, 1077, 0, '2026-08-18 06:00:00', NULL, 'Unk Midnight Season 2');

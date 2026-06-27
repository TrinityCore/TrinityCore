CREATE TABLE IF NOT EXISTS `character_bot_formation` (
  `owner_guid` BIGINT UNSIGNED NOT NULL,
  `formation`  TINYINT UNSIGNED NOT NULL DEFAULT 1,
  `spacing`    FLOAT NOT NULL DEFAULT 2.5,
  PRIMARY KEY (`owner_guid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='Per-owner bot follow formation + spacing (custom).';

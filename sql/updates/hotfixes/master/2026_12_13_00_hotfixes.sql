ALTER TABLE `area_table` ADD COLUMN `ExplorationLevel` tinyint NOT NULL DEFAULT 0 AFTER `UwZoneMusic`;

ALTER TABLE `cfg_regions` ADD COLUMN `Name` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NULL AFTER `Tag`;

--
-- Table structure for table `cfg_regions_locale`
--
DROP TABLE IF EXISTS `cfg_regions_locale`;
CREATE TABLE `cfg_regions_locale` (
  `ID` int unsigned NOT NULL DEFAULT '0',
  `locale` varchar(4) NOT NULL,
  `Name_lang` text,
  `VerifiedBuild` int NOT NULL DEFAULT '0',
  PRIMARY KEY (`ID`,`locale`,`VerifiedBuild`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci
PARTITION BY LIST  COLUMNS(locale)
(PARTITION deDE VALUES IN ('deDE') ENGINE = InnoDB,
 PARTITION esES VALUES IN ('esES') ENGINE = InnoDB,
 PARTITION esMX VALUES IN ('esMX') ENGINE = InnoDB,
 PARTITION frFR VALUES IN ('frFR') ENGINE = InnoDB,
 PARTITION itIT VALUES IN ('itIT') ENGINE = InnoDB,
 PARTITION koKR VALUES IN ('koKR') ENGINE = InnoDB,
 PARTITION ptBR VALUES IN ('ptBR') ENGINE = InnoDB,
 PARTITION ruRU VALUES IN ('ruRU') ENGINE = InnoDB,
 PARTITION zhCN VALUES IN ('zhCN') ENGINE = InnoDB,
 PARTITION zhTW VALUES IN ('zhTW') ENGINE = InnoDB);

ALTER TABLE `character_loadout` ADD COLUMN `Unknown1217` int NOT NULL DEFAULT 0 AFTER `ItemContext`;

ALTER TABLE `currency_types` ADD COLUMN `MaxQtyCurveID` int NOT NULL DEFAULT 0 AFTER `AccountTransferPercentage`;

ALTER TABLE `faction` ADD COLUMN `RenownThresholdCurveID` int NOT NULL DEFAULT 0 AFTER `RenownCurrencyID`;

ALTER TABLE `global_curve` ADD COLUMN `Subtype` int NOT NULL DEFAULT 0 AFTER `Type`;

ALTER TABLE `item`
  ADD COLUMN `ItemPetFoodID` int NOT NULL DEFAULT 0 AFTER `SheatheType`,
  CHANGE COLUMN `Unknown1200` `AmmoType` tinyint UNSIGNED NOT NULL DEFAULT 0 AFTER `ModifiedCraftingReagentItemID`;

ALTER TABLE `item_sparse` ADD COLUMN `AmmoType` tinyint UNSIGNED NOT NULL DEFAULT 0 AFTER `OverallQualityID`;

ALTER TABLE `map` ADD COLUMN `OceanLiquidTypeID` int NOT NULL DEFAULT 0 AFTER `WdtFileDataID`;

ALTER TABLE `name_gen` ADD COLUMN `NameType` tinyint UNSIGNED NOT NULL DEFAULT 0 AFTER `Sex`;

--
-- Table structure for table `player_expected_stat`
--
DROP TABLE IF EXISTS `player_expected_stat`;
CREATE TABLE `player_expected_stat` (
  `ID` int unsigned NOT NULL DEFAULT '0',
  `Level` int NOT NULL DEFAULT '0',
  `ClassID` int NOT NULL DEFAULT '0',
  `ContentSetID` int NOT NULL DEFAULT '0',
  `BaseMana` int NOT NULL DEFAULT '0',
  `HPPerStamina` int NOT NULL DEFAULT '0',
  `BaseItemLevel` int NOT NULL DEFAULT '0',
  `CritPerAgility` float NOT NULL DEFAULT '0',
  `SpellCritPerIntellect` float NOT NULL DEFAULT '0',
  `VerifiedBuild` int NOT NULL DEFAULT '0',
  PRIMARY KEY (`ID`,`VerifiedBuild`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

ALTER TABLE `skill_line_ability`
  ADD COLUMN `CharacterPoints1` int NOT NULL DEFAULT 0 AFTER `SkillupSkillLineID`,
  ADD COLUMN `CharacterPoints2` int NOT NULL DEFAULT 0 AFTER `CharacterPoints1`;

ALTER TABLE `spell_duration` ADD COLUMN `DurationPerLevel` int NOT NULL DEFAULT 0 AFTER `Duration`;

ALTER TABLE `trait_currency` ADD COLUMN `SourcedMax` int NOT NULL DEFAULT 0 AFTER `PlayerDataElementCharacterID`;

ALTER TABLE `trait_currency_source` ADD COLUMN `SuperDistrictSetID` int NOT NULL DEFAULT 0 AFTER `TraitNodeEntryID`;

ALTER TABLE `trait_system` ADD COLUMN `SpecializationID` int NOT NULL DEFAULT 0 AFTER `VariationType`;

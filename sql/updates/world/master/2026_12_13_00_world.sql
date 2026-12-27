ALTER TABLE `character_template` ADD COLUMN `Purpose` int UNSIGNED NOT NULL DEFAULT 0 AFTER `Id`;

ALTER TABLE `quest_template`
  ADD COLUMN `QuestLevel` smallint NOT NULL DEFAULT 1 AFTER `QuestType`,
  ADD COLUMN `MinLevel` tinyint UNSIGNED NOT NULL DEFAULT 0 AFTER `QuestPackageID`;

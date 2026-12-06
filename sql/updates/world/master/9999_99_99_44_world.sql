-- PR32208: reviewable Wowhead population-aggregate approximations.
-- Existing source/item identities come from the preceding migration and Retail sniffs.
-- These rounded rates are server tuning proposals, not native per-eligible-kill Retail probabilities.
-- Wowhead collection build and eligibility are unknown; comments/claims are not implemented as conditions.
-- Change only exact canonical prior proposals; preserve custom bindings, groups, conditions, rows and counts.
START TRANSACTION;

-- https://www.wowhead.com/npc=152571/harpy-snatcher: item4775 2845/6258 -> 45.46%.
-- Retrieved 2026-12-06T01:49:29.564388+00:00; raw SHA256 607a5003719edf627c2ccd17cec2814b1bde0fa92380e3f89c7805c8fd893457.

-- https://www.wowhead.com/npc=152571/harpy-snatcher: item4776 875/6258 -> 13.98%.
-- Retrieved 2026-12-06T01:49:29.564388+00:00; raw SHA256 607a5003719edf627c2ccd17cec2814b1bde0fa92380e3f89c7805c8fd893457.
UPDATE `creature_loot_template` AS `target`
JOIN (
  SELECT `Entry`,`GroupId` FROM `creature_loot_template`
  WHERE `Entry`=152571 AND `GroupId`=1
  GROUP BY `Entry`,`GroupId`
  HAVING COUNT(*)=2
    AND SUM(`ItemType`=0 AND `Item`=4775 AND `QuestRequired`=0 AND `LootMode`=1 AND `MinCount`=1 AND `MaxCount`=1 AND `Chance`=25 AND BINARY `Comment`=BINARY (CONVERT(X'486172707920536E617463686572202D206F62736572766564206974656D3B2070726F706F73656432357063742C20616C6C6F7773206974656D6C657373206C6F6F74' USING utf8mb4) COLLATE utf8mb4_bin))=1
    AND SUM(`ItemType`=0 AND `Item`=4776 AND `QuestRequired`=0 AND `LootMode`=1 AND `MinCount`=1 AND `MaxCount`=1 AND `Chance`=25 AND BINARY `Comment`=BINARY (CONVERT(X'486172707920536E617463686572202D206F62736572766564206974656D3B2070726F706F73656432357063742C20616C6C6F7773206974656D6C657373206C6F6F74' USING utf8mb4) COLLATE utf8mb4_bin))=1
) AS `eligible` ON `eligible`.`Entry`=`target`.`Entry` AND `eligible`.`GroupId`=`target`.`GroupId`
SET `target`.`Chance`=CASE `target`.`Item` WHEN 4775 THEN 45.46 WHEN 4776 THEN 13.98 END,
    `target`.`Comment`=CASE `target`.`Item` WHEN 4775 THEN CONVERT(X'576F77686561642061676772656761746520617070726F78696D6174696F6E20323834352F363235383B2050524F504F5345442034352E34367063743B20656C69676962696C6974792F6275696C6420756E6B6E6F776E' USING utf8mb4) COLLATE utf8mb4_bin WHEN 4776 THEN CONVERT(X'576F77686561642061676772656761746520617070726F78696D6174696F6E203837352F363235383B2050524F504F5345442031332E39387063743B20656C69676962696C6974792F6275696C6420756E6B6E6F776E' USING utf8mb4) COLLATE utf8mb4_bin END
WHERE `target`.`Entry`=152571 AND `target`.`ItemType`=0 AND `target`.`Item` IN (4775,4776)
  AND (SELECT COUNT(*) FROM `creature_template_difficulty` WHERE `Entry`=152571 AND `DifficultyID` IN (0,1) AND `LootID`=152571)=2
  AND NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=1 AND `SourceGroup`=152571 AND `SourceEntry` IN (0,4775,4776));


-- https://www.wowhead.com/npc=152843/harpy-boltcaller: item4775 2696/6067 -> 44.44%.
-- Retrieved 2026-12-06T01:50:26.966602+00:00; raw SHA256 e791cbf62daff970487da34288d82be0b1b7b62cb748f7ddf8f379fb81e859fb.
UPDATE `creature_loot_template` AS `target`
JOIN (
  SELECT `Entry`,`GroupId` FROM `creature_loot_template`
  WHERE `Entry`=152843 AND `GroupId`=1
  GROUP BY `Entry`,`GroupId`
  HAVING COUNT(*)=1
    AND SUM(`ItemType`=0 AND `Item`=4775 AND `QuestRequired`=0 AND `LootMode`=1 AND `MinCount`=1 AND `MaxCount`=1 AND `Chance`=25 AND BINARY `Comment`=BINARY (CONVERT(X'486172707920426F6C7463616C6C6572202D206F62736572766564206974656D20616E64206974656D6C65737320726573706F6E7365733B2070726F706F7365643235706374' USING utf8mb4) COLLATE utf8mb4_bin))=1
) AS `eligible` ON `eligible`.`Entry`=`target`.`Entry` AND `eligible`.`GroupId`=`target`.`GroupId`
SET `target`.`Chance`=CASE `target`.`Item` WHEN 4775 THEN 44.44 END,
    `target`.`Comment`=CASE `target`.`Item` WHEN 4775 THEN CONVERT(X'576F77686561642061676772656761746520617070726F78696D6174696F6E20323639362F363036373B2050524F504F5345442034342E34347063743B20656C69676962696C6974792F6275696C6420756E6B6E6F776E' USING utf8mb4) COLLATE utf8mb4_bin END
WHERE `target`.`Entry`=152843 AND `target`.`ItemType`=0 AND `target`.`Item` IN (4775)
  AND (SELECT COUNT(*) FROM `creature_template_difficulty` WHERE `Entry`=152843 AND `DifficultyID` IN (0,1) AND `LootID`=152843)=2
  AND NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=1 AND `SourceGroup`=152843 AND `SourceEntry` IN (0,4775));

COMMIT;

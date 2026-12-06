-- PR32205: reviewable Wowhead population-aggregate approximations.
-- Existing source/item identities come from the preceding migration and Retail sniffs.
-- These rounded rates are server tuning proposals, not native per-eligible-kill Retail probabilities.
-- Wowhead collection build and eligibility are unknown; comments/claims are not implemented as conditions.
-- Change only exact canonical prior proposals; preserve custom bindings, groups, conditions, rows and counts.
START TRANSACTION;

-- https://www.wowhead.com/npc=160394/barrow-spider: item3167 20610/31082 -> 66.31%.
-- Retrieved 2026-12-06T01:50:33.248353+00:00; raw SHA256 f2c306881db38744fe0ebeb530bfb74710eec3d6aa59dcfc92bfc22553c90f46.

-- https://www.wowhead.com/npc=160394/barrow-spider: item3931 10407/31082 -> 33.48%.
-- Retrieved 2026-12-06T01:50:33.248353+00:00; raw SHA256 f2c306881db38744fe0ebeb530bfb74710eec3d6aa59dcfc92bfc22553c90f46.
UPDATE `creature_loot_template` AS `target`
JOIN (
  SELECT `Entry`,`GroupId` FROM `creature_loot_template`
  WHERE `Entry`=160394 AND `GroupId`=1
  GROUP BY `Entry`,`GroupId`
  HAVING COUNT(*)=2
    AND SUM(`ItemType`=0 AND `Item`=3167 AND `QuestRequired`=0 AND `LootMode`=1 AND `MinCount`=1 AND `MaxCount`=1 AND `Chance`=0 AND BINARY `Comment`=BINARY (_utf8mb4'Barrow Spider - observed item 3167; proposed equal-choice junk group' COLLATE utf8mb4_bin))=1
    AND SUM(`ItemType`=0 AND `Item`=3931 AND `QuestRequired`=0 AND `LootMode`=1 AND `MinCount`=1 AND `MaxCount`=1 AND `Chance`=0 AND BINARY `Comment`=BINARY (_utf8mb4'Barrow Spider - observed item 3931; proposed equal-choice junk group' COLLATE utf8mb4_bin))=1
) AS `eligible` ON `eligible`.`Entry`=`target`.`Entry` AND `eligible`.`GroupId`=`target`.`GroupId`
SET `target`.`Chance`=CASE `target`.`Item` WHEN 3167 THEN 66.31 WHEN 3931 THEN 33.48 END,
    `target`.`Comment`=CASE `target`.`Item` WHEN 3167 THEN _utf8mb4'Wowhead aggregate approximation 20610/31082; PROPOSED 66.31pct; eligibility/build unknown' COLLATE utf8mb4_bin WHEN 3931 THEN _utf8mb4'Wowhead aggregate approximation 10407/31082; PROPOSED 33.48pct; eligibility/build unknown' COLLATE utf8mb4_bin END
WHERE `target`.`Entry`=160394 AND `target`.`ItemType`=0 AND `target`.`Item` IN (3167,3931)
  AND (SELECT COUNT(*) FROM `creature_template_difficulty` WHERE `Entry`=160394 AND `DifficultyID` IN (0,1) AND `LootID`=160394)=2
  AND NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=1 AND `SourceGroup`=160394 AND `SourceEntry` IN (0,3167,3931));


-- https://www.wowhead.com/npc=160394/barrow-spider: item175244 1537/31082 -> 4.94%.
-- Retrieved 2026-12-06T01:50:33.248353+00:00; raw SHA256 f2c306881db38744fe0ebeb530bfb74710eec3d6aa59dcfc92bfc22553c90f46.
UPDATE `creature_loot_template` AS `target`
JOIN (
  SELECT `Entry`,`GroupId` FROM `creature_loot_template`
  WHERE `Entry`=160394 AND `GroupId`=0 AND `ItemType`=0 AND `Item`=175244
  GROUP BY `Entry`,`GroupId`
  HAVING COUNT(*)=1
    AND SUM(`ItemType`=0 AND `Item`=175244 AND `QuestRequired`=0 AND `LootMode`=1 AND `MinCount`=1 AND `MaxCount`=1 AND `Chance`=10 AND BINARY `Comment`=BINARY (_utf8mb4'Barrow Spider - observed Spider-Eye Ring; PROPOSED 10 percent, not a measured Retail rate' COLLATE utf8mb4_bin))=1
) AS `eligible` ON `eligible`.`Entry`=`target`.`Entry` AND `eligible`.`GroupId`=`target`.`GroupId`
SET `target`.`Chance`=CASE `target`.`Item` WHEN 175244 THEN 4.94 END,
    `target`.`Comment`=CASE `target`.`Item` WHEN 175244 THEN _utf8mb4'Wowhead aggregate approximation 1537/31082; PROPOSED 4.94pct; eligibility/build unknown' COLLATE utf8mb4_bin END
WHERE `target`.`Entry`=160394 AND `target`.`ItemType`=0 AND `target`.`Item` IN (175244)
  AND (SELECT COUNT(*) FROM `creature_template_difficulty` WHERE `Entry`=160394 AND `DifficultyID` IN (0,1) AND `LootID`=160394)=2
  AND NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=1 AND `SourceGroup`=160394 AND `SourceEntry` IN (0,175244));

COMMIT;

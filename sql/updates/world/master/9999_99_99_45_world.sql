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
    AND SUM(`ItemType`=0 AND `Item`=3167 AND `QuestRequired`=0 AND `LootMode`=1 AND `MinCount`=1 AND `MaxCount`=1 AND `Chance`=0 AND BINARY `Comment`=BINARY (CONVERT(X'426172726F7720537069646572202D206F62736572766564206974656D20333136373B2070726F706F73656420657175616C2D63686F696365206A756E6B2067726F7570' USING utf8mb4) COLLATE utf8mb4_bin))=1
    AND SUM(`ItemType`=0 AND `Item`=3931 AND `QuestRequired`=0 AND `LootMode`=1 AND `MinCount`=1 AND `MaxCount`=1 AND `Chance`=0 AND BINARY `Comment`=BINARY (CONVERT(X'426172726F7720537069646572202D206F62736572766564206974656D20333933313B2070726F706F73656420657175616C2D63686F696365206A756E6B2067726F7570' USING utf8mb4) COLLATE utf8mb4_bin))=1
) AS `eligible` ON `eligible`.`Entry`=`target`.`Entry` AND `eligible`.`GroupId`=`target`.`GroupId`
SET `target`.`Chance`=CASE `target`.`Item` WHEN 3167 THEN 66.31 WHEN 3931 THEN 33.48 END,
    `target`.`Comment`=CASE `target`.`Item` WHEN 3167 THEN CONVERT(X'576F77686561642061676772656761746520617070726F78696D6174696F6E2032303631302F33313038323B2050524F504F5345442036362E33317063743B20656C69676962696C6974792F6275696C6420756E6B6E6F776E' USING utf8mb4) COLLATE utf8mb4_bin WHEN 3931 THEN CONVERT(X'576F77686561642061676772656761746520617070726F78696D6174696F6E2031303430372F33313038323B2050524F504F5345442033332E34387063743B20656C69676962696C6974792F6275696C6420756E6B6E6F776E' USING utf8mb4) COLLATE utf8mb4_bin END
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
    AND SUM(`ItemType`=0 AND `Item`=175244 AND `QuestRequired`=0 AND `LootMode`=1 AND `MinCount`=1 AND `MaxCount`=1 AND `Chance`=10 AND BINARY `Comment`=BINARY (CONVERT(X'426172726F7720537069646572202D206F62736572766564205370696465722D4579652052696E673B2050524F504F5345442031302070657263656E742C206E6F742061206D656173757265642052657461696C2072617465' USING utf8mb4) COLLATE utf8mb4_bin))=1
) AS `eligible` ON `eligible`.`Entry`=`target`.`Entry` AND `eligible`.`GroupId`=`target`.`GroupId`
SET `target`.`Chance`=CASE `target`.`Item` WHEN 175244 THEN 4.94 END,
    `target`.`Comment`=CASE `target`.`Item` WHEN 175244 THEN CONVERT(X'576F77686561642061676772656761746520617070726F78696D6174696F6E20313533372F33313038323B2050524F504F53454420342E39347063743B20656C69676962696C6974792F6275696C6420756E6B6E6F776E' USING utf8mb4) COLLATE utf8mb4_bin END
WHERE `target`.`Entry`=160394 AND `target`.`ItemType`=0 AND `target`.`Item` IN (175244)
  AND (SELECT COUNT(*) FROM `creature_template_difficulty` WHERE `Entry`=160394 AND `DifficultyID` IN (0,1) AND `LootID`=160394)=2
  AND NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=1 AND `SourceGroup`=160394 AND `SourceEntry` IN (0,175244));

COMMIT;

-- Exile's Reach loot, Retail build 71263 Alliance and Horde observations.
-- 152571: nine responses;4775x1 three times,4776x1 once,five itemless;3..16c observed.
-- 152843: three responses;4775x1 once,two itemless;5/11/14c.
-- 152998: twenty-four responses;3299x1 each,zero copper.
-- 156986: two responses;175240x1 each,5c and10c.
-- Item presence is directly observed. All probabilities and money bounds
-- below are explicit review proposals, not measured Retail distributions.
START TRANSACTION;

UPDATE `creature_template_difficulty` SET `LootID`=`Entry`
WHERE `Entry` IN (152571,152843,152998,156986)
  AND `DifficultyID` IN (0,1) AND `LootID`=0;

UPDATE `creature_template_difficulty` SET `GoldMin`=3,`GoldMax`=16
WHERE `Entry`=152571 AND `DifficultyID` IN (0,1) AND `GoldMin`=0 AND `GoldMax`=0;
UPDATE `creature_template_difficulty` SET `GoldMin`=5,`GoldMax`=14
WHERE `Entry`=152843 AND `DifficultyID` IN (0,1) AND `GoldMin`=0 AND `GoldMax`=0;
UPDATE `creature_template_difficulty` SET `GoldMin`=5,`GoldMax`=10
WHERE `Entry`=156986 AND `DifficultyID` IN (0,1) AND `GoldMin`=0 AND `GoldMax`=0;

-- Also update the previous local sample envelopes without replacing wider data.
UPDATE `creature_template_difficulty` SET `GoldMax`=16
WHERE `Entry`=152571 AND `DifficultyID` IN (0,1) AND `GoldMin`=3 AND `GoldMax`=15;
UPDATE `creature_template_difficulty` SET `GoldMin`=5
WHERE `Entry`=156986 AND `DifficultyID` IN (0,1) AND `GoldMin`=10 AND `GoldMax`=10;

INSERT INTO `creature_loot_template`
(`Entry`,`Item`,`ItemType`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`)
SELECT `proposed`.`Entry`,`proposed`.`Item`,`proposed`.`ItemType`,`proposed`.`Chance`,
       `proposed`.`QuestRequired`,`proposed`.`LootMode`,`proposed`.`GroupId`,
       `proposed`.`MinCount`,`proposed`.`MaxCount`,`proposed`.`Comment`
FROM (
SELECT 152571 AS `Entry`,4775 AS `Item`,0 AS `ItemType`,25 AS `Chance`,
       0 AS `QuestRequired`,1 AS `LootMode`,1 AS `GroupId`,1 AS `MinCount`,1 AS `MaxCount`,
       'Harpy Snatcher - observed item; proposed25pct, allows itemless loot' AS `Comment`
UNION ALL SELECT 152571,4776,0,25,0,1,1,1,1,
       'Harpy Snatcher - observed item; proposed25pct, allows itemless loot'
UNION ALL SELECT 152843,4775,0,25,0,1,1,1,1,
       'Harpy Boltcaller - observed item and itemless responses; proposed25pct'
UNION ALL SELECT 152998,3299,0,100,0,1,0,1,1,
       'Hunting Worg - twenty-four observed single-item awards; proposed guaranteed drop'
UNION ALL SELECT 156986,175240,0,100,0,1,0,1,1,
       'Ogre Taskmaster - observed single-item award; proposed guaranteed drop'
) AS `proposed`
WHERE NOT EXISTS (
SELECT 1 FROM `creature_loot_template` AS `existing`
WHERE `existing`.`Entry`=`proposed`.`Entry` AND `existing`.`Item`=`proposed`.`Item`
  AND `existing`.`ItemType`=`proposed`.`ItemType`);
COMMIT;

-- Extend the earlier Exile's Reach harpy coin proposals to include new
-- observed lower amounts: Snatcher152571=2c, Boltcaller152843=3c.
-- Capture4c93753cf98bd52dd3a301b655810287c95062e6a4a04cb54fb418dd4974f911.
-- These observations do not establish global minimum/maximum bounds.
-- Only the known earlier proposed configurations are upgraded; preserve
-- existing maxima, all item chances and unrelated/custom money settings.
UPDATE `creature_template_difficulty` SET `GoldMin`=2
WHERE `Entry`=152571 AND `DifficultyID` IN(0,1)
  AND `GoldMin`=3 AND `GoldMax` IN(15,16);

UPDATE `creature_template_difficulty` SET `GoldMin`=3
WHERE `Entry`=152843 AND `DifficultyID` IN(0,1)
  AND `GoldMin`=5 AND `GoldMax`=14;

-- Harpy Boltcaller152843: add the directly observed item174817x1.
-- Retail71263 capture4c93753cf98bd52dd3a301b655810287c95062e6a4a04cb54fb418dd4974f911:
-- source CREATE53923, loot response54538, client slot request54672,
-- server slot removal54675. The other observed Boltcaller response is itemless.
-- 25 percent is an explicit playable/review proposal matching the earlier
-- Harpy review policy, NOT a measured Retail drop probability. Group0 keeps
-- the new roll independent of the existing4775/Group1 junk roll.
-- Add no inferred class/quest/tracking conditions or unobserved counterparts.
-- Preserve existing item rows/rates, difficulty LootID bindings and conditions.
-- The existing32190 source binding must already be present; missing/foreign
-- source bindings are intentionally not assigned by this narrow follow-up.
INSERT INTO `creature_loot_template`
(`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`)
SELECT 152843,0,174817,25,0,1,0,1,1,
       'Harpy Boltcaller - observed item174817; PROPOSED25pct independent roll, not measured Retail odds'
WHERE EXISTS (SELECT 1 FROM `creature_template_difficulty`
              WHERE `Entry`=152843 AND `DifficultyID` IN(0,1) AND `LootID`=152843)
  AND NOT EXISTS (SELECT 1 FROM `creature_loot_template`
                  WHERE `Entry`=152843 AND `ItemType`=0 AND `Item`=174817);

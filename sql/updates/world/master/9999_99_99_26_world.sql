-- Barrow Den spiders: fill the missing source-specific loot tables.
-- Retail 12.1.7.71263 confirms the source/item pairs and count=1 below.
-- Guaranteed junk, equal-choice junk, and the independent ring chance are
-- PROPOSED REVIEW SETTINGS, not measured Retail probabilities.
-- In particular, 10% for item 175244 preserves the earlier local playable fix;
-- the captures contain one ring award among 23 distinct Barrow Spider corpses.
-- Keep the ring as a separate roll so it can accompany junk as observed.
-- Preserve existing nonzero LootID, existing item rows, money, and other NPCs.

INSERT INTO `creature_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`)
SELECT 160394,0,3167,0,0,1,1,1,1,'Barrow Spider - observed item 3167; proposed equal-choice junk group'
WHERE NOT EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry`=160394 AND `ItemType`=0 AND `Item`=3167);
INSERT INTO `creature_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`)
SELECT 160394,0,3931,0,0,1,1,1,1,'Barrow Spider - observed item 3931; proposed equal-choice junk group'
WHERE NOT EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry`=160394 AND `ItemType`=0 AND `Item`=3931);
INSERT INTO `creature_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`)
SELECT 160394,0,175244,10,0,1,0,1,1,'Barrow Spider - observed Spider-Eye Ring; PROPOSED 10 percent, not a measured Retail rate'
WHERE NOT EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry`=160394 AND `ItemType`=0 AND `Item`=175244);
INSERT INTO `creature_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`)
SELECT 160433,0,3167,100,0,1,0,1,1,'Barrow Spiderling - observed item 3167; proposed guaranteed junk'
WHERE NOT EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry`=160433 AND `ItemType`=0 AND `Item`=3167);

UPDATE `creature_template_difficulty` SET `LootID`=160394
WHERE `Entry`=160394 AND `DifficultyID` IN (0,1) AND `LootID`=0
AND EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry`=160394 AND `ItemType`=0 AND `Item` IN (3167,3931));
UPDATE `creature_template_difficulty` SET `LootID`=160433
WHERE `Entry`=160433 AND `DifficultyID` IN (0,1) AND `LootID`=0
AND EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry`=160433 AND `ItemType`=0 AND `Item`=3167);

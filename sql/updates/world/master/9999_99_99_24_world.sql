-- Exile's Reach ordinary loot: full proposal for review against master 2ce3ec2.
-- Observed source/item/count pairs are captured Retail data.
-- Doe: one guaranteed tooth; Stag: one of two equally likely junk items.
-- These doe/stag probabilities are provisional completion choices, not measured Retail rates.

-- Wandering Boar: reuse the existing same-zone Wandering Boar table (771/2295, 55/45).
UPDATE `creature_template_difficulty` SET `LootID`=164826
WHERE `Entry`=156716 AND `DifficultyID` IN (0,1) AND `LootID`=0;

-- Replace only the three proposed item rows; retain any unrelated loot rows.
DELETE FROM `creature_loot_template`
WHERE (`Entry`=165727 AND `ItemType`=0 AND `Item`=5118)
   OR (`Entry`=165730 AND `ItemType`=0 AND `Item` IN (5118,5566));
INSERT INTO `creature_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(165727,0,5118,100,0,1,0,1,1,'Plains Doe - Large Flat Tooth; provisional chance'),
(165730,0,5118,0,0,1,1,1,1,'Plains Stag - Large Flat Tooth; provisional equal-choice group'),
(165730,0,5566,0,0,1,1,1,1,'Plains Stag - Broken Antler; provisional equal-choice group');

UPDATE `creature_template_difficulty` SET `LootID`=165727
WHERE `Entry`=165727 AND `DifficultyID` IN (0,1) AND `LootID`=0;
UPDATE `creature_template_difficulty` SET `LootID`=165730
WHERE `Entry`=165730 AND `DifficultyID` IN (0,1) AND `LootID`=0;

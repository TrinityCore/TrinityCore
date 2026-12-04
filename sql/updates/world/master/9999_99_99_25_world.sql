-- Admit observed Retail corpse coin amounts; sampled values do not prove true minima.
-- Guard the audited original ranges and preserve GoldMax and every other field.
UPDATE `creature_template_difficulty` SET `GoldMin`=1 WHERE `Entry`=150229 AND `DifficultyID` IN (0,1) AND `GoldMin`=2 AND `GoldMax`=13;
UPDATE `creature_template_difficulty` SET `GoldMin`=3 WHERE `Entry`=150237 AND `DifficultyID` IN (0,1) AND `GoldMin`=4 AND `GoldMax`=20;
UPDATE `creature_template_difficulty` SET `GoldMin`=2 WHERE `Entry`=150238 AND `DifficultyID` IN (0,1) AND `GoldMin`=4 AND `GoldMax`=20;

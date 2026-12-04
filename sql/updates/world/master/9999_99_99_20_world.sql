-- Interpret the summon effect value as an explicit vehicle ride spell.
-- 305523 / 326624: Scout-o-Matic 5000 / Choppy Booster Mk. 5, properties 4693.
-- 305069: Giant Boar, properties 4694. These effects store 173426 in base points.
DELETE FROM `summon_properties_addon` WHERE `SummonPropertiesId` IN (4693,4694);
INSERT INTO `summon_properties_addon` (`SummonPropertiesId`,`EffectValueType`) VALUES
(4693,4), -- RideSpell
(4694,4); -- RideSpell

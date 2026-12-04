-- Missing tracking records completed by the Exile's Reach intro spells.
-- Quest query data are unavailable; keep unknown titles empty.
DELETE FROM `quest_template` WHERE `ID` IN (54927,54937,58418);
INSERT INTO `quest_template` (`ID`, `QuestType`, `Flags`, `LogTitle`, `VerifiedBuild`) VALUES
(54927, 2, 1024, '', -1), -- Spell 290903, effect 2
(54937, 2, 1024, '', -1), -- Spell 290903, effect 5
(58418, 2, 1024, '', -1); -- Spell 295600, effect 2

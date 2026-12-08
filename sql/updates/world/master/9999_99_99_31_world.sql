-- Missing Exile's Reach completion-only tracking quests; keep existing definitions.
INSERT INTO `quest_template` (`ID`, `QuestType`, `Flags`, `LogTitle`, `VerifiedBuild`)
SELECT 54927,2,1024,'',-1 -- Spell 290903, effect 2
WHERE NOT EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=54927);

INSERT INTO `quest_template` (`ID`, `QuestType`, `Flags`, `LogTitle`, `VerifiedBuild`)
SELECT 54937,2,1024,'',-1 -- Spell 290903, effect 5; Campaign 212 prerequisite
WHERE NOT EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=54937);

INSERT INTO `quest_template` (`ID`, `QuestType`, `Flags`, `LogTitle`, `VerifiedBuild`)
SELECT 58418,2,1024,'',-1 -- Spell 295600, effect 2
WHERE NOT EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=58418);

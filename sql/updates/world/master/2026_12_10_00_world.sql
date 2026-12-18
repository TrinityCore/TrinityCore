-- Add missing AllowableClasses restrictions for Warrior and Priest quests in Exile's Reach
DELETE FROM `quest_template_addon` WHERE `ID` IN (58914, 58915, 59971, 59972, 58953, 58960, 59961, 59965);
INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`) VALUES
(58914, 1), -- A Warrior's End (A)
(58915, 1), -- Hjalmar's Final Execution (A)
(59971, 1), -- A Warrior's End (H)
(59972, 1), -- Hjalmar's Final Execution (H)
(58953, 16), -- A Priest's End (A)
(58960, 16), -- Resurrecting the Recruits (A)
(59961, 16), -- A Priest's End (H)
(59965, 16); -- Resurrecting the Recruits (H)

-- Missing Exile's Reach intro completion targets.
-- Packet completion bits and spell effects establish the IDs; query fields are unavailable.
-- Minimal server-side tracking templates use schema defaults, not invented localized titles.
INSERT IGNORE INTO `quest_template` (`ID`,`QuestType`,`Flags`,`LogTitle`,`VerifiedBuild`) VALUES
(54927,2,1024,'',-1), -- Spell290903, effect2
(54937,2,1024,'',-1), -- Spell290903, effect5; Campaign212 prerequisite
(58418,2,1024,'',-1); -- Spell295600, effect2

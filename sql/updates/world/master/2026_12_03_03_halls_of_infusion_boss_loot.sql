-- =====================================================================
-- Halls of Infusion (map 2527): недостающий дроп боссов
-- Gulping Goliath (189722) и Khajin the Unyielding (189727)
-- Эталон: AllTheThings (Halls of Infusion.lua), актуально для build 12.1.5 (70961)
-- Стиль записей: как у Watcher Irideus / Primal Tsunami (Chance, GroupId, без Reference).
-- =====================================================================

-- Gulping Goliath (189722) — NORMAL_PLUS
DELETE FROM `creature_loot_template` WHERE `Entry` = 189722 AND `Item` IN (193726, 193725, 193730, 193724, 193760, 193770, 193729);
INSERT INTO `creature_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(189722, 0, 193724, 7, 0, 1, 0, 1, 1, 'Lily-Laced Bracelets'),
(189722, 0, 193725, 7, 0, 1, 0, 1, 1, 'Ancient Hornswog Spaulders'),
(189722, 0, 193726, 7, 0, 1, 0, 1, 1, 'Amphibian''s Bellowing Crown'),
(189722, 0, 193729, 7, 0, 1, 0, 1, 1, 'Tongue Hacker'),
(189722, 0, 193730, 7, 0, 1, 0, 1, 1, 'Croaking Dagger'),
(189722, 0, 193760, 7, 0, 1, 0, 1, 1, 'Ravenous Omnivore''s Girdle'),
(189722, 0, 193770, 7, 0, 1, 0, 1, 1, 'Swoglet Stompers');

-- Khajin the Unyielding (189727) — NORMAL_PLUS.
-- Globe of Jagged Ice: в ATT два варианта (193732 устарел в 10.2.6, актуальный 212683); ставим актуальный 212683.
DELETE FROM `creature_loot_template` WHERE `Entry` = 189727 AND `Item` IN (193731, 193735, 212683, 193734, 193733);
INSERT INTO `creature_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(189727, 0, 193731, 7, 0, 1, 0, 1, 1, 'Circle of Ascended Frost'),
(189727, 0, 193733, 7, 0, 1, 0, 1, 1, 'Khajin''s Hailstone Footwraps'),
(189727, 0, 193734, 7, 0, 1, 0, 1, 1, 'Hauberk of Frozen Fervor'),
(189727, 0, 193735, 7, 0, 1, 0, 1, 1, 'Earthshaker''s Steel Visor'),
(189727, 0, 212683, 7, 0, 1, 0, 1, 1, 'Globe of Jagged Ice');
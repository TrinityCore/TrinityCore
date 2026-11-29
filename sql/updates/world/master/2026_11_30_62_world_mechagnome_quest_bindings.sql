-- VERIFY: связи квестодателей/сдатчиков цепочки механогномов и недостающий спавн 160101.
-- В TDB 1210.26091 из всех 13 квестов есть только одна связь:
-- creature_queststarter 126332 -> 58214. Остальные связи добавляются по Start/End
-- страниц Wowhead; ID NPC сверены с живой БД.
--
-- Источники: Wowhead quest=58214/57486/57487/57488/57490/57491/57492/57493/57494/
-- 57495/57496/57497/58436 (блоки Start/End), клиент 12.1.5.70961 (QuestLineXQuest.db2,
-- линия 1000), TDB 1210.26091, живая world-база db_version = TDB 1210.26091.
--
-- 160101 (Kelsey), 160232 (Christy) и 162806 (Gelbin) в TDB имеют npcflag = 0.
-- Wowheadlink указывает именно их; чтобы ядро показало диалог, ставим только бит 2
-- QUESTGIVER, остальные флаги не трогаем. Так же сделано для Kiro 157693 в Vulpera.
-- Записи идемпотентны: DELETE по конкретной паре, затем INSERT.
-- VerifiedBuild = 69497 (билд клиента 12.1.5.70961), не номер TDB.

-- === Стартеры ===
DELETE FROM `creature_queststarter` WHERE (`id`=126332 AND `quest`=58214)
   OR (`id`=160101 AND `quest`=57486)
   OR (`id`=157997 AND `quest`=57487)
   OR (`id`=150555 AND `quest`=57488)
   OR (`id`=158145 AND `quest`=57490)
   OR (`id`=160232 AND `quest`=57491)
   OR (`id`=158145 AND `quest`=57492)
   OR (`id`=160232 AND `quest`=57493)
   OR (`id`=160232 AND `quest`=57494)
   OR (`id`=162806 AND `quest`=57495)
   OR (`id`=159587 AND `quest`=57496)
   OR (`id`=157997 AND `quest`=57497);

INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(126332, 58214, 69497), -- Aysa Cloudsinger — Urgent Care
(160101, 57486, 69497), -- Kelsey Steelspark — Waning Energy
(157997, 57487, 69497), -- Kelsey Steelspark — Someone Who Can Help
(150555, 57488, 69497), -- Waren Gearhart — The Current Schematic
(158145, 57490, 69497), -- Prince Erazmin — Voyage to Safety
(160232, 57491, 69497), -- Christy Punchcog — Better... Stronger... Less Dead
(158145, 57492, 69497), -- Prince Erazmin — Him?
(160232, 57493, 69497), -- Christy Punchcog — Mental Attunement
(160232, 57494, 69497), -- Christy Punchcog — A Strong Heart
(162806, 57495, 69497), -- Gelbin Mekkatorque — The Future of Mechagon
(159587, 57496, 69497), -- Gelbin Mekkatorque — Ascension
(157997, 57497, 69497); -- Kelsey Steelspark — Propagate the News

-- === Сдатчики ===
DELETE FROM `creature_questender` WHERE (`id`=160101 AND `quest`=58214)
   OR (`id`=157997 AND `quest`=57486)
   OR (`id`=149816 AND `quest`=57487)
   OR (`id`=150555 AND `quest`=57488)
   OR (`id`=150555 AND `quest`=57490)
   OR (`id`=160232 AND `quest`=57491)
   OR (`id`=158145 AND `quest`=57492)
   OR (`id`=160232 AND `quest`=57493)
   OR (`id`=158145 AND `quest`=57494)
   OR (`id`=159587 AND `quest`=57495)
   OR (`id`=162806 AND `quest`=57496)
   OR (`id`=126332 AND `quest`=57497)
   OR (`id`=158145 AND `quest`=58436);

INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(160101, 58214, 69497), -- Kelsey Steelspark — Urgent Care
(157997, 57486, 69497), -- Kelsey Steelspark — Waning Energy
(149816, 57487, 69497), -- Prince Erazmin — Someone Who Can Help
(150555, 57488, 69497), -- Waren Gearhart — The Current Schematic
(150555, 57490, 69497), -- Waren Gearhart — Voyage to Safety
(160232, 57491, 69497), -- Christy Punchcog — Better... Stronger... Less Dead
(158145, 57492, 69497), -- Prince Erazmin — Him?
(160232, 57493, 69497), -- Christy Punchcog — Mental Attunement
(158145, 57494, 69497), -- Prince Erazmin — A Strong Heart
(159587, 57495, 69497), -- Gelbin Mekkatorque — The Future of Mechagon
(162806, 57496, 69497), -- Gelbin Mekkatorque — Ascension
(126332, 57497, 69497), -- Aysa Cloudsinger — Propagate the News
(158145, 58436, 69497); -- Prince Erazmin — Heritage of the Mechagnome

-- === Недостающий флаг QUESTGIVER ===
-- Без бита 2 ядро не откроет диалог с этими NPC, даже при живых связях выше.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 2
WHERE `entry` IN (160101, 160232, 162806) AND (`npcflag` & 2) = 0;

-- === Недостающий спавн 160101 (Kelsey Steelspark) в Боралусе ===
-- Wowhead NPC=160101: area 8568, uiMap 1161, координаты [73, 16.8].
-- Клиент 12.1.5.70961, UiMapAssignment (UiMapID 1161, MapID 1643, AreaID 8568):
--   Region X = [137.5000 .. 1333.3301], Region Y = [-1060.4199 .. 733.3330].
-- Wowhead выдаёт координаты как [Y%, X%] от верхнего/правого края карты, поэтому:
--   X = 1333.3301 - 0.168 * (1333.3301 - 137.5000) = 1132.4306
--   Y = 733.3330 - 0.730 * (733.3330 + 1060.4199) = -576.1066
-- Перекрёстная проверка формулы на Jaina (120922): [65.4, 50.8] даёт (725.2, -439.3)
-- против каноничного спавна (726.549, -442.844) — расхождение меньше 4 м.
-- Z = 1.45882 взят у каноничного спавна 142166 (guid 7000279) в 10.17 м:
-- это ближайшая точка Боралуса с известной высотой.
-- guid 11001000 выбран из разрешённого диапазона 11000000..11799999 и не занят в TDB.
DELETE FROM `creature` WHERE `guid` = 11001000 AND `id` = 160101;
INSERT INTO `creature`
  (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`,
   `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`,
   `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`,
   `MovementType`, `ScriptName`, `VerifiedBuild`)
VALUES
  (11001000, 160101, 1643, 8567, 8568, '0', 0, 0, 0, -1, 0, 0,
   1132.4306, -576.1066, 1.45882, 0, 120, 0, 0, 0, '', 69497);

-- === Что намеренно НЕ добавляется ===
--   - Второй спавн 157997 в Боралусе: Wowhead даёт [37, 62.4]/[37, 62.6] на uiMap 1161,
--     что по той же формуле клиента равно (587.1321, 69.6444)/(584.7404, 69.6444).
--     В TDB нет спавнов map=1643 с position_y > 0 рядом с этой точкой, поэтому
--     достоверную высоту взять неоткуда; добавлять точку с выдуманным Z нельзя.
--   - Спавны 157997 на острове Мехагон: Wowhead/uiMap 1462 даёт (2811.70, 5232.35)
--     и (3160.33, 4915.45), но Z опять же неизвестен, а на острове спавнов нет.
--   - Спавны 160232/162806/150555/149816: авторитетных координат нет.
--   - 143851 не используется: Wowhead показывает у него квесты 53815/53820,
--     а не цепочку 1000.
--   - Стартер 58436 не добавляется: RewardNextQuest не указывает на 58436 ни у одного
--     квеста, Wowhead Start для него отсутствует. Это уровень DB2, не SQL.
--   - ruRU-локализация: все 13 квестов已经有 строки locale='ruRU' в quest_template_locale
--     и они не перезаписываются.
--   - achievement 14013/14014 и их критерии: читаются из клиентских DB2 (CriteriaMgr).

-- VERIFY ожидаемые результаты после применения:
-- SELECT COUNT(*) FROM creature_queststarter WHERE quest IN (58214,57486,57487,57488,57490,57491,57492,57493,57494,57495,57496,57497); -- 12
-- SELECT COUNT(*) FROM creature_questender WHERE quest IN (58214,57486,57487,57488,57490,57491,57492,57493,57494,57495,57496,57497,58436); -- 13
-- SELECT id,quest FROM creature_queststarter WHERE quest=57486; -- 160101/57486
-- SELECT id,quest FROM creature_questender WHERE quest=58436; -- 158145/58436
-- SELECT entry,npcflag FROM creature_template WHERE entry IN (160101,160232,162806) ORDER BY entry; -- 160101/2, 160232/2, 162806/2
-- SELECT guid,id,map,areaId,position_x,position_y,position_z FROM creature WHERE guid=11001000; -- 11001000/160101/1643/8568/1132.4306/-576.1066/1.45882
-- SELECT COUNT(*) FROM creature WHERE id=160101 AND map=1643; -- 1
-- SELECT COUNT(*) FROM quest_template WHERE ID IN (58214,57486,57487,57488,57490,57491,57492,57493,57494,57495,57496,57497,58436); -- 13
-- SELECT COUNT(*) FROM quest_template_locale WHERE ID IN (58214,57486,57487,57488,57490,57491,57492,57493,57494,57495,57496,57497,58436) AND locale='ruRU'; -- 13

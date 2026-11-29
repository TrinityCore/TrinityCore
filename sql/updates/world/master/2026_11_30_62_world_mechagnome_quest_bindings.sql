-- VERIFY: связи квестодателей/сдатчиков цепочки механогномов и недостающие спавны.
-- В TDB 1210.26091 из всех 13 квестов есть только одна связь:
-- creature_queststarter 126332 -> 58214. Остальные связи добавляются по Start/End
-- страниц Wowhead; ID NPC сверены с живой БД.
--
-- Источники: Wowhead quest=58214/57486/57487/57488/57490/57491/57492/57493/57494/
-- 57495/57496/57497/58436 (блоки Start/End), клиент 12.1.5.70961 (QuestLineXQuest.db2,
-- линия 1000; UiMapAssignment; QuestPOIBlob/QuestPOIPoint для координат и Z),
-- TDB 1210.26091, живая world-база db_version = TDB 1210.26091.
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
-- Высота взята из клиентского QuestPOIPoint (12.1.5.70961), а не «по соседству»:
--   POI 171862 (58214, uiMap 1161) = (1131, -578, Z=17) — в 2.6 м от расчётной точки;
--   POI 171395 (57486, uiMap 1161) = (1112, -592, Z=17).
-- Декодирование Z: знаковое 16-битное значение младшего слова поля Z DB2.
-- Калибровка: POI 171687 (126332, map 0) = (-8151, 819, Z=76) против каноничного
-- спавна (-8151.03, 818.554, 75.8006) — расхождение 0.2 м.
-- equipment_id=1: штатный комплект 160101 из creature_equip_template.
-- guid 11001000 выбран из разрешённого диапазона 11000000..11799999 и не занят в TDB.
DELETE FROM `creature` WHERE `guid` = 11001000 AND `id` = 160101;
INSERT INTO `creature`
  (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`,
   `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`,
   `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`,
   `MovementType`, `ScriptName`, `VerifiedBuild`)
VALUES
  (11001000, 160101, 1643, 8567, 8568, '0', 0, 0, 0, -1, 0, 1,
   1132.4306, -576.1066, 17, 0, 120, 0, 0, 0, '', 69497);

-- === Три недостающих спавна 157997 (Kelsey Steelspark) ===
-- Соседних каноничных спавнов рядом с целями нет (Боралус с положительной Y и
-- остров Мехагон пусты), поэтому высота снова взята из клиентских QuestPOIPoint —
-- тех самых точек, из которых Wowhead строит маркеры.
--   Боралус, [37, 62.6]  -> POI 171394 (57486, uiMap 1161) = (585, 72, Z=60)
--   Мехагон, [59.4,55.8] -> POI 171525 (57494, uiMap 1462) = (2810, 5231, Z=51)
--   Мехагон, [73, 33.4]  -> POI 171524 (57492, uiMap 1462) = (3160, 4914, Z=30)
-- Перекрёстная проверка по соседним POI тех же квестов:
--   (581,82,Z=60)/(585,75,Z=59); (2799,5247,Z=58)/(2800,5243,Z=30);
--   (3162,4912,Z=31)/(3184,4903,Z=33).
-- equipment_id=1: штатный комплект 157997 из creature_equip_template.
-- guid 11001001..11001003 взяты из разрешённого диапазона и не заняты в TDB.
DELETE FROM `creature` WHERE `guid` IN (11001001, 11001002, 11001003) AND `id` = 157997;
INSERT INTO `creature`
  (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`,
   `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`,
   `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`,
   `MovementType`, `ScriptName`, `VerifiedBuild`)
VALUES
  (11001001, 157997, 1643, 8567, 8568, '0', 0, 0, 0, -1, 0, 1,
   585, 72, 60, 0, 120, 0, 0, 0, '', 69497),
  (11001002, 157997, 1643, 10290, 10290, '0', 0, 0, 0, -1, 0, 1,
   2810, 5231, 51, 0, 120, 0, 0, 0, '', 69497),
  (11001003, 157997, 1643, 10290, 10290, '0', 0, 0, 0, -1, 0, 1,
   3160, 4914, 30, 0, 120, 0, 0, 0, '', 69497);

-- === Что намеренно НЕ добавляется ===
--   - Спавны 160232/162806/150555/149816: в клиентских POI для линии 1000
--     однозначных точек нет, авторитетных координат нет.
--   - 143851 не используется: Wowhead показывает у него квесты 53815/53820,
--     а не цепочку 1000.
--   - Стартер 58436 не добавляется: RewardNextQuest не указывает на 58436 ни у одного
--     квеста, Wowhead Start для него отсутствует. Это уровень DB2, не SQL.
--   - ruRU-локализация: все 13 квестов уже имеют строки locale='ruRU'
--     в quest_template_locale и не перезаписываются.
--   - achievement 14013/14014 и их критерии: читаются из клиентских DB2 (CriteriaMgr).

-- VERIFY ожидаемые результаты после применения:
-- SELECT COUNT(*) FROM creature_queststarter WHERE quest IN (58214,57486,57487,57488,57490,57491,57492,57493,57494,57495,57496,57497); -- 12
-- SELECT COUNT(*) FROM creature_questender WHERE quest IN (58214,57486,57487,57488,57490,57491,57492,57493,57494,57495,57496,57497,58436); -- 13
-- SELECT id,quest FROM creature_queststarter WHERE quest=57486; -- 160101/57486
-- SELECT id,quest FROM creature_questender WHERE quest=58436; -- 158145/58436
-- SELECT entry,npcflag FROM creature_template WHERE entry IN (160101,160232,162806) ORDER BY entry; -- 160101/2, 160232/2, 162806/2
-- SELECT guid,id,map,areaId,position_x,position_y,position_z FROM creature WHERE guid BETWEEN 11001000 AND 11001003 ORDER BY guid; -- 4 спавна, Z=17/60/51/30
-- SELECT COUNT(*) FROM creature WHERE id=160101 AND map=1643; -- 1
-- SELECT COUNT(*) FROM creature WHERE id=157997 AND map=1643; -- 3 (Боралус + 2 на острове)
-- SELECT COUNT(*) FROM quest_template WHERE ID IN (58214,57486,57487,57488,57490,57491,57492,57493,57494,57495,57496,57497,58436); -- 13
-- SELECT COUNT(*) FROM quest_template_locale WHERE ID IN (58214,57486,57487,57488,57490,57491,57492,57493,57494,57495,57496,57497,58436) AND locale='ruRU'; -- 13

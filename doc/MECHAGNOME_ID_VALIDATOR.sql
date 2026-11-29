-- Mechagnome ID validator | TrinityCore master, TDB 1210.26091
-- Read-only: только SELECT. Источники: клиент 12.1.5.70961, TDB 1210.26091, Wowhead.
-- Результаты интерпретируются вместе с версией базы: жилая БД = каноническая TDB,
-- расхождений с дампом нет (проверено по creature, creature_queststarter/ender).
-- item_template в master не существует — предметы живут в ItemSparse.db2, проверка не применяется.
-- Фракции и критерии achievements читаются из DB2 — SQL-проверка не применяется.

-- === Идентификация базы ===
SELECT DATABASE() AS current_db;
SELECT core_revision, db_version FROM version;

-- === A. Подтверждённые NPC и их флаги ===
-- Бит 2 = UNIT_NPC_FLAG_QUESTGIVER. 160101/160232/162806 до правки имели 0.
SELECT entry, name, npcflag,
       CASE WHEN (npcflag & 2) = 2 THEN 'questgiver OK' ELSE 'NO questgiver' END AS status
FROM creature_template
WHERE entry IN (126332,143851,149816,150555,151947,152851,157997,158145,159587,160101,160142,160232,162806)
ORDER BY entry;

-- === B. Инвентарь спавнов ===
-- В канонической TDB только 4 записи: 126332, 157997, 158145, 159587.
SELECT id, COUNT(*) AS spawns, GROUP_CONCAT(DISTINCT map) AS maps
FROM creature
WHERE id IN (126332,143851,149816,150555,151947,152851,157997,158145,159587,160101,160142,160232,162806)
GROUP BY id ORDER BY id;

SELECT id, guid, map, zoneId, areaId, position_x, position_y, position_z, VerifiedBuild
FROM creature
WHERE id IN (126332,157997,158145,159587,160101)
ORDER BY id;

-- === C. Связи квестов (авторитет: creature_queststarter / creature_questender) ===
SELECT 'starter' AS role, c.id AS creature_entry, ct.name, c.quest
FROM creature_queststarter c
LEFT JOIN creature_template ct ON ct.entry = c.id
WHERE c.quest IN (58214,57486,57487,57488,57490,57491,57492,57493,57494,57495,57496,57497,58436)
ORDER BY c.quest;

SELECT 'ender' AS role, c.id AS creature_entry, ct.name, c.quest
FROM creature_questender c
LEFT JOIN creature_template ct ON ct.entry = c.id
WHERE c.quest IN (58214,57486,57487,57488,57490,57491,57492,57493,57494,57495,57496,57497,58436)
ORDER BY c.quest;

-- === D. Присутствие квестов и ruRU-локализации ===
SELECT q.ID, IF(qt.ID IS NULL,'MISSING','OK') AS quest_status,
       IF(ql.ID IS NULL,'MISSING ruRU','OK') AS locale_status
FROM (SELECT 58214 AS ID UNION SELECT 57486 UNION SELECT 57487 UNION SELECT 57488
      UNION SELECT 57490 UNION SELECT 57491 UNION SELECT 57492 UNION SELECT 57493
      UNION SELECT 57494 UNION SELECT 57495 UNION SELECT 57496 UNION SELECT 57497
      UNION SELECT 58436) q
LEFT JOIN quest_template qt ON qt.ID = q.ID
LEFT JOIN quest_template_locale ql ON ql.ID = q.ID AND ql.locale = 'ruRU'
ORDER BY q.ID;

-- === E. Пустота острова Мехагон и контроль числа спавнов ===
-- Area 10290 = Mechagon Island (AreaTable.db2). Полный скан TDB 1210.26091:
-- ни одного спавна с zoneId=10290 или areaId=10290. Это канонический gap.
-- До обновления: 0. После обновления: 2 — наши спавна 157997 (POI 171525/171524).
SELECT COUNT(*) AS island_spawns,
       CASE COUNT(*) WHEN 0 THEN 'canonical TDB: gap'
                     WHEN 2 THEN 'updated: 157997 island spawns'
                     ELSE 'UNEXPECTED: re-check' END AS status
FROM creature WHERE zoneId = 10290 OR areaId = 10290;

-- Приёмочный запрос «до/после». Четвёртая строка канона — 159587 (Gelbin),
-- а не неожиданный дубль. После обновления: 157997 в трёх местах (2268/12825,
-- 1643/8568, 1643/10290) плюс 160101 в 1643/8568 — итого 7 строк.
SELECT id, map, zoneId, areaId, COUNT(*) AS cnt
FROM creature
WHERE id IN (126332,143851,149816,150555,151947,152747,152820,152851,154214,
             157997,158145,159587,160101,160142,160232,162806)
GROUP BY id, map, zoneId, areaId
ORDER BY id;

-- === Ожидаемые результаты после применения обновлений ===
-- db_version: TDB 1210.26091
-- A: 13 строк; 160101/160232/162806 имеют questgiver OK
-- B: до обновления 4 строки (126332, 157997, 158145, 159587), после — 7
--    (157997 в 2268/12825, 1643/8568 и 1643/10290; 160101 в 1643/8568)
-- C starter: 12 строк (58436 стартера нет — наследие выдаётся на уровне DB2)
-- C ender: 13 строк, в том числе 158145/58436
-- D: 13 строк, quest_status=OK и locale_status=OK у всех
-- E island_spawns: до обновления 0, после — 2; распределение после обновления:
--   126332/map 0/area 9171, 157997+158145+159587/map 2268/area 12825,
--   160101 и 157997/map 1643/area 8568, 157997/map 1643/area 10290 (×2)

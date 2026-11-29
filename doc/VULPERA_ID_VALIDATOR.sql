-- ============================================================
-- VERIFY: справочный валидатор ID Vulpera (только SELECT, базу не изменяет).
-- Цель: TrinityCore master, TDB 1210.26091, клиент 12.1.5.70961.
-- Запуск: mysql -u trinity -p --database=<world_db> < VULPERA_ID_VALIDATOR.sql
--
-- Спеллы и достижения находятся в клиентских DB2 и этим SQL не проверяются —
-- для них используются C++-константы и тесты tests/game/VulperaContent.cpp.
-- Ожидаемые значения: status <> 'MISSING', spawns >= 1 для NPC из наших SQL,
-- quest_script_bindings = 29, quest_ru_locale = 5, custom_spawns = 6.
-- Предметы (174066/174069/173727) живут в клиентском Item.db2: таблицы
-- world.item_template в master нет, поэтому SQL их не проверяет.
-- ============================================================

SELECT 'npc' AS type, 157693 AS entry, 'Kiro (quest 57448 ender)' AS label,
       IFNULL((SELECT name FROM creature_template WHERE entry = 157693), 'MISSING in creature_template') AS status,
       (SELECT COUNT(*) FROM creature WHERE id = 157693) AS spawns
UNION ALL
SELECT 'npc', 145424, 'Baine Bloodhoof (quest 57448 starter)',
       IFNULL((SELECT name FROM creature_template WHERE entry = 145424), 'MISSING in creature_template'),
       (SELECT COUNT(*) FROM creature WHERE id = 145424)
UNION ALL
SELECT 'npc', 160452, 'Nilsa (quests 58122/58124)',
       IFNULL((SELECT name FROM creature_template WHERE entry = 160452), 'MISSING in creature_template'),
       (SELECT COUNT(*) FROM creature WHERE id = 160452)
UNION ALL
SELECT 'npc', 133407, 'Ambassador Blackguard (quests 58122/58124)',
       IFNULL((SELECT name FROM creature_template WHERE entry = 133407), 'MISSING in creature_template'),
       (SELECT COUNT(*) FROM creature WHERE id = 133407)
UNION ALL
SELECT 'npc', 124108, 'Hagashi (quest 58435)',
       IFNULL((SELECT name FROM creature_template WHERE entry = 124108), 'MISSING in creature_template'),
       (SELECT COUNT(*) FROM creature WHERE id = 124108)
UNION ALL
SELECT 'quest', 57448, 'New Allies Among Us',
       IF(EXISTS(SELECT 1 FROM quest_template WHERE ID = 57448), 'OK', 'MISSING'), NULL
UNION ALL
SELECT 'quest', 50242, 'A Choice of Allies',
       IF(EXISTS(SELECT 1 FROM quest_template WHERE ID = 50242), 'OK', 'MISSING'), NULL
UNION ALL
SELECT 'quest', 58122, 'For the Horde',
       IF(EXISTS(SELECT 1 FROM quest_template WHERE ID = 58122), 'OK', 'MISSING'), NULL
UNION ALL
SELECT 'quest', 58124, 'Stranger in a Strange Land',
       IF(EXISTS(SELECT 1 FROM quest_template WHERE ID = 58124), 'OK', 'MISSING'), NULL
UNION ALL
SELECT 'quest', 58435, 'Heritage of the Vulpera',
       IF(EXISTS(SELECT 1 FROM quest_template WHERE ID = 58435), 'OK', 'MISSING'), NULL;

SELECT (SELECT COUNT(*) FROM quest_template_addon WHERE ScriptName = 'quest_vulpera_chain') AS quest_script_bindings,
       (SELECT COUNT(*) FROM quest_template_locale WHERE ID IN (50242, 57448, 58122, 58124, 58435) AND locale = 'ruRU') AS quest_ru_locale,
       (SELECT COUNT(*) FROM creature WHERE guid BETWEEN 3500000001 AND 3500000006 AND VerifiedBuild = 69497) AS custom_spawns;

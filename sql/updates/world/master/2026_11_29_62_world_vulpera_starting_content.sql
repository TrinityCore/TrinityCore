-- VERIFY: мобилки стартовой цепочки лисьих (Vulpera): 4 спавна и 5 связей квестодателей/сдатчиков.
-- Источники: Wowhead quest 58122/58124/58435 (Start/End и mapper-пины), Wowhead npc 160452/133407/167032/124108,
-- клиентские UiMapAssignment.db2 и .map сборки 12.1.5.70961 (XY -> Z/area), живая БД TDB 1210.26091.
--
-- Что НЕ добавляется намеренно:
--   - расовые навыки 2775/2776 и спеллы 312411/312370/312372/312425/312198/312215/317795:
--     они уже выдаются ядром из SkillLineAbility/SkillRaceClassInfo клиента (RaceMask=4096);
--   - репутация Voldunai 9000 (Honored): уже выбирается Faction.db2 (ReputationIndex=269, race mask 4096);
--   - GO 340644 Make Camp: это эффект расового заклинания, а не отдельный стартовый спавн;
--   - тексты и локализация: enUS-база уже есть в quest_template/creature_template,
--     ruRU-строки уже присутствуют в *_locale с VerifiedBuild=69587 и не перезаписываются.
--
-- Координаты Orgrimmar пересчитаны из mapper-пинов Wowhead по аффинному преобразованию uiMap 85,
-- подобранному по живым спавнам Eitrigg 3144, Chao-Ju 2756, Snang 2855, Thund 2857, Kor'ghan 3189.
-- Z и areaId прочитаны из тайлов .map клиента 12.1.5.70961. У Nilsa сохранён поворот 2.80419
-- из дампа V11_0_7_58911; для остальных авторитетный поворот отсутствует, поэтому Orientation=0.
-- Все новые записи используют VerifiedBuild=69497.

-- === Спавны: Nilsa, Ambassador Blackguard, Chromie (Orgrimmar), Hagashi (Vul'dun) ===
DELETE FROM `creature` WHERE `guid` BETWEEN 3500000001 AND 3500000004;
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(3500000001, 160452, 1, 1637, 5168, '0', 0, 0, 0, -1, 0, 0, 1946.60, -4635.68, 33.13, 2.80419, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 69497), -- Nilsa — старт 58122, финал 58124
(3500000002, 133407, 1, 1637, 5332, '0', 0, 0, 0, -1, 0, 0, 1570.34, -4191.32, 53.68, 0, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 69497), -- Ambassador Blackguard — финал 58122, старт 58124
(3500000003, 167032, 1, 1637, 5332, '0', 0, 0, 0, -1, 0, 0, 1560.11, -4216.15, 54.10, 0, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 69497), -- Chromie — цель quest_objectives 393714 квеста 58124
(3500000004, 124108, 1642, 8501, 8854, '0', 0, 0, 0, -1, 0, 0, 2057.58, 2820.08, 50.25, 0, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 69497); -- Hagashi — финал 58435 (наследие лисьих)

-- === Связи квестов ===
-- 58122: Nilsa -> Ambassador Blackguard; 58124: Ambassador Blackguard -> Nilsa;
-- 58435 выдаётся автоматически и имеет только сдатчика Hagashi.
DELETE FROM `creature_queststarter` WHERE (`id`=160452 AND `quest`=58122) OR (`id`=133407 AND `quest`=58124);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(160452, 58122, 69497),
(133407, 58124, 69497);

DELETE FROM `creature_questender` WHERE (`id`=133407 AND `quest`=58122) OR (`id`=160452 AND `quest`=58124) OR (`id`=124108 AND `quest`=58435);
INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(133407, 58122, 69497),
(160452, 58124, 69497),
(124108, 58435, 69497);

-- VERIFY ожидаемые результаты после применения:
-- SELECT COUNT(*) FROM creature WHERE guid BETWEEN 3500000001 AND 3500000004 AND VerifiedBuild=69497; -- 4
-- SELECT id,quest FROM creature_queststarter WHERE quest IN (58122,58124) ORDER BY quest; -- 160452/58122, 133407/58124
-- SELECT id,quest FROM creature_questender WHERE quest IN (58122,58124,58435) ORDER BY quest; -- 133407/58122, 160452/58124, 124108/58435
-- SELECT COUNT(*) FROM quest_template WHERE ID IN (58122,58124,58435) AND AllowableRaces=4096 AND VerifiedBuild=69497; -- 3
-- SELECT COUNT(*) FROM quest_template_locale WHERE ID IN (58122,58124,58435) AND locale='ruRU'; -- 3

-- VERIFY: финальный квест разблокировки вульпер 57448: 2 спавна (Baine Bloodhoof 145424, Kiro 157693), 2 связи стартера/сдатчика и флаг QUESTGIVER у сдатчика.
-- Источники: Wowhead quest 57448 (Start: Baine Bloodhoof npc=145424; End: Kiro npc=157693; Reward: Caravan Hyena item=174066),
-- клиент 12.1.5.70961: QuestPOIBlob 449663/453841/453842, QuestPOIPoint 961420/971539/971540 (MapID=1, UiMapID=85),
-- живые спавны Оргриммара (guid 1051903, Z=26.3707, zone=1637, area=5356) и БД TDB 1210.26091.
--
-- Что НЕ добавляется намеренно:
--   - сами достижения 13206/13207 и критерии 43428/43429/43430: в этом ядре критерии и деревья читаются
--     из клиентских DB2 (CriteriaMgr), а achievement_reward используется только для титулов и почтовых наград;
--   - награда 174066 и spell 306423 (вульперская гиена): уже заданы в quest_template 57448 и DB2;
--   - ручная локализация: enUS-тексты уже есть в quest_template, ruRU-строки 57448 уже присутствуют
--     в quest_template_locale и не перезаписываются.
--
-- Точки 1663,-4346 и 1657,-4349 взяты из QuestPOIPoint клиента; Z и zone/area сверены
-- с соседними живыми спавнами Оргриммара. Поворот неизвестен — сохранён 0, как и для предыдущих спавнов.
-- Все новые записи используют VerifiedBuild=69497.

-- === Спавны: Baine Bloodhoof (старт) и Kiro (сдача) квеста 57448 ===
DELETE FROM `creature` WHERE `guid` BETWEEN 3500000005 AND 3500000006;
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(3500000005, 145424, 1, 1637, 5356, '0', 0, 0, 0, -1, 0, 0, 1663.00, -4346.00, 26.37, 0, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 69497), -- Baine Bloodhoof — старт 57448
(3500000006, 157693, 1, 1637, 5356, '0', 0, 0, 0, -1, 0, 0, 1657.00, -4349.00, 26.40, 0, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 69497); -- Kiro — сдача 57448

-- === Связи квеста 57448 ===
DELETE FROM `creature_queststarter` WHERE `id`=145424 AND `quest`=57448;
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(145424, 57448, 69497);

DELETE FROM `creature_questender` WHERE `id`=157693 AND `quest`=57448;
INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(157693, 57448, 69497);

-- Kiro 157693 — подтверждённый Wowhead сдатчик 57448, но в TDB у него нет флага
-- UNIT_NPC_FLAG_QUESTGIVER: без него ядро отклоняет creature_questender и квест не сдаётся.
-- Ставим только недостающий бит, остальные флаги не трогаем; повторное применение безопасно.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 2 WHERE `entry`=157693 AND (`npcflag` & 2) = 0;

-- VERIFY ожидаемые результаты после применения:
-- SELECT COUNT(*) FROM creature WHERE guid BETWEEN 3500000005 AND 3500000006 AND VerifiedBuild=69497; -- 2
-- SELECT id,quest FROM creature_queststarter WHERE quest=57448; -- 145424/57448
-- SELECT id,quest FROM creature_questender WHERE quest=57448; -- 157693/57448
-- SELECT entry,npcflag FROM creature_template WHERE entry=157693 AND (npcflag & 2) = 2; -- 157693/2
-- SELECT ID,RewardItem1,VerifiedBuild FROM quest_template WHERE ID=57448; -- 57448/174066/69497
-- SELECT COUNT(*) FROM quest_template_locale WHERE ID=57448 AND locale='ruRU'; -- 1

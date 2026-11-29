-- VERIFY: привязка QuestScript к подтверждённым квестам вульпер — 29 записей quest_template_addon.
-- Источники: клиент 12.1.5.70961 (QuestLine 796 "Horde Allies: Vulpera"), TDB 1210.26091,
-- Wowhead (58122/58124/58435/57448) и живая world-база.
--
-- Скрипт quest_vulpera_chain только пишет в лог смену статуса квеста. Он не выдаёт
-- награды 174066/174069, не накладывает трансмог 314069 и не обновляет критерии 13206:
-- всё это уже делают quest_template, Spell.db2 и CriteriaMgr.
-- Строка ScriptName добавляется точечно: существующие поля quest_template_addon не перезаписываются.

DELETE FROM `quest_template_addon` WHERE `ScriptName` = 'quest_vulpera_chain';

INSERT INTO `quest_template_addon` (`ID`, `ScriptName`) VALUES
(50242, 'quest_vulpera_chain'),
(53870, 'quest_vulpera_chain'),
(53889, 'quest_vulpera_chain'),
(53890, 'quest_vulpera_chain'),
(53891, 'quest_vulpera_chain'),
(53892, 'quest_vulpera_chain'),
(53893, 'quest_vulpera_chain'),
(53894, 'quest_vulpera_chain'),
(53895, 'quest_vulpera_chain'),
(53897, 'quest_vulpera_chain'),
(53898, 'quest_vulpera_chain'),
(54026, 'quest_vulpera_chain'),
(53899, 'quest_vulpera_chain'),
(53901, 'quest_vulpera_chain'),
(53900, 'quest_vulpera_chain'),
(58087, 'quest_vulpera_chain'),
(53902, 'quest_vulpera_chain'),
(54027, 'quest_vulpera_chain'),
(53903, 'quest_vulpera_chain'),
(53904, 'quest_vulpera_chain'),
(53905, 'quest_vulpera_chain'),
(54036, 'quest_vulpera_chain'),
(53906, 'quest_vulpera_chain'),
(53907, 'quest_vulpera_chain'),
(53908, 'quest_vulpera_chain'),
(57448, 'quest_vulpera_chain'),
(58122, 'quest_vulpera_chain'),
(58124, 'quest_vulpera_chain'),
(58435, 'quest_vulpera_chain')
ON DUPLICATE KEY UPDATE `ScriptName` = VALUES(`ScriptName`);

-- VERIFY ожидаемые результаты после применения:
-- SELECT COUNT(*) FROM quest_template_addon WHERE ScriptName='quest_vulpera_chain'; -- 29
-- SELECT ID FROM quest_template_addon WHERE ScriptName='quest_vulpera_chain' AND ID IN (57448,58122,58124,58435) ORDER BY ID; -- 57448, 58122, 58124, 58435
-- SELECT COUNT(*) FROM quest_template WHERE ID IN (53870,53889,53890,53891,53892,53893,53894,53895,53897,53898,54026,53899,53901,53900,58087,53902,54027,53903,53904,53905,54036,53906,53907,53908,57448); -- 25

-- VERIFY: привязка QuestScript к подтверждённым квестам механогномов — 13 записей quest_template_addon.
-- Источники: клиент 12.1.5.70961 (QuestLineXQuest.db2, линия 1000), TDB 1210.26091,
-- Wowhead (Start/End цепочки), живая world-база (db_version = TDB 1210.26091).
--
-- Скрипт quest_mechagnome_chain только пишет в лог смену статуса квеста. Он не выдаёт
-- награды, не накладывает трансмог и не обновляет критерии achievement 14013:
-- всё это уже делают quest_template, Spell.db2 и CriteriaMgr.
-- Строка ScriptName добавляется точечно: существующие поля quest_template_addon не перезаписываются.

DELETE FROM `quest_template_addon` WHERE `ScriptName` = 'quest_mechagnome_chain';

INSERT INTO `quest_template_addon` (`ID`, `ScriptName`) VALUES
(58214, 'quest_mechagnome_chain'),
(57486, 'quest_mechagnome_chain'),
(57487, 'quest_mechagnome_chain'),
(57488, 'quest_mechagnome_chain'),
(57490, 'quest_mechagnome_chain'),
(57491, 'quest_mechagnome_chain'),
(57492, 'quest_mechagnome_chain'),
(57493, 'quest_mechagnome_chain'),
(57494, 'quest_mechagnome_chain'),
(57495, 'quest_mechagnome_chain'),
(57496, 'quest_mechagnome_chain'),
(57497, 'quest_mechagnome_chain'),
(58436, 'quest_mechagnome_chain')
ON DUPLICATE KEY UPDATE `ScriptName` = VALUES(`ScriptName`);

-- VERIFY ожидаемые результаты после применения:
-- SELECT COUNT(*) FROM quest_template_addon WHERE ScriptName='quest_mechagnome_chain'; -- 13
-- SELECT ID FROM quest_template_addon WHERE ScriptName='quest_mechagnome_chain' AND ID IN (58214,57486,58436) ORDER BY ID; -- 57486, 58214, 58436
-- SELECT COUNT(*) FROM quest_template WHERE ID IN (58214,57486,57487,57488,57490,57491,57492,57493,57494,57495,57496,57497,58436); -- 13

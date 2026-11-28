-- VERIFY: K'aresh: серверные механики phase diving, кондуитов, Ihya, Heka'tamos, Ancient Coffer, Mail Overflow, Malek'ta и приманок.
-- Источники: Wowhead K'aresh guide/Wowhead Phase Diving guide 30314, клиент DB2 12.1.5.70961
-- (Phase.csv, SpellEffect.csv, SpellName.csv) и живая БД `world` TDB 1210.26091.
-- Все координаты переведены из /way через тайлы .map сборки 12.1.5.70961; Z и areaId — из .map.
-- Новые записи используют VerifiedBuild=69497. Базовые строки — enUS, RU — только в *_locale.
-- Идемпотентность: каждый раздел начинается с DELETE/UPDATE, повторное применение безопасно.

-- === Удаляем временный сундук Mail Overflow: он создаётся скриптом после 4 точек ===
DELETE FROM `gameobject` WHERE `guid`=2738001004;

-- === Новые объекты механик: фонарь, растения, жаровня и 15 кондуитов ===
DELETE FROM `gameobject` WHERE `guid` BETWEEN 2738002001 AND 2738002021;
INSERT INTO `gameobject`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(2738002001, 499334, 2738, 15336, 15336, '0', 0, 0, 0, -1, 192.59, 3258.69, -456.88, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Flickering Lantern
(2738002002, 551884, 2738, 15336, 15336, '0', 0, 0, 0, -1, -576.69, 2987.40, -456.88, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Dewminder
(2738002003, 551893, 2738, 15336, 15336, '0', 0, 0, 0, -1, -605.37, 2922.06, -456.88, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Spectral Lantern
(2738002004, 551890, 2738, 15336, 15336, '0', 0, 0, 0, -1, -391.40, 2906.35, -456.88, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Earthy Succulent
(2738002005, 551887, 2738, 15336, 15336, '0', 0, 0, 0, -1, -457.03, 3216.51, -456.88, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Windcatcher
(2738002006, 553513, 2738, 15336, 15336, '0', 0, 0, 0, -1, -630.18, 3200.79, -456.88, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Brazier of Elemental Union
(2738002007, 503267, 2738, 15336, 15790, '0', 0, 0, 0, -1, -292.69, 1133.08, 263.98, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Overlook Zo'Shuul
(2738002008, 503267, 2738, 15336, 15336, '0', 0, 0, 0, -1, 396.63, 3341.40, -456.88, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- North Sufaad
(2738002009, 503267, 2738, 15336, 15336, '0', 0, 0, 0, -1, 374.57, 1199.25, 257.60, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Serrated Peaks
(2738002010, 503267, 2738, 15336, 15336, '0', 0, 0, 0, -1, -982.01, 703.00, -474.17, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Shadow Point
(2738002011, 503267, 2738, 15336, 15336, '0', 0, 0, 0, -1, -700.77, 1943.62, -457.34, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Shan'adorah
(2738002012, 503267, 2738, 15336, 15336, '0', 0, 0, 0, -1, 2122.70, 2423.33, -461.15, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Tazavesh
(2738002013, 503267, 2738, 15336, 15336, '0', 0, 0, 0, -1, -485.70, 3242.15, -456.88, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- The Oasis
(2738002014, 503267, 2738, 15336, 15336, '0', 0, 0, 0, -1, -1847.80, 2853.42, -456.88, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Vanquisher's Wake
(2738002015, 503267, 2738, 15336, 15336, '0', 0, 0, 0, -1, -1610.68, 2969.21, -456.88, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Arena
(2738002016, 503267, 2738, 15336, 15336, '0', 0, 0, 0, -1, -1114.36, 1612.79, -456.91, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Fracture of Laacuna North
(2738002017, 503267, 2738, 15336, 15336, '0', 0, 0, 0, -1, -827.61, 1422.56, -457.01, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Untethered Space
(2738002018, 503267, 2738, 15336, 15336, '0', 0, 0, 0, -1, 341.49, 2373.71, -456.88, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Lunnall River
(2738002019, 503267, 2738, 15336, 15336, '0', 0, 0, 0, -1, 887.43, 1836.10, -457.81, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Naakroa
(2738002020, 503267, 2738, 15336, 15336, '0', 0, 0, 0, -1, 1400.29, 1207.52, -468.37, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497), -- Ruins of Yaathron
(2738002021, 503267, 2738, 15336, 15336, '0', 0, 0, 0, -1, 1207.27, 1414.29, -468.37, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 69497); -- Hosaas' Rest

-- === NPC: братья Ихьи видны только с аурой 471549 (фазы 2267/2269), страж портала ===
DELETE FROM `creature` WHERE `guid` BETWEEN 2738000020 AND 2738000023;
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(2738000020, 234112, 2738, 15336, 15336, '0', 0, 2267, 0, -1, 0, 0, 198.66, 2614.39, -456.88, 0, 300, 0, 0, NULL, 0, 1, 0, 0, 0, 'npc_karesh_brother', NULL, 69497), -- Naji
(2738000021, 234113, 2738, 15336, 15336, '0', 0, 2267, 0, -1, 0, 0, 1037.43, 2739.28, -456.88, 0, 300, 0, 0, NULL, 0, 1, 0, 0, 0, 'npc_karesh_brother', NULL, 69497), -- M'alim
(2738000022, 234075, 2738, 15336, 15336, '0', 0, 2267, 0, -1, 0, 0, -104.09, 3209.89, -456.88, 0, 300, 0, 0, NULL, 0, 1, 0, 0, 0, 'npc_karesh_brother', NULL, 69497), -- Sahra
(2738000023, 247046, 2738, 15336, 15336, '0', 0, 0, 0, -1, 0, 0, -485.70, 3242.15, -456.88, 0, 300, 0, 0, NULL, 0, 1, 0, 0, 0, 'npc_karesh_phase_guardian', NULL, 69497); -- Cartel Zo Phase Guardian

-- === Реальные фазы для уже добавленных объектов и редких NPC phase diving ===
UPDATE `creature` SET `PhaseId`=2339 WHERE `guid` IN
(2738000006, 2738000007, 2738000008, 2738000009, 2738000010, 2738000011, 2738000012,
 2738000013, 2738000014, 2738000015, 2738000016, 2738000017, 2738000018, 2738000019);

UPDATE `gameobject` SET `PhaseId`=2339 WHERE `guid` IN
(2738001017, 2738001018, 2738001019, 2738001020, 2738001021, 2738001022, 2738001023,
 2738001024, 2738001025, 2738001026, 2738001027, 2738001028, 2738001029,
 2738001030, 2738001035, 2738001036, 2738001037);

-- === Привязка скриптов к шаблонам GO ===
UPDATE `gameobject_template` SET `ScriptName`='go_karesh_phase_conduit', `Data19`=57023, `VerifiedBuild`=69497
WHERE `entry` IN (503267, 516991, 527623, 544149);
UPDATE `gameobject_template` SET `ScriptName`='go_karesh_flickering_lantern', `VerifiedBuild`=69497 WHERE `entry`=499334;
UPDATE `gameobject_template` SET `ScriptName`='go_karesh_elemental_brazier', `VerifiedBuild`=69497 WHERE `entry`=553513;
UPDATE `gameobject_template` SET `ScriptName`='go_karesh_ancient_coffer', `VerifiedBuild`=69497 WHERE `entry`=503375;
UPDATE `gameobject_template` SET `ScriptName`='go_karesh_mail_overflow', `VerifiedBuild`=69497 WHERE `entry`=503837;

-- === Привязка скриптов к NPC ===
UPDATE `creature_template` SET `ScriptName`='npc_karesh_brother', `npcflag`=1, `VerifiedBuild`=69497 WHERE `entry` IN (234112, 234113, 234075);
UPDATE `creature_template` SET `ScriptName`='npc_karesh_iyha', `npcflag`=1, `VerifiedBuild`=69497 WHERE `entry`=233881;
UPDATE `creature_template` SET `ScriptName`='npc_karesh_phase_guardian', `npcflag`=1, `VerifiedBuild`=69497 WHERE `entry`=247046;

-- === Меню фазового кондуита (серверные ID из свободного диапазона) ===
-- Английские названия взяты из Wowhead /way, русские — из клиентской локали AreaTable.csv
-- и Spell.csv (Безграничье). TextID=1 — существующий валидный npc_text из живой БД.
DELETE FROM `gossip_menu` WHERE `MenuID`=57023;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES (57023, 1, 69497);

DELETE FROM `gossip_menu_option` WHERE `MenuID`=57023;
INSERT INTO `gossip_menu_option`
(`MenuID`, `GossipOptionID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `Language`, `Flags`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `VerifiedBuild`) VALUES
(57023, 139804, 0, 0, 'Overlook Zo''Shuul', 0, 0, 0, 0, 0, 0, 0, 69497),
(57023, 139805, 1, 0, 'North Sufaad', 0, 0, 0, 0, 0, 0, 0, 69497),
(57023, 139806, 2, 0, 'Serrated Peaks', 0, 0, 0, 0, 0, 0, 0, 69497),
(57023, 139807, 3, 0, 'Shadow Point', 0, 0, 0, 0, 0, 0, 0, 69497),
(57023, 139808, 4, 0, 'Shan''adorah', 0, 0, 0, 0, 0, 0, 0, 69497),
(57023, 139809, 5, 0, 'Tazavesh', 0, 0, 0, 0, 0, 0, 0, 69497),
(57023, 139810, 6, 0, 'The Oasis', 0, 0, 0, 0, 0, 0, 0, 69497),
(57023, 139811, 7, 0, 'Vanquisher''s Wake', 0, 0, 0, 0, 0, 0, 0, 69497),
(57023, 139812, 8, 0, 'Arena', 0, 0, 0, 0, 0, 0, 0, 69497),
(57023, 139813, 9, 0, 'Fracture of Laacuna North', 0, 0, 0, 0, 0, 0, 0, 69497),
(57023, 139814, 10, 0, 'Untethered Space', 0, 0, 0, 0, 0, 0, 0, 69497),
(57023, 139815, 11, 0, 'Lunnall River', 0, 0, 0, 0, 0, 0, 0, 69497),
(57023, 139816, 12, 0, 'Naakroa', 0, 0, 0, 0, 0, 0, 0, 69497),
(57023, 139817, 13, 0, 'Ruins of Yaathron', 0, 0, 0, 0, 0, 0, 0, 69497),
(57023, 139818, 14, 0, 'Hosaas'' Rest', 0, 0, 0, 0, 0, 0, 0, 69497),
(57023, 139819, 15, 0, 'Enter Phase Diving', 0, 0, 0, 0, 0, 0, 0, 69497),
(57023, 139820, 16, 0, 'Exit Phase Diving', 0, 0, 0, 0, 0, 0, 0, 69497);

DELETE FROM `gossip_menu_option_locale` WHERE `MenuID`=57023 AND `Locale`='ruRU';
INSERT INTO `gossip_menu_option_locale` (`MenuID`, `OptionID`, `Locale`, `OptionText`, `BoxText`) VALUES
(57023, 0, 'ruRU', 'Уступ Зо''Шуул', NULL),
(57023, 1, 'ruRU', 'Северный Суфаад', NULL),
(57023, 2, 'ruRU', 'Зазубренные вершины', NULL),
(57023, 3, 'ruRU', 'Точка Тени', NULL),
(57023, 4, 'ruRU', 'Шан''дора', NULL),
(57023, 5, 'ruRU', 'Тайный рынок Тазавеш', NULL),
(57023, 6, 'ruRU', 'Оазис', NULL),
(57023, 7, 'ruRU', 'След покорителя', NULL),
(57023, 8, 'ruRU', 'Арена', NULL),
(57023, 9, 'ruRU', 'Разлом Лаакуны', NULL),
(57023, 10, 'ruRU', 'Безграничье', NULL),
(57023, 11, 'ruRU', 'Река Лунналл', NULL),
(57023, 12, 'ruRU', 'Наакроа', NULL),
(57023, 13, 'ruRU', 'Руины Яатрона', NULL),
(57023, 14, 'ruRU', 'Покой Хосааса', NULL),
-- Для 1219701 в клиентском SpellName.csv нет русской строки, поэтому во избежание выдумки оставляем английский.
(57023, 15, 'ruRU', 'Фазовое странствие', NULL),
(57023, 16, 'ruRU', 'Exit Phase Diving', NULL);

-- Явная английская локаль: ядро берёт базовый enUS из OptionText, но строки храним для полноты локализации.
DELETE FROM `gossip_menu_option_locale` WHERE `MenuID`=57023 AND `Locale`='enUS';
INSERT INTO `gossip_menu_option_locale` (`MenuID`, `OptionID`, `Locale`, `OptionText`, `BoxText`) VALUES
(57023, 0, 'enUS', 'Overlook Zo''Shuul', NULL),
(57023, 1, 'enUS', 'North Sufaad', NULL),
(57023, 2, 'enUS', 'Serrated Peaks', NULL),
(57023, 3, 'enUS', 'Shadow Point', NULL),
(57023, 4, 'enUS', 'Shan''adorah', NULL),
(57023, 5, 'enUS', 'Tazavesh', NULL),
(57023, 6, 'enUS', 'The Oasis', NULL),
(57023, 7, 'enUS', 'Vanquisher''s Wake', NULL),
(57023, 8, 'enUS', 'Arena', NULL),
(57023, 9, 'enUS', 'Fracture of Laacuna North', NULL),
(57023, 10, 'enUS', 'Untethered Space', NULL),
(57023, 11, 'enUS', 'Lunnall River', NULL),
(57023, 12, 'enUS', 'Naakroa', NULL),
(57023, 13, 'enUS', 'Ruins of Yaathron', NULL),
(57023, 14, 'enUS', 'Hosaas'' Rest', NULL),
(57023, 15, 'enUS', 'Enter Phase Diving', NULL),
(57023, 16, 'enUS', 'Exit Phase Diving', NULL);

-- === Диалоги Ihya и братьев: тексты из hotfixes.broadcast_text (ID 277581/277588/277591/277592/277896) ===
-- Авторитетных gossip_menu/npc_text ID в клиенте нет, поэтому menu/npc_text используют свободный диапазон.
-- options текста "Your brother is looking for you." и "<Return Ihya's lantern.>" взяты из Warcraft Wiki;
-- русской локали для этих options в клиенте нет, поэтому в ruRU оставлен английский текст без выдумывания перевода.
DELETE FROM `npc_text` WHERE `ID` BETWEEN 57024 AND 57028;
INSERT INTO `npc_text` (`ID`, `Probability0`, `BroadcastTextID0`, `VerifiedBuild`) VALUES
(57024, 1, 277581, 69497), -- Ihya: Have you seen my brothers?
(57025, 1, 277588, 69497), -- Sahra: They should have grown old in our shade...
(57026, 1, 277591, 69497), -- Naji: Our children, they were water through our fingers.
(57027, 1, 277592, 69497), -- M'alim: They return. Grown, changed, but they return.
(57028, 1, 277896, 69497); -- Ihya: The four of us reunited...

DELETE FROM `gossip_menu` WHERE `MenuID` BETWEEN 57024 AND 57028;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES
(57024, 57024, 69497), -- Ihya, приветствие
(57025, 57025, 69497), -- Sahra
(57026, 57026, 69497), -- Naji
(57027, 57027, 69497), -- M'alim
(57028, 57028, 69497); -- Ihya, финальное меню

DELETE FROM `gossip_menu_option` WHERE `MenuID` BETWEEN 57024 AND 57028;
INSERT INTO `gossip_menu_option`
(`MenuID`, `GossipOptionID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `Language`, `Flags`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `VerifiedBuild`) VALUES
(57025, 139821, 0, 0, 'Your brother is looking for you.', 0, 0, 0, 0, 0, 0, 0, 69497),
(57026, 139822, 0, 0, 'Your brother is looking for you.', 0, 0, 0, 0, 0, 0, 0, 69497),
(57027, 139823, 0, 0, 'Your brother is looking for you.', 0, 0, 0, 0, 0, 0, 0, 69497),
(57028, 139824, 0, 0, '<Return Ihya''s lantern.>', 0, 0, 0, 0, 0, 0, 0, 69497);

DELETE FROM `gossip_menu_option_locale` WHERE `MenuID` BETWEEN 57024 AND 57028 AND `Locale`='ruRU';
INSERT INTO `gossip_menu_option_locale` (`MenuID`, `OptionID`, `Locale`, `OptionText`, `BoxText`) VALUES
(57025, 0, 'ruRU', 'Your brother is looking for you.', NULL),
(57026, 0, 'ruRU', 'Your brother is looking for you.', NULL),
(57027, 0, 'ruRU', 'Your brother is looking for you.', NULL),
(57028, 0, 'ruRU', '<Return Ihya''s lantern.>', NULL);

DELETE FROM `gossip_menu_option_locale` WHERE `MenuID` BETWEEN 57024 AND 57028 AND `Locale`='enUS';
INSERT INTO `gossip_menu_option_locale` (`MenuID`, `OptionID`, `Locale`, `OptionText`, `BoxText`) VALUES
(57025, 0, 'enUS', 'Your brother is looking for you.', NULL),
(57026, 0, 'enUS', 'Your brother is looking for you.', NULL),
(57027, 0, 'enUS', 'Your brother is looking for you.', NULL),
(57028, 0, 'enUS', '<Return Ihya''s lantern.>', NULL);

-- === SpellScript и ItemScript ===
DELETE FROM `spell_script_names` WHERE `ScriptName` IN
('spell_karesh_phase_dive', 'spell_karesh_lantern_phase', 'spell_karesh_mail_overflow_action', 'spell_karesh_malekta_aura');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(1219699, 'spell_karesh_phase_dive'),
(1259207, 'spell_karesh_phase_dive'),
-- Клиентский Item.csv/ItemEffect.csv: 242371 "Кипучая зи'буча" → 1231999 → 1214374.
-- 1214374 содержит ауру 260 misc 2339|7, поэтому использует тот же phase-diving скрипт.
(1214374, 'spell_karesh_phase_dive'),
(471549, 'spell_karesh_lantern_phase'),
(1213883, 'spell_karesh_mail_overflow_action'),
(1240110, 'spell_karesh_malekta_aura');

DELETE FROM `item_script_names` WHERE `ScriptName` IN ('item_karesh_warrant_lure', 'item_karesh_coffer_step');
INSERT INTO `item_script_names` (`Id`, `ScriptName`) VALUES
(239314, 'item_karesh_warrant_lure'),
(236967, 'item_karesh_warrant_lure'),
(233794, 'item_karesh_coffer_step'),
(233799, 'item_karesh_coffer_step');

-- === Недельная награда Phase Diving: квест 91093 "More Than Just a Phase" ===
-- Источники: Wowhead guide 30314 / Warcraft Wiki; faction 2658 "K'areshi Trust" и
-- currency 3303 "Untethered Coin" подтверждены клиентскими Faction.csv/CurrencyTypes.csv.
-- В QuestFactionReward.csv нет значения 300, поэтому точные 300 репутации заданы
-- через RewardFactionOverride1=30000 (серверная форма override/100, без бонусов).
UPDATE `quest_template` SET
  `RewardFactionID1`=2658,
  `RewardFactionValue1`=0,
  `RewardFactionOverride1`=30000,
  `RewardCurrencyID1`=3303,
  `RewardCurrencyQty1`=7,
  `VerifiedBuild`=69497
WHERE `ID`=91093;

-- Стартер/финишер недельного задания из гайда: Shad'anis и Constable Zo'ardaz.
DELETE FROM `creature_queststarter` WHERE `quest`=91093;
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(241624, 91093, 69497),
(238255, 91093, 69497);

DELETE FROM `creature_questender` WHERE `quest`=91093;
INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(241624, 91093, 69497),
(238255, 91093, 69497);

-- Для выдачи/сдачи квеста NPC нужен флаг QUESTGIVER; остальные флаги сохраняем.
UPDATE `creature_template` SET `npcflag`=`npcflag` | 2, `VerifiedBuild`=69497
WHERE `entry` IN (241624, 238255);

-- VERIFY ожидаемые результаты:
-- SELECT COUNT(*) FROM gameobject WHERE guid BETWEEN 2738002001 AND 2738002021; -- 21
-- SELECT COUNT(*) FROM creature WHERE guid BETWEEN 2738000020 AND 2738000023; -- 4
-- SELECT COUNT(*) FROM gameobject WHERE guid=2738001004; -- 0
-- SELECT COUNT(*) FROM creature WHERE PhaseId=2339 AND guid BETWEEN 2738000001 AND 2738000019; -- 14
-- SELECT COUNT(*) FROM gameobject WHERE PhaseId=2339 AND guid BETWEEN 2738001001 AND 2738001038; -- 17
-- SELECT COUNT(*) FROM gameobject_template WHERE ScriptName IN ('go_karesh_phase_conduit','go_karesh_flickering_lantern','go_karesh_elemental_brazier','go_karesh_ancient_coffer','go_karesh_mail_overflow'); -- 8
-- SELECT COUNT(*) FROM gameobject_template WHERE entry IN (503267,516991,527623,544149) AND Data19=57023; -- 4
-- SELECT COUNT(*) FROM creature_template WHERE ScriptName IN ('npc_karesh_brother','npc_karesh_iyha','npc_karesh_phase_guardian'); -- 5
-- SELECT COUNT(*) FROM gossip_menu WHERE MenuID=57023; -- 1
-- SELECT COUNT(*) FROM gossip_menu_option WHERE MenuID=57023; -- 17
-- SELECT COUNT(*) FROM gossip_menu_option_locale WHERE MenuID=57023 AND Locale='ruRU'; -- 17
-- SELECT COUNT(*) FROM gossip_menu_option_locale WHERE MenuID=57023 AND Locale='enUS'; -- 17
-- SELECT COUNT(*) FROM npc_text WHERE ID BETWEEN 57024 AND 57028; -- 5
-- SELECT COUNT(*) FROM gossip_menu WHERE MenuID BETWEEN 57024 AND 57028; -- 5
-- SELECT COUNT(*) FROM gossip_menu_option WHERE MenuID BETWEEN 57024 AND 57028; -- 4
-- SELECT COUNT(*) FROM gossip_menu_option_locale WHERE MenuID BETWEEN 57024 AND 57028 AND Locale='ruRU'; -- 4
-- SELECT COUNT(*) FROM gossip_menu_option_locale WHERE MenuID BETWEEN 57024 AND 57028 AND Locale='enUS'; -- 4
-- SELECT COUNT(*) FROM spell_script_names WHERE ScriptName IN ('spell_karesh_phase_dive','spell_karesh_lantern_phase','spell_karesh_mail_overflow_action','spell_karesh_malekta_aura'); -- 6
-- SELECT COUNT(*) FROM item_script_names WHERE ScriptName IN ('item_karesh_warrant_lure','item_karesh_coffer_step'); -- 4
-- SELECT COUNT(*) FROM quest_template WHERE ID=91093 AND RewardFactionID1=2658 AND RewardFactionOverride1=30000 AND RewardCurrencyID1=3303 AND RewardCurrencyQty1=7; -- 1
-- SELECT COUNT(*) FROM creature_queststarter WHERE quest=91093 AND id IN (241624,238255); -- 2
-- SELECT COUNT(*) FROM creature_questender WHERE quest=91093 AND id IN (241624,238255); -- 2
-- SELECT COUNT(*) FROM creature_template WHERE entry IN (241624,238255) AND (`npcflag` & 2)<>0; -- 2

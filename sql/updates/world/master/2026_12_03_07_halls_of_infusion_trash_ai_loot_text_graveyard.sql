-- ============================================================
-- Project Aurora for Trinity Core — 2026. Авторские права защищены.
-- Ветка: INSTANCE (только Чертоги Насыщения).
--
-- Чертоги Насыщения (Halls of Infusion, map 2527).
-- Финальные правки, ранее применённые в живой БД:
--   1) ScriptName для триш-мобов (привязка AI из trash_halls_of_infusion.cpp)
--   2) LootID для триш-мобов и боссов Goliath/Khajin (личный лут в данже)
--   3) Реплика агро Refti Defender (creature_text)
--   4) Привязка кладбища входа к зоне Чертогов (воскрешение в данже)
-- ============================================================

-- ------------------------------------------------------------
-- 1. ScriptName триш-мобов (соответствует AddSC_trash_halls_of_infusion)
-- ------------------------------------------------------------
UPDATE `creature_template` SET `ScriptName` = 'npc_hoi_refti_defender'        WHERE `entry` = 190340;
UPDATE `creature_template` SET `ScriptName` = 'npc_hoi_containment_apparatus' WHERE `entry` = 190342;
UPDATE `creature_template` SET `ScriptName` = 'npc_hoi_primalist_geomancer'   WHERE `entry` = 190345;
UPDATE `creature_template` SET `ScriptName` = 'npc_hoi_primalist_ravager'     WHERE `entry` = 190348;
UPDATE `creature_template` SET `ScriptName` = 'npc_hoi_skulking_zealot'       WHERE `entry` = 190359;
UPDATE `creature_template` SET `ScriptName` = 'npc_hoi_dazzling_dragonfly'    WHERE `entry` = 190362;
UPDATE `creature_template` SET `ScriptName` = 'npc_hoi_curious_swoglet'       WHERE `entry` = 190366;
UPDATE `creature_template` SET `ScriptName` = 'npc_hoi_flamecaller_aymi'      WHERE `entry` = 190368;
UPDATE `creature_template` SET `ScriptName` = 'npc_hoi_squallbringer_cyraz'   WHERE `entry` = 190370;
UPDATE `creature_template` SET `ScriptName` = 'npc_hoi_primalist_earthshaker' WHERE `entry` = 190371;
UPDATE `creature_template` SET `ScriptName` = 'npc_hoi_primalist_galesinger'  WHERE `entry` = 190373;
UPDATE `creature_template` SET `ScriptName` = 'npc_hoi_primalist_icecaller'   WHERE `entry` = 190377;
UPDATE `creature_template` SET `ScriptName` = 'npc_hoi_glacial_proto_dragon'  WHERE `entry` = 190403;
UPDATE `creature_template` SET `ScriptName` = 'npc_hoi_infuser_sariya'        WHERE `entry` = 190405;
UPDATE `creature_template` SET `ScriptName` = 'npc_hoi_aqua_rager'            WHERE `entry` = 190407;
UPDATE `creature_template` SET `ScriptName` = 'npc_hoi_primalist_shocktrooper' WHERE `entry` = 199037;

-- ------------------------------------------------------------
-- 2. LootID (личный лут в данже берётся по GetLootId()).
--    У боссов Goliath/Khajin был 0 -> падали только деньги.
--    Триш-мобы: LootID = собственный entry (лут в creature_loot_template).
-- ------------------------------------------------------------
UPDATE `creature_template_difficulty` SET `LootID` = 189722 WHERE `Entry` = 189722;
UPDATE `creature_template_difficulty` SET `LootID` = 189727 WHERE `Entry` = 189727;
UPDATE `creature_template_difficulty` SET `LootID` = `Entry`
WHERE `Entry` IN (190340,190342,190345,190348,190359,190362,190366,190368,190370,190371,190373,190377,190403,190405,190407,199037)
  AND `LootID` = 0;

-- ------------------------------------------------------------
-- 3. Реплика агро Refti Defender (BroadcastTextId 223349)
-- ------------------------------------------------------------
DELETE FROM `creature_text` WHERE `CreatureID` = 190340 AND `GroupID` = 0 AND `ID` = 0;
INSERT INTO `creature_text`
(`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundPlayType`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(190340,0,0,'More outsiders? These Halls will never fall to mortal interference!',14,0,100,0,0,0,0,223349,0,'Refti Defender - aggro');

-- ------------------------------------------------------------
-- 4. Кладбище входа Чертогов (WorldSafeLoc 100020) -> зона 14082.
--    Без этой привязки «Покинуть тело» уводило на внешнее кладбище.
-- ------------------------------------------------------------
DELETE FROM `graveyard_zone` WHERE `ID` = 100020 AND `GhostZone` = 14082;
INSERT INTO `graveyard_zone` (`ID`,`GhostZone`,`Comment`) VALUES
(100020,14082,'Halls of Infusion - Entrance GY');

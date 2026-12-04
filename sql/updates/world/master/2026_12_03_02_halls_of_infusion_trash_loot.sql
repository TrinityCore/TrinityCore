-- ============================================================
-- Project Aurora for Trinity Core — 2026. Авторские права защищены.
-- Ветка: INSTANCE (только Чертоги Насыщения).
--
-- Чертоги Насыщения (Halls of Infusion, map 2527).
-- Общий набор триш-лута Dragonflight для триш-мобов данжа.
--
-- Источник: wowhead (NPC 190340 Refti Defender, 190345 Primalist Geomancer
-- и др.) — у всех триш-мобов данжа одна и та же общая таблица дропов
-- Dragonflight: реагенты/тряпки + зелёный набор экипировки 199xxx.
--
-- Реализация: общая ссылочная таблица reference_loot_template (entry 700019,
-- свободный диапазон 700xxx), на которую ссылаются все боевые триш-мобы
-- данжа через creature_loot_template с ItemType=1. Это штатный механизм
-- TrinityCore для общих таблиц лута.
--
-- В upstream TrinityCore данных по данжу 2527 нет — лут вводится здесь.
-- Механические объекты (190342 Containment Apparatus, 196717 Power Device)
-- лута не дают и намеренно не включены.
-- ============================================================

-- Общая ссылочная таблица триш-лута (реагенты + зелёный набор)
DELETE FROM `reference_loot_template` WHERE `Entry` = 700019;
INSERT INTO `reference_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(700019,0,193050,85,0,1,1,1,3,'Tattered Wildercloth'),
(700019,0,193922,60,0,1,1,1,2,'Wildercloth'),
(700019,0,220737,15,0,1,1,1,1,'Storm Spirit'),
(700019,0,194437,10,0,1,1,1,1,'Primal Ritual'),
(700019,0,198968,8,0,1,1,1,1,'Primalist Charm'),
(700019,0,201406,5,0,1,0,1,1,'Glowing Titan Orb'),
(700019,0,201470,3,0,1,0,1,1,'Story of a Memorable Victory'),
(700019,0,199001,0.5,0,1,0,1,1,'Claw-Marked Signet'),
(700019,0,199003,0.5,0,1,0,1,1,'Isle Trapper\'s Bindings'),
(700019,0,199004,0.5,0,1,0,1,1,'Drakewatcher\'s Wristwraps'),
(700019,0,199007,0.5,0,1,0,1,1,'Stonewatcher\'s Eye'),
(700019,0,199008,0.5,0,1,0,1,1,'Drakescale Shield'),
(700019,0,199011,0.5,0,1,0,1,1,''),
(700019,0,199013,0.5,0,1,0,1,1,''),
(700019,0,199016,0.5,0,1,0,1,1,'Drakewatcher\'s Sandals'),
(700019,0,199017,0.5,0,1,0,1,1,'Hornstrider\'s Helm'),
(700019,0,199018,0.5,0,1,0,1,1,''),
(700019,0,199019,0.5,0,1,0,1,1,''),
(700019,0,199020,0.5,0,1,0,1,1,'Isle Trapper\'s Axe'),
(700019,0,199021,0.5,0,1,0,1,1,'Isle Trapper\'s Treads'),
(700019,0,199022,0.5,0,1,0,1,1,'Hornstrider\'s Cinch'),
(700019,0,199023,0.5,0,1,0,1,1,'Isle Trapper\'s Sword'),
(700019,0,199025,0.5,0,1,0,1,1,'Hornstrider\'s Mace'),
(700019,0,199026,0.5,0,1,0,1,1,'Fire-Blessed Blade'),
(700019,0,199027,0.5,0,1,0,1,1,'Wind-Blessed Hammer'),
(700019,0,199028,0.5,0,1,0,1,1,'Hornstrider\'s Pike'),
(700019,0,199029,0.5,0,1,0,1,1,'Stonewatcher\'s Toe'),
(700019,0,199032,0.5,0,1,0,1,1,'Drakewatcher\'s Sandals'),
(700019,0,199033,0.5,0,1,0,1,1,'Drakewatcher\'s Scriptures'),
(700019,0,199035,0.5,0,1,0,1,1,'Isle Trapper\'s Crook'),
(700019,0,199037,0.5,0,1,0,1,1,''),
(700019,0,199038,0.5,0,1,0,1,1,''),
(700019,0,199039,0.5,0,1,0,1,1,'Drakewatcher\'s Beacon'),
(700019,0,199040,0.5,0,1,0,1,1,''),
(700019,0,199042,0.5,0,1,0,1,1,'Hornstrider\'s Crossbow'),
(700019,0,199043,0.5,0,1,0,1,1,'Isle Trapper\'s Grips'),
(700019,0,199044,0.5,0,1,0,1,1,'Isle Trapper\'s Helm'),
(700019,0,199045,0.5,0,1,0,1,1,'Earth-Blessed Mace'),
(700019,0,199046,0.5,0,1,0,1,1,'Hornstrider\'s Leggings'),
(700019,0,199047,0.5,0,1,0,1,1,'Isle Trapper\'s Epaulets'),
(700019,0,199049,0.5,0,1,0,1,1,'Drakewatcher\'s Vestment'),
(700019,0,198985,0.5,0,1,0,1,1,''),
(700019,0,198986,0.5,0,1,0,1,1,''),
(700019,0,198988,0.5,0,1,0,1,1,''),
(700019,0,198990,0.5,0,1,0,1,1,''),
(700019,0,198992,0.5,0,1,0,1,1,''),
(700019,0,198993,0.5,0,1,0,1,1,''),
(700019,0,198994,0.5,0,1,0,1,1,''),
(700019,0,198995,0.5,0,1,0,1,1,''),
(700019,0,198997,0.5,0,1,0,1,1,''),
(700019,0,235054,0.3,0,1,0,1,1,'');

-- Привязка общей таблицы лута к боевым триш-мобам данжа
DELETE FROM `creature_loot_template` WHERE `Entry` IN (190340,190345,190348,190359,190362,190366,190368,190370,190371,190373,190377,190403,190405,190407,199037) AND `ItemType` = 1 AND `Item` = 700019;
INSERT INTO `creature_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(190340,1,700019,100,0,1,0,1,1,'Refti Defender - Dragonflight trash loot'),
(190345,1,700019,100,0,1,0,1,1,'Primalist Geomancer - Dragonflight trash loot'),
(190348,1,700019,100,0,1,0,1,1,'Primalist Ravager - Dragonflight trash loot'),
(190359,1,700019,100,0,1,0,1,1,'Skulking Zealot - Dragonflight trash loot'),
(190362,1,700019,100,0,1,0,1,1,'Dazzling Dragonfly - Dragonflight trash loot'),
(190366,1,700019,100,0,1,0,1,1,'Curious Swoglet - Dragonflight trash loot'),
(190368,1,700019,100,0,1,0,1,1,'Flamecaller Aymi - Dragonflight trash loot'),
(190370,1,700019,100,0,1,0,1,1,'Squallbringer Cyraz - Dragonflight trash loot'),
(190371,1,700019,100,0,1,0,1,1,'Primalist Earthshaker - Dragonflight trash loot'),
(190373,1,700019,100,0,1,0,1,1,'Primalist Galesinger - Dragonflight trash loot'),
(190377,1,700019,100,0,1,0,1,1,'Primalist Icecaller - Dragonflight trash loot'),
(190403,1,700019,100,0,1,0,1,1,'Glacial Proto-Dragon - Dragonflight trash loot'),
(190405,1,700019,100,0,1,0,1,1,'Infuser Sariya - Dragonflight trash loot'),
(190407,1,700019,100,0,1,0,1,1,'Aqua Rager - Dragonflight trash loot'),
(199037,1,700019,100,0,1,0,1,1,'Primalist Shocktrooper - Dragonflight trash loot');
-- Harpy Roost: captured Alliance intro, rescue, culling and totem quests.
-- Retail build 71263 source SHA256 76738036fe5dac4d86c3b6efc4a21fa99c494398ede7c772921d46eec4fc1f56.
-- Native objectives, kill-credit aliases and totem spawn tracking stay intact.
SET @CGUID := 11811000; -- Seven missing static Harpy Roost actors; verify allocation against target database.

INSERT IGNORE INTO `quest_template_addon` (`ID`) VALUES (55196),(55763),(55764),(55881);
UPDATE `quest_template_addon` SET `ScriptName`='quest_harpy_problem' WHERE `ID`=55196;
UPDATE `quest_template_addon` SET `ScriptName`='quest_rescue_meredy' WHERE `ID`=55763;
UPDATE `quest_template_addon` SET `ScriptName`='quest_harpy_culling' WHERE `ID`=55764;
UPDATE `quest_template_addon` SET `ScriptName`='quest_purge_the_totems' WHERE `ID`=55881;
-- Captured intro reward precedes acceptance of all three follow-up quests.
UPDATE `quest_template_addon` SET `PrevQuestID`=55196 WHERE `ID` IN(55763,55764,55881) AND `PrevQuestID`=0;

-- Captured quest starters and directly observed turn-in givers only.
INSERT IGNORE INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES
(156833,55196,71263),(156859,55763,71263),(156859,55881,71263),(156860,55764,71263);
INSERT IGNORE INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES
(156859,55196,71263),(156882,55763,71263);

UPDATE `creature_template` SET `ScriptName`='npc_harpy_departing_questgiver'
WHERE `entry` IN(156833,156804,156859,156860);
UPDATE `creature_template` SET `ScriptName`='npc_meredy_harpy_rescue',`npcflag`=`npcflag`|1 WHERE `entry`=153211;
UPDATE `creature_template` SET `ScriptName`='npc_harpy_rescue_companion' WHERE `entry` IN(155197,155199);
UPDATE `creature_template` SET `ScriptName`='npc_harpy_rescue_enemy' WHERE `entry` IN(153964,155192,169162);
UPDATE `gameobject_template` SET `ScriptName`='go_harpy_totem_once_per_attempt' WHERE `entry`=327146;
UPDATE `creature_template` SET `faction`=35 WHERE `entry` IN(155197,155199,156882) AND `faction`=0;
UPDATE `creature_template` SET `faction`=16 WHERE `entry` IN(155192,169162) AND `faction`=0;
UPDATE `creature_template` SET `BaseAttackTime`=2000 WHERE `entry` IN(155197,155199) AND `BaseAttackTime`=0;
UPDATE `creature_template` SET `npcflag`=`npcflag`|2 WHERE `entry` IN(156833,156859,156860,156882);

-- Exact static coordinates, excluding private depart/return clones atZ+0.0833.
UPDATE `creature` SET `position_x`=251.1197967529297,`position_y`=-2329.357666015625,`position_z`=80.89898681640625,`orientation`=5.188352584838867
WHERE `id`=156804 AND `map`=2175 AND `PhaseId`=13809;
UPDATE `creature` SET `position_x`=254.13368225097656,`position_y`=-2328.142333984375,`position_z`=80.83856201171875,`orientation`=5.244953632354736
WHERE `id`=156833 AND `map`=2175 AND `PhaseId`=13809;
UPDATE `creature` SET `position_x`=392.4947814941406,`position_y`=-2440.421875,`position_z`=125.4952392578125,`orientation`=5.319563388824463
WHERE `id`=156859 AND `map`=2175 AND `PhaseId`=13811;
UPDATE `creature` SET `position_x`=390.8680725097656,`position_y`=-2443.600830078125,`position_z`=125.06433868408203,`orientation`=0.4484108090400696
WHERE `id`=156860 AND `map`=2175 AND `PhaseId`=13811;

-- Captured phases13566 before rescue and13328 after native Bloodbeak credit.
-- The quest-state bindings below are local mappings to those captured stages.
INSERT IGNORE INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(10424,13566,'Harpy Roost - bound Meredy before rescue'),
(10424,13328,'Harpy Roost - rescued Meredy at the entrance');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,13566,10424,0,0,6,0,469,0,0,0,0,0,'','Harpy Roost Meredy stage - Alliance'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=13566 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=6 AND `ConditionTarget`=0 AND `ConditionValue1`=469 AND `ConditionValue2`=0 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,13566,10424,0,0,47,0,55763,66,0,1,0,0,'','Harpy Roost Meredy stage - native rescue quest complete or rewarded'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=13566 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=55763 AND `ConditionValue2`=66 AND `NegativeCondition`=1);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,13566,10424,0,0,47,0,55196,74,0,0,0,0,'','Harpy Roost Meredy stage - intro accepted, complete or rewarded'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=13566 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=55196 AND `ConditionValue2`=74 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,13328,10424,0,0,6,0,469,0,0,0,0,0,'','Harpy Roost Meredy stage - Alliance'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=13328 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=6 AND `ConditionTarget`=0 AND `ConditionValue1`=469 AND `ConditionValue2`=0 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,13328,10424,0,0,47,0,55763,66,0,0,0,0,'','Harpy Roost Meredy stage - native rescue quest complete or rewarded'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=13328 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=55763 AND `ConditionValue2`=66 AND `NegativeCondition`=0);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`MovementType`,`VerifiedBuild`)
SELECT @CGUID+0,153211,2175,10424,10528,'0',0,13566,0,-1,0,0,495.4114685058594,-2354.564208984375,163.20782470703125,4.638272285461426,120,0,0,0,71263
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `guid`=@CGUID+0)
 AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=153211 AND `map`=2175 AND `PhaseId`=13566);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`MovementType`,`VerifiedBuild`)
SELECT @CGUID+1,156882,2175,10424,10528,'0',0,13328,0,-1,0,0,393.21875,-2442.9306640625,125.91344451904297,2.787691593170166,120,0,0,0,71263
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `guid`=@CGUID+1)
 AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=156882 AND `map`=2175 AND `PhaseId`=13328);

-- The captured menu already exists. Correct its native option ID; no new dummy spell.
UPDATE `gossip_menu_option` SET `GossipOptionID`=49526 WHERE `MenuID`=24887 AND `OptionID`=0;
INSERT INTO `gossip_menu_option_locale` (`MenuID`,`OptionID`,`Locale`,`OptionText`,`BoxText`) VALUES
(24887,0,'ruRU','Я буду отбиваться от гарпий. Можешь освободиться с помощью магии?','')
ON DUPLICATE KEY UPDATE `OptionText`=VALUES(`OptionText`),`BoxText`=VALUES(`BoxText`);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 15,24887,0,0,0,47,0,55763,8,0,0,0,0,'','Offer the rescue option only while quest55763 is in progress'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=24887 AND `SourceEntry`=0 AND `ConditionTypeOrReference`=47 AND `ConditionValue1`=55763 AND `ConditionValue2`=8 AND `NegativeCondition`=0);

-- Fully framed captured conversation layouts; scripts replace private actors beforeStart().
DELETE FROM `conversation_actors` WHERE `ConversationId` IN(12109,12115,11738,11739);
DELETE FROM `conversation_template` WHERE `Id` IN(12109,12115,11738,11739);
INSERT INTO `conversation_template` (`Id`,`FirstLineId`,`TextureKitId`,`Flags`,`ScriptName`,`VerifiedBuild`) VALUES
(11738,29526,0,0,'',71263),
(11739,28397,0,0,'',71263),
(12109,29510,0,0,'',71263),
(12115,29523,0,0,'',71263);
INSERT INTO `conversation_actors` (`ConversationId`,`ConversationActorId`,`ConversationActorGuid`,`Idx`,`CreatureId`,`CreatureDisplayInfoId`,`NoActorObject`,`ActivePlayerObject`,`VerifiedBuild`) VALUES
(11738,70729,0,0,155199,91997,0,0,71263),
(11738,70728,0,1,155197,92751,0,0,71263),
(11739,70729,0,0,155199,91997,0,0,71263),
(11739,70728,0,1,155197,92751,0,0,71263),
(12109,71470,0,0,0,0,0,0,71263),
(12109,71471,0,1,0,0,0,0,71263),
(12115,71478,0,0,0,0,0,0,71263),
(12115,71479,0,1,0,0,0,0,71263);
DELETE FROM `conversation_line_template` WHERE `Id` IN(28395,28397,28398,29510,29511,29523,29524,29526,29527);
INSERT INTO `conversation_line_template` (`Id`,`UiCameraID`,`ActorIdx`,`Flags`,`ChatType`,`VerifiedBuild`) VALUES
(28395,0,1,0,0,71263),
(28397,0,0,0,0,71263),
(28398,0,1,0,0,71263),
(29510,0,0,0,0,71263),
(29511,0,1,0,0,71263),
(29523,0,0,0,0,71263),
(29524,0,1,0,0,71263),
(29526,0,0,0,0,71263),
(29527,0,0,0,0,71263);

-- All38 captured ruRU fields:36 query fields plus two observed reward texts.
-- CRLF normalized to LF only. Other locales, English base text and objectives stay intact.
INSERT INTO `quest_template_locale` (`ID`,`locale`,`LogTitle`,`LogDescription`,`QuestDescription`,`AreaDescription`,`PortraitGiverText`,`PortraitGiverName`,`PortraitTurnInText`,`PortraitTurnInName`,`QuestCompletionLog`,`VerifiedBuild`) VALUES
(55196,'ruRU','Ужасные гарпии','Встретьтесь с Генри Гэрриком у гнездовья гарпий.','Нам нужно найти и спасти оставшихся участников моей экспедиции, пока огры не принесли их в жертву на своем темном ритуале!\n\nОдного из выживших утащили гарпии. Их гнездовье находится на севере.\n\nМы с Кии-Ла пойдем вперед, разведаем обстановку и будем ждать тебя.','','','','','','Встретьтесь с Генри Гэрриком у гнездовья гарпий.',71263),
(55763,'ruRU','Спасение Мереди Крепкая Охота','Остановите некромантический ритуал гарпий и освободите Мереди Крепкую Охоту.','Гарпии захватили Мереди Крепкую Охоту, нашего мага!\n\nНадо прервать их ритуал и спасти Мереди.\n\nТы нападай, а мы с Кии-Ла тебя подстрахуем.','','','','','','Встретьтесь с Мереди Крепкой Охотой у входа в гнездовье гарпий.',71263),
(55764,'ruRU','Смерть гарпиям!','Убейте $1oa |4гарпию и ее:гарпий и их:гарпий и их; союзников.','$n! Гарпии готовятся к массированной атаке.\n\nСобираются напасть на наш лагерь! \n\nОни пикируют с небес, хватают своих жертв и уносят их в гнезда... а потом пожирают.\n\nНадо остановить их! Убивай гарпий и их варгов, чтобы они лишились численного преимущества.','','','','','','',71263),
(55881,'ruRU','Уничтожение тотемов','Подожгите $1oa |4тотем:тотема:тотемов; гарпий.','В этой области множество тотемов гарпий.\n\nГарпии часто прибегают к магии, чтобы осквернять все вокруг. Даже сейчас я слышу их жуткий шепот...\n\nТотемы надо уничтожить, пока кто-нибудь из нас не пал их жертвой!','','','','','','',71263)
ON DUPLICATE KEY UPDATE `LogTitle`=VALUES(`LogTitle`),`LogDescription`=VALUES(`LogDescription`),`QuestDescription`=VALUES(`QuestDescription`),`AreaDescription`=VALUES(`AreaDescription`),`PortraitGiverText`=VALUES(`PortraitGiverText`),`PortraitGiverName`=VALUES(`PortraitGiverName`),`PortraitTurnInText`=VALUES(`PortraitTurnInText`),`PortraitTurnInName`=VALUES(`PortraitTurnInName`),`QuestCompletionLog`=VALUES(`QuestCompletionLog`),`VerifiedBuild`=VALUES(`VerifiedBuild`);
INSERT INTO `quest_offer_reward_locale` (`ID`,`locale`,`RewardText`,`VerifiedBuild`) VALUES
(55196,'ruRU','Гарпии точно что-то затеяли. И без тебя нам их не остановить.',71263),
(55763,'ruRU','Ох! Это был бы ужасный конец! Как маг я всегда думала, что меня прикончит собственная магия, но никак не гарпии!',71263)
ON DUPLICATE KEY UPDATE `RewardText`=VALUES(`RewardText`),`VerifiedBuild`=VALUES(`VerifiedBuild`);

-- Retail 71263 replay directly confirms both original side-quest turn-in givers.
INSERT IGNORE INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES
(156859,55881,71263),(156860,55764,71263);
UPDATE `creature_questender` SET `VerifiedBuild`=71263
WHERE (`id`=156859 AND `quest`=55881) OR (`id`=156860 AND `quest`=55764);

-- Horde Harpy Roost, captured quests59943..59946 and native totem identities.
-- Capture SHA256b39c19f974c2d4cbe535dc3300a77e5401e0236884f8c8adae1fe2c512f2f9c3.
-- No scripted duplicate objective credits or synthetic per-attempt counters.
SET @HOGUID := 11812000; -- Proposed allocation for five missing Horde totems; verify against target database.
SET @HNTEXT := COALESCE((SELECT `ID` FROM `npc_text` WHERE `BroadcastTextID0`=195056 AND `Probability0`>0 ORDER BY `ID` LIMIT 1),11811000);

INSERT IGNORE INTO `quest_template_addon` (`ID`) VALUES (59943),(59944),(59945),(59946);
UPDATE `quest_template_addon` SET `ScriptName`='quest_harpy_problem' WHERE `ID`=59943;
UPDATE `quest_template_addon` SET `ScriptName`='quest_rescue_meredy' WHERE `ID`=59944;
UPDATE `quest_template_addon` SET `ScriptName`='quest_harpy_culling' WHERE `ID`=59945;
UPDATE `quest_template_addon` SET `ScriptName`='quest_purge_the_totems' WHERE `ID`=59946;
UPDATE `quest_template_addon` SET `PrevQuestID`=59943 WHERE `ID` IN(59944,59945,59946) AND `PrevQuestID`=0;

-- Every giver/ender relation below is present in the new Horde packet capture.
INSERT IGNORE INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES
(167219,59943,71263),(167290,59944,71263),(167291,59945,71263),(167291,59946,71263);
INSERT IGNORE INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES
(167291,59943,71263),(167182,59944,71263),(167291,59945,71263),(167291,59946,71263);

UPDATE `creature_template` SET `ScriptName`='npc_harpy_departing_questgiver' WHERE `entry` IN(167219,167290,167291);
UPDATE `creature_template` SET `ScriptName`='npc_meredy_harpy_rescue',`npcflag`=`npcflag`|1 WHERE `entry`=167298;
UPDATE `creature_template` SET `ScriptName`='npc_harpy_rescue_companion' WHERE `entry` IN(167300,167301);
UPDATE `gameobject_template` SET `ScriptName`='go_harpy_totem_once_per_attempt' WHERE `entry`=350803;
UPDATE `creature_template` SET `ScriptName`='npc_harpy_rescue_enemy' WHERE `entry` IN(153964,155192,169162);
UPDATE `creature_template` SET `faction`=16 WHERE `entry` IN(155192,169162) AND `faction`=0;
UPDATE `creature_template` SET `faction`=35 WHERE `entry` IN(167298,167182,167300,167301) AND `faction`=0;
UPDATE `creature_template` SET `BaseAttackTime`=2000 WHERE `entry` IN(167300,167301) AND `BaseAttackTime`=0;
UPDATE `creature_template` SET `npcflag`=`npcflag`|2 WHERE `entry` IN(167219,167290,167291,167182);
INSERT IGNORE INTO `creature_template_addon` (`entry`,`auras`) VALUES (167298,'305513');
UPDATE `creature_template_addon` SET `auras`=CONCAT_WS(' ',NULLIF(`auras`,''),'305513')
WHERE `entry`=167298 AND FIND_IN_SET('305513',REPLACE(COALESCE(`auras`,''),' ',','))=0;

-- Exact static anchors. The camp departure clone167290 is not the starter167219.
UPDATE `creature` SET `position_x`=257.2604064941406,`position_y`=-2337.651123046875,`position_z`=81.06317138671875,`orientation`=5.754884243011475
WHERE `id`=167219 AND `map`=2175 AND `PhaseId`=15353;
UPDATE `creature` SET `position_x`=392.46875,`position_y`=-2440.225830078125,`position_z`=125.4717788696289,`orientation`=4.147569179534912
WHERE `id`=167290 AND `map`=2175 AND `PhaseId`=15354;
UPDATE `creature` SET `position_x`=391.2118225097656,`position_y`=-2443.717041015625,`position_z`=125.18903350830078,`orientation`=0.8295288681983948
WHERE `id`=167291 AND `map`=2175 AND `PhaseId`=15354;

-- Intro phase stops when59943 is accepted, as captured. Preserve its59942 reward gate.
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15353,10424,0,0,47,0,59943,74,0,1,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15353 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=59943 AND `ConditionValue2`=74 AND `NegativeCondition`=1);
INSERT IGNORE INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(10424,15354,'Harpy Roost - Shuja and Bo at the entrance'),
(10424,15357,'Harpy Roost - Herbert before rescue'),
(10424,15358,'Harpy Roost - Herbert after rescue; local compatibility mapping');
-- Entrance phase is available before all three accepts, and after any objective completes.
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15354,10424,0,0,6,0,67,0,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15354 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=6 AND `ConditionTarget`=0 AND `ConditionValue1`=67 AND `ConditionValue2`=0 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15354,10424,0,0,47,0,59943,74,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15354 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=59943 AND `ConditionValue2`=74 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15354,10424,0,0,47,0,59944,1,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15354 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=59944 AND `ConditionValue2`=1 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15354,10424,0,1,6,0,67,0,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15354 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=1 AND `ConditionTypeOrReference`=6 AND `ConditionTarget`=0 AND `ConditionValue1`=67 AND `ConditionValue2`=0 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15354,10424,0,1,47,0,59943,74,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15354 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=1 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=59943 AND `ConditionValue2`=74 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15354,10424,0,1,47,0,59945,1,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15354 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=1 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=59945 AND `ConditionValue2`=1 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15354,10424,0,2,6,0,67,0,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15354 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=2 AND `ConditionTypeOrReference`=6 AND `ConditionTarget`=0 AND `ConditionValue1`=67 AND `ConditionValue2`=0 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15354,10424,0,2,47,0,59943,74,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15354 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=2 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=59943 AND `ConditionValue2`=74 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15354,10424,0,2,47,0,59946,1,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15354 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=2 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=59946 AND `ConditionValue2`=1 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15354,10424,0,3,6,0,67,0,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15354 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=3 AND `ConditionTypeOrReference`=6 AND `ConditionTarget`=0 AND `ConditionValue1`=67 AND `ConditionValue2`=0 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15354,10424,0,3,47,0,59944,66,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15354 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=3 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=59944 AND `ConditionValue2`=66 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15354,10424,0,4,6,0,67,0,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15354 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=4 AND `ConditionTypeOrReference`=6 AND `ConditionTarget`=0 AND `ConditionValue1`=67 AND `ConditionValue2`=0 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15354,10424,0,4,47,0,59945,66,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15354 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=4 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=59945 AND `ConditionValue2`=66 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15354,10424,0,5,6,0,67,0,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15354 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=5 AND `ConditionTypeOrReference`=6 AND `ConditionTarget`=0 AND `ConditionValue1`=67 AND `ConditionValue2`=0 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15354,10424,0,5,47,0,59946,66,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15354 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=5 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=59946 AND `ConditionValue2`=66 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15357,10424,0,0,6,0,67,0,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15357 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=6 AND `ConditionTarget`=0 AND `ConditionValue1`=67 AND `ConditionValue2`=0 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15357,10424,0,0,47,0,59944,66,0,1,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15357 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=59944 AND `ConditionValue2`=66 AND `NegativeCondition`=1);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15357,10424,0,0,47,0,59943,74,0,0,0,0,'','Harpy Roost Herbert stage - intro accepted, complete or rewarded'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15357 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=59943 AND `ConditionValue2`=74 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15358,10424,0,0,6,0,67,0,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15358 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=6 AND `ConditionTarget`=0 AND `ConditionValue1`=67 AND `ConditionValue2`=0 AND `NegativeCondition`=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15358,10424,0,0,47,0,59944,66,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15358 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=59944 AND `ConditionValue2`=66 AND `NegativeCondition`=0);
-- Phase15358 post-rescue binding is a server compatibility choice; capture adds no new phase at rescue.
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`MovementType`,`VerifiedBuild`)
SELECT @CGUID+2,167298,2175,10424,10528,'0',0,15357,0,-1,0,0,495.4114685058594,-2354.564208984375,163.1870574951172,4.638272285461426,120,0,0,0,71263
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `guid`=@CGUID+2)
 AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=167298 AND `map`=2175 AND `PhaseId`=15357);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`MovementType`,`VerifiedBuild`)
SELECT @CGUID+3,167182,2175,10424,10528,'0',0,15358,0,-1,0,0,393.23089599609375,-2442.885498046875,125.91737365722656,2.835231065750122,120,0,0,0,71263
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `guid`=@CGUID+3)
 AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=167182 AND `map`=2175 AND `PhaseId`=15358);

-- Captured native gossip menu25558, option52949 and BroadcastText195056.
-- npc_text identity is a local allocation only if the native text is not already indexed.
INSERT IGNORE INTO `npc_text` (`ID`,`Probability0`,`BroadcastTextID0`,`VerifiedBuild`) VALUES(@HNTEXT,1,195056,71263);
INSERT IGNORE INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES(25558,@HNTEXT,71263);
INSERT IGNORE INTO `creature_template_gossip` (`CreatureID`,`MenuID`,`VerifiedBuild`) VALUES(167298,25558,71263);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`GossipOptionID`,`OptionNpc`,`OptionText`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`VerifiedBuild`) VALUES
(25558,0,52949,0,'I will fight off the harpies. Can you use your magic to break free?',0,0,0,0,'',71263)
ON DUPLICATE KEY UPDATE `GossipOptionID`=VALUES(`GossipOptionID`);
INSERT INTO `gossip_menu_option_locale` (`MenuID`,`OptionID`,`Locale`,`OptionText`,`BoxText`) VALUES
(25558,0,'ruRU','Я буду отбиваться от гарпий. Можешь освободиться с помощью магии?','')
ON DUPLICATE KEY UPDATE `OptionText`=VALUES(`OptionText`),`BoxText`=VALUES(`BoxText`);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 15,25558,0,0,0,47,0,59944,8,0,0,0,0,'','Harpy Roost - Horde quest state'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=25558 AND `SourceEntry`=0 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=59944 AND `ConditionValue2`=8 AND `NegativeCondition`=0);
DELETE FROM `conversation_actors` WHERE `ConversationId` IN(14559,14560,14573,14572);
DELETE FROM `conversation_template` WHERE `Id` IN(14559,14560,14573,14572);
INSERT INTO `conversation_template` (`Id`,`FirstLineId`,`TextureKitId`,`Flags`,`ScriptName`,`VerifiedBuild`) VALUES
(14559,36478,0,0,'',71263),
(14560,36480,0,0,'',71263),
(14572,36484,0,0,'',71263),
(14573,36486,0,0,'',71263);
INSERT INTO `conversation_actors` (`ConversationId`,`ConversationActorId`,`ConversationActorGuid`,`Idx`,`CreatureId`,`CreatureDisplayInfoId`,`NoActorObject`,`ActivePlayerObject`,`VerifiedBuild`) VALUES
(14559,76392,0,0,0,0,0,0,71263),
(14559,76393,0,1,0,0,0,0,71263),
(14560,76393,0,0,0,0,0,0,71263),
(14560,76394,0,1,0,0,0,0,71263),
(14572,76401,0,0,167300,96318,0,0,71263),
(14572,76402,0,1,167301,96315,0,0,71263),
(14573,76401,0,0,167300,96318,0,0,71263),
(14573,76402,0,1,167301,96315,0,0,71263);
DELETE FROM `conversation_line_template` WHERE `Id` IN(36478,36479,36480,36481,36484,36485,36486,36487,36488);
INSERT INTO `conversation_line_template` (`Id`,`UiCameraID`,`ActorIdx`,`Flags`,`ChatType`,`VerifiedBuild`) VALUES
(36478,0,0,0,0,71263),
(36479,0,1,0,0,71263),
(36480,0,0,0,0,71263),
(36481,0,1,0,0,71263),
(36484,0,0,0,0,71263),
(36485,0,1,0,0,71263),
(36486,0,0,0,0,71263),
(36487,0,0,0,0,71263),
(36488,0,1,0,0,71263);

-- Restore five missing Horde totems at their captured native positions.
-- Preserve the existing350803 template lock/interaction data and team phase15355.
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`VerifiedBuild`)
SELECT @HOGUID+0,350803,2175,10424,10528,'0',0,15355,0,-1,430.5260314941406,-2487.46533203125,142.30130004882812,1.5873618125915527,src.`rotation0`,src.`rotation1`,src.`rotation2`,src.`rotation3`,src.`spawntimesecs`,src.`animprogress`,1,71263
FROM `gameobject` src WHERE src.`id`=327146 AND src.`map`=2175
 AND ABS(src.`position_x`-(430.5260314941406))<0.02 AND ABS(src.`position_y`-(-2487.46533203125))<0.02 AND ABS(src.`position_z`-(142.30130004882812))<0.02
 AND NOT EXISTS (SELECT 1 FROM `gameobject` existing WHERE existing.`guid`=@HOGUID+0)
 AND NOT EXISTS (SELECT 1 FROM `gameobject` existing WHERE existing.`id`=350803 AND existing.`map`=2175 AND ABS(existing.`position_x`-(430.5260314941406))<0.02 AND ABS(existing.`position_y`-(-2487.46533203125))<0.02 AND ABS(existing.`position_z`-(142.30130004882812))<0.02);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`VerifiedBuild`)
SELECT @HOGUID+1,350803,2175,10424,10528,'0',0,15355,0,-1,465.7204895019531,-2508.295166015625,147.41041564941406,3.1572179794311523,src.`rotation0`,src.`rotation1`,src.`rotation2`,src.`rotation3`,src.`spawntimesecs`,src.`animprogress`,1,71263
FROM `gameobject` src WHERE src.`id`=327146 AND src.`map`=2175
 AND ABS(src.`position_x`-(465.7204895019531))<0.02 AND ABS(src.`position_y`-(-2508.295166015625))<0.02 AND ABS(src.`position_z`-(147.41041564941406))<0.02
 AND NOT EXISTS (SELECT 1 FROM `gameobject` existing WHERE existing.`guid`=@HOGUID+1)
 AND NOT EXISTS (SELECT 1 FROM `gameobject` existing WHERE existing.`id`=350803 AND existing.`map`=2175 AND ABS(existing.`position_x`-(465.7204895019531))<0.02 AND ABS(existing.`position_y`-(-2508.295166015625))<0.02 AND ABS(existing.`position_z`-(147.41041564941406))<0.02);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`VerifiedBuild`)
SELECT @HOGUID+2,350803,2175,10424,10528,'0',0,15355,0,-1,502.0,-2589.651123046875,155.43301391601562,1.9406803846359253,src.`rotation0`,src.`rotation1`,src.`rotation2`,src.`rotation3`,src.`spawntimesecs`,src.`animprogress`,1,71263
FROM `gameobject` src WHERE src.`id`=327146 AND src.`map`=2175
 AND ABS(src.`position_x`-(502.0))<0.02 AND ABS(src.`position_y`-(-2589.651123046875))<0.02 AND ABS(src.`position_z`-(155.43301391601562))<0.02
 AND NOT EXISTS (SELECT 1 FROM `gameobject` existing WHERE existing.`guid`=@HOGUID+2)
 AND NOT EXISTS (SELECT 1 FROM `gameobject` existing WHERE existing.`id`=350803 AND existing.`map`=2175 AND ABS(existing.`position_x`-(502.0))<0.02 AND ABS(existing.`position_y`-(-2589.651123046875))<0.02 AND ABS(existing.`position_z`-(155.43301391601562))<0.02);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`VerifiedBuild`)
SELECT @HOGUID+3,350803,2175,10424,10528,'0',0,15355,0,-1,552.9340209960938,-2513.6650390625,154.2525177001953,3.795985698699951,src.`rotation0`,src.`rotation1`,src.`rotation2`,src.`rotation3`,src.`spawntimesecs`,src.`animprogress`,1,71263
FROM `gameobject` src WHERE src.`id`=327146 AND src.`map`=2175
 AND ABS(src.`position_x`-(552.9340209960938))<0.02 AND ABS(src.`position_y`-(-2513.6650390625))<0.02 AND ABS(src.`position_z`-(154.2525177001953))<0.02
 AND NOT EXISTS (SELECT 1 FROM `gameobject` existing WHERE existing.`guid`=@HOGUID+3)
 AND NOT EXISTS (SELECT 1 FROM `gameobject` existing WHERE existing.`id`=350803 AND existing.`map`=2175 AND ABS(existing.`position_x`-(552.9340209960938))<0.02 AND ABS(existing.`position_y`-(-2513.6650390625))<0.02 AND ABS(existing.`position_z`-(154.2525177001953))<0.02);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`VerifiedBuild`)
SELECT @HOGUID+4,350803,2175,10424,10528,'0',0,15355,0,-1,481.75,-2452.32470703125,152.03143310546875,0.1265053153038025,src.`rotation0`,src.`rotation1`,src.`rotation2`,src.`rotation3`,src.`spawntimesecs`,src.`animprogress`,1,71263
FROM `gameobject` src WHERE src.`id`=327146 AND src.`map`=2175
 AND ABS(src.`position_x`-(481.75))<0.02 AND ABS(src.`position_y`-(-2452.32470703125))<0.02 AND ABS(src.`position_z`-(152.03143310546875))<0.02
 AND NOT EXISTS (SELECT 1 FROM `gameobject` existing WHERE existing.`guid`=@HOGUID+4)
 AND NOT EXISTS (SELECT 1 FROM `gameobject` existing WHERE existing.`id`=350803 AND existing.`map`=2175 AND ABS(existing.`position_x`-(481.75))<0.02 AND ABS(existing.`position_y`-(-2452.32470703125))<0.02 AND ABS(existing.`position_z`-(152.03143310546875))<0.02);

-- Real tracking IDs1945358..1945362 are decoded from Horde QuestPOIUpdateResponse.
-- The completed-visual/state configuration mirrors existing Alliance totems.
-- This is native quest spawn tracking; no separate player counter table is added.
DROP TEMPORARY TABLE IF EXISTS `horde_harpy_tracking`;
CREATE TEMPORARY TABLE `horde_harpy_tracking` (`TrackingId` int unsigned NOT NULL,`SpawnId` bigint unsigned NOT NULL,PRIMARY KEY(`TrackingId`),UNIQUE KEY(`SpawnId`));
INSERT INTO `horde_harpy_tracking` SELECT 1945358,g.`guid` FROM `gameobject` g WHERE g.`id`=350803 AND g.`map`=2175 AND ABS(g.`position_x`-(430.5260314941406))<0.02 AND ABS(g.`position_y`-(-2487.46533203125))<0.02 AND ABS(g.`position_z`-(142.30130004882812))<0.02;
INSERT INTO `horde_harpy_tracking` SELECT 1945359,g.`guid` FROM `gameobject` g WHERE g.`id`=350803 AND g.`map`=2175 AND ABS(g.`position_x`-(465.7204895019531))<0.02 AND ABS(g.`position_y`-(-2508.295166015625))<0.02 AND ABS(g.`position_z`-(147.41041564941406))<0.02;
INSERT INTO `horde_harpy_tracking` SELECT 1945360,g.`guid` FROM `gameobject` g WHERE g.`id`=350803 AND g.`map`=2175 AND ABS(g.`position_x`-(502.0))<0.02 AND ABS(g.`position_y`-(-2589.651123046875))<0.02 AND ABS(g.`position_z`-(155.43301391601562))<0.02;
INSERT INTO `horde_harpy_tracking` SELECT 1945361,g.`guid` FROM `gameobject` g WHERE g.`id`=350803 AND g.`map`=2175 AND ABS(g.`position_x`-(552.9340209960938))<0.02 AND ABS(g.`position_y`-(-2513.6650390625))<0.02 AND ABS(g.`position_z`-(154.2525177001953))<0.02;
INSERT INTO `horde_harpy_tracking` SELECT 1945362,g.`guid` FROM `gameobject` g WHERE g.`id`=350803 AND g.`map`=2175 AND ABS(g.`position_x`-(481.75))<0.02 AND ABS(g.`position_y`-(-2452.32470703125))<0.02 AND ABS(g.`position_z`-(152.03143310546875))<0.02;
DELETE proposed FROM `horde_harpy_tracking` proposed
WHERE EXISTS(SELECT 1 FROM `spawn_tracking` existing WHERE existing.`SpawnType`=1 AND existing.`SpawnId`=proposed.`SpawnId` AND existing.`SpawnTrackingId`<>proposed.`TrackingId`)
 OR EXISTS(SELECT 1 FROM `spawn_tracking` existing WHERE existing.`SpawnTrackingId`=proposed.`TrackingId` AND (existing.`SpawnType`<>1 OR existing.`SpawnId`<>proposed.`SpawnId`));
INSERT IGNORE INTO `spawn_tracking_template` (`SpawnTrackingId`,`MapId`,`PhaseId`,`PhaseGroup`,`PhaseUseFlags`,`VerifiedBuild`)
SELECT `TrackingId`,2175,15355,0,0,71263 FROM `horde_harpy_tracking`;
INSERT IGNORE INTO `spawn_tracking_quest_objective` (`SpawnTrackingId`,`QuestObjectiveId`,`VerifiedBuild`)
SELECT `TrackingId`,397286,71263 FROM `horde_harpy_tracking`;
INSERT INTO `spawn_tracking` (`SpawnTrackingId`,`SpawnType`,`SpawnId`,`QuestObjectiveIds`)
SELECT `TrackingId`,1,`SpawnId`,'397286' FROM `horde_harpy_tracking`
ON DUPLICATE KEY UPDATE `QuestObjectiveIds`=VALUES(`QuestObjectiveIds`);
INSERT IGNORE INTO `spawn_tracking_state` (`SpawnType`,`SpawnId`,`State`,`Visible`)
SELECT 1,`SpawnId`,0,1 FROM `horde_harpy_tracking`;
INSERT IGNORE INTO `spawn_tracking_state` (`SpawnType`,`SpawnId`,`State`,`Visible`,`StateWorldEffects`)
SELECT 1,`SpawnId`,1,1,'2099' FROM `horde_harpy_tracking`;
INSERT IGNORE INTO `spawn_tracking_state` (`SpawnType`,`SpawnId`,`State`,`Visible`,`StateSpellVisualId`)
SELECT 1,`SpawnId`,2,1,95449 FROM `horde_harpy_tracking`;
DROP TEMPORARY TABLE `horde_harpy_tracking`;

-- Exact Horde ruRU query/reward texts for these four quests only.
-- Repair85679 is handled separately; no Alliance strings are copied or translated here.
INSERT INTO `quest_template_locale` (`ID`,`locale`,`LogTitle`,`LogDescription`,`QuestDescription`,`AreaDescription`,`PortraitGiverText`,`PortraitGiverName`,`PortraitTurnInText`,`PortraitTurnInName`,`QuestCompletionLog`,`VerifiedBuild`) VALUES
(59943,'ruRU','Ужасные гарпии','Встретьтесь с Бо у гнездовья гарпий.','Огры собираются принести остальных членов экспедиции в жертву, чтобы провести темный ритуал и подчинить Калесгоса, лидера синих драконов.\n\nПохоже, одного из выживших увели к холмам на севере отсюда. Бо отправился туда на разведку.\n\nПойдем посмотрим, что он выяснил.','','','','','','Встретьтесь с Бо у гнездовья гарпий.',71263),
(59944,'ruRU','Спасение Герберта Темного Взрыва','Остановите некромантический ритуал гарпий и освободите Герберта Темного Взрыва.','Гарпии собираются принести в жертву мага экспедиции, Отрекшегося по имени Герберт Темный Взрыв.\n\nГерберт... не отличается высокими принципами, но всегда радеет за Орду. Его магия поможет нам против огров.\n\nИдем.','','','','','','Встретьтесь с Гербертом Темным Взрывом у входа в гнездовье гарпий.',71263),
(59945,'ruRU','Смерть гарпиям!','Убейте $1oa |4гарпию и ее:гарпий и их:гарпий и их; союзников.','Гарпии с ограми заодно. Их прибывает все больше и больше – они собираются напасть на наш лагерь.\n\nНадо убить столько, сколько сможем, чтобы предотвратить нападение.\n\nМожет, они наконец усвоят, что не надо трогать Орду.','','','','','','',71263),
(59946,'ruRU','Уничтожение тотемов','Подожгите $1oa |4тотем:тотема:тотемов; гарпий.','Гарпии повсюду установили темные тотемы, которые подпитывают их силы.\n\nЧтобы лишить врага этой силы, нужно их все уничтожить.\n\nВозьми факел и сожги тотемы на своем пути. Мы получим большое преимущество, если ослабим гарпий еще перед битвой.','','Гарпии черпают силу в этих тотемах. Их нужно уничтожить!','Тотем гарпий','','','',71263)
ON DUPLICATE KEY UPDATE `LogTitle`=VALUES(`LogTitle`),`LogDescription`=VALUES(`LogDescription`),`QuestDescription`=VALUES(`QuestDescription`),`AreaDescription`=VALUES(`AreaDescription`),`PortraitGiverText`=VALUES(`PortraitGiverText`),`PortraitGiverName`=VALUES(`PortraitGiverName`),`PortraitTurnInText`=VALUES(`PortraitTurnInText`),`PortraitTurnInName`=VALUES(`PortraitTurnInName`),`QuestCompletionLog`=VALUES(`QuestCompletionLog`),`VerifiedBuild`=VALUES(`VerifiedBuild`);
INSERT INTO `quest_offer_reward_locale` (`ID`,`locale`,`RewardText`,`VerifiedBuild`) VALUES
(59943,'ruRU','Я нашел пропавшего члена экспедиции... но сейчас у нас есть проблемы поважнее.',71263),
(59944,'ruRU','Спасибо за спасение! Им позарез нужны жертвы, раз они решили использовать того, кто уже умер.\n\nЕсли какой-то ритуалист и вытянет из меня жизненную силу, это буду я!',71263),
(59945,'ruRU','Кажется, гарпии отступают к себе в гнездовье. Это даст нам время остановить огров.',71263),
(59946,'ruRU','Без своих тотемов гарпии ослабеют. Будем надеяться, теперь они научатся держаться от Орды подальше.',71263)
ON DUPLICATE KEY UPDATE `RewardText`=VALUES(`RewardText`),`VerifiedBuild`=VALUES(`VerifiedBuild`);

-- Captured Bloodbeak jumps: velocity50yd/s, parabolic height2m.
-- Native jump-charge effect317559 uses params365; landing triggers317561.
INSERT IGNORE INTO `jump_charge_params`
(`id`,`speed`,`treatSpeedAsMoveTimeSeconds`,`unlimitedSpeed`,`minHeight`,`maxHeight`,
`spellVisualId`,`progressCurveId`,`parabolicCurveId`,`triggerSpellId`)
VALUES (365,50,0,0,2,NULL,NULL,NULL,NULL,317561);

-- Re-evaluate the captured entrance/rescue phases when native objectives finish.
-- Alliance: rescue Meredy, cull harpies, burn totems.
-- Horde: rescue Herbert, cull harpies, burn totems.
-- Preserve any existing spell, conversation, event and zone-aura effects.
INSERT INTO `quest_objectives_completion_effect` (`ObjectiveID`, `UpdatePhaseShift`) VALUES
(389775, 1),
(389603, 1),
(389809, 1),
(397282, 1),
(397284, 1),
(397286, 1)
ON DUPLICATE KEY UPDATE `UpdatePhaseShift`=VALUES(`UpdatePhaseShift`);

-- Exact ruRU fields captured in Retail build71263.
-- Alliance327146: packet10636, SHA256 aa30110d7b20ee4eea97971349ae2016c46fd321503b54a5047ebde8e89f48ea.
-- Horde350803: packet11448, SHA256 46d3c3ca53809569b9f69b7e606a30d0017231019aac11adb55315b3cb7654c6.
-- Both fields are captured text, including cast-bar caption; no fallback translation.
INSERT INTO `gameobject_template_locale` (`entry`,`locale`,`name`,`castBarCaption`,`VerifiedBuild`) VALUES
(327146,'ruRU','Тотем гарпий','Поджигание',71263),
(350803,'ruRU','Тотем гарпий','Поджигание',71263)
ON DUPLICATE KEY UPDATE `name`=VALUES(`name`),`castBarCaption`=VALUES(`castBarCaption`),`VerifiedBuild`=VALUES(`VerifiedBuild`);

-- Native BroadcastText and object-sound bindings from Retail 71263.
-- Preserve the exact ruRU fallback and native English hotfix text.
-- SoundPlayType 1 uses the speaking NPC as both source and sound anchor.
-- Only the20 identified rows are replaced; other groups/locales are retained.
DELETE FROM `creature_text` WHERE (`CreatureID`,`GroupID`,`ID`) IN (
(152571,0,0),
(152571,0,1),
(152571,0,2),
(152571,0,3),
(152571,0,4),
(152571,1,0),
(152843,1,0),
(152843,1,1),
(153211,0,0),
(153211,1,0),
(155192,0,0),
(155192,1,0),
(155192,1,1),
(155192,1,2),
(156833,0,0),
(156986,0,0),
(156986,1,0),
(167290,0,0),
(167298,0,0),
(167298,1,0));
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundPlayType`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(152571,0,0,'I will savor your flesh!',12,0,100,0,0,150245,1,176089,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(152571,0,1,'Fresh meat!',12,0,100,0,0,150250,1,176094,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(152571,0,2,'You will sate my hunger!',12,0,100,0,0,150249,1,176093,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(152571,0,3,'We feast well tonight!',12,0,100,0,0,150248,1,176092,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(152571,0,4,'More for dinner!',12,0,100,0,0,150246,1,176090,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(152571,1,0,'Just... a nibble...',12,0,100,0,0,150254,1,176099,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(152843,1,0,'Just... a nibble...',12,0,100,0,0,150254,1,176099,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(152843,1,1,'You... would''ve been... delicious...',12,0,100,0,0,150255,1,176100,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(153211,0,0,'I''ll cast a spell tae get meself outta here. Keep the harpies off of me!',12,0,100,0,0,152953,1,177026,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(153211,1,0,'Hah! There! Come on, let''s get outta here while we can!',12,0,100,0,0,152954,1,177088,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(155192,0,0,'You will sate my hunger!',12,0,100,0,0,150249,1,176093,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(155192,1,0,'You... would''ve been... delicious...',12,0,100,0,0,150255,1,176100,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(155192,1,1,'Just... a nibble...',12,0,100,0,0,150254,1,176099,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(155192,1,2,'I only... wanted... a bite...',12,0,100,0,0,150252,1,176097,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(156833,0,0,'Kee-La and I will scout ahead. We''ll meet you to the north, just outside the harpy den.',12,0,100,0,0,153031,1,178840,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(156986,0,0,'Me gonna bring you to boss!',12,0,100,0,0,150270,1,178953,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(156986,1,0,'Boss... counting... on me...',12,0,100,0,0,150272,1,178954,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(167290,0,0,'I will join Bo farther north, where the harpies roost. Meet me there.',12,0,100,0,0,157157,1,196484,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(167298,0,0,'A shame I must break such a fascinating spell. Keep the harpies away from me!',12,0,100,0,0,157187,1,196511,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText'),
(167298,1,0,'I''m free! Hahaha! Ahem. Let''s make ourselves scarce, shall we?',12,0,100,0,0,157190,1,196516,0,'Harpy Roost - Retail 71263 object sound and native BroadcastText');
INSERT INTO `creature_text_locale` (`CreatureID`,`GroupID`,`ID`,`Locale`,`Text`) VALUES
(152571,0,0,'ruRU','Я полакомлюсь твоим мясом!'),
(152571,0,1,'ruRU','Свежее мясо!'),
(152571,0,2,'ruRU','Ты утолишь мой голод!'),
(152571,0,3,'ruRU','Ужин будет плотный!'),
(152571,0,4,'ruRU','А вот и ужин!'),
(152571,1,0,'ruRU','Мне бы... хоть кусочек...'),
(152843,1,0,'ruRU','Мне бы... хоть кусочек...'),
(152843,1,1,'ruRU','Так хотелось... попробовать...'),
(153211,0,0,'ruRU','Я освобожусь с помощью магии. Вы только гарпий отгоняйте!'),
(153211,1,0,'ruRU','Ха! Вот так! Идем, надо поскорее убираться отсюда!'),
(155192,0,0,'ruRU','Ты утолишь мой голод!'),
(155192,1,0,'ruRU','Так хотелось... попробовать...'),
(155192,1,1,'ruRU','Мне бы... хоть кусочек...'),
(155192,1,2,'ruRU','Мне бы... только... кусочек...'),
(156833,0,0,'ruRU','Мы с Кии-Ла пойдем вперед. Встретимся к северу отсюда у логова гарпий.'),
(156986,0,0,'ruRU','Притащу тебя к боссу!'),
(156986,1,0,'ruRU','Босс... рассчитывает... на меня...'),
(167290,0,0,'ruRU','Я отправлюсь к Бо, на север, где живут гарпии. Встретимся там.'),
(167298,0,0,'ruRU','Жаль прерывать такое интересное заклинание. Не подпускай ко мне гарпий!'),
(167298,1,0,'ruRU','Ха-ха-ха... Свобода! Кхм... Ну что, не пора ли нам удалиться?')
ON DUPLICATE KEY UPDATE `Text`=VALUES(`Text`);

-- Missing Horde static roles use proposed server GUIDs, not local deployment IDs.
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`PhaseId`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`StringId`,`VerifiedBuild`)
SELECT @CGUID+4,167219,2175,10424,10528,'0',15353,257.2604064941406,-2337.651123046875,81.06317138671875,5.754884243011475,120,'exiles_reach_harpy_intro_167219',71263
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `guid`=@CGUID+4)
 AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=167219 AND `map`=2175 AND `PhaseId`=15353);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`PhaseId`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`StringId`,`VerifiedBuild`)
SELECT @CGUID+5,167290,2175,10424,10528,'0',15354,392.46875,-2440.225830078125,125.4717788696289,4.147569179534912,120,'exiles_reach_harpy_mission_167290',71263
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `guid`=@CGUID+5)
 AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=167290 AND `map`=2175 AND `PhaseId`=15354);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`PhaseId`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`StringId`,`VerifiedBuild`)
SELECT @CGUID+6,167291,2175,10424,10528,'0',15354,391.2118225097656,-2443.717041015625,125.18903350830078,0.8295288681983948,120,'exiles_reach_harpy_mission_167291',71263
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `guid`=@CGUID+6)
 AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=167291 AND `map`=2175 AND `PhaseId`=15354);

-- Stable semantic roles let C++ find unique static actors without numeric GUIDs.
UPDATE `creature` SET `StringId`='exiles_reach_harpy_intro_156833' WHERE `id`=156833 AND `map`=2175 AND `PhaseId`=13809;
UPDATE `creature` SET `StringId`='exiles_reach_harpy_intro_156804' WHERE `id`=156804 AND `map`=2175 AND `PhaseId`=13809;
UPDATE `creature` SET `StringId`='exiles_reach_harpy_mission_156859' WHERE `id`=156859 AND `map`=2175 AND `PhaseId`=13811;
UPDATE `creature` SET `StringId`='exiles_reach_harpy_mission_156860' WHERE `id`=156860 AND `map`=2175 AND `PhaseId`=13811;
UPDATE `creature` SET `StringId`='exiles_reach_harpy_intro_167219' WHERE `id`=167219 AND `map`=2175 AND `PhaseId`=15353;
UPDATE `creature` SET `StringId`='exiles_reach_harpy_mission_167290' WHERE `id`=167290 AND `map`=2175 AND `PhaseId`=15354;
UPDATE `creature` SET `StringId`='exiles_reach_harpy_mission_167291' WHERE `id`=167291 AND `map`=2175 AND `PhaseId`=15354;

-- Resolve static conversation actor defaults through the same semantic roles.
UPDATE `conversation_actors` SET `ConversationActorGuid`=COALESCE((SELECT `guid` FROM `creature` WHERE `map`=2175 AND `StringId`='exiles_reach_harpy_mission_156860' ORDER BY `guid` LIMIT 1),0) WHERE `ConversationId`=12109 AND `ConversationActorId`=71470;
UPDATE `conversation_actors` SET `ConversationActorGuid`=COALESCE((SELECT `guid` FROM `creature` WHERE `map`=2175 AND `StringId`='exiles_reach_harpy_mission_156859' ORDER BY `guid` LIMIT 1),0) WHERE `ConversationId`=12109 AND `ConversationActorId`=71471;
UPDATE `conversation_actors` SET `ConversationActorGuid`=COALESCE((SELECT `guid` FROM `creature` WHERE `map`=2175 AND `StringId`='exiles_reach_harpy_mission_156859' ORDER BY `guid` LIMIT 1),0) WHERE `ConversationId`=12115 AND `ConversationActorId`=71478;
UPDATE `conversation_actors` SET `ConversationActorGuid`=COALESCE((SELECT `guid` FROM `creature` WHERE `map`=2175 AND `StringId`='exiles_reach_harpy_mission_156860' ORDER BY `guid` LIMIT 1),0) WHERE `ConversationId`=12115 AND `ConversationActorId`=71479;
UPDATE `conversation_actors` SET `ConversationActorGuid`=COALESCE((SELECT `guid` FROM `creature` WHERE `map`=2175 AND `StringId`='exiles_reach_harpy_mission_167291' ORDER BY `guid` LIMIT 1),0) WHERE `ConversationId`=14559 AND `ConversationActorId`=76392;
UPDATE `conversation_actors` SET `ConversationActorGuid`=COALESCE((SELECT `guid` FROM `creature` WHERE `map`=2175 AND `StringId`='exiles_reach_harpy_mission_167290' ORDER BY `guid` LIMIT 1),0) WHERE `ConversationId`=14559 AND `ConversationActorId`=76393;
UPDATE `conversation_actors` SET `ConversationActorGuid`=COALESCE((SELECT `guid` FROM `creature` WHERE `map`=2175 AND `StringId`='exiles_reach_harpy_mission_167290' ORDER BY `guid` LIMIT 1),0) WHERE `ConversationId`=14560 AND `ConversationActorId`=76393;
UPDATE `conversation_actors` SET `ConversationActorGuid`=COALESCE((SELECT `guid` FROM `creature` WHERE `map`=2175 AND `StringId`='exiles_reach_harpy_mission_167291' ORDER BY `guid` LIMIT 1),0) WHERE `ConversationId`=14560 AND `ConversationActorId`=76394;

-- Ordinary combat speech extends SmartAI instead of replacing its abilities.
-- Existing aggro/death TALK chance/timing is preserved; the native sound anchor
-- is the speaking NPC (TALK.useTalkTarget=1, SELF). Missing callbacks retain the
-- local playable50%harpy aggro/25%death and100%ogre proposals, not measured rates.
UPDATE `creature_template` SET `AIName`='SmartAI',`ScriptName`=''
WHERE `entry` IN (152571,152843,156986) AND `AIName` IN ('','SmartAI')
 AND `ScriptName` IN ('','npc_harpy_combat_speech');
UPDATE `smart_scripts` SET `action_param3`=1,`target_type`=1,
 `target_param1`=0,`target_param2`=0,`target_param3`=0,`target_param4`=0,
 `target_x`=0,`target_y`=0,`target_z`=0,`target_o`=0
WHERE `source_type`=0 AND `entryorguid` IN (152571,152843,156986)
 AND `action_type`=1 AND ((`event_type`=4 AND `action_param1`=0) OR (`event_type`=6 AND `action_param1`=1));

SET @SAIID := (SELECT COALESCE(MAX(`id`),-1)+1 FROM `smart_scripts` WHERE `entryorguid`=152571 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`event_type`,`event_chance`,`action_type`,`action_param1`,`action_param3`,`target_type`,`comment`)
SELECT 152571,0,@SAIID,4,50,1,0,1,1,'Harpy Roost - captured aggro speech; proposed callback chance'
WHERE EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=152571 AND `AIName`='SmartAI' AND `ScriptName`='')
 AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=152571 AND `source_type`=0 AND `event_type`=4 AND `action_type`=1 AND `action_param1`=0);

SET @SAIID := (SELECT COALESCE(MAX(`id`),-1)+1 FROM `smart_scripts` WHERE `entryorguid`=152571 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`event_type`,`event_chance`,`action_type`,`action_param1`,`action_param3`,`target_type`,`comment`)
SELECT 152571,0,@SAIID,6,25,1,1,1,1,'Harpy Roost - captured death speech; proposed callback chance'
WHERE EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=152571 AND `AIName`='SmartAI' AND `ScriptName`='')
 AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=152571 AND `source_type`=0 AND `event_type`=6 AND `action_type`=1 AND `action_param1`=1);

SET @SAIID := (SELECT COALESCE(MAX(`id`),-1)+1 FROM `smart_scripts` WHERE `entryorguid`=152843 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`event_type`,`event_chance`,`action_type`,`action_param1`,`action_param3`,`target_type`,`comment`)
SELECT 152843,0,@SAIID,6,25,1,1,1,1,'Harpy Roost - captured death speech; proposed callback chance'
WHERE EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=152843 AND `AIName`='SmartAI' AND `ScriptName`='')
 AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=152843 AND `source_type`=0 AND `event_type`=6 AND `action_type`=1 AND `action_param1`=1);

SET @SAIID := (SELECT COALESCE(MAX(`id`),-1)+1 FROM `smart_scripts` WHERE `entryorguid`=156986 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`event_type`,`event_chance`,`action_type`,`action_param1`,`action_param3`,`target_type`,`comment`)
SELECT 156986,0,@SAIID,4,100,1,0,1,1,'Harpy Roost - captured aggro speech; proposed callback chance'
WHERE EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=156986 AND `AIName`='SmartAI' AND `ScriptName`='')
 AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=156986 AND `source_type`=0 AND `event_type`=4 AND `action_type`=1 AND `action_param1`=0);

SET @SAIID := (SELECT COALESCE(MAX(`id`),-1)+1 FROM `smart_scripts` WHERE `entryorguid`=156986 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`event_type`,`event_chance`,`action_type`,`action_param1`,`action_param3`,`target_type`,`comment`)
SELECT 156986,0,@SAIID,6,100,1,1,1,1,'Harpy Roost - captured death speech; proposed callback chance'
WHERE EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=156986 AND `AIName`='SmartAI' AND `ScriptName`='')
 AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid`=156986 AND `source_type`=0 AND `event_type`=6 AND `action_type`=1 AND `action_param1`=1);

-- Message to Base (55882): Alliance group departure after Harpy Roost.
-- Requires the Harpy Roost implementation and its rescued Meredy phase13328.
-- Retail build71263, capture SHA2566607bf3419655f5e5e74f714c9be94bd67f73aa380a74ad30a95538efb953d45.

INSERT IGNORE INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (156859,55882,71263);
INSERT IGNORE INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (245394,55882,71263);

-- Require all three completed Harpy Roost quests on every existing OR branch.
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 19,0,55882,0,`g`.`ElseGroup`,47,0,55763,64,0,0,'Message to Base requires quest 55763 rewarded'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=19 AND `SourceGroup`=0 AND `SourceEntry`=55882 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=19 AND `SourceGroup`=0 AND `SourceEntry`=55882 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 19,0,55882,0,`g`.`ElseGroup`,47,0,55764,64,0,0,'Message to Base requires quest 55764 rewarded'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=19 AND `SourceGroup`=0 AND `SourceEntry`=55882 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=19 AND `SourceGroup`=0 AND `SourceEntry`=55882 AND `SourceId`=0)) AS `g`;
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 19,0,55882,0,`g`.`ElseGroup`,47,0,55881,64,0,0,'Message to Base requires quest 55881 rewarded'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=19 AND `SourceGroup`=0 AND `SourceEntry`=55882 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=19 AND `SourceGroup`=0 AND `SourceEntry`=55882 AND `SourceId`=0)) AS `g`;

-- The rescued Meredy has a role independent of its database-assigned GUID.
UPDATE `creature` SET `StringId`='exiles_reach_harpy_report_to_base_156882'
WHERE `id`=156882 AND `map`=2175 AND `PhaseId`=13328
 AND ABS(`position_x`-393.21875)<0.1 AND ABS(`position_y`+2442.9306640625)<0.1
 AND ABS(`position_z`-125.91344451904297)<0.1
 AND (`StringId` IS NULL OR `StringId` IN ('','exiles_reach_harpy_report_to_base_156882'));
UPDATE `creature_template` SET `ScriptName`='npc_harpy_departing_questgiver'
WHERE `entry`=156882 AND `AIName`='' AND `ScriptName` IN ('','npc_harpy_departing_questgiver');

-- Preserve the existing Alliance/rescue conditions. Hide the static original
-- after 55882 is taken; the C++ departure actors are private to their owner.
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`)
SELECT 26,13328,10424,0,`g`.`ElseGroup`,47,0,55882,1,0,0,'Rescued Meredy is visible only before Message to Base is taken'
FROM (SELECT DISTINCT `ElseGroup` FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=13328 AND `SourceEntry`=10424 AND `SourceId`=0
 UNION SELECT 0 WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=13328 AND `SourceEntry`=10424 AND `SourceId`=0)) AS `g`
WHERE EXISTS (SELECT 1 FROM `phase_area` WHERE `AreaId`=10424 AND `PhaseId`=13328) AND EXISTS (SELECT 1 FROM `creature` WHERE `id`=156882 AND `map`=2175 AND `PhaseId`=13328 AND `StringId`='exiles_reach_harpy_report_to_base_156882') AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `map`=2175 AND `PhaseId`=13328 AND `id`<>156882) AND NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `map`=2175 AND `PhaseId`=13328);

-- Group0 must be empty or already contain this same greeting; never replace
-- another dialogue group or choose an arbitrary free group behind the script.
INSERT INTO `creature_text`
(`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundPlayType`,`BroadcastTextId`,`TextRange`,`comment`)
SELECT 156859,0,0,'The captain will be thrilled! Let''s get back to camp and deliver the good news.',12,0,100,0,0,153036,0,178864,0,'Henry Garrick - Message to Base'
WHERE NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID`=156859 AND `GroupID`=0
 AND NOT (`ID`=0 AND `BroadcastTextId`=178864))
ON DUPLICATE KEY UPDATE `Text`=VALUES(`Text`),`Type`=VALUES(`Type`),`Language`=VALUES(`Language`),
 `Probability`=VALUES(`Probability`),`Emote`=VALUES(`Emote`),`Duration`=VALUES(`Duration`),
 `Sound`=VALUES(`Sound`),`SoundPlayType`=VALUES(`SoundPlayType`),`BroadcastTextId`=VALUES(`BroadcastTextId`),
 `TextRange`=VALUES(`TextRange`),`comment`=VALUES(`comment`);

-- Report at the Alliance camp after arrival, before turning in55882.
-- Capture#10777 creates Henry156887 and Captain245394;#10871 creates12117.
-- Runtime actor71491/index0=Henry, actor71490/index1=Captain; no spawn-GUID binding.
UPDATE `creature` SET `StringId`='exiles_reach_harpy_camp_henry_156887'
WHERE `id`=156887 AND `map`=2175 AND `PhaseId`=13318
 AND ABS(`position_x`-187.3802032470703)<0.1 AND ABS(`position_y`+2286.43408203125)<0.1
 AND ABS(`position_z`-81.80043029785156)<0.1
 AND (`StringId` IS NULL OR `StringId` IN ('','exiles_reach_harpy_camp_henry_156887'));
-- The native template/model exists, but its camp spawn and quest-giver flags
-- are missing in the target TDB. Captured CREATE#10777 has faction35/npcFlags2.
UPDATE `creature_template` SET `faction`=35 WHERE `entry`=245394 AND `faction`=0;
UPDATE `creature_template` SET `npcflag`=`npcflag`|2 WHERE `entry`=245394;
SET @CGUID := (SELECT COALESCE(MAX(`guid`),0)+1 FROM `creature`);
SET @CaptainAtReportCamp := EXISTS (SELECT 1 FROM `creature` WHERE `id`=245394 AND `map`=2175
 AND `PhaseId`=13832 AND ABS(`position_x`-179.73611450195312)<0.1
 AND ABS(`position_y`+2285.69970703125)<0.1 AND ABS(`position_z`-81.93175506591797)<0.1);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,
 `terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,
 `spawntimesecs`,`wander_distance`,`currentwaypoint`,`MovementType`,`StringId`,`VerifiedBuild`)
SELECT @CGUID,245394,2175,10424,0,'0',0,13832,0,-1,0,0,
 179.73611450195312,-2285.69970703125,81.93175506591797,0.9936105012893677,
 120,0,0,0,'exiles_reach_harpy_report_captain_245394',71263
WHERE NOT @CaptainAtReportCamp;
UPDATE `creature` SET `StringId`='exiles_reach_harpy_report_captain_245394'
WHERE `id`=245394 AND `map`=2175 AND `PhaseId`=13832
 AND ABS(`position_x`-179.73611450195312)<0.1 AND ABS(`position_y`+2285.69970703125)<0.1
 AND ABS(`position_z`-81.93175506591797)<0.1
 AND (`StringId` IS NULL OR `StringId` IN ('','exiles_reach_harpy_report_captain_245394'));
UPDATE `creature_template` SET `ScriptName`='npc_message_to_base_arrival'
WHERE `entry`=156887 AND `AIName`='' AND `ScriptName` IN ('','npc_message_to_base_arrival');
INSERT INTO `conversation_template` (`Id`,`FirstLineId`,`TextureKitId`,`Flags`,`ScriptName`,`VerifiedBuild`) VALUES
(12117,29528,0,0,'',71263)
ON DUPLICATE KEY UPDATE `FirstLineId`=VALUES(`FirstLineId`),`TextureKitId`=VALUES(`TextureKitId`),
 `Flags`=VALUES(`Flags`),`VerifiedBuild`=VALUES(`VerifiedBuild`);
INSERT INTO `conversation_line_template` (`Id`,`UiCameraID`,`ActorIdx`,`Flags`,`ChatType`,`VerifiedBuild`) VALUES
(29528,0,0,0,0,71263),(29529,0,1,0,0,71263)
ON DUPLICATE KEY UPDATE `UiCameraID`=VALUES(`UiCameraID`),`ActorIdx`=VALUES(`ActorIdx`),
 `Flags`=VALUES(`Flags`),`ChatType`=VALUES(`ChatType`),`VerifiedBuild`=VALUES(`VerifiedBuild`);

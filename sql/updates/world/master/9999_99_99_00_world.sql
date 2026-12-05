-- Who Lurks in the Pit: Alliance55639 and Horde59949 rescue/escape lifecycle.
-- Retail71263 captures; this update uses only the existing world/character schemas.
SET @CGUID := 11810000; -- 4 creatures; allocation to be confirmed against current TDB.
SET @OGUID := 11800100; -- 5 Horde cocoons; allocation to be confirmed against current TDB.
SET @SPAWNTRACKINGID := 11820000; -- 5 Horde server allocations at offsets5..9; existing Alliance tracking IDs are preserved.

-- Add only missing addon rows; preserve all existing prerequisite/settings fields.
INSERT IGNORE INTO `quest_template_addon` (`ID`) VALUES (55639),(59949);
UPDATE `quest_template_addon` SET `ScriptName`='quest_who_lurks_in_the_pit_alliance' WHERE `ID`=55639;
UPDATE `quest_template_addon` SET `ScriptName`='quest_who_lurks_in_the_pit_horde' WHERE `ID`=59949;

-- Westward Bound is rewarded before the captured pit quest accept in both factions.
-- Neither previous quest has a NextQuestID/RewardNextQuest link in this baseline.
-- Require the previous reward without replacing any existing nonzero prerequisite.
UPDATE `quest_template_addon` SET `PrevQuestID`=55965 WHERE `ID`=55639 AND `PrevQuestID`=0;
UPDATE `quest_template_addon` SET `PrevQuestID`=59948 WHERE `ID`=59949 AND `PrevQuestID`=0;

-- These four templates exist with no current AIName/ScriptName binding.
UPDATE `creature_template` SET `ScriptName`='npc_pit_rescued_expedition_member' WHERE `entry` IN (160964,167244);
UPDATE `creature_template` SET `ScriptName`='npc_pit_escape_druid' WHERE `entry` IN (156929,167254);

-- Native scene packages and flags already match the captures; bind only lifecycle.
UPDATE `scene_template` SET `ScriptName`='scene_pit_escape' WHERE `SceneId` IN (2379,2491);

-- Directly observed Alliance quest acceptance: Alaria at the pit approach.
INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`)
SELECT 156803,55639,71263
WHERE NOT EXISTS (SELECT 1 FROM `creature_queststarter` WHERE `id`=156803 AND `quest`=55639);

-- Direct Horde quest-details giver and turn-in are 167225 and 167212.
-- The existing 167212 -> 59949 ender row is preserved.
INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`)
SELECT 167225,59949,71263
WHERE NOT EXISTS (SELECT 1 FROM `creature_queststarter` WHERE `id`=167225 AND `quest`=59949);

-- Retail 71263 uses Captain Garrick 245394 for the Alliance pit turn-in.
-- Its existing model109008 matches all five complete captured CREATE snapshots.
-- Restore the captured questgiver bit; faction35 is the friendly faction.
UPDATE `creature_template` SET `faction`=35,`npcflag`=`npcflag`|2 WHERE `entry`=245394;
INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`)
SELECT 245394,55639,71263
WHERE NOT EXISTS (SELECT 1 FROM `creature_questender` WHERE `id`=245394 AND `quest`=55639);

-- Use the allocated creature range; preserve unrelated occupants on reapplication.
-- Phase13832 follows the existing post-pit crew phase (55639 complete/rewarded).
-- Area10529 and respawn defaults follow the adjacent camp actors.
-- Do not move the later-story Captain156941 in phase13840.
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`MovementType`,`VerifiedBuild`)
SELECT @CGUID,245394,2175,10424,10529,'0',0,13832,0,-1,0,0,179.73611450195312,-2285.69970703125,81.93175506591797,0.9936105012893677,120,0,0,0,71263
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `guid`=@CGUID)
  AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=245394 AND `map`=2175);

-- Escape spell-click data and ownership validation are bound below.

-- Captured NPC dialogue. Preserve every unrelated group and locale.
-- Freed-member English fallback is translated from captured ruRU; no native
-- enUS BroadcastText was identified. The ruRU locale below preserves the capture.
-- Druid lines use verified native BroadcastText178915 /196467 and English.
-- Probability100 gives equal dialogue-pool weights, not measured line frequencies.
DELETE FROM `creature_text` WHERE `GroupID`=0 AND ((`CreatureID` IN (160964,167244) AND `ID` IN (0,1,2,3)) OR (`CreatureID` IN (156929,167254) AND `ID`=0));
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundPlayType`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(156929,0,0,'You saved my life! Allow me to return the favor. Hop on!',12,0,100,0,0,0,0,178915,0,'Who Lurks in the Pit - captured dialogue'),
(160964,0,0,'Thank you! Ralia Dreamchaser tried to save us. She must be somewhere below.',12,0,100,0,0,0,0,0,0,'Who Lurks in the Pit - captured dialogue'),
(160964,0,1,'I thought I was done for! Please save Ralia Dreamchaser. She is down below.',12,0,100,0,0,0,0,0,0,'Who Lurks in the Pit - captured dialogue'),
(160964,0,2,'I will be afraid of spiders for the rest of my life. Have you managed to save Ralia Dreamchaser yet?',12,0,100,0,0,0,0,0,0,'Who Lurks in the Pit - captured dialogue'),
(160964,0,3,'Save Ralia Dreamchaser! She is somewhere deep in the cave.',12,0,100,0,0,0,0,0,0,'Who Lurks in the Pit - captured dialogue'),
(167244,0,0,'Thank you. Crenna Earth-Daughter is down in the depths. Save her!',12,0,100,0,0,0,0,0,0,'Who Lurks in the Pit - captured dialogue'),
(167244,0,1,'Find Crenna Earth-Daughter! She fought the monster down in this pit.',12,0,100,0,0,0,0,0,0,'Who Lurks in the Pit - captured dialogue'),
(167244,0,2,'I thought I was done for! Save Crenna Earth-Daughter. She is down below.',12,0,100,0,0,0,0,0,0,'Who Lurks in the Pit - captured dialogue'),
(167244,0,3,'I knew the Horde would not leave me to die. Crenna Earth-Daughter is being held captive down in the depths.',12,0,100,0,0,0,0,0,0,'Who Lurks in the Pit - captured dialogue'),
(167254,0,0,'Thank you, friend. I will bear us to safety. Hop on!',12,0,100,0,0,0,0,196467,0,'Who Lurks in the Pit - captured dialogue');

DELETE FROM `creature_text_locale` WHERE `Locale`='ruRU' AND `GroupID`=0 AND ((`CreatureID` IN (160964,167244) AND `ID` IN (0,1,2,3)) OR (`CreatureID` IN (156929,167254) AND `ID`=0));
INSERT INTO `creature_text_locale` (`CreatureID`,`GroupID`,`ID`,`Locale`,`Text`) VALUES
(156929,0,0,'ruRU','Я обязана тебе жизнью! Услуга за услугу. Залезай!'),
(160964,0,0,'ruRU','Благодарю тебя! Ралия Мечтательница пыталась спасти нас. Должно быть, она где-то внизу.'),
(160964,0,1,'ruRU','Я думал, что мне конец! Пожалуйста, спаси Ралию Мечтательницу. Она внизу.'),
(160964,0,2,'ruRU','Всю жизнь теперь буду бояться пауков. Тебе уже удалось спасти Ралию Мечтательницу?'),
(160964,0,3,'ruRU','Спаси Ралию Мечтательницу! Она где-то в глубине пещеры.'),
(167244,0,0,'ruRU','Спасибо. Там, в глубине, Кренна Дочь Земли. Спаси ее!'),
(167244,0,1,'ruRU','Найди Кренну Дочь Земли! Она сражалась с чудовищем в этой бездне.'),
(167244,0,2,'ruRU','Я думал, мне конец! Спаси Кренну Дочь Земли – она там, внизу.'),
(167244,0,3,'ruRU','Я знал, что Орда не бросит меня умирать. Кренна Дочь Земли в плену там, в глубине.'),
(167254,0,0,'ruRU','Спасибо тебе. Я унесу нас отсюда – запрыгивай!');

-- Native Horde phase activation is captured: after the escape,15341+15342
-- replace pre-pit15337. Per-NPC split follows the existing Alliance phase layout.
-- No later class-quest conditions are inferred.
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) SELECT 10424,15341,'Who Lurks in the Pit - Horde post-escape crew'
WHERE NOT EXISTS (SELECT 1 FROM `phase_area` WHERE `AreaId`=10424 AND `PhaseId`=15341);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15341,10424,0,0,47,0,59949,66,0,0,0,0,'','Horde post-pit phase if quest59949 is complete or rewarded'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15341 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=59949 AND `ConditionValue2`=66 AND `ConditionValue3`=0 AND `NegativeCondition`=0);

INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) SELECT 10424,15342,'Who Lurks in the Pit - Horde post-escape crew'
WHERE NOT EXISTS (SELECT 1 FROM `phase_area` WHERE `AreaId`=10424 AND `PhaseId`=15342);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
SELECT 26,15342,10424,0,0,47,0,59949,66,0,0,0,0,'','Horde post-pit phase if quest59949 is complete or rewarded'
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=15342 AND `SourceEntry`=10424 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=47 AND `ConditionTarget`=0 AND `ConditionValue1`=59949 AND `ConditionValue2`=66 AND `ConditionValue3`=0 AND `NegativeCondition`=0);

-- Captured final camp positions/models and later questgiver flag2; these
-- static counterparts remain after the private walking actors despawn or relog.
-- Allocations@CGUID+1..03 were checked free by root. Local area/respawn defaults.
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`MovementType`,`npcflag`,`VerifiedBuild`)
SELECT @CGUID+1,166575,2175,10424,10527,'0',0,15341,0,-1,0,0,183.74305725097656,-2288.057373046875,81.900390625,0.9052558541297913,120,0,0,0,2,71263
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `guid`=@CGUID+1) AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=166575 AND `map`=2175 AND `PhaseId`=15341 AND `PhaseGroup`=0 AND `phaseUseFlags`=0);

INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`MovementType`,`npcflag`,`VerifiedBuild`)
SELECT @CGUID+2,167258,2175,10424,10527,'0',0,15342,0,-1,0,0,184.97222900390625,-2292.1337890625,81.77088928222656,1.9029091596603394,120,0,0,0,2,71263
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `guid`=@CGUID+2) AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=167258 AND `map`=2175 AND `PhaseId`=15342 AND `PhaseGroup`=0 AND `phaseUseFlags`=0);

INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`MovementType`,`npcflag`,`VerifiedBuild`)
SELECT @CGUID+3,167259,2175,10424,10527,'0',0,15342,0,-1,0,0,182.12847900390625,-2291.24658203125,81.90361785888672,0.3536805808544159,120,0,0,0,2,71263
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `guid`=@CGUID+3) AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=167259 AND `map`=2175 AND `PhaseId`=15342 AND `PhaseGroup`=0 AND `phaseUseFlags`=0);

-- Reuse each actual camp original even when it predates this update with a
-- different GUID. An ambiguous role has no binding; never pick an arbitrary
-- duplicate or bind an unrelated occupant of the proposed allocation.
SET @PitCrennaGUID := (SELECT IF(COUNT(*)=1,MIN(`guid`),0) FROM `creature` WHERE `id`=166575 AND `map`=2175 AND `PhaseId`=15341 AND `PhaseGroup`=0 AND `phaseUseFlags`=0);
SET @PitLanaGUID := (SELECT IF(COUNT(*)=1,MIN(`guid`),0) FROM `creature` WHERE `id`=167258 AND `map`=2175 AND `PhaseId`=15342 AND `PhaseGroup`=0 AND `phaseUseFlags`=0);
SET @PitWonsaGUID := (SELECT IF(COUNT(*)=1,MIN(`guid`),0) FROM `creature` WHERE `id`=167259 AND `map`=2175 AND `PhaseId`=15342 AND `PhaseGroup`=0 AND `phaseUseFlags`=0);

-- Captured conversation layouts. All six values payloads and enclosing packets
-- were fully consumed. TextureKit0 is the default (not a wire field).
-- World-actor spawn IDs are server bindings; C++ overrides them with owner-only
-- actor GUIDs before Start(). No captured network/player GUID is stored.
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (12120,12121,12124,14538,14540,14557);
DELETE FROM `conversation_template` WHERE `Id` IN (12120,12121,12124,14538,14540,14557);
INSERT INTO `conversation_template` (`Id`,`FirstLineId`,`TextureKitId`,`Flags`,`ScriptName`,`VerifiedBuild`) VALUES
(12120,29541,0,0,'',71263),
(12121,29542,0,0,'',71263),
(12124,31306,0,0,'',71263),
(14538,36427,0,0,'',71263),
(14540,36431,0,0,'',71263),
(14557,36471,0,0,'',71263);

INSERT INTO `conversation_actors` (`ConversationId`,`ConversationActorId`,`ConversationActorGuid`,`Idx`,`CreatureId`,`CreatureDisplayInfoId`,`NoActorObject`,`ActivePlayerObject`,`VerifiedBuild`) VALUES
(12120,53609,0,0,156902,91010,0,0,71263),
(12120,53609,0,1,156900,92803,0,0,71263),
(12121,71500,1051890,0,0,0,0,0,71263),
(12121,71501,1051889,1,0,0,0,0,71263),
(12124,0,0,0,0,0,0,1,71263),
(12124,73029,1051891,1,0,0,0,0,71263),
(12124,71505,1051893,2,0,0,0,0,71263),
(12124,71504,1051892,3,0,0,0,0,71263),
(14538,76370,8000057,0,0,0,0,0,71263),
(14538,76371,8000058,1,0,0,0,0,71263),
(14540,53609,0,0,167674,96317,0,0,71263),
(14540,53609,0,1,156900,92803,0,0,71263),
(14557,0,0,0,0,0,0,1,71263);
INSERT INTO `conversation_actors` (`ConversationId`,`ConversationActorId`,`ConversationActorGuid`,`Idx`,`CreatureId`,`CreatureDisplayInfoId`,`NoActorObject`,`ActivePlayerObject`,`VerifiedBuild`)
SELECT 14557,76387,@PitCrennaGUID,1,0,0,0,0,71263 WHERE @PitCrennaGUID<>0
UNION ALL SELECT 14557,76389,@PitWonsaGUID,2,0,0,0,0,71263 WHERE @PitWonsaGUID<>0
UNION ALL SELECT 14557,76388,@PitLanaGUID,3,0,0,0,0,71263 WHERE @PitLanaGUID<>0;

DELETE FROM `conversation_line_template` WHERE `Id` IN (29541,29542,29543,29548,29549,31306,31307,31308,31309,31517,36427,36428,36431,36432,36471,36472,36473,36474,36475);
INSERT INTO `conversation_line_template` (`Id`,`UiCameraID`,`ActorIdx`,`Flags`,`ChatType`,`VerifiedBuild`) VALUES
(29541,101,0,0,0,71263),
(29542,0,0,0,0,71263),
(29543,0,1,0,0,71263),
(29548,0,2,0,0,71263),
(29549,0,3,0,0,71263),
(31306,0,0,0,0,71263),
(31307,0,1,0,0,71263),
(31308,0,2,0,0,71263),
(31309,0,3,0,0,71263),
(31517,131,1,0,0,71263),
(36427,0,0,0,0,71263),
(36428,0,1,0,0,71263),
(36431,129,0,0,0,71263),
(36432,131,1,0,0,71263),
(36471,0,0,0,0,71263),
(36472,0,1,0,0,71263),
(36473,0,2,0,0,71263),
(36474,0,3,0,0,71263),
(36475,0,2,0,0,71263);

-- Native ConversationLine DB2 already has all19 line IDs, broadcast IDs,
-- NextConversationLineID links and AdditionalDuration. Do not insert hotfix rows.

-- Retail 71263 cocoon interaction: flags0x40000, display91251, Lock3196 -> Spell321523.
-- Remove the stale IN_USE bit; retain every other addon flag.
UPDATE `gameobject_template` SET `displayId`=91251 WHERE `entry` IN (339568,350796);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`,`flags`) VALUES (339568,262144),(350796,262144);
UPDATE `gameobject_template_addon` SET `flags`=(`flags`&~1)|262144 WHERE `entry` IN (339568,350796);

-- READY is the fresh-spawn state for a closed Goober (startOpen=0).
UPDATE `gameobject` SET `state`=1 WHERE `map`=2175 AND `id` IN (339568,350796) AND `state`=0;

-- Alliance cocoons already have native per-quest spawn tracking in phase0.
-- Preserve that phase: changing it would invalidate their tracking templates.
-- Horde cocoons below use the captured pre-pit Horde phase15337.

-- All five Horde positions/orientations match the existing Alliance spawn data
-- in the complete Horde capture2155. Preserve their existing tilt rotations.
-- Allocations@OGUID..104 were checked unused; preserve unrelated occupants.
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`VerifiedBuild`)
SELECT @OGUID+src.`guid`-8000022,350796,src.`map`,src.`zoneId`,src.`areaId`,src.`spawnDifficulties`,0,15337,0,src.`terrainSwapMap`,src.`position_x`,src.`position_y`,src.`position_z`,src.`orientation`,src.`rotation0`,src.`rotation1`,src.`rotation2`,src.`rotation3`,src.`spawntimesecs`,src.`animprogress`,1,71263
FROM `gameobject` src
WHERE src.`map`=2175 AND src.`id`=339568 AND src.`guid` BETWEEN 8000022 AND 8000026
 AND NOT EXISTS (SELECT 1 FROM `gameobject` existing WHERE existing.`guid`=@OGUID+src.`guid`-8000022)
 AND NOT EXISTS (SELECT 1 FROM `gameobject` existing WHERE existing.`map`=2175 AND existing.`id`=350796 AND ABS(existing.`position_x`-src.`position_x`)<0.01 AND ABS(existing.`position_y`-src.`position_y`)<0.01 AND ABS(existing.`position_z`-src.`position_z`)<0.01);

-- Native tracked once-per-player/quest-attempt cocoon gate, before native GOOBER Use.
-- Native lock, GO credit, 313324/325524 summon and group visibility stay intact.
UPDATE `gameobject_template`
SET `ScriptName`='go_pit_once_per_attempt_cocoon'
WHERE `entry` IN (339568,350796)
  AND `ScriptName` IN ('','go_pit_once_per_attempt_cocoon');

-- Pit interaction: interaction wiring and captured Hrun speech.
-- Freed-member model pools already match every captured DisplayID; keep them.

-- Shared AI supports trapped and escaped druids. Only escaped forms are clickable.
UPDATE `creature_template` SET `ScriptName`='npc_pit_escape_druid' WHERE `entry` IN (156902,167250,156929,167254);
UPDATE `creature_template` SET `faction`=35 WHERE `entry` IN (156902,156929) AND `faction`=0;
UPDATE `creature_template` SET `npcflag`=`npcflag`|16777216 WHERE `entry` IN (156929,167254);

-- Client visibility requires real spell-click data. Cast as/on the clicker;
-- spell_pit_escape validates ownership/quest/progress before the native scene.
DELETE FROM `npc_spellclick_spells` WHERE (`npc_entry`=156929 AND `spell_id`=312463) OR (`npc_entry`=167254 AND `spell_id`=325531);
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES
(156929,312463,3,0),
(167254,325531,3,0);
DELETE FROM `spell_script_names` WHERE `spell_id` IN (312463,325531) AND `ScriptName`='spell_pit_escape';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(312463,'spell_pit_escape'),
(325531,'spell_pit_escape');

-- Hrun's combat AI calls group0 on player engagement and group1 at the start
-- of captured Last Sacrifice322352. Group1 is NOT a JustDied line.
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_pit_hrunthe_exiled' WHERE `entry`=156900;
DELETE FROM `creature_text` WHERE `CreatureID`=156900 AND `GroupID` IN (0,1) AND `ID`=0;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundPlayType`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(156900,0,0,'You will be kindling for the flame!',12,0,100,0,0,152997,0,172629,0,'Hrun - player engagement - captured Retail71263'),
(156900,1,0,'If... I die... so... do you!',12,0,100,0,0,152998,0,183958,0,'Hrun - Last Sacrifice322352 start - captured Retail71263');
DELETE FROM `creature_text_locale` WHERE `CreatureID`=156900 AND `GroupID` IN (0,1) AND `ID`=0 AND `Locale`='ruRU';
INSERT INTO `creature_text_locale` (`CreatureID`,`GroupID`,`ID`,`Locale`,`Text`) VALUES
(156900,0,0,'ruRU','Пойдешь на растопку!'),
(156900,1,0,'ruRU','Умру я... умрете... и вы!');

-- The native summon retains the exact interacted cocoon destination.
DELETE FROM `spell_script_names`
WHERE `spell_id` IN (313324,325524) AND `ScriptName`='spell_pit_freed_member_destination';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(313324,'spell_pit_freed_member_destination'),
(325524,'spell_pit_freed_member_destination');

-- Deterministic captured rescue lines for both factions.
-- Group 0 is preserved for unrelated callers. Each new group has exactly one
-- existing captured text and all existing locale translations for that text.
DELETE FROM `creature_text_locale`
WHERE `CreatureID` IN (160964,167244) AND `GroupID` BETWEEN 1 AND 4 AND `ID`=0;
DELETE FROM `creature_text`
WHERE `CreatureID` IN (160964,167244) AND `GroupID` BETWEEN 1 AND 4 AND `ID`=0;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundPlayType`,`BroadcastTextId`,`TextRange`,`comment`)
SELECT `CreatureID`,`ID`+1,0,`Text`,`Type`,`Language`,100,`Emote`,`Duration`,`Sound`,`SoundPlayType`,`BroadcastTextId`,`TextRange`,
       'Who Lurks in the Pit - one captured line per rescue speech group'
FROM `creature_text` WHERE `CreatureID` IN (160964,167244) AND `GroupID`=0 AND `ID` BETWEEN 0 AND 3;
INSERT INTO `creature_text_locale` (`CreatureID`,`GroupID`,`ID`,`Locale`,`Text`)
SELECT `CreatureID`,`ID`+1,0,`Locale`,`Text`
FROM `creature_text_locale` WHERE `CreatureID` IN (160964,167244) AND `GroupID`=0 AND `ID` BETWEEN 0 AND 3;

-- The Alliance "I thought I was done for" line has a feminine ruRU variant.
DELETE FROM `creature_text_locale` WHERE `CreatureID`=160964 AND `GroupID`=5 AND `ID`=0;
DELETE FROM `creature_text` WHERE `CreatureID`=160964 AND `GroupID`=5 AND `ID`=0;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundPlayType`,`BroadcastTextId`,`TextRange`,`comment`)
SELECT `CreatureID`,5,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundPlayType`,`BroadcastTextId`,`TextRange`,
       'Who Lurks in the Pit - feminine rescue line'
FROM `creature_text` WHERE `CreatureID`=160964 AND `GroupID`=2 AND `ID`=0;
INSERT INTO `creature_text_locale` (`CreatureID`,`GroupID`,`ID`,`Locale`,`Text`)
SELECT `CreatureID`,5,`ID`,`Locale`,CASE WHEN `Locale`='ruRU' THEN REPLACE(`Text`,'Я думал,','Я думала,') ELSE `Text` END
FROM `creature_text_locale` WHERE `CreatureID`=160964 AND `GroupID`=2 AND `ID`=0;

-- Background ambience is transient. Restoring its scene aura during login
-- queues a scene before the character is ready; native area/quest casts stay.
INSERT INTO `spell_custom_attr` (`entry`,`attributes`) VALUES (312605,16777216)
ON DUPLICATE KEY UPDATE `attributes`=`attributes`|16777216;
DELETE FROM `spell_script_names`
WHERE `spell_id`=312605 AND `ScriptName`='spell_pit_ambience_login_guard';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(312605,'spell_pit_ambience_login_guard');

-- Reuse Alliance's native quest spawn tracking and mirror it for Horde.
-- Only missing Horde assignments receive server IDs; existing identifiers,
-- templates, quest links, and visibility/animation/world-effect states remain.
DROP TEMPORARY TABLE IF EXISTS `pit_cocoon_tracking`;
CREATE TEMPORARY TABLE `pit_cocoon_tracking` (
    `TrackingId` int unsigned NOT NULL,
    `SpawnId` bigint unsigned NOT NULL,
    `SourceSpawnId` bigint unsigned NOT NULL,
    `ObjectiveId` int unsigned NOT NULL,
    `MapId` smallint unsigned NOT NULL,
    `PhaseId` int NOT NULL,
    `PhaseGroup` int NOT NULL,
    `PhaseUseFlags` tinyint unsigned NOT NULL,
    PRIMARY KEY (`TrackingId`), UNIQUE KEY (`SpawnId`)
);
INSERT INTO `pit_cocoon_tracking`
SELECT COALESCE(existing.`SpawnTrackingId`,@SPAWNTRACKINGID+g.`guid`-8000022),
    g.`guid`,g.`guid`,391939,g.`map`,g.`PhaseId`,g.`PhaseGroup`,g.`phaseUseFlags`
FROM `gameobject` g
LEFT JOIN `spawn_tracking` existing ON existing.`SpawnType`=1 AND existing.`SpawnId`=g.`guid`
WHERE g.`map`=2175 AND g.`id`=339568 AND g.`guid` BETWEEN 8000022 AND 8000026
UNION ALL
SELECT COALESCE(existing.`SpawnTrackingId`,@SPAWNTRACKINGID+5+src.`guid`-8000022),
    g.`guid`,src.`guid`,397290,g.`map`,g.`PhaseId`,g.`PhaseGroup`,g.`phaseUseFlags`
FROM `gameobject` g
INNER JOIN `gameobject` src ON src.`map`=g.`map` AND src.`id`=339568
    AND ABS(g.`position_x`-src.`position_x`)<0.01
    AND ABS(g.`position_y`-src.`position_y`)<0.01
    AND ABS(g.`position_z`-src.`position_z`)<0.01
LEFT JOIN `spawn_tracking` existing ON existing.`SpawnType`=1 AND existing.`SpawnId`=g.`guid`
WHERE g.`map`=2175 AND g.`id`=350796 AND src.`guid` BETWEEN 8000022 AND 8000026;

DELETE proposed FROM `pit_cocoon_tracking` proposed
WHERE EXISTS (SELECT 1 FROM `spawn_tracking` existing
    WHERE existing.`SpawnType`=1 AND existing.`SpawnId`=proposed.`SpawnId`
        AND existing.`SpawnTrackingId`<>proposed.`TrackingId`)
    OR (EXISTS (SELECT 1 FROM `spawn_tracking_template` existing
            WHERE existing.`SpawnTrackingId`=proposed.`TrackingId`)
        AND NOT EXISTS (SELECT 1 FROM `spawn_tracking` existing
            WHERE existing.`SpawnTrackingId`=proposed.`TrackingId`
                AND existing.`SpawnType`=1 AND existing.`SpawnId`=proposed.`SpawnId`));

INSERT IGNORE INTO `spawn_tracking_template`
    (`SpawnTrackingId`,`MapId`,`PhaseId`,`PhaseGroup`,`PhaseUseFlags`,`VerifiedBuild`)
SELECT `TrackingId`,`MapId`,`PhaseId`,`PhaseGroup`,`PhaseUseFlags`,0
FROM `pit_cocoon_tracking`;

INSERT IGNORE INTO `spawn_tracking_quest_objective` (`SpawnTrackingId`,`QuestObjectiveId`,`VerifiedBuild`)
SELECT `TrackingId`,`ObjectiveId`,0 FROM `pit_cocoon_tracking`;

INSERT IGNORE INTO `spawn_tracking` (`SpawnTrackingId`,`SpawnType`,`SpawnId`,`QuestObjectiveIds`)
SELECT `TrackingId`,1,`SpawnId`,CAST(`ObjectiveId` AS CHAR) FROM `pit_cocoon_tracking`;

-- Preserve all Alliance states. New Horde spawns copy the corresponding native
-- None/Active/Complete states, including the active effect and completion kit.
INSERT IGNORE INTO `spawn_tracking_state`
    (`SpawnType`,`SpawnId`,`State`,`Visible`,`StateSpellVisualId`,`StateAnimId`,`StateAnimKitId`,`StateWorldEffects`)
SELECT 1,proposed.`SpawnId`,source.`State`,source.`Visible`,source.`StateSpellVisualId`,
    source.`StateAnimId`,source.`StateAnimKitId`,source.`StateWorldEffects`
FROM `pit_cocoon_tracking` proposed
INNER JOIN `spawn_tracking_state` source
    ON source.`SpawnType`=1 AND source.`SpawnId`=proposed.`SourceSpawnId`
WHERE proposed.`SpawnId`<>proposed.`SourceSpawnId`;
DROP TEMPORARY TABLE `pit_cocoon_tracking`;

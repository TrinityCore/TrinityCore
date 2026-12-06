-- PR32185: freed-member gestures, NPC-sex-specific wording and current Thrall completion label

-- Packet/native references and explicit policy are in manifest.json.

-- Fill only absent/empty data or exact known prior values. Preserve unrelated rows and custom text/probabilities.

-- Readable UTF-8 literals preserve bytes; explicit binary collation avoids session/table collation differences.

START TRANSACTION;

UPDATE `creature_text` SET `Emote`=4
WHERE `CreatureID`=160964 AND `GroupID`=1 AND `ID`=0 AND `Emote`=0 AND `BroadcastTextId`=0
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=160964 AND BINARY `ScriptName`=BINARY (_utf8mb4'npc_pit_rescued_expedition_member' COLLATE utf8mb4_bin))
  AND (BINARY `Text`=_utf8mb4'Благодарю тебя! Ралия Мечтательница пыталась спасти нас. Должно быть, она где-то внизу.' COLLATE utf8mb4_bin OR EXISTS (SELECT 1 FROM `creature_text_locale` WHERE `CreatureID`=160964 AND `GroupID`=1 AND `ID`=0 AND BINARY `Locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND BINARY `Text`=BINARY (_utf8mb4'Благодарю тебя! Ралия Мечтательница пыталась спасти нас. Должно быть, она где-то внизу.' COLLATE utf8mb4_bin)));

UPDATE `creature_text` SET `Emote`=66
WHERE `CreatureID`=160964 AND `GroupID`=2 AND `ID`=0 AND `Emote`=0 AND `BroadcastTextId`=0
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=160964 AND BINARY `ScriptName`=BINARY (_utf8mb4'npc_pit_rescued_expedition_member' COLLATE utf8mb4_bin))
  AND (BINARY `Text`=_utf8mb4'Я думал, что мне конец! Пожалуйста, спаси Ралию Мечтательницу. Она внизу.' COLLATE utf8mb4_bin OR EXISTS (SELECT 1 FROM `creature_text_locale` WHERE `CreatureID`=160964 AND `GroupID`=2 AND `ID`=0 AND BINARY `Locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND BINARY `Text`=BINARY (_utf8mb4'Я думал, что мне конец! Пожалуйста, спаси Ралию Мечтательницу. Она внизу.' COLLATE utf8mb4_bin)));

UPDATE `creature_text` SET `Emote`=3
WHERE `CreatureID`=160964 AND `GroupID`=3 AND `ID`=0 AND `Emote`=0 AND `BroadcastTextId`=0
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=160964 AND BINARY `ScriptName`=BINARY (_utf8mb4'npc_pit_rescued_expedition_member' COLLATE utf8mb4_bin))
  AND (BINARY `Text`=_utf8mb4'Всю жизнь теперь буду бояться пауков. Тебе уже удалось спасти Ралию Мечтательницу?' COLLATE utf8mb4_bin OR EXISTS (SELECT 1 FROM `creature_text_locale` WHERE `CreatureID`=160964 AND `GroupID`=3 AND `ID`=0 AND BINARY `Locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND BINARY `Text`=BINARY (_utf8mb4'Всю жизнь теперь буду бояться пауков. Тебе уже удалось спасти Ралию Мечтательницу?' COLLATE utf8mb4_bin)));

UPDATE `creature_text` SET `Emote`=5
WHERE `CreatureID`=160964 AND `GroupID`=4 AND `ID`=0 AND `Emote`=0 AND `BroadcastTextId`=0
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=160964 AND BINARY `ScriptName`=BINARY (_utf8mb4'npc_pit_rescued_expedition_member' COLLATE utf8mb4_bin))
  AND (BINARY `Text`=_utf8mb4'Спаси Ралию Мечтательницу! Она где-то в глубине пещеры.' COLLATE utf8mb4_bin OR EXISTS (SELECT 1 FROM `creature_text_locale` WHERE `CreatureID`=160964 AND `GroupID`=4 AND `ID`=0 AND BINARY `Locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND BINARY `Text`=BINARY (_utf8mb4'Спаси Ралию Мечтательницу! Она где-то в глубине пещеры.' COLLATE utf8mb4_bin)));

UPDATE `creature_text` SET `Emote`=4
WHERE `CreatureID`=167244 AND `GroupID`=1 AND `ID`=0 AND `Emote`=0 AND `BroadcastTextId`=0
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=167244 AND BINARY `ScriptName`=BINARY (_utf8mb4'npc_pit_rescued_expedition_member' COLLATE utf8mb4_bin))
  AND (BINARY `Text`=_utf8mb4'Спасибо. Там, в глубине, Кренна Дочь Земли. Спаси ее!' COLLATE utf8mb4_bin OR EXISTS (SELECT 1 FROM `creature_text_locale` WHERE `CreatureID`=167244 AND `GroupID`=1 AND `ID`=0 AND BINARY `Locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND BINARY `Text`=BINARY (_utf8mb4'Спасибо. Там, в глубине, Кренна Дочь Земли. Спаси ее!' COLLATE utf8mb4_bin)));

UPDATE `creature_text` SET `Emote`=4
WHERE `CreatureID`=167244 AND `GroupID`=2 AND `ID`=0 AND `Emote`=0 AND `BroadcastTextId`=0
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=167244 AND BINARY `ScriptName`=BINARY (_utf8mb4'npc_pit_rescued_expedition_member' COLLATE utf8mb4_bin))
  AND (BINARY `Text`=_utf8mb4'Найди Кренну Дочь Земли! Она сражалась с чудовищем в этой бездне.' COLLATE utf8mb4_bin OR EXISTS (SELECT 1 FROM `creature_text_locale` WHERE `CreatureID`=167244 AND `GroupID`=2 AND `ID`=0 AND BINARY `Locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND BINARY `Text`=BINARY (_utf8mb4'Найди Кренну Дочь Земли! Она сражалась с чудовищем в этой бездне.' COLLATE utf8mb4_bin)));

UPDATE `creature_text` SET `Emote`=4
WHERE `CreatureID`=167244 AND `GroupID`=3 AND `ID`=0 AND `Emote`=0 AND `BroadcastTextId`=0
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=167244 AND BINARY `ScriptName`=BINARY (_utf8mb4'npc_pit_rescued_expedition_member' COLLATE utf8mb4_bin))
  AND (BINARY `Text`=_utf8mb4'Я думал, мне конец! Спаси Кренну Дочь Земли – она там, внизу.' COLLATE utf8mb4_bin OR EXISTS (SELECT 1 FROM `creature_text_locale` WHERE `CreatureID`=167244 AND `GroupID`=3 AND `ID`=0 AND BINARY `Locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND BINARY `Text`=BINARY (_utf8mb4'Я думал, мне конец! Спаси Кренну Дочь Земли – она там, внизу.' COLLATE utf8mb4_bin)));

UPDATE `creature_text` SET `Emote`=4
WHERE `CreatureID`=167244 AND `GroupID`=4 AND `ID`=0 AND `Emote`=0 AND `BroadcastTextId`=0
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=167244 AND BINARY `ScriptName`=BINARY (_utf8mb4'npc_pit_rescued_expedition_member' COLLATE utf8mb4_bin))
  AND (BINARY `Text`=_utf8mb4'Я знал, что Орда не бросит меня умирать. Кренна Дочь Земли в плену там, в глубине.' COLLATE utf8mb4_bin OR EXISTS (SELECT 1 FROM `creature_text_locale` WHERE `CreatureID`=167244 AND `GroupID`=4 AND `ID`=0 AND BINARY `Locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND BINARY `Text`=BINARY (_utf8mb4'Я знал, что Орда не бросит меня умирать. Кренна Дочь Земли в плену там, в глубине.' COLLATE utf8mb4_bin)));

INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundPlayType`,`BroadcastTextId`,`TextRange`,`comment`)
SELECT `source`.`CreatureID`,5,`source`.`ID`,`source`.`Text`,`source`.`Type`,`source`.`Language`,`source`.`Probability`,`source`.`Emote`,`source`.`Duration`,`source`.`Sound`,`source`.`SoundPlayType`,`source`.`BroadcastTextId`,`source`.`TextRange`,_utf8mb4'Who Lurks in the Pit - feminine rescue line' COLLATE utf8mb4_bin
FROM `creature_text` AS `source`
WHERE `source`.`CreatureID`=160964 AND `source`.`GroupID`=2 AND `source`.`ID`=0 AND `source`.`BroadcastTextId`=0
  AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID`=160964 AND `GroupID`=5 AND `ID`=0);

INSERT INTO `creature_text_locale` (`CreatureID`,`GroupID`,`ID`,`Locale`,`Text`)
SELECT 160964,5,0,`source`.`Locale`,CASE WHEN `source`.`Locale`='ruRU' AND BINARY `source`.`Text`=_utf8mb4'Я думал, что мне конец! Пожалуйста, спаси Ралию Мечтательницу. Она внизу.' COLLATE utf8mb4_bin THEN _utf8mb4'Я думала, что мне конец! Пожалуйста, спаси Ралию Мечтательницу. Она внизу.' COLLATE utf8mb4_bin ELSE `source`.`Text` END
FROM `creature_text_locale` AS `source`
WHERE `source`.`CreatureID`=160964 AND `source`.`GroupID`=2 AND `source`.`ID`=0
  AND EXISTS (SELECT 1 FROM `creature_text` AS `female` JOIN `creature_text` AS `base` ON `base`.`CreatureID`=160964 AND `base`.`GroupID`=2 AND `base`.`ID`=0 WHERE `female`.`CreatureID`=160964 AND `female`.`GroupID`=5 AND `female`.`ID`=0 AND `female`.`BroadcastTextId`=0 AND BINARY `female`.`Text`=BINARY `base`.`Text`)
  AND NOT EXISTS (SELECT 1 FROM `creature_text_locale` AS `existing` WHERE `existing`.`CreatureID`=160964 AND `existing`.`GroupID`=5 AND `existing`.`ID`=0 AND `existing`.`Locale`=`source`.`Locale`);

INSERT INTO `creature_text_locale` (`CreatureID`,`GroupID`,`ID`,`Locale`,`Text`)
SELECT 160964,5,0,_utf8mb4'ruRU' COLLATE utf8mb4_bin,_utf8mb4'Я думала, что мне конец! Пожалуйста, спаси Ралию Мечтательницу. Она внизу.' COLLATE utf8mb4_bin
WHERE NOT EXISTS (SELECT 1 FROM `creature_text_locale` WHERE `CreatureID`=160964 AND `GroupID`=5 AND `ID`=0 AND BINARY `Locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin))
  AND EXISTS (SELECT 1 FROM `creature_text` AS `female` JOIN `creature_text` AS `base` ON `base`.`CreatureID`=160964 AND `base`.`GroupID`=2 AND `base`.`ID`=0 WHERE `female`.`CreatureID`=160964 AND `female`.`GroupID`=5 AND `female`.`ID`=0 AND `female`.`BroadcastTextId`=0 AND BINARY `female`.`Text`=BINARY `base`.`Text`);

UPDATE `creature_text_locale` SET `Text`=_utf8mb4'Я думала, что мне конец! Пожалуйста, спаси Ралию Мечтательницу. Она внизу.' COLLATE utf8mb4_bin
WHERE `CreatureID`=160964 AND `GroupID`=5 AND `ID`=0 AND BINARY `Locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND (`Text` IS NULL OR `Text`='')
  AND EXISTS (SELECT 1 FROM `creature_text` AS `female` JOIN `creature_text` AS `base` ON `base`.`CreatureID`=160964 AND `base`.`GroupID`=2 AND `base`.`ID`=0 WHERE `female`.`CreatureID`=160964 AND `female`.`GroupID`=5 AND `female`.`ID`=0 AND `female`.`BroadcastTextId`=0 AND BINARY `female`.`Text`=BINARY `base`.`Text`);

UPDATE `creature_text_locale` SET `Text`=_utf8mb4'Я думала, что мне конец! Пожалуйста, спаси Ралию Мечтательницу. Она внизу.' COLLATE utf8mb4_bin
WHERE `CreatureID`=160964 AND `GroupID`=5 AND `ID`=0 AND `Locale`='ruRU'
  AND BINARY `Text`=_utf8mb4'Я думал, что мне конец! Пожалуйста, спаси Ралию Мечтательницу. Она внизу.' COLLATE utf8mb4_bin
  AND EXISTS (SELECT 1 FROM `creature_text` AS `female` JOIN `creature_text` AS `base` ON `base`.`CreatureID`=160964 AND `base`.`GroupID`=2 AND `base`.`ID`=0 WHERE `female`.`CreatureID`=160964 AND `female`.`GroupID`=5 AND `female`.`ID`=0 AND `female`.`BroadcastTextId`=0 AND BINARY `female`.`Text`=BINARY `base`.`Text`);

UPDATE `creature_text` AS `female` JOIN `creature_text` AS `base` ON `base`.`CreatureID`=160964 AND `base`.`GroupID`=2 AND `base`.`ID`=0
SET `female`.`Emote`=66
WHERE `female`.`CreatureID`=160964 AND `female`.`GroupID`=5 AND `female`.`ID`=0 AND `female`.`Emote`=0 AND `female`.`BroadcastTextId`=0
  AND BINARY `female`.`Text`=BINARY `base`.`Text`
  AND EXISTS (SELECT 1 FROM `creature_text_locale` WHERE `CreatureID`=160964 AND `GroupID`=5 AND `ID`=0 AND BINARY `Locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND BINARY `Text`=BINARY (_utf8mb4'Я думала, что мне конец! Пожалуйста, спаси Ралию Мечтательницу. Она внизу.' COLLATE utf8mb4_bin));

INSERT INTO `quest_template_locale` (`ID`,`locale`,`QuestCompletionLog`,`VerifiedBuild`)
SELECT 59949,_utf8mb4'ruRU' COLLATE utf8mb4_bin,_utf8mb4'Вернитесь к Траллу.' COLLATE utf8mb4_bin,71263
WHERE NOT EXISTS (SELECT 1 FROM `quest_template_locale` WHERE `ID`=59949 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin))
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=167212 AND BINARY `name`=BINARY (_utf8mb4'Thrall' COLLATE utf8mb4_bin));

UPDATE `quest_template_locale` SET `QuestCompletionLog`=_utf8mb4'Вернитесь к Траллу.' COLLATE utf8mb4_bin,`VerifiedBuild`=71263
WHERE `ID`=59949 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND (`QuestCompletionLog` IS NULL OR `QuestCompletionLog`='')
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=167212 AND BINARY `name`=BINARY (_utf8mb4'Thrall' COLLATE utf8mb4_bin));

UPDATE `quest_template_locale` SET `QuestCompletionLog`=_utf8mb4'Вернитесь к Траллу.' COLLATE utf8mb4_bin,`VerifiedBuild`=71263
WHERE `ID`=59949 AND `locale`='ruRU' AND BINARY `QuestCompletionLog`=_utf8mb4'Поговорите с командиром Брекой.' COLLATE utf8mb4_bin
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=167212 AND BINARY `name`=BINARY (_utf8mb4'Thrall' COLLATE utf8mb4_bin));

COMMIT;

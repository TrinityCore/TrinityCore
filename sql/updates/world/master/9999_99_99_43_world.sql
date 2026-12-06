-- PR32201: eight observed ruRU quest reward/request texts

-- Packet/native references and explicit policy are in manifest.json.

-- Fill only absent/empty data or exact known prior values. Preserve unrelated rows and custom text/probabilities.

-- Readable UTF-8 literals preserve bytes; explicit binary collation avoids session/table collation differences.

START TRANSACTION;

-- quest_offer_reward_locale 55764: 'Теперь наш лагерь какое-то время в безопасности. Нам нужно поторопиться и остановить огров, что бы они там ни задумали.'

INSERT INTO `quest_offer_reward_locale` (`ID`,`locale`,`RewardText`,`VerifiedBuild`)
SELECT 55764,_utf8mb4'ruRU' COLLATE utf8mb4_bin,_utf8mb4'Теперь наш лагерь какое-то время в безопасности. Нам нужно поторопиться и остановить огров, что бы они там ни задумали.' COLLATE utf8mb4_bin,71263
WHERE NOT EXISTS (SELECT 1 FROM `quest_offer_reward_locale` WHERE `ID`=55764 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin))
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=55764);

UPDATE `quest_offer_reward_locale` SET `RewardText`=_utf8mb4'Теперь наш лагерь какое-то время в безопасности. Нам нужно поторопиться и остановить огров, что бы они там ни задумали.' COLLATE utf8mb4_bin,`VerifiedBuild`=71263
WHERE `ID`=55764 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND (`RewardText` IS NULL OR `RewardText`='')
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=55764);

-- quest_offer_reward_locale 55881: 'Я чувствую, как слабеет темная магия. Думаю, на какое-то время мы в безопасности.'

INSERT INTO `quest_offer_reward_locale` (`ID`,`locale`,`RewardText`,`VerifiedBuild`)
SELECT 55881,_utf8mb4'ruRU' COLLATE utf8mb4_bin,_utf8mb4'Я чувствую, как слабеет темная магия. Думаю, на какое-то время мы в безопасности.' COLLATE utf8mb4_bin,71263
WHERE NOT EXISTS (SELECT 1 FROM `quest_offer_reward_locale` WHERE `ID`=55881 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin))
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=55881);

UPDATE `quest_offer_reward_locale` SET `RewardText`=_utf8mb4'Я чувствую, как слабеет темная магия. Думаю, на какое-то время мы в безопасности.' COLLATE utf8mb4_bin,`VerifiedBuild`=71263
WHERE `ID`=55881 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND (`RewardText` IS NULL OR `RewardText`='')
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=55881);

-- quest_offer_reward_locale 55882: 'Хорошо, что ты $gспас:спасла; Мереди. И жизнь ей $gсохранил:сохранила;, и у огров жертву $gотобрал:отобрала;.\r\n\r\nМы с ней разработаем план действий.'

INSERT INTO `quest_offer_reward_locale` (`ID`,`locale`,`RewardText`,`VerifiedBuild`)
SELECT 55882,_utf8mb4'ruRU' COLLATE utf8mb4_bin,CONCAT(_utf8mb4'Хорошо, что ты $gспас:спасла; Мереди. И жизнь ей $gсохранил:сохранила;, и у огров жертву $gотобрал:отобрала;.', CHAR(13,10,13,10 USING utf8mb4), _utf8mb4'Мы с ней разработаем план действий.') COLLATE utf8mb4_bin,71263
WHERE NOT EXISTS (SELECT 1 FROM `quest_offer_reward_locale` WHERE `ID`=55882 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin))
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=55882);

UPDATE `quest_offer_reward_locale` SET `RewardText`=CONCAT(_utf8mb4'Хорошо, что ты $gспас:спасла; Мереди. И жизнь ей $gсохранил:сохранила;, и у огров жертву $gотобрал:отобрала;.', CHAR(13,10,13,10 USING utf8mb4), _utf8mb4'Мы с ней разработаем план действий.') COLLATE utf8mb4_bin,`VerifiedBuild`=71263
WHERE `ID`=55882 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND (`RewardText` IS NULL OR `RewardText`='')
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=55882);

-- quest_offer_reward_locale 59355: 'Из этих компонентов несложно сделать ловушку. \r\n\r\nБыть $gохотником:охотницей; – это еще и умение сделать что угодно из подручного материала.'

INSERT INTO `quest_offer_reward_locale` (`ID`,`locale`,`RewardText`,`VerifiedBuild`)
SELECT 59355,_utf8mb4'ruRU' COLLATE utf8mb4_bin,CONCAT(_utf8mb4'Из этих компонентов несложно сделать ловушку. ', CHAR(13,10,13,10 USING utf8mb4), _utf8mb4'Быть $gохотником:охотницей; – это еще и умение сделать что угодно из подручного материала.') COLLATE utf8mb4_bin,71263
WHERE NOT EXISTS (SELECT 1 FROM `quest_offer_reward_locale` WHERE `ID`=59355 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin))
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=59355);

UPDATE `quest_offer_reward_locale` SET `RewardText`=CONCAT(_utf8mb4'Из этих компонентов несложно сделать ловушку. ', CHAR(13,10,13,10 USING utf8mb4), _utf8mb4'Быть $gохотником:охотницей; – это еще и умение сделать что угодно из подручного материала.') COLLATE utf8mb4_bin,`VerifiedBuild`=71263
WHERE `ID`=59355 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND (`RewardText` IS NULL OR `RewardText`='')
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=59355);

-- quest_offer_reward_locale 59356: 'Спасибо за помощь, $n. Я поделюсь с тобой еще одним умением – призывать другого питомца.\r\n\r\nНа этом острове полно диких зверей. Поищи тех, которых сумеешь приручить.'

INSERT INTO `quest_offer_reward_locale` (`ID`,`locale`,`RewardText`,`VerifiedBuild`)
SELECT 59356,_utf8mb4'ruRU' COLLATE utf8mb4_bin,CONCAT(_utf8mb4'Спасибо за помощь, $n. Я поделюсь с тобой еще одним умением – призывать другого питомца.', CHAR(13,10,13,10 USING utf8mb4), _utf8mb4'На этом острове полно диких зверей. Поищи тех, которых сумеешь приручить.') COLLATE utf8mb4_bin,71263
WHERE NOT EXISTS (SELECT 1 FROM `quest_offer_reward_locale` WHERE `ID`=59356 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin))
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=59356);

UPDATE `quest_offer_reward_locale` SET `RewardText`=CONCAT(_utf8mb4'Спасибо за помощь, $n. Я поделюсь с тобой еще одним умением – призывать другого питомца.', CHAR(13,10,13,10 USING utf8mb4), _utf8mb4'На этом острове полно диких зверей. Поищи тех, которых сумеешь приручить.') COLLATE utf8mb4_bin,`VerifiedBuild`=71263
WHERE `ID`=59356 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND (`RewardText` IS NULL OR `RewardText`='')
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=59356);

-- quest_offer_reward_locale 60168: 'Великолепно, $n. Тебе больше не нужен учитель.\r\n\r\nПриручай столько диких животных, сколько захочешь. Только остерегайся огров, которые жаждут убить нас.'

INSERT INTO `quest_offer_reward_locale` (`ID`,`locale`,`RewardText`,`VerifiedBuild`)
SELECT 60168,_utf8mb4'ruRU' COLLATE utf8mb4_bin,CONCAT(_utf8mb4'Великолепно, $n. Тебе больше не нужен учитель.', CHAR(13,10,13,10 USING utf8mb4), _utf8mb4'Приручай столько диких животных, сколько захочешь. Только остерегайся огров, которые жаждут убить нас.') COLLATE utf8mb4_bin,71263
WHERE NOT EXISTS (SELECT 1 FROM `quest_offer_reward_locale` WHERE `ID`=60168 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin))
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=60168);

UPDATE `quest_offer_reward_locale` SET `RewardText`=CONCAT(_utf8mb4'Великолепно, $n. Тебе больше не нужен учитель.', CHAR(13,10,13,10 USING utf8mb4), _utf8mb4'Приручай столько диких животных, сколько захочешь. Только остерегайся огров, которые жаждут убить нас.') COLLATE utf8mb4_bin,`VerifiedBuild`=71263
WHERE `ID`=60168 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND (`RewardText` IS NULL OR `RewardText`='')
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=60168);

-- quest_request_items_locale 59355: 'Ты $gпринес:принесла; компоненты? Частица льда у Мереди, еще две детали где-то поблизости.'

INSERT INTO `quest_request_items_locale` (`ID`,`locale`,`CompletionText`,`VerifiedBuild`)
SELECT 59355,_utf8mb4'ruRU' COLLATE utf8mb4_bin,_utf8mb4'Ты $gпринес:принесла; компоненты? Частица льда у Мереди, еще две детали где-то поблизости.' COLLATE utf8mb4_bin,71263
WHERE NOT EXISTS (SELECT 1 FROM `quest_request_items_locale` WHERE `ID`=59355 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin))
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=59355);

UPDATE `quest_request_items_locale` SET `CompletionText`=_utf8mb4'Ты $gпринес:принесла; компоненты? Частица льда у Мереди, еще две детали где-то поблизости.' COLLATE utf8mb4_bin,`VerifiedBuild`=71263
WHERE `ID`=59355 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND (`CompletionText` IS NULL OR `CompletionText`='')
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=59355);

-- quest_request_items_locale 60168: 'Отпусти своего питомца, прежде чем мы начнем. А если он ранен, примени "Воскрешение питомца", чтобы поставить его на ноги.'

INSERT INTO `quest_request_items_locale` (`ID`,`locale`,`CompletionText`,`VerifiedBuild`)
SELECT 60168,_utf8mb4'ruRU' COLLATE utf8mb4_bin,_utf8mb4'Отпусти своего питомца, прежде чем мы начнем. А если он ранен, примени "Воскрешение питомца", чтобы поставить его на ноги.' COLLATE utf8mb4_bin,71263
WHERE NOT EXISTS (SELECT 1 FROM `quest_request_items_locale` WHERE `ID`=60168 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin))
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=60168);

UPDATE `quest_request_items_locale` SET `CompletionText`=_utf8mb4'Отпусти своего питомца, прежде чем мы начнем. А если он ранен, примени "Воскрешение питомца", чтобы поставить его на ноги.' COLLATE utf8mb4_bin,`VerifiedBuild`=71263
WHERE `ID`=60168 AND BINARY `locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND (`CompletionText` IS NULL OR `CompletionText`='')
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=60168);

COMMIT;

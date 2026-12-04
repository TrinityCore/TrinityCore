-- Exiles Reach: missing ruRU turn-in/request text from Retail 71263 captures.
-- Additional to issue 32175; existing nonempty locale text is preserved.
-- CRLF normalized to LF; client substitution tokens are retained.

INSERT IGNORE INTO `quest_offer_reward_locale` (`ID`,`locale`,`RewardText`,`VerifiedBuild`) VALUES
(55639,'ruRU','Ралия Мечтательница состоит в Круге Кенария – ордене друидов, которые посвятили свою жизнь защите природы на Азероте.\n\nСпасибо, что $gспас:спасла; ее. Нам очень пригодится ее помощь в борьбе с ограми.',71263);
UPDATE `quest_offer_reward_locale` SET `RewardText`='Ралия Мечтательница состоит в Круге Кенария – ордене друидов, которые посвятили свою жизнь защите природы на Азероте.\n\nСпасибо, что $gспас:спасла; ее. Нам очень пригодится ее помощь в борьбе с ограми.',`VerifiedBuild`=71263
WHERE `ID`=55639 AND `locale`='ruRU' AND (`RewardText` IS NULL OR `RewardText`='');

INSERT IGNORE INTO `quest_offer_reward_locale` (`ID`,`locale`,`RewardText`,`VerifiedBuild`) VALUES
(55965,'ruRU','Огромная яма с пауками в двух шагах от нас! Везет же иногда.',71263);
UPDATE `quest_offer_reward_locale` SET `RewardText`='Огромная яма с пауками в двух шагах от нас! Везет же иногда.',`VerifiedBuild`=71263
WHERE `ID`=55965 AND `locale`='ruRU' AND (`RewardText` IS NULL OR `RewardText`='');

INSERT IGNORE INTO `quest_offer_reward_locale` (`ID`,`locale`,`RewardText`,`VerifiedBuild`) VALUES
(59948,'ruRU','Огромная яма, полная некротической энергии и пауков.\n\nРаньше я ненавидела пауков. Но с тех пор, как я стала Отрекшейся, они кажутся мне довольно милыми.\n\nНо ты все равно их берегись. Убьют при первой возможности.',71263);
UPDATE `quest_offer_reward_locale` SET `RewardText`='Огромная яма, полная некротической энергии и пауков.\n\nРаньше я ненавидела пауков. Но с тех пор, как я стала Отрекшейся, они кажутся мне довольно милыми.\n\nНо ты все равно их берегись. Убьют при первой возможности.',`VerifiedBuild`=71263
WHERE `ID`=59948 AND `locale`='ruRU' AND (`RewardText` IS NULL OR `RewardText`='');

INSERT IGNORE INTO `quest_offer_reward_locale` (`ID`,`locale`,`RewardText`,`VerifiedBuild`) VALUES
(59949,'ruRU','Кренна Дочь Земли будет нам очень полезна. Ее связь с природой поможет понять, что огры сотворили с этим островом.\n\nОтлично сработано, новобранец.',71263);
UPDATE `quest_offer_reward_locale` SET `RewardText`='Кренна Дочь Земли будет нам очень полезна. Ее связь с природой поможет понять, что огры сотворили с этим островом.\n\nОтлично сработано, новобранец.',`VerifiedBuild`=71263
WHERE `ID`=59949 AND `locale`='ruRU' AND (`RewardText` IS NULL OR `RewardText`='');

INSERT IGNORE INTO `quest_offer_reward_locale` (`ID`,`locale`,`RewardText`,`VerifiedBuild`) VALUES
(59950,'ruRU','Мы должны быть готовыми ко всему, что может поджидать нас на этом острове.\n\nТрог нашел рядом эту сумку и решил, что она тебе пригодится.',71263);
UPDATE `quest_offer_reward_locale` SET `RewardText`='Мы должны быть готовыми ко всему, что может поджидать нас на этом острове.\n\nТрог нашел рядом эту сумку и решил, что она тебе пригодится.',`VerifiedBuild`=71263
WHERE `ID`=59950 AND `locale`='ruRU' AND (`RewardText` IS NULL OR `RewardText`='');

INSERT IGNORE INTO `quest_offer_reward_locale` (`ID`,`locale`,`RewardText`,`VerifiedBuild`) VALUES
(85678,'ruRU','Вот, так гораздо лучше! \n\nВсегда следи за своим снаряжением, чтобы оно не подвело тебя в решающий момент.',71263);
UPDATE `quest_offer_reward_locale` SET `RewardText`='Вот, так гораздо лучше! \n\nВсегда следи за своим снаряжением, чтобы оно не подвело тебя в решающий момент.',`VerifiedBuild`=71263
WHERE `ID`=85678 AND `locale`='ruRU' AND (`RewardText` IS NULL OR `RewardText`='');

INSERT IGNORE INTO `quest_request_items_locale` (`ID`,`locale`,`CompletionText`,`VerifiedBuild`) VALUES
(59950,'ruRU','У снабженца Джин''хака должны быть нужные тебе припасы.',71263);
UPDATE `quest_request_items_locale` SET `CompletionText`='У снабженца Джин''хака должны быть нужные тебе припасы.',`VerifiedBuild`=71263
WHERE `ID`=59950 AND `locale`='ruRU' AND (`CompletionText` IS NULL OR `CompletionText`='');

-- Follow-up to #32189: captured Horde Repair Yourself85679 ruRU reward text.
-- Retail71263, two identical fully consumed offer-reward messages at167212.
-- Preserve existing nonempty text, other locales and every gameplay field.
INSERT IGNORE INTO `quest_offer_reward_locale` (`ID`,`locale`,`RewardText`,`VerifiedBuild`) VALUES
(85679,'ruRU','Если хочешь добиться чести и славы в Орде, не забывай вовремя чинить снаряжение.',71263);
UPDATE `quest_offer_reward_locale`
SET `RewardText`='Если хочешь добиться чести и славы в Орде, не забывай вовремя чинить снаряжение.',`VerifiedBuild`=71263
WHERE `ID`=85679 AND `locale`='ruRU' AND (`RewardText` IS NULL OR `RewardText`='');

-- Exile's Reach Ogre Ruins: eight captured ruRU turn-in/request strings (Retail71263).

-- Fill missing or empty ruRU text; preserve existing translations and their VerifiedBuild.

INSERT INTO `quest_offer_reward_locale` (`ID`, `locale`, `RewardText`, `VerifiedBuild`) VALUES
(55639, 'ruRU', 'Ралия Мечтательница состоит в Круге Кенария – ордене друидов, которые посвятили свою жизнь защите природы на Азероте.

Спасибо, что $gспас:спасла; ее. Нам очень пригодится ее помощь в борьбе с ограми.', 71263),
(55965, 'ruRU', 'Огромная яма с пауками в двух шагах от нас! Везет же иногда.', 71263),
(59948, 'ruRU', 'Огромная яма, полная некротической энергии и пауков.

Раньше я ненавидела пауков. Но с тех пор, как я стала Отрекшейся, они кажутся мне довольно милыми.

Но ты все равно их берегись. Убьют при первой возможности.', 71263),
(59949, 'ruRU', 'Кренна Дочь Земли будет нам очень полезна. Ее связь с природой поможет понять, что огры сотворили с этим островом.

Отлично сработано, новобранец.', 71263),
(59950, 'ruRU', 'Мы должны быть готовыми ко всему, что может поджидать нас на этом острове.

Трог нашел рядом эту сумку и решил, что она тебе пригодится.', 71263),
(85678, 'ruRU', 'Вот, так гораздо лучше! 

Всегда следи за своим снаряжением, чтобы оно не подвело тебя в решающий момент.', 71263),
(85679, 'ruRU', 'Если хочешь добиться чести и славы в Орде, не забывай вовремя чинить снаряжение.', 71263)
ON DUPLICATE KEY UPDATE
    `VerifiedBuild`=IF(`RewardText` IS NULL OR `RewardText`='', VALUES(`VerifiedBuild`), `VerifiedBuild`),
    `RewardText`=IF(`RewardText` IS NULL OR `RewardText`='', VALUES(`RewardText`), `RewardText`);

INSERT INTO `quest_request_items_locale` (`ID`, `locale`, `CompletionText`, `VerifiedBuild`) VALUES
(59950, 'ruRU', 'У снабженца Джин''хака должны быть нужные тебе припасы.', 71263)
ON DUPLICATE KEY UPDATE
    `VerifiedBuild`=IF(`CompletionText` IS NULL OR `CompletionText`='', VALUES(`VerifiedBuild`), `VerifiedBuild`),
    `CompletionText`=IF(`CompletionText` IS NULL OR `CompletionText`='', VALUES(`CompletionText`), `CompletionText`);

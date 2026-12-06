-- PR32199: hunter request60168 and ruRU practice gossip

-- Packet/native references and explicit policy are in manifest.json.

-- Fill only absent/empty data or exact known prior values. Preserve unrelated rows and custom text/probabilities.

-- Readable UTF-8 literals preserve bytes; explicit binary collation avoids session/table collation differences.

START TRANSACTION;

-- English fallback below is a semantic translation of the captured ruRU request, not an enUS sniff quote.

INSERT INTO `quest_request_items` (`ID`,`CompletionText`,`VerifiedBuild`)
SELECT 60168,_utf8mb4'Dismiss your pet before we begin. If your pet is injured, use Revive Pet to get it back on its feet.' COLLATE utf8mb4_bin,71263
WHERE NOT EXISTS (SELECT 1 FROM `quest_request_items` WHERE `ID`=60168)
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=60168);

UPDATE `quest_request_items` SET `CompletionText`=_utf8mb4'Dismiss your pet before we begin. If your pet is injured, use Revive Pet to get it back on its feet.' COLLATE utf8mb4_bin,`VerifiedBuild`=71263
WHERE `ID`=60168 AND (`CompletionText` IS NULL OR `CompletionText`='')
  AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=60168);

INSERT INTO `gossip_menu_option_locale` (`MenuID`,`OptionID`,`Locale`,`OptionText`)
SELECT 24886,2,_utf8mb4'ruRU' COLLATE utf8mb4_bin,_utf8mb4'Я $gготов:готова; приручить питомца. Зови его!' COLLATE utf8mb4_bin
WHERE NOT EXISTS (SELECT 1 FROM `gossip_menu_option_locale` WHERE `MenuID`=24886 AND `OptionID`=2 AND BINARY `Locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin))
  AND EXISTS (SELECT 1 FROM `gossip_menu_option` WHERE `MenuID`=24886 AND `OptionID`=2 AND `OptionBroadcastTextID`=0);

UPDATE `gossip_menu_option_locale` SET `OptionText`=_utf8mb4'Я $gготов:готова; приручить питомца. Зови его!' COLLATE utf8mb4_bin
WHERE `MenuID`=24886 AND `OptionID`=2 AND BINARY `Locale`=BINARY (_utf8mb4'ruRU' COLLATE utf8mb4_bin) AND (`OptionText` IS NULL OR `OptionText`='')
  AND EXISTS (SELECT 1 FROM `gossip_menu_option` WHERE `MenuID`=24886 AND `OptionID`=2 AND `OptionBroadcastTextID`=0);

COMMIT;

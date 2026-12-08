-- Herbert's ruRU introduction (BroadcastText 196511): measured audio duration, rounded up to 10461 ms.
-- Preserve existing locale durations and allocated IDs; -70961 follows the server override convention.
INSERT INTO `broadcast_text_duration`
    (`ID`, `Locale`, `Duration`, `BroadcastTextID`, `VerifiedBuild`)
SELECT 10000002, 13, 10461, 196511, -70961
WHERE NOT EXISTS (SELECT 1 FROM `broadcast_text_duration` WHERE `BroadcastTextID`=196511 AND `Locale`=13)
  AND NOT EXISTS (SELECT 1 FROM `broadcast_text_duration` WHERE `ID`=10000002);

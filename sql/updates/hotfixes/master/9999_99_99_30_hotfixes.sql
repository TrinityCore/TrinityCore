-- Herbert's ruRU introduction: measured audio duration for BroadcastText196511.
-- SoundKit157187 -> FileDataID3587584. Locale-verified resources from clients
-- 70961 and71263 are byte-identical: SHA256
-- 357161581abc44ee89146aa2b9d687b7aa78942dcf91549c597dd34e1f7b4faa.
-- Vorbis230654 samples /22050Hz =10460.498866ms; ceil10461ms protects the full clip.
-- This is derived server metadata, not a captured Blizzard duration record.
-- ID10000002 is a proposed server allocation; check it against the target database.
-- The negative VerifiedBuild preserves the deployed70961 override convention.
-- ruRU CascLocaleBit is13. No English duration is inferred.
INSERT INTO `broadcast_text_duration`
    (`ID`,`Locale`,`Duration`,`BroadcastTextID`,`VerifiedBuild`)
SELECT 10000002,13,10461,196511,-70961
WHERE NOT EXISTS (SELECT 1 FROM `broadcast_text_duration` WHERE `BroadcastTextID`=196511 AND `Locale`=13)
  AND NOT EXISTS (SELECT 1 FROM `broadcast_text_duration` WHERE `ID`=10000002);

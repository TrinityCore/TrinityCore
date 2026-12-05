-- Exiles Reach: native SmartAI callbacks for ordinary harpy/ogre combat speech.

-- Only the three reviewed native blank/default templates may opt into SmartAI. Named caster/custom AIs are preserved.

-- Existing SmartAI spell/event rows are never deleted or edited. Spawn-specific overrides block these additions.

-- Callback chances (ordinary aggro50/death25, ogre100) are explicit compatibility policy, not measured Retail odds.

START TRANSACTION;

UPDATE `creature_template` AS `c` SET `c`.`AIName`='SmartAI'
WHERE `c`.`entry` IN (152571,152843,156986)
  AND (`c`.`AIName` IS NULL OR `c`.`AIName`='') AND (`c`.`ScriptName` IS NULL OR `c`.`ScriptName`='')
  AND NOT EXISTS (SELECT 1 FROM `creature_template_spell` AS `configured_spell` WHERE `configured_spell`.`CreatureID`=`c`.`entry`)
  AND NOT EXISTS (SELECT 1 FROM `smart_scripts` AS `existing` WHERE `existing`.`entryorguid`=`c`.`entry` AND `existing`.`source_type`=0)
  AND NOT EXISTS (SELECT 1 FROM `smart_scripts` AS `spawn_script` JOIN `creature` AS `spawn` ON `spawn_script`.`entryorguid`=-CAST(`spawn`.`guid` AS SIGNED) AND `spawn_script`.`source_type`=0 WHERE `spawn`.`id`=`c`.`entry`);

INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`action_type`,`action_param1`,`target_type`,`comment`)
SELECT `c`.`entry`,0,900,0,4,0,CASE WHEN `c`.`entry`=156986 THEN 100 ELSE 50 END,0,1,0,0,CONVERT(X'4578696C6573205265616368206F7264696E6172792068617270792F6F677265202D20636170747572656420616767726F207370656563683B206578706C6963697420696D706C656D656E746174696F6E206368616E6365' USING utf8mb4) COLLATE utf8mb4_bin
FROM `creature_template` AS `c`
WHERE `c`.`entry` IN (152571,152843,156986)
  AND BINARY `c`.`AIName`=BINARY (CONVERT(X'536D6172744149' USING utf8mb4) COLLATE utf8mb4_bin) AND (`c`.`ScriptName` IS NULL OR `c`.`ScriptName`='')
  AND NOT EXISTS (SELECT 1 FROM `smart_scripts` AS `spawn_script` JOIN `creature` AS `spawn` ON `spawn_script`.`entryorguid`=-CAST(`spawn`.`guid` AS SIGNED) AND `spawn_script`.`source_type`=0 WHERE `spawn`.`id`=`c`.`entry`)
  AND NOT EXISTS (SELECT 1 FROM `smart_scripts` AS `occupied` WHERE `occupied`.`entryorguid`=`c`.`entry` AND `occupied`.`source_type`=0 AND `occupied`.`id`=900)
  AND NOT EXISTS (SELECT 1 FROM `smart_scripts` AS `callback` WHERE `callback`.`entryorguid`=`c`.`entry` AND `callback`.`source_type`=0 AND `callback`.`event_type`=4 AND (`callback`.`action_type` IN (1,84,80,87,88) OR `callback`.`link`<>0));

INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`action_type`,`action_param1`,`target_type`,`comment`)
SELECT `c`.`entry`,0,901,0,6,0,CASE WHEN `c`.`entry`=156986 THEN 100 ELSE 25 END,0,1,1,0,CONVERT(X'4578696C6573205265616368206F7264696E6172792068617270792F6F677265202D206361707475726564206465617468207370656563683B206578706C6963697420696D706C656D656E746174696F6E206368616E6365' USING utf8mb4) COLLATE utf8mb4_bin
FROM `creature_template` AS `c`
WHERE `c`.`entry` IN (152571,152843,156986)
  AND BINARY `c`.`AIName`=BINARY (CONVERT(X'536D6172744149' USING utf8mb4) COLLATE utf8mb4_bin) AND (`c`.`ScriptName` IS NULL OR `c`.`ScriptName`='')
  AND NOT EXISTS (SELECT 1 FROM `smart_scripts` AS `spawn_script` JOIN `creature` AS `spawn` ON `spawn_script`.`entryorguid`=-CAST(`spawn`.`guid` AS SIGNED) AND `spawn_script`.`source_type`=0 WHERE `spawn`.`id`=`c`.`entry`)
  AND NOT EXISTS (SELECT 1 FROM `smart_scripts` AS `occupied` WHERE `occupied`.`entryorguid`=`c`.`entry` AND `occupied`.`source_type`=0 AND `occupied`.`id`=901)
  AND NOT EXISTS (SELECT 1 FROM `smart_scripts` AS `callback` WHERE `callback`.`entryorguid`=`c`.`entry` AND `callback`.`source_type`=0 AND `callback`.`event_type`=6 AND (`callback`.`action_type` IN (1,84,80,87,88) OR `callback`.`link`<>0));

COMMIT;

-- PR32194 public feature40: native SmartAI ordinary creatures plus owned rescue-encounter AI

-- Packet/native references and explicit policy are in manifest.json.

-- Fill only absent/empty data or exact known prior values. Preserve unrelated rows and custom text/probabilities.

-- UTF-8 hex expressions preserve bytes; explicit binary collation avoids session/table collation differences.

START TRANSACTION;

-- Native BroadcastText 176094: Fresh meat!

INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundPlayType`,`BroadcastTextId`,`TextRange`,`comment`)
SELECT 152843,0,0,CONVERT(X'4672657368206D65617421' USING utf8mb4) COLLATE utf8mb4_bin,12,0,100,0,0,0,0,176094,0,CONVERT(X'4578696C6573205265616368202D20636170747572656420636F6D626174207370656563683B20657175616C2D63686F6963652077656967687420697320696D706C656D656E746174696F6E20706F6C696379' USING utf8mb4) COLLATE utf8mb4_bin
WHERE NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID`=152843 AND `GroupID`=0 AND `ID`=0)
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=152843 AND BINARY `AIName`=BINARY (CONVERT(X'536D6172744149' USING utf8mb4) COLLATE utf8mb4_bin) AND (`ScriptName` IS NULL OR `ScriptName`='') AND NOT EXISTS (SELECT 1 FROM `smart_scripts` AS `spawn_script` JOIN `creature` AS `spawn` ON `spawn_script`.`entryorguid`=-CAST(`spawn`.`guid` AS SIGNED) AND `spawn_script`.`source_type`=0 WHERE `spawn`.`id`=152843))
  AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID`=152843 AND `GroupID`=0 AND `BroadcastTextId`=176094);

-- Native BroadcastText 176100: You... would've been... delicious...

INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundPlayType`,`BroadcastTextId`,`TextRange`,`comment`)
SELECT 152571,1,1,CONVERT(X'596F752E2E2E20776F756C64277665206265656E2E2E2E2064656C6963696F75732E2E2E' USING utf8mb4) COLLATE utf8mb4_bin,12,0,100,0,0,0,0,176100,0,CONVERT(X'4578696C6573205265616368202D20636170747572656420636F6D626174207370656563683B20657175616C2D63686F6963652077656967687420697320696D706C656D656E746174696F6E20706F6C696379' USING utf8mb4) COLLATE utf8mb4_bin
WHERE NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID`=152571 AND `GroupID`=1 AND `ID`=1)
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=152571 AND BINARY `AIName`=BINARY (CONVERT(X'536D6172744149' USING utf8mb4) COLLATE utf8mb4_bin) AND (`ScriptName` IS NULL OR `ScriptName`='') AND NOT EXISTS (SELECT 1 FROM `smart_scripts` AS `spawn_script` JOIN `creature` AS `spawn` ON `spawn_script`.`entryorguid`=-CAST(`spawn`.`guid` AS SIGNED) AND `spawn_script`.`source_type`=0 WHERE `spawn`.`id`=152571))
  AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID`=152571 AND `GroupID`=1 AND `BroadcastTextId`=176100);

-- Native BroadcastText 176098: At least... I won't... starve...

INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundPlayType`,`BroadcastTextId`,`TextRange`,`comment`)
SELECT 152843,1,2,CONVERT(X'4174206C656173742E2E2E204920776F6E27742E2E2E207374617276652E2E2E' USING utf8mb4) COLLATE utf8mb4_bin,12,0,100,0,0,0,0,176098,0,CONVERT(X'4578696C6573205265616368202D20636170747572656420636F6D626174207370656563683B20657175616C2D63686F6963652077656967687420697320696D706C656D656E746174696F6E20706F6C696379' USING utf8mb4) COLLATE utf8mb4_bin
WHERE NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID`=152843 AND `GroupID`=1 AND `ID`=2)
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=152843 AND BINARY `AIName`=BINARY (CONVERT(X'536D6172744149' USING utf8mb4) COLLATE utf8mb4_bin) AND (`ScriptName` IS NULL OR `ScriptName`='') AND NOT EXISTS (SELECT 1 FROM `smart_scripts` AS `spawn_script` JOIN `creature` AS `spawn` ON `spawn_script`.`entryorguid`=-CAST(`spawn`.`guid` AS SIGNED) AND `spawn_script`.`source_type`=0 WHERE `spawn`.`id`=152843))
  AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID`=152843 AND `GroupID`=1 AND `BroadcastTextId`=176098);

-- Native BroadcastText 176090: More for dinner!

INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundPlayType`,`BroadcastTextId`,`TextRange`,`comment`)
SELECT 155192,0,1,CONVERT(X'4D6F726520666F722064696E6E657221' USING utf8mb4) COLLATE utf8mb4_bin,12,0,100,0,0,0,0,176090,0,CONVERT(X'4578696C6573205265616368202D20636170747572656420636F6D626174207370656563683B20657175616C2D63686F6963652077656967687420697320696D706C656D656E746174696F6E20706F6C696379' USING utf8mb4) COLLATE utf8mb4_bin
WHERE NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID`=155192 AND `GroupID`=0 AND `ID`=1)
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=155192 AND BINARY `ScriptName`=BINARY (CONVERT(X'6E70635F68617270795F7265736375655F656E656D79' USING utf8mb4) COLLATE utf8mb4_bin))
  AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID`=155192 AND `GroupID`=0 AND `BroadcastTextId`=176090);

-- Native BroadcastText 176091: I can always go for seconds!

INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundPlayType`,`BroadcastTextId`,`TextRange`,`comment`)
SELECT 155192,0,2,CONVERT(X'492063616E20616C7761797320676F20666F72207365636F6E647321' USING utf8mb4) COLLATE utf8mb4_bin,12,0,100,0,0,0,0,176091,0,CONVERT(X'4578696C6573205265616368202D20636170747572656420636F6D626174207370656563683B20657175616C2D63686F6963652077656967687420697320696D706C656D656E746174696F6E20706F6C696379' USING utf8mb4) COLLATE utf8mb4_bin
WHERE NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID`=155192 AND `GroupID`=0 AND `ID`=2)
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=155192 AND BINARY `ScriptName`=BINARY (CONVERT(X'6E70635F68617270795F7265736375655F656E656D79' USING utf8mb4) COLLATE utf8mb4_bin))
  AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID`=155192 AND `GroupID`=0 AND `BroadcastTextId`=176091);

-- Native BroadcastText 176089: I will savor your flesh!

INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundPlayType`,`BroadcastTextId`,`TextRange`,`comment`)
SELECT 155192,0,3,CONVERT(X'492077696C6C207361766F7220796F757220666C65736821' USING utf8mb4) COLLATE utf8mb4_bin,12,0,100,0,0,0,0,176089,0,CONVERT(X'4578696C6573205265616368202D20636170747572656420636F6D626174207370656563683B20657175616C2D63686F6963652077656967687420697320696D706C656D656E746174696F6E20706F6C696379' USING utf8mb4) COLLATE utf8mb4_bin
WHERE NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID`=155192 AND `GroupID`=0 AND `ID`=3)
  AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry`=155192 AND BINARY `ScriptName`=BINARY (CONVERT(X'6E70635F68617270795F7265736375655F656E656D79' USING utf8mb4) COLLATE utf8mb4_bin))
  AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID`=155192 AND `GroupID`=0 AND `BroadcastTextId`=176089);

COMMIT;

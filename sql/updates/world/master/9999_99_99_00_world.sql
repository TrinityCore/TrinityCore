-- Shared Exile's Reach treasure reward/collection script; see explicit proposals below.
-- Stolen Supplies (329919), Retail build 71263, Alliance and Horde.
-- Same spawn and tilted quaternion; preserve PersonalLoot97514 and Vignette3753.
-- Alliance loot:175241x5,175242x1,174813x1; Horde:175241x4,175242x1,174813x1.
-- Both level7 openings award555XP with the observed10pct anniversary aura.
-- Vignette DB2 identifies character tracking quest56581.
-- Unobserved armor counterparts, fixed class masks, guaranteed item chances,
-- potion bounds4..5 and7200s respawn are explicit local review proposals.
START TRANSACTION;

INSERT INTO `quest_template`
(`ID`,`QuestType`,`ContentTuningID`,`QuestSortID`,`Flags`,`RewardXPDifficulty`,
 `RewardXPMultiplier`,`RewardMoneyDifficulty`,`RewardMoneyMultiplier`,`LogTitle`,`VerifiedBuild`)
SELECT 56581,2,683,10424,1024,0,0,0,0,'Stolen Supplies',0
WHERE NOT EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=56581);

UPDATE `gameobject_template` SET `ScriptName`='go_exiles_reach_treasure'
WHERE `entry`=329919 AND `type`=3 AND `Data29`=3753 AND `Data30`=97514
AND `ScriptName` IN ('','go_exiles_reach_treasure');

INSERT INTO `gameobject`
(`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,
 `PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,
 `orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,
 `animprogress`,`state`,`VerifiedBuild`,`StringId`)
SELECT 11811020,329919,2175,10424,0,'0',0,0,0,-1,
585.4617919921875,-2524.276123046875,157.1179656982422,0.6474065184593201,
0.08806371688842773,-0.08600044250488281,0.3215293884277344,0.9388650371773604,
7200,255,1,71263,'stolen_supplies_exiles_reach'
WHERE NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `map`=2175 AND `id`=329919
AND ABS(`position_x`-585.4617919921875)<1 AND ABS(`position_y`+2524.276123046875)<1
AND ABS(`position_z`-157.1179656982422)<1);

INSERT INTO `gameobject_loot_template`
(`Entry`,`Item`,`ItemType`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`)
SELECT `proposed`.`Entry`,`proposed`.`Item`,`proposed`.`ItemType`,`proposed`.`Chance`,`proposed`.`QuestRequired`,`proposed`.`LootMode`,`proposed`.`GroupId`,`proposed`.`MinCount`,`proposed`.`MaxCount`,`proposed`.`Comment`
FROM (SELECT 97514 AS `Entry`,175241 AS `Item`,0 AS `ItemType`,100 AS `Chance`,0 AS `QuestRequired`,1 AS `LootMode`,0 AS `GroupId`,4 AS `MinCount`,5 AS `MaxCount`,'Stolen Supplies - observed4 and5 potions; local bounded count proposal' AS `Comment`
UNION ALL SELECT 97514,175242,0,100,0,1,0,1,1,'Stolen Supplies - observed junk; local guaranteed count'
UNION ALL SELECT 97514,174811,0,100,0,1,0,1,1,'Stolen Supplies - inferred cloth counterpart; local guaranteed count'
UNION ALL SELECT 97514,174812,0,100,0,1,0,1,1,'Stolen Supplies - inferred leather counterpart; local guaranteed count'
UNION ALL SELECT 97514,174813,0,100,0,1,0,1,1,'Stolen Supplies - observed mail chest; local guaranteed count'
UNION ALL SELECT 97514,174814,0,100,0,1,0,1,1,'Stolen Supplies - inferred plate counterpart; local guaranteed count') AS `proposed`
WHERE NOT EXISTS (SELECT 1 FROM `gameobject_loot_template` AS `existing` WHERE `existing`.`Entry`=`proposed`.`Entry` AND `existing`.`Item`=`proposed`.`Item` AND `existing`.`ItemType`=`proposed`.`ItemType`);

INSERT INTO `conditions`
(`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,
`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`Comment`)
SELECT 4,97514,`Item`,0,0,15,0,`ClassMask`,'Stolen Supplies - inferred armor counterpart using native zone class masks'
FROM (SELECT 174811 AS `Item`,400 AS `ClassMask` UNION ALL SELECT 174812,3592
UNION ALL SELECT 174813,4164 UNION ALL SELECT 174814,35) AS `variants`
WHERE NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=4
AND `SourceGroup`=97514 AND `SourceEntry`=`variants`.`Item`);

INSERT INTO `gameobject_template_locale` (`entry`,`locale`,`name`,`castBarCaption`,`unk1`,`VerifiedBuild`)
VALUES (329919,'ruRU','Украденные припасы','Открывание','',71263)
ON DUPLICATE KEY UPDATE `name`=VALUES(`name`),`castBarCaption`=VALUES(`castBarCaption`),`VerifiedBuild`=VALUES(`VerifiedBuild`);
-- Quilboar rewards and collection marker. Existing spawn/locale are in #32177;
-- they are intentionally not repeated here. Native personal loot is 97512 and
-- Vignette3752 identifies tracking marker56579. Two Retail71240 openings
-- contain169819x1+174805x1 and0c. Guaranteed rates, unobserved armor variants
-- and fixed class masks are explicit completion proposals, not measured odds.
INSERT INTO `quest_template`
(`ID`,`QuestType`,`ContentTuningID`,`QuestSortID`,`Flags`,`RewardXPDifficulty`,
 `RewardXPMultiplier`,`RewardMoneyDifficulty`,`RewardMoneyMultiplier`,`LogTitle`,`VerifiedBuild`)
SELECT 56579,2,683,10424,1024,0,0,0,0,'Quilboar Treasures',0
WHERE NOT EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=56579);

UPDATE `gameobject_template` SET `ScriptName`='go_exiles_reach_treasure'
WHERE `entry`=329918 AND `type`=3 AND `Data29`=3752 AND `Data30`=97512
AND `ScriptName` IN ('','go_exiles_reach_treasure');

INSERT INTO `gameobject_loot_template`
(`Entry`,`Item`,`ItemType`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`)
SELECT `proposed`.`Entry`,`proposed`.`Item`,`proposed`.`ItemType`,`proposed`.`Chance`,
       `proposed`.`QuestRequired`,`proposed`.`LootMode`,`proposed`.`GroupId`,
       `proposed`.`MinCount`,`proposed`.`MaxCount`,`proposed`.`Comment`
FROM (SELECT 97512 AS `Entry`,169819 AS `Item`,0 AS `ItemType`,100 AS `Chance`,
      0 AS `QuestRequired`,1 AS `LootMode`,0 AS `GroupId`,1 AS `MinCount`,1 AS `MaxCount`,
      'Quilboar Treasures - observed junk; proposed guaranteed count' AS `Comment`
UNION ALL SELECT 97512,174803,0,100,0,1,0,1,1,'Quilboar Treasures - inferred cloth counterpart; proposed guaranteed count'
UNION ALL SELECT 97512,174804,0,100,0,1,0,1,1,'Quilboar Treasures - inferred leather counterpart; proposed guaranteed count'
UNION ALL SELECT 97512,174805,0,100,0,1,0,1,1,'Quilboar Treasures - observed mail bracers; proposed guaranteed count'
UNION ALL SELECT 97512,174806,0,100,0,1,0,1,1,'Quilboar Treasures - inferred plate counterpart; proposed guaranteed count') AS `proposed`
WHERE EXISTS (SELECT 1 FROM `gameobject_template` WHERE `entry`=329918
              AND `type`=3 AND `Data29`=3752 AND `Data30`=97512)
AND NOT EXISTS (SELECT 1 FROM `gameobject_loot_template` AS `existing`
WHERE `existing`.`Entry`=`proposed`.`Entry` AND `existing`.`Item`=`proposed`.`Item`
AND `existing`.`ItemType`=`proposed`.`ItemType`);

INSERT INTO `conditions`
(`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,
 `ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`Comment`)
SELECT 4,97512,`Item`,0,0,15,0,`ClassMask`,
       'Quilboar Treasures - inferred armor counterpart using native zone class masks'
FROM (SELECT 174803 AS `Item`,400 AS `ClassMask` UNION ALL SELECT 174804,3592
UNION ALL SELECT 174805,4164 UNION ALL SELECT 174806,35) AS `variants`
WHERE EXISTS (SELECT 1 FROM `gameobject_loot_template` WHERE `Entry`=97512
              AND `ItemType`=0 AND `Item`=`variants`.`Item`)
AND NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=4
               AND `SourceGroup`=97512 AND `SourceEntry`=`variants`.`Item`);

COMMIT;

-- Abandoned Treasure Chest339770: retain native PersonalLoot99780 and
-- Vignette4019; the native vignette identifies collection marker58380.
-- Retail71263 capture4c93753cf98bd52dd3a301b655810287c95062e6a4a04cb54fb418dd4974f911:
-- CREATE27122, loot28218:5368x1,5376x1,174809x1,0c. All three slots have
-- matching client requests and server removals. Exact odds are unmeasured.
-- Guaranteed junk/armor, the unobserved DB2 armor counterparts/class masks,
-- phase0 and7200s respawn are explicit completion proposals, not Retail facts.
-- Preserve all existing rates/rows, scripts, native personal-loot bindings and
-- conditions. Campfire99778 already provides its quest item and is unchanged.
START TRANSACTION;
SET @OGUID := 11811021;

-- The earlier4..5 potion proposal cannot produce the observed7 in capture93
-- packet21129. Widen only that exact prior configuration; preserve its chance.
UPDATE `gameobject_loot_template` SET `MaxCount`=7,
       `Comment`='Stolen Supplies - observed4,5,7 potions; proposed bounded count range'
WHERE `Entry`=97514 AND `ItemType`=0 AND `Item`=175241
  AND `Chance`=100 AND `QuestRequired`=0 AND `LootMode`=1 AND `GroupId`=0
  AND `MinCount`=4 AND `MaxCount`=5;

INSERT INTO `quest_template`
(`ID`,`QuestType`,`ContentTuningID`,`QuestSortID`,`Flags`,`RewardXPDifficulty`,
 `RewardXPMultiplier`,`RewardMoneyDifficulty`,`RewardMoneyMultiplier`,`LogTitle`,`VerifiedBuild`)
SELECT 58380,2,683,10424,1024,0,0,0,0,'Abandoned Treasure Chest',0
WHERE EXISTS (SELECT 1 FROM `gameobject_template` WHERE `entry`=339770
              AND `type`=3 AND `Data29`=4019 AND `Data30`=99780
              AND `ScriptName` IN('','go_exiles_reach_treasure'))
  AND NOT EXISTS (SELECT 1 FROM `quest_template` WHERE `ID`=58380);

UPDATE `gameobject_template` SET `ScriptName`='go_exiles_reach_treasure'
WHERE `entry`=339770 AND `type`=3 AND `Data29`=4019 AND `Data30`=99780
  AND `ScriptName` IN('','go_exiles_reach_treasure');

INSERT INTO `gameobject`
(`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,
 `PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,
 `orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,
 `animprogress`,`state`,`VerifiedBuild`,`StringId`)
SELECT @OGUID,339770,2175,10424,0,'0',0,0,0,-1,
       -108.31944274902344,-2448.069580078125,15.123478889465332,3.8863365650177,
       -0.010496139526367188,-0.01776885986328125,-0.9311933517456055,0.36394098469255587,
       7200,255,1,71263,'abandoned_treasure_exiles_reach_339770'
WHERE EXISTS (SELECT 1 FROM `gameobject_template` WHERE `entry`=339770
              AND `type`=3 AND `Data29`=4019 AND `Data30`=99780
              AND `ScriptName`='go_exiles_reach_treasure')
  AND NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `guid`=@OGUID)
  AND NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `map`=2175 AND `id`=339770
      AND ABS(`position_x`+108.31944274902344)<1
      AND ABS(`position_y`+2448.069580078125)<1
      AND ABS(`position_z`-15.123478889465332)<1);

INSERT INTO `gameobject_loot_template`
(`Entry`,`Item`,`ItemType`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`)
SELECT `proposed`.`Entry`,`proposed`.`Item`,`proposed`.`ItemType`,`proposed`.`Chance`,
       `proposed`.`QuestRequired`,`proposed`.`LootMode`,`proposed`.`GroupId`,
       `proposed`.`MinCount`,`proposed`.`MaxCount`,`proposed`.`Comment`
FROM (SELECT 99780 AS `Entry`,5368 AS `Item`,0 AS `ItemType`,100 AS `Chance`,
      0 AS `QuestRequired`,1 AS `LootMode`,0 AS `GroupId`,1 AS `MinCount`,1 AS `MaxCount`,
      'Abandoned Treasure Chest - observed junk; proposed guaranteed count' AS `Comment`
UNION ALL SELECT 99780,5376,0,100,0,1,0,1,1,'Abandoned Treasure Chest - observed junk; proposed guaranteed count'
UNION ALL SELECT 99780,174807,0,100,0,1,0,1,1,'Abandoned Treasure Chest - unobserved DB2 cloth belt counterpart; proposed guaranteed count'
UNION ALL SELECT 99780,174808,0,100,0,1,0,1,1,'Abandoned Treasure Chest - unobserved DB2 leather belt counterpart; proposed guaranteed count'
UNION ALL SELECT 99780,174809,0,100,0,1,0,1,1,'Abandoned Treasure Chest - observed mail waist; proposed guaranteed count'
UNION ALL SELECT 99780,174810,0,100,0,1,0,1,1,'Abandoned Treasure Chest - unobserved DB2 plate belt counterpart; proposed guaranteed count') AS `proposed`
WHERE EXISTS (SELECT 1 FROM `gameobject_template` WHERE `entry`=339770
              AND `type`=3 AND `Data29`=4019 AND `Data30`=99780
              AND `ScriptName`='go_exiles_reach_treasure')
  AND NOT EXISTS (SELECT 1 FROM `gameobject_loot_template` AS `existing`
      WHERE `existing`.`Entry`=`proposed`.`Entry` AND `existing`.`Item`=`proposed`.`Item`
        AND `existing`.`ItemType`=`proposed`.`ItemType`);

INSERT INTO `conditions`
(`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,
 `ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`Comment`)
SELECT 4,99780,`Item`,0,0,15,0,`ClassMask`,
       'Abandoned Treasure Chest - inferred counterpart with existing zone armor class masks'
FROM (SELECT 174807 AS `Item`,400 AS `ClassMask`,
      'Abandoned Treasure Chest - unobserved DB2 cloth belt counterpart; proposed guaranteed count' AS `LootComment`
UNION ALL SELECT 174808,3592,'Abandoned Treasure Chest - unobserved DB2 leather belt counterpart; proposed guaranteed count'
UNION ALL SELECT 174809,4164,'Abandoned Treasure Chest - observed mail waist; proposed guaranteed count'
UNION ALL SELECT 174810,35,'Abandoned Treasure Chest - unobserved DB2 plate belt counterpart; proposed guaranteed count') AS `variants`
WHERE EXISTS (SELECT 1 FROM `gameobject_template` WHERE `entry`=339770
              AND `type`=3 AND `Data29`=4019 AND `Data30`=99780
              AND `ScriptName`='go_exiles_reach_treasure')
  AND EXISTS (SELECT 1 FROM `gameobject_loot_template` WHERE `Entry`=99780
              AND `ItemType`=0 AND `Item`=`variants`.`Item`
              AND `Chance`=100 AND `QuestRequired`=0 AND `LootMode`=1
              AND `GroupId`=0 AND `MinCount`=1 AND `MaxCount`=1
              AND `Comment`=`variants`.`LootComment`)
  AND NOT EXISTS (SELECT 1 FROM `conditions` WHERE `SourceTypeOrReferenceId`=4
                 AND `SourceGroup`=99780 AND `SourceEntry`=`variants`.`Item`);

COMMIT;

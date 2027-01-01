SET @CGUID := 898989898988;
SET @OGUID := 898989898988;

-- Creature
DELETE FROM `creature` WHERE `guid` BETWEEN @CGUID+0 AND @CGUID+42;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(@CGUID+0, 76877, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 373.618072509765625, 3583.09814453125, 279.75482177734375, 4.603410720825195312, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Gruul (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized, 155077 - Overwhelming Blows, 173204 - Rage Regeneration)
(@CGUID+1, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 341.927093505859375, 3524.989501953125, 281.1837158203125, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+2, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 339.717010498046875, 3537.093017578125, 280.4130859375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+3, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 364.338531494140625, 3530.51123046875, 280.67620849609375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+4, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 336.666656494140625, 3548.544189453125, 279.75482177734375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+5, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 338.5625, 3557.1171875, 279.75482177734375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+6, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 354.44964599609375, 3544.5087890625, 279.759979248046875, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+7, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 353.571197509765625, 3527.157958984375, 280.87786865234375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+8, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 328.833343505859375, 3582.46435546875, 279.75482177734375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+9, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 370.673614501953125, 3537.954833984375, 279.80096435546875, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+10, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 347.59722900390625, 3564.82470703125, 279.870025634765625, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+11, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 336.185760498046875, 3569.81591796875, 279.89501953125, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+12, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 339.729156494140625, 3581.1181640625, 279.832183837890625, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+13, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 383.833343505859375, 3544.6728515625, 279.77752685546875, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+14, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 407.369781494140625, 3555.63623046875, 279.75482177734375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+15, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 357.727447509765625, 3583.0546875, 279.75482177734375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+16, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 392.138885498046875, 3575.03564453125, 279.75482177734375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+17, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 384.00347900390625, 3559.15966796875, 279.809112548828125, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+18, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 395.39410400390625, 3551.1650390625, 279.84295654296875, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+19, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 406.276031494140625, 3568.709228515625, 279.862762451171875, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+20, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 354.98785400390625, 3600.135498046875, 279.75482177734375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+21, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 338.763885498046875, 3599.86279296875, 279.75482177734375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+22, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 386.869781494140625, 3595.97216796875, 279.75482177734375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+23, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 402.095489501953125, 3587.537353515625, 279.81829833984375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+24, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 363.49652099609375, 3612.29345703125, 279.8275146484375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+25, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 419.2257080078125, 3581.427001953125, 279.7850341796875, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+26, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 333.572906494140625, 3608.037353515625, 278.715301513671875, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+27, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 342.20660400390625, 3612.098876953125, 279.75482177734375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+28, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 415.62847900390625, 3595.1806640625, 279.83099365234375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+29, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 352.13714599609375, 3616.162353515625, 279.784912109375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+30, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 407.755218505859375, 3602.486083984375, 279.818450927734375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+31, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 390.314239501953125, 3613.177978515625, 279.8680419921875, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+32, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 376.157989501953125, 3612.749267578125, 279.75482177734375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+33, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 403.9913330078125, 3614.744873046875, 279.757720947265625, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+34, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 388.16839599609375, 3626.10498046875, 280.10498046875, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+35, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 377.6875, 3624.514892578125, 279.75482177734375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+36, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 363.774322509765625, 3622.415771484375, 279.80120849609375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+37, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 368.19097900390625, 3566.710205078125, 279.75482177734375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+38, 86596, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 369.795135498046875, 3600.05126953125, 279.75482177734375, 0, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- Cave In (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+39, 59481, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 326.2569580078125, 3588.718017578125, 279.491119384765625, 6.19670724868774414, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- World Trigger (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+40, 59481, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 337.40625, 3616.05908203125, 280.12200927734375, 5.473202705383300781, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- World Trigger (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+41, 59481, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 420.671875, 3566.3984375, 279.796142578125, 2.817426204681396484, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586), -- World Trigger (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)
(@CGUID+42, 59481, 1205, 6967, 6967, '14,15,16,17', '0', 0, 0, 0, 392.3038330078125, 3631.53466796875, 282.70831298828125, 4.344257354736328125, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 71586); -- World Trigger (Area: Blackrock Foundry - Difficulty: Mythic) CreateObject1 (Auras: 190570 - Demoralized)

DELETE FROM `creature_template_addon` WHERE `entry` IN (86596, 76877);
INSERT INTO `creature_template_addon` (`entry`, `PathId`, `mount`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvpFlags`, `emote`, `aiAnimKit`, `movementAnimKit`, `meleeAnimKit`, `visibilityDistanceType`, `auras`) VALUES
(86596, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, ''), -- 86596 (Cave In) - Demoralized
(76877, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 3, '155077 173204'); -- 76877 (Gruul) - Demoralized, Overwhelming Blows, Rage Regeneration

UPDATE `creature_template` SET `unit_flags3`=0x40000000, `ScriptName`='boss_gruul_brf' WHERE `entry`=76877; -- Gruul
UPDATE `creature_template` SET `unit_flags3`=0x41000001 WHERE `entry`=86596; -- Cave In

DELETE FROM `creature_template_difficulty` WHERE (`DifficultyID`=16 AND `Entry` IN (86596, 59481)) OR (`DifficultyID`=15 AND `Entry` IN (86596, 59481)) OR (`DifficultyID`=14 AND `Entry` IN (86596, 59481));
INSERT INTO `creature_template_difficulty` (`Entry`, `DifficultyID`, `HealthScalingExpansion`, `HealthModifier`, `ManaModifier`, `CreatureDifficultyID`, `TypeFlags`, `TypeFlags2`, `TypeFlags3`) VALUES
(86596, 16, 5, 1, 1, 85174, 0x1000400, 0, 0), -- Cave In
(86596, 15, 5, 1, 1, 85174, 0x1000400, 0, 0), -- Cave In
(86596, 14, 5, 1, 1, 85174, 0x1000400, 0, 0), -- Cave In
(59481, 16, 11, 9, 7, 23260, 0x41000440, 134217750, 0), -- World Trigger
(59481, 15, 11, 9, 7, 23260, 0x41000440, 134217750, 0), -- World Trigger
(59481, 14, 11, 9, 7, 23260, 0x41000440, 134217750, 0); -- World Trigger

UPDATE `creature_template_difficulty` SET `LevelScalingDeltaMin`=3, `LevelScalingDeltaMax`=3, `ContentTuningID`=2021, `StaticFlags1`=0x10000000, `VerifiedBuild`=71586 WHERE (`Entry`=76877 AND `DifficultyID`=16); -- 76877 (Gruul) - CanSwim
UPDATE `creature_template_difficulty` SET `ContentTuningID`=181, `StaticFlags1`=0x22000100, `StaticFlags2`=0x2000000, `StaticFlags5`=0x5, `VerifiedBuild`=71586 WHERE (`Entry`=59481 AND `DifficultyID`=16); -- 59481 (World Trigger) - Sessile, Floating - NonServerSide - UntargetableByClient, UninteractibleIfHostile
UPDATE `creature_template_difficulty` SET `ContentTuningID`=1039, `StaticFlags1`=0x02000100, `VerifiedBuild`=71586 WHERE (`Entry`=86596 AND `DifficultyID`=16); -- 86596 (Cave In) - Sessile

UPDATE `creature_template_difficulty` SET `LevelScalingDeltaMin`=3, `LevelScalingDeltaMax`=3, `ContentTuningID`=2018, `StaticFlags1`=0x10000000, `VerifiedBuild`=71586 WHERE (`Entry`=76877 AND `DifficultyID`=15); -- 76877 (Gruul) - CanSwim
UPDATE `creature_template_difficulty` SET `ContentTuningID`=181, `StaticFlags1`=0x22000100, `StaticFlags2`=0x2000000, `StaticFlags5`=0x5, `VerifiedBuild`=71586 WHERE (`Entry`=59481 AND `DifficultyID`=15); -- 59481 (World Trigger) - Sessile, Floating - NonServerSide - UntargetableByClient, UninteractibleIfHostile
UPDATE `creature_template_difficulty` SET `ContentTuningID`=1039, `StaticFlags1`=0x02000100, `VerifiedBuild`=71586 WHERE (`Entry`=86596 AND `DifficultyID`=15); -- 86596 (Cave In) - Sessile

UPDATE `creature_template_difficulty` SET `LevelScalingDeltaMin`=3, `LevelScalingDeltaMax`=3, `ContentTuningID`=1039, `StaticFlags1`=0x10000000, `VerifiedBuild`=71586 WHERE (`Entry`=76877 AND `DifficultyID`=14); -- 76877 (Gruul) - CanSwim
UPDATE `creature_template_difficulty` SET `ContentTuningID`=181, `StaticFlags1`=0x22000100, `StaticFlags2`=0x2000000, `StaticFlags5`=0x5, `VerifiedBuild`=71586 WHERE (`Entry`=59481 AND `DifficultyID`=14); -- 59481 (World Trigger) - Sessile, Floating - NonServerSide - UntargetableByClient, UninteractibleIfHostile
UPDATE `creature_template_difficulty` SET `ContentTuningID`=1039, `StaticFlags1`=0x02000100, `VerifiedBuild`=71586 WHERE (`Entry`=86596 AND `DifficultyID`=14); -- 86596 (Cave In) - Sessile

DELETE FROM `gameobject` WHERE `guid` = @OGUID+0;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@OGUID+0, 230930, 1205, 6967, 6967, '14,15,16,17', '0', 0, 353.28125, 3521.807373046875, 281.02508544921875, 4.97418975830078125, 0, 0, -0.60876083374023437, 0.793353796005249023, 604800, 255, 0, 71586); -- Spike Door (Area: Blackrock Foundry - Difficulty: Normal) CreateObject1

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (230930);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `WorldEffectID`, `AIAnimKitID`) VALUES
(230930, 1375, 0x30, 0, 0); -- Spike Door

-- Areatriggers
DELETE FROM `areatrigger_create_properties` WHERE `Id` IN (3195, 2687) AND `IsCustom`=0;
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Flags`, `MoveCurveId`, `ScaleCurveId`, `MorphCurveId`, `FacingCurveId`, `AnimId`, `AnimKitId`, `DecalPropertiesId`, `SpellForVisuals`, `PositionalSoundKitId`, `TimeToTargetScale`, `Speed`, `Shape`, `ShapeData0`, `ShapeData1`, `ShapeData2`, `ShapeData3`, `ShapeData4`, `ShapeData5`, `ShapeData6`, `ShapeData7`, `Roll`, `Pitch`, `Yaw`, `TargetRoll`, `TargetPitch`, `TargetYaw`, `ScriptName`, `VerifiedBuild`) VALUES
(2687, 0, 7295, 0, 8, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 8000, 11.25000762939453125, 0, 2.5, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, 'at_gruul_flare', 71586), -- Spell: 165302 (Flare)
(3195, 0, 7873, 0, 0x10, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 90000, 0, 0, 8, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, 'at_gruul_cave_in', 71586); -- Spell: 173191 (Cave In)

DELETE FROM `areatrigger_template` WHERE `Id` IN (7295, 7873) AND `IsCustom`=0;
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `VerifiedBuild`) VALUES
(7295, 0, 71586),
(7873, 0, 71586);

-- Conditions
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (173196, 165303, 173361);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 173196, 0, 0, 51, 0, 5, 86596, 0, 0, 0, 0, '', 'Spell \'Cave In\' can only hit Cave In'),
(13, 1, 165303, 0, 0, 51, 0, 5, 59481, 0, 0, 0, 0, '', 'Spell \'Flare\' can only hit World Trigger'),
(13, 1, 173361, 0, 0, 51, 0, 5, 76877, 0, 0, 0, 0, '', 'Spell \'Overhead Smash Ping\' can only hit Gruul');

-- Texts
DELETE FROM `creature_text` WHERE `CreatureID`=76877;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(76877, 0, 0, 'Gruul smell flesh...', 14, 0, 50, 0, 0, 45033, 84951, 0, 'Gruul'),
(76877, 0, 1, 'Hahahaha, Gruul kill you so easy!', 14, 0, 50, 0, 0, 45030, 84952, 0, 'Gruul'),
(76877, 1, 0, 'No escape!', 14, 0, 33, 0, 0, 45038, 84955, 0, 'Gruul'),
(76877, 1, 1, 'You stay...', 14, 0, 33, 0, 0, 45036, 84953, 0, 'Gruul'),
(76877, 1, 2, 'Scurry....', 14, 0, 33, 0, 0, 45039, 84956, 0, 'Gruul'),
(76877, 2, 0, 'No more.', 14, 0, 50, 0, 0, 45035, 84958, 0, 'Gruul'),
(76877, 2, 1, 'Unworthy.', 14, 0, 50, 0, 0, 45034, 84957, 0, 'Gruul'),
(76877, 3, 0, 'GRUUL SMASH!', 14, 0, 50, 0, 0, 45037, 84954, 0, 'Gruul to Gruul'),
(76877, 3, 1, 'GRUUL CRUSH YOU NOW!!!', 14, 0, 50, 0, 0, 45031, 84960, 0, 'Gruul to Gruul'),
(76877, 4, 0, '%s goes into a |cFFFF0404|Hspell:155539|h[Destructive Rampage]|h|r!', 41, 0, 100, 0, 0, 45037, 88554, 0, 'Gruul to Gruul'),
(76877, 5, 0, '%s\'s |cFFFF0404|Hspell:155539|h[Destructive Rampage]|h|r ends.', 41, 0, 100, 0, 0, 0, 90491, 0, 'Gruul to Gruul'),
(76877, 6, 0, 'Gruul... Fall... Down?', 14, 0, 100, 0, 0, 45032, 84959, 0, 'Gruul to Player');

-- Instance
DELETE FROM `instance_template` WHERE `map`=1205;
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES
(1205, 0, 'instance_blackrock_foundry');

-- Spells
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_gruul_inferno_slice', 'spell_gruul_overhead_smash_damage', 'spell_gruul_petrifying_slam', 'spell_gruul_rage_regeneration',
'spell_gruul_overhead_smash_selector', 'spell_gruul_shattering_roar', 'spell_gruul_flare', 'spell_gruul_cave_in_selector', 'spell_gruul_overhead_smash_ping');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(155080, 'spell_gruul_inferno_slice'),
(155299, 'spell_gruul_overhead_smash_selector'),
(155301, 'spell_gruul_overhead_smash_damage'),
(155323, 'spell_gruul_petrifying_slam'),
(155534, 'spell_gruul_rage_regeneration'),
(158631, 'spell_gruul_overhead_smash_selector'),
(158866, 'spell_gruul_shattering_roar'),
(165300, 'spell_gruul_flare'),
(173196, 'spell_gruul_cave_in_selector'),
(173361, 'spell_gruul_overhead_smash_ping');

DELETE FROM `spell_custom_attr` WHERE `entry`=155080;
INSERT INTO `spell_custom_attr` (`entry`, `attributes`) VALUES
(155080, 8);

SET @CGUID := 7777777777;

-- Creature
DELETE FROM `creature` WHERE `guid` = @CGUID+0;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(@CGUID+0, 164450, 2291, 13309, 13364, '1,2,23,8,24,236', '0', 0, 0, 0, 2750.39404296875, -3103.5625, -47.14642333984375, 3.766363859176635742, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 71535); -- Dealer Xy'exa (Area: Hidden Glade - Difficulty: Heroic) CreateObject1 (Auras: 323812 - Explosive Contrivance Charge Bar)

UPDATE `creature_template` SET `faction`=16, `BaseAttackTime`=2000, `unit_flags`=0x2000000, `unit_flags2`=0x800, `unit_flags3`=0x41080001, `AIName`='SmartAI' WHERE `entry` IN (164760, 164753); -- Invis Stalker
UPDATE `creature_template` SET `ScriptName`='boss_dealer_xyexa' WHERE `entry`=164450; -- Dealer Xy'exa

DELETE FROM `creature_template_addon` WHERE `entry` =164450;
INSERT INTO `creature_template_addon` (`entry`, `PathId`, `mount`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvpFlags`, `emote`, `aiAnimKit`, `movementAnimKit`, `meleeAnimKit`, `visibilityDistanceType`, `auras`) VALUES
(164450, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 3, '323812'); -- 164450 (Dealer Xy'exa) - Explosive Contrivance Charge Bar

-- Instance
DELETE FROM `instance_template` WHERE `map`=2291;
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES
(2291, 0, 'instance_de_other_side');

-- SAI
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (164760, 164753) AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `Difficulties`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param_string`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `action_param7`, `action_param_string`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_param_string`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(164753, 0, 0, 0, '', 54, 0, 100, 0, 0, 0, 0, 0, 0, '', 85, 320329, 0, 0, 0, 0, 0, 0, NULL, 1, 0, 0, 0, 0, NULL, 0, 0, 0, 0, 'Invis Stalker - On Spawned - Cast Self \'Displaced Blastwave\''),
(164760, 0, 0, 0, '', 54, 0, 100, 0, 0, 0, 0, 0, 0, '', 85, 320730, 0, 0, 0, 0, 0, 0, NULL, 1, 0, 0, 0, 0, NULL, 0, 0, 0, 0, 'Invis Stalker - On Spawned - Cast Self \'Displaced Blastwave\'');

-- Areatriggers
DELETE FROM `areatrigger_create_properties` WHERE `Id` IN (19864, 19347, 19415, 1409, 21843) AND `IsCustom`=0;
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Flags`, `MoveCurveId`, `ScaleCurveId`, `MorphCurveId`, `FacingCurveId`, `AnimId`, `AnimKitId`, `DecalPropertiesId`, `SpellForVisuals`, `PositionalSoundKitId`, `TimeToTargetScale`, `Speed`, `Shape`, `ShapeData0`, `ShapeData1`, `ShapeData2`, `ShapeData3`, `ShapeData4`, `ShapeData5`, `ShapeData6`, `ShapeData7`, `Roll`, `Pitch`, `Yaw`, `TargetRoll`, `TargetPitch`, `TargetYaw`, `ScriptName`, `VerifiedBuild`) VALUES
(19864, 0, 23821, 0, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 5000, 40.91895294189453125, 0, 0.100000001490116119, 0.100000001490116119, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, '', 71535), -- Spell: 321948 (Localized Explosive Contrivance)
(19347, 0, 23341, 0, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 70000, 0, 0, 2.75, 2.75, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, 'at_dealer_xyexa_displacement_trap',71423), -- Spell: 319636 (Displacement Trap)
(19415, 0, 23403, 0, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 1000, 0, 4, 100, 100, 6, 6, 3, 3, 0, 0, 0, 0, 0, NULL, NULL, NULL, 'at_dealer_xyexa_explosive_contrivance', 71423), -- Spell: 320230 (Explosive Contrivance)
(21843, 0, 26053, 0, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 1000, 0, 4, 100, 100, 6, 6, 3, 3, 0, 0, 0, 0, 0, NULL, NULL, NULL, 'at_dealer_xyexa_Localizedd_explosive_contrivance', 44730), -- Spell: 342962 (Localized Explosive Contrivance)
(1409, 0, 16446, 0, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 4000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, '', 71423); -- Spell: 320183 (Displacement Trap)

DELETE FROM `areatrigger_template` WHERE `Id` IN (23821, 23341, 23403, 16446, 26053) AND `IsCustom`=0;
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `VerifiedBuild`) VALUES
(23341, 0, 71423),
(23821, 0, 71423),
(23403, 0, 71423),
(26053, 0, 71423),
(16446, 0, 71423);

-- Difficulty
DELETE FROM `creature_template_difficulty` WHERE (`DifficultyID`=2 AND `Entry` IN (164760,164753) OR `DifficultyID`=24 AND `Entry` IN (164760,164753,164450) OR `DifficultyID`=23 AND `Entry` IN (164760,164753));
INSERT INTO `creature_template_difficulty` (`Entry`, `DifficultyID`, `LevelScalingDeltaMin`, `LevelScalingDeltaMax`, `ContentTuningID`, `StaticFlags1`, `StaticFlags2`, `StaticFlags3`, `StaticFlags4`, `StaticFlags5`, `StaticFlags6`, `StaticFlags7`, `StaticFlags8`, `VerifiedBuild`) VALUES
(164753, 2, 0, 0, 748, 0x02000100, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 71535), -- 164753 (Invis Stalker) - Sessile
(164760, 2, 0, 0, 748, 0x02000100, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 71535), -- 164760 (Invis Stalker) - Sessile
(164753, 23, 0, 0, 749, 0x02000100, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 71423), -- 164753 (Invis Stalker) - Sessile
(164760, 23, 0, 0, 749, 0x02000100, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 71423), -- 164760 (Invis Stalker) - Sessile
(164450, 24, 2, 2, 5383, 0x10000000, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 71423), -- 164450 (Dealer Xy'exa) - CanSwim
(164760, 24, 0, 0, 5383, 0x02000100, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 71423), -- 164760 (Invis Stalker) - Sessile
(164753, 24, 0, 0, 5383, 0x02000100, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 71423); -- 164753 (Invis Stalker) - Sessile

UPDATE `creature_template_difficulty` SET `ContentTuningID`=2044, `StaticFlags1`=0x02000100, `VerifiedBuild`=71535 WHERE (`Entry`=164760 AND `DifficultyID`=1); -- 164760 (Invis Stalker) - Sessile
UPDATE `creature_template_difficulty` SET `ContentTuningID`=2044, `StaticFlags1`=0x02000100, `VerifiedBuild`=71535 WHERE (`Entry`=164753 AND `DifficultyID`=1); -- 164753 (Invis Stalker) - Sessile
UPDATE `creature_template_difficulty` SET `ContentTuningID`=2044, `StaticFlags1`=0x10000000, `VerifiedBuild`=71535 WHERE (`Entry`=164450 AND `DifficultyID`=1); -- 164450 (Dealer Xy'exa) - CanSwim

UPDATE `creature_template_difficulty` SET `HealthScalingExpansion`=8, `CreatureDifficultyID`=185256, `TypeFlags`=0x1000400, `TypeFlags2`=144 WHERE (`Entry`=164753 AND `DifficultyID`=2); -- Invis Stalker
UPDATE `creature_template_difficulty` SET `HealthScalingExpansion`=8, `CreatureDifficultyID`=185263, `TypeFlags`=0x1000400, `TypeFlags2`=144 WHERE (`Entry`=164760 AND `DifficultyID`=2); -- Invis Stalker
UPDATE `creature_template_difficulty` SET `StaticFlags1`=0x10000000, `VerifiedBuild`=71535 WHERE (`Entry`=164450 AND `DifficultyID`=2); -- 164450 (Dealer Xy'exa) - CanSwim

UPDATE `creature_template_difficulty` SET `HealthScalingExpansion`=8, `CreatureDifficultyID`=185263, `TypeFlags`=0x1000400, `TypeFlags2`=144 WHERE (`Entry`=164760 AND `DifficultyID`=23); -- Invis Stalker
UPDATE `creature_template_difficulty` SET `HealthScalingExpansion`=8, `CreatureDifficultyID`=185256, `TypeFlags`=0x1000400, `TypeFlags2`=144 WHERE (`Entry`=164753 AND `DifficultyID`=23); -- Invis Stalker
UPDATE `creature_template_difficulty` SET `LevelScalingDeltaMin`=2, `LevelScalingDeltaMax`=2, `ContentTuningID`=749, `StaticFlags1`=0x10000000, `VerifiedBuild`=71535 WHERE (`Entry`=164450 AND `DifficultyID`=23); -- 164450 (Dealer Xy'exa) - CanSwim

UPDATE `creature_template_difficulty` SET `HealthScalingExpansion`=8, `CreatureDifficultyID`=185263, `TypeFlags`=0x1000400, `TypeFlags2`=144 WHERE (`Entry`=164760 AND `DifficultyID`=24); -- Invis Stalker
UPDATE `creature_template_difficulty` SET `HealthScalingExpansion`=8, `CreatureDifficultyID`=185256, `TypeFlags`=0x1000400, `TypeFlags2`=144 WHERE (`Entry`=164753 AND `DifficultyID`=24); -- Invis Stalker
UPDATE `creature_template_difficulty` SET `HealthScalingExpansion`=8, `HealthModifier`=34, `CreatureDifficultyID`=184861, `TypeFlags`=0x200068, `TypeFlags2`=128 WHERE (`Entry`=164450 AND `DifficultyID`=24); -- Dealer Xy'exa

-- Texts
DELETE FROM `creature_text` WHERE `CreatureID` = 164450;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(164450, 0, 0, 'You will pay dearly for this.', 14, 0, 100, 0, 0, 153443, 193534, 0, 'Dealer Xy\'exa'),
(164450, 1, 0, 'I would step lightly if I were you.', 14, 0, 33, 0, 0, 153438, 193565, 0, 'Dealer Xy\'exa'),
(164450, 1, 1, 'This should prove... entertaining.', 14, 0, 33, 0, 0, 153437, 193562, 0, 'Dealer Xy\'exa'),
(164450, 1, 2, 'Have you ever wished you could fly?', 14, 0, 33, 0, 0, 153436, 193554, 0, 'Dealer Xy\'exa'),
(164450, 2, 0, 'Away with you.', 14, 0, 50, 0, 0, 153434, 193585, 0, 'Dealer Xy\'exa'),
(164450, 2, 1, 'Now, where to put you?', 14, 0, 50, 0, 0, 153435, 193598, 0, 'Dealer Xy\'exa'),
(164450, 3, 0, 'Hold this a moment.', 14, 0, 50, 0, 0, 153441, 193577, 0, 'Dealer Xy\'exa to Player'),
(164450, 3, 1, 'Care to give this one a try?', 14, 0, 50, 0, 0, 153442, 193582, 0, 'Dealer Xy\'exa to Player'),
(164450, 4, 0, '|TINTERFACE\\ICONS\\ABILITY_MAGE_DEEPFREEZE.BLP:20|t %s has targeted you with |cFFFF0000|Hspell:321948|h[Localized Explosive Contrivance]|h|r!', 42, 0, 100, 0, 0, 153442, 0, 0, 'Dealer Xy\'exa to Player'),
(164450, 5, 0, '|TInterface\\ICONS\\Ability_Monk_EssenceFont.blp:20|t %s begins to cast |cFFFF0000|Hspell:320230|h[Explosive Contrivance]|h|r!', 41, 0, 100, 0, 0, 153439, 0, 0, 'Dealer Xy\'exa to Dealer Xy\'exa'),
(164450, 6, 0, 'My curios can prove quite deadly.', 14, 0, 50, 0, 0, 153439, 193572, 0, 'Dealer Xy\'exa'),
(164450, 6, 1, 'These are more than mere trinkets.', 14, 0, 50, 0, 0, 153440, 193575, 0, 'Dealer Xy\'exa'),
(164450, 7, 0, 'You strike... a hard... bargain...', 14, 0, 50, 0, 0, 153444, 193548, 0, 'Dealer Xy\'exa'),
(164450, 7, 1, 'All... my... plans...', 14, 0, 50, 0, 0, 153445, 193549, 0, 'Dealer Xy\'exa'),
(164450, 8, 0, 'This concludes our transaction.', 14, 0, 100, 0, 0, 153448, 193542, 0, 'Dealer Xy\'exa to Dealer Xy\'exa'),
(164450, 9, 0, 'You overestimated your worth.', 14, 0, 50, 0, 0, 153446, 193535, 0, 'Dealer Xy\'exa to Dealer Xy\'exa'),
(164450, 9, 1, 'A pitiful display.', 14, 0, 50, 0, 0, 153447, 193540, 0, 'Dealer Xy\'exa to Dealer Xy\'exa');

-- Spells
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_dealer_xyexa_explosive_contrivance_energy_bar', 'spell_dealer_xyexa_displacement_trap_selector', 'spell_dealer_xyexa_displacement_trap_charge',
'spell_dealer_xyexa_displacement_trap_visual', 'spell_dealer_xyexa_displaced_blastwave_selector', 'spell_dealer_xyexa_displaced_blastwave_summon', 'spell_dealer_xyexa_localized_explosive_contrivance',
'spell_dealer_xyexa_arcane_lightning', 'spell_dealer_xyexa_arcane_lightning_remove_marker', 'spell_dealer_xyexa_localized_explosive_contrivance_damage', 'spell_dealer_xyexa_arcane_lightning_ally_periodic_marker', 'spell_dealer_xyexa_arcane_lightning_ally_selector');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(323815, 'spell_dealer_xyexa_explosive_contrivance_energy_bar'),
(319619, 'spell_dealer_xyexa_displacement_trap_selector'),
(334199, 'spell_dealer_xyexa_displacement_trap_charge'),
(320183, 'spell_dealer_xyexa_displacement_trap_visual'),
(324090, 'spell_dealer_xyexa_displaced_blastwave_selector'),
(320326, 'spell_dealer_xyexa_displaced_blastwave_summon'),
(321948, 'spell_dealer_xyexa_localized_explosive_contrivance'),
(342961, 'spell_dealer_xyexa_localized_explosive_contrivance_damage'),
(323687, 'spell_dealer_xyexa_arcane_lightning'),
(323688, 'spell_dealer_xyexa_arcane_lightning_remove_marker'),
(323690, 'spell_dealer_xyexa_arcane_lightning_ally_periodic_marker'),
(323722, 'spell_dealer_xyexa_arcane_lightning_ally_selector');

-- Jump
DELETE FROM `jump_charge_params` WHERE `id`=473;
INSERT INTO `jump_charge_params` (`id`, `speed`, `treatSpeedAsMoveTimeSeconds`, `unlimitedSpeed`, `minHeight`, `maxHeight`, `spellVisualId`, `progressCurveId`, `parabolicCurveId`, `triggerSpellId`) VALUES
(473, 25, 0, 0, NULL, NULL, NULL, NULL, 18976, NULL);

-- Creature
DELETE FROM `creature_template_addon` WHERE `entry` IN (55346, 57773);
INSERT INTO `creature_template_addon` (`entry`, `PathId`, `mount`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvpFlags`, `emote`, `aiAnimKit`, `movementAnimKit`, `meleeAnimKit`, `visibilityDistanceType`, `auras`) VALUES
(57773, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 4, '109247 109257 109678 85438'), -- 57773 (Kohcrom) - Presence of the Dragon Soul, Power of the Aspects
(55346, 0, 0, 0, 3, 0, 1, 0, 0, 0, 0, 0, 5, '109247 109257'); -- 55346 (Resonating Crystal) - Presence of the Dragon Soul, Power of the Aspects

UPDATE `creature_template` SET `unit_flags`=0x2000000, `unit_flags3`=0x80001, `AIName`='SmartAI' WHERE `entry`=55346; -- Resonating Crystal
UPDATE `creature_template` SET `speed_walk`=3.20000004768371582, `speed_run`=2.857142925262451171, `RangeAttackTime`=0, `unit_flags`=0x100, `unit_flags2`=0x10800, `unit_flags3`=0x1000000, `VehicleId`=1896, `ScriptName`='npc_morchok_earthen_vortex' WHERE `entry`=55723; -- Earthen Vortex
UPDATE `creature_template` SET `speed_run`=2, `unit_flags`=0x40, `unit_flags3`=0x80000, `ScriptName`='boss_kohcrom' WHERE `entry`=57773; -- Kohcrom
UPDATE `creature_template` SET `speed_walk`=1, `ScriptName`='boss_morchok' WHERE `entry`=55265; -- Morchok

DELETE FROM `creature_template_difficulty` WHERE (`DifficultyID`=6 AND `Entry` IN (55723, 57773, 55346, 55265));
INSERT INTO `creature_template_difficulty` (`Entry`, `DifficultyID`, `HealthScalingExpansion`, `HealthModifier`, `ManaModifier`, `CreatureDifficultyID`, `TypeFlags`, `TypeFlags2`, `TypeFlags3`) VALUES
(55723, 6, 3, 1, 1, 29229, 0x40000000, 0, 0), -- Earthen Vortex
(57773, 6, 3, 1050.180419921875, 1, 26166, 0x6C, 128, 0), -- Kohcrom
(55346, 6, 3, 1, 1, 29944, 0x0, 0, 0), -- Resonating Crystal
(55265, 6, 3, 1050.180419921875, 1, 30090, 0x6C, 128, 0); -- Morchok

UPDATE `creature_template_difficulty` SET `LevelScalingDeltaMin`=3, `LevelScalingDeltaMax`=3, `ContentTuningID`=1030, `VerifiedBuild`=70961 WHERE (`Entry`=55723 AND `DifficultyID`=6); -- 55723 (Earthen Vortex) - 
UPDATE `creature_template_difficulty` SET `LevelScalingDeltaMin`=3, `LevelScalingDeltaMax`=3, `ContentTuningID`=2001, `StaticFlags1`=0x10000000, `VerifiedBuild`=70961 WHERE (`Entry`=57773 AND `DifficultyID`=6); -- 57773 (Kohcrom) - CanSwim
UPDATE `creature_template_difficulty` SET `LevelScalingDeltaMin`=3, `LevelScalingDeltaMax`=3, `ContentTuningID`=1030, `StaticFlags1`=0x30000000, `VerifiedBuild`=70961 WHERE (`Entry`=55346 AND `DifficultyID`=6); -- 55346 (Resonating Crystal) - CanSwim, Floating
UPDATE `creature_template_difficulty` SET `LevelScalingDeltaMin`=3, `LevelScalingDeltaMax`=3, `ContentTuningID`=2001, `StaticFlags1`=0x10000000, `VerifiedBuild`=70961 WHERE (`Entry`=55265 AND `DifficultyID`=6); -- 55265 (Morchok) - CanSwim

DELETE FROM `creature_template_spell` WHERE (`CreatureID`=55723 AND `Index`=0);
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(55723, 0, 2, 70961); -- Earthen Vortex

-- Sai
DELETE FROM `smart_scripts` WHERE `entryorguid` = 55346 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `Difficulties`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param_string`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `action_param7`, `action_param_string`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_param_string`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(55346, 0, 0, 1, '', 63, 0, 100, 0, 0, 0, 0, 0, 0, '', 8, 0, 0, 0, 0, 0, 0, 0, NULL, 1, 0, 0, 0, 0, NULL, 0, 0, 0, 0, 'Resonating Crystal - On Just Created - Set React Passive'),
(55346, 0, 1, 0, '', 61, 0, 100, 0, 0, 0, 0, 0, 0, '', 85, 103494, 0, 0, 0, 0, 0, 0, NULL, 1, 0, 0, 0, 0, NULL, 0, 0, 0, 0, 'Resonating Crystal - On Linked Event - Cast Self \'Resonating Crystal\''),
(55346, 0, 2, 3, '', 1, 0, 100, 0, 12000, 12000, 0, 0, 0, '', 85, 103545, 0, 0, 0, 0, 0, 0, NULL, 1, 0, 0, 0, 0, NULL, 0, 0, 0, 0, 'Resonating Crystal - 00C After 12 seconds - Cast Self \'Resonating Crystal\''),
(55346, 0, 3, 4, '', 61, 0, 100, 0, 0, 0, 0, 0, 0, '', 85, 103673, 0, 0, 0, 0, 0, 0, NULL, 1, 0, 0, 0, 0, NULL, 0, 0, 0, 0, 'Resonating Crystal - On Linked Event - Cast Self \'Knockback Self 50 Vertical\''),
(55346, 0, 4, 0, '', 61, 0, 100, 0, 0, 0, 0, 0, 0, '', 41, 0, 0, 0, 0, 0, 0, 0, NULL, 1, 0, 0, 0, 0, NULL, 0, 0, 0, 0, 'Resonating Crystal - On Linked Event - Despawn');

-- Spells
DELETE FROM `spell_custom_attr` WHERE `entry` IN (103414, 103545);
INSERT INTO `spell_custom_attr` (`entry`, `attributes`) VALUES
(103414, 8),
(103545, 8);

DELETE FROM `spell_script_names` WHERE `ScriptName` IN (
'spell_morchok_stomp',
'spell_morchok_earths_vengeance',
'spell_morchok_black_blood_of_the_earth',
'spell_morchok_black_blood_of_the_earth_damage',
'spell_morchok_target_selection',
'spell_morchok_beam_selection',
'spell_morchok_resonating_crystal',
'spell_morchok_resonating_crystal_selector',
'spell_morchok_resonating_crystal_damage',
'spell_morchok_periodic_hp_share'
);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(103414, 'spell_morchok_stomp'),
(103176, 'spell_morchok_earths_vengeance'),
(103851, 'spell_morchok_black_blood_of_the_earth'),
(103785, 'spell_morchok_black_blood_of_the_earth_damage'),
(103528, 'spell_morchok_target_selection'),
(103529, 'spell_morchok_beam_selection'),
(103494, 'spell_morchok_resonating_crystal'),
(103642, 'spell_morchok_resonating_crystal_selector'),
(103545, 'spell_morchok_resonating_crystal_damage'),
(109678, 'spell_morchok_periodic_hp_share');

DELETE FROM `spell_target_position` WHERE `ID` = 107541;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `VerifiedBuild`) VALUES
(107541, 0, 0, 967, -1875.2535400390625, -2421.13720703125, 90.68354034423828125, 70961), -- Spell: 107541 (Morchok Siege Missile) Effect 0: 3 (SPELL_EFFECT_DUMMY)
(107541, 0, 1, 967, -1885.204833984375, -2429.76904296875, 116.0196685791015625, 70961), -- Spell: 107541 (Morchok Siege Missile) Effect 0: 3 (SPELL_EFFECT_DUMMY)
(107541, 0, 2, 967, -1875.2117919921875, -2364.04345703125, 114.51123046875, 70961), -- Spell: 107541 (Morchok Siege Missile) Effect 0: 3 (SPELL_EFFECT_DUMMY)
(107541, 0, 3, 967, -1887.920166015625, -2403.9619140625, 118.9347610473632812, 70961), -- Spell: 107541 (Morchok Siege Missile) Effect 0: 3 (SPELL_EFFECT_DUMMY)
(107541, 0, 4, 967, -1867.921875, -2436.486083984375, 92.39846038818359375, 70961), -- Spell: 107541 (Morchok Siege Missile) Effect 0: 3 (SPELL_EFFECT_DUMMY)
(107541, 0, 5, 967, -1874.296875, -2416.710205078125, 60.68300247192382812, 70961), -- Spell: 107541 (Morchok Siege Missile) Effect 0: 3 (SPELL_EFFECT_DUMMY)
(107541, 0, 6, 967, -1879.6771240234375, -2384.982666015625, 79.64653778076171875, 70961), -- Spell: 107541 (Morchok Siege Missile) Effect 0: 3 (SPELL_EFFECT_DUMMY)
(107541, 0, 7, 967, -1878.9254150390625, -2384.37841796875, 91.04892730712890625, 70961), -- Spell: 107541 (Morchok Siege Missile) Effect 0: 3 (SPELL_EFFECT_DUMMY)
(107541, 0, 8, 967, -1890.2864990234375, -2381.125, 117.1066665649414062, 70961), -- Spell: 107541 (Morchok Siege Missile) Effect 0: 3 (SPELL_EFFECT_DUMMY)
(107541, 0, 9, 967, -1875.201416015625, -2366.760498046875, 52.227203369140625, 70961), -- Spell: 107541 (Morchok Siege Missile) Effect 0: 3 (SPELL_EFFECT_DUMMY)
(107541, 0, 10, 967, -1886.0347900390625, -2410.069580078125, 52.25081634521484375, 70961), -- Spell: 107541 (Morchok Siege Missile) Effect 0: 3 (SPELL_EFFECT_DUMMY)
(107541, 0, 11, 967, -1863.609375, -2421.598876953125, 125.7535171508789062, 70961); -- Spell: 107541 (Morchok Siege Missile) Effect 0: 3 (SPELL_EFFECT_DUMMY)

-- Serverside Spells
DELETE FROM `serverside_spell` WHERE `Id` IN (103642, 103529, 109678, 103172) AND `DifficultyID`=0;
INSERT INTO `serverside_spell` (`Id`, `DifficultyID`, `CategoryId`, `Dispel`, `Mechanic`, `Attributes`, `AttributesEx`, `AttributesEx2`, `AttributesEx3`, `AttributesEx4`, `AttributesEx5`, `AttributesEx6`, `AttributesEx7`, `AttributesEx8`, `AttributesEx9`, `AttributesEx10`, `AttributesEx11`, `AttributesEx12`, `AttributesEx13`, `AttributesEx14`, `AttributesEx15`, `AttributesEx16`, `Stances`, `StancesNot`, `Targets`, `TargetCreatureType`, `RequiresSpellFocus`, `FacingCasterFlags`, `CasterAuraState`, `TargetAuraState`, `ExcludeCasterAuraState`, `ExcludeTargetAuraState`, `CasterAuraSpell`, `TargetAuraSpell`, `ExcludeCasterAuraSpell`, `ExcludeTargetAuraSpell`, `CasterAuraType`, `TargetAuraType`, `ExcludeCasterAuraType`, `ExcludeTargetAuraType`, `CastingTimeIndex`, `RecoveryTime`, `CategoryRecoveryTime`, `StartRecoveryCategory`, `StartRecoveryTime`, `InterruptFlags`, `AuraInterruptFlags1`, `AuraInterruptFlags2`, `ChannelInterruptFlags1`, `ChannelInterruptFlags2`, `ProcFlags`, `ProcFlags2`, `ProcChance`, `ProcCharges`, `ProcCooldown`, `ProcBasePPM`, `MaxLevel`, `BaseLevel`, `SpellLevel`, `DurationIndex`, `RangeIndex`, `Speed`, `LaunchDelay`, `StackAmount`, `EquippedItemClass`, `EquippedItemSubClassMask`, `EquippedItemInventoryTypeMask`, `ContentTuningId`, `SpellName`, `ConeAngle`, `ConeWidth`, `MaxTargetLevel`, `MaxAffectedTargets`, `SpellFamilyName`, `SpellFamilyFlags1`, `SpellFamilyFlags2`, `SpellFamilyFlags3`, `SpellFamilyFlags4`, `DmgClass`, `PreventionType`, `AreaGroupId`, `SchoolMask`, `ChargeCategoryId`) VALUES
(103642, 0, 0, 0, 0, 0, 0x00000400, 0x00000004, 0x00020100, 0, 0x00080000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 0, 0, 0, -1, 0, 0, 0, 'Resonating Crystal', 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0),
(103529, 0, 0, 0, 0, 0xa9000000, 0x420, 0x10084004, 0x30000, 0x800080, 0xe0008, 0x3004, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 0, 0, 0, -1, 0, 0, 0, 'Beam Selection', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0),
(109678, 0, 0, 0, 0, 0x40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 21, 1, 0, 0, 0, -1, 0, 0, 0, 'Even Morchok Periodic HP Share', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0),
(103172, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, -1, 0, 0, 0, 'Create Ring', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0);

DELETE FROM `serverside_spell_effect` WHERE `SpellID` IN (103642, 103529, 109678, 103172) AND `EffectIndex`=0 AND `DifficultyID`=0;
INSERT INTO `serverside_spell_effect` (`SpellID`, `EffectIndex`, `DifficultyID`, `Effect`, `EffectAura`, `EffectAmplitude`, `EffectAttributes`, `EffectAuraPeriod`, `EffectBonusCoefficient`, `EffectChainAmplitude`, `EffectChainTargets`, `EffectItemType`, `EffectMechanic`, `EffectPointsPerResource`, `EffectPosFacing`, `EffectRealPointsPerLevel`, `EffectTriggerSpell`, `BonusCoefficientFromAP`, `PvpMultiplier`, `Coefficient`, `Variance`, `ResourceCoefficient`, `GroupSizeBasePointsCoefficient`, `EffectBasePoints`, `EffectMiscValue1`, `EffectMiscValue2`, `EffectRadiusIndex1`, `EffectRadiusIndex2`, `EffectSpellClassMask1`, `EffectSpellClassMask2`, `EffectSpellClassMask3`, `EffectSpellClassMask4`, `ImplicitTarget1`, `ImplicitTarget2`) VALUES
(103642, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 18, 0, 0, 0, 0, 25, 74),
(103529, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 25, 0),
(109678, 0, 0, 6, 226, 0, 0, 2000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0),
(103172, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 27, 0, 0, 0, 0, 0, 18, 0);

-- Texts
DELETE FROM `creature_text` WHERE `CreatureID` = 55265;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(55265, 0, 0, 'You seek to halt an avalanche. I will bury you.', 14, 0, 100, 0, 0, 26268, 56456, 0, 'Morchok to Player'),
(55265, 1, 0, 'You thought to fight me alone? The earth splits to swallow and crush you.', 14, 0, 100, 0, 0, 26288, 56457, 0, 'Morchok'),
(55265, 2, 0, 'The surface quakes...', 14, 0, 25, 0, 0, 26277, 56466, 0, 'Morchok to Morchok'),
(55265, 2, 1, 'The stone calls...', 14, 0, 25, 0, 0, 26274, 56462, 0, 'Morchok to Morchok'),
(55265, 2, 2, 'The ground shakes...', 14, 0, 25, 0, 0, 26275, 56463, 0, 'Morchok to Morchok'),
(55265, 2, 3, 'The rocks tremble...', 14, 0, 25, 0, 0, 26276, 56465, 0, 'Morchok to Morchok'),
(55265, 3, 0, '...and the black blood of the earth consumes you.', 14, 0, 25, 0, 0, 26278, 56467, 0, 'Morchok to Morchok'),
(55265, 3, 1, '...and there is no escape from the Old Gods.', 14, 0, 25, 0, 0, 26279, 56468, 0, 'Morchok to Morchok'),
(55265, 3, 2, '...and the rage of the true gods follows.', 14, 0, 25, 0, 0, 26280, 56469, 0, 'Morchok to Morchok'),
(55265, 3, 3, '...and you drown in the hate of The Master.', 14, 0, 25, 0, 0, 26281, 56470, 0, 'Morchok to Morchok'),
(55265, 4, 0, '¡%s summons a Resonating Crystal!', 41, 0, 100, 0, 0, 26283, 0, 0, 'Morchok'),
(55265, 5, 0, 'Flee, and die.', 14, 0, 50, 0, 0, 26283, 56471, 0, 'Morchok'),
(55265, 5, 1, 'Run, and perish.', 14, 0, 50, 0, 0, 26284, 56472, 0, 'Morchok'),
(55265, 6, 0, 'I am unstoppable.', 14, 0, 33, 0, 0, 26285, 56459, 0, 'Morchok'),
(55265, 6, 1, 'It was inevitable.', 14, 0, 33, 0, 0, 26286, 56460, 0, 'Morchok'),
(55265, 6, 2, 'Ground to dust.', 14, 0, 33, 0, 0, 26287, 56461, 0, 'Morchok'),
(55265, 7, 0, 'Impossible. This cannot be. The tower... must... fall...', 14, 0, 100, 0, 0, 26269, 56458, 0, 'Morchok');

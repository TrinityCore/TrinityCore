DELETE FROM `spell_proc` WHERE `SpellId`= 76672;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(76672, 0, 10, 0x0, 0x28000, 0x2000, 0, 0x1, 0x2, 0, 0, 0, 0, 0, 0);

DELETE FROM `spell_script_names` WHERE `ScriptName`= 'spell_pal_hand_of_light';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(76672,'spell_pal_hand_of_light');

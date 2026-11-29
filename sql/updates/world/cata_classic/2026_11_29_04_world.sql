DELETE FROM `spell_proc` WHERE `SpellId`= 77485;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(77485, 0, 6, 0, 0, 0, 0, 0x2, 0x2, 0, 0, 0, 0, 0, 0);

DELETE FROM `spell_script_names` WHERE `ScriptName`= 'spell_pri_echo_of_light';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(77485,'spell_pri_echo_of_light');

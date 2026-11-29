DELETE FROM `spell_proc` WHERE `SpellId`= 77222;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(77222, 0, 11, 0x1 | 0x2, 0x1000, 0, 0, 0x1, 0x2, 0, 0, 0, 0, 0, 0);

DELETE FROM `spell_script_names` WHERE `ScriptName`= 'spell_sha_elemental_overload';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(77222,'spell_sha_elemental_overload');

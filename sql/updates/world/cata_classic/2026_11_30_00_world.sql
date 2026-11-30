DELETE FROM `spell_proc` WHERE `SpellId`= 76669;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(76669, 0, 10, 0x40008000,  0x10000, 0x00044600, 0, 0x2, 0x2, 0, 0, 0, 0, 0, 0);

DELETE FROM `spell_script_names` WHERE `ScriptName`= 'spell_pal_illuminated_healing';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(76669,'spell_pal_illuminated_healing');

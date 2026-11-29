DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_pri_shadow_orb_power', 'spell_pri_shadow_orb');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(77486, 'spell_pri_shadow_orb_power'),
(77487, 'spell_pri_shadow_orb');

DELETE FROM `spell_proc` WHERE `SpellId` IN (77486, 77487);
INSERT INTO `spell_proc` (`SpellId`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `Charges`) VALUES
(77486, 6, 0x8000, 0x0, 0x40, 0x0, 0x1, 0x2, 0, 0),
(77487, 6, 0x2000, 0x0, 0x10000, 0x10000, 0x1, 0x1, 0, 1);

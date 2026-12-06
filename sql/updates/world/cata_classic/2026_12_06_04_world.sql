DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_warr_bloodthirst', 'spell_warr_bloodthirst_heal');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(23881, 'spell_warr_bloodthirst'),
(23880, 'spell_warr_bloodthirst_heal');

DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_gen_vengeance', 'spell_gen_vengeance_triggered');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(84839, 'spell_gen_vengeance'),
(84840, 'spell_gen_vengeance'),
(93098, 'spell_gen_vengeance'),
(93099, 'spell_gen_vengeance'),
(76691, 'spell_gen_vengeance_triggered');

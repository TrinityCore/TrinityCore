DELETE FROM `spell_script_names` WHERE `ScriptName` IN (
'spell_gen_plate_specialization_death_knight',
'spell_gen_plate_specialization_warrior',
'spell_gen_plate_specialization_paladin',
'spell_gen_mail_specialization_shaman',
'spell_gen_mail_specialization_hunter',
'spell_gen_leather_specialization_druid',
'spell_gen_leather_specialization_rogue');

INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(87510, 'spell_gen_plate_specialization_death_knight'),
(87509, 'spell_gen_plate_specialization_warrior'),
(87511, 'spell_gen_plate_specialization_paladin'),
(87507, 'spell_gen_mail_specialization_shaman'),
(87506, 'spell_gen_mail_specialization_hunter'),
(87505, 'spell_gen_leather_specialization_druid'),
(87504, 'spell_gen_leather_specialization_rogue');

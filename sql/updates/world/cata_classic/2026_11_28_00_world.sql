DELETE FROM `spell_learn_spell` WHERE `entry` IN (86467,87491,87492,87493,87494,87495,87496,87497,87498,87500);
DELETE FROM `spell_script_names` WHERE `ScriptName` IN (
'spell_gen_mastery_mage',
'spell_gen_mastery_druid',
'spell_gen_mastery_death_knight',
'spell_gen_mastery_hunter',
'spell_gen_mastery_paladin',
'spell_gen_mastery_priest',
'spell_gen_mastery_rogue',
'spell_gen_mastery_shaman',
'spell_gen_mastery_warlock',
'spell_gen_mastery_warrior');

INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(86467, 'spell_gen_mastery_mage'),
(87491, 'spell_gen_mastery_druid'),
(87492, 'spell_gen_mastery_death_knight'),
(87493, 'spell_gen_mastery_hunter'),
(87494, 'spell_gen_mastery_paladin'),
(87495, 'spell_gen_mastery_priest'),
(87496, 'spell_gen_mastery_rogue'),
(87497, 'spell_gen_mastery_shaman'),
(87498, 'spell_gen_mastery_warlock'),
(87500, 'spell_gen_mastery_warrior');

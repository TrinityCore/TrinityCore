DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_gen_skinning', 'spell_evo_fury_of_the_aspects', 'spell_item_bloodlust_drums');
DELETE FROM `spell_script_names` WHERE `ScriptName`= 'spell_gen_trigger_exclude_caster_aura_spell' AND `spell_id` IN (172, 1454, 2823, 20484, 20707);

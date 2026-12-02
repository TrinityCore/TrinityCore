UPDATE `creature_template_difficulty` SET `StaticFlags1`= 0x2100702, `StaticFlags2`= 0x100000, `StaticFlags3`= 0x4, `StaticFlags4`= 0x200 WHERE `Entry`= 43499;
DELETE FROM `creature_template_addon` WHERE `entry`= 43499;
INSERT INTO `creature_template_addon` (`entry`, `auras`) VALUES
(43499, '81298');

DELETE FROM `spell_script_names` WHERE `ScriptName`= 'spell_pal_consecration';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(26573, 'spell_pal_consecration');

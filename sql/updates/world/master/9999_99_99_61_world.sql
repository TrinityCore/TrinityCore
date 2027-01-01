-- Who Lurks in the Pit: native Alliance cocoon credit and summon position.
UPDATE `gameobject_template` SET `displayId`=91251, `ScriptName`='go_pit_once_per_attempt_cocoon'
WHERE `entry`=339568 AND `ScriptName` IN ('', 'go_pit_once_per_attempt_cocoon');

INSERT INTO `gameobject_template_addon` (`entry`, `flags`)
SELECT 339568, 262144 WHERE NOT EXISTS (SELECT 1 FROM `gameobject_template_addon` WHERE `entry`=339568);
UPDATE `gameobject_template_addon` SET `flags`=(`flags` & ~1) | 262144 WHERE `entry`=339568;
UPDATE `gameobject` SET `state`=1 WHERE `map`=2175 AND `id`=339568 AND `state`=0;

INSERT INTO `quest_template_addon` (`ID`)
SELECT 55639 WHERE NOT EXISTS (SELECT 1 FROM `quest_template_addon` WHERE `ID`=55639);
UPDATE `quest_template_addon` SET `ScriptName`='quest_pit_cocoon_tracking'
WHERE `ID`=55639 AND `ScriptName` IN ('', 'quest_pit_cocoon_tracking');

INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
SELECT 313324, 'spell_pit_freed_member_destination'
WHERE NOT EXISTS (SELECT 1 FROM `spell_script_names` WHERE `spell_id`=313324 AND `ScriptName`='spell_pit_freed_member_destination');

-- Who Lurks in the Pit: preserve native Alliance cocoon credit and summon.
-- Retail 71263: entry 339568, display 91251, flags 0x40000, spell 313324.
-- Existing quest objective 391939 and per-spawn tracking are retained.
UPDATE `gameobject_template` SET `displayId`=91251,`ScriptName`='go_pit_once_per_attempt_cocoon'
WHERE `entry`=339568 AND `ScriptName` IN ('','go_pit_once_per_attempt_cocoon');

INSERT IGNORE INTO `gameobject_template_addon` (`entry`,`flags`) VALUES (339568,262144);
UPDATE `gameobject_template_addon` SET `flags`=(`flags`&~1)|262144 WHERE `entry`=339568;
UPDATE `gameobject` SET `state`=1 WHERE `map`=2175 AND `id`=339568 AND `state`=0;

INSERT IGNORE INTO `quest_template_addon` (`ID`) VALUES (55639);
UPDATE `quest_template_addon` SET `ScriptName`='quest_pit_cocoon_tracking'
WHERE `ID`=55639 AND `ScriptName` IN ('','quest_pit_cocoon_tracking');

INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`)
SELECT 313324,'spell_pit_freed_member_destination'
WHERE NOT EXISTS (SELECT 1 FROM `spell_script_names`
WHERE `spell_id`=313324 AND `ScriptName`='spell_pit_freed_member_destination');

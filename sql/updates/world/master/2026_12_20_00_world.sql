-- Fix Horde Sparring Partner (166814) unselectable during quest Stand Your Ground (59927)
UPDATE `creature_template` SET `unit_flags` = 0 WHERE `entry` = 166814;

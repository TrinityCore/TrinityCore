-- Remove Alliance-only PhaseId 15276 from Geolord Grek'og ritual bunnies (155371) so summoned Horde prisoner Cork Fizzlepop (167008) is visible
UPDATE `creature` SET `PhaseId` = 0 WHERE `guid` IN (1051256, 1051265) AND `id` = 155371;

-- Set visibilityDistanceType = 4 for Cork Fizzlepop (167008) to match Alliance counterpart (154301)
UPDATE `creature_template_addon` SET `visibilityDistanceType` = 4 WHERE `entry` = 167008;

-- A Druid's Form (Alliance 59350 / Horde 59951) must be druid-only.
-- CLASS_DRUID=11, so its class mask is 1 << (11-1) = 1024.
-- Update only the class restriction; preserve existing prerequisites and all
-- other addon fields. Missing rows receive the schema defaults for those fields.
INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`) VALUES
(59350, 1024),
(59951, 1024)
ON DUPLICATE KEY UPDATE `AllowableClasses`=1024;

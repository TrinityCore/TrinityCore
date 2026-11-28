DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`= 17 AND `SourceEntry` IN (86101, 86110, 86535, 86102, 86103, 86539,  86113, 86537, 86536, 86099, 86100, 86108, 86093, 86096, 86097, 86104);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTarget`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ScriptName`) VALUES
(17, 0, 86101, 0, 0, 0, 0, 0, 'condition_plate_specialization_warrior_arms'),
(17, 0, 86110, 0, 0, 0, 0, 0, 'condition_plate_specialization_warrior_fury'),
(17, 0, 86535, 0, 0, 0, 0, 0, 'condition_plate_specialization_warrior_protection'),

(17, 0, 86102, 0, 0, 0, 0, 0, 'condition_plate_specialization_paladin_protection'),
(17, 0, 86103, 0, 0, 0, 0, 0, 'condition_plate_specialization_paladin_holy'),
(17, 0, 86539, 0, 0, 0, 0, 0, 'condition_plate_specialization_paladin_retribution'),

(17, 0, 86113, 0, 0, 0, 0, 0, 'condition_plate_specialization_death_knight_frost'),
(17, 0, 86537, 0, 0, 0, 0, 0, 'condition_plate_specialization_death_knight_blood'),
(17, 0, 86536, 0, 0, 0, 0, 0, 'condition_plate_specialization_death_knight_unholy'),

(17, 0, 86100, 0, 0, 0, 0, 0, 'condition_mail_specialization_shaman_elemental'),
(17, 0, 86099, 0, 0, 0, 0, 0, 'condition_mail_specialization_shaman_enhancement'),
(17, 0, 86108, 0, 0, 0, 0, 0, 'condition_mail_specialization_shaman_restoration'),

(17, 0, 86093, 0, 0, 0, 0, 0, 'condition_mail_specialization_druid_balance'),
(17, 0, 86096, 0, 0, 0, 0, 0, 'condition_mail_specialization_druid_feral_bear'),
(17, 0, 86097, 0, 0, 0, 0, 0, 'condition_mail_specialization_druid_feral_cat'),
(17, 0, 86104, 0, 0, 0, 0, 0, 'condition_mail_specialization_druid_restoration');

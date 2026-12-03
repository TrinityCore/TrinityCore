-- Quest-item casts on Exile's Reach use the same explicit targets as their scripts.
-- The Source17 sets below are empty at the audited 2ce3ec2 base.
-- Condition type 51 accepts current TYPEID_UNIT=5 without legacy conversion.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=17 AND `SourceGroup`=0 AND `SourceId`=0 AND `SourceEntry` IN (297415,305716,325346);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17,0,297415,0,0,51,1,5,156609,0,'',0,0,0,'','First Aid - Bjorn Stouthands'),
(17,0,297415,0,1,51,1,5,156610,0,'',0,0,0,'','First Aid - Austin Huxworth'),
(17,0,297415,0,2,51,1,5,156612,0,'',0,0,0,'','First Aid - Kee-La'),
(17,0,297415,0,3,51,1,5,166786,0,'',0,0,0,'','First Aid - Bo'),
(17,0,297415,0,4,51,1,5,166791,0,'',0,0,0,'','First Aid - Mithdran Dawntracker'),
(17,0,297415,0,5,51,1,5,166796,0,'',0,0,0,'','First Aid - Lana Jordan'),
(17,0,305716,0,0,51,1,5,156716,0,'',0,0,0,'','Re-Sizing - Wandering Boar'),
(17,0,325346,0,0,51,1,5,156716,0,'',0,0,0,'','Re-Sizing - Wandering Boar');

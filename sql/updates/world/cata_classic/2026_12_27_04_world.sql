DELETE FROM `quest_details` WHERE `ID` IN (29270 /*Time Grows Short*/, 29249 /*Planting Season*/, 78137 /*A New Beginning*/, 13411 /*Hellfire Fortifications*/, 28753 /*Doing it the Hard Way*/, 9627 /*Allegiance to the Horde*/, 9626 /*Meeting the Warchief*/, 29514 /*Herbs for Healing*/, 28571 /*Warchief's Command: Hillsbrad Foothills!*/, 9621 /*Envoy to the Horde*/, 88800 /*Warchief's Command Board*/, 88782 /*Tools for Survival*/, 29309 /*The Stuff of Legends*/, 88778 /*A New Beginning*/, 29269 /*At One*/, 29239 /*Nordrassil's Bough*/, 29254 /*Little Lasher*/, 29245 /*The Mysterious Seed*/, 27579 /*Into the Prison*/, 9499 /*Falcon Watch*/, 28746 /*Penetrating Their Defenses*/, 88785 /*Combat Training*/, 30094 /*The End Time*/, 29215 /*The Hunt Begins*/, 29308 /*Heart of Flame*/, 29285 /*Alignment*/, 29240 /*Emergency Extraction*/, 9328 /*Hero of the Sin'dorei*/, 88789 /*Talented*/);
INSERT INTO `quest_details` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `VerifiedBuild`) VALUES
(29270, 1, 1, 0, 0, 0, 500, 0, 0, 58558), -- Time Grows Short
(29249, 0, 0, 0, 0, 0, 0, 0, 0, 57564), -- Planting Season
(78137, 0, 0, 0, 0, 0, 0, 0, 0, 54737), -- A New Beginning
(13411, 1, 0, 0, 0, 0, 0, 0, 0, 54737), -- Hellfire Fortifications
(28753, 396, 396, 396, 0, 0, 500, 500, 0, 54737), -- Doing it the Hard Way
(9627, 0, 0, 0, 0, 0, 0, 0, 0, 54737), -- Allegiance to the Horde
(9626, 0, 0, 0, 0, 0, 0, 0, 0, 54670), -- Meeting the Warchief
(29514, 1, 1, 0, 0, 0, 0, 0, 0, 55056), -- Herbs for Healing
(28571, 1, 1, 1, 0, 0, 0, 0, 0, 54670), -- Warchief's Command: Hillsbrad Foothills!
(9621, 0, 0, 0, 0, 0, 0, 0, 0, 54670), -- Envoy to the Horde
(88800, 0, 0, 0, 0, 0, 0, 0, 0, 60895), -- Warchief's Command Board
(88782, 0, 0, 0, 0, 0, 0, 0, 0, 60895), -- Tools for Survival
(29309, 1, 0, 0, 0, 0, 0, 0, 0, 59734), -- The Stuff of Legends
(88778, 0, 0, 0, 0, 0, 0, 0, 0, 60895), -- A New Beginning
(29269, 0, 0, 0, 0, 0, 0, 0, 0, 58558), -- At One
(29239, 1, 1, 0, 0, 0, 1000, 0, 0, 58558), -- Nordrassil's Bough
(29254, 0, 0, 0, 0, 0, 0, 0, 0, 57564), -- Little Lasher
(29245, 0, 0, 0, 0, 0, 0, 0, 0, 57564), -- The Mysterious Seed
(27579, 0, 0, 0, 0, 0, 0, 0, 0, 55056), -- Into the Prison
(9499, 0, 0, 0, 0, 0, 0, 0, 0, 54737), -- Falcon Watch
(28746, 396, 396, 0, 0, 0, 1000, 0, 0, 54737), -- Penetrating Their Defenses
(88785, 0, 0, 0, 0, 0, 0, 0, 0, 60895), -- Combat Training
(30094, 1, 1, 1, 1, 0, 0, 0, 0, 59297), -- The End Time
(29215, 1, 0, 0, 0, 0, 0, 0, 0, 57564), -- The Hunt Begins
(29308, 1, 1, 0, 0, 0, 1000, 0, 0, 59069), -- Heart of Flame
(29285, 1, 0, 0, 0, 0, 0, 0, 0, 59069), -- Alignment
(29240, 1, 1, 0, 0, 0, 0, 0, 0, 58558), -- Emergency Extraction
(9328, 0, 0, 0, 0, 0, 0, 0, 0, 54670), -- Hero of the Sin'dorei
(88789, 0, 0, 0, 0, 0, 0, 0, 0, 60895); -- Talented

UPDATE `quest_details` SET `VerifiedBuild`=54737 WHERE `ID` IN (26873, 26872, 29086, 29021, 13973, 899, 844, 840, 26856, 8335, 8326, 10250, 10242, 28663, 28679, 25462, 25940, 28805, 28665, 28664, 28661, 28660, 28686, 28685, 28662, 28657, 28670, 28668, 28693, 28690, 28669, 26622, 26538, 26539, 26337, 26324, 26293, 27100, 26326, 27937, 26755, 26625, 26502, 27933, 27932, 27931, 26771, 26768, 27010, 26260, 26261, 26259, 26427, 26411, 26409, 27123, 28112, 25270, 29527, 29537, 28692, 28684, 28681, 28682, 28659, 28658, 28884, 28853, 26840, 26788, 26621, 26361, 26358, 26335, 26313, 26835, 26762, 26564, 26537, 27935, 27934, 26876, 26857, 26258, 26255, 26250, 26248, 26247, 26246, 26244, 27136, 26245, 27003, 13613, 895, 14045, 13988, 848, 28779, 28760, 28814, 28740, 26870, 13612, 14066, 14034, 13998, 872, 13878, 27996, 27974, 8350, 9705, 8338, 8334, 10068, 8330, 8325, 10213, 29567, 29568, 29570, 29530, 29536, 28698, 28695, 28815, 28741, 28738, 28783, 28852, 28854, 26830, 26784, 26786, 26549, 28849, 26372, 26314, 26312, 26770, 27126, 28866, 27007, 26251, 26484, 26413, 26410, 27203, 28105, 27922, 25328, 13615, 13618, 29090, 858, 891, 865, 881, 26858, 27998, 27988, 8472, 9704, 8328, 29691, 10538, 29593, 29535, 28683, 25901, 25492, 3861, 28781, 26798, 26619, 26540, 26608, 26388, 26374, 26294, 27938, 26836, 26792, 26791, 26834, 26632, 26591, 26501, 26500, 26499, 26861, 26766, 27061, 26256, 26254, 26249, 27135, 28134, 27924, 27923, 25576, 25332, 26862, 8347, 8327, 28737, 28735);
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29087;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29111;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29110;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29109;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29095;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29024;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=14067;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=14038;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=866;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=851;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=880;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=13971;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9359;
UPDATE `quest_details` SET `VerifiedBuild`=54901 WHERE `ID` IN (9133, 8477, 9135, 9134, 9130, 9067, 29464);
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9258;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9062;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=8475;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9352;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=8488;
UPDATE `quest_details` SET `EmoteDelay2`=100, `VerifiedBuild`=54901 WHERE `ID`=8487; -- Corrupted Soil
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=59346 WHERE `ID`=30104; -- Documenting the Timeways
UPDATE `quest_details` SET `VerifiedBuild`=57359 WHERE `ID` IN (29201, 29127, 29196, 29179, 29304, 29247, 29164, 29126, 29165, 29199, 29197, 29138, 29128, 29125, 29198, 29195, 29143);
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29241;
UPDATE `quest_details` SET `VerifiedBuild`=55056 WHERE `ID` IN (7926, 29506, 29464, 29433);
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27380;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27378;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27376;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27303;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27302;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27300;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27839;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28291;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27632;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27187;
UPDATE `quest_details` SET `Emote2`=5, `VerifiedBuild`=54737 WHERE `ID`=25560; -- Egg Wave
UPDATE `quest_details` SET `Emote2`=5, `VerifiedBuild`=54737 WHERE `ID`=25764; -- Egg Hunt
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25763; -- The Codex of Shadows
UPDATE `quest_details` SET `Emote2`=273, `VerifiedBuild`=54737 WHERE `ID`=25746; -- Sethria's Brood
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25665; -- A Plea From Beyond
UPDATE `quest_details` SET `Emote2`=5, `VerifiedBuild`=54737 WHERE `ID`=25656; -- Scrambling for Eggs
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25520; -- An Ancient Awakens
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25514; -- Breaking the Bonds
UPDATE `quest_details` SET `Emote2`=2, `VerifiedBuild`=54737 WHERE `ID`=25510; -- Tortolla Speaks
UPDATE `quest_details` SET `Emote2`=25, `VerifiedBuild`=54737 WHERE `ID`=25507; -- Hell's Shells
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25490; -- Smashing Through Ashes
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25411; -- A New Master
UPDATE `quest_details` SET `Emote2`=25, `VerifiedBuild`=54737 WHERE `ID`=25382; -- Disrupting the Rituals
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27718;
UPDATE `quest_details` SET `VerifiedBuild`=54647 WHERE `ID` IN (9277, 9207, 9193, 9173, 9199, 9134, 9140, 9139, 9276, 9135, 9212, 9214, 9146);
UPDATE `quest_details` SET `VerifiedBuild`=60895 WHERE `ID`=27003;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29253;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29252;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29241;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29150;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29213;
UPDATE `quest_details` SET `VerifiedBuild`=54525 WHERE `ID` IN (24627, 24468, 14405, 14401, 14400, 14399, 14406, 14382, 14367, 14336, 14313, 24646, 24578, 24501, 24484, 24483, 24438, 14465, 14404, 14395, 14386, 14366, 14321, 14320, 24673, 24628, 24616, 24495, 14412, 14397, 14396, 14369, 24593, 24617, 24472, 14466, 14416, 14403, 14398, 14368, 14348, 14347);
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54525 WHERE `ID`=14218; -- By Blood and Ash
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54525 WHERE `ID`=14157; -- Old Divisions
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=25477;
UPDATE `quest_details` SET `Emote2`=397 WHERE `ID`=25944;
UPDATE `quest_details` SET `Emote2`=397 WHERE `ID`=25944;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28486;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28483;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28480;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27760;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28561;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=28403;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=28272;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=28271;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=28195;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28187;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=28002;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=27969;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=27950;
UPDATE `quest_details` SET `VerifiedBuild`=57564 WHERE `ID` IN (29139, 29128, 29123, 29134, 29179, 29138, 29122, 29141, 29126, 29125, 29135, 29210, 29159, 29137, 29101, 29299, 29160, 29192, 29205, 29248, 29129);
UPDATE `quest_details` SET `VerifiedBuild`=55141 WHERE `ID` IN (11972, 11971, 11922, 29036, 11886, 11915, 11923, 11966);
UPDATE `quest_details` SET `Emote2`=274 WHERE `ID`=28133;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=28123;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=27929;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=27584;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=28717; -- Warchief's Command: Twilight Highlands!
UPDATE `quest_details` SET `Emote2`=6 WHERE `ID`=27953;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28502;
UPDATE `quest_details` SET `Emote2`=5, `VerifiedBuild`=54737 WHERE `ID`=25381; -- Fighting Fire With ... Anything
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25617; -- Into the Maw!
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25301; -- Mastering Puppets
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25279; -- The Shrine Reclaimed
UPDATE `quest_details` SET `Emote2`=274, `VerifiedBuild`=54737 WHERE `ID`=25234; -- In the Rear With the Gear
UPDATE `quest_details` SET `Emote2`=274, `VerifiedBuild`=54737 WHERE `ID`=25233; -- End of the Supply Line
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25424; -- Return to Alysra
UPDATE `quest_details` SET `VerifiedBuild`=55639 WHERE `ID` IN (24902, 24676, 24674, 24628, 24501, 24472, 24438, 14398, 14397, 14386, 14367, 14366, 14321, 14320, 14313, 24675, 24575, 24673, 24495, 24484, 14465, 14416, 14396, 14368, 14382, 14369, 14336, 29156, 24681, 24678, 24904, 24646, 24616, 14405, 14399, 14406, 14348, 14347, 26706, 24672, 14466, 14401, 14403, 14395, 24602, 24920, 24677, 24627, 24617, 14400, 24592, 24593, 24578, 24468, 29102, 29100, 24680, 24679, 24903, 24483, 14412, 14404);
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14221; -- Never Surrender, Sometimes Retreat
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14218; -- By Blood and Ash
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14212; -- Sacrifices
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28517;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14221; -- Never Surrender, Sometimes Retreat
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14218; -- By Blood and Ash
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14293; -- Save Krennan Aranas
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14157; -- Old Divisions
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29452;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9253;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9252;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9404;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9363;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=8479;
UPDATE `quest_details` SET `EmoteDelay2`=500, `VerifiedBuild`=54901 WHERE `ID`=8894; -- Cleaning up the Grounds
UPDATE `quest_details` SET `EmoteDelay2`=1000, `VerifiedBuild`=54901 WHERE `ID`=9394; -- Where's Wyllithen?
UPDATE `quest_details` SET `EmoteDelay2`=500, `EmoteDelay3`=500, `VerifiedBuild`=54901 WHERE `ID`=8888; -- The Magister's Apprentice
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=57359 WHERE `ID`=29181; -- Druids of the Talon
UPDATE `quest_details` SET `Emote2`=396, `VerifiedBuild`=57359 WHERE `ID`=29200; -- Leyara
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29252;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29242;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27506;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27377;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28561;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28277;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=27549;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=27196;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=27179;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25372; -- Aessina's Miracle
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25842; -- Firefight
UPDATE `quest_details` SET `Emote2`=274, `VerifiedBuild`=54737 WHERE `ID`=25832; -- Return to Aviana
UPDATE `quest_details` SET `Emote2`=5, `VerifiedBuild`=54737 WHERE `ID`=25560; -- Egg Wave
UPDATE `quest_details` SET `Emote2`=5, `VerifiedBuild`=54737 WHERE `ID`=25523; -- Flight in the Firelands
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25810; -- The Hatchery Must Burn
UPDATE `quest_details` SET `Emote2`=273, `VerifiedBuild`=54737 WHERE `ID`=25663; -- An Offering for Aviana
UPDATE `quest_details` SET `Emote2`=5, `VerifiedBuild`=54737 WHERE `ID`=25493; -- Fresh Bait
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25408; -- Seeds of Their Demise
UPDATE `quest_details` SET `Emote2`=274, `VerifiedBuild`=54737 WHERE `ID`=25404; -- If You're Not Against Us...
UPDATE `quest_details` SET `Emote2`=25 WHERE `ID`=28170;
UPDATE `quest_details` SET `Emote2`=11 WHERE `ID`=28151;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25323; -- Flamebreaker
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25574; -- Flames from Above
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25317; -- Protect the World Tree
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9151;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9215;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9174;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29133;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29120;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29115;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29105;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54525 WHERE `ID`=14222; -- Last Stand
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54525 WHERE `ID`=14221; -- Never Surrender, Sometimes Retreat
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54525 WHERE `ID`=24930; -- While You're At It
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55056 WHERE `ID`=25360; -- Crabby Patrons
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=25377;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=25947;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28520;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27779;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27778;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27761;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27777;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28501;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28499;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28498;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28250;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28622;
UPDATE `quest_details` SET `Emote2`=6 WHERE `ID`=28621;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28497;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=28482;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=28402;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=28367;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=28363;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=28350;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=28274;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28267;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=27950;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27941;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=59297 WHERE `ID`=30097; -- Archival Purposes
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27951;
UPDATE `quest_details` SET `Emote2`=274 WHERE `ID`=27750;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=27690;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=27586;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27607;
UPDATE `quest_details` SET `Emote2`=25 WHERE `ID`=28293;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27059;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28141;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28145;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27718;
UPDATE `quest_details` SET `Emote2`=5, `VerifiedBuild`=54737 WHERE `ID`=25354; -- Sweeping the Shelf
UPDATE `quest_details` SET `Emote2`=25, `VerifiedBuild`=54737 WHERE `ID`=25297; -- From the Mouth of Madness
UPDATE `quest_details` SET `Emote2`=274, `VerifiedBuild`=54737 WHERE `ID`=25269; -- The Voice of Lo'Gosh
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25584; -- The Return of the Ancients
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29225;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14294; -- Time to Regroup
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14159; -- The Rebel Lord's Arsenal
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=26129; -- Brothers In Arms
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=28850; -- The Prison Rooftop
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=24930; -- While You're At It
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14157; -- Old Divisions
UPDATE `quest_details` SET `Emote2`=2 WHERE `ID`=26385;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14222; -- Last Stand
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=26129; -- Brothers In Arms
UPDATE `quest_details` SET `VerifiedBuild`=57916 WHERE `ID`=29464;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=876;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=875;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29094;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=14004;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29027;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=29026;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=14003;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29023;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29022;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=863;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=14073;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=905;
UPDATE `quest_details` SET `Emote2`=6 WHERE `ID`=14072;
UPDATE `quest_details` SET `Emote2`=6 WHERE `ID`=14072;
UPDATE `quest_details` SET `Emote2`=273 WHERE `ID`=13995;
UPDATE `quest_details` SET `Emote2`=273 WHERE `ID`=13969;
UPDATE `quest_details` SET `Emote2`=274 WHERE `ID`=13963;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=13961;
UPDATE `quest_details` SET `Emote2`=25, `VerifiedBuild`=54737 WHERE `ID`=25460; -- The Earth Rises
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27721;
UPDATE `quest_details` SET `EmoteDelay2`=1000, `VerifiedBuild`=54647 WHERE `ID`=9171; -- Culinary Crunch
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9150;
UPDATE `quest_details` SET `EmoteDelay2`=1000, `VerifiedBuild`=54647 WHERE `ID`=9275; -- A Little Dash of Seasoning
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9216;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9152;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29088;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29112;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=867;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29094;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29089;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=14042;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=14042;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=14068;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=26769;
UPDATE `quest_details` SET `Emote2`=11 WHERE `ID`=14063;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=13999;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=850;
UPDATE `quest_details` SET `Emote2`=25 WHERE `ID`=13949;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9076;
UPDATE `quest_details` SET `EmoteDelay2`=500, `EmoteDelay3`=500, `VerifiedBuild`=54901 WHERE `ID`=8886; -- Grimscale Pirates!
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9066;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9358;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=8491;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9119;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=8463;
UPDATE `quest_details` SET `Emote3`=0, `VerifiedBuild`=54737 WHERE `ID`=8346; -- Thirst Unending
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9148;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9360;
UPDATE `quest_details` SET `EmoteDelay2`=500, `VerifiedBuild`=54901 WHERE `ID`=8890; -- Word from the Spire
UPDATE `quest_details` SET `EmoteDelay2`=500, `EmoteDelay3`=500, `VerifiedBuild`=54901 WHERE `ID`=8889; -- Deactivating the Spire
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=8476;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=59346 WHERE `ID`=30105; -- The Twilight Prophet
UPDATE `quest_details` SET `VerifiedBuild`=59346 WHERE `ID` IN (30101, 30103, 30098, 30099);
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=57359 WHERE `ID`=29214; -- The Shadow Wardens
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27505;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28533;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27738;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28276;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=27549;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27541;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=27511;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27176;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27141;
UPDATE `quest_details` SET `Emote2`=5, `VerifiedBuild`=54737 WHERE `ID`=25544; -- Wave Two
UPDATE `quest_details` SET `Emote2`=5, `VerifiedBuild`=54737 WHERE `ID`=25761; -- Disassembly
UPDATE `quest_details` SET `Emote2`=388, `VerifiedBuild`=54737 WHERE `ID`=25731; -- A Bird in Hand
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25519; -- Children of Tortolla
UPDATE `quest_details` SET `Emote2`=273, `VerifiedBuild`=54737 WHERE `ID`=25491; -- Durable Seeds
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=29066; -- Good News... and Bad News
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25392; -- Oh, Deer!
UPDATE `quest_details` SET `Emote2`=2, `VerifiedBuild`=54737 WHERE `ID`=25412; -- The Name Never Spoken
UPDATE `quest_details` SET `Emote2`=274, `VerifiedBuild`=54737 WHERE `ID`=25385; -- Save the Wee Animals
UPDATE `quest_details` SET `Emote2`=18 WHERE `ID`=65610;
UPDATE `quest_details` SET `Emote2`=25 WHERE `ID`=28147;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25430; -- Emerald Allies
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25464; -- The Return of Baron Geddon
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25472; -- The Flameseer's Staff
UPDATE `quest_details` SET `Emote2`=18 WHERE `ID`=65610;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25370; -- Inciting the Elements
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=25316;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28790;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27718;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9149;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9143;
UPDATE `quest_details` SET `EmoteDelay2`=1000, `VerifiedBuild`=54647 WHERE `ID`=9138; -- Suncrown Village
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29153;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29124;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29114;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29103;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54525 WHERE `ID`=14294; -- Time to Regroup
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54525 WHERE `ID`=14293; -- Save Krennan Aranas
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54525 WHERE `ID`=14159; -- The Rebel Lord's Arsenal
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54525 WHERE `ID`=14154; -- By the Skin of His Teeth
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=25936;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=25929;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=25371;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=25949;
UPDATE `quest_details` SET `Emote2`=275 WHERE `ID`=25948;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=25946;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=25943;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=25942;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27755;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28623;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28250;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=28654;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=28612;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27748;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28613;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28353;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=28351;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=28194;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=28193;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27940;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27048;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=59297 WHERE `ID`=30096; -- Murozond
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28043;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=27375;
UPDATE `quest_details` SET `Emote2`=6 WHERE `ID`=27955;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=27375;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27954;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=27947;
UPDATE `quest_details` SET `Emote2`=274 WHERE `ID`=27945;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=27747;
UPDATE `quest_details` SET `Emote2`=11 WHERE `ID`=27606;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27041;
UPDATE `quest_details` SET `Emote2`=25, `VerifiedBuild`=54737 WHERE `ID`=25599; -- Cindermaul, the Portal Master
UPDATE `quest_details` SET `Emote2`=5, `VerifiedBuild`=54737 WHERE `ID`=25575; -- Forged of Shadow and Flame
UPDATE `quest_details` SET `Emote2`=25, `VerifiedBuild`=54737 WHERE `ID`=25355; -- Lightning in a Bottle
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25298; -- Free Your Mind, the Rest Follows
UPDATE `quest_details` SET `Emote2`=5, `VerifiedBuild`=54737 WHERE `ID`=25300; -- The Eye of Twilight
UPDATE `quest_details` SET `Emote2`=274, `VerifiedBuild`=54737 WHERE `ID`=25255; -- Harrying the Hunters
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25325; -- Through the Dream
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25324; -- A Prisoner of Interest
UPDATE `quest_details` SET `VerifiedBuild`=54481 WHERE `ID`=2158;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14222; -- Last Stand
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14293; -- Save Krennan Aranas
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14204; -- From the Shadows
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14154; -- By the Skin of His Teeth
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14214; -- Message to Greymane
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14204; -- From the Shadows
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14159; -- The Rebel Lord's Arsenal
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=28850; -- The Prison Rooftop
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29015;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=869;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=14050;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=14057;
UPDATE `quest_details` SET `Emote2`=25 WHERE `ID`=14056;
UPDATE `quest_details` SET `Emote2`=388 WHERE `ID`=14052;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=887;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=4021;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=855;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=852;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=877;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=903;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=845;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=26878;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=870;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=13970;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=8480;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=8892;
UPDATE `quest_details` SET `EmoteDelay2`=1000, `EmoteDelay3`=1000, `VerifiedBuild`=54901 WHERE `ID`=9395; -- Saltheril's Haven
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9064;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=8490;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9147;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9255;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=8891;
UPDATE `quest_details` SET `Emote2`=6, `VerifiedBuild`=59346 WHERE `ID`=30102; -- The Hour of Twilight
UPDATE `quest_details` SET `Emote2`=25, `VerifiedBuild`=57359 WHERE `ID`=29145; -- Opening the Door
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29253;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29175;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27504;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27379;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27301;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27299;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27707;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27517;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=27196;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=27993;
UPDATE `quest_details` SET `Emote2`=275, `VerifiedBuild`=54737 WHERE `ID`=25525; -- Wave One
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25830; -- The Last Living Lorekeeper
UPDATE `quest_details` SET `Emote2`=2, `VerifiedBuild`=54737 WHERE `ID`=25807; -- An Ancient Reborn
UPDATE `quest_details` SET `Emote2`=273, `VerifiedBuild`=54737 WHERE `ID`=25795; -- Return to the Shrine
UPDATE `quest_details` SET `Emote2`=25, `VerifiedBuild`=54737 WHERE `ID`=25776; -- Sethria's Demise
UPDATE `quest_details` SET `Emote2`=274, `VerifiedBuild`=54737 WHERE `ID`=25758; -- A Gap in Their Armor
UPDATE `quest_details` SET `Emote2`=273, `VerifiedBuild`=54737 WHERE `ID`=25740; -- Fact-Finding Mission
UPDATE `quest_details` SET `Emote2`=5, `VerifiedBuild`=54737 WHERE `ID`=25664; -- A Prayer and a Wing
UPDATE `quest_details` SET `Emote2`=274, `VerifiedBuild`=54737 WHERE `ID`=25655; -- The Wormwing Problem
UPDATE `quest_details` SET `Emote2`=273, `VerifiedBuild`=54737 WHERE `ID`=25502; -- Prepping the Soil
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25428; -- Black Heart of Flame
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29175;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29242;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29152;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29151;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29131;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29121;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29116;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=29104;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54525 WHERE `ID`=14212; -- Sacrifices
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54525 WHERE `ID`=14214; -- Message to Greymane
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54525 WHERE `ID`=14204; -- From the Shadows
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54525 WHERE `ID`=26129; -- Brothers In Arms
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54525 WHERE `ID`=28850; -- The Prison Rooftop
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=27685;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=25941;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28500;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28633;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28404;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=28363;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=28352;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=28273;
UPDATE `quest_details` SET `Emote2`=396 WHERE `ID`=28269;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=27990;
UPDATE `quest_details` SET `Emote2`=6 WHERE `ID`=27943;
UPDATE `quest_details` SET `Emote2`=274 WHERE `ID`=28041;
UPDATE `quest_details` SET `Emote2`=5 WHERE `ID`=27583;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27718;
UPDATE `quest_details` SET `Emote2`=25 WHERE `ID`=27005;
UPDATE `quest_details` SET `Emote2`=6 WHERE `ID`=27008;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=28557;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=27722;
UPDATE `quest_details` SET `Emote2`=25, `VerifiedBuild`=54737 WHERE `ID`=25630; -- The Fires of Mount Hyjal
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25612; -- Return from the Firelands
UPDATE `quest_details` SET `Emote2`=274, `VerifiedBuild`=54737 WHERE `ID`=25600; -- Forgemaster Pyrendius
UPDATE `quest_details` SET `Emote2`=5, `VerifiedBuild`=54737 WHERE `ID`=25577; -- Crushing the Cores
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25312; -- Return to Duskwhisper
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25303; -- Elementary!
UPDATE `quest_details` SET `Emote2`=273, `VerifiedBuild`=54737 WHERE `ID`=25277; -- Cleaning House
UPDATE `quest_details` SET `Emote2`=5, `VerifiedBuild`=54737 WHERE `ID`=25272; -- Lycanthoth the Corruptor
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25578; -- Return to Nordrassil
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14214; -- Message to Greymane
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14212; -- Sacrifices
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14294; -- Time to Regroup
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=14154; -- By the Skin of His Teeth
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=55639 WHERE `ID`=24930; -- While You're At It
UPDATE `quest_details` SET `Emote2`=6 WHERE `ID`=9402;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9144;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=8473;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9254;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9256;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=8483;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=8482;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=8486;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=8895;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=8468;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=59346 WHERE `ID`=30100; -- The Vainglorious
UPDATE `quest_details` SET `Emote2`=273 WHERE `ID`=28166;
UPDATE `quest_details` SET `Emote2`=0, `VerifiedBuild`=54737 WHERE `ID`=25319; -- War on the Twilight's Hammer
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9155;
UPDATE `quest_details` SET `EmoteDelay2`=1000, `VerifiedBuild`=54647 WHERE `ID`=9192; -- Trouble at the Underlight Mines
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9161;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9158;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9157;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9218;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=9156;
UPDATE `quest_details` SET `Emote2`=0 WHERE `ID`=26201;

DELETE FROM `quest_request_items` WHERE `ID` IN (28683 /*Thinning the Brood*/, 28663 /*D-Block*/, 29537 /*Mind the Gap*/, 29536 /*Heart of Rage*/, 29506 /*A Fizzy Fusion*/, 29309 /*The Stuff of Legends*/, 29308 /*Heart of Flame*/, 29285 /*Alignment*/, 29270 /*Time Grows Short*/, 29234 /*Delegation*/, 29210 /*Enduring the Heat*/, 29192 /*The Wardens are Watching*/, 29159 /*Pyrorachnophobia*/, 29127 /*Rage Against the Flames*/, 29126 /*The Power of Malorne*/);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `EmoteOnCompleteDelay`, `EmoteOnIncompleteDelay`, `CompletionText`, `VerifiedBuild`) VALUES
(28683, 0, 0, 0, 0, 'Any luck with those spiders?', 55639), -- Thinning the Brood
(28663, 0, 0, 0, 0, 'Are the demons gone yet?  We are waiting on you, $n.  Let me know when you are done.', 55639), -- D-Block
(29537, 0, 6, 0, 0, 'Yes? What is it?', 55639), -- Mind the Gap
(29536, 0, 396, 0, 0, 'Every moment you spend here is a moment we don\'t have the information we need.', 55639), -- Heart of Rage
(29506, 6, 0, 0, 0, 'How\'s that moonberry fizz coming?', 0), -- A Fizzy Fusion
(29309, 0, 0, 0, 0, 'Behold! Dragonwrath, Tarecgosa\'s Rest.', 0), -- The Stuff of Legends
(29308, 0, 0, 0, 0, 'A fine day for a ceremony. Don\'t you think, $n?', 0), -- Heart of Flame
(29285, 0, 0, 0, 0, 'It is done, $c.', 0), -- Alignment
(29270, 0, 0, 0, 0, 'It is good to see you again, $n.', 0), -- Time Grows Short
(29234, 0, 0, 0, 0, 'Were you able to recover Nordrassil\'s Bough, $c?', 0), -- Delegation
(29210, 0, 1, 0, 0, 'You must destroy the runes! Hurry!', 55639), -- Enduring the Heat
(29192, 0, 0, 0, 0, 'The Druids of the Flame have gone beyond redemption. Now they will answer to us for their crimes.', 55639), -- The Wardens are Watching
(29159, 0, 0, 0, 0, 'We cannot move the battle forward until we\'ve cleared the area of Beth\'tilac\'s vile spawn.', 55639), -- Pyrorachnophobia
(29127, 0, 0, 0, 0, 'There isn\'t time to waste, $r.', 55639), -- Rage Against the Flames
(29126, 0, 0, 0, 0, 'Yes?', 55639); -- The Power of Malorne

UPDATE `quest_request_items` SET `EmoteOnComplete`=0, `CompletionText`='You\'ve come to see me, blood elf?  Speak and be quick, young lady.  I\'ve no time for the formalities of your race.' WHERE `ID`=9626; -- Meeting the Warchief
UPDATE `quest_request_items` SET `EmoteOnComplete`=0 WHERE `ID` IN (9621, 9328);

UPDATE `quest_request_items` SET `EmoteOnComplete`=6, `EmoteOnIncomplete`=6, `VerifiedBuild`=55639 WHERE `ID`=29593; -- Hitting Them Where It Hurts
UPDATE `quest_request_items` SET `EmoteOnComplete`=5, `EmoteOnIncomplete`=5, `VerifiedBuild`=55639 WHERE `ID`=29535; -- Make Them Bleed
UPDATE `quest_request_items` SET `EmoteOnComplete`=6, `EmoteOnIncomplete`=6, `VerifiedBuild`=55639 WHERE `ID`=29530; -- Demons in the Citadel
UPDATE `quest_request_items` SET `EmoteOnComplete`=396, `EmoteOnIncomplete`=396, `VerifiedBuild`=55639 WHERE `ID`=29527; -- War on the Ramparts
UPDATE `quest_request_items` SET `EmoteOnComplete`=6 WHERE `ID` IN (29514, 29464);
UPDATE `quest_request_items` SET `EmoteOnComplete`=1 WHERE `ID`=29214; -- The Shadow Wardens

DELETE FROM `creature_queststarter` WHERE (`id`=3328 AND `quest` IN (88800,88782,88785,88789));
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(3328, 88800, 60895), -- Warchief's Command Board offered by Ormok
(3328, 88782, 60895), -- Tools for Survival offered by Ormok
(3328, 88785, 60895), -- Combat Training offered by Ormok
(3328, 88789, 60895); -- Talented offered by Ormok

DELETE FROM `quest_template` WHERE `ID` IN (27127 /*Fired Up and Not So Good To Go.*/, 78224 /*Talented*/, 27209 /*This Blows*/, 29480 /*Banners, Banners Everywhere!*/, 26990 /*Water They Up To?*/, 8389 /*Battle of Warsong Gulch*/);
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `QuestScalingFactionGroup`, `QuestMaxScalingLevel`, `QuestPackageID`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardXPMultiplier`, `RewardMoneyDifficulty`, `RewardMoneyMultiplier`, `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `RewardArtifactXPDifficulty`, `RewardArtifactXPMultiplier`, `RewardArtifactCategoryID`, `Flags`, `FlagsEx`, `FlagsEx2`, `RewardSkillLineID`, `RewardNumSkillUps`, `PortraitGiver`, `PortraitGiverMount`, `PortraitGiverModelSceneID`, `PortraitTurnIn`, `RewardItem1`, `RewardItem2`, `RewardItem3`, `RewardItem4`, `RewardAmount1`, `RewardAmount2`, `RewardAmount3`, `RewardAmount4`, `ItemDrop1`, `ItemDrop2`, `ItemDrop3`, `ItemDrop4`, `ItemDropQuantity1`, `ItemDropQuantity2`, `ItemDropQuantity3`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemID2`, `RewardChoiceItemID3`, `RewardChoiceItemID4`, `RewardChoiceItemID5`, `RewardChoiceItemID6`, `RewardChoiceItemQuantity1`, `RewardChoiceItemQuantity2`, `RewardChoiceItemQuantity3`, `RewardChoiceItemQuantity4`, `RewardChoiceItemQuantity5`, `RewardChoiceItemQuantity6`, `RewardChoiceItemDisplayID1`, `RewardChoiceItemDisplayID2`, `RewardChoiceItemDisplayID3`, `RewardChoiceItemDisplayID4`, `RewardChoiceItemDisplayID5`, `RewardChoiceItemDisplayID6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`, `RewardTitle`, `RewardArenaPoints`, `RewardFactionID1`, `RewardFactionID2`, `RewardFactionID3`, `RewardFactionID4`, `RewardFactionID5`, `RewardFactionValue1`, `RewardFactionValue2`, `RewardFactionValue3`, `RewardFactionValue4`, `RewardFactionValue5`, `RewardFactionCapIn1`, `RewardFactionCapIn2`, `RewardFactionCapIn3`, `RewardFactionCapIn4`, `RewardFactionCapIn5`, `RewardFactionOverride1`, `RewardFactionOverride2`, `RewardFactionOverride3`, `RewardFactionOverride4`, `RewardFactionOverride5`, `RewardFactionFlags`, `AreaGroupID`, `TimeAllowed`, `AllowableRaces`, `Expansion`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RewardCurrencyID1`, `RewardCurrencyID2`, `RewardCurrencyID3`, `RewardCurrencyID4`, `RewardCurrencyQty1`, `RewardCurrencyQty2`, `RewardCurrencyQty3`, `RewardCurrencyQty4`, `PortraitGiverText`, `PortraitGiverName`, `PortraitTurnInText`, `PortraitTurnInName`, `AcceptedSoundKitID`, `CompleteSoundKitID`, `VerifiedBuild`) VALUES
(27127, 2, 80, 0, 255, 0, 78, -23, 0, 0, 0, 5, 1, 5, 1, 83520, 0, 0, 0, 0, 1, 0, 0x0, 0x0, 0x0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 0, 0, 0, 946, 0, 'Fired Up and Not So Good To Go.', 'Slay Grand Ambassador Flamelash and inform Blood Guard Kang in Orgrimmar.', 'Dark Irons? Cho\'gall?! We\'ll show them what becomes of those who attack Orgrimmar.$B$BLet us attack! We\'ll hurl their limbless corpses into the magma they so adore.$B$BYou\'ll tell Blood Guard Kang what\'s happened here when we\'re done, yes? Doubtless I\'ll need to spend time organizing the repair of the city...', '', 'Inform Blood Guard Kang in Orgrimmar of Grand Ambassador Flamelash\'s death.', 0, 0, 0, 0, 0, 0, 0, 0, '', '', '', '', 890, 878, 58158), -- Fired Up and Not So Good To Go.
(78224, 2, 80, 0, 255, 0, 80, 4342, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0x2100008, 0x0, 0x0, 0, 0, 0, 0, 0, 0, 210047, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 0, 0, 0, 12261800583900083122, 2, 'Talented', 'Activate the Talents interface and allocate 5 Talent Points.', 'Every $C makes use of different abilities, talents and capabilities. We differ from each other in that we have unique interests and inclinations.
\n
\nWhen you level up in power, you can enhance and specialize your abilities through your talents, without the instruction of a trainer.
\n
\nIf you change your mind on these talents, you can speak with a $C trainer to rework them.', '', '', 0, 0, 0, 0, 0, 0, 0, 0, '', '', '', '', 890, 878, 58158), -- Talented
(27209, 2, 80, 0, 255, 0, 78, -23, 0, 0, 0, 5, 1, 5, 1, 83512, 0, 0, 0, 0, 1, 0, 0x0, 0x0, 0x0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 0, 0, 0, 946, 0, 'This Blows', 'Slay Prince Sarsarun and inform Hamuul Runetotem in Thunder Bluff.', 'So. This is what evil lies behind the attacks on fair Thunder Bluff.$B$BLet us move forward. It is time to put an end to this abomination.$B$BTell Hamuul Runetotem what has happened here upon our return; I\'ll need to oversee the return of my people, repairs, and the like.', '', 'Inform Hamuul Runetotem in Thunder Bluff of Prince Sarsarun\'s death.', 0, 0, 0, 0, 0, 0, 0, 0, '', '', '', '', 890, 878, 58158), -- This Blows
(29480, 2, -1, 0, 255, 0, 1, 215, 0, 0, 0, 5, 1, 0, 1, 0, 0, 0, 72048, 0, 1, 0, 0x20000, 0x0, 0x0, 197, 5, 0, 0, 0, 0, 71083, 0, 0, 0, 1, 0, 0, 0, 0, 72049, 72048, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 909, 0, 0, 0, 0, 5, 0, 0, 0, 0, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 0, 0, 0, 946, 0, 'Banners, Banners Everywhere!', 'Use the Darkmoon Banner Kit to construct a Darkmoon Banner, then set it up in a pile of Loose Stones on Thunder Bluff\'s central rise.', 'Isn\'t it wonderful to see Darkmoon banners everywhere? It\'s my favorite part of setting up, but we have so many old and tattered ones that need to be replaced.$B$BIf you\'ve some skill with a needle and thread, would you mind making a banner from this kit and putting it up in some loose stone on the central rise in Thunder Bluff?$B$BYou can get the rest of the supplies you\'ll need from Shadi Mistrunner on the central rise of Thunder Bluff.', '', 'Return to Selina Dourman at the Darkmoon Faire.', 515, 0, 0, 0, 2, 0, 0, 0, '', '', '', '', 890, 878, 54737), -- Banners, Banners Everywhere!
(26990, 2, 80, 0, 255, 0, 78, -23, 0, 0, 0, 5, 1, 5, 1, 83512, 0, 0, 0, 0, 1, 0, 0x0, 0x0, 0x0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 0, 0, 0, 946, 0, 'Water They Up To?', 'Slay Kai\'ju Gahz\'rilla and inform Hamuul Runetotem in Thunder Bluff.', 'It appears that the Sandfury trolls are working with the Twilight\'s Hammer.$B$BNo matter. That foul witch won\'t be sending her monster to MY city.$B$BCome, brave ones! We\'ll slick the sand with their gore and return home triumphant. Tell Hamuul Runetotem what\'s happened here when we\'ve gotten back; I\'ll need to oversee the return of the citizenry, repairs, and so on.', '', 'Inform Hamuul Runetotem in Thunder Bluff of Kai\'ju Gahz\'rilla\'s death.', 0, 0, 0, 0, 0, 0, 0, 0, '', '', '', '', 890, 878, 58158), -- Water They Up To?
(8389, 0, 19, 0, 19, 0, 10, 3277, 41, 0, 0, 3, 1, 0, 1, 24960, 0, 0, 0, 0, 1, 0, 0x108, 0x0, 0x0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 889, 0, 0, 0, 0, 3, 0, 0, 0, 0, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 1, 0, 0, 18446744073709551615, 0, 'Battle of Warsong Gulch', '', '', '', 'Return to Horde Warbringer.', 0, 0, 0, 0, 0, 0, 0, 0, '', '', '', '', 890, 878, 54737); -- Battle of Warsong Gulch

UPDATE `quest_template` SET `VerifiedBuild`=55056 WHERE `ID` IN (7581, 7582, 257);
UPDATE `quest_template` SET `VerifiedBuild`=57564 WHERE `ID`=11974;
UPDATE `quest_template` SET `VerifiedBuild`=54737 WHERE `ID` IN (8432, 8431, 8434);
UPDATE `quest_template` SET `QuestDescription`='Every $C makes use of different abilities, talents and capabilities. We differ from each other in that we have unique interests and inclinations.
\n
\nWhen you level up in power, you can enhance and specialize your abilities through your talents, without the instruction of a trainer.
\n
\nIf you change your mind on these talents, you can speak with a $C trainer to rework them.', `VerifiedBuild`=60895 WHERE `ID`=88789; -- Talented

UPDATE `quest_template` SET `QuestDescription`='A letter magically appears in the lining of your armor. It reads:
\n
\n\"Welcome to Orgrimmar, capital of the Horde!
\n
\nMeet with a $C trainer to begin your training. They will help prepare you for your journey across Azeroth and beyond.\"', `VerifiedBuild`=60895 WHERE `ID`=88778; -- A New Beginning
UPDATE `quest_template` SET `QuestDescription`='Every $C makes use of different abilities, talents and capabilities. We differ from each other in that we have unique interests and inclinations.
\n
\nWhen you level up in power, you can enhance and specialize your abilities through your talents, without the instruction of a trainer.
\n
\nIf you change your mind on these talents, you can speak with a $C trainer to rework them.', `VerifiedBuild`=58158 WHERE `ID` IN (82987, 78164, 82988, 82982, 78167); -- Talented
UPDATE `quest_template` SET `QuestDescription`='King Varian Wrynn has asked of The Knights of the Ebon Blade to dispatch any and all $C\'s to take arms and aid in the Alliance\'s campaigns across Azeroth!
\n
\nYou are ready, $p.', `VerifiedBuild`=58158 WHERE `ID`=82983; -- Hero's Call Board
UPDATE `quest_template` SET `QuestDescription`='The Lich King must pay for the atrocities he has unleashed across our lands!
\n
\nBy the order of King Varian Wrynn, you have been called upon to take arms and aid in the Alliance\'s campaign in gaining a foothold in the treacherous continent of Northrend.', `VerifiedBuild`=58158 WHERE `ID`=70411; -- To the Dockmaster
UPDATE `quest_template` SET `VerifiedBuild`=58158 WHERE `ID` IN (29209, 28012, 27289, 25495, 24225, 14174, 14043, 13951, 13252, 12783, 11524, 11520, 11496, 11174, 10963, 10956, 10954, 10945, 6382, 63448, 29244, 28011, 27862, 25461, 25446, 25198, 14089, 13986, 13379, 13251, 12434, 11293, 11207, 11192, 11158, 10968, 10966, 10962, 10953, 10950, 1959, 28924, 28070, 28066, 24914, 24870, 24638, 24595, 24562, 13934, 13930, 13245, 12788, 12787, 11370, 11184, 11159, 10955, 10952, 907, 25470, 25199, 24560, 24555, 13938, 12918, 12108, 11975, 11939, 11156, 10985);
UPDATE `quest_template` SET `QuestDescription`='Warchief Garrosh Hellscream has asked of The Knights of the Ebon Blade to dispatch any and all $C\'s to take arms and aid in the Horde\'s campaigns across Azeroth!
\n
\nYou are ready, $p.', `VerifiedBuild`=58158 WHERE `ID`=82985; -- Warchief's Command Board
UPDATE `quest_template` SET `QuestDescription`='A letter magically appears in the lining of your armor. It reads:
\n
\n\"Welcome to Thunder Bluff, capital to the Tauren!
\n
\nMeet with a $C trainer to begin your training. They will help prepare you for your journey across Azeroth and beyond.\"', `VerifiedBuild`=58158 WHERE `ID`=64047; -- A New Beginning
UPDATE `quest_template` SET `VerifiedBuild`=54647 WHERE `ID` IN (8432, 8434, 8431);
UPDATE `quest_template` SET `QuestDescription`='As you grow in power, so does your capabilities of being a skillful $C.
\n
\nYou can find trainers all around Azeroth, and in capital cities such as here in Orgrimmar, Thunder Bluff, or the Undercity.
\n
\nThere\'s a price to this knowledge, but I will reimburse you just this once. When you are ready, speak with me again to train your abilities.', `VerifiedBuild`=60895 WHERE `ID`=88785; -- Combat Training
UPDATE `quest_template` SET `VerifiedBuild`=55639 WHERE `ID`=244;
UPDATE `quest_template` SET `QuestDescription`='There exists a hellish gate that has loomed silent for years, but it is silent no longer.
\n
\nAll able bodied members of the Horde are hereby ordered to report to the Blasted Lands. Visit the Zeppelin Master outside of the city gates of Orgrimmar and ride to Grom\'gol Base Camp. From there, speak to Thysta to arrange a flight to Stonard.
\n
\nReport to Warlord Dar\'toon at once. He awaits you before the Dark Portal...', `VerifiedBuild`=58158 WHERE `ID`=64217; -- The Dark Portal
UPDATE `quest_template` SET `QuestDescription`='All able bodied members of the Horde are hereby ordered to report to Leonid Barthalomew at Light\'s Hope Chapel.
\n
\nThe Argent Dawn has reinforced its presence in the Plaguelands and it needs your help to consolidate its victories.
\n
\nSpeak to Tal, the Wind Rider Master to fly to Orgrimmar. From there, visit Zeppelin Master Frezza outside the city\'s main gate and travel to the Undercity. It is there where you can make your way to the Eastern Plaguelands.
\n
\nDestiny calls!', `VerifiedBuild`=58158 WHERE `ID`=64128; -- Eastern Plaguelands
UPDATE `quest_template` SET `QuestDescription`='A letter magically appears in the lining of your armor. It reads:
\n
\n\"Welcome to Orgrimmar, capital of the Horde!
\n
\nMeet with a $C trainer to begin your training. They will help prepare you for your journey across Azeroth and beyond.\"', `VerifiedBuild`=58158 WHERE `ID`=64046; -- A New Beginning
UPDATE `quest_template` SET `QuestDescription`='By the order of Warchief Garrosh Hellscream, I have been tasked with dispatching any and all $C\'s to take arms and aid in the Horde\'s campaigns across Azeroth!
\n
\nYou are ready, $p.', `VerifiedBuild`=60895 WHERE `ID`=88800; -- Warchief's Command Board
UPDATE `quest_template` SET `QuestDescription`='Before we begin, you need to be equipped with weapons and armor suited to your talents. The life of an adventurer is never dull, and you never know what will happen next!
\n
\nI\'ve prepared a survival kit for your adventures. It contains additional weapons, armor, and rations. I trust that you will make use of it well.', `VerifiedBuild`=60895 WHERE `ID`=88782; -- Tools for Survival
UPDATE `quest_template` SET `QuestDescription`='By the order of Warchief Garrosh Hellscream, I have been tasked with dispatching any and all $C\'s to take arms and aid in the Horde\'s campaigns across Azeroth!
\n
\n
\n You are ready, $p.', `VerifiedBuild`=58158 WHERE `ID`=82989; -- Warchief's Command Board
UPDATE `quest_template` SET `QuestDescription`='A letter magically appears in the lining of your armor. It reads:
\n
\n\"Welcome to the city of Stormwind, capital of the Alliance!
\n
\nMeet with a $C trainer to begin your training. They will help prepare you for your journey across Azeroth and beyond.\"', `VerifiedBuild`=58158 WHERE `ID`=64028; -- A New Beginning

DELETE FROM `quest_objectives` WHERE `ID` IN (440956 /*440956*/, 441110 /*441110*/, 441184 /*441184*/, 443038 /*443038*/, 444137 /*444137*/, 382050 /*382050*/);
INSERT INTO `quest_objectives` (`ID`, `QuestID`, `Type`, `Order`, `StorageIndex`, `ObjectID`, `Amount`, `Flags`, `Flags2`, `ProgressBarWeight`, `Description`, `VerifiedBuild`) VALUES
(440956, 26990, 0, 0, 0, 40961, 1, 0, 0, 0, '', 58158), -- 440956
(441110, 27127, 0, 0, 0, 41110, 1, 0, 0, 0, '', 58158), -- 441110
(441184, 27209, 0, 0, 0, 45214, 1, 0, 0, 0, '', 58158), -- 441184
(443038, 29480, 0, 0, 0, 54545, 1, 0, 0, 0, 'Plant Darkmoon Banner', 54737), -- 443038
(444137, 78224, 14, 0, 0, 150470, 1, 0, 0, 0, '', 58158), -- 444137
(382050, 8389, 4, 0, 0, 1901, 892, 0, 0, 0, '', 54737); -- 382050

DELETE FROM `npc_text` WHERE `ID` IN (18009 /*18009*/, 18024 /*18024*/, 16099 /*16099*/, 17952 /*17952*/);
INSERT INTO `npc_text` (`ID`, `Probability0`, `Probability1`, `Probability2`, `Probability3`, `Probability4`, `Probability5`, `Probability6`, `Probability7`, `BroadcastTextId0`, `BroadcastTextId1`, `BroadcastTextId2`, `BroadcastTextId3`, `BroadcastTextId4`, `BroadcastTextId5`, `BroadcastTextId6`, `BroadcastTextId7`, `VerifiedBuild`) VALUES
(18009, 1, 1, 1, 0, 0, 0, 0, 0, 51612, 51613, 51614, 0, 0, 0, 0, 0, 58158), -- 18009
(18024, 1, 1, 0, 0, 0, 0, 0, 0, 51724, 51725, 0, 0, 0, 0, 0, 0, 55639), -- 18024
(16099, 1, 1, 1, 0, 0, 0, 0, 0, 41582, 41583, 41584, 0, 0, 0, 0, 0, 55006), -- 16099
(17952, 1, 1, 1, 1, 1, 1, 1, 1, 51267, 51268, 51269, 51270, 51271, 51272, 51273, 51274, 55639); -- 17952

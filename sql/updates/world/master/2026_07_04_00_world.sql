-- Exile's Reach: restore missing quest-giver relations (creature_queststarter/questender)
-- Source: retail 12.0.7/68275 packet sniffs (Alliance + Horde full ER runs), parsed via WowPacketParser.
-- Fixes the back-half NPE chain that had NO quest-giver data (e.g. Alaria -> 'Who Lurks in the Pit' 55639),
-- i.e. the intermittent 'next quest not offered' bug. See docs/exiles-reach-audit.md.
-- NOTE: some turn-in NPCs are phased copies not yet statically spawned here (Meredy Huntswell, Captain
--       Kelra, phased Garrick/Thrall/Jaina 245xxx, etc.); their relations are staged but take effect only
--       once the matching phased spawns are added (follow-up, also sniff-derived).

-- ---- creature_queststarter (NPC offers quest) ----
DELETE FROM `creature_queststarter` WHERE `id`=157114 AND `quest`=54933; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (157114,54933,68275);
DELETE FROM `creature_queststarter` WHERE `id`=245394 AND `quest`=55194; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (245394,55194,68275);
DELETE FROM `creature_queststarter` WHERE `id`=156833 AND `quest`=55196; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (156833,55196,68275);
DELETE FROM `creature_queststarter` WHERE `id`=156803 AND `quest`=55639; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (156803,55639,68275);
DELETE FROM `creature_queststarter` WHERE `id`=156859 AND `quest`=55763; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (156859,55763,68275);
DELETE FROM `creature_queststarter` WHERE `id`=156860 AND `quest`=55764; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (156860,55764,68275);
DELETE FROM `creature_queststarter` WHERE `id`=156859 AND `quest`=55881; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (156859,55881,68275);
DELETE FROM `creature_queststarter` WHERE `id`=156859 AND `quest`=55882; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (156859,55882,68275);
DELETE FROM `creature_queststarter` WHERE `id`=245397 AND `quest`=55981; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (245397,55981,68275);
DELETE FROM `creature_queststarter` WHERE `id`=156942 AND `quest`=55988; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (156942,55988,68275);
DELETE FROM `creature_queststarter` WHERE `id`=245667 AND `quest`=55989; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (245667,55989,68275);
DELETE FROM `creature_queststarter` WHERE `id`=156961 AND `quest`=55990; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (156961,55990,68275);
DELETE FROM `creature_queststarter` WHERE `id`=245686 AND `quest`=55991; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (245686,55991,68275);
DELETE FROM `creature_queststarter` WHERE `id`=156965 AND `quest`=55992; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (156965,55992,68275);
DELETE FROM `creature_queststarter` WHERE `id`=245394 AND `quest`=56344; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (245394,56344,68275);
DELETE FROM `creature_queststarter` WHERE `id`=156885 AND `quest`=59347; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (156885,59347,68275);
DELETE FROM `creature_queststarter` WHERE `id`=164835 AND `quest`=59349; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (164835,59349,68275);
DELETE FROM `creature_queststarter` WHERE `id`=167219 AND `quest`=59943; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (167219,59943,68275);
DELETE FROM `creature_queststarter` WHERE `id`=167290 AND `quest`=59944; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (167290,59944,68275);
DELETE FROM `creature_queststarter` WHERE `id`=167291 AND `quest`=59945; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (167291,59945,68275);
DELETE FROM `creature_queststarter` WHERE `id`=167291 AND `quest`=59946; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (167291,59946,68275);
DELETE FROM `creature_queststarter` WHERE `id`=167290 AND `quest`=59947; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (167290,59947,68275);
DELETE FROM `creature_queststarter` WHERE `id`=167225 AND `quest`=59949; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (167225,59949,68275);
DELETE FROM `creature_queststarter` WHERE `id`=167216 AND `quest`=59958; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (167216,59958,68275);
DELETE FROM `creature_queststarter` WHERE `id`=167212 AND `quest`=59975; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (167212,59975,68275);
DELETE FROM `creature_queststarter` WHERE `id`=167596 AND `quest`=59978; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (167596,59978,68275);
DELETE FROM `creature_queststarter` WHERE `id`=167632 AND `quest`=59979; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (167632,59979,68275);
DELETE FROM `creature_queststarter` WHERE `id`=167630 AND `quest`=59980; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (167630,59980,68275);
DELETE FROM `creature_queststarter` WHERE `id`=167633 AND `quest`=59981; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (167633,59981,68275);
DELETE FROM `creature_queststarter` WHERE `id`=167183 AND `quest`=59984; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (167183,59984,68275);
DELETE FROM `creature_queststarter` WHERE `id`=167675 AND `quest`=59985; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (167675,59985,68275);
DELETE FROM `creature_queststarter` WHERE `id`=167179 AND `quest`=60174; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (167179,60174,68275);
DELETE FROM `creature_queststarter` WHERE `id`=245394 AND `quest`=85678; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (245394,85678,68275);
DELETE FROM `creature_queststarter` WHERE `id`=167212 AND `quest`=85679; INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (167212,85679,68275);

-- ---- creature_questender (NPC ends quest) ----
DELETE FROM `creature_questender` WHERE `id`=156651 AND `quest`=54952; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (156651,54952,68275);
DELETE FROM `creature_questender` WHERE `id`=245394 AND `quest`=55194; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (245394,55194,68275);
DELETE FROM `creature_questender` WHERE `id`=156859 AND `quest`=55196; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (156859,55196,68275);
DELETE FROM `creature_questender` WHERE `id`=245394 AND `quest`=55639; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (245394,55639,68275);
DELETE FROM `creature_questender` WHERE `id`=156882 AND `quest`=55763; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (156882,55763,68275);
DELETE FROM `creature_questender` WHERE `id`=156860 AND `quest`=55764; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (156860,55764,68275);
DELETE FROM `creature_questender` WHERE `id`=156859 AND `quest`=55881; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (156859,55881,68275);
DELETE FROM `creature_questender` WHERE `id`=245394 AND `quest`=55882; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (245394,55882,68275);
DELETE FROM `creature_questender` WHERE `id`=156961 AND `quest`=55981; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (156961,55981,68275);
DELETE FROM `creature_questender` WHERE `id`=156942 AND `quest`=55988; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (156942,55988,68275);
DELETE FROM `creature_questender` WHERE `id`=245667 AND `quest`=55989; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (245667,55989,68275);
DELETE FROM `creature_questender` WHERE `id`=156965 AND `quest`=55990; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (156965,55990,68275);
DELETE FROM `creature_questender` WHERE `id`=238913 AND `quest`=55991; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (238913,55991,68275);
DELETE FROM `creature_questender` WHERE `id`=245686 AND `quest`=55992; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (245686,55992,68275);
DELETE FROM `creature_questender` WHERE `id`=245397 AND `quest`=56344; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (245397,56344,68275);
DELETE FROM `creature_questender` WHERE `id`=164835 AND `quest`=59347; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (164835,59347,68275);
DELETE FROM `creature_questender` WHERE `id`=245394 AND `quest`=59349; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (245394,59349,68275);
DELETE FROM `creature_questender` WHERE `id`=167179 AND `quest`=59958; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (167179,59958,68275);
DELETE FROM `creature_questender` WHERE `id`=167179 AND `quest`=60174; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (167179,60174,68275);
DELETE FROM `creature_questender` WHERE `id`=245394 AND `quest`=85678; INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (245394,85678,68275);

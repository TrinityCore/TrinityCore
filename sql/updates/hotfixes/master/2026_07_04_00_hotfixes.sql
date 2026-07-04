-- =====================================================================
-- Rotation condition framework: first data using the new fork opcodes
-- =====================================================================
-- Ships the first rules for the expanded fork condition vocabulary
-- (BotRotationPolicy::BotConditionType, evaluated by BotRotation ONLY for
-- custom steps, ID >= 1000000):
--
--   1005 = BOT_COND_SELF_MISSING_OR_EXPIRING_MY_AURA (self-buff upkeep)
--   1003 = BOT_COND_SELF_POWER_PCT_AT_LEAST          (resource floor)
--
-- Priest "Initial" spec (1452, container 1000010 from
-- 2026_06_21_00_hotfixes.sql):
--
-- 1. NEW top-priority step 1000012: Power Word: Fortitude (21562),
--    OrderIndex -1 (sorts ahead of the existing order-0 SWP step -- the
--    applied 06_21 file cannot be edited, Updates.Redundancy=0). Gated by
--    opcode 1005 (Value1 = 0 => the step's own spell; Value2 = 60000 =>
--    refresh under 60s -- PW:F lasts an hour, so effectively "cast when
--    missing"). PW:F is a positive spell, so the engine casts it on the
--    bot itself (BotMgr checks SpellInfo::IsPositive). HasSpell() gates
--    it away on priests too low to know it.
--
-- 2. NEW rule 1000013 on the existing Smite filler step (1000011):
--    opcode 1003, Value1 = 15 => cast the Smite filler only while mana is
--    >= 15%, keeping a reserve for the priority SWP refresh (SWP's own
--    step has no such rule and still fires below the floor).
--
-- Hunter (1000001) / Warrior (1000020) unchanged.
--
-- Auto-applied by the worldserver updater (hotfixes DB); the hotfix loader
-- then applies the Status=1 rows to the in-memory stores. Append-only
-- (Updates.Redundancy=0): never edit this file once applied; add
-- 2026_07_04_01_hotfixes.sql to correct a value.
--
-- Table hashes (db2 header table_hash):
--   AssistedCombatStep  0x790BCC4F = 2030816335
--   AssistedCombatRule  0xC1B4F680 = 3249862272
-- =====================================================================

-- --- idempotent cleanup (safe re-run; the updater applies once) ----------
DELETE FROM `assisted_combat_step` WHERE `ID` IN (1000012);
DELETE FROM `assisted_combat_rule` WHERE `ID` IN (1000012, 1000013);
DELETE FROM `hotfix_data`          WHERE `Id` IN (9000040);

-- --- Priest: Power Word: Fortitude self-buff upkeep (top priority) -------
INSERT INTO `assisted_combat_step` (`ID`, `SpellID`, `AssistedCombatID`, `OrderIndex`, `VerifiedBuild`) VALUES
(1000012, 21562, 1000010, -1, 0);   -- Power Word: Fortitude

INSERT INTO `assisted_combat_rule`
    (`ID`, `OrderIndex`, `Field_11_1_7_60520_002`, `ConditionType`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `AssistedCombatStepID`, `VerifiedBuild`) VALUES
(1000012, 0, 0, 1005, 0, 60000, 0, 1000012, 0),   -- self missing/expiring PW:F
-- --- Priest: Smite filler only while mana >= 15% -------------------------
(1000013, 0, 0, 1003, 15, 0, 0, 1000011, 0);      -- resource floor on Smite

INSERT INTO `hotfix_data` (`Id`, `UniqueId`, `TableHash`, `RecordId`, `Status`, `VerifiedBuild`) VALUES
(9000040, 2000000040, 2030816335, 1000012, 1, 0),
(9000040, 2000000041, 3249862272, 1000012, 1, 0),
(9000040, 2000000042, 3249862272, 1000013, 1, 0);

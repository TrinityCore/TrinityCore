-- ============================================================================
-- content_gap_triage.sql — find NPCs that SHOULD stand in the world but don't.
-- ============================================================================
-- Run against the `world` database (read-only; uses TEMPORARY tables only):
--     mysql world < sql/tools/content_gap_triage.sql
-- or via the Docker wrapper:
--     scripts/content-gap-triage.sh            (all reports)
--     scripts/content-gap-triage.sh --zone 14  (+ phased-spawn detail for a zone)
--
-- WHAT THIS DOES
--   Lists creature_template rows that are spawned NOWHERE, after subtracting the
--   entries that legitimately have no static `creature` row because they arrive
--   by another mechanism (static spawn, vehicle accessory, summon group, SmartAI
--   summon). It then ranks the survivors by IMPACT using quest / vendor / trainer
--   links, so you triage real content holes instead of a wall of summon-only mobs.
--
-- WHY IMPACT-RANK INSTEAD OF LEVEL-BAND
--   On this master (retail) schema, creature_template has NO minlevel/maxlevel
--   (level lives in ContentTuningID -> client DB2), and a never-spawned creature
--   has no zone either (zone is stored on the missing spawn row). So you cannot
--   band un-spawned creatures by level/zone from the world DB. The reliable
--   impact axis is the quest graph: an NPC that ENDS a quest but stands nowhere
--   is a quest you literally cannot turn in — that is a true content bug,
--   regardless of era. Use the quest title to decide if it's in your 1–80 scope.
--
-- THE THREE CLASSES OF "MISSING NPC" (see CONTENT-NOTES.md)
--   Class 1  never spawned (TDB gap)      -> Tiers A/B/C below. Fixable: add SQL.
--   Class 2  spawned but phased/gated out -> "PHASE" report. Case-by-case.
--   Class 3  Chromie Time / timeline      -> not visible here; missing subsystem.
--
-- RESIDUAL FALSE POSITIVES (cannot be eliminated from the world DB alone)
--   Spell-summoned (SummonProperties in DB2) and C++/instance-script-summoned
--   creatures have no world-DB spawn source, so a mob-only entry may still be a
--   summon. That is why Tier C (gossip-flagged, no quest/service) is lowest
--   confidence and the npcflag=0 remainder is only COUNTED, not listed.
--
-- NOTE ON TEMPORARY TABLES: MySQL forbids referencing a TEMPORARY table twice in
-- one statement, so tier membership is precomputed as flag columns below and each
-- report reads tmp_missing exactly once.
-- ============================================================================

SET @zone = @zone;   -- optional: wrapper prepends `SET @zone = <id>;` for detail

-- ---------------------------------------------------------------------------
-- 1) Entries that are "explained" — spawned or summoned by some mechanism.
-- ---------------------------------------------------------------------------
DROP TEMPORARY TABLE IF EXISTS tmp_explained;
CREATE TEMPORARY TABLE tmp_explained (entry INT UNSIGNED PRIMARY KEY);

INSERT IGNORE INTO tmp_explained            -- static world spawns
    SELECT id FROM creature WHERE id <> 0;
INSERT IGNORE INTO tmp_explained            -- vehicle accessories (auto-seated)
    SELECT accessory_entry FROM vehicle_template_accessory WHERE accessory_entry <> 0;
INSERT IGNORE INTO tmp_explained            -- SMART_ACTION_SUMMON_CREATURE_GROUP members
    SELECT entry FROM creature_summon_groups WHERE entry <> 0;
INSERT IGNORE INTO tmp_explained            -- SMART_ACTION_SUMMON_CREATURE (action_type 12)
    SELECT action_param1 FROM smart_scripts WHERE action_type = 12 AND action_param1 <> 0;
-- NOTE: pooled spawns (pool_members) and event spawns (game_event_creature)
-- reference existing creature.guid rows, so they are already covered above.

-- ---------------------------------------------------------------------------
-- 2) The missing set: templates with no explaining mechanism, minus obvious
--    internal/placeholder/trigger junk (invisible trigger stalkers are
--    summon-only and carry flags_extra bit 0x80 = CREATURE_FLAG_EXTRA_TRIGGER).
--    Tier-membership flags are precomputed here (single pass) so later reports
--    read this table only once each.
-- ---------------------------------------------------------------------------
DROP TEMPORARY TABLE IF EXISTS tmp_missing;
CREATE TEMPORARY TABLE tmp_missing (
    entry       INT UNSIGNED PRIMARY KEY,
    name        MEDIUMTEXT,
    npcflag     BIGINT UNSIGNED,
    faction     SMALLINT UNSIGNED,
    is_ender    TINYINT NOT NULL DEFAULT 0,
    is_starter  TINYINT NOT NULL DEFAULT 0,
    is_vendor   TINYINT NOT NULL DEFAULT 0,
    is_trainer  TINYINT NOT NULL DEFAULT 0
);
INSERT INTO tmp_missing
SELECT ct.entry, ct.name, ct.npcflag, ct.faction,
       (qe.id        IS NOT NULL) AS is_ender,
       (qs.id        IS NOT NULL) AS is_starter,
       (v.entry      IS NOT NULL) AS is_vendor,
       (tr.CreatureID IS NOT NULL) AS is_trainer
FROM creature_template ct
LEFT JOIN tmp_explained e                                   ON e.entry  = ct.entry
LEFT JOIN (SELECT DISTINCT id         FROM creature_questender)   qe ON qe.id        = ct.entry
LEFT JOIN (SELECT DISTINCT id         FROM creature_queststarter) qs ON qs.id        = ct.entry
LEFT JOIN (SELECT DISTINCT entry      FROM npc_vendor)            v  ON v.entry      = ct.entry
LEFT JOIN (SELECT DISTINCT CreatureID FROM creature_trainer)      tr ON tr.CreatureID = ct.entry
WHERE e.entry IS NULL
  AND ct.name IS NOT NULL AND ct.name <> ''
  AND ct.name NOT LIKE '%UNUSED%'
  AND ct.name NOT LIKE '%[DND]%'
  AND ct.name NOT LIKE '%[DNT]%'
  AND ct.name NOT LIKE '%[PH]%'
  AND ct.name NOT LIKE '%PH TEMP%'
  AND ct.name NOT LIKE '%(OLD)%'
  AND ct.name NOT LIKE 'OLD %'
  AND ct.name NOT LIKE '%TEST%'
  AND (ct.flags_extra & 0x80) = 0;

-- ---------------------------------------------------------------------------
-- 3) SUMMARY — how big is each tier? (single pass over tmp_missing)
-- ---------------------------------------------------------------------------
SELECT '=== SUMMARY (counts) ===' AS report;
SELECT
    COUNT(*)                                                                   AS total_missing,
    SUM(is_ender OR is_starter)                                               AS tierA_quest,
    SUM((is_vendor OR is_trainer) AND NOT (is_ender OR is_starter))           AS tierB_service_only,
    SUM(npcflag <> 0 AND NOT (is_ender OR is_starter OR is_vendor OR is_trainer)) AS tierC_gossip,
    SUM(npcflag =  0 AND NOT (is_ender OR is_starter OR is_vendor OR is_trainer)) AS greylist_mobs_summons
FROM tmp_missing;

-- ---------------------------------------------------------------------------
-- 4) TIER A — broken quest NPCs (HIGHEST confidence / impact).
--    An ENDER missing => quest cannot be completed. A STARTER missing =>
--    quest cannot be obtained. Enders first.
-- ---------------------------------------------------------------------------
SELECT '=== TIER A: broken quest NPCs (spawned nowhere) ===' AS report;
SELECT m.entry, LEFT(m.name,40) AS name, x.role, x.quest,
       LEFT(qt.LogTitle,50) AS quest_title, qt.QuestSortID
FROM tmp_missing m
JOIN (
    SELECT id AS entry, 'ENDER'   AS role, quest FROM creature_questender
    UNION ALL
    SELECT id AS entry, 'STARTER' AS role, quest FROM creature_queststarter
) x ON x.entry = m.entry
LEFT JOIN quest_template qt ON qt.ID = x.quest
ORDER BY (x.role = 'ENDER') DESC, m.entry, x.quest;

-- ---------------------------------------------------------------------------
-- 5) TIER B — missing service NPCs (vendors / trainers).
-- ---------------------------------------------------------------------------
SELECT '=== TIER B: missing vendors / trainers ===' AS report;
SELECT m.entry, LEFT(m.name,40) AS name,
       CASE WHEN m.is_vendor AND m.is_trainer THEN 'VENDOR+TRAINER'
            WHEN m.is_vendor THEN 'VENDOR'
            ELSE 'TRAINER' END AS service
FROM tmp_missing m
WHERE m.is_vendor OR m.is_trainer
ORDER BY m.entry;

-- ---------------------------------------------------------------------------
-- 6) TIER C — gossip/questgiver-flagged NPCs with no quest/vendor/trainer link
--    (lower confidence: some are spell/script summons that carry a gossip flag).
--    npcflag bit 1 = GOSSIP, bit 2 = QUESTGIVER.
-- ---------------------------------------------------------------------------
SELECT '=== TIER C: flagged NPCs, no quest/service link (review) ===' AS report;
SELECT m.entry, LEFT(m.name,40) AS name, m.npcflag, m.faction
FROM tmp_missing m
WHERE m.npcflag <> 0 AND NOT (m.is_ender OR m.is_starter OR m.is_vendor OR m.is_trainer)
ORDER BY m.npcflag DESC, m.entry;

-- ---------------------------------------------------------------------------
-- 7) CLASS 2 — phased spawns (present but may be invisible without a phase
--    driver). Default: histogram of phased-spawn density per zone (where to
--    look). With `SET @zone = <id>;` (the wrapper's --zone): per-spawn detail.
-- ---------------------------------------------------------------------------
SELECT '=== CLASS 2: phased-spawn density per zone (top 40) ===' AS report;
SELECT c.zoneId, COUNT(*) AS phased_spawns
FROM creature c
WHERE (c.PhaseId <> 0 OR c.PhaseGroup <> 0)
GROUP BY c.zoneId
ORDER BY phased_spawns DESC
LIMIT 40;

SELECT '=== CLASS 2 detail (only when --zone / @zone set) ===' AS report;
SELECT c.guid, c.id, LEFT(ct.name,40) AS name, c.PhaseId, c.PhaseGroup, c.spawnDifficulties
FROM creature c
JOIN creature_template ct ON ct.entry = c.id
WHERE (c.PhaseId <> 0 OR c.PhaseGroup <> 0)
  AND @zone IS NOT NULL AND c.zoneId = @zone
ORDER BY c.id;

DROP TEMPORARY TABLE IF EXISTS tmp_missing;
DROP TEMPORARY TABLE IF EXISTS tmp_explained;

# Content / DB Fix Notes

Hard-won knowledge from fixing world-content bugs on this server. Each entry is
a *pattern* (reusable next time) plus the *specific case* that taught it. Paired
SQL lives in `sql/updates/world/master/`.

---

## Triage: finding missing NPCs systematically (start here for "content up to WotLK")

**Tooling.** `sql/tools/content_gap_triage.sql` (portable) + `scripts/content-gap-triage.sh`
(Docker wrapper) list `creature_template` rows that are **spawned nowhere**, after
subtracting entries that legitimately have no static `creature` row (they arrive via
vehicle accessory, summon group, or `SMART_ACTION_SUMMON_CREATURE`). Run:

```bash
scripts/content-gap-triage.sh             # summary + Tier A/B/C + phase histogram
scripts/content-gap-triage.sh --zone 14   # + per-spawn phase detail for one zone
```

**The three classes of "missing NPC" — different fixes, different tractability:**

- **Class 1 — never spawned (TDB gap).** Template exists, no spawn row. This is the
  Lug case. *Fixable*: author spawn SQL. The triage tool's Tiers A/B/C are all Class 1,
  ranked by impact.
- **Class 2 — spawned but phased/gated out.** Spawn exists but `PhaseId`/`PhaseGroup`/
  conditions gate it on state master doesn't drive. Heavy on a retail core (WoD/Legion
  re-plumbed the old world). The tool's CLASS 2 report is a per-zone phased-spawn
  histogram — high density = where to look. *Case-by-case*: strip the gate (loses the
  intended reveal) or drive the phase.
- **Class 3 — Chromie Time / timeline content.** A whole timeline version of a zone is
  absent by architecture; master has no Chromie Time. *Not a spawn edit* — invisible to
  the tool.

**Why rank by quest links, not level.** On master, `creature_template` has **no
minlevel/maxlevel** (level → `ContentTuningID` → client DB2), and an un-spawned creature
has **no zone** (zone lives on the missing spawn row). So you cannot band un-spawned
creatures by level/zone from the world DB. The reliable impact axis is the **quest
graph**: an NPC that *ends* a quest but stands nowhere = a quest you cannot turn in.
Use the quest title the tool prints to decide if it's in your 1–80 scope.

**Tier meaning (highest → lowest confidence):**
- **Tier A** — starts/ends a quest. Near-certain real bug (broken chain). Enders first.
- **Tier B** — vendor/trainer with no spawn. Missing service.
- **Tier C** — gossip/questgiver npcflag set, no quest/service link. *Review* — some are
  spell/script summons that carry a gossip flag (the tool can't see DB2/C++ summons).
- **greylist** — npcflag=0, no links. Only *counted*, not listed (mostly summon-only mobs).

**Residual false positives** the world DB can't rule out: spell-summoned
(`SummonProperties` in DB2) and C++/instance-script-summoned creatures have no world-DB
spawn source. That's why Tier C is review-only and the mob remainder is just counted.
Confirm a Tier-A/B finding is genuinely un-spawnable in-game (`.npc info`, Wowhead) before
authoring the spawn, exactly like the Lug case.

---

## "Creature should carry / ride / sit on something, but doesn't"

**Pattern.** A creature carrying a crate, riding a mount, manning a turret, or
sitting in a chair is almost always the **vehicle + accessory** system, *not* a
model attachment or a spell:

- The **carrier is the vehicle** — `creature_template.VehicleId` points at a
  `Vehicle.db2` record that defines one or more **seats**.
- The **carried thing is the accessory** — a row in `vehicle_template_accessory`
  (`entry` = vehicle, `accessory_entry` = passenger, `seat_id`, `minion`). It is
  auto-seated when the vehicle spawns; no SmartAI mount step is needed.
- **The seat's position offset (over the head, on the back, in a chair) lives in
  client `Vehicle.db2` / `VehicleSeat.db2`.** It is *not* in the world DB and is
  *not* a spell — which is why a "carry ability" never shows up on Wowhead.

**Diagnostic — run against `world`:**
```sql
SELECT entry, name, VehicleId FROM creature_template WHERE entry IN (<carrier>, <passenger>);
SELECT * FROM vehicle_template_accessory WHERE entry IN (<carrier>) OR accessory_entry IN (<passenger>);
SELECT guid, id, MovementType FROM creature WHERE id IN (<carrier>);
```
- `VehicleId = 0` on the carrier  → not a vehicle, nothing can seat on it.
- `vehicle_template_accessory` empty → no carrier→passenger link.
- Passenger has its own `creature` ground spawns co-located with the carrier →
  the carrier renders *inside* the passenger (the classic "mob stuck in the
  crate" look).
- Carrier `MovementType = 0` → stands still (a seated passenger can't self-move,
  but a *vehicle* can — put movement on the carrier, never the passenger).

**Gotchas.**
- Killing a *vehicle* ejects passengers; it does not auto-kill them, and killing
  a passenger does not auto-kill the vehicle. "Destroy the crate and it kills the
  carrier" needs an explicit SmartAI rule (passenger `DEATH` →
  `KILL_UNIT` on `OWNER_OR_SUMMONER`).
- The TDB does **not** ship `Vehicle.db2`; if the world DB has `VehicleId = 0`
  for content that should carry, the carry was simply never wired. You supply the
  `VehicleId`/seat yourself — and the only reliable way to get the right one is
  to try a candidate in-game (`.npc add <carrier>`) and eyeball where the
  passenger lands.
- Enum numbers differ between cores. On this **`master`** fork the SmartAI values
  are e.g. `ENTER_VEHICLE = 155`, `EXIT_VEHICLE = 157`, `JUST_CREATED = 63`,
  `PASSENGER_REMOVED = 28` — **not** the 3.3.5/AzerothCore numbers (46/43/54/55)
  that AI assistants tend to hand you. Always confirm against
  `src/server/game/AI/SmartScripts/SmartScriptMgr.h`.

### Case: Northwatch Lugs not carrying Supply Crates (quest 25167)

- **Quest:** 25167 "Breaking the Chain" (Durotar) — destroy 3 crates, kill 10 Lugs.
- **Entries:** Lug `39245` (Human) / `39249` (Dwarf, KillCredit → 39245);
  Supply Crate `39251` (the destroy objective — must stay attackable).
- **Symptom:** crates on the ground, Lugs rendered inside them, nothing walked.
- **Cause:** carry never wired — all three had `VehicleId = 0`, no
  `vehicle_template_accessory`, Lug spawns `MovementType = 0`. Not in any in-tree
  TDB snapshot, so it's unimplemented content, not a regression.
- **Fix:** `sql/updates/world/master/2026_06_19_00_world.sql` — Lug becomes the
  vehicle, crate is an accessory on seat `@SEAT`, SmartAI "crate dies → kill the
  carrying Lug", Lugs get random roam.
- **Open knob:** the over-head seat offset isn't in the TDB, so `@VEH`/`@SEAT`
  default to `0` (safe no-op) and must be dialed in live, then baked into the
  migration. Step 5 of that file (removing the now-duplicate ground crates) stays
  commented until `@VEH` is confirmed.

## Old starting zones: missing quest-giver spawns (2026-12-18)

File: `sql/updates/world/master/2026_12_18_00_world.sql` (28 spawns, PhaseId 0).

**Method:** quests in the 1-20 zones were cross-checked against starters, enders and spawns.
NPC versions with zero spawns (and not summoned by any script) got a spawn. X/Y come from
Wowhead's map percent coords converted with `UiMapAssignment.db2` Region bounds
(validated: Lieutenant Sanders lands 0.2 yd from his existing noose focus). Z is
terrain height from `data/maps/*.map`, or the nearest NPC's Z when that NPC is within
10 yd and more than 3 yd off the terrain (caves/buildings, e.g. Thessera, Genn).

**Known limits / follow-ups:**
- No phases: quest-stage versions of the same NPC can be visible at once
  (e.g. two Sylvanas at the Forsaken Front). Sniffs would give the real PhaseIds.
- Not added (need scripting or in-game placement): Gilneas (Genn 36332, Crowley 35619),
  Kezan event NPCs (Izzy 34959, bank vault 35486, Gasbot 37598, Steamwheedle Shark 37114),
  Lost Isles (Doc Zapnozzle 36608), Xylem's tower images 36334/36361 (top of a WMO tower),
  Redridge follower versions 43300/43302/43303 (summoned when freed), Darkblaze 43496,
  Skorn Whitecloud 3052 (old quests).
- Kill-credit quests flagged in the audit (credit bunnies, vehicle quests) are not
  fixed by spawns.

| Zone | NPC (entry) | Wowhead coords | Quests |
|---|---|---|---|
| Redridge | Colonel Troteman (43733) | 60.5, 36.5 | 26708 AHHHHHHHHHHHH! |
| Redridge | Colonel Troteman (43733) | 77.2, 65.8 | 26713, 26714, 26726 |
| Redridge | John J. Keeshan (43611) | 77.4, 65.4 | 26651, 26668, 26693, 26694 |
| Redridge | Danforth (43607) | 77.6, 65.6 | 26692 Shadowhide Extinction |
| Redridge | Messner (43459) | 52.4, 55.4 | 26637 Field Kit: Chloroform |
| Redridge | Krakauer (43461) | 52.6, 55.4 | 26636 Field Kit: Camouflage |
| Redridge | Danforth (43462) | 52.5, 55.6 | 26638 Hunting the Hunters |
| Redridge | Brubaker (43508) | 52.9, 67.5 | 26639, 26640 |
| Silverpine | Lady Sylvanas Windrunner (45617) | 51.8, 65.0 | 27472-27601 (10 quests) |
| Silverpine | Lord Walden (45879) | 51.9, 65.4 | 27548, 27577 |
| Silverpine | Baron Ashbury (45880) | 51.7, 65.3 | 27547 Of No Consequence |
| Silverpine | Lord Godfrey (45878) | 51.95, 65.15 | 27550, 27574, 27575, 27580, 27594 |
| Silverpine | Master Forteski (45228) | 55.8, 46.5 | 27194, 27195 |
| Silverpine | Lady Sylvanas Windrunner (46124) | 45.2, 84.5 | 27601 Cities in Dust (turn-in) |
| Silverpine | High Warlord Cromush (46125) | 45.35, 84.45 | 27322, 27510 |
| Azshara | Image of Archmage Xylem (36335) | 33.0, 23.5 | 14300 Trial of Fire |
| Azshara | Image of Archmage Xylem (36336) | 62.2, 21.0 | 24478 Trial of Frost |
| Azshara | Image of Archmage Xylem (36337) | 31.0, 26.8 | 24479 Trial of Shadow |
| Azshara | Spirit of Azuregos (36436) | 27.8, 40.0 | 14389, 14390, 14391 |
| Azshara | Azuregos (36676) | 66.9, 20.5 | 14392 Farewell, Minnow |
| Azshara | Kalecgos (36689) | 71.8, 16.5 | 24467 Fade to Black |
| Azshara | Captain Tork (36745) | 34.4, 44.8 | 14487, 24448, 24449 |
| Azshara | Bombardier Captain Smooks (36785) | 14.5, 75.5 | 14475, 14476, 14477 |
| Azshara | Sergeant Hort (36921) | 41.4, 53.8 | 24436 Halo Drops |
| Darkshore | Thessera (33166) | 49.2, 57.0 | 13586, 13587, 13940 |
| Darnassus | Genn Greymane (48736) | 48.5, 14.5 | 26385 Breaking Waves of Change |
| Northern Barrens | Kala'ma (34828) | 62.2, 63.5 | 14068 Waptor Twapping |
| Tirisfal | Lieutenant Sanders (13158) | 87.5, 43.3 | 25010, 25046 |

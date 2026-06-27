# Formation spacing + persistence, and gathering yield

**Date:** 2026-06-27
**Status:** approved design, pre-implementation
**Area:** player-bots (`src/server/scripts/Custom/Bots/`) + core loot (`GameObject`)

Two independent features shipped together in one rebuild/PR (the user asked to batch
them). **A** extends the bot formation engine; **B** is a core gathering-yield knob.

---

## A. Formation spacing + persistence

### Problem
The formation engine uses fixed spacing constants and forgets the chosen preset on
restart. Players want to tune the gap and have their choice persist.

### Design

**Spacing (pure):** `BotFormationPolicy::Offset` gains a `float spacing` parameter
(yards between adjacent slots). It replaces the file-local `BOT_FORM_STEP`; the base
depth uses `spacing` and the circle radius uses `spacing * 1.4f`. Default `2.5`. Existing
unit tests pass the default; add a test that larger spacing yields proportionally larger
offsets.

```cpp
FormationOffset Offset(BotFormation preset, uint32 slot, uint32 count, float spacing);
```

**Per-master spacing (`BotMgr`):** a `std::unordered_map<ObjectGuid, float> _spacing`
(default `2.5`), with `float GetSpacing(ObjectGuid master) const` and
`void SetSpacing(ObjectGuid master, float spacing)`. The follow pass passes
`GetSpacing(entry.master)` into `Offset`. Spacing is folded into the `formationKey`
(quantized) so a spacing change re-issues the follow promptly, like a preset change.

**Command:** the existing `.bot formation <preset>` handler gains an optional second arg
so `.bot formation spacing <yards>` works:
`HandleBotFormationCommand(ChatHandler*, std::string const& arg, Optional<float> value)`:
- `arg == "spacing"` + `value`: clamp to `[1.5, 8.0]`, `SetSpacing`, confirm
  (`"Bot formation spacing set to %.1f yd."`). Missing value → usage.
- else: `Parse(arg)` → preset → `SetFormation` (as today).
- else: usage (`"Usage: .bot formation <line, wedge, circle, column>  or  .bot formation spacing <yards>"`).

**Persistence:** a new **characters-DB** table, mirroring `character_bot_cohort_owner`:

```sql
CREATE TABLE IF NOT EXISTS `character_bot_formation` (
  `owner_guid` BIGINT UNSIGNED NOT NULL,
  `formation`  TINYINT UNSIGNED NOT NULL DEFAULT 1,   -- BotFormation enum (Wedge=1)
  `spacing`    FLOAT NOT NULL DEFAULT 2.5,
  PRIMARY KEY (`owner_guid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
```

- Two prepared statements (`CharacterDatabase.cpp` + `CharacterDatabase.h` enum):
  - `CHAR_SEL_BOT_FORMATION` — `SELECT owner_guid, formation, spacing FROM character_bot_formation` (CONNECTION_SYNCH).
  - `CHAR_REP_BOT_FORMATION` — `REPLACE INTO character_bot_formation (owner_guid, formation, spacing) VALUES (?, ?, ?)` (CONNECTION_ASYNC).
- `BotMgr::LoadFormations()` runs once at world startup (called from the same bot
  world-startup hook that loads cohort data), populating `_formations` + `_spacing`.
- `SetFormation`/`SetSpacing` update the in-memory map **and** `REPLACE INTO` the row
  with the master's *current* preset + spacing (both columns always written, defaulting
  the unset one).
- Migration: an auto-applied SQL update creating the table, alongside the cohort
  migrations.

### A — Testing
- **Unit:** `Offset` with a larger `spacing` returns proportionally larger distances;
  default spacing reproduces the prior geometry.
- **In-game:** `.bot formation spacing 5` visibly widens the shape; `.bot formation
  spacing 2` tightens it; a value outside 1.5–8 is clamped; the chosen preset + spacing
  **survive a worldserver restart** (set, restart, confirm bots reform the same way);
  `.bot formation spacing` with no number prints usage.

---

## B. Gathering yield multiplier

### Problem
Mining-vein / herb-node yield is at stock (the earlier `Rate.Mining.*` config does not
exist in retail master). Players want more ore/herbs per node.

### Design
Retail master gives gathering nodes a distinct `GAMEOBJECT_TYPE_GATHERING_NODE`,
handled in `GameObject::Use()` (around `GameObject.cpp:3457`), separate from chests —
so a multiplier there touches **only** mining veins and herb nodes.

- **Config:** `CONFIG_CUSTOM_GATHERING_YIELD` (`WorldFloatConfigs` in `World.h`, loaded
  in `World.cpp`'s float-config block, `worldserver.conf.dist` default **1.0**). Read via
  `sWorld->getFloatConfig(CONFIG_CUSTOM_GATHERING_YIELD)`.
- **Hook:** in the `GAMEOBJECT_TYPE_GATHERING_NODE` branch, right after `loot->FillLoot(...)`,
  if the multiplier is `> 1.0f`, scale each generated `LootItem`'s `count`:
  `item.count = std::min<uint32>(uint32(std::ceil(item.count * mult)), proto->GetMaxStackSize())`
  (look up `proto` via `sObjectMgr->GetItemTemplate(item.itemid)`; skip if null). This
  multiplies the ore/herb stack (and any rare bonus item in the node) without touching
  chests, creatures, or fishing.
- **Live value:** `docker/worldserver/entrypoint.sh` sets `Custom.GatheringYield` from
  `TC_GATHERING_YIELD` (default **3** on this fork; set 1 to revert).
- Edits to upstream files (`GameObject.cpp`, `World.{h,cpp}`) → recorded in the changelog's
  *Code modifications to upstream files* section.

### B — Testing
- **In-game:** mine a vein and pick an herb → ~3× the stock stack; loot a **chest** and a
  **creature corpse** → unchanged (multiplier only hits gathering nodes); set
  `TC_GATHERING_YIELD=1` and restart → stock yields return.

---

---

## C. Weapon/armor/fishing stat diagnostic (temporary instrumentation)

### Problem
Three related "retail stat/skill plumbing" symptoms to root-cause at runtime:
- Many weapons show the `BASE_MINDAMAGE/MAXDAMAGE` floor (1-2). Damage and armor are both
  **computed from DB2** (`ItemTemplate::GetDamage` → `GetDPS(itemLevel)`;
  `GetArmor(itemLevel)`), so a wrong *resolved item level* would break **both**.
- **Fishing skill never rises** (stuck at 1). `Player::UpdateFishingSkill` bails when the
  character lacks the **per-expansion** fishing skill line for the zone
  (`!HasSkill(fishingSkill)`) or it's already at max — needs a runtime look at which.

We can't tell which from static analysis — it needs runtime values.

### Design (diagnostic only — no fix yet)
Add temporary, grep-able logging at the **equip-time apply** sites (low volume — fires
only when an item is equipped, not per tick), behind a clear tag:
- In `Player::_ApplyWeaponDamage` (where the weapon's resolved item level + computed
  min/max are known): log `item entry, resolved itemLevel, quality, inventoryType,
  class/subclass, minDamage, maxDamage`.
- In the armor apply path (`Player::_ApplyItemBonuses`/`_ApplyItemMods` armor branch, or
  `ItemTemplate::GetArmor` call site): log `item entry, resolved itemLevel, quality,
  inventoryType, computed armor`.
- In `Player::UpdateFishingSkill` (per fishing catch): log `expansion, resolved
  per-expansion fishing skill-line id, hasSkill, current value, max value` — so we see
  whether the `!HasSkill` early-return or the `>= max` return is blocking skill-ups.

Tag both `TC_LOG_ERROR("stat.diag", "STAT-DIAG ...")` so they're easy to grep in
`Server.log`. This is **temporary** — it is **removed before this work merges to main**;
its only purpose is to capture, after deploy, the real `(itemLevel, quality, dps/armor)`
for the Forsaken Shortsword and a few other weapons/armor pieces so we can root-cause
(item-level resolution vs `GetDPS`/`GetArmor` path) and write the actual fix as a
**follow-up**.

### C — Procedure
1. Build + deploy this branch (with the diagnostic).
2. In-game: equip the Forsaken Shortsword (and a couple of other 1-2 weapons + an armor
   piece). `docker logs tc-worldserver | grep STAT-DIAG`.
3. Read the resolved itemLevel + computed values → determine the root cause.
4. **Follow-up cycle:** implement the real damage/armor fix, **remove the diagnostic**,
   rebuild, then merge.

> Because the diagnostic must not land on `main`, **this batch does not merge until the
> diagnostic is removed** (and ideally the fix is in). A+B + the fix merge together once
> the root cause is known; the diagnostic-only build is an intermediate deploy.

## Out of scope
- The drag-drop addon UI panel; role-aware formation shaping; admin map (separate cycles).
- Mining-vs-herb split (this boosts both; a `LOCKTYPE_MINING` gate would be a follow-up).
- The actual weapon/armor **fix** (designed after the diagnostic reveals the root cause).

## Risks / notes
- **Stack clamp:** ore/herb max stacks are large, so the `ceil`→clamp rarely caps; the
  clamp just prevents an over-stack on a low-max item.
- **Persistence write cadence:** `SetFormation`/`SetSpacing` are rare (manual commands),
  so an async `REPLACE` per call is fine.
- **Spacing in formationKey:** quantize spacing (e.g. `uint8(spacing * 10)`) into the key
  so a spacing change re-issues the follow without widening the key beyond 32 bits — or
  widen the re-issue check to compare spacing separately. Pinned in the plan.

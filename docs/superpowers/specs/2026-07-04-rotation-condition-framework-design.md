# Rotation condition framework — expanded fork opcode vocabulary

**Date:** 2026-07-04
**Status:** implemented (this slice)
**Area:** player-bots rotation engine (`src/server/scripts/Custom/Bots/`)

## Problem

The condition layer from `2026-06-24-condition-aware-bot-rotation-design.md` shipped
exactly one fork opcode (`BOT_COND_TARGET_MISSING_OR_EXPIRING_MY_AURA = 1000`, the
DoT-upkeep gate). Every other rotation decision the engine will ever need — execute
windows, resource floors, self-buff upkeep, AoE thresholds — had no vocabulary, and
`EvaluateStepConditions` was a single-case switch.

Decoding **Blizzard's** stock opcodes (the "decode slice") is blocked on retail db2
data only reachable on the WSL2 host (see the ROADMAP *Decode slice* block). This
slice is the non-blocked half: grow the **fork's own** vocabulary so the specs we
author keep improving, and leave stock opcodes fail-open exactly as before. A future
decode drops into the same dispatch.

## Design

### Opcodes (`BotRotationPolicy::BotConditionType`)

Same collision rule as before: interpreted ONLY for custom steps (ID ≥ 1000000).

| Opcode | Name | Value1 | Value2 |
|---|---|---|---|
| 1000 | `TARGET_MISSING_OR_EXPIRING_MY_AURA` | aura id (0 ⇒ step spell) | refresh ms |
| 1001 | `TARGET_HEALTH_PCT_AT_MOST` (execute) | pct 0–100 | — |
| 1002 | `TARGET_HEALTH_PCT_AT_LEAST` (opener) | pct 0–100 | — |
| 1003 | `SELF_POWER_PCT_AT_LEAST` (resource floor) | pct 0–100 | reserved (power type; primary for now) |
| 1004 | `SELF_POWER_PCT_AT_MOST` (resource dump) | pct 0–100 | reserved |
| 1005 | `SELF_MISSING_OR_EXPIRING_MY_AURA` (self-buff) | aura id (0 ⇒ step spell) | refresh ms |
| 1006 | `MIN_ENEMIES_WITHIN` (AoE gate) | min count | radius yd (0 ⇒ 8) |

**Fail-open invariants** (a bad rule must never stop a bot from acting): pct
thresholds outside [0,100] pass; `MIN_ENEMIES` count ≤ 1 passes; unknown opcodes
pass. All rules on a step AND together.

### Pure policy helpers (unit-tested)

- `ShouldCastForMissingOrExpiringAura(present, remainingMs, refreshMs)` — existing,
  now shared by opcodes 1000 and 1005.
- `ShouldCastForPctThreshold(actualPct, thresholdPct, requireAtMost)` — 1001–1004.
- `ShouldCastForEnemyCount(enemiesInRange, minEnemies)` — 1006.

Tests: `tests/game/BotRotationPolicy.cpp` (boundaries inclusive both directions,
fail-open cases).

### Engine (`BotRotation.cpp`, `BotMgr.cpp`)

- `EvaluateStepConditions` dispatches all seven opcodes. Self-aura variants check
  the aura on the **bot**; power gates read the bot's **primary** power
  (`GetPowerType()`); enemy counting uses the canonical
  `AnyUnfriendlyUnitInObjectRangeCheck` searcher centered on the **victim** (the
  victim itself counts, so a lone target counts 1; neutrals count — acceptable
  first pass).
- **Self-cast support:** a POSITIVE (`SpellInfo::IsPositive()`) candidate — e.g. a
  self-buff step — skips the distance-to-victim range gates in `SelectSpell`, and
  the `BotMgr` cast site casts it on the **bot** instead of the victim.

### Data shipped (`sql/updates/hotfixes/master/2026_07_04_00_hotfixes.sql`)

Priest Initial spec (1452) only; Hunter/Warrior unchanged:

- **Power Word: Fortitude (21562)** as a new top-priority step (`OrderIndex -1` —
  the applied 06_21 file can't be edited, and OrderIndex is a signed int so -1
  sorts first), gated by opcode 1005 → the bot keeps its own PW:F up.
- **Smite filler mana floor:** opcode 1003, 15% on the existing Smite step — below
  15% mana the bot saves the reserve for SWP refreshes and melees/wands instead.

## Verification

- Pure layer: compiled standalone (`g++ -std=c++20 -Wall -Wextra -Werror`) and all
  assertions pass (mirrors the catch2 cases). Full-core compile happens with the
  next `docker compose build`.
- In-game (on the machine): Priest bot pattern should become PW:F (once) → SWP →
  Smite… with Smite dropping out below 15% mana; PW:F re-cast if dispelled/expired.
  Watch the `bots` DEBUG rotation log.

## Out of scope (unchanged from the 06-24 spec)

Decoding Blizzard's stock opcodes (blocked, see ROADMAP); interrupt/cooldown-usage
primitives; ally-heal targeting; per-rule OR-groups; explicit power-type selection
(Value2 of 1003/1004 reserved for it).

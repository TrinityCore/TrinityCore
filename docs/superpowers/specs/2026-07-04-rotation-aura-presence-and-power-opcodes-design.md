# Rotation opcodes — aura presence, reactive procs, and power selection

**Date:** 2026-07-04
**Status:** designed (this slice)
**Area:** player-bots rotation engine (`src/server/scripts/Custom/Bots/`)

## Problem

The fork condition vocabulary from
`2026-07-04-rotation-condition-framework-design.md` shipped opcodes 1000–1006:
DoT/self-buff **upkeep** (my own aura + refresh window), target-health %, primary
**power %** floor/dump, and an AoE count gate. Three common rotation shapes still
have no vocabulary:

1. **Reactive procs** — "I *have* buff/proc X right now, so cast the empowered
   ability" (Warrior Overpower after a dodge, Priest Surge of Light, etc.). The
   existing 1005 is *upkeep of my own applied buff with a refresh window*, not a
   plain presence check, and it filters by caster (my GUID) — the wrong tool for a
   proc that any source may apply.
2. **Aura presence by anyone, on either unit** — "cast a follow-up only if the
   target already carries setup debuff X" (`TARGET_HAS`), or "don't clip a raid
   debuff / apply only if nobody has it" (`TARGET_MISSING`). 1000 only checks *my*
   aura, so it can't reason about auras applied by others.
3. **Secondary-resource finishers/spenders** — "I have ≥3 Holy Power / combo
   points / soul shards, so spend." The small discrete resources are naturally
   expressed as an **absolute count on a chosen power**, which neither the
   primary-power-only nor the percentage-based 1003/1004 can express.

Decoding **Blizzard's** stock opcodes remains blocked/deferred (see the ROADMAP
*Decode slice* block); this slice is again the non-blocked half — grow the fork's
own vocabulary. Stock opcodes stay fail-open exactly as before.

## Design

### New opcodes (`BotRotationPolicy::BotConditionType`)

Same collision rule as before: interpreted ONLY for custom steps (ID ≥ 1000000);
Blizzard's stock-step opcodes stay fail-open.

| Opcode | Name | Value1 | Value2 |
|---|---|---|---|
| 1007 | `TARGET_HAS_AURA` | aura id | — |
| 1008 | `TARGET_MISSING_AURA` | aura id | — |
| 1009 | `SELF_HAS_AURA` (reactive proc) | aura id | — |
| 1010 | `SELF_MISSING_AURA` | aura id | — |
| 1011 | `SELF_POWER_COUNT_AT_LEAST` (finisher) | count | power type |
| 1012 | `SELF_POWER_COUNT_AT_MOST` (builder cap) | count | power type |

The four presence opcodes (1007–1010) are the full self/target × has/missing
matrix. 1010 (`SELF_MISSING_AURA`) has no headline use yet, but it is kept for
**symmetry**: it costs one enum value and one dispatch case that reuses the same
pure helper, and a complete matrix is simpler to reason about than an asymmetric
three. YAGNI is served by not adding a *seventh* shape, not by amputating one
corner of a matrix we already compute.

**Presence vs. upkeep.** 1007–1010 are pure "is it there right now" checks over
**any caster** (`GetAura(id)` with no GUID filter). They are deliberately distinct
from 1000/1005, which are *my-aura* upkeep with a refresh window. A DoT step uses
1000 (mine, refresh-aware); a proc step uses 1009 (anyone's, presence-only).

### Modification — `Value2` selects the power for 1003/1004

The existing percentage opcodes 1003/1004 (`SELF_POWER_PCT_AT_{LEAST,MOST}`) start
honoring `Value2` as an explicit power selector (previously "reserved, primary for
now"). Same encoding as the new count opcodes.

### Power-type encoding (`Value2`)

- `Value2 == 0` → the bot's **primary** power (`GetPowerType()`). Backward
  compatible: the shipped Priest Smite floor row (1003, `Value2=0`) keeps meaning
  mana.
- `Value2 > 0` → the `Powers` enum value **+ 1** (`1`=mana/POWER_MANA=0,
  `2`=rage, `3`=focus, `4`=energy, `5`=combo points, … `10`=Holy Power). Every
  named power is a positive number; 0 stays "primary".

For the **count** opcodes (1011/1012) `Value2` should always name a specific power
(a discrete resource is never meaningfully "primary"). `Value2 == 0` there falls
back to primary-power count — not useful, but fail-safe (reads a real number, never
crashes). Documented, not enforced.

### Pure policy helpers (unit-tested)

Two new helpers plus one decode helper; the presence helper serves all four
1007–1010 cases (the dispatch varies only owner and polarity):

- `ShouldCastForAuraPresence(bool present, bool requirePresent)` →
  `present == requirePresent`. Trivial but kept as a named seam for test parity and
  to keep the dispatch declarative.
- `ShouldCastForPowerCount(int32 actual, int32 threshold, bool requireAtMost)` →
  count comparison; **fail-open on a negative threshold** (malformed data must not
  stop the bot). Boundaries inclusive, mirroring `ShouldCastForPctThreshold`.
- `ResolveGatePower(int32 value2, int32 primaryPower)` → applies the encoding above
  (`value2 <= 0 ? primaryPower : value2 - 1`). Pure: it takes `primaryPower` as an
  argument rather than reaching into a `Player`.

Tests: `tests/game/BotRotationPolicy.cpp` — presence truth table, count boundaries
(inclusive) + negative-threshold fail-open, and `ResolveGatePower` (0 ⇒ primary,
n ⇒ n-1), following the existing style.

### Engine (`BotRotation.cpp`)

`EvaluateStepConditions` gains the new `case`s (in-core, not unit-tested — it needs
a live `Player`/`Unit`):

- **Presence (1007–1010):** resolve `present = owner->GetAura(Value1) != nullptr`
  with **no caster filter**; `owner` is the victim for 1007/1008, the bot for
  1009/1010; `requirePresent` is true for `*_HAS`, false for `*_MISSING`. A
  `Value1 == 0` (no aura named) is malformed → fail-open (skip the rule), never a
  self-referential step-spell default (presence checks have no sensible "own
  spell" fallback).
- **Count (1011/1012):** `power = ResolveGatePower(Value2, bot->GetPowerType())`;
  `actual = bot->GetPower(power)`; `ShouldCastForPowerCount`. A class lacking that
  power reports 0 → at-least fails, at-most passes (fail-safe).
- **1003/1004:** now `power = ResolveGatePower(Value2, bot->GetPowerType())` then
  `bot->GetPowerPct(power)` instead of always the primary power. `GetPowerPct` on
  an absent power returns 0 → same fail-safe direction as counts.

No change to `SelectSpell`'s cast-mechanics gates or the positive/self-cast site in
`BotMgr` — the new opcodes are ordinary conditions.

**Fail-open invariants preserved:** unknown opcodes pass; malformed data (no aura
id, negative count threshold) passes; all rules on a step AND together (the
stock-data OR question is out of scope and unchanged).

### Data

**Framework + tests only this slice.** Bots run custom steps solely for
**sub-level-10 Initial** Hunter/Priest/Warrior, where none of these opcodes can
truthfully fire (no procs, no combo points / Holy Power / soul shards, no
meaningful setup debuffs). Shipping a live hotfix row that can't trigger would
misrepresent game mechanics, so instead this spec carries **worked examples** (for
authors, once bots can reach the relevant levels — itself gated by the level-boost
crash fix):

- **Reactive proc.** Retribution Paladin (spec ID as authored): step spell =
  Templar's Verdict; rule `1009` `Value1 = <proc aura id>` → cast only while the
  proc buff is up.
- **Finisher.** Same Ret Paladin: step spell = Templar's Verdict; rule `1011`
  `Value1 = 3`, `Value2 = 11` (Holy Power = POWER_HOLY_POWER 9, +1+1 encoding →
  `10`; author verifies the enum at authoring time) → spend only at ≥3 Holy Power.
  The builder step carries `1012` with the same power to avoid overcapping.
- **Setup debuff.** A follow-up damage step gated by `1007` `Value1 = <debuff id>`
  so it fires only after the setup lands; a raid-debuff applier gated by `1008`
  with that debuff id so bots don't clip an existing application.

These are appendix data, not shipped SQL.

## Verification

- Pure layer: compile the helpers standalone
  (`g++ -std=c++20 -Wall -Wextra -Werror`) and assert the new cases (presence truth
  table, count boundaries + negative fail-open, `ResolveGatePower` mapping),
  mirroring the catch2 cases. Full-core compile with the next `docker compose
  build`.
- In-game: deferred — no sub-10 data exercises these. When higher-level bots exist,
  author one of the worked examples and watch the `bots` DEBUG rotation log
  (e.g. Ret Paladin should hold Templar's Verdict until ≥3 Holy Power and the proc
  is up).

## Out of scope (unchanged)

Decoding Blizzard's stock opcodes and the stock multi-rule AND/OR/priority question
(both blocked/deferred, see ROADMAP); ally-heal *targeting* (a cast-site target
change, not a condition); interrupt/dispel/cooldown-usage primitives; per-rule
OR-groups on our own steps.

# Headless bot default specialization

**Date:** 2026-07-04
**Status:** designed
**Area:** player-bots (`src/server/scripts/Custom/Bots/`), bot login path
(`WorldSession::LoadBotCharacter`)

## Problem

Headless bots have **empty combat kits**. Investigation (2026-07-04) confirmed:

- The depletion is bot-account-specific and consists of the **spec-delivered**
  ability set (`SpecializationSpells`); skill-line spells (pet spells, professions)
  and the Assisted Combat button survive.
- It is **not** an active strip: a level-11 bot spawned/despawned live kept a full
  seeded 18-spell kit, and the automatic spec-reset paths
  (`InitTalentForLevel → ResetTalentSpecialization`) are **net-neutral** for a
  character already on the class default/Initial spec — which every bot is.
- **Root cause:** on retail, real combat abilities come from the character's
  **chosen specialization**, and a player picks a spec at level 10 through a
  *client* prompt. A headless bot has no client, so it **never leaves the "Initial"
  spec**, which grants almost nothing. The kit was never granted, not removed.

This is the ROADMAP open issue *"give headless bots a valid default
specialization"* — the same root as the level-boost crash (unset spec state).

**Key enabling fact (proven live):** granted spells/spec **persist** across
spawn/despawn/save. So the fix is a one-time, idempotent assignment on login.

## Design

On the bot login path, when a bot is level ≥ `MIN_SPECIALIZATION_LEVEL` (10) and
still on the Initial (or an invalid) spec, assign the class's configured default
specialization and learn its spells. Below 10, or when a real spec is already set,
do nothing.

### Policy

1. **Level < 10:** leave as-is (Initial is correct; specs unlock at 10, and the
   custom Initial-spec Assisted Combat data already covers sub-10 bots).
2. **Current spec is a valid, non-Initial spec for the class:** leave as-is
   (respects a deliberately-set spec, incl. the future `.bot spec` command).
3. **Current spec is Initial or invalid, and level ≥ 10:** assign the default spec
   for the class (table below), set the active talent group to that spec's
   `OrderIndex`, and `LearnSpecializationSpells()`.

Idempotent: after step 3 the bot has a valid non-Initial spec, so subsequent
logins hit step 2 and no-op.

### Default spec table (class → ChrSpecialization ID)

Mostly damage; Paladin/Druid tank and Priest heal per owner preference. (Tank/heal
bots get the *kit* now; tank threat AI and ally-heal targeting are separate future
work — a role-spec bot will not truly tank/heal until those land. Recorded so the
choice is intentional, not a surprise.)

| Class | Spec | ID | Role |
|---|---|---|---|
| Warrior | Arms | 71 | DPS |
| Paladin | Protection | 66 | Tank |
| Hunter | Beast Mastery | 253 | DPS |
| Rogue | Assassination | 259 | DPS |
| Priest | Holy | 257 | Heal |
| Death Knight | Frost | 251 | DPS |
| Shaman | Elemental | 262 | DPS |
| Mage | Frost | 64 | DPS |
| Warlock | Destruction | 267 | DPS |
| Monk | Windwalker | 269 | DPS |
| Druid | Guardian | 104 | Tank |
| Demon Hunter | Havoc | 577 | DPS |
| Evoker | Devastation | 1467 | DPS |

### Pure policy helpers (unit-tested) — `BotSpecPolicy.{h,cpp}`

- `int32 DefaultSpecForClass(uint8 classId)` → the table above; `0` for an unknown
  class (fail-safe: leave the bot alone).
- `int32 ResolveSpecToApply(uint8 classId, uint8 level, bool onInitialOrInvalidSpec)`
  → `0` (leave) when `level < MIN_SPECIALIZATION_LEVEL` or `!onInitialOrInvalidSpec`
  or the class is unknown; otherwise `DefaultSpecForClass(classId)`.

Determining `onInitialOrInvalidSpec` (needs DB2) stays in the caller:
`!cur || cur->ClassID != class || cur->ID == GetDefaultChrSpecializationForClass(class)->ID`.

Tests (`tests/game/BotSpecPolicy.cpp`, mirrors `BotRotationPolicy` style): each
class maps to the expected spec; unknown class → 0; sub-10 → 0; already-valid spec
→ 0; Initial at 10+ → the default spec.

### Apply step (in-core) — bot login callback

In `WorldSession::LoadBotCharacter`'s post-`HandlePlayerLogin` callback, right after
the existing `PLAYER_LOCAL_FLAG_OVERRIDE_TRANSPORT_SERVER_TIME` set:

- Gated by config `Custom.BotAutoAssignSpec` (default on).
- Compute `onInitialOrInvalidSpec`, call `ResolveSpecToApply`. If non-zero and the
  target `ChrSpecializationEntry` exists: set the primary spec + active talent
  group and learn the spec spells. Follow the **existing in-core spec-selection
  sequence** (as the client spec pick does) so talent/spec state stays consistent —
  this is what also resolves the boost-crash's unset-spec deref. The bot's normal
  save then persists it (no explicit extra save needed).

### Config

`Custom.BotAutoAssignSpec` (bool, default `1`), following the existing `Custom.Bot*`
config pattern (e.g. `Custom.BotAutoRevive`). Off = preserve legacy behavior.

## Verification

- Unit: `BotSpecPolicy` mapping + decision (see above).
- In-game: spawn a gutted bot (e.g. **Followerone**, priest) → confirm it receives
  Holy spec, learns priest spells, and (for a DPS test bot) the rotation engine
  fires real abilities. Confirm a bot already on a real spec is untouched, and a
  sub-10 bot is untouched. Confirm no save/`.bot remove` crash (boost-crash
  regression check).

## Out of scope / parking lot

- **`.bot spec <name> <spec>` command** — let the owner switch a bot's spec on
  demand (owner request). Recorded for a later slice.
- Tank threat AI and **ally-heal targeting** — role *behavior* (vs the kit this
  slice grants). Separate roadmap work; role-spec bots fight as imperfect DPS until
  then.
- Re-granting kits to already-damaged bots below 10 / choosing talents / glyphs.

## Docs to update in the same work

- `CHANGELOG-custom.md` — new *Code modification to upstream* (bot login spec
  assignment) + new custom files.
- Bot `ROADMAP.md` — resolve/advance the *"give headless bots a valid default
  specialization"* open issue; note the expected boost-crash resolution (pending
  in-game verify); add the `.bot spec` parking-lot entry.
- Player-facing note (per the longevity requirement): what spec each class bot gets
  and that it's automatic.

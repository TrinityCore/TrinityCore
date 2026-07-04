# Player-bot roadmap

Headless player-bots: a real `Player` driven by a `WorldSession` with a **null
socket**, owned by `BotMgr` and pumped each world tick by `bot_worldscript`. See
`README.md` for the M1 internals and `CLAUDE.md` (repo root) for the build/run and
the cross-cutting gotchas.

**North star:** recreate on this retail (12.0.5) fork the solo-friendly experience
AzerothCore/WotLK gets from **mod-playerbots** (companion bots that fill a party so
one player can run group content) + **Solocraft** (scaling group content down so a
solo/small group can clear it). The bot milestones below are the *playerbots* half;
the *Solocraft* content-scaling half is **not started** (only `Instance.IgnoreLevel`
exists). Full framing — parity target, retail-specific differences, and what we do
that mod-playerbots doesn't — in **`docs/solo-wow-parity.md`** (North star section +
the full parity/gap map); aspirational feature backlog in
`docs/bot-ux-future-milestones.md`.

Status: **M1 ✅ · M2 ✅ · M3 ✅ · M4 cohort foundation (started) · M5–M8 (planned) · rotation engine (separate track, first pass landed)**

GM commands: `.bot add/remove/follow/stay/count`. `add`/`remove`/`stay`/`count`
run from the console/SOAP; `follow` needs an in-world player.

---

## M1 — Spawn a static headless bot ✅

Load a named character into the world as a bot with no client and no AI.

- `BotMgr::AddBot` builds a `WorldSession` with a null `WorldSocket` and reuses the
  real async login machinery (`LoadBotCharacter` → `LoginQueryHolder` →
  `HandlePlayerLogin`); the holder callback fires from the session's `Update()`.
- `SendPacket`/`SendDirectMessage` null-check the socket, so the whole packet flow
  is a harmless no-op for a bot.
- The bot is **not** registered in `World::m_sessions`, so it's "offline" to
  `/who`, `pinfo`, `tele name`, etc.

## M2 — Follow + zone with the master ✅

Chase the master and travel with them anywhere, including across maps and into
instances. `BotMgr::UpdateFollow`, every `BOT_FOLLOW_INTERVAL_MS` (500 ms):

- Same-map close → `MoveFollow`; fell behind (mount/taxi/teleport) → blink via
  `TeleportTo` to the master's position **and instance id**.
- **Cross-map port is a 3-step state machine the socketless bot drives itself**
  (no client to ack): `WaitingForSuspendTokenResponse` → `HandleSuspendTokenResponse`,
  `WaitingForWorldPortAck` → `HandleMoveWorldportAck`; near teleports use
  `HandleMoveTeleportAck`. This runs **before** the `IsInWorld()` guard — a port
  removes the bot from the old map before adding it to the new one, so guarding
  first strands it mid-port.
- **Dungeon entry:** a low-level bot must pass the instance LEVEL gate the GM
  master bypasses → the worldserver runs with `Instance.IgnoreLevel = 1`.

## M3 — Group + assist combat ✅

Join the master's party and fight alongside them.

- `BotMgr::EnsureGrouped` puts the bot in the master's party (forming one if the
  master is solo) so they share the same dungeon/raid instance.
- `BotMgr::SelectAssistTarget` + `BotCombatPolicy` pick the target: master's melee
  victim → master's selected target **while the master is in combat** → whatever is
  attacking the bot (`getAttackers` + combat refs). `Attack()` + `MoveChase()`
  drive the melee; a valid victim is kept through brief target gaps
  (`BOT_STALE_COMBAT_MS`).
- Assist eligibility uses the **master's** `IsValidAttackTarget` (assist what the
  master can attack); self-defense uses the bot's own now-reliable gate. The old
  "bot gate misfires" caveat is resolved — see Open issues.
- Scope: **melee auto-attack only**, no spells yet — that's M4.

---

## M4 — Cohort foundation (started)

Introduce the per-character companion-cohort model on top of the existing M3
runtime. This is the M4 scope **of record** (see the spec/plan below). The
data-driven rotation engine that earlier drafts folded into M4 is now a
**separate, deferred track** (see *Rotation engine* below); the **M3 melee loop
stays the combat baseline** until that track lands.

- **Started in this slice:** per-owner cohort persistence in the character DB,
  owner-scoped auto-spawn configuration, and pure policy helpers for level-band,
  catch-up XP gating, and continuity auto-accept decisions.
- **Scope:** persistent per-character cohort assignment; active vs benched
  membership; per-character auto-spawn config; cohort spawn-on-login flow; target
  level-band evaluation; catch-up XP state evaluation.
- **Success criteria:** logging into a character can auto-bring that character's
  active cohort (when enabled); different characters own distinct cohorts; the
  system can classify each companion as below / in / above band.
- **Bot auto-revive:** a dead bot resurrects at the master, but only while the
  master is alive (so it doesn't blink back into the same death). Gated by
  `Custom.BotAutoRevive` + `Custom.BotAutoReviveDelayMs`; logic in
  `BotMgr::UpdateFollow` via the pure `Bots::DeathPolicy::ShouldBotAutoRevive`
  helper (`BotDeathPolicy.{h,cpp}`). Part of the Death QoL feature — see
  `docs/superpowers/specs/2026-06-20-death-qol-design.md`.
- **Spec prerequisite (carried forward for the rotation track):** specs unlock at
  level 10. ⚠️ Don't `.character level` a spawned bot to reach that — the console
  boost crashes the worldserver on save; level by playing/escorting (see Open
  issues).

Design of record: `docs/superpowers/specs/2026-06-20-companion-cohorts-design.md`,
`docs/superpowers/plans/2026-06-20-companion-cohorts.md`.

## M5 — Continuity (planned)

Lifecycle behaviors that keep the cohort together during real play: accept
resurrection; death recovery + rejoin when no res is available; accept summons;
basic travel-continuity handling for party cohesion. Success: ordinary deaths and
summons don't permanently fracture the cohort, and companions rejoin without a
manual despawn/respawn.

## M6 — Visibility (planned)

Expose companion progression to the owner simply: cohort status view; quest list
with per-objective progress (e.g. `3/12 Northwatch Lugs`); compatibility /
blocked reasons (wrong faction, level mismatch, missing prerequisite chain, zone
incompatibility); catch-up XP state. Success: the owner can see why a companion is
behind or blocked, and enough quest progress to help it catch up.

## M7 — Party progression (planned)

Real grouped progression: XP gain while adventuring with the owner; catch-up XP
multiplier when below band (auto-off once back in band); grouped quest
advancement; rough level parity over time — all from normal play, not DB edits.

## M8 — Adventure actions (planned)

First practical self-maintenance while the owner is present: loot evaluation;
equipping obvious upgrades; basic vendor repair; selling junk. Success: companions
stay reasonably usable without per-step manual intervention.

---

## Rotation engine — real ability usage (separate track, first pass landed)

**Tracked separately from the M4 cohort milestone.** It layers on top of the M3
baseline (target selection, chase/movement, stale-combat handling, melee
fallback); sequencing relative to M5–M8 is open. Melee auto-attack remains the
fallback whenever no ability is castable.

- **Intended data source:** the Assisted Combat DB2 tables (`AssistedCombat`,
  `AssistedCombatRule`, `AssistedCombatStep`) — Blizzard's per-spec ability
  priority lists, already loaded in-core. Retail resolves the Single-Button
  Assistant **client-side**, which a headless bot can't use — so this is a
  **server-side resolver** that walks the spec's step list and casts the top
  castable ability. (Stores reached via `extern` decls added to `DB2Stores.h`.)
- **Resolver — DONE (castability-priority first pass):** `BotRotation::SelectSpell`
  builds a per-spec priority list from `AssistedCombat` → `AssistedCombatStep`
  (ordered by `OrderIndex`), cached on first use. Each combat tick it returns the
  highest-priority ability the bot can actually cast — known (`HasSpell`), off
  cooldown/GCD (`SpellHistory`), affordable (`CalcPowerCost` vs `GetPower`), in
  range — and `BotMgr::UpdateFollow` casts it at the victim; melee carries the
  rotation between casts and when nothing is castable. Sourced from **steps, not
  rules**, which is also what the low-level Hunter hotfix spike ships.
  - ⚠️ The rule `ConditionType` / `ConditionValueN` columns are **not evaluated
    yet** — this is the next slice (decode the condition opcodes). Until then the
    resolver is priority + castability only, so it may fire an ability whose retail
    condition wouldn't be satisfied.
- **Target retention fix — DONE:** the bot now holds its current victim when the
  master retargets a *friendly* (e.g. a healer clicking a party member to heal).
  `BotMgr::UpdateFollow` validates the held mob with the *master*'s
  `IsValidAttackTarget` (alive + not-friendly + within leash) instead of the
  unreliable bot-side gate, routed through `BotCombatPolicy::ShouldKeepCurrentVictim`
  with a `BOT_STALE_COMBAT_MS` (2 s) grace window for transient LoS/phase blips.
- **Low-level data (Hunter / Priest / Warrior):**
  `sql/updates/hotfixes/master/2026_06_21_00_hotfixes.sql` ships custom
  `assisted_combat` Initial-spec steps for sub-10 Hunter, Priest, and Warrior bots
  (auto-applied by the updater; loaded server-side into `sAssistedCombatStore`,
  not the client). Unconditional damage only until the rule-condition slice lands.
  Supersedes the earlier manual Hunter spike file.
- **Condition framework — DONE (2026-07-04):** `EvaluateStepConditions` is now a
  full opcode dispatch over the fork vocabulary (custom steps only; stock opcodes
  stay fail-open): DoT upkeep (1000), target-health execute/opener (1001/1002),
  self-power floor/dump on the primary power (1003/1004), self-buff upkeep (1005),
  min-enemies AoE gate (1006). Positive candidates skip the range-to-victim gates
  and are cast **on the bot** (`SpellInfo::IsPositive` at the `BotMgr` cast site).
  Pure helpers + tests: `BotRotationPolicy` / `tests/game/BotRotationPolicy.cpp`.
  First data: Priest PW:F upkeep + Smite 15% mana floor
  (`sql/updates/hotfixes/master/2026_07_04_00_hotfixes.sql`). Spec:
  `docs/superpowers/specs/2026-07-04-rotation-condition-framework-design.md`.
- **Open questions still to design:** decoding Blizzard's stock rule opcodes (see
  the *Decode slice* block below); cast-time abilities vs the melee chase (movement
  interrupts casts); self-heal / ally-heal targeting (needs friendly-target steps,
  not just self-cast); explicit power-type selection for the resource gates
  (Value2 reserved); and a fallback rotation for specs/levels with no Assisted
  Combat data.

### Decode slice — data captured + partial decode (2026-07-04, ON THE MACHINE)

**Status update (2026-07-04, run on the WSL2 host — NOT blocked here):** the earlier
"needs machine access" block only applied to the cloud container. On the real host the
full ruleset was dumped straight out of the running worldserver's in-memory
`sAssistedCombatRuleStore` (which = db2 + hotfix overrides, exactly as the server sees
it). No client addon, wago.tools, or db2 extraction needed — and zero ban risk (it reads
our own local server, never retail).

- **How it was captured:** a *throwaway* `.debug acdump [specId]` command (added to
  `cs_debug.cpp`, `Console::Yes`, logs `ACDUMP|` lines to `Server.log`), run via SOAP,
  then **reverted from source**. Re-add it the same way to regenerate.
- **Raw data (3024 rules: 3 custom, 3021 stock):**
  `docs/bots/decode-slice/acdump-ruleset-2026-07-04.csv`
  (columns: `ruleId,ruleOrder,field2,condType,v1,v2,v3,stepId,custom,stepSpellId,spec,spellName`).
- **Partial decode table** (cross-validated on Assassination Rogue 259 + Affliction
  Warlock 265 — opcode = `ConditionType`):

  | opcode | meaning | confidence | fork opcode |
  |---|---|---|---|
  | `0,2,14,56` | paramless gates on ~every step (castable / valid target / combat / range) | high | keep fail-open |
  | `15` | target **missing** aura `v1` (`v1` often the step's own DoT) | **high** | `1000` |
  | `10` | target **has** aura `v1` | med-high | — |
  | `9` / `16` | self/target **has** aura or proc `v1` (self-vs-target split still TBD) | medium | `1005`-ish |
  | `11` / `12` | **≥ `v1` enemies within `v2` yd** (AoE gate) | **high** | `1006` |
  | `27` | combo points **≥ `v1`** (finishers) | med-high | `1003/1004` family |
  | `33` | resource / health threshold `v1` | low | — |

  Full opcode frequency + ~40 still-undecoded codes (3,4,28,49,54,58,63,67,70,…) are
  derivable from the CSV (`awk -F, '{print $4}' | sort | uniq -c`).

- ⚠️ **BLOCKER before any stock opcode ships — multi-rule combination semantics.** A stock
  step carries *several* `ConditionType` rows. Our `EvaluateStepConditions` **ANDs** every
  rule on a step. Stock data suggests that's sometimes wrong: Warlock Corruption has two
  `15` rows for *different* debuff ids, where "missing **either**" (OR) is the sensible
  reading, not "missing **both**" (AND). Shipping stock opcodes under AND would **regress
  max-level rotations**. Resolve how retail combines rows (AND / OR / priority, maybe keyed
  on `ruleOrder` or `field2`) BEFORE implementing — until then every stock opcode stays
  fail-open, which is the current, safe behaviour.

**Original investigation notes (historical — the data-access blockers below are now moot):**

Started scoping "the decode slice" (make the engine evaluate Blizzard's **stock**
`AssistedCombatRule.ConditionType` opcodes for max-level specs, instead of the current
fail-open). What we learned:

- **Current state:** the engine (`BotRotation::EvaluateStepConditions`) only interprets
  the fork's own opcode `BOT_COND_TARGET_MISSING_OR_EXPIRING_MY_AURA = 1000`, and only on
  our **custom** steps (ID ≥ `BOT_CUSTOM_ID_BASE` = 1000000). Every Blizzard stock-step
  opcode is fail-open (treated as eligible). That is deliberate: a wrong decode regresses
  max-level rotations, so fail-open must stay the default until a decode is *confirmed*.
- **The opcodes are undocumented.** TrinityCore never decodes them — retail resolves the
  Single-Button Assistant **client-side** (see `Player::LearnAssistedCombatSpell`, spell
  `1229376`). Public datamining (wago.tools / WoWDBDefs) exposes the column *values* but
  not their semantics. So the only path is **empirical decoding**: correlate each opcode
  with the step's spell mechanics (e.g. an opcode whose `ConditionValue1` == a known DoT's
  spell id, sitting on that DoT's step ⇒ "target missing my aura"; a value that is a
  health/resource threshold ⇒ execute/resource gate; etc.).
- **Why it's blocked from the cloud container:** empirical decoding needs the real, loaded
  ruleset, and it is **not reachable here** — this container has the source repo only: no
  running worldserver, no docker volumes, no client db2 files on disk, and the network
  policy blocks wago.tools (proxy returns 403 on CONNECT). The data lives on the WSL2 host.
- **Where the stock data actually is (important):** the DB table `assisted_combat_rule`
  (hotfixes DB) holds **only our custom/hotfix rows**, NOT the full stock ruleset. Blizzard's
  rules come from the client `AssistedCombatRule.db2` loaded into the in-memory
  `sAssistedCombatRuleStore` (merged with hotfix overrides). So the DB dump below is *not*
  enough on its own — the full stock rows must come from the db2/in-memory store.

**How to resume (on the machine):**
1. ✅ **DONE (2026-07-04).** The real loaded ruleset was dumped from the in-memory store via
   the throwaway `.debug acdump` command → `docs/bots/decode-slice/acdump-ruleset-2026-07-04.csv`
   (3024 rows). Re-run only if the client build / hotfixes change. (Original method kept
   below for reference; the DB-only SQL slice returns just our 3 custom rows, so it is
   *not* sufficient — the dump is required.)
   ```sql
   SELECT r.ID, r.OrderIndex, r.ConditionType, r.ConditionValue1, r.ConditionValue2,
          r.ConditionValue3, r.AssistedCombatStepID, s.SpellID
   FROM   assisted_combat_rule r
   LEFT JOIN assisted_combat_step s ON s.ID = r.AssistedCombatStepID
   ORDER BY r.AssistedCombatStepID, r.OrderIndex;   -- hotfixes DB; custom rows only
   ```
2. Correlate opcodes ↔ spell mechanics to build the decode table (see the partial table
   above; ~7 of ~50 opcodes decoded, ~40 remain). **Also resolve the multi-rule AND/OR/priority
   question flagged above — this gates implementation.**
3. Implement decoded opcodes in `EvaluateStepConditions` **behind confirmation** — keep
   any opcode we haven't positively identified fail-open. Add pure helpers to
   `BotRotationPolicy` + tests in `tests/game/BotRotationPolicy.cpp` (mirrors the existing
   `ShouldCastForMissingOrExpiringAura` pattern), then verify in-game via the `bots` DEBUG
   rotation log.

**Note:** a fully implementable, non-blocked alternative also exists if we don't want to
wait on Blizzard's data — generalize `EvaluateStepConditions` into a proper opcode dispatch
and extend the **fork's own** opcode vocabulary (self-buff missing/expiring, target-health
execute %, caster resource %, target-aura-by-anyone, min-enemies for AoE), authored on our
steps, keeping Blizzard's opaque opcodes fail-open. That improves the specs we control and
is unit-testable here; it just isn't "decoding Blizzard's data."

- **Spec prerequisite:** specs unlock at level 10. ⚠️ Don't `.character level` a
  spawned bot to reach that — the console boost crashes the worldserver on save;
  level by playing/escorting (see Open issues).

## Later — multi-bot parties & tactics (parking lot)

Beyond the cohort milestones, recorded so they aren't lost (see the spec's
parking lot for the full list): multi-bot groups with role awareness
(tank/heal/dps) enough to **fill a dungeon group** behind one player;
stance-style commands; AoE avoidance / pull logic; dungeon & raid support; and
further out, economy/AH, social/personality, and LLM-backed systems.

- **`.bot spec <name> <spec>` command** — let the owner switch a bot's specialization
  on demand, overriding the auto-assigned class default (see the *headless bot default
  specialization* work). Pairs with the future role behaviour (tank threat AI,
  ally-heal targeting) so a role-spec bot actually plays its role.

---

## Open issues (carried forward)

- ✅ **RESOLVED (fix landed 2026-07-04, in-game verify pending) — bots have empty
  combat kits.** Investigation (spawn/despawn spellbook diffing on the live server)
  found bot-account characters stripped of their spec-delivered abilities: skill-line
  spells (Hunter pets, professions) and the Assisted Combat button survived, but the
  castable kit was gone. **Not an active strip** — a level-11 bot kept a seeded 18-spell
  kit through a full spawn→despawn→save cycle, and the automatic spec-reset paths are
  net-neutral for a character already on the class default/Initial spec (which every bot
  is). **Root cause:** headless bots never do the client level-10 spec pick, so they stay
  on the Initial spec, which grants almost nothing — the kit was never *granted*. **Fix:**
  assign a real default spec on login (`BotMgr::EnsureSpecialization`; see the *headless
  bot default specialization* CHANGELOG entry + spec), which also unblocks the rotation
  engine and is expected to resolve the level-boost crash (same unset-spec root).
- ✅ **RESOLVED — bot-side visibility gate ("`CanSeeOrDetect` unreliable").** The M3
  symptom was that `bot->IsValidAttackTarget` rejected *every* target (the bot
  behaved as if it could see nothing), which forced assist to route through the
  **master's** validity. **Root cause:** `Player::CanNeverSee` short-circuits on
  `!HasPlayerLocalFlag(PLAYER_LOCAL_FLAG_OVERRIDE_TRANSPORT_SERVER_TIME)`, so without
  that flag it returns `true` for *everything* → `CanSeeOrDetect` is false for
  everything → `IsValidAttackTarget` rejects everything. A real client sets that flag
  during its login init-mover / time-sync handshake; a headless bot has no client and
  never did. **Fix (already shipped in the rotation slice):**
  `WorldSession::LoadBotCharacter` sets the flag right after `HandlePlayerLogin`
  (`CharacterHandler.cpp`; see the *Rotation engine* CHANGELOG entry). The flag is
  set-once and never cleared anywhere in the core, so it survives every cross-map
  teleport for the bot's whole session.
  - **Static trace confirming the gate is now reliable:** with the flag set,
    `CanNeverSee` passes; the attack-target path builds `CanSeeOrDetectExtraArgs` with
    `DistanceCheck = false`, so the sight-range check is skipped; and `CanDetect`
    returns true for any non-stealth / non-invisible mob. So `bot->IsValidAttackTarget`
    now succeeds for ordinary hostile targets on the bot's own gate.
  - **Current code state:** self-defense (`BotMgr::SelectAssistTarget`) already uses
    the bot's own `IsValidAttackTarget`; assist keeps the master's validity as the
    correct "assist what my master can attack" semantics (also a cheap safety net) —
    not a visibility workaround. No further core change is needed.
  - ⚠️ **In-game reconfirmation (do on the machine):** pull a solo bot (master NOT in
    combat) into aggro range of a hostile mob and confirm it fights back on its own —
    i.e. self-defense works without the master engaging first. Static analysis says it
    does; this is the one runtime check that wasn't possible from the cloud container
    where this was reconciled. If it does *not* self-defend, a residual gate exists and
    this item reopens.
- **Console level-boost crash** — *mitigated by a guard; real fix still open.*
  `.character level <bot> <n>` / `.levelup` boosts a spawned bot via `GiveLevel`,
  which crashes the worldserver on the bot's next save (e.g. `.bot remove` →
  `~WorldSession` → `LogoutPlayer(true)` → `SaveToDB`).
  - **Diagnosis (static; not yet confirmed against a live backtrace).** A headless
    bot loads like a real character but never performs the **client-side
    specialization selection** a real player does at level 10
    (`MIN_SPECIALIZATION_LEVEL`). Boosting it across that threshold runs the level-up
    machinery (`GiveLevel` → `InitTalentForLevel` → `SendTalentsInfoData`, which walks
    per-spec talent groups) while the bot's `PrimarySpecialization` / active-talent-group
    state stays unset/`Initial` — i.e. inconsistent with its new level. The load path is
    defensive about this (`Player::_LoadTalents` area resets an invalid spec via
    `ResetTalentSpecialization`), but the **save/logout** path is not, so the mismatch
    bites on the next save. A *naturally* leveled level-10 bot (no spec chosen) saves
    fine, which is why this has only shown up via the console boost — but a bot leveled
    past 10 by play (M7) would likely hit the same, so the guard is a stopgap, not the
    cure.
  - **Guard shipped (this slice):** `HandleCharacterLevelCommand` /
    `HandleLevelUpCommand` (`cs_character.cpp`) now **refuse** a target whose
    `WorldSession::IsBot()` with a clear message instead of corrupting state — a GM
    console command must never crash the server. (Tracked under *Code modifications to
    upstream files* in `CHANGELOG-custom.md`.)
  - **Real fix (IMPLEMENTED 2026-07-04 — in-game crash re-verify pending):** give a
    headless bot a **valid default specialization** on login, mirroring the client's
    spec pick. Done via `BotMgr::EnsureSpecialization` (level-10+ bots on the Initial/
    invalid spec get their class default spec through the canonical
    `Player::ActivateTalentGroup`, which keeps talent/spec state consistent). This is
    the same unset-spec state behind the boost crash, so it is **expected to resolve the
    crash**; still verify with an actual boost once bots run on the rebuilt image. The
    `IsBot()` guard on `.character level`/`.levelup` stays as defence-in-depth. See the
    *headless bot default specialization* CHANGELOG entry + spec.
- **Bots leave the walkable path & fight from hazard terrain** — *observed 2026-07-04 in
  the Orgrimmar dungeon (Ragefire Chasm), needs investigation.* Bots followed and fought
  well overall, but **left the intended route** — jumping down ledges into the central
  **lava** and fighting from there instead of staying on the path a player would take. Two
  distinct problems, likely independent:
  1. **Pathing / navmesh off-route drops.** The follow/assist movement lets bots drop off
     ledges into terrain a player wouldn't route through. Open question: is the drop a
     *fall* (chase gave up on a navmesh path and went point-to-point / fell), or does the
     mmap mark the lava floor as walkable so the navmesh genuinely routes across it?
     Check whether follow/chase uses full navmesh pathing vs. straight-line, and whether
     the lava basin is in the mmap walkable set.
  2. **No environmental (lava) damage taken.** The bots took **no damage** in the lava.
     Leading hypothesis fits the recurring *headless-bot-has-no-client* theme (cf. the
     visibility flag and the self-driven teleport acks): a standing player's liquid/terrain
     status is normally driven by its **client movement packets**, which feed
     `Player::UpdateUnderwaterState` → periodic `EnvironmentalDamage` (lava/slime/drowning).
     A socketless bot sends no movement updates, so the server may never register it as
     *in lava* and the damage tick never fires. If so, this is the same latent class as the
     visibility gate — bots would also skip drowning/fatigue and any liquid-triggered
     mechanic. ⚠️ Untested alternative: that basin may not be normally player-reachable, so
     there may be no hazard volume there at all (user hadn't tried getting a real player in).
  - **Next steps (on the machine):** (a) get a GM/player down into the RFC lava to confirm
    it damages *players* there at all (rules out "no hazard volume"); (b) check whether
    `Player::UpdateUnderwaterState` ever runs for a socketless bot, and how/if its liquid
    state is updated server-side without client packets; (c) inspect the follow/assist
    movement generator for off-route falls vs. deliberate navmesh routing.

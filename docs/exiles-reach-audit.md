# Exile's Reach — vertical-slice audit (2026-07-04)

Audit of the full Exile's Reach (NPE) start experience on this fork (world DB
build 67823 / 12.0.5), driven by the user's report of quest-flow and interaction
bugs. Goal: a working end-to-end slice — ship crash → beach → inland quests →
Darkmaul Citadel — on both factions.

**Remediation vehicle decided:** regenerate the missing data from a **retail
packet sniff** (TrinityCore **Ymir** sniffer, **12.0.7 / build 68275**) →
**WowPacketParser** (pinned to 68275) → extract the Exile's-Reach slice → merge
into the 67823 world DB. Note the patch gap: retail is **12.0.7/68275**, the
server is **12.0.5/67823** — harmless here because Exile's Reach is frozen legacy
content (quest relations, spellclick, spawns unchanged across 12.0.5→12.0.7); the
gap only affects systems we are not touching. Sniffing is the right tool because everything broken here is *sniffable
data*, not bespoke logic. Missing boss scripts are the exception (C++ work the
sniff informs but does not write).

Data source: live world DB (`world`), `zone_exiles_reach.cpp`,
`DarkmaulCitadel/`.

## Coverage boundary

Everything from the **ship through ~Westward Bound / the ruins** is solid: rich
C++ scripts in `zone_exiles_reach.cpp` plus fully-wired quest data (real
quest-giver + turn-in NPCs). Coverage then **thins out progressively** through the
back half of the zone.

Working (scripted + wired): Warming Up, Stand Your Ground, Brace for Impact, the
ship/crash scenes, Murloc Mania, Emergency First Aid*, Finding the Lost
Expedition, Cooking Meat, Enhanced Combat Tactics, Northbound, Taming the Wilds,
Down with the Quilboar / Quilboar Shadow Magic, Scout-o-Matic 5000, Stocking Up on
Supplies, Re-sizing the Situation, Ride of the Scientifically Enhanced Boar
(Torgok), Westward Bound. (*First Aid works but only the manual way — see Gap 2.)

## Gaps (prioritized)

### Gap 1 — Missing quest-giver/turn-in data across the back half (HIGH)
From **The Harpy Problem** (A 55196 / H 59943) onward — harpy/pit/**spider cave**
(Who Lurks in the Pit 55639/59949), rescue Meredy Huntswell / Herbert Gloomburst,
Harpy Culling, Purge the Totems, Message to Base, the **ogre siege** (Right
Beneath Their Eyes → Like Ogres to the Slaughter → Catapult Destruction →
Controlling their Stones → An End to Beginnings), and the two **Darkmaul entry**
quests (To Darkmaul Citadel, Dungeon: Darkmaul Citadel) — quests have **no
`creature_queststarter` on either faction**. Alliance additionally has **no
`creature_questender`** (Horde at least has turn-in NPCs: Bo 167291, Thrall
167212). No `quest_template_addon` chain rows either.

Offering runs entirely on **256 phase conditions** (`conditions` SourceType 26)
keyed on quest state, with **no fallback creature relation**. When the phase /
quest-giver-status update doesn't refire reliably after a turn-in, the next
quest's `!` never appears — and since the prior step is already complete, there's
nothing to abandon and retry. **This is the user's "spider cave" bug**, and it is
systemic across this whole segment.

### Gap 2 — Missing interaction (spellclick) data, selective (MEDIUM)
The **Emergency First Aid** wounded NPCs — Bjorn Stouthands (156609), Austin
Huxworth (156610), Kee-La (156612), and the Horde trio Lana/Bo/Mithdran
(166796/166786/166791) — have `npcflag = 0` and **no `npc_spellclick_spells`
row**. Retail carries the SPELLCLICK flag + a spellclick spell so you click the
body to auto-bandage; here the only path is target + manually use the First Aid
Kit item. Note spellclick **is** present for vehicle/mount quests (Scout-o-Matic,
Choppy Booster, Giant Boar) — so the gap is specific holes, not a global absence.
Recurs anywhere retail uses "click the NPC/object to interact."

### Gap 3 — Missing gameobjects referenced by objectives (MEDIUM–HIGH)
Two GOs referenced by ER quest objectives have **no `gameobject_template` row**:
`351423` ("Necrotic altar destroyed", quest 60174 The Divine's Shield) and
`376533` ("Rocks removed", quest 66349 Training Rock). If these gate a quest step
they soft-lock it. (16 gameobject objectives total in ER; the rest resolve.)

### Gap 4 — Darkmaul Citadel dungeon incomplete (HIGH for the finale)
The dungeon defines **3 bosses** — Tunk (157300), Gorgroth (156814), Ravnyr
(156501) — but only **`boss_tunk.cpp`** exists. **Gorgroth and the final boss
Ravnyr are unscripted**, and `EncounterCount = 2` in `darkmaul_citadel.h` is
inconsistent with 3 boss data types. The end of the vertical slice can't be
completed as intended.

### Gap 5 — Class-training "End" quests orphaned (MEDIUM)
The class-flavored finale of Enhanced Combat Tactics — A Warrior's End, A Rogue's
End, A Priest's End, A Paladin's Service, A Shaman's Duty, A Warlock's Bargain, A
Monk's Focus, A Druid's Form, A Mage's Knowledge, Hjalmar's Final Execution,
Resurrecting the Recruits, etc. (58914–59002 / 59951–59972) — are orphaned on both
factions. May soft-lock a given class's progression.

## WowPacketParser status (2026-07-04)

WPP master (`E:/WowPacketParser`, commit 7b744ea, already latest) **works for build
68275** once the **full solution** is built: `dotnet build WowPacketParser.slnx -c
Release` compiles the 22 version modules into `bin/Release/Parsers/`. WPP loads
`Parsers/WowPacketParserModule.V12_0_0_65390.dll` (the 12.0 module with the modern
UpdateFields handler) at runtime; building only the core `.csproj` omits it and WPP
falls back to the legacy parser → `EndOfStreamException` on every `SMSG_UPDATE_OBJECT`
→ empty output. With modules present: 97% parse success, real SQL.

Config for our slice (`bin/Release/WowPacketParser.dll.config`): TargetedDatabase=10
(Midnight), DumpFormat=4 (SQL Only), enabled flags creature/gameobject/areatrigger/
playerchoice/trainer.

## What a retail sniff ACTUALLY fills (revised after testing)

Parsing the Alliance panda-monk ER run yielded **spawns (281 creature entries),
waypoints (212), and phase assignments** — but **no** quest relations, spellclick,
gossip, or templates. Reason: on modern retail, template/relation data lives in the
**client DB2/hotfix files, not packets**, and the NPE back-half uses **phased
scripted offering**, not classic quest-giver relations (which is exactly why our DB —
derived the same way — lacks them too).

| Gap | Sniff provides? |
|-----|-----------------|
| 1 quest-giver relations | No (not in packets) — but sniff gives the **per-NPC phase assignment + spawn**, which directly informs the phasing-offer bug |
| 1 phase offering logic | Partial — `SMSG_PHASE_SHIFT` shows active phases per quest step |
| 2 spellclick | No — comes from client DB2 (`npc_spellclick_spells`) or hand-authored |
| 3 missing gameobjects | Spawn positions yes; template rows come from DB2 |
| 4 dungeon bosses | Spawns + ability casts inform the C++ boss AI (still hand-written) |
| 5 class "End" quests | No relations; phase/spawn data only |

**Implication:** the sniff is a useful *input* (spawn positions, the "runs up there"
waypoint path, which phase each quest-giver is in) but is **not** a push-button
source of the missing relation/spellclick/template rows. The ER fix will be
substantially **hand-authored**, informed by the sniff + this audit + the existing
Horde-side data. Full template extraction, if needed, is a separate DB2/CASC job.

## Capture checklist (make the sniff record everything)
- **Both factions**, fresh level-1 characters, full runs.
- Accept **and turn in every quest**, including the class-training "End" quests.
- Use the First Aid Kit by **clicking** the wounded (captures spellclick).
- Interact with every gameobject: harpy totems, catapults, ogre runestones, cocoons.
- Walk the whole zone so waypoint/phase transitions record.
- Enter **Darkmaul Citadel** and kill **Tunk, Gorgroth, and Ravnyr** (captures
  dungeon spawns + boss ability casts).

## Testing log (issues found in-client)

- **2026-07-04 — Sparring partner evades ranged attackers.** On a night elf hunter,
  Private Cole (ship sparring NPC, entry **160664**, `npc_cole_ship`, quest "Stand Your
  Ground" 58209) evades bow shots unless the player stands on top of him. The scripted
  sparring keeps the NPC near its spot, so a ranged attacker at distance trips the
  "can't reach victim → evade" behavior. Affects all ranged classes. Fix is AI/flag
  side (sparring AI in `zone_exiles_reach.cpp` `npc_sparring_partner_exiles_reach`, or a
  no-evade/large-leash on the sparring creature) — needs a rebuild, so batch it. Horde
  equivalent: Grunt Throg (`q59927_throg`). Independent of the quest-relation migration.

- **2026-07-04 — Player one-shotting early murlocs.** Night elf hunter kills Murloc
  Spearhunters/Watershapers in one hit, crit or not. Likely tuning (mob health low
  and/or player damage high); ties into the Solocraft/scaling north star. Low priority
  per user; needs a damage/health tuning pass (separate from this slice).
- **2026-07-04 — Jaina skips quest-offer dialog but grants the quest.** After a murloc
  quest turn-in, Lady Jaina Proudmoore (entry 156961 / phased 245397, 245686 — relations
  added in this migration) did NOT play the quest-details dialog/conversation, but the
  next quest WAS granted. So the mechanical chain works (relation fix flowing); the
  missing piece is the retail conversation/quest-details presentation (a Conversation/
  scene our DB likely lacks). Polish, not a blocker.

- **2026-07-04 — Gork the Basher evades/resets mid-fight (same class as Cole).** Gork
  = entry **156676** = `npc_ogre_overseer` (custom ScriptedAI). Fight goes fine then he
  evades + full-heals against a kiting hunter. Confirms the evade issue is in the
  **custom ER combat AI scripts**, not all mobs: the sparring partner overrides
  `EnterEvadeMode` (zone script line ~340) to suppress evade; `npc_ogre_overseer` (line
  ~4562) does NOT, so it uses default leash/no-path evade. Fix = add evade suppression /
  larger leash / ranged handling to the ER combat AIs (C++, rebuild). mmaps for map 2175
  are present (330 tiles), so it's not missing navmesh.
- **2026-07-04 — Lindie rescue narration is broken (blank portrait + blank text, then a
  murloc model).** After saving Lindie Springstock (149899), her portrait-narration
  Conversation shows a blank portrait and blank dialog, then a murloc appears in the
  portrait slot. = missing/incorrect **Conversation data** (conversation_template/actors/
  line + broadcast_text). Same family as the Jaina skipped-dialog issue. **Likely
  sniff-extractable** — SMSG_CONVERSATION is in the capture; WPP writes ConversationTemplate/
  Actors/LineTemplates. Enable conversation output and mine both sniffs.

- **2026-07-04 — Giant boar vehicle blocker (Re-sizing 56034 / Ride 55879).** Boar
  transforms to the giant boar then disappears and can't be ridden — progression blocker.
  Custom-scripted vehicle sequence (`npc_giant_boar_vehicle_q55879`,
  `spell_riding_giant_boar_q55879`, `npc_re_sized_boar_q56034`) driven by
  `SPELL_UPDATE_PHASE_SHIFT` (82238) refreshes. Symptom = boar ends up in a phase the
  player isn't in (phase-shift not refreshed / vehicle summon in wrong phase). C++/phase
  fix, rebuild batch. Pattern: the ER **custom vehicle + scripted-combat content** is
  where most in-client breakage clusters (this, Cole, Gork), vs the data gaps (relations,
  conversations) which are sniff-fixable.

- **2026-07-04 — Westward camp cluster (multiple issues at the outpost).**
  (a) **All class quests offered** to a hunter — class "End"/training quests have NO
  `quest_template_addon` row, so `AllowableClasses` can't gate them. Fix: add
  AllowableClasses from `QuestV2.db2`. NOTE: this migration added quest-giver relations
  for 4 of them (59347/59349/59958/60174) which newly exposed those 4 to wrong classes —
  AllowableClasses neutralizes that.
  (b) ~~Both factions' NPCs at the same camp~~ **CORRECTED — likely NOT a real bug.**
  The "wrong" NPCs (incl. undead the player had avoided) **vanished on quest-complete**;
  once that quest phase cleared, only the correct faction's people remained. So this was
  a **transient phase-transition state** (lingering undead-quest phase overlapping the
  camp), not broken faction separation — the phasing DOES separate correctly once the
  quest advances. (Also means the Horde relations added here aren't causing ongoing
  cross-faction offers.) CONFIRMED CLOSED — all Horde NPCs (Thrall, troll Provisioner)
  left with the undead phase; only correct-faction NPCs remain. Not a bug.
  (c) **Merchants give no quest credit and lack repair + sell-gray — PROGRESSION BLOCKER.**
  Provisioner NPCs missing VENDOR/REPAIR npcflags + `npc_vendor` data, so "Stocking Up on
  Supplies" (55194/59950) can't be completed — and a later quest appears to be phase-gated
  behind it (player got *Who Lurks in the Pit* but "the other quest" won't offer until the
  supplies quest is done). PRECISE ROOT: multiple phased Quartermaster Richter copies; the
  phase-active one (**156622**) has npcflag=0 / 0 items, while copies 156800 (641, 2 items)
  and 167429 (129, 7 items) work — and **none** have the REPAIR flag (4096). 55194's
  objectives are Type-14 criteria-tree ("buy/sell any item from Quartermaster Richter", ids
  84860/84855) so `.quest complete` can't credit them (turn-in stays grayed at Jaina 156807,
  who IS the correct ender).
  **CORRECTED / DOWNGRADED (player retest):** buy/sell actually WORKS on the correct Richter
  copy — the criteria credited and 55194 turned in fine. So NOT a hard blocker; the earlier
  "no credit" was likely the broken phase-copy (156622) or a phase/timing artifact. The
  "repair" is a **follow-up quest unlocked by completing Stocking Up on Supplies** — NPE
  teaching vendoring in stages, likely working-as-intended. REMAINING (minor): the broken
  phase-copy 156622 (no vendor flag/items) may still be reachable in some phase; verify the
  repair follow-up + sell-gray actually function once unlocked. Not a progression blocker.

- **2026-07-04 — ✅ VERIFIED: Alaria offers "Who Lurks in the Pit" (55639).** The
  quest-relation migration (2026_07_04_00_world.sql) fixed the reported spider-cave bug
  in-client. Sniff→relations→SQL pipeline proven end to end.

- **2026-07-04 — Cave (Who Lurks in the Pit 55639) can't be completed — BLOCKER.**
  (a) Can't right-click the **Thick Cocoon** (GO **339568**, type 10 GOOBER, lockID 3196,
  interaction spell 313324, no script, 5 spawned) to free trapped members → objective 1
  stuck. Likely the lock (3196) or interaction spell isn't resolving (Lock.db2 / spell
  data). (b) The "save Ralia / defeat Hrun" end-of-cave step never triggers because
  objectives are sequential and (a) blocks it. (c) Even if completed, 55639's ender is
  **245394 (unspawned phased copy)** → can't turn in. So the cave can now be *offered*
  (Alaria fix ✅) but not *completed* or *turned in* → this is the natural wall for the
  test run. Needs: cocoon interaction fix (lock/spell/DB2) + the phased-spawn batch.
- **2026-07-04 — Repair flag confirmed missing.** No Quartermaster Richter copy has
  `UNIT_NPC_FLAG_REPAIR` (4096); repair icon absent entirely. Add repair flag to the
  phase-appropriate Richter. Minor data fix.

## Verification checklist (after import)
- Re-run both factions; confirm each quest **auto-offers** with no stall.
- Confirm **click-to-bandage** on the First Aid wounded.
- Confirm the two gameobjects (Necrotic altar, Training Rock) complete their steps.
- Clear Darkmaul Citadel through **Ravnyr**.

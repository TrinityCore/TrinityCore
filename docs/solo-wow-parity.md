# solo-wow → TrinityCore feature-parity analysis

Comparison of the **`mountogdengc/solo-wow`** stack (AzerothCore / WotLK 3.3.5a +
mod-playerbots + QoL modules) against **this fork** (retail TrinityCore master,
client 12.0.5) — to decide where it makes sense to bring the retail fork to parity.

**Read this alongside `CHANGELOG-custom.md`** (the authoritative index of what this
fork already adds). This doc is the *gap map*; when a gap is closed, record the new
feature in `CHANGELOG-custom.md` and update the status here.

## North star (the "why")

The goal all of this serves: recreate the **mod-playerbots + Solocraft** solo-play
experience — *one player, backed by companion bots, able to level and clear group
content solo* — on retail 12.0.5, and lean into what retail lets us do that the WotLK
mods can't. Two halves:

- **Companion bots** (mod-playerbots): follow, group, fight, quest, loot, gear, and
  fill a dungeon behind one player. Done so far: headless bots spawn / follow / zone /
  assist-combat with a **real spec + rotation**, formations, and hunter pets.
  Questing / looting / gearing and multi-bot **role-filled parties** (with the tank-threat
  and ally-heal targeting that make role specs actually play their role) are the open
  M5+ work. Milestones: `src/server/scripts/Custom/Bots/ROADMAP.md`.
- **Content scaling** (Solocraft): scale group content down so a solo/small group can
  clear it. **Not started** (only `Instance.IgnoreLevel` exists).

**Where we go beyond mod-playerbots** (retail-only): a **server-side Assisted Combat
resolver** that drives bot rotations from Blizzard's *own* per-spec priority DB2 data
(plus a fork condition-opcode framework), persistent **companion cohorts**, and the
broad solo-friendly QoL layer in the ✅/🟢 sections below. And we **adapt, not clone**:
retail specs unlock at 10 via a client pick a headless bot can't do (so a bot is
assigned a spec on login), and there's no bundled client addon (bots are driven
server-side). Judge "are the bots good enough?" against that top line: one player +
bots clearing group content solo.

## The one framing fact

solo-wow is **WotLK 3.3.5a**; this fork is **retail 12.0.5**. Many of solo-wow's
"features" are WotLK-era mods that recreate behaviour **modern retail already ships
natively**. So parity frequently means "already there for free," not "port the mod."
Each item below is tagged accordingly.

Legend: ✅ already at parity · 🟢 native on retail (no work) · 🔴 doesn't make sense /
not possible on the retail client · 🟡 real gap worth doing.

---

## Already at parity ✅

| solo-wow feature | This fork's equivalent |
|---|---|
| Gathering yield multiplier | `Custom.GatheringYield` (entrypoint `TC_GATHERING_YIELD=3`) |
| Auction house bot | Upstream AuctionHouseBot enabled (seller + buyer) |
| XP / gold / drop-rate tuning | Server rate overrides (`Rate.Drop.*`, `SkillGain.Gathering`) |
| Instant self-revive | Death QoL (`.revive corpse`, player + bot auto-revive) |
| Any class uses any weapon | Custom weapon skills (all 15 weapon skill lines) |
| Party-fill bots | Headless player-bots (M1–M4 + rotation/formation/pets) — *capability gap, see 🟡* |

## Native on retail 12.0.5 — no work needed 🟢

- **Learn class spells on level-up** (solo-wow `mod-learn-spells`) — retail auto-grants
  class abilities by level.
- **Account-wide achievements** (`mod-account-achievements`) — retail Warband /
  account-wide by default.
- **All-races-all-classes** (`mod-arac`) — retail already opened nearly every combo;
  no client patch needed.
- **Dungeon/raid auto-scaling to group size** (`mod-autobalance`) — retail has
  ContentTuning, follower dungeons, Mythic+, and Timewalking scaling built in.
- **`[Story]` titles on the main questline** (`07_storyline_quest_titles.sql`) — retail
  already has the **Campaign** system: campaign quests carry a distinct icon and their
  own tracker/tab, so the main arc is already set apart from side quests.
- **Junk auto-sell** (`mod-junk-to-gold`) — retail ships a built-in **"Sell All Junk"**
  merchant button (plus grey-item settings); the WotLK pain point is already handled.
- **Early / free mounts** (`early_riding.lua`) — retail mounts are **account-wide
  (Warband)** and riding is automatic/cheap and unlocked early, so a fresh alt on an
  established account already has mounts from the start.

## Doesn't make sense / not possible on the retail client 🔴

- **"Every profession at once"** (`all_professions.lua`, `08/09/11/13/14`_*.sql) — the
  modern client only exposes **2 primary profession slots**. This fork already does the
  sensible subset: `custom_secondary_professions.cpp` grants Cooking/Fishing/Archaeology.
  Full parity is a hard client limitation.
- **Gnomish Army Knife / profession tool item** (`army_knife.lua`) — retail **removed**
  profession tool requirements; nothing to solve.
- **mod-individual-progression** (Vanilla→TBC→WotLK gating) — WotLK-specific and the
  opposite of a retail server's intent.
- **Full multi-camp profession-station system** (`09/11/13/14`_*.sql) — solo-wow put a
  train-all + reagent-vendor + forge/anvil station in *every* starter camp and its first
  town, to work around WotLK's 2-slot limit and scattered/sparse starter services.
  Overkill on retail (only 2 primary slots; modern starting flow already provides
  services). A *single, scoped* version is still worth doing — see 🟡 below.

---

## Real gaps worth doing 🟡

Ordered by effort. All are server-side and retail-compatible. Each should follow the
fork's existing patterns (custom login-script + `custom_script_loader.cpp`, or a config
flag in `World.{h,cpp}` + entrypoint env, or a versioned SQL migration), and land with a
`CHANGELOG-custom.md` entry in the same commit.

### Low effort — SQL / config / login-script

1. **Every mob drops its quest item every time** (solo-wow `02_quest_items_always_drop.sql`)
   — set quest-item loot chances to 100%. Retail equivalent: bump
   `creature_loot_template` / `reference_loot_template` chances for quest items, or a
   loot hook. *Big QoL for solo play.*
2. **Every beast skinnable, leather scaled to level** (`12_all_beasts_skinnable.sql`) —
   add `SkinLootId` + `CREATURE_FLAG_SKINNABLE` to beast templates lacking them.
3. **Every chest spawn point always populated** (`04_chests_always_spawn.sql`) — reduce
   chest GO spawn timers / pool gating.
4. **Long class buffs (~4h)** (`long_class_buffs.lua`) — extend recastable class buff
   aura durations. Note retail already lengthened/auto-applied many of these; scope to
   what's still short. Login-time re-application or a spell-duration hook.
5. **All-armor proficiency** — natural sibling of the existing all-weapons grant. Extend
   `custom_weapon_skills.cpp` (or a peer script) to grant cloth/leather/mail/plate
   proficiency so any class can wear any armor. *Cleanest single win; mirrors code that
   already exists.*
6. **Fireworks on level / world-boss kill announcement** (`mod-fireworks-on-level`,
   `mod-boss-announcer`) — pure flavor; low priority.

### Medium effort — content / C++ hook (like the existing custom scripts)

7. **Exile's Reach profession convenience station** (scoped-down `09/11/13/14`_*.sql) —
   ⚠️ **verify first:** retail professions may not be painful enough to warrant this (only
   2 primary slots; trainers are centralized; the DF profession system is different from
   WotLK). If it still feels worthwhile, a *single fun* station on the retail NPE start
   (Exile's Reach) — a train-all-recipes NPC + a small reagent vendor + a forge/anvil —
   would let a new character dabble in a profession before leaving the starter island.
   Content SQL (spawn NPC + gameobjects + gossip/trainer/vendor lists), no C++.
8. **Bot QoL** — extend `BotMgr`: auto-sell greys + auto-repair at vendors, **mount when
   the master mounts** (solo-wow `follow_mounts.lua`; currently a known TC limitation),
   and summon-at-innkeeper. Fits the existing bot follow/upkeep loop.

### Large / novel

9. **Tiered random enchants** (`tiered_random_enchants.lua`, replaces `mod-random-enchants`)
   — level-scaled Diablo-style bonus stats on looted/crafted/quest gear. Highest-impact
   loot feature; maps to a `Spell::DoCreateItem`-style hook + a scaling table + config.
   Write a design spec first.
10. **Automatic fishing** (`automatic_fishing.lua`) — AFK auto-cast loop. solo-wow does it
    in Eluna; this fork has no Eluna, so it'd be a C++ feature.
11. **LLM bot chat** (solo-wow `docker/playerbots-llm/`) — wire bots to a local
    OpenAI-compatible model for in-character chat. Novel; separate track.
12. **Close the bot capability gap** — mod-playerbots does questing, gathering, trading,
    gear management, and talents; the headless bots here do not yet. This is essentially
    the existing **M5+** bot roadmap (`src/server/scripts/Custom/Bots/ROADMAP.md`).

---

## Suggested order

1. Batch the **low-effort** items (1–6) — mostly SQL + one login-script, low risk. The
   cleanest single win is **all-armor proficiency** (5), which mirrors existing code.
2. **Bot QoL** (8) — builds directly on existing bot code.
3. Decide on the **Exile's Reach profession station** (7) after checking whether retail
   professions actually feel painful; build it as content SQL if yes.
4. Spec, then build, **tiered random enchants** (9).
5. Fold the rest (10–12) into the relevant roadmaps as design docs.

> ⚠️ Verification: C++ features need a full `docker compose build` (~30 min) and
> in-client check on the WSL2 host — that can't be done from a web/remote session.
> Author + commit here; build/verify on the host.

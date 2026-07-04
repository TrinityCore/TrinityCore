# Bot vision — mod-playerbots parity on retail, and where we go beyond it

**One line:** recreate the AzerothCore/WotLK **mod-playerbots + Solocraft** solo-play
experience on this **retail (12.0.5)** TrinityCore fork — a single player, backed by
companion bots, able to level and clear group content solo — and lean into the
things retail lets us do that the WotLK mods can't.

This is the "why" behind the bot work. The **authoritative feature index is
`CHANGELOG-custom.md`**; the **milestone plan is `src/server/scripts/Custom/Bots/
ROADMAP.md`**; aspirational UX ideas are in `docs/bot-ux-future-milestones.md`. This
doc just frames the north star so it isn't lost.

## The parity target (mod-playerbots)

The bar we're aiming at: companion bots that **follow, group, fight, quest, loot,
gear, and fill a dungeon group** behind one real player, plus **Solocraft**-style
scaling so group content is clearable solo/small.

Done toward it so far (see CHANGELOG for detail): headless bots that spawn, follow +
zone across maps/into instances, group + assist in combat, keep a real spec + ability
kit, hold ranged position / formations, and run hunter pets. **Not yet:**
questing, looting, auto-gearing, vendor/repair, multi-bot role-filled parties, and
**Solocraft-style content scaling (not started — only `Instance.IgnoreLevel` exists).**

## Retail context = deliberate differences from mod-playerbots

We are *not* cloning mod-playerbots line-for-line; retail changes the substrate:

- **Specs & talents.** Retail specs unlock at level 10 via a client pick a headless
  bot can't do, and kits are spec-delivered — so we assign a bot a real spec on login
  (*headless bot default specialization*). WotLK's model is different.
- **Rotations from Blizzard's own data.** Retail ships the **Assisted Combat /
  Single-Button Assistant** (per-spec ability priority lists in DB2). We resolve those
  **server-side** for bots. WotLK has no such thing, so mod-playerbots hand-codes
  rotations per class/spec — we instead read Blizzard's priorities and layer a
  data-driven condition framework on top.
- **Modern class kits/resources** (Holy Power, combo points, procs, etc.) drive our
  condition-opcode design.
- **Leveling paths** (Chromie Time, Exile's Reach) and modern content are retail-only.
- **No bundled client addon.** mod-playerbots is often paired with a UI addon; our
  bots are driven purely server-side (with SOAP/GM commands), so some UX has to be
  reimagined (see `docs/bot-ux-future-milestones.md`).

## What we do that mod-playerbots doesn't (our differentiators)

- **Server-side Assisted Combat resolver** using Blizzard's *own* per-spec priority
  data + a **fork condition-opcode framework** (DoT upkeep, execute/opener, resource
  gates, AoE, reactive procs, aura presence, power selection). Data-driven, unit-tested.
- **Companion cohorts** — persistent per-owner bot rosters with level-band / catch-up
  gating (M4 foundation).
- A broad **solo-friendly retail QoL layer** that complements the bots: custom
  professions & weapon skills, low-level crafted-gear item-level boost, retail
  base-stamina fix, food/drink restore floor, AH simulator, configurable rates,
  cross-faction play, pet battles, death QoL. (All in CHANGELOG.)

## Planned / will-do that mod-playerbots does and we don't yet

- **Solocraft-style content scaling** (the other half of the north star) — not started.
- Questing, looting, auto-gearing, vendor/repair (bot ROADMAP M5–M8).
- Multi-bot, role-filled parties (tank/heal/dps) enough to run a dungeon solo, incl.
  the tank-threat AI and ally-heal targeting that make role specs actually play their
  role.
- `.bot spec <name> <spec>` to override a bot's auto-assigned spec.

_When judging "are the bots good enough yet?", measure against the top of this doc:
one player + bots clearing group content solo, mod-playerbots-style, on retail._

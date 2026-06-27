# Formation extras + gathering yield (+ stat diagnostic) Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Add adjustable + persistent bot formation spacing, a gathering-yield multiplier, and temporary weapon/armor stat diagnostics — all in one rebuild.

**Architecture:** (A) `BotFormationPolicy::Offset` gains a `spacing` param; `BotMgr` keeps per-master spacing + persists preset/spacing to a new characters-DB table; `.bot formation spacing <n>` sets it. (B) a `Custom.GatheringYield` config multiplies item counts in the gathering-node loot branch only. (C) temporary `STAT-DIAG` logging at the weapon/armor apply sites to root-cause the 1-2 damage bug (removed before merge).

**Tech Stack:** C++ (TrinityCore master), Catch2, CharacterDatabase prepared statements + SQL migration, Docker Compose, in-game verification.

**Spec:** `docs/superpowers/specs/2026-06-27-formation-extras-and-gathering-yield-design.md`

**Merge note:** the diagnostic (Task 6) must NOT land on `main`. This branch is built + deployed for testing + data capture, but **merging is deferred** until the diagnostic is removed (and the weapon/armor fix is in) — a follow-up after we read the `STAT-DIAG` output.

---

## File structure
- `src/server/scripts/Custom/Bots/BotFormationPolicy.{h,cpp}` + `tests/game/BotFormationPolicy.cpp` — spacing param.
- `src/server/database/Database/Implementation/CharacterDatabase.{h,cpp}` — 2 statements.
- `sql/updates/characters/master/2026_06_27_00_characters.sql` — new table.
- `src/server/scripts/Custom/Bots/BotMgr.{h,cpp}` — spacing map + persistence + wiring.
- `src/server/scripts/Custom/Bots/cs_bot.cpp` — `.bot formation spacing`.
- `src/server/game/World/World.{h,cpp}`, `GameObject.cpp`, `docker/worldserver/entrypoint.sh` — gathering yield.
- `src/server/game/Entities/Player/Player.cpp` — temporary STAT-DIAG.
- `CHANGELOG-custom.md`.

---

## Task 1: Spacing parameter on the pure policy (TDD)

**Files:** `BotFormationPolicy.{h,cpp}`, `tests/game/BotFormationPolicy.cpp`

- [ ] **Step 1: Header — add the spacing param (default keeps current behavior).** In `BotFormationPolicy.h`, change the `Offset` declaration to:

```cpp
    // `spacing` = yards between adjacent slots (also drives base depth + circle radius).
    FormationOffset Offset(BotFormation preset, uint32 slot, uint32 count, float spacing = 2.5f);
```

- [ ] **Step 2: Failing test** — append to `tests/game/BotFormationPolicy.cpp`:

```cpp
TEST_CASE("Larger spacing yields proportionally larger offsets", "[BotFormationPolicy]")
{
    FormationOffset const tight = Offset(BotFormation::Column, 2, 4, 2.0f);
    FormationOffset const wide  = Offset(BotFormation::Column, 2, 4, 4.0f);
    REQUIRE(wide.distance > tight.distance);
    // column slot 2 at spacing s -> distance = s + 2*s = 3*s ; ratio 4/2 = 2x
    REQUIRE(wide.distance == Approx(tight.distance * 2.0f));
}
```

- [ ] **Step 3: Implementation** — in `BotFormationPolicy.cpp`, replace the file-local `BOT_FORM_STEP`/`BOT_FORM_BASE`/`BOT_FORM_RADIUS` usage with the `spacing` argument: base depth = `spacing`, step = `spacing`, radius = `spacing * 1.4f`. The function body becomes:

```cpp
FormationOffset Offset(BotFormation preset, uint32 slot, uint32 count, float spacing)
{
    switch (preset)
    {
        case BotFormation::Column:
            return FromCartesian(-(spacing + float(slot) * spacing), 0.0f);

        case BotFormation::Line:
        {
            float const center = float(count > 0 ? count - 1 : 0) * 0.5f;
            return FromCartesian(-spacing, (float(slot) - center) * spacing);
        }

        case BotFormation::Wedge:
        {
            uint32 const pair = slot / 2 + 1;
            float const sign = (slot % 2 == 0) ? 1.0f : -1.0f;
            return FromCartesian(-(float(pair) * spacing), sign * float(pair) * spacing);
        }

        case BotFormation::Circle:
        default:
        {
            uint32 const n = count > 0 ? count : 1;
            return FormationOffset{ spacing * 1.4f, (2.0f * BOT_FORM_PI * float(slot)) / float(n) };
        }
    }
}
```

Remove the now-unused `BOT_FORM_BASE`/`BOT_FORM_STEP`/`BOT_FORM_RADIUS` constants (keep `BOT_FORM_PI`). The existing `BotMgr` call `Offset(preset, idx, cnt)` still compiles via the default `spacing = 2.5f` (identical geometry: base 2.5, step 2.5, radius 3.5).

- [ ] **Step 4: Commit**
```bash
git add src/server/scripts/Custom/Bots/BotFormationPolicy.h src/server/scripts/Custom/Bots/BotFormationPolicy.cpp tests/game/BotFormationPolicy.cpp
git commit -m "feat(bots): formation spacing parameter (default preserves geometry)

Co-Authored-By: Claude Opus 4.8 <noreply@anthropic.com>"
```

---

## Task 2: Persistence DB layer (statements + migration)

**Files:** `CharacterDatabase.h`, `CharacterDatabase.cpp`, `sql/updates/characters/master/2026_06_27_00_characters.sql`

- [ ] **Step 1: Statement enum** — in `src/server/database/Database/Implementation/CharacterDatabase.h`, add two enumerators near the existing `CHAR_*_BOT_COHORT_*` entries:

```cpp
    CHAR_SEL_BOT_FORMATION,
    CHAR_REP_BOT_FORMATION,
```

- [ ] **Step 2: Prepare the statements** — in `CharacterDatabase.cpp`, next to the `CHAR_*_BOT_COHORT_*` `PrepareStatement` calls (~line 113-118):

```cpp
    PrepareStatement(CHAR_SEL_BOT_FORMATION, "SELECT owner_guid, formation, spacing FROM character_bot_formation", CONNECTION_SYNCH);
    PrepareStatement(CHAR_REP_BOT_FORMATION, "REPLACE INTO character_bot_formation (owner_guid, formation, spacing) VALUES (?, ?, ?)", CONNECTION_ASYNC);
```

- [ ] **Step 3: Migration** — create `sql/updates/characters/master/2026_06_27_00_characters.sql`:

```sql
CREATE TABLE IF NOT EXISTS `character_bot_formation` (
  `owner_guid` BIGINT UNSIGNED NOT NULL,
  `formation`  TINYINT UNSIGNED NOT NULL DEFAULT 1,
  `spacing`    FLOAT NOT NULL DEFAULT 2.5,
  PRIMARY KEY (`owner_guid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='Per-owner bot follow formation + spacing (custom).';
```

(Confirm the dir's existing files end with a blank line / match the updater's expected header style — open `sql/updates/characters/master/2026_06_20_01_characters.sql` and match the format.)

- [ ] **Step 4: Commit**
```bash
git add src/server/database/Database/Implementation/CharacterDatabase.h src/server/database/Database/Implementation/CharacterDatabase.cpp sql/updates/characters/master/2026_06_27_00_characters.sql
git commit -m "feat(bots): characters-DB table + statements for formation persistence

Co-Authored-By: Claude Opus 4.8 <noreply@anthropic.com>"
```

---

## Task 3: BotMgr spacing + persistence + wiring

**Files:** `BotMgr.h`, `BotMgr.cpp`

- [ ] **Step 1: Header members + decls** — in `BotMgr.h`:

Public (near `GetFormation`/`SetFormation`):
```cpp
    float GetSpacing(ObjectGuid master) const;
    void SetSpacing(ObjectGuid master, float spacing);
```
Private (near `_formations`):
```cpp
    std::unordered_map<ObjectGuid, float> _spacing;   // master guid -> follow spacing (yd)
    bool _formationsLoaded = false;                   // one-time DB load guard
    void LoadAllFormations();                         // eager-load persisted formations once
    void SaveFormation(ObjectGuid master);            // write-through preset+spacing
```

- [ ] **Step 2: Accessors + persistence** — in `BotMgr.cpp`, add (near `GetFormation`/`SetFormation`), and include `"CharacterDatabase.h"` if not already (check the includes):

```cpp
float BotMgr::GetSpacing(ObjectGuid master) const
{
    auto itr = _spacing.find(master);
    return itr != _spacing.end() ? itr->second : 2.5f;
}

void BotMgr::SetSpacing(ObjectGuid master, float spacing)
{
    _spacing[master] = spacing;
    SaveFormation(master);
}

void BotMgr::LoadAllFormations()
{
    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_BOT_FORMATION);
    if (PreparedQueryResult result = CharacterDatabase.Query(stmt))
    {
        do
        {
            Field* fields = result->Fetch();
            ObjectGuid const owner = ObjectGuid::Create<HighGuid::Player>(fields[0].GetUInt64());
            _formations[owner] = BotFormation(fields[1].GetUInt8());
            _spacing[owner]    = fields[2].GetFloat();
        } while (result->NextRow());
    }
}

void BotMgr::SaveFormation(ObjectGuid master)
{
    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_REP_BOT_FORMATION);
    stmt->setUInt64(0, master.GetCounter());
    stmt->setUInt8(1, uint8(GetFormation(master)));
    stmt->setFloat(2, GetSpacing(master));
    CharacterDatabase.Execute(stmt);
}
```

Update the existing `SetFormation` to write through:
```cpp
void BotMgr::SetFormation(ObjectGuid master, BotFormation preset)
{
    _formations[master] = preset;
    SaveFormation(master);
}
```

(Confirm the `ObjectGuid::Create<HighGuid::Player>(...)` + `master.GetCounter()` handling matches how `BotCohortMgr` binds/reads `owner_guid` — mirror it.)

- [ ] **Step 3: One-time load + spacing in the follow path** — in `BotMgr::UpdateFollow`, at the very top (before the squad pre-pass), add the one-time load:

```cpp
    if (!_formationsLoaded)
    {
        LoadAllFormations();
        _formationsLoaded = true;
    }
```

Then in the follow re-issue block, pass spacing into `Offset` and fold it into the re-issue key. Replace:
```cpp
            FormationOffset const f = BotFormationPolicy::Offset(preset, idx, cnt);
```
with:
```cpp
            float const spacing = GetSpacing(entry.master);
            FormationOffset const f = BotFormationPolicy::Offset(preset, idx, cnt, spacing);
```
and change the key line to include spacing (quantized to 0.1 yd):
```cpp
            uint32 const key = (uint32(preset) << 24) | ((idx & 0xFF) << 16) | ((cnt & 0xFF) << 8) | (uint32(spacing * 10.0f) & 0xFF);
```

- [ ] **Step 4: Commit**
```bash
git add src/server/scripts/Custom/Bots/BotMgr.h src/server/scripts/Custom/Bots/BotMgr.cpp
git commit -m "feat(bots): per-master formation spacing + load/save persistence + wiring

Co-Authored-By: Claude Opus 4.8 <noreply@anthropic.com>"
```

---

## Task 4: `.bot formation spacing` command

**Files:** `cs_bot.cpp`

- [ ] **Step 1: Add the optional value arg + spacing branch** — change the `formation` command's handler signature and body. The table row stays `{ "formation", HandleBotFormationCommand, rbac::RBAC_PERM_COMMAND_GM, Console::No }`. Replace the handler with:

```cpp
    static bool HandleBotFormationCommand(ChatHandler* handler, std::string const& arg, Optional<float> value)
    {
        Player* owner = GetOwner(handler);
        if (!owner)
            return false;

        // .bot formation spacing <yards>
        if (arg == "spacing")
        {
            if (!value)
            {
                handler->SendSysMessage("Usage: .bot formation spacing <yards>");
                handler->SetSentErrorMessage(true);
                return false;
            }
            float const spacing = std::clamp(*value, 1.5f, 8.0f);
            sBotMgr->SetSpacing(owner->GetGUID(), spacing);
            handler->PSendSysMessage("Bot formation spacing set to %.1f yd.", spacing);
            return true;
        }

        // .bot formation <preset>
        Optional<BotFormation> const parsed = BotFormationPolicy::Parse(arg);
        if (!parsed)
        {
            // Note: '|' is the WoW UI escape char, so list presets with commas.
            handler->SendSysMessage("Usage: .bot formation <line, wedge, circle, column>  or  .bot formation spacing <yards>");
            handler->SetSentErrorMessage(true);
            return false;
        }

        sBotMgr->SetFormation(owner->GetGUID(), *parsed);
        handler->PSendSysMessage("Bots now in %s formation.", arg.c_str());
        return true;
    }
```

Add `#include <algorithm>` (for `std::clamp`) if not already present in `cs_bot.cpp`. Confirm a `(ChatHandler*, std::string const&, Optional<float>)` handler is accepted by the command parser (TC chat commands support trailing `Optional<>` args — `.bot formation wedge` → value empty; `.bot formation spacing 4` → arg "spacing", value 4.0).

- [ ] **Step 2: Commit**
```bash
git add src/server/scripts/Custom/Bots/cs_bot.cpp
git commit -m "feat(bots): .bot formation spacing <yards> (and persist on set)

Co-Authored-By: Claude Opus 4.8 <noreply@anthropic.com>"
```

---

## Task 5: Gathering yield multiplier

**Files:** `World.h`, `World.cpp`, `GameObject.cpp`, `docker/worldserver/entrypoint.sh`, `worldserver.conf.dist` (if the fork keeps one in-tree; otherwise the conf is generated)

- [ ] **Step 1: Config enum** — in `World.h`, add to `enum WorldFloatConfigs` (before the `FLOAT_CONFIG_VALUE_COUNT` terminator), matching the existing `CONFIG_CUSTOM_*` style:
```cpp
    CONFIG_CUSTOM_GATHERING_YIELD,
```

- [ ] **Step 2: Load it** — in `World.cpp`, in the float-config load block (the `floats` array of `ConfigOptionLoadDefinition<float, ...>`), add:
```cpp
    { .Name = "Custom.GatheringYield"sv, .DefaultValue = 1.0f, .Index = CONFIG_CUSTOM_GATHERING_YIELD, .Min = 1.0f, .Max = 20.0f },
```
(Read the existing float-config block first to match the exact struct/initializer style; if the fork's `CONFIG_CUSTOM_*` floats live in a `rates` array instead, follow that.)

- [ ] **Step 3: The hook** — in `GameObject.cpp`, the `GAMEOBJECT_TYPE_GATHERING_NODE` branch of `GameObject::Use` (around line 3457-3471), immediately after the `loot->FillLoot(info->gatheringNode.chestLoot, LootTemplates_Gameobject, player, ...);` call, add:

```cpp
            if (float const yield = sWorld->getFloatConfig(CONFIG_CUSTOM_GATHERING_YIELD); yield > 1.0f)
            {
                for (LootItem& lootItem : loot->items)
                {
                    if (ItemTemplate const* itemProto = sObjectMgr->GetItemTemplate(lootItem.itemid))
                        lootItem.count = std::min<uint32>(uint32(std::ceil(lootItem.count * yield)), itemProto->GetMaxStackSize());
                }
            }
```

Read the surrounding code first to confirm: the `Loot* loot` variable name in scope, that `loot->items` is the item vector (`std::vector<LootItem>`), and that `<cmath>`/`<algorithm>` + `World.h`/`ObjectMgr.h`/`ItemTemplate.h` are included (add includes only if missing). There are TWO loot-fill spots in that branch (the personal-loot create + a possible re-roll path) — apply the multiplier right after the relevant `FillLoot`.

- [ ] **Step 4: Live value via entrypoint** — in `docker/worldserver/entrypoint.sh`, add an env default near the other `Custom.*` ones:
```sh
GATHERING_YIELD="${TC_GATHERING_YIELD:-3}"
```
and a `set_conf` line with the other `set_conf "Custom.*"` calls:
```sh
set_conf "Custom.GatheringYield"  "$GATHERING_YIELD"  "$CONF"
```

- [ ] **Step 5: Commit**
```bash
git add src/server/game/World/World.h src/server/game/World/World.cpp src/server/game/Entities/GameObject/GameObject.cpp docker/worldserver/entrypoint.sh
git commit -m "feat(gathering): Custom.GatheringYield multiplier on gathering-node loot (default 3x)

Co-Authored-By: Claude Opus 4.8 <noreply@anthropic.com>"
```

---

## Task 6: Temporary weapon/armor STAT-DIAG (removed before merge)

**Files:** `src/server/game/Entities/Player/Player.cpp`

- [ ] **Step 1: Weapon diagnostic** — in `Player::_ApplyWeaponDamage` (Player.cpp:8173), immediately after `proto->GetDamage(itemLevel, minDamage, maxDamage);` (line 8183), add:

```cpp
    if (apply)
        TC_LOG_ERROR("server.worldserver", "STAT-DIAG WEAPON item={} ilvl={} quality={} invType={} class={} subclass={} dps={:.2f} min={:.2f} max={:.2f}",
            proto->GetId(), itemLevel, uint32(proto->GetQuality()), uint32(proto->GetInventoryType()),
            uint32(proto->GetClass()), uint32(proto->GetSubClass()), proto->GetDPS(itemLevel), minDamage, maxDamage);
```

- [ ] **Step 2: Armor diagnostic** — in `Player::_ApplyItemBonuses`, immediately BEFORE the `if (uint32 armor = proto->GetArmor(itemLevel))` line (Player.cpp:8161), add:

```cpp
    if (apply && proto->GetClass() == ITEM_CLASS_ARMOR)
        TC_LOG_ERROR("server.worldserver", "STAT-DIAG ARMOR item={} ilvl={} quality={} invType={} subclass={} armor={}",
            proto->GetId(), itemLevel, uint32(proto->GetQuality()), uint32(proto->GetInventoryType()),
            uint32(proto->GetSubClass()), proto->GetArmor(itemLevel));
```

Confirm `itemLevel` is in scope at that point in `_ApplyItemBonuses` (it is — it's used on the next line), and `TC_LOG_ERROR` uses fmt `{}` here (not printf). Verify `ItemTemplate::GetId/GetQuality/GetInventoryType/GetClass/GetSubClass/GetDPS/GetArmor` exist (they're used widely).

- [ ] **Step 2b: Fishing diagnostic** — in `Player::UpdateFishingSkill` (Player.cpp:5520), immediately after `uint32 fishingSkill = GetProfessionSkillForExp(SKILL_FISHING, expansion);` (line 5524), add a log that captures why a fishing attempt does/doesn't raise skill:

```cpp
    TC_LOG_ERROR("server.worldserver", "STAT-DIAG FISHING exp={} fishingSkillLine={} hasSkill={} value={} max={}",
        expansion, fishingSkill, (fishingSkill && HasSkill(fishingSkill)) ? 1 : 0,
        fishingSkill ? GetPureSkillValue(fishingSkill) : 0u, fishingSkill ? GetMaxSkillValue(fishingSkill) : 0u);
```

This logs once per fishing catch (a deliberate action — low volume): the zone's expansion, the resolved per-expansion fishing skill-line id, whether the character HAS that line, and its current/max value — which pinpoints whether the early `!HasSkill` or the `>= max` return is the culprit.

- [ ] **Step 3: Commit (clearly temporary)**
```bash
git add src/server/game/Entities/Player/Player.cpp
git commit -m "TEMP diag: log weapon/armor stats + fishing skill state (STAT-DIAG)

Temporary instrumentation to root-cause the 1-2 weapon damage / armor and the
stuck-fishing-skill issues. REMOVE before merging to main.

Co-Authored-By: Claude Opus 4.8 <noreply@anthropic.com>"
```

---

## Task 7: Changelog + build + deploy + verify + capture

**Files:** `CHANGELOG-custom.md`

- [ ] **Step 1: Changelog** — add a `## Bot formation spacing + persistence` paragraph (under the `## Bot formations` section) and a `## Gathering yield` section; add the two upstream-file edits (`GameObject.cpp`, `World.{h,cpp}`) to *Code modifications to upstream files*. Do NOT changelog the temporary STAT-DIAG (it's removed before merge). Keep entries terse, link the spec/plan. Commit:
```bash
git add CHANGELOG-custom.md
git commit -m "docs: changelog for formation spacing/persistence + gathering yield

Co-Authored-By: Claude Opus 4.8 <noreply@anthropic.com>"
```

- [ ] **Step 2: Build**
```bash
cd /e/TrinityCore
docker images trinitycore:local --format 'pre-build: {{.ID}}'
docker compose --progress plain build > build-batch.log 2>&1; echo "BUILD_EXIT=$?" >> build-batch.log
```

- [ ] **Step 3: Verify build** — `BUILD_EXIT=0`, no `error:`/`failed to solve`, image ID changed (link fails on undefined `BotMgr::SetSpacing`/`CONFIG_CUSTOM_GATHERING_YIELD`/`CHAR_SEL_BOT_FORMATION` if a file was missed). The `unpacking … rpc EOF` after `naming to docker.io/library/trinitycore:local` is a benign daemon blip if the image ID changed.

- [ ] **Step 4: Deploy** (applies the migration + new conf on restart)
```bash
docker compose up -d
docker logs tc-worldserver 2>&1 | grep -iE "World initialized|ready\.\.\.|character_bot_formation|Applying update" | tail -5
```

- [ ] **Step 5: Verify A + B in-game**
  - **Spacing:** with bots following, `.bot formation spacing 5` widens, `.bot formation spacing 2` tightens, out-of-range clamps; `.bot formation spacing` (no number) prints usage.
  - **Persistence:** set a preset + spacing, `docker compose restart worldserver`, log back in → bots reform the **same** preset + spacing (read from `character_bot_formation`).
  - **Gathering:** mine a vein + pick an herb → ~3× stack; a **chest** + a **creature corpse** → unchanged.

- [ ] **Step 6: Capture STAT-DIAG (weapon/armor + fishing data)**
  - Equip the Forsaken Shortsword (+ 2-3 other "1-2" weapons and an armor piece), and **fish a few times in Undercity**.
  - `docker logs tc-worldserver 2>&1 | grep "STAT-DIAG" | tail -40`
  - Record per item the resolved `ilvl`/`quality`/`invType`/`dps`/`armor` (→ wrong item level vs `GetDPS`/`GetArmor` zero path), and per fishing attempt the `exp`/`fishingSkillLine`/`hasSkill`/`value`/`max` (→ missing per-expansion fishing line vs already-at-max). These pinpoint all three root causes.

- [ ] **Step 7: Clean up build log** — `rm -f build-batch.log`

---

## Task 8: (post-observation, NOT executed in this plan) Fix + merge

Once Task 6's `STAT-DIAG` output is read and the root cause is known:
1. Implement the actual weapon/armor fix (separate spec/plan if non-trivial).
2. **Remove the Task 6 diagnostic commit** (so it never reaches `main`).
3. Rebuild, deploy, verify the fix.
4. Then PR + merge the whole branch (A + B + fix, no diagnostic) to `mountogdengc/TrinityCore`, sync `main`.

---

## Notes / guardrails
- The diagnostic must not merge — hold the PR until it's removed and (ideally) the fix is in.
- `Offset`'s `spacing` default (2.5) reproduces the prior geometry exactly, so Task 1 is non-breaking on its own.
- Gathering multiplier only touches `GAMEOBJECT_TYPE_GATHERING_NODE` — verify chests/creatures are unaffected in-game.
- Keep `BotMovementPolicy::FormationFollowAngle` (still unit-tested; unused by the follow path).

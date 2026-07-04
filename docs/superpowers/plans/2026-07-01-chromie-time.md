# Chromie Time Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Let a player talk to Chromie and choose a Chromie Time expansion, which scales the open world (mobs/quests/objects) to their level via TrinityCore's existing content-tuning redirect.

**Architecture:** The heavy lifting — content-tuning level redirection — is *already* implemented in TC master and reads `Player.m_playerData->CtrOptions` (`ConditionalFlags` + `ChromieTimeExpansionMask`) everywhere content is tuned (`ConditionMgr`, `LFGMgr`, `GameObject`, `Item`, `ItemBonusMgr`). This feature only needs to (a) let the player *set* those fields, and (b) persist the choice. We build it in two tiers: **Tier 1** = a GM/player command that sets the fields directly (proves scaling with zero protocol work); **Tier 2** = the real client flow (Chromie gossip → `CMSG_CHROMIE_TIME_SELECT_EXPANSION` → set fields → `SMSG_..._SUCCESS`), plus DB persistence.

**Tech Stack:** C++ (TrinityCore master, client 12.0.5 / build 67823), MySQL world+characters DBs, DB2 stores (`UiChromieTimeExpansionInfo`, `ContentTuning`). Build via `docker compose build` (full recompile — see `CLAUDE.md`).

**Domain note on testing:** This is an MMO server; there is no unit-test harness for gameplay. "Tests" here are **in-game verification** (log in, act, observe) plus **DB/SOAP assertions**. Each task ends with an explicit observable check and a commit. Update `CHANGELOG-custom.md` in the same commit per the fork rule.

**Key evidence (verified in source):**
- Gossip stub: `src/server/game/Entities/Player/Player.cpp:14162` — `case GossipOptionNpc::ChromieTimeNpc: // NYI break;`
- Interaction map already routes `ChromieTimeNpc → PlayerInteractionType::ChromieTime` at `Player.cpp:14196`.
- Opcodes: `CMSG_CHROMIE_TIME_SELECT_EXPANSION = 0x3A0292` (`Handle_NULL`), `SMSG_CHROMIE_TIME_SELECT_EXPANSION_SUCCESS = 0x420303` (`Opcodes.h:238,1331`; `Opcodes.cpp:347,1411`).
- Player field: `struct CTROptions { std::vector<uint32> ConditionalFlags; uint8 FactionGroup; uint32 ChromieTimeExpansionMask; }` at `UpdateFields.h:536`; `UpdateField<UF::CTROptions,32,40> CtrOptions;` at `UpdateFields.h:649`.
- Scaling entry point: `DB2Manager::GetContentTuningData(id, redirectFlag)` → `GetRedirectedContentTuningId(id, redirectFlag)` at `DB2Stores.cpp:2198/2200`; `redirectFlag` **is** `CtrOptions->ConditionalFlags`.
- DB2: `UIChromieTimeExpansionInfoMeta` at `DB2Metadata.h:24227`; PlayerCondition modifier `PlayerIsInChromieTime = 300` at `DBCEnums.h:1987`.

---

## File Structure

- `src/server/game/Entities/Player/Player.h` / `Player.cpp` — add `SetChromieTime(uint32 expansionId)` / `ClearChromieTime()` helpers that write `CtrOptions`. One responsibility: mutate the player field + trigger a content refresh.
- `src/server/scripts/Commands/cs_misc.cpp` (or a new `cs_chromie.cpp`) — Tier 1 `.chromie` command table.
- `src/server/game/Server/Packets/MiscPackets.h` / `.cpp` — `CMSG_CHROMIE_TIME_SELECT_EXPANSION` read struct + `SMSG_CHROMIE_TIME_SELECT_EXPANSION_SUCCESS` write struct.
- `src/server/game/Handlers/MiscHandler.cpp` — `WorldSession::HandleChromieTimeSelectExpansion`.
- `src/server/game/Server/Protocol/Opcodes.cpp:347` — bind the CMSG to the new handler.
- `src/server/game/Entities/Player/Player.cpp:14162` — route the gossip case to open the interaction.
- `sql/custom/world/chromie_orgrimmar.sql` — spawn Chromie `167032` + gossip option.
- `sql/updates/characters/` (or `sql/custom/characters/`) — persistence column.
- `CHANGELOG-custom.md` — feature entry (updated each task).

---

## Task 1: Data discovery — DONE ✅ (findings recorded below)

**Outcome:** The mapping is known, and research uncovered a **blocking upstream bug** that must be fixed first (new Task 1b).

**The redirect mechanism:** `DB2Manager::GetRedirectedContentTuningId` (`DB2Stores.cpp:2179-2196`) consults `ConditionalContentTuning.db2` (`sConditionalContentTuningStore`) keyed by `ParentContentTuningID`. Each entry has a `RedirectEnum` bit index; if that bit is set in the player's `CtrOptions.ConditionalFlags` (a `vector<uint32>` bitmask, `block=RedirectEnum/32`, `bit=RedirectEnum%32`), the zone's content tuning is swapped for `RedirectContentTuningID` (the level-scaled band).

**The master switch:** `RedirectEnum == 0` (bit 0 of `ConditionalFlags[0]`) is the universal "scale the open world to my level" redirect — 638 entries spanning all expansions. Corroborated by `ModifierTreeType::PlayerInChromieTimeForScaling` (304) at `CriteriaHandler.cpp:3667-3668` which tests exactly `ConditionalFlags[0] & 1`.

**The mapping recipe — three fields to set on the player:**
1. `ActivePlayerData.UiChromieTimeExpansionID = <CTE record ID>` — drives quest/phasing (modifier 300 tests this). Valid IDs from `UIChromieTimeExpansionInfo.db2`: **TBC=6, WotLK=7, Cataclysm=5, MoP=8, WoD=9, Legion=10, BfA=15, Shadowlands=14, Dragonflight=16**.
2. `CtrOptions.ChromieTimeExpansionMask = <col8 bitmask>` — TBC=2, WotLK=4, Cata=9, MoP=16, WoD=32, Legion=64, BfA=128, SL=256, DF=512.
3. `CtrOptions.ConditionalFlags = { 1 }` — bit 0 on = universal scaling. **Only works after Task 1b bug fix.**

**No server-side store exists** for `UiChromieTimeExpansionInfo` (`sUiChromieTimeExpansionInfoStore` does NOT exist; the DB2 is metadata-only, `DB2Metadata.h:24227`). So validate a chosen ID against a hardcoded set `{5,6,7,8,9,10,14,15,16}` (or add a store — out of scope for Tier 1).

**Caveat:** Per-expansion dedicated redirect bits are not cleanly 1:1 in the data (most old expansions redirect via `ExpansionID=-3` "dynamic scaling" tunings). Bit 0 scales *all* leveling zones regardless — sufficient for Tier 1. The chosen expansion then governs quest routing via `UiChromieTimeExpansionID`.

---

## Task 1b: Fix the content-tuning redirect bit-test bug (BLOCKING — do before everything)

**Why:** Without this, `ConditionalFlags` bit 0 (the master scaling switch) can NEVER match, so *no* Chromie Time scaling works. This is a real upstream bug (introduced in upstream `bd2b12fa36` "Core: Updated to 11.2.7" when `redirectFlag` widened `uint32`→`span`; the `1u <<` shift was dropped). Fixing it also repairs content-tuning redirects generally.

**Files:**
- Modify: `src/server/game/DataStores/DB2Stores.cpp:2190`

- [ ] **Step 1: The one-line fix.** Current (buggy):
```cpp
        if (flag & redirectFlag[block])
```
`flag` is `RedirectEnum % 32` (a bit *index*), so ANDing it raw is wrong (index 0 → always false). Fix to shift it into a mask:
```cpp
        if ((UI64LIT(1) << flag) & redirectFlag[block])   // or (1u << flag) — match surrounding int width
```
Confirm `flag`/`redirectFlag[block]` widths at the site and use the matching literal.

- [ ] **Step 2: Build** (`docker compose build`; verify `trinitycore:local` image ID changed).

- [ ] **Step 3: Commit + changelog** (record as an upstream-bug fix under *Code modifications to upstream files*).

```bash
git add src/server/game/DataStores/DB2Stores.cpp CHANGELOG-custom.md
git commit -m "fix(db2): content-tuning redirect bit test used index not mask (upstream 11.2.7 regression)"
```

---

## Task 2: Player helpers `SetChromieTime` / `ClearChromieTime`

**Files:**
- Modify: `src/server/game/Entities/Player/Player.h` (declare methods)
- Modify: `src/server/game/Entities/Player/Player.cpp` (define methods)

- [ ] **Step 1: Declare the methods in `Player.h`** (near other `m_activePlayerData`/`m_playerData` setters):

```cpp
        void SetChromieTime(uint32 chromieTimeExpansionId);
        void ClearChromieTime();
```

- [ ] **Step 2: Define them in `Player.cpp`** (place near `SetXP`, ~`:2137`). Uses the CTE-ID→mask table from Task 1. The `chromieTimeExpansionId` argument is the **CTE record ID** (5,6,7,8,9,10,14,15,16).

```cpp
// CTE record ID -> ChromieTimeExpansionMask (col8 from UIChromieTimeExpansionInfo.db2)
static uint32 ChromieTimeExpansionMaskFor(uint32 cteId)
{
    switch (cteId)
    {
        case 6:  return 2;    // TBC
        case 7:  return 4;    // WotLK
        case 5:  return 9;    // Cataclysm (owns revamped classic too)
        case 8:  return 16;   // MoP
        case 9:  return 32;   // WoD
        case 10: return 64;   // Legion
        case 15: return 128;  // BfA
        case 14: return 256;  // Shadowlands
        case 16: return 512;  // Dragonflight
        default: return 0;
    }
}

void Player::SetChromieTime(uint32 chromieTimeExpansionId)
{
    uint32 mask = ChromieTimeExpansionMaskFor(chromieTimeExpansionId);
    if (!mask)   // invalid CTE id
        return;

    // 1) ActivePlayerData.UiChromieTimeExpansionID — drives quest/phasing
    SetUpdateFieldValue(m_values.ModifyValue(&Player::m_activePlayerData)
        .ModifyValue(&UF::ActivePlayerData::UiChromieTimeExpansionID), int32(chromieTimeExpansionId));

    // 2) + 3) CtrOptions: expansion mask + ConditionalFlags bit0 (universal scaling)
    UF::CTROptions ctr;
    ctr.FactionGroup = m_playerData->CtrOptions->FactionGroup; // preserve
    ctr.ChromieTimeExpansionMask = mask;
    ctr.ConditionalFlags = { 1u };
    SetUpdateFieldValue(m_values.ModifyValue(&Player::m_playerData)
        .ModifyValue(&UF::PlayerData::CtrOptions), ctr);
}

void Player::ClearChromieTime()
{
    SetUpdateFieldValue(m_values.ModifyValue(&Player::m_activePlayerData)
        .ModifyValue(&UF::ActivePlayerData::UiChromieTimeExpansionID), int32(0));

    UF::CTROptions ctr;
    ctr.FactionGroup = m_playerData->CtrOptions->FactionGroup; // keep faction, clear the rest
    SetUpdateFieldValue(m_values.ModifyValue(&Player::m_playerData)
        .ModifyValue(&UF::PlayerData::CtrOptions), ctr);
}
```

> Confirm the exact `SetUpdateFieldValue` incantation for a whole-struct UpdateField against a neighbouring example (search `ModifyValue(&UF::PlayerData::` and `ModifyValue(&UF::ActivePlayerData::UiChromieTimeExpansionID`). Adjust if the struct must be updated field-by-field.

- [ ] **Step 3: Build.** `docker compose build` (full recompile). Verify `trinitycore:local` image ID changed (`docker images trinitycore:local`).

- [ ] **Step 4: Commit.**

```bash
git add src/server/game/Entities/Player/Player.h src/server/game/Entities/Player/Player.cpp
git commit -m "feat(chromie): Player::SetChromieTime/ClearChromieTime write CtrOptions"
```

---

## Task 3 (Tier 1 milestone): `.chromie` command — prove scaling

**Files:**
- Create: `src/server/scripts/Commands/cs_chromie.cpp`
- Modify: `src/server/scripts/Commands/CMakeLists.txt`-equivalent registration (follow how sibling `cs_*.cpp` register via `AddSC_*`; add `AddSC_chromie_commandscript()` to `src/server/scripts/Commands/commands_script_loader` or the scripts loader used by this fork).

- [ ] **Step 1: Write the command script** (model on any existing `cs_*.cpp`):

```cpp
#include "ScriptMgr.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "Player.h"

using namespace Trinity::ChatCommands;

class chromie_commandscript : public CommandScript
{
public:
    chromie_commandscript() : CommandScript("chromie_commandscript") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable chromieSet =
        {
            { "set",   HandleChromieSet,   rbac::RBAC_PERM_COMMAND_GM, Console::No },
            { "clear", HandleChromieClear, rbac::RBAC_PERM_COMMAND_GM, Console::No },
        };
        static ChatCommandTable commandTable = { { "chromie", chromieSet } };
        return commandTable;
    }

    static bool HandleChromieSet(ChatHandler* handler, uint32 expansionId)
    {
        Player* p = handler->GetSession()->GetPlayer();
        if (!p) return false;
        p->SetChromieTime(expansionId);
        handler->PSendSysMessage("Chromie Time set to expansion %u.", expansionId); // printf-style! see CLAUDE.md
        return true;
    }

    static bool HandleChromieClear(ChatHandler* handler)
    {
        Player* p = handler->GetSession()->GetPlayer();
        if (!p) return false;
        p->ClearChromieTime();
        handler->PSendSysMessage("Chromie Time cleared.");
        return true;
    }
};

void AddSC_chromie_commandscript() { new chromie_commandscript(); }
```

- [ ] **Step 2: Register the loader.** Add `void AddSC_chromie_commandscript();` prototype and a call to it in the commands script loader (grep for `AddSC_misc_commandscript` and mirror it).

- [ ] **Step 3: Build.** `docker compose build`; verify image ID changed.

- [ ] **Step 4: In-game verification (the "test").**
  1. Log a low-level character into a high-expansion zone whose native level is far above them (e.g. a level-15 in a Dragon Isles zone we populated).
  2. Note a nearby mob's level.
  3. `.chromie set <bfaExpansionId>` (from Task 1).
  4. **Expected:** the zone's mobs re-tune toward your level (verify a mob's shown level dropped into your band). `.chromie clear` reverts.
  - If nothing changes, the `ConditionalFlags` from Task 1 are wrong — return to Task 1, do not guess further.

- [ ] **Step 5: Commit + changelog.**

```bash
git add src/server/scripts/Commands/cs_chromie.cpp <loader file> CHANGELOG-custom.md
git commit -m "feat(chromie): .chromie set/clear command (Tier 1 scaling proof)"
```

---

## Task 4: Spawn Chromie in Orgrimmar with a Chromie Time gossip option

**Files:**
- Create: `sql/custom/world/chromie_orgrimmar.sql`

- [ ] **Step 1: Write the spawn + gossip SQL** (guid in the fork's custom high range; entry `167032` = "Chromie, Emissary of the Bronze Dragonflight"):

```sql
-- Chromie (Chromie Time) in Orgrimmar, Valley of Strength
SET @GUID := 4000000002;              -- clean custom range (>> stock max)
SET @MENU := 700000;                  -- custom gossip menu id (pick unused; verify)
DELETE FROM creature WHERE guid=@GUID;
INSERT INTO creature (guid,id,map,zoneId,areaId,spawnDifficulties,position_x,position_y,position_z,orientation,spawntimesecs,curHealthPct,VerifiedBuild)
VALUES (@GUID,167032,1,1637,1637,'0',1570,-4397,16,3.9,300,100,0);
-- gossip menu with a ChromieTimeNpc option (GossipOptionNpc value for ChromieTimeNpc; verify enum ordinal)
DELETE FROM gossip_menu WHERE MenuID=@MENU;
INSERT INTO gossip_menu (MenuID,TextID) VALUES (@MENU, /*npc_text*/ 1);
DELETE FROM gossip_menu_option WHERE MenuID=@MENU;
INSERT INTO gossip_menu_option (MenuID,OptionID,OptionNpc,OptionText,OptionNpcFlag)
VALUES (@MENU,0,/*GossipOptionNpc::ChromieTimeNpc ordinal*/ 41,'Show me the timeways.',0);
UPDATE creature_template SET gossip_menu_id=@MENU, npcflag=npcflag|1 WHERE entry=167032;
```

> Verify: the `OptionNpc` ordinal for `ChromieTimeNpc` (grep `enum class GossipOptionNpc` in `GossipDef.h`), the correct `gossip_menu_id` column name (this schema may differ — Task uses `.tele`-adjacent tooling to confirm), and that `zoneId/areaId 1637` is Orgrimmar.

- [ ] **Step 2: Apply + reload.** Import the SQL; `docker attach tc-worldserver` → `.reload creature_template` and re-spawn, or restart worldserver.

- [ ] **Step 3: In-game verification.** `.tele Orgrimmar`, walk to Chromie, confirm she's present and the gossip shows the timeways option.

- [ ] **Step 4: Commit + changelog.**

```bash
git add sql/custom/world/chromie_orgrimmar.sql CHANGELOG-custom.md
git commit -m "feat(chromie): spawn Chromie 167032 in Orgrimmar with Chromie Time gossip"
```

---

## Task 5 (Tier 2): Route the gossip case to open the client UI

**Files:**
- Modify: `src/server/game/Entities/Player/Player.cpp:14162`

- [ ] **Step 1: Replace the NYI stub** so it opens the interaction instead of no-oping. Simplest: let it fall through to the generic interaction opener (which already maps to `PlayerInteractionType::ChromieTime`):

```cpp
        case GossipOptionNpc::ChromieTimeNpc:
            handled = false; // fall through to StartInteraction(PlayerInteractionType::ChromieTime)
            break;
```

- [ ] **Step 2: Build + verify** the `if (!handled)` block at `:14179` sends `SMSG_OPEN_NPC_INTERACTION` (or the ChromieTime open packet) — inspect what `StartInteraction` emits; if the client needs the expansion list explicitly, add a send here (the client normally reads `UiChromieTimeExpansionInfo.db2` itself).

- [ ] **Step 3: In-game verification.** Click Chromie's timeways option → the **Chromie Time expansion window opens** client-side. (It won't do anything on select yet — that's Task 6/7.)

- [ ] **Step 4: Commit.**

```bash
git add src/server/game/Entities/Player/Player.cpp CHANGELOG-custom.md
git commit -m "feat(chromie): open Chromie Time UI from gossip"
```

---

## Task 6 (Tier 2): Handle `CMSG_CHROMIE_TIME_SELECT_EXPANSION` + reply

**Files:**
- Modify: `src/server/game/Server/Packets/MiscPackets.h` / `.cpp` (packets)
- Modify: `src/server/game/Handlers/MiscHandler.cpp` (handler)
- Modify: `src/server/game/Server/Protocol/Opcodes.cpp:347` (bind CMSG)
- Modify: `src/server/game/WorldSession.h` (declare handler)

- [ ] **Step 1: Add the CMSG read struct** in `MiscPackets.h`:

```cpp
class ChromieTimeSelectExpansion final : public ClientPacket
{
public:
    explicit ChromieTimeSelectExpansion(WorldPacket&& packet) : ClientPacket(CMSG_CHROMIE_TIME_SELECT_EXPANSION, std::move(packet)) { }
    void Read() override { _worldPacket >> Expansion; }
    uint32 Expansion = 0;
};
```

- [ ] **Step 2: Add the SMSG write struct** in `MiscPackets.h`:

```cpp
class ChromieTimeSelectExpansionSuccess final : public ServerPacket
{
public:
    ChromieTimeSelectExpansionSuccess() : ServerPacket(SMSG_CHROMIE_TIME_SELECT_EXPANSION_SUCCESS, 4) { }
    WorldPacket const* Write() override { _worldPacket << uint32(Expansion); return &_worldPacket; }
    uint32 Expansion = 0;
};
```

> Confirm exact wire layout for build 12.0.5 against a client dump if available; if the packet carries more than the expansion id, add fields to match. Mismatch = client desync.

- [ ] **Step 3: Declare + define the handler.** In `WorldSession.h`: `void HandleChromieTimeSelectExpansion(WorldPackets::Misc::ChromieTimeSelectExpansion& packet);`. In `MiscHandler.cpp`:

```cpp
void WorldSession::HandleChromieTimeSelectExpansion(WorldPackets::Misc::ChromieTimeSelectExpansion& packet)
{
    Player* p = GetPlayer();
    if (!p) return;
    if (!sUiChromieTimeExpansionInfoStore.LookupEntry(packet.Expansion)) // validate
        return;
    p->SetChromieTime(packet.Expansion);          // reuse Task 2 helper
    p->SavePlayerChromieTime(packet.Expansion);    // Task 7 persistence

    WorldPackets::Misc::ChromieTimeSelectExpansionSuccess success;
    success.Expansion = packet.Expansion;
    SendPacket(success.Write());
}
```

- [ ] **Step 4: Bind the opcode** at `Opcodes.cpp:347` — change `Handle_NULL` to:

```cpp
    DEFINE_HANDLER(CMSG_CHROMIE_TIME_SELECT_EXPANSION, STATUS_LOGGEDIN, PROCESS_THREADUNSAFE, &WorldSession::HandleChromieTimeSelectExpansion);
```

- [ ] **Step 5: Build.**

- [ ] **Step 6: In-game verification.** Open Chromie UI → pick an expansion → UI confirms/closes → the world re-tunes (same observable as Task 3). `.chromie clear` still works as the escape hatch.

- [ ] **Step 7: Commit.**

```bash
git add src/server/game/Server/Packets/MiscPackets.h src/server/game/Server/Packets/MiscPackets.cpp src/server/game/Handlers/MiscHandler.cpp src/server/game/Server/Protocol/Opcodes.cpp src/server/game/WorldSession.h CHANGELOG-custom.md
git commit -m "feat(chromie): handle CMSG_CHROMIE_TIME_SELECT_EXPANSION + success reply"
```

---

## Task 7 (Tier 2): Persist the choice across relog

**Files:**
- Create: `sql/custom/characters/2026_07_01_chromie_time.sql` (schema)
- Modify: `src/server/game/Entities/Player/Player.cpp` (save/load), prepared statements in `src/server/database/Database/Implementation/CharacterDatabase.*`

- [ ] **Step 1: Add a persistence column:**

```sql
ALTER TABLE `characters` ADD COLUMN `chromieTimeExpansion` INT UNSIGNED NOT NULL DEFAULT 0;
```

- [ ] **Step 2: Load on login.** In `Player::LoadFromDB` (grep the SELECT that reads `characters` fields), read the new column; if non-zero, call `SetChromieTime(value)` after `CtrOptions` is otherwise initialized.

- [ ] **Step 3: Save.** In `Player::SaveToDB` (and/or a dedicated `SavePlayerChromieTime`), write the column via a prepared statement (mirror an existing single-column update statement in `CharacterDatabase`).

- [ ] **Step 4: Build.**

- [ ] **Step 5: In-game verification.** Set Chromie Time, `.logout`, log back in → scaling still active; DB row shows the value.

- [ ] **Step 6: Commit + changelog (mark feature done).**

```bash
git add sql/custom/characters/2026_07_01_chromie_time.sql src/server/game/Entities/Player/Player.cpp src/server/database/... CHANGELOG-custom.md
git commit -m "feat(chromie): persist Chromie Time choice across relog"
```

---

## Optional Task 8: `SPELL_EFFECT_SET_CHROMIE_TIME` (277)

Only if some flows set Chromie Time via a spell (`SpellEffects.cpp:370` is `EffectNULL`). Implement `Spell::EffectSetChromieTime` to call `caster->ToPlayer()->SetChromieTime(m_spellInfo->GetEffect(...).MiscValue)`. Skip unless a real spell drives it; the gossip path (Tasks 5–6) is the primary entry.

---

## Self-Review checklist (run before executing)

- **Spec coverage:** gossip-open (T5), select-handler (T6), success-reply (T6), field-set (T2), scaling proof (T3), NPC (T4), persistence (T7) — all mapped. ✔
- **Placeholders:** Task 1 mapping and the exact packet layout (T6) are the two spots that MUST be filled with discovered values during execution — they are called out explicitly, not hand-waved. Do not proceed past T1 without the concrete `ConditionalFlags`.
- **Type consistency:** `SetChromieTime(uint32)` / `ClearChromieTime()` names used identically in T2, T3, T6. `CtrOptions` struct fields match `UpdateFields.h:536`. ✔

## Execution note (fork-specific)
- C++ changes need a full `docker compose build`; verify the `trinitycore:local` image ID changes each time (a failed build silently keeps the old image — see `CLAUDE.md`).
- `PSendSysMessage` is printf-style here (`%u`, not `{}`).
- Keep everything on a feature branch; PRs go to `mountogdengc/TrinityCore` only.

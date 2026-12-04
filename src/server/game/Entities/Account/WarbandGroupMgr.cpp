/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "WarbandGroupMgr.h"
#include "AsyncCallbackProcessor.h"
#include "CharacterCache.h"
#include "CollectionMgr.h"
#include "DB2Stores.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "RealmList.h"
#include "Util.h"
#include "WorldSession.h"
#include <algorithm>
#include <chrono>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <unordered_set>

struct WarbandGroupState
{
    explicit WarbandGroupState(uint32 battlenetAccountId) : BattlenetAccountId(battlenetAccountId) { }

    uint32 BattlenetAccountId;
    std::vector<WorldPackets::Character::WarbandGroup> Groups;
    std::unordered_set<uint32> Accounts;
    std::unordered_map<ObjectGuid, uint32> CharacterAccounts;
    bool Loaded = false;
    bool Dirty = false;
    bool InFlight = false;
    uint32 RetryRemaining = 0;
};

namespace
{
    std::mutex StatesMutex;
    std::unordered_map<uint32, std::weak_ptr<WarbandGroupState>> States;
    // These strong references retain queued writes and retries after the last session disconnects.
    std::unordered_map<uint32, std::shared_ptr<WarbandGroupState>> PendingSaves;
    AsyncCallbackProcessor<TransactionCallback> SaveCallbacks;

    uint32 GetCharacterAccount(WarbandGroupState const& state, ObjectGuid guid)
    {
        if (!guid.IsPlayer())
            return 0;

        uint32 accountId = 0;
        if (guid.GetRealmId() == sRealmList->GetCurrentRealmId().Realm)
        {
            if (CharacterCacheEntry const* character = sCharacterCache->GetCharacterCacheByGuid(guid); character && !character->IsDeleted)
                accountId = character->AccountId;
        }
        else if (auto itr = state.CharacterAccounts.find(guid); itr != state.CharacterAccounts.end())
            accountId = itr->second; // Only a previously verified, persisted character may be retained from another realm.

        return state.Accounts.contains(accountId) ? accountId : 0;
    }
}

WarbandGroupMgr::WarbandGroupMgr(WorldSession* owner) : _owner(owner)
{
    // Socket, world and map-thread query callbacks can access the same Battle.net account.
    std::lock_guard lock(StatesMutex);
    std::weak_ptr<WarbandGroupState>& cached = States[owner->GetBattlenetAccountId()];
    _state = cached.lock();
    if (!_state)
    {
        _state = std::make_shared<WarbandGroupState>(owner->GetBattlenetAccountId());
        cached = _state;
    }
}

void WarbandGroupMgr::LoadAccountGroups(PreparedQueryResult groupsAndMembersResult, PreparedQueryResult accountsResult)
{
    std::lock_guard lock(StatesMutex);
    std::unordered_set<uint32> accounts;
    if (accountsResult)
        do
        {
            accounts.insert(accountsResult->Fetch()[0].GetUInt32());
        } while (accountsResult->NextRow());

    if (!accounts.contains(_owner->GetAccountId()))
    {
        TC_LOG_ERROR("sql.sql", "Cannot load warband account ownership for Battle.net account {} (WoW account {}); preserving existing groups", _state->BattlenetAccountId, _owner->GetAccountId());
        return;
    }
    if (!_state->Loaded && !groupsAndMembersResult)
    {
        TC_LOG_ERROR("sql.sql", "Cannot load warband groups for Battle.net account {}; preserving existing state", _state->BattlenetAccountId);
        return;
    }
    _state->Accounts = std::move(accounts);

    // An existing canonical state may be newer than this session's asynchronous login queries.
    if (!_state->Loaded)
    {
        if (groupsAndMembersResult)
            do
            {
                Field* fields = groupsAndMembersResult->Fetch();
                // The account LEFT JOIN returns a sentinel row for a genuinely empty snapshot.
                if (fields[0].IsNull())
                    continue;
                uint64 groupId = fields[0].GetUInt64();
                if (_state->Groups.empty() || _state->Groups.back().GroupID != groupId)
                {
                    WorldPackets::Character::WarbandGroup& group = _state->Groups.emplace_back();
                    group.GroupID = groupId;
                    group.OrderIndex = fields[1].GetUInt8();
                    group.WarbandSceneID = fields[2].GetUInt32();
                    group.Flags = fields[3].GetUInt32();
                    group.ContentSetID = fields[4].GetInt32();
                    group.Name = fields[5].GetString();
                }

                if (fields[6].IsNull()) // LEFT JOIN retains a camp with no assigned characters.
                    continue;

                WorldPackets::Character::WarbandGroupMember& member = _state->Groups.back().Members.emplace_back();
                member.WarbandScenePlacementID = fields[6].GetUInt32();
                member.Type = fields[7].GetInt32();
                member.ContentSetID = fields[8].GetInt32();
                member.Guid.SetRawValue(fields[9].GetUInt64(), fields[10].GetUInt64());
                _state->CharacterAccounts[member.Guid] = fields[11].GetUInt32();
            } while (groupsAndMembersResult->NextRow());

        _state->Loaded = true;
    }

    PruneInvalidCharacters();
}

void WarbandGroupMgr::EnsureDefaultGroup(std::span<ObjectGuid const> characters, std::string_view defaultName)
{
    std::lock_guard lock(StatesMutex);
    if (!_state->Loaded || !_state->Groups.empty() || characters.empty())
        return;

    std::wstring name;
    if (defaultName.empty() || defaultName.size() >= (1u << 9) || defaultName.find('\0') != std::string_view::npos
        || !Utf8toWStr(defaultName, name))
        return;

    std::vector<WarbandSceneEntry const*> scenes;
    for (WarbandSceneEntry const* scene : sWarbandSceneStore)
        if (scene->GetFlags().HasFlag(WarbandSceneFlags::IsDefault)
            && !scene->GetFlags().HasFlag(WarbandSceneFlags::CannotBeSaved)
            && _owner->GetCollectionMgr()->HasWarbandScene(scene->ID))
            scenes.push_back(scene);

    // Prefer the highest data-defined priority, with a stable tie-breaker.
    std::ranges::sort(scenes, [](WarbandSceneEntry const* left, WarbandSceneEntry const* right)
    {
        if (left->DefaultScenePriority != right->DefaultScenePriority)
            return left->DefaultScenePriority > right->DefaultScenePriority;
        return left->ID < right->ID;
    });

    for (WarbandSceneEntry const* scene : scenes)
    {
        std::vector<WarbandScenePlacementEntry const*> placements;
        for (WarbandScenePlacementEntry const* placement : sWarbandScenePlacementStore)
            if (placement->WarbandSceneID == scene->ID && placement->SlotType == 0)
                placements.push_back(placement);

        std::ranges::sort(placements, [](WarbandScenePlacementEntry const* left, WarbandScenePlacementEntry const* right)
        {
            if (left->SlotID != right->SlotID)
                return left->SlotID < right->SlotID;
            return left->ID < right->ID;
        });
        placements.erase(std::unique(placements.begin(), placements.end(), [](WarbandScenePlacementEntry const* left, WarbandScenePlacementEntry const* right)
        {
            return left->SlotID == right->SlotID;
        }), placements.end());
        if (placements.empty())
            continue;

        WorldPackets::Character::WarbandGroup group;
        group.GroupID = 1;
        group.WarbandSceneID = scene->ID;
        group.Name = defaultName;
        std::unordered_map<ObjectGuid, uint32> characterAccounts;
        for (ObjectGuid guid : characters)
        {
            uint32 accountId = GetCharacterAccount(*_state, guid);
            if (!accountId || !characterAccounts.emplace(guid, accountId).second)
                continue;

            WorldPackets::Character::WarbandGroupMember& member = group.Members.emplace_back();
            member.WarbandScenePlacementID = placements[group.Members.size() - 1]->ID;
            member.Guid = guid;
            if (group.Members.size() == placements.size())
                break;
        }
        if (group.Members.empty())
            return;

        _state->Groups.push_back(std::move(group));
        _state->CharacterAccounts = std::move(characterAccounts);
        QueueSave();
        return;
    }
}

bool WarbandGroupMgr::ReplaceGroups(std::vector<WorldPackets::Character::WarbandGroup> const& groups)
{
    std::lock_guard lock(StatesMutex);
    // The client count is five bits. There is no separate observed gameplay limit to impose here.
    if (!_state->Loaded || groups.size() >= (1u << 5))
        return false;

    std::unordered_set<uint64> groupIds;
    std::unordered_set<uint8> orderIndices;
    std::unordered_map<ObjectGuid, uint32> characterAccounts;
    for (WorldPackets::Character::WarbandGroup const& group : groups)
    {
        std::wstring name;
        if (!groupIds.insert(group.GroupID).second || !orderIndices.insert(group.OrderIndex).second
            || group.OrderIndex >= groups.size() || (group.Flags & ~1u) || group.ContentSetID != 0
            || !_owner->GetCollectionMgr()->HasWarbandScene(group.WarbandSceneID)
            || group.Name.size() >= (1u << 9) || group.Name.find('\0') != std::string::npos || !Utf8toWStr(group.Name, name))
            return false;

        std::unordered_set<uint32> placements;
        std::unordered_set<int32> slots;
        for (WorldPackets::Character::WarbandGroupMember const& member : group.Members)
        {
            WarbandScenePlacementEntry const* placement = sWarbandScenePlacementStore.LookupEntry(member.WarbandScenePlacementID);
            uint32 accountId = GetCharacterAccount(*_state, member.Guid);
            if (member.Type != 0 || member.ContentSetID != 0 || !accountId || !placement
                || placement->WarbandSceneID != group.WarbandSceneID || placement->SlotType != 0
                || !placements.insert(member.WarbandScenePlacementID).second
                || !slots.insert(placement->SlotID).second
                || !characterAccounts.emplace(member.Guid, accountId).second)
                return false;
        }
    }

    // Keep packet vector order separately from the UI OrderIndex; retail sends non-sorted snapshots.
    _state->Groups = groups;
    _state->CharacterAccounts = std::move(characterAccounts);
    QueueSave();
    return true;
}

std::vector<WorldPackets::Character::WarbandGroup> WarbandGroupMgr::GetGroups() const
{
    std::lock_guard lock(StatesMutex);
    return _state->Groups;
}

void WarbandGroupMgr::RemoveInvalidCharacters()
{
    std::lock_guard lock(StatesMutex);
    PruneInvalidCharacters();
}

void WarbandGroupMgr::PruneInvalidCharacters()
{
    bool changed = false;
    std::unordered_map<ObjectGuid, uint32> characterAccounts;
    for (WorldPackets::Character::WarbandGroup& group : _state->Groups)
        changed |= std::erase_if(group.Members, [this, &characterAccounts, &changed](WorldPackets::Character::WarbandGroupMember const& member)
        {
            uint32 accountId = GetCharacterAccount(*_state, member.Guid);
            if (!accountId)
                return true;
            if (auto itr = _state->CharacterAccounts.find(member.Guid); itr == _state->CharacterAccounts.end() || itr->second != accountId)
                changed = true;
            characterAccounts.emplace(member.Guid, accountId);
            return false;
        }) != 0;

    _state->CharacterAccounts = std::move(characterAccounts);
    if (changed)
        QueueSave();
}

void WarbandGroupMgr::QueueSave()
{
    _state->Dirty = true;
    PendingSaves[_state->BattlenetAccountId] = _state;
}

void WarbandGroupMgr::StartSave(std::shared_ptr<WarbandGroupState> const& state)
{
    LoginDatabaseTransaction trans = LoginDatabase.BeginTransaction();
    // Serialize snapshots across worldserver processes. Other servers observe the last committed snapshot
    // at their next load; this is not a live cross-server broadcast or conflict-resolution protocol.
    LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_LOCK_BNET_WARBAND_GROUPS);
    stmt->setUInt32(0, state->BattlenetAccountId);
    trans->Append(stmt);
    for (LoginDatabaseStatements statement : { LOGIN_DEL_BNET_WARBAND_GROUP_MEMBERS, LOGIN_DEL_BNET_WARBAND_GROUPS })
    {
        stmt = LoginDatabase.GetPreparedStatement(statement);
        stmt->setUInt32(0, state->BattlenetAccountId);
        trans->Append(stmt);
    }

    uint8 snapshotIndex = 0;
    for (WorldPackets::Character::WarbandGroup const& group : state->Groups)
    {
        stmt = LoginDatabase.GetPreparedStatement(LOGIN_INS_BNET_WARBAND_GROUP);
        stmt->setUInt32(0, state->BattlenetAccountId);
        stmt->setUInt64(1, group.GroupID);
        stmt->setUInt8(2, snapshotIndex++);
        stmt->setUInt8(3, group.OrderIndex);
        stmt->setUInt32(4, group.WarbandSceneID);
        stmt->setUInt32(5, group.Flags);
        stmt->setInt32(6, group.ContentSetID);
        stmt->setString(7, group.Name);
        trans->Append(stmt);

        uint32 memberIndex = 0;
        for (WorldPackets::Character::WarbandGroupMember const& member : group.Members)
        {
            stmt = LoginDatabase.GetPreparedStatement(LOGIN_INS_BNET_WARBAND_GROUP_MEMBER);
            stmt->setUInt32(0, state->BattlenetAccountId);
            stmt->setUInt64(1, group.GroupID);
            stmt->setUInt32(2, member.WarbandScenePlacementID);
            stmt->setUInt32(3, memberIndex++);
            stmt->setInt32(4, member.Type);
            stmt->setInt32(5, member.ContentSetID);
            stmt->setUInt64(6, member.Guid.GetRawValue(1));
            stmt->setUInt64(7, member.Guid.GetRawValue(0));
            stmt->setUInt32(8, state->CharacterAccounts.at(member.Guid));
            trans->Append(stmt);
        }
    }

    state->Dirty = false;
    state->InFlight = true;
    SaveCallbacks.AddCallback(LoginDatabase.AsyncCommitTransaction(trans)).AfterComplete([state](bool success)
    {
        state->InFlight = false;
        if (!success)
        {
            state->Dirty = true;
            state->RetryRemaining = 5000;
            TC_LOG_ERROR("sql.sql", "Failed to save warband groups for Battle.net account {}, retrying in 5 seconds", state->BattlenetAccountId);
        }
    });
}

void WarbandGroupMgr::Update(uint32 diff)
{
    std::lock_guard lock(StatesMutex);
    SaveCallbacks.ProcessReadyCallbacks();
    for (auto itr = PendingSaves.begin(); itr != PendingSaves.end(); )
    {
        std::shared_ptr<WarbandGroupState> const& state = itr->second;
        state->RetryRemaining = state->RetryRemaining > diff ? state->RetryRemaining - diff : 0;
        if (!state->InFlight && state->Dirty && !state->RetryRemaining)
            StartSave(state);

        if (!state->InFlight && !state->Dirty)
            itr = PendingSaves.erase(itr);
        else
            ++itr;
    }

    std::erase_if(States, [](auto const& entry) { return entry.second.expired(); });
}

bool WarbandGroupMgr::Flush()
{
    // Call after sessions stop updating and before the login database worker pool is closed.
    {
        std::lock_guard lock(StatesMutex);
        for (auto const& [accountId, state] : PendingSaves)
            state->RetryRemaining = 0;
    }

    auto previous = std::chrono::steady_clock::now();
    auto deadline = previous + std::chrono::seconds(30);
    for (;;)
    {
        auto now = std::chrono::steady_clock::now();
        Update(uint32(std::chrono::duration_cast<std::chrono::milliseconds>(now - previous).count()));
        previous = now;
        {
            std::lock_guard lock(StatesMutex);
            if (PendingSaves.empty())
                return true;
            if (now >= deadline)
            {
                TC_LOG_ERROR("sql.sql", "Timed out flushing warband groups for {} Battle.net accounts", PendingSaves.size());
                return false;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

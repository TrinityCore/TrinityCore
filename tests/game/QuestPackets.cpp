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

#include "tc_catch2.h"
#include "QuestPackets.h"
#include <algorithm>
#include <array>
#include <span>

namespace
{
    constexpr std::array<uint8, 29> RetailUnusableQuery =
    {
        0x27, 0xFF, 0x60, 0xF3, 0x65, 0xB9, 0xAA, 0x7F, 0xD7, 0xA4, 0x2F, 0x7D,
        0xCC, 0x14, 0x01, 0x00, 0x00, 0x00, 0x9F, 0xE0, 0x16, 0x9F, 0xC2, 0x74,
        0xB3, 0x57, 0x40, 0x4A, 0xDD,
    };
    constexpr std::array<uint8, 34> RetailUnusableResponse =
    {
        0x27, 0xFF, 0x60, 0xF3, 0x65, 0xB9, 0xAA, 0x7F, 0xD7, 0xA4, 0x2F, 0x7D,
        0xCC, 0x14, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x9F, 0xE0,
        0x16, 0x9F, 0xC2, 0x74, 0xB3, 0x57, 0x40, 0x4A, 0xDD, 0x00,
    };
    constexpr std::array<uint8, 28> RetailUsableQuery =
    {
        0x27, 0xFE, 0x6F, 0x5D, 0xC7, 0x83, 0xAE, 0x9D, 0x29, 0xA7, 0x88, 0x28,
        0x75, 0x01, 0x00, 0x00, 0x00, 0x9F, 0xE0, 0x16, 0x9F, 0xC2, 0x74, 0xB3,
        0x57, 0x40, 0x4A, 0xDD,
    };
    constexpr std::array<uint8, 33> RetailUsableResponse =
    {
        0x27, 0xFE, 0x6F, 0x5D, 0xC7, 0x83, 0xAE, 0x9D, 0x29, 0xA7, 0x88, 0x28,
        0x75, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x9F, 0xE0, 0x16,
        0x9F, 0xC2, 0x74, 0xB3, 0x57, 0x40, 0x4A, 0xDD, 0x80,
    };
    constexpr std::array<uint8, 25> SyntheticMultipleQuery =
    {
        0x07, 0x86, 0x09, 0x60, 0xEB, 0x5B, 0xE6, 0x81, 0x02, 0x00, 0x00, 0x00,
        0x07, 0x80, 0x31, 0xA5, 0xE2, 0xEE, 0x07, 0x82, 0x9C, 0x79, 0xC9, 0xD0,
        0x5C,
    };
    constexpr std::array<uint8, 30> SyntheticMultipleResponse =
    {
        0x07, 0x86, 0x09, 0x60, 0xEB, 0x5B, 0xE6, 0x81, 0x02, 0x00, 0x00, 0x00,
        0x02, 0x00, 0x00, 0x00, 0x07, 0x80, 0x31, 0xA5, 0xE2, 0xEE, 0x07, 0x82,
        0x9C, 0x79, 0xC9, 0xD0, 0x5C, 0x80,
    };

    WorldPacket MakeQuery(std::span<uint8 const> bytes)
    {
        WorldPacket packet(CMSG_QUERY_QUEST_ITEM_USABILITY, bytes.size());
        if (!bytes.empty())
            packet.append(bytes.data(), bytes.size());
        return packet;
    }

    void CheckResponse(std::span<uint8 const> queryBytes, std::span<uint8 const> responseBytes, std::span<bool const> usable)
    {
        WorldPackets::Quest::QueryQuestItemUsability query(MakeQuery(queryBytes));
        query.Read();
        REQUIRE(query.ItemGUIDs.size() == usable.size());
        REQUIRE(query.GetRawPacket()->rpos() == queryBytes.size());

        WorldPackets::Quest::QuestItemUsabilityResponse response;
        response.TargetGUID = query.TargetGUID;
        for (size_t i = 0; i < usable.size(); ++i)
            response.ItemsData.emplace_back(query.ItemGUIDs[i], usable[i]);
        WorldPacket const* written = response.Write();
        REQUIRE(written->size() == responseBytes.size());
        REQUIRE(std::equal(responseBytes.begin(), responseBytes.end(), written->data()));
    }
}

// Build 71240 structures; GUID identities are synthetic, packed masks are preserved.
TEST_CASE("Quest item usability matches captured usable and unusable responses", "[QuestPackets]")
{
    constexpr std::array<bool, 1> usable{ true };
    constexpr std::array<bool, 1> unusable{ false };
    CheckResponse(RetailUsableQuery, RetailUsableResponse, usable);
    CheckResponse(RetailUnusableQuery, RetailUnusableResponse, unusable);
}

// No captured multi-item response is available; this is an independent synthetic encoding.
TEST_CASE("Quest item usability serializes GUIDs before packed result bits", "[QuestPackets]")
{
    constexpr std::array<bool, 2> usable{ true, false };
    CheckResponse(SyntheticMultipleQuery, SyntheticMultipleResponse, usable);
}

TEST_CASE("Quest item usability rejects every truncated captured query prefix", "[QuestPackets]")
{
    for (size_t length = 0; length < RetailUsableQuery.size(); ++length)
    {
        CAPTURE(length);
        WorldPackets::Quest::QueryQuestItemUsability query(MakeQuery(std::span(RetailUsableQuery).first(length)));
        REQUIRE_THROWS_AS(query.Read(), ByteBufferPositionException);
    }
}

TEST_CASE("Quest item usability enforces its defensive item count bound", "[QuestPackets]")
{
    WorldPacket accepted(CMSG_QUERY_QUEST_ITEM_USABILITY);
    accepted << ObjectGuid::Empty << uint32(WorldPackets::Quest::MAX_QUEST_ITEM_USABILITY_ITEMS);
    for (uint32 i = 0; i < WorldPackets::Quest::MAX_QUEST_ITEM_USABILITY_ITEMS; ++i)
        accepted << ObjectGuid::Empty;
    WorldPackets::Quest::QueryQuestItemUsability query(std::move(accepted));
    REQUIRE_NOTHROW(query.Read());
    REQUIRE(query.ItemGUIDs.size() == WorldPackets::Quest::MAX_QUEST_ITEM_USABILITY_ITEMS);

    WorldPacket rejected(CMSG_QUERY_QUEST_ITEM_USABILITY);
    rejected << ObjectGuid::Empty << uint32(WorldPackets::Quest::MAX_QUEST_ITEM_USABILITY_ITEMS + 1);
    WorldPackets::Quest::QueryQuestItemUsability oversized(std::move(rejected));
    REQUIRE_THROWS_AS(oversized.Read(), WorldPackets::PacketArrayMaxCapacityException);
}

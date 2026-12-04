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

#include "CharacterPackets.h"
#include <algorithm>
#include <array>
#include <span>

using WorldPackets::Character::SetupWarbandGroups;

namespace
{
    // Retail 12.1.7.71263: two groups, three players and an empty group.
    // IDs, GUID bytes and names are synthetic; captured lengths, masks and alignment are preserved.
    constexpr std::array<uint8, 154> SanitizedCapture =
    {
        0x10, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1D, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00,
        0x00, 0x00, 0x94, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x0F, 0xE0, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x08, 0x95,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F,
        0xE0, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x08, 0x96, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xE0, 0x03, 0x03,
        0x03, 0x03, 0x03, 0x03, 0x08, 0x09, 0x00, 0x43, 0x61, 0x6D, 0x70, 0x20,
        0x41, 0x20, 0x45, 0x78, 0x61, 0x6D, 0x70, 0x6C, 0x65, 0x20, 0x30, 0x30,
        0x31, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x1D, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x09, 0x00, 0x43, 0x61, 0x6D, 0x70, 0x20, 0x42, 0x20, 0x45,
        0x78, 0x61, 0x6D, 0x70, 0x6C, 0x65, 0x20, 0x30, 0x30, 0x32,
    };

    // Independent fixture: odd UTF-8 byte length, an empty name, then another group.
    constexpr std::array<uint8, 99> AlignedNames =
    {
        0x18, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1D, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x06, 0x80, 0xD0, 0x9B, 0xD0, 0xB0, 0xD0, 0xB3, 0xD0, 0xB5,
        0xD1, 0x80, 0xD1, 0x8C, 0x41, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x02, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x43,
        0x61, 0x6D, 0x70,
    };

    // Independent fixture: five nonzero-type members carry no packed GUID.
    constexpr std::array<uint8, 88> MembersWithoutGuids =
    {
        0x08, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1D, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00,
        0x00, 0x00, 0x94, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x4D, 0x00,
        0x00, 0x00, 0x95, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x4D, 0x00,
        0x00, 0x00, 0x96, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x4D, 0x00,
        0x00, 0x00, 0x97, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x4D, 0x00,
        0x00, 0x00, 0x98, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x4D, 0x00,
        0x00, 0x00, 0x00, 0x00,
    };

    WorldPacket MakePacket(std::span<uint8 const> bytes)
    {
        WorldPacket packet(CMSG_SETUP_WARBAND_GROUPS, bytes.size());
        if (!bytes.empty())
            packet.append(bytes.data(), bytes.size());
        return packet;
    }
}

TEST_CASE("SetupWarbandGroups reads a sanitized retail capture", "[CharacterPackets]")
{
    SetupWarbandGroups packet(MakePacket(SanitizedCapture));
    packet.Read();

    REQUIRE(packet.Groups.size() == 2);
    auto const& first = packet.Groups[0];
    REQUIRE(first.GroupID == 1);
    REQUIRE(first.OrderIndex == 0);
    REQUIRE(first.WarbandSceneID == 29);
    REQUIRE(first.Flags == 0);
    REQUIRE(first.ContentSetID == 0);
    REQUIRE(first.Name == "Camp A Example 001");
    REQUIRE(first.Members.size() == 3);
    for (size_t i = 0; i < first.Members.size(); ++i)
    {
        CAPTURE(i);
        auto const& member = first.Members[i];
        REQUIRE(member.WarbandScenePlacementID == 148 + i);
        REQUIRE(member.Type == 0);
        REQUIRE(member.ContentSetID == 0);
        REQUIRE(member.Guid.GetRawValue(0) == (i + 1) * UI64LIT(0x01010101));
        REQUIRE(member.Guid.GetRawValue(1) == UI64LIT(0x0800000000000000) + (i + 1) * UI64LIT(0x0001010000000000));
    }

    auto const& second = packet.Groups[1];
    REQUIRE(second.GroupID == 2);
    REQUIRE(second.OrderIndex == 1);
    REQUIRE(second.WarbandSceneID == 29);
    REQUIRE(second.Name == "Camp B Example 002");
    REQUIRE(second.Members.empty());
    REQUIRE(packet.GetRawPacket()->rpos() == SanitizedCapture.size());
    REQUIRE(packet.GetSize() == SanitizedCapture.size());
    REQUIRE(std::equal(SanitizedCapture.begin(), SanitizedCapture.end(), packet.GetRawPacket()->data()));
}

TEST_CASE("SetupWarbandGroups aligns UTF-8 and empty names between groups", "[CharacterPackets]")
{
    SetupWarbandGroups packet(MakePacket(AlignedNames));
    packet.Read();

    REQUIRE(packet.Groups.size() == 3);
    REQUIRE(packet.Groups[0].Name == "ЛагерьA");
    REQUIRE(packet.Groups[0].Name.size() == 13);
    REQUIRE(packet.Groups[1].Name.empty());
    REQUIRE(packet.Groups[1].OrderIndex == 1);
    REQUIRE(packet.Groups[1].WarbandSceneID == 1);
    REQUIRE(packet.Groups[1].Flags == 1);
    REQUIRE(packet.Groups[2].Name == "Camp");
    REQUIRE(packet.Groups[2].OrderIndex == 2);
    REQUIRE(packet.Groups[2].WarbandSceneID == 4);
    REQUIRE(packet.GetRawPacket()->rpos() == AlignedNames.size());
    REQUIRE(packet.GetSize() == AlignedNames.size());
    REQUIRE_FALSE(packet.GetRawPacket()->HasUnfinishedBitPack());
}

TEST_CASE("SetupWarbandGroups reads conditional GUIDs without assuming four members", "[CharacterPackets]")
{
    SetupWarbandGroups packet(MakePacket(MembersWithoutGuids));
    packet.Read();

    REQUIRE(packet.Groups.size() == 1);
    REQUIRE(packet.Groups[0].Members.size() == 5);
    for (size_t i = 0; i < packet.Groups[0].Members.size(); ++i)
    {
        CAPTURE(i);
        auto const& member = packet.Groups[0].Members[i];
        REQUIRE(member.WarbandScenePlacementID == 148 + i);
        REQUIRE(member.Type == 1);
        REQUIRE(member.ContentSetID == 77);
        REQUIRE(member.Guid.IsEmpty());
    }
    REQUIRE(packet.GetRawPacket()->rpos() == MembersWithoutGuids.size());
    REQUIRE(packet.GetSize() == MembersWithoutGuids.size());
}

TEST_CASE("SetupWarbandGroups accepts the five-bit representational group count", "[CharacterPackets]")
{
    // One empty group, written explicitly; semantic ID validation belongs to the handler.
    constexpr std::array<uint8, 27> EmptyGroup =
    {
        0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x1D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    std::vector<uint8> bytes{ 0xF8 };
    for (size_t i = 0; i < 31; ++i)
        bytes.insert(bytes.end(), EmptyGroup.begin(), EmptyGroup.end());

    SetupWarbandGroups packet(MakePacket(bytes));
    packet.Read();
    REQUIRE(packet.Groups.size() == 31);
    REQUIRE(packet.GetRawPacket()->rpos() == bytes.size());
}

TEST_CASE("SetupWarbandGroups rejects every truncated capture prefix", "[CharacterPackets]")
{
    for (size_t length = 0; length < SanitizedCapture.size(); ++length)
    {
        CAPTURE(length);
        SetupWarbandGroups packet(MakePacket(std::span(SanitizedCapture).first(length)));
        REQUIRE_THROWS_AS(packet.Read(), ByteBufferException);
        REQUIRE(packet.Groups.empty());
        REQUIRE(packet.GetSize() == length);
    }
}

TEST_CASE("SetupWarbandGroups bounds member allocation by remaining packet bytes", "[CharacterPackets]")
{
    auto bytes = SanitizedCapture;
    // First group's uint32 member count starts at byte 22 of this fixed fixture.
    std::fill_n(bytes.begin() + 22, 4, 0xFF);
    SetupWarbandGroups packet(MakePacket(bytes));

    REQUIRE_THROWS_AS(packet.Read(), ByteBufferException);
    REQUIRE(packet.Groups.empty());
    REQUIRE(packet.GetSize() == bytes.size());
}

TEST_CASE("SetupWarbandGroups rejects trailing bytes without exposing partial groups", "[CharacterPackets]")
{
    std::vector<uint8> bytes(SanitizedCapture.begin(), SanitizedCapture.end());
    bytes.push_back(0);
    SetupWarbandGroups packet(MakePacket(bytes));

    REQUIRE_THROWS_AS(packet.Read(), ByteBufferException);
    REQUIRE(packet.Groups.empty());
    REQUIRE(packet.GetSize() == bytes.size());
}

TEST_CASE("SetupWarbandGroups validates UTF-8 names", "[CharacterPackets]")
{
    auto bytes = AlignedNames;
    bytes[28] = 0xFF;
    SetupWarbandGroups packet(MakePacket(bytes));

    REQUIRE_THROWS_AS(packet.Read(), ByteBufferException);
    REQUIRE(packet.Groups.empty());
    REQUIRE(packet.GetSize() == bytes.size());
}

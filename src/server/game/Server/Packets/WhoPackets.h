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

#ifndef TRINITYCORE_WHO_PACKETS_H
#define TRINITYCORE_WHO_PACKETS_H

#include "Packet.h"
#include "ObjectGuid.h"
#include "QueryPackets.h"
#include "RaceMask.h"

namespace WorldPackets
{
    namespace Who
    {
        class WhoIsRequest final : public ClientPacket
        {
        public:
            explicit WhoIsRequest(WorldPacket&& packet) : ClientPacket(CMSG_WHO_IS, std::move(packet)) { }

            void Read() override;

            std::string CharName;
        };

        class WhoIsResponse final : public ServerPacket
        {
        public:
            explicit WhoIsResponse() : ServerPacket(SMSG_WHO_IS, 2) { }

            WorldPacket const* Write() override;

            std::string AccountName;
        };

        struct DynamicDistrict
        {
            uint32 Id = 0;
            uint32 SuperDistrictID = 0;
            uint32 LocaleID = 0;
            uint32 DatacenterLocalityID = 0;
            int8 PvpFaction = 0;
        };

        struct WhoWord
        {
            std::string Word;
        };

        struct WhoRequestServerInfo
        {
            uint8 FactionGroup = 0;
            int32 Locale = 0;
            uint32 RequesterVirtualRealmAddress = 0;
            uint32 MaxResults = 0;
            DynamicDistrict District;
            ObjectGuid RequestingPlayer;
        };

        struct WhoRequest
        {
            int32 MinLevel = 0;
            int32 MaxLevel = 0;
            std::string Name;
            std::string Surname;
            std::string VirtualRealmName;
            std::string Guild;
            std::string GuildVirtualRealmName;
            Trinity::RaceMask<int32, 2> RaceFilter = { 0, 0 };
            int32 ClassFilter = -1;
            Array<WhoWord, 4> Words;
            bool ShowEnemies = false;
            bool ShowArenaPlayers = false;
            bool ExactName = false;
            bool NameChecksFirstNameOnly = false;
            Array<int32, 60> Areas;
            Optional<WhoRequestServerInfo> ServerInfo;
        };

        class WhoRequestPkt final : public ClientPacket
        {
        public:
            explicit WhoRequestPkt(WorldPacket&& packet) : ClientPacket(CMSG_WHO, std::move(packet)) { }

            void Read() override;

            WhoRequest Request;
            uint32 Token = 0;
            uint8 Origin = 0;   // 1 = Social, 2 = Chat, 3 = Item
            bool IsAddon = false;
        };

        struct WhoEntry
        {
            Query::PlayerGuidLookupData PlayerData;
            ObjectGuid GuildGUID;
            uint32 GuildVirtualRealmAddress = 0;
            std::string GuildName;
            int32 AreaID = 0;
            int32 AreaID2 = 0;
            int32 AreaID3 = 0;
            DynamicDistrict District;
            bool IsGM = false;
            bool IsSearchable = false;
        };

        struct WhoResponse
        {
            std::vector<WhoEntry> Entries;
        };

        class WhoResponsePkt final : public ServerPacket
        {
        public:
            explicit WhoResponsePkt() : ServerPacket(SMSG_WHO, 1) { }

            WorldPacket const* Write() override;

            uint32 Token = 0;
            WhoResponse Response;
        };
    }
}

#endif // TRINITYCORE_WHO_PACKETS_H

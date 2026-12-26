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

#include "WhoPackets.h"
#include "PacketOperators.h"

namespace WorldPackets::Who
{
void WhoIsRequest::Read()
{
    _worldPacket >> SizedString::BitsSize<9>(CharName);
    _worldPacket >> SizedString::Data(CharName);
}

WorldPacket const* WhoIsResponse::Write()
{
    _worldPacket << SizedString::BitsSize<11>(AccountName);
    _worldPacket.FlushBits();

    _worldPacket << SizedString::Data(AccountName);

    return &_worldPacket;
}

ByteBuffer& operator>>(ByteBuffer& data, WhoWord& word)
{
    data.ResetBitPos();
    data >> SizedString::BitsSize<7>(word.Word);
    data >> SizedString::Data(word.Word);

    return data;
}

ByteBuffer& operator>>(ByteBuffer& data, DynamicDistrict& district)
{
    data >> district.Id;
    data >> district.SuperDistrictID;
    data >> district.LocaleID;
    data >> district.DatacenterLocalityID;
    data >> district.PvpFaction;

    return data;
}

ByteBuffer& operator<<(ByteBuffer& data, DynamicDistrict const& district)
{
    data << uint32(district.Id);
    data << uint32(district.SuperDistrictID);
    data << uint32(district.LocaleID);
    data << uint32(district.DatacenterLocalityID);
    data << int8(district.PvpFaction);

    return data;
}

ByteBuffer& operator>>(ByteBuffer& data, WhoRequestServerInfo& serverInfo)
{
    data >> serverInfo.FactionGroup;
    data >> serverInfo.Locale;
    data >> serverInfo.RequesterVirtualRealmAddress;
    data >> serverInfo.MaxResults;
    data >> serverInfo.District;
    data >> serverInfo.RequestingPlayer;

    return data;
}

ByteBuffer& operator>>(ByteBuffer& data, WhoRequest& request)
{
    data >> request.MinLevel;
    data >> request.MaxLevel;
    for (int32& rawValue : request.RaceFilter.RawValue)
        data >> rawValue;
    data >> request.ClassFilter;
    data >> SizedString::BitsSize<6>(request.Name);
    data >> SizedString::BitsSize<9>(request.Surname);
    data >> SizedString::BitsSize<9>(request.VirtualRealmName);
    data >> SizedString::BitsSize<7>(request.Guild);
    data >> SizedString::BitsSize<9>(request.GuildVirtualRealmName);
    data >> BitsSize<3>(request.Words);
    data >> Bits<1>(request.ShowEnemies);
    data >> Bits<1>(request.ShowArenaPlayers);
    data >> Bits<1>(request.ExactName);
    data >> Bits<1>(request.NameChecksFirstNameOnly);
    data >> BitsSize<6>(request.Areas);
    data >> OptionalInit(request.ServerInfo);

    data >> SizedString::Data(request.Name);
    data >> SizedString::Data(request.Surname);
    data >> SizedString::Data(request.VirtualRealmName);
    data >> SizedString::Data(request.Guild);
    data >> SizedString::Data(request.GuildVirtualRealmName);

    for (size_t i = 0; i < request.Words.size(); ++i)
        data >> request.Words[i];

    for (size_t i = 0; i < request.Areas.size(); ++i)
        data >> request.Areas[i];

    if (request.ServerInfo)
        data >> *request.ServerInfo;

    return data;
}

void WhoRequestPkt::Read()
{
    _worldPacket >> Request;
    _worldPacket >> Token;
    _worldPacket >> Origin;
    _worldPacket >> Bits<1>(IsAddon);
}

ByteBuffer& operator<<(ByteBuffer& data, WhoEntry const& entry)
{
    data << entry.PlayerData;

    data << entry.GuildGUID;
    data << uint32(entry.GuildVirtualRealmAddress);
    data << int32(entry.AreaID);
    data << int32(entry.AreaID2);
    data << int32(entry.AreaID3);
    data << entry.District;

    data << SizedString::BitsSize<7>(entry.GuildName);
    data << Bits<1>(entry.IsGM);
    data << Bits<1>(entry.IsSearchable);
    data.FlushBits();

    data << SizedString::Data(entry.GuildName);

    return data;
}

ByteBuffer& operator<<(ByteBuffer& data, WhoResponse const& response)
{
    data << Size<uint32>(response.Entries);

    for (WhoEntry const& whoEntry : response.Entries)
        data << whoEntry;

    return data;
}

WorldPacket const* WhoResponsePkt::Write()
{
    _worldPacket << uint32(Token);
    _worldPacket << Response;

    return &_worldPacket;
}
}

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

#include "DuelPackets.h"
#include "Errors.h"

WorldPacket const* WorldPackets::Duel::DuelComplete::Write()
{
    _worldPacket << uint8(Started);

    return &_worldPacket;
}

WorldPacket const* WorldPackets::Duel::DuelCountdown::Write()
{
    _worldPacket << uint32(Countdown);

    return &_worldPacket;
}

WorldPacket const* WorldPackets::Duel::DuelRequested::Write()
{
    _worldPacket << ArbiterGUID;
    _worldPacket << RequestedByGUID;

    return &_worldPacket;
}

WorldPackets::Duel::DuelResponse::DuelResponse(WorldPacket&& packet) : ClientPacket(std::move(packet))
{
    ASSERT(GetOpcode() == CMSG_DUEL_ACCEPTED || GetOpcode() == CMSG_DUEL_CANCELLED);
}

void WorldPackets::Duel::DuelResponse::Read()
{
    _worldPacket >> ArbiterGUID;
}

WorldPacket const* WorldPackets::Duel::DuelWinner::Write()
{
    _worldPacket << uint8(Fled);
    _worldPacket << WinnerName;
    _worldPacket << BeatenName;

    return &_worldPacket;
}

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

#ifndef TRINITYCORE_DUEL_PACKETS_H
#define TRINITYCORE_DUEL_PACKETS_H

#include "Packet.h"
#include "ObjectGuid.h"

namespace WorldPackets
{
    namespace Duel
    {
        class DuelComplete final : public ServerPacket
        {
        public:
            explicit DuelComplete() : ServerPacket(SMSG_DUEL_COMPLETE, 1) { }

            WorldPacket const* Write() override;

            bool Started = false;
        };

        class DuelCountdown final : public ServerPacket
        {
        public:
            explicit DuelCountdown(uint32 countdown) : ServerPacket(SMSG_DUEL_COUNTDOWN, 4), Countdown(countdown) { }

            WorldPacket const* Write() override;

            uint32 Countdown = 0;
        };

        class DuelInBounds final : public ServerPacket
        {
        public:
            explicit DuelInBounds() : ServerPacket(SMSG_DUEL_INBOUNDS, 0) { }

            WorldPacket const* Write() override { return &_worldPacket; }
        };

        class DuelOutOfBounds final : public ServerPacket
        {
        public:
            explicit DuelOutOfBounds() : ServerPacket(SMSG_DUEL_OUTOFBOUNDS, 0) { }

            WorldPacket const* Write() override { return &_worldPacket; }
        };

        class DuelRequested final : public ServerPacket
        {
        public:
            explicit DuelRequested() : ServerPacket(SMSG_DUEL_REQUESTED, 8 + 8) { }

            WorldPacket const* Write() override;

            ObjectGuid ArbiterGUID;
            ObjectGuid RequestedByGUID;
        };

        class DuelResponse final : public ClientPacket
        {
        public:
            explicit DuelResponse(WorldPacket&& packet);

            void Read() override;

            ObjectGuid ArbiterGUID;
        };

        class DuelWinner final : public ServerPacket
        {
        public:
            explicit DuelWinner() : ServerPacket(SMSG_DUEL_WINNER, 12 * 4 + 12 * 4 + 1) { }

            WorldPacket const* Write() override;

            std::string BeatenName;
            std::string WinnerName;
            bool Fled = false;
        };
    }
}

#endif // TRINITYCORE_DUEL_PACKETS_H

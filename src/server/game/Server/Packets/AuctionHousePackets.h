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

#ifndef TRINITYCORE_AUCTION_HOUSE_PACKETS_H
#define TRINITYCORE_AUCTION_HOUSE_PACKETS_H

#include "ItemDefines.h"
#include "ObjectGuid.h"
#include "Packet.h"
#include "PacketUtilities.h"

namespace WorldPackets
{
    namespace AuctionHouse
    {
        struct AuctionItemEnchant
        {
            int32 ID = 0;
            uint32 Expiration = 0;
            int32 Charges = 0;
        };

        struct AuctionItem
        {
            uint32 ItemID = 0;
            int32 RandomPropertiesSeed = 0;
            int32 RandomPropertiesID = 0;
            int32 Count = 0;
            int32 Charges = 0;
            std::array<AuctionItemEnchant, MAX_INSPECTED_ENCHANTMENT_SLOT> Enchantments;
            int32 Flags = 0;
            int32 AuctionItemID = 0;
            ObjectGuid Owner;
            uint32 MinBid = 0;
            uint32 MinIncrement = 0;
            uint32 BuyoutPrice = 0;
            int32 DurationLeft = 0;
            ObjectGuid Bidder;
            uint32 BidAmount = 0;
        };

        struct AuctionSortDef
        {
            uint8 SortOrder = 0;
            bool ReverseSort = false;
        };

        struct AuctionItemForSale
        {
            ObjectGuid Guid;
            uint32 UseCount = 0;
        };

        struct AuctionPendingSaleMail
        {
            std::string_view Subject;
            std::string_view Body;
            int32 MailID = 0;
            int32 MailTemplateID = 0;
            float DaysLeft = 0.0f;
        };

        class AuctionHelloRequest final : public ClientPacket
        {
        public:
            explicit AuctionHelloRequest(WorldPacket&& packet) : ClientPacket(MSG_AUCTION_HELLO, std::move(packet)) { }

            void Read() override;

            ObjectGuid Guid;
        };

        class AuctionHelloResponse final : public ServerPacket
        {
        public:
            explicit AuctionHelloResponse() : ServerPacket(MSG_AUCTION_HELLO, 8 + 4 + 1) { }

            WorldPacket const* Write() override;

            ObjectGuid Auctioneer;
            int32 AuctionHouseID = 0;
            bool OpenForBusiness = true;
        };

        class AuctionRemovedNotification final : public ServerPacket
        {
        public:
            explicit AuctionRemovedNotification() : ServerPacket(SMSG_AUCTION_REMOVED_NOTIFICATION, 4 + 4 + 4) { }

            WorldPacket const* Write() override;

            int32 AuctionItemID = 0;
            uint32 ItemID = 0;
            int32 RandomPropertiesID = 0;
        };

        class AuctionCommandResult final : public ServerPacket
        {
        public:
            explicit AuctionCommandResult() : ServerPacket(SMSG_AUCTION_COMMAND_RESULT, 4 + 4 + 4 + 8 + 4 + 4) { }

            WorldPacket const* Write() override;

            int32 AuctionID      = 0; ///< the id of the auction that triggered this notification
            int32 Command        = 0; ///< the type of action that triggered this notification. Possible values are @ref AuctionAction
            int32 ErrorCode      = 0; ///< the error code that was generated when trying to perform the action. Possible values are @ref AuctionError
            int32 BagResult      = 0; ///< the bid error. Possible values are @ref AuctionError
            ObjectGuid Guid;          ///< the GUID of the bidder for this auction.
            uint32 MinIncrement  = 0; ///< the sum of outbid is (1% of current bid) * 5, if the bid is too small, then this value is 1 copper.
            uint32 Money         = 0; ///< the amount of money that the player bid in copper
        };

        class AuctionSellItem final : public ClientPacket
        {
        public:
            explicit AuctionSellItem(WorldPacket&& packet) : ClientPacket(CMSG_AUCTION_SELL_ITEM, std::move(packet)) { }

            void Read() override;

            uint32 BuyoutPrice = 0;
            ObjectGuid Auctioneer;
            uint32 MinBid = 0;
            uint32 RunTime = 0;
            Array<AuctionItemForSale, 200> Items;
        };

        class AuctionPlaceBid final : public ClientPacket
        {
        public:
            explicit AuctionPlaceBid(WorldPacket&& packet) : ClientPacket(CMSG_AUCTION_PLACE_BID, std::move(packet)) { }

            void Read() override;

            ObjectGuid Auctioneer;
            uint32 BidAmount = 0;
            int32 AuctionItemID = 0;
        };

        class AuctionListBidderItems final : public ClientPacket
        {
        public:
            explicit AuctionListBidderItems(WorldPacket&& packet) : ClientPacket(CMSG_AUCTION_LIST_BIDDER_ITEMS, std::move(packet)) { }

            void Read() override;

            uint32 Offset = 0;
            std::span<uint32> AuctionItemIDs;
            ObjectGuid Auctioneer;
        };

        class AuctionRemoveItem final : public ClientPacket
        {
        public:
            explicit AuctionRemoveItem(WorldPacket&& packet) : ClientPacket(CMSG_AUCTION_REMOVE_ITEM, std::move(packet)) { }

            void Read() override;

            ObjectGuid Auctioneer;
            int32 AuctionItemID = 0;
        };

        class AuctionListPendingSales final : public ClientPacket
        {
        public:
            explicit AuctionListPendingSales(WorldPacket&& packet) : ClientPacket(CMSG_AUCTION_LIST_PENDING_SALES, std::move(packet)) { }

            void Read() override;

            ObjectGuid Auctioneer;
        };

        class AuctionListItemsResult final : public ServerPacket
        {
        public:
            explicit AuctionListItemsResult() : ServerPacket(SMSG_AUCTION_LIST_RESULT, 150) { }

            WorldPacket const* Write() override;

            std::vector<AuctionItem> Items;
            uint32 DesiredDelay = 0;
            uint32 TotalCount = 0;
        };

        class AuctionListOwnerItemsResult final : public ServerPacket
        {
        public:
            explicit AuctionListOwnerItemsResult() : ServerPacket(SMSG_AUCTION_OWNER_LIST_RESULT, 149) { }

            WorldPacket const* Write() override;

            std::vector<AuctionItem> Items;
            uint32 DesiredDelay = 0;
            uint32 TotalCount = 0;
        };

        class AuctionListBidderItemsResult final : public ServerPacket
        {
        public:
            explicit AuctionListBidderItemsResult() : ServerPacket(SMSG_AUCTION_BIDDER_LIST_RESULT, 149) { }

            WorldPacket const* Write() override;

            std::vector<AuctionItem> Items;
            uint32 DesiredDelay = 0;
            uint32 TotalCount = 0;
        };

        class AuctionListOwnerItems final : public ClientPacket
        {
        public:
            explicit AuctionListOwnerItems(WorldPacket&& packet) : ClientPacket(CMSG_AUCTION_LIST_OWNER_ITEMS, std::move(packet)) { }

            void Read() override;

            ObjectGuid Auctioneer;
            uint32 Offset = 0;
        };

        class AuctionListItems final : public ClientPacket
        {
        public:
            explicit AuctionListItems(WorldPacket&& packet) : ClientPacket(CMSG_AUCTION_LIST_ITEMS, std::move(packet)) { }

            void Read() override;

            ObjectGuid Auctioneer;
            uint32 Offset = 0;
            uint8 MinLevel = 0;
            uint8 MaxLevel = 0;
            int32 InvType = 0;
            int32 ItemClass = 0;
            int32 ItemSubclass = 0;
            int32 Quality = 0;
            bool OnlyUsable = false;
            bool Replicate = false;
            std::string Name;
            Array<AuctionSortDef, 12> Sorts;
        };

        class AuctionListPendingSalesResult final : public ServerPacket
        {
        public:
            explicit AuctionListPendingSalesResult() : ServerPacket(SMSG_AUCTION_LIST_PENDING_SALES, 140) { }

            WorldPacket const* Write() override;

            std::vector<AuctionPendingSaleMail> Mails;
        };

        class AuctionBidderNotification final : public ServerPacket
        {
        public:
            explicit AuctionBidderNotification() : ServerPacket(SMSG_AUCTION_BIDDER_NOTIFICATION, 4 + 4 + 8 + 4 + +4 + 4 + 4) { }

            WorldPacket const* Write() override;

            uint32 AuctionHouseID = 0;
            int32 AuctionItemID = 0;
            ObjectGuid Bidder;
            uint32 BidAmount = 0;
            uint32 MinIncrement = 0;
            uint32 ItemID = 0;
            int32 RandomPropertiesID = 0;
        };

        class AuctionOwnerNotification final : public ServerPacket
        {
        public:
            explicit AuctionOwnerNotification() : ServerPacket(SMSG_AUCTION_OWNER_NOTIFICATION, 4 + 4 + 4 + 8 + 4 + 4 + 4) { }

            WorldPacket const* Write() override;

            int32 AuctionItemID = 0;
            uint32 BidAmount = 0;
            uint32 MinIncrement = 0;
            ObjectGuid Bidder;
            uint32 ItemID = 0;
            int32 RandomPropertiesID = 0;
            float ProceedsMailDelay = 0.0f;
        };
    }
}

#endif // TRINITYCORE_AUCTION_HOUSE_PACKETS_H

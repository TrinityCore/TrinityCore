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

#include "AuctionHousePackets.h"
#include "AuctionHouseMgr.h"

namespace WorldPackets::AuctionHouse
{
ByteBuffer& operator<<(ByteBuffer& data, AuctionItemEnchant const& enchant)
{
    data << int32(enchant.ID);
    data << uint32(enchant.Expiration);
    data << int32(enchant.Charges);

    return data;
}

ByteBuffer& operator<<(ByteBuffer& data, AuctionItem const& auctionItem)
{
    data << int32(auctionItem.AuctionItemID);
    data << uint32(auctionItem.ItemID);

    for (AuctionItemEnchant const& enchant : auctionItem.Enchantments)
        data << enchant;

    data << uint32(auctionItem.RandomPropertiesID);
    data << uint32(auctionItem.RandomPropertiesSeed);
    data << int32(auctionItem.Count);
    data << int32(auctionItem.Charges);
    data << int32(auctionItem.Flags);
    data << auctionItem.Owner;
    data << uint32(auctionItem.MinBid);
    data << uint32(auctionItem.MinIncrement);
    data << uint32(auctionItem.BuyoutPrice);
    data << int32(auctionItem.DurationLeft);
    data << auctionItem.Bidder;
    data << uint32(auctionItem.BidAmount);

    return data;
}

ByteBuffer& operator>>(ByteBuffer& data, AuctionSortDef& sortDef)
{
    data >> sortDef.SortOrder;
    data >> sortDef.ReverseSort;

    return data;
}

ByteBuffer& operator>>(ByteBuffer& data, AuctionItemForSale& auctionItemForSale)
{
    data >> auctionItemForSale.Guid;
    data >> auctionItemForSale.UseCount;

    return data;
}

ByteBuffer& operator<<(ByteBuffer& data, AuctionPendingSaleMail const& auctionPendingSaleMail)
{
    data << auctionPendingSaleMail.Subject;
    data << auctionPendingSaleMail.Body;
    data << int32(auctionPendingSaleMail.MailID);
    data << int32(auctionPendingSaleMail.MailTemplateID);
    data << float(auctionPendingSaleMail.DaysLeft);

    return data;
}

void AuctionHelloRequest::Read()
{
    _worldPacket >> Guid;
}

WorldPacket const* AuctionHelloResponse::Write()
{
    _worldPacket << Auctioneer;
    _worldPacket << int32(AuctionHouseID);
    _worldPacket << bool(OpenForBusiness);

    return &_worldPacket;
}

WorldPacket const* AuctionRemovedNotification::Write()
{
    _worldPacket << int32(AuctionItemID);
    _worldPacket << uint32(ItemID);
    _worldPacket << int32(RandomPropertiesID);

    return &_worldPacket;
}

WorldPacket const* AuctionCommandResult::Write()
{
    _worldPacket << int32(AuctionID);
    _worldPacket << int32(Command);
    _worldPacket << int32(ErrorCode);

    switch (ErrorCode)
    {
        case ERR_AUCTION_OK:
            if (Command == AUCTION_PLACE_BID)
                _worldPacket << uint32(MinIncrement);
            break;
        case ERR_AUCTION_INVENTORY:
            _worldPacket << int32(BagResult);
            break;
        case ERR_AUCTION_HIGHER_BID:
            _worldPacket << Guid;
            _worldPacket << uint32(Money);
            _worldPacket << uint32(MinIncrement);
            break;
        default:
            break;
    }

    return &_worldPacket;
}

void AuctionSellItem::Read()
{
    _worldPacket >> Auctioneer;
    Items.resize(_worldPacket.read<uint32>());

    for (AuctionItemForSale& auctionItemForSale : Items)
        _worldPacket >> auctionItemForSale;

    _worldPacket >> MinBid;
    _worldPacket >> BuyoutPrice;
    _worldPacket >> RunTime;
}

void AuctionPlaceBid::Read()
{
    _worldPacket >> Auctioneer;
    _worldPacket >> AuctionItemID;
    _worldPacket >> BidAmount;
}

void AuctionListBidderItems::Read()
{
    _worldPacket >> Auctioneer;
    _worldPacket >> Offset;
    uint32 outbidCount = _worldPacket.read<uint32>();
    if (outbidCount != _worldPacket.size() - _worldPacket.rpos())
        throw ByteBufferPositionException(false, _worldPacket.rpos(), _worldPacket.size(), outbidCount * sizeof(uint32));

    AuctionItemIDs = { reinterpret_cast<uint32*>(_worldPacket.contents() + _worldPacket.rpos()), outbidCount };
    _worldPacket.rfinish();
}

void AuctionRemoveItem::Read()
{
    _worldPacket >> Auctioneer;
    _worldPacket >> AuctionItemID;
}

void AuctionListPendingSales::Read()
{
    _worldPacket >> Auctioneer;
}

WorldPacket const* AuctionListItemsResult::Write()
{
    _worldPacket << uint32(Items.size());

    for (AuctionItem const& auctionItem : Items)
        _worldPacket << auctionItem;

    _worldPacket << uint32(TotalCount);
    _worldPacket << uint32(DesiredDelay);

    return &_worldPacket;
}

WorldPacket const* AuctionListOwnerItemsResult::Write()
{
    _worldPacket << uint32(Items.size());

    for (AuctionItem const& auctionItem : Items)
        _worldPacket << auctionItem;

    _worldPacket << uint32(TotalCount);
    _worldPacket << uint32(DesiredDelay);

    return &_worldPacket;
}

WorldPacket const* AuctionListBidderItemsResult::Write()
{
    _worldPacket << uint32(Items.size());

    for (AuctionItem const& auctionItem : Items)
        _worldPacket << auctionItem;

    _worldPacket << uint32(TotalCount);
    _worldPacket << uint32(DesiredDelay);

    return &_worldPacket;
}

void AuctionListOwnerItems::Read()
{
    _worldPacket >> Auctioneer;
    _worldPacket >> Offset;
}

void AuctionListItems::Read()
{
    _worldPacket >> Auctioneer;
    _worldPacket >> Offset;
    _worldPacket >> Name;
    _worldPacket >> MinLevel;
    _worldPacket >> MaxLevel;
    _worldPacket >> InvType;
    _worldPacket >> ItemClass;
    _worldPacket >> ItemSubclass;
    _worldPacket >> Quality;
    _worldPacket >> OnlyUsable;
    _worldPacket >> Replicate;

    Sorts.resize(_worldPacket.read<uint8>());
    for (AuctionSortDef& sortDef : Sorts)
        _worldPacket >> sortDef;
}

WorldPacket const* AuctionListPendingSalesResult::Write()
{
    _worldPacket << uint32(Mails.size());

    for (AuctionPendingSaleMail const& mail : Mails)
        _worldPacket << mail;

    return &_worldPacket;
}

WorldPacket const* AuctionBidderNotification::Write()
{
    _worldPacket << int32(AuctionHouseID);
    _worldPacket << int32(AuctionItemID);
    _worldPacket << Bidder;
    _worldPacket << uint32(BidAmount);
    _worldPacket << uint32(MinIncrement);
    _worldPacket << uint32(ItemID);
    _worldPacket << uint32(RandomPropertiesID);

    return &_worldPacket;
}

WorldPacket const* AuctionOwnerNotification::Write()
{
    _worldPacket << int32(AuctionItemID);
    _worldPacket << uint32(BidAmount);
    _worldPacket << uint32(MinIncrement);
    _worldPacket << Bidder;
    _worldPacket << uint32(ItemID);
    _worldPacket << uint32(RandomPropertiesID);
    _worldPacket << float(ProceedsMailDelay);

    return &_worldPacket;
}
}

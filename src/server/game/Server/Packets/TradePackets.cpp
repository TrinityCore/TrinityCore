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

#include "TradePackets.h"
#include "ItemDefines.h"

namespace WorldPackets::Trade
{
void AcceptTrade::Read()
{
    _worldPacket >> StateIndex;
}

void ClearTradeItem::Read()
{
    _worldPacket >> TradeSlot;
}

void InitiateTrade::Read()
{
    _worldPacket >> Guid;
}

void SetTradeGold::Read()
{
    _worldPacket >> Coinage;
}

void SetTradeItem::Read()
{
    _worldPacket >> TradeSlot >> PackSlot >> ItemSlotInPack;
}

WorldPacket const* TradeStatus::Write()
{
    _worldPacket << uint32(Status);
    switch (Status)
    {
        case TRADE_STATUS_FAILED:
            _worldPacket << int32(BagResult);
            // client has swapped logic for these 2 errors
            _worldPacket << bool(BagResult == EQUIP_ERR_ITEM_MAX_COUNT || BagResult == EQUIP_ERR_ITEM_MAX_LIMIT_CATEGORY_COUNT_EXCEEDED_IS ? !FailureForYou : FailureForYou);
            _worldPacket << int32(ItemID);
            break;
        case TRADE_STATUS_INITIATED:
            _worldPacket << uint32(ID);
            break;
        case TRADE_STATUS_PROPOSED:
            _worldPacket << Partner;
            break;
        case TRADE_STATUS_WRONG_REALM:
        case TRADE_STATUS_NOT_ON_TAPLIST:
            _worldPacket << uint8(TradeSlot);
            break;
        default:
            break;
    }

    return &_worldPacket;
}

ByteBuffer& operator<<(ByteBuffer& buffer, TradeItem const& tradeItem)
{
    buffer << uint8(tradeItem.Slot);
    buffer << uint32(tradeItem.ItemID);
    buffer << uint32(tradeItem.DisplayID);
    buffer << uint32(tradeItem.StackCount);
    buffer << uint32(tradeItem.Wrapped);
    buffer << tradeItem.GiftCreator;
    buffer << int32(tradeItem.EnchantID);
    buffer.append(tradeItem.SocketEnchantID.data(), tradeItem.SocketEnchantID.size());
    buffer << tradeItem.Creator;
    buffer << int32(tradeItem.Charges);
    buffer << int32(tradeItem.SuffixFactor);
    buffer << int32(tradeItem.RandomPropertyID);
    buffer << int32(tradeItem.LockID);
    buffer << uint32(tradeItem.MaxDurability);
    buffer << uint32(tradeItem.Durability);

    return buffer;
}

WorldPacket const* TradeUpdated::Write()
{
    _worldPacket << uint8(WhichPlayer);
    _worldPacket << uint32(ID);
    _worldPacket << uint32(ClientStateIndex);
    _worldPacket << uint32(CurrentStateIndex);
    _worldPacket << uint32(Gold);
    _worldPacket << int32(ProposedEnchantment);

    for (TradeItem const& item : Items)
        _worldPacket << item;

    return &_worldPacket;
}
}

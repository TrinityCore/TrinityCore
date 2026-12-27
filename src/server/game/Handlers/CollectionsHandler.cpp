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

#include "WorldSession.h"
#include "CollectionMgr.h"
#include "CollectionPackets.h"
#include "DB2Structure.h"
#include "Item.h"
#include "Player.h"

void WorldSession::HandleCollectionItemSetFavorite(WorldPackets::Collections::CollectionItemSetFavorite& collectionItemSetFavorite)
{
    switch (collectionItemSetFavorite.Type)
    {
        case ItemCollectionType::Toy:
            GetCollectionMgr()->ToySetFavorite(collectionItemSetFavorite.ID, collectionItemSetFavorite.IsFavorite);
            break;
        case ItemCollectionType::Transmog:
        {
            auto [hasAppearance, isTemporary] = GetCollectionMgr()->HasItemAppearance(collectionItemSetFavorite.ID);
            if (!hasAppearance || isTemporary)
                return;

            GetCollectionMgr()->SetAppearanceIsFavorite(collectionItemSetFavorite.ID, collectionItemSetFavorite.IsFavorite);
            break;
        }
        case ItemCollectionType::TransmogSetFavorite:
            break;
        case ItemCollectionType::WarbandScene:
            GetCollectionMgr()->SetWarbandSceneIsFavorite(collectionItemSetFavorite.ID, collectionItemSetFavorite.IsFavorite);
            break;
        default:
            break;
    }
}

void WorldSession::HandleAddAccountCosmetic(WorldPackets::Collections::AddAccountCosmetic const& addAccountCosmetic)
{
    Item* cosmeticItem = _player->GetItemByGuid(addAccountCosmetic.ItemGUID);
    if (!cosmeticItem)
    {
        _player->SendEquipError(EQUIP_ERR_ITEM_NOT_FOUND, nullptr, nullptr);
        return;
    }

    if (InventoryResult canUseItemsResult = _player->CanUseItems(); canUseItemsResult != EQUIP_ERR_OK)
    {
        _player->SendEquipError(canUseItemsResult, cosmeticItem, nullptr);
        return;
    }

    if (!Player::IsInventoryPos(cosmeticItem->GetBagSlot(), cosmeticItem->GetSlot()))
    {
        _player->SendEquipError(EQUIP_ERR_CLIENT_LOCKED_OUT, cosmeticItem, nullptr);
        return;
    }

    ItemModifiedAppearanceEntry const* itemModifiedAppearance = cosmeticItem->GetItemModifiedAppearance();
    if (!itemModifiedAppearance)
    {
        _player->SendEquipError(EQUIP_ERR_CLIENT_LOCKED_OUT, cosmeticItem, nullptr);
        return;
    }

    if (!GetCollectionMgr()->CanAddAppearance(itemModifiedAppearance))
    {
        _player->SendEquipError(EQUIP_ERR_CLIENT_LOCKED_OUT, cosmeticItem, nullptr);
        return;
    }

    if (!CollectionMgr::IsItemAppearanceCosmetic(itemModifiedAppearance))
    {
        _player->SendEquipError(EQUIP_ERR_CLIENT_LOCKED_OUT, cosmeticItem, nullptr);
        return;
    }

    GetCollectionMgr()->AddItemAppearance(itemModifiedAppearance);

    _player->DestroyItem(cosmeticItem->GetBagSlot(), cosmeticItem->GetSlot(), true);
}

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

#include "CharacterPackets.h"
#include "DBCStores.h"
#include "Field.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "StringConvert.h"
#include "World.h"

WorldPackets::Character::EnumCharactersResult::CharacterInfo::CharacterInfo(Field const* fields)
{
    //        0                1                2                3                 4                  5                6                7
    // SELECT characters.guid, characters.name, characters.race, characters.class, characters.gender, characters.skin, characters.face, characters.hairStyle,
    // 8                     9                       10                11               12              13                     14                     15
    // characters.hairColor, characters.facialStyle, characters.level, characters.zone, characters.map, characters.position_x, characters.position_y, characters.position_z,
    // 16                    17                      18                   19                   20                     21                   22
    // guild_member.guildid, characters.playerFlags, characters.at_login, character_pet.entry, character_pet.modelid, character_pet.level, characters.equipmentCache,
    // 23                     24
    // character_banned.guid, character_declinedname.genitive

    Guid = ObjectGuid::Create<HighGuid::Player>(fields[0].GetUInt32());
    Name = fields[1].GetStringView();
    RaceID = fields[2].GetUInt8();
    ClassID = fields[3].GetUInt8();
    SexID = fields[4].GetUInt8();
    SkinID = fields[5].GetUInt8();
    FaceID = fields[6].GetUInt8();
    HairStyle = fields[7].GetUInt8();
    HairColor = fields[8].GetUInt8();
    FacialHairStyle = fields[9].GetUInt8();
    ExperienceLevel = fields[10].GetUInt8();
    ZoneID = int32(fields[11].GetUInt16());
    MapID = int32(fields[12].GetUInt16());
    PreloadPos = Position(fields[13].GetFloat(), fields[14].GetFloat(), fields[15].GetFloat());
    GuildID = fields[16].GetUInt32();

    uint32 playerFlags = fields[17].GetUInt32();
    uint32 atLoginFlags = fields[18].GetUInt16();

    if (playerFlags & PLAYER_FLAGS_RESTING)
        Flags |= CHARACTER_FLAG_RESTING;

    if (atLoginFlags & AT_LOGIN_RESET_TALENTS)
        Flags |= CHARACTER_FLAG_RESET_TALENTS_ON_LOGIN;

    if (atLoginFlags & AT_LOGIN_RESURRECT)
        playerFlags &= ~PLAYER_FLAGS_GHOST;

    if (playerFlags & PLAYER_FLAGS_HIDE_HELM)
        Flags |= CHARACTER_FLAG_HIDE_HELM;

    if (playerFlags & PLAYER_FLAGS_HIDE_CLOAK)
        Flags |= CHARACTER_FLAG_HIDE_CLOAK;

    if (playerFlags & PLAYER_FLAGS_GHOST)
        Flags |= CHARACTER_FLAG_GHOST;

    if (atLoginFlags & AT_LOGIN_RENAME)
        Flags |= CHARACTER_FLAG_RENAME;

    if (fields[23].GetUInt32())
        Flags |= CHARACTER_FLAG_LOCKED_BY_BILLING;

    if (sWorld->getBoolConfig(CONFIG_DECLINED_NAMES_USED) && !fields[24].GetStringView().empty())
        Flags |= CHARACTER_FLAG_DECLINED;

    if (atLoginFlags & AT_LOGIN_CUSTOMIZE)
        Flags2 = CHARACTER_FLAG_2_CUSTOMIZE;
    else if (atLoginFlags & AT_LOGIN_CHANGE_FACTION)
        Flags2 = CHARACTER_FLAG_2_FACTION_CHANGE;
    else if (atLoginFlags & AT_LOGIN_CHANGE_RACE)
        Flags2 = CHARACTER_FLAG_2_RACE_CHANGE;

    if (playerFlags & PLAYER_FLAGS_NO_XP_GAIN)
        Flags2 |= CHARACTER_FLAG_2_NO_XP_GAIN;

    if (playerFlags & PLAYER_FLAGS_LOW_LEVEL_RAID_ENABLED)
        Flags2 |= CHARACTER_FLAG_2_LOW_LEVEL_RAID_ENABLED;

    FirstLogin = (atLoginFlags & AT_LOGIN_FIRST) != 0;

    // show pet at selection character in character list only for non-ghost character
    if (!(playerFlags & PLAYER_FLAGS_GHOST) && (ClassID == CLASS_WARLOCK || ClassID == CLASS_HUNTER || ClassID == CLASS_DEATH_KNIGHT))
    {
        if (CreatureTemplate const* creatureInfo = sObjectMgr->GetCreatureTemplate(fields[19].GetUInt32()))
        {
            PetCreatureDisplayID = fields[20].GetUInt32();
            PetExperienceLevel = fields[21].GetUInt16();
            PetCreatureFamilyID = creatureInfo->family;
        }
    }

    std::vector<std::string_view> equipment = Trinity::Tokenize(fields[22].GetStringView(), ' ', false);
    for (std::size_t slot = 0; slot < VisualItems.size(); ++slot)
    {
        std::size_t visualBase = slot * 2;

        Optional<uint32> itemId = visualBase < equipment.size() ? Trinity::StringTo<uint32>(equipment[visualBase]) : std::nullopt;
        ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemId.value_or(0u));
        if (!proto)
            continue;

        Optional<uint32> enchants = visualBase + 1 < equipment.size() ? Trinity::StringTo<uint32>(equipment[visualBase + 1]) : std::nullopt;
        uint32 visibleEnchant = 0;
        for (uint8 enchantSlot = 0; enchantSlot < 2; ++enchantSlot)
        {
            // values stored in 2 uint16
            uint32 enchantId = 0x0000FFFF & ((enchants.value_or(0u)) >> enchantSlot * 16);
            if (!enchantId)
                continue;

            if (SpellItemEnchantmentEntry const* enchant = sSpellItemEnchantmentStore.LookupEntry(enchantId))
            {
                visibleEnchant = enchant->ItemVisual;
                break;
            }
        }

        VisualItems[slot].InvType = uint8(proto->GetInventoryType());
        VisualItems[slot].DisplayID = proto->GetDisplayId();
        VisualItems[slot].DisplayEnchantID = visibleEnchant;
    }
}

ByteBuffer& operator<<(ByteBuffer& data, WorldPackets::Character::EnumCharactersResult::CharacterInfo::VisualItemInfo const& visualItem)
{
    data << uint32(visualItem.DisplayID);
    data << uint8(visualItem.InvType);
    data << uint32(visualItem.DisplayEnchantID);

    return data;
}

ByteBuffer& operator<<(ByteBuffer& data, WorldPackets::Character::EnumCharactersResult::CharacterInfo const& charInfo)
{
    data << charInfo.Guid;
    data << charInfo.Name;
    data << uint8(charInfo.RaceID);
    data << uint8(charInfo.ClassID);
    data << uint8(charInfo.SexID);
    data << uint8(charInfo.SkinID);
    data << uint8(charInfo.FaceID);
    data << uint8(charInfo.HairStyle);
    data << uint8(charInfo.HairColor);
    data << uint8(charInfo.FacialHairStyle);
    data << uint8(charInfo.ExperienceLevel);
    data << int32(charInfo.ZoneID);
    data << int32(charInfo.MapID);
    data << charInfo.PreloadPos;
    data << uint32(charInfo.GuildID);
    data << uint32(charInfo.Flags);
    data << uint32(charInfo.Flags2);
    data << bool(charInfo.FirstLogin);

    data << uint32(charInfo.PetCreatureDisplayID);
    data << uint32(charInfo.PetExperienceLevel);
    data << uint32(charInfo.PetCreatureFamilyID);

    for (WorldPackets::Character::EnumCharactersResult::CharacterInfo::VisualItemInfo const& visualItem : charInfo.VisualItems)
        data << visualItem;

    return data;
}

WorldPacket const* WorldPackets::Character::EnumCharactersResult::Write()
{
    _worldPacket.reserve(9 + Characters.size() * sizeof(CharacterInfo));

    _worldPacket << uint8(Characters.size());

    for (CharacterInfo const& charInfo : Characters)
        _worldPacket << charInfo;

    return &_worldPacket;
}

void WorldPackets::Character::CreateCharacter::Read()
{
    CreateInfo = std::make_shared<CharacterCreateInfo>();

    _worldPacket >> CreateInfo->Name;
    _worldPacket >> CreateInfo->Race;
    _worldPacket >> CreateInfo->Class;
    _worldPacket >> CreateInfo->Sex;
    _worldPacket >> CreateInfo->Skin;
    _worldPacket >> CreateInfo->Face;
    _worldPacket >> CreateInfo->HairStyle;
    _worldPacket >> CreateInfo->HairColor;
    _worldPacket >> CreateInfo->FacialHairStyle;
    _worldPacket >> CreateInfo->OutfitId;
}

WorldPacket const* WorldPackets::Character::CreateChar::Write()
{
    _worldPacket << uint8(Code);

    return &_worldPacket;
}

void WorldPackets::Character::CharDelete::Read()
{
    _worldPacket >> Guid;
}

WorldPacket const* WorldPackets::Character::DeleteChar::Write()
{
    _worldPacket << uint8(Code);

    return &_worldPacket;
}

void WorldPackets::Character::CharacterRenameRequest::Read()
{
    RenameInfo = std::make_shared<CharacterRenameInfo>();

    _worldPacket >> RenameInfo->Guid;
    _worldPacket >> RenameInfo->NewName;
}

WorldPacket const* WorldPackets::Character::CharacterRenameResult::Write()
{
    _worldPacket << uint8(Result);
    if (Result == RESPONSE_SUCCESS)
    {
        _worldPacket << Guid;
        _worldPacket << Name;
    }

    return &_worldPacket;
}

void WorldPackets::Character::CharCustomize::Read()
{
    CustomizeInfo = std::make_shared<CharCustomizeInfo>();

    _worldPacket >> CustomizeInfo->CharGUID;
    _worldPacket >> CustomizeInfo->CharName;
    _worldPacket >> CustomizeInfo->SexID;
    _worldPacket >> CustomizeInfo->SkinID;
    _worldPacket >> CustomizeInfo->HairColorID;
    _worldPacket >> CustomizeInfo->HairStyleID;
    _worldPacket >> CustomizeInfo->FacialHairStyleID;
    _worldPacket >> CustomizeInfo->FaceID;
}

WorldPacket const* WorldPackets::Character::CharCustomizeResult::Write()
{
    _worldPacket << uint8(Code);
    if (Code == RESPONSE_SUCCESS)
    {
        _worldPacket << CustomizeInfo->CharGUID;
        _worldPacket << CustomizeInfo->CharName;
        _worldPacket << uint8(CustomizeInfo->SexID);
        _worldPacket << uint8(CustomizeInfo->SkinID);
        _worldPacket << uint8(CustomizeInfo->FaceID);
        _worldPacket << uint8(CustomizeInfo->HairStyleID);
        _worldPacket << uint8(CustomizeInfo->HairColorID);
        _worldPacket << uint8(CustomizeInfo->FacialHairStyleID);
    }

    return &_worldPacket;
}

void WorldPackets::Character::CharRaceOrFactionChange::Read()
{
    RaceOrFactionChangeInfo = std::make_shared<CharRaceOrFactionChangeInfo>();

    _worldPacket >> RaceOrFactionChangeInfo->Guid;
    _worldPacket >> RaceOrFactionChangeInfo->Name;
    _worldPacket >> RaceOrFactionChangeInfo->SexID;
    _worldPacket >> RaceOrFactionChangeInfo->SkinID;
    _worldPacket >> RaceOrFactionChangeInfo->HairColorID;
    _worldPacket >> RaceOrFactionChangeInfo->HairStyleID;
    _worldPacket >> RaceOrFactionChangeInfo->FacialHairStyleID;
    _worldPacket >> RaceOrFactionChangeInfo->FaceID;
    _worldPacket >> RaceOrFactionChangeInfo->RaceID;
    RaceOrFactionChangeInfo->FactionChange = GetOpcode() == CMSG_CHAR_FACTION_CHANGE;
}

WorldPacket const* WorldPackets::Character::CharFactionChangeResult::Write()
{
    _worldPacket << uint8(Result);
    if (Result == RESPONSE_SUCCESS)
    {
        _worldPacket << RaceOrFactionChangeInfo->Guid;
        _worldPacket << RaceOrFactionChangeInfo->Name;
        _worldPacket << uint8(RaceOrFactionChangeInfo->SexID);
        _worldPacket << uint8(RaceOrFactionChangeInfo->SkinID);
        _worldPacket << uint8(RaceOrFactionChangeInfo->FaceID);
        _worldPacket << uint8(RaceOrFactionChangeInfo->HairStyleID);
        _worldPacket << uint8(RaceOrFactionChangeInfo->HairColorID);
        _worldPacket << uint8(RaceOrFactionChangeInfo->FacialHairStyleID);
        _worldPacket << uint8(RaceOrFactionChangeInfo->RaceID);
    }

    return &_worldPacket;
}

void WorldPackets::Character::ShowingCloak::Read()
{
    _worldPacket >> ShowCloak;
}

void WorldPackets::Character::ShowingHelm::Read()
{
    _worldPacket >> ShowHelm;
}

WorldPacket const* WorldPackets::Character::LoginVerifyWorld::Write()
{
    _worldPacket << int32(MapID);
    _worldPacket << Pos;
    return &_worldPacket;
}

WorldPacket const* WorldPackets::Character::LogoutResponse::Write()
{
    _worldPacket << uint32(LogoutResult);
    _worldPacket << uint8(Instant);
    return &_worldPacket;
}

void WorldPackets::Character::SetActionBarToggles::Read()
{
    _worldPacket >> Mask;
}

void WorldPackets::Character::RequestPlayedTime::Read()
{
    _worldPacket >> TriggerScriptEvent;
}

WorldPacket const* WorldPackets::Character::PlayedTime::Write()
{
    _worldPacket << uint32(TotalTime);
    _worldPacket << uint32(LevelTime);
    _worldPacket << uint8(TriggerScriptEvent);

    return &_worldPacket;
}

void WorldPackets::Character::SetTitle::Read()
{
    _worldPacket >> TitleID;
}

void WorldPackets::Character::AlterApperance::Read()
{
    _worldPacket >> NewHairStyle;
    _worldPacket >> NewHairColor;
    _worldPacket >> NewFacialHair;
    _worldPacket >> NewSkinColor;
}

WorldPacket const* WorldPackets::Character::BarberShopResult::Write()
{
    _worldPacket << int32(Result);

    return &_worldPacket;
}

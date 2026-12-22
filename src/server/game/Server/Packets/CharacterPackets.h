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

#ifndef TRINITYCORE_CHARACTER_PACKETS_H
#define TRINITYCORE_CHARACTER_PACKETS_H

#include "Packet.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "SharedDefines.h"
#include <memory>

class Field;

namespace WorldPackets
{
    namespace Character
    {
        class EnumCharacters final : public ClientPacket
        {
        public:
            explicit EnumCharacters(WorldPacket&& packet) : ClientPacket(CMSG_CHAR_ENUM, std::move(packet)) { }

            void Read() override { }
        };

        struct CharacterCreateInfo
        {
            /// User specified variables
            uint8 Race            = 0;
            uint8 Class           = 0;
            uint8 Sex             = GENDER_NONE;
            uint8 Skin            = 0;
            uint8 Face            = 0;
            uint8 HairStyle       = 0;
            uint8 HairColor       = 0;
            uint8 FacialHairStyle = 0;
            uint8 OutfitId        = 0;
            std::string Name;

            /// Server side data
            uint8 CharCount  = 0;
        };

        struct CharacterRenameInfo
        {
            std::string NewName;
            ObjectGuid Guid;
        };

        struct CharCustomizeInfo
        {
            uint8 HairStyleID       = 0;
            uint8 FaceID            = 0;
            ObjectGuid CharGUID;
            uint8 SexID             = GENDER_NONE;
            std::string CharName;
            uint8 HairColorID       = 0;
            uint8 FacialHairStyleID = 0;
            uint8 SkinID            = 0;
        };

        struct CharRaceOrFactionChangeInfo
        {
            uint8 HairColorID       = 0;
            uint8 RaceID            = RACE_NONE;
            uint8 SexID             = GENDER_NONE;
            uint8 SkinID            = 0;
            uint8 FacialHairStyleID = 0;
            ObjectGuid Guid;
            bool FactionChange      = false;
            std::string Name;
            uint8 FaceID            = 0;
            uint8 HairStyleID       = 0;
        };

        class EnumCharactersResult final : public ServerPacket
        {
        public:
            struct CharacterInfo
            {
                /**
                 * @fn  void WorldPackets::Character::EnumCharactersResult::CharacterInfo::CharacterInfo(Field* fields);
                 *
                 * @brief   Initialize the struct with values from QueryResult
                 *
                 * @param   fields         Field set of CharacterDatabaseStatements::CHAR_SEL_ENUM
                 */
                CharacterInfo(Field const* fields);

                ObjectGuid Guid;
                std::string Name;
                uint8 RaceID             = 0;
                uint8 ClassID            = 0;
                uint8 SexID              = 0;
                uint8 SkinID             = 0;
                uint8 FaceID             = 0;
                uint8 HairStyle          = 0;
                uint8 HairColor          = 0;
                uint8 FacialHairStyle    = 0;
                uint8 ExperienceLevel    = 0;
                int32 ZoneID             = 0;
                int32 MapID              = 0;
                TaggedPosition<Position::XYZ> PreloadPos;
                uint32 GuildID           = 0;
                uint32 Flags             = 0; ///< Character flag @see enum CharacterFlags
                uint32 Flags2            = 0; ///< Character flags 2 flags @see enum CharacterFlags2
                bool FirstLogin      = false;

                uint32 PetCreatureDisplayID = 0;
                uint32 PetExperienceLevel   = 0;
                uint32 PetCreatureFamilyID  = 0;

                struct VisualItemInfo
                {
                    uint8 InvType           = 0;
                    uint32 DisplayID        = 0;
                    uint32 DisplayEnchantID = 0;
                };

                std::array<VisualItemInfo, 23> VisualItems = { };
            };

            explicit EnumCharactersResult() : ServerPacket(SMSG_CHAR_ENUM) { }

            WorldPacket const* Write() override;

            std::vector<CharacterInfo> Characters; ///< all characters on the list
        };

        class CreateCharacter final : public ClientPacket
        {
        public:
            explicit CreateCharacter(WorldPacket&& packet) : ClientPacket(CMSG_CHAR_CREATE, std::move(packet)) { }

            void Read() override;

            /**
            * @var uint8 Race
            * @var uint8 Class
            * @var uint8 Sex
            * @var uint8 Skin
            * @var uint8 Face
            * @var uint8 HairStyle
            * @var uint8 HairColor
            * @var uint8 FacialHairStyle
            * @var uint8 OutfitId
            * @var std::string Name
            */
            std::shared_ptr<CharacterCreateInfo> CreateInfo;
        };

        class CreateChar final : public ServerPacket
        {
        public:
            explicit CreateChar() : ServerPacket(SMSG_CHAR_CREATE, 1) { }

            WorldPacket const* Write() override;

            uint8 Code = 0; ///< Result code @see enum ResponseCodes
        };

        class CharDelete final : public ClientPacket
        {
        public:
            explicit CharDelete(WorldPacket&& packet) : ClientPacket(CMSG_CHAR_DELETE, std::move(packet)) { }

            void Read() override;

            ObjectGuid Guid; ///< Guid of the character to delete
        };

        class DeleteChar final : public ServerPacket
        {
        public:
            explicit DeleteChar() : ServerPacket(SMSG_CHAR_DELETE, 1) { }

            WorldPacket const* Write() override;

            uint8 Code = 0; ///< Result code @see enum ResponseCodes
        };

        class CharacterRenameRequest final : public ClientPacket
        {
        public:
            explicit CharacterRenameRequest(WorldPacket&& packet) : ClientPacket(CMSG_CHAR_RENAME, std::move(packet)) { }

            void Read() override;

            /**
            * @var std::string NewName
            * @var ObjectGuid Guid
            */
            std::shared_ptr<CharacterRenameInfo> RenameInfo;
        };

        class CharacterRenameResult final : public ServerPacket
        {
        public:
            explicit CharacterRenameResult() : ServerPacket(SMSG_CHAR_RENAME, 20) { }

            WorldPacket const* Write() override;

            std::string_view Name;
            uint8 Result = 0;
            ObjectGuid Guid;
        };

        class CharCustomize final : public ClientPacket
        {
        public:
            explicit CharCustomize(WorldPacket&& packet) : ClientPacket(CMSG_CHAR_CUSTOMIZE, std::move(packet)) { }

            void Read() override;

            /**
            * @var uint8 HairStyleID
            * @var uint8 FaceID
            * @var ObjectGuid CharGUID
            * @var uint8 SexID
            * @var std::string CharName
            * @var uint8 HairColorID
            * @var uint8 FacialHairStyleID
            * @var uint8 SkinID
            */
            std::shared_ptr<CharCustomizeInfo> CustomizeInfo;
        };

        class CharCustomizeResult final : public ServerPacket
        {
        public:
            explicit CharCustomizeResult() : ServerPacket(SMSG_CHAR_CUSTOMIZE, 1 + 8 + 16 + 1 + 6) { }

            WorldPacket const* Write() override;

            uint8 Code = 0; ///< Result code @see enum ResponseCodes
            CharCustomizeInfo const* CustomizeInfo = nullptr;
        };

        class CharRaceOrFactionChange final : public ClientPacket
        {
        public:
            explicit CharRaceOrFactionChange(WorldPacket&& packet) : ClientPacket(std::move(packet)) { }

            void Read() override;

            /**
            * @var uint8 HairColorID
            * @var uint8 RaceID
            * @var uint8 SexID
            * @var uint8 SkinID
            * @var uint8 FacialHairStyleID
            * @var ObjectGuid Guid
            * @var bool FactionChange
            * @var std::string Name
            * @var uint8 FaceID
            * @var uint8 HairStyleID
            */
            std::shared_ptr<CharRaceOrFactionChangeInfo> RaceOrFactionChangeInfo;
        };

        class CharFactionChangeResult final : public ServerPacket
        {
        public:
            explicit CharFactionChangeResult() : ServerPacket(SMSG_CHAR_FACTION_CHANGE, 1 + sizeof(CharRaceOrFactionChangeInfo)) { }

            WorldPacket const* Write() override;

            uint8 Result = 0; ///< @see enum ResponseCodes
            CharRaceOrFactionChangeInfo const* RaceOrFactionChangeInfo = nullptr;
        };

        class ShowingCloak final : public ClientPacket
        {
        public:
            explicit ShowingCloak(WorldPacket&& packet) : ClientPacket(CMSG_SHOWING_CLOAK, std::move(packet)) { }

            void Read() override;

            bool ShowCloak = false;
        };

        class ShowingHelm final : public ClientPacket
        {
        public:
            explicit ShowingHelm(WorldPacket&& packet) : ClientPacket(CMSG_SHOWING_HELM, std::move(packet)) { }

            void Read() override;

            bool ShowHelm = false;
        };

        class LoginVerifyWorld final : public ServerPacket
        {
        public:
            explicit LoginVerifyWorld() : ServerPacket(SMSG_LOGIN_VERIFY_WORLD, 4 + 4 * 4) { }

            WorldPacket const* Write() override;

            int32 MapID = -1;
            TaggedPosition<Position::XYZO> Pos;
        };

        class LogoutRequest final : public ClientPacket
        {
        public:
            explicit LogoutRequest(WorldPacket&& packet) : ClientPacket(std::move(packet)) { }

            void Read() override { }
        };

        class LogoutResponse final : public ServerPacket
        {
        public:
            explicit LogoutResponse() : ServerPacket(SMSG_LOGOUT_RESPONSE, 4 + 1) { }

            WorldPacket const* Write() override;

            uint32 LogoutResult = 0;
            bool Instant = false;
        };

        class LogoutComplete final : public ServerPacket
        {
        public:
            explicit LogoutComplete() : ServerPacket(SMSG_LOGOUT_COMPLETE, 0) { }

            WorldPacket const* Write() override { return &_worldPacket; }
        };

        class LogoutCancel final : public ClientPacket
        {
        public:
            explicit LogoutCancel(WorldPacket&& packet) : ClientPacket(std::move(packet)) { }

            void Read() override { }
        };

        class LogoutCancelAck final : public ServerPacket
        {
        public:
            explicit LogoutCancelAck() : ServerPacket(SMSG_LOGOUT_CANCEL_ACK, 0) { }

            WorldPacket const* Write() override { return &_worldPacket; }
        };

        class PlayerLogout final : public ClientPacket
        {
        public:
            explicit PlayerLogout(WorldPacket&& packet) : ClientPacket(std::move(packet)) { }

            void Read() override { }
        };

        class SetActionBarToggles final : public ClientPacket
        {
        public:
            explicit SetActionBarToggles(WorldPacket&& packet) : ClientPacket(CMSG_SET_ACTIONBAR_TOGGLES, std::move(packet)) { }

            void Read() override;

            uint8 Mask = 0;
        };

        class RequestPlayedTime final : public ClientPacket
        {
        public:
            explicit RequestPlayedTime(WorldPacket&& packet) : ClientPacket(CMSG_PLAYED_TIME, std::move(packet)) { }

            void Read() override;

            bool TriggerScriptEvent = false;
        };

        class PlayedTime final : public ServerPacket
        {
        public:
            explicit PlayedTime() : ServerPacket(SMSG_PLAYED_TIME, 9) { }

            WorldPacket const* Write() override;

            uint32 TotalTime = 0;
            uint32 LevelTime = 0;
            bool TriggerScriptEvent = false;
        };

        class SetTitle final : public ClientPacket
        {
        public:
            explicit SetTitle(WorldPacket&& packet) : ClientPacket(CMSG_SET_TITLE, std::move(packet)) { }

            void Read() override;

            int32 TitleID = 0;
        };

        class AlterApperance final : public ClientPacket
        {
        public:
            explicit AlterApperance(WorldPacket&& packet) : ClientPacket(CMSG_ALTER_APPEARANCE, std::move(packet)) { }

            void Read() override;

            int32 NewHairStyle = 0;
            int32 NewHairColor = 0;
            int32 NewFacialHair = 0;
            int32 NewSkinColor = 0;
        };

        class BarberShopResult final : public ServerPacket
        {
        public:
            enum class ResultEnum : uint8
            {
                Success = 0,
                NoMoney = 1,
                NotOnChair = 2,
                NoMoney2 = 3
            };

            explicit BarberShopResult(ResultEnum result) : ServerPacket(SMSG_BARBER_SHOP_RESULT, 4), Result(result) { }

            WorldPacket const* Write() override;

            ResultEnum Result = ResultEnum::Success;
        };
    }
}

#endif // TRINITYCORE_CHARACTER_PACKETS_H

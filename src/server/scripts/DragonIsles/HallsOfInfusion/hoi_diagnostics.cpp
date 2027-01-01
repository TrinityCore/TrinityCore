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

#include <fstream>

#include "ScriptMgr.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "RBAC.h"
#include "DB2Stores.h"
#include "DB2Structure.h"
#include "Map.h"
#include "Player.h"

using namespace Trinity::ChatCommands;

class hoi_diagnostics : public CommandScript
{
public:
    hoi_diagnostics() : CommandScript("hoi_diagnostics") { }

    std::span<ChatCommandBuilder const> GetCommands() const override
    {
        static ChatCommandTable commandTable =
        {
            { "db2enc", HandleDumpEncounters, rbac::RBAC_PERM_COMMAND_LOOKUP, Console::Yes },
            { "hoiz",   HandleDumpHeights,    rbac::RBAC_PERM_COMMAND_LOOKUP, Console::Yes },
            { "hoinames", HandleDumpNames,    rbac::RBAC_PERM_COMMAND_LOOKUP, Console::Yes },
        };

        return commandTable;
    }
    static bool HandleDumpNames(ChatHandler* handler)
    {
        std::ofstream dump("hoi_names.txt");

        for (SpellNameEntry const* entry : sSpellNameStore)
        {
            if (entry->ID < 380000 || entry->ID > 460000)
                continue;

            char const* en = entry->Name[LOCALE_enUS];
            char const* ru = entry->Name[LOCALE_ruRU];
            dump << entry->ID << ';' << (en ? en : "-") << ';' << (ru ? ru : "-") << '\n';
        }

        handler->PSendSysMessage("Dump imen zapisan v hoi_names.txt");
        return true;
    }

    static bool HandleDumpEncounters(ChatHandler* handler, Optional<uint32> mapId)
    {
        uint32 count = 0;

        for (DungeonEncounterEntry const* entry : sDungeonEncounterStore)
        {
            if (mapId && entry->MapID != *mapId)
                continue;

            handler->PSendSysMessage("ID {} map {} diff {} order {} bit {}", entry->ID, entry->MapID, entry->DifficultyID, entry->OrderIndex, entry->Bit);
            ++count;
        }

        handler->PSendSysMessage("Total: {}", count);
        return true;
    }

    static bool HandleDumpHeights(ChatHandler* handler)
    {
        Player* player = handler->GetPlayer();
        if (!player)
        {
            handler->PSendSysMessage("Команда работает только из игры.");
            return true;
        }

        Map* map = player->GetMap();
        if (map->GetId() != 2527)
        {
            handler->PSendSysMessage("Нужно быть в инстансе 2527.");
            return true;
        }

        struct Point { uint32 Id; float X; float Y; float Z0; };

        static Point const points[] =
        {
            { 190407, -442.9f, -32.8f, -100.1f },
            { 190342, -39.8f, -135.2f, -35.8f },
            { 190366, -179.3f, -241.7f, -35.8f },
            { 190362, -141.5f, -303.2f, -35.8f },
            { 190368, -264.7f, -374.8f, -67.5f },
            { 190403, -435.2f, 10.1f, -100.1f },
            { 190405, -410.7f, 96.8f, -137.1f },
            { 189727, -582.4f, -31.4f, -100.1f },
            { 189729, -391.4f, 166.8f, -137.1f },
            { 190371, -452.7f, -16.2f, -100.1f },
            { 190373, -428.2f, 63.9f, -137.1f },
            { 190345, -70.9f, -81.5f, -35.8f },
            { 190377, -417.2f, 59.3f, -137.1f },
            { 190348, -69.5f, -57.2f, -35.8f },
            { 199037, -199.2f, -390.3f, -35.8f },
            { 190340, -55.8f, -127.3f, -35.8f },
            { 190359, -183.1f, -184.4f, -67.5f },
            { 190370, -271.5f, -395.0f, -67.5f },
            { 189719, 0.7f, -206.9f, -35.8f },
            { 189722, -347.4f, -149.6f, -67.5f },
        };

        std::ofstream dump("hoi_z.csv");
        uint32 count = 0;

        for (Point const& point : points)
        {
            float startZ = point.Z0 + 1.0f;
            float withVmap = map->GetHeight(player->GetPhaseShift(), point.X, point.Y, startZ, true, 400.0f);
            float terrain = map->GetHeight(player->GetPhaseShift(), point.X, point.Y, startZ, false, 400.0f);

            dump << point.Id << ';' << point.X << ';' << point.Y << ';' << point.Z0 << ';' << withVmap << ';' << terrain << '\n';
            ++count;
        }

        handler->PSendSysMessage("Замер высот записан в hoi_z.csv");
        return true;
    }
};

void AddSC_hoi_diagnostics()
{
    new hoi_diagnostics();
}

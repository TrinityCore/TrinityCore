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

/* ScriptData
Name: chromie_commandscript
%Complete: 100
Comment: Chromie Time (Tier 1) - .chromie set/clear commands
Category: commandscripts
EndScriptData */

#include "ScriptMgr.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "Player.h"
#include "RBAC.h"

using namespace Trinity::ChatCommands;

class chromie_commandscript : public CommandScript
{
public:
    chromie_commandscript() : CommandScript("chromie_commandscript") { }

    std::span<ChatCommandBuilder const> GetCommands() const override
    {
        static ChatCommandTable chromieCommandTable =
        {
            { "set",   HandleChromieSetCommand,   rbac::RBAC_PERM_COMMAND_GM, Console::No },
            { "clear", HandleChromieClearCommand, rbac::RBAC_PERM_COMMAND_GM, Console::No },
        };

        static ChatCommandTable commandTable =
        {
            { "chromie", chromieCommandTable },
        };

        return commandTable;
    }

private:
    static bool HandleChromieSetCommand(ChatHandler* handler, uint32 expansionId)
    {
        Player* player = handler->GetPlayer();
        if (!player)
        {
            handler->SendSysMessage("Run .chromie set from an in-world player.");
            handler->SetSentErrorMessage(true);
            return false;
        }

        player->SetChromieTime(expansionId);
        handler->PSendSysMessage("Chromie Time set to expansion %u.", expansionId);
        return true;
    }

    static bool HandleChromieClearCommand(ChatHandler* handler)
    {
        Player* player = handler->GetPlayer();
        if (!player)
        {
            handler->SendSysMessage("Run .chromie clear from an in-world player.");
            handler->SetSentErrorMessage(true);
            return false;
        }

        player->ClearChromieTime();
        handler->SendSysMessage("Chromie Time cleared.");
        return true;
    }
};

void AddSC_chromie_commandscript()
{
    new chromie_commandscript();
}

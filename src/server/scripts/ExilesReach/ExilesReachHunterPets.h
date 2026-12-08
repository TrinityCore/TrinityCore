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

#ifndef TRINITYCORE_EXILES_REACH_HUNTER_PETS_H
#define TRINITYCORE_EXILES_REACH_HUNTER_PETS_H

#include "Player.h"

namespace ExilesReachHunter
{
// Race entries are the existing introductory ship pets, not new creature templates.
inline uint32 PetEntry(Player const* player)
{
    switch (player->GetRace())
    {
        case RACE_HUMAN: return 167345;
        case RACE_DWARF: return 167375;
        case RACE_NIGHTELF: return 167347;
        case RACE_GNOME: return 167337;
        case RACE_DRAENEI: return 167342;
        case RACE_WORGEN: return 167352;
        case RACE_PANDAREN_ALLIANCE: return 167348;
        default: return 0;
    }
}

}

#endif

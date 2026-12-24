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

#ifndef PremadeGroupsMgr_h__
#define PremadeGroupsMgr_h__

#include "Define.h"
#include <vector>

namespace WorldPackets::LFG
{
    struct LfgListBlacklistActivity;
}

class Player;

class PremadeGroupsMgr
{
private:
    PremadeGroupsMgr() = default;
    ~PremadeGroupsMgr() = default;

public:
    PremadeGroupsMgr(PremadeGroupsMgr const& right) = delete;
    PremadeGroupsMgr(PremadeGroupsMgr&& right) = delete;
    PremadeGroupsMgr& operator=(PremadeGroupsMgr const& right) = delete;
    PremadeGroupsMgr& operator=(PremadeGroupsMgr&& right) = delete;

    void BuildLfgListBlacklistForPlayer(std::vector<WorldPackets::LFG::LfgListBlacklistActivity>& blacklist, Player const* player);

    static PremadeGroupsMgr* instance();
};

#define sPremadeGroupsMgr PremadeGroupsMgr::instance()

#endif //PremadeGroupsMgr_h__

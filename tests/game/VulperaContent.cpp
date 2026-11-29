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

#include "tc_catch2.h"
#include "Quests/VulperaContent.h"

// Проверка констант, общих для C++-скриптов цепочки вульпер и unit-тестов.
// Значения сверены с клиентом 12.1.5.70961, TDB 1210.26091 и Wowhead.
TEST_CASE("Vulpera confirmed identifiers", "[vulpera]")
{
    CHECK(VulperaContent::RaceVulpera == 35);
    CHECK(VulperaContent::AchievementUnlocked == 13206);
    CHECK(VulperaContent::AchievementHidden == 13207);
    CHECK(VulperaContent::AchievementHeritage == 14002);
    CHECK(VulperaContent::AchievementSecrets == 12478);
    CHECK(VulperaContent::ItemCaravanHyena == 174066);
    CHECK(VulperaContent::ItemVulperaTabard == 174069);
    CHECK(VulperaContent::ItemNomisBlend == 173727);
    CHECK(VulperaContent::SpellCaravanHyena == 306423);
    CHECK(VulperaContent::MountCaravanHyena == 1286);
    CHECK(VulperaContent::SpellHeritageTransmog == 314069);
    CHECK(VulperaContent::TransmogSetHeritage == 1981);
    CHECK(VulperaContent::SpellNomisBlend == 312049);
    CHECK(VulperaContent::SpellFlamesOfFury == 315084);
    CHECK(VulperaContent::SpellRelicOfLight == 317829);
    CHECK(VulperaContent::FactionVoldunai == 2158);
}

TEST_CASE("Vulpera quest sets", "[vulpera]")
{
    CHECK(VulperaContent::UnlockChainQuests.size() == 25);
    CHECK(VulperaContent::UnlockChainQuests.front() == 53870);
    CHECK(VulperaContent::UnlockChainQuests.back() == VulperaContent::QuestUnlockFinal);

    CHECK(VulperaContent::IsUnlockChainQuest(57448));
    CHECK(VulperaContent::IsUnlockChainQuest(53892));
    CHECK_FALSE(VulperaContent::IsUnlockChainQuest(58122));
    CHECK_FALSE(VulperaContent::IsUnlockChainQuest(58435));
    CHECK_FALSE(VulperaContent::IsUnlockChainQuest(0));

    CHECK(VulperaContent::IsVulperaQuest(57448));
    CHECK(VulperaContent::IsVulperaQuest(50242));
    CHECK(VulperaContent::IsVulperaQuest(58122));
    CHECK(VulperaContent::IsVulperaQuest(58124));
    CHECK(VulperaContent::IsVulperaQuest(58435));
    CHECK_FALSE(VulperaContent::IsVulperaQuest(48531));
}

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
#include "Quests/MechagnomeContent.h"

// Значения сверены с клиентом 12.1.5.70961, TDB 1210.26091 и Wowhead.
TEST_CASE("Mechagnome confirmed identifiers", "[mechagnome]")
{
    CHECK(MechagnomeContent::RaceMechagnome == 37);
    CHECK(MechagnomeContent::AlliedRaceId == 117);
    CHECK(MechagnomeContent::AchievementUnlocked == 14013);
    CHECK(MechagnomeContent::AchievementHeritage == 14014);
    CHECK(MechagnomeContent::FactionRustboltResistance == 2391);

    CHECK(MechagnomeContent::MapKulTiras == 1643);
    CHECK(MechagnomeContent::MapMechagonCity == 2268);
    CHECK(MechagnomeContent::AreaBoralus == 8568);
    CHECK(MechagnomeContent::AreaBoralusHarborFront == 8717);
    CHECK(MechagnomeContent::AreaMechagonIsland == 10290);
    CHECK(MechagnomeContent::AreaMechagonCity == 12825);
    CHECK(MechagnomeContent::AreaStormwindEmbassy == 9171);

    // Пакет ошибочно называл 2400 фракцией сопротивления, а 7607 — посольством.
    CHECK_FALSE(MechagnomeContent::FactionRustboltResistance == 2400);
    CHECK_FALSE(MechagnomeContent::AreaStormwindEmbassy == 7607);
}

TEST_CASE("Mechagnome quest sets", "[mechagnome]")
{
    CHECK(MechagnomeContent::UnlockChainQuests.size() == 12);
    CHECK(MechagnomeContent::UnlockChainQuests.front() == 58214);
    CHECK(MechagnomeContent::UnlockChainQuests.back() == 57497);

    CHECK(MechagnomeContent::IsUnlockChainQuest(58214));
    CHECK(MechagnomeContent::IsUnlockChainQuest(57486));
    CHECK(MechagnomeContent::IsUnlockChainQuest(57487));
    CHECK(MechagnomeContent::IsUnlockChainQuest(57490));
    CHECK(MechagnomeContent::IsUnlockChainQuest(57497));
    CHECK_FALSE(MechagnomeContent::IsUnlockChainQuest(58436));
    CHECK_FALSE(MechagnomeContent::IsUnlockChainQuest(0));

    CHECK(MechagnomeContent::IsMechagnomeQuest(58214));
    CHECK(MechagnomeContent::IsMechagnomeQuest(57497));
    CHECK(MechagnomeContent::IsMechagnomeQuest(58436));
    CHECK_FALSE(MechagnomeContent::IsMechagnomeQuest(48531));
}

TEST_CASE("Mechagnome class availability", "[mechagnome]")
{
    CHECK(MechagnomeContent::AvailableClasses.size() == 8);

    for (uint32_t questId : MechagnomeContent::UnlockChainQuests)
        CHECK(MechagnomeContent::IsUnlockChainQuest(questId));

    CHECK(MechagnomeContent::Contains(MechagnomeContent::AvailableClasses, 1));
    CHECK(MechagnomeContent::Contains(MechagnomeContent::AvailableClasses, 10));
    CHECK_FALSE(MechagnomeContent::Contains(MechagnomeContent::AvailableClasses, 2));
    CHECK_FALSE(MechagnomeContent::Contains(MechagnomeContent::AvailableClasses, 11));
}

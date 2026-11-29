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

// Идентификаторы контента механогномов, подтверждённые клиентом 12.1.5.70961,
// TDB 1210.26091 и Wowhead. Используются и C++-скриптами, и unit-тестами.
// Неподтверждённые значения из вложенного пакета сюда не попадают.
#ifndef TRINITY_MECHAGNOME_CONTENT_H
#define TRINITY_MECHAGNOME_CONTENT_H

#include <array>
#include <cstdint>

namespace MechagnomeContent
{
    constexpr uint32_t RaceMechagnome = 37;
    constexpr uint32_t AlliedRaceId = 117;

    // race_unlock_requirement: 37|7|14013. 14014 — наследие, а не требование создания.
    constexpr uint32_t AchievementUnlocked = 14013;
    constexpr uint32_t AchievementHeritage = 14014;

    // Faction.db2: 2391 — «Ржавоболтское сопротивление». 2400 — «Клинки Волн».
    constexpr uint32_t FactionRustboltResistance = 2391;

    // Карты и зоны из AreaTable.db2 / Map.db2 клиента 12.1.5.70961.
    constexpr uint32_t MapKulTiras = 1643;
    constexpr uint32_t MapMechagonCity = 2268;
    constexpr uint32_t AreaBoralus = 8568;
    constexpr uint32_t AreaBoralusHarborFront = 8717;
    constexpr uint32_t AreaMechagonIsland = 10290;
    constexpr uint32_t AreaMechagonCity = 12825;
    constexpr uint32_t AreaStormwindEmbassy = 9171;

    // Start/End квестов по Wowhead. 160101/160232/162806 в TDB имеют npcflag 0 —
    // флаг QUESTGIVER выставляется SQL до включения соответствующих связей.
    // 143851 исключён: у него Wowhead-квесты 53815/53820, а не линия 1000.
    constexpr uint32_t NpcAysa = 126332;
    constexpr uint32_t NpcKelseyMechagon = 157997;
    constexpr uint32_t NpcKelseyQuestgiver = 160101;
    constexpr uint32_t NpcErazminStreet = 149816;
    constexpr uint32_t NpcErazminQuestgiver = 158145;
    constexpr uint32_t NpcWarenGearhart = 150555;
    constexpr uint32_t NpcChristyPunchcog = 160232;
    constexpr uint32_t NpcGelbinMekkatorque = 159587;
    constexpr uint32_t NpcGelbinQuestgiver = 162806;

    constexpr uint32_t QuestUrgentCare = 58214;
    constexpr uint32_t QuestWaningEnergy = 57486;
    constexpr uint32_t QuestHeritage = 58436;

    // QuestLine 1000 из QuestLineXQuest.db2 клиента 12.1.5.70961,
    // в порядке следования индексов. Квест наследия в эту линию не входит.
    inline constexpr std::array<uint32_t, 12> UnlockChainQuests = {{
        58214, 57486, 57487, 57488, 57490, 57491, 57492, 57493, 57494, 57495, 57496, 57497
    }};

    // Классы расы 37 из playercreateinfo живой базы TDB 1210.26091.
    inline constexpr std::array<uint32_t, 8> AvailableClasses = {{
        1, 3, 4, 5, 6, 8, 9, 10
    }};

    template <typename Container>
    constexpr bool Contains(Container const& values, uint32_t id)
    {
        for (uint32_t value : values)
            if (value == id)
                return true;
        return false;
    }

    constexpr bool IsUnlockChainQuest(uint32_t questId)
    {
        return Contains(UnlockChainQuests, questId);
    }

    constexpr bool IsMechagnomeQuest(uint32_t questId)
    {
        return IsUnlockChainQuest(questId) || questId == QuestHeritage;
    }
}

#endif // TRINITY_MECHAGNOME_CONTENT_H

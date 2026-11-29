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

// Идентификаторы контента вульпер, подтверждённые клиентом 12.1.5.70961,
// TDB 1210.26091 и Wowhead. Используются и C++-скриптами, и unit-тестами.
#ifndef TRINITY_VULPERA_CONTENT_H
#define TRINITY_VULPERA_CONTENT_H

#include <array>
#include <cstdint>

namespace VulperaContent
{
    constexpr uint32_t RaceVulpera = 35;
    constexpr uint32_t AchievementUnlocked = 13206;
    constexpr uint32_t AchievementHidden = 13207;
    constexpr uint32_t AchievementHeritage = 14002;
    constexpr uint32_t AchievementSecrets = 12478;

    constexpr uint32_t QuestChoiceOfAllies = 50242;
    constexpr uint32_t QuestUnlockFinal = 57448;
    constexpr uint32_t QuestHeritage = 58435;
    constexpr uint32_t QuestForTheHorde = 58122;
    constexpr uint32_t QuestStrangerInStrangeLand = 58124;

    constexpr uint32_t ItemCaravanHyena = 174066;
    constexpr uint32_t ItemVulperaTabard = 174069;
    constexpr uint32_t ItemNomisBlend = 173727;        // награда квеста 53907 (игрушка)
    constexpr uint32_t SpellCaravanHyena = 306423;     // маунт из 174066 через 55884
    constexpr uint32_t MountCaravanHyena = 1286;
    constexpr uint32_t SpellHeritageTransmog = 314069; // награда квеста 58435
    constexpr uint32_t TransmogSetHeritage = 1981;
    constexpr uint32_t SpellNomisBlend = 312049;       // эффект игрушки 173727
    constexpr uint32_t SpellFlamesOfFury = 315084;     // вариант «Набора хитростей»
    constexpr uint32_t SpellRelicOfLight = 317829;     // вариант «Набора хитростей»
    constexpr uint32_t FactionVoldunai = 2158;

    // QuestLine 796 "Horde Allies: Vulpera" из клиентских DB2.
    inline constexpr std::array<uint32_t, 25> UnlockChainQuests = {{
        53870, 53889, 53890, 53891, 53892, 53893, 53894, 53895, 53897, 53898,
        54026, 53899, 53901, 53900, 58087, 53902, 54027, 53903, 53904, 53905,
        54036, 53906, 53907, 53908, 57448
    }};

    // Вводный квест союзников, стартовые квесты вульпер и квест наследия.
    inline constexpr std::array<uint32_t, 4> AdditionalQuests = {{
        QuestChoiceOfAllies, QuestForTheHorde, QuestStrangerInStrangeLand, QuestHeritage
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

    constexpr bool IsVulperaQuest(uint32_t questId)
    {
        return IsUnlockChainQuest(questId) || Contains(AdditionalQuests, questId);
    }
}

#endif // TRINITY_VULPERA_CONTENT_H

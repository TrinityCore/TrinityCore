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

#include "FlatMap.h"
#include "Common.h"
#include "IteratorPair.h"
#include <string>

TEST_CASE("Containers::FlatMap insertion sorts elements and discards duplicates", "[FlatMap]")
{
    Trinity::Containers::FlatMap<int, std::string_view> flat;

    REQUIRE(flat.emplace(5, "5"sv).second == true);
    REQUIRE(flat.emplace(3, "3"sv).second == true);
    REQUIRE(flat.emplace(9, "9"sv).second == true);
    REQUIRE(flat.emplace(7, "7"sv).second == true);

    REQUIRE(flat.emplace(5, "-5"sv).second == false);
    REQUIRE(flat.emplace(3, "-3"sv).second == false);
    REQUIRE(flat.emplace(9, "-9"sv).second == false);
    REQUIRE(flat.emplace(7, "-7"sv).second == false);

    REQUIRE(flat.size() == 4);

    auto itr = flat.begin();
    REQUIRE(itr->first == 3);
    ++itr;
    REQUIRE(itr->first == 5);
    ++itr;
    REQUIRE(itr->first == 7);
    ++itr;
    REQUIRE(itr->first == 9);
    ++itr;
    REQUIRE(itr == flat.end());
}

TEST_CASE("Containers::FlatMap erase removes elements and returns how many elements were removed", "[FlatMap]")
{
    Trinity::Containers::FlatMap<int, std::string_view> flat;
    flat.emplace(3, "3");
    flat.emplace(5, "5");
    flat.emplace(7, "7");
    flat.emplace(9, "9");

    REQUIRE(flat.erase(7) == 1);
    REQUIRE(flat.erase(7) == 0);
    REQUIRE(flat.size() == 3);
}

TEST_CASE("FlatMap::Contains", "[FlatMap]")
{
    struct Key
    {
        uint32 Id;
        std::strong_ordering operator<=>(Key const&) const = default;
        std::strong_ordering operator<=>(uint32 id) const { return Id <=> id; }
    };

    Trinity::Containers::FlatMap<Key, std::string_view, std::less<>> flat;
    flat[{ .Id = 3 }] = "3";
    flat[{ .Id = 5 }] = "5";
    flat[{ .Id = 7 }] = "7";
    flat[{ .Id = 9 }] = "9";

    REQUIRE(flat.contains(7) == true);
    REQUIRE(flat.contains(6) == false);
}

TEST_CASE("Containers::FlatMultiMap preserve insertion order of equivalent elements", "[FlatMultiMap]")
{
    Trinity::Containers::FlatMultiMap<int, std::string_view> flat;

    REQUIRE(*flat.emplace(5, "5"sv) == std::pair(5, "5"sv));
    REQUIRE(*flat.emplace(3, "3"sv) == std::pair(3, "3"sv));
    REQUIRE(*flat.emplace(9, "9"sv) == std::pair(9, "9"sv));
    REQUIRE(*flat.emplace(7, "7"sv) == std::pair(7, "7"sv));

    REQUIRE(*flat.emplace(5, "-5"sv) == std::pair(5, "-5"sv));
    REQUIRE(*flat.emplace(3, "-3"sv) == std::pair(3, "-3"sv));
    REQUIRE(*flat.emplace(9, "-9"sv) == std::pair(9, "-9"sv));
    REQUIRE(*flat.emplace(7, "-7"sv) == std::pair(7, "-7"sv));

    REQUIRE(flat.size() == 8);

    auto itr = flat.begin();
    REQUIRE(itr->first == 3);
    REQUIRE(itr->second == "3"sv);
    ++itr;
    REQUIRE(itr->first == 3);
    REQUIRE(itr->second == "-3"sv);
    ++itr;
    REQUIRE(itr->first == 5);
    REQUIRE(itr->second == "5"sv);
    ++itr;
    REQUIRE(itr->first == 5);
    REQUIRE(itr->second == "-5"sv);
    ++itr;
    REQUIRE(itr->first == 7);
    REQUIRE(itr->second == "7"sv);
    ++itr;
    REQUIRE(itr->first == 7);
    REQUIRE(itr->second == "-7"sv);
    ++itr;
    REQUIRE(itr->first == 9);
    REQUIRE(itr->second == "9"sv);
    ++itr;
    REQUIRE(itr->first == 9);
    REQUIRE(itr->second == "-9"sv);
    ++itr;
    REQUIRE(itr == flat.end());
}

TEST_CASE("Containers::FlatMultiMap erase removes elements and returns how many elements were removed", "[FlatMultiMap]")
{
    Trinity::Containers::FlatMultiMap<int, std::string_view> flat;
    flat.emplace(3, "3");
    flat.emplace(5, "5");
    flat.emplace(7, "7");
    flat.emplace(7, "-7");
    flat.emplace(9, "9");

    REQUIRE(flat.erase(7) == 2);
    REQUIRE(flat.size() == 3);
}

TEST_CASE("Containers::FlatMultiMap supports transparent lookup", "[FlatMultiMap]")
{
    Trinity::Containers::FlatMultiMap<std::string, int32, std::less<>> flat;
    flat.emplace("first"sv, 0);
    flat.emplace("second"sv, 2);
    flat.emplace("second"sv, 3);
    flat.emplace("second"sv, 1);

    REQUIRE(flat.contains("second"sv));
    REQUIRE(flat.find("second") != flat.end());
    REQUIRE(std::ranges::distance(Trinity::IteratorPair(flat.equal_range("second"sv))) == 3);
}

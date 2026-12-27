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

#include "FlatSet.h"
#include "Common.h"
#include "IteratorPair.h"
#include <string>

TEST_CASE("Containers::FlatSet insertion sorts elements and discards duplicates", "[FlatSet]")
{
    Trinity::Containers::FlatSet<int32> flat;

    REQUIRE(flat.insert(5).second == true);
    REQUIRE(flat.insert(3).second == true);
    REQUIRE(flat.insert(9).second == true);
    REQUIRE(flat.insert(7).second == true);

    REQUIRE(flat.insert(5).second == false);
    REQUIRE(flat.insert(3).second == false);
    REQUIRE(flat.insert(9).second == false);
    REQUIRE(flat.insert(7).second == false);

    REQUIRE(flat.size() == 4);

    auto itr = flat.begin();
    REQUIRE(*itr == 3);
    ++itr;
    REQUIRE(*itr == 5);
    ++itr;
    REQUIRE(*itr == 7);
    ++itr;
    REQUIRE(*itr == 9);
    ++itr;
    REQUIRE(itr == flat.end());
}

TEST_CASE("Containers::FlatSet erase removes elements and returns how many elements were removed", "[FlatSet]")
{
    Trinity::Containers::FlatSet<int32> flat;
    flat.insert(3);
    flat.insert(5);
    flat.insert(7);
    flat.insert(9);

    REQUIRE(flat.erase(7) == 1);
    REQUIRE(flat.erase(7) == 0);
    REQUIRE(flat.size() == 3);
}

TEST_CASE("Containers::FlatMultiSet insertion sorts elements and keeps duplicates", "[FlatMultiSet]")
{
    Trinity::Containers::FlatMultiSet<int32> flat;

    REQUIRE(*flat.emplace(5) == 5);
    REQUIRE(*flat.insert(3) == 3);
    REQUIRE(*flat.insert(5) == 5);
    REQUIRE(*flat.emplace(7) == 7);
    REQUIRE(*flat.emplace(5) == 5);
    REQUIRE(flat.size() == 5);
    REQUIRE(std::ranges::equal(flat, std::array<int32, 5>{ 3, 5, 5, 5, 7 }));
}

TEST_CASE("Containers::FlatMultiSet erase removes elements and returns how many elements were removed", "[FlatMultiSet]")
{
    Trinity::Containers::FlatMultiSet<int32> flat;
    flat.insert(5);
    flat.insert(3);
    flat.insert(5);
    flat.insert(7);
    flat.insert(5);

    REQUIRE(flat.erase(5) == 3);
    REQUIRE(flat.erase(5) == 0);
    REQUIRE(flat.size() == 2);
}

TEST_CASE("Containers::FlatMultiSet preserve insertion order of equivalent elements", "[FlatMultiSet]")
{
    struct Key
    {
        int32 Id = 0;
        int32 Value = 0;
        std::strong_ordering operator<=>(Key const& other) const { return Id <=> other.Id; }
    };

    Trinity::Containers::FlatMultiSet<Key> flat;
    flat.insert({ .Id = 2, .Value = 1 });
    flat.insert({ .Id = 1, .Value = 0 });
    flat.insert({ .Id = 2, .Value = 3 });
    flat.insert({ .Id = 2, .Value = 2 });

    auto rangeOfTwos = Trinity::IteratorPair(flat.equal_range(Key{ .Id = 2, .Value = 0 }));
    REQUIRE(std::ranges::distance(rangeOfTwos) == 3);
    REQUIRE(std::ranges::equal(rangeOfTwos, std::array<int32, 3>{ 1, 3, 2 }, {}, &Key::Value));
    REQUIRE(flat.erase(Key{ 2, 99 }) == 3);
}

TEST_CASE("Containers::FlatSet supports transparent lookup", "[FlatSet]")
{
    Trinity::Containers::FlatSet<std::string, std::less<>> flat;
    flat.emplace("first"sv);
    flat.emplace("second"sv);

    REQUIRE(flat.contains("second"sv));
    REQUIRE(flat.find("second") != flat.end());
    REQUIRE(std::ranges::distance(Trinity::IteratorPair(flat.equal_range("second"sv))) == 1);
}

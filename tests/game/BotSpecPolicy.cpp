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

#include "BotSpecPolicy.h"

// Classes enum values (SharedDefines.h) — kept local so the pure helper stays
// standalone-testable. CLASS_WARRIOR = 1 .. CLASS_EVOKER = 13.
namespace
{
    constexpr uint8 C_WARRIOR = 1, C_PALADIN = 2, C_HUNTER = 3, C_ROGUE = 4,
                    C_PRIEST = 5, C_DK = 6, C_SHAMAN = 7, C_MAGE = 8, C_WARLOCK = 9,
                    C_MONK = 10, C_DRUID = 11, C_DH = 12, C_EVOKER = 13;
}

TEST_CASE("Bot default spec maps every class to its role spec", "[BotSpecPolicy]")
{
    REQUIRE(Bots::SpecPolicy::DefaultSpecForClass(C_WARRIOR) == 71);   // Arms
    REQUIRE(Bots::SpecPolicy::DefaultSpecForClass(C_PALADIN) == 66);   // Protection (tank)
    REQUIRE(Bots::SpecPolicy::DefaultSpecForClass(C_HUNTER)  == 253);  // Beast Mastery
    REQUIRE(Bots::SpecPolicy::DefaultSpecForClass(C_ROGUE)   == 259);  // Assassination
    REQUIRE(Bots::SpecPolicy::DefaultSpecForClass(C_PRIEST)  == 257);  // Holy (heal)
    REQUIRE(Bots::SpecPolicy::DefaultSpecForClass(C_DK)      == 251);  // Frost
    REQUIRE(Bots::SpecPolicy::DefaultSpecForClass(C_SHAMAN)  == 262);  // Elemental
    REQUIRE(Bots::SpecPolicy::DefaultSpecForClass(C_MAGE)    == 64);   // Frost
    REQUIRE(Bots::SpecPolicy::DefaultSpecForClass(C_WARLOCK) == 267);  // Destruction
    REQUIRE(Bots::SpecPolicy::DefaultSpecForClass(C_MONK)    == 269);  // Windwalker
    REQUIRE(Bots::SpecPolicy::DefaultSpecForClass(C_DRUID)   == 104);  // Guardian (tank)
    REQUIRE(Bots::SpecPolicy::DefaultSpecForClass(C_DH)      == 577);  // Havoc
    REQUIRE(Bots::SpecPolicy::DefaultSpecForClass(C_EVOKER)  == 1467); // Devastation
}

TEST_CASE("Bot default spec returns 0 for an unknown class", "[BotSpecPolicy]")
{
    REQUIRE(Bots::SpecPolicy::DefaultSpecForClass(0) == 0);
    REQUIRE(Bots::SpecPolicy::DefaultSpecForClass(14) == 0);
    REQUIRE(Bots::SpecPolicy::DefaultSpecForClass(200) == 0);
}

TEST_CASE("Bot spec is left unchanged below the spec-unlock level", "[BotSpecPolicy]")
{
    // Even on the Initial spec, a sub-10 bot keeps Initial (specs unlock at 10).
    REQUIRE(Bots::SpecPolicy::ResolveSpecToApply(C_PRIEST, 9, true) == 0);
    REQUIRE(Bots::SpecPolicy::ResolveSpecToApply(C_PRIEST, 1, true) == 0);
}

TEST_CASE("Bot on Initial spec at the unlock level gets its default spec", "[BotSpecPolicy]")
{
    // Boundary: exactly level 10 assigns.
    REQUIRE(Bots::SpecPolicy::ResolveSpecToApply(C_PRIEST, 10, true) == 257);
    REQUIRE(Bots::SpecPolicy::ResolveSpecToApply(C_PALADIN, 12, true) == 66);
    REQUIRE(Bots::SpecPolicy::ResolveSpecToApply(C_MAGE, 60, true) == 64);
}

TEST_CASE("Bot with a valid non-Initial spec is left untouched", "[BotSpecPolicy]")
{
    // onInitialOrInvalidSpec == false => keep whatever the bot already has.
    REQUIRE(Bots::SpecPolicy::ResolveSpecToApply(C_PRIEST, 40, false) == 0);
    REQUIRE(Bots::SpecPolicy::ResolveSpecToApply(C_DRUID, 12, false) == 0);
}

TEST_CASE("Bot of an unknown class is never reassigned", "[BotSpecPolicy]")
{
    REQUIRE(Bots::SpecPolicy::ResolveSpecToApply(0, 60, true) == 0);
    REQUIRE(Bots::SpecPolicy::ResolveSpecToApply(99, 60, true) == 0);
}

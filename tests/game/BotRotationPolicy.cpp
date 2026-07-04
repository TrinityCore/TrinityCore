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

#include "BotRotationPolicy.h"

TEST_CASE("Bot rotation casts a DoT when the target lacks it", "[BotRotationPolicy]")
{
    REQUIRE(BotRotationPolicy::ShouldCastForMissingOrExpiringAura(false, 0, 3000));
}

TEST_CASE("Bot rotation refreshes a DoT only when about to expire", "[BotRotationPolicy]")
{
    // Plenty of time left -> do NOT re-cast (filler should run instead).
    REQUIRE_FALSE(BotRotationPolicy::ShouldCastForMissingOrExpiringAura(true, 8000, 3000));
    // Inside the refresh window -> re-cast.
    REQUIRE(BotRotationPolicy::ShouldCastForMissingOrExpiringAura(true, 2000, 3000));
    // Exactly at the boundary -> not yet (strictly less-than).
    REQUIRE_FALSE(BotRotationPolicy::ShouldCastForMissingOrExpiringAura(true, 3000, 3000));
}

TEST_CASE("Bot rotation never re-casts a permanent aura", "[BotRotationPolicy]")
{
    REQUIRE_FALSE(BotRotationPolicy::ShouldCastForMissingOrExpiringAura(true, -1, 3000));
}

TEST_CASE("Bot rotation with no refresh window casts only when the aura is absent", "[BotRotationPolicy]")
{
    REQUIRE(BotRotationPolicy::ShouldCastForMissingOrExpiringAura(false, 0, 0));
    REQUIRE_FALSE(BotRotationPolicy::ShouldCastForMissingOrExpiringAura(true, 5000, 0));
}

TEST_CASE("Bot rotation execute gate fires only at low target health", "[BotRotationPolicy]")
{
    // at-most 20%: execute range.
    REQUIRE(BotRotationPolicy::ShouldCastForPctThreshold(15.0f, 20, true));
    REQUIRE(BotRotationPolicy::ShouldCastForPctThreshold(20.0f, 20, true));    // boundary inclusive
    REQUIRE_FALSE(BotRotationPolicy::ShouldCastForPctThreshold(20.1f, 20, true));
    REQUIRE_FALSE(BotRotationPolicy::ShouldCastForPctThreshold(100.0f, 20, true));
}

TEST_CASE("Bot rotation opener/resource-floor gate fires only at high values", "[BotRotationPolicy]")
{
    // at-least 90%: opener range / mana floor.
    REQUIRE(BotRotationPolicy::ShouldCastForPctThreshold(100.0f, 90, false));
    REQUIRE(BotRotationPolicy::ShouldCastForPctThreshold(90.0f, 90, false));   // boundary inclusive
    REQUIRE_FALSE(BotRotationPolicy::ShouldCastForPctThreshold(89.9f, 90, false));
    REQUIRE_FALSE(BotRotationPolicy::ShouldCastForPctThreshold(0.0f, 90, false));
}

TEST_CASE("Bot rotation pct gate fails open on malformed thresholds", "[BotRotationPolicy]")
{
    // A bad rule must never stop the bot from acting.
    REQUIRE(BotRotationPolicy::ShouldCastForPctThreshold(50.0f, -1, true));
    REQUIRE(BotRotationPolicy::ShouldCastForPctThreshold(50.0f, 101, true));
    REQUIRE(BotRotationPolicy::ShouldCastForPctThreshold(50.0f, -1, false));
    REQUIRE(BotRotationPolicy::ShouldCastForPctThreshold(50.0f, 101, false));
    // Degenerate-but-valid thresholds keep their literal meaning.
    REQUIRE(BotRotationPolicy::ShouldCastForPctThreshold(50.0f, 100, true));   // at-most 100 == always
    REQUIRE(BotRotationPolicy::ShouldCastForPctThreshold(50.0f, 0, false));    // at-least 0  == always
}

TEST_CASE("Bot rotation AoE gate needs enough enemies", "[BotRotationPolicy]")
{
    REQUIRE(BotRotationPolicy::ShouldCastForEnemyCount(3, 3));                 // boundary inclusive
    REQUIRE(BotRotationPolicy::ShouldCastForEnemyCount(5, 3));
    REQUIRE_FALSE(BotRotationPolicy::ShouldCastForEnemyCount(2, 3));
    REQUIRE_FALSE(BotRotationPolicy::ShouldCastForEnemyCount(0, 3));
}

TEST_CASE("Bot rotation AoE gate fails open on trivial or malformed minimums", "[BotRotationPolicy]")
{
    REQUIRE(BotRotationPolicy::ShouldCastForEnemyCount(0, 0));
    REQUIRE(BotRotationPolicy::ShouldCastForEnemyCount(0, 1));
    REQUIRE(BotRotationPolicy::ShouldCastForEnemyCount(0, -4));
}

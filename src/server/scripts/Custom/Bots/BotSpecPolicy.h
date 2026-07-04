/*
 * Player-bot specialization policy helpers (pure, unit-tested).
 *
 * A headless bot has no client, so it never performs the level-10 client-side
 * specialization pick and stays on the "Initial" spec, which grants almost no
 * combat abilities. These helpers decide which specialization a bot should be
 * given on login. The in-core apply step (bot login path) resolves DB2 spec
 * validity and calls the game's spec-selection machinery; everything here is
 * pure so it can be unit-tested without a live Player.
 */

#ifndef TRINITYCORE_BOTS_BOTSPECPOLICY_H
#define TRINITYCORE_BOTS_BOTSPECPOLICY_H

#include "Define.h"

namespace Bots::SpecPolicy
{
    // Retail specializations unlock at level 10; below it a bot correctly stays
    // on the Initial spec (mirrors core MIN_SPECIALIZATION_LEVEL).
    constexpr uint8 BOT_SPEC_MIN_LEVEL = 10;

    // Default ChrSpecialization id assigned to a headless bot of the given class
    // (Classes enum value). Role-diverse: Paladin/Druid tank, Priest heal, every
    // other class a damage spec. Returns 0 for an unknown class (fail-safe: the
    // caller then leaves the bot's spec untouched).
    int32 DefaultSpecForClass(uint8 classId);

    // The ChrSpecialization id to apply to a bot on login, or 0 to leave its spec
    // unchanged. Returns 0 when the bot is below BOT_SPEC_MIN_LEVEL, when it
    // already has a valid non-Initial spec (onInitialOrInvalidSpec == false), or
    // when the class is unknown; otherwise DefaultSpecForClass(classId).
    int32 ResolveSpecToApply(uint8 classId, uint8 level, bool onInitialOrInvalidSpec);
}

#endif // TRINITYCORE_BOTS_BOTSPECPOLICY_H

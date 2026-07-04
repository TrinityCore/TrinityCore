/*
 * Player-bot rotation policy helpers (pure, unit-tested).
 */

#ifndef TRINITYCORE_BOTS_BOTROTATIONPOLICY_H
#define TRINITYCORE_BOTS_BOTROTATIONPOLICY_H

#include "Define.h"

namespace BotRotationPolicy
{
    // Fork condition opcodes. Interpreted by BotRotation ONLY for custom Assisted
    // Combat steps (ID >= 1000000); Blizzard's opcodes on stock steps are ignored
    // (fail-open). Values sit well outside Blizzard's small opcode range.
    //
    // ConditionValue conventions (see each opcode):
    //   "aura" opcodes: Value1 = aura spell id (0 => the step's own SpellID),
    //                   Value2 = refresh window in ms (0 => cast only when absent).
    //   "pct" opcodes:  Value1 = percent threshold 0..100 (out of range => rule
    //                   passes, fail-open). Value2 reserved.
    //   MIN_ENEMIES:    Value1 = minimum enemy count (<= 1 => rule passes),
    //                   Value2 = radius in yards around the victim (0 => 8 yd).
    enum BotConditionType : int32
    {
        BOT_COND_TARGET_MISSING_OR_EXPIRING_MY_AURA = 1000, // DoT upkeep: cast when the victim lacks my aura or it is about to expire
        BOT_COND_TARGET_HEALTH_PCT_AT_MOST          = 1001, // execute-style: victim health <= Value1 %
        BOT_COND_TARGET_HEALTH_PCT_AT_LEAST         = 1002, // opener-style: victim health >= Value1 %
        BOT_COND_SELF_POWER_PCT_AT_LEAST            = 1003, // resource floor: my primary power >= Value1 % (save mana for priority casts)
        BOT_COND_SELF_POWER_PCT_AT_MOST             = 1004, // resource dump: my primary power <= Value1 % (or: spend when capped, inverted)
        BOT_COND_SELF_MISSING_OR_EXPIRING_MY_AURA   = 1005, // self-buff upkeep: cast when I lack my own aura or it is about to expire
        BOT_COND_MIN_ENEMIES_WITHIN                 = 1006, // AoE gate: >= Value1 enemies within Value2 yd of the victim
    };

    // True when an aura-upkeep candidate should still be cast: the aura is absent,
    // or its remaining duration is below the refresh window. Works for both the
    // target-aura (DoT) and self-aura (buff) opcodes. A permanent aura
    // (remainingMs < 0) that is present returns false (never re-cast). refreshMs == 0
    // collapses to "cast only when absent".
    bool ShouldCastForMissingOrExpiringAura(bool auraPresent, int32 remainingMs, int32 refreshMs);

    // True when a percent-gated candidate should be cast. requireAtMost picks the
    // comparison: at-most (execute / resource-dump) => actualPct <= thresholdPct;
    // at-least (opener / resource-floor) => actualPct >= thresholdPct. A threshold
    // outside [0, 100] is malformed data and passes (fail-open: a bad rule must
    // never stop a bot from acting).
    bool ShouldCastForPctThreshold(float actualPct, int32 thresholdPct, bool requireAtMost);

    // True when an AoE candidate has enough enemies to be worth it. minEnemies <= 1
    // is no real gate and passes (fail-open for malformed/trivial data).
    bool ShouldCastForEnemyCount(uint32 enemiesInRange, int32 minEnemies);
}

#endif // TRINITYCORE_BOTS_BOTROTATIONPOLICY_H

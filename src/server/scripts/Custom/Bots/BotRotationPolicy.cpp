/*
 * Player-bot rotation policy helpers -- see BotRotationPolicy.h.
 */

#include "BotRotationPolicy.h"

namespace BotRotationPolicy
{
bool ShouldCastForMissingOrExpiringAura(bool auraPresent, int32 remainingMs, int32 refreshMs)
{
    if (!auraPresent)
        return true;
    return remainingMs >= 0 && remainingMs < refreshMs;
}

bool ShouldCastForPctThreshold(float actualPct, int32 thresholdPct, bool requireAtMost)
{
    if (thresholdPct < 0 || thresholdPct > 100)
        return true;    // malformed rule data -> fail-open

    return requireAtMost ? actualPct <= float(thresholdPct) : actualPct >= float(thresholdPct);
}

bool ShouldCastForEnemyCount(uint32 enemiesInRange, int32 minEnemies)
{
    if (minEnemies <= 1)
        return true;    // no real gate (0/1) -> fail-open

    return enemiesInRange >= uint32(minEnemies);
}
}

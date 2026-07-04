/*
 * Player-bot specialization policy helpers -- see BotSpecPolicy.h.
 */

#include "BotSpecPolicy.h"

namespace Bots::SpecPolicy
{
int32 DefaultSpecForClass(uint8 classId)
{
    // classId is a Classes enum value (SharedDefines.h): CLASS_WARRIOR = 1 ..
    // CLASS_EVOKER = 13. Return values are ChrSpecialization ids.
    switch (classId)
    {
        case 1:  return 71;    // Warrior      -> Arms
        case 2:  return 66;    // Paladin      -> Protection (tank)
        case 3:  return 253;   // Hunter       -> Beast Mastery
        case 4:  return 259;   // Rogue        -> Assassination
        case 5:  return 257;   // Priest       -> Holy (heal)
        case 6:  return 251;   // Death Knight -> Frost
        case 7:  return 262;   // Shaman       -> Elemental
        case 8:  return 64;    // Mage         -> Frost
        case 9:  return 267;   // Warlock      -> Destruction
        case 10: return 269;   // Monk         -> Windwalker
        case 11: return 104;   // Druid        -> Guardian (tank)
        case 12: return 577;   // Demon Hunter -> Havoc
        case 13: return 1467;  // Evoker       -> Devastation
        default: return 0;     // unknown class -> leave the bot's spec untouched
    }
}

int32 ResolveSpecToApply(uint8 classId, uint8 level, bool onInitialOrInvalidSpec)
{
    if (level < BOT_SPEC_MIN_LEVEL)
        return 0;                       // specs unlock at 10; keep Initial below it
    if (!onInitialOrInvalidSpec)
        return 0;                       // already has a real spec -> keep it
    return DefaultSpecForClass(classId); // 0 for an unknown class (fail-safe)
}
}

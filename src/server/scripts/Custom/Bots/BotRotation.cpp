/*
 * Player-bot M4 rotation engine -- see BotRotation.h for the design rationale.
 */

#include "BotRotation.h"
#include "BotRotationPolicy.h"
#include "CellImpl.h"
#include "DB2Stores.h"
#include "DB2Structure.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Map.h"
#include "Player.h"
#include "SharedDefines.h"
#include "SpellAuras.h"
#include "SpellDefines.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include <algorithm>
#include <list>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
    // ChrSpecializationID -> the spec's ability priority list (spell ids, highest
    // priority first). Built lazily on first use and cached for the world's
    // lifetime: the Assisted Combat DB2 data is static (hotfix) reference data.
    // BotMgr drives this from the single world-update thread, so no locking.
    struct RuleData { int32 conditionType; int32 value1; int32 value2; int32 value3; };

    // spec -> ordered [(spellId, stepId)]; stepId lets a candidate find its rules.
    std::unordered_map<int32, std::vector<std::pair<uint32, int32>>> g_specPriority;
    // custom stepId (>= 1000000) -> fork rules gating that step.
    std::unordered_map<int32, std::vector<RuleData>> g_stepRules;
    bool g_indexBuilt = false;

    // Custom Assisted Combat rows (our hotfix data) use IDs >= this base.
    constexpr int32 BOT_CUSTOM_ID_BASE = 1000000;

    void EnsureIndex()
    {
        if (g_indexBuilt)
            return;
        g_indexBuilt = true;

        // AssistedCombat (ID, ChrSpecializationID): one container per spec.
        std::unordered_map<uint32, int32> containerSpec;
        for (AssistedCombatEntry const* entry : sAssistedCombatStore)
            containerSpec[entry->ID] = entry->ChrSpecializationID;

        // AssistedCombatStep (SpellID, AssistedCombatID -> container, OrderIndex)
        // IS the spec's ordered ability list. We build the priority list straight
        // from the steps, ordered by OrderIndex. AssistedCombatRule rows layer
        // ConditionType / ConditionValueN gating on top of steps: for our CUSTOM
        // steps (ID >= BOT_CUSTOM_ID_BASE) we evaluate fork opcodes (see
        // EvaluateStepConditions); Blizzard's stock-step opcodes are undocumented and
        // left fail-open (treated as eligible).
        // spec -> [(order, spellId, stepId)]
        std::unordered_map<int32, std::vector<std::tuple<int32, uint32, int32>>> specSteps;
        for (AssistedCombatStepEntry const* step : sAssistedCombatStepStore)
        {
            if (step->SpellID <= 0)
                continue;

            auto specItr = containerSpec.find(uint32(step->AssistedCombatID));
            if (specItr == containerSpec.end())
                continue;

            specSteps[specItr->second].emplace_back(step->OrderIndex, uint32(step->SpellID), int32(step->ID));
        }

        // Fork condition rules, indexed by step -- only for our custom steps.
        for (AssistedCombatRuleEntry const* rule : sAssistedCombatRuleStore)
        {
            if (rule->AssistedCombatStepID < BOT_CUSTOM_ID_BASE)
                continue;   // Blizzard step -> fail-open (no fork interpretation).
            g_stepRules[rule->AssistedCombatStepID].push_back(
                { rule->ConditionType, rule->ConditionValue1, rule->ConditionValue2, rule->ConditionValue3 });
        }

        for (auto& [specId, steps] : specSteps)
        {
            std::stable_sort(steps.begin(), steps.end(),
                [](std::tuple<int32, uint32, int32> const& a, std::tuple<int32, uint32, int32> const& b)
                { return std::get<0>(a) < std::get<0>(b); });

            std::vector<std::pair<uint32, int32>>& priority = g_specPriority[specId];
            for (auto const& [order, spellId, stepId] : steps)
            {
                bool seen = false;
                for (auto const& existing : priority)
                    if (existing.first == spellId) { seen = true; break; }
                if (!seen)
                    priority.emplace_back(spellId, stepId);   // keep highest-priority occurrence
            }
        }
    }

    // Default radius (yd) for BOT_COND_MIN_ENEMIES_WITHIN when Value2 is 0.
    constexpr float BOT_AOE_DEFAULT_RADIUS = 8.0f;

    // Alive units not friendly to `bot` within `range` yd of `center` (the victim
    // itself qualifies, so a lone victim counts 1). First-pass AoE gate: neutral
    // units count too (IsFriendlyTo is false for them) -- acceptable for "is this
    // pack big enough", refine if it ever matters.
    uint32 CountEnemiesNear(Player* bot, Unit* center, float range)
    {
        std::list<Unit*> enemies;
        Trinity::AnyUnfriendlyUnitInObjectRangeCheck check(center, bot, range);
        Trinity::UnitListSearcher<Trinity::AnyUnfriendlyUnitInObjectRangeCheck> searcher(center, enemies, check);
        Cell::VisitAllObjects(center, searcher, range);
        return uint32(enemies.size());
    }

    // True when the aura-upkeep policy says `spellId`'s aura on `owner` (applied by
    // `bot`) is missing or about to expire. Shared by the target-DoT and self-buff
    // opcodes.
    bool AuraMissingOrExpiring(Player* bot, Unit* owner, uint32 auraId, int32 refreshMs)
    {
        Aura const* aura = owner->GetAura(auraId, bot->GetGUID());
        int32 const remainingMs = aura ? aura->GetDuration() : 0;
        return BotRotationPolicy::ShouldCastForMissingOrExpiringAura(aura != nullptr, remainingMs, refreshMs);
    }

    // True if `target` still warrants casting `stepSpellId` from this step. No fork
    // rules -> always true. Unknown opcodes -> true (fail-open). All rules on a step
    // must pass (AND). Drives "don't re-apply an active DoT", self-buff upkeep,
    // execute/opener health gates, resource floors/dumps, and the AoE count gate.
    bool EvaluateStepConditions(Player* bot, Unit* target, int32 stepId, uint32 stepSpellId)
    {
        auto itr = g_stepRules.find(stepId);
        if (itr == g_stepRules.end())
            return true;

        for (RuleData const& rule : itr->second)
        {
            switch (rule.conditionType)
            {
                case BotRotationPolicy::BOT_COND_TARGET_MISSING_OR_EXPIRING_MY_AURA:
                case BotRotationPolicy::BOT_COND_SELF_MISSING_OR_EXPIRING_MY_AURA:
                {
                    bool const onSelf = rule.conditionType == BotRotationPolicy::BOT_COND_SELF_MISSING_OR_EXPIRING_MY_AURA;
                    uint32 const auraId = rule.value1 ? uint32(rule.value1) : stepSpellId;
                    if (!AuraMissingOrExpiring(bot, onSelf ? bot : target, auraId, rule.value2))
                        return false;
                    break;
                }
                case BotRotationPolicy::BOT_COND_TARGET_HEALTH_PCT_AT_MOST:
                case BotRotationPolicy::BOT_COND_TARGET_HEALTH_PCT_AT_LEAST:
                {
                    bool const atMost = rule.conditionType == BotRotationPolicy::BOT_COND_TARGET_HEALTH_PCT_AT_MOST;
                    if (!BotRotationPolicy::ShouldCastForPctThreshold(target->GetHealthPct(), rule.value1, atMost))
                        return false;
                    break;
                }
                case BotRotationPolicy::BOT_COND_SELF_POWER_PCT_AT_LEAST:
                case BotRotationPolicy::BOT_COND_SELF_POWER_PCT_AT_MOST:
                {
                    bool const atMost = rule.conditionType == BotRotationPolicy::BOT_COND_SELF_POWER_PCT_AT_MOST;
                    float const powerPct = bot->GetPowerPct(bot->GetPowerType());   // primary power; Value2 reserved for an explicit type
                    if (!BotRotationPolicy::ShouldCastForPctThreshold(powerPct, rule.value1, atMost))
                        return false;
                    break;
                }
                case BotRotationPolicy::BOT_COND_MIN_ENEMIES_WITHIN:
                {
                    float const range = rule.value2 > 0 ? float(rule.value2) : BOT_AOE_DEFAULT_RADIUS;
                    if (!BotRotationPolicy::ShouldCastForEnemyCount(CountEnemiesNear(bot, target, range), rule.value1))
                        return false;
                    break;
                }
                default:
                    break;   // unknown fork opcode -> fail-open
            }
        }
        return true;
    }
}

uint32 BotRotation::SelectSpell(Player* bot, Unit* target)
{
    if (!bot || !target)
        return 0;

    // Don't stack casts: let the current one resolve. Melee/movement continue.
    if (bot->HasUnitState(UNIT_STATE_CASTING))
        return 0;

    EnsureIndex();

    auto specItr = g_specPriority.find(int32(bot->GetPrimarySpecialization()));
    if (specItr == g_specPriority.end())
        return 0;   // no spec / no Assisted Combat data -> caller melees.

    Difficulty const difficulty = bot->GetMap()->GetDifficultyID();
    SpellHistory* history = bot->GetSpellHistory();
    float const distance = bot->GetExactDist(target);

    for (auto const& [spellId, stepId] : specItr->second)
    {
        if (!bot->HasSpell(spellId))
            continue;

        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId, difficulty);
        if (!spellInfo)
            continue;

        // Cooldown / category cooldown / charges, and the global cooldown.
        if (history->HasGlobalCooldown(spellInfo) || !history->IsReady(spellInfo))
            continue;

        // Resource cost (mana / energy / rage / runic power / combo points / ...).
        bool affordable = true;
        for (SpellPowerCost const& cost : spellInfo->CalcPowerCost(bot, spellInfo->GetSchoolMask()))
        {
            if (cost.Amount > bot->GetPower(cost.Power))
            {
                affordable = false;
                break;
            }
        }
        if (!affordable)
            continue;

        // Positive (beneficial) abilities -- e.g. a self-buff upkeep step -- are cast
        // on the bot itself (see the BotMgr cast site), so the distance-to-victim
        // gates below don't apply to them.
        if (spellInfo->IsPositive())
        {
            // Anti-spam for STOCK spec steps: their fork conditions are fail-open, so
            // without this a bot on a real spec re-casts an upkeep self-buff (e.g.
            // Power Word: Fortitude) every tick instead of fighting -- it just never
            // sees "I already have it". Skip a stock positive whose aura is already on
            // the bot; a dropped/expired buff has no aura and is re-applied then. Custom
            // steps (>= BOT_CUSTOM_ID_BASE) govern their own upkeep via opcode 1005 in
            // EvaluateStepConditions, so leave those to it.
            if (stepId < BOT_CUSTOM_ID_BASE && bot->HasAura(spellId))
                continue;
        }
        else
        {
            // Range: a (near-)zero max range is a melee strike, so require melee reach;
            // otherwise honor the spell's max range to the victim.
            float const maxRange = spellInfo->GetMaxRange(false, bot);
            if (maxRange <= 1.0f)
            {
                if (!bot->IsWithinMeleeRange(target))
                    continue;
            }
            else if (distance > maxRange)
                continue;
        }

        if (!EvaluateStepConditions(bot, target, stepId, spellId))
            continue;

        return spellId;
    }

    return 0;
}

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

#include "Define.h"
#include "Log.h"
#include "Player.h"
#include "QuestDef.h"
#include "Quests/VulperaContent.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "Unit.h"

namespace Scripts::Kalimdor::Orgrimmar
{
namespace Spells
{
    // The Art of War
    static constexpr uint32 MOPHordeIntroMoviePlay = 130409;
    static constexpr uint32 FadeToBlack            = 130411;
}

// 130412 - Art of War Movie Aura
class spell_art_of_war_movie_aura : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({
            Spells::FadeToBlack
        });
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        GetHitUnit()->CastSpell(nullptr, Spells::FadeToBlack, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_art_of_war_movie_aura::HandleHitTarget, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
    }
};

// 130412 - Art of War Movie Aura
class spell_art_of_war_movie_aura_aura : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({
            Spells::MOPHordeIntroMoviePlay
        });
    }

    void HandleAfterEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->CastSpell(nullptr, Spells::MOPHordeIntroMoviePlay, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR
        });
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_art_of_war_movie_aura_aura::HandleAfterEffectRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

namespace Quests
{
    // Квесты цепочки 796 "Horde Allies: Vulpera", стартовые квесты и квест наследия.
    // Награды (174066, 174069), трансмог 314069 и критерии 13206 уже обрабатываются
    // ядром и клиентскими DB2 — скрипт ничего не выдаёт повторно. Он только фиксирует
    // прохождение цепочки на сервере, чтобы её состояние можно было проверить в логах.
    class quest_vulpera_chain : public QuestScript
    {
    public:
        quest_vulpera_chain() : QuestScript("quest_vulpera_chain") { }

        void OnQuestStatusChange(Player* player, Quest const* quest, QuestStatus oldStatus, QuestStatus newStatus) override
        {
            if (!VulperaContent::IsVulperaQuest(quest->GetQuestId()))
                return;

            TC_LOG_INFO("scripts.vulpera", "Quest {} status {} -> {} for {} (race {})",
                quest->GetQuestId(), uint8(oldStatus), uint8(newStatus), player->GetGUID().ToString(), player->GetRace());
        }
    };
}
}

void AddSC_orgrimmar()
{
    using namespace Scripts::Kalimdor::Orgrimmar;

    // Quests
    new Quests::quest_vulpera_chain();

    // Spells
    RegisterSpellAndAuraScriptPair(spell_art_of_war_movie_aura, spell_art_of_war_movie_aura_aura);
}

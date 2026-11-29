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

/*
 * Scripts for spells with SPELLFAMILY_PRIEST and SPELLFAMILY_GENERIC spells used by priest players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_pri_".
 */

#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "Unit.h"

namespace Scripts::Spells::Priest
{
    enum PriestSpells
    {
        SPELL_PRIEST_ECHO_OF_LIGHT_TRIGGERED = 77489
    };

    // 77485 - Echo of Light
    class spell_pri_echo_of_light : public AuraScript
    {
        bool Validate(SpellInfo const* spellInfo) override
        {
            return ValidateSpellInfo({ SPELL_PRIEST_ECHO_OF_LIGHT_TRIGGERED }) &&
                ValidateSpellEffect({{ SPELL_PRIEST_ECHO_OF_LIGHT_TRIGGERED, EFFECT_0 }});
        }

        bool Load() override
        {
            _tickCount = sSpellMgr->AssertSpellInfo(SPELL_PRIEST_ECHO_OF_LIGHT_TRIGGERED, DIFFICULTY_NONE)->GetEffect(EFFECT_0).GetPeriodicTickCount();
            return _tickCount > 0;
        }

        bool CheckProc(ProcEventInfo& eventInfo)
        {
            return eventInfo.GetHealInfo() && eventInfo.GetActionTarget();
        }

        void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
        {
            SpellEffectValue healAmount = CalculatePct(eventInfo.GetHealInfo()->GetHeal() / _tickCount, aurEff->GetAmount());
            eventInfo.GetActor()->CastSpell(eventInfo.GetActionTarget(), SPELL_PRIEST_ECHO_OF_LIGHT_TRIGGERED, CastSpellExtraArgs(aurEff).AddSpellBP0(healAmount));
        }

        void Register() override
        {
            DoCheckProc += AuraCheckProcFn(spell_pri_echo_of_light::CheckProc);
            AfterEffectProc += AuraEffectProcFn(spell_pri_echo_of_light::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    private:
        uint32 _tickCount = 0;
    };
}

void AddSC_priest_spell_scripts()
{
     using namespace Scripts::Spells::Priest;
    RegisterSpellScript(spell_pri_echo_of_light);
}

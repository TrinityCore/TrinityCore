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

#ifndef TRINITYCORE_AI_GROUP_H
#define TRINITYCORE_AI_GROUP_H

#include "AIGroupScript.h"
#include "Define.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "GameObject.h"
#include "GameObjectAI.h"

class AIGroup;

class TC_GAME_API AIGroupCreature : public CreatureAI
{
    public:
        ~AIGroupCreature() override = default;
        explicit AIGroupCreature(Creature* creature);

        AIGroupScript* GetScript();

        static int32 Permissible(Creature const* /*creature*/) { return PERMIT_BASE_NO; }

        AIGroupActiveActionSetList const& GetActiveActionSets() const
        {
            return _script.GetActiveActionSets();
        }

        // Custom hooks
        void InitializeAI() override;

        void OnActionTriggersChange(uint32 triggersId) override;

        void MovementInform(uint32 type, uint32 id) override;

        void UpdateAI(uint32 diff) override;

        // Original Action Triggers, ordered by id

        // Unit enters combat.
        void JustEngagedWith(Unit* enemy) override;

        // Unit leaves combat.
        void EnterEvadeMode(EvadeReason why = EVADE_REASON_OTHER) override;

        // Unit is hit by spell {Spell}.
        void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override;

        // Unit kills an enemy target.
        void KilledUnit(Unit* victim) override;

        // Unit dies.
        void JustDied(Unit* killer) override;

        // Unit spawns.
        void JustAppeared() override;

        // Unit receives emote {EmotesText}.
        void ReceiveEmote(Player* player, uint32 textEmote) override;

        // Unit receives 'combat' trigger {#Trigger ID}.
        void OnCombatTrigger(Unit* sender, uint32 triggerId) override;

        // Unit casts spell {Spell}.
        void OnSpellCast(SpellInfo const* spellInfo) override;

        // Unit returns to its home position after combat.
        void JustReachedHome() override;

        // Unit receives general trigger ID {#Trigger ID}.
        void OnGeneralTrigger(Unit* sender, uint32 triggerId) override;

        // Unit receives a despawn request. (Instantaneous)
        void OnDespawn() override;

        // Unit fails to cast spell {Spell}.
        void OnSpellFailed(SpellInfo const* spellInfo) override;

        // Unit ceases to be charmed.
        void OnCharmed(bool isNew) override;

        // Unit starts casting spell {Spell}.
        void OnSpellStart(SpellInfo const* spellInfo) override;

        // Unit has aura {Spell} applied.
        void OnAuraApplied(AuraApplication const* aurApp) override;

        // Unit has aura {Spell} removed.
        void OnAuraRemoved(AuraApplication const* aurApp) override;

        // Custom Action Triggers, ordered by id

        // Unit gives quest {Quest}.
        void OnQuestAccept(Player* player, Quest const* quest) override;

        // Unit rewards quest {Quest}.
        void OnQuestReward(Player* player, Quest const* quest, uint32 /*opt*/) override;

    private:
        AIGroup* GetGroup() const;
        AIGroupScript _script;
};

class TC_GAME_API AIGroupGameObject : public GameObjectAI
{
    public:
        ~AIGroupGameObject() override = default;
        explicit AIGroupGameObject(GameObject* go);

        AIGroupScript* GetScript();

        static int32 Permissible(GameObject const* /*go*/) { return PERMIT_BASE_NO; }

        // Custom hooks
        void InitializeAI() override;

        void JustAppeared() override;

        void UpdateAI(uint32 diff) override;

        // The only real hook
        void OnActionTriggered(GameObjectActions action, WorldObject* user, uint32 actionParam1, uint32 actionParam2) override;

    private:
        AIGroup* GetGroup() const;
        AIGroupScript _script;
};

#endif

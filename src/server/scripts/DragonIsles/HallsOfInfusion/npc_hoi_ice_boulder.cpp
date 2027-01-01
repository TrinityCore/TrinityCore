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

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "halls_of_infusion.h"

enum IceBoulderSpells : uint32
{
    SPELL_HAILSTORM        = 386757,
    SPELL_HAILSTORM_NORMAL = 454670,
    SPELL_AVALANCHE        = 386295
};

enum IceBoulderMisc : uint32
{
    NPC_ICE_BOULDER = 195578,
    MAX_HAILSTORM_HITS = 2
};

struct npc_hoi_ice_boulder : public ScriptedAI
{
    npc_hoi_ice_boulder(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void OnHailstormHit()
    {
        if (++_hailstormHits < MAX_HAILSTORM_HITS)
            return;

        DoCastSelf(SPELL_AVALANCHE, true);
        me->DespawnOrUnsummon(1s);
    }

private:
    uint32 _hailstormHits = 0;
};

class npc_hoi_ice_boulder_damage : public UnitScript
{
public:
    npc_hoi_ice_boulder_damage() : UnitScript("npc_hoi_ice_boulder_damage") { }

    void OnDamage(Unit* /*attacker*/, Unit* victim, uint32& damage) override
    {
        if (victim->GetEntry() == NPC_ICE_BOULDER)
            damage = 0;
    }

    void ModifySpellDamageTaken(Unit* target, Unit* /*attacker*/, int32& damage, SpellInfo const* spellInfo) override
    {
        if (target->GetEntry() != NPC_ICE_BOULDER)
            return;

        damage = 0;

        if (spellInfo->Id != SPELL_HAILSTORM && spellInfo->Id != SPELL_HAILSTORM_NORMAL)
            return;

        if (npc_hoi_ice_boulder* ai = dynamic_cast<npc_hoi_ice_boulder*>(target->GetAI()))
            ai->OnHailstormHit();
    }
};

void AddSC_npc_hoi_ice_boulder()
{
    RegisterHallsOfInfusionCreatureAI(npc_hoi_ice_boulder);
    new npc_hoi_ice_boulder_damage();
}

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
#include "halls_of_infusion.h"

enum NullificationDeviceSpells : uint32
{
    SPELL_NULLIFYING_PULSE = 389446,
    SPELL_ABLATIVE_BARRIER = 383840
};

enum NullificationDeviceMisc : uint32
{
    NPC_WATCHER_IRIDEUS = 189719,
    PULSE_RADIUS = 12
};

struct npc_hoi_nullification_device : public ScriptedAI
{
    npc_hoi_nullification_device(Creature* creature) : ScriptedAI(creature) { }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_NULLIFYING_PULSE, true);

        if (Creature* irideus = me->FindNearestCreature(NPC_WATCHER_IRIDEUS, PULSE_RADIUS, true))
            irideus->RemoveAuraFromStack(SPELL_ABLATIVE_BARRIER, ObjectGuid::Empty, AURA_REMOVE_BY_ENEMY_SPELL);
    }
};

void AddSC_npc_hoi_nullification_device()
{
    RegisterHallsOfInfusionCreatureAI(npc_hoi_nullification_device);
}

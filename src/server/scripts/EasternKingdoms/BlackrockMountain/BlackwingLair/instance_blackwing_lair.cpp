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
#include "Containers.h"
#include "blackwing_lair.h"
#include "FlatSet.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ScriptedCreature.h"

static constexpr DoorData doorData[] =
{
    { GO_PORTCULLIS_RAZORGORE_1,  DATA_RAZORGORE,              DOOR_TYPE_ROOM    },
    { GO_PORTCULLIS_RAZORGORE_2,  DATA_RAZORGORE,              DOOR_TYPE_PASSAGE },
    { GO_PORTCULLIS_VAELASTRASZ,  DATA_VAELASTRAZ_THE_CORRUPT, DOOR_TYPE_PASSAGE },
    { GO_PORTCULLIS_BROODLORD,    DATA_BROODLORD_LASHLAYER,    DOOR_TYPE_PASSAGE },
    { GO_PORTCULLIS_THREEDRAGONS, DATA_FIREMAW,                DOOR_TYPE_PASSAGE },
    { GO_PORTCULLIS_THREEDRAGONS, DATA_EBONROC,                DOOR_TYPE_PASSAGE },
    { GO_PORTCULLIS_THREEDRAGONS, DATA_FLAMEGOR,               DOOR_TYPE_PASSAGE },
    { GO_PORTCULLIS_CHROMAGGUS,   DATA_CHROMAGGUS,             DOOR_TYPE_PASSAGE },
    { GO_PORTCULLIS_NEFARIAN,     DATA_NEFARIAN,               DOOR_TYPE_ROOM    },
    { 0,                          0,                           DOOR_TYPE_ROOM    } // END
};

static constexpr ObjectData creatureData[] =
{
    { NPC_RAZORGORE,             DATA_RAZORGORE              },
    { NPC_VAELASTRAZ,            DATA_VAELASTRAZ_THE_CORRUPT },
    { NPC_BROODLORD,             DATA_BROODLORD_LASHLAYER    },
    { NPC_FIREMAW,               DATA_FIREMAW                },
    { NPC_EBONROC,               DATA_EBONROC                },
    { NPC_FLAMEGOR,              DATA_FLAMEGOR               },
    { NPC_CHROMAGGUS,            DATA_CHROMAGGUS             },
    { NPC_NEFARIAN,              DATA_NEFARIAN               },
    { NPC_VICTOR_NEFARIUS,       DATA_LORD_VICTOR_NEFARIUS   },
    { NPC_NEFARIANS_TROOPS,      DATA_NEFARIANS_TROOPS       },
    { NPC_BLACKWING_ORB_TRIGGER, DATA_BLACKWING_ORB_TRIGGER  },
    { 0,                         0                           } // END
};

static constexpr ObjectData gameObjectData[] =
{
    { GO_CHROMAGGUS_DOOR,             DATA_GO_CHROMAGGUS_DOOR   },
    { GO_ORB_OF_DOMINATION,           DATA_GO_ORB_OF_DOMINATION },
    { 0,                              0                         } // END
};

static constexpr std::array<uint32, 3> EggsDefendersSummonSpells =
{
    SPELL_SUMMON_LEGIONNAIRE,
    SPELL_SUMMON_MAGE,
    SPELL_SUMMON_DRAGONSPAWN
};

static constexpr std::array<uint32, 7> RazorgoreEncounterSpawnGroupsData =
{
    SPAWN_GROUP_RAZORGORE,
    SPAWN_GROUP_GRETHOK,
    SPAWN_GROUP_GUARDSMAN_1,
    SPAWN_GROUP_GUARDSMAN_2,
    SPAWN_GROUP_ORB_TRIGGER,
    SPAWN_GROUP_RAZORGORE_EGGS,
    SPAWN_GROUP_ORB_OF_DOMINATION
};

class instance_blackwing_lair : public InstanceMapScript
{
public:
    instance_blackwing_lair() : InstanceMapScript(BWLScriptName, 469) { }

    struct instance_blackwing_lair_InstanceMapScript : public InstanceScript
    {
        instance_blackwing_lair_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            ShouldResetRazorgore = true;
            DestroyedDragonEggsCount = 0;
        }

        void OnPlayerEnter(Player* /*player*/) override
        {
            if (ShouldResetRazorgore)
            {
                Events.ScheduleEvent(EVENT_RESET_RAZORGORE_ENCOUNTER, 0s);
                ShouldResetRazorgore = false;
            }
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_MONSTER_GENERATOR:
                    MonsterGeneratorGuids.insert(creature->GetGUID());
                    break;
                case NPC_SPELL_MARKER:
                    SpellMarkerGuids.insert(creature->GetGUID());
                    break;
                default:
                    break;
            }
        }

        void OnCreatureRemove(Creature* creature) override
        {
            InstanceScript::OnCreatureRemove(creature);

            switch (creature->GetEntry())
            {
                case NPC_MONSTER_GENERATOR:
                    MonsterGeneratorGuids.erase(creature->GetGUID());
                    break;
                case NPC_SPELL_MARKER:
                    SpellMarkerGuids.erase(creature->GetGUID());
                    break;
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            switch (go->GetEntry())
            {
                case GO_DRAKONID_BONES:
                    _drakonicBonesList.push_back(go->GetGUID());
                    break;
                default:
                    break;
            }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            switch (type)
            {
                case DATA_RAZORGORE:
                    switch (state)
                    {
                        case IN_PROGRESS:
                            SetData(DATA_RAZORGORE_EGGS, IN_PROGRESS);
                            break;
                        case FAIL:
                            Events.ScheduleEvent(EVENT_RESET_RAZORGORE_ENCOUNTER, 1min);
                            Events.CancelEvent(EVENT_SPAWN_EGGS_DEFENDERS);
                            DestroyedDragonEggsCount = 0;
                            break;
                        default:
                            break;
                    }
                    break;
                case DATA_NEFARIAN:
                    switch (state)
                    {
                        case NOT_STARTED:
                            if (Creature* nefarian = GetCreature(DATA_NEFARIAN))
                                nefarian->DespawnOrUnsummon();
                            break;
                        case FAIL:
                            Events.ScheduleEvent(EVENT_RESPAWN_NEFARIUS, 15min);
                            SetBossState(DATA_NEFARIAN, NOT_STARTED);
                            break;
                        default:
                            break;
                    }
                    break;
            }
            return true;
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type == DATA_RAZORGORE_EGGS)
            {
                switch (data)
                {
                    case IN_PROGRESS:
                        Events.ScheduleEvent(EVENT_SPAWN_EGGS_DEFENDERS, 50s);
                        break;
                    case SPECIAL:
                        if (++DestroyedDragonEggsCount >= MAX_BLACK_DRAGON_EGGS)
                        {
                            if (GameObject* go = GetGameObject(DATA_GO_ORB_OF_DOMINATION))
                                go->ActivateObject(GameObjectActions::MakeInert);

                            if (Creature* trigger = GetCreature(DATA_NEFARIANS_TROOPS))
                                trigger->AI()->DoAction(ACTION_INFORM_NEFARIANS_TROOPS);

                            for (ObjectGuid const& guid : SpellMarkerGuids)
                                if (Creature* marker = instance->GetCreature(guid))
                                    marker->AI()->DoAction(ACTION_INFORM_SPELL_MARKERS);

                            Events.CancelEvent(EVENT_SPAWN_EGGS_DEFENDERS);
                            SetData(DATA_RAZORGORE_EGGS, DONE);
                        }
                        break;
                }
            }
            else if (type == DATA_DRAKONID_BONES)
            {
                for (ObjectGuid const& guid : _drakonicBonesList)
                    if (GameObject* go = instance->GetGameObject(guid))
                        go->DespawnOrUnsummon();
                _drakonicBonesList.clear();
            }
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_DESTROYED_EGGS)
                return DestroyedDragonEggsCount;

            return 0;
        }

        void ProcessEvent(WorldObject* /*gameObject*/, uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_TRIGGER_POSSESS_COSMETIC:
                    if (Creature* trigger = GetCreature(DATA_BLACKWING_ORB_TRIGGER))
                        trigger->AI()->DoAction(ACTION_TRIGGER_POSSESS_COSMETIC);
                    break;
                default:
                    break;
            }
        }

        void Update(uint32 diff) override
        {
            if (Events.Empty())
                return;

            Events.Update(diff);

            while (uint32 eventId = Events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SPAWN_EGGS_DEFENDERS:
                        /// @todo: This requires additional research, current implementation is not entirely correct but the correct approach is unknown
                        for (ObjectGuid const& generatorGuid : MonsterGeneratorGuids)
                            if (Creature* generator = instance->GetCreature(generatorGuid))
                                generator->CastSpell(nullptr, Trinity::Containers::SelectRandomContainerElement(EggsDefendersSummonSpells));
                        Events.Repeat(15s);
                        break;
                    case EVENT_RESET_RAZORGORE_ENCOUNTER:
                        if (GameObject* go = GetGameObject(DATA_GO_ORB_OF_DOMINATION))
                            go->ActivateObject(GameObjectActions::MakeActive);
                        for (uint32 group : RazorgoreEncounterSpawnGroupsData)
                            instance->SpawnGroupSpawn(group, true);
                        break;
                    case EVENT_RESPAWN_NEFARIUS:
                        if (Creature* nefarius = GetCreature(DATA_LORD_VICTOR_NEFARIUS))
                        {
                            nefarius->SetPhaseMask(1, true);
                            nefarius->setActive(true);
                            nefarius->SetFarVisible(true);
                            nefarius->Respawn();
                            nefarius->GetMotionMaster()->MoveTargetedHome();
                        }
                        break;
                }
            }
        }

        void ReadSaveDataMore(std::istringstream& /*data*/) override
        {
            ShouldResetRazorgore = GetBossState(DATA_RAZORGORE) != DONE;
        }

    protected:
        EventMap Events;
        Trinity::Containers::FlatSet<ObjectGuid> MonsterGeneratorGuids;
        Trinity::Containers::FlatSet<ObjectGuid> SpellMarkerGuids;
        uint8 DestroyedDragonEggsCount;
        bool ShouldResetRazorgore;

        // Nefarian
        GuidList _drakonicBonesList;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_blackwing_lair_InstanceMapScript(map);
    }
};

void AddSC_instance_blackwing_lair()
{
    new instance_blackwing_lair();
}

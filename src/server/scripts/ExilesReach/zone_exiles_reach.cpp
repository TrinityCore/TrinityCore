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
#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "CellImpl.h"
#include "CombatAI.h"
#include "Containers.h"
#include "Conversation.h"
#include "CreatureTextMgr.h"
#include "DB2Stores.h"
#include "EventProcessor.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Map.h"
#include "MapUtils.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "PassiveAI.h"
#include "PhasingHandler.h"
#include "Player.h"
#include "Random.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SmoothPhasing.h"
#include "SpawnData.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "VehicleDefines.h"
#include "WorldSession.h"
#include "WorldStateMgr.h"
#include <G3D/Vector3.h>
#include <algorithm>
#include <array>
#include <map>
#include <mutex>
#include <string_view>
#include <vector>

template<class privateAI, class publicAI>
CreatureAI* GetPrivatePublicPairAISelector(Creature* creature)
{
    if (creature->IsPrivateObject())
        return new privateAI(creature);
    return new publicAI(creature);
}

#define RegisterPrivatePublicCreatureAIPair(scriptName, privateAI, publicAI) new FactoryCreatureScript<CreatureAI, &GetPrivatePublicPairAISelector<privateAI, publicAI>>(scriptName);

static Creature* FindCreatureIgnorePhase(WorldObject const* obj, std::string_view stringId, float range = 100.0f)
{
    return obj->FindNearestCreatureWithOptions(range, { .StringId = stringId, .IgnorePhases = true });
}

 // ********************************************
 // * Scripting in this section occurs on ship *
 // ********************************************

enum AttentionExilesReachData
{
    SPELL_DEBUG_LOOK_RIGHT = 290903
};

// 290901 - Attention!
class spell_attention_exiles_reach_tutorial : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DEBUG_LOOK_RIGHT });
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_DEBUG_LOOK_RIGHT, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_attention_exiles_reach_tutorial::OnRemove, EFFECT_0, SPELL_AURA_MOD_ROOT, AURA_EFFECT_HANDLE_REAL);
    }
};

enum WarmingUpData
{
    CONVERSATION_WARMING_UP_ACCEPT          = 12818,
    CONVERSATION_WARMING_UP_COMPLETE        = 12798,
};

class BaseQuestWarmingUp : public QuestScript
{
public:
    BaseQuestWarmingUp(const char* name) : QuestScript(name) { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus)
    {
        if (newStatus == QUEST_STATUS_INCOMPLETE)
            Conversation::CreateConversation(CONVERSATION_WARMING_UP_ACCEPT, player, *player, player->GetGUID(), nullptr);
        else if (newStatus == QUEST_STATUS_COMPLETE)
            Conversation::CreateConversation(CONVERSATION_WARMING_UP_COMPLETE, player, *player, player->GetGUID(), nullptr);
    }
};

class q56775_warming_up : public BaseQuestWarmingUp
{
public:
    q56775_warming_up() : BaseQuestWarmingUp("q56775_warming_up") { }

    static constexpr float CLONE_ORIENTATION = 5.124503135681152343f;
    static constexpr float CLONE_Z_OFFSET = 0.308f;

    void OnQuestStatusChange(Player* player, Quest const* quest, QuestStatus oldStatus, QuestStatus newStatus) override
    {
        BaseQuestWarmingUp::OnQuestStatusChange(player, quest, oldStatus, newStatus);

        if (newStatus == QUEST_STATUS_REWARDED)
        {
            Creature* garrickLowerDeck = FindCreatureIgnorePhase(player, "q56775_garrick_lower_deck", 5.0f);
            Creature* garrickUpperDeck = FindCreatureIgnorePhase(player, "q56775_garrick_upper_deck", 75.0f);
            if (!garrickLowerDeck || !garrickUpperDeck)
                return;

            Position pos(garrickLowerDeck->GetPositionX(), garrickLowerDeck->GetPositionY(), garrickLowerDeck->GetPositionZ() - CLONE_Z_OFFSET, CLONE_ORIENTATION);
            garrickUpperDeck->SummonPersonalClone(pos, TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
        }
    }
};

class q59926_warming_up : public BaseQuestWarmingUp
{
public:
    q59926_warming_up() : BaseQuestWarmingUp("q59926_warming_up") { }

    void OnQuestStatusChange(Player* player, Quest const* quest, QuestStatus oldStatus, QuestStatus newStatus) override
    {
        BaseQuestWarmingUp::OnQuestStatusChange(player, quest, oldStatus, newStatus);

        if (newStatus == QUEST_STATUS_REWARDED)
        {
            Creature* grimaxeLowerDeck = FindCreatureIgnorePhase(player, "q59926_grimaxe_lower_deck", 5.0f);
            Creature* grimaxeUpperDeck = FindCreatureIgnorePhase(player, "q59926_grimaxe_upper_deck", 75.0f);
            if (!grimaxeLowerDeck || !grimaxeUpperDeck)
                return;

            grimaxeUpperDeck->SummonPersonalClone(*grimaxeLowerDeck, TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
        }
    }
};

enum WarmingUpCaptainData
{
    NPC_WARLORD_BREKA_GRIMAXE2      = 166824,
    NPC_WARLORD_BREKA_GRIMAXE3      = 166827,
    NPC_CAPTAIN_GARRICK             = 156280,

    PATH_GARRICK_TO_COLE            = 10501450,
    PATH_GARRICK_TO_UPPER_DECK      = 10501451,
    PATH_GRIMAXE_TO_THROG           = 10501900,
    PATH_GRIMAXE_TO_UPPER_DECK      = 10501901,

    EVENT_SHIP_CAPTAIN1_SCRIPT1     = 1,
    EVENT_SHIP_CAPTAIN1_SCRIPT2,
    EVENT_SHIP_CAPTAIN1_SCRIPT3,

    SAY_SPAR                        = 0,
};

// 156280 - Captain Garrick
// 166824 - Warlord Breka Grimaxe
struct npc_ship_captain_warming_up_private : public ScriptedAI
{
    npc_ship_captain_warming_up_private(Creature* creature) : ScriptedAI(creature), _pathToSparringPartner(0), _pathToUpperDeck(0) { }

    void InitializeAI() override
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
    }

    void JustAppeared() override
    {
        if (me->GetEntry() == NPC_CAPTAIN_GARRICK)
        {
            _pathToSparringPartner = PATH_GARRICK_TO_COLE;
            _pathToUpperDeck = PATH_GARRICK_TO_UPPER_DECK;
        }
        else if (me->GetEntry() == NPC_WARLORD_BREKA_GRIMAXE2)
        {
            _pathToSparringPartner = PATH_GRIMAXE_TO_THROG;
            _pathToUpperDeck = PATH_GRIMAXE_TO_UPPER_DECK;
        }

        _events.ScheduleEvent(EVENT_SHIP_CAPTAIN1_SCRIPT1, 1s);
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 pathId) override
    {
        if (pathId == _pathToSparringPartner)
            _events.ScheduleEvent(EVENT_SHIP_CAPTAIN1_SCRIPT2, 0s);
        else if (pathId == _pathToUpperDeck)
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SHIP_CAPTAIN1_SCRIPT1:
                    Talk(SAY_SPAR);
                    me->GetMotionMaster()->MovePath(_pathToSparringPartner, false);
                    break;
                case EVENT_SHIP_CAPTAIN1_SCRIPT2:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_SALUTE);
                    _events.ScheduleEvent(EVENT_SHIP_CAPTAIN1_SCRIPT3, 3s);
                    break;
                case EVENT_SHIP_CAPTAIN1_SCRIPT3:
                    me->GetMotionMaster()->MovePath(_pathToUpperDeck, false);
                    break;
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
    uint32 _pathToSparringPartner;
    uint32 _pathToUpperDeck;
};

enum StandYourGroundData
{
    ACTOR_ID_ALLIANCE                   = 68598,
    ACTOR_ID_HORDE                      = 75920,

    CONVERSATION_PREFIGHT               = 14422,
    CONVERSATION_AGGRO                  = 14423,
    CONVERSATION_JUMP                   = 14424,

    EQUIPMENT_SWORD                     = 108493,
    EQUIPMENT_AXE                       = 175161,

    EVENT_MOVE_TO_A_POSITION            = 1,
    EVENT_PREFIGHT_CONVERSATION,
    EVENT_JUMP_BEHIND,
    EVENT_WALK_BACK,

    PATH_ALLIANCE_SPARING_PARTNER       = 10501460,
    PATH_HORDE_SPARING_PARTNER          = 10501870,

    POSITION_SPARPOINT_ADVERTISMENT     = 1,
    POSITION_SPARPOINT_READY            = 2,

    TALK_SPARING_COMPLETE               = 0,

    NPC_ALLIANCE_SPARING_PARTNER        = 157051,
    NPC_HORDE_SPARING_PARTNER           = 166814,
    NPC_SPAR_POINT_ADVERTISMENT         = 174971,
    NPC_KILL_CREDIT                     = 155607,

    SPELL_COMBAT_TRAINING_COMPLETE      = 303120,
    SPELL_JUMP_LEFT                     = 312757,
    SPELL_JUMP_BEHIND                   = 312755,
    SPELL_COMBAT_TRAINING               = 323071,
    SPELL_UPDATE_PHASE_SHIFT            = 82238,
};

// 58209 - Stand Your Ground
// 59927 - Stand Your Ground
class quest_stand_your_ground : public QuestScript
{
public:
    quest_stand_your_ground() : QuestScript("quest_stand_your_ground") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        // Remove aura if player drops quest
        if (newStatus == QUEST_STATUS_NONE)
        {
            player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
            player->CastSpell(player, SPELL_COMBAT_TRAINING_COMPLETE);
        }
    }
};

// 303065 - Summon Cole - Combat Training (DNT)
// 325108 - Summon Throg - Combat Training (DNT)
class spell_summon_sparring_partner : public SpellScript
{
    // @TODO: drop after TARGET_UNK_142 impl

    void SelectTarget(WorldObject*& target)
    {
        Player* caster = GetCaster()->ToPlayer();
        if (!caster)
            return;

        Creature* partner = FindCreatureIgnorePhase(caster, caster->GetTeam() == ALLIANCE ? "q58209_cole" : "q59927_throg", 10.0f);
        if (!partner)
            return;

        target = partner;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_summon_sparring_partner::SelectTarget, EFFECT_0, TARGET_DEST_NEARBY_ENTRY_OR_DB);
    }
};

// 157051 - Alliance Sparring Partner
// 166814 - Horde Sparring Partner
struct npc_sparring_partner_exiles_reach : public ScriptedAI
{
    npc_sparring_partner_exiles_reach(Creature* creature) : ScriptedAI(creature), _jumped(false), _actorIndex(0), _actorId(0), _path(0) { }

    void JustAppeared() override
    {
        if (me->GetEntry() == NPC_ALLIANCE_SPARING_PARTNER)
        {
            SetEquipmentSlots(false, EQUIPMENT_SWORD, EQUIP_NO_CHANGE, EQUIP_NO_CHANGE);
            _path = PATH_ALLIANCE_SPARING_PARTNER;
            _actorId = ACTOR_ID_ALLIANCE;
            _actorIndex = 0;
        }
        else if (me->GetEntry() == NPC_HORDE_SPARING_PARTNER)
        {
            SetEquipmentSlots(false, EQUIPMENT_AXE, EQUIP_NO_CHANGE, EQUIP_NO_CHANGE);
            _path = PATH_HORDE_SPARING_PARTNER;
            _actorId = ACTOR_ID_HORDE;
            _actorIndex = 1;
        }
        me->SetImmuneToPC(true);
        _events.ScheduleEvent(EVENT_MOVE_TO_A_POSITION, 1s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (!me->IsAlive())
            return;

        me->CombatStop(true);
        EngagementOver();
        me->ResetPlayerDamageReq();
        _events.ScheduleEvent(EVENT_WALK_BACK, 1s);
    }

    void MovementInform(uint32 uiType, uint32 uiId) override
    {
        if (uiType != POINT_MOTION_TYPE)
            return;

        switch (uiId)
        {
            case POSITION_SPARPOINT_ADVERTISMENT:
                me->SetWalk(true);
                me->GetMotionMaster()->MovePoint(POSITION_SPARPOINT_READY, me->GetFirstCollisionPosition(2.0f, rand_norm() * static_cast<float>(2 * M_PI)));
                break;
            case POSITION_SPARPOINT_READY:
                if (Unit* owner = me->GetDemonCreator())
                    me->SetFacingToObject(owner);
                me->SetImmuneToPC(false);
                me->SetUninteractible(false);
                break;
            default:
                break;
        }
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 pathId) override
    {
        if (pathId != _path)
            return;

        if (Unit* owner = me->GetDemonCreator())
        {
            me->DespawnOrUnsummon();
            owner->CastSpell(owner, SPELL_UPDATE_PHASE_SHIFT);
            owner->CastSpell(owner, SPELL_COMBAT_TRAINING_COMPLETE);
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (me->GetHealth() <= damage)
        {
            damage = 0;
            me->SetHealth(1);
            DoStopAttack();
            me->SetImmuneToPC(true);
            me->SetUninteractible(true);
            _events.CancelEvent(EVENT_JUMP_BEHIND);

            if (Player* player = me->GetDemonCreatorPlayer())
            {
                me->SetFacingToObject(player);
                Talk(TALK_SPARING_COMPLETE, player);
                player->CastSpell(player, SPELL_COMBAT_TRAINING);
                player->KilledMonsterCredit(NPC_KILL_CREDIT);
            }
        }

        if (me->HealthBelowPctDamaged(65, damage) && !_jumped)
        {
            _jumped = true;
            DoCastVictim(SPELL_JUMP_LEFT, true);
            StartPrivateConversation(CONVERSATION_JUMP);
            _events.ScheduleEvent(EVENT_JUMP_BEHIND, 2s);
        }
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        StartPrivateConversation(CONVERSATION_AGGRO);
    }

    void DamageDealt(Unit* target, uint32& damage, DamageEffectType /*damageType*/) override
    {
        if (target->GetHealthPct() < 95)
            damage = 0;
    }

    void StartPrivateConversation(uint32 conversationId)
    {
        if (Unit* owner = me->GetDemonCreator())
        {
            Conversation* conversation = Conversation::CreateConversation(conversationId, owner, *owner, owner->GetGUID(), nullptr, false);
            conversation->AddActor(_actorId, _actorIndex, me->GetGUID());
            conversation->Start();
        }
    }

    Creature* GetRandomSparPoint()
    {
        std::list<Creature*> sparPoints;
        GetCreatureListWithEntryInGrid(sparPoints, me, NPC_SPAR_POINT_ADVERTISMENT, 25.0f);
        Trinity::Containers::RandomResize(sparPoints, 1);

        if (sparPoints.empty()) // should never happen
            return nullptr;

        return sparPoints.front();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_MOVE_TO_A_POSITION:
                {
                    if (Creature* sparPoint = GetRandomSparPoint())
                        me->GetMotionMaster()->MovePoint(POSITION_SPARPOINT_ADVERTISMENT, sparPoint->GetPosition());

                    _events.ScheduleEvent(EVENT_PREFIGHT_CONVERSATION, 1s);
                    break;
                }
                case EVENT_PREFIGHT_CONVERSATION:
                    StartPrivateConversation(CONVERSATION_PREFIGHT);
                    break;
                case EVENT_JUMP_BEHIND:
                    DoCastVictim(SPELL_JUMP_BEHIND, true);
                    break;
                case EVENT_WALK_BACK:
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MovePath(_path, false);
                    break;
                default:
                    break;
            }
        }

        if (!UpdateVictim())
            return;
    }
private:
    EventMap _events;
    bool _jumped;
    uint8 _actorIndex;
    uint32 _actorId;
    uint32 _path;
};

enum FirstMateStandYourGroundData
{
    QUEST_STAND_YOUR_GROUND_ALLIANCE    = 58209,
    QUEST_STAND_YOUR_GROUND_HORDE       = 59927,

    SPELL_SUMMON_COLE                   = 303064,
    SPELL_SUMMON_THROG                  = 325107,
};

// 160664 - Private Cole
// 166583 - Grunt Throg
struct npc_first_mate_stand_your_ground : public ScriptedAI
{
    npc_first_mate_stand_your_ground(Creature* creature) : ScriptedAI(creature) { }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_STAND_YOUR_GROUND_ALLIANCE)
        {
            player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
            player->CastSpell(player, SPELL_SUMMON_COLE);
        }
        else if (quest->GetQuestId() == QUEST_STAND_YOUR_GROUND_HORDE)
        {
            player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
            player->CastSpell(player, SPELL_SUMMON_THROG);
        }
    }
};

struct ActorData
{
    std::string_view StringId;
    Position ActorPosition;
};

static std::vector<ActorData> const ActorDataMap[2] =
{
    // TEAM_ALLIANCE
    {
        { "q58208_garrick",  { 35.5643f, -1.19837f, 12.1479f, 3.3272014f }    },
        { "q58208_richter",  { -1.84858f, -8.38776f, 5.10018f, 1.5184366f }   },
        { "q58208_keela",    { -15.3642f, 6.5793f, 5.5026f, 3.1415925f }      },
        { "q58208_bjorn",    { 12.8406f, -8.49553f, 4.98031f, 4.8520155f }    },
        { "q58208_austin",   { -4.48607f, 9.89729f, 5.07851f, 1.5184366f }    },
        { "q58208_cole",     { -13.3396f, 0.702157f, 5.57996f, 0.087266445f } },
    },
    // TEAM_HORDE
    {
        { "q59928_grimaxe",  { 25.5237f, 0.283005f, 26.5455f, 3.3526998f }   },
        { "q59928_throg",    { -10.8399f, 11.9039f, 8.88028f, 6.2308254f }   },
        { "q59928_mithdran", { -24.4763f, -4.48273f, 9.13471f, 0.62831855f } },
        { "q59928_lana",     { -5.1971f, -15.0268f, 8.992f, 4.712389f }      },
        { "q59928_bo",       { -22.1559f, 5.58041f, 9.09176f, 6.143559f }    },
        { "q59928_jinhake",  { -31.9464f, 7.5772f, 10.6408f, 6.0737457f }    },
    }
};

static std::unordered_map<Races, std::string_view> const ActorPetData =
{
    { RACE_HUMAN,             "q58208_wolf"         },
    { RACE_DWARF,             "q58208_bear"         },
    { RACE_NIGHTELF,          "q58208_tiger"        },
    { RACE_GNOME,             "q58208_bunny"        },
    { RACE_DRAENEI,           "q58208_moth"         },
    { RACE_WORGEN,            "q58208_dog"          },
    { RACE_PANDAREN_ALLIANCE, "q58208_turtle"       },
    { RACE_ORC,               "q59928_wolf"         },
    { RACE_UNDEAD_PLAYER,     "q59928_bat"          },
    { RACE_TAUREN,            "q59928_plainstrider" },
    { RACE_TROLL,             "q59928_raptor"       },
    { RACE_GOBLIN,            "q59928_scorpion"     },
    { RACE_BLOODELF,          "q59928_dragonhawk"   },
    { RACE_PANDAREN_HORDE,    "q59928_turtle"       }
};

enum BraceForImpactData
{
    QUEST_BRACE_FOR_IMPACT_ALLIANCE = 58208,
    QUEST_BRACE_FOR_IMPACT_HORDE    = 59928,
};

// 58208 - Brace For Impact
// 59928 - Brace For Impact
class quest_brace_for_impact : public QuestScript
{
public:
    quest_brace_for_impact() : QuestScript("quest_brace_for_impact") { }

    void OnQuestStatusChange(Player* player, Quest const* quest, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        if (newStatus != QUEST_STATUS_COMPLETE)
            return;

        TeamId team = TEAM_NEUTRAL;
        Position petSpawnPos;

        if (quest->GetQuestId() == QUEST_BRACE_FOR_IMPACT_ALLIANCE)
        {
            team = TEAM_ALLIANCE;
            petSpawnPos = { -1.4492f, 8.06887f,  5.10348f, 2.6005409f };
        }
        else if (quest->GetQuestId() == QUEST_BRACE_FOR_IMPACT_HORDE)
        {
            team = TEAM_HORDE;
            petSpawnPos = { -22.8374f, -3.08287f, 9.12613f, 3.857178f };
        }

        if (team == TEAM_NEUTRAL)
            return;

        SpawnActors(player, team, petSpawnPos);
        player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
    }

    void SpawnActors(Player* player, TeamId team, Position petSpawnPos)
    {
        for (ActorData const& actor : ActorDataMap[team])
            SpawnActor(player, FindCreatureIgnorePhase(player, actor.StringId, 50.0f), actor.ActorPosition);

        SpawnPet(player, petSpawnPos);
    }

    void SpawnPet(Player* player, Position const& position)
    {
        if (player->GetClass() != CLASS_HUNTER)
            return;

        if (std::string_view const* stringId = Trinity::Containers::MapGetValuePtr(ActorPetData, Races(player->GetRace())))
        {
            Creature* pet = FindCreatureIgnorePhase(player, *stringId, 25.0f);
            if (!pet)
                return;

            SpawnActor(player, pet, position);
        }
    }

    void SpawnActor(Player* player, Creature* creature, Position const& position)
    {
        TransportBase const* transport = player->GetDirectTransport();

        if (!transport || !creature)
            return;

        creature->SummonPersonalClone(transport->GetPositionWithOffset(position), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
    }
};

enum BraceForImpactCaptainData
{
    PATH_GARRICK_FROM_UPPER_DECK    = 10505890,
    PATH_GARRICK_TO_LOWER_DECK      = 10505891,
    PATH_GRIMAXE_FROM_UPPER_DECK    = 10501910,
    PATH_GRIMAXE_TO_LOWER_DECK      = 10501911,

    EVENT_SHIP_CAPTAIN2_SCRIPT1     = 1,
    EVENT_SHIP_CAPTAIN2_SCRIPT2,

    SAY_GET_TO_POSITIONS            = 1,
};

// 156280 - Captain Garrick
// 166827 - Warlord Breka Grimaxe
struct npc_ship_captain_brace_for_impact_private : public ScriptedAI
{
    npc_ship_captain_brace_for_impact_private(Creature* creature) : ScriptedAI(creature), _pathPreTalk(0), _pathPostTalk(0), _waitTime(0s){ }

    void JustAppeared() override
    {
        if (me->GetEntry() == NPC_CAPTAIN_GARRICK)
        {
            _pathPreTalk = PATH_GARRICK_FROM_UPPER_DECK;
            _pathPostTalk = PATH_GARRICK_TO_LOWER_DECK;
            _waitTime = 0s;
        }
        else if (me->GetEntry() == NPC_WARLORD_BREKA_GRIMAXE3)
        {
            _pathPreTalk = PATH_GRIMAXE_FROM_UPPER_DECK;
            _pathPostTalk = PATH_GRIMAXE_TO_LOWER_DECK;
            _waitTime = 1s;
        }

        me->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
        me->GetMotionMaster()->MovePath(_pathPreTalk, false);
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 pathId) override
    {
        if (pathId == _pathPreTalk)
            _events.ScheduleEvent(EVENT_SHIP_CAPTAIN2_SCRIPT1, _waitTime);
        else if (pathId == _pathPostTalk)
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SHIP_CAPTAIN2_SCRIPT1:
                    Talk(SAY_GET_TO_POSITIONS);
                    _events.ScheduleEvent(EVENT_SHIP_CAPTAIN2_SCRIPT2, 3s);
                    break;
                case EVENT_SHIP_CAPTAIN2_SCRIPT2:
                    me->GetMotionMaster()->MovePath(_pathPostTalk, false);
                    break;
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
    uint32 _pathPreTalk;
    uint32 _pathPostTalk;
    Seconds _waitTime;
};

enum BraceForImpactFirstMateData
{
    NPC_PRIVATE_COLE                = 160664,
    NPC_GRUNT_THROG                 = 166583,

    PATH_COLE_BRACE_FOR_IMPACT      = 10501461,
    PATH_THROG_BRACE_FOR_IMPACT     = 10501871,

    EVENT_FIRST_MATE_1              = 1,
    EVENT_FIRST_MATE_2,

    SAY_STORM = 0,
};

// 160664 - Private Cole
// 166583 - Grunt Throg
struct npc_first_mate_brace_for_impact_private : public ScriptedAI
{
    npc_first_mate_brace_for_impact_private(Creature* creature) : ScriptedAI(creature), _path(0) { }

    void JustAppeared() override
    {
        if (me->GetEntry() == NPC_PRIVATE_COLE)
            _path = PATH_COLE_BRACE_FOR_IMPACT;
        else if (me->GetEntry() == NPC_GRUNT_THROG)
            _path = PATH_THROG_BRACE_FOR_IMPACT;

        _events.ScheduleEvent(EVENT_FIRST_MATE_1, 3s);
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 pathId) override
    {
        if (_path && pathId == _path)
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FIRST_MATE_1:
                    Talk(SAY_STORM);
                    _events.ScheduleEvent(EVENT_FIRST_MATE_2, 4s);
                    break;
                case EVENT_FIRST_MATE_2:
                    me->GetMotionMaster()->MovePath(_path, false);
                    break;
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
    uint32 _path;
};

enum BraceForImpactCrewData
{
    NPC_QUARTERMASTER_RICHTER       = 157042,
    NPC_KEE_LA                      = 157043,
    NPC_BJORN_STOUTHANDS            = 157044,
    NPC_AUSTIN_HUXWORTH             = 157046,

    NPC_BO                          = 166585,
    NPC_MITHDRAN_DAWNTRACKER        = 166590,
    NPC_LANA_JORDAN                 = 166794,
    NPC_PROVISONER_JIN_HAKE         = 166799,

    PATH_RICHTER_BRACE_FOR_IMPACT   = 10501770,
    PATH_KEE_LA_BRACE_FOR_IMPACT    = 10501800,
    PATH_BJORN_BRACE_FOR_IMPACT     = 10501790,
    PATH_AUSTIN_BRACE_FOR_IMPACT    = 10501780,

    PATH_BO_BRACE_FOR_IMPACT        = 10502010,
    PATH_MITHDRAN_BRACE_FOR_IMPACT  = 10501990,
    PATH_LANA_BRACE_FOR_IMPACT      = 10501980,
    PATH_JIN_HAKE_BRACE_FOR_IMPACT  = 10502000,
};

// 157042 - Quartermaster Richter
// 157043 - Kee-La
// 157044 - Bjorn Stouthands
// 157046 - Austin Huxworth
// 166585 - Bo
// 166590 - Mithdran Dawntracker
// 166794 - Lana Jordan
// 166799 - Provisoner Jin'hake
struct npc_crew_ship_private : public ScriptedAI
{
    npc_crew_ship_private(Creature* creature) : ScriptedAI(creature), _path(0) { }

    uint32 GetPathID()
    {
        switch (me->GetEntry())
        {
            case NPC_QUARTERMASTER_RICHTER: return PATH_RICHTER_BRACE_FOR_IMPACT;
            case NPC_KEE_LA:                return PATH_KEE_LA_BRACE_FOR_IMPACT;
            case NPC_BJORN_STOUTHANDS:      return PATH_BJORN_BRACE_FOR_IMPACT;
            case NPC_AUSTIN_HUXWORTH:       return PATH_AUSTIN_BRACE_FOR_IMPACT;
            case NPC_BO:                    return PATH_BO_BRACE_FOR_IMPACT;
            case NPC_MITHDRAN_DAWNTRACKER:  return PATH_MITHDRAN_BRACE_FOR_IMPACT;
            case NPC_LANA_JORDAN:           return PATH_LANA_BRACE_FOR_IMPACT;
            case NPC_PROVISONER_JIN_HAKE:   return PATH_JIN_HAKE_BRACE_FOR_IMPACT;
            default:                        return 0;
        }
    }

    void JustAppeared() override
    {
        _path = GetPathID();
        _scheduler.Schedule(Seconds(7), [this](TaskContext const&)
        {
            me->GetMotionMaster()->MovePath(_path, false);
        });
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 pathId) override
    {
        if (_path && pathId == _path)
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    uint32 _path;
};

enum BraceForImpactPetData
{
    EVENT_PET_SHIP_RUN_TO_POSITION = 1,

    MAP_ALLIANCE_SHIP              = 2261,
    MAP_HORDE_SHIP                 = 2369,

    PATH_PET_ALLIANCE_SHIP         = 10501510,
    PATH_PET_HORDE_SHIP            = 10502020
};

// 167337 - Mechanical Bunny
// 167342 - Moth
// 167343 - Dragonhawk
// 167344 - Scorpion
// 167345 - Wolf
// 167346 - Wolf
// 167347 - Tiger
// 167348 - Turtle
// 167349 - Plainstrider
// 167350 - Raptor
// 167351 - Bat
// 167352 - Dog
// 167375 - Bear
struct npc_pet_ship_private : public ScriptedAI
{
    npc_pet_ship_private(Creature* creature) : ScriptedAI(creature), _path(0) { }

    void JustAppeared() override
    {
        if (!me->GetTransport())
            return;

        int32 transportMap = me->GetTransport()->GetMapIdForSpawning();
        if (transportMap == MAP_ALLIANCE_SHIP)
            _path = PATH_PET_ALLIANCE_SHIP;
        else if (transportMap == MAP_HORDE_SHIP)
            _path = PATH_PET_HORDE_SHIP;

        if (_path)
            _events.ScheduleEvent(EVENT_PET_SHIP_RUN_TO_POSITION, 8s);
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 /*pathId*/) override
    {
        me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_PET_SHIP_RUN_TO_POSITION)
                me->GetMotionMaster()->MovePath(_path, false);
        }
    }

private:
    EventMap _events;
    uint32 _path;
};

enum ExilesReachShipCrashData
{
    MOVIE_ALLIANCE_SHIP_CRASH       = 895,
    MOVIE_HORDE_SHIP_CRASH          = 931,

    SPELL_ALLIANCE_SHIP_CRASH       = 305446,
    SPELL_HORDE_SHIP_CRASH          = 325133,
    SPELL_BEGIN_TUTORIAL            = 295600,
};

class player_exiles_reach_ship_crash : public PlayerScript
{
public:
    player_exiles_reach_ship_crash() : PlayerScript("player_exiles_reach_ship_crash") { }

    void OnMovieComplete(Player* player, uint32 movieId) override
    {
        switch (movieId)
        {
            case MOVIE_ALLIANCE_SHIP_CRASH:
                player->CastSpell(player, SPELL_ALLIANCE_SHIP_CRASH, true);
                break;
            case MOVIE_HORDE_SHIP_CRASH:
                player->CastSpell(player, SPELL_HORDE_SHIP_CRASH, true);
                break;
            default:
                break;
        }
    }
};

class scene_alliance_and_horde_ship : public SceneScript
{
public:
    scene_alliance_and_horde_ship() : SceneScript("scene_alliance_and_horde_ship") { }

    void StartConvo(Player* player)
    {
        // This script is used to send conversation to Captian Garrick and Warlord Grimaxe on movement after entering ship
        player->CastSpell(player, SPELL_BEGIN_TUTORIAL, true);
    }

    void OnSceneComplete(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        StartConvo(player);
    }

    void OnSceneCancel(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        StartConvo(player);
    }
};

// ***************************************************************
// * Scripting in this section occurs after teleporting to beach *
// ***************************************************************

enum KnockedDownExilesReachData
{
    SPELL_KNOCKED_DOWN_STUN2 = 344889
};

// 305445 - Knocked Down!
class spell_knocked_down_exiles_reach_beach : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_KNOCKED_DOWN_STUN2 });
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(nullptr, SPELL_KNOCKED_DOWN_STUN2, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_knocked_down_exiles_reach_beach::OnRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

enum ExilesReachShipCrashBeachData
{
    SPELL_KNOCKED_DOWN              = 305445,
    SPELL_CRASHED_LANDED_ALLIANCE   = 305464,
    SPELL_CRASHED_LANDED_HORDE      = 325136
};

// Script scene for washed up on beach to cast spells Alliance and Horde
class scene_alliance_and_horde_crash : public SceneScript
{
public:
    scene_alliance_and_horde_crash() : SceneScript("scene_alliance_and_horde_crash") { }

    void OnSceneTriggerEvent(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/, std::string const& triggerName) override
    {
        if (triggerName == "Begin Knockdown Aura")
            player->CastSpell(player, SPELL_KNOCKED_DOWN, true);
    }

    void OnSceneComplete(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        player->CastSpell(player, player->GetTeam() == ALLIANCE ? SPELL_CRASHED_LANDED_ALLIANCE : SPELL_CRASHED_LANDED_HORDE, true);
    }
};

CreatureAI* CaptainGarrickAISelector(Creature* creature)
{
    if (creature->IsPrivateObject())
    {
        if (Player* privateObjectOwner = ObjectAccessor::GetPlayer(*creature, creature->GetPrivateObjectOwner()))
        {
            if ((privateObjectOwner->GetTeam() == ALLIANCE && privateObjectOwner->GetQuestStatus(QUEST_BRACE_FOR_IMPACT_ALLIANCE) == QUEST_STATUS_NONE))
                return new npc_ship_captain_warming_up_private(creature);
            else
                return new npc_ship_captain_brace_for_impact_private(creature);
        }
    }

    return new NullCreatureAI(creature);
}

enum SpellCrashLandedData
{
    NPC_CAPTAIN_GARRICK_BEACH       = 156626,
    NPC_WARLORD_BREKA_GRIMAXE_BEACH = 166782
};

// 305464 - Crash Landed
// 325136 - Crash Landed
template<uint32 StaticCaptainNPCId>
class spell_crash_landed_generic : public SpellScript
{
    void HandleEffect(SpellEffIndex /*effIndex*/)
    {
        Player* player = GetCaster()->ToPlayer();
        if (!player)
            return;

        if (Creature* creature = player->FindNearestCreature(StaticCaptainNPCId, 50.0f))
            creature->SummonPersonalClone(creature->GetPosition(), TempSummonType(TEMPSUMMON_MANUAL_DESPAWN), 0s, 0, 0, player);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_crash_landed_generic::HandleEffect, EFFECT_0, SPELL_EFFECT_SEND_EVENT);
    }
};

enum ExilesReachCaptainsBeachData
{
    CONVERSATION_QUEST_MURLOC_MANIA_ALLIANCE               = 12043,
    CONVERSATION_QUEST_MURLOC_MANIA_HORDE                  = 14432,

    EVENT_EMERGENCY_FIRST_AID_SCRIPT_SHEATH                = 1,
    EVENT_EMERGENCY_FIRST_AID_SCRIPT_BANDAGE,
    EVENT_EMERGENCY_FIRST_AID_SCRIPT_MOVE_SECOND_SURVIVOR,
    EVENT_EMERGENCY_FIRST_AID_SCRIPT_MOVE_HOME_BEACH,

    POINT_SECOND_SURVIVOR                                  = 0,
    POINT_BEACH_HOME                                       = 1,

    QUEST_MURLOC_MANIA_ALLIANCE                            = 55122,
    QUEST_EMERGENCY_FIRST_AID_ALLIANCE                     = 54951,
    QUEST_MURLOC_MANIA_HORDE                               = 59929,
    QUEST_EMERGENCY_FIRST_AID_HORDE                        = 59930,

    SPELL_BANDAGING                                        = 305584,

    TALK_ARRIVED_AT_BEACH                                  = 0
};

// 156626 - Captain Garrick
// 166782 - Warlord Breka Grimaxe
struct npc_captain_warlord_beach_arrive_private : public ScriptedAI
{
    npc_captain_warlord_beach_arrive_private(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summonerWO) override
    {
        Player* summoner = summonerWO->ToPlayer();
        if (!summoner)
            return;

        me->SetFacingToObject(summoner);
        Talk(TALK_ARRIVED_AT_BEACH, summoner);
        me->DespawnOrUnsummon(5s);
    }
};

// 156626 - Captain Garrick
// 166782 - Warlord Breka Grimaxe
// for Emergency first aid quest 54951
struct npc_captain_warlord_first_aid_private : public ScriptedAI
{
    npc_captain_warlord_first_aid_private(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
    }

    void IsSummonedBy(WorldObject* summonerWO) override
    {
        Player* summoner = summonerWO->ToPlayer();
        if (!summoner)
            return;

        _events.ScheduleEvent(EVENT_EMERGENCY_FIRST_AID_SCRIPT_SHEATH, 2s);
    }

    void MovementInform(uint32 uiType, uint32 uiId) override
    {
        if (uiType != POINT_MOTION_TYPE)
            return;

        switch (uiId)
        {
            case POINT_SECOND_SURVIVOR:
                if (Creature* mate = ObjectAccessor::GetCreature(*me, _quartermasterGUID))
                    me->CastSpell(mate, SPELL_BANDAGING);
                _events.ScheduleEvent(EVENT_EMERGENCY_FIRST_AID_SCRIPT_MOVE_HOME_BEACH, 6s);
                break;
            case POINT_BEACH_HOME:
                me->DespawnOrUnsummon();
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_EMERGENCY_FIRST_AID_SCRIPT_SHEATH:
                    me->SetSheath(SHEATH_STATE_UNARMED);
                    _events.ScheduleEvent(EVENT_EMERGENCY_FIRST_AID_SCRIPT_BANDAGE, 1s);
                    break;
                case EVENT_EMERGENCY_FIRST_AID_SCRIPT_BANDAGE:
                    if (Creature* mate = ObjectAccessor::GetCreature(*me, _firstMateGUID))
                        me->CastSpell(mate, SPELL_BANDAGING);
                    _events.ScheduleEvent(EVENT_EMERGENCY_FIRST_AID_SCRIPT_MOVE_SECOND_SURVIVOR, 5s);
                    break;
                case EVENT_EMERGENCY_FIRST_AID_SCRIPT_MOVE_SECOND_SURVIVOR:
                    me->GetMotionMaster()->MovePoint(POINT_SECOND_SURVIVOR, -414.15277f, -2605.2014f, 0.91079247f, false);
                    break;
                case EVENT_EMERGENCY_FIRST_AID_SCRIPT_MOVE_HOME_BEACH:
                    me->GetMotionMaster()->MovePoint(POINT_BEACH_HOME, -435.15277f, -2610.9915f, 0.649292f, false);
                    break;
                default:
                    break;
            }
        }
    }

public:
    void SetFirstMateGUID(ObjectGuid coleGUID)
    {
        _firstMateGUID = coleGUID;
    }

    void SetQuartermasterGUID(ObjectGuid richterGUID)
    {
        _quartermasterGUID = richterGUID;
    }

private:
    EventMap _events;
    ObjectGuid _firstMateGUID;
    ObjectGuid _quartermasterGUID;
};

// 156626 - Captain Garrick
struct npc_captain_garrick_beach : public ScriptedAI
{
    npc_captain_garrick_beach(Creature* creature) : ScriptedAI(creature) { }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        switch (quest->GetQuestId())
        {
            case QUEST_MURLOC_MANIA_ALLIANCE:
                Conversation::CreateConversation(CONVERSATION_QUEST_MURLOC_MANIA_ALLIANCE, player, *player, player->GetGUID(), nullptr);
                break;
            case QUEST_EMERGENCY_FIRST_AID_ALLIANCE:
            {
                Creature* cole = FindCreatureIgnorePhase(player, "private_cole_beach", 50.0f);
                Creature* richter = FindCreatureIgnorePhase(player, "quartermaster_richter_beach", 50.0f);
                if (!cole || !richter)
                    return;

                Creature* colePersonal = cole->SummonPersonalClone(cole->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
                Creature* richterPersonal = richter->SummonPersonalClone(richter->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
                Creature* mePersonal = me->SummonPersonalClone(me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
                if (!colePersonal || !richterPersonal || !mePersonal)
                    return;

                if (npc_captain_warlord_first_aid_private* personalAI = CAST_AI(npc_captain_warlord_first_aid_private, mePersonal->GetAI()))
                {
                    personalAI->SetFirstMateGUID(colePersonal->GetGUID());
                    personalAI->SetQuartermasterGUID(richterPersonal->GetGUID());
                }
                break;
            }
            default:
                break;
        }
    }
};

// 166782 - Warlord Breka Grimaxe
struct npc_warlord_grimaxe_beach : public ScriptedAI
{
    npc_warlord_grimaxe_beach(Creature* creature) : ScriptedAI(creature) { }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        switch (quest->GetQuestId())
        {
            case QUEST_MURLOC_MANIA_HORDE:
                Conversation::CreateConversation(CONVERSATION_QUEST_MURLOC_MANIA_HORDE, player, *player, player->GetGUID(), nullptr);
                break;
            case QUEST_EMERGENCY_FIRST_AID_HORDE:
            {
                Creature* throg = FindCreatureIgnorePhase(player, "grunt_throg_beach", 50.0f);
                Creature* jinhake = FindCreatureIgnorePhase(player, "jin_hake_beach", 50.0f);
                if (!throg || !jinhake)
                    return;

                Creature* throgPersonal = throg->SummonPersonalClone(throg->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
                Creature* jinhakePersonal = jinhake->SummonPersonalClone(jinhake->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
                Creature* mePersonal = me->SummonPersonalClone(me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
                if (!throgPersonal || !jinhakePersonal || !mePersonal)
                    return;

                if (npc_captain_warlord_first_aid_private* personalAI = CAST_AI(npc_captain_warlord_first_aid_private, mePersonal->AI()))
                {
                    personalAI->SetFirstMateGUID(throgPersonal->GetGUID());
                    personalAI->SetQuartermasterGUID(jinhakePersonal->GetGUID());
                }
                break;
            }
            default:
                break;
        }
    }
};

CreatureAI* CaptainGarrickBeachAISelector(Creature* creature)
{
    if (creature->IsPrivateObject())
    {
        if (Player* privateObjectOwner = ObjectAccessor::GetPlayer(*creature, creature->GetPrivateObjectOwner()))
        {
            if (privateObjectOwner->GetQuestStatus(QUEST_MURLOC_MANIA_ALLIANCE) == QUEST_STATUS_NONE)
                return new npc_captain_warlord_beach_arrive_private(creature);
            else
                return new npc_captain_warlord_first_aid_private(creature);
        }
    }
    return new npc_captain_garrick_beach(creature);
}

CreatureAI* WarlordGrimaxeBeachAISelector(Creature* creature)
{
    if (creature->IsPrivateObject())
    {
        if (Player* privateObjectOwner = ObjectAccessor::GetPlayer(*creature, creature->GetPrivateObjectOwner()))
        {
            if (privateObjectOwner->GetQuestStatus(QUEST_MURLOC_MANIA_HORDE) == QUEST_STATUS_NONE)
                return new npc_captain_warlord_beach_arrive_private(creature);
            else
                return new npc_captain_warlord_first_aid_private(creature);
        }
    }
    return new npc_warlord_grimaxe_beach(creature);
}

enum HealedByLeaderBeachData
{
    EVENT_SALUTE       = 1,
    EVENT_LEAVE_BEACH,

    NPC_COLE_BEACH     = 149917,
    NPC_RICHTER_BEACH  = 156622,
    NPC_THROG_BEACH    = 166784,
    NPC_JINHAKE_BEACH  = 166800,

    PATH_LONG_BEACH    = 10520070,
    PATH_SHORT_BEACH   = 10520080
};

// 149917 - Private Cole
// 156622 - Quartermaster Richter
// 166784 - Grunt Throg
// 166800 - Provisioner Jin'hake
// for Emergency first aid quest
template<uint32 PathId, uint32 WaitTime>
struct npc_survivors_healed_by_leader_beach_private : public ScriptedAI
{
    npc_survivors_healed_by_leader_beach_private(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetStandState(UNIT_STAND_STATE_SLEEP);
    }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_BANDAGING)
            return;

        _casterGUID = caster->GetGUID();
        me->SetStandState(UNIT_STAND_STATE_STAND);
        _events.ScheduleEvent(EVENT_SALUTE, 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SALUTE:
                    if (Creature* caster = ObjectAccessor::GetCreature(*me, _casterGUID))
                        me->SetFacingToObject(caster);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_SALUTE);
                    _events.ScheduleEvent(EVENT_LEAVE_BEACH, 2s);
                    break;
                case EVENT_LEAVE_BEACH:
                    me->GetMotionMaster()->MovePath(PathId, false);
                    me->DespawnOrUnsummon(Milliseconds(WaitTime));
                    break;
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
    ObjectGuid _casterGUID;
};

CreatureAI* HealedByLeaderAllianceAISelector(Creature* creature)
{
    if (creature->IsPrivateObject())
        return new npc_survivors_healed_by_leader_beach_private<PATH_LONG_BEACH, 16 * IN_MILLISECONDS>(creature);
    return new NullCreatureAI(creature);
}

CreatureAI* HealedByLeaderHordeAISelector(Creature* creature)
{
    if (creature->IsPrivateObject())
        return new npc_survivors_healed_by_leader_beach_private<PATH_SHORT_BEACH, 9 * IN_MILLISECONDS>(creature);
    return new NullCreatureAI(creature);
}

enum ExilesReachAllianceSurvivorsBeachData
{
    CONVERSATION_STOUTHANDS_BEACH         = 11685,
    CONVERSATION_HUXWORTH_BEACH           = 12128,
    CONVERSATION_KEE_LA_BEACH             = 12127,

    NPC_BJORN_STOUTHANDS_LAYING           = 156609,
    NPC_AUSTIN_HUXWORTH_LAYING            = 156610,
    NPC_KEE_LA_LAYING                     = 156612,
    NPC_KEE_LA_STANDING                   = 151088,
    NPC_BJORN_STOUTHANDS_STANDING         = 151089,
    NPC_AUSTIN_HUXWORTH_STANDING          = 154170,

    PATH_KEE_LA_STANDING                  = ((1052012 * 10) + 1) << 3,
    PATH_BJORN_STOUTHANDS_STANDING        = ((1052013 * 10) + 1) << 3,
    PATH_AUSTIN_HUXWORTH_STANDING         = ((1052014 * 10) + 1) << 3,

    SPELL_BANDAGING_QUEST                 = 297415
};

// 156609 - Bjorn Stouthands
// 156610 - Austin Huxworth
// 156612 - Kee-La
template<uint32 ConversationId>
struct npc_alliance_survivors_beach_laying : public ScriptedAI
{
    npc_alliance_survivors_beach_laying(Creature* creature) : ScriptedAI(creature) { }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_BANDAGING_QUEST)
            return;

        if (Player* player = caster->ToPlayer())
        {
            player->KilledMonsterCredit(me->GetEntry());
            Conversation::CreateConversation(ConversationId, player, *player, player->GetGUID(), nullptr);
            player->UpdateVisibilityForPlayer(); // Needed to make survivor stand instantly
        }
    }
};

enum ExilesReachHordeSurvivorsBeachData
{
    EVENT_SURVIVORS_HORDE_STAND_AND_TALK        = 1,
    EVENT_SURVIVORS_HORDE_MOVE_TO_GRIMAXE,

    EVENT_SURVIVORS_SALUTE                      = 1,
    EVENT_SURVIVORS_LEAVE_BEACH,

    NPC_BO_LAYING_LAYING                        = 166786,
    NPC_MITHDRAN_LAYING                         = 166791,
    NPC_LANA_JORDAN_LAYING                      = 166796,
    NPC_BO_STANDING                             = 166787,
    NPC_MITHDRAN_STANDING                       = 166792,
    NPC_LANA_JORDAN_STANDING                    = 166797,

    QUEST_FINDING_THE_LOST_EXPEDITION_HORDE     = 59931,
    QUEST_FINDING_THE_LOST_EXPEDITION_ALLIANCE  = 54952,

    PATH_BO_TO_GRIMAXE                          = 10520210,
    PATH_MITHDRAN_TO_GRIMAXE                    = 10520220,
    PATH_LANA_JORDAN_TO_GRIMAXE                 = 10520230,

    PATH_BO_LEAVE_BEACH                         = ((1052021 * 10) + 1) << 3,
    PATH_MITHDRAN_LEAVE_BEACH                   = ((1052022 * 10) + 1) << 3,
    PATH_LANA_JORDAN_LEAVE_BEACH                = ((1052023 * 10) + 1) << 3,

    TALK_HORDE_BEACH_THANK_PLAYER               = 0
};

// 166786 - Bo
struct npc_bo_beach_laying : public ScriptedAI
{
    npc_bo_beach_laying(Creature* creature) : ScriptedAI(creature) { }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_BANDAGING_QUEST)
            return;

        static const Position BoCloneSpawnPosition = { -448.731f, -2606.03f, 0.602435f, 6.17441f };

        if (Player* player = caster->ToPlayer())
        {
            player->KilledMonsterCredit(me->GetEntry());

            if (Creature* survivor = FindCreatureIgnorePhase(player, "bo_beach", 50.0f))
                survivor->SummonPersonalClone(BoCloneSpawnPosition, TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
        }
    }
};

// 166791 - Mithdran Dawntracker
struct npc_mithran_dawntracker_beach_laying : public ScriptedAI
{
    npc_mithran_dawntracker_beach_laying(Creature* creature) : ScriptedAI(creature) { }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_BANDAGING_QUEST)
            return;

        static constexpr Position MithranCloneSpawnPosition = { -428.576f, -2593.93f, 0.152832f, 4.849576f };

        if (Player* player = caster->ToPlayer())
        {
            player->KilledMonsterCredit(me->GetEntry());

            if (Creature* survivor = FindCreatureIgnorePhase(player, "mithran_beach", 50.0f))
                survivor->SummonPersonalClone(MithranCloneSpawnPosition, TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
        }
    }
};

// 166796 - Lana Jordan
struct npc_lana_jordan_beach_laying : public ScriptedAI
{
    npc_lana_jordan_beach_laying(Creature* creature) : ScriptedAI(creature) { }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_BANDAGING_QUEST)
            return;

        static constexpr Position LanaCloneSpawnPosition = { -420.656f, -2600.28f, 0.556646f, 4.046853f };

        if (Player* player = caster->ToPlayer())
        {
            player->KilledMonsterCredit(me->GetEntry());

            if (Creature* survivor = FindCreatureIgnorePhase(player, "lana_jordan_beach", 50.0f))
                survivor->SummonPersonalClone(LanaCloneSpawnPosition, TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
        }
    }
};

// 150228 - Murloc Spearhunter
// 150229 - Murloc Watershaper
struct npc_murloc_spearhunter_watershaper_higher_ground : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustEngagedWith(Unit* who) override
    {
        me->GetMotionMaster()->MoveJump(EVENT_JUMP, who->GetPosition(), 16.0f, 0.1f);
    }
};

// 166787 - Bo
// 166792 - Mithdran Dawntracker
// 166797 - Lana Jordan
template<uint32 PathId>
struct npc_horde_survivors_beach_q59930_private : public ScriptedAI
{
    npc_horde_survivors_beach_q59930_private(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetStandState(UNIT_STAND_STATE_SLEEP);
    }

    void JustAppeared() override
    {
        _events.ScheduleEvent(EVENT_SURVIVORS_HORDE_STAND_AND_TALK, 1s);
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 /*pathId*/) override
    {
        me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SURVIVORS_HORDE_STAND_AND_TALK:
                    Talk(TALK_HORDE_BEACH_THANK_PLAYER);
                    me->SetStandState(UNIT_STAND_STATE_STAND);
                    _events.ScheduleEvent(EVENT_SURVIVORS_HORDE_MOVE_TO_GRIMAXE, 6s);
                    break;
                case EVENT_SURVIVORS_HORDE_MOVE_TO_GRIMAXE:
                    me->GetMotionMaster()->MovePath(PathId, false);
                    break;
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
};

// 151088 - Kee La
// 151089 - Bjorn Stouthands
// 154170 - Austin Huxworth
// 166787 - Bo
// 166792 - Mithdran Dawntracker
// 166797 - Lana Jordan
template<uint32 PathId, uint32 WaitTime>
struct npc_survivors_beach_leave_private : public ScriptedAI
{
    npc_survivors_beach_leave_private(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        _events.ScheduleEvent(EVENT_SURVIVORS_SALUTE, 6s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SURVIVORS_SALUTE:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_SALUTE);
                    _events.ScheduleEvent(EVENT_SURVIVORS_LEAVE_BEACH, 2s);
                    break;
                case EVENT_SURVIVORS_LEAVE_BEACH:
                    me->GetMotionMaster()->MovePath(PathId, false);
                    me->DespawnOrUnsummon(Milliseconds(WaitTime));
                    break;
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
};

CreatureAI* BoBeachStandingAISelector(Creature* creature)
{
    if (creature->IsPrivateObject())
    {
        if (Player* privateObjectOwner = ObjectAccessor::GetPlayer(*creature, creature->GetPrivateObjectOwner()))
        {
            if ((privateObjectOwner->GetQuestStatus(QUEST_FINDING_THE_LOST_EXPEDITION_HORDE) == QUEST_STATUS_NONE))
                return new npc_horde_survivors_beach_q59930_private<PATH_BO_TO_GRIMAXE>(creature);
            else
                return new npc_survivors_beach_leave_private<PATH_BO_LEAVE_BEACH, 5 * IN_MILLISECONDS>(creature);
        }
    }

    return new NullCreatureAI(creature);
}

CreatureAI* MithdranBeachStandingAISelector(Creature* creature)
{
    if (creature->IsPrivateObject())
    {
        if (Player* privateObjectOwner = ObjectAccessor::GetPlayer(*creature, creature->GetPrivateObjectOwner()))
        {
            if ((privateObjectOwner->GetQuestStatus(QUEST_FINDING_THE_LOST_EXPEDITION_HORDE) == QUEST_STATUS_NONE))
                return new npc_horde_survivors_beach_q59930_private<PATH_MITHDRAN_TO_GRIMAXE>(creature);
            else
                return new npc_survivors_beach_leave_private<PATH_MITHDRAN_LEAVE_BEACH, 4 * IN_MILLISECONDS>(creature);
        }
    }

    return new NullCreatureAI(creature);
}

CreatureAI* LanaJordanBeachStandingAISelector(Creature* creature)
{
    if (creature->IsPrivateObject())
    {
        if (Player* privateObjectOwner = ObjectAccessor::GetPlayer(*creature, creature->GetPrivateObjectOwner()))
        {
            if ((privateObjectOwner->GetQuestStatus(QUEST_FINDING_THE_LOST_EXPEDITION_HORDE) == QUEST_STATUS_NONE))
                return new npc_horde_survivors_beach_q59930_private<PATH_LANA_JORDAN_TO_GRIMAXE>(creature);
            else
                return new npc_survivors_beach_leave_private<PATH_LANA_JORDAN_LEAVE_BEACH, 5 * IN_MILLISECONDS>(creature);
        }
    }

    return new NullCreatureAI(creature);
}

CreatureAI* KeeLaBeachStandingAISelector(Creature* creature)
{
    if (creature->IsPrivateObject())
        return new npc_survivors_beach_leave_private<PATH_KEE_LA_STANDING, 7 * IN_MILLISECONDS>(creature);
    return new NullCreatureAI(creature);
}

CreatureAI* BjornBeachStandingAISelector(Creature* creature)
{
    if (creature->IsPrivateObject())
        return new npc_survivors_beach_leave_private<PATH_BJORN_STOUTHANDS_STANDING, 4 * IN_MILLISECONDS>(creature);
    return new NullCreatureAI(creature);
}

CreatureAI* AustinBeachStandingAISelector(Creature* creature)
{
    if (creature->IsPrivateObject())
        return new npc_survivors_beach_leave_private<PATH_AUSTIN_HUXWORTH_STANDING, 5 * IN_MILLISECONDS>(creature);
    return new NullCreatureAI(creature);
}

enum LostExpeditionFollowerData
{
    ACTOR_ID_ALLIANCE_SURVIVOR                  = 69830,
    ACTOR_ID_HORDE_SURVIVOR                     = 76283,

    AREA_ABANDONED_CAMP                         = 10452,

    CONVERSATION_LINE_ESCORT_ALLIANCE_SURVIVOR  = 12044,
    CONVERSATION_LINE_ESCORT_HORDE_SURVIVOR     = 14437,
    CONVERSATION_LINE_ESCORT_SURVIVOR_CAMP      = 12058,

    EVENT_INITIAL_SPAWN_CHECK                   = 1,
    EVENT_FOLLOW_PLAYER,

    SPELL_GARRICK_PING                          = 313664,
    SPELL_SUMMON_ADMIRAL_GARRICK_GUARDIAN       = 297295,
    SPELL_SUMMON_WARLORD_GRIMAXE_GUARDIAN       = 325075,

    POINT_CAMP_POSITION                         = 0,
};

static constexpr Position GarrickAbandonedCampPosition = { -249.059006f, -2492.520020f, 18.0742f };
static constexpr Position GrimaxeAbandonedCampPosition = { -249.20117f, -2492.6191f, 17.964903f };

// 165359 - Captain Garrick
// This script is used by Captian Garrick Follower for Finding the Lost Expedition quest
struct npc_garrick_summoned_beach : public ScriptedAI
{
    npc_garrick_summoned_beach(Creature* creature) : ScriptedAI(creature), _reachedCamp(false) {}

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _events.ScheduleEvent(EVENT_INITIAL_SPAWN_CHECK, 1s);
    }

    void SpellHit(WorldObject* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_GARRICK_PING)
            return;

        if (_reachedCamp)
            return;

        _reachedCamp = true;

        if (Unit* owner = me->GetOwner())
        {
            Conversation* conversation = Conversation::CreateConversation(CONVERSATION_LINE_ESCORT_SURVIVOR_CAMP, owner, *owner, owner->GetGUID(), nullptr, false);
            conversation->AddActor(ACTOR_ID_ALLIANCE_SURVIVOR, 1, me->GetGUID());
            conversation->Start();

            me->GetMotionMaster()->Remove(FOLLOW_MOTION_TYPE);
            me->GetMotionMaster()->MovePoint(POINT_CAMP_POSITION, GarrickAbandonedCampPosition, false);
        }
    }

    void MovementInform(uint32 uiType, uint32 uiId) override
    {
        if (uiType != POINT_MOTION_TYPE || uiId != POINT_CAMP_POSITION)
            return;

        if (Unit* owner = me->GetOwner())
        {
            owner->CastSpell(owner, SPELL_UPDATE_PHASE_SHIFT);
            owner->RemoveAura(SPELL_SUMMON_ADMIRAL_GARRICK_GUARDIAN);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_INITIAL_SPAWN_CHECK:
                {
                    Unit* owner = me->GetOwner();
                    if (!owner)
                        break;

                    Creature* survivor = FindCreatureIgnorePhase(owner, "spawn_check");

                    if (!survivor)
                    {
                        if (owner->GetAreaId() != AREA_ABANDONED_CAMP)
                            owner->RemoveAura(SPELL_SUMMON_ADMIRAL_GARRICK_GUARDIAN);
                        else
                            _events.ScheduleEvent(EVENT_FOLLOW_PLAYER, 0s);
                    }
                    else
                    {
                        Conversation* conversation = Conversation::CreateConversation(CONVERSATION_LINE_ESCORT_ALLIANCE_SURVIVOR, owner, *owner, owner->GetGUID(), nullptr, false);
                        conversation->AddActor(ACTOR_ID_ALLIANCE_SURVIVOR, 1, me->GetGUID());
                        conversation->Start();

                        _events.ScheduleEvent(EVENT_FOLLOW_PLAYER, 2s);
                    }
                    break;
                }
                case EVENT_FOLLOW_PLAYER:
                    if (Unit* owner = me->GetOwner())
                        me->GetMotionMaster()->MoveFollow(owner, 0.0f, float(M_PI / 4.0f));
                    break;
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
    bool _reachedCamp;
};

// 166805 - Warlord Breka Grimaxe
// This script is used by Warlord Grimaxe Follower for Finding the Lost Expedition quest
struct npc_grimaxe_summoned_beach : public ScriptedAI
{
    npc_grimaxe_summoned_beach(Creature* creature) : ScriptedAI(creature), _reachedCamp(false) {}

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _reachedCamp = false;

        _events.ScheduleEvent(EVENT_INITIAL_SPAWN_CHECK, 1s);
    }

    void SpellHit(WorldObject* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_GARRICK_PING)
            return;

        if (_reachedCamp)
            return;

        if (Unit* owner = me->GetOwner())
        {
            if (Conversation* conversation = Conversation::CreateConversation(CONVERSATION_LINE_ESCORT_SURVIVOR_CAMP, owner, *owner, owner->GetGUID(), nullptr, false))
            {
                conversation->AddActor(ACTOR_ID_HORDE_SURVIVOR, 3, me->GetGUID());
                conversation->Start();
            }
            me->GetMotionMaster()->Remove(FOLLOW_MOTION_TYPE);
            me->GetMotionMaster()->MovePoint(POINT_CAMP_POSITION, GrimaxeAbandonedCampPosition, false);
        }
    }

    void MovementInform(uint32 uiType, uint32 uiId) override
    {
        if (uiType != POINT_MOTION_TYPE || uiId != POINT_CAMP_POSITION)
            return;

        if (Unit* owner = me->GetOwner())
        {
            owner->CastSpell(owner, SPELL_UPDATE_PHASE_SHIFT);
            owner->RemoveAura(SPELL_SUMMON_WARLORD_GRIMAXE_GUARDIAN);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_INITIAL_SPAWN_CHECK:
                {
                    Unit* owner = me->GetOwner();
                    if (!owner)
                        break;

                    Creature* survivor = FindCreatureIgnorePhase(owner, "spawn_check");

                    if (!survivor)
                    {
                        if (owner->GetAreaId() != AREA_ABANDONED_CAMP)
                            owner->RemoveAura(SPELL_SUMMON_WARLORD_GRIMAXE_GUARDIAN);
                        else
                            _events.ScheduleEvent(EVENT_FOLLOW_PLAYER, 0s);
                    }
                    else
                    {
                        if (Conversation* conversation = Conversation::CreateConversation(CONVERSATION_LINE_ESCORT_HORDE_SURVIVOR, owner, *owner, owner->GetGUID(), nullptr, false))
                        {
                            conversation->AddActor(ACTOR_ID_HORDE_SURVIVOR, 2, me->GetGUID());
                            conversation->Start();
                        }
                        _events.ScheduleEvent(EVENT_FOLLOW_PLAYER, 2s);
                    }
                    break;
                }
                case EVENT_FOLLOW_PLAYER:
                    if (Unit* owner = me->GetOwner())
                        me->GetMotionMaster()->MoveFollow(owner, 0.0f, float(M_PI / 4.0f));
                    break;
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
    bool _reachedCamp;
};

// 54952 - Finding the Lost Expedition
// 59931 - Finding the Lost Expedition
class quest_finding_the_lost_expedition : public QuestScript
{
public:
    quest_finding_the_lost_expedition(char const* script) : QuestScript(script) { }

    void HandleQuestStatusChange(Player* player, QuestStatus newStatus, uint32 summonSpellId, std::string_view survivor1StringId, std::string_view survivor2StringId, std::string_view survivor3StringId)
    {
        switch (newStatus)
        {
            case QUEST_STATUS_INCOMPLETE:
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                player->CastSpell(player, summonSpellId);

                if (Creature* survivor1 = FindCreatureIgnorePhase(player, survivor1StringId, 25.0f))
                {
                    Creature* survivor1Personal = survivor1->SummonPersonalClone(survivor1->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
                    survivor1Personal->SetScriptStringId("spawn_check");
                }
                if (Creature* survivor2 = FindCreatureIgnorePhase(player, survivor2StringId, 25.0f))
                    survivor2->SummonPersonalClone(survivor2->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
                if (Creature* survivor3 = FindCreatureIgnorePhase(player, survivor3StringId, 25.0f))
                    survivor3->SummonPersonalClone(survivor3->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);

                break;
            case QUEST_STATUS_NONE:
                player->RemoveAura(summonSpellId);
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                break;
            default:
                break;
        }
    }
};

// 54952 - Finding the Lost Expedition
class quest_finding_the_lost_expedition_alliance : public quest_finding_the_lost_expedition
{
public:
    quest_finding_the_lost_expedition_alliance() : quest_finding_the_lost_expedition("quest_finding_the_lost_expedition_alliance") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        HandleQuestStatusChange(player, newStatus,
            SPELL_SUMMON_ADMIRAL_GARRICK_GUARDIAN,
            "kee_la_beach",
            "bjorn_stouthands_beach",
            "austin_huxworth_beach");
    }
};

// 59931 - Finding the Lost Expedition
class quest_finding_the_lost_expedition_horde : public quest_finding_the_lost_expedition
{
public:
    quest_finding_the_lost_expedition_horde() : quest_finding_the_lost_expedition("quest_finding_the_lost_expedition_horde") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        HandleQuestStatusChange(player, newStatus,
            SPELL_SUMMON_WARLORD_GRIMAXE_GUARDIAN,
            "bo_beach",
            "mithran_beach",
            "lana_jordan_beach");
    }
};

// 305596 - Summon Admiral Garrick Guardian
// 325076 - Summon Warlord Grimaxe
class spell_summon_survivor_beach : public SpellScript
{
    // @TODO: drop after TARGET_UNK_142 impl

    void SelectTarget(WorldObject*& target)
    {
        Player* caster = GetCaster()->ToPlayer();
        if (!caster)
            return;

        Creature* survivor = FindCreatureIgnorePhase(caster, caster->GetTeam() == ALLIANCE ? "q54952_garrick" : "q59931_grimaxe", 5.0f);
        if (!survivor)
            return;

        target = survivor;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_summon_survivor_beach::SelectTarget, EFFECT_0, TARGET_DEST_NEARBY_ENTRY_OR_DB);
    }
};

// ******************************************************************
// * Scripting in this section occurs after reaching Abandoned Camp *
// ******************************************************************

enum CaptainGarrickAbandonedCampData
{
    CONVERSATION_QUEST_COOKING_MEAT_COMPLETE_ALLIANCE   = 12863,

    QUEST_COOKING_MEAT_ALLIANCE                         = 55174
};

enum WarlordGrimaxeAbandonedCampData
{
    CONVERSATION_QUEST_COOKING_MEAT_COMPLETE_HORDE      = 14611,

    QUEST_COOKING_MEAT_HORDE                            = 59932
};

enum CookingMeatQuestData
{
    ANIMATION_KIT_INJURED = 14432
};

static constexpr Position InjuredNpcPositionAbandonedCamp = { -245.40973f, -2492.0886f, 18.404648f, 2.4754f };

// 55174 - Cooking Meat
// 59932 - Cooking Meat
class quest_cooking_meat : public QuestScript
{
public:
    quest_cooking_meat(char const* script) : QuestScript(script) { }

    void HandleQuestStatusChange(Player* player, QuestStatus newStatus, uint32 completeConversationId, std::string_view injuredStringId)
    {
        switch (newStatus)
        {
            case QUEST_STATUS_COMPLETE:
            {
                Conversation::CreateConversation(completeConversationId, player, *player, player->GetGUID());
                break;
            }
            case QUEST_STATUS_REWARDED:
            {
                Creature* injured = FindCreatureIgnorePhase(player, injuredStringId);
                if (!injured)
                    break;

                Creature* injuredTemp = injured->SummonPersonalClone(InjuredNpcPositionAbandonedCamp, TEMPSUMMON_TIMED_DESPAWN, 2s, 0, 0, player);
                injuredTemp->SetAIAnimKitId(ANIMATION_KIT_INJURED);
                break;
            }
            default:
                break;
        }
    }
};

// 55174 - Cooking Meat
class quest_cooking_meat_alliance : public quest_cooking_meat
{
public:
    quest_cooking_meat_alliance() : quest_cooking_meat("quest_cooking_meat_alliance") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        HandleQuestStatusChange(player, newStatus,
            CONVERSATION_QUEST_COOKING_MEAT_COMPLETE_ALLIANCE,
            "alaria_standing_abandoned_camp");
    }
};

// 59932 - Cooking Meat
class quest_cooking_meat_horde : public quest_cooking_meat
{
public:
    quest_cooking_meat_horde() : quest_cooking_meat("quest_cooking_meat_horde") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        HandleQuestStatusChange(player, newStatus,
            CONVERSATION_QUEST_COOKING_MEAT_COMPLETE_HORDE,
            "wonza_standing_abandoned_camp");
    }
};

struct areatrigger_find_the_lost_expedition : AreaTriggerAI
{
    areatrigger_find_the_lost_expedition(AreaTrigger* areatrigger) : AreaTriggerAI(areatrigger) { }

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player)
            return;

        if (player->GetQuestStatus(QUEST_FINDING_THE_LOST_EXPEDITION_ALLIANCE) == QUEST_STATUS_COMPLETE || player->GetQuestStatus(QUEST_FINDING_THE_LOST_EXPEDITION_HORDE) == QUEST_STATUS_INCOMPLETE)
            player->CastSpell(player, SPELL_GARRICK_PING);
    }
};

struct areatrigger_find_the_lost_expedition_follower : AreaTriggerAI
{
    areatrigger_find_the_lost_expedition_follower(AreaTrigger* areatrigger) : AreaTriggerAI(areatrigger) { }

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player)
            return;

        if (player->GetTeam() == ALLIANCE)
        {
            if (player->GetQuestStatus(QUEST_FINDING_THE_LOST_EXPEDITION_ALLIANCE) != QUEST_STATUS_INCOMPLETE)
                return;

            if (player->HasAura(SPELL_SUMMON_ADMIRAL_GARRICK_GUARDIAN))
                return;

            player->CastSpell(player, SPELL_SUMMON_ADMIRAL_GARRICK_GUARDIAN);
        }
        else
        {
            if (player->GetQuestStatus(QUEST_FINDING_THE_LOST_EXPEDITION_HORDE) != QUEST_STATUS_INCOMPLETE)
                return;

            if (player->HasAura(SPELL_SUMMON_WARLORD_GRIMAXE_GUARDIAN))
                return;

            player->CastSpell(player, SPELL_SUMMON_WARLORD_GRIMAXE_GUARDIAN);
        }
    }
};

enum EnhancedCombatTacticsData
{
    SPELL_SUMMON_CAPTAIN_GARRICK_COMBAT = 320211,
    SPELL_SUMMON_WARLORD_GRIMAXE_COMBAT = 325180
};

// 59254 - Enhanced Combat Tactics (Alliance)
// 59339 - Enhanced Combat Tactics (Alliance Monk)
// 59933 - Enhanced Combat Tactics (Horde)
// 59934 - Enhanced Combat Tactics (Horde Monk)
class quest_enhanced_combat_tactics : public QuestScript
{
public:
    quest_enhanced_combat_tactics() : QuestScript("quest_enhanced_combat_tactics") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        switch (newStatus)
        {
            case QUEST_STATUS_INCOMPLETE:
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                player->CastSpell(player, player->GetTeam() == ALLIANCE ? SPELL_SUMMON_CAPTAIN_GARRICK_COMBAT : SPELL_SUMMON_WARLORD_GRIMAXE_COMBAT);
                break;
            case QUEST_STATUS_NONE:
                player->RemoveAura(player->GetTeam() == ALLIANCE ? SPELL_SUMMON_CAPTAIN_GARRICK_COMBAT : SPELL_SUMMON_WARLORD_GRIMAXE_COMBAT);
                player->UpdateObjectVisibility();
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                break;
            default:
                break;
        }
    }
};

// 320175 - Summon Garrick - Combat Training (DNT)
// 325181 - Summon Grimaxe - Combat Training (DNT)
class spell_summon_combat_trainer : public SpellScript
{
    // @TODO: drop after TARGET_UNK_142 impl

    void SelectTarget(WorldObject*& target)
    {
        Player* caster = GetCaster()->ToPlayer();
        if (!caster)
            return;

        Creature* partner = FindCreatureIgnorePhase(caster, caster->GetTeam() == ALLIANCE ? "garrick_camp" : "grimaxe_camp", 10.0f);
        if (!partner)
            return;

        target = partner;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_summon_combat_trainer::SelectTarget, EFFECT_0, TARGET_DEST_NEARBY_ENTRY_OR_DB);
    }
};

enum EnhancedCombatTrainerData
{
    ACTOR_ID_ALLIANCE_ENHANCED_TRAINING                 = 74771,
    ACTOR_ID_HORDE_ENHANCED_TRAINING                    = 76285,

    CHARGE_CATEGORY_CHARGE_SPELL                        = 1386,

    CONVERSATION_PREFIGHT_WALK_ENHANCED                 = 13710,
    CONVERSATION_USE_SPELLS_AT_RANGE                    = 13630,
    CONVERSATION_READY_COMBAT                           = 14440,
    // Warrior
    CONVERSATION_READY_COMBAT_WARRIOR                   = 14441,
    CONVERSATION_CHARGE_ZERO_RES_ENHANCED               = 14444,
    CONVERSATION_SLAM_ENHANCED                          = 14447,
    CONVERSATION_CHARGE_ONE_RES_ENHANCED                = 14448,
    CONVERSATION_CHARGE_FINAL_ENHANCED                  = 14449,
    CONVERSATION_CHARGE_KICKBACK                        = 13611,
    // Paladin
    CONVERSATION_HOLY_POWER_ONE_PALADIN                 = 14452,
    CONVERSATION_CRUSADER_STRIKE_ONE_PALADIN            = 14453,
    CONVERSATION_CRUSADER_STRIKE_TWO_PALADIN            = 14454,
    CONVERSATION_SHIELD_SLAM_ONE_PALADIN                = 14455,
    CONVERSATION_HOLY_POWER_TWO_PALADIN                 = 14456,
    CONVERSATION_SHIELD_SLAM_TWO_PALADIN                = 14457,
    CONVERSATION_CRUSADER_STRIKE_THREE_PALADIN          = 14458,
    CONVERSATION_HOLY_POWER_THREE_PALADIN               = 14459,
    // Rogue
    CONVERSATION_SINISTER_STRIKE_ONE_ROGUE              = 14486,
    CONVERSATION_REGULAR_ATTACKS_ROGUE                  = 14487,
    CONVERSATION_THREE_COMBO_POINTS_ROGUE               = 14488,
    CONVERSATION_THREE_COMBO_EVISCERATE_ROGUE           = 14489,
    CONVERSATION_SINISTER_STRIKE_TWO_ROGUE              = 14490,
    CONVERSATION_FOUR_COMBO_POINTS_ROGUE                = 14491,
    CONVERSATION_FOUR_COMBO_EVISCERATE_ROGUE            = 14492,
    CONVERSATION_SINISTER_STRIKE_THREE_ROGUE            = 14493,
    CONVERSATION_FIVE_COMBO_POINTS_ROGUE                = 14494,
    CONVERSATION_FAILED_EVISCERATE_ROGUE                = 14495,
    // Priest
    CONVERSATION_SHADOW_WORD_PAIN_QUEST_CREDIT_PRIEST   = 13892,
    CONVERSATION_SMITE_PRE_COMBAT_PRIEST                = 14460,
    CONVERSATION_SHADOW_WORD_PAIN_PRE_COMBAT_PRIEST     = 14461,
    CONVERSATION_SHADOW_WORD_PAIN_TOO_SOON_PRIEST       = 14462,
    CONVERSATION_SHADOW_WORD_PAIN_FADING_PRIEST         = 14463,
    // Shaman
    CONVERSATION_LIGHTNINGBOLT_FIRST_SHAMAN             = 13631,
    CONVERSATION_PRIMAL_STRIKE_FIRST_SHAMAN             = 13632,
    CONVERSATION_PRIMAL_STRIKE_QUEST_CREDIT_SHAMAN      = 13633,
    CONVERSATION_LIGHTNINGBOLT_RANGE_SHAMAN             = 14475,
    // Mage
    CONVERSATION_FROSTBOLT_MAGE                         = 13634,
    CONVERSATION_FIRE_BLAST_QUEST_CREDIT_MAGE           = 13635,
    CONVERSATION_FROSTBOLT_CLOSE_MAGE                   = 14476,
    CONVERSATION_FIRE_BLAST_MAGE_NO_CREDIT              = 14477,
    // Warlock
    CONVERSATION_CORRUPTION_QUEST_CREDIT_WARLOCK        = 13895,
    CONVERSATION_SHADOW_BOLT_PRE_COMBAT_WARLOCK         = 14465,
    CONVERSATION_CORRUPTION_CAST_PRE_COMBAT_WARLOCK     = 14466,
    CONVERSATION_CORRUPTION_CAST_TOO_SOON_WARLOCK       = 14467,
    CONVERSATION_CORRUPTION_IS_FADING_WARLOCK           = 14468,
    // Druid
    CONVERSATION_MOONFIRE_QUEST_CREDIT_DRUID            = 13893,
    CONVERSATION_WRATH_PRE_COMBAT_DRUID                 = 14471,
    CONVERSATION_MOONFIRE_CAST_PRE_COMBAT_DRUID         = 14472,
    CONVERSATION_MOONFIRE_CAST_TOO_SOON_DRUID           = 14473,
    CONVERSATION_MOONFIRE_WEARING_OFF_DRUID             = 14474,

    // All classes
    EVENT_COMBAT_TRAINING_WALK_AND_TALK                 = 1,
    EVENT_COMBAT_TRAINING_FACE_PLAYER,
    EVENT_COMBAT_RUN_BACK,
    EVENT_COMBAT_TRAINING_END,
    EVENT_COMBAT_CHECK_PLAYER,
    // Rogue
    EVENT_COMBAT_TRAINING_SINISTER_CHECK_ROGUE,
    // Priest, Warlock, Druid
    EVENT_COMBAT_TRAINING_SPELL_FADING,
    // Shaman
    EVENT_COMBAT_TRAINING_RESET_SHAMAN,
    EVENT_COMBAT_TRAINING_AGGRO_CHECK_SHAMAN,
    // Mage
    EVENT_COMBAT_TRAINING_RESET_MAGE,
    EVENT_COMBAT_TRAINING_AGGRO_CHECK_MAGE,

    NPC_ALLIANCE_SPARRING_PARTNER_ENHANCED              = 164577,
    NPC_ALLIANCE_SPARRING_PARTNER_ENHANCED2             = 164775,
    //NPC_HORDE_SPARING_PARTNER_ENHANCED                  = 166916,
    NPC_INVISBUNNY_CAMP                                 = 167761,

    PATH_COMBAT_TRAINER_HOME                            = 10512100,

    POINT_WALK_POINT_ENHANCED_TRAINING                  = 1,
    POINT_RUN_POINT_ENHANCED_TRAINING                   = 2,
    POINT_TRAINING_POINT_ENHANCED_TRAINING              = 3,

    QUEST_ENHANCED_COMBAT_TACTICS_ALLIANCE              = 59254,
    QUEST_ENHANCED_COMBAT_TACTICS_ALLIANCE_MONK         = 59339,
    QUEST_ENHANCED_COMBAT_TACTICS_HORDE                 = 59933,
    QUEST_ENHANCED_COMBAT_TACTICS_HORDE_MONK            = 59934,

    QUEST_OBJECTIVE_HORDE_ABILITIES_PROVEN              = 397255,
    QUEST_OBJECTIVE_HORDE_TIGER_PALM                    = 397258,
    QUEST_OBJECTIVE_HORDE_BLACKOUT_KICK                 = 397259,
    QUEST_OBJECTIVE_ALLIANCE_ABILITIES_PROVEN           = 396220,
    QUEST_OBJECTIVE_ALLIANCE_TIGER_PALM                 = 396353,
    QUEST_OBJECTIVE_ALLIANCE_BLACKOUT_KICK              = 396354,

    SPELL_DRINK_HEALING_POTION                          = 320229,
    SPELL_KNOCKBACK                                     = 320735,
    SPELL_CHARGE_KNOCKBACK_DRUID                        = 320767,
    SPELL_CHARGE                                        = 100,
    SPELL_SLAM                                          = 1464,
    SPELL_CHARGE_KNOCKBACK_WARRIOR                      = 320583,
    SPELL_SHIELD_OF_THE_RIGHTEOUS                       = 53600,
    SPELL_CRUSADER_STRIKE                               = 35395,
    SPELL_SINISTER_STRIKE                               = 1752,
    SPELL_EVISCERATE                                    = 196819,
    SPELL_SMITE                                         = 585,
    SPELL_SHADOW_WORD_PAIN                              = 589,
    SPELL_CHARGE_KNOCKBACK                              = 320605,
    SPELL_PRIMAL_STRIKE                                 = 73899,
    SPELL_LIGHTNING_BOLT                                = 188196,
    SPELL_FIRE_BLAST                                    = 319836,
    SPELL_FROSTBOLT                                     = 116,
    SPELL_CORRUPTION                                    = 172,
    SPELL_SHADOWBOLT                                    = 686,
    SPELL_MOONFIRE                                      = 164812,
    SPELL_WRATH                                         = 5176,
    SPELL_TIGER_PALM                                    = 100780,
    SPELL_BLACKOUT_KICK                                 = 100784,
    SPELL_RANGED_ROOT_DNT                               = 320608,
    SPELL_AGGRO_RADIUS_CHECK_DNT_WARRIOR                = 320741,
    SPELL_AGGRO_RADIUS_CHECK_DNT_PRIEST                 = 320649,
    SPELL_AGGRO_RADIUS_CHECK_DNT_SHAMAN                 = 320705,
    SPELL_AGGRO_RADIUS_CHECK_DNT_WARRIOR_MAGE           = 320741,
    SPELL_AGGRO_RADIUS_CHECK_DNT_WARLOCK                = 320606,
    SPELL_AGGRO_RADIUS_CHECK_DNT_DRUID                  = 320766
};

static constexpr Position EnhancedTrainingWalkPosition = { -250.60243f, -2485.2517f, 17.787413f };
static constexpr Position EnhancedTrainingRunPosition = { -231.5225f, -2480.5276f, 19.019197f };

// 164577 - Alliance Sparring Partner
// 166916 - Horde Sparring Partner
struct npc_sparring_partner_combat_training : public ScriptedAI
{
    npc_sparring_partner_combat_training(Creature* creature) : ScriptedAI(creature), _questID(0), _summonSpellAuraID(0) { }

    virtual void OnReadyPointReached() { }

    virtual void HandleClassEvent(uint32 /*eventId*/) { }

    void JustAppeared() override
    {
        _events.ScheduleEvent(EVENT_COMBAT_TRAINING_WALK_AND_TALK, 2s);
    }

    void IsSummonedBy(WorldObject* summonerWO) override
    {
        Player* player = summonerWO->GetAffectingPlayer();
        if (!player)
            return;

        if (player->GetTeam() == ALLIANCE)
        {
            _summonSpellAuraID = SPELL_SUMMON_CAPTAIN_GARRICK_COMBAT;

            if (player->GetClass() == CLASS_MONK)
                _questID = QUEST_ENHANCED_COMBAT_TACTICS_ALLIANCE_MONK;
            else
                _questID = QUEST_ENHANCED_COMBAT_TACTICS_ALLIANCE;
        }
        else
        {
            _summonSpellAuraID = SPELL_SUMMON_WARLORD_GRIMAXE_COMBAT;

            if (player->GetClass() == CLASS_MONK)
                _questID = QUEST_ENHANCED_COMBAT_TACTICS_HORDE_MONK;
            else
                _questID = QUEST_ENHANCED_COMBAT_TACTICS_HORDE;
        }
    }

    uint8 GetQuestCredits()
    {
        Player* player = me->GetDemonCreatorPlayer();
        if (!player)
            return 0;

        uint32 objectiveId = 0;
        switch (_questID)
        {
            case QUEST_ENHANCED_COMBAT_TACTICS_ALLIANCE:
                objectiveId = QUEST_OBJECTIVE_ALLIANCE_ABILITIES_PROVEN;
                break;
            case QUEST_ENHANCED_COMBAT_TACTICS_HORDE:
                objectiveId = QUEST_OBJECTIVE_HORDE_ABILITIES_PROVEN;
                break;
            default:
                break;
        }

        return player->GetQuestObjectiveData(_questID, objectiveId);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (!me->IsAlive())
            return;

        me->CombatStop(true);
        EngagementOver();
        me->ResetPlayerDamageReq();
    }

    void MovementInform(uint32 uiType, uint32 uiId) override
    {
        if (uiType != POINT_MOTION_TYPE)
            return;

        switch (uiId)
        {
            case POINT_WALK_POINT_ENHANCED_TRAINING:
                me->SetWalk(false);
                me->GetMotionMaster()->MovePoint(POINT_RUN_POINT_ENHANCED_TRAINING, EnhancedTrainingRunPosition);
                break;
            case POINT_RUN_POINT_ENHANCED_TRAINING:
            {
                std::list<Creature*> sparpoints;
                GetCreatureListWithEntryInGrid(sparpoints, me, NPC_INVISBUNNY_CAMP, 100.0f);
                Trinity::Containers::RandomResize(sparpoints, 1);

                for (Creature* creature : sparpoints)
                    me->GetMotionMaster()->MovePoint(POINT_TRAINING_POINT_ENHANCED_TRAINING, creature->GetPosition());
                break;
            }
            case POINT_TRAINING_POINT_ENHANCED_TRAINING:
            {
                Unit* owner = me->GetDemonCreator();
                if (!owner)
                    break;

                me->SetFacingToObject(owner);
                me->SetImmuneToPC(false);
                me->SetUninteractible(false);
                _events.ScheduleEvent(EVENT_COMBAT_CHECK_PLAYER, 1s);

                OnReadyPointReached();
                break;
            }
            default:
                break;
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        damage = me->GetHealth() - 1;

        if (me->HealthBelowPctDamaged(20, damage))
            me->CastSpell(me, SPELL_DRINK_HEALING_POTION);
    }

    void DamageDealt(Unit* target, uint32& damage, DamageEffectType /*damageType*/) override
    {
        if (target->GetHealthPct() < 91)
            damage = 0;
    }

    void StartConversationWithPlayer(uint32 conversationId)
    {
        if (Player* player = me->GetDemonCreatorPlayer())
        {
            Conversation* conversation = Conversation::CreateConversation(conversationId, player, *player, player->GetGUID(), nullptr, false);
            if (!conversation)
                return;

            conversation->AddActor(ACTOR_ID_ALLIANCE_ENHANCED_TRAINING, 0, player->GetTeam() == ALLIANCE ? me->GetGUID() : ObjectGuid::Empty);
            conversation->AddActor(ACTOR_ID_HORDE_ENHANCED_TRAINING, 1, player->GetTeam() == HORDE ? me->GetGUID() : ObjectGuid::Empty);
            conversation->Start();
        }
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 pathId) override
    {
        // Used to check if reached home
        if (pathId == PATH_COMBAT_TRAINER_HOME)
        {
            if (Unit* owner = me->GetDemonCreator())
            {
                owner->CastSpell(owner, SPELL_UPDATE_PHASE_SHIFT);
                owner->RemoveAura(_summonSpellAuraID);
            }
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_COMBAT_TRAINING_WALK_AND_TALK:
                    // Used by all classes
                    me->SetWalk(true);
                    me->GetMotionMaster()->MovePoint(POINT_WALK_POINT_ENHANCED_TRAINING, EnhancedTrainingWalkPosition);
                    StartConversationWithPlayer(CONVERSATION_PREFIGHT_WALK_ENHANCED);
                    break;
                case EVENT_COMBAT_TRAINING_FACE_PLAYER:
                {
                    // Used by all classes
                    if (Unit* owner = me->GetDemonCreator())
                        me->SetFacingToObject(owner);

                    me->SetImmuneToPC(false);
                    me->SetUninteractible(false);
                    break;
                }
                case EVENT_COMBAT_TRAINING_END:
                    // Used by all classes
                    me->SetImmuneToPC(true);
                    me->SetUninteractible(true);
                    me->RemoveAllAuras();
                    if (Unit* owner = me->GetDemonCreator())
                    {
                        me->SetFacingToObject(owner);
                        StartConversationWithPlayer(CONVERSATION_CHARGE_FINAL_ENHANCED);
                        _events.ScheduleEvent(EVENT_COMBAT_RUN_BACK, 4s);
                    }
                    break;
                case EVENT_COMBAT_RUN_BACK:
                    // Used by all classes
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MovePath(PATH_COMBAT_TRAINER_HOME, false);
                    break;
                default:
                    HandleClassEvent(eventId);
                    break;
            }
        }

        if (!UpdateVictim())
            return;
    }

protected:
    uint32 _questID;
    uint32 _summonSpellAuraID;
    EventMap _events;
};

// 164577 - Alliance Sparring Partner
// 166916 - Horde Sparring Partner
struct npc_sparring_partner_enhanced_combat_training_warrior : public npc_sparring_partner_combat_training
{
    npc_sparring_partner_enhanced_combat_training_warrior(Creature* creature) : npc_sparring_partner_combat_training(creature), _slamCounter(0), _secondaryCheck(false) { }

    void ResetWarrior(Player* player)
    {
        _slamCounter = 0;
        me->SetImmuneToPC(true);
        me->SetUninteractible(true);
        player->GetSpellHistory()->ResetCharges(CHARGE_CATEGORY_CHARGE_SPELL);
        me->CastSpell(me, SPELL_AGGRO_RADIUS_CHECK_DNT_WARRIOR_MAGE);
        me->CastSpell(me, SPELL_RANGED_ROOT_DNT);
        _events.ScheduleEvent(EVENT_COMBAT_TRAINING_FACE_PLAYER, 1s);
        StartConversationWithPlayer(CONVERSATION_CHARGE_KICKBACK);
    }

    void OnReadyPointReached() override
    {
        StartConversationWithPlayer(CONVERSATION_READY_COMBAT_WARRIOR);
        me->CastSpell(me, SPELL_AGGRO_RADIUS_CHECK_DNT_WARRIOR_MAGE);
        me->CastSpell(me, SPELL_RANGED_ROOT_DNT);
        _secondaryCheck = true;
    }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        Player* player = caster->ToPlayer();
        if (!player)
            return;

        if (spellInfo->Id == SPELL_CHARGE)
        {
            me->RemoveAura(SPELL_RANGED_ROOT_DNT);
            me->RemoveAura(SPELL_AGGRO_RADIUS_CHECK_DNT_WARRIOR_MAGE);

            player->KilledMonsterCredit(NPC_ALLIANCE_SPARRING_PARTNER_ENHANCED);

            switch (GetQuestCredits())
            {
                case 1:
                    StartConversationWithPlayer(CONVERSATION_CHARGE_ZERO_RES_ENHANCED);
                    break;
                case 2:
                    StartConversationWithPlayer(CONVERSATION_CHARGE_ONE_RES_ENHANCED);
                    break;
                case 3:
                    _events.ScheduleEvent(EVENT_COMBAT_TRAINING_END, 1s);
                    break;
                default:
                    break;
            }
        }
        else if (spellInfo->Id == SPELL_SLAM)
        {
            ++_slamCounter;

            if (_slamCounter == 3 && GetQuestCredits())
                ResetWarrior(player);

            if (!_secondaryCheck)
                return;

            _secondaryCheck = false;
            StartConversationWithPlayer(CONVERSATION_SLAM_ENHANCED);
        }
    }

private:
    uint8 _slamCounter;
    bool _secondaryCheck;
};

// 164577 - Alliance Sparring Partner
// 166916 - Horde Sparring Partner
struct npc_sparring_partner_enhanced_combat_training_paladin : public npc_sparring_partner_combat_training
{
    npc_sparring_partner_enhanced_combat_training_paladin(Creature* creature) : npc_sparring_partner_combat_training(creature), _secondaryCheck(false), _holyPowerCheck(false) { }

    void OnReadyPointReached() override
    {
        StartConversationWithPlayer(CONVERSATION_READY_COMBAT);
        _holyPowerCheck = true;
        _secondaryCheck = true;
    }

    void HandleClassEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_COMBAT_CHECK_PLAYER:
            {
                if (_holyPowerCheck) // Used by paladin
                {
                    if (Unit* owner = me->GetDemonCreator())
                    {
                        if (owner->GetPower(POWER_HOLY_POWER) >= 3)
                        {
                            switch (GetQuestCredits())
                            {
                                case 0:
                                    StartConversationWithPlayer(CONVERSATION_HOLY_POWER_ONE_PALADIN);
                                    break;
                                case 1:
                                    StartConversationWithPlayer(CONVERSATION_HOLY_POWER_TWO_PALADIN);
                                    break;
                                case 2:
                                    StartConversationWithPlayer(CONVERSATION_HOLY_POWER_THREE_PALADIN);
                                    break;
                                default:
                                    break;
                            }
                            _holyPowerCheck = false;
                        }
                    }
                }
                _events.ScheduleEvent(EVENT_COMBAT_CHECK_PLAYER, 500ms);
                break;
            }
            default:
                break;
        }
    }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        Player* player = caster->ToPlayer();
        if (!player)
            return;

        if (spellInfo->Id == SPELL_SHIELD_OF_THE_RIGHTEOUS)
        {
            player->KilledMonsterCredit(NPC_ALLIANCE_SPARRING_PARTNER_ENHANCED);

            switch (GetQuestCredits())
            {
                case 1:
                    StartConversationWithPlayer(CONVERSATION_SHIELD_SLAM_ONE_PALADIN);
                    _secondaryCheck = true;
                    break;
                case 2:
                    StartConversationWithPlayer(CONVERSATION_SHIELD_SLAM_TWO_PALADIN);
                    _secondaryCheck = true;
                    break;
                case 3:
                    _events.ScheduleEvent(EVENT_COMBAT_TRAINING_END, 1s);
                    _events.CancelEvent(EVENT_COMBAT_CHECK_PLAYER);
                    break;
                default:
                    break;
            }
        }
        else if (spellInfo->Id == SPELL_CRUSADER_STRIKE)
        {
            if (_secondaryCheck)
            {
                switch (GetQuestCredits())
                {
                    case 0:
                        StartConversationWithPlayer(CONVERSATION_CRUSADER_STRIKE_ONE_PALADIN);
                        break;
                    case 1:
                        StartConversationWithPlayer(CONVERSATION_CRUSADER_STRIKE_TWO_PALADIN);
                        break;
                    case 2:
                        StartConversationWithPlayer(CONVERSATION_CRUSADER_STRIKE_THREE_PALADIN);
                        break;
                    default:
                        break;
                }
                _secondaryCheck = false;
                _holyPowerCheck = true;
            }
        }
    }

private:
    bool _secondaryCheck;
    bool _holyPowerCheck;
};

// 164577 - Alliance Sparring Partner
// 166916 - Horde Sparring Partner
struct npc_sparring_partner_enhanced_combat_training_rogue : public npc_sparring_partner_combat_training
{
    npc_sparring_partner_enhanced_combat_training_rogue(Creature* creature) : npc_sparring_partner_combat_training(creature), _comboPointsCounter(0), _secondaryCheck(false), _comboPointCheck(false) { }

    void OnReadyPointReached() override
    {
        StartConversationWithPlayer(CONVERSATION_READY_COMBAT);
        _comboPointCheck = true;
        _secondaryCheck = true;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (!GetQuestCredits())
            _events.ScheduleEvent(EVENT_COMBAT_TRAINING_SINISTER_CHECK_ROGUE, 8s, 20s);
    }

    void HandleClassEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_COMBAT_TRAINING_SINISTER_CHECK_ROGUE:
                StartConversationWithPlayer(CONVERSATION_REGULAR_ATTACKS_ROGUE);
                _events.ScheduleEvent(EVENT_COMBAT_TRAINING_SINISTER_CHECK_ROGUE, 8s, 20s);
                break;
            case EVENT_COMBAT_CHECK_PLAYER:
            {
                if (_comboPointCheck) // Used by rogue
                {
                    if (Unit* owner = me->GetDemonCreator())
                        _comboPointsCounter = owner->GetPower(POWER_COMBO_POINTS);

                    if (_comboPointsCounter >= (GetQuestCredits() + 3))
                    {
                        switch (GetQuestCredits())
                        {
                            case 0:
                                StartConversationWithPlayer(CONVERSATION_THREE_COMBO_POINTS_ROGUE);
                                break;
                            case 1:
                                StartConversationWithPlayer(CONVERSATION_FOUR_COMBO_POINTS_ROGUE);
                                break;
                            case 2:
                                StartConversationWithPlayer(CONVERSATION_FIVE_COMBO_POINTS_ROGUE);
                                break;
                            default:
                                break;
                        }
                        _comboPointCheck = false;
                    }
                }
                _events.ScheduleEvent(EVENT_COMBAT_CHECK_PLAYER, 500ms);
                break;
            }
            default:
                break;
        }
    }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        Player* player = caster->ToPlayer();
        if (!player)
            return;

        if (spellInfo->Id == SPELL_EVISCERATE)
        {
            _comboPointCheck = true;
            if (_comboPointsCounter >= (GetQuestCredits() + 3))
            {
                player->KilledMonsterCredit(NPC_ALLIANCE_SPARRING_PARTNER_ENHANCED);

                switch (GetQuestCredits())
                {
                    case 1:
                        StartConversationWithPlayer(CONVERSATION_THREE_COMBO_EVISCERATE_ROGUE);
                        _secondaryCheck = true;
                        break;
                    case 2:
                        StartConversationWithPlayer(CONVERSATION_FOUR_COMBO_EVISCERATE_ROGUE);
                        _secondaryCheck = true;
                        break;
                    case 3:
                        _events.ScheduleEvent(EVENT_COMBAT_TRAINING_END, 1s);
                        _events.CancelEvent(EVENT_COMBAT_CHECK_PLAYER);
                        break;
                    default:
                        break;
                }
            }
            else
            {
                StartConversationWithPlayer(CONVERSATION_FAILED_EVISCERATE_ROGUE);
            }
        }
        else if (spellInfo->Id == SPELL_SINISTER_STRIKE)
        {
            if (!GetQuestCredits())
                _events.RescheduleEvent(EVENT_COMBAT_TRAINING_SINISTER_CHECK_ROGUE, 8s, 20s);

            if (_secondaryCheck)
            {
                switch (GetQuestCredits())
                {
                    case 0:
                        StartConversationWithPlayer(CONVERSATION_SINISTER_STRIKE_ONE_ROGUE);
                        break;
                    case 1:
                        StartConversationWithPlayer(CONVERSATION_SINISTER_STRIKE_TWO_ROGUE);
                        break;
                    case 2:
                        StartConversationWithPlayer(CONVERSATION_SINISTER_STRIKE_THREE_ROGUE);
                        break;
                    default:
                        break;
                }
                _secondaryCheck = false;
            }
        }
    }

private:
    uint8 _comboPointsCounter;
    bool _secondaryCheck;
    bool _comboPointCheck;
};

// 164577 - Alliance Sparring Partner
// 166916 - Horde Sparring Partner
struct npc_sparring_partner_enhanced_combat_training_priest : public npc_sparring_partner_combat_training
{
    npc_sparring_partner_enhanced_combat_training_priest(Creature* creature) : npc_sparring_partner_combat_training(creature), _shadowWordPainInPandemicWindow(false), _secondaryCheck(false) { }

    void OnReadyPointReached() override
    {
        StartConversationWithPlayer(CONVERSATION_READY_COMBAT);
        me->CastSpell(me, SPELL_AGGRO_RADIUS_CHECK_DNT_PRIEST);
        me->CastSpell(me, SPELL_RANGED_ROOT_DNT);
        _secondaryCheck = true;
    }

    void HandleClassEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_COMBAT_TRAINING_SPELL_FADING:
            {
                Aura* aura = me->GetAura(SPELL_SHADOW_WORD_PAIN);
                if (!aura)
                    break;

                if (!_shadowWordPainInPandemicWindow)
                {
                    int32 pandemicDuration = CalculatePct(aura->GetMaxDuration(), 30.0f);
                    if (aura->GetDuration() <= pandemicDuration)
                    {
                        _shadowWordPainInPandemicWindow = true;
                        StartConversationWithPlayer(CONVERSATION_SHADOW_WORD_PAIN_FADING_PRIEST);
                    }
                }
                _events.ScheduleEvent(EVENT_COMBAT_TRAINING_SPELL_FADING, 1s);
                break;
            }
            default:
                break;
        }
    }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        Player* player = caster->ToPlayer();
        if (!player)
            return;

        if (spellInfo->Id == SPELL_SHADOW_WORD_PAIN)
        {
            if (_events.GetTimeUntilEvent(EVENT_COMBAT_TRAINING_SPELL_FADING) == Milliseconds::max())
                _events.ScheduleEvent(EVENT_COMBAT_TRAINING_SPELL_FADING, 1s);

            if (!_shadowWordPainInPandemicWindow)
            {
                if (_secondaryCheck)
                {
                    StartConversationWithPlayer(CONVERSATION_SHADOW_WORD_PAIN_PRE_COMBAT_PRIEST);
                    me->SetImmuneToPC(false);
                    me->SetUninteractible(false);
                    me->RemoveAura(SPELL_RANGED_ROOT_DNT);
                    _secondaryCheck = false;
                }
                else
                    StartConversationWithPlayer(CONVERSATION_SHADOW_WORD_PAIN_TOO_SOON_PRIEST);
            }
            else
            {
                _shadowWordPainInPandemicWindow = false;
                player->KilledMonsterCredit(NPC_ALLIANCE_SPARRING_PARTNER_ENHANCED);

                if (player->GetQuestStatus(_questID) == QUEST_STATUS_COMPLETE)
                    _events.ScheduleEvent(EVENT_COMBAT_TRAINING_END, 1s);
                else
                    StartConversationWithPlayer(CONVERSATION_SHADOW_WORD_PAIN_QUEST_CREDIT_PRIEST);
            }
        }
        else if (spellInfo->Id == SPELL_SMITE)
        {
            if (_secondaryCheck)
                StartConversationWithPlayer(CONVERSATION_SMITE_PRE_COMBAT_PRIEST);
        }
    }

private:
    bool _shadowWordPainInPandemicWindow;
    bool _secondaryCheck;
};

// 164577 - Alliance Sparring Partner
// 166916 - Horde Sparring Partner
struct npc_sparring_partner_enhanced_combat_training_shaman : public npc_sparring_partner_combat_training
{
    npc_sparring_partner_enhanced_combat_training_shaman(Creature* creature) : npc_sparring_partner_combat_training(creature), _primalStrikeCounter(0), _secondaryCheck(false) { }

    void OnReadyPointReached() override
    {
        StartConversationWithPlayer(CONVERSATION_READY_COMBAT);
        me->CastSpell(me, SPELL_AGGRO_RADIUS_CHECK_DNT_SHAMAN);
        me->CastSpell(me, SPELL_RANGED_ROOT_DNT);
        _secondaryCheck = true;
    }

    void HandleClassEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_COMBAT_TRAINING_RESET_SHAMAN:
                if (Unit* owner = me->GetDemonCreator())
                {
                    me->CastSpell(owner, SPELL_KNOCKBACK);
                    _events.ScheduleEvent(EVENT_COMBAT_TRAINING_AGGRO_CHECK_SHAMAN, 2s);
                }
                break;
            case EVENT_COMBAT_TRAINING_AGGRO_CHECK_SHAMAN:
                me->CastSpell(me, SPELL_AGGRO_RADIUS_CHECK_DNT_SHAMAN);
                me->SetImmuneToPC(false);
                me->SetUninteractible(false);
                _secondaryCheck = true;
                break;
            default:
                break;
        }
    }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        Player* player = caster->ToPlayer();
        if (!player)
            return;

        if (spellInfo->Id == SPELL_PRIMAL_STRIKE)
        {
            if (!player->IsWithinDist(me, 2.0f))
                return;

            ++_primalStrikeCounter;

            if (_primalStrikeCounter < 3)
            {
                if (_primalStrikeCounter == 1)
                    StartConversationWithPlayer(CONVERSATION_PRIMAL_STRIKE_FIRST_SHAMAN);
                return;
            }

            _primalStrikeCounter = 0;
            player->KilledMonsterCredit(NPC_ALLIANCE_SPARRING_PARTNER_ENHANCED);

            if (player->GetQuestStatus(_questID) == QUEST_STATUS_COMPLETE)
            {
                _events.ScheduleEvent(EVENT_COMBAT_TRAINING_END, 1s);
            }
            else
            {
                StartConversationWithPlayer(CONVERSATION_PRIMAL_STRIKE_QUEST_CREDIT_SHAMAN);
                me->SetImmuneToPC(true);
                me->SetUninteractible(true);
                _events.ScheduleEvent(EVENT_COMBAT_TRAINING_RESET_SHAMAN, 3s);
            }
        }
        else if (spellInfo->Id == SPELL_LIGHTNING_BOLT)
        {
            me->RemoveAura(SPELL_RANGED_ROOT_DNT);
            me->RemoveAura(SPELL_AGGRO_RADIUS_CHECK_DNT_SHAMAN);
            if (_secondaryCheck)
            {
                StartConversationWithPlayer(CONVERSATION_LIGHTNINGBOLT_FIRST_SHAMAN);
                _secondaryCheck = false;
            }
            else
            {
                if (player->IsWithinDist(me, 2.0f))
                    StartConversationWithPlayer(CONVERSATION_LIGHTNINGBOLT_RANGE_SHAMAN);
            }
        }
    }

private:
    uint8 _primalStrikeCounter;
    bool _secondaryCheck;
};

// 164577 - Alliance Sparring Partner
// 166916 - Horde Sparring Partner
struct npc_sparring_partner_enhanced_combat_training_mage : public npc_sparring_partner_combat_training
{
    npc_sparring_partner_enhanced_combat_training_mage(Creature* creature) : npc_sparring_partner_combat_training(creature), _secondaryCheck(true) { }

    void OnReadyPointReached() override
    {
        StartConversationWithPlayer(CONVERSATION_READY_COMBAT);
        me->CastSpell(me, SPELL_AGGRO_RADIUS_CHECK_DNT_WARRIOR_MAGE);
        me->CastSpell(me, SPELL_RANGED_ROOT_DNT);
        _secondaryCheck = true;
    }

    void HandleClassEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_COMBAT_TRAINING_RESET_MAGE:
                if (Unit* owner = me->GetDemonCreator())
                {
                    me->CastSpell(owner, SPELL_KNOCKBACK);
                    _events.ScheduleEvent(EVENT_COMBAT_TRAINING_AGGRO_CHECK_MAGE, 2s);
                }
                break;
            case EVENT_COMBAT_TRAINING_AGGRO_CHECK_MAGE:
                me->CastSpell(me, SPELL_AGGRO_RADIUS_CHECK_DNT_WARRIOR_MAGE);
                me->SetImmuneToPC(false);
                me->SetUninteractible(false);
                _secondaryCheck = true;
                break;
            default:
                break;
        }
    }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        Player* player = caster->ToPlayer();
        if (!player)
            return;

        if (spellInfo->Id == SPELL_FIRE_BLAST)
        {
            if (player->IsWithinDist(me, 2.0f))
            {
                player->KilledMonsterCredit(NPC_ALLIANCE_SPARRING_PARTNER_ENHANCED);

                if (player->GetQuestStatus(_questID) == QUEST_STATUS_COMPLETE)
                {
                    _events.ScheduleEvent(EVENT_COMBAT_TRAINING_END, 1s);
                }
                else
                {
                    StartConversationWithPlayer(CONVERSATION_FIRE_BLAST_QUEST_CREDIT_MAGE);
                    me->SetImmuneToPC(true);
                    me->SetUninteractible(true);
                    _events.ScheduleEvent(EVENT_COMBAT_TRAINING_RESET_MAGE, 4s);
                }
            }
            else
            {
                StartConversationWithPlayer(CONVERSATION_FIRE_BLAST_MAGE_NO_CREDIT);
            }
        }
        else if (spellInfo->Id == SPELL_FROSTBOLT)
        {
            me->RemoveAura(SPELL_RANGED_ROOT_DNT);
            me->RemoveAura(SPELL_AGGRO_RADIUS_CHECK_DNT_WARRIOR_MAGE);
            if (_secondaryCheck)
            {
                StartConversationWithPlayer(CONVERSATION_FROSTBOLT_MAGE);
                _secondaryCheck = false;
            }
            else
            {
                if (player->IsWithinDist(me, 2.0f))
                    StartConversationWithPlayer(CONVERSATION_FROSTBOLT_CLOSE_MAGE);
            }
        }
    }

private:
    bool _secondaryCheck;
};

// 164577 - Alliance Sparring Partner
// 166916 - Horde Sparring Partner
struct npc_sparring_partner_enhanced_combat_training_warlock : public npc_sparring_partner_combat_training
{
    npc_sparring_partner_enhanced_combat_training_warlock(Creature* creature) : npc_sparring_partner_combat_training(creature), _corruptionInPandemicWindow(false), _secondaryCheck(false) { }

    void OnReadyPointReached() override
    {
        StartConversationWithPlayer(CONVERSATION_READY_COMBAT);
        me->CastSpell(me, SPELL_AGGRO_RADIUS_CHECK_DNT_WARLOCK);
        me->CastSpell(me, SPELL_RANGED_ROOT_DNT);
        _secondaryCheck = true;
    }

    void HandleClassEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_COMBAT_TRAINING_SPELL_FADING:
            {
                Aura* aura = me->GetAura(SPELL_CORRUPTION);
                if (!aura)
                    break;

                if (!_corruptionInPandemicWindow)
                {
                    int32 pandemicDuration = CalculatePct(aura->GetMaxDuration(), 30.0f);
                    if (aura->GetDuration() <= pandemicDuration)
                    {
                        _corruptionInPandemicWindow = true;
                        StartConversationWithPlayer(CONVERSATION_CORRUPTION_IS_FADING_WARLOCK);
                    }
                }
                _events.ScheduleEvent(EVENT_COMBAT_TRAINING_SPELL_FADING, 1s);
                break;
            }
            default:
                break;
        }
    }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        Player* player = caster->ToPlayer();
        if (!player)
            return;

        if (spellInfo->Id == SPELL_CORRUPTION)
        {
            if (_events.GetTimeUntilEvent(EVENT_COMBAT_TRAINING_SPELL_FADING) == Milliseconds::max())
                _events.ScheduleEvent(EVENT_COMBAT_TRAINING_SPELL_FADING, 1s);

            if (!_corruptionInPandemicWindow)
            {
                if (_secondaryCheck)
                {
                    StartConversationWithPlayer(CONVERSATION_CORRUPTION_CAST_PRE_COMBAT_WARLOCK);
                    me->SetImmuneToPC(false);
                    me->SetUninteractible(false);
                    me->RemoveAura(SPELL_RANGED_ROOT_DNT);
                    _secondaryCheck = false;
                }
                else
                    StartConversationWithPlayer(CONVERSATION_CORRUPTION_CAST_TOO_SOON_WARLOCK);
            }
            else
            {
                _corruptionInPandemicWindow = false;
                player->KilledMonsterCredit(NPC_ALLIANCE_SPARRING_PARTNER_ENHANCED);

                if (player->GetQuestStatus(_questID) == QUEST_STATUS_COMPLETE)
                    _events.ScheduleEvent(EVENT_COMBAT_TRAINING_END, 1s);
                else
                    StartConversationWithPlayer(CONVERSATION_CORRUPTION_QUEST_CREDIT_WARLOCK);
            }
        }
        else if (spellInfo->Id == SPELL_SHADOWBOLT)
        {
            if (_secondaryCheck)
                StartConversationWithPlayer(CONVERSATION_SHADOW_BOLT_PRE_COMBAT_WARLOCK);
        }
    }

private:
    bool _corruptionInPandemicWindow;
    bool _secondaryCheck;
};

// 164577 - Alliance Sparring Partner
// 166916 - Horde Sparring Partner
struct npc_sparring_partner_enhanced_combat_training_monk : public npc_sparring_partner_combat_training
{
    npc_sparring_partner_enhanced_combat_training_monk(Creature* creature) : npc_sparring_partner_combat_training(creature) { }

    void OnReadyPointReached() override
    {
        StartConversationWithPlayer(CONVERSATION_READY_COMBAT);
    }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        Player* player = caster->ToPlayer();
        if (!player)
            return;

        if (spellInfo->Id == SPELL_TIGER_PALM)
            player->KilledMonsterCredit(NPC_ALLIANCE_SPARRING_PARTNER_ENHANCED);
        else if (spellInfo->Id == SPELL_BLACKOUT_KICK)
            player->KilledMonsterCredit(NPC_ALLIANCE_SPARRING_PARTNER_ENHANCED2);

        if (player->GetQuestStatus(_questID) == QUEST_STATUS_COMPLETE)
            _events.ScheduleEvent(EVENT_COMBAT_TRAINING_END, 1s);
    }
};

// 164577 - Alliance Sparring Partner
// 166916 - Horde Sparring Partner
struct npc_sparring_partner_enhanced_combat_training_druid : public npc_sparring_partner_combat_training
{
    npc_sparring_partner_enhanced_combat_training_druid(Creature* creature) : npc_sparring_partner_combat_training(creature), _hitByMoonfire(false), _moonfireInPandemicWindow(false) { }

    void OnReadyPointReached() override
    {
        StartConversationWithPlayer(CONVERSATION_READY_COMBAT);
        me->CastSpell(me, SPELL_AGGRO_RADIUS_CHECK_DNT_DRUID);
        me->CastSpell(me, SPELL_RANGED_ROOT_DNT);
        _moonfireInPandemicWindow = false;
        _hitByMoonfire = false;
    }

    void HandleClassEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_COMBAT_TRAINING_SPELL_FADING:
            {
                Aura* aura = me->GetAura(SPELL_MOONFIRE);
                if (!aura)
                    break;

                if (!_moonfireInPandemicWindow)
                {
                    int32 pandemicDuration = CalculatePct(aura->GetMaxDuration(), 30.0f);
                    if (aura->GetDuration() <= pandemicDuration)
                    {
                        _moonfireInPandemicWindow = true;
                        StartConversationWithPlayer(CONVERSATION_MOONFIRE_WEARING_OFF_DRUID);
                    }
                }
                _events.ScheduleEvent(EVENT_COMBAT_TRAINING_SPELL_FADING, 1s);
                break;
            }
            default:
                break;
        }
    }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        Player* player = caster->ToPlayer();
        if (!player)
            return;

        if (spellInfo->Id == SPELL_MOONFIRE)
        {
            if (_events.GetTimeUntilEvent(EVENT_COMBAT_TRAINING_SPELL_FADING) == Milliseconds::max())
                _events.ScheduleEvent(EVENT_COMBAT_TRAINING_SPELL_FADING, 1s);

            if (!_moonfireInPandemicWindow)
            {
                if (!_hitByMoonfire)
                {
                    StartConversationWithPlayer(CONVERSATION_MOONFIRE_CAST_PRE_COMBAT_DRUID);
                    me->SetImmuneToPC(false);
                    me->SetUninteractible(false);
                    me->RemoveAura(SPELL_RANGED_ROOT_DNT);
                    _hitByMoonfire = true;
                }
                else
                    StartConversationWithPlayer(CONVERSATION_MOONFIRE_CAST_TOO_SOON_DRUID);
            }
            else
            {
                _moonfireInPandemicWindow = false;
                player->KilledMonsterCredit(NPC_ALLIANCE_SPARRING_PARTNER_ENHANCED);

                if (player->GetQuestStatus(_questID) == QUEST_STATUS_COMPLETE)
                    _events.ScheduleEvent(EVENT_COMBAT_TRAINING_END, 1s);
                else
                    StartConversationWithPlayer(CONVERSATION_MOONFIRE_QUEST_CREDIT_DRUID);
            }
        }
        else if (spellInfo->Id == SPELL_WRATH)
        {
            if (!_hitByMoonfire)
                StartConversationWithPlayer(CONVERSATION_WRATH_PRE_COMBAT_DRUID);
        }
    }

private:
    bool _hitByMoonfire;
    bool _moonfireInPandemicWindow;
};

CreatureAI* SparringPartnerEnhancedCombatTrainingSelector(Creature* creature)
{
    TempSummon* summon = creature->ToTempSummon();
    if (!summon)
        return new NullCreatureAI(creature);

    Unit* summoner = summon->GetSummonerUnit();
    if (!summoner)
        return new NullCreatureAI(creature);

    Player* player = summoner->ToPlayer();
    if (!player)
        return new NullCreatureAI(creature);

    switch (player->GetClass())
    {
        case CLASS_WARRIOR:
            return new npc_sparring_partner_enhanced_combat_training_warrior(creature);
        case CLASS_PALADIN:
            return new npc_sparring_partner_enhanced_combat_training_paladin(creature);
        case CLASS_ROGUE:
            return new npc_sparring_partner_enhanced_combat_training_rogue(creature);
        case CLASS_PRIEST:
            return new npc_sparring_partner_enhanced_combat_training_priest(creature);
        case CLASS_SHAMAN:
            return new npc_sparring_partner_enhanced_combat_training_shaman(creature);
        case CLASS_MAGE:
            return new npc_sparring_partner_enhanced_combat_training_mage(creature);
        case CLASS_WARLOCK:
            return new npc_sparring_partner_enhanced_combat_training_warlock(creature);
        case CLASS_MONK:
            return new npc_sparring_partner_enhanced_combat_training_monk(creature);
        case CLASS_DRUID:
            return new npc_sparring_partner_enhanced_combat_training_druid(creature);
        default:
            return new NullCreatureAI(creature);
    }
}

struct at_aggro_radius_check_enhanced_combat_tactics : AreaTriggerAI
{
    at_aggro_radius_check_enhanced_combat_tactics(AreaTrigger* areatrigger) : AreaTriggerAI(areatrigger) { }

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player)
            return;

        Unit* caster = at->GetCaster();
        if (!caster)
        {
            at->RemoveFromWorld();
            return;
        }

        caster->SetFacingToObject(player);

        switch (player->GetClass())
        {
            case CLASS_WARRIOR:
                caster->CastSpell(player, SPELL_CHARGE_KNOCKBACK_WARRIOR);
                break;
            case CLASS_PRIEST:
            case CLASS_SHAMAN:
            case CLASS_MAGE:
            case CLASS_WARLOCK:
                caster->CastSpell(player, SPELL_CHARGE_KNOCKBACK);
                break;
            case CLASS_DRUID:
                caster->CastSpell(player, SPELL_CHARGE_KNOCKBACK_DRUID);
                break;
            default:
                break;
        }
    }
};

// 320605 - Charge Knockback (DNT)
class spell_knockback_charge_enhanced_training : public SpellScript
{
    void HandleLaunch(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void HandleEffect(SpellEffIndex effIndex)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        Player* player = GetHitUnit()->ToPlayer();
        if (!player)
            return;

        Conversation* conversation = Conversation::CreateConversation(GetSpellInfo()->GetEffect(effIndex).MiscValue, player, *player, player->GetGUID(), nullptr, false);
        if (!conversation)
            return;

        conversation->AddActor(ACTOR_ID_ALLIANCE_ENHANCED_TRAINING, 0, player->GetTeam() == ALLIANCE ? caster->GetGUID() : ObjectGuid::Empty);
        conversation->AddActor(ACTOR_ID_HORDE_ENHANCED_TRAINING, 1, player->GetTeam() == ALLIANCE ? ObjectGuid::Empty : caster->GetGUID());
        conversation->Start();
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_knockback_charge_enhanced_training::HandleLaunch, EFFECT_1, SPELL_EFFECT_CREATE_PRIVATE_CONVERSATION);
        OnEffectHitTarget += SpellEffectFn(spell_knockback_charge_enhanced_training::HandleEffect, EFFECT_1, SPELL_EFFECT_CREATE_PRIVATE_CONVERSATION);
    }
};

enum NorthboundData
{
    CONVERSATION_QUEST_NORTHBOUND_ACCEPT_ALLIANCE       = 12066,
    CONVERSATION_QUEST_NORTHBOUND_ACCEPT_HORDE          = 14499,

    POINT_LEADER_RUN                                    = 0,

    ACTOR_ID_0_NORTHBOUND_ACCEPT_ALLIANCE               = 71310,
    ACTOR_ID_1_NORTHBOUND_ACCEPT_ALLIANCE               = 71297,
    ACTOR_ID_0_NORTHBOUND_ACCEPT_HORDE                  = 79890,
    ACTOR_ID_1_NORTHBOUND_ACCEPT_HORDE                  = 79888,
    ACTOR_ID_0_NORTHBOUND_AREATRIGGER_ALLIANCE          = 71317,
    ACTOR_ID_1_NORTHBOUND_AREATRIGGER_HORDE             = 76319,

    QUEST_NORTHBOND_ALLIANCE                            = 55173,
    QUEST_NORTHBOND_HORDE                               = 59935,

    SPELL_SUMMON_ADMIRAL_GARRICK_GUARDIAN_NORTHBOUND    = 305660,
    SPELL_SUMMON_WARLORD_GRIMAXE_GUARDIAN_NORTHBOUND    = 344382,
    SPELL_LINGER_NORTHBOUND_ALLIANCE                    = 305665,
    SPELL_LINGER_NORTHBOUND_HORDE                       = 344385,
};

static constexpr Position GarrickQuillboarBriarpatchPosition = { -142.62154f, -2641.0364f, 48.775497f };
static constexpr Position GrimaxeQuillboarBriarpatchPosition = { -142.56076f, -2640.9915f, 48.755478f };

// 165360 - Alliance Survivor
// This script is used by Captian Garrick Follower for Northbound quest
struct npc_leader_northbound : public ScriptedAI
{
    npc_leader_northbound(Creature* creature) : ScriptedAI(creature), _conversationId(0), _actorIdOne(0), _actorIdTwo(0), _lingerSpellId(0), _guardianSpellId(0) {}

    void JustAppeared() override
    {
        Player* player = me->GetAffectingPlayer();
        if (!player)
            return;

        player->UpdateVisibilityForPlayer();

        Creature* survivor = FindCreatureIgnorePhase(player, player->GetTeam() == ALLIANCE ? "alaria_standing_abandoned_camp" : "wonza_standing_abandoned_camp", 5.0f);
        if (!survivor)
            return;

        if (player->GetTeam() == ALLIANCE)
        {
            _conversationId = CONVERSATION_QUEST_NORTHBOUND_ACCEPT_ALLIANCE;
            _actorIdOne = ACTOR_ID_0_NORTHBOUND_ACCEPT_ALLIANCE;
            _actorIdTwo = ACTOR_ID_1_NORTHBOUND_ACCEPT_ALLIANCE;
            _runToPosition = GarrickQuillboarBriarpatchPosition;
            _lingerSpellId = SPELL_LINGER_NORTHBOUND_ALLIANCE;
            _guardianSpellId = SPELL_SUMMON_ADMIRAL_GARRICK_GUARDIAN_NORTHBOUND;
        }
        else
        {
            _conversationId = CONVERSATION_QUEST_NORTHBOUND_ACCEPT_HORDE;
            _actorIdOne = ACTOR_ID_0_NORTHBOUND_ACCEPT_HORDE;
            _actorIdTwo = ACTOR_ID_1_NORTHBOUND_ACCEPT_HORDE;
            _runToPosition = GrimaxeQuillboarBriarpatchPosition;
            _lingerSpellId = SPELL_LINGER_NORTHBOUND_HORDE;
            _guardianSpellId = SPELL_SUMMON_WARLORD_GRIMAXE_GUARDIAN_NORTHBOUND;
        }

        Conversation* conversation = Conversation::CreateConversation(_conversationId, player, *player, player->GetGUID(), nullptr, false);
        if (!conversation)
            return;

        conversation->AddActor(0, 0, player->GetGUID());
        conversation->AddActor(_actorIdOne, 1, me->GetGUID());
        conversation->AddActor(_actorIdTwo, 2, survivor->GetGUID());
        conversation->Start();
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _events.ScheduleEvent(EVENT_FOLLOW_PLAYER, 3s);
    }

    void SpellHit(WorldObject* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == _lingerSpellId)
        {
            me->GetMotionMaster()->Remove(FOLLOW_MOTION_TYPE);
            me->GetMotionMaster()->MovePoint(POINT_LEADER_RUN, _runToPosition, false);
        }
        return;
    }

    void MovementInform(uint32 uiType, uint32 uiId) override
    {
        if (uiType != POINT_MOTION_TYPE)
            return;

        if (uiId != POINT_LEADER_RUN)
            return;

        me->SetFacingTo(6.0737457275390625);

        if (Player* player = me->GetAffectingPlayer())
        {
            player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
            player->RemoveAura(_guardianSpellId);
            player->UpdateVisibilityForPlayer();
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FOLLOW_PLAYER:
                    if (Player* player = me->GetAffectingPlayer())
                        me->GetMotionMaster()->MoveFollow(player, 0.0f, float(M_PI / 4.0f));
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
    uint32 _conversationId;
    uint32 _actorIdOne;
    uint32 _actorIdTwo;
    Position _runToPosition;
    uint32 _lingerSpellId;
    uint32 _guardianSpellId;
};

// 55173 - Northbound
// 59935 - Northbound
class quest_northbound : public QuestScript
{
public:
    quest_northbound(char const* script) : QuestScript(script) { }

    void HandleQuestStatusChange(Player* player, QuestStatus newStatus, uint32 summonSpellId)
    {
        switch (newStatus)
        {
            case QUEST_STATUS_INCOMPLETE:
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                player->CastSpell(player, summonSpellId);
                break;
            case QUEST_STATUS_NONE:
                player->RemoveAura(summonSpellId);
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                player->UpdateVisibilityForPlayer();
                break;
            default:
                break;
        }
    }
};

// 55173 - Northbound
class quest_northbound_alliance : public quest_northbound
{
public:
    quest_northbound_alliance() : quest_northbound("quest_northbound_alliance") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        HandleQuestStatusChange(player, newStatus, SPELL_SUMMON_ADMIRAL_GARRICK_GUARDIAN_NORTHBOUND);
    }
};

// 59935 - Northbound
class quest_northbound_horde : public quest_northbound
{
public:
    quest_northbound_horde() : quest_northbound("quest_northbound_horde") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        HandleQuestStatusChange(player, newStatus, SPELL_SUMMON_WARLORD_GRIMAXE_GUARDIAN_NORTHBOUND);
    }
};

// 305661 - Summon Admiral Garrick Guardian Summons Alliance Entry: 165360
// 344383 - Summon Admiral Garrick Guardian Summons Horde Entry: 175034
class spell_summon_leader_northbound : public SpellScript
{
    // @TODO: drop after TARGET_UNK_142 impl

    void SelectTarget(WorldObject*& target)
    {
        Player* caster = GetCaster()->ToPlayer();
        if (!caster)
            return;

        Creature* survivor = FindCreatureIgnorePhase(caster, caster->GetTeam() == ALLIANCE ? "garrick_camp" : "grimaxe_camp", 5.0f);
        if (!survivor)
            return;

        target = survivor;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_summon_leader_northbound::SelectTarget, EFFECT_0, TARGET_DEST_NEARBY_ENTRY_OR_DB);
    }
};

struct at_northbound_linger : AreaTriggerAI
{
    at_northbound_linger(AreaTrigger* areatrigger) : AreaTriggerAI(areatrigger) { }

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player)
            return;

        if (player->GetTeam() == ALLIANCE)
        {
            if (player->GetQuestStatus(QUEST_NORTHBOND_ALLIANCE) != QUEST_STATUS_COMPLETE)
                return;

            if (!player->HasAura(SPELL_SUMMON_ADMIRAL_GARRICK_GUARDIAN_NORTHBOUND))
                return;

            if (player->HasAura(SPELL_LINGER_NORTHBOUND_ALLIANCE))
                return;

            player->CastSpell(player, SPELL_LINGER_NORTHBOUND_ALLIANCE);
        }
        else
        {
            if (player->GetQuestStatus(QUEST_NORTHBOND_HORDE) != QUEST_STATUS_COMPLETE)
                return;

            if (!player->HasAura(SPELL_SUMMON_WARLORD_GRIMAXE_GUARDIAN_NORTHBOUND))
                return;

            if (player->HasAura(SPELL_LINGER_NORTHBOUND_HORDE))
                return;

            player->CastSpell(player, SPELL_LINGER_NORTHBOUND_HORDE);
        }
    }
};

// @TODO: drop
// 305665 - Scene Linger (DNT)
// 344385 - Scene Linger (DNT)
class spell_scene_linger_northbound: public SpellScript
{
    void HandleLaunch(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void HandleEffect(SpellEffIndex effIndex)
    {
        Player* player = GetHitUnit()->ToPlayer();
        if (!player)
            return;

        Creature* scout = FindCreatureIgnorePhase(player, player->GetTeam() == ALLIANCE ? "huxworth_briarpatch" : "dawntracker_briarpatch", 100.0f);
        if (!scout)
            return;

        Conversation* conversation = Conversation::CreateConversation(GetSpellInfo()->GetEffect(effIndex).MiscValue, player, *player, player->GetGUID(), nullptr, false);
        if (!conversation)
            return;

        conversation->AddActor(ACTOR_ID_0_NORTHBOUND_AREATRIGGER_ALLIANCE, 0, player->GetTeam() == ALLIANCE ? scout->GetGUID() : ObjectGuid::Empty);
        conversation->AddActor(ACTOR_ID_1_NORTHBOUND_AREATRIGGER_HORDE, 1, player->GetTeam() == ALLIANCE ? ObjectGuid::Empty : scout->GetGUID());
        conversation->Start();
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_scene_linger_northbound::HandleLaunch, EFFECT_2, SPELL_EFFECT_CREATE_PRIVATE_CONVERSATION);
        OnEffectHitTarget += SpellEffectFn(spell_scene_linger_northbound::HandleEffect, EFFECT_2, SPELL_EFFECT_CREATE_PRIVATE_CONVERSATION);
    }
};

// ***********************************************************************
// * Scripting in this section occurs after reaching Quilboar Briarpatch *
// ***********************************************************************

// Taming the Wild Quest
enum TamingTheWilds
{
    QUEST_TAMING_THE_WILDS_ALLIANCE         = 59342,
    QUEST_TAMING_THE_WILDS_HORDE            = 59937,
    QUEST_TRACKER_TAMING_THE_WILDS_COMPLETE = 55607,

    QUEST_OBJECTIVE_TRAINED_ALLIANCE        = 84761,
    QUEST_OBJECTIVE_TRAINED_HORDE           = 85021,
    QUEST_OBJECTIVE_BEAST_TAMED_ALLIANCE    = 84759,
    QUEST_OBJECTIVE_BEAST_TAMED_HORDE       = 85023,

    SPELL_TAME_BEAST                        = 1515
};

// 59342 - Taming the Wilds
// 59937 - Taming the Wilds
class quest_taming_the_wilds : public QuestScript
{
public:
    quest_taming_the_wilds(char const* script) : QuestScript(script) { }

    void HandleQuestStatusChange(Player* player, QuestStatus newStatus, std::string_view creatureString, uint32 questObjective1, uint32 questObjective2)
    {
        switch (newStatus)
        {
            case QUEST_STATUS_INCOMPLETE:
                if (Creature* survivor = FindCreatureIgnorePhase(player, creatureString, 5.0f))
                    survivor->SummonPersonalClone(survivor->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);

                // Hacks QUEST_OBJECTIVE_CRITERIA_TREE needs research
                if (player->HasSpell(SPELL_TAME_BEAST))
                    player->UpdateQuestObjectiveProgress(QUEST_OBJECTIVE_CRITERIA_TREE, questObjective1, 1);

                if (player->GetQuestStatus(QUEST_TRACKER_TAMING_THE_WILDS_COMPLETE) == QUEST_STATUS_REWARDED)
                    player->UpdateQuestObjectiveProgress(QUEST_OBJECTIVE_CRITERIA_TREE, questObjective2, 1);
                break;
            default:
                break;
        }
    }
};

// 59342 - Taming The Wild
class quest_taming_the_wilds_alliance : public quest_taming_the_wilds
{
public:
    quest_taming_the_wilds_alliance() : quest_taming_the_wilds("quest_taming_the_wilds_alliance") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        HandleQuestStatusChange(player, newStatus, "huxworth_briarpatch", QUEST_OBJECTIVE_TRAINED_ALLIANCE, QUEST_OBJECTIVE_BEAST_TAMED_ALLIANCE);
    }
};

// 59937 - Taming The Wild
class quest_taming_the_wilds_horde : public quest_taming_the_wilds
{
public:
    quest_taming_the_wilds_horde() : quest_taming_the_wilds("quest_taming_the_wilds_horde") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        HandleQuestStatusChange(player, newStatus, "dawntracker_briarpatch", QUEST_OBJECTIVE_TRAINED_HORDE, QUEST_OBJECTIVE_BEAST_TAMED_HORDE);
    }
};

enum TamingTheWildsData
{
    CONVERSATION_HORDE_TRAINER          = 14613,
    CONVERSATION_HORDE_ACTOR            = 76440,

    EVENT_ME_TURN_TO_PLAYER             = 1,
    EVENT_ME_END_OF_CAST                = 2,

    SPELL_TUTORIAL_HEALTH_DNT           = 316840,
    SPELL_LEARNING_TAME_BEAST           = 320852,
    SPELL_LEARN_TAME_BEAST              = 320840,
    SPELL_LEARN_CALL_PET                = 320842,
    SPELL_TAME_BEAST_EFFECT             = 13481,

    SAY_PET_TRAINING_ALLIANCE           = 0,
    SAY_FIND_A_BEAST_ALLIANCE           = 1,
    SAY_FIND_A_BEAST_HORDE              = 0
};

// 154327 - Austin Huxsworth
struct npc_huxsworth_hunter_quest_private : public ScriptedAI
{
    npc_huxsworth_hunter_quest_private(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP);
    }

    void JustAppeared() override
    {
        me->SetStandState(UNIT_STAND_STATE_STAND);
        _events.ScheduleEvent(EVENT_ME_TURN_TO_PLAYER, 1s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ME_TURN_TO_PLAYER:
                    if (Player* player = ObjectAccessor::GetPlayer(*me, me->GetPrivateObjectOwner()))
                    {
                        me->SetFacingToObject(player);
                        me->SetEmoteState(EMOTE_STATE_TALK);
                        Talk(SAY_PET_TRAINING_ALLIANCE);
                        player->CastSpell(player, SPELL_LEARNING_TAME_BEAST);
                        _events.ScheduleEvent(EVENT_ME_END_OF_CAST, 8s);
                    }
                    break;
                case EVENT_ME_END_OF_CAST:
                    if (Player* player = ObjectAccessor::GetPlayer(*me, me->GetPrivateObjectOwner()))
                    {
                        if (player->GetQuestStatus(QUEST_TRACKER_TAMING_THE_WILDS_COMPLETE) != QUEST_STATUS_REWARDED)
                            player->CastSpell(player, SPELL_TUTORIAL_HEALTH_DNT);

                        if (!player->HasSpell(SPELL_TAME_BEAST))
                        {
                            player->UpdateQuestObjectiveProgress(QUEST_OBJECTIVE_CRITERIA_TREE, QUEST_OBJECTIVE_TRAINED_ALLIANCE, 1);
                            player->CastSpell(player, SPELL_LEARN_TAME_BEAST);
                            player->CastSpell(player, SPELL_LEARN_CALL_PET);
                        }

                        me->SetEmoteState(EMOTE_STATE_NONE);
                        Talk(SAY_FIND_A_BEAST_ALLIANCE);
                    }
                    me->DespawnOrUnsummon(4s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
};

enum HuxsworthBriarpatchData
{
    CONVERSATION_BRIARPATCH_ALLIANCE        = 12073,

    CONVERSATION_ACTOR_GARRICK_BRIARPATCH   = 71326,
    CONVERSATION_ACTOR_HUXSWORTH_BRIARPATCH = 71327,

    EVENT_HUXSWORTH_GARRICK_CONVERSATION    = 1,
    EVENT_HUXSWORTH_GARRICK_RUN_BRIARPATCH  = 2,
};

static constexpr Position GarrickBriarpatchDespawnPosition = { -112.92383f, -2640.541f, 52.35042f };
static constexpr Position HuxworthBriarpatchDespawnPosition = { -112.61979f, -2645.9775f, 52.22835f };

// 154327 - Austin Huxsworth
struct npc_huxsworth_briarpatch_quest_private : public ScriptedAI
{
    npc_huxsworth_briarpatch_quest_private(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP);
    }

    void JustAppeared() override
    {
        me->SetStandState(UNIT_STAND_STATE_STAND);
        if (Creature* garrick = ObjectAccessor::GetCreature(*me, _garrickGUID))
            garrick->SetStandState(UNIT_STAND_STATE_STAND);

        _events.ScheduleEvent(EVENT_HUXSWORTH_GARRICK_CONVERSATION, 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_HUXSWORTH_GARRICK_CONVERSATION:
                {
                    if (Unit* player = ObjectAccessor::GetPlayer(*me, me->GetPrivateObjectOwner()))
                    {
                        Conversation* conversation = Conversation::CreateConversation(CONVERSATION_BRIARPATCH_ALLIANCE, player, *player, player->GetGUID(), nullptr, false);
                        if (!conversation)
                            break;

                        conversation->AddActor(CONVERSATION_ACTOR_GARRICK_BRIARPATCH, 0, _garrickGUID);
                        conversation->AddActor(CONVERSATION_ACTOR_HUXSWORTH_BRIARPATCH, 1, me->GetGUID());
                        conversation->Start();
                        _events.ScheduleEvent(EVENT_HUXSWORTH_GARRICK_RUN_BRIARPATCH, 13s);
                    }
                    break;
                }
                case EVENT_HUXSWORTH_GARRICK_RUN_BRIARPATCH:
                    if (Creature* garrick = ObjectAccessor::GetCreature(*me, _garrickGUID))
                    {
                        garrick->GetMotionMaster()->MovePoint(0, GarrickBriarpatchDespawnPosition);
                        garrick->DespawnOrUnsummon(3s);
                    }
                    me->GetMotionMaster()->MovePoint(0, HuxworthBriarpatchDespawnPosition);
                    me->DespawnOrUnsummon(3s);
                    break;
                default:
                    break;
            }
        }
    }

public:
    void SetGarrickGUID(ObjectGuid garrickGUID)
    {
        _garrickGUID = garrickGUID;
    }

private:
    EventMap _events;
    ObjectGuid _garrickGUID;
};

// 166996 - Mithdran Dawntracker
struct npc_dawntracker_hunter_quest_private : public ScriptedAI
{
    npc_dawntracker_hunter_quest_private(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP);
    }

    void JustAppeared() override
    {
        me->SetStandState(UNIT_STAND_STATE_STAND);
        _events.ScheduleEvent(EVENT_ME_TURN_TO_PLAYER, 1s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ME_TURN_TO_PLAYER:
                    if (Unit* player = ObjectAccessor::GetPlayer(*me, me->GetPrivateObjectOwner()))
                    {
                        me->SetFacingToObject(player);
                        me->SetEmoteState(EMOTE_STATE_TALK);
                        Conversation* conversation = Conversation::CreateConversation(CONVERSATION_HORDE_TRAINER, player, *player, player->GetGUID(), nullptr, false);
                        if (conversation)
                        {
                            conversation->AddActor(CONVERSATION_HORDE_ACTOR, 0, me->GetGUID());
                            conversation->Start();
                        }
                        player->CastSpell(player, SPELL_LEARNING_TAME_BEAST);
                        _events.ScheduleEvent(EVENT_ME_END_OF_CAST, 8s);
                    }
                    break;
                case EVENT_ME_END_OF_CAST:
                    if (Player* player = ObjectAccessor::GetPlayer(*me, me->GetPrivateObjectOwner()))
                    {
                        if (player->GetQuestStatus(QUEST_TRACKER_TAMING_THE_WILDS_COMPLETE) != QUEST_STATUS_REWARDED)
                            player->CastSpell(player, SPELL_TUTORIAL_HEALTH_DNT);

                        if (!player->HasSpell(SPELL_TAME_BEAST))
                        {
                            player->UpdateQuestObjectiveProgress(QUEST_OBJECTIVE_CRITERIA_TREE, QUEST_OBJECTIVE_TRAINED_HORDE, 1);
                            player->CastSpell(player, SPELL_LEARN_TAME_BEAST);
                            player->CastSpell(player, SPELL_LEARN_CALL_PET);
                        }
                    }
                    me->SetEmoteState(EMOTE_STATE_NONE);
                    Talk(SAY_FIND_A_BEAST_HORDE);
                    me->DespawnOrUnsummon(4s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
};

enum DawntrackerBriarpatch
{
    CONVERSATION_BRIARPATCH_HORDE               = 14513,

    CONVERSATION_ACTOR_GRIMAXE_BRIARPATCH       = 76330,
    CONVERSATION_ACTOR_DAWNTRACKER_BRIARPATCH   = 76331,

    EVENT_DAWNTRACKER_GRIMAXE_CONVERSATION      = 1,
    EVENT_DAWNTRACKER_GRIMAXE_RUN_BRIARPATCH    = 2,
};

static constexpr Position GrimaxeBriarpatchDespawnPosition = { -112.92383f, -2640.541f, 52.35042f };
static constexpr Position DawntrackerBriarpatchDespawnPosition = { -112.61979f, -2645.9775f, 52.22835f };

// 166996 - Mithdran Dawntracker
struct npc_dawntracker_briarpatch_quest_private : public ScriptedAI
{
    npc_dawntracker_briarpatch_quest_private(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP);
    }

    void JustAppeared() override
    {
        me->SetStandState(UNIT_STAND_STATE_STAND);
        if (Creature* grimaxe = ObjectAccessor::GetCreature(*me, _grimaxeGUID))
            grimaxe->SetStandState(UNIT_STAND_STATE_STAND);

        _events.ScheduleEvent(EVENT_DAWNTRACKER_GRIMAXE_CONVERSATION, 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_DAWNTRACKER_GRIMAXE_CONVERSATION:
                {
                    if (Unit* player = ObjectAccessor::GetPlayer(*me, me->GetPrivateObjectOwner()))
                    {
                        Conversation* conversation = Conversation::CreateConversation(CONVERSATION_BRIARPATCH_HORDE, player, *player, player->GetGUID(), nullptr, false);
                        if (!conversation)
                            break;

                        conversation->AddActor(CONVERSATION_ACTOR_GRIMAXE_BRIARPATCH, 0, _grimaxeGUID);
                        conversation->AddActor(CONVERSATION_ACTOR_DAWNTRACKER_BRIARPATCH, 1, me->GetGUID());
                        conversation->Start();
                        _events.ScheduleEvent(EVENT_HUXSWORTH_GARRICK_RUN_BRIARPATCH, 13s);
                    }
                    break;
                }
                case EVENT_DAWNTRACKER_GRIMAXE_RUN_BRIARPATCH:
                    if (Creature* grimaxe = ObjectAccessor::GetCreature(*me, _grimaxeGUID))
                    {
                        grimaxe->GetMotionMaster()->MovePoint(0, GrimaxeBriarpatchDespawnPosition );
                        grimaxe->DespawnOrUnsummon(2s);
                    }
                    me->GetMotionMaster()->MovePoint(0, DawntrackerBriarpatchDespawnPosition);
                    me->DespawnOrUnsummon(2s);
                    break;
                default:
                    break;
            }
        }
    }

public:
    void SetGrimaxeGUID(ObjectGuid grimaxeGUID)
    {
        _grimaxeGUID = grimaxeGUID;
    }

private:
    EventMap _events;
    ObjectGuid _grimaxeGUID;
};

CreatureAI* HuxsworthBriarpatchSelector(Creature* creature)
{
    if (creature->IsPrivateObject())
    {
        if (Player* privateObjectOwner = ObjectAccessor::GetPlayer(*creature, creature->GetPrivateObjectOwner()))
        {
            if (privateObjectOwner->GetQuestStatus(QUEST_TAMING_THE_WILDS_ALLIANCE) == QUEST_STATUS_INCOMPLETE)
                return new npc_huxsworth_hunter_quest_private(creature);
            else
                return new npc_huxsworth_briarpatch_quest_private(creature);
        }
    }
    return new NullCreatureAI(creature);
}

CreatureAI* DawntrackerBriarpatchSelector(Creature* creature)
{
    if (creature->IsPrivateObject())
    {
        if (Player* privateObjectOwner = ObjectAccessor::GetPlayer(*creature, creature->GetPrivateObjectOwner()))
        {
            if (privateObjectOwner->GetQuestStatus(QUEST_TAMING_THE_WILDS_HORDE) == QUEST_STATUS_INCOMPLETE)
                return new npc_dawntracker_hunter_quest_private(creature);
            else
                return new npc_dawntracker_briarpatch_quest_private(creature);
        }
    }
    return new NullCreatureAI(creature);
}

// 316840 - Tutorial - Health (DNT)
class spell_tutorial_health_dnt_proc_aura : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_TAME_BEAST_EFFECT });
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        if (eventInfo.GetSpellInfo() && eventInfo.GetSpellInfo()->Id == SPELL_TAME_BEAST_EFFECT)
            return true;
        return false;
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_tutorial_health_dnt_proc_aura::CheckProc);
    }
};

// 316841 - Tutorial - Health (DNT)
class spell_tutorial_health_dnt : public SpellScript
{
    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        // This shouldn't happen until tame beast spell completes
        if (Player* player = GetCaster()->ToPlayer())
        {
            if (player->GetTeam() == ALLIANCE)
                player->UpdateQuestObjectiveProgress(QUEST_OBJECTIVE_CRITERIA_TREE, QUEST_OBJECTIVE_BEAST_TAMED_ALLIANCE, 1);
            else
                player->UpdateQuestObjectiveProgress(QUEST_OBJECTIVE_CRITERIA_TREE, QUEST_OBJECTIVE_BEAST_TAMED_HORDE, 1);
        }
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_tutorial_health_dnt::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

enum QuilboarQuest
{
    QUEST_DOWN_WITH_THE_QUILBOAR_ALLIANCE            = 55186,
    QUEST_FORBIDDEN_QUILBOAR_NECROMANY_ALLIANCE      = 55184,
    QUEST_DOWN_WITH_THE_QUILBOAR_HORDE               = 59938,
    QUEST_FORBIDDEN_QUILBOAR_NECROMANY_HORDE         = 59939,

    SPELL_VALIDATED_QUEST_ACCEPT_BRIARPATCH_ALLIANCE = 298984,
    SPELL_VALIDATED_QUEST_ACCEPT_BRIARPATCH_HORDE    = 325309
};

// 55186 - Quest Down with the Quilboar "Alliance"
// 55184 - Forbidden Quilboar Necromancy "Alliance"
// 59938 - Quest Down with the Quilboar "Horde"
// 59939 - Forbidden Quilboar Necromancy "Horde"
class quest_briarpatch : public QuestScript
{
public:
    quest_briarpatch(char const* script) : QuestScript(script) { }

    void HandleQuestStatusChange(Player* player, QuestStatus newStatus, uint32 questDown, uint32 questForbidden, uint32 spellValidated)
    {
        switch (newStatus)
        {
            case QUEST_STATUS_INCOMPLETE:
                if (player->GetQuestStatus(questDown) != QUEST_STATUS_NONE && player->GetQuestStatus(questForbidden) != QUEST_STATUS_NONE)
                {
                    player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                    player->CastSpell(player, spellValidated);
                }
                break;
            case QUEST_STATUS_NONE:
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                break;
            default:
                break;
        }
    }
};

// 55186 - Quest Down with the Quilboar "Alliance"
// 55184 - Forbidden Quilboar Necromancy "Alliance"
class quest_briarpatch_alliance : public quest_briarpatch
{
public:
    quest_briarpatch_alliance() : quest_briarpatch("quest_briarpatch_alliance") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        HandleQuestStatusChange(player, newStatus, QUEST_DOWN_WITH_THE_QUILBOAR_ALLIANCE, QUEST_FORBIDDEN_QUILBOAR_NECROMANY_ALLIANCE, SPELL_VALIDATED_QUEST_ACCEPT_BRIARPATCH_ALLIANCE);
    }
};

// 59938 - Quest Down with the Quilboar "Horde"
// 59939 - Forbidden Quilboar Necromancy "Horde"
class quest_briarpatch_horde : public quest_briarpatch
{
public:
    quest_briarpatch_horde() : quest_briarpatch("quest_briarpatch_horde") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        HandleQuestStatusChange(player, newStatus, QUEST_DOWN_WITH_THE_QUILBOAR_HORDE, QUEST_FORBIDDEN_QUILBOAR_NECROMANY_HORDE, SPELL_VALIDATED_QUEST_ACCEPT_BRIARPATCH_HORDE);
    }
};

// 298984 - Validated Quest Accept
class spell_validated_quest_accept_briarpatch_alliance : public SpellScript
{
    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (Player* player = GetCaster()->ToPlayer())
        {
            Creature* huxsworth = FindCreatureIgnorePhase(player, "huxworth_briarpatch", 10.0f);
            Creature* garrick = FindCreatureIgnorePhase(player, "garrick_briarpatch", 10.0f);
            if (!huxsworth || !garrick)
                return;

            Creature* huxsworthPersonal = huxsworth->SummonPersonalClone(huxsworth->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
            Creature* garrickPersonal = garrick->SummonPersonalClone(garrick->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
            if (!huxsworthPersonal || !garrickPersonal)
                return;

            if (npc_huxsworth_briarpatch_quest_private* huxworthAI = CAST_AI(npc_huxsworth_briarpatch_quest_private, huxsworthPersonal->AI()))
                huxworthAI->SetGarrickGUID(garrickPersonal->GetGUID());
        }
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_validated_quest_accept_briarpatch_alliance::HandleScript, EFFECT_0, SPELL_EFFECT_SEND_EVENT);
    }
};

// 325309 - Validated Quest Accept
class spell_validated_quest_accept_briarpatch_horde : public SpellScript
{
    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (Player* player = GetCaster()->ToPlayer())
        {
            Creature* dawntracker = FindCreatureIgnorePhase(player, "dawntracker_briarpatch", 10.0f);
            Creature* grimaxe = FindCreatureIgnorePhase(player, "grimaxe_briarpatch", 10.0f);
            if (!dawntracker || !grimaxe)
                return;

            Creature* dawntrackerPersonal = dawntracker->SummonPersonalClone(dawntracker->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
            Creature* grimaxePersonal = grimaxe->SummonPersonalClone(grimaxe->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
            if (!dawntrackerPersonal || !grimaxePersonal)
                return;

            if (npc_dawntracker_briarpatch_quest_private* dawntrackerAI = CAST_AI(npc_dawntracker_briarpatch_quest_private, dawntrackerPersonal->AI()))
                dawntrackerAI->SetGrimaxeGUID(grimaxePersonal->GetGUID());
        }
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_validated_quest_accept_briarpatch_horde::HandleScript, EFFECT_0, SPELL_EFFECT_SEND_EVENT);
    }
};

enum GeolordData
{
    CONVERSATION_GEOLORD_AGGRO  = 13712,

    CONVERSATION_ACTOR_GEOLORD  = 70670,
    CONVERSATION_ACTOR_LINDIE   = 71238,
    CONVERSATION_ACTOR_CORK     = 75976,

    EVENT_CAST_EARTH_BOLT       = 1,
    EVENT_CAST_UPHEAVAL         = 2,

    NPC_CORK_FIZZLEPOP          = 167008,
    NPC_LINDIE_SPRINGSTOCK      = 154301,
    NPC_INVIS_BUNNY_GEOLORD     = 155371,

    ACTION_FREE_PRISONER        = 1,

    SPELL_NECROTIC_RITUAL_DNT   = 305513,
    SPELL_EARTH_BOLT            = 270453,
    SPELL_UPHEAVAL              = 319273,
};

static constexpr Position PrisonerPosition = { 16.4271f, -2511.82f, 78.8215f, 5.66398f  };

// 151091 - Geolord Grek'og
struct npc_geolord_grekog : public ScriptedAI
{
    npc_geolord_grekog(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        uint32 prisonerEntry = NPC_LINDIE_SPRINGSTOCK;

        if (WorldStateMgr::GetValue(WS_TEAM_IN_INSTANCE_HORDE, me->GetMap()) == 1)
            prisonerEntry = NPC_CORK_FIZZLEPOP;

        Creature* bunny = me->FindNearestCreatureWithOptions(25.0f, { .CreatureId = NPC_INVIS_BUNNY_GEOLORD, .IgnorePhases = true });
        if (!bunny)
            return;

        if (Creature* prisoner = bunny->SummonCreature(prisonerEntry, PrisonerPosition, TEMPSUMMON_MANUAL_DESPAWN))
            _prisonerGUID = prisoner->GetGUID();
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* prisoner = ObjectAccessor::GetCreature(*me, _prisonerGUID))
            prisoner->AI()->DoAction(ACTION_FREE_PRISONER);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
        {
            Conversation::CreateConversation(CONVERSATION_GEOLORD_AGGRO, player, *player, player->GetGUID(), nullptr, true);

            _events.ScheduleEvent(EVENT_CAST_EARTH_BOLT, 3s, 5s);
            _events.ScheduleEvent(EVENT_CAST_UPHEAVAL, 10s, 15s);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CAST_EARTH_BOLT:
                {
                    DoCastVictim(SPELL_EARTH_BOLT);
                    _events.ScheduleEvent(EVENT_CAST_EARTH_BOLT, 10s, 12s);
                    break;
                }
                case EVENT_CAST_UPHEAVAL:
                {
                    DoCastSelf(SPELL_UPHEAVAL);
                    _events.ScheduleEvent(EVENT_CAST_UPHEAVAL, 10s, 15s);
                    break;
                }
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
    ObjectGuid _prisonerGUID;
};

enum BriarpatchPrisonerData
{
    EVENT_RUN_TO_PLAINS = 1,

    SAY_GET_OUT_OF_HERE = 0
};

static constexpr Position BriarpatchPrisonerJumpToPosition = { 19.5174f, -2513.75f, 74.0545f };
static constexpr Position PrisonerBriarpatchDespawnPosition = { 51.005207f, -2485.644f, 78.15223f };

// 167008 - Cork Fizzlepop
// 154301 - Lindie Springstock
struct npc_briarpatch_prisoner : public ScriptedAI
{
    npc_briarpatch_prisoner(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetDisableGravity(true);
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->CastSpell(me, SPELL_NECROTIC_RITUAL_DNT);
    }

    void DoAction(int32 param) override
    {
        if (param == ACTION_FREE_PRISONER)
        {
            me->RemoveAllAuras();
            me->SetDisableGravity(false);
            me->SetControlled(false, UNIT_STATE_ROOT);
            me->GetMotionMaster()->MoveJump(EVENT_JUMP, BriarpatchPrisonerJumpToPosition, 8.0f);
            Talk(SAY_GET_OUT_OF_HERE);
            _events.ScheduleEvent(EVENT_RUN_TO_PLAINS, 4s);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_RUN_TO_PLAINS:
                    me->GetMotionMaster()->MovePoint(0, PrisonerBriarpatchDespawnPosition);
                    me->DespawnOrUnsummon(5s);
                    break;
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
};

enum OgreOverseerQuilboarText
{
    SAY_AGGRO = 0,
    SAY_DEATH = 1,
};

enum QuilboarWarriorGeomancerData
{
    EVENT_BRUTAL_STRIKE        = 1,
    EVENT_GEOMANCER_EARTH_BOLT = 1,

    SPELL_NECROTIC_BURST       = 313261,
    SPELL_QUILBOAR_SLEEP_DNT   = 313265,
    SPELL_BRUTAL_STRIKE        = 317383,
    SPELL_GEOMANCER_EARTH_BOLT = 321188
};

// 150237 - Quilboar Warrior
struct npc_quilboar_warrior : public ScriptedAI
{
    npc_quilboar_warrior(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        me->RemoveAura(SPELL_QUILBOAR_SLEEP_DNT);

        if (roll_chance(33.33f))
            Talk(SAY_AGGRO, who);

        _events.ScheduleEvent(EVENT_BRUTAL_STRIKE, 3s, 5s);
    }

    void JustDied(Unit* killer) override
    {
        if (roll_chance(33.33f))
            Talk(SAY_DEATH, killer);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BRUTAL_STRIKE:
                    DoCastVictim(SPELL_BRUTAL_STRIKE);
                    _events.ScheduleEvent(EVENT_BRUTAL_STRIKE, 8s, 12s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
};

// 150238 - Quilboar Geomancer
struct npc_quilboar_geomancer : public ScriptedAI
{
    npc_quilboar_geomancer(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        me->RemoveAura(SPELL_QUILBOAR_SLEEP_DNT);

        if (roll_chance(33.33f))
            Talk(SAY_AGGRO, who);

        _events.ScheduleEvent(EVENT_GEOMANCER_EARTH_BOLT, 3s, 5s);
    }

    void JustDied(Unit* killer) override
    {
        if (roll_chance(33.33f))
            Talk(SAY_DEATH, killer);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_GEOMANCER_EARTH_BOLT:
                    DoCastVictim(SPELL_GEOMANCER_EARTH_BOLT);
                    _events.ScheduleEvent(EVENT_GEOMANCER_EARTH_BOLT, 3s, 10s);
                    break;
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
};

enum ExilesReachOgreOverseerData
{
    EVENT_OVERSEER_BACKHAND                 = 1,
    EVENT_OVERSEER_EARTHSHATTER             = 2,

    SPELL_BACKHAND                          = 276991,
    SPELL_EARTHSHATTER                      = 319292
};

// 156676 - Ogre Overseer
struct npc_ogre_overseer : public ScriptedAI
{
    npc_ogre_overseer(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        Talk(SAY_AGGRO, who);

        _events.ScheduleEvent(EVENT_OVERSEER_BACKHAND, 5s);
        _events.ScheduleEvent(EVENT_OVERSEER_EARTHSHATTER, 10s, 15s);
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH, killer);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_OVERSEER_BACKHAND:
                    DoCastVictim(SPELL_BACKHAND);
                    _events.ScheduleEvent(EVENT_OVERSEER_BACKHAND, 15s, 20s);
                    break;
                case EVENT_OVERSEER_EARTHSHATTER:
                    DoCastAOE(SPELL_EARTHSHATTER);
                    _events.ScheduleEvent(EVENT_OVERSEER_EARTHSHATTER, 15s, 20s);
                    break;
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
};

enum BriarpathPlainsConversations
{
    CONVERSATION_DOWN_WITH_THE_QUILLBOAR_COMPLETE_ALLIANCE = 12076,
    CONVERSATION_DOWN_WITH_THE_QUILLBOAR_COMPLETE_HORDE    = 14514
};

struct at_briarpatch_to_plains : AreaTriggerAI
{
    at_briarpatch_to_plains(AreaTrigger* areatrigger) : AreaTriggerAI(areatrigger) { }

    // @TODO: remove when conversation cooldown is implemented
    void StartConversation(Player* player, uint32 conversationId)
    {
        std::vector<WorldObject*> objs;

        Trinity::ObjectEntryAndPrivateOwnerIfExistsCheck check(player->GetGUID(), conversationId);
        Trinity::ConversationListSearcher searcher(PhasingHandler::GetAlwaysVisiblePhaseShift(), objs, check);
        Cell::VisitGridObjects(player, searcher, 100.0f);

        if (objs.empty())
            Conversation::CreateConversation(conversationId, player, *player, player->GetGUID(), nullptr);
    }

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player)
            return;

        if (player->GetTeam() == ALLIANCE)
        {
            if (player->GetQuestStatus(QUEST_DOWN_WITH_THE_QUILBOAR_ALLIANCE) != QUEST_STATUS_COMPLETE)
                return;

            StartConversation(player, CONVERSATION_DOWN_WITH_THE_QUILLBOAR_COMPLETE_ALLIANCE);
        }
        else
        {
            if (player->GetQuestStatus(QUEST_DOWN_WITH_THE_QUILBOAR_HORDE) != QUEST_STATUS_COMPLETE)
                return;

            StartConversation(player, CONVERSATION_DOWN_WITH_THE_QUILLBOAR_COMPLETE_HORDE);
        }
    }
};

class spell_quilboar_sleep_dnt : public AuraScript
{
    void ApplyEffect(AuraEffect const* /* aurEff */, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* target = GetTarget()->ToCreature())
            target->SetReactState(REACT_PASSIVE);
    }

    void RemoveEffect(AuraEffect const* /* aurEff */, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* target = GetTarget()->ToCreature())
        {
            target->SetReactState(REACT_AGGRESSIVE);
            target->SetStandState(UNIT_STAND_STATE_STAND);
        }
    }

    void Register() override
    {
        OnEffectRemove += AuraEffectRemoveFn(spell_quilboar_sleep_dnt::RemoveEffect, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectApply += AuraEffectApplyFn(spell_quilboar_sleep_dnt::ApplyEffect, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// **************************************************************
// * Scripting in this section occurs after reaching The Plains *
// **************************************************************

enum LindieSpringStockData
{
    CONVERSATION_RESIZE_COPTER_ALLIANCE = 12078,
    CONVERSATION_RESIZE_COPTER_HORDE    = 14516,

    CONVERSATION_ACTOR_GOBLIN_ALLIANCE  = 71345,
    CONVERSATION_ACTOR_GOBLIN_HORDE     = 76337,
    CONVERSATION_ACTOR_COPTER           = 71344,

    EVENT_CONVERSATION                  = 1,
    EVENT_RESIZE_COPTER_1               = 2,
    EVENT_RESIZE_COPTER_2               = 3,
    EVENT_RESIZE_COPTER_3               = 4,
    EVENT_RESIZE_COPTER_4               = 5,
    EVENT_RESIZE_COPTER_5               = 6,
    EVENT_RESIZE_COPTER_6               = 7,

    NPC_LINDIE_SPRINGSTOCK_PLAINS       = 149899,

    QUEST_THE_SCOUT_O_MATIC_5000        = 55193,
    QUEST_THE_CHOPPY_BOOSTER_MK5        = 59940,

    SPELL_RE_SIZING                     = 313269,
    SPELL_GROW_ONE                      = 129310,
    SPELL_GROW_TWO                      = 94214,
    SPELL_GROW_THREE                    = 111701
};

static constexpr Position MiniChopperJumpPosition = { 107.979f, -2414.13f, 95.6243f };

// 149899 - Lindie Springstock
// 167019 - Cork Fizzlepop
struct npc_gnome_goblin_plains_make_copter_private : public ScriptedAI
{
    npc_gnome_goblin_plains_make_copter_private(Creature* creature) : ScriptedAI(creature), _conversationId(0), _conversationActorId(0), _timer(0ms) { }

    void JustAppeared() override
    {
        if (me->GetEntry() == NPC_LINDIE_SPRINGSTOCK_PLAINS)
        {
            _conversationId = CONVERSATION_RESIZE_COPTER_ALLIANCE;
            _conversationActorId = CONVERSATION_ACTOR_GOBLIN_ALLIANCE;
            _timer = 1350ms;
        }
        else
        {
            _conversationId = CONVERSATION_RESIZE_COPTER_HORDE;
            _conversationActorId = CONVERSATION_ACTOR_GOBLIN_HORDE;
            _timer = 750ms;
        }

        _events.ScheduleEvent(EVENT_CONVERSATION, 1s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CONVERSATION:
                {
                    if (Player* player = ObjectAccessor::GetPlayer(*me, me->GetPrivateObjectOwner()))
                    {
                        Conversation* conversation = Conversation::CreateConversation(_conversationId, player, *player, player->GetGUID(), nullptr, false);
                        if (!conversation)
                            break;

                        conversation->AddActor(_conversationActorId, 0, me->GetGUID());
                        conversation->AddActor(CONVERSATION_ACTOR_COPTER, 1, _copterGUID);
                        conversation->Start();
                    }

                    if (Creature* copter = ObjectAccessor::GetCreature(*me, _copterGUID))
                        copter->GetMotionMaster()->MoveJump(EVENT_JUMP, MiniChopperJumpPosition, 7.0f, 6.99f);

                    _events.ScheduleEvent(EVENT_RESIZE_COPTER_1, 6s);
                    break;
                }
                case EVENT_RESIZE_COPTER_1:
                {
                    if (Creature* copter = ObjectAccessor::GetCreature(*me, _copterGUID))
                    {
                        me->SetFacingTo(0.488383f);
                        me->CastSpell(copter, SPELL_RE_SIZING);
                        copter->CastSpell(copter, SPELL_GROW_ONE);
                    }
                    _events.ScheduleEvent(EVENT_RESIZE_COPTER_2, 2s);
                    break;
                }
                case EVENT_RESIZE_COPTER_2:
                {
                    if (Creature* copter = ObjectAccessor::GetCreature(*me, _copterGUID))
                        copter->RemoveAura(SPELL_GROW_ONE);

                    _events.ScheduleEvent(EVENT_RESIZE_COPTER_3, _timer);
                    break;
                }
                case EVENT_RESIZE_COPTER_3:
                {
                    if (Creature* copter = ObjectAccessor::GetCreature(*me, _copterGUID))
                        copter->CastSpell(copter, SPELL_GROW_TWO);

                    _events.ScheduleEvent(EVENT_RESIZE_COPTER_4, _timer);
                    break;
                }
                case EVENT_RESIZE_COPTER_4:
                {
                    if (Creature* copter = ObjectAccessor::GetCreature(*me, _copterGUID))
                        copter->RemoveAura(SPELL_GROW_TWO);

                    _events.ScheduleEvent(EVENT_RESIZE_COPTER_5, _timer);
                    break;
                }
                case EVENT_RESIZE_COPTER_5:
                {
                    if (Creature* copter = ObjectAccessor::GetCreature(*me, _copterGUID))
                        copter->CastSpell(copter, SPELL_GROW_THREE);

                    me->CastStop(SPELL_RE_SIZING);
                    me->SetFacingTo(4.50382f);
                    me->DespawnOrUnsummon(27s);
                    _events.ScheduleEvent(EVENT_RESIZE_COPTER_6, _timer);
                    break;
                }
                case EVENT_RESIZE_COPTER_6:
                {
                    if (Creature* copter = ObjectAccessor::GetCreature(*me, _copterGUID))
                    {
                        copter->RemoveAura(SPELL_GROW_THREE);
                        copter->DespawnOrUnsummon(2s);
                    }
                    break;
                }
                default:
                    break;
            }
        }
    }

public:
    void SetCopterGUID(ObjectGuid copterGUID)
    {
        _copterGUID = copterGUID;
    }

private:
    EventMap _events;
    ObjectGuid _copterGUID;
    uint32 _conversationId;
    uint32 _conversationActorId;
    Milliseconds _timer;
};

CreatureAI* LindieSpringstockSelector(Creature* creature)
{
    if (creature->IsPrivateObject())
    {
        if (Player* privateObjectOwner = ObjectAccessor::GetPlayer(*creature, creature->GetPrivateObjectOwner()))
        {
            if (privateObjectOwner->GetQuestStatus(QUEST_THE_SCOUT_O_MATIC_5000) == QUEST_STATUS_INCOMPLETE)
                return new npc_gnome_goblin_plains_make_copter_private(creature);
        }
    }
    return new NullCreatureAI(creature);
}

CreatureAI* CorkFizzlepopSelector(Creature* creature)
{
    if (creature->IsPrivateObject())
    {
        if (Player* privateObjectOwner = ObjectAccessor::GetPlayer(*creature, creature->GetPrivateObjectOwner()))
        {
            if (privateObjectOwner->GetQuestStatus(QUEST_THE_CHOPPY_BOOSTER_MK5) == QUEST_STATUS_INCOMPLETE)
                return new npc_gnome_goblin_plains_make_copter_private(creature);
        }
    }
    return new NullCreatureAI(creature);
}

enum CopterRideData
{
    CONVERSATION_RIDE_TO_OGRE_RUINS_ALLIANCE   = 12083,
    CONVERSATION_RIDE_FROM_OGRE_RUINS_ALLIANCE = 12084,
    CONVERSATION_RIDE_TO_OGRE_RUINS_HORDE      = 14517,
    CONVERSATION_RIDE_FROM_OGRE_RUINS_HORDE    = 14520,

    EVENT_START_SCOUT_OGRE_RUINS               = 1,
    EVENT_RETURN_FROM_OGRE_RUINS               = 2,
    EVENT_TRIGGER_CREW_MOVE                    = 3,

    NPC_SCOUT_O_MATIC_5000                     = 156518,
    NPC_CHOPPY_BOOSTER_MK5                     = 167027,

    PATH_COPTER_TO_RUINS                       = 15652600,
    PATH_COPTER_FROM_RUINS                     = 15652601,
    PATH_WONSA_PLAINS                          = 16790900,
    PATH_BO_PLAINS                             = 16791000,
    PATH_LANA_PLAINS                           = 16791100,
    PATH_JINHAKE_PLAINS                        = 16791200,
    PATH_THROG_PLAINS                          = 16791300,

    SPELL_SCENE_OGRE_RUINS_ALLIANCE            = 321342,
    SPELL_SCENE_OGRE_RUINS_HORDE               = 326626,
    SPELL_ROPED_DNT                            = 303067,
    SPELL_SCOUT_O_MATIC_PING_DNT               = 321340,
    SCOUT_O_MATIC_DESUMMON                     = 305548
};

// 156526 - Scout-o-Matic 5000
struct npc_scoutomatic_5000 : public ScriptedAI
{
    npc_scoutomatic_5000(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (Player* player = summoner->ToPlayer())
            player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (apply && passenger->IsPlayer())
        {
            me->CastSpell(passenger, SPELL_ROPED_DNT);
            _events.ScheduleEvent(EVENT_START_SCOUT_OGRE_RUINS, 2s);
        }
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 pathId) override
    {
        Player* player = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID());
        if (!player)
            return;

        if (pathId == PATH_COPTER_TO_RUINS)
        {
            player->CastSpell(player, SPELL_SCENE_OGRE_RUINS_ALLIANCE);
        }
        else
        {
            player->CastSpell(player, SCOUT_O_MATIC_DESUMMON, CastSpellExtraArgs(TRIGGERED_IGNORE_CASTER_MOUNTED_OR_ON_VEHICLE));
            player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
        }
    }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_SCOUT_O_MATIC_PING_DNT)
        {
            if (Player* player = caster->ToPlayer())
                player->KilledMonsterCredit(NPC_SCOUT_O_MATIC_5000);

            _events.ScheduleEvent(EVENT_RETURN_FROM_OGRE_RUINS, 1s);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_START_SCOUT_OGRE_RUINS:
                {
                    if (Player* player = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID()))
                    {
                        me->SetSpeed(MOVE_WALK, 5.5f);
                        me->GetMotionMaster()->MovePath(PATH_COPTER_TO_RUINS, false);
                        Conversation::CreateConversation(CONVERSATION_RIDE_TO_OGRE_RUINS_ALLIANCE, player, *player, player->GetGUID(), nullptr);
                    }
                    break;
                }
                case EVENT_RETURN_FROM_OGRE_RUINS:
                {
                    if (Player* player = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID()))
                    {
                        me->SetSpeed(MOVE_WALK, 5.0f);
                        me->GetMotionMaster()->MovePath(PATH_COPTER_FROM_RUINS, false);
                        Conversation::CreateConversation(CONVERSATION_RIDE_FROM_OGRE_RUINS_ALLIANCE, player, *player, player->GetGUID(), nullptr);
                    }
                    break;
                }
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
};

static constexpr Position HordeCrewPersonalSpawnLocation[] =
{
    { 50.920593f, -2477.466f, 79.444374f, 0.8753076f },
    { 60.51328f, -2476.4822f, 81.034775f, 0.9128374f },
    { 53.08128f, -2476.5154f, 79.822624f, 0.9394135f },
    { 53.281864f, -2480.052f, 79.18003f, 0.78539818f },
    { 53.936935f, -2475.588f, 80.24179f, 0.91009599f }
};

// 167905 - Choppy Booster Mk. 5
struct npc_choppy_booster_scout : public ScriptedAI
{
    npc_choppy_booster_scout(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (Player* player = summoner->ToPlayer())
            player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (apply && passenger->IsPlayer())
        {
            me->CastSpell(passenger, SPELL_ROPED_DNT);
            _events.ScheduleEvent(EVENT_START_SCOUT_OGRE_RUINS, 2s);
        }
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 pathId) override
    {
        Player* player = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID());
        if (!player)
            return;

        if (pathId == PATH_COPTER_TO_RUINS)
        {
            player->CastSpell(player, SPELL_SCENE_OGRE_RUINS_HORDE);
        }
        else
        {
            player->CastSpell(player, SCOUT_O_MATIC_DESUMMON, CastSpellExtraArgs(TRIGGERED_IGNORE_CASTER_MOUNTED_OR_ON_VEHICLE));
            player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
        }
    }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_SCOUT_O_MATIC_PING_DNT)
        {
            if (Player* player = caster->ToPlayer())
                player->KilledMonsterCredit(NPC_CHOPPY_BOOSTER_MK5);

            _events.ScheduleEvent(EVENT_RETURN_FROM_OGRE_RUINS, 1s);
        }
        return;
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_START_SCOUT_OGRE_RUINS:
                {
                    if (Player* player = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID()))
                    {
                        me->SetSpeed(MOVE_WALK, 6.0f);
                        me->GetMotionMaster()->MovePath(PATH_COPTER_TO_RUINS, false);
                        Conversation::CreateConversation(CONVERSATION_RIDE_TO_OGRE_RUINS_HORDE, player, *player, player->GetGUID(), nullptr);
                    }
                    break;
                }
                case EVENT_RETURN_FROM_OGRE_RUINS:
                {
                    if (Player* player = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID()))
                    {
                        me->SetSpeed(MOVE_WALK, 4.5f);
                        me->GetMotionMaster()->MovePath(PATH_COPTER_FROM_RUINS, false);
                        Conversation::CreateConversation(CONVERSATION_RIDE_FROM_OGRE_RUINS_HORDE, player, *player, player->GetGUID(), nullptr);
                        _events.ScheduleEvent(EVENT_TRIGGER_CREW_MOVE, 11s);
                    }
                    break;
                }
                case EVENT_TRIGGER_CREW_MOVE:
                    if (Player* player = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID()))
                    {
                        if (Creature* wonsa = FindCreatureIgnorePhase(player, "wonsa_darkmaul_plains"))
                            if (Creature* wonsaClone = wonsa->SummonPersonalClone(HordeCrewPersonalSpawnLocation[0], TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player))
                                wonsaClone->GetMotionMaster()->MovePath(PATH_WONSA_PLAINS, false);

                        if (Creature* bo = FindCreatureIgnorePhase(player, "bo_darkmaul_plains"))
                            if (Creature* boClone = bo->SummonPersonalClone(HordeCrewPersonalSpawnLocation[1], TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player))
                                boClone->GetMotionMaster()->MovePath(PATH_BO_PLAINS, false);

                        if (Creature* lana = FindCreatureIgnorePhase(player, "lana_darkmaul_plains"))
                            if (Creature* lanaClone = lana->SummonPersonalClone(HordeCrewPersonalSpawnLocation[2], TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player))
                                lanaClone->GetMotionMaster()->MovePath(PATH_LANA_PLAINS, false);

                        if (Creature* jinhake = FindCreatureIgnorePhase(player, "jinhake_darkmaul_plains"))
                            if (Creature* jinhakeClone = jinhake->SummonPersonalClone(HordeCrewPersonalSpawnLocation[3], TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player))
                                jinhakeClone->GetMotionMaster()->MovePath(PATH_JINHAKE_PLAINS, false);

                        if (Creature* throg = FindCreatureIgnorePhase(player, "throg_darkmaul_plains"))
                            if (Creature* throgClone = throg->SummonPersonalClone(HordeCrewPersonalSpawnLocation[4], TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player))
                                throgClone->GetMotionMaster()->MovePath(PATH_THROG_PLAINS, false);
                    }
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
};

CreatureAI* ChoppyBoosterSelector(Creature* creature)
{
    if (Player* player = ObjectAccessor::GetPlayer(*creature, creature->GetOwnerGUID()))
    {
        if (player->GetQuestStatus(QUEST_THE_CHOPPY_BOOSTER_MK5) == QUEST_STATUS_INCOMPLETE)
            return new npc_choppy_booster_scout(creature);
    }
    return new NullCreatureAI(creature);
}

// 167909 - Won'sa
// 167910 - Bo
// 167911 - Lana Jordan
// 167912 - Provisoner Jin'hake
// 167913 - Grunt Throg
struct npc_horde_crew_plains_private : public ScriptedAI
{
    npc_horde_crew_plains_private(Creature* creature) : ScriptedAI(creature) { }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 /*pathId*/) override
    {
        me->DespawnOrUnsummon();
    }
};

CreatureAI* HordeCrewPlainsSelector(Creature* creature)
{
    if (creature->IsPrivateObject())
        return new npc_horde_crew_plains_private(creature);

    return new NullCreatureAI(creature);
}

static constexpr Position CopterCloneSpawnPosition = { 100.583f, -2417.87f, 90.268f, 0.0f };

// Quest 55193 - The Scout-o-Matic 5000 "Alliance"
// Quest 59940 - The Choppy Booster Mk. 5 "Horde"
class quest_scout_chopper : public QuestScript
{
public:
    quest_scout_chopper(char const* script) : QuestScript(script) { }

    void HandleQuestStatusChange(Player* player, QuestStatus newStatus, std::string_view goblinString, std::string_view copterString)
    {
        switch (newStatus)
        {
            case QUEST_STATUS_INCOMPLETE:
            {
                Creature* goblin = FindCreatureIgnorePhase(player, goblinString, 10.0f);
                Creature* copter = FindCreatureIgnorePhase(player, copterString, 10.0f);
                if (!goblin || !copter)
                    return;

                Creature* goblinPersonal = goblin->SummonPersonalClone(goblin->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
                Creature* copterPersonal = copter->SummonPersonalClone(CopterCloneSpawnPosition, TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
                if (!goblinPersonal || !copterPersonal)
                    return;

                copterPersonal->SetObjectScale(0.2f);
                copterPersonal->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);

                if (npc_gnome_goblin_plains_make_copter_private* personalAI = CAST_AI(npc_gnome_goblin_plains_make_copter_private, goblinPersonal->AI()))
                    personalAI->SetCopterGUID(copterPersonal->GetGUID());

                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                break;
            }
            case QUEST_STATUS_NONE:
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                break;
            default:
                break;
        }
    }
};

// 55193 - The Scout-o-Matic 5000 "Alliance"
class quest_scout_o_matic_5000 : public quest_scout_chopper
{
public:
    quest_scout_o_matic_5000() : quest_scout_chopper("quest_scout_o_matic_5000") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        HandleQuestStatusChange(player, newStatus, "lindie_springstock_plains", "scout_o_matic");
    }
};

// 59940 - The Choppy Booster Mk. 5 "Horde"
class quest_choppy_booster_mk5 : public quest_scout_chopper
{
public:
    quest_choppy_booster_mk5() : quest_scout_chopper("quest_choppy_booster_mk5") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        HandleQuestStatusChange(player, newStatus, "cork_fizzlepop_plains", "choppy_booster");
    }
};

// Quest 56034 - Re-sizing the Situation "Alliance"
// Quest 59941 - Re-sizing the Situation "Horde"
enum ResizingQuestData
{
    ACTOR_LINDIE_RESIZING_QUEST                     = 71366,
    ACTOR_CORK_RESIZING_QUEST                       = 76343,

    CONVERSATION_RESIZING_QUEST_ACCEPT              = 12086,
    CONVERSATION_RESIZING_REPORT_BACK               = 12089,

    EVENT_RESIZING_FOLLOW_PLAYER                    = 1,
    EVENT_RESIZING_RUN_HOME                         = 2,

    POINT_HOME_POSITION                             = 0,

    SPELL_SUMMON_LINDIE_SPRINGSTOCK_GUARDIAN_Q56034 = 305750,
    SPELL_SUMMON_CORK_FIZZLEPOP_GUARDIAN_Q59941     = 326634,
    SPELL_LINDIE_DESUMMON_Q56034                    = 305756,
    SPELL_PING_LINDIE_Q56034_Q59941                 = 305754,
};

Position ResizingGuardianPosition = { 100.56077f, -2418.0713f, 90.34765f };

// 156749 - Lindie Springstock
struct npc_lindie_springstock_q56034 : public ScriptedAI
{
    npc_lindie_springstock_q56034(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        Unit* owner = me->GetOwner();

        Player* player = owner->ToPlayer();
        if (!player)
            return;

        Conversation* conversation = Conversation::CreateConversation(CONVERSATION_RESIZING_QUEST_ACCEPT, player, *player, player->GetGUID(), nullptr, false);
        if (!conversation)
            return;

        conversation->AddActor(0, 0, player->GetGUID());
        conversation->AddActor(ACTOR_LINDIE_RESIZING_QUEST, 1, me->GetGUID());
        conversation->AddActor(ACTOR_CORK_RESIZING_QUEST, 2, ObjectGuid::Empty);
        conversation->Start();

        _events.ScheduleEvent(EVENT_RESIZING_FOLLOW_PLAYER, 2s);
    }

    void MovementInform(uint32 uiType, uint32 uiId) override
    {
        if (uiType != POINT_MOTION_TYPE)
            return;

        if (uiId != 0)
            return;

        if (Unit* owner = me->GetOwner())
            owner->CastSpell(owner, SPELL_LINDIE_DESUMMON_Q56034);
    }

    void SpellHit(WorldObject* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_PING_LINDIE_Q56034_Q59941)
            return;

        _events.ScheduleEvent(EVENT_RESIZING_RUN_HOME, 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_RESIZING_FOLLOW_PLAYER:
                {
                    if (Unit* owner = me->GetOwner())
                        me->GetMotionMaster()->MoveFollow(owner, 0.0f, float(M_PI / 4.0f));
                    break;
                }
                case EVENT_RESIZING_RUN_HOME:
                {
                    me->GetMotionMaster()->MovePoint(POINT_HOME_POSITION, ResizingGuardianPosition);
                    break;
                }
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
};

// 167915 - Cork Fizzlepop
struct npc_cork_fizzlepop_q59941 : public ScriptedAI
{
    npc_cork_fizzlepop_q59941(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        Unit* owner = me->GetOwner();
        if (!owner)
            return;

        Conversation* conversation = Conversation::CreateConversation(CONVERSATION_RESIZING_QUEST_ACCEPT, owner, *owner, owner->GetGUID(), nullptr, false);
        if (!conversation)
            return;

        conversation->AddActor(0, 0, owner->GetGUID());
        conversation->AddActor(ACTOR_LINDIE_RESIZING_QUEST, 1, ObjectGuid::Empty);
        conversation->AddActor(ACTOR_CORK_RESIZING_QUEST, 2, me->GetGUID());
        conversation->Start();

        _events.ScheduleEvent(EVENT_RESIZING_FOLLOW_PLAYER, 2s);
    }

    void MovementInform(uint32 uiType, uint32 uiId) override
    {
        if (uiType != POINT_MOTION_TYPE)
            return;

        if (uiId != 0)
            return;

        if (Unit* owner = me->GetOwner())
        {
            owner->CastSpell(owner, SPELL_UPDATE_PHASE_SHIFT);
            owner->RemoveAura(SPELL_SUMMON_CORK_FIZZLEPOP_GUARDIAN_Q59941);
        }
    }

    void SpellHit(WorldObject* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_PING_LINDIE_Q56034_Q59941)
            return;

        Unit* owner = me->GetOwner();
        if (!owner)
            return;

        Conversation* conversation = Conversation::CreateConversation(CONVERSATION_RESIZING_REPORT_BACK, owner, *owner, owner->GetGUID(), nullptr, false);
        if (!conversation)
            return;

        conversation->AddActor(0, 0, owner->GetGUID());
        conversation->AddActor(ACTOR_LINDIE_RESIZING_QUEST, 1, ObjectGuid::Empty);
        conversation->AddActor(ACTOR_CORK_RESIZING_QUEST, 2, me->GetGUID());
        conversation->Start();

        _events.ScheduleEvent(EVENT_RESIZING_RUN_HOME, 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_RESIZING_FOLLOW_PLAYER:
                {
                    if (Unit* owner = me->GetOwner())
                        me->GetMotionMaster()->MoveFollow(owner, 0.0f, float(M_PI / 4.0f));
                    break;
                }
                case EVENT_RESIZING_RUN_HOME:
                {
                    me->GetMotionMaster()->MovePoint(POINT_HOME_POSITION, ResizingGuardianPosition);
                    break;
                }
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
};

enum ReSizedBoarData
{
    EVENT_BOAR_GROW   = 1,
    EVENT_BOAR_MOVE   = 2,

    SPELL_GROW_Q56034 = 129310,

    SOUND_GROW_Q56034 = 157469
};

Position GiantBoarPosition = { 116.146f, -2430.48f, 90.508415f };

// 156736 - Wandering Boar
struct npc_re_sized_boar_q56034 : public ScriptedAI
{
    npc_re_sized_boar_q56034(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        _events.ScheduleEvent(EVENT_BOAR_GROW, 1s);
    }

    void MovementInform(uint32 uiType, uint32 uiId) override
    {
        if (uiType != POINT_MOTION_TYPE)
            return;

        if (uiId != POINT_HOME_POSITION)
            return;

        me->SetFacingTo(0.785398f);

        if (Unit* summoner = me->GetDemonCreator())
            summoner->CastSpell(summoner, SPELL_UPDATE_PHASE_SHIFT);

        me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BOAR_GROW:
                    me->CastSpell(me, SPELL_GROW_Q56034);
                    me->PlayDirectSound(SOUND_GROW_Q56034);
                    _events.ScheduleEvent(EVENT_BOAR_MOVE, 1s);
                    break;
                case EVENT_BOAR_MOVE:
                    me->SetWalk(false);
                    me->GetMotionMaster()->MovePoint(POINT_HOME_POSITION, GiantBoarPosition);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
};

// Spell 305749 - Summon Admiral Garrick Guardian
// Spell 326635 - Summon Cork (DNT)
class spell_summon_guardian_q56034_q59941 : public SpellScript
{
    // @TODO: drop after TARGET_UNK_142 impl

    void SelectTarget(WorldObject*& target)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        Player* player = caster->ToPlayer();
        if (!player)
            return;

        Creature* survivor = FindCreatureIgnorePhase(player, player->GetTeam() == ALLIANCE ? "lindie_springstock_plains" : "cork_fizzlepop_plains", 5.0f);
        if (!survivor)
            return;

        target = survivor;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_summon_guardian_q56034_q59941::SelectTarget, EFFECT_0, TARGET_DEST_NEARBY_ENTRY_OR_DB);
    }
};

enum ReSizingData
{
    NPC_WANDERING_BOAR                               = 156716,
    NPC_LINDIE_SPRINGSTOCK_GUARDIAN                  = 156749,
    NPC_CORK_FIZZLEPOP_GUARDIAN                      = 167915,

    QUEST_RE_SIZING_THE_SITUATION_ALLIANCE           = 56034,
    QUEST_RE_SIZING_THE_SITUATION_HORDE              = 59941,

    QUEST_OBJECTIVE_RE_SIZING_THE_SITUATION_ALLIANCE = 390101,
    QUEST_OBJECTIVE_RE_SIZING_THE_SITUATION_HORDE    = 397274,

    SPELL_RESIZER_HIT_ONE_Q56034_Q59941              = 305724,
    SPELL_RESIZER_HIT_TWO_Q56034_Q59941              = 305721,
    SPELL_RESIZER_HIT_THREE_Q56034                   = 305742,
    SPELL_RESIZING_Q59941                            = 325345,
    SPELL_RE_SIZER_OVERCHARGED_Q56034                = 325347
};

// 305716 - Re-Sizing
class spell_re_sizing_q56034 : public SpellScript
{
    SpellCastResult CheckCast()
    {
        if (!GetExplTargetUnit())
            return SPELL_FAILED_BAD_TARGETS;

        Creature* target = GetExplTargetUnit()->ToCreature();
        if (!target)
            return SPELL_FAILED_BAD_TARGETS;

        if (target->GetEntry() != NPC_WANDERING_BOAR)
            return SPELL_FAILED_BAD_TARGETS;

        return SPELL_CAST_OK;
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_re_sizing_q56034::CheckCast);
    }
};

// 305716 - Re-Sizing
class spell_re_sizing_aura_q56034 : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(
        {
            SPELL_RESIZER_HIT_ONE_Q56034_Q59941,
            SPELL_RESIZER_HIT_TWO_Q56034_Q59941,
            SPELL_PING_LINDIE_Q56034_Q59941,
        });
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Player* player = Object::ToPlayer(GetCaster());
        Creature* creature = Object::ToCreature(GetTarget());
        if (!player || !creature)
            return;

        switch (player->GetQuestObjectiveData(QUEST_RE_SIZING_THE_SITUATION_ALLIANCE, QUEST_OBJECTIVE_RE_SIZING_THE_SITUATION_ALLIANCE))
        {
            case 0:
                player->CastSpell(creature, SPELL_RESIZER_HIT_ONE_Q56034_Q59941, true);
                creature->DespawnOrUnsummon(2s);
                break;
            case 1:
                player->CastSpell(creature, SPELL_RESIZER_HIT_TWO_Q56034_Q59941, true);
                creature->DespawnOrUnsummon();
                break;
            case 2:
                player->CastSpell(creature, SPELL_RESIZER_HIT_THREE_Q56034, true);
                player->CastSpell(player, SPELL_PING_LINDIE_Q56034_Q59941, true);
                creature->DespawnOrUnsummon();
                break;
            default:
                break;
        }
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_re_sizing_aura_q56034::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 305724 - Resizer Hit
// 305721 - Resizer Hit
class spell_resizer_hit_one_two_q56034_q59941 : public SpellScript
{
    void HandleLaunch(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void HandleEffect(SpellEffIndex effIndex)
    {
        Player* player = Object::ToPlayer(GetCaster());
        if (!player)
            return;

        uint32 guardianID = player->GetTeam() == ALLIANCE ? NPC_LINDIE_SPRINGSTOCK_GUARDIAN : NPC_CORK_FIZZLEPOP_GUARDIAN;

        Creature* guardian = player->FindNearestCreatureWithOptions(10.0f, { .CreatureId = guardianID, .OwnerGuid = player->GetGUID() });
        if (!guardian)
            return;

        Conversation* conversation = Conversation::CreateConversation(GetSpellInfo()->GetEffect(effIndex).MiscValue, player, *player, player->GetGUID(), nullptr, false);
        if (!conversation)
            return;

        conversation->AddActor(0, 0, player->GetGUID());
        conversation->AddActor(ACTOR_LINDIE_RESIZING_QUEST, 1, player->GetTeam() == ALLIANCE ? guardian->GetGUID() : ObjectGuid::Empty);
        conversation->AddActor(ACTOR_CORK_RESIZING_QUEST, 2, player->GetTeam() == ALLIANCE ? ObjectGuid::Empty : guardian->GetGUID());
        conversation->Start();
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_resizer_hit_one_two_q56034_q59941::HandleLaunch, EFFECT_3, SPELL_EFFECT_CREATE_PRIVATE_CONVERSATION);
        OnEffectHitTarget += SpellEffectFn(spell_resizer_hit_one_two_q56034_q59941::HandleEffect, EFFECT_3, SPELL_EFFECT_CREATE_PRIVATE_CONVERSATION);
    }
};

// 305742 - Resizer Hit
class spell_resizer_hit_three_q56034 : public SpellScript
{
    void HandleLaunch(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void HandleEffect(SpellEffIndex effIndex)
    {
        Player* player = Object::ToPlayer(GetCaster());
        if (!player)
            return;

        uint32 guardianID = player->GetTeam() == ALLIANCE ? NPC_LINDIE_SPRINGSTOCK_GUARDIAN : NPC_CORK_FIZZLEPOP_GUARDIAN;

        Creature* guardian = player->FindNearestCreatureWithOptions(10.0f, { .CreatureId = guardianID, .OwnerGuid = player->GetGUID() });
        if (!guardian)
            return;

        Conversation* conversation = Conversation::CreateConversation(GetSpellInfo()->GetEffect(effIndex).MiscValue, player, *player, player->GetGUID(), nullptr, false);
        if (!conversation)
            return;

        conversation->AddActor(0, 0, player->GetGUID());
        conversation->AddActor(ACTOR_LINDIE_RESIZING_QUEST, 1, player->GetTeam() == ALLIANCE ? guardian->GetGUID() : ObjectGuid::Empty);
        conversation->AddActor(ACTOR_CORK_RESIZING_QUEST, 2, player->GetTeam() == ALLIANCE ? ObjectGuid::Empty : guardian->GetGUID());
        conversation->Start();
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_resizer_hit_three_q56034::HandleLaunch, EFFECT_4, SPELL_EFFECT_CREATE_PRIVATE_CONVERSATION);
        OnEffectHitTarget += SpellEffectFn(spell_resizer_hit_three_q56034::HandleEffect, EFFECT_4, SPELL_EFFECT_CREATE_PRIVATE_CONVERSATION);
    }
};

// 325346 - Re-Sizing
class spell_re_sizing_q59941 : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(
        {
            SPELL_RESIZING_Q59941,
            SPELL_RE_SIZER_OVERCHARGED_Q56034,
            SPELL_PING_LINDIE_Q56034_Q59941,
        });
    }

    SpellCastResult CheckCast()
    {
        if (!GetExplTargetUnit())
            return SPELL_FAILED_BAD_TARGETS;

        Creature* target = GetExplTargetUnit()->ToCreature();
        if (!target)
            return SPELL_FAILED_BAD_TARGETS;

        if (target->GetEntry() != NPC_WANDERING_BOAR)
            return SPELL_FAILED_BAD_TARGETS;

        return SPELL_CAST_OK;
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Player* player = Object::ToPlayer(GetCaster());
        Creature* creature = Object::ToCreature(GetHitUnit());
        if (!player || !creature)
            return;

        switch (player->GetQuestObjectiveData(QUEST_RE_SIZING_THE_SITUATION_HORDE, QUEST_OBJECTIVE_RE_SIZING_THE_SITUATION_HORDE))
        {
            case 0:
            case 1:
                player->CastSpell(creature, SPELL_RESIZING_Q59941, true);
                break;
            case 2:
                player->CastSpell(creature, SPELL_RE_SIZER_OVERCHARGED_Q56034, true);
                player->CastSpell(player, SPELL_PING_LINDIE_Q56034_Q59941, true);
                creature->DespawnOrUnsummon(3s);
                break;
            default:
                break;
        }
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_re_sizing_q59941::CheckCast);
        OnEffectHitTarget += SpellEffectFn(spell_re_sizing_q59941::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 325345 - Re-Sizing
class spell_re_sizing_aura_q59941 : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(
        {
            SPELL_RESIZER_HIT_ONE_Q56034_Q59941,
            SPELL_RESIZER_HIT_TWO_Q56034_Q59941
        });
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Player* player = Object::ToPlayer(GetCaster());
        Creature* creature = Object::ToCreature(GetTarget());
        if (!player || !creature)
            return;

        switch (player->GetQuestObjectiveData(QUEST_RE_SIZING_THE_SITUATION_HORDE, QUEST_OBJECTIVE_RE_SIZING_THE_SITUATION_HORDE))
        {
            case 0:
                player->CastSpell(creature, SPELL_RESIZER_HIT_ONE_Q56034_Q59941, true);
                creature->DespawnOrUnsummon(2s);
                break;
            case 1:
                player->CastSpell(creature, SPELL_RESIZER_HIT_TWO_Q56034_Q59941, true);
                creature->DespawnOrUnsummon();
                break;
            default:
                break;
        }
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_re_sizing_aura_q59941::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 325368 - Re-sizer Slaughter (DNT)
class spell_re_sizer_slaughter : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(
        {
            SPELL_UPDATE_PHASE_SHIFT
        });
    }

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(nullptr, SPELL_UPDATE_PHASE_SHIFT);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectRemoveFn(spell_re_sizer_slaughter::OnApply, EFFECT_0, SPELL_AURA_PLAY_SCENE, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_re_sizer_slaughter::OnApply, EFFECT_0, SPELL_AURA_PLAY_SCENE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 56034 - Re-sizing the Situation "Alliance"
// 59941 - Re-sizing the Situation "Horde"
class quest_resizing_the_situation : public QuestScript
{
public:
    quest_resizing_the_situation(char const* script) : QuestScript(script) { }

    void HandleQuestStatusChange(Player* player, QuestStatus newStatus, uint32 SummonSpell)
    {
        switch (newStatus)
        {
            case QUEST_STATUS_INCOMPLETE:
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                player->CastSpell(player, SummonSpell);
                break;
            case QUEST_STATUS_NONE:
                player->RemoveAura(SummonSpell);
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                break;
            default:
                break;
        }
    }
};

// 56034 - Re-sizing the Situation "Alliance"
class quest_resizing_the_situation_alliance : public quest_resizing_the_situation
{
public:
    quest_resizing_the_situation_alliance() : quest_resizing_the_situation("quest_resizing_the_situation_alliance") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        HandleQuestStatusChange(player, newStatus, SPELL_SUMMON_LINDIE_SPRINGSTOCK_GUARDIAN_Q56034);
    }
};

// 59941 - Re-sizing the Situation "Horde"
class quest_resizing_the_situation_horde : public quest_resizing_the_situation
{
public:
    quest_resizing_the_situation_horde() : quest_resizing_the_situation("quest_resizing_the_situation_horde") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        HandleQuestStatusChange(player, newStatus, SPELL_SUMMON_CORK_FIZZLEPOP_GUARDIAN_Q59941);
    }
};

enum QuestRideBoar
{
    NPC_ALLIANCE_CAPTAIN                            = 174955,
    NPC_HENRY_GARRICK_PRISONER                      = 156799,

    SPELL_SUMMON_DARKMAUL_PLAINS_QUESTGIVERS_SUMMON = 305779,
    SPELL_SUMMON_DARKMAUL_PLAINS_QUESTGIVERS_AURA   = 305776,
    SPELL_PING_GARRICK_TORGOK                       = 316982,
    SPELL_REUNION_DNT_ALLIANCE                      = 305893,
    SPELL_RITUAL_SCENE_OGRE_CITADEL_DNT             = 321693,
    SPELL_RITUAL_SCENE_HRUN_BEAM_DNT                = 321692,
    SPELL_RITUAL_SCENE_HARPY_BEAM_DNT               = 321691,
    SPELL_RITUAL_SCENE_MAIN_BEAM_DNT                = 321690
};

static constexpr Position ReDeatherAbandonTeleportPos = { 102.3f, -2422.5f, 90.1f, 0.764454185962677001f };

// 55879 - Ride of the Scientifically Enhanced Boar
class quest_ride_of_the_scientifically_enhanced_boar : public QuestScript
{
public:
    quest_ride_of_the_scientifically_enhanced_boar() : QuestScript("quest_ride_of_the_scientifically_enhanced_boar") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        switch (newStatus)
        {
            case QUEST_STATUS_INCOMPLETE:
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                player->CastSpell(player, SPELL_SUMMON_DARKMAUL_PLAINS_QUESTGIVERS_SUMMON);
                break;
            case QUEST_STATUS_COMPLETE:
                player->CombatStop();
                player->CastSpell(player, SPELL_PING_GARRICK_TORGOK);
                break;
            case QUEST_STATUS_REWARDED:
                player->CastSpell(player, SPELL_REUNION_DNT_ALLIANCE);
                player->CastSpell(player, SPELL_RITUAL_SCENE_OGRE_CITADEL_DNT);
                player->CastSpell(player, SPELL_RITUAL_SCENE_HRUN_BEAM_DNT);
                player->CastSpell(player, SPELL_RITUAL_SCENE_HARPY_BEAM_DNT);
                player->CastSpell(player, SPELL_RITUAL_SCENE_MAIN_BEAM_DNT);
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                break;
            case QUEST_STATUS_NONE:
                player->RemoveAura(SPELL_RITUAL_SCENE_OGRE_CITADEL_DNT);
                player->RemoveAura(SPELL_RITUAL_SCENE_HRUN_BEAM_DNT);
                player->RemoveAura(SPELL_RITUAL_SCENE_HARPY_BEAM_DNT);
                player->RemoveAura(SPELL_RITUAL_SCENE_MAIN_BEAM_DNT);
                player->RemoveAura(SPELL_SUMMON_DARKMAUL_PLAINS_QUESTGIVERS_AURA);
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                player->NearTeleportTo(ReDeatherAbandonTeleportPos);
                break;
            default:
                break;
        }
    }
};

enum SceneOgreRuinsRideBoar
{
    QUEST_RIDE_ENHANCED_BOAR            = 55879,
    QUEST_RIDE_BOAR_OBJECTIVE_TWO       = 396499,
    QUEST_RIDE_BOAR_OBJECTIVE_TWO_MAX   = 8,

    SPELL_ENHANCED_BOAR_TRAMPLE         = 305557,
    SPELL_ENHANCED_BOAR_CHARGE          = 321627,
    SPELL_ENHANCED_BOAR_KILL_CREDIT     = 321668,
    SPELL_ENHANCED_BOAR_PING_VEHICLE    = 305559,
    SPELL_ENHANCED_BOAR_CHARGE_CONVO    = 305815,
    SPELL_ENHANCED_BOAR_KNOCKBACK       = 306356,
    SPELL_ENHANCED_BOAR_KNOCKBACK_HINT  = 306357
};

// Script scene for Ride of the Scientifically Enhanced Boar quest
class scene_darkmaul_plains_skeleton_army_alliance : public SceneScript
{
public:
    scene_darkmaul_plains_skeleton_army_alliance() : SceneScript("scene_darkmaul_plains_skeleton_army_alliance") { }

    void OnSceneTriggerEvent(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/, std::string const& triggerName) override
    {
        if (triggerName == "Trampling Time")
        {
            player->CastSpell(player, SPELL_ENHANCED_BOAR_TRAMPLE, true);
            if (Unit* boar = player->GetVehicleBase())
                boar->CastSpell(boar, SPELL_ENHANCED_BOAR_CHARGE, true);
        }
        else if (triggerName == "Big Kill Credit")
        {
            player->CastSpell(player, SPELL_ENHANCED_BOAR_KILL_CREDIT, true);

            if (player->GetQuestObjectiveData(QUEST_RIDE_ENHANCED_BOAR, QUEST_RIDE_BOAR_OBJECTIVE_TWO) == QUEST_RIDE_BOAR_OBJECTIVE_TWO_MAX)
                player->CastSpell(player, SPELL_ENHANCED_BOAR_PING_VEHICLE);
        }
        else if (triggerName == "Conversation")
        {
            player->CastSpell(player, SPELL_ENHANCED_BOAR_CHARGE_CONVO, true);
        }
        else if (triggerName == "Knockback")
        {
            player->CastSpell(player, SPELL_ENHANCED_BOAR_KNOCKBACK, true);
        }
        else if (triggerName == "Hint")
        {
            player->CastSpell(player, SPELL_ENHANCED_BOAR_KNOCKBACK_HINT, true);
        }
    }
};

// Spell 305779 - Summon Darkmaul Plains Questgivers (DNT)
class spell_summon_darkmaul_plains_questgivers_q55879 : public SpellScript
{
    // @TODO: drop after TARGET_UNK_142 impl

    void SelectTarget(WorldObject*& target)
    {
        Player* player = Object::ToPlayer(GetCaster());
        if (!player)
            return;

        Creature* survivor = FindCreatureIgnorePhase(player, "captain_garrick_plains", 5.0f);
        if (!survivor)
            return;

        target = survivor;
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_summon_darkmaul_plains_questgivers_q55879::SelectTarget, EFFECT_0, TARGET_DEST_NEARBY_ENTRY_OR_DB);
    }
};

enum SpellRidingGiantBoar
{
    SPELL_RIDING_GIANT_BOAR_305068 = 305068,
    SPELL_RIDING_GIANT_BOAR_321670 = 321670
};

// 173426 - Riding Giant Boar
class spell_riding_giant_boar_q55879 : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo(
        {
            SPELL_RIDING_GIANT_BOAR_305068,
            SPELL_RIDING_GIANT_BOAR_321670,
            SPELL_UPDATE_PHASE_SHIFT
        });
    }

    void OnAuraRemoveHandler(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Player* player = Object::ToPlayer(GetCaster());
        if (!player)
            return;

        player->RemoveAura(SPELL_RIDING_GIANT_BOAR_305068);
        player->RemoveAura(SPELL_RIDING_GIANT_BOAR_321670);
        player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_riding_giant_boar_q55879::OnAuraRemoveHandler, EFFECT_0, SPELL_AURA_CONTROL_VEHICLE, AURA_EFFECT_HANDLE_REAL);
    }
};

enum SpellKnockbackHint
{
    ACTOR_ALLIANCE_CAPTAIN = 71372
};

// 305742 - Resizer Hit
class spell_knockback_hint_q56034 : public SpellScript
{
    void HandleLaunch(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void HandleEffect(SpellEffIndex effIndex)
    {
        Player* player = Object::ToPlayer(GetCaster());
        if (!player)
            return;

        Creature* garrick = player->FindNearestCreatureWithOptions(10.0f, { .CreatureId = NPC_ALLIANCE_CAPTAIN, .OwnerGuid = player->GetGUID() });
        if (!garrick)
            return;

        Conversation* conversation = Conversation::CreateConversation(GetSpellInfo()->GetEffect(effIndex).MiscValue, player, *player, player->GetGUID(), nullptr, false);
        if (!conversation)
            return;

        conversation->AddActor(ACTOR_ALLIANCE_CAPTAIN, 0, garrick->GetGUID());
        conversation->Start();
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_knockback_hint_q56034::HandleLaunch, EFFECT_0, SPELL_EFFECT_CREATE_PRIVATE_CONVERSATION);
        OnEffectHitTarget += SpellEffectFn(spell_knockback_hint_q56034::HandleEffect, EFFECT_0, SPELL_EFFECT_CREATE_PRIVATE_CONVERSATION);
    }
};

enum CaptainGarrickGiantBoar
{
    ACTION_EXIT_BOAR                                        = 1,

    ACTOR_HENRY_GARRICK_PRISONER                            = 78493,

    CONVERSATION_CAPTAIN_GARRICK_RIDE_BOAR_QUEST_ACCEPT     = 12090,

    CONVERSATION_CAPTAIN_GARRICK_RIDE_BOAR_QUEST_HENRY      = 15615,
    CONVERSATION_CAPTAIN_GARRICK_RIDE_BOAR_QUEST_EXIT       = 12092,

    EVENT_CAPTAIN_GARRICK_RIDE_BOAR                         = 1,
    EVENT_CAPTAIN_GARRICK_RIDE_BOAR_CHECK_OWNER             = 2,
    EVENT_CAPTAIN_GARRICK_RIDE_BOAR_TALK_TO_HENRY           = 3,
    EVENT_CAPTAIN_GARRICK_RIDE_BOAR_HENRY_DESPAWN           = 4,
    EVENT_CAPTAIN_GARRICK_RIDE_BOAR_EXIT_BOAR_CONVERSATION  = 5,

    NPC_GIANT_BOAR                                          = 156267,

    PHASE_SEE_TORGOK                                        = 14663,

    POINT_HENRY_POSITION                                    = 0,

    SPELL_PING_GARRICK_TO_RIDE_BOAR                         = 316984,
    SPELL_RIDE_VEHICLE_CAPTIAN_BOAR                         = 63315
};

Position MoveToPrisonerPosition = { 232.16145f, -2292.5347f, 80.91198f };

// 174955 - Captain Garrick
struct npc_captain_garrick_q55879 : public ScriptedAI
{
    npc_captain_garrick_q55879(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        Player* player = Object::ToPlayer(me->GetOwner());
        if (!player)
            return;

        Conversation* conversation = Conversation::CreateConversation(CONVERSATION_CAPTAIN_GARRICK_RIDE_BOAR_QUEST_ACCEPT, player, *player, player->GetGUID(), nullptr, false);
        if (!conversation)
            return;

        conversation->AddActor(0, 0, player->GetGUID());
        conversation->AddActor(ACTOR_ALLIANCE_CAPTAIN, 1, me->GetGUID());
        conversation->Start();

        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->MoveFollow(player, 0.0f, float(M_PI / 4.0f));
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (me->GetHealth() <= damage)
            damage = me->GetHealth() - 1;
    }

    void SpellHit(WorldObject* /*caster*/, SpellInfo const* spellInfo) override
    {
        switch (spellInfo->Id)
        {
            case SPELL_PING_GARRICK_TO_RIDE_BOAR:
            {
                Unit* owner = me->GetOwner();
                if (!owner)
                    break;

                PhasingHandler::InheritPhaseShift(me, owner);
                PhasingHandler::ResetPhaseShift(me);

                _events.ScheduleEvent(EVENT_CAPTAIN_GARRICK_RIDE_BOAR, 2s);
                break;
            }
            case SPELL_ENHANCED_BOAR_PING_VEHICLE:
            {
                PhasingHandler::AddPhase(me, PHASE_SEE_TORGOK, true);
                _events.ScheduleEvent(EVENT_CAPTAIN_GARRICK_RIDE_BOAR_EXIT_BOAR_CONVERSATION, 500ms);
                break;
            }
            case SPELL_PING_GARRICK_TORGOK:
            {
                Player* player = Object::ToPlayer(me->GetOwner());
                if (!player)
                    break;

                Creature* henry = FindCreatureIgnorePhase(me, "henry_garrick_ogre_ruins_prisoner");
                if (!henry)
                    break;

                Creature* henryPersonal = henry->SummonPersonalClone(henry->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
                if (!henryPersonal)
                    break;

                me->SetReactState(REACT_AGGRESSIVE);
                _henryGUID = henryPersonal->GetGUID();
                _events.ScheduleEvent(EVENT_CAPTAIN_GARRICK_RIDE_BOAR_TALK_TO_HENRY, 1s);
                break;
            }
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CAPTAIN_GARRICK_RIDE_BOAR:
                {
                    if (Unit* owner = me->GetOwner())
                    {
                        Creature* boar = owner->FindNearestCreatureWithOptions(10.0f, { .CreatureId = NPC_GIANT_BOAR, .OwnerGuid = owner->GetGUID() });
                        if (!boar)
                            return;

                        boar->SetControlled(false, UNIT_STATE_ROOT);
                        me->CastSpell(boar, SPELL_RIDE_VEHICLE_CAPTIAN_BOAR);
                    }
                    break;
                }
                case EVENT_CAPTAIN_GARRICK_RIDE_BOAR_TALK_TO_HENRY:
                {
                    Player* player = Object::ToPlayer(me->GetOwner());
                    if (!player)
                        break;

                    Conversation* conversation = Conversation::CreateConversation(CONVERSATION_CAPTAIN_GARRICK_RIDE_BOAR_QUEST_HENRY, player, *player, player->GetGUID(), nullptr, false);
                    if (!conversation)
                        break;

                    conversation->AddActor(ACTOR_ALLIANCE_CAPTAIN, 0, me->GetGUID());
                    conversation->AddActor(ACTOR_HENRY_GARRICK_PRISONER, 1, _henryGUID);
                    conversation->Start();

                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MovePoint(POINT_HENRY_POSITION, MoveToPrisonerPosition);
                    _events.ScheduleEvent(EVENT_CAPTAIN_GARRICK_RIDE_BOAR_HENRY_DESPAWN, 18s);
                    break;
                }
                case EVENT_CAPTAIN_GARRICK_RIDE_BOAR_HENRY_DESPAWN:
                {
                    me->DespawnOrUnsummon();
                    if (Creature* henry = ObjectAccessor::GetCreature(*me, _henryGUID))
                        henry->DespawnOrUnsummon();

                    Player* player = Object::ToPlayer(me->GetOwner());
                    if (!player)
                        break;
                    player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                    break;
                }
                case EVENT_CAPTAIN_GARRICK_RIDE_BOAR_EXIT_BOAR_CONVERSATION:
                {
                    Player* player = Object::ToPlayer(me->GetOwner());
                    if (!player)
                        break;

                    Conversation* conversation = Conversation::CreateConversation(CONVERSATION_CAPTAIN_GARRICK_RIDE_BOAR_QUEST_EXIT, player, *player, player->GetGUID(), nullptr, false);
                    if (!conversation)
                        break;

                    conversation->AddActor(0, 0, player->GetGUID());
                    conversation->AddActor(ACTOR_ALLIANCE_CAPTAIN, 1, me->GetGUID());
                    conversation->Start();
                    break;
                }
                default:
                    break;
            }
        }

        UpdateVictim();
    }
private:
    EventMap _events;
    ObjectGuid _henryGUID;
};

enum GiantBoar
{
    EVENT_GIANT_BOAR_SIZE_ONE           = 1,
    EVENT_GIANT_BOAR_SIZE_TWO           = 2,
    EVENT_GIANT_BOAR_SIZE_THREE         = 3,
    EVENT_GIANT_BOAR_SIZE_FOUR          = 4,
    EVENT_GIANT_BOAR_EJECT_PASSENGERS   = 5,
    EVENT_GIANT_BOAR_UNROOT             = 6,

    SOUND_ENLARGE_BOAR                  = 157516,
    SOUND_SHRINK_BOAR                   = 157517,

    VEHICLE_BOAR_SEAT_ONE               = 1
};

// 156267 - Giant Boar
struct npc_giant_boar_vehicle_q55879 : public VehicleAI
{
    npc_giant_boar_vehicle_q55879(Creature* creature) : VehicleAI(creature), _endOfScene(false)
    {
        me->SetOrientation(0.844224f);
    }

    void JustAppeared() override
    {
        me->SetSpeed(MOVE_RUN, 14.0f);
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (apply && passenger->IsPlayer())
        {
            me->SetControlled(true, UNIT_STATE_ROOT);
            passenger->SetMovedUnit(me);
            passenger->CastSpell(passenger, SPELL_PING_GARRICK_TO_RIDE_BOAR); // Ping Garrick to ride Boar (DNT)
            passenger->CastSpell(passenger, SPELL_UPDATE_PHASE_SHIFT);
        }
        else if (apply && passenger->IsCreature())
        {
            passenger->ChangeSeat(VEHICLE_BOAR_SEAT_ONE);
        }
    }

    void SpellHit(WorldObject* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_ENHANCED_BOAR_PING_VEHICLE)
        {
            me->HandleEmoteCommand(EMOTE_ONESHOT_CUSTOM_SPELL_01);
            me->SetControlled(true, UNIT_STATE_ROOT);
            me->CastSpell(me, SPELL_ENHANCED_BOAR_CHARGE);
            _endOfScene = true;
            _events.ScheduleEvent(EVENT_GIANT_BOAR_SIZE_ONE, 4s);

            if (Unit* owner = me->GetOwner())
                owner->CastSpell(owner, SPELL_UPDATE_PHASE_SHIFT);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_endOfScene)
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_GIANT_BOAR_SIZE_ONE:
                    me->PlayDirectSound(SOUND_ENLARGE_BOAR);
                    me->SetObjectScale(1.2f);
                    _events.ScheduleEvent(EVENT_GIANT_BOAR_SIZE_TWO, 1000ms);
                    break;
                case EVENT_GIANT_BOAR_SIZE_TWO:
                    me->PlayDirectSound(SOUND_SHRINK_BOAR);
                    me->SetObjectScale(0.7f);
                    _events.ScheduleEvent(EVENT_GIANT_BOAR_SIZE_THREE, 1000ms);
                    break;
                case EVENT_GIANT_BOAR_SIZE_THREE:
                    me->PlayDirectSound(SOUND_ENLARGE_BOAR);
                    me->SetObjectScale(1.2f);
                    _events.ScheduleEvent(EVENT_GIANT_BOAR_SIZE_FOUR, 500ms);
                    break;
                case EVENT_GIANT_BOAR_SIZE_FOUR:
                    me->PlayDirectSound(SOUND_SHRINK_BOAR);
                    me->SetObjectScale(0.1f);
                    _events.ScheduleEvent(EVENT_GIANT_BOAR_EJECT_PASSENGERS, 500ms);
                    break;
                case EVENT_GIANT_BOAR_EJECT_PASSENGERS:
                    me->RemoveAllAuras();
                    _events.ScheduleEvent(EVENT_GIANT_BOAR_UNROOT, 500ms);
                    break;
                case EVENT_GIANT_BOAR_UNROOT:
                    me->SetControlled(false, UNIT_STATE_ROOT);
                    break;
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
    bool _endOfScene;
};

enum TorgokData
{
    EVENT_CAST_SPIRIT_BOLT              = 1,
    EVENT_CAST_SOUL_GRASP               = 2,

    SPELL_SPIRIT_BOLT                   = 319294,
    SPELL_SOUL_GRASP                    = 319298
};

// 162817 - Torgok
struct npc_torgok_q55879 : public ScriptedAI
{
    npc_torgok_q55879(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        Talk(SAY_AGGRO, who);

        _events.ScheduleEvent(EVENT_CAST_SPIRIT_BOLT, 4s);
        _events.ScheduleEvent(EVENT_CAST_SOUL_GRASP, 14s);
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH, killer);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CAST_SPIRIT_BOLT:
                    DoCastVictim(SPELL_SPIRIT_BOLT);
                    _events.ScheduleEvent(EVENT_CAST_SPIRIT_BOLT, 6s);
                    break;
                case EVENT_CAST_SOUL_GRASP:
                    DoCastAOE(SPELL_SOUL_GRASP);
                    _events.ScheduleEvent(EVENT_CAST_SOUL_GRASP, 14s);
                    break;
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
};

enum PrisonerQuest55879
{
    PATH_PRISONER_TO_GROUND = 80000230
};

// 156799 - Henry Garrick
// 167126 - Shuja Grimaxe
struct npc_prisoner_q55879_private : public ScriptedAI
{
    npc_prisoner_q55879_private(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
    }

    void JustAppeared() override
    {
        me->RemoveAllAuras();
        me->GetMotionMaster()->MovePath(PATH_PRISONER_TO_GROUND, false);
    }
};

CreatureAI* PrisonerQ55879Selector(Creature* creature)
{
    if (creature->IsPrivateObject())
        return new npc_prisoner_q55879_private(creature);
    else
        return new NullCreatureAI(creature);
}

enum TheReDeather
{
    CONVERSATION_ACCEPT_RE_DEATHER_QUEST    = 14525,
    CONVERSATION_RE_DEATHER_EXPLODE         = 14526,

    NPC_HORDE_WARRIOR                       = 167146,
    NPC_SHUJA_GRIMAXE_PRISONER              = 167126,

    QUEST_RE_DEATHER                        = 59942,

    OBJECTIVE_RE_DEATHER_CADAVERS_KILLED    = 397279,

    RE_DEATHER_CADAVERS_KILLED_MAX          = 8,

    SPELL_REUNION_DNT_HORDE                 = 326678,
    SPELL_RE_DEATHER_TEMP_OBJECTIVE_CHECK   = 325394,
    SPELL_RE_DEATHER_ROUGH_LANDING_DNT      = 325401,
    SPELL_RE_DEATHER_SUMMON_GRIMAXE         = 325429
};

// 59942 - The Re-Deather
class quest_the_re_deather : public QuestScript
{
public:
    quest_the_re_deather() : QuestScript("quest_the_re_deather") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        switch (newStatus)
        {
            case QUEST_STATUS_INCOMPLETE:
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                Conversation::CreateConversation(CONVERSATION_ACCEPT_RE_DEATHER_QUEST, player, *player, player->GetGUID(), nullptr);
                break;
            case QUEST_STATUS_COMPLETE:
                player->CombatStop();
                player->CastSpell(player, SPELL_PING_GARRICK_TORGOK);
                break;
            case QUEST_STATUS_REWARDED:
                player->CastSpell(player, SPELL_REUNION_DNT_HORDE);
                player->CastSpell(player, SPELL_RITUAL_SCENE_OGRE_CITADEL_DNT);
                player->CastSpell(player, SPELL_RITUAL_SCENE_HRUN_BEAM_DNT);
                player->CastSpell(player, SPELL_RITUAL_SCENE_HARPY_BEAM_DNT);
                player->CastSpell(player, SPELL_RITUAL_SCENE_MAIN_BEAM_DNT);
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                break;
            case QUEST_STATUS_NONE:
            {
                player->CastSpell(player, SPELL_RITUAL_SCENE_OGRE_CITADEL_DNT);
                player->RemoveAura(SPELL_RE_DEATHER_SUMMON_GRIMAXE);
                player->RemoveAura(SPELL_RITUAL_SCENE_HRUN_BEAM_DNT);
                player->RemoveAura(SPELL_RITUAL_SCENE_HARPY_BEAM_DNT);
                player->RemoveAura(SPELL_RITUAL_SCENE_MAIN_BEAM_DNT);
                player->RemoveAura(SPELL_RE_DEATHER_TEMP_OBJECTIVE_CHECK);
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                player->NearTeleportTo(ReDeatherAbandonTeleportPos);
                break;
            }
            default:
                break;
        }
    }
};

// 2489
class scene_darkmaul_plains_skeleton_army_horde : public SceneScript
{
public:
    scene_darkmaul_plains_skeleton_army_horde() : SceneScript("scene_darkmaul_plains_skeleton_army_horde") { }

    void OnSceneTriggerEvent(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/, std::string const& triggerName) override
    {
        if (triggerName == "Big Kill Credit")
        {
            player->CastSpell(player, SPELL_ENHANCED_BOAR_KILL_CREDIT, true);

            if (player->GetQuestObjectiveData(QUEST_RE_DEATHER, OBJECTIVE_RE_DEATHER_CADAVERS_KILLED) == RE_DEATHER_CADAVERS_KILLED_MAX)
            {
                player->CastSpell(player, SPELL_ENHANCED_BOAR_PING_VEHICLE); // Ping Vehicle
                player->CastSpell(player, SPELL_RE_DEATHER_TEMP_OBJECTIVE_CHECK); // Temp Objective Check
                Conversation::CreateConversation(CONVERSATION_RE_DEATHER_EXPLODE, player, *player, player->GetGUID(), nullptr);
            }
        }
        else if (triggerName == "Conversation")
        {
            player->CastSpell(player, SPELL_ENHANCED_BOAR_CHARGE_CONVO, true); // Does nothing but it's blizzlike
        }
        else if (triggerName == "Teleport")
        {
            player->CastSpell(player, SPELL_RE_DEATHER_ROUGH_LANDING_DNT);
        }
    }

    void OnSceneComplete(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
    }
};

enum GrimaxeReDeather
{
    ACTOR_SHUJA_GRIMAXE_PRISONER                        = 76004,
    ACTOR_WARLORD_GRIMAXE_Q59942                        = 76357,
    ACTOR_SHUJA_GRIMAXE_FREED                           = 78501,

    CONVERSATION_WARLORD_GRIMAXE_SPAWN_Q59942           = 14527,
    CONVERSATION_WARLORD_GRIMAXE_QUEST_COMPLETE_Q59942  = 15618
};

// 167146 - Warlord Grimaxe
struct npc_warlord_grimaxe_q59942 : public ScriptedAI
{
    npc_warlord_grimaxe_q59942(Creature* creature) : ScriptedAI(creature)
    {
        me->SetUnitFlag(UNIT_FLAG_PLAYER_CONTROLLED);
    }

    void JustAppeared() override
    {
        Player* player = Object::ToPlayer(me->GetOwner());
        if (!player)
            return;

        Creature* shuja = FindCreatureIgnorePhase(me, "shuja_grimaxe_ogre_ruins_prisoner");
        if (!shuja)
            return;

        Conversation* conversation = Conversation::CreateConversation(CONVERSATION_WARLORD_GRIMAXE_SPAWN_Q59942, player, *player, player->GetGUID(), nullptr, false);
        if (!conversation)
            return;

        conversation->AddActor(ACTOR_SHUJA_GRIMAXE_PRISONER, 0, shuja->GetGUID());
        conversation->AddActor(ACTOR_WARLORD_GRIMAXE_Q59942, 1, me->GetGUID());
        conversation->Start();

        me->GetMotionMaster()->MoveFollow(player, 0.0f, float(M_PI / 4.0f));
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (me->GetHealth() <= damage)
            damage = me->GetHealth() - 1;
    }

    void SpellHit(WorldObject* /*caster*/, SpellInfo const* spellInfo) override
    {
        switch (spellInfo->Id)
        {
            case SPELL_PING_GARRICK_TORGOK:
            {
                Player* player = Object::ToPlayer(me->GetOwner());
                if (!player)
                    break;

                Creature* shuja = FindCreatureIgnorePhase(me, "shuja_grimaxe_ogre_ruins_prisoner");
                if (!shuja)
                    break;

                Creature* shujaPersonal = shuja->SummonPersonalClone(shuja->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
                if (!shujaPersonal)
                    break;

                me->SetReactState(REACT_AGGRESSIVE);
                _shujaGUID = shujaPersonal->GetGUID();
                _events.ScheduleEvent(EVENT_CAPTAIN_GARRICK_RIDE_BOAR_TALK_TO_HENRY, 1s);
                break;
            }
            default:
                break;
        }
    }

    void OnDespawn() override
    {
        if (Creature* shuja = ObjectAccessor::GetCreature(*me, _shujaGUID))
            shuja->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CAPTAIN_GARRICK_RIDE_BOAR_TALK_TO_HENRY:
                {
                    Player* player = Object::ToPlayer(me->GetOwner());
                    if (!player)
                        break;

                    Conversation* conversation = Conversation::CreateConversation(CONVERSATION_WARLORD_GRIMAXE_QUEST_COMPLETE_Q59942, player, *player, player->GetGUID(), nullptr, false);
                    if (!conversation)
                        break;

                    conversation->AddActor(ACTOR_WARLORD_GRIMAXE_Q59942, 0, me->GetGUID());
                    conversation->AddActor(ACTOR_SHUJA_GRIMAXE_FREED, 1, _shujaGUID);
                    conversation->Start();

                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MovePoint(POINT_HENRY_POSITION, MoveToPrisonerPosition);
                    _events.ScheduleEvent(EVENT_CAPTAIN_GARRICK_RIDE_BOAR_HENRY_DESPAWN, 22s);
                    break;
                }
                case EVENT_CAPTAIN_GARRICK_RIDE_BOAR_HENRY_DESPAWN:
                {
                    me->DespawnOrUnsummon();
                    if (Creature* shuja = ObjectAccessor::GetCreature(*me, _shujaGUID))
                        shuja->DespawnOrUnsummon();

                    Player* player = Object::ToPlayer(me->GetOwner());
                    if (!player)
                        break;
                    player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                    break;
                }
                default:
                    break;
            }
        }

        UpdateVictim();
    }
private:
    EventMap _events;
    ObjectGuid _shujaGUID;
};

// ***************************************************************
// * Scripting in this section occurs between Ogre Ruins and Pit *
// ***************************************************************

enum WestwardBound
{
    NPC_BJORN_STOUTHANDS_PIT_ONE    = 156891,
    NPC_ALARIA_PIT_ONE              = 156803,
    NPC_LANAJORDAN_PIT_ONE          = 167225,
    NPC_WONSA_PIT_ONE               = 167226
};

static constexpr Position BjornWestwardBoundRuinsPos = { 192.181f, -2311.44f, 80.6975f, 3.368485450744628906f };
static constexpr Position AlariaWestwardBoundRuinsPos = { 190.953f, -2308.32f, 80.6586f, 2.984513044357299804f };
static constexpr Position LanaWestwardBoundRuinsPos = { 160.486f, -2307.31f, 84.053f, 2.932153224945068359f };
static constexpr Position WonsaWestwardBoundRuinsPos = { 160.431f, -2310.11f, 84.4598f, 3.03687286376953125f };

// 55965 - Quest Westward Bound "Alliance"
// 59948 - Quest Westward Bound "Horde"
class quest_westward_bound : public QuestScript
{
public:
    quest_westward_bound(char const* script) : QuestScript(script) { }

    void HandleQuestStatusChange(Player* player, QuestStatus newStatus, std::string_view creatureStringOne, std::string_view creatureStringTwo, uint32 questEnderEntry, uint32 questEnderCompanionEntry, Position questGiverPos, Position companionPos)
    {
        switch (newStatus)
        {
            case QUEST_STATUS_INCOMPLETE:
            {
                Creature* questEnder = FindCreatureIgnorePhase(player, creatureStringOne, 125.0f);
                if (!questEnder)
                    return;

                Creature* questEnderCompanion = FindCreatureIgnorePhase(player, creatureStringTwo, 125.0f);
                if (!questEnderCompanion)
                    return;

                questEnder->SummonPersonalClone(questGiverPos, TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
                questEnderCompanion->SummonPersonalClone(companionPos, TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);

                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);
                break;
            }
            case QUEST_STATUS_NONE:
            {
                player->CastSpell(player, SPELL_UPDATE_PHASE_SHIFT);

                if (Creature* questGiver = player->FindNearestCreatureWithOptions(100.0f, { .CreatureId = questEnderEntry, .IgnorePhases = true, .PrivateObjectOwnerGuid = player->GetGUID() }))
                    questGiver->DespawnOrUnsummon();

                if (Creature* companion = player->FindNearestCreatureWithOptions(100.0f, { .CreatureId = questEnderCompanionEntry, .IgnorePhases = true, .PrivateObjectOwnerGuid = player->GetGUID() }))
                    companion->DespawnOrUnsummon();

                break;
            }
            default:
                break;
        }
    }
};

// 55965 - Quest Westward Bound "Alliance"
class quest_westward_bound_alliance : public quest_westward_bound
{
public:
    quest_westward_bound_alliance() : quest_westward_bound("quest_westward_bound_alliance") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        HandleQuestStatusChange(player, newStatus, "bjorn_stouthands_pit_pre_quest", "alaria_pit_pre_quest", NPC_BJORN_STOUTHANDS_PIT_ONE, NPC_ALARIA_PIT_ONE, BjornWestwardBoundRuinsPos, AlariaWestwardBoundRuinsPos);
    }
};

// 59948 - Quest Westward Bound "Horde"
class quest_westward_bound_horde : public quest_westward_bound
{
public:
    quest_westward_bound_horde() : quest_westward_bound("quest_westward_bound_horde") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        HandleQuestStatusChange(player, newStatus, "lana_joran_pit_pre_quest", "wonsa_pit_pre_quest", NPC_LANAJORDAN_PIT_ONE, NPC_WONSA_PIT_ONE, LanaWestwardBoundRuinsPos, WonsaWestwardBoundRuinsPos);
    }
};

enum BjornRunToPit
{
    EVENT_BJORN_RUN_TO_PIT = 1,

    PATH_BJORN_RUN_TO_PIT  = 10518900,

    SAY_BJORN_RUN_TO_PIT   = 0,
    SAY_BJORN_REACHED_PIT  = 1
};

// 156891 - Bjorn Stouthands
struct npc_bjorn_stouthands_q55965_private : public ScriptedAI
{
    npc_bjorn_stouthands_q55965_private(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
    }

    void JustAppeared() override
    {
        _events.ScheduleEvent(EVENT_BJORN_RUN_TO_PIT, 1s);
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 /*pathId*/) override
    {
        Talk(SAY_BJORN_REACHED_PIT);
        me->DespawnOrUnsummon(4s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BJORN_RUN_TO_PIT:
                    Talk(SAY_BJORN_RUN_TO_PIT);
                    me->GetMotionMaster()->MovePath(PATH_BJORN_RUN_TO_PIT, false);
                    break;
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
};

CreatureAI* BjornRuinsSelector(Creature* creature)
{
    if (creature->IsPrivateObject())
        return new npc_bjorn_stouthands_q55965_private(creature);
    else
        return new NullCreatureAI(creature);
}

enum LanaRunToPit
{
    EVENT_LANA_SAY_AT_RUINS = 1,
    EVENT_LANA_RUN_TO_PIT   = 2,

    PATH_LANA_RUN_TO_PIT    = 80000570,

    SAY_LANA_RUN_TO_PIT     = 0,
    SAY_LANA_REACHED_PIT    = 1
};

// 167225 - Lana Jordan
struct npc_lana_jordan_q59948_private : public ScriptedAI
{
    npc_lana_jordan_q59948_private(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
    }

    void JustAppeared() override
    {
        _events.ScheduleEvent(EVENT_LANA_SAY_AT_RUINS, 1s);
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 /*pathId*/) override
    {
        Talk(SAY_LANA_REACHED_PIT);
        me->DespawnOrUnsummon(7s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_LANA_SAY_AT_RUINS:
                    Talk(SAY_BJORN_RUN_TO_PIT);
                    _events.ScheduleEvent(EVENT_LANA_RUN_TO_PIT, 5s);
                    break;
                case EVENT_LANA_RUN_TO_PIT:
                    me->GetMotionMaster()->MovePath(PATH_LANA_RUN_TO_PIT, false);
                    break;
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
};

CreatureAI* LanaRuinsSelector(Creature* creature)
{
    if (creature->IsPrivateObject())
        return new npc_lana_jordan_q59948_private(creature);
    else
        return new NullCreatureAI(creature);
}

enum CompanionRunToPit
{
    EVENT_COMPANION_RUN_TO_PIT = 1,

    PATH_ALARIA_RUN_TO_PIT     = 10518890,
    PATH_WONSA_RUN_TO_PIT      = 80000580
};

// 156891 - Alaria
// 167226 - Won'sa
template<uint32 PitPathId>
struct npc_companion_q55965_q59948_private : public ScriptedAI
{
    npc_companion_q55965_q59948_private(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        _events.ScheduleEvent(EVENT_COMPANION_RUN_TO_PIT, 1s);
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 /*pathId*/) override
    {
        me->DespawnOrUnsummon(1s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_COMPANION_RUN_TO_PIT:
                    me->GetMotionMaster()->MovePath(PitPathId, false);
                    break;
                default:
                    break;
            }
        }
    }
private:
    EventMap _events;
};

CreatureAI* AlariaRuinsSelector(Creature* creature)
{
    if (creature->IsPrivateObject())
        return new npc_companion_q55965_q59948_private<PATH_ALARIA_RUN_TO_PIT>(creature);
    else
        return new NullCreatureAI(creature);
}

CreatureAI* WansaRuinsSelector(Creature* creature)
{
    if (creature->IsPrivateObject())
        return new npc_companion_q55965_q59948_private<PATH_WONSA_RUN_TO_PIT>(creature);
    else
        return new NullCreatureAI(creature);
}

// Harpy Roost: captured Alliance and Horde rescue with native per-player totem use.
namespace
{
constexpr int32 HarpyBeginReturn = 557630;
constexpr uint32 HarpyCompanionReveal = 557631;

struct HarpyRescueSpawn { uint32 Entry; Position Location; };
std::array<std::vector<HarpyRescueSpawn>, 4> const HarpyRescueWaves = {{
    {
        { 155192, { 512.213562012f, -2352.109375000f, 160.919403076f, 3.394063234f } },
        { 155192, { 494.887145996f, -2370.540039062f, 158.738189697f, 1.454373598f } },
    },
    {
        { 169162, { 506.154510498f, -2346.187500000f, 161.345626831f, 3.570275784f } },
        { 155192, { 478.991333008f, -2358.611083984f, 160.286987305f, 0.111182339f } },
    },
    {
        { 169162, { 502.102691650f, -2369.610595703f, 158.793151855f, 3.269544601f } },
        { 169162, { 494.485015869f, -2367.352539062f, 159.169708252f, 1.696120262f } },
        { 169162, { 509.880218506f, -2365.856689453f, 159.626403809f, 3.444171190f } },
    },
    {
        { 169162, { 503.677520752f, -2348.260986328f, 160.767150879f, 3.838579416f } },
        { 169162, { 480.347229004f, -2357.991943359f, 160.116058350f, 0.428727329f } },
        { 155192, { 502.620056152f, -2364.712402344f, 160.453414917f, 1.779298306f } },
    },
}};
struct HarpyRescueRouteSegment
{
    uint32 Offset;
    uint32 Duration;
    std::vector<G3D::Vector3> Points;
    Optional<Milliseconds> FadeDuration = {};
};
std::vector<HarpyRescueRouteSegment> const HarpyMeredyReturn = {
    { 6290, 2635, {
        { 495.411468506f, -2354.564208984f, 163.291152954f },
        { 495.476242065f, -2354.546752930f, 160.873390198f },
        { 495.226242065f, -2357.546752930f, 160.623390198f },
        { 494.976242065f, -2359.546752930f, 160.373390198f },
        { 494.976242065f, -2361.546752930f, 160.123390198f },
        { 494.726242065f, -2365.296752930f, 159.873390198f },
        { 494.726242065f, -2367.296752930f, 159.623390198f },
        { 494.476242065f, -2368.296752930f, 159.373390198f },
        { 494.476242065f, -2370.296752930f, 159.123390198f },
        { 494.041015625f, -2372.529296875f, 158.455627441f },
    } },
    { 8728, 2375, {
        { 494.160186768f, -2370.968017578f, 158.625381470f },
        { 493.930786133f, -2372.572509766f, 158.517608643f },
        { 493.680786133f, -2374.572509766f, 158.267608643f },
        { 493.430786133f, -2375.572509766f, 158.017608643f },
        { 493.180786133f, -2376.322509766f, 157.767608643f },
        { 492.930786133f, -2377.322509766f, 157.517608643f },
        { 492.680786133f, -2378.322509766f, 157.267608643f },
        { 492.680786133f, -2379.822509766f, 157.267608643f },
        { 492.430786133f, -2379.572509766f, 157.267608643f },
        { 492.180786133f, -2381.072509766f, 157.267608643f },
        { 491.680786133f, -2385.572509766f, 156.767608643f },
        { 492.430786133f, -2386.322509766f, 156.517608643f },
        { 491.201385498f, -2388.677001953f, 155.909835815f },
    }, 1s },
};
std::vector<HarpyRescueRouteSegment> const HarpyCompanion0Return = {
    { 5033, 4138, {
        { 498.056671143f, -2356.573730469f, 160.311920166f },
        { 497.925033569f, -2358.452636719f, 160.219085693f },
        { 497.925033569f, -2360.452636719f, 159.969085693f },
        { 497.925033569f, -2362.452636719f, 159.719085693f },
        { 497.925033569f, -2365.452636719f, 159.469085693f },
        { 497.925033569f, -2366.702636719f, 159.219085693f },
        { 497.175033569f, -2369.702636719f, 158.969085693f },
        { 496.925033569f, -2370.952636719f, 158.719085693f },
        { 496.925033569f, -2372.952636719f, 158.469085693f },
        { 496.925033569f, -2374.952636719f, 158.219085693f },
        { 496.925033569f, -2376.702636719f, 157.969085693f },
        { 496.925033569f, -2376.952636719f, 157.469085693f },
        { 496.175033569f, -2378.702636719f, 157.469085693f },
        { 496.175033569f, -2378.702636719f, 156.969085693f },
        { 495.925033569f, -2380.452636719f, 156.969085693f },
        { 495.675033569f, -2382.202636719f, 156.719085693f },
        { 495.675033569f, -2383.702636719f, 156.719085693f },
        { 495.425033569f, -2385.702636719f, 156.219085693f },
        { 495.425033569f, -2386.452636719f, 156.219085693f },
        { 494.675033569f, -2388.952636719f, 155.969085693f },
        { 494.425033569f, -2390.202636719f, 155.719085693f },
        { 493.925033569f, -2394.452636719f, 155.219085693f },
        { 493.293395996f, -2396.331542969f, 154.626251221f },
    } },
    { 8728, 2289, {
        { 494.045745850f, -2391.555419922f, 155.137481689f },
        { 493.649612427f, -2394.573730469f, 155.114273071f },
        { 493.399612427f, -2396.323730469f, 154.864273071f },
        { 492.899612427f, -2400.323730469f, 154.364273071f },
        { 492.649612427f, -2401.573730469f, 154.364273071f },
        { 492.649612427f, -2402.073730469f, 154.114273071f },
        { 492.399612427f, -2405.573730469f, 154.114273071f },
        { 491.899612427f, -2409.573730469f, 153.864273071f },
        { 491.253479004f, -2414.092041016f, 153.091064453f },
    } },
    { 9541, 2455, {
        { 492.920745850f, -2399.576171875f, 154.267532349f },
        { 492.772872925f, -2400.264648438f, 154.465721130f },
        { 492.772872925f, -2401.514648438f, 154.465721130f },
        { 492.522872925f, -2402.014648438f, 154.215721130f },
        { 492.272872925f, -2405.764648438f, 153.965721130f },
        { 491.772872925f, -2409.764648438f, 153.465721130f },
        { 491.272872925f, -2413.764648438f, 153.215721130f },
        { 491.022872925f, -2414.764648438f, 153.215721130f },
        { 489.772872925f, -2418.514648438f, 152.965721130f },
        { 489.022872925f, -2422.514648438f, 152.715721130f },
        { 488.625000000f, -2423.453125000f, 152.163909912f },
    }, 1s },
};
std::vector<HarpyRescueRouteSegment> const HarpyCompanion1Return = {
    { 5033, 4105, {
        { 495.145996094f, -2357.800048828f, 160.130920410f },
        { 494.760498047f, -2359.787231445f, 160.141777039f },
        { 494.510498047f, -2361.787231445f, 159.891777039f },
        { 494.260498047f, -2363.787231445f, 159.641777039f },
        { 494.010498047f, -2365.787231445f, 159.391777039f },
        { 493.760498047f, -2366.787231445f, 159.391777039f },
        { 493.760498047f, -2368.787231445f, 159.141777039f },
        { 493.760498047f, -2369.787231445f, 158.891777039f },
        { 493.760498047f, -2370.787231445f, 158.641777039f },
        { 493.760498047f, -2373.787231445f, 158.391777039f },
        { 493.760498047f, -2374.787231445f, 158.391777039f },
        { 493.760498047f, -2375.037231445f, 158.141777039f },
        { 493.510498047f, -2377.037231445f, 157.891777039f },
        { 493.260498047f, -2377.787231445f, 157.641777039f },
        { 493.260498047f, -2378.787231445f, 157.641777039f },
        { 492.760498047f, -2381.287231445f, 156.891777039f },
        { 492.010498047f, -2385.537231445f, 156.641777039f },
        { 492.260498047f, -2386.287231445f, 156.641777039f },
        { 492.010498047f, -2387.787231445f, 156.391777039f },
        { 491.510498047f, -2389.287231445f, 156.141777039f },
        { 491.510498047f, -2389.537231445f, 156.141777039f },
        { 491.260498047f, -2390.537231445f, 156.141777039f },
        { 490.510498047f, -2394.537231445f, 155.891777039f },
        { 490.260498047f, -2396.537231445f, 155.641777039f },
        { 489.375000000f, -2397.274414062f, 155.652633667f },
    } },
    { 8728, 3221, {
        { 490.529266357f, -2393.242675781f, 155.496887207f },
        { 490.222961426f, -2394.892089844f, 155.641815186f },
        { 489.972961426f, -2396.642089844f, 155.391815186f },
        { 489.472961426f, -2397.392089844f, 155.891815186f },
        { 489.472961426f, -2399.392089844f, 155.391815186f },
        { 489.472961426f, -2399.892089844f, 155.391815186f },
        { 489.722961426f, -2401.642089844f, 154.891815186f },
        { 489.722961426f, -2402.642089844f, 154.891815186f },
        { 490.222961426f, -2404.642089844f, 154.141815186f },
        { 490.222961426f, -2408.142089844f, 153.891815186f },
        { 487.972961426f, -2410.642089844f, 154.391815186f },
        { 487.222961426f, -2412.892089844f, 154.641815186f },
        { 487.222961426f, -2414.392089844f, 154.141815186f },
        { 486.972961426f, -2415.642089844f, 154.391815186f },
        { 486.722961426f, -2415.892089844f, 154.141815186f },
        { 486.222961426f, -2416.142089844f, 154.141815186f },
        { 485.222961426f, -2416.892089844f, 153.641815186f },
        { 484.722961426f, -2416.392089844f, 153.891815186f },
        { 484.722961426f, -2415.392089844f, 153.641815186f },
        { 484.472961426f, -2414.392089844f, 153.391815186f },
        { 484.472961426f, -2413.392089844f, 152.891815186f },
        { 485.416656494f, -2413.541503906f, 152.286743164f },
    }, 1s },
};

std::array<std::vector<HarpyRescueSpawn>, 4> const HarpyHordeWaves = {{
    {
        { 155192, { 511.354156494f, -2365.409667969f, 159.982025146f, 2.210010290f } },
        { 155192, { 479.036468506f, -2358.611083984f, 160.286987305f, 0.111206017f } },
    },
    {
        { 155192, { 512.258666992f, -2352.109375000f, 160.919403076f, 3.394040346f } },
        { 169162, { 484.265625000f, -2363.001708984f, 159.884628296f, 0.132652864f } },
    },
    {
        { 169162, { 491.977447510f, -2340.715332031f, 161.858612061f, 5.377239704f } },
        { 169162, { 503.659729004f, -2369.415039062f, 158.865631104f, 2.662435532f } },
        { 169162, { 511.354156494f, -2365.409667969f, 159.982025146f, 2.708592176f } },
    },
    {
        { 169162, { 506.199645996f, -2346.187500000f, 161.345626831f, 4.602385521f } },
        { 169162, { 503.659729004f, -2369.415039062f, 158.865631104f, 2.458775520f } },
        { 155192, { 512.258666992f, -2352.109375000f, 160.919403076f, 4.250977039f } },
    },
}};
std::vector<HarpyRescueRouteSegment> const HarpyHerbertReturn = {
    { 7315, 2633, {
        { 495.411468506f, -2354.564208984f, 163.270385742f },
        { 495.476242065f, -2354.546752930f, 160.863006592f },
        { 495.226242065f, -2357.546752930f, 160.613006592f },
        { 494.976242065f, -2359.546752930f, 160.363006592f },
        { 494.976242065f, -2361.546752930f, 160.113006592f },
        { 494.726242065f, -2365.296752930f, 159.863006592f },
        { 494.726242065f, -2367.296752930f, 159.613006592f },
        { 494.476242065f, -2368.296752930f, 159.363006592f },
        { 494.476242065f, -2370.296752930f, 159.113006592f },
        { 494.041015625f, -2372.529296875f, 158.455627441f },
    } },
    { 8621, 2382, {
        { 494.898223877f, -2361.297851562f, 159.725265503f },
        { 494.680877686f, -2365.567382812f, 159.516738892f },
        { 494.430877686f, -2367.567382812f, 159.266738892f },
        { 494.430877686f, -2368.567382812f, 159.016738892f },
        { 494.180877686f, -2370.567382812f, 158.766738892f },
        { 493.930877686f, -2372.317382812f, 158.516738892f },
        { 493.680877686f, -2374.317382812f, 158.266738892f },
        { 493.680877686f, -2375.317382812f, 158.266738892f },
        { 493.430877686f, -2376.067382812f, 158.016738892f },
        { 493.180877686f, -2377.067382812f, 157.766738892f },
        { 492.930877686f, -2378.067382812f, 157.516738892f },
        { 492.463531494f, -2379.836914062f, 156.808212280f },
    } },
    { 9758, 2377, {
        { 494.161163330f, -2370.955078125f, 158.626770020f },
        { 493.931274414f, -2372.566040039f, 158.518302917f },
        { 493.681274414f, -2374.566040039f, 158.268302917f },
        { 493.431274414f, -2375.566040039f, 158.018302917f },
        { 493.181274414f, -2376.316040039f, 157.768302917f },
        { 492.931274414f, -2377.316040039f, 157.518302917f },
        { 492.681274414f, -2378.316040039f, 157.268302917f },
        { 492.681274414f, -2379.816040039f, 157.268302917f },
        { 492.431274414f, -2379.566040039f, 157.268302917f },
        { 492.181274414f, -2381.066040039f, 157.268302917f },
        { 491.681274414f, -2385.566040039f, 156.768302917f },
        { 492.431274414f, -2386.316040039f, 156.518302917f },
        { 491.201385498f, -2388.677001953f, 155.909835815f },
    }, 1s },
};
std::vector<HarpyRescueRouteSegment> const HarpyHordeCompanion0Return = {
    { 5283, 4370, {
        { 502.852264404f, -2353.298828125f, 160.431045532f },
        { 503.256866455f, -2355.134643555f, 160.423927307f },
        { 502.006866455f, -2358.884643555f, 160.173927307f },
        { 501.256866455f, -2360.884643555f, 159.923927307f },
        { 500.506866455f, -2362.634643555f, 159.673927307f },
        { 499.256866455f, -2365.384643555f, 159.423927307f },
        { 498.756866455f, -2367.384643555f, 159.423927307f },
        { 498.006866455f, -2369.134643555f, 159.173927307f },
        { 497.506866455f, -2370.134643555f, 158.923927307f },
        { 496.756866455f, -2372.134643555f, 158.673927307f },
        { 495.756866455f, -2374.634643555f, 158.423927307f },
        { 495.256866455f, -2376.384643555f, 157.923927307f },
        { 495.006866455f, -2377.634643555f, 157.673927307f },
        { 494.506866455f, -2378.384643555f, 157.423927307f },
        { 494.256866455f, -2378.884643555f, 156.923927307f },
        { 493.256866455f, -2381.634643555f, 156.923927307f },
        { 491.756866455f, -2385.384643555f, 156.673927307f },
        { 491.756866455f, -2385.884643555f, 156.673927307f },
        { 491.006866455f, -2387.384643555f, 156.423927307f },
        { 490.256866455f, -2389.384643555f, 156.673927307f },
        { 490.256866455f, -2389.634643555f, 156.923927307f },
        { 488.661468506f, -2393.470458984f, 156.916809082f },
    } },
    { 8621, 3561, {
        { 492.460723877f, -2383.432617188f, 156.369567871f },
        { 491.646392822f, -2385.857055664f, 156.668922424f },
        { 491.396392822f, -2386.107055664f, 156.668922424f },
        { 490.896392822f, -2387.857055664f, 156.418922424f },
        { 490.146392822f, -2389.607055664f, 156.668922424f },
        { 489.896392822f, -2389.857055664f, 156.668922424f },
        { 488.896392822f, -2393.357055664f, 157.168922424f },
        { 489.896392822f, -2396.607055664f, 155.668922424f },
        { 490.896392822f, -2398.857055664f, 154.918922424f },
        { 489.396392822f, -2401.357055664f, 155.418922424f },
        { 489.646392822f, -2402.607055664f, 155.168922424f },
        { 489.396392822f, -2404.357055664f, 154.918922424f },
        { 488.646392822f, -2408.107055664f, 154.668922424f },
        { 488.146392822f, -2409.107055664f, 154.918922424f },
        { 487.146392822f, -2409.857055664f, 156.418922424f },
        { 487.146392822f, -2409.107055664f, 156.668922424f },
        { 486.646392822f, -2408.857055664f, 157.918922424f },
        { 486.646392822f, -2407.107055664f, 157.918922424f },
        { 486.332061768f, -2406.781494141f, 156.968276978f },
    } },
    { 10981, 2775, {
        { 489.080169678f, -2405.614746094f, 154.393905640f },
        { 488.477569580f, -2408.250122070f, 154.516098022f },
        { 487.977569580f, -2409.250122070f, 154.766098022f },
        { 486.977569580f, -2410.250122070f, 156.266098022f },
        { 486.727569580f, -2409.250122070f, 156.766098022f },
        { 486.477569580f, -2409.250122070f, 158.016098022f },
        { 486.477569580f, -2407.250122070f, 158.016098022f },
        { 486.477569580f, -2406.750122070f, 157.016098022f },
        { 486.727569580f, -2406.500122070f, 157.266098022f },
        { 486.727569580f, -2406.750122070f, 157.266098022f },
        { 486.727569580f, -2407.250122070f, 158.016098022f },
        { 486.477569580f, -2410.000122070f, 158.016098022f },
        { 486.727569580f, -2409.500122070f, 156.516098022f },
        { 486.727569580f, -2413.500122070f, 154.766098022f },
        { 486.227569580f, -2414.250122070f, 155.016098022f },
        { 485.977569580f, -2414.750122070f, 155.016098022f },
        { 485.727569580f, -2415.500122070f, 154.516098022f },
        { 485.227569580f, -2417.000122070f, 153.766098022f },
        { 484.727569580f, -2416.500122070f, 153.766098022f },
        { 484.374969482f, -2415.885498047f, 153.138290405f },
    }, 1s },
};
std::vector<HarpyRescueRouteSegment> const HarpyHordeCompanion1Return = {
    { 5283, 3965, {
        { 497.720886230f, -2356.960205078f, 160.263275146f },
        { 497.639953613f, -2358.960205078f, 160.186470032f },
        { 497.889953613f, -2360.960205078f, 159.936470032f },
        { 497.889953613f, -2362.960205078f, 159.686470032f },
        { 497.889953613f, -2364.960205078f, 159.686470032f },
        { 497.889953613f, -2366.710205078f, 159.436470032f },
        { 497.139953613f, -2369.460205078f, 158.936470032f },
        { 496.889953613f, -2370.710205078f, 158.686470032f },
        { 496.889953613f, -2372.960205078f, 158.436470032f },
        { 496.889953613f, -2374.960205078f, 158.186470032f },
        { 496.889953613f, -2376.710205078f, 157.936470032f },
        { 496.889953613f, -2376.710205078f, 157.686470032f },
        { 496.139953613f, -2378.710205078f, 157.436470032f },
        { 496.139953613f, -2378.710205078f, 156.936470032f },
        { 495.639953613f, -2380.460205078f, 156.936470032f },
        { 495.139953613f, -2382.960205078f, 156.686470032f },
        { 494.889953613f, -2383.460205078f, 156.436470032f },
        { 494.389953613f, -2386.460205078f, 155.936470032f },
        { 493.639953613f, -2386.960205078f, 155.936470032f },
        { 493.139953613f, -2389.460205078f, 155.936470032f },
        { 493.139953613f, -2389.960205078f, 155.936470032f },
        { 492.889953613f, -2391.460205078f, 155.686470032f },
        { 492.639953613f, -2392.710205078f, 155.686470032f },
        { 492.389953613f, -2393.460205078f, 155.686470032f },
        { 492.059020996f, -2394.460205078f, 155.109664917f },
    } },
    { 8621, 1639, {
        { 493.305938721f, -2387.521728516f, 155.523422241f },
        { 492.907318115f, -2389.795654297f, 155.784225464f },
        { 492.907318115f, -2390.045654297f, 155.534225464f },
        { 492.657318115f, -2391.545654297f, 155.284225464f },
        { 492.407318115f, -2392.795654297f, 155.534225464f },
        { 492.407318115f, -2393.795654297f, 155.284225464f },
        { 492.407318115f, -2394.545654297f, 155.284225464f },
        { 491.907318115f, -2399.295654297f, 154.784225464f },
        { 491.907318115f, -2399.795654297f, 154.784225464f },
        { 491.907318115f, -2401.295654297f, 154.784225464f },
        { 491.907318115f, -2401.545654297f, 154.534225464f },
        { 491.907318115f, -2402.045654297f, 154.534225464f },
        { 491.508697510f, -2403.569580078f, 154.045028687f },
    }, 1s },
};
std::vector<HarpyRescueRouteSegment> const HarpyHordeIntroRoute = {
    { 6872, 3921, {
        { 257.230987549f, -2337.550048828f, 80.973602295f },
        { 258.604217529f, -2337.420898438f, 81.575637817f },
        { 260.604217529f, -2339.670898438f, 81.575637817f },
        { 262.104217529f, -2341.170898438f, 82.075637817f },
        { 263.354217529f, -2342.670898438f, 82.075637817f },
        { 264.104217529f, -2343.420898438f, 82.325637817f },
        { 265.354217529f, -2344.420898438f, 82.575637817f },
        { 265.604217529f, -2345.170898438f, 82.825637817f },
        { 266.604217529f, -2345.170898438f, 82.825637817f },
        { 266.354217529f, -2343.920898438f, 82.575637817f },
        { 268.354217529f, -2344.670898438f, 82.825637817f },
        { 269.854217529f, -2345.170898438f, 83.075637817f },
        { 271.854217529f, -2345.670898438f, 83.325637817f },
        { 274.854217529f, -2346.670898438f, 83.575637817f },
        { 276.604217529f, -2347.170898438f, 84.075637817f },
        { 278.604217529f, -2347.920898438f, 84.325637817f },
        { 280.354217529f, -2348.420898438f, 84.575637817f },
        { 282.477447510f, -2349.291748047f, 84.677673340f },
    } },
    { 9318, 3792, {
        { 271.235412598f, -2345.830566406f, 83.072273254f },
        { 272.102951050f, -2346.140991211f, 83.686046600f },
        { 275.102951050f, -2346.890991211f, 83.936046600f },
        { 276.852951050f, -2347.390991211f, 84.186046600f },
        { 278.852951050f, -2348.140991211f, 84.436046600f },
        { 280.602951050f, -2348.640991211f, 84.936046600f },
        { 282.602951050f, -2349.390991211f, 85.186046600f },
        { 283.602951050f, -2349.890991211f, 85.436046600f },
        { 286.352951050f, -2349.890991211f, 85.436046600f },
        { 287.602951050f, -2349.890991211f, 85.436046600f },
        { 289.602951050f, -2349.890991211f, 85.686046600f },
        { 291.602951050f, -2349.890991211f, 86.186046600f },
        { 292.602951050f, -2349.890991211f, 86.186046600f },
        { 294.602951050f, -2350.390991211f, 86.686046600f },
        { 295.602951050f, -2350.640991211f, 86.936046600f },
        { 295.852951050f, -2350.890991211f, 87.436046600f },
        { 297.602951050f, -2351.640991211f, 87.686046600f },
        { 297.852951050f, -2351.890991211f, 87.686046600f },
        { 298.102951050f, -2352.890991211f, 87.936046600f },
        { 298.470489502f, -2353.951416016f, 87.799819946f },
    } },
    { 11769, 4999, {
        { 289.804321289f, -2350.000000000f, 85.673622131f },
        { 291.632629395f, -2349.938476562f, 86.425769806f },
        { 292.882629395f, -2350.188476562f, 86.425769806f },
        { 294.882629395f, -2350.688476562f, 86.925769806f },
        { 295.882629395f, -2350.938476562f, 87.425769806f },
        { 296.132629395f, -2350.938476562f, 87.675769806f },
        { 297.882629395f, -2351.938476562f, 87.925769806f },
        { 298.132629395f, -2352.188476562f, 87.925769806f },
        { 298.382629395f, -2352.938476562f, 88.175769806f },
        { 298.632629395f, -2353.938476562f, 88.175769806f },
        { 299.632629395f, -2353.438476562f, 88.425769806f },
        { 300.632629395f, -2353.188476562f, 88.675769806f },
        { 301.132629395f, -2352.938476562f, 88.675769806f },
        { 303.132629395f, -2352.438476562f, 89.175769806f },
        { 304.132629395f, -2352.188476562f, 89.425769806f },
        { 304.382629395f, -2352.188476562f, 89.425769806f },
        { 306.382629395f, -2352.438476562f, 89.925769806f },
        { 308.132629395f, -2352.688476562f, 90.175769806f },
        { 308.382629395f, -2352.688476562f, 90.425769806f },
        { 309.382629395f, -2352.688476562f, 90.425769806f },
        { 310.382629395f, -2352.688476562f, 90.675769806f },
        { 312.382629395f, -2353.188476562f, 91.175769806f },
        { 313.382629395f, -2353.188476562f, 91.425769806f },
        { 314.382629395f, -2353.188476562f, 91.675769806f },
        { 314.632629395f, -2353.188476562f, 91.925769806f },
        { 316.382629395f, -2353.938476562f, 92.175769806f },
        { 316.632629395f, -2354.188476562f, 92.425769806f },
        { 318.132629395f, -2355.438476562f, 92.925769806f },
        { 318.882629395f, -2355.938476562f, 93.175769806f },
        { 320.132629395f, -2357.438476562f, 93.425769806f },
        { 320.882629395f, -2358.188476562f, 93.925769806f },
        { 322.632629395f, -2358.938476562f, 94.175769806f },
        { 322.882629395f, -2359.188476562f, 94.175769806f },
        { 322.960937500f, -2358.376953125f, 94.177917480f },
    } },
    { 15376, 3625, {
        { 315.613830566f, -2353.639892578f, 91.952346802f },
        { 316.658477783f, -2353.910278320f, 92.400104523f },
        { 316.908477783f, -2354.160278320f, 92.650104523f },
        { 318.408477783f, -2355.660278320f, 93.150104523f },
        { 319.158477783f, -2356.410278320f, 93.400104523f },
        { 320.408477783f, -2357.660278320f, 93.650104523f },
        { 321.158477783f, -2358.410278320f, 94.150104523f },
        { 322.908477783f, -2359.160278320f, 94.400104523f },
        { 323.158477783f, -2359.410278320f, 94.400104523f },
        { 323.158477783f, -2358.410278320f, 94.650104523f },
        { 324.158477783f, -2358.410278320f, 94.900104523f },
        { 326.158477783f, -2358.910278320f, 95.150104523f },
        { 327.158477783f, -2359.160278320f, 95.400104523f },
        { 327.908477783f, -2359.410278320f, 95.650104523f },
        { 329.658477783f, -2359.660278320f, 96.150104523f },
        { 330.658477783f, -2359.910278320f, 96.150104523f },
        { 331.658477783f, -2360.160278320f, 96.650104523f },
        { 332.408477783f, -2360.410278320f, 96.900104523f },
        { 334.158477783f, -2361.660278320f, 97.900104523f },
        { 334.408477783f, -2362.160278320f, 97.900104523f },
        { 336.908477783f, -2363.910278320f, 98.400104523f },
        { 337.908477783f, -2364.410278320f, 98.900104523f },
        { 338.703125000f, -2365.180664062f, 98.847862244f },
    } },
    { 17875, 3120, {
        { 331.247772217f, -2360.380371094f, 96.340805054f },
        { 331.971115112f, -2360.518310547f, 96.966312408f },
        { 332.721115112f, -2360.768310547f, 97.216312408f },
        { 334.471115112f, -2362.018310547f, 97.966312408f },
        { 334.721115112f, -2362.268310547f, 98.216312408f },
        { 337.221115112f, -2364.018310547f, 98.716312408f },
        { 337.971115112f, -2364.518310547f, 99.216312408f },
        { 338.971115112f, -2365.268310547f, 99.216312408f },
        { 340.221115112f, -2366.518310547f, 99.716312408f },
        { 340.721115112f, -2367.268310547f, 99.966312408f },
        { 341.471115112f, -2368.018310547f, 100.216312408f },
        { 342.221115112f, -2368.518310547f, 100.466312408f },
        { 342.971115112f, -2369.268310547f, 100.716312408f },
        { 343.721115112f, -2369.768310547f, 100.966312408f },
        { 344.471115112f, -2370.518310547f, 101.466312408f },
        { 344.971115112f, -2371.268310547f, 101.716312408f },
        { 345.721115112f, -2372.018310547f, 101.716312408f },
        { 346.471115112f, -2372.768310547f, 102.216312408f },
        { 347.221115112f, -2373.518310547f, 102.466312408f },
        { 347.971115112f, -2374.018310547f, 102.716312408f },
        { 348.721115112f, -2374.768310547f, 102.966312408f },
        { 349.194458008f, -2375.656250000f, 103.091819763f },
    } },
    { 20323, 2266, {
        { 345.537231445f, -2372.015869141f, 101.568672180f },
        { 346.117568970f, -2372.353393555f, 101.927719116f },
        { 346.617568970f, -2372.853393555f, 102.427719116f },
        { 347.367568970f, -2373.603393555f, 102.677719116f },
        { 348.117568970f, -2374.353393555f, 102.927719116f },
        { 348.867568970f, -2375.103393555f, 103.427719116f },
        { 349.367568970f, -2375.603393555f, 103.427719116f },
        { 349.867568970f, -2376.603393555f, 103.427719116f },
        { 351.117568970f, -2377.853393555f, 103.927719116f },
        { 351.367568970f, -2377.853393555f, 104.177719116f },
        { 352.367568970f, -2378.353393555f, 104.177719116f },
        { 354.117568970f, -2378.853393555f, 104.427719116f },
        { 355.867568970f, -2379.853393555f, 104.677719116f },
        { 356.867568970f, -2380.353393555f, 104.927719116f },
        { 358.367568970f, -2381.103393555f, 105.427719116f },
        { 359.197906494f, -2382.190917969f, 105.286766052f },
    } },
    { 21552, 3196, {
        { 351.926910400f, -2378.566406250f, 104.086578369f },
        { 354.367095947f, -2379.192016602f, 104.718460083f },
        { 356.117095947f, -2379.942016602f, 104.968460083f },
        { 357.117095947f, -2380.442016602f, 105.218460083f },
        { 358.617095947f, -2381.192016602f, 105.468460083f },
        { 359.367095947f, -2382.192016602f, 105.718460083f },
        { 360.117095947f, -2382.942016602f, 105.968460083f },
        { 360.867095947f, -2383.692016602f, 106.218460083f },
        { 362.117095947f, -2384.942016602f, 106.468460083f },
        { 362.617095947f, -2385.692016602f, 106.968460083f },
        { 364.117095947f, -2386.942016602f, 106.968460083f },
        { 364.867095947f, -2387.692016602f, 107.468460083f },
        { 366.867095947f, -2389.692016602f, 108.718460083f },
        { 367.617095947f, -2390.442016602f, 108.968460083f },
        { 369.117095947f, -2391.942016602f, 109.468460083f },
        { 369.867095947f, -2392.442016602f, 109.718460083f },
        { 370.807281494f, -2393.817626953f, 109.850341797f },
    } },
};
std::vector<HarpyRescueRouteSegment> const HarpyHordeMission0Route = {
    { 12922, 2715, {
        { 392.468750000f, -2440.225830078f, 125.555114746f },
        { 392.724822998f, -2440.129394531f, 125.665885925f },
        { 392.974822998f, -2441.629394531f, 125.665885925f },
        { 392.974822998f, -2443.629394531f, 125.915885925f },
        { 393.474822998f, -2444.629394531f, 126.415885925f },
        { 393.974822998f, -2445.879394531f, 126.415885925f },
        { 394.724822998f, -2446.629394531f, 126.915885925f },
        { 394.974822998f, -2446.879394531f, 126.915885925f },
        { 395.724822998f, -2447.629394531f, 127.415885925f },
        { 395.974822998f, -2447.879394531f, 127.915885925f },
        { 397.224822998f, -2449.629394531f, 128.165885925f },
        { 397.724822998f, -2449.879394531f, 128.165885925f },
        { 398.974822998f, -2451.129394531f, 129.165885925f },
        { 400.474822998f, -2452.379394531f, 129.665885925f },
        { 401.224822998f, -2452.879394531f, 130.165885925f },
        { 402.724822998f, -2454.379394531f, 130.415885925f },
        { 403.980895996f, -2455.532958984f, 130.776657104f },
    } },
    { 14070, 2863, {
        { 395.863067627f, -2447.974365234f, 127.502265930f },
        { 397.165908813f, -2450.096557617f, 128.039875031f },
        { 397.665908813f, -2450.096557617f, 128.539875031f },
        { 399.165908813f, -2451.346557617f, 129.539875031f },
        { 400.665908813f, -2452.596557617f, 130.039875031f },
        { 401.415908813f, -2453.346557617f, 130.289875031f },
        { 403.165908813f, -2454.596557617f, 130.539875031f },
        { 403.915908813f, -2455.346557617f, 131.039875031f },
        { 404.665908813f, -2455.846557617f, 131.039875031f },
        { 406.165908813f, -2457.096557617f, 131.789875031f },
        { 407.915908813f, -2458.596557617f, 132.289875031f },
        { 408.665908813f, -2459.096557617f, 132.539875031f },
        { 410.165908813f, -2460.346557617f, 132.789875031f },
        { 410.915908813f, -2461.096557617f, 133.039875031f },
        { 411.665908813f, -2461.596557617f, 133.789875031f },
        { 411.968750000f, -2462.218750000f, 133.577484131f },
    }, 1s },
};
std::vector<HarpyRescueRouteSegment> const HarpyHordeMission1Route = {
    { 9583, 2786, {
        { 391.211822510f, -2443.717041016f, 125.272369385f },
        { 391.457473755f, -2443.829833984f, 125.449844360f },
        { 392.207473755f, -2445.579833984f, 125.949844360f },
        { 392.957473755f, -2447.579833984f, 126.199844360f },
        { 393.207473755f, -2448.329833984f, 126.699844360f },
        { 393.457473755f, -2449.329833984f, 126.949844360f },
        { 393.957473755f, -2450.329833984f, 127.199844360f },
        { 394.207473755f, -2451.329833984f, 127.699844360f },
        { 394.457473755f, -2452.079833984f, 127.949844360f },
        { 395.207473755f, -2453.829833984f, 128.199844360f },
        { 395.457473755f, -2454.329833984f, 128.449844360f },
        { 396.707473755f, -2455.579833984f, 128.949844360f },
        { 397.457473755f, -2456.329833984f, 129.449844360f },
        { 398.207473755f, -2456.829833984f, 129.449844360f },
        { 398.957473755f, -2457.579833984f, 129.699844360f },
        { 399.707473755f, -2458.329833984f, 130.199844360f },
        { 400.957473755f, -2459.579833984f, 130.949844360f },
        { 401.707473755f, -2460.329833984f, 131.199844360f },
        { 402.203125000f, -2460.942626953f, 131.127319336f },
    } },
    { 10826, 2822, {
        { 394.336212158f, -2452.192138672f, 127.485351562f },
        { 395.232345581f, -2454.129028320f, 128.414413452f },
        { 395.482345581f, -2454.379028320f, 128.664413452f },
        { 396.982345581f, -2455.879028320f, 129.164413452f },
        { 397.732345581f, -2456.629028320f, 129.664413452f },
        { 398.482345581f, -2457.129028320f, 129.914413452f },
        { 399.232345581f, -2457.879028320f, 130.164413452f },
        { 399.732345581f, -2458.629028320f, 130.664413452f },
        { 401.232345581f, -2459.629028320f, 130.914413452f },
        { 401.982345581f, -2460.379028320f, 131.164413452f },
        { 402.232345581f, -2460.629028320f, 131.414413452f },
        { 402.982345581f, -2461.379028320f, 131.664413452f },
        { 404.482345581f, -2462.629028320f, 132.164413452f },
        { 405.482345581f, -2463.129028320f, 132.414413452f },
        { 406.232345581f, -2463.629028320f, 132.914413452f },
        { 406.982345581f, -2464.379028320f, 133.164413452f },
        { 408.482345581f, -2465.629028320f, 134.164413452f },
        { 409.628479004f, -2466.565917969f, 134.343475342f },
    }, 1s },
};

struct HarpyRoostProfile
{
    uint32 IntroQuest, RescueQuest, CullingQuest, TotemQuest;
    uint32 RescueObjective, TotemObjective, RitualEntry, TotemEntry, GossipMenu;
    std::array<uint32, 2> Helpers, HelperActors;
    uint32 HelpConversation, BossConversation, StartSpeech, FirstWave, HelperReveal, BossDelay, ReturnSpeech;
    std::array<uint32, 3> WavePauses;
    std::array<std::string_view, 2> IntroSpawnRoles, MissionSpawnRoles;
    std::array<uint32, 2> IntroEntries, MissionEntries;
    uint32 IntroCount, ApproachConversation, MissionConversation;
    std::array<uint32, 2> ApproachActors, MissionActors;
    uint32 CasterSpell, HealSpell, CoverSpell, CasterInterval;
};
HarpyRoostProfile const HarpyAlliance = {
    55196,55763,55764,55881,389775,389809,153211,327146,24887,
    {155199,155197},{70729,70728},11738,11739,271,537,9825,4705,1133,
    {8800,12674,13401},
    {"exiles_reach_harpy_intro_156833", "exiles_reach_harpy_intro_156804"},
    {"exiles_reach_harpy_mission_156859", "exiles_reach_harpy_mission_156860"},
    {156833,156804},{156859,156860},2,12109,12115,{71470,71471},{71478,71479},172673,172816,222586,2500
};
HarpyRoostProfile const HarpyHorde = {
    59943,59944,59945,59946,397282,397286,167298,350803,25558,
    {167300,167301},{76401,76402},14573,14572,277,249,10023,4596,1337,
    {10264,12048,12157},
    {"exiles_reach_harpy_intro_167219", ""},
    {"exiles_reach_harpy_mission_167290", "exiles_reach_harpy_mission_167291"},
    {167290,0},{167290,167291},1,14559,14560,{76392,76393},{76393,76394},172675,0,0,3000
};
HarpyRoostProfile const& HarpyProfile(Player const* player)
{
    return player->GetTeamId() == TEAM_HORDE ? HarpyHorde : HarpyAlliance;
}
HarpyRoostProfile const& HarpyRitualProfile(uint32 entry)
{
    return entry == 167298 ? HarpyHorde : HarpyAlliance;
}
uint32 HarpyIntroVoiceDuration(Player const* player)
{
    uint32 broadcastTextId = player->GetTeamId() == TEAM_HORDE ? 196511 : 177026;
    LocaleConstant locale = player->GetSession()->GetSessionDbcLocale();
    int32 const* duration = sDB2Manager.GetBroadcastTextDuration(broadcastTextId, locale);
    if ((!duration || *duration <= 0) && locale != DEFAULT_LOCALE)
        duration = sDB2Manager.GetBroadcastTextDuration(broadcastTextId, DEFAULT_LOCALE);
    return duration && *duration > 0 ? uint32(*duration) : 0;
}

std::array<std::vector<HarpyRescueSpawn>, 4> const& HarpyWaves(Player const* player)
{
    return player->GetTeamId() == TEAM_HORDE ? HarpyHordeWaves : HarpyRescueWaves;
}
std::vector<HarpyRescueRouteSegment> const& HarpyReturnRoute(uint32 entry)
{
    switch (entry)
    {
        case 167298: return HarpyHerbertReturn;
        case 167300: return HarpyHordeCompanion0Return;
        case 167301: return HarpyHordeCompanion1Return;
        case 153211: return HarpyMeredyReturn;
        case 155199: return HarpyCompanion0Return;
        default: return HarpyCompanion1Return;
    }
}
constexpr uint32 HarpyDepartureMode = 557633;
constexpr int32 HarpyAbortAttempt = 557634;

bool HarpyRescueOwnerValid(Player const* player, bool returning)
{
    if (!player || !player->IsInWorld() || !player->IsAlive() || player->GetMapId() != 2175)
        return false;
    QuestStatus status = player->GetQuestStatus(HarpyProfile(player).RescueQuest);
    return status == QUEST_STATUS_INCOMPLETE || (returning && status == QUEST_STATUS_COMPLETE);
}

bool HarpyTotemCanReceiveCredit(Player const* player, GameObject const* totem)
{
    if (!player || !player->IsAlive() || player->GetMapId() != 2175
        || totem->GetEntry() != HarpyProfile(player).TotemEntry
        || player->GetQuestStatus(HarpyProfile(player).TotemQuest) != QUEST_STATUS_INCOMPLETE
        || player->GetQuestObjectiveData(HarpyProfile(player).TotemQuest, HarpyProfile(player).TotemObjective) >= 5)
        return false;
    SpawnMetadata const* metadata = sObjectMgr->GetSpawnMetadata(SPAWN_TYPE_GAMEOBJECT, totem->GetSpawnId());
    return metadata && metadata->spawnTrackingData
        && player->GetSpawnTrackingStateByObjective(metadata->spawnTrackingData->SpawnTrackingId, HarpyProfile(player).TotemObjective) == SpawnTrackingState::Active;
}

struct go_harpy_totem_once_per_attempt : public GameObjectAI
{
    explicit go_harpy_totem_once_per_attempt(GameObject* go) : GameObjectAI(go) { }
    bool OnGossipHello(Player* player) override { return !HarpyTotemCanReceiveCredit(player, me); }
    bool OnQuestObjectiveCredit(Player* player) override { return HarpyTotemCanReceiveCredit(player, me); }
};

void HarpyMissionFreshAccept(Player* player, QuestStatus oldStatus, QuestStatus status);

class quest_purge_the_totems : public QuestScript
{
public:
    quest_purge_the_totems() : QuestScript("quest_purge_the_totems") { }
    void OnQuestStatusChange(Player* player, Quest const*, QuestStatus oldStatus, QuestStatus status) override
    {
        HarpyMissionFreshAccept(player, oldStatus, status);
        if (player->GetMapId() != 2175 || !(status == QUEST_STATUS_NONE
            || (oldStatus == QUEST_STATUS_NONE && status == QUEST_STATUS_INCOMPLETE)))
            return;
        std::vector<GameObject*> totems;
        player->GetGameObjectListWithOptionsInGrid(totems, 1000.0f, { .GameObjectId = HarpyProfile(player).TotemEntry, .IgnorePhases = true });
        for (GameObject* totem : totems)
            // Expire the native per-player GOOBER state on the next update.
            // Native quest tracking, including burned visual95449, is retained.
            totem->DespawnForPlayer(player, 0s);
    }
};

void HarpyLaunchRoute(Creature* actor, HarpyRescueRouteSegment const& segment)
{
    std::vector<G3D::Vector3> path;
    for (G3D::Vector3 const& point : segment.Points)
        if (path.empty() || (point - path.back()).squaredLength() >= 0.01f)
            path.push_back(point);
    if (path.size() < 2)
        return;
    float length = 0.0f;
    for (std::size_t i = 1; i < path.size(); ++i)
        length += (path[i] - path[i - 1]).length();
    Movement::MoveSplineInit movement(actor);
    movement.MovebyPath(path);
    movement.SetWalk(false);
    movement.SetVelocity(length / std::max(0.001f, float(segment.Duration) / 1000.0f));
    if (segment.FadeDuration)
        movement.SetFadeObject(*segment.FadeDuration);
    movement.Launch();
}

// Visible portions of fully decoded Retail helper entry splines.
// Captured durations/anchors; movement points retain the packet coordinates.
HarpyRescueRouteSegment const HarpyCompanionEntry155199 = {
    0, 3744, {
        { 494.871520996f, -2383.690917969f, 155.859054565f },
        { 494.781250000f, -2382.406250000f, 155.979476929f },
        { 494.791015625f, -2380.208984375f, 156.429504395f },
        { 495.218750000f, -2377.238281250f, 157.307632446f },
        { 495.503906250f, -2375.257812500f, 157.846801758f },
        { 495.646484375f, -2374.267578125f, 158.107177734f },
        { 495.931640625f, -2372.287109375f, 158.412338257f },
        { 496.216796875f, -2370.306640625f, 158.705352783f },
        { 496.501953125f, -2368.326171875f, 159.004699707f },
        { 496.787109375f, -2366.345703125f, 159.279953003f },
        { 497.072265625f, -2364.365234375f, 159.509704590f },
        { 497.357421875f, -2362.384765625f, 159.685684204f },
        { 497.642578125f, -2360.404296875f, 159.887054443f },
        { 498.070312500f, -2357.433593750f, 160.173767090f },
        { 498.355468750f, -2355.453125000f, 160.387817383f },
        { 498.480987549f, -2354.489990234f, 160.451995850f },
    }
};
HarpyRescueRouteSegment const HarpyCompanionEntry155197 = {
    0, 2042, {
        { 492.396606445f, -2373.756347656f, 158.283874512f },
        { 492.710937500f, -2371.931640625f, 158.444107056f },
        { 493.050781250f, -2369.958984375f, 158.661102295f },
        { 493.390625000f, -2367.986328125f, 158.969207764f },
        { 493.560546875f, -2367.000000000f, 159.145126343f },
        { 493.900390625f, -2365.027343750f, 159.425476074f },
        { 494.240234375f, -2363.054687500f, 159.620391846f },
        { 494.580078125f, -2361.082031250f, 159.806976318f },
        { 494.919921875f, -2359.109375000f, 160.027053833f },
        { 495.145996094f, -2357.800048828f, 160.130920410f },
    }
};
HarpyRescueRouteSegment const HarpyCompanionEntry167300 = {
    0, 3743, {
        { 494.779510498f, -2383.690917969f, 155.859054565f },
        { 495.130249023f, -2382.090454102f, 156.405525208f },
        { 495.130249023f, -2379.840454102f, 156.905525208f },
        { 495.380249023f, -2377.090454102f, 157.655525208f },
        { 495.630249023f, -2375.090454102f, 158.155525208f },
        { 495.880249023f, -2374.090454102f, 158.155525208f },
        { 496.130249023f, -2372.090454102f, 158.655525208f },
        { 496.380249023f, -2370.090454102f, 158.905525208f },
        { 496.630249023f, -2368.340454102f, 159.155525208f },
        { 496.880249023f, -2366.340454102f, 159.405525208f },
        { 497.130249023f, -2364.340454102f, 159.655525208f },
        { 497.380249023f, -2362.340454102f, 159.905525208f },
        { 497.630249023f, -2360.340454102f, 160.155525208f },
        { 498.130249023f, -2357.340454102f, 160.405525208f },
        { 498.380249023f, -2355.340454102f, 160.655525208f },
        { 498.480987549f, -2354.489990234f, 160.451995850f },
    }
};
HarpyRescueRouteSegment const HarpyCompanionEntry167301 = {
    0, 2040, {
        { 492.379669189f, -2373.747314453f, 158.273880005f },
        { 492.691406250f, -2371.941406250f, 158.414947510f },
        { 493.031250000f, -2369.972656250f, 158.661102295f },
        { 493.371093750f, -2368.003906250f, 158.969207764f },
        { 493.541015625f, -2367.019531250f, 159.145126343f },
        { 493.880859375f, -2365.050781250f, 159.425476074f },
        { 494.220703125f, -2363.082031250f, 159.620391846f },
        { 494.560546875f, -2361.113281250f, 159.806976318f },
        { 494.900390625f, -2359.144531250f, 160.027053833f },
        { 495.145996094f, -2357.800048828f, 160.130920410f },
    }
};
HarpyRescueRouteSegment const& HarpyCompanionEntryRoute(uint32 entry)
{
    switch (entry)
    {
        case 155199: return HarpyCompanionEntry155199;
        case 155197: return HarpyCompanionEntry155197;
        case 167300: return HarpyCompanionEntry167300;
        case 167301: return HarpyCompanionEntry167301;
        default: return HarpyCompanionEntry155199;
    }
}

void HarpyLaunchCompanionEntry(Creature* actor, HarpyRescueRouteSegment const& route)
{
    float length = 0.0f;
    for (std::size_t i = 1; i < route.Points.size(); ++i)
        length += (route.Points[i] - route.Points[i - 1]).length();
    Movement::MoveSplineInit movement(actor);
    movement.MovebyPath(route.Points);
    movement.SetSmooth();
    movement.SetWalk(false);
    movement.SetVelocity(length / std::max(0.001f, float(route.Duration) / 1000.0f));
    movement.Launch();
}

struct npc_harpy_rescue_companion : public ScriptedAI
{
    explicit npc_harpy_rescue_companion(Creature* creature) : ScriptedAI(creature) { }
    // Local shared combat area; captured short excursions do not set a Retail maximum.
    static constexpr float CombatRadius = 40.0f;
    void IsSummonedBy(WorldObject*) override
    {
        _owner = me->GetPrivateObjectOwner();
        // Capture93 shows Henry and Kee-La surviving repeated hits at 1 HP.
        // Keep native damage, threat, healing and melee movement active.
        me->SetUnkillable(true);
        // Captured combat factions are hostile to the encounter enemies.
        // Neutral faction35 permits a victim but leaves native threat offline.
        me->SetFaction(me->GetEntry() == 167300 || me->GetEntry() == 167301 ? 2714 : 2713);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
        me->SetHomePosition(CombatAnchor());
        me->SetReactState(REACT_DEFENSIVE);
        SetCombatMovement(!IsCasterCompanion());
        _entryDelay = me->GetEntry() == 167300 ? 184 : 0;
    }
    bool IsCasterCompanion() const
    {
        return me->GetEntry() == 155197 || me->GetEntry() == 167301;
    }
    Position CombatAnchor() const
    {
        if (IsCasterCompanion())
            return { 495.145996094f, -2357.800048828f, 160.130920410f, 0.0f };
        return { 498.480987549f, -2354.489990234f, 160.451995850f, 1.441203475f };
    }
    bool CanAssistTarget(Unit const* target) const
    {
        // Local leash around the captured combat positions. A distant boss or
        // another player's encounter must not pull a helper out of this area.
        return target && target->IsAlive() && target->IsInMap(me)
            && target->GetPrivateObjectOwner() == _owner
            && (target->GetEntry() == 155192 || target->GetEntry() == 169162 || target->GetEntry() == 153964)
            && target->GetExactDist(CombatAnchor()) <= CombatRadius;
    }
    Unit* SelectAssistTarget(Player* owner)
    {
        if (Unit* target = me->GetVictim())
            if (CanAssistTarget(target))
                return target;
        if (Unit* target = owner->getAttackerForHelper())
            if (CanAssistTarget(target))
                return target;
        // The owner's helper query returns one arbitrary combat opponent. A
        // distant Bloodbeak must not hide an eligible nearby wave from us.
        std::vector<Creature*> enemies;
        me->GetCreatureListWithOptionsInGrid(enemies, CombatRadius,
            { .PrivateObjectOwnerGuid = _owner });
        Unit* nearest = nullptr;
        float nearestDistance = CombatRadius;
        for (Creature* enemy : enemies)
            if (CanAssistTarget(enemy))
            {
                float distance = me->GetExactDist(enemy);
                if (distance < nearestDistance)
                {
                    nearest = enemy;
                    nearestDistance = distance;
                }
            }
        return nearest;
    }
    void AttackStart(Unit* target) override
    {
        if (_returning || !_entryComplete || _movingToAnchor || !CanAssistTarget(target))
            return;
        _movingToAnchor = false;
        if (IsCasterCompanion())
            AttackStartNoMove(target);
        else
            ScriptedAI::AttackStart(target);
        _hadTarget = me->GetVictim() == target;
    }
    void ReturnToCombatAnchor()
    {
        // The captured ready pose also persists with combat references.
        // It is an animation state, not a channel or an idle spell cast.
        me->SetEmoteState(EMOTE_STATE_READY1H);
        if (_returning || !_entryComplete || _movingToAnchor
            || me->GetExactDist2d(CombatAnchor()) <= 1.0f)
            return;
        me->GetMotionMaster()->Clear();
        _movingToAnchor = true;
        // Kee-La and Bo return at 10 m/s and restore this facing, even
        // when another member of the same wave is still alive nearby.
        me->GetMotionMaster()->MovePoint(557637, CombatAnchor(), true, 1.441203475f, 10.0f,
            MovementWalkRunSpeedSelectionMode::ForceRun);
    }
    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == 557637)
            _movingToAnchor = false;
    }
    void UpdateEntryMovement(uint32 diff)
    {
        if (!_entryStarted)
        {
            if (_entryDelay > diff)
            {
                _entryDelay -= diff;
                return;
            }
            HarpyRescueRouteSegment const& route = HarpyCompanionEntryRoute(me->GetEntry());
            me->GetMotionMaster()->Clear();
            HarpyLaunchCompanionEntry(me, route);
            _entryRemaining = route.Duration;
            _entryStarted = true;
            return;
        }
        if (_entryRemaining > diff)
            _entryRemaining -= diff;
        else
        {
            _entryRemaining = 0;
            _entryComplete = true;
            me->SetEmoteState(EMOTE_STATE_READY1H);
        }
    }
    void SetData(uint32 id, uint32 value) override
    {
        if (id == HarpyCompanionReveal)
        {
            _revealed = value != 0;
            me->SetVisible(_revealed);
        }
    }
    void DoAction(int32 action) override
    {
        if (action != HarpyBeginReturn || _returning)
            return;
        _returning = true;
        // Captured companions lose Bloodbeak's bleed after victory.
        me->RemoveAurasDueToSpell(317561);
        // Retail permits an in-flight heal to finish after Bloodbeak dies.
        // The return path begins later; ending combat must not cancel the cast.
        me->CombatStop(false);
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->Clear();
        auto const& route = HarpyReturnRoute(me->GetEntry());
        for (uint32 i = 0; i < route.size(); ++i)
            _events.ScheduleEvent(100 + i, Milliseconds(route[i].Offset));
        me->DespawnOrUnsummon(16s);
    }
    void UpdateAI(uint32 diff) override
    {
        Player* owner = ObjectAccessor::FindConnectedPlayer(_owner);
        if (!HarpyRescueOwnerValid(owner, true))
        {
            me->DespawnOrUnsummon();
            return;
        }
        if (!_revealed)
            return;
        if (!_returning && !_entryComplete)
        {
            UpdateEntryMovement(diff);
            return;
        }
        _events.Update(diff);
        while (uint32 event = _events.ExecuteEvent())
        {
            auto const& route = HarpyReturnRoute(me->GetEntry());
            if (event >= 100 && event - 100 < route.size())
                HarpyLaunchRoute(me, route[event - 100]);
        }
        // Native credit can complete the quest before the controller's next
        // Finish event. Wait here until it explicitly starts the return route.
        if (_returning || owner->GetQuestStatus(HarpyProfile(owner).RescueQuest) == QUEST_STATUS_COMPLETE)
        {
            if (!me->HasUnitState(UNIT_STATE_CASTING))
                me->SetEmoteState(EMOTE_STATE_READY1H);
            return;
        }
        if (_combatTimer > diff)
            _combatTimer -= diff;
        else
            _combatTimer = 0;
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;
        // Support casts must remain available while an anchor move is pending.
        // Navigation can adjust Z, and the player may need healing during that
        // short reposition even when no hostile is currently in attack range.
        if (!_combatTimer && IsCasterCompanion())
        {
            Unit* healTarget = nullptr;
            if (HarpyProfile(owner).HealSpell && owner->HealthBelowPct(80))
                healTarget = owner;
            else if (HarpyProfile(owner).HealSpell && me->HealthBelowPct(60))
                healTarget = me;
            if (healTarget)
            {
                if (_movingToAnchor)
                {
                    me->GetMotionMaster()->Clear();
                    _movingToAnchor = false;
                }
                me->StopMoving();
                if (DoCast(healTarget, HarpyProfile(owner).HealSpell) == SPELL_CAST_OK)
                {
                    me->SetEmoteState(EMOTE_ONESHOT_NONE);
                    if (HarpyProfile(owner).CoverSpell)
                        DoCastSelf(HarpyProfile(owner).CoverSpell, true);
                    _combatTimer = 2500;
                    return;
                }
            }
        }
        // Let an active point move finish and apply its final facing.
        // Only a stopped arrival needs the XY ground-height fallback.
        if (_movingToAnchor && me->IsStopped() && me->GetExactDist2d(CombatAnchor()) <= 1.0f)
        {
            me->GetMotionMaster()->Clear();
            _movingToAnchor = false;
        }
        Unit* victim = me->GetVictim();
        // Recover the combat position before selecting the next enemy.
        // A nearby surviving wave must not skip this captured return.
        if (_hadTarget && (!victim || !victim->IsAlive()))
        {
            _hadTarget = false;
            me->CombatStop(true);
            ReturnToCombatAnchor();
        }
        else if ((victim && !CanAssistTarget(victim))
            || (!IsCasterCompanion() && me->GetExactDist2d(CombatAnchor()) > CombatRadius))
        {
            _hadTarget = false;
            me->CombatStop(true);
            ReturnToCombatAnchor();
        }
        if (_movingToAnchor)
            return;
        // Acquire a target before deciding to go idle at the anchor. Acquiring
        // the next wave must not wait for the companion ability's cooldown.
        if (!UpdateVictim())
            if (Unit* target = SelectAssistTarget(owner))
                AttackStart(target);
        if (!UpdateVictim() || !CanAssistTarget(me->GetVictim()))
        {
            ReturnToCombatAnchor();
            return;
        }
        if (_combatTimer)
            return;
        if (IsCasterCompanion())
            DoCastVictim(HarpyProfile(owner).CasterSpell);
        else
            DoCastSelf(3391);
        _combatTimer = IsCasterCompanion() ? HarpyProfile(owner).CasterInterval : 8000;
    }
private:
    ObjectGuid _owner;
    EventMap _events;
    uint32 _combatTimer = 1000;
    uint32 _entryDelay = 0;
    uint32 _entryRemaining = 0;
    bool _entryStarted = false;
    bool _entryComplete = false;
    bool _movingToAnchor = false;
    bool _hadTarget = false;
    bool _returning = false;
    bool _revealed = true;
};

bool HarpyRescueCombatVoiceAllowed(Creature const* speaker);

constexpr int32 HarpyRestoreReturn = 557638;
std::mutex HarpyReturnReceiptMutex;
GuidUnorderedSet HarpyCompletedReturns;

bool HarpyReturnCompleted(ObjectGuid const& owner)
{
    std::lock_guard<std::mutex> lock(HarpyReturnReceiptMutex);
    return HarpyCompletedReturns.contains(owner);
}

void HarpyRecordReturn(ObjectGuid const& owner)
{
    std::lock_guard<std::mutex> lock(HarpyReturnReceiptMutex);
    HarpyCompletedReturns.insert(owner);
}

void HarpyForgetReturn(ObjectGuid const& owner)
{
    std::lock_guard<std::mutex> lock(HarpyReturnReceiptMutex);
    HarpyCompletedReturns.erase(owner);
}

void HarpyOwnerTalk(Creature* speaker, uint8 group, Player* owner, bool playSound = true)
{
    if (!owner || !owner->IsInWorld() || !speaker->IsInMap(owner))
        return;
    // A whisper target does not restrict normal SAY delivery. Keep the native
    // localized text/emote/sound builder, but explicitly select this recipient.
    sCreatureTextMgr->SendChat(speaker, group, owner, CHAT_MSG_ADDON, LANG_ADDON,
        TEXT_RANGE_PERSONAL, 0, SoundKitPlayType::Normal, TEAM_OTHER, false, nullptr, playSound);
}

void HarpyRescueCombatTalk(Creature* speaker, uint8 group)
{
    // Local priority policy: keep captured bark text while protecting quest VO.
    // Native packets can overlap; a native server-side silence gate is unproven.
    if (speaker->IsPrivateObject())
    {
        HarpyOwnerTalk(speaker, group, ObjectAccessor::FindConnectedPlayer(speaker->GetPrivateObjectOwner()),
            HarpyRescueCombatVoiceAllowed(speaker));
        return;
    }
    sCreatureTextMgr->SendChat(speaker, group, speaker, CHAT_MSG_ADDON, LANG_ADDON,
        TEXT_RANGE_NORMAL, 0, SoundKitPlayType::Normal, TEAM_OTHER, false, nullptr,
        HarpyRescueCombatVoiceAllowed(speaker));
}

struct npc_harpy_rescue_enemy : public ScriptedAI
{
    explicit npc_harpy_rescue_enemy(Creature* creature) : ScriptedAI(creature) { }
    void JustEngagedWith(Unit*) override
    {
        if (me->GetEntry() == 155192 && roll_chance(50))
            HarpyRescueCombatTalk(me, 0);
    }
    void JustDied(Unit*) override
    {
        if (me->GetEntry() == 155192 && roll_chance(25))
            HarpyRescueCombatTalk(me, 1);
    }
    void IsSummonedBy(WorldObject*) override
    {
        _owner = me->GetPrivateObjectOwner();
        me->SetFaction(me->GetEntry() == 153964 ? 16 : 14);
        if (me->GetEntry() == 153964)
            me->SetDisableGravity(true);
        if (Player* owner = ObjectAccessor::FindConnectedPlayer(_owner))
            AttackStart(owner);
    }
    void UpdateAI(uint32 diff) override
    {
        if (!_owner.IsEmpty() && !HarpyRescueOwnerValid(ObjectAccessor::FindConnectedPlayer(_owner), false))
        {
            if (me->IsAlive())
                me->DespawnOrUnsummon();
            return;
        }
        if (!UpdateVictim())
            return;
        if (_spellTimer > diff)
            _spellTimer -= diff;
        else if (!me->HasUnitState(UNIT_STATE_CASTING))
        {
            if (me->GetEntry() == 153964)
                me->CastSpell(me->GetVictim()->GetPosition(), 317559, false);
            else if (me->GetEntry() == 169162)
                DoCastVictim(275012);
            _spellTimer = me->GetEntry() == 153964 ? 11000 : 8000;
        }
    }
private:
    ObjectGuid _owner;
    uint32 _spellTimer = 3000;
};

struct npc_meredy_harpy_rescue : public ScriptedAI
{
    explicit npc_meredy_harpy_rescue(Creature* creature) : ScriptedAI(creature) { }
    enum Events : uint32 { Speak = 1, Wave, RevealSecondHelper, Boss, Finish, RemoveAttempt };
    struct Attempt
    {
        EventMap Events;
        GuidUnorderedSet Enemies;
        GuidUnorderedSet Creatures;
        std::array<ObjectGuid, 2> Helpers;
        ObjectGuid Boss;
        uint32 WaveIndex = 0;
        uint32 CreditRetries = 0;
        uint32 IntroVoiceRemaining = 0;
        uint32 ReturnRecoveryRemaining = 0;
        bool Returning = false;
        bool ReturnSuspended = false;
        bool ReturnPresentationStarted = false;
        bool Aborted = false;
    };
    void InitializeAI() override
    {
        if (!me->IsPrivateObject())
            return;
        _returnOwner = me->GetPrivateObjectOwner();
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
        me->SetReactState(REACT_PASSIVE);
        me->RemoveAura(305513);
        me->CastSpell(me, 313541, true);
        me->GetMotionMaster()->Clear();
        _returnEvents.ScheduleEvent(Speak, Milliseconds(HarpyRitualProfile(me->GetEntry()).ReturnSpeech));
        for (uint32 i = 0; i < HarpyReturnRoute(me->GetEntry()).size(); ++i)
            _returnEvents.ScheduleEvent(100 + i, Milliseconds(HarpyReturnRoute(me->GetEntry())[i].Offset));
        me->DespawnOrUnsummon(16s);
    }
    bool OnGossipHello(Player* player) override
    {
        return me->IsPrivateObject() || !HarpyRescueOwnerValid(player, false)
            || player->GetQuestObjectiveData(HarpyProfile(player).RescueQuest, HarpyProfile(player).RescueObjective) != 0
            || HarpyProfile(player).RitualEntry != me->GetEntry()
            || _attempts.contains(player->GetGUID());
    }
    bool OnGossipSelect(Player* player, uint32 menu, uint32 orderIndex) override
    {
        if (menu != HarpyRitualProfile(me->GetEntry()).GossipMenu || orderIndex != 0 || OnGossipHello(player)
            || !me->IsWithinDistInMap(player, 10.0f))
            return true;
        CloseGossipMenuFor(player);
        auto [itr, inserted] = _attempts.try_emplace(player->GetGUID());
        if (inserted)
        {
            uint32 duration = HarpyIntroVoiceDuration(player);
            if (duration)
                itr->second.IntroVoiceRemaining = HarpyProfile(player).StartSpeech + duration;
            itr->second.Events.ScheduleEvent(Speak, Milliseconds(HarpyProfile(player).StartSpeech));
            itr->second.Events.ScheduleEvent(Wave, Milliseconds(HarpyProfile(player).FirstWave));
            me->setActive(true);
        }
        return true;
    }
    TempSummon* SpawnOwned(Player* owner, Attempt& attempt, uint32 entry, Position const& position, bool abortOnFailure = true)
    {
        TempSummon* summon = me->SummonCreature(entry, position, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60s, 0, 0, owner->GetGUID());
        if (summon)
        {
            PhasingHandler::InheritPhaseShift(summon, owner);
            attempt.Creatures.insert(summon->GetGUID());
            if (entry == 155192 || entry == 169162 || entry == 153964)
                // Helpers are NPCs, not player pets. Keep the encounter owner's
                // native tap so their finishing blow cannot steal quest credit.
                summon->SetTappedBy(owner);
        }
        else if (abortOnFailure)
            attempt.Aborted = true;
        return summon;
    }
    void PlayConversation(Player* owner, Attempt const& attempt, uint32 id)
    {
        if (Conversation* conversation = Conversation::CreateConversation(id, owner, *owner, owner->GetGUID(), nullptr, false))
        {
            conversation->AddActor(HarpyProfile(owner).HelperActors[0], 0, attempt.Helpers[0]);
            conversation->AddActor(HarpyProfile(owner).HelperActors[1], 1, attempt.Helpers[1]);
            conversation->Start();
        }
    }
    void CreateHelpers(Player* owner, Attempt& attempt)
    {
        std::array<uint32, 2> entries = HarpyProfile(owner).Helpers;
        std::array<Position, 2> positions = {{
            { 494.871521f, -2383.690918f, 155.859055f, 0.0f },
            { 492.396606f, -2373.756348f, 158.283875f, 0.0f }
        }};
        if (owner->GetTeamId() == TEAM_HORDE)
        {
            positions[0].Relocate(494.779510f, -2383.690918f, 155.859055f, 1.338476f);
            positions[1].Relocate(492.379669f, -2373.747314f, 158.273880f, 1.399862f);
        }
        for (uint32 i = 0; i < entries.size(); ++i)
            if (TempSummon* helper = SpawnOwned(owner, attempt, entries[i], positions[i]))
            {
                attempt.Helpers[i] = helper->GetGUID();
                if (i == 1)
                    helper->AI()->SetData(HarpyCompanionReveal, 0);
            }
        attempt.Events.ScheduleEvent(RevealSecondHelper, Milliseconds(HarpyProfile(owner).HelperReveal));
        PlayConversation(owner, attempt, HarpyProfile(owner).HelpConversation);
    }
    void SummonedCreatureDies(Creature* summon, Unit*) override
    {
        auto itr = _attempts.find(summon->GetPrivateObjectOwner());
        if (itr == _attempts.end())
            return;
        Attempt& attempt = itr->second;
        if (attempt.Boss == summon->GetGUID())
        {
            attempt.Returning = true;
            // Bounded process-local recovery of presentation only. The native
            // objective is never replayed, and ordinary later logins do nothing.
            attempt.ReturnRecoveryRemaining = 120000;
            attempt.Events.ScheduleEvent(Finish, 100ms);
            return;
        }
        if (!attempt.Enemies.erase(summon->GetGUID()) || !attempt.Enemies.empty())
            return;
        Player* owner = ObjectAccessor::FindConnectedPlayer(itr->first);
        if (!HarpyRescueOwnerValid(owner, false))
        {
            attempt.Aborted = true;
            return;
        }
        if (attempt.WaveIndex == 2)
            CreateHelpers(owner, attempt);
        if (attempt.WaveIndex == HarpyWaves(owner).size())
        {
            PlayConversation(owner, attempt, HarpyProfile(owner).BossConversation);
            attempt.Events.ScheduleEvent(Boss, Milliseconds(HarpyProfile(owner).BossDelay));
        }
        else
        {
            attempt.Events.ScheduleEvent(Wave, Milliseconds(HarpyProfile(owner).WavePauses[attempt.WaveIndex - 1]));
        }
    }
    void SummonedCreatureDespawn(Creature* summon) override
    {
        auto itr = _attempts.find(summon->GetPrivateObjectOwner());
        if (itr != _attempts.end()
            && (itr->second.Enemies.contains(summon->GetGUID())
                || (itr->second.Boss == summon->GetGUID() && !itr->second.Returning)))
            itr->second.Aborted = true; // Despawning is not a kill and never advances a wave.
    }
    void SetGUID(ObjectGuid const& owner, int32 id) override
    {
        if (id == HarpyRestoreReturn && !me->IsPrivateObject())
        {
            Player* player = ObjectAccessor::FindConnectedPlayer(owner);
            if (!HarpyRescueOwnerValid(player, true) || !me->IsInMap(player)
                || !me->IsWithinDist(player, 100.0f) || HarpyReturnCompleted(owner)
                || !player->GetQuestObjectiveData(HarpyProfile(player).RescueQuest, HarpyProfile(player).RescueObjective))
                return;
            auto [itr, inserted] = _attempts.try_emplace(owner);
            if (!inserted && itr->second.Returning)
                return;
            if (!inserted)
            {
                Cleanup(itr->second);
                itr->second = Attempt{};
            }
            itr->second.Returning = true;
            itr->second.ReturnRecoveryRemaining = 120000;
            itr->second.Events.ScheduleEvent(Finish, 100ms);
            me->setActive(true);
            return;
        }
        if (id != HarpyAbortAttempt || me->IsPrivateObject())
            return;
        // Remove ownership before despawning: callbacks must not find a stale
        // attempt, even when the quest is accepted again before the next tick.
        auto attempt = _attempts.extract(owner);
        if (attempt.empty())
            return;
        attempt.mapped().Events.Reset();
        Cleanup(attempt.mapped());
        if (_attempts.empty())
            me->setActive(false);
    }
    void Cleanup(Attempt& attempt)
    {
        attempt.Enemies.clear();
        std::vector<ObjectGuid> creatures(attempt.Creatures.begin(), attempt.Creatures.end());
        attempt.Creatures.clear();
        for (ObjectGuid guid : creatures)
            if (Creature* creature = ObjectAccessor::GetCreature(*me, guid))
                if (creature->IsAlive())
                    creature->DespawnOrUnsummon(); // Keep dead owned loot until its normal corpse timer.
    }
    void SuspendReturn(Attempt& attempt)
    {
        attempt.Events.Reset();
        Cleanup(attempt);
        attempt.Helpers = {};
        attempt.ReturnSuspended = true;
    }
    bool StartReturnPresentation(Player* owner, Attempt& attempt)
    {
        std::array<Creature*, 2> helpers{};
        for (uint32 i = 0; i < helpers.size(); ++i)
        {
            helpers[i] = ObjectAccessor::GetCreature(*me, attempt.Helpers[i]);
            if (!helpers[i])
            {
                uint32 entry = HarpyProfile(owner).Helpers[i];
                G3D::Vector3 const& start = HarpyReturnRoute(entry).front().Points.front();
                helpers[i] = SpawnOwned(owner, attempt, entry, { start.x, start.y, start.z, 0.0f }, false);
                if (!helpers[i])
                    return false;
                attempt.Helpers[i] = helpers[i]->GetGUID();
            }
        }
        TempSummon* clone = me->SummonPersonalClone(*me, TEMPSUMMON_TIMED_DESPAWN, 16s, 0, 0, owner);
        if (!clone)
            return false;
        attempt.Creatures.insert(clone->GetGUID());
        for (Creature* helper : helpers)
        {
            PhasingHandler::InheritPhaseShift(helper, owner);
            helper->UpdateObjectVisibility();
            helper->AI()->DoAction(HarpyBeginReturn);
        }
        attempt.ReturnPresentationStarted = true;
        attempt.Events.ScheduleEvent(RemoveAttempt, 16s);
        return true;
    }
    void UpdateAI(uint32 diff) override
    {
        if (me->IsPrivateObject())
        {
            Player* owner = ObjectAccessor::FindConnectedPlayer(_returnOwner);
            if (!HarpyRescueOwnerValid(owner, true))
            {
                me->DespawnOrUnsummon();
                return;
            }
            _returnEvents.Update(diff);
            while (uint32 event = _returnEvents.ExecuteEvent())
                if (event == Speak)
                    HarpyOwnerTalk(me, 1, owner);
                else if (event >= 100 && event - 100 < HarpyReturnRoute(me->GetEntry()).size())
                    HarpyLaunchRoute(me, HarpyReturnRoute(me->GetEntry())[event - 100]);
            return;
        }
        for (auto itr = _attempts.begin(); itr != _attempts.end(); )
        {
            Attempt& attempt = itr->second;
            Player* owner = ObjectAccessor::FindConnectedPlayer(itr->first);
            if (!owner || !owner->IsInWorld())
            {
                // Native quest credit is enough to recover on a later login;
                // do not keep this controller active while the owner is offline.
                Cleanup(attempt);
                itr = _attempts.erase(itr);
                continue;
            }
            if (attempt.Returning)
            {
                attempt.ReturnRecoveryRemaining = attempt.ReturnRecoveryRemaining > diff ? attempt.ReturnRecoveryRemaining - diff : 0;
                if (!attempt.ReturnRecoveryRemaining || owner->IsQuestRewarded(HarpyProfile(owner).RescueQuest)
                    || owner->GetQuestStatus(HarpyProfile(owner).RescueQuest) == QUEST_STATUS_NONE
                    || (attempt.ReturnPresentationStarted
                        && !owner->GetQuestObjectiveData(HarpyProfile(owner).RescueQuest, HarpyProfile(owner).RescueObjective)))
                    attempt.Aborted = true;
            }
            // Completion changes the owner's phase before Finish runs. The
            // static ritual controller must retain that owner's return attempt.
            bool ownerAvailable = HarpyRescueOwnerValid(owner, attempt.Returning)
                && me->IsInMap(owner) && me->IsWithinDist(owner, 300.0f);
            if (!attempt.Aborted && attempt.Returning && !ownerAvailable)
            {
                if (!attempt.ReturnSuspended)
                    SuspendReturn(attempt);
                ++itr;
                continue;
            }
            if (attempt.ReturnSuspended && ownerAvailable)
            {
                // An abandoned/reaccepted quest is a new attempt, even if both
                // transitions occurred while the owner was away from this map.
                if (!owner->GetQuestObjectiveData(HarpyProfile(owner).RescueQuest, HarpyProfile(owner).RescueObjective))
                    attempt.Aborted = true;
                else
                {
                    attempt.ReturnSuspended = false;
                    attempt.Events.ScheduleEvent(Finish, 100ms);
                }
            }
            if (attempt.Aborted || !ownerAvailable)
            {
                Cleanup(attempt);
                itr = _attempts.erase(itr);
                continue;
            }
            attempt.IntroVoiceRemaining = attempt.IntroVoiceRemaining > diff ? attempt.IntroVoiceRemaining - diff : 0;
            attempt.Events.Update(diff);
            while (uint32 event = attempt.Events.ExecuteEvent())
            {
                if (event == Speak)
                {
                    // Protect the actual localized voice duration, independent
                    // of update latency and the first wave's spawn deadline.
                    attempt.IntroVoiceRemaining = HarpyIntroVoiceDuration(owner);
                    HarpyOwnerTalk(me, 0, owner);
                }
                else if (event == Wave && attempt.WaveIndex < HarpyWaves(owner).size())
                {
                    for (HarpyRescueSpawn const& spawn : HarpyWaves(owner)[attempt.WaveIndex++])
                        if (TempSummon* enemy = SpawnOwned(owner, attempt, spawn.Entry, spawn.Location))
                            attempt.Enemies.insert(enemy->GetGUID());
                }
                else if (event == RevealSecondHelper)
                {
                    if (Creature* helper = ObjectAccessor::GetCreature(*me, attempt.Helpers[1]))
                        helper->AI()->SetData(HarpyCompanionReveal, 1);
                }
                else if (event == Boss)
                {
                    Position const position = { 490.625f, -2429.618164f, 174.187897f, 1.518376f };
                    if (TempSummon* boss = SpawnOwned(owner, attempt, 153964, position))
                        attempt.Boss = boss->GetGUID();
                }
                else if (event == Finish)
                {
                    // Native Bloodbeak kill credit is authoritative; never replace
                    // it with a timer or a second scripted KilledMonsterCredit.
                    if (!owner->GetQuestObjectiveData(HarpyProfile(owner).RescueQuest, HarpyProfile(owner).RescueObjective))
                    {
                        if (++attempt.CreditRetries < 50)
                            attempt.Events.ScheduleEvent(Finish, 100ms);
                        else
                            attempt.Aborted = true;
                        continue;
                    }
                    if (!StartReturnPresentation(owner, attempt))
                    {
                        Cleanup(attempt);
                        attempt.Helpers = {};
                        attempt.Events.ScheduleEvent(Finish, 1s);
                    }
                }
                else if (event == RemoveAttempt)
                {
                    HarpyRecordReturn(itr->first);
                    attempt.Aborted = true;
                }
            }
            ++itr;
        }
        if (_attempts.empty())
            me->setActive(false);
    }
    bool IsIntroVoiceActive(ObjectGuid const& owner) const
    {
        auto itr = _attempts.find(owner);
        return itr != _attempts.end() && itr->second.IntroVoiceRemaining != 0;
    }
private:
    std::map<ObjectGuid, Attempt> _attempts;
    ObjectGuid _returnOwner;
    EventMap _returnEvents;
};

bool HarpyRescueCombatVoiceAllowed(Creature const* speaker)
{
    TempSummon const* summon = speaker->ToTempSummon();
    if (!summon || speaker->GetEntry() != 155192)
        return true;
    Creature* ritual = summon->GetSummonerCreatureBase();
    if (!ritual || (ritual->GetEntry() != 153211 && ritual->GetEntry() != 167298))
        return true;
    auto const* controller = dynamic_cast<npc_meredy_harpy_rescue const*>(ritual->AI());
    return !controller || !controller->IsIntroVoiceActive(speaker->GetPrivateObjectOwner());
}

std::vector<HarpyRescueRouteSegment> const HarpyIntroHenryRoute = {
    { 4457, 2950, {
        { 254.133682251f, -2328.142333984f, 80.921897888f },
        { 254.289070129f, -2328.252563477f, 81.159942627f },
        { 258.789070129f, -2334.752563477f, 81.409942627f },
        { 260.289070129f, -2336.752563477f, 81.659942627f },
        { 262.039070129f, -2337.752563477f, 81.909942627f },
        { 262.789070129f, -2338.252563477f, 81.909942627f },
        { 264.539070129f, -2339.252563477f, 81.909942627f },
        { 266.289070129f, -2340.252563477f, 82.159942627f },
        { 267.039070129f, -2340.752563477f, 82.409942627f },
        { 268.789070129f, -2341.752563477f, 82.909942627f },
        { 270.539070129f, -2342.752563477f, 82.909942627f },
        { 270.944458008f, -2343.362792969f, 82.897987366f },
    } },
    { 5670, 3374, {
        { 259.106079102f, -2335.526611328f, 81.032371521f },
        { 260.461898804f, -2337.070556641f, 81.573200226f },
        { 262.211898804f, -2338.070556641f, 81.823200226f },
        { 262.961898804f, -2338.570556641f, 82.073200226f },
        { 264.711898804f, -2339.570556641f, 82.323200226f },
        { 266.461898804f, -2340.570556641f, 82.573200226f },
        { 267.211898804f, -2341.070556641f, 82.823200226f },
        { 268.961898804f, -2341.820556641f, 82.823200226f },
        { 270.711898804f, -2342.820556641f, 83.073200226f },
        { 270.961898804f, -2343.070556641f, 83.073200226f },
        { 273.711898804f, -2344.320556641f, 83.323200226f },
        { 274.711898804f, -2344.570556641f, 83.573200226f },
        { 276.461898804f, -2345.320556641f, 83.823200226f },
        { 277.461898804f, -2345.820556641f, 84.073200226f },
        { 279.211898804f, -2346.570556641f, 84.323200226f },
        { 280.961898804f, -2347.320556641f, 84.573200226f },
        { 282.317718506f, -2348.114501953f, 84.614028931f },
    } },
    { 8102, 2017, {
        { 275.414215088f, -2345.228515625f, 83.552406311f },
        { 276.701034546f, -2345.754028320f, 84.184967041f },
        { 277.701034546f, -2346.004028320f, 84.434967041f },
        { 279.451034546f, -2346.754028320f, 84.684967041f },
        { 281.451034546f, -2347.504028320f, 84.684967041f },
        { 282.451034546f, -2347.754028320f, 84.684967041f },
        { 285.201034546f, -2348.754028320f, 85.184967041f },
        { 286.201034546f, -2349.004028320f, 85.434967041f },
        { 288.201034546f, -2349.504028320f, 85.684967041f },
        { 289.951034546f, -2350.004028320f, 85.934967041f },
        { 290.487854004f, -2350.279541016f, 85.817527771f },
    }, 1s },
};
std::vector<HarpyRescueRouteSegment> const HarpyIntroKeeLaRoute = {
    { 5670, 1828, {
        { 251.119796753f, -2329.357666016f, 80.982322693f },
        { 251.454002380f, -2329.368041992f, 81.141056061f },
        { 257.704002380f, -2337.868041992f, 81.141056061f },
        { 259.454002380f, -2340.368041992f, 81.391056061f },
        { 259.788208008f, -2340.878417969f, 81.299789429f },
    } },
    { 6886, 2438, {
        { 256.550415039f, -2336.569824219f, 80.978797913f },
        { 258.067749023f, -2338.232788086f, 81.424228668f },
        { 259.817749023f, -2340.482788086f, 81.674228668f },
        { 260.067749023f, -2340.982788086f, 81.674228668f },
        { 261.817749023f, -2339.982788086f, 81.924228668f },
        { 263.067749023f, -2341.232788086f, 81.924228668f },
        { 263.817749023f, -2341.982788086f, 81.924228668f },
        { 265.317749023f, -2342.982788086f, 82.174228668f },
        { 266.067749023f, -2343.482788086f, 82.424228668f },
        { 267.817749023f, -2344.982788086f, 82.674228668f },
        { 269.067749023f, -2345.982788086f, 82.924228668f },
        { 269.585083008f, -2348.395751953f, 82.869659424f },
    } },
    { 8102, 2751, {
        { 263.196777344f, -2341.344726562f, 81.717521667f },
        { 264.186935425f, -2341.834716797f, 82.372436523f },
        { 265.686935425f, -2343.084716797f, 82.372436523f },
        { 266.436935425f, -2343.834716797f, 82.622436523f },
        { 267.936935425f, -2345.084716797f, 82.872436523f },
        { 269.186935425f, -2346.084716797f, 83.122436523f },
        { 269.936935425f, -2348.084716797f, 83.122436523f },
        { 271.686935425f, -2349.084716797f, 83.372436523f },
        { 273.186935425f, -2350.084716797f, 83.622436523f },
        { 274.936935425f, -2350.834716797f, 83.872436523f },
        { 276.686935425f, -2351.834716797f, 84.122436523f },
        { 277.686935425f, -2352.334716797f, 84.372436523f },
        { 279.436935425f, -2353.084716797f, 84.622436523f },
        { 280.177093506f, -2353.824707031f, 84.527351379f },
    } },
    { 9345, 3167, {
        { 269.536987305f, -2348.214111328f, 82.859863281f },
        { 271.529235840f, -2349.349243164f, 83.632629395f },
        { 273.279235840f, -2350.099243164f, 83.882629395f },
        { 275.279235840f, -2351.099243164f, 84.132629395f },
        { 277.029235840f, -2352.099243164f, 84.382629395f },
        { 277.779235840f, -2352.599243164f, 84.632629395f },
        { 279.529235840f, -2353.099243164f, 84.632629395f },
        { 280.529235840f, -2353.599243164f, 84.632629395f },
        { 282.029235840f, -2353.849243164f, 84.882629395f },
        { 284.279235840f, -2354.349243164f, 85.632629395f },
        { 285.029235840f, -2354.599243164f, 85.882629395f },
        { 287.029235840f, -2354.349243164f, 85.632629395f },
        { 288.779235840f, -2355.099243164f, 86.132629395f },
        { 290.779235840f, -2355.849243164f, 86.382629395f },
        { 292.521484375f, -2356.984375000f, 86.405395508f },
    }, 1s },
};
std::vector<HarpyRescueRouteSegment> const HarpyMissionHenryRoute = {
    { 9332, 2996, {
        { 392.494781494f, -2440.421875000f, 125.578575134f },
        { 392.763885498f, -2440.353271484f, 125.683635712f },
        { 395.513885498f, -2441.603271484f, 127.183635712f },
        { 396.513885498f, -2442.103271484f, 127.683635712f },
        { 397.263885498f, -2442.353271484f, 127.933635712f },
        { 398.263885498f, -2442.853271484f, 128.433635712f },
        { 400.013885498f, -2443.603271484f, 128.933635712f },
        { 401.013885498f, -2443.853271484f, 129.433635712f },
        { 402.513885498f, -2444.603271484f, 129.683635712f },
        { 403.513885498f, -2445.103271484f, 130.183635712f },
        { 404.263885498f, -2445.353271484f, 130.433635712f },
        { 406.263885498f, -2447.353271484f, 131.683635712f },
        { 407.763885498f, -2448.853271484f, 132.183635712f },
        { 408.263885498f, -2449.603271484f, 132.683635712f },
        { 409.763885498f, -2451.103271484f, 133.183635712f },
        { 410.532989502f, -2452.284667969f, 133.288696289f },
    }, 1s },
};
std::vector<HarpyRescueRouteSegment> const HarpyMissionKeeLaRoute = {
    { 6895, 2444, {
        { 390.868072510f, -2443.600830078f, 125.147674561f },
        { 392.737854004f, -2444.857666016f, 125.965270996f },
        { 394.237854004f, -2446.107666016f, 126.965270996f },
        { 395.737854004f, -2447.357666016f, 127.465270996f },
        { 397.237854004f, -2448.607666016f, 128.215270996f },
        { 397.737854004f, -2449.107666016f, 128.215270996f },
        { 398.487854004f, -2449.357666016f, 128.715270996f },
        { 399.237854004f, -2450.107666016f, 129.215270996f },
        { 399.987854004f, -2450.607666016f, 129.465270996f },
        { 401.737854004f, -2451.607666016f, 129.965270996f },
        { 404.237854004f, -2453.357666016f, 131.215270996f },
        { 405.607635498f, -2454.614501953f, 131.282867432f },
    }, 1s },
};

Creature* HarpyStaticActor(Player* player, std::string_view role, uint32 entry)
{
    if (role.empty())
        return nullptr;

    // Every caller is near the relevant intro or mission actors. Resolve the
    // static role in loaded nearby cells without coupling scripts to DB GUIDs.
    std::vector<Creature*> candidates;
    player->GetCreatureListWithOptionsInGrid(candidates, 100.0f,
        { .CreatureId = entry, .StringId = role, .IgnorePhases = true, .IgnorePrivateObjects = true });

    Creature* actor = nullptr;
    for (Creature* candidate : candidates)
    {
        if (!candidate->IsInWorld() || candidate->IsPrivateObject() || !candidate->GetCreatureData())
            continue;
        if (actor)
            return nullptr;
        actor = candidate;
    }
    return actor;
}

// Quest55882, capture6607bf34...f953d45: Henry, Kee-La and Meredy have
// separate smooth personal replacements and eight short departure commands.
// Only the observed departure is reproduced; no full escort to camp is inferred.
constexpr uint32 MessageToBaseQuest = 55882;
constexpr uint32 MessageToBaseHenry = 156859;
constexpr uint32 MessageToBaseMode = 3;
constexpr uint32 MessageToBaseActorQuery = 5588201;
constexpr uint32 MessageToBaseGreetingEvent = 2;
constexpr uint32 MessageToBaseFinishEvent = 3;

struct MessageToBaseActor
{
    uint32 Entry;
    std::string_view Role;
    Position Start;
    uint32 Lifetime;
};

std::array<MessageToBaseActor, 3> const MessageToBaseActors = {{
    { 156859, "exiles_reach_harpy_mission_156859", { 392.494781494f, -2440.421875000f, 125.578575134f, 5.319563389f }, 11277 }, // Henry Garrick
    { 156860, "exiles_reach_harpy_mission_156860", { 390.868072510f, -2443.600830078f, 125.147674561f, 0.448410809f }, 11716 }, // Kee-La
    { 156882, "exiles_reach_harpy_report_to_base_156882", { 393.218750000f, -2442.930664062f, 125.996780396f, 2.787691593f }, 11277 }, // Meredy Huntswell
}};

bool MessageToBaseActorEntry(uint32 entry)
{
    return std::ranges::any_of(MessageToBaseActors, [entry](MessageToBaseActor const& actor) { return actor.Entry == entry; });
}

uint32 MessageToBaseLifetime(uint32 entry)
{
    for (MessageToBaseActor const& actor : MessageToBaseActors)
        if (actor.Entry == entry)
            return actor.Lifetime;
    return 0;
}

struct MessageToBaseAttempt
{
    uint64 Id = 0;
    std::array<ObjectGuid, 3> Clones;
    bool ArrivalSpoken = false;
};

std::mutex MessageToBaseMutex;
std::map<ObjectGuid, MessageToBaseAttempt> MessageToBaseAttempts;
uint64 MessageToBaseNextAttempt = 0;

bool MessageToBaseQuestTaken(Player const* player)
{
    if (!player || player->GetTeam() != ALLIANCE || player->IsQuestRewarded(MessageToBaseQuest))
        return false;
    QuestStatus status = player->GetQuestStatus(MessageToBaseQuest);
    return status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE;
}

bool MessageToBaseActive(Player const* player)
{
    return MessageToBaseQuestTaken(player) && player->IsInWorld()
        && player->IsAlive() && player->GetMapId() == 2175;
}

bool MessageToBasePrerequisites(Player const* player)
{
    return player && player->IsQuestRewarded(55763) && player->IsQuestRewarded(55764)
        && player->IsQuestRewarded(55881);
}

uint64 MessageToBaseReserve(ObjectGuid owner)
{
    std::lock_guard<std::mutex> lock(MessageToBaseMutex);
    if (MessageToBaseAttempts.count(owner))
        return 0;
    uint64 attempt = ++MessageToBaseNextAttempt;
    MessageToBaseAttempts.emplace(owner, MessageToBaseAttempt{ attempt, {} });
    return attempt;
}

bool MessageToBaseBind(ObjectGuid owner, uint64 attempt, std::array<Creature*, 3> const& clones)
{
    std::lock_guard<std::mutex> lock(MessageToBaseMutex);
    auto itr = MessageToBaseAttempts.find(owner);
    if (itr == MessageToBaseAttempts.end() || itr->second.Id != attempt)
        return false;
    for (uint32 i = 0; i < clones.size(); ++i)
        itr->second.Clones[i] = clones[i]->GetGUID();
    return true;
}

void MessageToBaseCancelReservation(ObjectGuid owner, uint64 attempt)
{
    std::lock_guard<std::mutex> lock(MessageToBaseMutex);
    auto itr = MessageToBaseAttempts.find(owner);
    if (itr != MessageToBaseAttempts.end() && itr->second.Id == attempt)
        MessageToBaseAttempts.erase(itr);
}

bool MessageToBaseOwns(ObjectGuid owner, ObjectGuid clone)
{
    std::lock_guard<std::mutex> lock(MessageToBaseMutex);
    auto itr = MessageToBaseAttempts.find(owner);
    return itr != MessageToBaseAttempts.end() && std::ranges::find(itr->second.Clones, clone) != itr->second.Clones.end();
}

void MessageToBaseDetach(ObjectGuid owner, ObjectGuid clone)
{
    std::lock_guard<std::mutex> lock(MessageToBaseMutex);
    auto itr = MessageToBaseAttempts.find(owner);
    if (itr == MessageToBaseAttempts.end())
        return;
    for (ObjectGuid& actor : itr->second.Clones)
        if (actor == clone)
            // Retain the spent attempt: duplicate callbacks must not replay it.
            actor.Clear();
}

void MessageToBaseCleanup(Player* player, bool keepAttempt = false)
{
    std::array<ObjectGuid, 3> cloneGuids{};
    {
        std::lock_guard<std::mutex> lock(MessageToBaseMutex);
        auto itr = MessageToBaseAttempts.find(player->GetGUID());
        if (itr == MessageToBaseAttempts.end())
            return;
        cloneGuids = itr->second.Clones;
        if (keepAttempt)
            itr->second.Clones = {};
        else
            MessageToBaseAttempts.erase(itr);
    }
    if (!player->IsInWorld())
        return;
    for (ObjectGuid const& cloneGuid : cloneGuids)
        if (!cloneGuid.IsEmpty())
            if (Creature* clone = ObjectAccessor::GetCreature(*player, cloneGuid))
                if (MessageToBaseActorEntry(clone->GetEntry()) && clone->IsPrivateObject()
                    && clone->GetPrivateObjectOwner() == player->GetGUID()
                    && clone->AI() && clone->AI()->GetData(MessageToBaseActorQuery))
                    clone->DespawnOrUnsummon();
}

// Capture91 #10143 personal CREATE is the common time origin (49916ms).
// Spline commands overlap; completion and the server cause of removal are not inferred.
std::vector<HarpyRescueRouteSegment> const ReportToBaseHenryRoute = {
    { 6862, 3300, { // packet 10495
        { 392.494781494f, -2440.421875000f, 125.578575134f },
        { 392.388977051f, -2440.157226562f, 125.523559570f },
        { 391.388977051f, -2438.407226562f, 124.773559570f },
        { 390.388977051f, -2436.907226562f, 124.273559570f },
        { 388.138977051f, -2433.407226562f, 122.773559570f },
        { 387.388977051f, -2431.657226562f, 122.023559570f },
        { 386.388977051f, -2430.407226562f, 121.523559570f },
        { 386.138977051f, -2428.657226562f, 121.523559570f },
        { 385.888977051f, -2427.657226562f, 121.023559570f },
        { 385.638977051f, -2426.657226562f, 120.523559570f },
        { 385.138977051f, -2424.657226562f, 119.773559570f },
        { 384.888977051f, -2423.657226562f, 119.523559570f },
        { 384.638977051f, -2422.657226562f, 119.273559570f },
        { 384.388977051f, -2421.907226562f, 118.773559570f },
        { 384.138977051f, -2420.907226562f, 118.523559570f },
        { 383.638977051f, -2418.907226562f, 118.273559570f },
        { 383.283203125f, -2417.892578125f, 117.468544006f },
    } },
    { 9267, 2687, { // packet 10537
        { 384.825439453f, -2424.526855469f, 119.393936157f },
        { 384.619323730f, -2423.368652344f, 119.336318970f },
        { 384.369323730f, -2422.618652344f, 119.086318970f },
        { 384.119323730f, -2421.618652344f, 118.586318970f },
        { 383.869323730f, -2420.618652344f, 118.336318970f },
        { 383.619323730f, -2418.618652344f, 118.086318970f },
        { 383.369323730f, -2417.618652344f, 117.586318970f },
        { 382.619323730f, -2415.868652344f, 117.086318970f },
        { 382.119323730f, -2414.868652344f, 116.586318970f },
        { 381.619323730f, -2414.118652344f, 116.586318970f },
        { 381.369323730f, -2413.368652344f, 116.586318970f },
        { 381.119323730f, -2412.368652344f, 116.086318970f },
        { 380.869323730f, -2411.368652344f, 115.836318970f },
        { 380.369323730f, -2410.618652344f, 115.586318970f },
        { 379.619323730f, -2408.618652344f, 115.086318970f },
        { 379.119323730f, -2407.868652344f, 114.586318970f },
        { 378.369323730f, -2405.868652344f, 114.336318970f },
        { 377.913208008f, -2405.210205078f, 113.778694153f },
    }, 1s },
};

std::vector<HarpyRescueRouteSegment> const ReportToBaseKeeLaRoute = {
    { 6048, 2478, { // packet 10488
        { 390.868072510f, -2443.600830078f, 125.147674561f },
        { 389.630218506f, -2441.833496094f, 124.253761292f },
        { 388.130218506f, -2440.333496094f, 123.753761292f },
        { 386.880218506f, -2438.833496094f, 123.003761292f },
        { 386.130218506f, -2438.083496094f, 122.503761292f },
        { 384.880218506f, -2436.583496094f, 122.253761292f },
        { 384.380218506f, -2436.083496094f, 121.753761292f },
        { 383.880218506f, -2435.333496094f, 121.503761292f },
        { 383.130218506f, -2434.583496094f, 121.503761292f },
        { 382.380218506f, -2433.833496094f, 121.003761292f },
        { 381.880218506f, -2433.083496094f, 120.753761292f },
        { 380.380218506f, -2431.583496094f, 120.503761292f },
        { 379.130218506f, -2430.083496094f, 119.753761292f },
        { 378.392364502f, -2429.565917969f, 119.359848022f },
    } },
    { 7231, 2983, { // packet 10503
        { 384.900909424f, -2436.880615234f, 121.828407288f },
        { 384.142303467f, -2435.890869141f, 121.374404907f },
        { 383.642303467f, -2435.140869141f, 121.374404907f },
        { 382.892303467f, -2434.390869141f, 121.124404907f },
        { 382.142303467f, -2433.640869141f, 120.874404907f },
        { 381.642303467f, -2432.890869141f, 120.624404907f },
        { 380.142303467f, -2431.390869141f, 120.124404907f },
        { 379.142303467f, -2429.890869141f, 119.624404907f },
        { 378.642303467f, -2429.390869141f, 119.624404907f },
        { 378.392303467f, -2428.390869141f, 119.374404907f },
        { 377.642303467f, -2426.640869141f, 119.124404907f },
        { 377.142303467f, -2424.890869141f, 118.624404907f },
        { 376.642303467f, -2422.890869141f, 118.124404907f },
        { 375.892303467f, -2420.890869141f, 117.874404907f },
        { 375.392303467f, -2419.140869141f, 117.374404907f },
        { 374.642303467f, -2417.140869141f, 116.874404907f },
        { 374.383697510f, -2416.901123047f, 116.420410156f },
    } },
    { 8463, 3895, { // packet 10521
        { 378.758514404f, -2429.966552734f, 119.377998352f },
        { 378.420043945f, -2429.249023438f, 119.485488892f },
        { 378.170043945f, -2428.249023438f, 119.235488892f },
        { 377.420043945f, -2426.499023438f, 118.735488892f },
        { 376.920043945f, -2424.499023438f, 118.485488892f },
        { 376.170043945f, -2422.749023438f, 117.735488892f },
        { 375.670043945f, -2420.749023438f, 117.735488892f },
        { 375.170043945f, -2418.749023438f, 117.235488892f },
        { 374.420043945f, -2416.999023438f, 116.735488892f },
        { 374.420043945f, -2416.749023438f, 116.485488892f },
        { 374.420043945f, -2415.749023438f, 116.485488892f },
        { 373.920043945f, -2413.999023438f, 115.985488892f },
        { 373.420043945f, -2411.999023438f, 115.735488892f },
        { 373.170043945f, -2410.999023438f, 115.735488892f },
        { 372.920043945f, -2410.249023438f, 115.485488892f },
        { 372.170043945f, -2408.249023438f, 114.735488892f },
        { 371.920043945f, -2407.249023438f, 114.735488892f },
        { 371.420043945f, -2405.249023438f, 114.235488892f },
        { 370.920043945f, -2403.499023438f, 113.735488892f },
        { 370.081604004f, -2401.031250000f, 112.592979431f },
    }, 1s },
};

std::vector<HarpyRescueRouteSegment> const ReportToBaseMeredyRoute = {
    { 6048, 2250, { // packet 10489
        { 393.218750000f, -2442.930664062f, 125.996780396f },
        { 392.629333496f, -2441.955078125f, 125.537246704f },
        { 391.379333496f, -2440.455078125f, 125.037246704f },
        { 390.129333496f, -2438.705078125f, 124.287246704f },
        { 389.379333496f, -2437.955078125f, 123.787246704f },
        { 388.129333496f, -2436.455078125f, 123.037246704f },
        { 387.629333496f, -2435.955078125f, 122.787246704f },
        { 386.379333496f, -2434.455078125f, 122.037246704f },
        { 385.129333496f, -2432.955078125f, 121.787246704f },
        { 384.629333496f, -2432.205078125f, 121.037246704f },
        { 383.379333496f, -2430.705078125f, 120.787246704f },
        { 382.539947510f, -2429.979248047f, 120.077713013f },
    } },
    { 7231, 2849, { // packet 10504
        { 387.601562500f, -2436.125488281f, 122.439491272f },
        { 386.337219238f, -2434.231201172f, 121.968864441f },
        { 384.837219238f, -2432.731201172f, 121.468864441f },
        { 384.337219238f, -2431.981201172f, 120.968864441f },
        { 383.087219238f, -2430.231201172f, 120.468864441f },
        { 382.837219238f, -2429.731201172f, 120.218864441f },
        { 382.587219238f, -2428.731201172f, 119.718864441f },
        { 382.087219238f, -2427.731201172f, 119.468864441f },
        { 381.587219238f, -2426.231201172f, 119.218864441f },
        { 381.087219238f, -2425.231201172f, 118.968864441f },
        { 380.837219238f, -2424.231201172f, 118.718864441f },
        { 380.587219238f, -2423.231201172f, 118.718864441f },
        { 380.087219238f, -2422.481201172f, 118.218864441f },
        { 379.837219238f, -2421.481201172f, 117.968864441f },
        { 379.587219238f, -2420.481201172f, 117.718864441f },
        { 379.337219238f, -2419.481201172f, 117.468864441f },
        { 378.587219238f, -2417.731201172f, 116.968864441f },
        { 378.072906494f, -2416.836914062f, 116.498237610f },
    } },
    { 8463, 3530, { // packet 10522
        { 382.164154053f, -2428.876464844f, 119.567749023f },
        { 382.018707275f, -2427.867919922f, 119.529510498f },
        { 381.268707275f, -2425.867919922f, 119.029510498f },
        { 381.018707275f, -2424.867919922f, 118.779510498f },
        { 380.518707275f, -2424.117919922f, 118.529510498f },
        { 380.268707275f, -2423.117919922f, 118.279510498f },
        { 380.018707275f, -2422.117919922f, 118.029510498f },
        { 379.518707275f, -2421.117919922f, 117.779510498f },
        { 379.268707275f, -2420.367919922f, 117.529510498f },
        { 379.018707275f, -2419.367919922f, 117.279510498f },
        { 378.268707275f, -2417.367919922f, 116.779510498f },
        { 378.018707275f, -2416.617919922f, 116.779510498f },
        { 378.018707275f, -2415.867919922f, 116.529510498f },
        { 377.518707275f, -2413.867919922f, 116.279510498f },
        { 377.268707275f, -2413.117919922f, 116.029510498f },
        { 376.768707275f, -2412.117919922f, 115.779510498f },
        { 376.518707275f, -2411.117919922f, 115.279510498f },
        { 376.268707275f, -2410.117919922f, 115.029510498f },
        { 376.018707275f, -2409.117919922f, 114.779510498f },
        { 375.518707275f, -2407.367919922f, 114.279510498f },
        { 374.768707275f, -2405.367919922f, 114.279510498f },
        { 374.518707275f, -2404.367919922f, 114.029510498f },
        { 373.873260498f, -2402.859375000f, 112.991271973f },
    }, 1s },
};

struct npc_harpy_departing_questgiver : public ScriptedAI
{
    explicit npc_harpy_departing_questgiver(Creature* creature) : ScriptedAI(creature) { }
    void InitializeAI() override
    {
        if (!me->IsPrivateObject())
            return;
        _owner = me->GetPrivateObjectOwner();
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->Clear();
    }
    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (!quest || quest->GetQuestId() != MessageToBaseQuest || me->GetEntry() != MessageToBaseHenry
            || !me->HasNpcFlag(UNIT_NPC_FLAG_QUESTGIVER) || !MessageToBaseActive(player)
            || !MessageToBasePrerequisites(player)
            || player->GetMap() != me->GetMap()
            || (me->IsPrivateObject() && me->GetPrivateObjectOwner() != player->GetGUID()))
            return;
        uint64 attempt = MessageToBaseReserve(player->GetGUID());
        if (!attempt)
            return;
        std::array<Creature*, 3> originals{}, clones{};
        for (uint32 i = 0; i < MessageToBaseActors.size(); ++i)
            if (!(originals[i] = HarpyStaticActor(player, MessageToBaseActors[i].Role, MessageToBaseActors[i].Entry)))
            {
                MessageToBaseCancelReservation(player->GetGUID(), attempt);
                return;
            }
        auto abort = [&]()
        {
            for (Creature* clone : clones)
                if (clone)
                    clone->DespawnOrUnsummon();
            MessageToBaseCancelReservation(player->GetGUID(), attempt);
        };
        for (uint32 i = 0; i < MessageToBaseActors.size(); ++i)
        {
            clones[i] = originals[i]->SummonPersonalClone(MessageToBaseActors[i].Start, TEMPSUMMON_TIMED_DESPAWN, 15s, 0, 0, player);
            if (!clones[i] || !clones[i]->AI())
            {
                abort();
                return;
            }
        }
        if (!MessageToBaseBind(player->GetGUID(), attempt, clones))
        {
            abort();
            return;
        }
        for (Creature* clone : clones)
        {
            clone->AI()->SetData(HarpyDepartureMode, MessageToBaseMode);
            if (!clone->AI()->GetData(MessageToBaseActorQuery))
            {
                abort();
                return;
            }
        }
    }
    void SetData(uint32 id, uint32 value) override
    {
        if (id == HarpyDepartureMode && value == MessageToBaseMode)
        {
            if (_started || !me->IsPrivateObject() || !MessageToBaseActorEntry(me->GetEntry()) || _owner.IsEmpty()
                || !MessageToBaseOwns(_owner, me->GetGUID()))
                return;
            _started = true;
            _messageToBase = true;
            me->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            if (me->GetEntry() == MessageToBaseHenry)
                _events.ScheduleEvent(MessageToBaseGreetingEvent, 2s);
            auto const& route = Route();
            for (uint32 i = 0; i < route.size(); ++i)
                _events.ScheduleEvent(100 + i, Milliseconds(route[i].Offset));
            // A bounded private departure is the implementation choice here;
            // the capture's visibility removal does not prove its server cause.
            _events.ScheduleEvent(MessageToBaseFinishEvent, Milliseconds(MessageToBaseLifetime(me->GetEntry())));
            return;
        }
        if (id != HarpyDepartureMode || _started)
            return;
        _started = true;
        _intro = value == 1;
        auto const& route = Route();
        for (uint32 i = 0; i < route.size(); ++i)
            _events.ScheduleEvent(100 + i, Milliseconds(route[i].Offset));
        if (_intro && (me->GetEntry() == 156833 || me->GetEntry() == 167290))
            _events.ScheduleEvent(1, 1s);
        uint32 lifetime = 1000;
        for (auto const& segment : route)
            lifetime = std::max(lifetime, segment.Offset + segment.Duration + 1000);
        me->DespawnOrUnsummon(Milliseconds(lifetime));
    }
    uint32 GetData(uint32 id) const override
    {
        if (id == MessageToBaseActorQuery)
            return _messageToBase;
        return id == HarpyDepartureMode && _started ? (_messageToBase ? MessageToBaseMode : (_intro ? 1 : 2)) : 0;
    }
    std::vector<HarpyRescueRouteSegment> const& Route() const
    {
        if (_messageToBase)
        {
            switch (me->GetEntry())
            {
                case 156859: return ReportToBaseHenryRoute;
                case 156860: return ReportToBaseKeeLaRoute;
                default: return ReportToBaseMeredyRoute;
            }
        }
        switch (me->GetEntry())
        {
            case 167290: return _intro ? HarpyHordeIntroRoute : HarpyHordeMission0Route;
            case 167291: return HarpyHordeMission1Route;
            case 156833: return HarpyIntroHenryRoute;
            case 156804: return HarpyIntroKeeLaRoute;
            case 156859: return HarpyMissionHenryRoute;
            default: return HarpyMissionKeeLaRoute;
        }
    }
    void UpdateAI(uint32 diff) override
    {
        if (_messageToBase)
        {
            Player* owner = ObjectAccessor::FindConnectedPlayer(_owner);
            if (!MessageToBaseActive(owner) || owner->GetMap() != me->GetMap()
                || !MessageToBaseOwns(_owner, me->GetGUID()))
            {
                StopMessageToBase();
                return;
            }
            _events.Update(diff);
            while (uint32 event = _events.ExecuteEvent())
                if (event == MessageToBaseFinishEvent)
                {
                    StopMessageToBase();
                    return;
                }
                else if (event == MessageToBaseGreetingEvent)
                    HarpyOwnerTalk(me, 0, owner);
                else if (event >= 100 && event - 100 < Route().size())
                    HarpyLaunchRoute(me, Route()[event - 100]);
            return;
        }
        if (!me->IsPrivateObject())
            return;
        Player* owner = ObjectAccessor::FindConnectedPlayer(_owner);
        bool intro = _intro;
        if (!owner || !owner->IsInWorld() || !owner->IsAlive() || owner->GetMapId() != 2175
            || owner->GetQuestStatus(intro ? HarpyProfile(owner).IntroQuest : HarpyProfile(owner).RescueQuest) == QUEST_STATUS_NONE)
        {
            me->DespawnOrUnsummon();
            return;
        }
        _events.Update(diff);
        while (uint32 event = _events.ExecuteEvent())
            if (event == 1)
                HarpyOwnerTalk(me, 0, owner);
            else if (event >= 100 && event - 100 < Route().size())
                HarpyLaunchRoute(me, Route()[event - 100]);
    }
private:
    void StopMessageToBase()
    {
        _events.Reset();
        MessageToBaseDetach(_owner, me->GetGUID());
        me->DespawnOrUnsummon();
    }
    ObjectGuid _owner;
    EventMap _events;
    bool _intro = false;
    bool _started = false;
    bool _messageToBase = false;
};

constexpr uint32 MessageToBaseArrivalConversation = 12117;
constexpr uint32 MessageToBaseCampHenry = 156887;
constexpr uint32 MessageToBaseCampCaptain = 245394;
constexpr std::string_view MessageToBaseCampHenryRole = "exiles_reach_harpy_camp_henry_156887";
constexpr std::string_view MessageToBaseCampCaptainRole = "exiles_reach_harpy_report_captain_245394";

uint64 MessageToBaseBeginArrival(ObjectGuid owner)
{
    std::lock_guard<std::mutex> lock(MessageToBaseMutex);
    auto [itr, inserted] = MessageToBaseAttempts.try_emplace(owner, MessageToBaseAttempt{});
    if (inserted)
        itr->second.Id = ++MessageToBaseNextAttempt;
    if (itr->second.ArrivalSpoken)
        return 0;
    itr->second.ArrivalSpoken = true;
    return itr->second.Id;
}

void MessageToBaseRetryArrival(ObjectGuid owner, uint64 attempt)
{
    std::lock_guard<std::mutex> lock(MessageToBaseMutex);
    auto itr = MessageToBaseAttempts.find(owner);
    if (itr != MessageToBaseAttempts.end() && itr->second.Id == attempt)
        itr->second.ArrivalSpoken = false;
}

// Capture91 #10871:12117 has lines29528/29529, BT178875/178876,
// actor71491/index0=camp Henry156887 and actor71490/index1=Captain245394.
// The exact Retail trigger is not established. Owner-specific proximity is
// the server policy; native Conversation owns locale timing and name tokens.
struct npc_message_to_base_arrival : public ScriptedAI
{
    explicit npc_message_to_base_arrival(Creature* creature) : ScriptedAI(creature) { }

    void MoveInLineOfSight(Unit* who) override
    {
        Player* owner = who ? who->ToPlayer() : nullptr;
        if (!MessageToBaseActive(owner) || !MessageToBasePrerequisites(owner)
            || owner->GetMap() != me->GetMap() || !me->IsWithinDistInMap(owner, 10.0f)
            || me->GetEntry() != MessageToBaseCampHenry || me->IsPrivateObject()
            || HarpyStaticActor(owner, MessageToBaseCampHenryRole, MessageToBaseCampHenry) != me)
            return;

        Creature* captain = HarpyStaticActor(owner, MessageToBaseCampCaptainRole, MessageToBaseCampCaptain);
        if (!captain)
            return;
        uint64 attempt = MessageToBaseBeginArrival(owner->GetGUID());
        if (!attempt)
            return;
        if (Conversation* conversation = Conversation::CreateConversation(MessageToBaseArrivalConversation,
            owner, owner->GetPosition(), owner->GetGUID(), nullptr, false))
        {
            conversation->AddActor(71491, 0, me->GetGUID());
            conversation->AddActor(71490, 1, captain->GetGUID());
            if (conversation->Start())
                return;
            delete conversation;
        }
        MessageToBaseRetryArrival(owner->GetGUID(), attempt);
    }
};

class player_message_to_base_cleanup : public PlayerScript
{
public:
    player_message_to_base_cleanup() : PlayerScript("player_message_to_base_cleanup") { }
    void OnQuestStatusChange(Player* player, uint32 questId) override
    {
        if (questId == MessageToBaseQuest && !MessageToBaseQuestTaken(player))
            MessageToBaseCleanup(player);
    }
    // Retain the pending/spoken arrival receipt for this active quest across
    // relog; clone cleanup remains immediate and never restarts the departure.
    void OnLogout(Player* player) override { MessageToBaseCleanup(player, true); }
    void OnMapChanged(Player* player) override
    {
        if (player->GetMapId() != 2175)
            MessageToBaseCleanup(player, true);
    }
    void OnLogin(Player* player, bool) override
    {
        if (MessageToBaseQuestTaken(player))
        {
            MessageToBaseCleanup(player, true);
            // Preserve a pending/spoken arrival on this server, but never
            // restart the departure for an already accepted quest.
            MessageToBaseReserve(player->GetGUID());
        }
        else
            MessageToBaseCleanup(player);
    }
};

bool HarpyIntroActive(Player const* player);

class HarpyDepartureEvent : public BasicEvent
{
public:
    HarpyDepartureEvent(ObjectGuid owner, bool intro) : _owner(owner), _intro(intro) { }
    void CancelDeparture(bool intro)
    {
        if (_intro == intro && !_cancelled)
        {
            _cancelled = true;
            ScheduleAbort();
        }
    }
    bool Execute(uint64, uint32) override
    {
        Player* player = ObjectAccessor::FindConnectedPlayer(_owner);
        if (_cancelled || !player || !player->IsInWorld() || player->GetMapId() != 2175
            || (_intro && !HarpyIntroActive(player)))
            return true;
        HarpyRoostProfile const& data = HarpyProfile(player);
        std::array<uint32, 2> entries = _intro ? data.IntroEntries : data.MissionEntries;
        std::array<std::string_view, 2> const& roles = _intro ? data.IntroSpawnRoles : data.MissionSpawnRoles;
        uint32 count = _intro ? data.IntroCount : 2;
        std::array<Creature*, 2> originals{}, clones{};
        for (uint32 i = 0; i < count; ++i)
            if (!(originals[i] = HarpyStaticActor(player, roles[i], _intro && data.IntroCount == 1 ? 167219 : entries[i])))
                return true;
        for (uint32 i = 0; i < count; ++i)
        {
            if (originals[i]->GetEntry() == entries[i])
                clones[i] = originals[i]->SummonPersonalClone(*originals[i], TEMPSUMMON_TIMED_DESPAWN, 30s, 0, 0, player);
            else
            {
                SmoothPhasingInfo replacement{originals[i]->GetGUID(), true, true};
                Position const position = { 257.230987549f, -2337.550048828f, 80.973602295f, 4.147569180f };
                clones[i] = player->GetMap()->SummonCreature(entries[i], position, nullptr, 30s, player, 0, 0, player->GetGUID(), &replacement);
            }
            if (!clones[i])
            {
                for (Creature* clone : clones)
                    if (clone)
                        clone->DespawnOrUnsummon();
                return true;
            }
            clones[i]->AI()->SetData(HarpyDepartureMode, _intro ? 1 : 2);
        }
        if (!_intro)
            if (Conversation* conversation = Conversation::CreateConversation(data.MissionConversation, player, *player, player->GetGUID(), nullptr, false))
            {
                conversation->AddActor(data.MissionActors[0], 0, clones[0]->GetGUID());
                conversation->AddActor(data.MissionActors[1], 1, clones[1]->GetGUID());
                conversation->Start();
            }
        return true;
    }
private:
    ObjectGuid _owner;
    bool _intro;
    bool _cancelled = false;
};

bool HarpyIntroActive(Player const* player)
{
    if (!player || !player->IsInWorld() || player->GetMapId() != 2175 || player->IsQuestRewarded(HarpyProfile(player).IntroQuest))
        return false;
    QuestStatus status = player->GetQuestStatus(HarpyProfile(player).IntroQuest);
    return status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE;
}

class HarpyApproachEvent : public BasicEvent
{
public:
    explicit HarpyApproachEvent(ObjectGuid owner) : _owner(owner) { }
    void Cancel()
    {
        if (!_cancelled)
        {
            _cancelled = true;
            ScheduleAbort();
        }
    }
    bool IsCancelled() const { return _cancelled; }
    bool Execute(uint64 time, uint32) override
    {
        Player* player = ObjectAccessor::FindConnectedPlayer(_owner);
        if (_cancelled || !HarpyIntroActive(player))
            return true;
        if (player->IsAlive() && player->IsWithinDist3d(392.494781f, -2440.421875f, 125.495239f, 25.0f))
        {
            HarpyRoostProfile const& data = HarpyProfile(player);
            Creature* keela = HarpyStaticActor(player, data.MissionSpawnRoles[1], data.MissionEntries[1]);
            Creature* henry = HarpyStaticActor(player, data.MissionSpawnRoles[0], data.MissionEntries[0]);
            if (keela && henry)
            {
                if (Conversation* conversation = Conversation::CreateConversation(data.ApproachConversation, player, *player, player->GetGUID(), nullptr, false))
                {
                    conversation->AddActor(data.ApproachActors[0], 0, keela->GetGUID());
                    conversation->AddActor(data.ApproachActors[1], 1, henry->GetGUID());
                    if (conversation->Start())
                        return true;
                    delete conversation;
                }
            }
        }
        player->m_Events.AddEvent(this, Milliseconds(time) + 500ms, false);
        return false;
    }
private:
    ObjectGuid _owner;
    bool _cancelled = false;
};

void ScheduleHarpyApproach(Player* player)
{
    for (auto const& [time, event] : player->m_Events.GetEvents())
        if (auto* approach = dynamic_cast<HarpyApproachEvent*>(event); approach && !approach->IsCancelled())
            return;
    player->m_Events.AddEventAtOffset(new HarpyApproachEvent(player->GetGUID()), 500ms);
}

void HarpyCancelIntroDeparture(Player* player)
{
    for (auto const& [time, event] : player->m_Events.GetEvents())
        if (auto* departure = dynamic_cast<HarpyDepartureEvent*>(event))
            departure->CancelDeparture(true);
        else if (auto* approach = dynamic_cast<HarpyApproachEvent*>(event))
            approach->Cancel();
    if (player->GetMapId() != 2175)
        return;
    for (uint32 entry : HarpyProfile(player).IntroEntries)
    {
        if (!entry)
            continue;
        std::vector<Creature*> departures;
        player->GetCreatureListWithOptionsInGrid(departures, 1000.0f,
            { .CreatureId = entry, .IgnorePhases = true, .PrivateObjectOwnerGuid = player->GetGUID() });
        for (Creature* departure : departures)
            if (departure->IsPrivateObject() && departure->GetPrivateObjectOwner() == player->GetGUID()
                && departure->AI() && departure->AI()->GetData(HarpyDepartureMode) == 1)
                departure->DespawnOrUnsummon();
    }
}

void HarpyCancelMissionDeparture(Player* player)
{
    if (player->GetMapId() != 2175)
        return;
    // Cancel old delayed departures as well as clones already in the world.
    for (auto const& [time, event] : player->m_Events.GetEvents())
        if (auto* departure = dynamic_cast<HarpyDepartureEvent*>(event))
            departure->CancelDeparture(false);
    for (uint32 entry : HarpyProfile(player).MissionEntries)
    {
        std::vector<Creature*> departures;
        player->GetCreatureListWithOptionsInGrid(departures, 1000.0f,
            { .CreatureId = entry, .IgnorePhases = true, .PrivateObjectOwnerGuid = player->GetGUID() });
        for (Creature* departure : departures)
            if (departure->IsPrivateObject() && departure->GetPrivateObjectOwner() == player->GetGUID()
                && departure->AI() && departure->AI()->GetData(HarpyDepartureMode) == 2)
                departure->DespawnOrUnsummon();
    }
}

void HarpyMissionFreshAccept(Player* player, QuestStatus oldStatus, QuestStatus status)
{
    if (status == QUEST_STATUS_NONE)
        HarpyCancelMissionDeparture(player);
    if (player->GetMapId() != 2175 || oldStatus != QUEST_STATUS_NONE
        || (status != QUEST_STATUS_INCOMPLETE && status != QUEST_STATUS_COMPLETE))
        return;
    for (uint32 quest : { HarpyProfile(player).RescueQuest, HarpyProfile(player).CullingQuest, HarpyProfile(player).TotemQuest })
    {
        QuestStatus questStatus = player->GetQuestStatus(quest);
        if (player->IsQuestRewarded(quest)
            || (questStatus != QUEST_STATUS_INCOMPLETE && questStatus != QUEST_STATUS_COMPLETE))
            return;
    }
    // Only the last fresh acceptance of the trio can pass this gate.
    player->m_Events.AddEventAtOffset(new HarpyDepartureEvent(player->GetGUID(), false), 400ms);
}

class quest_harpy_problem : public QuestScript
{
public:
    quest_harpy_problem() : QuestScript("quest_harpy_problem") { }
    void OnQuestStatusChange(Player* player, Quest const*, QuestStatus oldStatus, QuestStatus status) override
    {
        if (status == QUEST_STATUS_NONE)
            HarpyCancelIntroDeparture(player);
        if (player->GetMapId() == 2175 && oldStatus == QUEST_STATUS_NONE
            && (status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE))
        {
            HarpyCancelIntroDeparture(player);
            player->m_Events.AddEventAtOffset(new HarpyDepartureEvent(player->GetGUID(), true), 500ms);
            ScheduleHarpyApproach(player);
        }
    }
};

void HarpyAbortRescue(Player* player)
{
    if (player->GetMapId() != 2175)
        return;
    std::vector<Creature*> controllers;
    player->GetCreatureListWithOptionsInGrid(controllers, 1000.0f,
        { .CreatureId = HarpyProfile(player).RitualEntry, .IgnorePhases = true });
    for (Creature* controller : controllers)
        if (!controller->IsPrivateObject() && controller->AI())
            controller->AI()->SetGUID(player->GetGUID(), HarpyAbortAttempt);
}

class quest_rescue_meredy : public QuestScript
{
public:
    quest_rescue_meredy() : QuestScript("quest_rescue_meredy") { }
    void OnQuestStatusChange(Player* player, Quest const*, QuestStatus oldStatus, QuestStatus status) override
    {
        if (status == QUEST_STATUS_NONE || (oldStatus == QUEST_STATUS_NONE && status == QUEST_STATUS_INCOMPLETE))
            HarpyForgetReturn(player->GetGUID());
        if (status == QUEST_STATUS_NONE)
            HarpyAbortRescue(player);
        HarpyMissionFreshAccept(player, oldStatus, status);
    }
};

class quest_harpy_culling : public QuestScript
{
public:
    quest_harpy_culling() : QuestScript("quest_harpy_culling") { }
    void OnQuestStatusChange(Player* player, Quest const*, QuestStatus oldStatus, QuestStatus status) override
    {
        HarpyMissionFreshAccept(player, oldStatus, status);
    }
};

// Reconstruct only an unfinished post-credit presentation near Harpy Roost.
// Completed receipts survive relog in this process and clear with the quest.
// A restart may replay this cosmetic sequence once; it never grants credit.
class HarpyReturnRecoveryEvent : public BasicEvent
{
public:
    explicit HarpyReturnRecoveryEvent(ObjectGuid owner) : _owner(owner) { }
    bool Execute(uint64 time, uint32) override
    {
        Player* player = ObjectAccessor::FindConnectedPlayer(_owner);
        if (!player || !player->IsInWorld() || player->GetMapId() != 2175
            || player->IsQuestRewarded(HarpyProfile(player).RescueQuest) || HarpyReturnCompleted(_owner)
            || !player->GetQuestObjectiveData(HarpyProfile(player).RescueQuest, HarpyProfile(player).RescueObjective)
            || !player->IsWithinDist3d(495.411469f, -2354.564209f, 160.33f, 100.0f))
            return true;
        if (player->IsAlive())
        {
            std::vector<Creature*> controllers;
            player->GetCreatureListWithOptionsInGrid(controllers, 100.0f,
                { .CreatureId = HarpyProfile(player).RitualEntry, .IgnorePhases = true, .IgnorePrivateObjects = true });
            Creature* controller = nullptr;
            for (Creature* candidate : controllers)
                if (candidate->IsInWorld() && !candidate->IsPrivateObject() && candidate->GetCreatureData())
                {
                    if (controller)
                        return true; // Do not choose an arbitrary duplicate stage.
                    controller = candidate;
                }
            if (controller && dynamic_cast<npc_meredy_harpy_rescue*>(controller->AI()))
            {
                controller->AI()->SetGUID(_owner, HarpyRestoreReturn);
                return true;
            }
        }
        if (!--_retries)
            return true;
        player->m_Events.AddEvent(this, Milliseconds(time) + 500ms, false);
        return false;
    }
private:
    ObjectGuid _owner;
    uint32 _retries = 60;
};

void ScheduleHarpyReturnRecovery(Player* player)
{
    if (player->GetMapId() != 2175 || player->IsQuestRewarded(HarpyProfile(player).RescueQuest)
        || HarpyReturnCompleted(player->GetGUID())
        || !player->GetQuestObjectiveData(HarpyProfile(player).RescueQuest, HarpyProfile(player).RescueObjective))
        return;
    for (auto const& [time, event] : player->m_Events.GetEvents())
        if (dynamic_cast<HarpyReturnRecoveryEvent*>(event))
            return;
    player->m_Events.AddEventAtOffset(new HarpyReturnRecoveryEvent(player->GetGUID()), 500ms);
}

class player_harpy_roost_recovery : public PlayerScript
{
public:
    player_harpy_roost_recovery() : PlayerScript("player_harpy_roost_recovery") { }
    void OnLogin(Player* player, bool) override
    {
        if (HarpyIntroActive(player))
            ScheduleHarpyApproach(player);
        ScheduleHarpyReturnRecovery(player);
    }
    void OnQuestStatusChange(Player* player, uint32 questId) override
    {
        if (questId == HarpyProfile(player).RescueQuest
            && (player->IsQuestRewarded(questId) || player->GetQuestStatus(questId) == QUEST_STATUS_NONE))
            HarpyForgetReturn(player->GetGUID());
    }
};

} // namespace

void AddSC_zone_exiles_reach()
{
    // Harpy Roost
    RegisterCreatureAI(npc_meredy_harpy_rescue);
    RegisterCreatureAI(npc_harpy_rescue_companion);
    RegisterCreatureAI(npc_harpy_rescue_enemy);
    RegisterGameObjectAI(go_harpy_totem_once_per_attempt);
    new quest_purge_the_totems();
    RegisterCreatureAI(npc_harpy_departing_questgiver);
    new quest_harpy_problem();
    new quest_rescue_meredy();
    new quest_harpy_culling();
    new player_harpy_roost_recovery();
    new player_message_to_base_cleanup();
    RegisterCreatureAI(npc_message_to_base_arrival);

    // Ship
    RegisterSpellScript(spell_attention_exiles_reach_tutorial);
    new q59926_warming_up();
    new q56775_warming_up();
    new quest_stand_your_ground();
    RegisterCreatureAI(npc_sparring_partner_exiles_reach);
    RegisterSpellScript(spell_summon_sparring_partner);
    new FactoryCreatureScript<CreatureAI, &CaptainGarrickAISelector>("npc_captain_garrick");
    RegisterPrivatePublicCreatureAIPair("npc_warlord_grimaxe_lower_ship", npc_ship_captain_warming_up_private, NullCreatureAI);
    RegisterPrivatePublicCreatureAIPair("npc_warlord_grimaxe_upper_ship", npc_ship_captain_brace_for_impact_private, NullCreatureAI);
    RegisterPrivatePublicCreatureAIPair("npc_cole_ship", npc_first_mate_brace_for_impact_private, npc_first_mate_stand_your_ground);
    RegisterPrivatePublicCreatureAIPair("npc_throg_ship", npc_first_mate_brace_for_impact_private, npc_first_mate_stand_your_ground);
    RegisterPrivatePublicCreatureAIPair("npc_crew_ship", npc_crew_ship_private, NullCreatureAI);
    RegisterPrivatePublicCreatureAIPair("npc_pet_ship", npc_pet_ship_private, NullCreatureAI);
    new quest_brace_for_impact();
    new player_exiles_reach_ship_crash();
    new scene_alliance_and_horde_ship();
    // Beach
    RegisterSpellScript(spell_knocked_down_exiles_reach_beach);
    new scene_alliance_and_horde_crash();
    RegisterSpellScriptWithArgs(spell_crash_landed_generic<NPC_CAPTAIN_GARRICK_BEACH>, "spell_crash_landed_alliance");
    RegisterSpellScriptWithArgs(spell_crash_landed_generic<NPC_WARLORD_BREKA_GRIMAXE_BEACH>, "spell_crash_landed_horde");
    new FactoryCreatureScript<CreatureAI, &CaptainGarrickBeachAISelector>("npc_captain_garrick_beach");
    new FactoryCreatureScript<CreatureAI, &WarlordGrimaxeBeachAISelector>("npc_warlord_grimaxe_beach");
    new FactoryCreatureScript<CreatureAI, &HealedByLeaderAllianceAISelector>("npc_healed_by_leader_alliance_beach");
    new FactoryCreatureScript<CreatureAI, &HealedByLeaderHordeAISelector>("npc_healed_by_leader_horde_beach");
    new GenericCreatureScript<npc_alliance_survivors_beach_laying<CONVERSATION_STOUTHANDS_BEACH>>("npc_bjorn_stouthands_beach_laying");
    new GenericCreatureScript<npc_alliance_survivors_beach_laying<CONVERSATION_HUXWORTH_BEACH>>("npc_austin_huxworth_beach_laying");
    new GenericCreatureScript<npc_alliance_survivors_beach_laying<CONVERSATION_KEE_LA_BEACH>>("npc_kee_la_beach_laying");
    // Note: alliance survivor do not need a script for Emergency First Aid quest
    RegisterCreatureAI(npc_bo_beach_laying);
    RegisterCreatureAI(npc_mithran_dawntracker_beach_laying);
    RegisterCreatureAI(npc_lana_jordan_beach_laying);
    RegisterCreatureAI(npc_murloc_spearhunter_watershaper_higher_ground);
    new FactoryCreatureScript<CreatureAI, &BoBeachStandingAISelector>("npc_bo_beach_standing");
    new FactoryCreatureScript<CreatureAI, &MithdranBeachStandingAISelector>("npc_mithdran_dawntracker_beach_standing");
    new FactoryCreatureScript<CreatureAI, &LanaJordanBeachStandingAISelector>("npc_lana_jordan_beach_standing");
    new FactoryCreatureScript<CreatureAI, &KeeLaBeachStandingAISelector>("npc_kee_la_beach_standing");
    new FactoryCreatureScript<CreatureAI, &BjornBeachStandingAISelector>("npc_bjorn_stouthands_beach_standing");
    new FactoryCreatureScript<CreatureAI, &AustinBeachStandingAISelector>("npc_austin_huxworth_beach_standing");
    RegisterCreatureAI(npc_garrick_summoned_beach);
    RegisterCreatureAI(npc_grimaxe_summoned_beach);
    new quest_finding_the_lost_expedition_alliance();
    new quest_finding_the_lost_expedition_horde();
    RegisterSpellScript(spell_summon_survivor_beach);
    // Abandoned Camp
    new quest_cooking_meat_alliance();
    new quest_cooking_meat_horde();
    RegisterAreaTriggerAI(areatrigger_find_the_lost_expedition);
    RegisterAreaTriggerAI(areatrigger_find_the_lost_expedition_follower);
    // Quest Enhanced Combat Tactics
    new quest_enhanced_combat_tactics();
    RegisterSpellScript(spell_summon_combat_trainer);
    new FactoryCreatureScript<CreatureAI, &SparringPartnerEnhancedCombatTrainingSelector>("npc_sparring_partner_combat_training");
    RegisterAreaTriggerAI(at_aggro_radius_check_enhanced_combat_tactics);
    RegisterSpellScript(spell_knockback_charge_enhanced_training);
    // Quest Northbound
    RegisterCreatureAI(npc_leader_northbound);
    new quest_northbound_alliance();
    new quest_northbound_horde();
    RegisterSpellScript(spell_summon_leader_northbound);
    RegisterAreaTriggerAI(at_northbound_linger);
    RegisterSpellScript(spell_scene_linger_northbound);
    // Quest Taming The Wilds
    new quest_taming_the_wilds_alliance();
    new quest_taming_the_wilds_horde();
    new FactoryCreatureScript<CreatureAI, &HuxsworthBriarpatchSelector>("npc_huxsworth_briarpatch");
    new FactoryCreatureScript<CreatureAI, &DawntrackerBriarpatchSelector>("npc_dawntracker_briarpatch");
    RegisterSpellScript(spell_tutorial_health_dnt_proc_aura);
    RegisterSpellScript(spell_tutorial_health_dnt);
    // Briarpatch
    new quest_briarpatch_alliance();
    new quest_briarpatch_horde();
    RegisterSpellScript(spell_validated_quest_accept_briarpatch_alliance);
    RegisterSpellScript(spell_validated_quest_accept_briarpatch_horde);
    RegisterCreatureAI(npc_geolord_grekog);
    new GenericCreatureScript<npc_briarpatch_prisoner>("npc_cork_fizzlepop_briarpatch");
    new GenericCreatureScript<npc_briarpatch_prisoner>("npc_lindie_springstock_briarpatch");
    RegisterCreatureAI(npc_quilboar_warrior);
    RegisterCreatureAI(npc_quilboar_geomancer);
    RegisterCreatureAI(npc_ogre_overseer);
    RegisterAreaTriggerAI(at_briarpatch_to_plains);
    RegisterSpellScript(spell_quilboar_sleep_dnt);
    // Plains scouting quest
    new quest_scout_o_matic_5000();
    new quest_choppy_booster_mk5();
    new FactoryCreatureScript<CreatureAI, &LindieSpringstockSelector>("npc_lindie_springstock_plains");
    new FactoryCreatureScript<CreatureAI, &CorkFizzlepopSelector>("npc_cork_fizzlepop_plains");
    RegisterCreatureAI(npc_scoutomatic_5000);
    new FactoryCreatureScript<CreatureAI, &ChoppyBoosterSelector>("npc_choppy_booster");
    new FactoryCreatureScript<CreatureAI, &HordeCrewPlainsSelector>("npc_horde_crew_plains");
    // Plains Resizing the situation
    new quest_resizing_the_situation_alliance();
    new quest_resizing_the_situation_horde();
    RegisterCreatureAI(npc_lindie_springstock_q56034);
    RegisterCreatureAI(npc_cork_fizzlepop_q59941);
    RegisterCreatureAI(npc_re_sized_boar_q56034);
    RegisterSpellScript(spell_summon_guardian_q56034_q59941);
    RegisterSpellAndAuraScriptPair(spell_re_sizing_q56034, spell_re_sizing_aura_q56034);
    RegisterSpellScript(spell_resizer_hit_one_two_q56034_q59941);
    RegisterSpellScript(spell_resizer_hit_three_q56034);
    RegisterSpellScript(spell_re_sizing_q59941);
    RegisterSpellScript(spell_re_sizing_aura_q59941);
    RegisterSpellScript(spell_re_sizer_slaughter);
    // Ride Boar
    new quest_ride_of_the_scientifically_enhanced_boar();
    new scene_darkmaul_plains_skeleton_army_alliance();
    RegisterSpellScript(spell_summon_darkmaul_plains_questgivers_q55879);
    RegisterSpellScript(spell_riding_giant_boar_q55879);
    RegisterSpellScript(spell_knockback_hint_q56034);
    RegisterCreatureAI(npc_captain_garrick_q55879);
    RegisterCreatureAI(npc_giant_boar_vehicle_q55879);
    RegisterCreatureAI(npc_torgok_q55879);
    new FactoryCreatureScript<CreatureAI, &PrisonerQ55879Selector>("npc_prisoner_q55879");
    // The Re-Deather
    new quest_the_re_deather();
    new scene_darkmaul_plains_skeleton_army_horde();
    RegisterCreatureAI(npc_warlord_grimaxe_q59942);
    // Westward Bound
    new quest_westward_bound_alliance();
    new quest_westward_bound_horde();
    new FactoryCreatureScript<CreatureAI, &BjornRuinsSelector>("npc_bjorn_stouthands_q55965");
    new FactoryCreatureScript<CreatureAI, &LanaRuinsSelector>("npc_lana_jordan_q59948");
    new FactoryCreatureScript<CreatureAI, &AlariaRuinsSelector>("npc_alaria_q55965");
    new FactoryCreatureScript<CreatureAI, &WansaRuinsSelector>("npc_wonsa_q59948");
}

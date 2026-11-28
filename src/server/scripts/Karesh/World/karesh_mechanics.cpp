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

#include "Duration.h"
#include "CreatureAI.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "Item.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "PhasingHandler.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "SpellAuraDefines.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TemporarySummon.h"

#include <array>
#include <unordered_map>

namespace KareshMechanics
{
// Client DB2 12.1.5.70961: Phase.csv 2267/2269 (Flickering Lantern), 2339 (Phase Diving).
constexpr uint32 PHASE_UNTETHERED = 2339;
constexpr uint32 PHASE_LANTERN_A = 2267;
constexpr uint32 PHASE_LANTERN_B = 2269;

constexpr uint32 SPELL_ENTER_PHASE_DIVE_CAST = 1219692;
constexpr uint32 SPELL_ENTER_PHASE_DIVE = 1219699;
constexpr uint32 SPELL_EXIT_PHASE_DIVE_CAST = 1219701;
constexpr uint32 SPELL_PHASE_TRAVEL = 1259207;
constexpr uint32 SPELL_FLICKERING_LANTERN = 471549;
constexpr uint32 SPELL_MAIL_OVERFLOW = 1213857;
constexpr uint32 SPELL_MAIL_ACTION = 1213883;
constexpr uint32 SPELL_NOTICING_YOU = 1240110;
constexpr uint32 SPELL_UPDATE_INTERACTIONS = 408061;
constexpr uint32 SPELL_ELEMENTAL_UNION = 1240402;

constexpr uint32 GO_PHASE_CONDUIT_MENU = 57023;
constexpr uint32 MENU_IHYA_GREETING = 57024;
constexpr uint32 MENU_SAHRA = 57025;
constexpr uint32 MENU_NAJI = 57026;
constexpr uint32 MENU_MALIM = 57027;
constexpr uint32 MENU_IHYA_FINAL = 57028;

constexpr uint32 NPC_IHYA = 233881;
constexpr uint32 NPC_NAJI = 234112;
constexpr uint32 NPC_MALIM = 234113;
constexpr uint32 NPC_SAHRA = 234075;
constexpr uint32 NPC_HEKATAMOS = 245998;
constexpr uint32 NPC_MALEKTA = 245997;
constexpr uint32 NPC_ARCANA_MONGER = 241956;
constexpr uint32 NPC_GRUBBER = 238540;
constexpr uint32 NPC_PHASE_GUARDIAN = 247046;

constexpr uint32 GO_GIFT_OF_BROTHERS = 500046;
constexpr uint32 GO_MAIL_CHEST = 503823;

// All coordinates below are converted from authoritative Wowhead /way pins with
// map tiles from client build 12.1.5.70961.
constexpr Position IhyaPos(193.14f, 3251.24f, -456.88f, 0.f);
constexpr Position NajiPos(198.66f, 2614.39f, -456.88f, 0.f);
constexpr Position MalimPos(1037.43f, 2739.28f, -456.88f, 0.f);
constexpr Position SahraPos(-104.09f, 3209.89f, -456.88f, 0.f);
constexpr Position HekatamosPos(-623.57f, 3200.79f, -456.88f, 0.f);
constexpr Position MalektaPos(964.63f, 1414.29f, -459.50f, 0.f);
constexpr Position SthaarbsPos(-485.70f, 3068.46f, -456.88f, 0.f);
constexpr Position MailChestPos(-943.91f, -309.97f, 451.27f, 0.f);

struct ConduitDestination
{
    uint32 option;
    float x;
    float y;
    float z;
};

constexpr std::array<ConduitDestination, 15> ConduitDestinations =
{{
    { 0,  -292.69f, 1133.08f,  263.98f }, // Overlook Zo'Shuul
    { 1,   396.63f, 3341.40f, -456.88f }, // North Sufaad
    { 2,   374.57f, 1199.25f,  257.60f }, // Serrated Peaks
    { 3,  -982.01f,  703.00f, -474.17f }, // Shadow Point
    { 4,  -700.77f, 1943.62f, -457.34f }, // Shan'adorah
    { 5,  2122.70f, 2423.33f, -461.15f }, // Tazavesh
    { 6,  -485.70f, 3242.15f, -456.88f }, // The Oasis
    { 7, -1847.80f, 2853.42f, -456.88f }, // Vanquisher's Wake
    { 8, -1610.68f, 2969.21f, -456.88f }, // Arena
    { 9, -1114.36f, 1612.79f, -456.91f }, // Fracture of Laacuna North
    {10,  -827.61f, 1422.56f, -457.01f }, // Untethered Space
    {11,   341.49f, 2373.71f, -456.88f }, // Lunnall River
    {12,   887.43f, 1836.10f, -457.81f }, // Naakroa
    {13,  1400.29f, 1207.52f, -468.37f }, // Ruins of Yaathron
    {14,  1207.27f, 1414.29f, -468.37f }  // Hosaas' Rest
}};

struct MailCircle
{
    float x;
    float y;
    float z;
};

constexpr std::array<MailCircle, 4> MailCircles =
{{
    { -944.52f, -336.06f, 451.41f },
    { -881.62f, -320.37f, 463.40f },
    { -910.82f, -292.81f, 458.67f },
    { -929.92f, -301.39f, 453.60f }
}};

constexpr std::array<uint32, 5> NoticingYouTriggers =
{
    1240133, 1240132, 1240135, 1240136, 1240128
};

// Progress is keyed by the player's low GUID; it is intentionally not persisted.
std::unordered_map<uint32, uint8> IhyaProgress;
std::unordered_map<uint32, uint8> MailProgress;
std::unordered_map<uint32, uint8> CofferProgress;
std::unordered_map<uint32, uint8> JumpProgress;

void ClearPlayerProgress(Player* player)
{
    if (!player)
        return;

    uint32 const key = player->GetGUID().GetCounter();
    IhyaProgress.erase(key);
    MailProgress.erase(key);
    CofferProgress.erase(key);
    JumpProgress.erase(key);
}

void SendKareshGossip(Player* player, WorldObject* source, uint32 menuId)
{
    player->PlayerTalkClass->ClearMenus();
    player->PrepareGossipMenu(source, menuId, true);
    player->SendPreparedGossip(source);
}
} // namespace KareshMechanics

using namespace KareshMechanics;

// ---------------------------------------------------------------------------
// Spell scripts
// ---------------------------------------------------------------------------

class spell_karesh_phase_dive : public AuraScript
{
public:
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ENTER_PHASE_DIVE, SPELL_PHASE_TRAVEL });
    }

    void HandleApply(AuraEffect const*, AuraEffectHandleModes)
    {
        if (Player* player = GetTarget()->ToPlayer())
            PhasingHandler::AddPhase(player, PHASE_UNTETHERED, true);
    }

    void HandleRemove(AuraEffect const*, AuraEffectHandleModes)
    {
        if (Player* player = GetTarget()->ToPlayer())
            PhasingHandler::RemovePhase(player, PHASE_UNTETHERED, true);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_karesh_phase_dive::HandleApply, EFFECT_ALL, SPELL_AURA_SCREEN_EFFECT, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_karesh_phase_dive::HandleRemove, EFFECT_ALL, SPELL_AURA_SCREEN_EFFECT, AURA_EFFECT_HANDLE_REAL);
    }
};

class spell_karesh_lantern_phase : public AuraScript
{
public:
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_FLICKERING_LANTERN });
    }

    void HandleApply(AuraEffect const*, AuraEffectHandleModes)
    {
        if (Player* player = GetTarget()->ToPlayer())
        {
            PhasingHandler::AddPhase(player, PHASE_LANTERN_A, true);
            PhasingHandler::AddPhase(player, PHASE_LANTERN_B, true);
        }
    }

    void HandleRemove(AuraEffect const*, AuraEffectHandleModes)
    {
        if (Player* player = GetTarget()->ToPlayer())
        {
            PhasingHandler::RemovePhase(player, PHASE_LANTERN_A, true);
            PhasingHandler::RemovePhase(player, PHASE_LANTERN_B, true);
        }
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_karesh_lantern_phase::HandleApply, EFFECT_ALL, SPELL_AURA_SCREEN_EFFECT, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_karesh_lantern_phase::HandleRemove, EFFECT_ALL, SPELL_AURA_SCREEN_EFFECT, AURA_EFFECT_HANDLE_REAL);
    }
};

class spell_karesh_mail_overflow_action : public SpellScript
{
public:
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAIL_OVERFLOW });
    }

    void HandleCast()
    {
        Player* player = GetCaster()->ToPlayer();
        if (!player || !player->HasAura(SPELL_MAIL_OVERFLOW))
            return;

        uint8& progress = MailProgress[player->GetGUID().GetCounter()];

        for (uint8 i = 0; i < MailCircles.size(); ++i)
        {
            uint8 const bit = uint8(1 << i);
            if (progress & bit)
                continue;

            if (player->GetExactDist2d(MailCircles[i].x, MailCircles[i].y) <= 5.0f)
                progress |= bit;
        }

        if (progress != 0x0F || player->FindNearestGameObject(GO_MAIL_CHEST, 30.0f))
            return;

        player->SummonGameObject(GO_MAIL_CHEST, MailChestPos, QuaternionData::fromOrientation(0.f), Seconds(300));
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_karesh_mail_overflow_action::HandleCast);
    }
};

class spell_karesh_malekta_aura : public AuraScript
{
public:
    void HandleRemove(AuraEffect const*, AuraEffectHandleModes)
    {
        if (Player* player = GetTarget()->ToPlayer())
            JumpProgress.erase(player->GetGUID().GetCounter());
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_karesh_malekta_aura::HandleRemove, EFFECT_ALL, SPELL_AURA_TRIGGER_SPELL_ON_STACK_AMOUNT, AURA_EFFECT_HANDLE_REAL);
    }
};

// ---------------------------------------------------------------------------
// GameObject scripts
// ---------------------------------------------------------------------------

class go_karesh_phase_conduit : public GameObjectAI
{
public:
    explicit go_karesh_phase_conduit(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipSelect(Player* player, uint32 menuId, uint32 gossipListId) override
    {
        if (menuId != GO_PHASE_CONDUIT_MENU)
            return false;

        // Дополнительные действия кондуита используют подтверждённые клиентские спеллы.
        if (gossipListId == 15)
        {
            player->CastSpell(player, SPELL_ENTER_PHASE_DIVE_CAST, true);
            return true;
        }
        if (gossipListId == 16)
        {
            player->CastSpell(player, SPELL_EXIT_PHASE_DIVE_CAST, true);
            return true;
        }

        if (gossipListId >= ConduitDestinations.size())
            return false;

        ConduitDestination const& destination = ConduitDestinations[gossipListId];
        player->TeleportTo(2738, destination.x, destination.y, destination.z, player->GetOrientation());
        return true;
    }
};

class go_karesh_flickering_lantern : public GameObjectAI
{
public:
    explicit go_karesh_flickering_lantern(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        player->CastSpell(player, SPELL_FLICKERING_LANTERN, true);

        if (!player->FindNearestCreature(NPC_IHYA, 25.0f, true))
            player->SummonCreature(NPC_IHYA, IhyaPos, TEMPSUMMON_TIMED_DESPAWN, Milliseconds(300000));

        return true;
    }
};

class go_karesh_elemental_brazier : public GameObjectAI
{
public:
    explicit go_karesh_elemental_brazier(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        if (!player->HasAura(1240237) || !player->HasAura(1240235) ||
            !player->HasAura(1240233) || !player->HasAura(1240217))
            return true;

        me->CastSpell(player, SPELL_ELEMENTAL_UNION, true);

        if (!player->FindNearestCreature(NPC_HEKATAMOS, 40.0f, true))
            player->SummonCreature(NPC_HEKATAMOS, HekatamosPos, TEMPSUMMON_TIMED_DESPAWN, Milliseconds(300000));

        return true;
    }
};

class go_karesh_ancient_coffer : public GameObjectAI
{
public:
    explicit go_karesh_ancient_coffer(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        uint8 const progress = CofferProgress[player->GetGUID().GetCounter()];
        return (progress & 0x03) != 0x03;
    }
};

class go_karesh_mail_overflow : public GameObjectAI
{
public:
    explicit go_karesh_mail_overflow(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        MailProgress[player->GetGUID().GetCounter()] = 0;
        return false;
    }
};

// ---------------------------------------------------------------------------
// Creature scripts
// ---------------------------------------------------------------------------

class npc_karesh_brother : public CreatureAI
{
public:
    explicit npc_karesh_brother(Creature* creature) : CreatureAI(creature) { }

    void UpdateAI(uint32 /*diff*/) override { }

    uint8 GetProgressBit() const
    {
        switch (me->GetEntry())
        {
            case NPC_NAJI:  return 0x01;
            case NPC_MALIM: return 0x02;
            case NPC_SAHRA: return 0x04;
            default:        return 0;
        }
    }

    uint32 GetGossipMenuId() const
    {
        switch (me->GetEntry())
        {
            case NPC_NAJI:  return MENU_NAJI;
            case NPC_MALIM: return MENU_MALIM;
            case NPC_SAHRA: return MENU_SAHRA;
            default:        return 0;
        }
    }

    bool OnGossipHello(Player* player) override
    {
        uint32 const menuId = GetGossipMenuId();
        if (!menuId)
            return true;

        SendKareshGossip(player, me, menuId);
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        uint8 const bit = GetProgressBit();
        if (!bit || gossipListId != 0)
            return false;

        IhyaProgress[player->GetGUID().GetCounter()] |= bit;
        player->PlayerTalkClass->SendCloseGossip();
        return true;
    }
};

class npc_karesh_iyha : public CreatureAI
{
public:
    explicit npc_karesh_iyha(Creature* creature) : CreatureAI(creature) { }

    void UpdateAI(uint32 /*diff*/) override { }

    bool OnGossipHello(Player* player) override
    {
        uint8 const progress = IhyaProgress[player->GetGUID().GetCounter()];

        if ((progress & 0x07) == 0x07 && !(progress & 0x08))
            SendKareshGossip(player, me, MENU_IHYA_FINAL);
        else
            SendKareshGossip(player, me, MENU_IHYA_GREETING);

        return true;
    }

    bool OnGossipSelect(Player* player, uint32 menuId, uint32 gossipListId) override
    {
        if (menuId != MENU_IHYA_FINAL || gossipListId != 0)
            return false;

        uint8& progress = IhyaProgress[player->GetGUID().GetCounter()];
        if ((progress & 0x07) == 0x07 && !(progress & 0x08))
        {
            if (!player->FindNearestGameObject(GO_GIFT_OF_BROTHERS, 30.0f, true))
                player->SummonGameObject(GO_GIFT_OF_BROTHERS, IhyaPos, QuaternionData::fromOrientation(0.f), Seconds(300));

            player->RemoveAura(SPELL_FLICKERING_LANTERN);
            progress |= 0x08;
        }

        player->PlayerTalkClass->SendCloseGossip();
        return true;
    }
};

class npc_karesh_phase_guardian : public CreatureAI
{
public:
    explicit npc_karesh_phase_guardian(Creature* creature) : CreatureAI(creature) { }

    void UpdateAI(uint32 /*diff*/) override { }

    bool OnGossipHello(Player* player) override
    {
        player->TeleportTo(2738, SthaarbsPos.GetPositionX(), SthaarbsPos.GetPositionY(), SthaarbsPos.GetPositionZ(), player->GetOrientation());
        return true;
    }
};

// ---------------------------------------------------------------------------
// Item scripts
// ---------------------------------------------------------------------------

class item_karesh_warrant_lure : public ItemScript
{
public:
    item_karesh_warrant_lure() : ItemScript("item_karesh_warrant_lure") { }

    bool OnUse(Player* player, Item* item, SpellCastTargets const&, ObjectGuid) override
    {
        if (!player || !item)
            return false;

        uint32 npcEntry = 0;
        switch (item->GetEntry())
        {
            case 239314: npcEntry = NPC_ARCANA_MONGER; break; // Arcane Lure
            case 236967: npcEntry = NPC_GRUBBER; break;       // Grubber Lure
            default: return false;
        }

        if (player->FindNearestCreature(npcEntry, 30.0f, true))
            return false;

        player->SummonCreature(npcEntry, *player, TEMPSUMMON_TIMED_DESPAWN, Milliseconds(300000));
        return false;
    }
};

class item_karesh_coffer_step : public ItemScript
{
public:
    item_karesh_coffer_step() : ItemScript("item_karesh_coffer_step") { }

    bool OnUse(Player* player, Item* item, SpellCastTargets const&, ObjectGuid) override
    {
        if (!player || !item)
            return false;

        uint8 bit = 0;
        switch (item->GetEntry())
        {
            case 233794: bit = 0x01; break; // Battered Book
            case 233799: bit = 0x02; break; // Submerged Bottle
            default: return false;
        }

        CofferProgress[player->GetGUID().GetCounter()] |= bit;
        player->CastSpell(player, SPELL_UPDATE_INTERACTIONS, true);
        return false;
    }
};

// ---------------------------------------------------------------------------
// Player script: Malek'ta requires several jumps while Noticing You is active.
// ---------------------------------------------------------------------------

class player_karesh_mechanics : public PlayerScript
{
public:
    player_karesh_mechanics() : PlayerScript("player_karesh_mechanics") { }

    void OnLogout(Player* player) override
    {
        ClearPlayerProgress(player);
    }

    void OnPlayerJump(Player* player) override
    {
        if (!player || !player->HasAura(SPELL_NOTICING_YOU))
            return;

        if (player->GetExactDist2d(MalektaPos.GetPositionX(), MalektaPos.GetPositionY()) > 20.0f)
            return;

        uint8& jumps = JumpProgress[player->GetGUID().GetCounter()];
        if (jumps >= NoticingYouTriggers.size())
            return;

        player->CastSpell(player, NoticingYouTriggers[jumps], true);

        if (Aura* aura = player->GetAura(SPELL_NOTICING_YOU))
            aura->SetStackAmount(jumps + 1);

        ++jumps;

        if (jumps == NoticingYouTriggers.size() && !player->FindNearestCreature(NPC_MALEKTA, 40.0f, true))
            player->SummonCreature(NPC_MALEKTA, MalektaPos, TEMPSUMMON_TIMED_DESPAWN, Milliseconds(300000));
    }
};

void AddSC_karesh_mechanics()
{
    RegisterSpellScript(spell_karesh_phase_dive);
    RegisterSpellScript(spell_karesh_lantern_phase);
    RegisterSpellScript(spell_karesh_mail_overflow_action);
    RegisterSpellScript(spell_karesh_malekta_aura);

    RegisterGameObjectAI(go_karesh_phase_conduit);
    RegisterGameObjectAI(go_karesh_flickering_lantern);
    RegisterGameObjectAI(go_karesh_elemental_brazier);
    RegisterGameObjectAI(go_karesh_ancient_coffer);
    RegisterGameObjectAI(go_karesh_mail_overflow);

    RegisterCreatureAI(npc_karesh_brother);
    RegisterCreatureAI(npc_karesh_iyha);
    RegisterCreatureAI(npc_karesh_phase_guardian);

    new item_karesh_warrant_lure();
    new item_karesh_coffer_step();
    new player_karesh_mechanics();
}

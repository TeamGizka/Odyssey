#include "nwseffectlist.h"
#include "gameobjectarray.h"
#include "appmanager.h"
#include "serverexoapp.h"
#include "nwseffect.h"
#include "nwsobject.h"
#include "nwsmodule.h"
#include "nwsarea.h"
#include "nwscreaturestats.h"
#include "nwrules.h"
#include "nwclass.h"
#include "nwsplayer.h"
#include "nwrace.h"
#include "serveraimaster.h"
#include "gameobjectarray.h"
#include "serveraimaster.h"
#include "worldtimer.h"
#include "nwscombatround.h"
#include "nwsspellimpact.h"
#include "nwsscriptevent.h"
#include "nwmessage.h"
#include "nwsplaceable.h"
#include "twodimarrays.h"
#include "twodimarray.h"
#include "pathfindinfo.h"
#include "nwsitem.h"
#include <stdlib.h>

#include "clientexoapp.h"
#include "nwccreature.h"
#include "swparty.h"
#include "nwscript.h"
#include "nwfeat.h"
#include "nwspell.h"
#include "nwitem.h"
#include "nwcanimbase.h"
#include "partytables.h"
#include "nwsdoor.h"
#include "factionmanager.h"
#include "nwsparty.h"
#include "nwsencounter.h"
#include "nwstrigger.h"
#include "nwsvartable.h"
#include "clientoptions.h"
#include "guiingame.h"

#define NWSEFFECTLIST_DEBUG 0

#define PLACEABLE_AUTO_OPEN_DISTANCE 3.0f

const int CSWSEffectListHandler::STORE_EFFECT = 0;
const int CSWSEffectListHandler::DELETE_EFFECT = 1;
const int CSWSEffectListHandler::EFFECT_INVALIDEFFECT = 0;
const int CSWSEffectListHandler::EFFECT_HASTE = 1;
const int CSWSEffectListHandler::EFFECT_DAMAGE_RESISTANCE = 2;
const int CSWSEffectListHandler::EFFECT_SLOW = 3;
const int CSWSEffectListHandler::EFFECT_RESURRECTION = 4;
const int CSWSEffectListHandler::EFFECT_DISEASE = 5;
const int CSWSEffectListHandler::EFFECT_SUMMON_CREATURE = 6;
const int CSWSEffectListHandler::EFFECT_REGENERATE = 7;
const int CSWSEffectListHandler::EFFECT_SETSTATE = 8;
const int CSWSEffectListHandler::EFFECT_SETSTATE_INTERNAL = 9;
const int CSWSEffectListHandler::EFFECT_ATTACK_INCREASE = 10;
const int CSWSEffectListHandler::EFFECT_ATTACK_DECREASE = 11;
const int CSWSEffectListHandler::EFFECT_DAMAGE_REDUCTION = 12;
const int CSWSEffectListHandler::EFFECT_DAMAGE_INCREASE = 13;
const int CSWSEffectListHandler::EFFECT_DAMAGE_DECREASE = 14;
const int CSWSEffectListHandler::EFFECT_TEMPORARY_HITPOINTS = 15;
const int CSWSEffectListHandler::EFFECT_DAMAGE_IMMUNITY_INCREASE = 16;
const int CSWSEffectListHandler::EFFECT_DAMAGE_IMMUNITY_DECREASE = 17;
const int CSWSEffectListHandler::EFFECT_ENTANGLE = 18;
const int CSWSEffectListHandler::EFFECT_DEATH = 19;
const int CSWSEffectListHandler::EFFECT_KNOCKDOWN = 20;
const int CSWSEffectListHandler::EFFECT_DEAF = 21;
const int CSWSEffectListHandler::EFFECT_IMMUNITY = 22;
const int CSWSEffectListHandler::EFFECT_SET_AI_STATE = 23;
const int CSWSEffectListHandler::EFFECT_ENEMY_ATTACK_BONUS = 24;
const int CSWSEffectListHandler::EFFECT_ARCANE_SPELL_FAILURE = 25;
const int CSWSEffectListHandler::EFFECT_SAVING_THROW_INCREASE = 26;
const int CSWSEffectListHandler::EFFECT_SAVING_THROW_DECREASE = 27;
const int CSWSEffectListHandler::EFFECT_MOVEMENT_SPEED_INCREASE = 28;
const int CSWSEffectListHandler::EFFECT_MOVEMENT_SPEED_DECREASE = 29;
const int CSWSEffectListHandler::EFFECT_VISUALEFFECT = 30;
const int CSWSEffectListHandler::EFFECT_AREA_OF_EFFECT = 31;
const int CSWSEffectListHandler::EFFECT_BEAM = 32;
const int CSWSEffectListHandler::EFFECT_FORCE_RESISTANCE_INCREASE = 33;
const int CSWSEffectListHandler::EFFECT_FORCE_RESISTANCE_DECREASE = 34;
const int CSWSEffectListHandler::EFFECT_POISON = 35;
const int CSWSEffectListHandler::EFFECT_ABILITY_INCREASE = 36;
const int CSWSEffectListHandler::EFFECT_ABILITY_DECREASE = 37;
const int CSWSEffectListHandler::EFFECT_DAMAGE = 38;
const int CSWSEffectListHandler::EFFECT_HEAL = 39;
const int CSWSEffectListHandler::EFFECT_LINK = 40;
const int CSWSEffectListHandler::EFFECT_HASTE_INTERNAL = 41;
const int CSWSEffectListHandler::EFFECT_SLOW_INTERNAL = 42;
const int CSWSEffectListHandler::EFFECT_DROIDSTUN = 43;
const int CSWSEffectListHandler::EFFECT_MODIFYNUMATTACKS = 44;
const int CSWSEffectListHandler::EFFECT_CURSE = 45;
const int CSWSEffectListHandler::EFFECT_SILENCE = 46;
const int CSWSEffectListHandler::EFFECT_INVISIBILITY = 47;
const int CSWSEffectListHandler::EFFECT_AC_INCREASE = 48;
const int CSWSEffectListHandler::EFFECT_AC_DECREASE = 49;
const int CSWSEffectListHandler::EFFECT_SPELL_IMMUNITY = 50;
const int CSWSEffectListHandler::EFFECT_DISPEL_ALL_MAGIC = 51;
const int CSWSEffectListHandler::EFFECT_DISPEL_BEST_MAGIC = 52;
const int CSWSEffectListHandler::EFFECT_TAUNT = 53;
const int CSWSEffectListHandler::EFFECT_LIGHT = 54;
const int CSWSEffectListHandler::EFFECT_SKILL_INCREASE = 55;
const int CSWSEffectListHandler::EFFECT_SKILL_DECREASE = 56;
const int CSWSEffectListHandler::EFFECT_HITPOINTCHANGEWHENDYING = 57;
const int CSWSEffectListHandler::EFFECT_SETWALKANIMATION = 58;
const int CSWSEffectListHandler::EFFECT_LIMIT_MOVEMENT_SPEED = 59;
const int CSWSEffectListHandler::EFFECT_FORCEPUSHED = 60;
const int CSWSEffectListHandler::EFFECT_DAMAGE_SHIELD = 61;
const int CSWSEffectListHandler::EFFECT_DISGUISE = 62;
const int CSWSEffectListHandler::EFFECT_SANCTUARY = 63;
const int CSWSEffectListHandler::EFFECT_TIMESTOP = 64;
const int CSWSEffectListHandler::EFFECT_SPELL_LEVEL_ABSORPTION = 65;
const int CSWSEffectListHandler::EFFECT_WHIRLWIND = 66;
const int CSWSEffectListHandler::EFFECT_EFFECT_ICON = 67;
const int CSWSEffectListHandler::EFFECT_RACIAL_TYPE = 68;
const int CSWSEffectListHandler::EFFECT_VISION = 69;
const int CSWSEffectListHandler::EFFECT_SEEINVISIBLE = 70;
const int CSWSEffectListHandler::EFFECT_ULTRAVISION = 71;
const int CSWSEffectListHandler::EFFECT_TRUESEEING = 72;
const int CSWSEffectListHandler::EFFECT_BLINDNESS = 73;
const int CSWSEffectListHandler::EFFECT_DARKNESS = 74;
const int CSWSEffectListHandler::EFFECT_MISS_CHANCE = 75;
const int CSWSEffectListHandler::EFFECT_CONCEALMENT = 76;
const int CSWSEffectListHandler::EFFECT_TURN_RESISTANCE_INCREASE = 77;
const int CSWSEffectListHandler::EFFECT_BONUS_SPELL_OF_LEVEL = 78;
const int CSWSEffectListHandler::EFFECT_DISAPPEARAPPEAR = 79;
const int CSWSEffectListHandler::EFFECT_DISAPPEAR = 80;
const int CSWSEffectListHandler::EFFECT_APPEAR = 81;
const int CSWSEffectListHandler::EFFECT_NEGATIVE_LEVEL = 82;
const int CSWSEffectListHandler::EFFECT_BONUSFEAT = 83;
const int CSWSEffectListHandler::EFFECT_WOUNDING = 84;
const int CSWSEffectListHandler::EFFECT_VAMPIRIC_REGENERATION = 86;
const int CSWSEffectListHandler::EFFECT_DISARM = 87;
const int CSWSEffectListHandler::EFFECT_TURN_RESISTANCE_DECREASE = 88;
const int CSWSEffectListHandler::EFFECT_SUMMON_PARTY = 89;
const int CSWSEffectListHandler::EFFECT_FORCEDRAIN = 90;
const int CSWSEffectListHandler::EFFECT_TEMPORARY_FORCE = 91;
const int CSWSEffectListHandler::EFFECT_BLASTERDEFLECTIONINCREASE = 92;
const int CSWSEffectListHandler::EFFECT_BLASTERDEFLECTIONDECREASE = 93;
const int CSWSEffectListHandler::EFFECT_HORRIFIED = 94;
const int CSWSEffectListHandler::EFFECT_DAMAGEFORCEPOINTS = 95;
const int CSWSEffectListHandler::EFFECT_HEALFORCEPOINTS = 96;
const int CSWSEffectListHandler::EFFECT_CHOKE = 97;
const int CSWSEffectListHandler::EFFECT_BODYFUEL = 98;
const int CSWSEffectListHandler::EFFECT_PSYCHICSTATIC = 99;
const int CSWSEffectListHandler::EFFECT_LIGHTSABERTHROW = 100;
const int CSWSEffectListHandler::EFFECT_ASSUREDHIT = 101;
const int CSWSEffectListHandler::EFFECT_FORCEJUMP = 102;
const int CSWSEffectListHandler::EFFECT_FORCEJUMPDELAYED = 103;
const int CSWSEffectListHandler::EFFECT_ASSUREDDEFLECTION = 104;
const int CSWSEffectListHandler::EFFECT_FORCERESISTED = 105;
const int CSWSEffectListHandler::EFFECT_FORCEFIZZLE = 106;
const int CSWSEffectListHandler::EFFECT_FORCESHIELD = 107;
const int CSWSEffectListHandler::EFFECT_PUREGOODPOWERS = 108;
const int CSWSEffectListHandler::EFFECT_PUREEVILPOWERS = 109;
const int CSWSEffectListHandler::EFFECT_FORCE_BODY = 110;
const int CSWSEffectListHandler::EFFECT_FURY = 111;
const int CSWSEffectListHandler::EFFECT_FPREGENMODIFIER = 112;
const int CSWSEffectListHandler::EFFECT_VPREGENMODIFIER = 113;
const int CSWSEffectListHandler::EFFECT_FORCE_SIGHT = 114;
const int CSWSEffectListHandler::EFFECT_FACTION_MODIFIER = 115;
const int CSWSEffectListHandler::EFFECT_DESTROY_SHIELDS = 116;
const int CSWSEffectListHandler::EFFECT_ASSASSINATE = 117;
const int CSWSEffectListHandler::MAX_EFFECTS = 118;
const int CSWSEffectListHandler::EFFECT_ABILITY_INVALID = -1;
const int CSWSEffectListHandler::EFFECT_ABILITY_STRENGTH = 0;
const int CSWSEffectListHandler::EFFECT_ABILITY_DEXTERITY = 1;
const int CSWSEffectListHandler::EFFECT_ABILITY_CONSTITUTION = 2;
const int CSWSEffectListHandler::EFFECT_ABILITY_INTELLIGENCE = 3;
const int CSWSEffectListHandler::EFFECT_ABILITY_WISDOM = 4;
const int CSWSEffectListHandler::EFFECT_ABILITY_CHARISMA = 5;
const int CSWSEffectListHandler::DAMAGE_FLAG_BLUDGEONING = 1;
const int CSWSEffectListHandler::DAMAGE_FLAG_PIERCING = 0x2;
const int CSWSEffectListHandler::DAMAGE_FLAG_SLASHING = 0x4;
const int CSWSEffectListHandler::DAMAGE_FLAG_UNIVERSAL = 0x8;
const int CSWSEffectListHandler::DAMAGE_FLAG_ACID = 0x10;
const int CSWSEffectListHandler::DAMAGE_FLAG_COLD = 0x20;
const int CSWSEffectListHandler::DAMAGE_FLAG_LIGHT_SIDE = 0x40;
const int CSWSEffectListHandler::DAMAGE_FLAG_ELECTRICAL = 0x80;
const int CSWSEffectListHandler::DAMAGE_FLAG_FIRE = 0x100;
const int CSWSEffectListHandler::DAMAGE_FLAG_DARK_SIDE = 0x200;
const int CSWSEffectListHandler::DAMAGE_FLAG_SONIC = 1024;
const int CSWSEffectListHandler::DAMAGE_FLAG_ION = 0x800;
const int CSWSEffectListHandler::DAMAGE_FLAG_BLASTER = 0x1000;
const int CSWSEffectListHandler::DAMAGE_FLAG_POISON = 0x2000;
const int CSWSEffectListHandler::DAMAGE_FLAG_BASE_DAMAGE = 0x4000;
const int CSWSEffectListHandler::DAMAGE_FLAG_PHYSICAL = 0x4007;
const int CSWSEffectListHandler::DAMAGE_FLAG_ALL = 0x3fff;
const int CSWSEffectListHandler::DAMAGE_POWER_NORMAL = 0;
const int CSWSEffectListHandler::DAMAGE_POWER_PLUS_ONE = 1;
const int CSWSEffectListHandler::DAMAGE_POWER_PLUS_TWO = 2;
const int CSWSEffectListHandler::DAMAGE_POWER_PLUS_THREE = 3;
const int CSWSEffectListHandler::DAMAGE_POWER_PLUS_FOUR = 4;
const int CSWSEffectListHandler::DAMAGE_POWER_PLUS_FIVE = 5;
const int CSWSEffectListHandler::DAMAGE_POWER_ENERGY = 6;
const int CSWSEffectListHandler::AC_DODGE = 0;
const int CSWSEffectListHandler::AC_NATURAL = 1;
const int CSWSEffectListHandler::AC_ARMOUR_BONUS = 2;
const int CSWSEffectListHandler::AC_SHIELD_BONUS = 3;
const int CSWSEffectListHandler::AC_DEFLECTION = 4;
const int CSWSEffectListHandler::ATTACK_BONUS_MISC = 0;
const int CSWSEffectListHandler::ATTACK_BONUS_ONHAND = 1;
const int CSWSEffectListHandler::ATTACK_BONUS_OFFHAND = 2;
const int CSWSEffectListHandler::ATTACK_BONUS_CWEAPON1 = 3;
const int CSWSEffectListHandler::ATTACK_BONUS_CWEAPON2 = 4;
const int CSWSEffectListHandler::ATTACK_BONUS_CWEAPON3 = 5;
const int CSWSEffectListHandler::ATTACK_BONUS_UNARMED = 7;
const int CSWSEffectListHandler::DAMAGE_BONUS_MISC = 0;
const int CSWSEffectListHandler::DAMAGE_BONUS_ONHAND = 1;
const int CSWSEffectListHandler::DAMAGE_BONUS_OFFHAND = 2;
const int CSWSEffectListHandler::DAMAGE_BONUS_CWEAPON1 = 3;
const int CSWSEffectListHandler::DAMAGE_BONUS_CWEAPON2 = 4;
const int CSWSEffectListHandler::DAMAGE_BONUS_CWEAPON3 = 5;
const int CSWSEffectListHandler::DAMAGE_BONUS_UNARMED = 7;
const int CSWSEffectListHandler::IMMUNITY_TYPE_ALL = 0;
const int CSWSEffectListHandler::IMMUNITY_TYPE_MIND_AFFECTING = 1;
const int CSWSEffectListHandler::IMMUNITY_TYPE_POISON = 2;
const int CSWSEffectListHandler::IMMUNITY_TYPE_DISEASE = 3;
const int CSWSEffectListHandler::IMMUNITY_TYPE_FEAR = 4;
const int CSWSEffectListHandler::IMMUNITY_TYPE_MINE = 5;
const int CSWSEffectListHandler::IMMUNITY_TYPE_PARALYSIS = 6;
const int CSWSEffectListHandler::IMMUNITY_TYPE_BLINDNESS = 7;
const int CSWSEffectListHandler::IMMUNITY_TYPE_DEAFNESS = 8;
const int CSWSEffectListHandler::IMMUNITY_TYPE_SLOW = 9;
const int CSWSEffectListHandler::IMMUNITY_TYPE_ENTANGLE = 10;
const int CSWSEffectListHandler::IMMUNITY_TYPE_SILENCE = 11;
const int CSWSEffectListHandler::IMMUNITY_TYPE_STUN = 12;
const int CSWSEffectListHandler::IMMUNITY_TYPE_SLEEP = 13;
const int CSWSEffectListHandler::IMMUNITY_TYPE_CONFUSED = 16;
const int CSWSEffectListHandler::IMMUNITY_TYPE_CURSED = 17;
const int CSWSEffectListHandler::IMMUNITY_TYPE_DAZED = 18;
const int CSWSEffectListHandler::IMMUNITY_TYPE_ABILITY_DECREASE = 19;
const int CSWSEffectListHandler::IMMUNITY_TYPE_ATTACK_DECREASE = 20;
const int CSWSEffectListHandler::IMMUNITY_TYPE_DAMAGE_DECREASE = 21;
const int CSWSEffectListHandler::IMMUNITY_TYPE_DAMAGE_IMMUNITY_DECREASE = 22;
const int CSWSEffectListHandler::IMMUNITY_TYPE_AC_DECREASE = 23;
const int CSWSEffectListHandler::IMMUNITY_TYPE_MOVEMENT_SPEED_DECREASE = 24;
const int CSWSEffectListHandler::IMMUNITY_TYPE_SAVING_THROW_DECREASE = 25;
const int CSWSEffectListHandler::IMMUNITY_TYPE_FORCE_RESISTANCE_DECREASE = 26;
const int CSWSEffectListHandler::IMMUNITY_TYPE_SKILL_DECREASE = 27;
const int CSWSEffectListHandler::IMMUNITY_TYPE_KNOCKDOWN = 28;
const int CSWSEffectListHandler::IMMUNITY_TYPE_NEGATIVE_LEVEL = 29;
const int CSWSEffectListHandler::IMMUNITY_TYPE_BACKSTAB = 30;
const int CSWSEffectListHandler::IMMUNITY_TYPE_CRITICAL_HITS = 31;
const int CSWSEffectListHandler::IMMUNITY_TYPE_DEATH_MAGIC = 32;
const int CSWSEffectListHandler::IMMUNITY_TYPE_DROID_CONFUSED = 33;
const int CSWSEffectListHandler::IMMUNITY_TYPE_MAX = 34;
const int CSWSEffectListHandler::VISION_EFFECT_TYPE_BLINDVISION = 0;
const int CSWSEffectListHandler::VISION_EFFECT_TYPE_LOWLIGHTVISION = 1;
const int CSWSEffectListHandler::VISION_EFFECT_TYPE_DARKVISION = 2;
const int CSWSEffectListHandler::VISION_EFFECT_TYPE_ULTRAVISION = 3;
const int CSWSEffectListHandler::VISION_EFFECT_TYPE_BLIND = 4;
const int CSWSEffectListHandler::MISS_CHANCE_TYPE_NORMAL = 0;
const int CSWSEffectListHandler::MISS_CHANCE_TYPE_DARKNESS = 1;
const int CSWSEffectListHandler::VFX_NONE = -1;
// PC 0x0052B600 GOG 0x0052D360 Xbox 0x0020F650
CSWSEffectListHandler::~CSWSEffectListHandler()
{
    if (m_pEffectApplied != NULL)
    {
        delete[] m_pEffectApplied;
        m_pEffectApplied = NULL;
    }

    if (m_pEffectRemoved != NULL)
    {
        delete[] m_pEffectRemoved;
        m_pEffectRemoved = NULL;
    }
}
// PC 0x0052B670 GOG 0x0052D3D0 Xbox 0x0020F690
int CSWSEffectListHandler::OnEffectApplied(CSWSObject* pObject,
                                           CGameEffect* pEffect,
                                           BOOL bLoadingModule)
{
    int nEffectType;
    EffectAppliedHandler pHandler;

    nEffectType = pEffect->m_nType;
    if (nEffectType > EFFECT_INVALIDEFFECT && nEffectType < MAX_EFFECTS &&
        (pHandler = m_pEffectApplied[nEffectType]) != NULL)
    {
        return (this->*pHandler)(pObject, pEffect, bLoadingModule);
    }
    return 1;
}
// PC 0x0052B6B0 GOG 0x0052D410 Xbox 0x0020F6D0
int CSWSEffectListHandler::OnEffectRemoved(CSWSObject* pObject,
                                           CGameEffect* pEffect)
{
    int nEffectType = pEffect->GetEffectType();
    if (pEffect->GetEffectType() < MAX_EFFECTS &&
        m_pEffectRemoved[nEffectType] != NULL)
    {
        return (this->*m_pEffectRemoved[nEffectType])(pObject, pEffect);
    }
    return 1;
}
// PC 0x0052B6F0 GOG 0x0052D450 Xbox 0x0020F720
int CSWSEffectListHandler::OnApplyFury(CSWSObject* pObject,
                                       CGameEffect* pEffect, BOOL bLoadingModule)
{
    if (pObject == NULL || pObject->AsSWSCreature() == NULL)
    {
        return 0;
    }
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    pCreature->m_pStats->m_nFuryDamageBonus = 0;
    switch (pEffect->m_nSpellId)
    {
    case 164:
    case 271:
        pCreature->m_pStats->m_nFuryVideoEffect = 7;
        break;
    case 165:
    case 272:
        pCreature->m_pStats->m_nFuryVideoEffect = 8;
        break;
    case 166:
    case 273:
        pCreature->m_pStats->m_nFuryVideoEffect = 9;
        break;
    }
    return 0;
}
// PC 0x0052B800 GOG 0x0052D560 Xbox 0x0020F830
BOOL CSWSEffectListHandler::OnApplyFactionModifier(CSWSObject* pObject,
                                                   CGameEffect* pEffect,
                                                   BOOL bLoadingModule)
{
    if (pObject == NULL)
    {
        return TRUE;
    }
    if (!bLoadingModule)
    {
        int nOldFaction;
        g_pAppManager->m_pServerExoApp->GetFactionOfObject(pObject->m_nId,
                                                           &nOldFaction);
        if (nOldFaction < 1 && nOldFaction > 6)
        {
            nOldFaction = -1;
        }
        pEffect->SetInteger(1, nOldFaction);
        int nFaction = pEffect->GetInteger(0);
        CFactionManager* pFactionManager =
            g_pAppManager->m_pServerExoApp->GetFactionManager();
        if (pFactionManager == NULL)
        {
            return TRUE;
        }
        if (!pFactionManager->GetIsNPCFaction(nFaction) ||
            (pObject->AsSWSCreature() != NULL &&
             pObject->AsSWSCreature()->m_pStats->m_bIsPC))
        {
            return TRUE;
        }
        pObject->m_bConfused = TRUE;
        if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
        {
            pObject->AsSWSPlaceable()->m_nFaction = nFaction;
            return FALSE;
        }
        if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
        {
            pObject->AsSWSTrigger()->m_nFaction = nFaction;
            return FALSE;
        }
        pFactionManager->GetFaction(nFaction)->AddMember(pObject->GetId(), FALSE);
        pObject->ClearAllActions(TRUE);
        if (pObject->AsSWSCreature() != NULL)
        {
            CSWSCreature* pCreature = pObject->AsSWSCreature();
            BOOL bDeadTemp = pCreature->GetDeadTemp();
            if (!pObject->GetDead() && !bDeadTemp)
            {
                pCreature->ClearVisibleList();
                pCreature->UpdateVisibleList(0);
            }
        }
    }
    return FALSE;
}
// PC 0x0052B960 GOG 0x0052D6C0 Xbox 0x0020F990
int CSWSEffectListHandler::OnRemoveFactionModifier(CSWSObject* pObject,
                                                   CGameEffect* pEffect)
{
    switch (pEffect->m_nSpellId)
    {
    case 200:
        g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->SetValueNumber(
            "000_Human_Conf_Active", 0);
        break;
    case 184:
        g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->SetValueNumber(
            "000_Beast_Conf_Active", 0);
        break;
    case 269:
        g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->SetValueNumber(
            "000_Droid_Conf_Active", 0);
        break;
    }
    CFactionManager* pFactionManager =
        g_pAppManager->m_pServerExoApp->GetFactionManager();
    if (pFactionManager == NULL)
    {
        return 1;
    }
    pObject->m_bConfused = FALSE;
    int nFaction = pEffect->GetInteger(1);
    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
    {
        pObject->AsSWSPlaceable()->m_nFaction = nFaction;
    }
    else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
    {
        pObject->AsSWSTrigger()->m_nFaction = nFaction;
    }
    else
    {
        pFactionManager->GetFaction(nFaction)->AddMember(pObject->GetId(), FALSE);
        pObject->ClearAllActions(TRUE);
        if (pObject->AsSWSCreature() != NULL)
        {
            CSWSCreature* pCreature = pObject->AsSWSCreature();
            BOOL bDeadTemp = pCreature->GetDeadTemp();
            if (!pObject->GetDead() && !bDeadTemp)
            {
                pCreature->ClearVisibleList();
                pCreature->UpdateVisibleList(0);
            }
        }
    }
    return 1;
}
// PC 0x0052BB20 GOG 0x0052D880 Xbox 0x0020FB30
int CSWSEffectListHandler::OnApplyAssassinate(CSWSObject* pObject,
                                              CGameEffect* pEffect,
                                              BOOL bLoadingModule)
{
    if (pObject == NULL)
    {
        return 1;
    }
    if (pObject->AsSWSCreature() == NULL)
    {
        return 1;
    }
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    int nDamage;
    switch (pEffect->GetInteger(0))
    {
    case 1:
        nDamage = pCreature->GetCurrentHitPoints(FALSE) / 4;
        break;
    case 2:
        nDamage = pCreature->GetCurrentHitPoints(FALSE) / 3;
        break;
    case 3:
        nDamage = pCreature->GetCurrentHitPoints(FALSE) / 2;
        break;
    default:
        return 1;
    }
    if (nDamage > 0)
    {
        CGameEffect* pDamageEffect = new CGameEffect(1);
        pDamageEffect->m_nType = EFFECT_DAMAGE;
        pDamageEffect->m_nSubType =
            (pDamageEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
        pDamageEffect->SetCreator(pEffect->m_oidCreator);
        pDamageEffect->SetNumIntegers(APPLIED_DAMAGE_INTEGER_COUNT);
        for (int nDamageType = 0; nDamageType < APPLIED_DAMAGE_TYPE_COUNT;
             nDamageType++)
        {
            pDamageEffect->SetInteger(nDamageType, -1);
        }
        pDamageEffect->SetInteger(4, nDamage);
        pDamageEffect->SetInteger(APPLIED_DAMAGE_BASE, nDamage);
        pDamageEffect->SetInteger(APPLIED_DAMAGE_ANIMATION_DELAY, 0);
        pDamageEffect->SetInteger(APPLIED_DAMAGE_FLAGS,
                                  Log_Base2(DAMAGE_FLAG_SLASHING));
        pDamageEffect->SetInteger(APPLIED_DAMAGE_MELEE, 1);
        pDamageEffect->SetInteger(APPLIED_DAMAGE_RANGED, 1);
        pDamageEffect->SetInteger(APPLIED_DAMAGE_COMBAT, 0);
        pObject->ApplyEffect(pDamageEffect, FALSE, TRUE);
    }
    return 1;
}
int CSWSEffectListHandler::OnApplyForceBody(CSWSObject* pObject,  // Xbox 0x00124C90
                                            CGameEffect* pEffect,
                                            BOOL bLoadingModule)
{
    return 0;
}
int CSWSEffectListHandler::OnRemoveForceBody(CSWSObject* pObject,  // Xbox 0x0020F710
                                             CGameEffect* pEffect)
{
    return 1;
}
int CSWSEffectListHandler::OnApplyFPRegenModifier(CSWSObject* pObject,  // Xbox 0x00124C90
                                                  CGameEffect* pEffect,
                                                  BOOL bLoadingModule)
{
    return 0;
}
int CSWSEffectListHandler::OnRemoveFPRegenModifier(CSWSObject* pObject,  // Xbox 0x0020F710
                                                   CGameEffect* pEffect)
{
    return 1;
}
int CSWSEffectListHandler::OnApplyVPRegenModifier(CSWSObject* pObject,  // Xbox 0x00124C90
                                                  CGameEffect* pEffect,
                                                  BOOL bLoadingModule)
{
    return 0;
}
int CSWSEffectListHandler::OnRemoveVPRegenModifier(CSWSObject* pObject,  // Xbox 0x0020F710
                                                   CGameEffect* pEffect)
{
    return 1;
}
int CSWSEffectListHandler::OnApplyForceSight(CSWSObject* pObject,  // Xbox 0x00124C90
                                             CGameEffect* pEffect,
                                             BOOL bLoadingModule)
{
    return 0;
}
int CSWSEffectListHandler::OnRemoveForceSight(CSWSObject* pObject,  // Xbox 0x0020F710
                                              CGameEffect* pEffect)
{
    return 1;
}
// PC 0x0052BCF0 GOG 0x0052DA50 Xbox 0x0020FCC0
int CSWSEffectListHandler::OnApplyAssuredHit(CSWSObject* pObject,
                                             CGameEffect* pEffect,
                                             BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    int nResult;

    nResult = 1;
    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pEffect != NULL && !pCreature->m_bAssuredHit)
        {
            pCreature->m_bAssuredHit = TRUE;
            nResult = 0;
        }
    }
    return nResult;
}
// PC 0x0052BD40 GOG 0x0052DAA0 Xbox 0x0020FD10
int CSWSEffectListHandler::OnRemoveAssuredHit(CSWSObject* pObject,
                                              CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature()->m_bAssuredHit = FALSE;
    }
    return 1;
}
// PC 0x0052BD70 GOG 0x0052DAD0 Xbox 0x0020FD40
int CSWSEffectListHandler::OnApplyAssuredDeflection(CSWSObject* pObject,
                                                    CGameEffect* pEffect,
                                                    BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    int nResult;

    nResult = 1;
    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (!pCreature->m_bAssuredDeflection &&
            !pCreature->m_bHasAssuredDeflection && pEffect != NULL)
        {
            pCreature->m_bHasAssuredDeflection = TRUE;
            if (pEffect->GetInteger(0) != 0)
            {
                pCreature->m_bAssuredDeflection = TRUE;
            }
            nResult = 0;
        }
    }
    return nResult;
}
// PC 0x0052BDE0 GOG 0x0052DB40 Xbox 0x0020FDB0
int CSWSEffectListHandler::OnRemoveAssuredDeflection(CSWSObject* pObject,
                                                     CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature()->m_bHasAssuredDeflection = FALSE;
        pObject->AsSWSCreature()->m_bAssuredDeflection = FALSE;
    }
    return 1;
}
// PC 0x0052BE20 GOG 0x0052DB80 Xbox 0x0020FDF0
int CSWSEffectListHandler::OnApplyAbilityIncrease(CSWSObject* pObject,
                                                  CGameEffect* pEffect,
                                                  BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    int nValue;

    if (pEffect == NULL)
    {
        return 1;
    }
    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        nValue = pEffect->GetInteger(1);
        if (!bLoadingModule &&
            (((CSWSObject*)pCreature)->GetDead() ||
             ((CSWSObject*)pCreature)->GetIsPCDying() ||
             pCreature->GetDeadTemp() != 0))
        {
            return 1;
        }
        return nValue < 1;
    }
    return 1;
}
// PC 0x0052BE90 GOG 0x0052DBF0 Xbox 0x0020FE60
int CSWSEffectListHandler::OnRemoveAbilityIncrease(CSWSObject* pObject,
                                                   CGameEffect* pEffect)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature();
        pEffect->GetInteger(0);
        pEffect->GetInteger(1);
    }

    return 1;
}
// PC 0x0052BED0 GOG 0x0052DC30 Xbox 0x0020FEA0
int CSWSEffectListHandler::OnApplyAbilityDecrease(CSWSObject* pObject,
                                                  CGameEffect* pEffect,
                                                  BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSCreatureStats* pStats;
    CSWSCreature* pCreator;
    int nValue;

    if (pEffect == NULL)
    {
        return 1;
    }
    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pCreature != NULL)
        {
            pStats = pCreature->m_pStats;
        }
        pCreator = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
            pEffect->GetCreator());
        if (pStats->GetEffectImmunity(IMMUNITY_TYPE_ABILITY_DECREASE, pCreator))
        {
            return 1;
        }
        nValue = pEffect->GetInteger(1);
        if (!bLoadingModule &&
            (((CSWSObject*)pCreature)->GetDead() ||
             ((CSWSObject*)pCreature)->GetIsPCDying() ||
             pCreature->GetDeadTemp() != 0))
        {
            return 1;
        }
        if (nValue < 1 || pCreature->m_bPlotObject)
        {
            return 1;
        }
        return 0;
    }
    return 1;
}
// PC 0x0052BF80 GOG 0x0052DCE0 Xbox 0x0020FF60
int CSWSEffectListHandler::OnRemoveAbilityDecrease(CSWSObject* pObject,
                                                   CGameEffect* pEffect)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature();
        pEffect->GetInteger(0);
    }

    return 1;
}
// PC 0x0052BFB0 GOG 0x0052DD10 Xbox 0x0020FF90
int CSWSEffectListHandler::OnApplySummonCreature(CSWSObject* pObject,
                                                  CGameEffect* pEffect,
                                                  BOOL bLoadingModule)
{
    if (bLoadingModule == TRUE)
        return 0;

    CSWSCreature* pSummoner = pObject->AsSWSCreature();
    if (pEffect != NULL && pSummoner != NULL)
    {
        CSWSCreature* pCreature = new CSWSCreature(OBJECT_INVALID, FALSE);
        if (pEffect->GetObjectID(0) == OBJECT_INVALID)
        {
            pEffect->SetObjectID(0, pObject->GetAreaId());
            pEffect->SetFloat(0, pObject->m_vPosition.m_fX);
            pEffect->SetFloat(1, pObject->m_vPosition.m_fY);
            pEffect->SetFloat(2, pObject->m_vPosition.m_fZ);
        }
        CSWSArea* pArea = g_pAppManager->GetServerExoApp()
                             ->GetAreaByGameObjectID(pEffect->GetObjectID(0));
        if (pArea != NULL)
        {
            float fX = pEffect->GetFloat(0);
            float fY = pEffect->GetFloat(1);
            float fZ = pEffect->GetFloat(2);
            float fDelay = 0.0f;
            if (pEffect->GetFloat(3) > 0.0f)
                fDelay = pEffect->GetFloat(3);

            CResRef cTemplate(pEffect->GetString(0));
            pCreature->LoadFromTemplate(cTemplate, FALSE);
            Vector vTargetPosition(fX, fY, fZ);
            Vector vSafePosition;
            if (pArea->ComputeSafeLocation(vTargetPosition, 20.0f,
                                           pCreature->GetPathfindInformation(),
                                           FALSE, &vSafePosition) == TRUE)
            {
                fX = vSafePosition.m_fX;
                fY = vSafePosition.m_fY;
                fZ = pArea->ComputeHeight(vSafePosition, FALSE, NULL);
            }
            else
            {
                fX = vTargetPosition.m_fX;
                fY = vTargetPosition.m_fY;
                fZ = vTargetPosition.m_fZ;
            }
            int nVisualEffect = pEffect->GetInteger(0);
            if (nVisualEffect != VFX_NONE)
            {
                CGameEffect* pVisualEffect = new CGameEffect(1);
                pVisualEffect->m_nType = EFFECT_VISUALEFFECT;
                pVisualEffect->m_nSubType =
                    (pVisualEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                pVisualEffect->SetInteger(0, nVisualEffect);
                pArea->ApplyEffect(pVisualEffect, Vector(fX, fY, fZ),
                                   pSummoner->m_vOrientation);
            }
            OBJECT_ID oidCreature = pCreature->GetId();
            CScriptEvent* pEvent = new CScriptEvent;
            pEvent->SetFloat(0, fX);
            pEvent->SetFloat(1, fY);
            pEvent->SetFloat(2, fZ);
            pEvent->SetObjectID(0, oidCreature);
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()
                ->AddEventDeltaTime(0, (unsigned long)fDelay * 1000,
                                   pObject->GetId(), pObject->GetId(),
                                   CServerAIMaster::EVENT_SUMMON_CREATURE,
                                   pEvent);
            pEffect->SetObjectID(1, oidCreature);
        }
        else
        {
            delete pCreature;
        }
    }
    return 0;
}
// PC 0x0052C5C0 GOG 0x0052E320 Xbox 0x00210540
int CSWSEffectListHandler::OnRemoveSummonCreature(CSWSObject* pObject,
                                                  CGameEffect* pEffect)
{
    CServerExoApp* pServerExoApp;
    OBJECT_ID oidCreature;
    CSWSCreature* pCreature;

    pServerExoApp = g_pAppManager->m_pServerExoApp;
    oidCreature = pEffect->GetObjectID(1);
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->UnsummonMyself();
    }
    return 1;
}
// PC 0x0052C340 GOG 0x0052E0A0 Xbox 0x002102F0
BOOL CSWSEffectListHandler::OnApplySummonParty(CSWSObject* pObject,
                                               CGameEffect* pEffect,
                                               BOOL bLoadingModule)
{
    if (g_pAppManager->GetClientExoApp()->GetSWParty()->m_nCharacters >=
        CSWParty::MAX_MEMBERS)
    {
        return TRUE;
    }

    CSWSCreature* pCreature = pObject->AsSWSCreature();
    if (pEffect != NULL && pCreature != NULL)
    {
        pCreature = new CSWSCreature(OBJECT_INVALID, FALSE);
        pCreature->SetInParty(TRUE, TRUE);
        CResRef cTemplate(pEffect->GetString(0));
        pCreature->LoadFromTemplate(cTemplate, FALSE);
        if (pEffect->GetObjectID(0) == OBJECT_INVALID)
        {
            pEffect->SetObjectID(0, pObject->m_oidArea);
            pEffect->SetFloat(0, pObject->m_vPosition.m_fX);
            pEffect->SetFloat(1, pObject->m_vPosition.m_fY);
            pEffect->SetFloat(2, pObject->m_vPosition.m_fZ);
        }
        CSWSArea* pArea = g_pAppManager->GetServerExoApp()
                             ->GetAreaByGameObjectID(pEffect->GetObjectID(0));
        if (pArea != NULL)
        {
            float fX = pEffect->GetFloat(0);
            float fY = pEffect->GetFloat(1);
            float fZ = pEffect->GetFloat(2);
            Vector vTargetPosition(fX, fY, fZ);
            Vector vSafePosition;
            if (pArea->ComputeSafeLocation(vTargetPosition, 10.0f,
                                           pCreature->GetPathfindInformation(),
                                           FALSE, &vSafePosition) == TRUE)
            {
                fX = vSafePosition.m_fX;
                fY = vSafePosition.m_fY;
                fZ = pArea->ComputeHeight(vSafePosition, TRUE, NULL);
            }
            else
            {
                fX = vTargetPosition.m_fX;
                fY = vTargetPosition.m_fY;
                fZ = vTargetPosition.m_fZ;
            }
            pCreature->AddToArea(pArea, fX, fY, fZ, FALSE, FALSE);
            pCreature->m_bCreationScriptFired = TRUE;
            g_pVirtualMachine->RunScript(
                &pCreature->m_sScripts[CSWSCreature::SCRIPT_SPAWN],
                pCreature->GetId(), 1);
            pEffect->SetObjectID(1, pCreature->GetId());
        }
        else
        {
            delete pCreature;
        }
    }
    return FALSE;
}
// PC 0x0052C5C0 GOG 0x0052E320 Xbox 0x00210540
int CSWSEffectListHandler::OnRemoveSummonParty(CSWSObject* pObject,
                                               CGameEffect* pEffect)
{
    CServerExoApp* pServerExoApp;
    OBJECT_ID oidCreature;
    CSWSCreature* pCreature;

    pServerExoApp = g_pAppManager->m_pServerExoApp;
    oidCreature = pEffect->GetObjectID(1);
    pCreature = pServerExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->UnsummonMyself();
    }
    return 1;
}
// PC 0x0052C5F0 GOG 0x0052E350 Xbox 0x00210570
int CSWSEffectListHandler::OnApplySavingThrowIncrease(CSWSObject* pObject,
                                                      CGameEffect* pEffect,
                                                      BOOL bLoadingModule)
{
    CSWSCreature* pCreature;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pEffect != NULL)
        {
            if (pEffect->GetInteger(0) < 1)
            {
                return 1;
            }
            pCreature->m_bUpdateCombatInformation = TRUE;
        }
    }
    return 0;
}
// PC 0x0052C640 GOG 0x0052E3A0 Xbox 0x002105F0
int CSWSEffectListHandler::OnApplySavingThrowDecrease(CSWSObject* pObject,
                                                      CGameEffect* pEffect,
                                                      BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSCreature* pCreator;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        pCreator = g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
            pEffect->m_oidCreator);
        if (pCreature->m_pStats->GetEffectImmunity(IMMUNITY_TYPE_SAVING_THROW_DECREASE, pCreator) ||
            pEffect->GetInteger(0) < 1 || pCreature->m_bPlotObject)
        {
            return 1;
        }
        pCreature->m_bUpdateCombatInformation = TRUE;
    }
    return 0;
}
// PC 0x0052C6C0 GOG 0x0052E420 Xbox 0x00210670
int CSWSEffectListHandler::OnApplyACIncrease(CSWSObject* pObject,
                                             CGameEffect* pEffect,
                                             BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    int nType;
    int nBonus;
    int nRace;
    int nAlignmentGroup1;
    int nAlignmentGroup2;
    int nDamageFlags;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pEffect != NULL)
        {
            nType = pEffect->GetInteger(AC_INTEGER_TYPE);
            nBonus = pEffect->GetInteger(AC_INTEGER_BONUS);
            nRace = pEffect->GetInteger(AC_INTEGER_RACIAL_GROUP);
            nAlignmentGroup1 = pEffect->GetInteger(AC_INTEGER_ALIGNMENT_GROUP1);
            nAlignmentGroup2 = pEffect->GetInteger(AC_INTEGER_ALIGNMENT_GROUP2);

            nDamageFlags = pEffect->GetInteger(AC_INTEGER_DAMAGE_FLAGS);
            if (nBonus < 1)
                return 1;
            if (nRace == g_pRules->m_nNumRaces &&
                nAlignmentGroup1 == 0 && nAlignmentGroup2 == 0)
            {
                switch (nType)
                {
                case AC_DODGE_BONUS:
                    if (nDamageFlags == DAMAGE_FLAG_PHYSICAL ||
                        nDamageFlags == AC_VS_DAMAGE_TYPE_ALL)
                        pCreature->m_pStats->m_nACDodgeMod += nBonus;
                    break;
                case AC_NATURAL_BONUS:
                    if (pCreature->m_pStats->m_nACNaturalMod > 0)
                        pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_AC_NATURAL_BONUS_ACTIVE, NULL);
                    if (nBonus > pCreature->m_pStats->m_nACNaturalMod)
                        pCreature->m_pStats->m_nACNaturalMod = nBonus;
                    break;
                case AC_ARMOUR_ENCHANTMENT_BONUS:
                    if (pCreature->m_pStats->m_nACArmorMod > 0)
                        pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_AC_ARMOUR_BONUS_ACTIVE, NULL);
                    if (nBonus > pCreature->m_pStats->m_nACArmorMod)
                        pCreature->m_pStats->m_nACArmorMod = nBonus;
                    break;
                case AC_SHIELD_ENCHANTMENT_BONUS:
                    if (pCreature->m_pStats->m_nACShieldMod > 0)
                        pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_AC_SHIELD_BONUS_ACTIVE, NULL);
                    if (nBonus > pCreature->m_pStats->m_nACShieldMod)
                        pCreature->m_pStats->m_nACShieldMod = nBonus;
                    break;
                case AC_DEFLECTION_BONUS:
                    if (pCreature->m_pStats->m_nACDeflectionMod > 0)
                        pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_AC_DEFLECTION_BONUS_ACTIVE, NULL);
                    if (nBonus > pCreature->m_pStats->m_nACDeflectionMod)
                        pCreature->m_pStats->m_nACDeflectionMod = nBonus;
                    break;
                }
            }
        }
    }
    return 0;
}
// PC 0x0052C8D0 GOG 0x0052E630 Xbox 0x00210870
int CSWSEffectListHandler::OnApplyACDecrease(CSWSObject* pObject,
                                             CGameEffect* pEffect,
                                             BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSCreature* pCreator;
    int nType;
    int nPenalty;
    int nRace;
    int nLawChaos;
    int nGoodEvil;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        pCreator = g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
            pEffect->m_oidCreator);
        if (pCreature->m_pStats->GetEffectImmunity(IMMUNITY_TYPE_AC_DECREASE, pCreator))
        {
            return 1;
        }
        nType = pEffect->GetInteger(0);
        nPenalty = pEffect->GetInteger(1);
        nRace = pEffect->GetInteger(2);
        nLawChaos = pEffect->GetInteger(3);
        nGoodEvil = pEffect->GetInteger(4);
        pEffect->GetInteger(5);
        if (nPenalty < 1 || pCreature->m_bPlotObject)
        {
            return 1;
        }
        if (nRace != (unsigned char)g_pRules->m_nNumRaces || nLawChaos != 0 ||
            nGoodEvil != 0)
        {
            return 0;
        }
        switch (nType)
        {
        case AC_DODGE:
            pCreature->m_pStats->m_nACDodgeNeg += nPenalty;
            break;
        case AC_NATURAL:
            if (nPenalty > pCreature->m_pStats->m_nACNaturalNeg)
            {
                pCreature->m_pStats->m_nACNaturalNeg = nPenalty;
            }
            break;
        case AC_ARMOUR_BONUS:
            if (nPenalty > pCreature->m_pStats->m_nACArmorNeg)
            {
                pCreature->m_pStats->m_nACArmorNeg = nPenalty;
            }
            break;
        case AC_SHIELD_BONUS:
            if (nPenalty > pCreature->m_pStats->m_nACShieldNeg)
            {
                pCreature->m_pStats->m_nACShieldNeg = nPenalty;
            }
            break;
        case AC_DEFLECTION:
            if (nPenalty > pCreature->m_pStats->m_nACDeflectionNeg)
            {
                pCreature->m_pStats->m_nACDeflectionNeg = nPenalty;
            }
            break;
        }
    }
    return 0;
}
// PC 0x0052CA70 GOG 0x0052E7D0 Xbox 0x00210A10
int CSWSEffectListHandler::OnApplyAttackIncrease(CSWSObject* pObject,
                                                 CGameEffect* pEffect,
                                                 BOOL bLoadingModule)
{
    if (pObject->AsSWSCreature() != NULL && pEffect != NULL)
    {
        if (pEffect->GetInteger(0) < 1)
        {
            return 1;
        }
        pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
    }
    return 0;
}
// PC 0x0052CAC0 GOG 0x0052E820 Xbox 0x00210A60
int CSWSEffectListHandler::OnApplyAttackDecrease(CSWSObject* pObject,
                                                 CGameEffect* pEffect,
                                                 BOOL bLoadingModule)
{
    CSWSCreature* pCreator;
    CSWSCreatureStats* pStats;
    OBJECT_ID oidCreator;

    if (pObject->AsSWSCreature() != NULL && pEffect != NULL)
    {
        if (pEffect->GetInteger(0) < 1)
        {
            return 1;
        }
        if (pObject->m_bPlotObject)
        {
            return 1;
        }
        oidCreator = pEffect->m_oidCreator;
        pCreator = g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
            oidCreator);
        pStats = pObject->AsSWSCreature()->m_pStats;
        if (pStats->GetEffectImmunity(IMMUNITY_TYPE_ATTACK_DECREASE, pCreator))
        {
            return 1;
        }
        pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
    }
    return 0;
}
// PC 0x0052CB50 GOG 0x0052E8B0 Xbox 0x00210AF0
int CSWSEffectListHandler::OnApplyDamageIncrease(CSWSObject* pObject,
                                                 CGameEffect* pEffect,
                                                 BOOL bLoadingModule)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
    }
    return 0;
}
// PC 0x0052CB80 GOG 0x0052E910 Xbox 0x00210B20
int CSWSEffectListHandler::OnApplyDamageDecrease(CSWSObject* pObject,
                                                 CGameEffect* pEffect,
                                                 BOOL bLoadingModule)
{
    CSWSCreature* pCreator;
    CSWSCreatureStats* pStats;
    OBJECT_ID oidCreator;

    if (pObject->AsSWSCreature() != NULL)
    {
        oidCreator = pEffect->m_oidCreator;
        pCreator = g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
            oidCreator);
        pStats = pObject->AsSWSCreature()->m_pStats;
        if (pStats->GetEffectImmunity(IMMUNITY_TYPE_DAMAGE_DECREASE, pCreator))
        {
            return 1;
        }
        pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
    }
    return 0;
}
// PC 0x0052CBF0 GOG 0x0052E8E0 Xbox 0x002105C0
int CSWSEffectListHandler::OnRemoveSavingThrowIncrease(CSWSObject* pObject,
                                                       CGameEffect* pEffect)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
    }
    return 1;
}
// PC 0x0052CBF0 GOG 0x0052E8E0 Xbox 0x002105C0
int CSWSEffectListHandler::OnRemoveSavingThrowDecrease(CSWSObject* pObject,
                                                       CGameEffect* pEffect)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
    }
    return 1;
}
// PC 0x0052CBF0 GOG 0x0052E8E0 Xbox 0x002105C0
int CSWSEffectListHandler::OnRemoveAttackIncrease(CSWSObject* pObject,
                                                  CGameEffect* pEffect)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
    }
    return 1;
}
// PC 0x0052CBF0 GOG 0x0052E8E0 Xbox 0x002105C0
int CSWSEffectListHandler::OnRemoveAttackDecrease(CSWSObject* pObject,
                                                  CGameEffect* pEffect)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
    }
    return 1;
}
// PC 0x0052CBF0 GOG 0x0052E8E0 Xbox 0x002105C0
int CSWSEffectListHandler::OnRemoveDamageIncrease(CSWSObject* pObject,
                                                  CGameEffect* pEffect)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
    }
    return 1;
}
// PC 0x0052CBF0 GOG 0x0052E8E0 Xbox 0x002105C0
int CSWSEffectListHandler::OnRemoveDamageDecrease(CSWSObject* pObject,
                                                  CGameEffect* pEffect)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
    }
    return 1;
}
// PC 0x0052CC20 GOG 0x0052E980 Xbox 0x00210B90
int CSWSEffectListHandler::OnApplyTemporaryHitpoints(CSWSObject* pObject,
                                                     CGameEffect* pEffect,
                                                     BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    short nTemporaryHitPoints;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pEffect != NULL)
        {
            nTemporaryHitPoints = pCreature->m_nTemporaryHitPoints;
            pCreature->m_nTemporaryHitPoints =
                nTemporaryHitPoints + pEffect->GetInteger(0);
        }
    }
    return 0;
}
// PC 0x0052CC70 GOG 0x0052E9D0 Xbox 0x00210BE0
int CSWSEffectListHandler::OnRemoveTemporaryHitpoints(CSWSObject* pObject,
                                                      CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    BOOL bWasPCDying;
    BOOL bWasDead;
    BOOL bWasDeadTemp;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        bWasPCDying = pCreature->GetIsPCDying();
        bWasDead = pCreature->GetDead();
        bWasDeadTemp = pCreature->GetDeadTemp();
        if (pEffect != NULL)
        {
            short nTemporaryHitPoints;
            pCreature->m_nTemporaryHitPoints = max(
                (nTemporaryHitPoints = pCreature->m_nTemporaryHitPoints) -
                    pEffect->GetInteger(0), 0);
        }
        if (!bWasPCDying && pCreature->GetIsPCDying() == TRUE)
        {
            pCreature->RecomputeAmbientAnimationState();
            pCreature->m_bCommandable = FALSE;
            OBJECT_ID oidModule =
                g_pAppManager->GetServerExoApp()->GetModule()->GetId();
            CScriptEvent* pEvent = new CScriptEvent;
            pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PLAYER_DYING;
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, pCreature->GetId(), oidModule,
                CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            pCreature->AutoCloseGUIPanels(FALSE);
        }
        else if ((!bWasDead && pCreature->GetDead() == TRUE) ||
                 (!bWasDeadTemp && pCreature->GetDeadTemp() == 1))
        {
            CGameEffect* pDeathEffect = new CGameEffect(1);
            pDeathEffect->m_nType = EFFECT_DEATH;
            pDeathEffect->m_nSubType =
                (pDeathEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                CGameEffect::DURATION_TYPE_INSTANTANEOUS;
            pDeathEffect->SetCreator(OBJECT_INVALID);
            CExoString sBLOODCOLR;
            {
                CExoString sColumn("BLOODCOLR");
                CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                C2DA* pAppearance = p2DArrays->m_pAppearance;
                pAppearance->GetCExoStringEntry(
                    pCreature->m_cAppearanceInfo.m_nAppearance, sColumn, &sBLOODCOLR);
            }
            CGameEffect* pBloodEffect = new CGameEffect(1);
            pBloodEffect->m_nType = EFFECT_VISUALEFFECT;
            pBloodEffect->m_nSubType = CGameEffect::DURATION_TYPE_INSTANTANEOUS |
                (pBloodEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
            if (sBLOODCOLR == "R")
            {
                pBloodEffect->SetInteger(0, VFX_BLOOD_RED);
            }
            else if (sBLOODCOLR == "G")
            {
                pBloodEffect->SetInteger(0, VFX_BLOOD_GREEN);
            }
            else if (sBLOODCOLR == "Y")
            {
                pBloodEffect->SetInteger(0, VFX_BLOOD_YELLOW);
            }
            pCreature->ApplyEffect(pBloodEffect, FALSE, FALSE);
            pDeathEffect->SetInteger(1, 1);
            pCreature->ApplyEffect(pDeathEffect, FALSE, FALSE);
        }
    }
    return 1;
}
// PC 0x0052CF10 GOG 0x0052EC70 Xbox 0x00210E20
int CSWSEffectListHandler::OnApplyDamageImmunityIncrease(CSWSObject* pObject,
                                                         CGameEffect* pEffect,
                                                         BOOL bLoadingModule)
{
    int nDamageType;
    int nPercent;

    if (pEffect != NULL)
    {
        nDamageType = pEffect->GetInteger(0);
        nPercent = pEffect->GetInteger(1);
        if (nPercent < 0)
        {
            return 1;
        }
        nPercent += (char)pObject->GetDamageImmunityByFlags(nDamageType);
        pObject->SetDamageImmunity(nDamageType, nPercent);
    }
    return 0;
}
// PC 0x0052CF70 GOG 0x0052ECD0 Xbox 0x00210E80
int CSWSEffectListHandler::OnApplyDamageImmunityDecrease(CSWSObject* pObject,
                                                         CGameEffect* pEffect,
                                                         BOOL bLoadingModule)
{
    int nDamageType;
    int nPercent;
    CSWSCreature* pCreator;
    CSWSCreatureStats* pStats;
    OBJECT_ID oidCreator;
    int nValue;

    if (pEffect != NULL)
    {
        nDamageType = pEffect->GetInteger(0);
        nPercent = pEffect->GetInteger(1);
        if (nPercent < 0)
        {
            return 1;
        }
        if (pObject->m_bPlotObject)
        {
            return 1;
        }
        if (pObject->AsSWSCreature() != NULL)
        {
            oidCreator = pEffect->m_oidCreator;
            pCreator =
                g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
                    oidCreator);
            pStats = pObject->AsSWSCreature()->m_pStats;
            if (pStats->GetEffectImmunity(IMMUNITY_TYPE_DAMAGE_IMMUNITY_DECREASE, pCreator))
            {
                return 1;
            }
        }
        char nImmunity = pObject->GetDamageImmunityByFlags(nDamageType);
        nValue = nImmunity - nPercent;
        pObject->SetDamageImmunity(nDamageType, nValue);
    }
    return 0;
}
// PC 0x0052D010 GOG 0x0052ED70 Xbox 0x00210F20
int CSWSEffectListHandler::OnApplyEntangled(CSWSObject* pObject,
                                          CGameEffect* pEffect,
                                          BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSCreature* pCreator;
    CSWSCreatureStats* pStats;
    BOOL bImmune;
    BOOL bPlot;
    CSWCCMessageData* pMessageData;
    CSWCCMessageData* pCreatorMessageData;
    CGameEffect* pAttackEffect;
    CGameEffect* pAbilityEffect;
    CGameEffect* pMovementEffect;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        pCreator = g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
            pEffect->m_oidCreator);
        pStats = pCreature->m_pStats;
        bImmune = pStats->GetEffectImmunity(
            CSWSCreatureStats::IMMUNITY_TYPE_ENTANGLE, pCreator);
        if (bImmune)
        {
            pMessageData = new CSWCCMessageData;
            pMessageData->SetObjectID(0, pObject->GetId());
            if (pCreator != NULL)
            {
                pCreatorMessageData = new CSWCCMessageData;
                pMessageData->CopyTo(pCreatorMessageData);
                pCreator->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_ENTANGLE_IMMUNITY, pCreatorMessageData);
            }
            pObject->AsSWSCreature()->SendFeedbackMessage(
                CSWSCreature::FEEDBACK_ENTANGLE_IMMUNITY, pMessageData);
            return 1;
        }
        bPlot = pCreature->m_bPlotObject;
        if (bPlot)
        {
            return 1;
        }
        pCreature->ClearAllActions(TRUE);
        pAttackEffect = new CGameEffect(pEffect);
        pAbilityEffect = new CGameEffect(pEffect);
        pMovementEffect = new CGameEffect(pEffect);
        pAttackEffect->m_nType = EFFECT_ATTACK_DECREASE;
        pAttackEffect->SetInteger(0, ENTANGLE_ATTACK_PENALTY);
        pAttackEffect->SetInteger(1, 0);
        pAttackEffect->SetInteger(2, (unsigned char)g_pRules->m_nNumRaces);
        pCreature->ApplyEffect(pAttackEffect, bLoadingModule, FALSE);
        pAbilityEffect->m_nType = EFFECT_ABILITY_DECREASE;
        pAbilityEffect->SetInteger(0, CSWRules::ABILITY_DEXTERITY);
        pAbilityEffect->SetInteger(1, ENTANGLE_DEXTERITY_PENALTY);
        pCreature->ApplyEffect(pAbilityEffect, bLoadingModule, FALSE);
        pMovementEffect->m_nType = EFFECT_SET_AI_STATE;
        pMovementEffect->SetInteger(0, ENTANGLE_MOVEMENT_DECREASE);
        pCreature->ApplyEffect(pMovementEffect, bLoadingModule, FALSE);
    }
    return 0;
}
// PC 0x0052D260 GOG 0x0052EFC0 Xbox 0x002110F0
int CSWSEffectListHandler::OnRemoveEntangled(CSWSObject* pObject,
                                             CGameEffect* pEffect)
{
    CSWSCreature* pCreature;

    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pCreature->m_nAreaWaitState == 0)
        {
            pCreature->ClearVisibleList();
            pCreature->UpdateVisibleList(0);
        }
    }
    return 1;
}
// PC 0x0052D2A0 GOG 0x0052F000 Xbox 0x00211130
int CSWSEffectListHandler::OnApplyKnockdown(CSWSObject* pObject,
                                           CGameEffect* pEffect,
                                           BOOL bLoadingModule)
{
    OBJECT_ID oidCreator = pEffect->m_oidCreator;
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        CSWSCreature* pCreator = g_pAppManager->GetServerExoApp()
            ->GetCreatureByGameObjectID(oidCreator);
        CSWSCreatureStats* pStats = pObject->AsSWSCreature()->m_pStats;
        if (pStats->GetEffectImmunity(
                CSWSCreatureStats::IMMUNITY_TYPE_KNOCKDOWN, pCreator))
        {
            CSWCCMessageData* pMessageData = new CSWCCMessageData;
            pMessageData->SetObjectID(0, pObject->GetId());
            if (pCreator != NULL)
            {
                CSWCCMessageData* pCreatorMessageData = new CSWCCMessageData;
                pMessageData->CopyTo(pCreatorMessageData);
                pCreator->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_KNOCKDOWN_IMMUNITY,
                    pCreatorMessageData);
            }
            pObject->AsSWSCreature()->SendFeedbackMessage(
                CSWSCreature::FEEDBACK_KNOCKDOWN_IMMUNITY, pMessageData);
            return 1;
        }
        if (pCreature->m_bPlotObject)
        {
            return 1;
        }
        unsigned char nDebilitated = pCreature->m_bDebilitated;
        if (nDebilitated == STATE_KNOCKDOWN)
        {
            return 1;
        }
        if (!pCreature->GetDead() && pCreature->GetDeadTemp() == 0)
        {
            pCreature->m_pcCombatRound->SetRoundPaused(TRUE, oidCreator);
            pCreature->m_pcCombatRound->SetPauseTimer(0, TRUE);
            CGameEffect* pAIStateEffect = new CGameEffect(pEffect);
            pAIStateEffect->m_fDuration = pEffect->GetDuration() + 1.5f;
            pAIStateEffect->m_nType = EFFECT_SET_AI_STATE;
            pAIStateEffect->SetInteger(0, KNOCKDOWN_AI_STATE_MASK);
            pObject->ApplyEffect(pAIStateEffect, bLoadingModule, FALSE);
            pObject->m_bCommandable = FALSE;
            CGameObject* pCreatorObject;
            if (g_pAppManager->GetServerExoApp()->GetObjectArray()
                    ->GetGameObject(oidCreator, &pCreatorObject) ==
                CGameObjectArray::SUCCESS)
            {
                CSWSCreature* pCreatorCreature = pCreatorObject->AsSWSCreature();
                Vector vDirection;
                vDirection = normalize(
                    pCreatorCreature->m_vPosition - pCreature->m_vPosition);
                if (vDirection * normalize(pCreature->m_vOrientation) >= 0.707)
                {
                    pCreature->SetAnimation(ANIMATION_KNOCKDOWN_FRONT);
                }
                else
                {
                    pCreature->SetAnimation(ANIMATION_KNOCKDOWN_BACK);
                }
            }
            else
            {
                pCreature->SetAnimation(ANIMATION_KNOCKDOWN_FRONT);
            }
            CGameEffect* pStateEffect = new CGameEffect(pEffect);
            pStateEffect->m_nType = EFFECT_SETSTATE;
            pStateEffect->m_nSubType = CGameEffect::DURATION_TYPE_TEMPORARY |
                (pStateEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
            pStateEffect->SetInteger(0, STATE_KNOCKDOWN);
            pCreature->ApplyEffect(pStateEffect, FALSE, FALSE);
        }
    }
    return 0;
}
// PC 0x0052D5A0 GOG 0x0052F300 Xbox 0x00211400
int CSWSEffectListHandler::OnRemoveKnockdown(CSWSObject* pObject,
                                            CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CSWSCombatRound* pCombatRound;

    pCreature = pObject->AsSWSCreature();
    if (pCreature == NULL || pEffect == NULL)
    {
        return 1;
    }

    pCombatRound = pCreature->m_pcCombatRound;
    if (pCombatRound->m_bRoundPaused)
    {
        pCombatRound->SetRoundPaused(FALSE, OBJECT_INVALID);
        pCreature->m_pcCombatRound->SetPauseTimer(0, FALSE);
    }

    if (!(pCreature->GetDead() ||
          pCreature->GetIsPCDying() ||
          pCreature->GetDeadTemp() != 0))
    {
        pCreature->SetAnimation(CSWSObject::ANIMATION_COMBAT_READY);
        pObject->m_bCommandable = TRUE;
        return 1;
    }
    return 1;
}
// PC 0x0052D630 GOG 0x0052F390 Xbox 0x00211490
int CSWSEffectListHandler::OnApplyDisarm(CSWSObject* pObject,
                                       CGameEffect* pEffect,
                                       BOOL bLoadingModule)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        Vector vPosition;
        Vector vSafePosition;
        if (pCreature->m_nDisarmable != 0)
        {
            OBJECT_ID oidCreator = pEffect->m_oidCreator;
            CSWSCreature* pCreator = g_pAppManager->GetServerExoApp()
                ->GetCreatureByGameObjectID(oidCreator);
            CSWSItem* pItem;
            if (pEffect->GetInteger(0) == 1 && pCreator != NULL &&
                pCreator->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND) == NULL &&
                (pItem = pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND)) != NULL)
            {
                pCreature->RemoveItem(pItem, FALSE, TRUE, NULL);
                if (pItem->m_bDropable)
                {
                    if (!pCreator->GetItemRepository(TRUE)->AddItem(&pItem, TRUE, FALSE, TRUE))
                    {
                        if (pItem != NULL)
                        {
                            vSafePosition = pCreator->m_vPosition;
                            vSafePosition.m_fZ += 0.1f;
                            pItem->AddToArea(pCreature->GetArea(), vSafePosition.m_fX,
                                vSafePosition.m_fY, vSafePosition.m_fZ, TRUE);
                        }
                    }
                    if (pItem != NULL)
                    {
                        pItem->SetPossessor(pCreator->GetId(), TRUE, TRUE, OBJECT_INVALID);
                    }
                    return 1;
                }
                else if (pItem->m_bDestroyable == TRUE)
                {
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()
                        ->AddEventDeltaTime(0, 0, pCreator->GetId(), pItem->GetId(),
                            CServerAIMaster::EVENT_DESTROY_OBJECT, NULL);
                }
            }
            else
            {
                pItem = pCreature->m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
                if (pItem != NULL)
                {
                    pCreature->RemoveItem(pItem, FALSE, TRUE, NULL);
                    if (pItem->m_bDropable)
                    {
                        vPosition = pCreature->m_vPosition;
                        if (rand() % 2)
                            vPosition.m_fX += (rand() % 25) / 10.0f;
                        else
                            vPosition.m_fX -= (rand() % 25) / 10.0f;
                        if (rand() % 2)
                            vPosition.m_fY += (rand() % 25) / 10.0f;
                        else
                            vPosition.m_fY -= (rand() % 25) / 10.0f;
                        pItem->SetPossessor(OBJECT_INVALID, TRUE, TRUE, OBJECT_INVALID);
                        pCreature->GetArea()->ComputeSafeLocation(vPosition, 20.0f,
                            pCreature->GetPathfindInformation(), TRUE, &vSafePosition);
                        vSafePosition.m_fZ = pCreature->GetArea()
                            ->ComputeHeight(vSafePosition, FALSE, NULL) + 0.2f;
                        pItem->AddToArea(pCreature->GetArea(), vSafePosition.m_fX,
                            vSafePosition.m_fY, vSafePosition.m_fZ, TRUE);
                    }
                    else if (pItem->m_bDestroyable == TRUE)
                    {
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()
                            ->AddEventDeltaTime(0, 0, pCreator->GetId(), pItem->GetId(),
                                CServerAIMaster::EVENT_DESTROY_OBJECT, NULL);
                    }
                }
            }
        }
    }
    return 1;
}
// PC 0x0052D9A0 GOG 0x0052F700 Xbox 0x00211810
int CSWSEffectListHandler::OnApplySetAIState(CSWSObject* pObject,
                                             CGameEffect* pEffect,
                                             BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    short nAIStateFlags;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pEffect != NULL)
        {
            nAIStateFlags = pCreature->m_nAIState;
            pCreature->m_nAIState = nAIStateFlags & pEffect->GetInteger(0);
        }
    }
    return 0;
}
// PC 0x0052D9E0 GOG 0x0052F740 Xbox 0x00211850
int CSWSEffectListHandler::OnApplyDeaf(CSWSObject* pObject,
                                      CGameEffect* pEffect,
                                      BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSCreature* pCreator;
    CSWCCMessageData* pMessageData;
    CSWCCMessageData* pCreatorMessageData;
    CGameEffect* pAIStateEffect;
    CGameEffect* pSpellFailureEffect;
    BOOL bPlot;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        OBJECT_ID oidCreator = pEffect->m_oidCreator;
        pCreator = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
            oidCreator);
        CSWSCreatureStats* pStats = pCreature->m_pStats;
        BOOL bImmune = pStats->GetEffectImmunity(
            CSWSCreatureStats::IMMUNITY_TYPE_DEAFNESS, pCreator);
        if (bImmune)
        {
            pMessageData = new CSWCCMessageData;
            pMessageData->SetObjectID(0, pObject->GetId());
            if (pCreator != NULL)
            {
                pCreatorMessageData = new CSWCCMessageData;
                pMessageData->CopyTo(pCreatorMessageData);
                pCreator->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_DEAFNESS_IMMUNITY, pCreatorMessageData);
            }
            pObject->AsSWSCreature()->SendFeedbackMessage(
                CSWSCreature::FEEDBACK_DEAFNESS_IMMUNITY, pMessageData);
            return 1;
        }
        bPlot = pCreature->m_bPlotObject;
        if (bPlot)
        {
            return 1;
        }
        pAIStateEffect = new CGameEffect(pEffect);
        pSpellFailureEffect = new CGameEffect(pEffect);
        pAIStateEffect->m_nType = EFFECT_SET_AI_STATE;
        pAIStateEffect->SetInteger(0, DEAF_AI_STATE_MASK);
        pCreature->ApplyEffect(pAIStateEffect, bLoadingModule, FALSE);
        pSpellFailureEffect->m_nType = EFFECT_ARCANE_SPELL_FAILURE;
        pSpellFailureEffect->SetInteger(0, DEAF_ARCANE_SPELL_FAILURE);
        pCreature->ApplyEffect(pSpellFailureEffect, bLoadingModule, FALSE);
    }
    return 0;
}
// PC 0x0052DBB0 GOG 0x0052F910 Xbox 0x002119B0
int CSWSEffectListHandler::OnApplyEnemyAttackBonus(CSWSObject* pObject,
                                                   CGameEffect* pEffect,
                                                   BOOL bLoadingModule)
{
    CSWSCreatureStats* pStats;
    char nEnemyAttackBonus;

    if (pObject->AsSWSCreature() != NULL)
    {
        if (pObject->AsSWSCreature()->m_bPlotObject)
        {
            return 1;
        }
        pStats = pObject->AsSWSCreature()->m_pStats;
        if (pEffect != NULL)
        {
            nEnemyAttackBonus = pStats->m_nEnemyAttackBonus;
            pStats->m_nEnemyAttackBonus =
                nEnemyAttackBonus + pEffect->GetInteger(0);
        }
    }
    return 0;
}
// PC 0x0052DC10 GOG 0x0052F970 Xbox 0x00211A10
int CSWSEffectListHandler::OnApplyArcaneSpellFailure(CSWSObject* pObject,
                                                     CGameEffect* pEffect,
                                                     BOOL bLoadingModule)
{
    CSWSCreatureStats* pStats;
    unsigned char nFailure;

    if (pObject->AsSWSCreature() != NULL)
    {
        pStats = pObject->AsSWSCreature()->m_pStats;
        if (pEffect != NULL)
        {
            if (pObject->AsSWSCreature() != NULL)
            {
                pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
            }
            nFailure = pStats->m_nArcaneSpellFailure;
            pStats->SetArcaneSpellFailure(nFailure + pEffect->GetInteger(0));
        }
    }
    return 0;
}
// PC 0x0052DC80 GOG 0x0052F9E0 Xbox 0x00211A90
int CSWSEffectListHandler::OnApplySetStateInternal(CSWSObject* pObject,
                                                 CGameEffect* pEffect,
                                                 BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CGameEffect* pAIStateEffect;
    CGameEffect* pVisualEffect;
    CGameEffect* pSaveEffect;
    int nState;
    BOOL bActionsCleared;
    unsigned long nExpiryDay;
    unsigned long nExpiryTime;

    pCreature = pObject->AsSWSCreature();
    bActionsCleared = FALSE;
    if (pCreature != NULL && pEffect != NULL)
    {
        nState = pEffect->GetInteger(0);
        pCreature->m_nLastHeartbeatScriptCalendarDay = 0;
        pCreature->m_nLastHeartbeatScriptTimeOfDay = 1;
        bActionsCleared = FALSE;
        if (nState != STATE_FORCE_PUSH)
        {
            pCreature->m_bCommandable = TRUE;
            pCreature->ClearAllActions(TRUE);
            pCreature->m_pcCombatRound->RemoveAllActions();
            pCreature->m_bCommandable = FALSE;
            bActionsCleared = TRUE;
        }
        switch (nState)
        {
        case STATE_STUN:
        case STATE_MIND_TRICK_18:
        case STATE_MIND_TRICK_19:
            pAIStateEffect = new CGameEffect(pEffect);
            pAIStateEffect->m_nType = EFFECT_SET_AI_STATE;
            pAIStateEffect->SetInteger(0, SETSTATE_AI_NO_MOVEMENT);
            pEffect->GetExpiryTime(&nExpiryDay, &nExpiryTime);
            pAIStateEffect->SetExpiryTime(nExpiryDay, nExpiryTime);
            pCreature->ApplyEffect(pAIStateEffect, bLoadingModule, FALSE);
            pVisualEffect = new CGameEffect(pEffect);
            pVisualEffect->m_nType = EFFECT_VISUALEFFECT;
            pVisualEffect->SetInteger(0, VFX_STUN);
            pVisualEffect->SetExpiryTime(nExpiryDay, nExpiryTime);
            pCreature->ApplyEffect(pVisualEffect, bLoadingModule, FALSE);
            pCreature->RecomputeAmbientAnimationState();
            break;
        case STATE_CHOKE:
            pAIStateEffect = new CGameEffect(pEffect);
            pAIStateEffect->m_nType = EFFECT_SET_AI_STATE;
            pAIStateEffect->SetInteger(0, SETSTATE_AI_NO_MOVEMENT);
            pCreature->ApplyEffect(pAIStateEffect, bLoadingModule, FALSE);
            pCreature->RecomputeAmbientAnimationState();
            break;
        case STATE_FORCE_PUSH:
            pAIStateEffect = new CGameEffect(pEffect);
            pAIStateEffect->m_nType = EFFECT_SET_AI_STATE;
            pAIStateEffect->SetInteger(0, SETSTATE_AI_NO_MOVEMENT);
            pCreature->ApplyEffect(pAIStateEffect, bLoadingModule, FALSE);
            pCreature->RecomputeAmbientAnimationState();
            break;
        case STATE_FEAR:
            pSaveEffect = new CGameEffect(pEffect);
            pSaveEffect->m_nType = EFFECT_SAVING_THROW_DECREASE;
            pSaveEffect->SetInteger(0, SETSTATE_SAVING_THROW_PENALTY);
            pSaveEffect->SetInteger(1, 0);
            pSaveEffect->SetInteger(3, (unsigned char)g_pRules->m_nNumRaces);
            pCreature->ApplyEffect(pSaveEffect, bLoadingModule, FALSE);
            break;
        case STATE_DROID_STUN:
            pVisualEffect = new CGameEffect(pEffect);
            pVisualEffect->m_nType = EFFECT_VISUALEFFECT;
            pVisualEffect->SetInteger(0, VFX_DROID_STUN);
            pCreature->ApplyEffect(pVisualEffect, bLoadingModule, FALSE);
            pSaveEffect = new CGameEffect(pEffect);
            pSaveEffect->m_nType = EFFECT_SAVING_THROW_DECREASE;
            pSaveEffect->SetInteger(0, SETSTATE_SAVING_THROW_PENALTY);
            pSaveEffect->SetInteger(1, 0);
            pSaveEffect->SetInteger(3, (unsigned char)g_pRules->m_nNumRaces);
            pCreature->ApplyEffect(pSaveEffect, bLoadingModule, FALSE);
            pAIStateEffect = new CGameEffect(pEffect);
            pAIStateEffect->m_nType = EFFECT_SET_AI_STATE;
            pAIStateEffect->SetInteger(0, SETSTATE_AI_NO_MOVEMENT);
            pCreature->ApplyEffect(pAIStateEffect, bLoadingModule, FALSE);
            pCreature->RecomputeAmbientAnimationState();
            break;
        case STATE_HOLD:
            pAIStateEffect = new CGameEffect(pEffect);
            pAIStateEffect->m_nType = EFFECT_SET_AI_STATE;
            pAIStateEffect->SetInteger(0, SETSTATE_AI_HOLD);
            pCreature->ApplyEffect(pAIStateEffect, bLoadingModule, FALSE);
            pCreature->RecomputeAmbientAnimationState();
            break;
        case STATE_SLEEP:
            pAIStateEffect = new CGameEffect(pEffect);
            pAIStateEffect->m_nType = EFFECT_SET_AI_STATE;
            pAIStateEffect->SetInteger(0, SETSTATE_AI_SLEEP);
            pCreature->ApplyEffect(pAIStateEffect, bLoadingModule, FALSE);
            pCreature->RecomputeAmbientAnimationState();
            break;
        case STATE_WHIRLWIND:
            pAIStateEffect = new CGameEffect(pEffect);
            pAIStateEffect->m_nType = EFFECT_SET_AI_STATE;
            pAIStateEffect->SetInteger(0, SETSTATE_AI_NO_MOVEMENT);
            pCreature->ApplyEffect(pAIStateEffect, bLoadingModule, FALSE);
            pCreature->RecomputeAmbientAnimationState();
            break;
        case STATE_HORRIFIED:
            pAIStateEffect = new CGameEffect(pEffect);
            pAIStateEffect->m_nType = EFFECT_SET_AI_STATE;
            pAIStateEffect->SetInteger(0, SETSTATE_AI_NO_MOVEMENT);
            pCreature->ApplyEffect(pAIStateEffect, bLoadingModule, FALSE);
            pCreature->RecomputeAmbientAnimationState();
            break;
        case STATE_KNOCKDOWN:
        case STATE_VARIANT_15:
        case STATE_VARIANT_17:
            pAIStateEffect = new CGameEffect(pEffect);
            pAIStateEffect->m_nType = EFFECT_SET_AI_STATE;
            pAIStateEffect->SetInteger(0, SETSTATE_AI_NO_MOVEMENT);
            pCreature->ApplyEffect(pAIStateEffect, bLoadingModule, FALSE);
            pCreature->RecomputeAmbientAnimationState();
            break;
        }
    }
    CSWSCreature* pCreator = g_pAppManager->m_pServerExoApp
        ->GetCreatureByGameObjectID(pEffect->GetCreator());
    if (!bActionsCleared && pCreator != NULL)
    {
        CSWSCombatAttackData* pAttack = pCreator->m_pcCombatRound->GetAttack(
            pCreator->m_pcCombatRound->m_nCurrentAttack);
        if (pAttack != NULL)
        {
            pAttack->m_EffectBreakdown.m_nState = (unsigned char)nState;
            pAttack->m_EffectBreakdown.m_bEffectApplied = TRUE;
            pCreator->SetAttackSummaryFeedbackEffectData(nState, pCreature->GetId());
        }
    }
    return 0;
}
int CSWSEffectListHandler::OnRemoveSetStateInternal(CSWSObject* pObject,  // PC 0x0052E1F0 GOG 0x0052FF50 Xbox 0x00211F20
                                                    CGameEffect* pEffect)
{
    CSWSCreature* pCreature;

    pCreature = pObject->AsSWSCreature();
    if (pEffect != NULL && pCreature != NULL)
    {
        switch (pEffect->GetInteger(0))
        {
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
            g_pVirtualMachine->RunScript(&pCreature->m_sScripts[CSWSCreature::SCRIPT_END_ROUND],
                                         pCreature->m_nId, 1);
        case 12:
        case 13:
            pCreature->RecomputeAmbientAnimationState();
            break;
        }
        if (pCreature->m_nAreaWaitState == 0)
        {
            pCreature->ClearVisibleList();
            pCreature->UpdateVisibleList(0);
        }
    }
    return 1;
}
// PC 0x0052E290 GOG 0x0052FFF0 Xbox 0x00211FC0
int CSWSEffectListHandler::OnApplyMovementSpeedIncrease(CSWSObject* pObject,
                                                        CGameEffect* pEffect,
                                                        BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    float fFactor;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pEffect->GetInteger(0) < 100)
        {
            pEffect->SetInteger(0, pEffect->GetInteger(0) + 100);
        }
        fFactor = pEffect->GetInteger(0) * 0.01f;
        pCreature->SetMovementRateFactor(pCreature->GetMovementRateFactor(FALSE) *
                                         fFactor);
    }
    return 0;
}
// PC 0x0052E310 GOG 0x00530070 Xbox 0x00212040
int CSWSEffectListHandler::OnApplyMovementSpeedDecrease(CSWSObject* pObject,
                                                        CGameEffect* pEffect,
                                                        BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSCreature* pCreator;
    float fFactor;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        pCreator = g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
            pEffect->m_oidCreator);
        if (pCreature->m_pStats->GetEffectImmunity(IMMUNITY_TYPE_MOVEMENT_SPEED_DECREASE, pCreator) ||
            pEffect->GetInteger(0) >= 100 || pCreature->m_bPlotObject)
        {
            return 1;
        }
        fFactor = 1.0f - pEffect->GetInteger(0) * 0.01f;
        pCreature->SetMovementRateFactor(pCreature->GetMovementRateFactor(FALSE) *
                                         fFactor);
    }
    return 0;
}
// PC 0x0052E3C0 GOG 0x00530120 Xbox 0x002120F0
int CSWSEffectListHandler::OnApplyVisualEffect(CSWSObject* pObject,
                                               CGameEffect* pEffect,
                                               BOOL bLoadingModule)
{
    if (pObject == NULL || pEffect == NULL)
    {
        return 1;
    }

    BOOL bFireAndForget = FALSE;
    Vector vTargetPosition;
    OBJECT_ID oidTarget = pObject->GetId();
    OBJECT_ID oidCreator;
    if (pEffect->GetObjectID(0) != OBJECT_INVALID)
    {
        oidCreator = pEffect->GetObjectID(0);
    }
    else
    {
        oidCreator = pEffect->GetCreator();
    }
    OBJECT_ID oidBeamTarget = pEffect->GetObjectID(1);
    int nVisualEffect = pEffect->GetInteger(0);
    unsigned char nBeamType = (unsigned char)pEffect->GetInteger(1);
    unsigned char nBeamMode = VISUAL_EFFECT_TARGET_BODY;
    BOOL bMiss = pEffect->GetInteger(2);
    float fDuration = pEffect->GetDuration();
    if (bMiss == TRUE)
    {
        oidTarget = OBJECT_INVALID;
        vTargetPosition = pObject->CalculateSpellRangedMissTarget(
            pEffect->GetCreator(), pObject->GetId());
        nBeamMode = VISUAL_EFFECT_TARGET_GROUND;
        if (pObject->m_vPosition.m_fZ + 1.0f == vTargetPosition.m_fZ)
        {
            nBeamMode = VISUAL_EFFECT_TARGET_BODY;
        }
    }

    C2DA* pVisualEffects = g_pRules->Get2DArrays()->m_pVisualEffect;
    CExoString sType;
    CExoString sVisualEffect(nVisualEffect);
    if (pVisualEffects->GetCExoStringEntry(sVisualEffect, "Type_FD", &sType) == TRUE)
    {
        if (sType == "F")
            bFireAndForget = TRUE;
    }
    if ((pEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
            CGameEffect::DURATION_TYPE_INSTANTANEOUS ||
        bMiss == TRUE)
    {
        bFireAndForget = TRUE;
    }
    if (bFireAndForget == TRUE)
    {
        float fCheckDistance = CSWSArea::MAX_OBJECT_VISIBLE_DISTANCE + 2.0f;
        Vector vPosition = pObject->m_vPosition;
        if (pObject == NULL || pObject->GetArea() == NULL)
        {
            return 1;
        }
        CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
        if (CLoopingVisualEffect::GetIsBeam((unsigned short)nVisualEffect) &&
            pServerExoApp->GetGameObject(oidCreator) == NULL)
        {
            return 1;
        }
        OBJECT_ID oidPlayer = g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
        CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidPlayer);
        if (pPlayer == NULL)
        {
            return 1;
        }
        CSWSObject* pPlayerObject = pPlayer->GetGameObject();
        Vector vDistance = pPlayerObject->m_vPosition - vPosition;
        if (vDistance.m_fX * vDistance.m_fX +
            vDistance.m_fY * vDistance.m_fY +
            vDistance.m_fZ * vDistance.m_fZ <=
            fCheckDistance * fCheckDistance)
        {
            CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
            pMessage->SendServerToPlayerGameObjUpdateVisEffect(pPlayer,
                    (unsigned short)nVisualEffect, oidTarget,
                    oidCreator, oidBeamTarget, nBeamType, nBeamMode,
                    vTargetPosition, fDuration);
        }
        return 1;
    }

    pObject->AddLoopingVisualEffect((unsigned short)nVisualEffect,
                                   oidCreator, nBeamType);
    return 0;
}
// PC 0x0052E740 GOG 0x005304A0 Xbox 0x00212440
int CSWSEffectListHandler::OnRemoveVisualEffect(CSWSObject* pObject,
                                                CGameEffect* pEffect)
{
    unsigned short nVisualEffect;

    nVisualEffect = pEffect->GetInteger(0);
    pObject->RemoveLoopingVisualEffect(nVisualEffect);
    return 1;
}
// PC 0x0052E760 GOG 0x005304C0 Xbox 0x00212460
int CSWSEffectListHandler::OnApplyAreaOfEffect(CSWSObject* pObject,
                                               CGameEffect* pEffect,
                                               BOOL bLoadingModule)
{
    CSWSAreaOfEffectObject* pAreaEffect;
    CSWSArea* pArea;
    CSWSObject* pCreatureObject;

    pCreatureObject = (CSWSObject*)pObject->AsSWSCreature();
    if (pCreatureObject == NULL)
    {
        return 1;
    }

    pAreaEffect = new CSWSAreaOfEffectObject(OBJECT_INVALID);
    OBJECT_ID oidCreator = pEffect->m_oidCreator;
    pAreaEffect->SetCreator(oidCreator);
    pAreaEffect->LoadAreaEffect((unsigned char)pEffect->GetInteger(0));
    if (pEffect->GetString(0) != "")
    {
        pAreaEffect->m_asScripts[2] = pEffect->GetString(0);
    }
    if (pEffect->GetString(1) != "")
    {
        pAreaEffect->m_asScripts[0] = pEffect->GetString(1);
    }
    if (pEffect->GetString(2) != "")
    {
        pAreaEffect->m_asScripts[3] = pEffect->GetString(2);
    }
    pAreaEffect->SetEffectSpellId(pEffect->m_nSpellId);
    pArea = pCreatureObject->GetArea();
    pAreaEffect->SetTargetObjID(pCreatureObject->m_nId);
    Vector vPosition = pCreatureObject->m_vPosition;
    pAreaEffect->AddToArea(pArea, vPosition.m_fX,
                         vPosition.m_fY, vPosition.m_fZ, TRUE);
    pEffect->SetObjectID(0, pAreaEffect->m_nId);
    return 0;
}
// PC 0x0052E990 GOG 0x005306F0 Xbox 0x00212610
int CSWSEffectListHandler::OnRemoveAreaOfEffect(CSWSObject* pObject,
                                                CGameEffect* pEffect)
{
    OBJECT_ID oidArea;
    CGameObject* pArea;
    CServerExoApp* pApp;

    if (pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature();
        oidArea = pEffect->GetObjectID(0);
        pApp = g_pAppManager->m_pServerExoApp;
        if (pApp->GetObjectArray()->GetGameObject(oidArea, &pArea) ==
                CGameObjectArray::SUCCESS &&
            pArea != NULL)
        {
            pApp = g_pAppManager->m_pServerExoApp;
            pApp->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, oidArea, oidArea, CServerAIMaster::EVENT_DESTROY_OBJECT,
                NULL);
        }
    }
    return 1;
}
// PC 0x0052EA10 GOG 0x00530770 Xbox 0x00212690
int CSWSEffectListHandler::OnApplyBeam(CSWSObject* pObject,
                                       CGameEffect* pEffect, BOOL bLoadingModule)
{
    CGameEffect* pBeamEffect;

    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE ||
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE ||
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR ||
        pObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
    {
        pBeamEffect = new CGameEffect(pEffect);
        pBeamEffect->m_nType = EFFECT_VISUALEFFECT;
        pBeamEffect->SetObjectID(0, pEffect->GetObjectID(0));
        pBeamEffect->SetInteger(0, pEffect->GetInteger(0));
        pBeamEffect->SetInteger(1, pEffect->GetInteger(1));
        pBeamEffect->SetInteger(2, pEffect->GetInteger(2));
        pObject->ApplyEffect(pBeamEffect, bLoadingModule, FALSE);
    }
    return 0;
}
// PC 0x0052EB10 GOG 0x00530870 Xbox 0x00212750
BOOL CSWSEffectListHandler::OnApplyForceResistanceIncrease(CSWSObject* pObject,
                                                           CGameEffect* pEffect,
                                                           BOOL bLoadingModule)
{
    CSWSCreatureStats* pStats;
    int nResistance;
    char nCurrent;

    if (pObject->AsSWSCreature() != NULL)
    {
        pStats = pObject->AsSWSCreature()->m_pStats;
        nResistance = pEffect->GetInteger(0);
        if (nResistance > 128)
        {
            nResistance = 128;
        }
        else if (nResistance < 0)
        {
            return TRUE;
        }
        if (pObject->AsSWSCreature() != NULL)
        {
            pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
        }
        nCurrent = pStats->GetForceResistance();
        if (nResistance > nCurrent)
        {
            pStats->SetForceResistance(nResistance);
        }
#ifndef _XBOX
        return FALSE;
#endif
    }
    return FALSE;
}
// PC 0x0052EBA0 GOG 0x00530900 Xbox 0x002127E0
BOOL CSWSEffectListHandler::OnApplyForceResistanceDecrease(CSWSObject* pObject,
                                                           CGameEffect* pEffect,
                                                           BOOL bLoadingModule)
{
    CSWSCreatureStats* pStats;
    CSWSCreature* pCreature;
    CSWSCreature* pCreator;
    OBJECT_ID oidCreator;
    int nPenalty;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        pStats = pCreature->m_pStats;
        oidCreator = pEffect->m_oidCreator;
        pCreator =
            g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                oidCreator);
#ifdef _XBOX
        if (pStats->GetEffectImmunity(IMMUNITY_TYPE_FORCE_RESISTANCE_DECREASE, pCreator))
        {
            return TRUE;
        }
        nPenalty = pEffect->GetInteger(0);
        if (nPenalty < 0 || pObject->m_bPlotObject)
        {
            return TRUE;
        }
        if (nPenalty > 128)
        {
            nPenalty = 128;
        }
        if (pObject->AsSWSCreature() != NULL)
        {
            pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
        }
        if (pStats->m_nForceResistancePenalty <= nPenalty)
        {
            pStats->SetForceResistancePenalty(nPenalty);
        }
#else
        if (!pStats->GetEffectImmunity(IMMUNITY_TYPE_FORCE_RESISTANCE_DECREASE, pCreator))
        {
            nPenalty = pEffect->GetInteger(0);
            if (nPenalty >= 0 && !pObject->m_bPlotObject)
            {
                if (nPenalty > 128)
                {
                    nPenalty = 128;
                }
                if (pObject->AsSWSCreature() != NULL)
                {
                    pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
                }
                if (pStats->m_nForceResistancePenalty <= nPenalty)
                {
                    pStats->SetForceResistancePenalty(nPenalty);
                }
                return FALSE;
            }
        }
        return TRUE;
#endif
    }
    return FALSE;
}
// PC 0x0052EC50 GOG 0x005309B0 Xbox 0x00212890
int CSWSEffectListHandler::OnApplyRegenerate(CSWSObject* pObject,
                                             CGameEffect* pEffect,
                                             BOOL bLoadingModule)
{
    CServerExoApp* pApp;
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;

    if (pObject->AsSWSCreature() != NULL)
    {
        pApp = g_pAppManager->m_pServerExoApp;
        pApp->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
        pEffect->SetInteger(2, nCalendarDay);
        pEffect->SetInteger(3, nTimeOfDay);
    }
    return 0;
}

inline unsigned short CGameEffect::GetSubType() { return m_nSubType; }
// PC 0x00532FD0 GOG 0x00534D30 Xbox 0x002164B0
int CSWSEffectListHandler::OnApplyForceShield(CSWSObject* pObject,
                                             CGameEffect* pEffect,
                                             BOOL bLoadingModule)
{
    if (pObject != NULL && pObject->AsSWSCreature() != NULL &&
        pEffect != NULL)
    {
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        unsigned short nAppearance = pCreature->m_cAppearanceInfo.m_nAppearance;
        if (pCreature->GetClientCreature() != NULL &&
            pCreature->GetClientCreature()->GetForceShield())
        {
            CGameEffect* pShieldEffect = NULL;
            int nEffects = pCreature->m_appliedEffects.num;
            for (int i = 0; i < nEffects; i++)
            {
                if (pCreature->m_appliedEffects[i]->GetEffectType() ==
                    EFFECT_FORCESHIELD)
                {
                    pShieldEffect = pCreature->m_appliedEffects[i];
                    break;
                }
                if (pCreature->m_appliedEffects[i]->GetEffectType() >
                    EFFECT_FORCESHIELD)
                    break;
            }
            unsigned __int64 nEffectId = pShieldEffect->m_nID;
            pCreature->RemoveEffectById(nEffectId);
        }

        CExoString sRow(pEffect->GetInteger(0));
#ifdef _XBOX
        CTwoDimArrays* pArraysForForceShields = g_pRules->Get2DArrays();
        EXOXBOXASSERT(pArraysForForceShields->m_pForceShields);
        C2DA* pForceShields = pArraysForForceShields->m_pForceShields;
#else
        C2DA* pForceShields = g_pRules->Get2DArrays()->m_pForceShields;
#endif
        int nShieldAppearance = 0;
        int nVisualEffect = 0;
        CExoString sVisualEffectColumn("VisualEffectDef");
        if (pForceShields->GetINTEntry(sRow, "Appearance_01", &nShieldAppearance) &&
            nAppearance == nShieldAppearance)
            sVisualEffectColumn = "VisualEffect_01";
        else if (pForceShields->GetINTEntry(sRow, "Appearance_02", &nShieldAppearance) &&
                 nAppearance == nShieldAppearance)
            sVisualEffectColumn = "VisualEffect_02";
        else if (pForceShields->GetINTEntry(sRow, "Appearance_03", &nShieldAppearance) &&
                 nAppearance == nShieldAppearance)
            sVisualEffectColumn = "VisualEffect_03";
        else if (pForceShields->GetINTEntry(sRow, "Appearance_04", &nShieldAppearance) &&
                 nAppearance == nShieldAppearance)
            sVisualEffectColumn = "VisualEffect_04";
        pForceShields->GetINTEntry(sRow, sVisualEffectColumn, &nVisualEffect);

        int nDamageFlags = 0;
        int nVulnerFlags = 0;
        int nResistance = 0;
        int nAmount = 0;
        int nPermanent = 0;
        pForceShields->GetINTEntry(sRow, "DamageFlags", &nDamageFlags);
        pForceShields->GetINTEntry(sRow, "VulnerFlags", &nVulnerFlags);
        pForceShields->GetINTEntry(sRow, "Resistance", &nResistance);
        pForceShields->GetINTEntry(sRow, "Amount", &nAmount);
        pForceShields->GetINTEntry(sRow, "Permanent", &nPermanent);

        CGameEffect* pVisualEffect = new CGameEffect(pEffect);
        pVisualEffect->SetCreator(pObject->GetId());
        pVisualEffect->m_nType = EFFECT_VISUALEFFECT;
        pVisualEffect->SetInteger(0, nVisualEffect);
        CGameEffect* pResistanceEffect = new CGameEffect(pEffect);
        pResistanceEffect->SetCreator(pObject->GetId());
        pResistanceEffect->m_nType = EFFECT_DAMAGE_RESISTANCE;
        pResistanceEffect->m_nSubType =
            (pResistanceEffect->m_nSubType & ~CGameEffect::SUBTYPE_MASK) |
            SUBTYPE_MAGICAL;
        pResistanceEffect->SetInteger(0, nDamageFlags);
        pResistanceEffect->SetInteger(1, nResistance);
        pResistanceEffect->SetInteger(2, nAmount);
        pResistanceEffect->SetInteger(3, nVulnerFlags);
        pResistanceEffect->SetInteger(4, 1);
        pObject->ApplyEffect(pVisualEffect, FALSE, FALSE);
        pObject->ApplyEffect(pResistanceEffect, FALSE, FALSE);
    }
    return 0;
}
// PC 0x005334E0 GOG 0x00535240 Xbox 0x00216900
int CSWSEffectListHandler::OnRemoveFury(CSWSObject* pObject,
                                        CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        BOOL bOtherFury = FALSE;
        for (int nEffect = 0; nEffect < pCreature->m_appliedEffects.num;
             nEffect++)
        {
            CGameEffect* pOther = pCreature->m_appliedEffects[nEffect];
            if (pOther->m_nType == EFFECT_FURY && pOther != pEffect)
            {
                bOtherFury = TRUE;
            }
        }
        if (!bOtherFury)
        {
            pCreature->m_pStats->m_nFuryDamageBonus = -1;
            pCreature->m_pStats->m_nFuryVideoEffect = 0;
        }
    }
    return 1;
}
// PC 0x00533560 GOG 0x005352C0 Xbox 0x00216990
int CSWSEffectListHandler::OnApplyDestroyShields(CSWSObject* pObject,
                                                 CGameEffect* pEffect,
                                                 BOOL bLoadingModule)
{
    if (pObject->m_appliedEffects.num > 0)
    {
        int nEffect = pObject->AsSWSCreature() != NULL
                          ? pObject->AsSWSCreature()
                                ->m_pStats->m_nDamageResistancePtr
                          : 0;
        for (; nEffect < pObject->m_appliedEffects.num &&
               pObject->m_appliedEffects[nEffect]->m_nType <= EFFECT_DAMAGE_RESISTANCE;
             nEffect++)
        {
            CGameEffect* pShield = pObject->m_appliedEffects[nEffect];
            if (pShield->m_nType == EFFECT_DAMAGE_RESISTANCE &&
                pShield->GetInteger(4) == 1)
            {
                pObject->RemoveEffectById(pShield->m_nID);
            }
        }
    }
    return 1;
}
// PC 0x005335F0 GOG 0x00535350 Xbox 0x00216A40
int CSWSEffectListHandler::OnApplyDamage(CSWSObject* pObject,
                                         CGameEffect* pEffect,
                                         BOOL bLoadingModule)
{
    CExoString sDebug;
    BOOL bDeadTemp = FALSE;
    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
        bDeadTemp = pObject->AsSWSCreature()->GetDeadTemp();

    if (!pObject->GetDead() && !bDeadTemp)
    {
        int nDamage = 0;
        int nDamageAmounts[APPLIED_DAMAGE_TYPE_COUNT];
        int i;
        for (i = 0; i < APPLIED_DAMAGE_TYPE_COUNT; i++)
        {
            nDamageAmounts[i] = pEffect->GetInteger(i);
            if ((pObject->m_bPlotObject || g_bDisableDamage) &&
                nDamageAmounts[i] > -1)
                nDamageAmounts[i] = 0;
            if (i == CSWSCombatAttackData::BASE_DAMAGE_INDEX)
                nDamage = nDamageAmounts[i];
        }

        if (nDamage == 0 && !pObject->m_bPlotObject)
            return 1;
        {
            pEffect->GetInteger(APPLIED_DAMAGE_FROM_ATTACK);
            int nAnimationDelay = pEffect->GetInteger(APPLIED_DAMAGE_ANIMATION_DELAY);
            int nDamageFlags = pEffect->GetInteger(APPLIED_DAMAGE_FLAGS);
            pEffect->GetInteger(APPLIED_DAMAGE_POWER);
            BOOL bMelee = pEffect->GetInteger(APPLIED_DAMAGE_MELEE);
            BOOL bRanged = pEffect->GetInteger(APPLIED_DAMAGE_RANGED);
            BOOL bCombat = FALSE;
            int nNumIntegers = pEffect->m_nNumIntegers;
            if (nNumIntegers > APPLIED_DAMAGE_COMBAT)
                bCombat = pEffect->GetInteger(APPLIED_DAMAGE_COMBAT);
            if (g_bEnableCombatDebugging)
                sDebug = pEffect->GetString(0);

            OBJECT_ID oidCreator = pEffect->GetCreator();
            CSWSCreature* pCreator;
            if (pObject->AsSWSCreature() != NULL)
            {
                CSWSCreature* pCreature = pObject->AsSWSCreature();
                CGameObject* pCreatorObject =
                    g_pAppManager->GetServerExoApp()->GetGameObject(oidCreator);
                pCreator = NULL;
                if (pCreatorObject != NULL)
                    pCreator = pCreatorObject->AsSWSCreature();
                BOOL bWasDying = pCreature->GetIsPCDying();

                if (!bMelee)
                {
                    int nDamagePower = (nDamageFlags & DAMAGE_FLAG_PHYSICAL) ? DAMAGE_POWER_NORMAL : DAMAGE_POWER_ENERGY;
                    int nImmuneDamage = pCreature->DoDamageImmunity(
                        pCreator, nDamage, nDamageFlags, FALSE, FALSE);
                    nDamage = pCreature->DoDamageResistance(
                        pCreator, nImmuneDamage, nDamageFlags, FALSE, FALSE, FALSE);
                    if (nDamagePower != DAMAGE_POWER_ENERGY)
                        nDamage = pCreature->DoDamageReduction(
                            pCreator, nDamage, nDamagePower, FALSE, FALSE);
                    for (i = 0; i < APPLIED_DAMAGE_TYPE_COUNT; i++)
                    {
                        if (nDamageAmounts[i] > -1)
                            nDamageAmounts[i] = nDamage;
                    }
                }

                pCreature->m_oidLastDamager = oidCreator;
                BOOL bSetHostileActor = TRUE;
                if (pCreature->m_nPoisonState)
                {
                    for (i = 0; i < pCreature->m_appliedEffects.num; i++)
                    {
                        CGameEffect* pExistingEffect = pCreature->m_appliedEffects.element[i];
                        if (pExistingEffect->m_nType == EFFECT_POISON)
                        {
                            unsigned __int64 nExistingID = pExistingEffect->m_nID;
                            unsigned __int64 nEffectID = pEffect->m_nID;
                            if (nExistingID == nEffectID)
                            {
                                bSetHostileActor = FALSE;
                                break;
                            }
                        }
                    }
                }
                if (bSetHostileActor)
                    pCreature->SetLastHostileActor(oidCreator, FALSE);

                for (i = 0; i < APPLIED_DAMAGE_TYPE_COUNT; i++)
                    pCreature->SetLastDamageAmount(i, nDamageAmounts[i]);
                if (!bRanged && bMelee)
                    pCreature->ResolveDamageShields(pCreator);

                if (nDamage > 0)
                {
                    pCreature->RemoveMindTrickEffects();
                    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                    if (pClient->GetPlayerCreatureId() ==
                        pClient->ServerToClientObjectId(oidCreator))
                    {
                        pClient->AddFloatyText(
                            pClient->ServerToClientObjectId(pCreature->GetId()), 0, nDamage);
                        pCreature->DoDamage(nDamage, TRUE);
                    }
                    else
                        pCreature->DoDamage(nDamage, FALSE);

                    if (pCreature->m_nAnimation == CREATURE_ANIMATION_CONJURE_1 ||
                        pCreature->m_nAnimation == CREATURE_ANIMATION_CONJURE_2 ||
                        pCreature->m_nAnimation == CREATURE_ANIMATION_CONJURE_3)
                    {
                        int nSpellId = pCreature->m_nLastSpellId;
                        CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpellId);
                        if (pSpell != NULL && pSpell->m_bUseConcentration == TRUE)
                        {
                            int nRoll = g_pRules->RollDice(1, 20);
                            pCreature->GetNearestEnemy(4.0f, OBJECT_INVALID, OBJECT_INVALID);
                            int nSpellLevel;
                            if (pCreature->m_nLastSpellCastMultiClass != CSWSObject::CASTING_CLASS_INNATE_FF)
                            {
                                CSWSCreatureStats* pStats = pCreature->m_pStats;
                                unsigned char nCastingClass = pCreature->m_nLastSpellCastMultiClass;
                                nSpellLevel = pSpell->GetSpellLevel(
                                    pStats->GetClass(nCastingClass));
                            }
                            else
                                nSpellLevel = pSpell->m_nInnateLevel;
                            int nDC = 10 + nDamage + nSpellLevel;
                            if (nDC < 1)
                                nDC = 1;
                            if (nRoll < nDC)
                            {
                                pCreature->DeleteCurrentAIAction();
                                pCreature->SetAnimation(CREATURE_ANIMATION_DAMAGE);
                                unsigned char nCastingClass = pCreature->m_nLastSpellCastMultiClass;
                                int nLastSpellId = pCreature->m_nLastSpellId;
                                pCreature->DecrementSpellReadyCount(
                                    nLastSpellId, nCastingClass, 0, 0, 255);
                                CGameEffect* pVisualEffect = new CGameEffect(1);
                                pVisualEffect->m_nType = EFFECT_VISUALEFFECT;
                                pVisualEffect->m_nSubType =
                                    (pVisualEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                                    CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                                pVisualEffect->SetCreator(pCreature->GetId());
                                pCreature->ApplyEffect(pVisualEffect, bLoadingModule, FALSE);
                            }
                        }
                    }

                    if (!bMelee && !pCreature->IsDebilitated())
                    {
                        if (nDamageAmounts[CSWSCombatAttackData::DAMAGE_INDEX_ELECTRICAL] > 0 ||
                            nDamageAmounts[CSWSCombatAttackData::DAMAGE_INDEX_DARK_SIDE] > 0)
                        {
                            if (pCreature->m_nAnimation == CREATURE_ANIMATION_LOOPING_PAUSE ||
                                pCreature->m_nAnimation == CREATURE_ANIMATION_COMBAT_READY)
                            {
                                if (!pCreature->m_pcCombatRound->m_bRoundPaused)
                                {
                                    pCreature->m_pcCombatRound->SetRoundPaused(TRUE, oidCreator);
                                    pCreature->m_pcCombatRound->SetPauseTimer(nAnimationDelay, FALSE);
                                    pCreature->m_pcCombatRound->DecrementRoundLength(nAnimationDelay, FALSE);
                                }
                                pCreature->SetAnimation(CREATURE_ANIMATION_LOOPING_SPASM);
                            }
                        }
                        else
                            pCreature->SetAnimation(CREATURE_ANIMATION_NONMELEE_DAMAGE);
                    }
                }

                g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(pCreature->GetId());
                if (!pCreature->m_nAreaWaitState && !pCreature->GetDead() &&
                    !pCreature->GetDeadTemp())
                {
                    if (!g_pAppManager->GetServerExoApp()->GetPartyTable()->GetIsLeader(pCreature->GetId()))
                    {
                        OBJECT_ID oidScriptObject = pCreature->GetId();
                        CExoString* pScript = &pCreature->m_sScripts[CSWSCreature::SCRIPT_DAMAGED];
                        g_pVirtualMachine->RunScript(pScript, oidScriptObject, 1);
                    }
                }

                if (!bCombat)
                {
                    if (pCreatorObject != NULL)
                    {
                        CSWCCMessageData* pData = new CSWCCMessageData;
                        pData->SetObjectID(0, oidCreator);
                        pData->SetObjectID(1, pCreature->GetId());
                        for (i = 0; i < APPLIED_DAMAGE_TYPE_COUNT; i++)
                            pData->SetInteger(i, nDamageAmounts[i]);
                        if (g_bEnableCombatDebugging)
                            pData->SetString(0, sDebug);
                        pCreature->BroadcastDamageDataToParty(pData, FALSE);
                        if (pCreator != NULL &&
                            pCreature->GetFactionId() != pCreator->GetFactionId())
                            pCreator->BroadcastDamageDataToParty(pData, FALSE);
                        delete pData;
                    }
                    else
                    {
                        CSWCCMessageData* pData = new CSWCCMessageData;
                        pData->SetObjectID(0, pCreature->GetId());
                        for (i = 0; i < APPLIED_DAMAGE_TYPE_COUNT; i++)
                            pData->SetInteger(i, nDamageAmounts[i]);
                        pCreature->BroadcastDamageDataToParty(pData, TRUE);
                        delete pData;
                    }
                }

                if (!bWasDying && pCreature->GetIsPCDying())
                {
                    if (pCreature->m_nAmbientAnimationState != CSWSCreature::AMBIENT_STATE_3 &&
                        pCreature->m_nAmbientAnimationState != CSWSCreature::AMBIENT_STATE_4 &&
                        pCreature->m_nAmbientAnimationState != CSWSCreature::AMBIENT_STATE_14)
                    {
                        if (rand() % 2)
                        {
                            pCreature->SetAmbientAnimationState(CSWSCreature::AMBIENT_STATE_3);
                            pCreature->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE);
                        }
                        else
                        {
                            pCreature->SetAmbientAnimationState(CSWSCreature::AMBIENT_STATE_4);
                            pCreature->SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE);
                        }
                    }
                    pCreature->m_bCommandable = FALSE;
                    OBJECT_ID oidModule = g_pAppManager->GetServerExoApp()->GetModule()->GetId();
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PLAYER_DYING;
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, pCreature->GetId(), oidModule,
                        CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                    pCreature->AutoCloseGUIPanels(FALSE);
                }
                else if (pCreature->GetDead() || pCreature->GetDeadTemp())
                {
                    CGameEffect* pDeathEffect = new CGameEffect(1);
                    pDeathEffect->m_nType = EFFECT_DEATH;
                    pDeathEffect->m_nSubType =
                        (pDeathEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                        CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                    pDeathEffect->SetCreator(oidCreator);
                    if (pCreator != NULL &&
                        !pCreator->m_pcCombatRound->GetAttack(
                            pCreator->m_pcCombatRound->m_nCurrentAttack)->m_bRangedAttack)
                        pDeathEffect->SetInteger(0, 1);
                    pDeathEffect->SetInteger(1, 1);
                    pCreature->ApplyEffect(pDeathEffect, bLoadingModule, FALSE);
                }
            }
            else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE ||
                     pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
            {
                pCreator =
                    g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCreator);
                if (!bMelee)
                {
                    int nDamagePower = (nDamageFlags & DAMAGE_FLAG_PHYSICAL) ? DAMAGE_POWER_NORMAL : DAMAGE_POWER_ENERGY;
                    int nImmuneDamage = pObject->DoDamageImmunity(pCreator, nDamage, nDamageFlags, FALSE, FALSE);
                    nDamage = pObject->DoDamageResistance(pCreator, nImmuneDamage, nDamageFlags, FALSE, FALSE, FALSE);
                    if (nDamagePower != DAMAGE_POWER_ENERGY)
                        nDamage = pObject->DoDamageReduction(pCreator, nDamage, nDamagePower, FALSE, FALSE);
                    if (pObject->m_nAnimation == DOOR_ANIMATION_CLOSED ||
                        pObject->m_nAnimation == PLACEABLE_ANIMATION_CLOSED)
                    {
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                            0, 0, pEffect->GetCreator(), pObject->GetId(), CServerAIMaster::EVENT_PLAY_ANIMATION,
                            (void*)pObject->m_nAnimation);
                        pObject->SetAnimation(CREATURE_ANIMATION_DAMAGE);
                    }
                }
                CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                if (pClient->GetPlayerCreatureId() ==
                    pClient->ServerToClientObjectId(oidCreator))
                    pClient->AddFloatyText(pClient->ServerToClientObjectId(pObject->GetId()), 0, nDamage);
                pObject->DoDamage(nDamage);
                if (FALSE)
                {
                    CExoString sMessage;
                    sMessage = CExoString(nDamage);
                    sMessage = CExoString(oidCreator);
                }

                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_DAMAGED;
                pEvent->SetInteger(0, nDamage);
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, pEffect->GetCreator(), pObject->GetId(),
                    CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                CSWCCMessageData* pData = new CSWCCMessageData;
                pData->SetObjectID(0, oidCreator);
                pData->SetObjectID(1, pObject->GetId());
                for (i = 0; i < APPLIED_DAMAGE_TYPE_COUNT; i++)
                    pData->SetInteger(i, nDamageAmounts[i]);
                if (g_bEnableCombatDebugging)
                    pData->SetString(0, sDebug);
                if (pCreator != NULL)
                {
                    pCreator->BroadcastCombatStateToParty(OBJECT_INVALID);
                    pCreator->BroadcastDamageDataToParty(pData, FALSE);
                }
                delete pData;

                if (pObject->GetDead() == TRUE)
                {
                    if (pObject->AsSWSDoor() != NULL)
                    {
                        pObject->m_bPlotObject = TRUE;
                        pObject->AsSWSDoor()->m_bLocked = FALSE;
                        pObject->AsSWSDoor()->OpenDoor(oidCreator);
                    }
                    else if (pObject->AsSWSPlaceable() != NULL)
                    {
                        if (pObject->AsSWSPlaceable()->m_bHasInventory)
                        {
                            pObject->m_bPlotObject = TRUE;
                            pObject->AsSWSPlaceable()->m_bLocked = FALSE;
                            OBJECT_ID* poidOpener = new OBJECT_ID;
                            if (poidOpener != NULL)
                            {
                                *poidOpener = g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
                                CSWSObject* pPlayer = (CSWSObject*)g_pAppManager->GetServerExoApp()->GetGameObject(*poidOpener);
                                if (pPlayer != NULL)
                                {
                                    Vector vPlayerPosition = pPlayer->m_vPosition;
                                    Vector vPosition = pObject->m_vPosition;
                                    if (magnitude(vPosition - vPlayerPosition) < PLACEABLE_AUTO_OPEN_DISTANCE)
                                    {
                                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                                            0, 0, *poidOpener, pObject->GetId(), CServerAIMaster::EVENT_PLAY_ANIMATION, (void*)PLACEABLE_ANIMATION_OPEN);
                                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                                            0, 1000, *poidOpener, pObject->GetId(), CServerAIMaster::EVENT_OPEN_OBJECT, poidOpener);
                                    }
                                }
                            }
                            else
                                pObject->AsSWSPlaceable()->OpenInventory(
                                    g_pAppManager->GetServerExoApp()->GetPlayerCreatureId(), TRUE);
                        }
                        else
                        {
                            CGameEffect* pDeathEffect = new CGameEffect(1);
                            pDeathEffect->m_nType = EFFECT_DEATH;
                            pDeathEffect->m_nSubType =
                                (pDeathEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                                CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                            pDeathEffect->SetCreator(oidCreator);
                            pDeathEffect->SetInteger(0, 0);
                            pDeathEffect->SetInteger(1, 1);
                            pObject->ApplyEffect(pDeathEffect, bLoadingModule, FALSE);
                        }
                    }
                    if (pCreator != NULL)
                        pCreator->ClearAllActions(TRUE);
                }
            }
        }
    }
    return 1;
}
// PC 0x0052ECB0 GOG 0x00530A10 Xbox 0x002128F0
int CSWSEffectListHandler::OnApplyPoison(CSWSObject* pObject,
                                         CGameEffect* pEffect, BOOL bLoadingModule)
{
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    int nDuration;
    int nDcSave;
    int nPeriod;
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    if (pCreature == NULL)
    {
        return 0;
    }
    if (pCreature->m_bPlotObject || pCreature->GetDead() ||
        pCreature->GetDeadTemp() != 0)
    {
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, pEffect->GetCreator(), pCreature->GetId(),
            CServerAIMaster::EVENT_REMOVE_EFFECT, pEffect);
        return 0;
    }
    if (pCreature->GetPoisoned() == TRUE)
    {
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, pEffect->GetCreator(), pCreature->GetId(),
            CServerAIMaster::EVENT_REMOVE_EFFECT, pEffect);
        return 0;
    }
    if (!bLoadingModule)
    {
        int nName;
        CSWSCreature* pCreator = g_pAppManager->GetServerExoApp()
            ->GetCreatureByGameObjectID(pEffect->GetCreator());
        if (pCreature->m_pStats->GetEffectImmunity(
                CSWSCreatureStats::IMMUNITY_TYPE_POISON, pCreator))
        {
            CSWCCMessageData* pMessageData = new CSWCCMessageData;
            pMessageData->SetObjectID(0, pObject->GetId());
            pMessageData->SetInteger(0, 0);
            pMessageData->SetInteger(1, 0);
            pMessageData->SetInteger(2, DAMAGE_FLAG_POISON);
            if (pCreator != NULL)
            {
                CSWCCMessageData* pCreatorMessageData = new CSWCCMessageData;
                pMessageData->CopyTo(pCreatorMessageData);
                pCreator->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_DAMAGE_IMMUNITY, pCreatorMessageData);
            }
            pCreature->SendFeedbackMessage(
                CSWSCreature::FEEDBACK_DAMAGE_IMMUNITY, pMessageData);
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, pEffect->GetCreator(), pCreature->GetId(),
                CServerAIMaster::EVENT_REMOVE_EFFECT, pEffect);
            return 0;
        }
        else
        {
            g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(
                &nCalendarDay, &nTimeOfDay);
            pEffect->SetInteger(1, nCalendarDay);
            pEffect->SetInteger(2, nTimeOfDay);
#ifdef _XBOX
            C2DA* pPoison = g_pRules->Get2DArrays()->GetPoison();
#else
            C2DA* pPoison = g_pRules->Get2DArrays()->m_pPoison;
#endif
            if (pPoison == NULL)
            {
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, pEffect->GetCreator(), pCreature->GetId(),
                    CServerAIMaster::EVENT_REMOVE_EFFECT, pEffect);
                return 0;
            }
            int nPoison = pEffect->GetInteger(0);
            pPoison->GetINTEntry(nPoison, "DC_SAVE", &nDcSave);
            if (pCreature->SavingThrowRoll(CSWSCreature::SAVING_THROW_FORT,
                    nDcSave, CSWSCreature::SAVING_THROW_TYPE_POISON,
                    pEffect->GetCreator(), TRUE, 0, FALSE) != 0)
            {
                if (pEffect->m_nSpellId == SPELL_ID_7 ||
                    pEffect->m_nSpellId == SPELL_ID_38)
                {
                    CGameEffect* pResistedEffect = new CGameEffect(1);
                    if (pResistedEffect != NULL)
                    {
                        pResistedEffect->m_nType = EFFECT_FORCERESISTED;
                        pResistedEffect->SetObjectID(0, pEffect->GetCreator());
                        pCreature->ApplyEffect(pResistedEffect, FALSE, FALSE);
                    }
                }
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, pEffect->GetCreator(), pCreature->GetId(),
                    CServerAIMaster::EVENT_REMOVE_EFFECT, pEffect);
                return 0;
            }
            pPoison->GetINTEntry(nPoison, "Name", &nName);
            CSWCCMessageData* pPoisonMessageData = new CSWCCMessageData;
            pPoisonMessageData->SetInteger(0, nName);
            pPoisonMessageData->SetObjectID(0, pCreature->GetId());
            pCreature->BroadcastPoisoned(pPoisonMessageData);
            delete pPoisonMessageData;
            pCreature->BroadcastVoiceChat(28);
            pEffect->SetFloat(0, 2.0f);
            pCreature->ApplyPoisonDamage(nPoison, pEffect, FALSE, 1.0f);
            pEffect->SetInteger(3, nCalendarDay);
            pEffect->SetInteger(4, nTimeOfDay);
            pPoison->GetINTEntry(nPoison, "DURATION", &nDuration);
            pEffect->SetInteger(5, nDuration);
            pEffect->m_nSubType =
                (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                CGameEffect::DURATION_TYPE_TEMPORARY;
            pEffect->m_fDuration = nDuration * 1000.0f;
            pPoison->GetINTEntry(nPoison, "PERIOD", &nPeriod);
            pEffect->SetInteger(6, nPeriod);
            pEffect->SetInteger(7, 0);
        }
    }
    CGameEffect* pVisualEffect = new CGameEffect(1);
    pVisualEffect->m_nType = EFFECT_VISUALEFFECT;
    pVisualEffect->m_nSubType =
        (pVisualEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
        CGameEffect::DURATION_TYPE_INSTANTANEOUS;
    pVisualEffect->SetInteger(0, VFX_PRO_AFFLICT);
    pVisualEffect->SetInteger(2, 0);
    pVisualEffect->SetObjectID(0, pEffect->GetCreator());
    pCreature->ApplyEffect(pVisualEffect, FALSE, FALSE);
    pCreature->SetPoisoned(1, pEffect->m_nID);
    return 0;
}
// PC 0x0052F210 GOG 0x00530F70 Xbox 0x00212DB0
int CSWSEffectListHandler::OnRemovePoison(CSWSObject* pObject,
                                          CGameEffect* pEffect)
{
    CSWSCreature* pCreature;

    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pCreature->m_nPoisonState == 1 &&
            pCreature->m_nPoisonEffectID == pEffect->m_nID)
        {
            pCreature->m_nPoisonState = 0;
            pCreature->m_nPoisonEffectID = -1;
        }
    }
    return 1;
}
// PC 0x0052F270 GOG 0x00530FD0 Xbox 0x00212E10
int CSWSEffectListHandler::OnRemoveDisease(CSWSObject* pObject,
                                           CGameEffect* pEffect)
{
    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature()->m_bDiseased = FALSE;
    }
    return 1;
}
// PC 0x0052F2A0 GOG 0x00531000 Xbox 0x00212E40
int CSWSEffectListHandler::OnApplyLink(CSWSObject* pObject,
                                       CGameEffect* pEffect, BOOL bLoadingModule)
{
    CGameEffect* pLeftEffect;
    CGameEffect* pRightEffect;

    pEffect->UpdateLinked();
    pLeftEffect = pEffect->m_pLinkLeft;
    if (pLeftEffect != NULL)
    {
        pObject->ApplyEffect(pLeftEffect, bLoadingModule, FALSE);
    }
    pRightEffect = pEffect->m_pLinkRight;
    if (pRightEffect != NULL)
    {
        pObject->ApplyEffect(pRightEffect, bLoadingModule, FALSE);
    }
    pEffect->SetLinked(NULL, NULL);
    return 1;
}
// PC 0x0052F2F0 GOG 0x00531050 Xbox 0x00212E90
int CSWSEffectListHandler::OnApplyHasteInternal(CSWSObject* pObject,
                                                CGameEffect* pEffect,
                                                BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CGameEffect* pMovementEffect;
    CGameEffect* pAcEffect;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        pMovementEffect = new CGameEffect(pEffect);
        pMovementEffect->m_nType = EFFECT_MOVEMENT_SPEED_INCREASE;
        pMovementEffect->SetInteger(0, 150);
        pObject->ApplyEffect(pMovementEffect, bLoadingModule, FALSE);
        pAcEffect = new CGameEffect(pEffect);
        pAcEffect->SetInteger(0, 0);
        pAcEffect->SetInteger(1, 4);
        pAcEffect->SetInteger(2, (unsigned char)g_pRules->m_nNumRaces);
        pAcEffect->SetInteger(5, DAMAGE_FLAG_PHYSICAL);
        pAcEffect->m_nType = EFFECT_AC_INCREASE;
        pObject->ApplyEffect(pAcEffect, bLoadingModule, FALSE);
        pCreature->m_bSlowed = FALSE;
        pCreature->m_bHasted = TRUE;
    }
    return 0;
}
// PC 0x0052F430 GOG 0x00531190 Xbox 0x00212F80
int CSWSEffectListHandler::OnRemoveHasteInternal(CSWSObject* pObject,
                                                 CGameEffect* pEffect)
{
    CSWSCreature* pCreature;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        pCreature->m_bHasted = FALSE;
    }
    return 1;
}
// PC 0x0052F450 GOG 0x005311B0 Xbox 0x00212FA0
int CSWSEffectListHandler::OnApplySlowInternal(CSWSObject* pObject,
                                               CGameEffect* pEffect,
                                               BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CGameEffect* pMovementEffect;
    CGameEffect* pAcEffect;
    CGameEffect* pAttackEffect;
    CGameEffect* pSaveEffect;
    CGameEffect* pNumAttacksEffect;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        pMovementEffect = new CGameEffect(pEffect);
        pMovementEffect->m_nType = EFFECT_MOVEMENT_SPEED_DECREASE;
        pMovementEffect->SetInteger(0, 50);
        pObject->ApplyEffect(pMovementEffect, bLoadingModule, FALSE);
        pAcEffect = new CGameEffect(pEffect);
        pAcEffect->SetInteger(0, 0);
        pAcEffect->SetInteger(1, 2);
        pAcEffect->SetInteger(2, (unsigned char)g_pRules->m_nNumRaces);
        pAcEffect->SetInteger(5, DAMAGE_FLAG_PHYSICAL);
        pAcEffect->m_nType = EFFECT_AC_DECREASE;
        pObject->ApplyEffect(pAcEffect, bLoadingModule, FALSE);
        pAttackEffect = new CGameEffect(pEffect);
        pAttackEffect->m_nType = EFFECT_ATTACK_DECREASE;
        pAttackEffect->SetInteger(0, 2);
        pAttackEffect->SetInteger(1, 0);
        pAttackEffect->SetInteger(2, (unsigned char)g_pRules->m_nNumRaces);
        pObject->ApplyEffect(pAttackEffect, bLoadingModule, FALSE);
        pSaveEffect = new CGameEffect(pEffect);
        pSaveEffect->SetInteger(0, 2);
        pSaveEffect->SetInteger(1, 2);
        pSaveEffect->SetInteger(3, (unsigned char)g_pRules->m_nNumRaces);
        pSaveEffect->m_nType = EFFECT_SAVING_THROW_DECREASE;
        pObject->ApplyEffect(pSaveEffect, bLoadingModule, FALSE);
        pNumAttacksEffect = new CGameEffect(pEffect);
        pNumAttacksEffect->m_nType = EFFECT_LIMIT_MOVEMENT_SPEED;
        pNumAttacksEffect->SetInteger(0, 0);
        pObject->ApplyEffect(pNumAttacksEffect, bLoadingModule, FALSE);
        pCreature->m_bHasted = FALSE;
        pCreature->m_bSlowed = TRUE;
    }
    return 0;
}
// PC 0x0052F6C0 GOG 0x00531420 Xbox 0x00213180
int CSWSEffectListHandler::OnRemoveSlowInternal(CSWSObject* pObject,
                                                CGameEffect* pEffect)
{
    CSWSCreature* pCreature;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        pCreature->m_bSlowed = FALSE;
    }
    return 1;
}
// PC 0x0052F6E0 GOG 0x00531440 Xbox 0x002131A0
int CSWSEffectListHandler::OnApplyLight(CSWSObject* pObject,
                                        CGameEffect* pEffect,
                                        BOOL bLoadingModule)
{
    CGameEffect* pLightEffect;

    if (pObject->AsSWSCreature() != NULL)
    {
        pLightEffect = new CGameEffect(pEffect);
        pLightEffect->m_nType = EFFECT_VISUALEFFECT;
        pLightEffect->SetInteger(0, pEffect->GetInteger(0));
        pObject->AsSWSCreature()->ApplyEffect(pLightEffect,
                                                    bLoadingModule, FALSE);
    }
    return 0;
}
// PC 0x0052F790 GOG 0x005314F0 Xbox 0x00213210
int CSWSEffectListHandler::OnApplyModifyNumAttacks(CSWSObject* pObject,
                                                     CGameEffect* pEffect,
                                                     BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSCombatRound* pCombatRound;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        pCombatRound = pCreature->m_pcCombatRound;
        pCombatRound->SetBonusEffectAttacks(
            pCombatRound->GetActualBonusEffectAttacks() +
            pEffect->GetInteger(0));
    }
    return 0;
}
// PC 0x0052F7D0 GOG 0x00531530 Xbox 0x00213250
int CSWSEffectListHandler::OnRemoveModifyNumAttacks(CSWSObject* pObject,
                                                    CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CSWSCombatRound* pCombatRound;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        pCombatRound = pCreature->m_pcCombatRound;
        pCombatRound->SetBonusEffectAttacks(
            pCombatRound->GetActualBonusEffectAttacks() -
            pEffect->GetInteger(0));
    }
    return 1;
}
// PC 0x0052F810 GOG 0x00531570 Xbox 0x002132C0
int CSWSEffectListHandler::OnApplyCurse(CSWSObject* pObject,
                                     CGameEffect* pEffect, BOOL bLoadingModule)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    CSWSCreature* pCreator;
    CGameEffect* pAbilityEffect;

    if (pCreature != NULL)
    {
        if (pCreature->m_bPlotObject)
        {
            return 1;
        }

        OBJECT_ID oidCreator = pEffect->m_oidCreator;
        pCreator = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
            oidCreator);
        if (pCreature->m_pStats->GetEffectImmunity(
                CSWSCreatureStats::IMMUNITY_TYPE_CURSED, pCreator))
        {
            CSWCCMessageData* pMessageData = new CSWCCMessageData;
            CSWCCMessageData* pCreatorMessageData = NULL;
            pMessageData->SetObjectID(0, pObject->GetId());
            if (pCreator != NULL)
            {
                pCreatorMessageData = new CSWCCMessageData;
                pMessageData->CopyTo(pCreatorMessageData);
                pCreator->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_CURSED_IMMUNITY, pCreatorMessageData);
            }
            pObject->AsSWSCreature()->SendFeedbackMessage(
                CSWSCreature::FEEDBACK_CURSED_IMMUNITY, pMessageData);
            return 1;
        }

        pAbilityEffect = new CGameEffect(pEffect);
        pAbilityEffect->m_nType = EFFECT_ABILITY_DECREASE;
        pAbilityEffect->SetInteger(0, CSWRules::ABILITY_STRENGTH);
        pAbilityEffect->SetInteger(1, pEffect->GetInteger(CSWRules::ABILITY_STRENGTH));
        pObject->ApplyEffect(pAbilityEffect, bLoadingModule, FALSE);

        pAbilityEffect = new CGameEffect(pEffect);
        pAbilityEffect->m_nType = EFFECT_ABILITY_DECREASE;
        pAbilityEffect->SetInteger(0, CSWRules::ABILITY_DEXTERITY);
        pAbilityEffect->SetInteger(1, pEffect->GetInteger(CSWRules::ABILITY_DEXTERITY));
        pObject->ApplyEffect(pAbilityEffect, bLoadingModule, FALSE);

        pAbilityEffect = new CGameEffect(pEffect);
        pAbilityEffect->m_nType = EFFECT_ABILITY_DECREASE;
        pAbilityEffect->SetInteger(0, CSWRules::ABILITY_CONSTITUTION);
        pAbilityEffect->SetInteger(1, pEffect->GetInteger(CSWRules::ABILITY_CONSTITUTION));
        OBJECT_ID oidTarget = pObject->GetId();
        oidCreator = pCreator->GetId();
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, oidCreator, oidTarget,
            CServerAIMaster::EVENT_APPLY_EFFECT, pAbilityEffect);

        pAbilityEffect = new CGameEffect(pEffect);
        pAbilityEffect->m_nType = EFFECT_ABILITY_DECREASE;
        pAbilityEffect->SetInteger(0, CSWRules::ABILITY_INTELLIGENCE);
        pAbilityEffect->SetInteger(1, pEffect->GetInteger(CSWRules::ABILITY_INTELLIGENCE));
        pObject->ApplyEffect(pAbilityEffect, bLoadingModule, FALSE);

        pAbilityEffect = new CGameEffect(pEffect);
        pAbilityEffect->m_nType = EFFECT_ABILITY_DECREASE;
        pAbilityEffect->SetInteger(0, CSWRules::ABILITY_WISDOM);
        pAbilityEffect->SetInteger(1, pEffect->GetInteger(CSWRules::ABILITY_WISDOM));
        pObject->ApplyEffect(pAbilityEffect, bLoadingModule, FALSE);

        pAbilityEffect = new CGameEffect(pEffect);
        pAbilityEffect->m_nType = EFFECT_ABILITY_DECREASE;
        pAbilityEffect->SetInteger(0, CSWRules::ABILITY_CHARISMA);
        pAbilityEffect->SetInteger(1, pEffect->GetInteger(CSWRules::ABILITY_CHARISMA));
        pObject->ApplyEffect(pAbilityEffect, bLoadingModule, FALSE);
    }
    return 0;
}
// PC 0x0052FBB0 GOG 0x00531910 Xbox 0x002135A0
int CSWSEffectListHandler::OnApplySilence(CSWSObject* pObject,
                                         CGameEffect* pEffect,
                                         BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSCreature* pCreator;
    CSWCCMessageData* pMessageData;
    CSWCCMessageData* pCreatorMessageData;
    CGameEffect* pAIStateEffect;
    OBJECT_ID oidCreator;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        oidCreator = pEffect->m_oidCreator;
        pCreator =
            g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                oidCreator);
        CSWSCreatureStats* pStats = pCreature->m_pStats;
        BOOL bImmune = pStats->GetEffectImmunity(IMMUNITY_TYPE_SILENCE,
                                               pCreator);
        if (bImmune)
        {
            pMessageData = new CSWCCMessageData;
            pMessageData->SetObjectID(0, pObject->GetId());
            if (pCreator != NULL)
            {
                pCreatorMessageData = new CSWCCMessageData;
                pMessageData->CopyTo(pCreatorMessageData);
                pCreator->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_SILENCE_IMMUNITY,
                    pCreatorMessageData);
            }
            pObject->AsSWSCreature()->SendFeedbackMessage(
                CSWSCreature::FEEDBACK_SILENCE_IMMUNITY, pMessageData);
            return 1;
        }
        if (pCreature->m_bPlotObject)
            return 1;

        pAIStateEffect = new CGameEffect(pEffect);
        pAIStateEffect->m_nType = EFFECT_SET_AI_STATE;
        pAIStateEffect->SetInteger(0, SILENCE_AI_STATE_MASK);
        pCreature->ApplyEffect(pAIStateEffect, bLoadingModule, FALSE);
        pCreature->m_bSilent = TRUE;
    }
    return 0;
}
// PC 0x0052FD30 GOG 0x00531A90 Xbox 0x002136C0
int CSWSEffectListHandler::OnRemoveSilence(CSWSObject* pObject,
                                           CGameEffect* pEffect)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature()->m_bSilent = FALSE;
    }
    return 1;
}
// PC 0x0052FD60 GOG 0x00531AC0 Xbox 0x00213700
int CSWSEffectListHandler::OnApplyTaunt(CSWSObject* pObject,
                                       CGameEffect* pEffect,
                                       BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CGameEffect* pACEffect;
    CGameEffect* pSpellFailure;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        BOOL bPlot = pCreature->m_bPlotObject;
        if (!bPlot)
        {
            pCreature->m_bTaunt = TRUE;

            pACEffect = new CGameEffect(pEffect);
            pACEffect->m_nType = EFFECT_AC_DECREASE;
            pACEffect->SetInteger(AC_INTEGER_TYPE, AC_DODGE_BONUS);
            pACEffect->SetInteger(AC_INTEGER_BONUS, pEffect->GetInteger(0));
            pACEffect->SetInteger(AC_INTEGER_RACIAL_GROUP,
                                  g_pRules->m_nNumRaces);
            pACEffect->SetInteger(AC_INTEGER_DAMAGE_FLAGS,
                                  DAMAGE_FLAG_PHYSICAL);
            pObject->ApplyEffect(pACEffect, bLoadingModule, FALSE);

            pSpellFailure = new CGameEffect(pEffect);
            pSpellFailure->m_nType = EFFECT_ARCANE_SPELL_FAILURE;
            pSpellFailure->SetInteger(0, TAUNT_ARCANE_SPELL_FAILURE);
            pObject->ApplyEffect(pSpellFailure, bLoadingModule, FALSE);
            return 0;
        }
    }
    return 1;
}
// PC 0x0052FEB0 GOG 0x00531C10 Xbox 0x00213800
int CSWSEffectListHandler::OnRemoveTaunt(CSWSObject* pObject,
                                         CGameEffect* pEffect)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature()->m_bTaunt = FALSE;
    }
    return 1;
}
// PC 0x0052FEE0 GOG 0x00531C40 Xbox 0x00213830
int CSWSEffectListHandler::OnApplyLimitMovementSpeed(CSWSObject* pObject,
                                                     CGameEffect* pEffect,
                                                     BOOL bLoadingModule)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        if (pObject->AsSWSCreature()->m_bPlotObject)
        {
            return 1;
        }
        pObject->AsSWSCreature()->m_bForcedWalk = TRUE;
    }
    return 0;
}
// PC 0x0052FF30 GOG 0x00531C90 Xbox 0x00213880
int CSWSEffectListHandler::OnApplySkillIncrease(CSWSObject* pObject,
                                                CGameEffect* pEffect,
                                                BOOL bLoadingModule)
{
    int nSkill;
    int nValue;
    int nRace;
    int nLawChaos;

    nSkill = pEffect->GetInteger(0);
    nValue = pEffect->GetInteger(1);
    nRace = pEffect->GetInteger(2);
    nLawChaos = pEffect->GetInteger(3);
    if (nValue < 0)
    {
        return 1;
    }
    return pObject->AsSWSCreature() == NULL;
}
// PC 0x0052FF80 GOG 0x00531CE0 Xbox 0x002138D0
int CSWSEffectListHandler::OnApplySkillDecrease(CSWSObject* pObject,
                                                CGameEffect* pEffect,
                                                BOOL bLoadingModule)
{
    int nSkill;
    int nValue;
    int nRace;
    int nLawChaos;
    CSWSCreature* pCreator;
    CSWSCreatureStats* pStats;
    OBJECT_ID oidCreator;

    nSkill = pEffect->GetInteger(0);
    nValue = pEffect->GetInteger(1);
    nRace = pEffect->GetInteger(2);
    nLawChaos = pEffect->GetInteger(3);
    if (nValue < 0 || pObject->m_bPlotObject ||
        pObject->AsSWSCreature() == NULL)
    {
        return 1;
    }
    oidCreator = pEffect->m_oidCreator;
    pCreator =
        g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(oidCreator);
    pStats = pObject->AsSWSCreature()->m_pStats;
    return pStats->GetEffectImmunity(IMMUNITY_TYPE_SKILL_DECREASE, pCreator) != 0;
}
// PC 0x00530010 GOG 0x00531D70 Xbox 0x00213960
int CSWSEffectListHandler::OnApplyHitPointChangeWhenDying(CSWSObject* pObject,
                                                        CGameEffect* pEffect,
                                                        BOOL bLoadingModule)
{
    CGameEffect* pDyingEffect;

    if (pObject->AsSWSCreature() == NULL ||
        !pObject->AsSWSCreature()->m_pStats->GetIsPC())
    {
        return 1;
    }

    if ((pEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
            CGameEffect::DURATION_TYPE_INSTANTANEOUS &&
        pEffect->GetFloat(0) >= 0.1f)
    {
        pDyingEffect = new CGameEffect(1);
        pDyingEffect->SetCreator(pEffect->m_oidCreator);
        pDyingEffect->m_nType = EFFECT_HITPOINTCHANGEWHENDYING;
        pDyingEffect->m_nSubType =
            CGameEffect::DURATION_TYPE_TEMPORARY |
            (pDyingEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
        pDyingEffect->SetFloat(0, pEffect->GetFloat(0));
        pDyingEffect->m_fDuration = fabs(6.0f / pEffect->GetFloat(0));
        pObject->ApplyEffect(pDyingEffect, bLoadingModule, FALSE);
    }
    return 0;
}
// PC 0x00530150 GOG 0x00531EB0 Xbox 0x00213A60
int CSWSEffectListHandler::OnRemoveHitPointChangeWhenDying(CSWSObject* pObject,
                                                         CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CGameEffect* pNewEffect;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        if (pCreature->GetStats()->GetIsPC())
        {
            if (pEffect->GetFloat(0) > 0.0f)
            {
                pCreature->SetCurrentHitPoints(pCreature->GetCurrentHitPoints(TRUE) + 1);
            }
            else
            {
                pCreature->SetCurrentHitPoints(pCreature->GetCurrentHitPoints(TRUE) - 1);
                CExoString sBLOODCOLR;
                {
                    CExoString sColumn("BLOODCOLR");
                    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                    C2DA* pAppearance = p2DArrays->m_pAppearance;
                    pAppearance->GetCExoStringEntry(
                        pCreature->m_cAppearanceInfo.m_nAppearance, sColumn, &sBLOODCOLR);
                }
                pNewEffect = new CGameEffect(1);
                pNewEffect->m_nType = EFFECT_VISUALEFFECT;
                pNewEffect->m_nSubType =
                    CGameEffect::DURATION_TYPE_INSTANTANEOUS |
                    (pNewEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
                if (sBLOODCOLR == "R")
                {
                    pNewEffect->SetInteger(0, VFX_BLOOD_RED);
                }
                else if (sBLOODCOLR == "G")
                {
                    pNewEffect->SetInteger(0, VFX_BLOOD_GREEN);
                }
                else if (sBLOODCOLR == "Y")
                {
                    pNewEffect->SetInteger(0, VFX_BLOOD_YELLOW);
                }
                pCreature->ApplyEffect(pNewEffect, FALSE, FALSE);
            }
        }
    }

    if (pCreature->GetIsPCDying())
    {
        pNewEffect = new CGameEffect(1);
        pNewEffect->SetCreator(pEffect->m_oidCreator);
        pNewEffect->m_nType = EFFECT_HITPOINTCHANGEWHENDYING;
        pNewEffect->m_nSubType =
            CGameEffect::DURATION_TYPE_TEMPORARY |
            (pNewEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
        pNewEffect->m_fDuration = pEffect->GetDuration();
        pNewEffect->SetFloat(0, pEffect->GetFloat(0));
        pObject->ApplyEffect(pNewEffect, FALSE, FALSE);
    }
    else if (pCreature->GetDead() || pCreature->GetDeadTemp())
    {
        pNewEffect = new CGameEffect(1);
        pNewEffect->m_nType = EFFECT_DEATH;
        pNewEffect->m_nSubType =
            CGameEffect::DURATION_TYPE_INSTANTANEOUS |
            (pNewEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
        pNewEffect->SetCreator(pEffect->m_oidCreator);
        pNewEffect->SetInteger(0, 0);
        pNewEffect->SetInteger(1, 1);
        pCreature->ApplyEffect(pNewEffect, FALSE, FALSE);
    }
    return 1;
}
// PC 0x005303C0 GOG 0x00532120 Xbox 0x00213C70
int CSWSEffectListHandler::OnApplySpecialWalkAnimation(CSWSObject* pObject,
                                                       CGameEffect* pEffect,
                                                       BOOL bLoadingModule)
{
    char nAnimation;

    nAnimation = pEffect->GetInteger(0);
    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature()->m_nSpecialWalkAnimation = nAnimation;
        return 0;
    }
    return 1;
}
// PC 0x00530400 GOG 0x00532160 Xbox 0x00213CB0
int CSWSEffectListHandler::OnRemoveDisguise(CSWSObject* pObject,
                                             CGameEffect* pEffect)
{
    CSWSCreature* pCreature;

    pCreature = pObject->AsSWSCreature();
    if (pCreature == NULL)
    {
        return 1;
    }
    if (!((CSWSObject*)pCreature)->GetDead() || pCreature->m_nAreaWaitState != 0 ||
        !pCreature->m_bDestroyable)
    {
        if (pEffect->GetInteger(1) == 0)
        {
            pEffect->SetInteger(1, 1);
            pEffect->m_nSubType =
                CGameEffect::DURATION_TYPE_TEMPORARY |
                (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
            pEffect->m_fDuration = 0.0f;
            pCreature->UnDisguise(pEffect);
        }
        else
        {
            pCreature->UnDisguise(pEffect);
        }
    }
    return 1;
}
// PC 0x00530480 GOG 0x005321E0 Xbox 0x00213D30
int CSWSEffectListHandler::OnApplyTimestop(CSWSObject* pObject,
                                           CGameEffect* pEffect,
                                           BOOL bLoadingModule)
{
    float fDuration;
    unsigned long nDurationDay;
    unsigned long nDurationTime;
    unsigned long nCurrentDay;
    unsigned long nCurrentTime;
    unsigned long nExpireDay;
    unsigned long nExpireTime;
    OBJECT_ID oidObject;
    int nIndex;

    if (!g_pAppManager->GetServerExoApp()->GetActivePauseState())
    {
        g_pAppManager->GetServerExoApp()->AddToExclusionList(pObject->m_nId,
                                                             1);
        g_pAppManager->GetServerExoApp()->TogglePauseState(1);
    }
    else if (g_pAppManager->GetServerExoApp()->GetActivePauseState() == 1)
    {
        fDuration = pEffect->m_fDuration;
        nDurationDay = g_pAppManager->GetServerExoApp()->GetWorldTimer()
                           ->GetCalendarDayFromSeconds(fDuration);
        fDuration = pEffect->m_fDuration;
        nDurationTime = g_pAppManager->GetServerExoApp()->GetWorldTimer()
                            ->GetTimeOfDayFromSeconds(fDuration);
        oidObject = pObject->m_nId;
        g_pAppManager->GetServerExoApp()->GetActiveTimer(oidObject)
            ->GetWorldTime(&nCurrentDay, &nCurrentTime);
        g_pAppManager->GetServerExoApp()->GetWorldTimer()->AddWorldTimes(
            nCurrentDay, nCurrentTime, nDurationDay, nDurationTime,
            &nExpireDay, &nExpireTime);
        for (nIndex = 0; nIndex < pObject->m_appliedEffects.num; nIndex++)
        {
            if (pObject->m_appliedEffects.element[nIndex]->m_nType ==
                EFFECT_TIMESTOP)
            {
                pObject->m_appliedEffects.element[nIndex]->SetExpiryTime(
                    nExpireDay, nExpireTime);
                return 1;
            }
        }
    }
    return 0;
}
// PC 0x005305D0 GOG 0x00532330 Xbox 0x00213E80
int CSWSEffectListHandler::OnRemoveTimestop(CSWSObject* pObject,
                                            CGameEffect* pEffect)
{
    g_pAppManager->m_pServerExoApp->TogglePauseState(1);
    g_pAppManager->m_pServerExoApp->RemoveFromExclusionList(pObject->m_nId,
                                                            1);
    return 1;
}
// PC 0x00530600 GOG 0x00532360 Xbox 0x00213EB0
int CSWSEffectListHandler::OnApplyRacialType(CSWSObject* pObject,
                                             CGameEffect* pEffect,
                                             BOOL bLoadingModule)
{
    if (pObject->AsSWSCreature() == NULL)
    {
        return 1;
    }
    return &g_pRules->m_lstRaces[(unsigned short)pEffect->GetInteger(0)] == NULL;
}
// PC 0x00530640 GOG 0x005323A0 Xbox 0x00213EF0
int CSWSEffectListHandler::OnApplySeeInvisible(CSWSObject* pObject,
                                               CGameEffect* pEffect,
                                               BOOL bLoadingModule)
{
    CSWSCreature* pCreature;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        pCreature->m_nVisionType |= CSWSCreature::VISION_SEE_INVISIBLE;
    }
    return 0;
}
// PC 0x00530670 GOG 0x005323D0 Xbox 0x00213F20
int CSWSEffectListHandler::OnApplyBlindness(CSWSObject* pObject,
                                           CGameEffect* pEffect,
                                           BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSCreature* pCreator;
    CSWCCMessageData* pMessageData;
    CSWCCMessageData* pCreatorMessageData;
    CGameEffect* pMissChanceEffect;
    CGameEffect* pVisionEffect;
    CGameEffect* pVisualEffect;
    int nBlindness;
    int nMissChanceType;
    BOOL bPlot;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        nBlindness = pEffect->GetInteger(0);
        if (pCreature == NULL ||
            (nBlindness != CSWSCreature::VISION_BLIND &&
             nBlindness != CSWSCreature::VISION_DARKNESS))
        {
            return 1;
        }
        OBJECT_ID oidCreator = pEffect->m_oidCreator;
        pCreator = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
            oidCreator);
        if (nBlindness == CSWSCreature::VISION_BLIND &&
            pCreature->m_pStats->GetEffectImmunity(
                CSWSCreatureStats::IMMUNITY_TYPE_BLINDNESS, pCreator))
        {
            pMessageData = new CSWCCMessageData;
            pMessageData->SetObjectID(0, pObject->GetId());
            if (pCreator != NULL)
            {
                pCreatorMessageData = new CSWCCMessageData;
                pMessageData->CopyTo(pCreatorMessageData);
                pCreator->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_BLINDNESS_IMMUNITY,
                    pCreatorMessageData);
            }
            pObject->AsSWSCreature()->SendFeedbackMessage(
                CSWSCreature::FEEDBACK_BLINDNESS_IMMUNITY, pMessageData);
            return 1;
        }
        bPlot = pCreature->m_bPlotObject;
        if (bPlot)
        {
            return 1;
        }
        if (nBlindness == CSWSCreature::VISION_DARKNESS)
        {
            nMissChanceType = MISS_CHANCE_TYPE_DARKNESS;
        }
        else
        {
            nMissChanceType = MISS_CHANCE_TYPE_NORMAL;
        }
        if (nBlindness != CSWSCreature::VISION_BLIND)
        {
            if (nBlindness != CSWSCreature::VISION_DARKNESS)
            {
                return 0;
            }
            if (pCreature->m_nVisionType & CSWSCreature::VISION_ULTRAVISION)
            {
                return 0;
            }
            if (pCreature->m_nVisionType & CSWSCreature::VISION_TRUESEEING)
            {
                return 0;
            }
        }
        pMissChanceEffect = new CGameEffect(pEffect);
        pMissChanceEffect->m_nType = EFFECT_MISS_CHANCE;
        pMissChanceEffect->SetInteger(0, BLINDNESS_MISS_CHANCE_PERCENT);
        pMissChanceEffect->SetInteger(1, nMissChanceType);
        pCreature->ApplyEffect(pMissChanceEffect, bLoadingModule, FALSE);
        pVisionEffect = new CGameEffect(pEffect);
        pVisionEffect->m_nType = EFFECT_VISION;
        pVisionEffect->SetInteger(0, VISION_EFFECT_TYPE_BLIND);
        pCreature->ApplyEffect(pVisionEffect, bLoadingModule, FALSE);
        pVisualEffect = new CGameEffect(pEffect);
        pVisualEffect->m_nType = EFFECT_VISUALEFFECT;
        pVisualEffect->SetInteger(0, VFX_ARD_LIGHT_BLIND);
        pCreature->ApplyEffect(pVisualEffect, bLoadingModule, FALSE);
        pCreature->m_nVisionType |= nBlindness;
    }
    return 0;
}
// PC 0x00530900 GOG 0x00532660 Xbox 0x00214130
int CSWSEffectListHandler::OnApplyMissChance(CSWSObject* pObject,
                                             CGameEffect* pEffect,
                                             BOOL bLoadingModule)
{
    return pEffect->GetInteger(0) > 100 || pEffect->GetInteger(0) < 1;
}
// PC 0x00530900 GOG 0x00532660 Xbox 0x00214130
int CSWSEffectListHandler::OnApplyConcealment(CSWSObject* pObject,
                                          CGameEffect* pEffect,
                                          BOOL bLoadingModule)
{
    return pEffect->GetInteger(0) > 100 || pEffect->GetInteger(0) < 1;
}
// PC 0x00530930 GOG 0x00532690 Xbox 0x00214160
int CSWSEffectListHandler::OnApplyDarkness(CSWSObject* pObject,
                                           CGameEffect* pEffect,
                                           BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CGameEffect* pDarkEffect;
    CGameEffect* pBlindEffect;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        pDarkEffect = new CGameEffect(pEffect);
        pDarkEffect->m_nType = EFFECT_INVISIBILITY;
        pDarkEffect->SetInteger(0, INVISIBILITY_TYPE_DARKNESS);
        pDarkEffect->SetInteger(1, (unsigned char)g_pRules->m_nNumRaces);
        pCreature->ApplyEffect(pDarkEffect, bLoadingModule, FALSE);
        pBlindEffect = new CGameEffect(pEffect);
        pBlindEffect->m_nType = EFFECT_BLINDNESS;
        pBlindEffect->SetInteger(0, CSWSCreature::VISION_DARKNESS);
        pCreature->ApplyEffect(pBlindEffect, bLoadingModule, FALSE);
    }
    return 0;
}
// PC 0x00530A40 GOG 0x005327A0 Xbox 0x00214220
int CSWSEffectListHandler::OnApplyTurnResistance(CSWSObject* pObject,
                                                 CGameEffect* pEffect,
                                                 BOOL bLoadingModule)
{
    return pObject == NULL || pObject->AsSWSCreature() == NULL ||
           pObject->AsSWSCreature()->m_pStats->m_bIsPC;
}
// PC 0x00530A80 GOG 0x005327E0 Xbox 0x00214260
int CSWSEffectListHandler::OnApplyDisappearAppear(CSWSObject* pObject,
                                                  CGameEffect* pEffect,
                                                  BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CServerExoApp* pApp;
    OBJECT_ID oidTarget;
    OBJECT_ID oidCreator;
    OBJECT_ID oidSelf;
    Vector vTargetPosition(pEffect->GetFloat(0), pEffect->GetFloat(1),
                           pEffect->GetFloat(2));

    oidTarget = pEffect->GetObjectID(0);
    if (g_pAppManager->m_pServerExoApp->GetAreaByGameObjectID(oidTarget) ==
        NULL)
    {
        return 1;
    }
    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        pCreature = pObject->AsSWSCreature();
        pCreature->ClearAllActions(TRUE);
        pCreature->PacifyCreature();
        pCreature->m_oidDesiredArea = oidTarget;
        pCreature->m_vDesiredAreaLocation =
            pObject->AsSWSCreature()->m_vPosition;
        pCreature->m_bDesiredAreaUpdateComplete = FALSE;
        pCreature->m_pcCombatRound->SetPauseTimer(0, TRUE);
        pCreature->m_pcCombatRound->SetRoundPaused(TRUE, pObject->m_nId);
        pCreature->AddDisappearActions(TRUE);
        return 0;
    }
    else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
    {
        oidCreator = pEffect->m_oidCreator;
        oidSelf = pObject->m_nId;
        pApp = g_pAppManager->m_pServerExoApp;
        pApp->GetServerAIMaster()->AddEventDeltaTime(
            0, 0x7D0, oidCreator, oidSelf,
            CServerAIMaster::EVENT_REMOVE_FROM_AREA, NULL);
        return 0;
    }
    return 1;
}
// PC 0x00530BB0 GOG 0x00532910 Xbox 0x00214390
int CSWSEffectListHandler::OnRemoveDisappearAppear(CSWSObject* pObject,
                                                  CGameEffect* pEffect)
{
    Vector vTargetPosition(pEffect->GetFloat(0), pEffect->GetFloat(1),
                           pEffect->GetFloat(2));
    Vector vSafePosition;
    OBJECT_ID oidTarget = pEffect->GetObjectID(0);
    CSWSArea* pArea = g_pAppManager->GetServerExoApp()->GetAreaByGameObjectID(
        oidTarget);
    EXOXBOXASSERT(pArea);

    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        pCreature->ClearAllActions(TRUE);
        pCreature->m_pcCombatRound->SetRoundPaused(FALSE, OBJECT_INVALID);
        pCreature->m_pcCombatRound->SetPauseTimer(2000, FALSE);
        pCreature->m_pcCombatRound->SetRoundPaused(TRUE, OBJECT_INVALID);
        pCreature->AddAppearActions();
        if (pArea->ComputeSafeLocation(vTargetPosition, 20.0f,
                                      pCreature->GetPathfindInformation(), FALSE,
                                      &vSafePosition))
        {
            vSafePosition.m_fZ = pArea->ComputeHeight(vSafePosition, FALSE, NULL);
            pCreature->AddToArea(pArea, vSafePosition.m_fX, vSafePosition.m_fY,
                                 vSafePosition.m_fZ, FALSE, FALSE);
        }
        else
        {
            pEffect->SetFloat(2, pArea->ComputeHeight(vTargetPosition, FALSE, NULL));
            pCreature->AddToArea(pArea, pEffect->GetFloat(0),
                                 pEffect->GetFloat(1), pEffect->GetFloat(2),
                                 FALSE, FALSE);
        }
    }
    else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
    {
        pObject->AsSWSPlaceable()->AddToArea(
            pArea, Vector(pEffect->GetFloat(0), pEffect->GetFloat(1),
                          pEffect->GetFloat(2)), FALSE);
    }
    return 1;
}
// PC 0x00530DB0 GOG 0x00532B10 Xbox 0x00214590
int CSWSEffectListHandler::OnApplyDisappear(CSWSObject* pObject,
                                            CGameEffect* pEffect,
                                            BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CServerExoApp* pApp;
    OBJECT_ID oidCreator;
    OBJECT_ID oidSelf;

    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        pCreature = pObject->AsSWSCreature();
        pCreature->ClearAllActions(TRUE);
        pCreature->AddDisappearActions(FALSE);
    }
    else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
    {
        oidSelf = pObject->m_nId;
        oidCreator = pEffect->m_oidCreator;
        pApp = g_pAppManager->m_pServerExoApp;
        pApp->GetServerAIMaster()->AddEventDeltaTime(
            0, 2000, oidCreator, oidSelf,
            CServerAIMaster::EVENT_DESTROY_OBJECT, NULL);
    }
    return 1;
}
// PC 0x00530E30 GOG 0x00532B90 Xbox 0x00214610
int CSWSEffectListHandler::OnApplyAppear(CSWSObject* pObject,
                                       CGameEffect* pEffect,
                                       BOOL bLoadingModule)
{
    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        pCreature->ClearAllActions(TRUE);
        pCreature->AddAppearActions();
    }
    return 1;
}
// PC 0x00530E60 GOG 0x00532BC0 Xbox 0x00214640
int CSWSEffectListHandler::OnApplyNegativeLevel(CSWSObject* pObject,
                                                CGameEffect* pEffect,
                                                BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSCreature* pCreator;
    CSWCCMessageData* pMessageData;
    CSWCCMessageData* pCreatorMessageData;
    CGameEffect* pNewEffect;
    int nClass;
    int nHighestLevel;
    int nNegativeLevels;

    if (pEffect->GetInteger(0) > NEGATIVE_LEVEL_MAXIMUM)
    {
        return 1;
    }
    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        OBJECT_ID oidCreator = pEffect->m_oidCreator;
        pCreator = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
            oidCreator);
        if (pCreature->GetStats()->GetEffectImmunity(
                CSWSCreatureStats::IMMUNITY_TYPE_NEGATIVE_LEVEL, pCreator))
        {
            pMessageData = new CSWCCMessageData;
            pMessageData->SetObjectID(0, pObject->GetId());
            if (pCreator != NULL)
            {
                pCreatorMessageData = new CSWCCMessageData;
                pMessageData->CopyTo(pCreatorMessageData);
                pCreator->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_NEGATIVE_LEVEL_IMMUNITY,
                    pCreatorMessageData);
            }
            pCreature->SendFeedbackMessage(
                CSWSCreature::FEEDBACK_NEGATIVE_LEVEL_IMMUNITY, pMessageData);
            return 1;
        }

        pNewEffect = new CGameEffect(pEffect);
        pNewEffect->m_nType = EFFECT_ATTACK_DECREASE;
        pNewEffect->SetInteger(0, pEffect->GetInteger(0));
        pNewEffect->SetInteger(1, 0);
        pNewEffect->SetInteger(2, g_pRules->m_nNumRaces);
        pCreature->ApplyEffect(pNewEffect, bLoadingModule, FALSE);

        pNewEffect = new CGameEffect(pEffect);
        pNewEffect->m_nType = EFFECT_SAVING_THROW_DECREASE;
        pNewEffect->SetInteger(0, pEffect->GetInteger(0));
        pNewEffect->SetInteger(1, 0);
        pNewEffect->SetInteger(3, g_pRules->m_nNumRaces);
        pCreature->ApplyEffect(pNewEffect, bLoadingModule, FALSE);

        pNewEffect = new CGameEffect(pEffect);
        pNewEffect->m_nType = EFFECT_SKILL_DECREASE;
        pNewEffect->SetInteger(0, NEGATIVE_LEVEL_ALL_SKILLS);
        pNewEffect->SetInteger(1, pEffect->GetInteger(0));
        pNewEffect->SetInteger(2, g_pRules->m_nNumRaces);
        pCreature->ApplyEffect(pNewEffect, bLoadingModule, FALSE);

        nClass = 0;
        nHighestLevel = 0;
        for (int i = 0; i < pCreature->GetStats()->GetNumClasses(); i++)
        {
            if (pCreature->GetStats()->GetClassLevel(i, FALSE) > nHighestLevel)
            {
                nClass = i;
                nHighestLevel = pCreature->GetStats()->GetClassLevel(i, FALSE);
            }
        }
        if (nHighestLevel > 0)
        {
            nNegativeLevels = pCreature->GetStats()->GetClassNegativeLevels(nClass);
            pCreature->GetStats()->SetClassNegativeLevels(
                nClass, nNegativeLevels + pEffect->GetInteger(0));
            pEffect->SetInteger(1, nClass);
            if (pCreature->GetStats()->GetLevel(TRUE) <= 0)
            {
                pNewEffect = new CGameEffect(1);
                pNewEffect->m_nType = EFFECT_DEATH;
                pNewEffect->m_nSubType =
                    CGameEffect::DURATION_TYPE_INSTANTANEOUS |
                    (pNewEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
                pNewEffect->SetInteger(0, 1);
                pNewEffect->SetInteger(1, 1);
                oidCreator = pEffect->m_oidCreator;
                pNewEffect->SetCreator(oidCreator);
                pCreature->ApplyEffect(pNewEffect, bLoadingModule, FALSE);
            }
        }
        if (pCreator != NULL)
        {
            pNewEffect = new CGameEffect(1);
            pNewEffect->m_nSubType =
                CGameEffect::DURATION_TYPE_PERMANENT |
                (pNewEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
            pNewEffect->m_nType = EFFECT_TEMPORARY_HITPOINTS;
            pNewEffect->SetInteger(0, pEffect->GetInteger(0) * NEGATIVE_LEVEL_HITPOINTS);
            pCreator->ApplyEffect(pNewEffect, bLoadingModule, FALSE);
        }
    }
    return 0;
}
// PC 0x005312B0 GOG 0x00533010 Xbox 0x002149E0
int CSWSEffectListHandler::OnRemoveNegativeLevel(CSWSObject* pObject,
                                                 CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CSWSCreatureStats* pStats;
    int nClass;
    int nLevels;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        nClass = pEffect->GetInteger(1);
        nLevels = pCreature->m_pStats->GetClassNegativeLevels(nClass);
        pStats = pCreature->m_pStats;
        pStats->SetClassNegativeLevels(nClass,
                                       nLevels - pEffect->GetInteger(0));
    }
    return 1;
}
// PC 0x00531310 GOG 0x00533070 Xbox 0x00214A40
int CSWSEffectListHandler::OnApplyWounding(CSWSObject* pObject,
                                           CGameEffect* pEffect,
                                           BOOL bLoadingModule)
{
    CGameEffect* pWoundEffect;

    if (pObject->AsSWSCreature() == NULL ||
        (pEffect->m_nSubType & CGameEffect::DURATION_MASK) !=
            CGameEffect::DURATION_TYPE_INSTANTANEOUS)
    {
        return 1;
    }
    pWoundEffect = new CGameEffect(1);
    pWoundEffect->SetCreator(pEffect->m_oidCreator);
    pWoundEffect->m_nType = EFFECT_WOUNDING;
    pWoundEffect->m_nSubType =
        CGameEffect::DURATION_TYPE_TEMPORARY |
        (pWoundEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
    pWoundEffect->m_fDuration = 6.0f;
    pObject->ApplyEffect(pWoundEffect, bLoadingModule, FALSE);
    return 0;
}
// PC 0x00531400 GOG 0x00533160 Xbox 0x00214AE0
int CSWSEffectListHandler::OnRemoveWounding(CSWSObject* pObject,
                                            CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    BOOL bDead;
    BOOL bDeadTemp;
    CGameEffect* pBloodEffect;
    CGameEffect* pDeathEffect;
    CGameEffect* pWoundEffect;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        pCreature->GetIsPCDying();
        bDead = pCreature->GetDead();
        bDeadTemp = pCreature->GetDeadTemp();
        pCreature->SetCurrentHitPoints(pCreature->GetCurrentHitPoints(TRUE) - 1);

        CExoString sBloodColor;
        g_pRules->Get2DArrays()->GetAppearance()->GetCExoStringEntry(
            pCreature->m_cAppearanceInfo.m_nAppearance, "BLOODCOLR", &sBloodColor);
        pBloodEffect = new CGameEffect(1);
        pBloodEffect->m_nType = EFFECT_VISUALEFFECT;
        pBloodEffect->m_nSubType =
            CGameEffect::DURATION_TYPE_INSTANTANEOUS |
            (pBloodEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
        if (sBloodColor == "R")
        {
            pBloodEffect->SetInteger(0, VFX_BLOOD_RED);
        }
        else if (sBloodColor == "G")
        {
            pBloodEffect->SetInteger(0, VFX_BLOOD_GREEN);
        }
        else if (sBloodColor == "Y")
        {
            pBloodEffect->SetInteger(0, VFX_BLOOD_YELLOW);
        }
        pCreature->ApplyEffect(pBloodEffect, FALSE, FALSE);

        if ((!bDead && pCreature->GetDead()) ||
            (!bDeadTemp && pCreature->GetDeadTemp()))
        {
            pDeathEffect = new CGameEffect(1);
            pDeathEffect->m_nType = EFFECT_DEATH;
            pDeathEffect->m_nSubType =
                CGameEffect::DURATION_TYPE_INSTANTANEOUS |
                (pDeathEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
            pDeathEffect->SetCreator(pEffect->GetCreator());
            pDeathEffect->SetInteger(0, 0);
            pDeathEffect->SetInteger(1, 1);
            pCreature->ApplyEffect(pDeathEffect, FALSE, FALSE);
        }
        else
        {
            pWoundEffect = new CGameEffect(1);
            pWoundEffect->SetCreator(pEffect->GetCreator());
            pWoundEffect->m_nType = EFFECT_WOUNDING;
            pWoundEffect->m_nSubType =
                CGameEffect::DURATION_TYPE_TEMPORARY |
                (pWoundEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
            pWoundEffect->m_fDuration = 6.0f;
            pObject->ApplyEffect(pWoundEffect, FALSE, FALSE);
        }
    }
    return 1;
}
// PC 0x005316C0 GOG 0x00533420 Xbox 0x00214D50
int CSWSEffectListHandler::OnApplyVampiricRegeneration(CSWSObject* pObject,
                                                       CGameEffect* pEffect,
                                                       BOOL bLoadingModule)
{
    CSWSCreature* pCreator;
    CGameEffect* pHealEffect;
    int nDamage;
    int nMaximum;

    pHealEffect = NULL;
    pCreator = g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
        pEffect->m_oidCreator);
    if (pCreator != NULL)
    {
        nDamage = pEffect->GetInteger(0);
        nMaximum = pEffect->GetInteger(1);
        pHealEffect = new CGameEffect(1);
        pHealEffect->m_nType = EFFECT_HEAL;
        pHealEffect->m_nSubType =
            CGameEffect::DURATION_TYPE_INSTANTANEOUS |
            (pHealEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
        pHealEffect->SetCreator(pEffect->m_oidCreator);
        if (nMaximum < nDamage)
        {
            nDamage = nMaximum;
        }
        pHealEffect->SetInteger(0, nDamage);
        pCreator->ApplyEffect(pHealEffect, bLoadingModule, FALSE);
    }
    return 1;
}
// PC 0x005317B0 GOG 0x00533510 Xbox 0x00214E00
int CSWSEffectListHandler::OnApplyTemporaryForce(CSWSObject* pObject,
                                                 CGameEffect* pEffect,
                                                 BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSCreatureStats* pStats;
    short nTemporaryForcePoints;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        pStats = pCreature->m_pStats;
        if (pStats != NULL)
        {
            nTemporaryForcePoints = pStats->m_nTemporaryForcePoints;
            pStats->m_nTemporaryForcePoints =
                nTemporaryForcePoints + pEffect->GetInteger(0);
        }
    }
    return 0;
}
// PC 0x005317F0 GOG 0x00533550 Xbox 0x00214E40
int CSWSEffectListHandler::OnRemoveTemporaryForce(CSWSObject* pObject,
                                                  CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CSWSCreatureStats* pStats;
    short nTemporaryForcePoints;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        pStats = pCreature->m_pStats;
        if (pStats != NULL)
        {
            nTemporaryForcePoints = pStats->m_nTemporaryForcePoints;
            pStats->m_nTemporaryForcePoints =
                nTemporaryForcePoints - pEffect->GetInteger(0);
        }
    }
    return 1;
}
// PC 0x00531830 GOG 0x00533590 Xbox 0x00214E80
int CSWSEffectListHandler::OnApplyForceDrain(CSWSObject* pObject,
                                             CGameEffect* pEffect,
                                             BOOL bLoadingModule)
{
    CSWSCreatureStats* pStats;
    int nDrain;

    nDrain = pEffect->GetInteger(0);
    if (pObject->AsSWSCreature() != NULL)
    {
        pStats = pObject->AsSWSCreature()->m_pStats;
        pStats->m_nCurrentForcePoints =
            (short)(pStats->m_nTemporaryForcePoints +
                    pStats->m_nCurrentForcePoints) -
                        nDrain <
                    0
                ? 0
                : (short)(pStats->m_nTemporaryForcePoints +
                          pStats->m_nCurrentForcePoints) -
                      nDrain;
    }
    return 1;
}
// PC 0x00531890 GOG 0x005335F0 Xbox 0x00214EE0
int CSWSEffectListHandler::OnRemoveDroidStun(CSWSObject* pObject,
                                                  CGameEffect* pEffect)
{
    pObject->AsSWSCreature();
    return 1;
}
// PC 0x005318B0 GOG 0x00533610 Xbox 0x00214F00
int CSWSEffectListHandler::OnApplyForceJump(CSWSObject* pObject,
                                           CGameEffect* pEffect,
                                           BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSCreature* pTarget;
    CGameEffect* pJumpEffect;
    CGameEffect* pVisualEffect;
    CServerExoApp* pApp;
    OBJECT_ID oidCreature;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        pApp = g_pAppManager->GetServerExoApp();
        pTarget = pApp->GetCreatureByGameObjectID(pEffect->GetObjectID(0));
        if (pTarget != NULL)
        {
            pCreature->SetLockOrientationToObject(pTarget->GetId(), FALSE);
            pJumpEffect = new CGameEffect(pEffect);
            pJumpEffect->m_nType = EFFECT_FORCEJUMPDELAYED;
            pJumpEffect->m_nSubType =
                CGameEffect::DURATION_TYPE_TEMPORARY |
                (pJumpEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
            pJumpEffect->SetObjectID(0, pTarget->GetId());
            oidCreature = pCreature->GetId();
            pApp = g_pAppManager->GetServerExoApp();
            pApp->GetServerAIMaster()->AddEventDeltaTime(
                0, FORCE_JUMP_TIME_DELTA, oidCreature, oidCreature,
                CServerAIMaster::EVENT_APPLY_EFFECT, pJumpEffect);
            pVisualEffect = new CGameEffect(pEffect);
            pVisualEffect->m_nType = EFFECT_VISUALEFFECT;
            pVisualEffect->m_nSubType =
                CGameEffect::DURATION_TYPE_INSTANTANEOUS |
                (pVisualEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
            pVisualEffect->SetInteger(0, VFX_IMP_FORCE_JUMP_ADVANCED);
            pCreature->ApplyEffect(pVisualEffect, FALSE, FALSE);
        }
    }
    return 0;
}
// PC 0x00531A10 GOG 0x00533770 Xbox 0x00215030
int CSWSEffectListHandler::OnApplyForceJumpDelayed(CSWSObject* pObject,
                                                 CGameEffect* pEffect,
                                                 BOOL bLoadingModule)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        CServerExoApp* pApp = g_pAppManager->GetServerExoApp();
        CSWSCreature* pTarget = pApp->GetCreatureByGameObjectID(
            pEffect->GetObjectID(0));
        if (pTarget != NULL)
        {
            pCreature->SetLockOrientationToObject(pTarget->GetId(), FALSE);
            Vector vDirection = normalize(pTarget->m_vPosition -
                                          pCreature->m_vPosition);
            Vector vDestination = pTarget->m_vPosition - vDirection *
                pCreature->DesiredAttackRange(pTarget->GetId(), 1);
            if (!g_pAppManager->GetServerExoApp()->TestSafeLocation(
                    pTarget->GetId(), vDestination))
            {
                CSWSCombatRound* pCombatRound = pCreature->m_pcCombatRound;
                BOOL bEngaged = pCombatRound->m_bEngaged;
                Vector vTargetDestination = pTarget->m_vPosition + vDirection *
                    pCreature->DesiredAttackRange(pTarget->GetId(), bEngaged);
                vDestination = pTarget->m_vPosition;
                if (pTarget->GetPathfindInformation()->m_nWayPointCount != 0)
                {
                    float* pOldWayPoints = pTarget->GetPathfindInformation()->m_pWayPoints;
                    pTarget->GetPathfindInformation()->m_pWayPoints = NULL;
                    delete pOldWayPoints;
                }
                float* pTargetWayPoints = new float[4];
                pTargetWayPoints[0] = pTarget->m_vPosition.m_fX;
                pTargetWayPoints[1] = pTarget->m_vPosition.m_fY;
                pTargetWayPoints[2] = vTargetDestination.m_fX;
                pTargetWayPoints[3] = vTargetDestination.m_fY;
                OBJECT_ID oidArea = pTarget->m_oidArea;
                pTarget->AddMoveToPointActionToFront(
                    CSWSObject::ACTION_GROUP_NEW, vTargetDestination,
                    oidArea, OBJECT_INVALID, FALSE, 0.0f, 0.0f,
                    FALSE, 0, 0, FALSE, FALSE, FALSE, Vector(), 0, 0, FALSE);
                pTarget->m_nAnimationState = CSWSCreature::ANIMATION_STATE_FORCE_JUMP_TARGET;
                pTarget->GetPathfindInformation()->m_nWayPointCount = 4;
                pTarget->GetPathfindInformation()->m_pWayPoints = pTargetWayPoints;
                pTarget->GetPathfindInformation()->m_nCurrentWayPoint = 0;
                pTarget->WalkUpdateLocation_QuickWalk(TRUE);
                CGameEffect* pStateEffect = new CGameEffect(pEffect);
                pStateEffect->m_nType = EFFECT_SETSTATE;
                pStateEffect->m_nSubType = CGameEffect::DURATION_TYPE_TEMPORARY |
                    (pStateEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
                pStateEffect->SetInteger(0, STATE_FORCE_JUMP_TARGET);
                pTarget->ApplyEffect(pStateEffect, FALSE, FALSE);
            }
            if (pCreature->GetPathfindInformation()->m_nWayPointCount != 0)
            {
                float* pOldWayPoints = pCreature->GetPathfindInformation()->m_pWayPoints;
                pCreature->GetPathfindInformation()->m_pWayPoints = NULL;
                delete pOldWayPoints;
            }
            float* pWayPoints = new float[4];
            pWayPoints[0] = pCreature->m_vPosition.m_fX;
            pWayPoints[1] = pCreature->m_vPosition.m_fY;
            pWayPoints[2] = vDestination.m_fX;
            pWayPoints[3] = vDestination.m_fY;
            pCreature->GetPathfindInformation()->m_nWayPointCount = 4;
            pCreature->GetPathfindInformation()->m_pWayPoints = pWayPoints;
            pCreature->GetPathfindInformation()->m_nCurrentWayPoint = 0;
            pCreature->m_nAnimationState = CSWSCreature::ANIMATION_STATE_FORCE_JUMP;
            pCreature->WalkUpdateLocation_QuickWalk(TRUE);
        }
    }
    return 0;
}
// PC 0x00531D70 GOG 0x00533AD0 Xbox 0x002153B0
int CSWSEffectListHandler::OnRemoveForcePush(CSWSObject* pObject,
                                             CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CGameEffect* pPushEffect;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        pCreature->SetLockOrientationToObject(OBJECT_INVALID, FALSE);
        pPushEffect = new CGameEffect(1);
        pPushEffect->m_nSubType =
            CGameEffect::DURATION_TYPE_TEMPORARY |
            (pPushEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
        pPushEffect->m_fDuration = 2.55f;
        pPushEffect->SetCreator(pPushEffect->m_oidCreator);
        pPushEffect->m_nType = EFFECT_SET_AI_STATE;
        pPushEffect->SetInteger(0, -351);
        pCreature->ApplyEffect(pPushEffect, FALSE, FALSE);
    }
    return 1;
}
// PC 0x00531E40 GOG 0x00533BA0 Xbox 0x00215450
int CSWSEffectListHandler::OnApplyDamageForcePoints(CSWSObject* pObject,
                                                    CGameEffect* pEffect,
                                                    BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    int nForcePoints;
    int nDamage;

    nForcePoints = 0;
    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL && pCreature->m_pStats != NULL)
    {
        nDamage = pEffect->GetInteger(0);
        if (pCreature->m_pStats->GetCurrentForcePoints() > nDamage)
        {
            nForcePoints =
                pCreature->m_pStats->GetCurrentForcePoints() - nDamage;
        }
        pCreature->m_pStats->m_nCurrentForcePoints = nForcePoints;
    }
    return 1;
}
// PC 0x00531EB0 GOG 0x00533C10 Xbox 0x002154C0
int CSWSEffectListHandler::OnApplyHealForcePoints(CSWSObject* pObject,
                                                  CGameEffect* pEffect,
                                                  BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    int nForcePoints;
    int nHeal;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL && pCreature->m_pStats != NULL)
    {
        nHeal = pEffect->GetInteger(0);
        nForcePoints = nHeal + pCreature->m_pStats->GetCurrentForcePoints();
        if (nForcePoints > pCreature->GetMaxForcePoints())
        {
            nForcePoints = pCreature->GetMaxForcePoints();
        }
        pCreature->GetStats()->m_nCurrentForcePoints = nForcePoints;
        CSWCCMessageData* pMessageData = new CSWCCMessageData;
        pMessageData->SetObjectID(0, pCreature->m_nId);
        pMessageData->SetInteger(0, nHeal);
        pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_FORCE_POINTS_REGAINED,
                                       pMessageData);
    }
    return 1;
}
// PC 0x00531FA0 GOG 0x00533D00 Xbox 0x00215580
int CSWSEffectListHandler::OnApplyBodyFuel(CSWSObject* pObject,
                                           CGameEffect* pEffect,
                                           BOOL bLoadingModule)
{
    CSWSCreature* pCreature;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        pCreature->m_bBodyFuel = TRUE;
    }
    return 0;
}
// PC 0x00531FC0 GOG 0x00533D20 Xbox 0x002155A0
int CSWSEffectListHandler::OnRemoveBodyFuel(CSWSObject* pObject,
                                            CGameEffect* pEffect)
{
    CSWSCreature* pCreature;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        pCreature->m_bBodyFuel = FALSE;
    }
    return 1;
}
// PC 0x00531FE0 GOG 0x00533D40 Xbox 0x002136F0
int CSWSEffectListHandler::OnApplyEffectImmunity(CSWSObject* pObject,
                                                 CGameEffect* pEffect,
                                                 BOOL bLoadingModule)
{
    pObject->AsSWSCreature();
    return 0;
}
// PC 0x00531FE0 GOG 0x00533D40 Xbox 0x002136F0
int CSWSEffectListHandler::OnApplyDroidStun(CSWSObject* pObject,
                                            CGameEffect* pEffect,
                                            BOOL bLoadingModule)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    return 0;
}
// PC 0x00531FE0 GOG 0x00533D40 Xbox 0x002136F0
int CSWSEffectListHandler::OnApplyWhirlWind(CSWSObject* pObject,
                                            CGameEffect* pEffect,
                                            BOOL bLoadingModule)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    return 0;
}
// PC 0x00531FE0 GOG 0x00533D40 Xbox 0x002136F0
int CSWSEffectListHandler::OnApplyBlasterDeflectionIncrease(CSWSObject* pObject,
                                                            CGameEffect* pEffect,
                                                            BOOL bLoadingModule)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    return 0;
}
// PC 0x00531FE0 GOG 0x00533D40 Xbox 0x002136F0
int CSWSEffectListHandler::OnApplyBlasterDeflectionDecrease(CSWSObject* pObject,
                                                            CGameEffect* pEffect,
                                                            BOOL bLoadingModule)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    return 0;
}
// PC 0x00531FE0 GOG 0x00533D40 Xbox 0x002136F0
int CSWSEffectListHandler::OnApplyHorrified(CSWSObject* pObject,
                                            CGameEffect* pEffect,
                                            BOOL bLoadingModule)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    return 0;
}
// PC 0x00531FE0 GOG 0x00533D40 Xbox 0x002136F0
int CSWSEffectListHandler::OnApplyChoke(CSWSObject* pObject,
                                        CGameEffect* pEffect,
                                        BOOL bLoadingModule)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    return 0;
}
// PC 0x00531FE0 GOG 0x00533D40 Xbox 0x002136F0
int CSWSEffectListHandler::OnApplyPsychicStatic(CSWSObject* pObject,
                                                CGameEffect* pEffect,
                                                BOOL bLoadingModule)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    return 0;
}
// PC 0x00531FF0 GOG 0x00533D50 Xbox 0x002155C0
int CSWSEffectListHandler::OnApplyLightsaberThrow(CSWSObject* pObject,
                                                  CGameEffect* pEffect,
                                                  BOOL bLoadingModule)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        if (!pCreature->m_pStats->HasSpell(0, CSWSpell::FORCE_POWER_FORCE_REPULSION, FALSE) &&
            !pCreature->m_pStats->HasSpell(0, CSWSpell::FORCE_POWER_FORCE_REDIRECTION, FALSE))
        {
            pCreature->m_bLightsaberThrow = TRUE;
        }
        CSWInventory* pInventory = pCreature->m_pInventory;
        if (pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND) != NULL)
        {
            OBJECT_ID oidTargets[LIGHTSABER_THROW_ROUTE_LENGTH];
            oidTargets[0] = pObject->GetId();
            oidTargets[1] = pEffect->GetObjectID(0);
            oidTargets[2] = pEffect->GetObjectID(1);
            oidTargets[3] = pEffect->GetObjectID(2);
            CSWSpell* pSpell;
            if (pEffect->GetInteger(0))
                pSpell = g_pRules->m_pSpellArray->GetSpell(
                    CSWSpell::FORCE_POWER_LIGHT_SABER_THROW_ADVANCED);
            else
                pSpell = g_pRules->m_pSpellArray->GetSpell(
                    CSWSpell::FORCE_POWER_LIGHT_SABER_THROW);

            int nCastTime = pSpell->m_nCastTime;
            CGameObject* pTargets[LIGHTSABER_THROW_ROUTE_LENGTH];
            pTargets[0] = NULL;
            if (oidTargets[0] != OBJECT_INVALID)
                pTargets[0] = g_pAppManager->GetServerExoApp()->GetGameObject(oidTargets[0]);
            pTargets[1] = NULL;
            if (oidTargets[0] != OBJECT_INVALID)
                pTargets[1] = g_pAppManager->GetServerExoApp()->GetGameObject(oidTargets[1]);
            pTargets[2] = NULL;
            if (oidTargets[0] != OBJECT_INVALID)
                pTargets[2] = g_pAppManager->GetServerExoApp()->GetGameObject(oidTargets[2]);
            pTargets[3] = NULL;
            if (oidTargets[0] != OBJECT_INVALID)
                pTargets[3] = g_pAppManager->GetServerExoApp()->GetGameObject(oidTargets[3]);

            float fDistance = 0.0f;
            float fReturnDistance = 0.0f;
            if (pTargets[1] != NULL)
            {
                CSWSObject* pToObject = pTargets[1]->AsSWSObject();
                CSWSObject* pFromObject = pTargets[0]->AsSWSObject();
                fReturnDistance = magnitude(Vector(pFromObject->m_vPosition.m_fX - pToObject->m_vPosition.m_fX,
                                     pFromObject->m_vPosition.m_fY - pToObject->m_vPosition.m_fY,
                                     pFromObject->m_vPosition.m_fZ - pToObject->m_vPosition.m_fZ));
                fDistance += fReturnDistance;
                if (pTargets[2] != NULL)
                {
                    CSWSObject* pToObject = pTargets[2]->AsSWSObject();
                    CSWSObject* pFromObject = pTargets[1]->AsSWSObject();
                    fDistance += magnitude(Vector(pFromObject->m_vPosition.m_fX - pToObject->m_vPosition.m_fX,
                                     pFromObject->m_vPosition.m_fY - pToObject->m_vPosition.m_fY,
                                     pFromObject->m_vPosition.m_fZ - pToObject->m_vPosition.m_fZ));
                    pToObject = pTargets[2]->AsSWSObject();
                    pFromObject = pTargets[0]->AsSWSObject();
                    fReturnDistance = magnitude(Vector(pFromObject->m_vPosition.m_fX - pToObject->m_vPosition.m_fX,
                                     pFromObject->m_vPosition.m_fY - pToObject->m_vPosition.m_fY,
                                     pFromObject->m_vPosition.m_fZ - pToObject->m_vPosition.m_fZ));
                }
            }
            if (pTargets[2] != NULL && pTargets[3] != NULL)
            {
                CSWSObject* pToObject = pTargets[3]->AsSWSObject();
                CSWSObject* pFromObject = pTargets[2]->AsSWSObject();
                fDistance += magnitude(Vector(pFromObject->m_vPosition.m_fX - pToObject->m_vPosition.m_fX,
                                     pFromObject->m_vPosition.m_fY - pToObject->m_vPosition.m_fY,
                                     pFromObject->m_vPosition.m_fZ - pToObject->m_vPosition.m_fZ));
                pToObject = pTargets[3]->AsSWSObject();
                pFromObject = pTargets[0]->AsSWSObject();
                fReturnDistance = magnitude(Vector(pFromObject->m_vPosition.m_fX - pToObject->m_vPosition.m_fX,
                                     pFromObject->m_vPosition.m_fY - pToObject->m_vPosition.m_fY,
                                     pFromObject->m_vPosition.m_fZ - pToObject->m_vPosition.m_fZ));
            }
            int nSegment = 1;
            fDistance += fReturnDistance;
            float fThrowRate = fDistance / nCastTime *
                              (float)LIGHTSABER_THROW_TIME_SCALE;
            pCreature->m_fLightsaberThrowRate = fThrowRate;
            unsigned long nTime = 0;
            CServerAIMaster* pAIMaster = g_pAppManager->GetServerExoApp()->GetServerAIMaster();
            while (pTargets[nSegment - 1] != NULL && nSegment <= LIGHTSABER_THROW_ROUTE_LENGTH)
            {
                CGameObject* pPreviousTarget = pTargets[nSegment - 1];
                int nNextTarget;
                if (oidTargets[nSegment] == OBJECT_INVALID)
                    nNextTarget = 0;
                else
                    nNextTarget = nSegment > LIGHTSABER_THROW_TARGET_COUNT ? 0 : nSegment;
                CGameObject* pNextTarget = pTargets[nNextTarget];
                if (pPreviousTarget != NULL &&
                    pPreviousTarget->AsSWSObject() != NULL &&
                    pNextTarget != NULL && pNextTarget->AsSWSObject() != NULL)
                {
                    CGameEffect* pVisualEffect = new CGameEffect(1);
                    pVisualEffect->m_nType = EFFECT_VISUALEFFECT;
                    pVisualEffect->m_nSubType =
                        (pVisualEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                        CGameEffect::DURATION_TYPE_TEMPORARY;
                    pVisualEffect->SetInteger(0, VFX_IMP_MIRV);
                    pVisualEffect->SetInteger(2, 0);
                    OBJECT_ID oidSource = oidTargets[nSegment - 1];
                    pVisualEffect->SetObjectID(0, oidSource);
                    pVisualEffect->SetObjectID(1, pCreature->GetId());
                    CSWSObject* pNextObject = pNextTarget->AsSWSObject();
                    CSWSObject* pPreviousObject = pTargets[nSegment - 1]->AsSWSObject();
                    unsigned long nDeltaTime = (unsigned long)(magnitude(
                        pPreviousObject->m_vPosition - pNextObject->m_vPosition) /
                        fThrowRate * (float)LIGHTSABER_THROW_TIME_SCALE);
                    OBJECT_ID oidTarget = oidTargets[nNextTarget];
                    pAIMaster->AddEventDeltaTime(0, nTime, oidSource, oidTarget,
                        CServerAIMaster::EVENT_APPLY_EFFECT, pVisualEffect);
                    if (nNextTarget != 0)
                    {
                        CGameEffect* pDamageEffect = new CGameEffect(1);
                        pDamageEffect->m_nType = EFFECT_DAMAGE;
                        pDamageEffect->m_nSubType =
                            (pDamageEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                            CGameEffect::DURATION_TYPE_TEMPORARY;
                        pDamageEffect->SetCreator(oidTargets[0]);
                        pDamageEffect->SetNumIntegers(21);
                        for (int nDamageType = 0; nDamageType < APPLIED_DAMAGE_TYPE_COUNT;
                             nDamageType++)
                            pDamageEffect->SetInteger(nDamageType, -1);
                        int nDamage = g_pRules->RollDice(
                            (unsigned char)(pCreature->GetStats()->GetLevel(FALSE) * 0.5f), 6);
                        if (pNextTarget->AsSWSCreature() != NULL)
                        {
                            CSWSCreature* pTargetCreature = pNextTarget->AsSWSCreature();
                            nDamage = pTargetCreature->DoDamageResistance(
                                pCreature, nDamage, DAMAGE_FLAG_BLASTER, FALSE, FALSE, TRUE);
                            nDamage = pTargetCreature->DoDamageImmunity(
                                pCreature, nDamage, DAMAGE_FLAG_BLASTER, FALSE, FALSE);
                        }
                        pDamageEffect->SetInteger(APPLIED_DAMAGE_BLASTER, nDamage);
                        pDamageEffect->SetInteger(APPLIED_DAMAGE_BASE, nDamage);
                        pDamageEffect->SetInteger(APPLIED_DAMAGE_ANIMATION_DELAY, 0);
                        pDamageEffect->SetInteger(APPLIED_DAMAGE_MELEE, 1);
                        pDamageEffect->SetInteger(APPLIED_DAMAGE_RANGED, 1);
                        CGameEffect* pImpactEffect = new CGameEffect(1);
                        pImpactEffect->m_nType = EFFECT_VISUALEFFECT;
                        pImpactEffect->m_nSubType =
                            (pImpactEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                        pImpactEffect->SetInteger(0, VFX_IMP_MIRV_IMPACT);
                        pImpactEffect->SetInteger(2, 0);
                        pImpactEffect->SetObjectID(0, pCreature->GetId());
                        pAIMaster->AddEventDeltaTime(0, nTime + nDeltaTime,
                            oidSource, oidTarget, CServerAIMaster::EVENT_APPLY_EFFECT,
                            pDamageEffect);
                        pAIMaster->AddEventDeltaTime(0, nTime + nDeltaTime,
                            oidSource, oidTarget, CServerAIMaster::EVENT_APPLY_EFFECT,
                            pImpactEffect);
                    }
                    nTime += nDeltaTime;
                }
                nSegment++;
            }
        }
    }
    return 0;
}
// PC 0x00532700 GOG 0x00534460 Xbox 0x00215D60
int CSWSEffectListHandler::OnRemoveLightsaberThrow(CSWSObject* pObject,
                                                   CGameEffect* pEffect)
{
    CSWSCreature* pCreature;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        pCreature->m_bLightsaberThrow = FALSE;
    }
    return 1;
}
// PC 0x00532720 GOG 0x00534480 Xbox 0x00215D80
int CSWSEffectListHandler::OnApplyForceResisted(CSWSObject* pObject,
                                                CGameEffect* pEffect,
                                                BOOL bLoadingModule)
{
    CGameEffect* pResistedEffect;

    pResistedEffect = new CGameEffect(1);
    if (pResistedEffect != NULL)
    {
        pResistedEffect->m_nType = EFFECT_VISUALEFFECT;
        pResistedEffect->m_nSubType =
            CGameEffect::DURATION_TYPE_INSTANTANEOUS |
            (pResistedEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
        pResistedEffect->SetCreator(pObject->m_nId);
        pResistedEffect->SetInteger(0, 4037);
        pResistedEffect->SetObjectID(0, pEffect->GetObjectID(0));
        pObject->ApplyEffect(pResistedEffect, bLoadingModule, FALSE);
        pObject->SetAnimation(10145);
    }
    return 1;
}
// PC 0x00532800 GOG 0x00534560 Xbox 0x00215E30
int CSWSEffectListHandler::OnApplyForceFizzle(CSWSObject* pObject,
                                              CGameEffect* pEffect,
                                              BOOL bLoadingModule)
{
    CGameEffect* pFizzleEffect;

    pFizzleEffect = new CGameEffect(1);
    if (pFizzleEffect != NULL)
    {
        pFizzleEffect->m_nType = EFFECT_VISUALEFFECT;
        pFizzleEffect->m_nSubType =
            CGameEffect::DURATION_TYPE_INSTANTANEOUS |
            (pFizzleEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
        pFizzleEffect->SetInteger(0, 4036);
        pFizzleEffect->SetCreator(pObject->m_nId);
        pObject->ApplyEffect(pFizzleEffect, bLoadingModule, FALSE);
    }
    return 1;
}

// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveSpellLevelAbsorption(CSWSObject* pObject,
                                                       CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveSpellImmunity(CSWSObject* pObject,
                                                 CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveMissChance(CSWSObject* pObject,
                                             CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveEffectImmunity(CSWSObject* pObject,
                                                 CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveLight(CSWSObject* pObject,
                                        CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveSkillIncrease(CSWSObject* pObject,
                                                CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveSkillDecrease(CSWSObject* pObject,
                                                CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveRacialType(CSWSObject* pObject,
                                             CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveVision(CSWSObject* pObject,
                                         CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveTurnResistance(CSWSObject* pObject,
                                                 CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveForceJump(CSWSObject* pObject,
                                            CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveForceJumpDelayed(CSWSObject* pObject,
                                                   CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveForceShield(CSWSObject* pObject,
                                              CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemovePureGoodPowers(CSWSObject* pObject,
                                                 CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemovePureEvilPowers(CSWSObject* pObject,
                                                 CGameEffect* pEffect)
{
    return 1;
}
// PC 0x0069E520 GOG 0x0069E300 Xbox 0x00124C90
int CSWSEffectListHandler::OnApplyDamageResistance(CSWSObject* pObject,
                                                  CGameEffect* pEffect,
                                                  BOOL bLoadingModule)
{
    return 0;
}
// PC 0x0069E520 GOG 0x0069E300 Xbox 0x00124C90
int CSWSEffectListHandler::OnApplyDamageReduction(CSWSObject* pObject,
                                                 CGameEffect* pEffect,
                                                 BOOL bLoadingModule)
{
    return 0;
}
// PC 0x0069E520 GOG 0x0069E300 Xbox 0x00124C90
int CSWSEffectListHandler::OnApplySpellImmunity(CSWSObject* pObject,
                                               CGameEffect* pEffect,
                                               BOOL bLoadingModule)
{
    return 0;
}
// PC 0x0069E520 GOG 0x0069E300 Xbox 0x00124C90
int CSWSEffectListHandler::OnApplyDamageShield(CSWSObject* pObject,
                                              CGameEffect* pEffect,
                                              BOOL bLoadingModule)
{
    return 0;
}
// PC 0x0069E520 GOG 0x0069E300 Xbox 0x00124C90
int CSWSEffectListHandler::OnApplySpellLevelAbsorption(CSWSObject* pObject,
                                                      CGameEffect* pEffect,
                                                      BOOL bLoadingModule)
{
    return 0;
}
// PC 0x0069E520 GOG 0x0069E300 Xbox 0x00124C90
int CSWSEffectListHandler::OnApplyBonusSpellOfLevel(CSWSObject* pObject,
                                                   CGameEffect* pEffect,
                                                   BOOL bLoadingModule)
{
    return 0;
}
// PC 0x005328B0 GOG 0x00534610 Xbox 0x00215EC0
BOOL CSWSEffectListHandler::OnApplyPureGoodPowers(CSWSObject* pObject,
                                              CGameEffect* pEffect,
                                              BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSCreatureStats* pStats;
    CSWSPlayer* pPlayer;
    CGameEffect* pBonusEffect;
    unsigned char nClassIndex;
    unsigned char nClass;

    pCreature = pObject->AsSWSCreature();
    if (pCreature == NULL)
    {
        return TRUE;
    }
    pStats = pCreature->m_pStats;
    if (pStats == NULL)
    {
        return TRUE;
    }
    OBJECT_ID oidCreature = pCreature->m_nId;
    pPlayer = g_pAppManager->m_pServerExoApp->GetClientObjectByObjectId(
        oidCreature);
    if (pPlayer != NULL)
    {
        OBJECT_ID oidControlled = pPlayer->m_oidPCObject;
        if (oidControlled == pCreature->m_nId)
        {
            for (nClassIndex = 0; nClassIndex < pStats->m_nNumMultiClasses; nClassIndex++)
            {
                nClass = pStats->GetClass(nClassIndex);
                if (nClass == CSWClass::CCLASS_JEDICONSULAR ||
                    nClass == CSWClass::CCLASS_JEDIMASTER ||
                    nClass == CSWClass::CCLASS_SITHLORD)
                {
                    int nOldForcePoints = pCreature->GetMaxForcePoints();
                    pBonusEffect = new CGameEffect(pEffect);
                    pBonusEffect->m_nType = EFFECT_ABILITY_INCREASE;
                    pBonusEffect->SetInteger(0, CSWRules::ABILITY_WISDOM);
                    pBonusEffect->SetInteger(1, PURE_GOOD_ABILITY_BONUS);
                    pCreature->CSWSObject::ApplyEffect(pBonusEffect, 0, 0);
                    int nNewForcePoints = pCreature->GetMaxForcePoints();
                    pStats->m_nCurrentForcePoints += nNewForcePoints - nOldForcePoints;
                }
                else if (nClass == CSWClass::CCLASS_JEDIGUARDIAN ||
                         nClass == CSWClass::CCLASS_JEDIWEAPONMASTER ||
                         nClass == CSWClass::CCLASS_SITHMARAUDER)
                {
                    pBonusEffect = new CGameEffect(pEffect);
                    pBonusEffect->m_nType = EFFECT_ABILITY_INCREASE;
                    pBonusEffect->SetInteger(0, CSWRules::ABILITY_STRENGTH);
                    pBonusEffect->SetInteger(1, PURE_GOOD_ABILITY_BONUS);
                    pCreature->CSWSObject::ApplyEffect(pBonusEffect, 0, 0);
                }
                else if (nClass == CSWClass::CCLASS_JEDISENTINEL ||
                         nClass == CSWClass::CCLASS_JEDIWATCHMAN ||
                         nClass == CSWClass::CCLASS_SITHASSASSIN)
                {
                    short nOldHitPoints = pCreature->GetMaxHitPoints(FALSE);
                    pBonusEffect = new CGameEffect(pEffect);
                    pBonusEffect->m_nType = EFFECT_ABILITY_INCREASE;
                    pBonusEffect->SetInteger(0, CSWRules::ABILITY_CONSTITUTION);
                    pBonusEffect->SetInteger(1, PURE_GOOD_ABILITY_BONUS);
                    pCreature->CSWSObject::ApplyEffect(pBonusEffect, 0, 0);
                    short nHitPointsGained = pCreature->GetMaxHitPoints(FALSE) - nOldHitPoints;
                    pCreature->SetCurrentHitPoints(
                        pCreature->GetCurrentHitPoints(TRUE) + nHitPointsGained);
                }
            }
        }
    }
    pBonusEffect = new CGameEffect(pEffect);
    pBonusEffect->m_nType = EFFECT_EFFECT_ICON;
    pBonusEffect->SetInteger(0, ICON_PURE_GOOD_POWERS);
    pCreature->CSWSObject::ApplyEffect(pBonusEffect, 0, 0);
    return FALSE;
}
// PC 0x00532BC0 GOG 0x00534920 Xbox 0x00216150
BOOL CSWSEffectListHandler::OnApplyPureEvilPowers(CSWSObject* pObject,
                                                CGameEffect* pEffect,
                                                BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSCreatureStats* pStats;
    CSWSPlayer* pPlayer;
    CGameEffect* pBonusEffect;
    unsigned char nClassIndex;
    unsigned char nClass;

    pCreature = pObject->AsSWSCreature();
    if (pCreature == NULL)
    {
        return TRUE;
    }
    pStats = pCreature->m_pStats;
    if (pStats == NULL)
    {
        return TRUE;
    }
    OBJECT_ID oidCreature = pCreature->m_nId;
    pPlayer = g_pAppManager->m_pServerExoApp->GetClientObjectByObjectId(
        oidCreature);
    if (pPlayer != NULL)
    {
        OBJECT_ID oidControlled = pPlayer->m_oidPCObject;
        if (oidControlled == pCreature->m_nId)
        {
            for (nClassIndex = 0; nClassIndex < pStats->m_nNumMultiClasses; nClassIndex++)
            {
                nClass = pStats->GetClass(nClassIndex);
                if (nClass == CSWClass::CCLASS_JEDICONSULAR ||
                    nClass == CSWClass::CCLASS_SITHLORD ||
                    nClass == CSWClass::CCLASS_JEDIMASTER)
                {
                    pStats->m_nCurrentForcePoints += PURE_EVIL_FORCE_POINT_BONUS;
                }
                else if (nClass == CSWClass::CCLASS_JEDIGUARDIAN ||
                         nClass == CSWClass::CCLASS_SITHMARAUDER ||
                         nClass == CSWClass::CCLASS_JEDIWEAPONMASTER)
                {
                    pBonusEffect = new CGameEffect(pEffect);
                    pBonusEffect->m_nType = EFFECT_DAMAGE_INCREASE;
                    pBonusEffect->SetInteger(0, PURE_EVIL_DAMAGE_BONUS);
                    pBonusEffect->SetInteger(1, CSWSCreatureStats::ALIGNMENT_EVIL);
                    pBonusEffect->SetInteger(2, (unsigned char)g_pRules->m_nNumRaces);
                    pBonusEffect->SetInteger(5, DAMAGE_EFFECT_WEAPON_FIRST);
                    pCreature->CSWSObject::ApplyEffect(pBonusEffect, 0, 0);
                    pBonusEffect = new CGameEffect(pEffect);
                    pBonusEffect->m_nType = EFFECT_DAMAGE_INCREASE;
                    pBonusEffect->SetInteger(0, PURE_EVIL_DAMAGE_BONUS);
                    pBonusEffect->SetInteger(1, CSWSCreatureStats::ALIGNMENT_EVIL);
                    pBonusEffect->SetInteger(2, (unsigned char)g_pRules->m_nNumRaces);
                    pBonusEffect->SetInteger(5, DAMAGE_EFFECT_WEAPON_SECOND);
                    pCreature->CSWSObject::ApplyEffect(pBonusEffect, 0, 0);
                }
                else if (nClass == CSWClass::CCLASS_JEDISENTINEL ||
                         nClass == CSWClass::CCLASS_SITHASSASSIN ||
                         nClass == CSWClass::CCLASS_JEDIWATCHMAN)
                {
                    pBonusEffect = new CGameEffect(pEffect);
                    pBonusEffect->m_nType = EFFECT_ABILITY_INCREASE;
                    pBonusEffect->SetInteger(0, CSWRules::ABILITY_DEXTERITY);
                    pBonusEffect->SetInteger(1, PURE_EVIL_ABILITY_BONUS);
                    pCreature->CSWSObject::ApplyEffect(pBonusEffect, 0, 0);
                }
            }
        }
    }
    pBonusEffect = new CGameEffect(pEffect);
    pBonusEffect->m_nType = EFFECT_EFFECT_ICON;
    pBonusEffect->SetInteger(0, ICON_PURE_EVIL_POWERS);
    pCreature->CSWSObject::ApplyEffect(pBonusEffect, 0, 0);
    return FALSE;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveBeam(CSWSObject* pObject,
                                       CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveBonusSpellOfLevel(CSWSObject* pObject,
                                                    CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveConcealment(CSWSObject* pObject,
                                              CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveCurse(CSWSObject* pObject,
                                        CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveDamageShield(CSWSObject* pObject,
                                               CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveDarkness(CSWSObject* pObject,
                                           CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EA0 GOG 0x00534C00 Xbox 0x0020F710
int CSWSEffectListHandler::OnRemoveDisarm(CSWSObject* pObject,
                                         CGameEffect* pEffect)
{
    return 1;
}
// PC 0x00532EB0 GOG 0x00534C10 Xbox 0x002163B0
BOOL CSWSEffectListHandler::IsEffectToIgnoreOnDeath(CGameEffect* pEffect)
{
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    EXOXBOXASSERT(p2DArrays->m_pRemoveFXOnDeath);
    C2DA* pRemoveFXOnDeath = p2DArrays->m_pRemoveFXOnDeath;
    int nEffectType;

    for (int nRow = 0; nRow < pRemoveFXOnDeath->GetNumRows(); nRow++)
    {
        if (pRemoveFXOnDeath->GetINTEntry(nRow, "EffectType", &nEffectType))
        {
            if (pEffect->GetEffectTypeScriptConstant() == nEffectType)
            {
                return TRUE;
            }
            if (nEffectType == EFFECT_TYPE_BEAM &&
                pEffect->m_nType == EFFECT_VISUALEFFECT &&
                CLoopingVisualEffect::GetIsBeam(
                    (unsigned short)pEffect->GetInteger(0)))
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}
// PC 0x005342B0 GOG 0x00536010 Xbox 0x00217640
int CSWSEffectListHandler::OnApplyHeal(CSWSObject* pObject,
                                      CGameEffect* pEffect,
                                      BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    int nHeal;
    BOOL bNoFeedback = pEffect->GetInteger(HEAL_INTEGER_NO_FEEDBACK);

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pEffect != NULL)
        {
            nHeal = pEffect->GetInteger(0);
            if (pEffect->GetInteger(1) == HEAL_FORCE_POINTS)
            {
                if (pCreature->m_pStats != NULL)
                {
                    int nCurrent = pCreature->m_pStats->GetCurrentForcePoints();
                    short nMaximum = pCreature->GetMaxForcePoints();
                    if (nCurrent + nHeal > nMaximum)
                    {
                        nHeal = nMaximum - nCurrent;
                    }
                    pCreature->GetStats()->m_nCurrentForcePoints =
                        nHeal + nCurrent;
                    CSWCCMessageData* pData = new CSWCCMessageData;
                    pData->SetObjectID(0, pCreature->GetId());
                    pData->SetInteger(0, nHeal);
                    pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_FORCE_POINTS_REGAINED, pData);
                }
            }
            else if (!pCreature->GetDead() && !pCreature->GetDeadTemp())
            {
                BOOL bWasDying = pCreature->GetIsPCDying();
                if (pCreature->GetCurrentHitPoints(TRUE) + nHeal >
                    pCreature->GetMaxHitPoints(TRUE))
                {
                    nHeal = pCreature->GetMaxHitPoints(TRUE) -
                            pCreature->GetCurrentHitPoints(TRUE);
                }
                CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                OBJECT_ID oidClient =
                    pClient->ServerToClientObjectId(pCreature->GetId());
                if (pClient->GetLastTarget() == oidClient ||
                    pClient->GetSWParty()->GetIndex(oidClient) != -1)
                {
                    pClient->AddFloatyText(oidClient, 1, nHeal);
                }
                pCreature->SetCurrentHitPoints(
                    pCreature->GetCurrentHitPoints(TRUE) + nHeal);
                if (!bNoFeedback)
                {
                    CSWCCMessageData* pData = new CSWCCMessageData;
                    CSWCCMessageData* pCreatorData = new CSWCCMessageData;
                    pData->SetObjectID(0, pCreature->GetId());
                    pData->SetInteger(0, nHeal);
                    pData->CopyTo(pCreatorData);
                    pCreature->SendFeedbackMessage(CSWSCreature::FEEDBACK_HEALED, pData);
                    OBJECT_ID oidCreator = pEffect->m_oidCreator;
                    CSWSCreature* pCreator = g_pAppManager->GetServerExoApp()->
                        GetCreatureByGameObjectID(oidCreator);
                    if (pCreator != NULL && pCreator != pCreature)
                    {
                        pCreator->SendFeedbackMessage(CSWSCreature::FEEDBACK_HEALED, pCreatorData);
                    }
                    else
                    {
                        delete pCreatorData;
                    }
                }
                int nIndex = 0;
                while (nIndex < pCreature->m_appliedEffects.num &&
                       pCreature->m_appliedEffects[nIndex]->GetEffectType() <=
                           EFFECT_WOUNDING)
                {
                    CGameEffect* pOther =
                        pCreature->m_appliedEffects[nIndex];
                    if (pOther->GetEffectType() ==
                            EFFECT_WOUNDING &&
                        (pOther->m_nSubType & CGameEffect::DURATION_MASK) ==
                            CGameEffect::DURATION_TYPE_TEMPORARY)
                    {
                        unsigned __int64 nEffectId = pOther->m_nID;
                        pCreature->RemoveEffectById(nEffectId);
                        nIndex = 0;
                    }
                    else
                    {
                        nIndex++;
                    }
                }
                if (bWasDying == TRUE && !pCreature->GetIsPCDying())
                {
                    CGameEffect* pRecovery = new CGameEffect(1);
                    pRecovery->m_nType = EFFECT_RESURRECTION;
                    pRecovery->m_nSubType =
                        (pRecovery->m_nSubType & ~CGameEffect::DURATION_MASK) |
                        CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                    pCreature->ApplyEffect(pRecovery, bLoadingModule, FALSE);
                }
            }
        }
    }
    return 1;
}
// PC 0x005345C0 GOG 0x00536320 Xbox 0x00217900
int CSWSEffectListHandler::OnApplyDeath(CSWSObject* pObject,
                                      CGameEffect* pEffect,
                                      BOOL bLoadingModule)
{
    OBJECT_ID oidCreator = pEffect->GetCreator();
    if (pObject->m_bPlotObject)
        return 1;
    if (pObject->m_bMin1HP)
    {
        pObject->SetCurrentHitPoints(1);
        return 1;
    }

    CSWCObject* pClientObject = pObject->GetClientObject();
    if (pClientObject != NULL && pClientObject->AsSWCCreature() != NULL)
        pClientObject->AsSWCCreature()->SetLockOrientationToObject(OBJECT_INVALID, TRUE);
    if (pObject->AsSWSCreature() != NULL)
        pObject->AsSWSCreature()->SetLockOrientationToObject(OBJECT_INVALID, TRUE);
    pObject->ClearAllActions(TRUE);
    CSWSCreature* pCreator = g_pAppManager->GetServerExoApp()
                               ->GetCreatureByGameObjectID(oidCreator);

    if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        if (pCreature != NULL && pCreature->m_nAIState != 0)
        {
            g_pAppManager->GetClientExoApp()->SetLastPartyMemberTempKilled(
                pCreature->GetId());
            if ((pEffect->m_nSubType & CGameEffect::SUBTYPE_MASK) ==
                    SUBTYPE_MAGICAL &&
                pCreature->m_pStats->GetEffectImmunity(
                    CSWSCreatureStats::IMMUNITY_TYPE_DEATH, pCreator) &&
                pEffect->GetSpellId() != CGameEffect::SPELL_ID_INVALID)
            {
                CSWCCMessageData* pMessageData = new CSWCCMessageData;
                pMessageData->SetObjectID(0, pObject->GetId());
                if (pCreator != NULL)
                {
                    CSWCCMessageData* pCreatorMessageData = new CSWCCMessageData;
                    pMessageData->CopyTo(pCreatorMessageData);
                    pCreator->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_DEATH_IMMUNITY, pCreatorMessageData);
                }
                pCreature->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_DEATH_IMMUNITY, pMessageData);
                return 1;
            }
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()
                ->AdjustTargetAndWitnessReputations(pCreature->GetId(),
                    oidCreator, CServerAIMaster::REPUTATION_ACTION_DEATH);
            BOOL bDestroy = pEffect->GetInteger(0);
            pEffect->GetInteger(1);
            BOOL bNoFadeAway = pEffect->GetInteger(DEATH_INTEGER_NO_FADE_AWAY);
            pCreature->m_oidLastKiller = oidCreator;
            if (!bNoFadeAway)
                pCreature->ApplyDeathExperience();
            if (!pCreature->GetInParty())
            {
                OBJECT_ID oidCreature = pCreature->GetId();
                CSWSFaction* pNeutral = g_pAppManager->GetServerExoApp()
                    ->GetFactionManager()->m_pNeutral;
                pNeutral->AddMember(oidCreature, FALSE);
            }
            if (!pCreature->m_bDestroyable)
                bDestroy = FALSE;
            pCreature->m_pcCombatRound->EndCombatRound(FALSE);
            pCreature->GetCombatRound()->m_oidRoundTarget = OBJECT_INVALID;
            OBJECT_ID oidScriptObject = pCreature->GetId();
            CExoString* psDeathScript =
                &pCreature->m_sScripts[CSWSCreature::SCRIPT_DEATH];
            g_pVirtualMachine->RunScript(psDeathScript, oidScriptObject, 1);
            if (pCreature->m_nAmbientAnimationState != CSWSCreature::AMBIENT_STATE_3 &&
                pCreature->m_nAmbientAnimationState != CSWSCreature::AMBIENT_STATE_4 &&
                pCreature->m_nAmbientAnimationState != CSWSCreature::AMBIENT_STATE_14)
            {
                if (rand() % 2)
                {
                    pCreature->SetAmbientAnimationState(CSWSCreature::AMBIENT_STATE_3);
                    pCreature->SetAnimation(CSWSObject::ANIMATION_IDLE);
                }
                else
                {
                    pCreature->SetAmbientAnimationState(CSWSCreature::AMBIENT_STATE_4);
                    pCreature->SetAnimation(CSWSObject::ANIMATION_IDLE);
                }
            }
            pCreature->m_bListening = FALSE;
            pCreature->m_nAIState = 0;
            if (pCreature->GetCurrentHitPoints(TRUE) > CSWSObject::DEAD_HIT_POINTS)
                pCreature->SetCurrentHitPoints(CSWSObject::DEAD_HIT_POINTS);
            pCreature->AutoCloseGUIPanels(FALSE);
            pCreature->UpdateActionQueue();
            int nEffect = 0;
            while (nEffect < pCreature->m_appliedEffects.num)
            {
                if ((pCreature->m_appliedEffects[nEffect]->m_nSubType &
                         CGameEffect::DURATION_MASK) == CGameEffect::DURATION_TYPE_INNATE ||
                    (pCreature->m_appliedEffects[nEffect]->m_nSubType &
                     CGameEffect::DURATION_MASK) == CGameEffect::DURATION_TYPE_EQUIPPED ||
                    IsEffectToIgnoreOnDeath(pCreature->m_appliedEffects[nEffect]))
                    nEffect++;
                else
                {
                    unsigned __int64 nID = pCreature->m_appliedEffects[nEffect]->m_nID;
                    pCreature->RemoveEffectById(nID);
                    nEffect = 0;
                }
            }
            if (pCreature->GetCurrentHitPoints(TRUE) > CSWSObject::DEAD_HIT_POINTS)
                pCreature->SetCurrentHitPoints(CSWSObject::DEAD_HIT_POINTS);
            float fDestroyObjectDelay;
            bool bDestroyDelayMissing;
            {
                CExoString sColumn("DestroyObjectDelay");
                CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                C2DA* pAppearance = p2DArrays->m_pAppearance;
                bDestroyDelayMissing = !pAppearance->GetFLOATEntry(
                    pCreature->m_cAppearanceInfo.m_nAppearance, sColumn,
                    &fDestroyObjectDelay);
            }
            if (bDestroyDelayMissing)
                fDestroyObjectDelay = 3.0f;
            fDestroyObjectDelay *= 1000.0f;
            if (!pCreature->GetDeadTemp())
            {
                if (!bDestroy)
                {
                    if (!bNoFadeAway)
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()
                            ->AddEventDeltaTime(0, (unsigned long)fDestroyObjectDelay,
                                pEffect->GetCreator(), pObject->GetId(),
                                CServerAIMaster::EVENT_DESTROY_OBJECT, NULL);
                }
                else
                {
                    CGameEffect* pVisualEffect = new CGameEffect(1);
                    pVisualEffect->m_nType = EFFECT_VISUALEFFECT;
                    pVisualEffect->m_nSubType =
                        (pVisualEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                        CGameEffect::DURATION_TYPE_INSTANTANEOUS;
                    pVisualEffect->SetInteger(0, VFX_DEATH_DESTRUCTION);
                    pCreature->AsSWSCreature()->ApplyEffect(pVisualEffect, bLoadingModule, FALSE);
                    if (!bNoFadeAway)
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()
                            ->AddEventDeltaTime(0, (unsigned long)fDestroyObjectDelay,
                                pEffect->GetCreator(), pObject->GetId(),
                                CServerAIMaster::EVENT_DESTROY_OBJECT, NULL);
                    if (pCreature->m_oidEncounter != OBJECT_INVALID)
                    {
                        CSWSEncounter* pEncounter = g_pAppManager->GetServerExoApp()
                            ->GetEncounterByGameObjectID(pCreature->m_oidEncounter);
                        if (pEncounter != NULL)
                        {
                            pEncounter->RemoveFromActiveCreatureCount(
                                pCreature->GetStats()->GetChallengeRating(), 0);
                            pCreature->m_bAlreadyRemovedFromEncounter = TRUE;
                        }
                    }
                }
            }
            else
            {
                OBJECT_ID oidModule = g_pAppManager->GetServerExoApp()
                    ->GetModule()->GetId();
                CScriptEvent* pScriptEvent = new CScriptEvent;
                pScriptEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_DEATH;
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()
                    ->AddEventDeltaTime(0, 0, pCreature->GetId(), oidModule,
                        CServerAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
            }
            pCreature->BroadcastVoiceChat(CSWSCreature::VOICE_CHAT_DEATH);
            CExoString sTimestamp;
            CExoString sName;
            g_pExoBase->m_pcExoDebug->GetCurrentTimestamp(sTimestamp);
            sName = pCreature->m_pStats->GetFullName();
            if (pCreature->m_nAreaWaitState)
                sName = sName + "(PC)";
            if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bAutopausePartyKilled &&
                pCreature->m_bInParty)
            {
                BOOL bLivingPartyMember = FALSE;
                for (int i = 0; i < g_pAppManager->GetClientExoApp()->GetSWParty()->m_nCharacters; i++)
                {
                    CSWCCreature* pMember = g_pAppManager->GetClientExoApp()
                        ->GetSWParty()->GetCharacter(i);
                    if (pMember != NULL && pMember->GetServerCreature() != NULL)
                    {
                        if (!pMember->GetServerCreature()->GetDeadTemp())
                            bLivingPartyMember = TRUE;
                    }
                }
                if (bLivingPartyMember)
                    g_pAppManager->GetClientExoApp()->SetAutoPaused(TRUE,
                        CClientExoApp::AUTOPAUSE_PARTY_MEMBER_KILLED);
            }
            if (g_pAppManager->GetServerExoApp()->GetPlayerCreatureId() == pCreature->GetId())
            {
                g_pAppManager->GetClientExoApp()
                    ->ChangeCharacterToNextLivingPartyMember(TRUE, TRUE, 1);
                g_pAppManager->GetClientExoApp()->GetInGameGui()->RemoveGUIPopUps();
            }

            EXOLOG("%s Died [%s]\n", sName.CStr(), sTimestamp.CStr());
        }
        EXOLOG("%x is now dead (%s)\n", pObject->GetId(),
               rand() & 1 ? "as a doornail" : "definitely deceased");
    }
    else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE ||
             pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
    {
        if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
        {
            if (pObject->AsSWSPlaceable() != NULL)
                pObject->AsSWSPlaceable()->ClosePlaceableForAllPlayers();
            pObject->SetAnimation(DOOR_ANIMATION_DESTROYED);
        }
        else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
        {
            pObject->AsSWSDoor()->SetOpenState(CSWSDoor::OPEN_STATE_DESTROYED, 1);
            CSWSObject* pLinkedObject = pObject->AsSWSDoor()->GetLinkedObject();
            if (pLinkedObject != NULL && pLinkedObject->AsSWSDoor() != NULL &&
                pLinkedObject->m_nAnimation != DOOR_ANIMATION_DESTROYED)
            {
                CGameEffect* pLinkedDeath = new CGameEffect(pEffect);
                pLinkedDeath->m_nType = EFFECT_DEATH;
                pLinkedDeath->SetInteger(0, 0);
                pLinkedDeath->SetInteger(1, 1);
                pLinkedObject->ApplyEffect(pLinkedDeath, bLoadingModule, FALSE);
            }
        }
        CScriptEvent* pScriptEvent = new CScriptEvent;
        pScriptEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_DEATH;
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()
            ->AddEventDeltaTime(0, 0, pEffect->GetCreator(), pObject->GetId(),
                CServerAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()
            ->AddEventDeltaTime(0, 2000, pEffect->GetCreator(), pObject->GetId(),
                CServerAIMaster::EVENT_DESTROY_OBJECT, NULL);
    }
    return 1;
}
// PC 0x00534EE0 GOG 0x00536C40 Xbox 0x00218150
int CSWSEffectListHandler::OnApplyResurrection(CSWSObject* pObject,
                                               CGameEffect* pEffect,
                                               BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSPlayer* pPlayer;
    CGameEffect* pAppliedEffect;
    int nIndex;

    if (!pObject->m_bRaiseable)
    {
        return 1;
    }
    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pCreature->GetCurrentHitPoints(FALSE) < 1)
        {
            int nPercent = pEffect->GetInteger(0);
            if (nPercent > 0)
            {
                int nHitPoints = nPercent * pCreature->GetMaxHitPoints(TRUE) / 100;
                if (nHitPoints == 0)
                {
                    nHitPoints = 1;
                }
                pCreature->SetCurrentHitPoints(nHitPoints);
            }
            else
            {
                pCreature->SetCurrentHitPoints(1);
            }
        }
        pCreature->ClearAllActions(TRUE);
        pCreature->m_bListening = TRUE;
        pCreature->m_nAIState = CSWSCreature::AI_STATE_ALL;
        pCreature->m_bCommandable = TRUE;
        pCreature->RecomputeAmbientAnimationState();

        pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(
            pObject->GetId());
        if (pPlayer != NULL)
        {
            CSWSMessage* pMessage =
                g_pAppManager->GetServerExoApp()->GetSWSMessage();
            pMessage->SendServerToPlayerDestroyDeathGUI(pPlayer->m_nPlayerId);
        }

        for (nIndex = 0; nIndex < pCreature->m_appliedEffects.num &&
                         pCreature->m_appliedEffects[nIndex]->m_nType <= EFFECT_HITPOINTCHANGEWHENDYING;
             nIndex++)
        {
            pAppliedEffect = pCreature->m_appliedEffects[nIndex];
            if (pAppliedEffect->m_nType == EFFECT_HITPOINTCHANGEWHENDYING &&
                (pAppliedEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
                    CGameEffect::DURATION_TYPE_TEMPORARY)
            {
                pCreature->RemoveEffectById(pAppliedEffect->m_nID);
            }
        }
    }
    return 1;
}
// PC 0x00535020 GOG 0x00536D80 Xbox 0x00218290
int CSWSEffectListHandler::OnRemoveACIncrease(CSWSObject* pObject,
                                              CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CExoArrayList<CGameEffect*>* pEffects;
    int nType;
    int nBonus;
    int nRace;
    int nAlignmentGroup1;
    int nAlignmentGroup2;
    int nIndex;
    int nMaximum;
    int nDamageFlags;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pEffect != NULL)
        {
            nType = pEffect->GetInteger(AC_INTEGER_TYPE);
            nBonus = pEffect->GetInteger(AC_INTEGER_BONUS);
            nRace = pEffect->GetInteger(AC_INTEGER_RACIAL_GROUP);
            nAlignmentGroup1 = pEffect->GetInteger(AC_INTEGER_ALIGNMENT_GROUP1);
            nAlignmentGroup2 = pEffect->GetInteger(AC_INTEGER_ALIGNMENT_GROUP2);
            nDamageFlags = pEffect->GetInteger(AC_INTEGER_DAMAGE_FLAGS);
            pEffects = &pCreature->m_appliedEffects;
            nIndex = pCreature->m_pStats->m_nACVersusPtr;
            if (nRace == (unsigned char)g_pRules->m_nNumRaces &&
                nAlignmentGroup1 == 0 && nAlignmentGroup2 == 0)
            {
                if (nType == AC_DODGE_BONUS)
                {
                    if (nDamageFlags == DAMAGE_FLAG_PHYSICAL ||
                        nDamageFlags == AC_VS_DAMAGE_TYPE_ALL)
                        pCreature->m_pStats->m_nACDodgeMod -= nBonus;
                }
                else
                {
                    nMaximum = 0;
                    for (; nIndex < pEffects->num &&
                           (*pEffects)[nIndex]->GetEffectType() ==
                               EFFECT_AC_INCREASE; nIndex++)
                    {
                        CGameEffect* pOther = (*pEffects)[nIndex];
                        if (pOther != pEffect &&
                            pOther->GetInteger(
                                AC_INTEGER_TYPE) == nType)
                        {
                            unsigned char nNumRaces = g_pRules->m_nNumRaces;
                            if (pOther->GetInteger(
                                    AC_INTEGER_RACIAL_GROUP) == nNumRaces &&
                                pOther->GetInteger(
                                    AC_INTEGER_ALIGNMENT_GROUP1) == 0 &&
                                pOther->GetInteger(
                                    AC_INTEGER_ALIGNMENT_GROUP2) == 0 &&
                                pOther->GetInteger(
                                    AC_INTEGER_BONUS) > nMaximum)
                            {
                                nMaximum = pOther->GetInteger(
                                    AC_INTEGER_BONUS);
                            }
                        }
                    }
                    switch (nType)
                    {
                    case AC_NATURAL_BONUS:
                        pCreature->m_pStats->m_nACNaturalMod = nMaximum;
                        break;
                    case AC_DEFLECTION_BONUS:
                        pCreature->m_pStats->m_nACDeflectionMod = nMaximum;
                        break;
                    case AC_ARMOUR_ENCHANTMENT_BONUS:
                        pCreature->m_pStats->m_nACArmorMod = nMaximum;
                        break;
                    case AC_SHIELD_ENCHANTMENT_BONUS:
                        pCreature->m_pStats->m_nACShieldMod = nMaximum;
                        break;
                    }
                }
            }
        }
    }
    return 1;
}
// PC 0x00535260 GOG 0x00536FC0 Xbox 0x002184C0
int CSWSEffectListHandler::OnRemoveACDecrease(CSWSObject* pObject,
                                              CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CExoArrayList<CGameEffect*>* pEffects;
    int nType;
    int nPenalty;
    int nRace;
    int nAlignmentGroup1;
    int nAlignmentGroup2;
    int nIndex;
    int nMaximum;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pEffect != NULL)
        {
            nType = pEffect->GetInteger(AC_INTEGER_TYPE);
            nPenalty = pEffect->GetInteger(AC_INTEGER_BONUS);
            nRace = pEffect->GetInteger(AC_INTEGER_RACIAL_GROUP);
            nAlignmentGroup1 = pEffect->GetInteger(AC_INTEGER_ALIGNMENT_GROUP1);
            nAlignmentGroup2 = pEffect->GetInteger(AC_INTEGER_ALIGNMENT_GROUP2);
            pEffects = &pCreature->m_appliedEffects;
            nIndex = pCreature->m_pStats->m_nACVersusPtr;
            if (nRace == (unsigned char)g_pRules->m_nNumRaces &&
                nAlignmentGroup1 == 0 && nAlignmentGroup2 == 0)
            {
                if (nType == AC_DODGE_BONUS)
                {
                    pCreature->m_pStats->m_nACDodgeNeg -= nPenalty;
                }
                else
                {
                    nMaximum = 0;
                    for (; nIndex < pEffects->num &&
                           (*pEffects)[nIndex]->GetEffectType() ==
                               EFFECT_AC_DECREASE; nIndex++)
                    {
                        if ((*pEffects)[nIndex] != pEffect &&
                            (*pEffects)[nIndex]->GetInteger(
                                AC_INTEGER_TYPE) == nType)
                        {
                            unsigned char nNumRaces = g_pRules->m_nNumRaces;
                            if ((*pEffects)[nIndex]->GetInteger(
                                    AC_INTEGER_RACIAL_GROUP) == nNumRaces &&
                                (*pEffects)[nIndex]->GetInteger(
                                    AC_INTEGER_BONUS) > nMaximum)
                            {
                                nMaximum = (*pEffects)[nIndex]->GetInteger(
                                    AC_INTEGER_BONUS);
                            }
                        }
                    }
                    switch (nType)
                    {
                    case AC_NATURAL_BONUS:
                        pCreature->m_pStats->m_nACNaturalNeg = nMaximum;
                        break;
                    case AC_ARMOUR_ENCHANTMENT_BONUS:
                        pCreature->m_pStats->m_nACArmorNeg = nMaximum;
                        break;
                    case AC_SHIELD_ENCHANTMENT_BONUS:
                        pCreature->m_pStats->m_nACShieldNeg = nMaximum;
                        break;
                    case AC_DEFLECTION_BONUS:
                        pCreature->m_pStats->m_nACDeflectionNeg = nMaximum;
                        break;
                    }
                }
            }
        }
    }
    return 1;
}
// PC 0x00535450 GOG 0x005371B0 Xbox 0x002186B0
int CSWSEffectListHandler::OnRemoveDamageImmunityIncrease(CSWSObject* pObject,
                                                          CGameEffect* pEffect)
{
    int nDamageType;
    int nPercent;
    int nTotal;
    int nIndex;
    CGameEffect* pOther;

    if (pEffect != NULL)
    {
        nDamageType = pEffect->GetInteger(0);
        nPercent = pEffect->GetInteger(1);
        pObject->GetDamageImmunityByFlags(nDamageType);
        nTotal = 0;
        for (nIndex = 0; nIndex < pObject->m_appliedEffects.num; nIndex++)
        {
            pOther = pObject->m_appliedEffects[nIndex];
            if (pOther->m_nType == EFFECT_DAMAGE_IMMUNITY_INCREASE && pOther->GetInteger(0) == nDamageType ||
                pOther->m_nType == EFFECT_DAMAGE_IMMUNITY_DECREASE && pOther->GetInteger(0) == nDamageType)
            {
                if (pOther->m_nType == EFFECT_DAMAGE_IMMUNITY_INCREASE)
                {
                    nTotal += pOther->GetInteger(1);
                }
                else
                {
                    nTotal -= pOther->GetInteger(1);
                }
            }
        }
        pObject->SetDamageImmunity(nDamageType, nTotal - nPercent);
    }
    return 1;
}
// PC 0x00535520 GOG 0x00537280 Xbox 0x00218780
int CSWSEffectListHandler::OnRemoveDamageImmunityDecrease(CSWSObject* pObject,
                                                          CGameEffect* pEffect)
{
    int nDamageType;
    int nPercent;
    int nTotal;
    int nIndex;
    CGameEffect* pOther;

    if (pEffect != NULL)
    {
        nDamageType = pEffect->GetInteger(0);
        nPercent = pEffect->GetInteger(1);
        pObject->GetDamageImmunity(nDamageType);
        nTotal = 0;
        for (nIndex = 0; nIndex < pObject->m_appliedEffects.num; nIndex++)
        {
            pOther = pObject->m_appliedEffects[nIndex];
            if (pOther->m_nType == EFFECT_DAMAGE_IMMUNITY_INCREASE && pOther->GetInteger(0) == nDamageType ||
                pOther->m_nType == EFFECT_DAMAGE_IMMUNITY_DECREASE && pOther->GetInteger(0) == nDamageType)
            {
                if (pOther->m_nType == EFFECT_DAMAGE_IMMUNITY_INCREASE)
                {
                    nTotal += pOther->GetInteger(1);
                }
                else
                {
                    nTotal -= pOther->GetInteger(1);
                }
            }
        }
        pObject->SetDamageImmunity(nDamageType, nTotal - nPercent);
    }
    return 1;
}
// PC 0x005355F0 GOG 0x00537350 Xbox 0x00218850
int CSWSEffectListHandler::OnRemoveSetAIState(CSWSObject* pObject,
                                             CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CGameEffect* pOther;
    unsigned short nAIStateFlags;
    int nIndex;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pCreature->m_nAIState != 0)
        {
            nAIStateFlags = CSWSCreature::AI_STATE_ALL_FLAGS;
            if (pCreature->m_appliedEffects.num > 0)
            {
                for (nIndex = pCreature->m_pStats->m_nAIStatePtr;
                     nIndex < pCreature->m_appliedEffects.num &&
                     pCreature->m_appliedEffects[nIndex]->m_nType ==
                         EFFECT_SET_AI_STATE;
                     nIndex++)
                {
                    pOther = pCreature->m_appliedEffects[nIndex];
                    if (pOther->m_nType == EFFECT_SET_AI_STATE &&
                        pOther != pEffect)
                    {
                        nAIStateFlags &= pOther->GetInteger(0);
                    }
                }
            }
            pCreature->m_nAIState = nAIStateFlags;
        }
    }
    return 1;
}
// PC 0x00535680 GOG 0x005373E0 Xbox 0x002188E0
int CSWSEffectListHandler::OnRemoveEnemyAttackBonus(CSWSObject* pObject,
                                                    CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CGameEffect* pOther;
    int nIndex;
    int nBonus;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        nIndex = 0;
        nBonus = 0;
        if (pEffect != NULL && pCreature->m_appliedEffects.num > 0)
        {
            do
            {
                pOther = pCreature->m_appliedEffects[nIndex];
                if (pOther->m_nType > EFFECT_ENEMY_ATTACK_BONUS)
                {
                    break;
                }
                if (pOther->m_nType == EFFECT_ENEMY_ATTACK_BONUS && pOther != pEffect)
                {
                    nBonus += pOther->GetInteger(0);
                }
                nIndex++;
            } while (nIndex < pCreature->m_appliedEffects.num);
        }
        pCreature->m_pStats->m_nEnemyAttackBonus = nBonus;
    }
    return 1;
}
// PC 0x00535700 GOG 0x00537460 Xbox 0x00218960
int CSWSEffectListHandler::OnRemoveArcaneSpellFailure(CSWSObject* pObject,
                                                      CGameEffect* pEffect)
{
    int nIndex;
    int nTotal;
    CSWSCreature* pCreature;
    CGameEffect* pOther;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        nIndex = 0;
        nTotal = 0;
        if (pEffect != NULL && pCreature->m_appliedEffects.num > 0)
        {
            while (nIndex < pCreature->m_appliedEffects.num)
            {
                pOther = pCreature->m_appliedEffects[nIndex];
                if (pOther->m_nType > EFFECT_ARCANE_SPELL_FAILURE)
                {
                    break;
                }
                if (pOther->m_nType == EFFECT_ARCANE_SPELL_FAILURE && pOther != pEffect)
                {
                    nTotal += pOther->GetInteger(0);
                }
                nIndex++;
            }
        }
        if (pObject->AsSWSCreature() != NULL)
        {
            pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
        }
        pCreature->m_pStats->SetArcaneSpellFailure(nTotal);
    }
    return 1;
}
// PC 0x005357A0 GOG 0x00537500 Xbox 0x00218A00
int CSWSEffectListHandler::OnApplySetState(CSWSObject* pObject,
                                          CGameEffect* pEffect,
                                          BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSCreature* pCreator;
    CSWSCreatureStats* pStats;
    CSWSCombatAttackData* pAttack;
    CSWCCMessageData* pMessageData;
    CSWCCMessageData* pCreatorMessageData;
    CGameEffect* pAIStateEffect;
    CGameEffect* pStateEffect;
    BOOL bIgnoreImmunity;
    int nState;
    int nIndex;
    unsigned __int64 nEffectId;

    pCreature = pObject->AsSWSCreature();
    pAttack = NULL;
    if (pCreature != NULL)
    {
        pStats = pCreature->m_pStats;
        if (pEffect != NULL)
        {
            bIgnoreImmunity = pEffect->GetInteger(1);
            if (!bIgnoreImmunity && pStats != NULL &&
                pStats->GetEffectLinkImmunity(pEffect) != 0)
            {
                return 1;
            }
            pCreator = g_pAppManager->GetServerExoApp()
                ->GetCreatureByGameObjectID(pEffect->GetCreator());
            nState = pEffect->GetInteger(0);
            if (pCreator != NULL && pCreator->m_pcCombatRound != NULL)
            {
                pAttack = pCreator->m_pcCombatRound->GetAttack(
                    pCreator->m_pcCombatRound->m_nCurrentAttack);
                if (pAttack != NULL)
                {
                    pAttack->m_EffectBreakdown.m_nState = (unsigned char)nState;
                }
            }
            if (nState == STATE_SLEEP)
            {
                if (pStats->GetEffectImmunity(
                    CSWSCreatureStats::IMMUNITY_TYPE_SLEEP, pCreator) == TRUE)
                {
                    pMessageData = new CSWCCMessageData;
                    pMessageData->SetObjectID(0, pObject->GetId());
                    if (pCreator != NULL)
                    {
                        pCreatorMessageData = new CSWCCMessageData;
                        pMessageData->CopyTo(pCreatorMessageData);
                        pCreator->SendFeedbackMessage(
                            CSWSCreature::FEEDBACK_SLEEP_IMMUNITY, pCreatorMessageData);
                        if (pAttack != NULL)
                        {
                            pAttack->m_EffectBreakdown.m_bStateImmune = TRUE;
                        }
                    }
                    pObject->AsSWSCreature()->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_SLEEP_IMMUNITY, pMessageData);
                    return 1;
                }
            }
            else if (nState == STATE_HOLD)
            {
                if (!bIgnoreImmunity &&
                    (pStats->GetEffectImmunity(
                         CSWSCreatureStats::IMMUNITY_TYPE_PARALYSIS, pCreator) ||
                     pStats->HasFeat(CSWFeat::FEAT_FORCE_IMMUNITY_PARALYSIS)))
                {
                    pMessageData = new CSWCCMessageData;
                    pMessageData->SetObjectID(0, pObject->GetId());
                    if (pCreator != NULL)
                    {
                        pCreatorMessageData = new CSWCCMessageData;
                        pMessageData->CopyTo(pCreatorMessageData);
                        pCreator->SendFeedbackMessage(
                            CSWSCreature::FEEDBACK_PARALYSIS_IMMUNITY, pCreatorMessageData);
                        if (pAttack != NULL)
                        {
                            pAttack->m_EffectBreakdown.m_bStateImmune = TRUE;
                        }
                    }
                    pObject->AsSWSCreature()->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_PARALYSIS_IMMUNITY, pMessageData);
                    return 1;
                }
            }
            else if (nState == STATE_MIND_TRICK_18)
            {
                if (!bIgnoreImmunity &&
                    pStats->GetEffectImmunity(
                        CSWSCreatureStats::IMMUNITY_TYPE_MIND_SPELLS, pCreator))
                {
                    pMessageData = new CSWCCMessageData;
                    pMessageData->SetObjectID(0, pObject->GetId());
                    if (pCreator != NULL)
                    {
                        pCreatorMessageData = new CSWCCMessageData;
                        pMessageData->CopyTo(pCreatorMessageData);
                        pCreator->SendFeedbackMessage(
                            CSWSCreature::FEEDBACK_MIND_SPELLS_IMMUNITY, pCreatorMessageData);
                        if (pAttack != NULL)
                        {
                            pAttack->m_EffectBreakdown.m_bStateImmune = TRUE;
                        }
                    }
                    pObject->AsSWSCreature()->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_MIND_SPELLS_IMMUNITY, pMessageData);
                    return 1;
                }
            }
            else if (nState == STATE_STUN)
            {
                if (!bIgnoreImmunity &&
                    (pStats->GetEffectImmunity(
                         CSWSCreatureStats::IMMUNITY_TYPE_STUN, pCreator) ||
                     pStats->HasFeat(CSWFeat::FEAT_FORCE_IMMUNITY_STUN) ||
                     pStats->HasFeat(CSWFeat::FEAT_FORCE_IMMUNITY_PARALYSIS)))
                {
                    pMessageData = new CSWCCMessageData;
                    pMessageData->SetObjectID(0, pObject->GetId());
                    if (pCreator != NULL)
                    {
                        pCreatorMessageData = new CSWCCMessageData;
                        pMessageData->CopyTo(pCreatorMessageData);
                        pCreator->SendFeedbackMessage(
                            CSWSCreature::FEEDBACK_STUN_IMMUNITY, pCreatorMessageData);
                        if (pAttack != NULL)
                        {
                            pAttack->m_EffectBreakdown.m_bStateImmune = TRUE;
                        }
                    }
                    pObject->AsSWSCreature()->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_STUN_IMMUNITY, pMessageData);
                    return 1;
                }
            }
            else if (nState == STATE_CONFUSION)
            {
                if (pStats->GetEffectImmunity(
                    CSWSCreatureStats::IMMUNITY_TYPE_CONFUSED, pCreator) == TRUE)
                {
                    pMessageData = new CSWCCMessageData;
                    pMessageData->SetObjectID(0, pObject->GetId());
                    if (pCreator != NULL)
                    {
                        pCreatorMessageData = new CSWCCMessageData;
                        pMessageData->CopyTo(pCreatorMessageData);
                        pCreator->SendFeedbackMessage(
                            CSWSCreature::FEEDBACK_CONFUSED_IMMUNITY, pCreatorMessageData);
                        if (pAttack != NULL)
                        {
                            pAttack->m_EffectBreakdown.m_bStateImmune = TRUE;
                        }
                    }
                    pObject->AsSWSCreature()->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_CONFUSED_IMMUNITY, pMessageData);
                    return 1;
                }
            }
            else if (nState == STATE_DROID_CONFUSED)
            {
                if (pStats->GetEffectImmunity(
                    CSWSCreatureStats::IMMUNITY_TYPE_DROID_CONFUSED, pCreator) == TRUE)
                {
                    pMessageData = new CSWCCMessageData;
                    pMessageData->SetObjectID(0, pObject->GetId());
                    if (pCreator != NULL)
                    {
                        pCreatorMessageData = new CSWCCMessageData;
                        pMessageData->CopyTo(pCreatorMessageData);
                        pCreator->SendFeedbackMessage(
                            CSWSCreature::FEEDBACK_DROID_CONFUSED_IMMUNITY, pCreatorMessageData);
                        if (pAttack != NULL)
                        {
                            pAttack->m_EffectBreakdown.m_bStateImmune = TRUE;
                        }
                    }
                    pObject->AsSWSCreature()->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_DROID_CONFUSED_IMMUNITY, pMessageData);
                    return 1;
                }
            }
            else if (nState == STATE_FEAR)
            {
                if (pStats->GetEffectImmunity(
                        CSWSCreatureStats::IMMUNITY_TYPE_FEAR, pCreator) ||
                    pStats->HasFeat(CSWFeat::FEAT_MANDALORIAN_COURAGE))
                {
                    pMessageData = new CSWCCMessageData;
                    pMessageData->SetObjectID(0, pObject->GetId());
                    if (pCreator != NULL)
                    {
                        pCreatorMessageData = new CSWCCMessageData;
                        pMessageData->CopyTo(pCreatorMessageData);
                        pCreator->SendFeedbackMessage(
                            CSWSCreature::FEEDBACK_FEAR_IMMUNITY, pCreatorMessageData);
                        if (pAttack != NULL)
                        {
                            pAttack->m_EffectBreakdown.m_bStateImmune = TRUE;
                        }
                    }
                    pObject->AsSWSCreature()->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_FEAR_IMMUNITY, pMessageData);
                    return 1;
                }
            }
            else if (nState == STATE_HORRIFIED)
            {
                if (!bIgnoreImmunity &&
                    (pStats->HasFeat(CSWFeat::FEAT_FORCE_IMMUNITY_FEAR) ||
                     pStats->HasFeat(CSWFeat::FEAT_MANDALORIAN_COURAGE)))
                {
                    pMessageData = new CSWCCMessageData;
                    pMessageData->SetObjectID(0, pObject->GetId());
                    if (pCreator != NULL)
                    {
                        pCreatorMessageData = new CSWCCMessageData;
                        pMessageData->CopyTo(pCreatorMessageData);
                        pCreator->SendFeedbackMessage(
                            CSWSCreature::FEEDBACK_HORRIFIED_IMMUNITY, pCreatorMessageData);
                        if (pAttack != NULL)
                        {
                            pAttack->m_EffectBreakdown.m_bStateImmune = TRUE;
                        }
                    }
                    pObject->AsSWSCreature()->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_HORRIFIED_IMMUNITY, pMessageData);
                    return 1;
                }
            }
            else if (nState == STATE_KNOCKDOWN)
            {
                if (!bIgnoreImmunity &&
                    pStats->GetEffectImmunity(
                        CSWSCreatureStats::IMMUNITY_TYPE_KNOCKDOWN, pCreator))
                {
                    pMessageData = new CSWCCMessageData;
                    pMessageData->SetObjectID(0, pObject->GetId());
                    if (pCreator != NULL)
                    {
                        pCreatorMessageData = new CSWCCMessageData;
                        pMessageData->CopyTo(pCreatorMessageData);
                        pCreator->SendFeedbackMessage(
                            CSWSCreature::FEEDBACK_KNOCKDOWN_IMMUNITY, pCreatorMessageData);
                        if (pAttack != NULL)
                        {
                            pAttack->m_EffectBreakdown.m_bStateImmune = TRUE;
                        }
                    }
                    pObject->AsSWSCreature()->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_KNOCKDOWN_IMMUNITY, pMessageData);
                    return 1;
                }
            }
            pAIStateEffect = new CGameEffect(pEffect);
            pAIStateEffect->m_nType = EFFECT_SET_AI_STATE;
            pAIStateEffect->SetInteger(0, SETSTATE_AI_STATE_MASK);
            pCreature->ApplyEffect(pAIStateEffect, bLoadingModule, FALSE);
            if (nState > pCreature->m_bDebilitated)
            {
                pCreature->m_bDebilitated = (unsigned char)nState;
                for (nIndex = 0; nIndex < pObject->m_appliedEffects.num; nIndex++)
                {
                    if (pObject->m_appliedEffects[nIndex]->m_nType >
                        EFFECT_SETSTATE_INTERNAL)
                    {
                        break;
                    }
                    if (pObject->m_appliedEffects[nIndex]->m_nType ==
                        EFFECT_SETSTATE_INTERNAL)
                    {
                        nEffectId = pObject->m_appliedEffects[nIndex]->m_nID;
                        pCreature->RemoveEffectById(nEffectId);
                    }
                }
                pStateEffect = new CGameEffect(1);
                pStateEffect->SetCreator(pEffect->GetCreator());
                pStateEffect->m_nSubType =
                    (pStateEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_INNATE;
                pStateEffect->m_bExposed = FALSE;
                pStateEffect->m_nType = EFFECT_SETSTATE_INTERNAL;
                pStateEffect->m_nSpellId = pEffect->m_nSpellId;
                pStateEffect->SetInteger(0, nState);
                pCreature->ApplyEffect(pStateEffect, bLoadingModule, FALSE);
            }
        }
    }
    return 0;
}
// PC 0x005360E0 GOG 0x00537E40 Xbox 0x00219270
int CSWSEffectListHandler::OnRemoveSetState(CSWSObject* pObject,
                                            CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CGameEffect* pStateEffect;
    OBJECT_ID oidCreator;
    int nState;
    int nIndex;
    unsigned __int64 nEffectId;

    pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        pObject->m_bCommandable = TRUE;
        pCreature->m_bDebilitated = 0;
        if (pObject->m_appliedEffects.num > 0)
        {
            nIndex = 0;
            nState = 0;
            oidCreator = OBJECT_INVALID;
            while (nIndex < pObject->m_appliedEffects.num &&
                   pObject->m_appliedEffects[nIndex]->m_nType <=
                       EFFECT_SETSTATE)
            {
                if (pObject->m_appliedEffects[nIndex]->m_nType ==
                        EFFECT_SETSTATE &&
                    pObject->m_appliedEffects[nIndex] != pEffect &&
                    pObject->m_appliedEffects[nIndex]->GetInteger(0) > nState)
                {
                    nState = pObject->m_appliedEffects[nIndex]->GetInteger(0);
                    oidCreator =
                        pObject->m_appliedEffects[nIndex]->m_oidCreator;
                }
                nIndex++;
            }
            while (nIndex < pObject->m_appliedEffects.num &&
                   pObject->m_appliedEffects[nIndex]->m_nType <=
                       EFFECT_SETSTATE_INTERNAL)
            {
                if (pObject->m_appliedEffects[nIndex]->m_nType ==
                    EFFECT_SETSTATE_INTERNAL)
                {
                    nEffectId = pObject->m_appliedEffects[nIndex]->m_nID;
                    pCreature->RemoveEffectById(nEffectId);
                }
                else
                {
                    nIndex++;
                }
            }
            if (nState != 0)
            {
                pCreature->m_bDebilitated = (unsigned char)nState;
                pObject->m_bCommandable = FALSE;
                pStateEffect = new CGameEffect(1);
                pStateEffect->SetCreator(oidCreator);
                pStateEffect->m_nSubType =
                    (pStateEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_PERMANENT;
                pStateEffect->m_bExposed = FALSE;
                pStateEffect->m_nType = EFFECT_SETSTATE_INTERNAL;
                pStateEffect->SetInteger(0, nState);
                pCreature->ApplyEffect(pStateEffect, FALSE, FALSE);
            }
        }
    }
    return 1;
}
// PC 0x00536280 GOG 0x00537FE0 Xbox 0x002193E0
int CSWSEffectListHandler::OnRemoveMovementSpeedIncrease(CSWSObject* pObject,
                                                         CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CGameEffect* pOther;
    float fFactor;
    int nIndex;

    if (pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature();
        if (pEffect != NULL)
        {
            fFactor = 1.0f;
            pCreature = pObject->AsSWSCreature();
            for (nIndex = 0; nIndex < pCreature->m_appliedEffects.num; nIndex++)
            {
                if (pCreature->m_appliedEffects[nIndex]->m_nType > EFFECT_MOVEMENT_SPEED_DECREASE)
                {
                    break;
                }
                pOther = pCreature->m_appliedEffects[nIndex];
                if (pOther->m_nID != pEffect->m_nID)
                {
                    if (pOther->m_nType == EFFECT_MOVEMENT_SPEED_INCREASE)
                    {
                        fFactor = pOther->GetInteger(0) * 0.01f + fFactor;
                    }
                    else if (pOther->m_nType == EFFECT_MOVEMENT_SPEED_DECREASE)
                    {
                        fFactor = fFactor - pOther->GetInteger(0) * 0.01f;
                    }
                }
            }
            pCreature->SetMovementRateFactor(fFactor);
        }
    }
    return 1;
}
// PC 0x00536280 GOG 0x00537FE0 Xbox 0x002193E0
int CSWSEffectListHandler::OnRemoveMovementSpeedDecrease(CSWSObject* pObject,
                                                         CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CGameEffect* pOther;
    float fFactor;
    int nIndex;

    if (pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature();
        if (pEffect != NULL)
        {
            fFactor = 1.0f;
            pCreature = pObject->AsSWSCreature();
            for (nIndex = 0; nIndex < pCreature->m_appliedEffects.num; nIndex++)
            {
                if (pCreature->m_appliedEffects[nIndex]->m_nType >
                    EFFECT_MOVEMENT_SPEED_DECREASE)
                {
                    break;
                }
                pOther = pCreature->m_appliedEffects[nIndex];
                if (pOther->m_nID != pEffect->m_nID)
                {
                    if (pOther->m_nType == EFFECT_MOVEMENT_SPEED_INCREASE)
                    {
                        fFactor = pOther->GetInteger(0) * 0.01f + fFactor;
                    }
                    else if (pOther->m_nType == EFFECT_MOVEMENT_SPEED_DECREASE)
                    {
                        fFactor = fFactor - pOther->GetInteger(0) * 0.01f;
                    }
                }
            }
            pCreature->SetMovementRateFactor(fFactor);
        }
    }
    return 1;
}
// PC 0x00536360 GOG 0x005380C0 Xbox 0x002194E0
int CSWSEffectListHandler::OnRemoveForceResistanceIncrease(CSWSObject* pObject,
                                                           CGameEffect* pEffect)
{
    CSWSCreatureStats* pStats;
    CGameEffect* pOther;
    int nIndex;
    int nMaximum;
    int nPenalty;
    short nType;

    if (pObject->AsSWSCreature() != NULL)
    {
        pStats = pObject->AsSWSCreature()->m_pStats;
        nMaximum = 0;
        nIndex = 0;
        nPenalty = 0;
        for (; nIndex < pObject->m_appliedEffects.num; nIndex++)
        {
            pOther = pObject->m_appliedEffects[nIndex];
            if (pOther->m_nID != pEffect->m_nID)
            {
                nType = pOther->m_nType;
                if (nType == EFFECT_FORCE_RESISTANCE_INCREASE || nType == EFFECT_FORCE_RESISTANCE_DECREASE)
                {
                    if (pOther->m_nType == EFFECT_FORCE_RESISTANCE_DECREASE)
                    {
                        nPenalty = pOther->GetInteger(0);
                    }
                    else if (pOther->GetInteger(0) > nMaximum)
                    {
                        nMaximum =
                            pObject->m_appliedEffects[nIndex]->GetInteger(
                                0);
                    }
                }
                else if (pOther->m_nType > EFFECT_FORCE_RESISTANCE_DECREASE)
                {
                    break;
                }
            }
        }
        if (pObject->AsSWSCreature() != NULL)
        {
            pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
        }
        pStats->SetForceResistance(nMaximum - nPenalty);
    }
    return 1;
}
// PC 0x00536440 GOG 0x005381A0 Xbox 0x002195C0
int CSWSEffectListHandler::OnRemoveForceResistanceDecrease(CSWSObject* pObject,
                                                           CGameEffect* pEffect)
{
    CSWSCreatureStats* pStats;
    CGameEffect* pOther;
    int nIndex;
    int nMaximum;
    short nType;

    if (pObject->AsSWSCreature() != NULL)
    {
        pStats = pObject->AsSWSCreature()->m_pStats;
        nMaximum = 0;
        for (nIndex = 0; nIndex < pObject->m_appliedEffects.num; nIndex++)
        {
            pOther = pObject->m_appliedEffects[nIndex];
            nType = pOther->m_nType;
            if (nType == EFFECT_FORCE_RESISTANCE_INCREASE || nType == EFFECT_FORCE_RESISTANCE_DECREASE)
            {
                if (pOther != pEffect)
                {
                    if (nType == EFFECT_FORCE_RESISTANCE_DECREASE)
                    {
                        pOther->GetInteger(0);
                    }
                    else if (pOther->GetInteger(0) > nMaximum)
                    {
                        nMaximum =
                            pObject->m_appliedEffects[nIndex]->GetInteger(
                                0);
                    }
                }
            }
            else if (pOther->m_nType > EFFECT_FORCE_RESISTANCE_DECREASE)
            {
                break;
            }
        }
        if (pObject->AsSWSCreature() != NULL)
        {
            pObject->AsSWSCreature()->m_bUpdateCombatInformation = TRUE;
        }
        pStats->SetForceResistancePenalty(nMaximum);
    }
    return 1;
}
// PC 0x00536510 GOG 0x00538270 Xbox 0x00219690
int CSWSEffectListHandler::OnApplyDisease(CSWSObject* pObject,
                                          CGameEffect* pEffect,
                                          BOOL bLoadingModule)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        if (!bLoadingModule)
        {
            if ((pEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
                CGameEffect::DURATION_TYPE_INSTANTANEOUS)
            {
                pEffect->m_nSubType =
                    (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_PERMANENT;
            }
#ifdef _XBOX
            CTwoDimArrays* pArraysForDisease = g_pRules->Get2DArrays();
            EXOXBOXASSERT(pArraysForDisease->m_pDisease);
            C2DA* pDisease = pArraysForDisease->m_pDisease;
#else
            C2DA* pDisease = g_pRules->Get2DArrays()->m_pDisease;
#endif
            CWorldTimer* pWorldTimer = g_pAppManager->GetServerExoApp()->GetWorldTimer();
            int nDisease = pEffect->GetInteger(0);
            if (pObject->AsSWSCreature()->m_bPlotObject)
            {
                return 1;
            }
            CSWSCreature* pCreator = g_pAppManager->GetServerExoApp()
                ->GetCreatureByGameObjectID(pEffect->GetCreator());
            CSWSCreatureStats* pStats = pObject->AsSWSCreature()->m_pStats;
            if (pStats->GetEffectImmunity(IMMUNITY_TYPE_DISEASE, pCreator))
            {
                CSWCCMessageData* pMessageData = new CSWCCMessageData;
                pMessageData->SetObjectID(0, pObject->GetId());
                if (pCreator != NULL)
                {
                    CSWCCMessageData* pCreatorMessageData = new CSWCCMessageData;
                    pMessageData->CopyTo(pCreatorMessageData);
                    pCreator->SendFeedbackMessage(CSWSCreature::FEEDBACK_DISEASE_IMMUNITY,
                                                  pCreatorMessageData);
                }
                pObject->AsSWSCreature()->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_DISEASE_IMMUNITY, pMessageData);
                return 1;
            }
            for (int nIndex = 0; nIndex < pObject->m_appliedEffects.num; nIndex++)
            {
                if (pObject->m_appliedEffects[nIndex]->GetEffectType() == EFFECT_DISEASE)
                {
                    return 1;
                }
            }

            int nFirstSave;
            pDisease->GetINTEntry(nDisease, "First_Save", &nFirstSave);
            if (pObject->AsSWSCreature()->SavingThrowRoll(CSWSCreature::SAVING_THROW_FORT,
                    (unsigned short)nFirstSave, CSWSCreature::SAVING_THROW_TYPE_DISEASE,
                    pEffect->GetCreator(), TRUE, 0, FALSE) != 0)
            {
                return 1;
            }
            int nName;
            pDisease->GetINTEntry(nDisease, "Name", &nName);
            if (pObject->AsSWSCreature() != NULL)
            {
                pObject->AsSWSCreature()->DisplayFloatyDataToSelf(0);
            }
            unsigned long nCalendarDay;
            unsigned long nTimeOfDay;
            pWorldTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);
            int nIncubationHours;
            pDisease->GetINTEntry(nDisease, "Incu_Hours", &nIncubationHours);
#ifdef _XBOX
            CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
            unsigned long nIncubationDay;
            unsigned long nIncubationTime;
            pWorldTimer->AddWorldTimes(nCalendarDay, nTimeOfDay, 0,
                nIncubationHours * CWorldTimer::MILLISECONDS_IN_MINUTE * pModule->m_nMinutesPerHour,
                &nIncubationDay, &nIncubationTime);
#else
            unsigned long nIncubationMilliseconds =
                nIncubationHours * CWorldTimer::MILLISECONDS_IN_MINUTE *
                g_pAppManager->GetServerExoApp()->GetModule()->m_nMinutesPerHour;
            unsigned long nIncubationDay;
            unsigned long nIncubationTime;
            pWorldTimer->AddWorldTimes(nCalendarDay, nTimeOfDay, 0,
                nIncubationMilliseconds, &nIncubationDay, &nIncubationTime);
#endif
            pEffect->SetInteger(3, nIncubationDay);
            pEffect->SetInteger(4, nIncubationTime);
        }

        CGameEffect* pVisualEffect = new CGameEffect(pEffect);
        pVisualEffect->m_nType = EFFECT_VISUALEFFECT;
        pVisualEffect->SetInteger(0, VFX_DISEASE);
        pObject->ApplyEffect(pVisualEffect, bLoadingModule, FALSE);
        return 0;
    }
    return 1;
}
// PC 0x00536880 GOG 0x005385E0 Xbox 0x00219990
int CSWSEffectListHandler::OnApplyHasteOrSlow(CSWSObject* pObject,
                                              CGameEffect* pEffect,
                                              BOOL bLoadingModule)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        BOOL bHaste = pEffect->GetEffectType() == EFFECT_HASTE;
        OBJECT_ID oidCreator = pEffect->m_oidCreator;
        CSWSCreature* pCreator =
            g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                oidCreator);
        if (!bHaste)
        {
            CSWSCreature* pCreature = pObject->AsSWSCreature();
            CSWSCreatureStats* pStats = pCreature->m_pStats;
            if (pStats->GetEffectImmunity(
                    CSWSCreatureStats::IMMUNITY_TYPE_SLOW, pCreator))
            {
                CSWCCMessageData* pMessageData = new CSWCCMessageData;
                pMessageData->SetObjectID(0, pObject->GetId());
                if (pCreator != NULL)
                {
                    CSWCCMessageData* pCreatorMessageData = new CSWCCMessageData;
                    pMessageData->CopyTo(pCreatorMessageData);
                    pCreator->SendFeedbackMessage(
                        CSWSCreature::FEEDBACK_SLOW_IMMUNITY, pCreatorMessageData);
                }
                pObject->AsSWSCreature()->SendFeedbackMessage(
                    CSWSCreature::FEEDBACK_SLOW_IMMUNITY, pMessageData);
                return 1;
            }
        }
        int nTotal = 0;
        int nNumEffects = pObject->m_appliedEffects.num;
        int nIndex;
        for (nIndex = 0; nIndex < nNumEffects; nIndex++)
        {
            int nType = pObject->m_appliedEffects[nIndex]->GetEffectType();
            if (nType == EFFECT_HASTE)
            {
                nTotal++;
            }
            else if (nType == EFFECT_SLOW)
            {
                nTotal--;
            }
            else if (nType > EFFECT_SLOW)
            {
                break;
            }
        }
        int nNewState = nTotal + (bHaste ? 1 : -1);
        nNewState = max(min(nNewState, 1), -1);
        nTotal = max(min(nTotal, 1), -1);
        if (nTotal != nNewState)
        {
            if (nTotal > 0)
            {
                for (nIndex = 0; nIndex < nNumEffects; nIndex++)
                {
                    if (pObject->m_appliedEffects[nIndex]->GetEffectType() ==
                        EFFECT_HASTE_INTERNAL)
                    {
                        pObject->RemoveEffectById(
                            pObject->m_appliedEffects[nIndex]->m_nID);
                        break;
                    }
                    else if (pObject->m_appliedEffects[nIndex]->GetEffectType() >
                             EFFECT_HASTE_INTERNAL)
                    {
                        break;
                    }
                }
            }
            else if (nTotal < 0)
            {
                for (nIndex = 0; nIndex < nNumEffects; nIndex++)
                {
                    if (pObject->m_appliedEffects[nIndex]->GetEffectType() ==
                        EFFECT_SLOW_INTERNAL)
                    {
                        pObject->RemoveEffectById(
                            pObject->m_appliedEffects[nIndex]->m_nID);
                        break;
                    }
                    else if (pObject->m_appliedEffects[nIndex]->GetEffectType() >
                             EFFECT_SLOW_INTERNAL)
                    {
                        break;
                    }
                }
            }
            else
            {
                CGameEffect* pInternalEffect = new CGameEffect(1);
                pInternalEffect->m_nSubType =
                    (pInternalEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_INNATE;
                pInternalEffect->m_nSubType =
                    (pInternalEffect->m_nSubType &
                     (unsigned short)~SUBTYPE_SUPERNATURAL) |
                    SUBTYPE_MAGICAL;
                pInternalEffect->m_nSpellId = pEffect->m_nSpellId;
                pInternalEffect->m_bExposed = FALSE;
                pInternalEffect->m_nType = nNewState > 0 ?
                    EFFECT_HASTE_INTERNAL : EFFECT_SLOW_INTERNAL;
                pObject->ApplyEffect(pInternalEffect, bLoadingModule, FALSE);
            }
        }
    }
    return 0;
}
// PC 0x00536B40 GOG 0x005388A0 Xbox 0x00219BF0
int CSWSEffectListHandler::OnRemoveHasteOrSlow(CSWSObject* pObject,
                                            CGameEffect* pEffect)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        pObject->AsSWSCreature()->m_bHasted = FALSE;
        pObject->AsSWSCreature()->m_bSlowed = FALSE;

        int nTotal = 0;
        BOOL bHaste = pEffect->GetEffectType() == EFFECT_HASTE;
        int nNumEffects = pObject->m_appliedEffects.num;
        int nIndex;
        for (nIndex = 0; nIndex < nNumEffects; nIndex++)
        {
            int nType = pObject->m_appliedEffects[nIndex]->GetEffectType();
            if (nType == EFFECT_HASTE)
            {
                nTotal++;
            }
            else if (nType == EFFECT_SLOW)
            {
                nTotal--;
            }
            else if (nType > EFFECT_SLOW)
            {
                break;
            }
        }
        int nNewState = max(min(nTotal + (bHaste ? -1 : 1), 1), -1);
        nTotal = max(min(nTotal, 1), -1);
        if (nTotal != nNewState)
        {
            if (nTotal > 0)
            {
                for (nIndex = 0; nIndex < nNumEffects; nIndex++)
                {
                    if (pObject->m_appliedEffects[nIndex]->GetEffectType() ==
                        EFFECT_HASTE_INTERNAL)
                    {
                        pObject->RemoveEffectById(
                            pObject->m_appliedEffects[nIndex]->m_nID);
                        break;
                    }
                    else if (pObject->m_appliedEffects[nIndex]->GetEffectType() >
                             EFFECT_HASTE_INTERNAL)
                    {
                        break;
                    }
                }
            }
            else if (nTotal < 0)
            {
                for (nIndex = 0; nIndex < nNumEffects; nIndex++)
                {
                    if (pObject->m_appliedEffects[nIndex]->GetEffectType() ==
                        EFFECT_SLOW_INTERNAL)
                    {
                        pObject->RemoveEffectById(
                            pObject->m_appliedEffects[nIndex]->m_nID);
                        break;
                    }
                    else if (pObject->m_appliedEffects[nIndex]->GetEffectType() >
                             EFFECT_SLOW_INTERNAL)
                    {
                        break;
                    }
                }
            }
            else
            {
                CGameEffect* pInternalEffect = new CGameEffect(1);
                pInternalEffect->m_nSubType =
                    (pInternalEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
                    CGameEffect::DURATION_TYPE_INNATE;
                pInternalEffect->m_nSubType =
                    (pInternalEffect->m_nSubType & (unsigned short)~SUBTYPE_SUPERNATURAL) |
                    SUBTYPE_MAGICAL;
                pInternalEffect->m_bExposed = FALSE;
                pInternalEffect->m_nType = nNewState > 0 ?
                    EFFECT_HASTE_INTERNAL : EFFECT_SLOW_INTERNAL;
                pObject->ApplyEffect(pInternalEffect, FALSE, FALSE);
            }
        }
    }
    return 1;
}
// PC 0x00536D30 GOG 0x00538A90 Xbox 0x00219DB0
int CSWSEffectListHandler::OnApplyVision(CSWSObject* pObject,
                                         CGameEffect* pEffect,
                                         BOOL bLoadingModule)
{
    CGameEffect* pVisionEffect;

    if (pObject->AsSWSCreature() != NULL)
    {
        pEffect->GetInteger(0);
        pVisionEffect = new CGameEffect(pEffect);
        if (pVisionEffect != NULL)
        {
            pVisionEffect->m_nType = EFFECT_VISUALEFFECT;
            delete pVisionEffect;
        }
    }
    return 1;
}
// PC 0x00536DD0 GOG 0x00538B30 Xbox 0x00219E10
int CSWSEffectListHandler::OnRemoveLimitMovementSpeed(CSWSObject* pObject,
                                                      CGameEffect* pEffect)
{
    CExoArrayList<CGameEffect*>* pList;
    CGameEffect* pOther;
    int nCount;
    int nIndex;
    BOOL bLimited;

    if (pObject->AsSWSCreature() != NULL)
    {
        pList = &pObject->AsSWSCreature()->m_appliedEffects;
        nCount = pList->num;
        bLimited = FALSE;
        if (nCount > 0)
        {
            for (nIndex = 0; nIndex < nCount; nIndex++)
            {
                pOther = (*pList)[nIndex];
                if (pOther->m_nType > EFFECT_LIMIT_MOVEMENT_SPEED)
                {
                    break;
                }
                if (pOther->m_nType == EFFECT_LIMIT_MOVEMENT_SPEED && pOther != pEffect)
                {
                    bLimited = TRUE;
                    break;
                }
            }
        }
        pObject->AsSWSCreature()->m_bForcedWalk = bLimited;
    }
    return 1;
}
// PC 0x00536E40 GOG 0x00538BA0 Xbox 0x00219E80
int CSWSEffectListHandler::OnRemoveSpecialWalkAnimation(CSWSObject* pObject,
                                                        CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CExoArrayList<CGameEffect*>* pList;
    CGameEffect* pOther;
    int nCount;
    int nIndex;
    char nAnimation;

    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        pList = &pCreature->m_appliedEffects;
        nAnimation = 0;
        if (pList != NULL)
        {
            nCount = pList->num;
            if (nCount > 0)
            {
                for (nIndex = 0; nIndex < nCount; nIndex++)
                {
                    pOther = (*pList)[nIndex];
                    if (pOther != pEffect)
                    {
                        if (pOther->m_nType == EFFECT_SETWALKANIMATION)
                        {
                            nAnimation = pOther->GetInteger(0);
                            break;
                        }
                        if (pOther->m_nType > EFFECT_SETWALKANIMATION)
                        {
                            break;
                        }
                    }
                }
            }
        }
        pCreature->m_nSpecialWalkAnimation = nAnimation;
    }
    return 1;
}
// PC 0x00536EC0 GOG 0x00538C20 Xbox 0x00219F00
int CSWSEffectListHandler::OnRemoveEffectIcon(CSWSObject* pObject,
                                              CGameEffect* pEffect)
{
    CExoArrayList<CEffectIconObject*>* pIcons;
    CGameEffect* pOther;
    unsigned short nIndex;
    unsigned char nIcon;
    BOOL bStillActive;

    if (pObject->AsSWSCreature() != NULL)
    {
        pIcons = &pObject->AsSWSCreature()->m_lstEffectIcons;
        unsigned short nFirstEffect =
            pObject->AsSWSCreature()->m_pStats->m_nEffectIconPtr;
        nIcon = pEffect->GetInteger(0);
        bStillActive = FALSE;
        for (unsigned short nEffect = nFirstEffect;
             nEffect < pObject->m_appliedEffects.num; nEffect++)
        {
            pOther = pObject->m_appliedEffects[nEffect];
            if (pOther->m_nType != EFFECT_EFFECT_ICON)
            {
                break;
            }
            if (pOther != pEffect && pOther->GetInteger(0) == nIcon)
            {
                bStillActive = TRUE;
            }
        }
        for (nIndex = pIcons->num - 1; nIndex >= 0; nIndex--)
        {
            if ((*pIcons)[nIndex]->m_nIcon == nIcon)
            {
                break;
            }
        }
        if (!bStillActive)
        {
            delete (*pIcons)[nIndex];
            pIcons->DelIndex(nIndex);
        }
    }
    return 1;
}
// PC 0x00536FC0 GOG 0x00538D20 Xbox 0x0021A010
BOOL CSWSEffectListHandler::OnApplyDisguise(CSWSObject* pObject,
                                         CGameEffect* pEffect,
                                         BOOL bLoadingModule)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    if (pCreature == NULL)
    {
        return TRUE;
    }
    if (!bLoadingModule && pCreature->GetDead())
    {
        return TRUE;
    }
    CExoArrayList<CGameEffect*>* pEffects = &pCreature->m_appliedEffects;
    if (pEffects == NULL)
    {
        return TRUE;
    }
    int nNumEffects = pEffects->num;
    int nIndex;
    for (nIndex = 0; nIndex < nNumEffects; nIndex++)
    {
        if ((*pEffects)[nIndex]->m_nType == EFFECT_DISGUISE &&
            (*pEffects)[nIndex]->m_nID != pEffect->m_nID)
        {
            (*pEffects)[nIndex]->SetInteger(1, 1);
            pCreature->RemoveEffectById((*pEffects)[nIndex]->m_nID);
            break;
        }
    }
    int nAppearance = pEffect->GetInteger(0);
    pCreature->Disguise(nAppearance, pEffect, bLoadingModule);
    return FALSE;
}
// PC 0x005379D0 GOG 0x00539730 Xbox 0x0021A9C0
int CSWSEffectListHandler::OnApplyInvisibility(CSWSObject* pObject,
                                               CGameEffect* pGameEffect,
                                               BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSModule* pModule;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        if (pGameEffect != NULL)
        {
            pModule = g_pAppManager->m_pServerExoApp->GetModule();
            pModule->m_pInvisibleCreaturesList.AddUnique(pCreature->m_nId);
        }
    }
    return 0;
}
// PC 0x00537A20 GOG 0x00539780 Xbox 0x0021AA10
int CSWSEffectListHandler::OnRemoveInvisibility(CSWSObject* pObject,
                                                CGameEffect* pEffect)
{
    if (NWSEFFECTLIST_DEBUG)
    {
        EXOLOG("CSWSEffectListHandler::OnRemoveInvisibility() apply %d\n", OnApplyInvisibility(pObject, pEffect, FALSE));
    }
    CSWSCreature* pCreature;
    CGameEffect* pOther;
    CSWSModule* pModule;
    BOOL bStillInvisible;
    int nIndex;
    OBJECT_ID oidCreature;

    bStillInvisible = FALSE;
    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        for (nIndex = pCreature->m_pStats->m_nInvisibilityPtr;
             nIndex < pCreature->m_appliedEffects.num; nIndex++)
        {
            pOther = pCreature->m_appliedEffects[nIndex];
            if (pOther->m_nType > EFFECT_SANCTUARY)
            {
                break;
            }
            if ((pOther->m_nType == EFFECT_INVISIBILITY ||
                 pOther->m_nType == EFFECT_SANCTUARY) &&
                pEffect->m_nID != pOther->m_nID)
            {
                bStillInvisible = TRUE;
            }
        }
        if (!bStillInvisible)
        {
            pModule = g_pAppManager->GetServerExoApp()->GetModule();
            oidCreature = pCreature->m_nId;
            if (pModule->m_pInvisibleCreaturesList.Contains(oidCreature))
            {
                pModule->m_pInvisibleCreaturesList.Remove(oidCreature);
            }
        }
    }
    return 1;
}
// PC 0x00537B00 GOG 0x00539860 Xbox 0x0021AAF0
int CSWSEffectListHandler::OnApplySanctuary(CSWSObject* pObject,
                                            CGameEffect* pEffect,
                                            BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CSWSCreature* pOther;
    CSWSArea* pArea;
    CSWSModule* pModule;
    CSWVisibilityNode* pNode;
    unsigned char nDC;
    int nObject;

    if (pObject->AsSWSCreature() != NULL)
    {
        CExoArrayList<unsigned long> lstCreatures;

        pCreature = pObject->AsSWSCreature();
        pArea = pCreature->GetArea();
        if (pArea != NULL)
        {
            nDC = pEffect->GetInteger(4);
            for (nObject = 0; nObject < pArea->m_aGameObjects.num; nObject++)
            {
                pOther = g_pAppManager->GetServerExoApp()
                             ->GetCreatureByGameObjectID(
                                 pArea->m_aGameObjects[nObject]);
                if (pOther != NULL && pOther->GetId() != pCreature->GetId())
                {
                    pNode = pOther->GetVisibleListElement(pCreature->GetId());
                    if (pNode != NULL)
                    {
                        if (pOther->SavingThrowRoll(
                                CSWSCreature::SAVING_THROW_WILL, nDC, CSWSCreature::SAVING_THROW_TYPE_NONE,
                                pCreature->GetId(), TRUE, 0, FALSE) == 0)
                        {
                            pCreature->PacifyCreature(pOther->GetId());
                            pNode->m_nSanctuary = CSWVisibilityNode::SANCTUARY_SAVE_FAILED;
                        }
                        else
                        {
                            pNode->m_nSanctuary = CSWVisibilityNode::SANCTUARY_SAVE_SUCCEEDED;
                        }
                    }
                }
            }
            pModule = g_pAppManager->GetServerExoApp()->GetModule();
            pModule->m_pInvisibleCreaturesList.AddUnique(pCreature->GetId());
        }
    }
    return 0;
}
// PC 0x00537C60 GOG 0x005399C0 Xbox 0x0021AC10
int CSWSEffectListHandler::OnRemoveSanctuary(CSWSObject* pObject,
                                           CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CSWSCreature* pOther;
    CSWSArea* pArea;
    CSWSModule* pModule;
    CSWVisibilityNode* pNode;
    CGameEffect* pOtherEffect;
    int nObject;
    int nIndex;
    int nNumEffects;
    unsigned char nSanctuary;
    BOOL bStillInvisible;
    BOOL bStillSanctuary;
    OBJECT_ID oidCreature;

    if (pObject->AsSWSCreature() != NULL)
    {
        bStillInvisible = FALSE;
        bStillSanctuary = FALSE;
        pCreature = pObject->AsSWSCreature();
        pArea = pCreature->GetArea();
        if (pArea != NULL)
        {
            CExoArrayList<OBJECT_ID> lstCreatures;
            for (nObject = 0; nObject < pArea->m_aGameObjects.num; nObject++)
            {
                pOther = g_pAppManager->GetServerExoApp()
                             ->GetCreatureByGameObjectID(
                                 pArea->m_aGameObjects[nObject]);
                if (pOther != NULL)
                {
                    pNode = pOther->GetVisibleListElement(pCreature->GetId());
                    if (pNode != NULL)
                    {
                        nSanctuary = pNode->m_nSanctuary;
                        if (nSanctuary == CSWVisibilityNode::SANCTUARY_SAVE_FAILED)
                        {
                            lstCreatures.Add(pOther->GetId());
                        }
                        else if (nSanctuary == CSWVisibilityNode::SANCTUARY_SAVE_SUCCEEDED)
                        {
                            pNode->m_nSanctuary = CSWVisibilityNode::SANCTUARY_SAVE_NOT_ROLLED;
                        }
                    }
                }
            }
            nIndex = pCreature->GetStats()->m_nInvisibilityPtr;
            nNumEffects = pCreature->m_appliedEffects.num;
            for (; nIndex < nNumEffects; nIndex++)
            {
                pOtherEffect = pCreature->m_appliedEffects[nIndex];
                if (pOtherEffect->m_nType > EFFECT_SANCTUARY)
                {
                    break;
                }
                if (pOtherEffect->m_nType == EFFECT_INVISIBILITY ||
                    pOtherEffect->m_nType == EFFECT_SANCTUARY)
                {
                    unsigned __int64 nEffectID = pEffect->m_nID;
                    unsigned __int64 nOtherID = pOtherEffect->m_nID;
                    if (nEffectID != nOtherID)
                    {
                        bStillInvisible = TRUE;
                        if (pOtherEffect->m_nType == EFFECT_SANCTUARY)
                        {
                            bStillSanctuary = TRUE;
                        }
                    }
                }
            }
            if (!bStillInvisible)
            {
                pModule = g_pAppManager->GetServerExoApp()->GetModule();
                oidCreature = pCreature->GetId();
                if (pModule->m_pInvisibleCreaturesList.Contains(oidCreature))
                {
                    pModule->m_pInvisibleCreaturesList.Remove(oidCreature);
                }
            }
            if (!bStillSanctuary)
            {
                int nNumCreatures = lstCreatures.num;
                for (nObject = 0; nObject < nNumCreatures; nObject++)
                {
                    pOther = g_pAppManager->GetServerExoApp()
                                 ->GetCreatureByGameObjectID(
                                     lstCreatures[nObject]);
                    if (pOther != NULL)
                    {
                        pOther->RemoveFromVisibleList(pCreature->GetId());
                    }
                }
            }
        }
    }
    return 1;
}
// PC 0x00537ED0 GOG 0x00539C30 Xbox 0x0021AE50
int CSWSEffectListHandler::OnApplyDispelAllMagic(CSWSObject* pObject,
                                               CGameEffect* pEffect,
                                               BOOL bLoadingModule)
{
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    CExoArrayList<CGameEffect*>* pEffects = &pObject->m_appliedEffects;
    CGameObject* pCreator;
    OBJECT_ID oidCreator = pEffect->m_oidCreator;
    if (pObjectArray->GetGameObject(oidCreator, &pCreator) ==
            CGameObjectArray::SUCCESS &&
        pCreator != NULL && pCreator->AsSWSCreature() != NULL)
    {
        CSWSCreatureStats* pStats = pCreator->AsSWSCreature()->m_pStats;
        int nDispelLevel = pStats->GetLevel(FALSE);
        CExoArrayList<unsigned __int64> lstDispelled;
        CSWCCMessageData* pMessageData = new CSWCCMessageData;
        pMessageData->SetObjectID(0, pObject->GetId());
        int nDispelled = 0;
        for (int i = 0; i < pEffects->num; i++)
        {
            CGameEffect* pAppliedEffect = (*pEffects)[i];
            if ((pAppliedEffect->m_nSubType & CGameEffect::SUBTYPE_MASK) ==
                    SUBTYPE_MAGICAL &&
                ((pAppliedEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
                     CGameEffect::DURATION_TYPE_TEMPORARY ||
                 (pAppliedEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
                     CGameEffect::DURATION_TYPE_PERMANENT))
            {
                unsigned __int64 nEffectId = pAppliedEffect->m_nID;
                unsigned long nSpellId = pAppliedEffect->m_nSpellId;
                if (!lstDispelled.Contains(nEffectId))
                {
                    CGameObject* pEffectCreator;
                    int nCasterLevel;
                    OBJECT_ID oidEffectCreator = pAppliedEffect->m_oidCreator;
                    if (pObjectArray->GetGameObject(oidEffectCreator,
                                                   &pEffectCreator) ==
                            CGameObjectArray::SUCCESS &&
                        pEffectCreator->AsSWSCreature() != NULL)
                    {
                        pStats = pEffectCreator->AsSWSCreature()->m_pStats;
                        nCasterLevel = pStats->GetLevel(FALSE);
                    }
                    else
                    {
                        nCasterLevel = 0;
                    }
                    if (g_pRules->RollDice(1, 20) + nDispelLevel >
                        nCasterLevel + DISPEL_DIFFICULTY_BASE)
                    {
                        OBJECT_ID oidTarget = pObject->GetId();
                        OBJECT_ID oidDispelCreator = pEffect->m_oidCreator;
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()
                            ->AddEventDeltaTime(0, 0, oidDispelCreator,
                                               oidTarget,
                                               CServerAIMaster::EVENT_REMOVE_EFFECT,
                                               pAppliedEffect);
                        if (pAppliedEffect->m_nSpellId != CGameEffect::SPELL_ID_INVALID)
                        {
                            pMessageData->SetInteger(++nDispelled, nSpellId);
                        }
                    }
                    lstDispelled.AddUnique(nEffectId);
                }
            }
        }
        pMessageData->SetInteger(0, nDispelled);
        if (nDispelled > 0)
        {
            CSWSClient* pClient = g_pAppManager->GetServerExoApp()
                                     ->GetClientObjectByObjectId(pObject->GetId());
            if (pClient != NULL)
            {
                g_pAppManager->GetServerExoApp()->GetSWSMessage()
                    ->SendServerToPlayerCCMessage(pClient->GetPlayerId(),
                                                 CSWSMessage::CC_MESSAGE_DISPEL_MAGIC,
                                                 pMessageData, NULL);
            }
            if (pCreator->GetId() != pObject->GetId())
            {
                pClient = g_pAppManager->GetServerExoApp()
                              ->GetClientObjectByObjectId(pCreator->GetId());
                if (pClient != NULL)
                {
                    g_pAppManager->GetServerExoApp()->GetSWSMessage()
                        ->SendServerToPlayerCCMessage(pClient->GetPlayerId(),
                                                     CSWSMessage::CC_MESSAGE_DISPEL_MAGIC,
                                                     pMessageData, NULL);
                }
            }
        }
        delete pMessageData;
    }
    return 1;
}
// PC 0x005381C0 GOG 0x00539F20 Xbox 0x0021B110
int CSWSEffectListHandler::OnApplyDispelBestMagic(CSWSObject* pObject,
                                                CGameEffect* pEffect,
                                                BOOL bLoadingModule)
{
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    CExoArrayList<CGameEffect*>* pEffects = &pObject->m_appliedEffects;
    CGameObject* pCreator;
    OBJECT_ID oidCreator = pEffect->m_oidCreator;
    if (pObjectArray->GetGameObject(oidCreator, &pCreator) ==
            CGameObjectArray::SUCCESS &&
        pCreator != NULL && pCreator->AsSWSCreature() != NULL)
    {
        CSWSCreatureStats* pStats = pCreator->AsSWSCreature()->m_pStats;
        int nDispelLevel = pStats->GetLevel(FALSE);
        CExoArrayList<unsigned __int64> lstResisted;
        BOOL bDispelled = FALSE;
        BOOL bFound;
        do
        {
            bFound = FALSE;
            int nBestEffect;
            for (int i = 0; i < pEffects->num && !bFound; i++)
            {
                CGameEffect* pAppliedEffect = (*pEffects)[i];
                if ((pAppliedEffect->m_nSubType & CGameEffect::SUBTYPE_MASK) ==
                        SUBTYPE_MAGICAL &&
                    ((pAppliedEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
                         CGameEffect::DURATION_TYPE_TEMPORARY ||
                     (pAppliedEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
                         CGameEffect::DURATION_TYPE_PERMANENT))
                {
                    unsigned __int64 nEffectId = pAppliedEffect->m_nID;
                    if (!lstResisted.Contains(nEffectId))
                    {
                        OBJECT_ID oidEffectCreator = pAppliedEffect->m_oidCreator;
                        CSWSCreature* pEffectCreator = g_pAppManager
                            ->GetServerExoApp()->GetCreatureByGameObjectID(
                                oidEffectCreator);
                        if (pEffectCreator != NULL)
                        {
                            pStats = pEffectCreator->m_pStats;
                            if (pStats->GetLevel(FALSE) > 0)
                            {
                                nBestEffect = i;
                                bFound = TRUE;
                            }
                        }
                        else
                        {
                            nBestEffect = i;
                            bFound = TRUE;
                        }
                    }
                }
            }
            if (bFound)
            {
                CGameEffect* pBestEffect = (*pEffects)[nBestEffect];
                if (g_pRules->RollDice(1, 20) + nDispelLevel >
                    DISPEL_DIFFICULTY_BASE)
                {
                    if (pBestEffect->m_nSpellId != CGameEffect::SPELL_ID_INVALID)
                    {
                        CSWCCMessageData* pMessageData = new CSWCCMessageData;
                        pMessageData->SetObjectID(0, pObject->GetId());
                        pMessageData->SetInteger(0, 1);
                        unsigned long nSpellId = pBestEffect->m_nSpellId;
                        pMessageData->SetInteger(1, nSpellId);
                        CSWSClient* pClient = g_pAppManager->GetServerExoApp()
                            ->GetClientObjectByObjectId(pObject->GetId());
                        if (pClient != NULL)
                        {
                            g_pAppManager->GetServerExoApp()->GetSWSMessage()
                                ->SendServerToPlayerCCMessage(
                                    pClient->GetPlayerId(),
                                    CSWSMessage::CC_MESSAGE_DISPEL_MAGIC,
                                    pMessageData, NULL);
                        }
                        delete pMessageData;
                    }
                    OBJECT_ID oidTarget = pObject->GetId();
                    OBJECT_ID oidDispelCreator = pEffect->m_oidCreator;
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()
                        ->AddEventDeltaTime(0, 0, oidDispelCreator, oidTarget,
                                           CServerAIMaster::EVENT_REMOVE_EFFECT,
                                           pBestEffect);
                    bDispelled = TRUE;
                }
                else
                {
                    lstResisted.Add(pBestEffect->m_nID);
                }
            }
        } while (bFound && !bDispelled);
    }
    return 1;
}
// PC 0x005384E0 GOG 0x0053A240 Xbox 0x0021B3F0
int CSWSEffectListHandler::OnApplyBonusFeat(CSWSObject* pObject,
                                            CGameEffect* pEffect,
                                            BOOL bLoadingModule)
{
    unsigned short nFeat;

    if (pObject->AsSWSCreature() == NULL)
    {
        return 1;
    }
    nFeat = pEffect->GetInteger(0);
    pObject->AsSWSCreature()->m_pStats->m_lstBonusFeats.Add(nFeat);
    return 0;
}
// PC 0x00538550 GOG 0x0053A2B0 Xbox 0x0021B460
int CSWSEffectListHandler::OnRemoveBonusFeat(CSWSObject* pObject,
                                             CGameEffect* pGameEffect)
{
    unsigned short nFeat;
    CSWSCreature* pCreature;

    if (pObject->AsSWSCreature() != NULL)
    {
        nFeat = pGameEffect->GetInteger(0);
        pCreature = pObject->AsSWSCreature();
        pCreature->m_pStats->m_lstBonusFeats.Remove(nFeat);
    }
    return 1;
}
// PC 0x00537090 GOG 0x00538DF0 Xbox 0x0021A0E0
int CSWSEffectListHandler::OnRemoveSeeInvisible(CSWSObject* pObject,
                                                CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CGameEffect* pOther;
    int nIndex;
    int nCount;
    int nFlags;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        nIndex = pCreature->m_pStats->m_nSeeInvisiblePtr;
        nCount = pCreature->m_appliedEffects.num;
        nFlags =
            pCreature->m_nVisionType & ~CSWSCreature::VISION_SEE_INVISIBLE;
        if (nIndex < nCount)
        {
            do
            {
                pOther = pCreature->m_appliedEffects[nIndex];
                if (pOther->m_nType > EFFECT_SEEINVISIBLE)
                {
                    break;
                }
                if (pOther->m_nType == EFFECT_SEEINVISIBLE && pOther != pEffect)
                {
                    nFlags |= CSWSCreature::VISION_SEE_INVISIBLE;
                }
                nIndex++;
            } while (nIndex < nCount);
        }
        pCreature->m_nVisionType = nFlags;
    }
    return 1;
}
// PC 0x00537110 GOG 0x00538E70 Xbox 0x0021A160
int CSWSEffectListHandler::OnApplyUltraVision(CSWSObject* pObject,
                                              CGameEffect* pEffect,
                                              BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CExoArrayList<CGameEffect*>* pEffects;
    CGameEffect* pVisionEffect;
    CGameEffect* pBlindness;
    CGameEffect* pOther;
    int nIndex;
    int nOtherIndex;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        pEffects = &pCreature->m_appliedEffects;
        pVisionEffect = new CGameEffect(pEffect);
        pVisionEffect->m_nType = EFFECT_VISION;
        pVisionEffect->SetInteger(0, VISION_EFFECT_TYPE_ULTRAVISION);
        pCreature->ApplyEffect(pVisionEffect, bLoadingModule, FALSE);
        pCreature->m_nVisionType |= CSWSCreature::VISION_ULTRAVISION;
        for (nIndex = pCreature->m_pStats->m_nBlindnessPtr;
             nIndex < pEffects->num &&
             (*pEffects)[nIndex]->m_nType <= EFFECT_BLINDNESS;
             nIndex++)
        {
            pBlindness = (*pEffects)[nIndex];
            if (pBlindness->m_nType == EFFECT_BLINDNESS &&
                pBlindness->GetInteger(0) == BLINDNESS_REMOVABLE_BY_TRUESEEING)
            {
                nOtherIndex = 0;
                while (nOtherIndex < pEffects->num)
                {
                    pOther = (*pEffects)[nOtherIndex];
                    if (pOther->m_nType > TRUESEEING_LINKED_EFFECT_LIMIT)
                    {
                        break;
                    }
                    if (pOther->m_nID == pBlindness->m_nID && pOther != pBlindness)
                    {
                        pCreature->CSWSObject::RemoveEffect(pOther);
                        nIndex = pCreature->m_pStats->m_nBlindnessPtr;
                        nOtherIndex = 0;
                    }
                    else
                    {
                        nOtherIndex++;
                    }
                }
            }
        }
    }
    return 0;
}

static inline unsigned short GetBlindnessEffectIndex(CSWSCreatureStats* pStats)
{
    return pStats->m_nBlindnessPtr;
}

static inline unsigned short GetTrueSeeingEffectIndex(CSWSCreatureStats* pStats)
{
    return pStats->m_nUltraVisionPtr;
}

static inline int GetEffectCount(CExoArrayList<CGameEffect*>* pList)
{
    return pList->num;
}
// PC 0x00537270 GOG 0x00538FD0 Xbox 0x0021A290
int CSWSEffectListHandler::OnRemoveUltraVision(CSWSObject* pObject,
                                               CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CGameEffect* pOther;
    CGameEffect* pCopy;
    CExoArrayList<CGameEffect*>* pEffects;
    int nIndex;
    int nCount;
    int nFlags;
    unsigned char nVisionFlags;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        pEffects = &pCreature->m_appliedEffects;

        nIndex = GetTrueSeeingEffectIndex(pCreature->m_pStats);
        nCount = pEffects->num;
        nVisionFlags = pCreature->m_nVisionType;
        nFlags = nVisionFlags & ~CSWSCreature::VISION_ULTRAVISION;
        for (; nIndex < nCount; nIndex++)
        {
            pOther = (*pEffects)[nIndex];
            if (pOther->m_nType > EFFECT_ULTRAVISION)
            {
                break;
            }
            if (pOther->m_nType == EFFECT_ULTRAVISION && pOther != pEffect)
            {
                nFlags |= CSWSCreature::VISION_ULTRAVISION;
            }
        }
        pCreature->m_nVisionType = nFlags;
        for (nIndex = GetBlindnessEffectIndex(pCreature->m_pStats);
             nIndex < GetEffectCount(&pCreature->m_appliedEffects) &&
             (*pEffects)[nIndex]->m_nType <= EFFECT_BLINDNESS;
             nIndex++)
        {
            pOther = (*pEffects)[nIndex];
            if (pOther->m_nType == EFFECT_BLINDNESS)
            {
                pCopy = new CGameEffect(TRUE);
                pCopy->CopyEffect(pOther, FALSE);
                pCreature->CSWSObject::RemoveEffect(pOther);
                pCreature->ApplyEffect(pCopy, FALSE, FALSE);
            }
        }
    }
    return 1;
}
// PC 0x005373A0 GOG 0x00539100 Xbox 0x0021A3A0
int CSWSEffectListHandler::OnApplyTrueSeeing(CSWSObject* pObject,
                                           CGameEffect* pEffect,
                                           BOOL bLoadingModule)
{
    CSWSCreature* pCreature;
    CExoArrayList<CGameEffect*>* pEffects;
    CGameEffect* pBlindness;
    CGameEffect* pOther;
    int nIndex;
    int nOtherIndex;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        pEffects = &pCreature->m_appliedEffects;
        pCreature->m_nVisionType |= CSWSCreature::VISION_TRUESEEING;
        for (nIndex = pCreature->m_pStats->m_nBlindnessPtr;
             nIndex < pEffects->num &&
             (*pEffects)[nIndex]->m_nType <= EFFECT_BLINDNESS;
             nIndex++)
        {
            pBlindness = (*pEffects)[nIndex];
            if (pBlindness->m_nType == EFFECT_BLINDNESS &&
                pBlindness->GetInteger(0) == BLINDNESS_REMOVABLE_BY_TRUESEEING)
            {
                for (nOtherIndex = 0; nOtherIndex < pEffects->num; nOtherIndex++)
                {
                    pOther = (*pEffects)[nOtherIndex];
                    if (pOther->m_nType > TRUESEEING_LINKED_EFFECT_LIMIT)
                    {
                        break;
                    }
                    if (pOther->m_nID == pBlindness->m_nID && pOther != pBlindness)
                    {
                        pCreature->CSWSObject::RemoveEffect((*pEffects)[nIndex]);
                        nIndex = pCreature->m_pStats->m_nBlindnessPtr;
                    }
                }
            }
        }
    }
    return 0;
}
// PC 0x00537480 GOG 0x005391E0 Xbox 0x0021A490
int CSWSEffectListHandler::OnRemoveTrueSeeing(CSWSObject* pObject,
                                              CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CGameEffect* pOther;
    CExoArrayList<CGameEffect*>* pEffects;
    int nIndex;
    int nCount;
    int nFlags;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        pEffects = &pCreature->m_appliedEffects;
        nIndex = pCreature->m_pStats->m_nUltraVisionPtr;
        nCount = pEffects->num;
        nFlags = pCreature->m_nVisionType & ~CSWSCreature::VISION_TRUESEEING;
        for (; nIndex < nCount; nIndex++)
        {
            pOther = (*pEffects)[nIndex];
            if (pOther->m_nType > EFFECT_TRUESEEING)
            {
                break;
            }
            if (pOther->m_nType == EFFECT_TRUESEEING && pOther != pEffect)
            {
                nFlags |= CSWSCreature::VISION_ULTRAVISION;
            }
        }
        pCreature->m_nVisionType = nFlags;
        for (nIndex = pCreature->m_pStats->m_nBlindnessPtr;
             nIndex < pEffects->num &&
             (*pEffects)[nIndex]->m_nType <= EFFECT_BLINDNESS;
             nIndex++)
        {
            pOther = (*pEffects)[nIndex];
            if (pOther->m_nType == EFFECT_BLINDNESS)
            {
                pCreature->CSWSObject::RemoveEffect(pOther);
                pCreature->ApplyEffect(pOther, FALSE, FALSE);
            }
        }
    }
    return 1;
}
// PC 0x00537550 GOG 0x005392B0 Xbox 0x0021A570
int CSWSEffectListHandler::OnRemoveBlindness(CSWSObject* pObject,
                                             CGameEffect* pEffect)
{
    CSWSCreature* pCreature;
    CGameEffect* pOther;
    unsigned char nVisionFlags;
    int nBlindness;
    int nFlags;
    int nIndex;

    if (pObject->AsSWSCreature() != NULL)
    {
        pCreature = pObject->AsSWSCreature();
        nVisionFlags = pCreature->m_nVisionType;
        nBlindness = pEffect->GetInteger(0);
        nFlags = nVisionFlags & ~nBlindness;
        for (nIndex = pCreature->m_pStats->m_nBlindnessPtr;
             nIndex < pCreature->m_appliedEffects.num; nIndex++)
        {
            pOther = pCreature->m_appliedEffects[nIndex];
            if (pOther->m_nType > EFFECT_BLINDNESS)
            {
                break;
            }
            if (pOther->m_nType == EFFECT_BLINDNESS && pOther != pEffect)
            {
                nFlags |= pOther->GetInteger(0);
            }
        }
        pCreature->m_nVisionType = nFlags;
    }
    return 1;
}
// PC 0x005375F0 GOG 0x00539350 Xbox 0x0021A610
int CSWSEffectListHandler::OnApplyForcePush(CSWSObject* pObject,
                                          CGameEffect* pEffect,
                                          BOOL bLoadingModule)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    if (pCreature != NULL)
    {
        OBJECT_ID oidCreator = pEffect->m_oidCreator;
        CGameObject* pCreator = g_pAppManager->GetServerExoApp()->
            GetGameObject(oidCreator);
        if (pCreator != NULL && pCreator->AsSWSObject() != NULL)
        {
            Vector vSource;
            BOOL bSourcePosition = pEffect->GetInteger(0);
            BOOL bIgnoreObstructions = FALSE;
            if (bSourcePosition)
            {
                vSource.m_fX = pEffect->GetFloat(0);
                vSource.m_fY = pEffect->GetFloat(1);
                vSource.m_fZ = pEffect->GetFloat(2);
                bIgnoreObstructions = pEffect->GetInteger(1);
            }
            else
            {
                vSource = pCreator->AsSWSObject()->m_vPosition;
            }
            float fDistance = pEffect->GetFloat(3);
            if (fDistance == 0.0f)
                fDistance = 5.0f;
            Vector vDirection = normalize(pCreature->m_vPosition - vSource);
            Vector vDestination = pCreature->m_vPosition + vDirection * fDistance;
            pCreature->SetOrientation(-vDirection);
            if (!bIgnoreObstructions)
            {
                CWalkHitInfo hitInfo;
                float fRadius = pCreature->m_pPathfindInformation->m_fPersonalSpace;
                float fWidth = pCreature->m_pPathfindInformation->m_fHeight;
                int nResult = g_pAppManager->GetServerExoApp()->TestDirectLine(
                    pCreature->GetId(), pCreature->GetArea()->GetResRef(),
                    pCreature->m_vPosition, vDestination, fRadius, fWidth,
                    1, &hitInfo);
                if (nResult != CSWSArea::DIRECT_LINE_CLEAR)
                {
                    if (nResult == CSWSArea::DIRECT_LINE_NO_ROOM)
                        vDestination = pCreature->m_vPosition;
                    else
                        vDestination = hitInfo.m_vHitPosition;
                }
            }
            float* pWayPoints = new float[4];
            pWayPoints[0] = pCreature->m_vPosition.m_fX;
            pWayPoints[1] = pCreature->m_vPosition.m_fY;
            pWayPoints[2] = vDestination.m_fX;
            pWayPoints[3] = vDestination.m_fY;
            if (pCreature->m_pPathfindInformation->m_nWayPointCount != 0)
            {
                float* pOldWayPoints = pCreature->m_pPathfindInformation->m_pWayPoints;
                pCreature->m_pPathfindInformation->m_pWayPoints = NULL;
                delete pOldWayPoints;
            }
            pCreature->GetPathfindInformation()->m_nWayPointCount = 4;
            pCreature->GetPathfindInformation()->m_pWayPoints = pWayPoints;
            pCreature->GetPathfindInformation()->m_nCurrentWayPoint = 0;
            pCreature->m_nAnimationState = CSWSCreature::ANIMATION_STATE_FORCE_PUSH;
            pCreature->WalkUpdateLocation_QuickWalk(TRUE);
            CGameEffect* pStateEffect = new CGameEffect(pEffect);
            pStateEffect->m_nType = EFFECT_SETSTATE;
            pStateEffect->m_nSubType = CGameEffect::DURATION_TYPE_TEMPORARY |
                (pStateEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
            pStateEffect->SetInteger(0, STATE_FORCE_PUSH);
            pCreature->ApplyEffect(pStateEffect, FALSE, FALSE);
        }
    }
    return 0;
}
// PC 0x00538590 GOG 0x0053A2F0 Xbox 0x0021B4A0
int CSWSEffectListHandler::OnApplyEffectIcon(CSWSObject* pObject,
                                           CGameEffect* pEffect,
                                           BOOL bLoadingModule)
{
    if (pObject == NULL || pObject->AsSWSCreature() == NULL)
        return 1;

    short nIcon = (short)pEffect->GetInteger(0);
    if ((pEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
        CGameEffect::DURATION_TYPE_INSTANTANEOUS)
        return 1;

    CSWSCreature* pCreature = pObject->AsSWSCreature();
    CExoArrayList<CEffectIconObject*>* pIcons = &pCreature->m_lstEffectIcons;
    if (pIcons != NULL)
    {
        int i;
        for (i = 0; i < pIcons->num; i++)
        {
            if ((*pIcons)[i]->m_nIcon == nIcon)
                return 0;
        }

        CEffectIconObject* pIcon = new CEffectIconObject;
        if (pIcon == NULL)
            return 1;

        CExoString sIconResRef;
        int nPriority;
        int nGood;
        int nNameStrRef;
        if (!g_pRules->Get2DArrays()->GetEffectIcon()->GetCExoStringEntry(
                nIcon, "IconResRef", &sIconResRef))
        {
            delete pIcon;
            return 1;
        }
        if (!g_pRules->Get2DArrays()->GetEffectIcon()->GetINTEntry(
                nIcon, "Good", &nGood))
        {
            delete pIcon;
            return 1;
        }
        if (!g_pRules->Get2DArrays()->GetEffectIcon()->GetINTEntry(
                nIcon, "Priority", &nPriority))
        {
            delete pIcon;
            return 1;
        }
        if (!g_pRules->Get2DArrays()->GetEffectIcon()->GetINTEntry(
                nIcon, "NameStrRef", &nNameStrRef))
        {
            delete pIcon;
            return 1;
        }

        pIcon->m_nGood = g_pRules->Get2DArrays()->GetEffectIcon()->GetINTEntry(
            nIcon, "Good", &nGood);
        pIcon->m_nIcon = nIcon;
        pIcon->m_sIconResRef = sIconResRef;
        pIcon->m_bGood = (nGood != 0);
        pIcon->m_nPriority = (unsigned short)nPriority;
        pIcon->m_nStrRef = nNameStrRef;
        for (i = 0; i < pIcons->num; i++)
        {
            if ((*pIcons)[i]->m_nPriority > nPriority)
                break;
        }
        pIcons->Insert(pIcon, i);
    }
    return 0;
}
// PC 0x005388E0 GOG 0x0053A640 Xbox 0x0021B760
void CSWSEffectListHandler::InitializeEffects()
{
    m_pEffectApplied = new EffectAppliedHandler[MAX_EFFECTS];
    m_pEffectRemoved = new EffectRemovedHandler[MAX_EFFECTS];
    for (int nEffect = 0; nEffect < MAX_EFFECTS; nEffect++)
    {
        m_pEffectApplied[nEffect] = NULL;
        m_pEffectRemoved[nEffect] = NULL;
    }

    m_pEffectApplied[EFFECT_DAMAGE] = &CSWSEffectListHandler::OnApplyDamage;
    m_pEffectApplied[EFFECT_HEAL] = &CSWSEffectListHandler::OnApplyHeal;
    m_pEffectApplied[EFFECT_DEATH] = &CSWSEffectListHandler::OnApplyDeath;
    m_pEffectApplied[EFFECT_RESURRECTION] = &CSWSEffectListHandler::OnApplyResurrection;
    m_pEffectApplied[EFFECT_ABILITY_INCREASE] = &CSWSEffectListHandler::OnApplyAbilityIncrease;
    m_pEffectRemoved[EFFECT_ABILITY_INCREASE] = &CSWSEffectListHandler::OnRemoveAbilityIncrease;
    m_pEffectApplied[EFFECT_ABILITY_DECREASE] = &CSWSEffectListHandler::OnApplyAbilityDecrease;
    m_pEffectRemoved[EFFECT_ABILITY_DECREASE] = &CSWSEffectListHandler::OnRemoveAbilityDecrease;
    m_pEffectApplied[EFFECT_SUMMON_CREATURE] = &CSWSEffectListHandler::OnApplySummonCreature;
    m_pEffectRemoved[EFFECT_SUMMON_CREATURE] = &CSWSEffectListHandler::OnRemoveSummonCreature;
    m_pEffectApplied[EFFECT_DAMAGE_RESISTANCE] = &CSWSEffectListHandler::OnApplyDamageResistance;
    m_pEffectApplied[EFFECT_SAVING_THROW_INCREASE] = &CSWSEffectListHandler::OnApplySavingThrowIncrease;
    m_pEffectRemoved[EFFECT_SAVING_THROW_INCREASE] = &CSWSEffectListHandler::OnRemoveSavingThrowIncrease;
    m_pEffectApplied[EFFECT_SAVING_THROW_DECREASE] = &CSWSEffectListHandler::OnApplySavingThrowDecrease;
    m_pEffectRemoved[EFFECT_SAVING_THROW_DECREASE] = &CSWSEffectListHandler::OnRemoveSavingThrowDecrease;
    m_pEffectApplied[EFFECT_AC_INCREASE] = &CSWSEffectListHandler::OnApplyACIncrease;
    m_pEffectRemoved[EFFECT_AC_INCREASE] = &CSWSEffectListHandler::OnRemoveACIncrease;
    m_pEffectApplied[EFFECT_AC_DECREASE] = &CSWSEffectListHandler::OnApplyACDecrease;
    m_pEffectRemoved[EFFECT_AC_DECREASE] = &CSWSEffectListHandler::OnRemoveACDecrease;
    m_pEffectApplied[EFFECT_ATTACK_INCREASE] = &CSWSEffectListHandler::OnApplyAttackIncrease;
    m_pEffectRemoved[EFFECT_ATTACK_INCREASE] = &CSWSEffectListHandler::OnRemoveAttackIncrease;
    m_pEffectApplied[EFFECT_ATTACK_DECREASE] = &CSWSEffectListHandler::OnApplyAttackDecrease;
    m_pEffectRemoved[EFFECT_ATTACK_DECREASE] = &CSWSEffectListHandler::OnRemoveAttackDecrease;
    m_pEffectApplied[EFFECT_DAMAGE_INCREASE] = &CSWSEffectListHandler::OnApplyDamageIncrease;
    m_pEffectRemoved[EFFECT_DAMAGE_INCREASE] = &CSWSEffectListHandler::OnRemoveDamageIncrease;
    m_pEffectApplied[EFFECT_DAMAGE_DECREASE] = &CSWSEffectListHandler::OnApplyDamageDecrease;
    m_pEffectRemoved[EFFECT_DAMAGE_DECREASE] = &CSWSEffectListHandler::OnRemoveDamageDecrease;
    m_pEffectApplied[EFFECT_TEMPORARY_HITPOINTS] = &CSWSEffectListHandler::OnApplyTemporaryHitpoints;
    m_pEffectRemoved[EFFECT_TEMPORARY_HITPOINTS] = &CSWSEffectListHandler::OnRemoveTemporaryHitpoints;
    m_pEffectApplied[EFFECT_DAMAGE_IMMUNITY_INCREASE] = &CSWSEffectListHandler::OnApplyDamageImmunityIncrease;
    m_pEffectRemoved[EFFECT_DAMAGE_IMMUNITY_INCREASE] = &CSWSEffectListHandler::OnRemoveDamageImmunityIncrease;
    m_pEffectApplied[EFFECT_DAMAGE_IMMUNITY_DECREASE] = &CSWSEffectListHandler::OnApplyDamageImmunityDecrease;
    m_pEffectRemoved[EFFECT_DAMAGE_IMMUNITY_DECREASE] = &CSWSEffectListHandler::OnRemoveDamageImmunityDecrease;
    m_pEffectApplied[EFFECT_ENTANGLE] = &CSWSEffectListHandler::OnApplyEntangled;
    m_pEffectRemoved[EFFECT_ENTANGLE] = &CSWSEffectListHandler::OnRemoveEntangled;
    m_pEffectApplied[EFFECT_KNOCKDOWN] = &CSWSEffectListHandler::OnApplyKnockdown;
    m_pEffectRemoved[EFFECT_KNOCKDOWN] = &CSWSEffectListHandler::OnRemoveKnockdown;
    m_pEffectApplied[EFFECT_DISARM] = &CSWSEffectListHandler::OnApplyDisarm;
    m_pEffectRemoved[EFFECT_DISARM] = &CSWSEffectListHandler::OnRemoveDisarm;
    m_pEffectApplied[EFFECT_SET_AI_STATE] = &CSWSEffectListHandler::OnApplySetAIState;
    m_pEffectRemoved[EFFECT_SET_AI_STATE] = &CSWSEffectListHandler::OnRemoveSetAIState;
    m_pEffectApplied[EFFECT_DEAF] = &CSWSEffectListHandler::OnApplyDeaf;
    m_pEffectApplied[EFFECT_ENEMY_ATTACK_BONUS] = &CSWSEffectListHandler::OnApplyEnemyAttackBonus;
    m_pEffectRemoved[EFFECT_ENEMY_ATTACK_BONUS] = &CSWSEffectListHandler::OnRemoveEnemyAttackBonus;
    m_pEffectApplied[EFFECT_SETSTATE] = &CSWSEffectListHandler::OnApplySetState;
    m_pEffectRemoved[EFFECT_SETSTATE] = &CSWSEffectListHandler::OnRemoveSetState;
    m_pEffectApplied[EFFECT_NEGATIVE_LEVEL] = &CSWSEffectListHandler::OnApplyNegativeLevel;
    m_pEffectRemoved[EFFECT_NEGATIVE_LEVEL] = &CSWSEffectListHandler::OnRemoveNegativeLevel;
    m_pEffectApplied[EFFECT_DAMAGE_SHIELD] = &CSWSEffectListHandler::OnApplyDamageShield;
    m_pEffectRemoved[EFFECT_DAMAGE_SHIELD] = &CSWSEffectListHandler::OnRemoveDamageShield;
    m_pEffectApplied[EFFECT_REGENERATE] = &CSWSEffectListHandler::OnApplyRegenerate;
    m_pEffectApplied[EFFECT_DISEASE] = &CSWSEffectListHandler::OnApplyDisease;
    m_pEffectRemoved[EFFECT_DISEASE] = &CSWSEffectListHandler::OnRemoveDisease;
    m_pEffectApplied[EFFECT_POISON] = &CSWSEffectListHandler::OnApplyPoison;
    m_pEffectRemoved[EFFECT_POISON] = &CSWSEffectListHandler::OnRemovePoison;
    m_pEffectApplied[EFFECT_DAMAGE_REDUCTION] = &CSWSEffectListHandler::OnApplyDamageReduction;
    m_pEffectApplied[EFFECT_MOVEMENT_SPEED_INCREASE] = &CSWSEffectListHandler::OnApplyMovementSpeedIncrease;
    m_pEffectRemoved[EFFECT_MOVEMENT_SPEED_INCREASE] = &CSWSEffectListHandler::OnRemoveMovementSpeedIncrease;
    m_pEffectApplied[EFFECT_MOVEMENT_SPEED_DECREASE] = &CSWSEffectListHandler::OnApplyMovementSpeedDecrease;
    m_pEffectRemoved[EFFECT_MOVEMENT_SPEED_DECREASE] = &CSWSEffectListHandler::OnRemoveMovementSpeedDecrease;
    m_pEffectApplied[EFFECT_VISUALEFFECT] = &CSWSEffectListHandler::OnApplyVisualEffect;
    m_pEffectRemoved[EFFECT_VISUALEFFECT] = &CSWSEffectListHandler::OnRemoveVisualEffect;
    m_pEffectApplied[EFFECT_AREA_OF_EFFECT] = &CSWSEffectListHandler::OnApplyAreaOfEffect;
    m_pEffectRemoved[EFFECT_AREA_OF_EFFECT] = &CSWSEffectListHandler::OnRemoveAreaOfEffect;
    m_pEffectApplied[EFFECT_BEAM] = &CSWSEffectListHandler::OnApplyBeam;
    m_pEffectRemoved[EFFECT_BEAM] = &CSWSEffectListHandler::OnRemoveBeam;
    m_pEffectApplied[EFFECT_FORCE_RESISTANCE_INCREASE] = &CSWSEffectListHandler::OnApplyForceResistanceIncrease;
    m_pEffectRemoved[EFFECT_FORCE_RESISTANCE_INCREASE] = &CSWSEffectListHandler::OnRemoveForceResistanceIncrease;
    m_pEffectApplied[EFFECT_FORCE_RESISTANCE_DECREASE] = &CSWSEffectListHandler::OnApplyForceResistanceDecrease;
    m_pEffectRemoved[EFFECT_FORCE_RESISTANCE_DECREASE] = &CSWSEffectListHandler::OnRemoveForceResistanceDecrease;
    m_pEffectApplied[EFFECT_SPELL_LEVEL_ABSORPTION] = &CSWSEffectListHandler::OnApplySpellLevelAbsorption;
    m_pEffectRemoved[EFFECT_SPELL_LEVEL_ABSORPTION] = &CSWSEffectListHandler::OnRemoveSpellLevelAbsorption;
    m_pEffectApplied[EFFECT_SPELL_IMMUNITY] = &CSWSEffectListHandler::OnApplySpellImmunity;
    m_pEffectRemoved[EFFECT_SPELL_IMMUNITY] = &CSWSEffectListHandler::OnRemoveSpellImmunity;
    m_pEffectApplied[EFFECT_HASTE] = &CSWSEffectListHandler::OnApplyHasteOrSlow;
    m_pEffectRemoved[EFFECT_HASTE] = &CSWSEffectListHandler::OnRemoveHasteOrSlow;
    m_pEffectApplied[EFFECT_SLOW] = &CSWSEffectListHandler::OnApplyHasteOrSlow;
    m_pEffectRemoved[EFFECT_SLOW] = &CSWSEffectListHandler::OnRemoveHasteOrSlow;
    m_pEffectApplied[EFFECT_HASTE_INTERNAL] = &CSWSEffectListHandler::OnApplyHasteInternal;
    m_pEffectRemoved[EFFECT_HASTE_INTERNAL] = &CSWSEffectListHandler::OnRemoveHasteInternal;
    m_pEffectApplied[EFFECT_SLOW_INTERNAL] = &CSWSEffectListHandler::OnApplySlowInternal;
    m_pEffectRemoved[EFFECT_SLOW_INTERNAL] = &CSWSEffectListHandler::OnRemoveSlowInternal;
    m_pEffectApplied[EFFECT_LINK] = &CSWSEffectListHandler::OnApplyLink;
    m_pEffectApplied[EFFECT_MODIFYNUMATTACKS] = &CSWSEffectListHandler::OnApplyModifyNumAttacks;
    m_pEffectRemoved[EFFECT_MODIFYNUMATTACKS] = &CSWSEffectListHandler::OnRemoveModifyNumAttacks;
    m_pEffectApplied[EFFECT_CURSE] = &CSWSEffectListHandler::OnApplyCurse;
    m_pEffectRemoved[EFFECT_CURSE] = &CSWSEffectListHandler::OnRemoveCurse;
    m_pEffectApplied[EFFECT_SILENCE] = &CSWSEffectListHandler::OnApplySilence;
    m_pEffectRemoved[EFFECT_SILENCE] = &CSWSEffectListHandler::OnRemoveSilence;
    m_pEffectApplied[EFFECT_INVISIBILITY] = &CSWSEffectListHandler::OnApplyInvisibility;
    m_pEffectRemoved[EFFECT_INVISIBILITY] = &CSWSEffectListHandler::OnRemoveInvisibility;
    m_pEffectApplied[EFFECT_SANCTUARY] = &CSWSEffectListHandler::OnApplySanctuary;
    m_pEffectRemoved[EFFECT_SANCTUARY] = &CSWSEffectListHandler::OnRemoveSanctuary;
    m_pEffectApplied[EFFECT_SEEINVISIBLE] = &CSWSEffectListHandler::OnApplySeeInvisible;
    m_pEffectRemoved[EFFECT_SEEINVISIBLE] = &CSWSEffectListHandler::OnRemoveSeeInvisible;
    m_pEffectApplied[EFFECT_ULTRAVISION] = &CSWSEffectListHandler::OnApplyUltraVision;
    m_pEffectRemoved[EFFECT_ULTRAVISION] = &CSWSEffectListHandler::OnRemoveUltraVision;
    m_pEffectApplied[EFFECT_TRUESEEING] = &CSWSEffectListHandler::OnApplyTrueSeeing;
    m_pEffectRemoved[EFFECT_TRUESEEING] = &CSWSEffectListHandler::OnRemoveTrueSeeing;
    m_pEffectApplied[EFFECT_BLINDNESS] = &CSWSEffectListHandler::OnApplyBlindness;
    m_pEffectRemoved[EFFECT_BLINDNESS] = &CSWSEffectListHandler::OnRemoveBlindness;
    m_pEffectApplied[EFFECT_DARKNESS] = &CSWSEffectListHandler::OnApplyDarkness;
    m_pEffectRemoved[EFFECT_DARKNESS] = &CSWSEffectListHandler::OnRemoveDarkness;
    m_pEffectApplied[EFFECT_MISS_CHANCE] = &CSWSEffectListHandler::OnApplyMissChance;
    m_pEffectRemoved[EFFECT_MISS_CHANCE] = &CSWSEffectListHandler::OnRemoveMissChance;
    m_pEffectApplied[EFFECT_CONCEALMENT] = &CSWSEffectListHandler::OnApplyConcealment;
    m_pEffectRemoved[EFFECT_CONCEALMENT] = &CSWSEffectListHandler::OnRemoveConcealment;
    m_pEffectApplied[EFFECT_DISAPPEARAPPEAR] = &CSWSEffectListHandler::OnApplyDisappearAppear;
    m_pEffectRemoved[EFFECT_DISAPPEARAPPEAR] = &CSWSEffectListHandler::OnRemoveDisappearAppear;
    m_pEffectApplied[EFFECT_DISAPPEAR] = &CSWSEffectListHandler::OnApplyDisappear;
    m_pEffectApplied[EFFECT_APPEAR] = &CSWSEffectListHandler::OnApplyAppear;
    m_pEffectApplied[EFFECT_BONUS_SPELL_OF_LEVEL] = &CSWSEffectListHandler::OnApplyBonusSpellOfLevel;
    m_pEffectRemoved[EFFECT_BONUS_SPELL_OF_LEVEL] = &CSWSEffectListHandler::OnRemoveBonusSpellOfLevel;
    m_pEffectApplied[EFFECT_IMMUNITY] = &CSWSEffectListHandler::OnApplyEffectImmunity;
    m_pEffectRemoved[EFFECT_IMMUNITY] = &CSWSEffectListHandler::OnRemoveEffectImmunity;
    m_pEffectApplied[EFFECT_SETSTATE_INTERNAL] = &CSWSEffectListHandler::OnApplySetStateInternal;
    m_pEffectRemoved[EFFECT_SETSTATE_INTERNAL] = &CSWSEffectListHandler::OnRemoveSetStateInternal;
    m_pEffectApplied[EFFECT_ARCANE_SPELL_FAILURE] = &CSWSEffectListHandler::OnApplyArcaneSpellFailure;
    m_pEffectRemoved[EFFECT_ARCANE_SPELL_FAILURE] = &CSWSEffectListHandler::OnRemoveArcaneSpellFailure;
    m_pEffectApplied[EFFECT_DISPEL_ALL_MAGIC] = &CSWSEffectListHandler::OnApplyDispelAllMagic;
    m_pEffectApplied[EFFECT_DISPEL_BEST_MAGIC] = &CSWSEffectListHandler::OnApplyDispelBestMagic;
    m_pEffectApplied[EFFECT_TAUNT] = &CSWSEffectListHandler::OnApplyTaunt;
    m_pEffectRemoved[EFFECT_TAUNT] = &CSWSEffectListHandler::OnRemoveTaunt;
    m_pEffectApplied[EFFECT_LIGHT] = &CSWSEffectListHandler::OnApplyLight;
    m_pEffectRemoved[EFFECT_LIGHT] = &CSWSEffectListHandler::OnRemoveLight;
    m_pEffectApplied[EFFECT_SKILL_INCREASE] = &CSWSEffectListHandler::OnApplySkillIncrease;
    m_pEffectRemoved[EFFECT_SKILL_INCREASE] = &CSWSEffectListHandler::OnRemoveSkillIncrease;
    m_pEffectApplied[EFFECT_SKILL_DECREASE] = &CSWSEffectListHandler::OnApplySkillDecrease;
    m_pEffectRemoved[EFFECT_SKILL_DECREASE] = &CSWSEffectListHandler::OnRemoveSkillDecrease;
    m_pEffectApplied[EFFECT_HITPOINTCHANGEWHENDYING] = &CSWSEffectListHandler::OnApplyHitPointChangeWhenDying;
    m_pEffectRemoved[EFFECT_HITPOINTCHANGEWHENDYING] = &CSWSEffectListHandler::OnRemoveHitPointChangeWhenDying;
    m_pEffectApplied[EFFECT_SETWALKANIMATION] = &CSWSEffectListHandler::OnApplySpecialWalkAnimation;
    m_pEffectRemoved[EFFECT_SETWALKANIMATION] = &CSWSEffectListHandler::OnRemoveSpecialWalkAnimation;
    m_pEffectApplied[EFFECT_LIMIT_MOVEMENT_SPEED] = &CSWSEffectListHandler::OnApplyLimitMovementSpeed;
    m_pEffectRemoved[EFFECT_LIMIT_MOVEMENT_SPEED] = &CSWSEffectListHandler::OnRemoveLimitMovementSpeed;
    m_pEffectApplied[EFFECT_EFFECT_ICON] = &CSWSEffectListHandler::OnApplyEffectIcon;
    m_pEffectRemoved[EFFECT_EFFECT_ICON] = &CSWSEffectListHandler::OnRemoveEffectIcon;
    m_pEffectApplied[EFFECT_DISGUISE] = &CSWSEffectListHandler::OnApplyDisguise;
    m_pEffectRemoved[EFFECT_DISGUISE] = &CSWSEffectListHandler::OnRemoveDisguise;
    m_pEffectApplied[EFFECT_TIMESTOP] = &CSWSEffectListHandler::OnApplyTimestop;
    m_pEffectRemoved[EFFECT_TIMESTOP] = &CSWSEffectListHandler::OnRemoveTimestop;
    m_pEffectApplied[EFFECT_RACIAL_TYPE] = &CSWSEffectListHandler::OnApplyRacialType;
    m_pEffectRemoved[EFFECT_RACIAL_TYPE] = &CSWSEffectListHandler::OnRemoveRacialType;
    m_pEffectApplied[EFFECT_VISION] = &CSWSEffectListHandler::OnApplyVision;
    m_pEffectRemoved[EFFECT_VISION] = &CSWSEffectListHandler::OnRemoveVision;
    m_pEffectApplied[EFFECT_TURN_RESISTANCE_INCREASE] = &CSWSEffectListHandler::OnApplyTurnResistance;
    m_pEffectRemoved[EFFECT_TURN_RESISTANCE_INCREASE] = &CSWSEffectListHandler::OnRemoveTurnResistance;
    m_pEffectApplied[EFFECT_TURN_RESISTANCE_DECREASE] = &CSWSEffectListHandler::OnApplyTurnResistance;
    m_pEffectRemoved[EFFECT_TURN_RESISTANCE_DECREASE] = &CSWSEffectListHandler::OnRemoveTurnResistance;
    m_pEffectApplied[EFFECT_BONUSFEAT] = &CSWSEffectListHandler::OnApplyBonusFeat;
    m_pEffectRemoved[EFFECT_BONUSFEAT] = &CSWSEffectListHandler::OnRemoveBonusFeat;
    m_pEffectApplied[EFFECT_WOUNDING] = &CSWSEffectListHandler::OnApplyWounding;
    m_pEffectRemoved[EFFECT_WOUNDING] = &CSWSEffectListHandler::OnRemoveWounding;
    m_pEffectApplied[EFFECT_VAMPIRIC_REGENERATION] = &CSWSEffectListHandler::OnApplyVampiricRegeneration;
    m_pEffectApplied[EFFECT_SUMMON_PARTY] = &CSWSEffectListHandler::OnApplySummonParty;
    m_pEffectRemoved[EFFECT_SUMMON_PARTY] = &CSWSEffectListHandler::OnRemoveSummonParty;
    m_pEffectApplied[EFFECT_FORCEDRAIN] = &CSWSEffectListHandler::OnApplyForceDrain;
    m_pEffectApplied[EFFECT_TEMPORARY_FORCE] = &CSWSEffectListHandler::OnApplyTemporaryForce;
    m_pEffectRemoved[EFFECT_TEMPORARY_FORCE] = &CSWSEffectListHandler::OnRemoveTemporaryForce;
    m_pEffectApplied[EFFECT_DROIDSTUN] = &CSWSEffectListHandler::OnApplyDroidStun;
    m_pEffectRemoved[EFFECT_DROIDSTUN] = &CSWSEffectListHandler::OnRemoveDroidStun;
    m_pEffectApplied[EFFECT_FORCEPUSHED] = &CSWSEffectListHandler::OnApplyForcePush;
    m_pEffectRemoved[EFFECT_FORCEPUSHED] = &CSWSEffectListHandler::OnRemoveForcePush;
    m_pEffectApplied[EFFECT_WHIRLWIND] = &CSWSEffectListHandler::OnApplyWhirlWind;
    m_pEffectRemoved[EFFECT_WHIRLWIND] = &CSWSEffectListHandler::OnRemoveWhirlWind;
    m_pEffectApplied[EFFECT_BLASTERDEFLECTIONINCREASE] = &CSWSEffectListHandler::OnApplyBlasterDeflectionIncrease;
    m_pEffectRemoved[EFFECT_BLASTERDEFLECTIONINCREASE] = &CSWSEffectListHandler::OnRemoveBlasterDeflectionIncrease;
    m_pEffectApplied[EFFECT_BLASTERDEFLECTIONDECREASE] = &CSWSEffectListHandler::OnApplyBlasterDeflectionDecrease;
    m_pEffectRemoved[EFFECT_BLASTERDEFLECTIONDECREASE] = &CSWSEffectListHandler::OnRemoveBlasterDeflectionDecrease;
    m_pEffectApplied[EFFECT_HORRIFIED] = &CSWSEffectListHandler::OnApplyHorrified;
    m_pEffectRemoved[EFFECT_HORRIFIED] = &CSWSEffectListHandler::OnRemoveHorrified;
    m_pEffectApplied[EFFECT_DAMAGEFORCEPOINTS] = &CSWSEffectListHandler::OnApplyDamageForcePoints;
    m_pEffectApplied[EFFECT_HEALFORCEPOINTS] = &CSWSEffectListHandler::OnApplyHealForcePoints;
    m_pEffectApplied[EFFECT_CHOKE] = &CSWSEffectListHandler::OnApplyChoke;
    m_pEffectRemoved[EFFECT_CHOKE] = &CSWSEffectListHandler::OnRemoveChoke;
    m_pEffectApplied[EFFECT_BODYFUEL] = &CSWSEffectListHandler::OnApplyBodyFuel;
    m_pEffectRemoved[EFFECT_BODYFUEL] = &CSWSEffectListHandler::OnRemoveBodyFuel;
    m_pEffectApplied[EFFECT_PSYCHICSTATIC] = &CSWSEffectListHandler::OnApplyPsychicStatic;
    m_pEffectRemoved[EFFECT_PSYCHICSTATIC] = &CSWSEffectListHandler::OnRemovePsychicStatic;
    m_pEffectApplied[EFFECT_LIGHTSABERTHROW] = &CSWSEffectListHandler::OnApplyLightsaberThrow;
    m_pEffectRemoved[EFFECT_LIGHTSABERTHROW] = &CSWSEffectListHandler::OnRemoveLightsaberThrow;
    m_pEffectApplied[EFFECT_ASSUREDHIT] = &CSWSEffectListHandler::OnApplyAssuredHit;
    m_pEffectRemoved[EFFECT_ASSUREDHIT] = &CSWSEffectListHandler::OnRemoveAssuredHit;
    m_pEffectApplied[EFFECT_FORCEJUMP] = &CSWSEffectListHandler::OnApplyForceJump;
    m_pEffectRemoved[EFFECT_FORCEJUMP] = &CSWSEffectListHandler::OnRemoveForceJump;
    m_pEffectApplied[EFFECT_FORCEJUMPDELAYED] = &CSWSEffectListHandler::OnApplyForceJumpDelayed;
    m_pEffectRemoved[EFFECT_FORCEJUMPDELAYED] = &CSWSEffectListHandler::OnRemoveForceJumpDelayed;
    m_pEffectApplied[EFFECT_ASSUREDDEFLECTION] = &CSWSEffectListHandler::OnApplyAssuredDeflection;
    m_pEffectRemoved[EFFECT_ASSUREDDEFLECTION] = &CSWSEffectListHandler::OnRemoveAssuredDeflection;
    m_pEffectApplied[EFFECT_FORCERESISTED] = &CSWSEffectListHandler::OnApplyForceResisted;
    m_pEffectApplied[EFFECT_FORCEFIZZLE] = &CSWSEffectListHandler::OnApplyForceFizzle;
    m_pEffectApplied[EFFECT_FORCESHIELD] = &CSWSEffectListHandler::OnApplyForceShield;
    m_pEffectRemoved[EFFECT_FORCESHIELD] = &CSWSEffectListHandler::OnRemoveForceShield;
    m_pEffectApplied[EFFECT_PUREGOODPOWERS] = &CSWSEffectListHandler::OnApplyPureGoodPowers; m_pEffectRemoved[EFFECT_PUREGOODPOWERS] = &CSWSEffectListHandler::OnRemovePureGoodPowers;
    m_pEffectApplied[EFFECT_PUREEVILPOWERS] = &CSWSEffectListHandler::OnApplyPureEvilPowers; m_pEffectRemoved[EFFECT_PUREEVILPOWERS] = &CSWSEffectListHandler::OnRemovePureEvilPowers;
    m_pEffectApplied[EFFECT_FORCE_BODY] = &CSWSEffectListHandler::OnApplyForceBody;
    m_pEffectRemoved[EFFECT_FORCE_BODY] = &CSWSEffectListHandler::OnRemoveForceBody;
    m_pEffectApplied[EFFECT_FURY] = &CSWSEffectListHandler::OnApplyFury;
    m_pEffectRemoved[EFFECT_FURY] = &CSWSEffectListHandler::OnRemoveFury;
    m_pEffectApplied[EFFECT_FPREGENMODIFIER] = &CSWSEffectListHandler::OnApplyFPRegenModifier;
    m_pEffectRemoved[EFFECT_FPREGENMODIFIER] = &CSWSEffectListHandler::OnRemoveFPRegenModifier;
    m_pEffectApplied[EFFECT_VPREGENMODIFIER] = &CSWSEffectListHandler::OnApplyVPRegenModifier;
    m_pEffectRemoved[EFFECT_VPREGENMODIFIER] = &CSWSEffectListHandler::OnRemoveVPRegenModifier;
    m_pEffectApplied[EFFECT_FORCE_SIGHT] = &CSWSEffectListHandler::OnApplyForceSight;
    m_pEffectRemoved[EFFECT_FORCE_SIGHT] = &CSWSEffectListHandler::OnRemoveForceSight;
    m_pEffectApplied[EFFECT_FACTION_MODIFIER] = &CSWSEffectListHandler::OnApplyFactionModifier;
    m_pEffectRemoved[EFFECT_FACTION_MODIFIER] = &CSWSEffectListHandler::OnRemoveFactionModifier;
    m_pEffectApplied[EFFECT_DESTROY_SHIELDS] = &CSWSEffectListHandler::OnApplyDestroyShields;
    m_pEffectApplied[EFFECT_ASSASSINATE] = &CSWSEffectListHandler::OnApplyAssassinate;
}
// PC 0x00531890 GOG 0x005335F0 Xbox 0x00214EE0
int CSWSEffectListHandler::OnRemoveWhirlWind(CSWSObject* pObject,
                                          CGameEffect* pEffect)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    return 1;
}
// PC 0x00531890 GOG 0x005335F0 Xbox 0x00214EE0
int CSWSEffectListHandler::OnRemoveBlasterDeflectionIncrease(
    CSWSObject* pObject, CGameEffect* pEffect)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    return 1;
}
// PC 0x00531890 GOG 0x005335F0 Xbox 0x00214EE0
int CSWSEffectListHandler::OnRemoveBlasterDeflectionDecrease(
    CSWSObject* pObject, CGameEffect* pEffect)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    return 1;
}
// PC 0x00531890 GOG 0x005335F0 Xbox 0x00214EE0
int CSWSEffectListHandler::OnRemoveHorrified(CSWSObject* pObject,
                                          CGameEffect* pEffect)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    return 1;
}
// PC 0x00531890 GOG 0x005335F0 Xbox 0x00214EE0
int CSWSEffectListHandler::OnRemoveChoke(CSWSObject* pObject,
                                      CGameEffect* pEffect)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    return 1;
}
// PC 0x00531890 GOG 0x005335F0 Xbox 0x00214EE0
int CSWSEffectListHandler::OnRemovePsychicStatic(CSWSObject* pObject,
                                              CGameEffect* pEffect)
{
    CSWSCreature* pCreature = pObject->AsSWSCreature();
    return 1;
}

#include <aurlist.h>
#include "nwccreature.h"
#include "pathfindinfo.h"
#include "aurcamera.h"

#include "nwccreatureappearance.h"
#include "gameobjectarray.h"
#include "nwccreature.h"
#include "nwccreaturestats.h"
#include "nwcanimbase.h"
#include "exobase.h"
#include <stdlib.h>
#include <math.h>
#ifdef _XBOX
#include <float.h>
#endif
#include <string.h>
#include <stdio.h>
#include "appmanager.h"
#include "clientexoapp.h"
#include "clientexoappinternal.h"
#include "nwscreature.h"
#include "nwseffect.h"
#include "nwseffectlist.h"
#include "nwsitem.h"
#include "nwsobject.h"
#include "nwmessage.h"
#include "gameobjectarray.h"
#include "nwcarea.h"
#include "nwcitem.h"
#include "nwcprojectile.h"
#include "swparty.h"
#define NWCCREATURE_PARSESTR
#include "nwtlktable.h"
#include "serverexoapp.h"
#include "nwsvartable.h"
#include "soundset.h"
#include "nwcanimbase.h"
#include "nwcmodule.h"
#include "aurcamera.h"
#include "partytables.h"
#include "guiingame.h"
#include "swguimaininterfacepc2.h"
#include "nwcvisualeffectonobject.h"
#include "nwcvisualeffect.h"
#include "clientoptions.h"
#include "aurora.h"
#include "../../libsource/AURORA/aurpointer.h"
#include "nwcanimbase.h"
#include "nwitem.h"
#include "nwsmodule.h"
#include "nwsarea.h"
#include "swsroom.h"
#include "nwrules.h"
#include "nwitem.h"
#include "nwfeat.h"
#include "aurscene.h"
#include "nwspell.h"
#include "nwrace.h"
#include "nwcspellvisual.h"
#include "nwcplaceable.h"
#include "nwsplaceable.h"
#include "nwscript.h"
#include "nwskill.h"
#include "nwcanimbaseheadwield.h"
#include "nwscreaturestats.h"
#include "worldtimer.h"
#include "clientaimaster.h"
#include "swbehaviorcamera.h"
#include "nwctrigger.h"
#include "swguicontrol.h"
#include "swmain.h"
#include "resgff.h"
#include "nwsdoor.h"
#include "nwcdoor.h"
#include "nwscombatround.h"
// Dead code: not in the PC executable
static Vector* AllocateVectorArray(int nCount)
{
    return new Vector[nCount];
}

#define NWC_CREATURE_SIGHT_HEIGHT 1.5f
#define SWCCREATURE_LIPSYNC_END_TIME_MIN 0.99999f
#define SWCCREATURE_LIPSYNC_END_TIME_MAX 1.00001f
#define LIP_VISEME_ANIMATION_SCALE 0.0625f


#define NWCCREATURE_DEBUG 0

const int CSWCCreature::MODE_DEFAULT = 0;
const int CSWCCreature::MODE_SWDRIVE = 1;
const int CSWCCreature::MODE_SWCOMBAT = 2;

float g_fEmoteIconHeight = 2.56f;

short g_aMeleeCriticalWield2[3] = { 113, 392, 393 };
short g_aMeleeFlurryWield2[3] = { 114, 394, 395 };
short g_aMeleePowerWield2[3] = { 115, 396, 397 };
short g_aMeleeNormalWield2[5] = { 122, 123, 410, 411, 412 };
short g_aMeleeCriticalWield3[3] = { 154, 413, 414 };
short g_aMeleeFlurryWield3[3] = { 155, 415, 416 };
short g_aMeleePowerWield3[3] = { 156, 417, 418 };
short g_aMeleeNormalWield3[5] = { 163, 164, 431, 432, 433 };
short g_aMeleeCriticalDual2[3] = { 195, 434, 435 };
short g_aMeleeFlurryDual2[3] = { 196, 436, 437 };
short g_aMeleePowerDual2[3] = { 197, 438, 439 };
short g_aMeleeNormalDual2[5] = { 204, 205, 452, 453, 454 };
short g_aMeleeCriticalUnarmed[3] = { 494, 495, 496 };
short g_aMeleeFlurryUnarmed[3] = { 497, 498, 499 };
short g_aMeleePowerUnarmed[3] = { 500, 501, 502 };
short g_aMeleeNormalUnarmed[5] = { 521, 522, 523, 524, 525 };

const char* CSWCCreature::CCREATURE_EMOTE_ICON[13] =
{
    "IR_CHEER", "IR_SALUTE", "IR_LAUGH", "IR_GOODBYE", "IR_GREET",
    "IR_BOW", "IR_THREATEN", "IR_BORED", "IR_WOOSEY", "IR_SCRATCH",
    "IR_BEG", "IR_TIRED", "IR_NOD"
};

const unsigned short CSWCCreature::CCREATURE_EMOTE_ANIMATION[13] =
{
    CREATURE_ANIMATION_FIREFORGET_VICTORY,
    CREATURE_ANIMATION_FIREFORGET_SALUTE,
    CREATURE_ANIMATION_LOOPING_TALK_LAUGHING,
    CREATURE_ANIMATION_FIREFORGET_GREETING,
    CREATURE_ANIMATION_FIREFORGET_GREETING,
    CREATURE_ANIMATION_FIREFORGET_BOW,
    CREATURE_ANIMATION_FIREFORGET_TAUNT,
    CREATURE_ANIMATION_FIREFORGET_PAUSE_BORED,
    CREATURE_ANIMATION_LOOPING_PAUSE_DRUNK,
    CREATURE_ANIMATION_FIREFORGET_PAUSE_SCRATCH_HEAD,
    CREATURE_ANIMATION_LOOPING_TALK_PLEADING,
    CREATURE_ANIMATION_LOOPING_PAUSE_TIRED,
    CREATURE_ANIMATION_LOOPING_LISTEN
};

const unsigned short CSWCCreature::CCREATURE_EMOTE_SOUNDID[13] =
{
    EMOTE_SOUND_INVALID, EMOTE_SOUND_INVALID, EMOTE_SOUND_INVALID,
    EMOTE_SOUND_INVALID, 28, EMOTE_SOUND_INVALID, EMOTE_SOUND_INVALID,
    0, 0, 0, 0, 0, 0
};

const unsigned long CSWCCreature::CCREATURE_EMOTE_STRREF[13] =
{
    1010, 703, 66856, 66857, 1069, 699, 66859,
    66861, 8047, 984, 985, 66863, 66864
};

float DriveWalkThreshold = 0.6f;

extern "C" int g_nCombatAnimation = 0;
int renderintersects = 0;
int renderwalktry = 0;
int RenderClosestPathPoint = 0;
int RenderTriangles = 0;
int g_nHackAlignment = -1;
static bool bLipDelayLoaded = false;
static float fLipDelay = 0.0f;
static CExoString g_sHeadTurnBone = "";

// Dead code: not in the PC executable
void CSWCCombatAttackData::ClearAttackData()
{
    m_bHit = 0;
    m_nAttackState = 0;
    m_oidCreature = OBJECT_INVALID;
    m_oidAttackObject = OBJECT_INVALID;
    m_nAttackRoll = 0;
    m_nDamage = 0;
    m_nAttackResult = 0;
    m_nAttackFlags = 0;
    m_nTargetObjectId = 0;
    m_nDamageType = 0;
    m_nDamageAmount = 0;
    m_nCriticalMultiplier = 0;
    m_vImpactPosition = Vector();
    m_nAttackIndex = -1;
    m_nWeaponIndex = 0;
    m_nAttackSequence = 0;
    m_nImpactVisual = 0;
    m_nImpactX = 0;
    m_nImpactY = 0;
    if (m_pNextAttack != NULL)
    {
        delete m_pNextAttack;
        m_pNextAttack = NULL;
    }
}

// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
CSWCCombatAttackData::~CSWCCombatAttackData()
{
}
// PC 0x0069CF50 GOG 0x0069CD30 Xbox 0x0009F220
void CSWCCreature::UnloadModel(unsigned char nModel)
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->UnloadModel(nModel);
    }
}

// Dead code: not in the PC executable
Vector CSWCCreature::GetRandomPoint(float fRadius)
{
    Vector vPoint;
    if (fRadius <= 0.0f)
    {
        fRadius = (float)(rand() % 5);
    }

    int nDirection = rand() % 4;
    Vector vOrientation = m_vOrientation;
    switch (nDirection)
    {
    case 0:
        vPoint = fRadius * normalize(Vector(-vOrientation.m_fY, vOrientation.m_fX, 0.0f)) + m_vPosition;
        break;
    case 1:
        vPoint = fRadius * normalize(Vector(vOrientation.m_fY, -vOrientation.m_fX, 0.0f)) + m_vPosition;
        break;
    case 2:
        vPoint = fRadius * vOrientation + m_vPosition;
        break;
    case 3:
        vPoint = m_vPosition - fRadius * vOrientation;
        break;
    }
    return vPoint;
}

// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
void CSWCCreature::UpdateMonkVisuals()
{
}

// Dead code: not in the PC executable
BOOL CSWCCreature::ResetAnimationState()
{
    if (GetLoopingAnimation() == CREATURE_ANIMATION_COMBAT_READY)
        SetAnimation(CREATURE_ANIMATION_COMBAT_READY, 0, 0);
    return TRUE;
}
// PC 0x00668780 GOG 0x00668520 Xbox 0x000478D0
void CSWCCreature::GetSelfForcePowers(
    CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    if (GetStats()->HasFeat(CSWFeat::FEAT_IMPLANT_SWITCHING))
    {
        GetSwappableImplants(lstActions);
    }
    if (GetStats()->HasFeat(CSWFeat::FEAT_WOOKIEE_RAGE_I) ||
        GetStats()->HasFeat(CSWFeat::FEAT_WOOKIEE_RAGE_II) ||
        GetStats()->HasFeat(CSWFeat::FEAT_WOOKIEE_RAGE_III))
    {
        GetWookieeRage(lstActions);
    }
    unsigned long nItemMask = 0;
    unsigned long nForcePoints = 0;
    CSWSCreature* pServerCreature = GetServerCreature();
    if (pServerCreature != NULL)
    {
        nItemMask = pServerCreature->GetForceItemMask();
        if (pServerCreature->m_bBodyFuel)
            nForcePoints = pServerCreature->GetCurrentHitPoints();
        else
            nForcePoints = (short)(pServerCreature->m_pStats->m_nCurrentForcePoints +
                pServerCreature->m_pStats->m_nTemporaryForcePoints);
    }

    int nFirstAction = lstActions.num;
    CSWSArea* pArea = GetServerCreature()->GetArea();
    int nRoomForceRating = 0;
    if (pArea != NULL)
        nRoomForceRating = pArea->GetRoomForceRating(GetServerCreature()->m_vPosition);
    int nHitPoints = 0;
    int nForm = 0;
    int nForceBodyLevel = -1;
    char nCharismaModifier = 0;
    if (pServerCreature != NULL)
    {
        for (int i = 0; i < pServerCreature->m_appliedEffects.num; i++)
        {
            CGameEffect* pEffect = pServerCreature->m_appliedEffects[i];
            if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_FORCE_BODY)
            {
                nForceBodyLevel = pEffect->GetInteger(0);
                break;
            }
        }
        nHitPoints = pServerCreature->GetCurrentHitPoints();
        nForm = pServerCreature->m_nCurrentForm;
        nCharismaModifier = pServerCreature->m_pStats->m_nCharismaModifier;
    }
    GetStats()->GetMenuInfo(lstActions, CSWSpell::SUBRADIAL_TYPE_SELF_FORCE_POWER,
        nForcePoints, 0, nItemMask, SWCCREATURE_SELF_FORCE_POWER_DISTANCE_SQUARED,
        nRoomForceRating, nForceBodyLevel, nHitPoints, FALSE, nForm, FALSE, nCharismaModifier);
    for (int j = nFirstAction; j < lstActions.num; j++)
    {
        lstActions[j].m_pfnAction = (PFNMENUACTION)&CSWCCreature::ForceMenuAction;
#ifdef _XBOX
        lstActions[j].m_oidTarget = (unsigned long)this;
#else
        lstActions[j].m_oidTarget = m_nId;
#endif
    }
}
// PC 0x00664880 GOG 0x00664620 Xbox 0x00043B10
inline CResRef CSWCCreature::GetPortrait(BOOL bAlternate)
{
    if (m_pStats != NULL)
    {
        return m_pStats->GetPortrait(bAlternate);
    }
    return CResRef("");
}
// PC 0x006648C0 GOG 0x00664660 Xbox 0x00043B50
inline CResRef CSWCCreature::GetPortrait(unsigned char nSize)
{
    if (m_pStats != NULL)
    {
        return m_pStats->m_cPortrait.GetPortrait(nSize);
    }
    return CResRef("");
}
// PC 0x00664900 GOG 0x006646A0 Xbox 0x00043B90
inline unsigned short CSWCCreature::GetPortraitId()
{
    if (m_pStats != NULL)
        return m_pStats->m_nPortraitId;
    return PORTRAIT_INVALID;
}
// PC 0x00664920 GOG 0x006646C0 Xbox 0x00043BB0
inline CExoString CSWCCreature::GetName()
{
    return m_pStats->m_sFirstName;
}
// PC 0x00664950 GOG 0x006646F0 Xbox 0x00043BD0
inline BOOL CSWCCreature::IsHostile()
{
    return this->m_nReputationToPlayer == HOSTILE_STATE_HOSTILE;
}

// Dead code: not in the PC executable
void CSWCCreature::DoFootstepRumble(int nFootstepType)
{
    g_pAppManager->GetClientExoApp()->LookUpAndPerformRumbleWithCutOff(
        nFootstepType, 0, m_vPosition);
}
// PC 0x00657620 GOG 0x006574D0 Xbox 0x00036EE0
void CSWCCreature::SetDesiredWalkOrientation(const Vector& vOrientation)
{
    m_vMoveOrientation = normalize(vOrientation);
}
// PC 0x00657660 GOG 0x00657510 Xbox 0x00036F20
void CSWCCreature::SetDesiredStationaryOrientation(const Vector& vOrientation)
{
    m_vDesiredOrientation = normalize(vOrientation);
}
// PC 0x006576A0 GOG 0x00657550
inline void CSWTlkTable::ParseStr(CExoString& sText, CGameObject* pObject,
                                  int nGender, int nFlags)
{
    m_pTokenObject = pObject;
    m_currentGender = GetObjectGender();
    m_bFlag = nFlags;
    CTlkTable::ParseStr(sText);
}
// PC 0x006576E0 GOG 0x00657590 Xbox 0x00036FA0
void HitGroundEvent(CAurObject* pObject, char* sEvent, void* pData)
{
    CExoString sSound;
    CSWCCreature* pCreature = static_cast<CSWCCreature*>(pData);
    if (pCreature != NULL)
    {
        int nSoundAppearance;
        unsigned short nAppearance = pCreature->GetAppearance()->m_nAppearance;
        g_pRules->Get2DArrays()->m_pAppearance->GetINTEntry(
            nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_SOUNDAPPTYPE,
            &nSoundAppearance);

        int nMaterial = CSWRoomSurfaceMesh::SURFACE_MATERIAL_UNDEFINED;
        if (pCreature->m_pArea != NULL)
            nMaterial = pCreature->m_pArea->GetSurfaceMaterial(
                pCreature->m_vPosition);

        switch (nMaterial)
        {
        case CSWRoomSurfaceMesh::SURFACE_MATERIAL_DIRT:
        case CSWRoomSurfaceMesh::SURFACE_MATERIAL_GRASS:
        case CSWRoomSurfaceMesh::SURFACE_MATERIAL_LEAVES:
            g_pRules->Get2DArrays()->GetAppearanceSounds()->GetCExoStringEntry(
                nSoundAppearance, "FallDirt", &sSound);
            break;
        case CSWRoomSurfaceMesh::SURFACE_MATERIAL_METAL:
            g_pRules->Get2DArrays()->GetAppearanceSounds()->GetCExoStringEntry(
                nSoundAppearance, "FallMetal", &sSound);
            break;
        case CSWRoomSurfaceMesh::SURFACE_MATERIAL_STONE:
        case CSWRoomSurfaceMesh::SURFACE_MATERIAL_WOOD:
        case CSWRoomSurfaceMesh::SURFACE_MATERIAL_CARPET:
        case CSWRoomSurfaceMesh::SURFACE_MATERIAL_LAVA:
            g_pRules->Get2DArrays()->GetAppearanceSounds()->GetCExoStringEntry(
                nSoundAppearance, "FallHard", &sSound);
            break;
        case CSWRoomSurfaceMesh::SURFACE_MATERIAL_WATER:
        case CSWRoomSurfaceMesh::SURFACE_MATERIAL_PUDDLES:
        case CSWRoomSurfaceMesh::SURFACE_MATERIAL_SWAMP:
        case CSWRoomSurfaceMesh::SURFACE_MATERIAL_MUD:
            g_pRules->Get2DArrays()->GetAppearanceSounds()->GetCExoStringEntry(
                nSoundAppearance, "FallWater", &sSound);
            break;
        }

        g_pExoSound->Play3DOneShotSound(
            sSound.CStr(), pCreature->m_vPosition, 0.0f, 0, 0, 0, 0.0f, 0.0f);
    }
}
// Dead code: not in the PC executable
CSWCCreature* GetCreature(OBJECT_ID oidCreature)
{
    CGameObject* pGameObject = NULL;
    if (g_pAppManager->GetClientExoApp()->GetGameObjectArray()->GetGameObject(oidCreature, &pGameObject) ==
        CGameObjectArray::SUCCESS)
    {
        return pGameObject->AsSWCCreature();
    }
    return NULL;
}
// PC 0x00657910 GOG 0x006577C0 Xbox 0x000371A0
CSWCCombatAttackData::CSWCCombatAttackData()
{
    m_bHit = 0;
    m_nAttackState = 0;
    m_oidCreature = OBJECT_INVALID;
    m_oidAttackObject = OBJECT_INVALID;
    m_nAttackRoll = 0;
    m_nDamage = 0;
    m_nAttackResult = 0;
    m_nAttackFlags = 0;
    m_nTargetObjectId = 0;
    m_nDamageType = 0;
    m_nDamageAmount = 0;
    m_nCriticalMultiplier = 0;
    m_vImpactPosition = Vector();
    m_nAttackIndex = -1;
    m_nWeaponIndex = 0;
#ifdef _XBOX
    m_fAnimationSpeed = 0.0f;
#else
    m_nAttackSequence = 0;
#endif
    m_nImpactVisual = 0;
    m_nImpactX = 0;
    m_nImpactY = 0;
    m_pNextAttack = NULL;
}
// PC 0x00657990 GOG 0x00657840 Xbox 0x00037230
void CSWCCombatAttackData::Copy(CSWCCombatAttackData* pAttackData)
{
    m_bHit = pAttackData->m_bHit;
    m_nAttackState = pAttackData->m_nAttackState;
    m_oidCreature = pAttackData->m_oidCreature;
    m_oidAttackObject = pAttackData->m_oidAttackObject;
    m_nAttackRoll = pAttackData->m_nAttackRoll;
    m_nDamage = pAttackData->m_nDamage;
    m_nAttackResult = pAttackData->m_nAttackResult;
    m_nTargetObjectId = pAttackData->m_nTargetObjectId;
    m_nAttackFlags = pAttackData->m_nAttackFlags;
    m_nDamageType = pAttackData->m_nDamageType;
    m_nDamageAmount = pAttackData->m_nDamageAmount;
    m_nCriticalMultiplier = pAttackData->m_nCriticalMultiplier;
    m_vImpactPosition = pAttackData->m_vImpactPosition;
    m_nAttackIndex = pAttackData->m_nAttackIndex;
    m_nWeaponIndex = pAttackData->m_nWeaponIndex;
    m_nAttackSequence = pAttackData->m_nAttackSequence;
    m_nImpactVisual = pAttackData->m_nImpactVisual;
    m_nImpactX = pAttackData->m_nImpactX;
    m_nImpactY = pAttackData->m_nImpactY;
    m_pNextAttack = pAttackData->m_pNextAttack;
}
// PC 0x00657A30 GOG 0x006578E0 Xbox 0x000372D0
CSWCCreaturePartyStatus::CSWCCreaturePartyStatus()
{
    m_bSelectable = TRUE;
    m_bAvailable = TRUE;
    m_bLocked = FALSE;
    m_oidStatusObject = OBJECT_INVALID;
    m_sStatusName = "";
}
// PC 0x0065D2B0 GOG 0x0065D0C0 Xbox 0x0003C830
void SwingShortEvent(CAurObject* pObject, char* sEvent, void* pData)
{
    CExoString sSound("SwingShort");
    CSWCCombatAttackData* pAttackData =
        static_cast<CSWCCombatAttackData*>(pData);

    if (pAttackData != NULL)
    {
        CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
        CSWCCreature* pCreature =
            pApp->GetCreatureByGameObjectID(pAttackData->m_oidCreature);

        if (pCreature != NULL)
        {
            pCreature->PlaySwingSound(sSound, pAttackData, 3);
        }
    }
}
// PC 0x0065D330 GOG 0x0065D140 Xbox 0x0003C880
void SwingLongEvent(CAurObject* pObject, char* sEvent, void* pData)
{
    CExoString sSound("SwingLong");
    CSWCCombatAttackData* pAttackData =
        static_cast<CSWCCombatAttackData*>(pData);

    if (pAttackData != NULL)
    {
        CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
        CSWCCreature* pCreature =
            pApp->GetCreatureByGameObjectID(pAttackData->m_oidCreature);

        if (pCreature != NULL)
        {
            pCreature->PlaySwingSound(sSound, pAttackData, 3);
        }
    }
}
// PC 0x0065D3B0 GOG 0x0065D1C0 Xbox 0x0003C8D0
void SwingTwirlEvent(CAurObject* pObject, char* sEvent, void* pData)
{
    CExoString sSound("SwingTwirl");
    CSWCCombatAttackData* pAttackData =
        static_cast<CSWCCombatAttackData*>(pData);

    if (pAttackData != NULL)
    {
        CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
        CSWCCreature* pCreature =
            pApp->GetCreatureByGameObjectID(pAttackData->m_oidCreature);

        if (pCreature != NULL)
        {
            pCreature->PlaySwingSound(sSound, pAttackData, 3);
        }
    }
}
// PC 0x0065D430 GOG 0x0065D240 Xbox 0x0003C920
void HitClashEvent(CAurObject* pObject, char* sEvent, void* pData)
{
    CExoString sSound("Clash");
    CSWCCombatAttackData* pAttackData =
        static_cast<CSWCCombatAttackData*>(pData);

    if (pAttackData != NULL)
    {
        CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
        CSWCCreature* pCreature =
            pApp->GetCreatureByGameObjectID(pAttackData->m_oidCreature);

        if (pCreature != NULL)
        {
            pCreature->PlaySwingSound(sSound, pAttackData, 2);
        }
    }
}
// PC 0x0065D4B0 GOG 0x0065D2C0 Xbox 0x0003C970
void HitContactEvent(CAurObject* pObject, char* sEvent, void* pData)
{
    CSWCCombatAttackData* pAttackData =
        static_cast<CSWCCombatAttackData*>(pData);

    if (pAttackData != NULL)
    {
        CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
        CSWCCreature* pCreature =
            pApp->GetCreatureByGameObjectID(pAttackData->m_oidCreature);

        if (pCreature != NULL)
        {
            pCreature->ShowLightSaberContactVisual(pAttackData);
        }
    }
}
// PC 0x0065D4E0 GOG 0x0065D2F0 Xbox 0x0003C9A0
void HitParryEvent(CAurObject* pObject, char* sEvent, void* pData)
{
    CExoString sSound("Parry");
    CSWCCombatAttackData* pAttackData =
        static_cast<CSWCCombatAttackData*>(pData);

    if (pAttackData != NULL)
    {
        CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
        CSWCCreature* pCreature =
            pApp->GetCreatureByGameObjectID(pAttackData->m_oidCreature);

        if (pCreature != NULL)
        {
            pCreature->PlaySwingSound(sSound, pAttackData, 2);
        }
    }
}
// PC 0x0065D560 GOG 0x0065D370 Xbox 0x0003C9F0
void SwitchWeaponEvent(CAurObject* pObject, char* sEvent, void* pData)
{
    CSWCCreature* pCreature = static_cast<CSWCCreature*>(pData);
    BOOL bForceUpdate = FALSE;
    BOOL bLoading = FALSE;
    BOOL bPower = TRUE;
    if (sEvent != NULL)
    {
        if (strcmp(sEvent, "AppearanceForceUpdate") == 0)
        {
            bForceUpdate = TRUE;
            if (pCreature != NULL && pCreature->m_nCombatState == 0)
                bPower = FALSE;
        }
        if (strcmp(sEvent, "Loading") == 0)
        {
            bLoading = TRUE;
            bPower = FALSE;
        }
    }

    CSWCItem* pPreviousItem = NULL;
    if (pCreature != NULL)
    {
        OBJECT_ID oidRight = pCreature->GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND);
        CSWCItem* pRightItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidRight);
        OBJECT_ID oidLeft = pCreature->GetEquippedItemID(INVENTORY_SLOT_LEFTHAND);
        CSWCItem* pLeftItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidLeft);
        float fWeaponScale;
        bool bScaleMissing;
        {
            CExoString sColumn("WEAPONSCALE");
            unsigned short nAppearance = pCreature->GetAppearance()->m_nAppearance;
            bScaleMissing = !g_pRules->Get2DArrays()->m_pAppearance->GetFLOATEntry(
                nAppearance, sColumn, &fWeaponScale);
        }
        if (bScaleMissing)
            fWeaponScale = 1.0f;

        if (pCreature->m_oidVisibleRightWeapon != oidRight || bForceUpdate)
        {
            if (pRightItem != NULL)
            {
                CAurObject* pModel = pRightItem->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
                pRightItem->SetEquippedBy(pCreature);
                pRightItem->m_oidVisibleOwner = pCreature->GetId();
                if (pModel != NULL)
                {
                    if (pCreature == g_pAppManager->GetClientExoApp()->GetPlayerCreature())
                        pModel->SetLightPriority(Gob::LIGHT_PRIORITY_PLAYER_WEAPON);
                    else
                        pModel->SetLightPriority(Gob::LIGHT_PRIORITY_OTHER_WEAPON);
                    if (pCreature->HasVisualEffectApplied(CSWCVisualEffectOnObject::VFX_STEALTH_FRAMEBUFFER))
                    {
                        CSWCItem* pOldItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                            pCreature->m_oidVisibleRightWeapon);
                        if (pOldItem != NULL)
                            pOldItem->DisableDistortion();
                        pRightItem->EnableDistortion();
                    }
                    pCreature->GetAnimationBase()->Wield(pRightItem->GetId(), "rhand",
                        CSWCAnimBase::WIELD_HAND_RIGHT, fWeaponScale);
                    if (pCreature->AnimationLooping(pCreature->GetCurrentAnimation()))
                        pCreature->SetAnimation(pCreature->GetCurrentAnimation(), 0, 0);
                    pRightItem->PowerItem(bPower, FALSE,
                        !pCreature->GetLastInstant(INVENTORY_SLOT_RIGHTHAND), bForceUpdate | bLoading);
                }
            }
            else
            {
                CAurObject* pModel = pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_RIGHTHAND, TRUE);
                if (pModel != NULL)
                {
                    pPreviousItem = (CSWCItem*)pModel->GetExternalData();
                    if (pPreviousItem != NULL)
                    {
                        pPreviousItem->m_oidVisibleOwner = OBJECT_INVALID;
                        pPreviousItem->PowerItem(FALSE, FALSE,
                            !pCreature->GetLastInstant(INVENTORY_SLOT_RIGHTHAND), bForceUpdate | bLoading);
                    }
                }
                pCreature->GetAnimationBase()->Wield(OBJECT_INVALID, "",
                    CSWCAnimBase::WIELD_HAND_RIGHT, 1.0f);
            }
            pCreature->m_oidVisibleRightWeapon = oidRight;
        }

        if (pCreature->m_oidVisibleLeftWeapon != oidLeft || bForceUpdate)
        {
            if (pLeftItem != NULL)
            {
                CAurObject* pModel = pLeftItem->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
                pLeftItem->SetEquippedBy(pCreature);
                pLeftItem->m_oidVisibleOwner = pCreature->GetId();
                if (pModel != NULL)
                {
                    if (pCreature == g_pAppManager->GetClientExoApp()->GetPlayerCreature())
                        pModel->SetLightPriority(Gob::LIGHT_PRIORITY_PLAYER_WEAPON);
                    else
                        pModel->SetLightPriority(Gob::LIGHT_PRIORITY_OTHER_WEAPON);
                    if (pCreature->HasVisualEffectApplied(CSWCVisualEffectOnObject::VFX_STEALTH_FRAMEBUFFER))
                    {
                        CSWCItem* pOldItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                            pCreature->m_oidVisibleLeftWeapon);
                        if (pOldItem != NULL)
                            pOldItem->DisableDistortion();
                        pLeftItem->EnableDistortion();
                    }
                    pCreature->GetAnimationBase()->Wield(pLeftItem->GetId(), "lhand",
                        CSWCAnimBase::WIELD_HAND_LEFT, fWeaponScale);
                    if (pCreature->AnimationLooping(pCreature->GetCurrentAnimation()))
                        pCreature->SetAnimation(pCreature->GetCurrentAnimation(), 0, 0);
                    pLeftItem->PowerItem(bPower, FALSE,
                        !pCreature->GetLastInstant(INVENTORY_SLOT_LEFTHAND), FALSE);
                }
            }
            else
            {
                CAurObject* pModel = pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_LEFTHAND, TRUE);
                if (pModel != NULL)
                {
                    pPreviousItem = (CSWCItem*)pModel->GetExternalData();
                    if (pPreviousItem != NULL)
                        pPreviousItem->m_oidVisibleOwner = OBJECT_INVALID;
                }
                if (pPreviousItem != NULL)
                    pPreviousItem->PowerItem(FALSE, FALSE,
                        !pCreature->GetLastInstant(INVENTORY_SLOT_RIGHTHAND), FALSE);
                pCreature->GetAnimationBase()->Wield(OBJECT_INVALID, "",
                    CSWCAnimBase::WIELD_HAND_LEFT, 1.0f);
            }
            pCreature->m_oidVisibleLeftWeapon = oidLeft;
        }
    }
}

static void DeleteStreamingSource(CExoStreamingSoundSource* pSource)
{
    delete pSource;
}
// PC 0x0065DA90 GOG 0x0065D8A0 Xbox 0x0003CEC0
void CSWCCreature::PlaySoundSetSound(unsigned short nSound, BOOL b3D)
{
    STR_RES strRes;
    if (!GetSoundSetStrres(nSound, strRes))
        return;

    if (GetServerCreature() != NULL &&
        (GetServerCreature()->GetDead() || GetServerCreature()->GetDeadTemp()) &&
        nSound != SOUNDSET_DEATH)
        return;

    unsigned char nPriorityGroup;
    if (g_pAppManager->GetClientExoApp()->GetPlayerCreature() == this)
        nPriorityGroup = CExoStreamingSoundSource::PRIORITY_GROUP_PLAYER_VOICE;
    else if (g_pAppManager->GetClientExoApp()->GetPlayerByGameObjectID(GetObjectId()) != NULL)
        nPriorityGroup = CExoStreamingSoundSource::PRIORITY_GROUP_PARTY_VOICE;
    else
    {
        int nSizeCategory;
        unsigned short nAppearance = GetAppearance()->m_nAppearance;
        CTwoDimArrays* pArrays = g_pRules->m_p2DArrays;
        C2DA* pTable = pArrays->m_pAppearance;
        pTable->GetINTEntry(nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_SIZECATEGORY, &nSizeCategory);
        nPriorityGroup = nSizeCategory <= CREATURE_SIZE_MEDIUM ?
            CExoStreamingSoundSource::PRIORITY_GROUP_CREATURE_VOICE :
            CExoStreamingSoundSource::PRIORITY_GROUP_LARGE_CREATURE_VOICE;
    }

    m_bVocalizationFlag = FALSE;
    if (m_pStreamingSound != NULL)
    {
        delete m_pStreamingSound;
        m_pStreamingSound = NULL;
    }
    m_pStreamingSound = new CExoStreamingSoundSource;
    if (m_pStreamingSound != NULL)
    {
        m_pStreamingSound->Set3D(b3D);
        m_pStreamingSound->SetPriorityGroup(nPriorityGroup);
        if (b3D)
            m_pStreamingSound->SetPosition(m_vPosition);
        if (!m_pStreamingSound->Play(strRes.m_resSound, RESTYPE_WAV, FALSE, FALSE, FALSE))
        {
            delete m_pStreamingSound;
            m_pStreamingSound = NULL;
        }
    }
}
// PC 0x00664280 GOG 0x00664030 Xbox 0x00043490
void Blur(CAurObject* pObject, char* sEvent, void* pData)
{
    static_cast<CSWCCreature*>(pData)->BlurWeapon(TRUE);
}
// PC 0x00664290 GOG 0x00664040 Xbox 0x000434A0
void Unblur(CAurObject* pObject, char* sEvent, void* pData)
{
    static_cast<CSWCCreature*>(pData)->BlurWeapon(FALSE);
}
// PC 0x0065DCE0 GOG 0x0065DAF0 Xbox 0x0003D0E0
void CSWCCreature::BlurWeapon(BOOL bBlur)
{
#ifdef _XBOX
    if (m_bBlurWeapon != bBlur)
    {
        OBJECT_ID oidItem = GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND);
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        CSWCItem* pItem = pClientExoApp->GetItemByGameObjectID(oidItem);
        if (pItem != NULL)
        {
            g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType());
            if (pItem->m_bVisualEffectLoaded == TRUE)
                return;
        }
        m_bBlurWeapon = bBlur;
    }
#else
    if (m_bBlurWeapon != bBlur)
    {
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        CSWCItem* pItem = pClientExoApp->GetItemByGameObjectID(
            GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND));
        if (pItem == NULL)
        {
            m_bBlurWeapon = bBlur;
        }
        else
        {
            g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType());
            if (pItem->m_bVisualEffectLoaded != TRUE)
                m_bBlurWeapon = bBlur;
        }
    }
#endif
}
// PC 0x0065DD40 GOG 0x0065DB50 Xbox 0x0003D140
BOOL CSWCCreature::ComputeWeaponOverlays(BOOL bCheckAnimations, BOOL bUnused)
{
    CSWCAnimBase* pAnimationBase = GetAnimationBase();
    if (pAnimationBase == NULL)
    {
        return FALSE;
    }
    if (bCheckAnimations == TRUE)
    {
        CSWCAnimBase* pOverlayBase = GetAnimationBase();
        if (pOverlayBase->GetOverlayAnimationPlaying(10030) != TRUE)
        {
            CSWCAnimBase* pNextOverlayBase = GetAnimationBase();
            if (pNextOverlayBase->GetOverlayAnimationPlaying(10155) != TRUE)
            {
                CSWCAnimBase* pThirdOverlayBase = GetAnimationBase();
                if (pThirdOverlayBase->GetOverlayAnimationPlaying(10038) != TRUE)
                {
                    CSWCAnimBase* pFourthOverlayBase = GetAnimationBase();
                    if (pFourthOverlayBase->GetOverlayAnimationPlaying(10154) != TRUE)
                    {
                        CSWCAnimBase* pFifthOverlayBase = GetAnimationBase();
                        if (pFifthOverlayBase->GetOverlayAnimationPlaying(10039) != TRUE)
                        {
                            CSWCAnimBase* pSixthOverlayBase = GetAnimationBase();
                            if (pSixthOverlayBase->GetOverlayAnimationPlaying(10040) != TRUE)
                            {
                                CSWCAnimBase* pSeventhOverlayBase = GetAnimationBase();
                                if (pSeventhOverlayBase->GetOverlayAnimationPlaying(10041) != TRUE)
                                {
                                    CSWCAnimBase* pLastOverlayBase = GetAnimationBase();
                                    if (pLastOverlayBase->GetOverlayAnimationPlaying(10042) != TRUE &&
                                        !m_bAmbientPause && m_nWeaponOverlayState != 0)
                                    {
                                        OBJECT_ID oidLeftItem = GetEquippedItemID(INVENTORY_SLOT_LEFTHAND);
                                        g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidLeftItem);
                                        if (m_nCombatState != COMBAT_STATE_ACTIVE)
                                        {
                                            GetAnimationBase();
                                            OBJECT_ID oidRightItem = GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND);
                                            g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidRightItem);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return TRUE;
}
// PC 0x0065DE90 GOG 0x0065DCA0 Xbox 0x0003D290
void CSWCCreature::RotateCreatureToOrientation(const Vector& vOrientation)
{
    if (GetServerCreature() != NULL &&
        (GetServerCreature()->IsDebilitated(FALSE) || GetServerCreature()->GetDead() ||
         GetServerCreature()->GetDeadTemp()))
        return;

    if (GetServerCreature() == NULL)
        return;

    if (GetServerCreature() != NULL && GetServerCreature()->m_bCombatState &&
        !GetServerCreature()->HasAction(CSWSObject::ACTION_MOVE_TO_POINT))
    {
        if ((GetServerCreature()->m_oidAttemptedAttackTarget != OBJECT_INVALID &&
             GetServerCreature()->GetReputation(
                 GetServerCreature()->GetAttemptedAttackTarget(), FALSE) <=
                 CSWSObject::MAX_HOSTILE_REPUTATION) ||
            (GetServerCreature()->m_oidAttemptedSpellTarget != OBJECT_INVALID &&
             GetServerCreature()->GetReputation(
                 GetServerCreature()->GetAttemptedSpellTarget(), FALSE) <=
                 CSWSObject::MAX_HOSTILE_REPUTATION))
        {
            CSWSCreature* pCreature = GetServerCreature();
            Vector vCurrent = pCreature->m_vOrientation;
            float fAngle = Yaw(vOrientation) - Yaw(vCurrent);
            if (fAngle > 180.0f)
                fAngle -= 360.0f;
            if (fAngle < -180.0f)
                fAngle += 360.0f;
            if (fAngle < 0.0f)
            {
                if (fAngle < -fCombatTurnSpeed * m_nTimeDelta)
                    fAngle = -fCombatTurnSpeed * m_nTimeDelta;
            }
            else
            {
                if (fAngle > fCombatTurnSpeed * m_nTimeDelta)
                    fAngle = fCombatTurnSpeed * m_nTimeDelta;
            }
            Vector vNew = YawPitchRoll(fAngle, 0.0f, 0.0f) * vCurrent;
            pCreature->SetOrientation(vNew);
            SetOrientation(vNew);
            return;
        }
    }

    {
        Vector vFacing = vOrientation;
        vFacing.m_fZ = 0.0f;
        vFacing = normalize(vFacing);
        Vector vNew;
        float fDirection = cross(m_vOrientation, vFacing).m_fZ >= 0.0f ? 1.0f : -1.0f;
        float fDot = vFacing * m_vOrientation;
        float fYaw = Yaw(m_vOrientation);
        float fDifference = (float)fabs(fYaw - Yaw(vFacing));
        if (fDot < 1.0f && fDifference > 15.0f &&
            (m_nCurrentAnimation == CREATURE_ANIMATION_LOOPING_PAUSE ||
             m_nCurrentAnimation == CREATURE_ANIMATION_PAUSE_READY ||
             m_nCurrentAnimation == 10054 || m_nCurrentAnimation == 10053 ||
             m_nCurrentAnimation == 10038 || m_nCurrentAnimation == CREATURE_ANIMATION_LOOPING_TALK_PLEADING ||
             m_nCurrentAnimation == CREATURE_ANIMATION_LOOPING_TALK_FORCEFUL || m_nCurrentAnimation == CREATURE_ANIMATION_LOOPING_TALK_LAUGHING ||
             m_nCurrentAnimation == CREATURE_ANIMATION_LOOPING_TALK_SAD || m_nCurrentAnimation == 10154 ||
             m_nCurrentAnimation == 10155 || m_nCurrentAnimation == 10030))
        {
            if (m_nCurrentAnimation == 10054 || m_nCurrentAnimation == 10053)
                AbortFireForgetAnimation(FALSE);
            if (fDirection < 0.0f)
            {
                if (m_nCurrentAnimation == CREATURE_ANIMATION_LOOPING_PAUSE ||
                    m_nCurrentAnimation == 10038 || m_nCurrentAnimation == CREATURE_ANIMATION_LOOPING_TALK_PLEADING ||
                    m_nCurrentAnimation == CREATURE_ANIMATION_LOOPING_TALK_FORCEFUL || m_nCurrentAnimation == CREATURE_ANIMATION_LOOPING_TALK_LAUGHING ||
                    m_nCurrentAnimation == CREATURE_ANIMATION_LOOPING_TALK_SAD || m_nCurrentAnimation == 10154 ||
                    m_nCurrentAnimation == 10155 || m_nCurrentAnimation == 10030)
                {
                    if (GetAnimationBase() != NULL &&
                        GetAnimationBase()->m_nAnimSet == 1 &&
                        m_nCurrentAnimation != 367 && m_nCurrentAnimation != 368)
                        AddFireForgetAnimation(368, NULL);
                }
                else if (m_nCurrentAnimation == CREATURE_ANIMATION_PAUSE_READY)
                    AddFireForgetAnimation(368, NULL);
            }
            else
            {
                if (m_nCurrentAnimation == CREATURE_ANIMATION_LOOPING_PAUSE ||
                    m_nCurrentAnimation == 10038 || m_nCurrentAnimation == CREATURE_ANIMATION_LOOPING_TALK_PLEADING ||
                    m_nCurrentAnimation == CREATURE_ANIMATION_LOOPING_TALK_FORCEFUL || m_nCurrentAnimation == CREATURE_ANIMATION_LOOPING_TALK_LAUGHING ||
                    m_nCurrentAnimation == CREATURE_ANIMATION_LOOPING_TALK_SAD || m_nCurrentAnimation == 10154 ||
                    m_nCurrentAnimation == 10155 || m_nCurrentAnimation == 10030)
                {
                    if (GetAnimationBase() != NULL &&
                        GetAnimationBase()->m_nAnimSet == 1 &&
                        m_nCurrentAnimation != 367 && m_nCurrentAnimation != 368)
                        AddFireForgetAnimation(367, NULL);
                }
                else if (m_nCurrentAnimation == CREATURE_ANIMATION_PAUSE_READY)
                    AddFireForgetAnimation(367, NULL);
            }
        }

        float fSpeed = (1.0f - fDot) * 3.0f;
        if (m_nCurrentAnimation == CREATURE_ANIMATION_RUN)
            fSpeed *= 2.0f;
        if (fSpeed <= 0.55f)
            fSpeed = 0.55f;
        else if (fSpeed >= 1.0f)
            fSpeed = 1.0f;
        float fTurn = fSpeed * m_nTimeDelta * 0.004f;
        if (cos(fTurn) <= fDot)
            vNew = vOrientation;
        else
        {
            fTurn *= fDirection;
            vNew.m_fX = (float)cos(fTurn) * m_vOrientation.m_fX -
                (float)sin(fTurn) * m_vOrientation.m_fY;
            vNew.m_fY = (float)cos(fTurn) * m_vOrientation.m_fY +
                (float)sin(fTurn) * m_vOrientation.m_fX;
        }
        vNew.m_fZ = 0.0f;
        vNew = normalize(vNew);
        SetOrientation(vNew);
    }
}
// PC 0x0065E620 GOG 0x0065E430 Xbox 0x0003DAF0
void CSWCCreature::ClientServerSyncHandler_Orientation(const Vector& vOrientation)
{
    m_vDesiredOrientation = normalize(vOrientation);
    m_vMoveOrientation = normalize(vOrientation);
    if (AnimationStationary(GetCurrentAnimation()))
    {
        RotateCreatureToOrientation(m_vDesiredOrientation);
    }
    else
    {
        RotateCreatureToOrientation(m_vMoveOrientation);
    }
}
// PC 0x0065E6B0 GOG 0x0065E4C0 Xbox 0x0003DB80
void CSWCCreature::ClientServerSyncHandler_Position(const Vector& vPosition,
                                                   int nAnimation, float fBlend)
{
    float fDistance;
    m_vDesiredPosition = vPosition;
    MoveCreatureToPosition(vPosition);
    SetGroundNormal(Vector(0.0f, 0.0f, vPosition.m_fZ));
    if (!AnimationStationary(nAnimation))
    {
        float fSpeed;
        float fSpeedFactor;
        float fAnimationSpeed;
        {
            fDistance = 0.0f;
            if (AnimationWalking(nAnimation))
            {
                fSpeed = m_fWalkSpeed;
                g_pRules->Get2DArrays()->m_pAppearance->GetFLOATEntry(
                    m_pAppearance->m_nAppearance,
                    CTwoDimArrays::COL2DA_APPEARANCETABLE_WALKDIST, &fDistance);
            }
            else if (AnimationRunning(nAnimation))
            {
                fSpeed = m_fDriveSpeed;
                if (m_pAppearance->GetRunLooksAwfulRate() > fSpeed)
                    SetRunLooksAwful(TRUE);
                else
                    SetRunLooksAwful(FALSE);
                g_pRules->Get2DArrays()->m_pAppearance->GetFLOATEntry(
                    m_pAppearance->m_nAppearance,
                    CTwoDimArrays::COL2DA_APPEARANCETABLE_RUNDIST, &fDistance);
            }
            fDistance *= 1000.0f;
            fSpeedFactor = ComputeSpeedFactor(fSpeed);
            m_fSpeedFactor = fSpeedFactor;
            fAnimationSpeed = GetAnimationLength(GetCurrentAnimation());
            if (fDistance == 0.0f || fAnimationSpeed == 0.0f)
                fAnimationSpeed = 0.0f;
            else
                fAnimationSpeed = fSpeed * 0.001f / (fDistance / fAnimationSpeed);
        }

        if (fBlend < 0.5f && nAnimation == CREATURE_ANIMATION_RUN)
        {
            fBlend = m_pAnimBase->GetAnimationLength(m_nIdleAnimation);
            g_pRules->Get2DArrays()->m_pAppearance->GetFLOATEntry(
                m_pAppearance->m_nAppearance,
                CTwoDimArrays::COL2DA_APPEARANCETABLE_WALKDIST, &fDistance);
            fDistance *= 1000.0f;
            if (fBlend == 0.0f || fDistance == 0.0f)
                fAnimationSpeed = 0.0f;
            else
                fAnimationSpeed = fSpeed * 0.001f / (fDistance / fBlend);
            float fAnimationTime = m_pAnimBase->GetAnimationTime(GetCurrentAnimation());
            if (fAnimationTime > 0.0f)
            {
                CSWCAnimBase* pAnimationBase = m_pAnimBase;
                float fBlendTime = fAnimationTime /
                    pAnimationBase->GetAnimationLength(GetCurrentAnimation());
                m_pAnimBase->SetAnimation(m_nIdleAnimation,
                    fAnimationSpeed * fSpeedFactor, 0,
                    fBlendTime * fBlend * 0.001f);
            }
            else
                m_pAnimBase->SetAnimation(m_nIdleAnimation,
                    fAnimationSpeed * fSpeedFactor, 0, 0.0f);
        }
        else
        {
            if (m_pAnimBase->m_bRunLooksAwful == TRUE)
            {
                fBlend = m_pAnimBase->GetAnimationLength(m_nIdleAnimation);
                g_pRules->Get2DArrays()->m_pAppearance->GetFLOATEntry(
                    m_pAppearance->m_nAppearance,
                    CTwoDimArrays::COL2DA_APPEARANCETABLE_WALKDIST, &fDistance);
                fDistance *= 1000.0f;
                if (fBlend == 0.0f || fDistance == 0.0f)
                    fAnimationSpeed = 0.0f;
                else
                    fAnimationSpeed = fSpeed * 0.001f / (fDistance / fBlend);
            }
            float fAnimationTime = m_pAnimBase->GetAnimationTime(m_nIdleAnimation);
            if (fAnimationTime > 0.0f)
            {
                float fIdleLength = m_pAnimBase->GetAnimationLength(m_nIdleAnimation);
                CSWCAnimBase* pAnimationBase = m_pAnimBase;
                float fBlendTime = pAnimationBase->GetAnimationLength(GetCurrentAnimation()) *
                    (fAnimationTime / fIdleLength);
                m_pAnimBase->SetAnimation(GetCurrentAnimation(),
                    fAnimationSpeed * fSpeedFactor, 0, fBlendTime * 0.001f);
            }
            else
                m_pAnimBase->SetAnimation(GetCurrentAnimation(),
                    fAnimationSpeed * fSpeedFactor, 0, 0.0f);
        }
        if (m_pLoopingSound != NULL)
            m_pLoopingSound->SetPosition(vPosition, 1.5f);
        if (m_pStreamingSound != NULL)
            m_pStreamingSound->SetPosition(vPosition);
        if (AnimationStationary(nAnimation))
            RotateCreatureToOrientation(m_vDesiredOrientation);
        else
            RotateCreatureToOrientation(m_vMoveOrientation);
    }
}
// PC 0x0065EB40 GOG 0x0065E950 Xbox 0x0003E050
void CSWCCreature::SaveCharGenCreature()
{
    CExoLocString locString;
    CResGFF* pGFF = new CResGFF;
    CResStruct topStruct;
    pGFF->CreateGFFFile(&topStruct, "BIC ", "V2.0");

    CExoString sName = GetStats()->GetFirstName() + " " + GetStats()->GetLastName();
    while (!sName.IsEmpty() && sName[sName.GetLength() - 1] == ' ')
        sName = sName.SubString(0, sName.GetLength() - 1);
    locString.AddString(0, sName);
    pGFF->WriteFieldCExoLocString(&topStruct, locString, "FirstName");
    sName = "";
    locString.AddString(0, sName);
    pGFF->WriteFieldCExoLocString(&topStruct, locString, "LastName");
    locString.AddString(0, GetStats()->m_sDescription);
    pGFF->WriteFieldCExoLocString(&topStruct, locString, "Description");
    pGFF->WriteFieldDWORD(&topStruct, GetGold(), "Gold");
    pGFF->WriteFieldINT(&topStruct, 1, "PlayerCreated");
    {
        int nItemComponent = m_nItemComponent;
        pGFF->WriteFieldDWORD(&topStruct, nItemComponent, "ItemComponent");
    }
    {
        int nChemicals = m_nChemicals;
        pGFF->WriteFieldDWORD(&topStruct, nChemicals, "Chemicals");
    }
    {
        CResRef resConversation = GetStats()->m_cConversation;
        pGFF->WriteFieldCResRef(&topStruct, resConversation, "Conversation");
    }
    pGFF->WriteFieldINT(&topStruct, GetStats()->GetAge(), "Age");
    {
        unsigned char nValue = GetStats()->m_nGender;
        pGFF->WriteFieldBYTE(&topStruct, nValue, "Gender");
    }
    {
        int nRace = GetStats()->m_nRace;
        pGFF->WriteFieldBYTE(&topStruct, nRace, "Race");
    }
    pGFF->WriteFieldCExoString(&topStruct, GetStats()->m_sSubRace, "Subrace");
    {
        unsigned char nValue = GetStats()->m_nSubraceIndex;
        pGFF->WriteFieldBYTE(&topStruct, nValue, "SubraceIndex");
    }
    {
        unsigned char nValue = GetStats()->m_nStartingPackage;
        pGFF->WriteFieldBYTE(&topStruct, nValue, "StartingPackage");
    }
    pGFF->WriteFieldCExoString(&topStruct, GetStats()->m_sDeity, "Deity");
    pGFF->WriteFieldSHORT(&topStruct, GetStats()->GetArmorClass(1), "ArmorClass");
    {
        char nValue = GetStats()->m_nReflexSave;
        pGFF->WriteFieldCHAR(&topStruct, nValue, "RefSaveThrow");
    }
    {
        char nValue = GetStats()->m_nWillSave;
        pGFF->WriteFieldCHAR(&topStruct, nValue, "WillSaveThrow");
    }
    {
        char nValue = GetStats()->m_nFortitudeSave;
        pGFF->WriteFieldCHAR(&topStruct, nValue, "FortSaveThrow");
    }
    pGFF->WriteFieldBYTE(&topStruct, GetStats()->GetNumClasses() - 1, "MClassLevUpIn");
    pGFF->WriteFieldWORD(&topStruct, GetSoundSet(), "SoundSetFile");

    CResList classList;
    CResStruct classStruct;
    pGFF->AddList(&classList, &topStruct, "ClassList");
    pGFF->AddListElement(&classStruct, &classList, 0);
    pGFF->WriteFieldSHORT(&classStruct, GetStats()->GetClassLevel(0), "ClassLevel");
    pGFF->WriteFieldINT(&classStruct, GetStats()->GetClass(0), "Class");

    {
        CResList knownList;
        if (GetStats()->GetNumberKnownSpells(0, 0))
        {
            CExoString sKnownList;
            sKnownList.Format("%s%d", "KnownList", 0);
            pGFF->AddList(&knownList, &classStruct, sKnownList.CStr());
        }
        CResStruct spellStruct;
        for (unsigned char nSpell = 0; nSpell < GetStats()->GetNumberKnownSpells(0, 0); nSpell++)
        {
            pGFF->AddListElement(&spellStruct, &knownList, 0);
            pGFF->WriteFieldWORD(&spellStruct, (unsigned short)GetStats()->GetKnownSpell(0, 0, nSpell), "Spell");
        }
    }
    CResList skillList;
    CResStruct skillStruct;
    pGFF->WriteFieldWORD(&topStruct, GetStats()->GetSkillPoints(), "SkillPoints");
    pGFF->AddList(&skillList, &topStruct, "SkillList");
    unsigned short nSkill;
    for (nSkill = 0; nSkill < g_pRules->m_nNumSkills; nSkill++)
    {
        pGFF->AddListElement(&skillStruct, &skillList, 0);
        pGFF->WriteFieldBYTE(&skillStruct, GetStats()->GetSkillRank(nSkill), "Rank");
    }

    CResList featList;
    CResStruct featStruct;
    pGFF->AddList(&featList, &topStruct, "FeatList");
    unsigned short nFeat;
    for (nFeat = 0; nFeat < (unsigned short)GetStats()->GetNumFeats(); nFeat++)
    {
        unsigned short nFeatId = GetStats()->GetFeat(nFeat);
        pGFF->AddListElement(&featStruct, &featList, 0);
        pGFF->WriteFieldWORD(&featStruct, nFeatId, "Feat");
    }

    CSWRace* pRace = &g_pRules->m_lstRaces[GetStats()->m_nRace];
    pGFF->WriteFieldBYTE(&topStruct, GetStats()->GetSTRStat() - pRace->GetStrengthAdjust(), "Str");
    pGFF->WriteFieldBYTE(&topStruct, GetStats()->GetDEXStat() - pRace->GetDexterityAdjust(), "Dex");
    pGFF->WriteFieldBYTE(&topStruct, GetStats()->GetCONStat() - pRace->GetConstitutionAdjust(), "Con");
    pGFF->WriteFieldBYTE(&topStruct, GetStats()->GetINTStat() - pRace->GetIntelligenceAdjust(), "Int");
    pGFF->WriteFieldBYTE(&topStruct, GetStats()->GetWISStat() - pRace->GetWisdomAdjust(), "Wis");
    pGFF->WriteFieldBYTE(&topStruct, GetStats()->GetCHAStat() - pRace->GetCharismaAdjust(), "Cha");

    short nCurrentHitPoints = GetStats()->GetBaseHitPoints() - (GetStats()->GetMaxHitPoints() - GetStats()->GetCurrentHitPoints());
    short nCurrentForce = GetStats()->GetBaseForcePoints() - (GetStats()->GetMaxForcePoints() - GetStats()->GetForcePoints());
    pGFF->WriteFieldSHORT(&topStruct, nCurrentHitPoints, "CurrentHitPoints");
    pGFF->WriteFieldSHORT(&topStruct, GetStats()->GetBaseHitPoints(), "HitPoints");
    pGFF->WriteFieldSHORT(&topStruct, GetStats()->GetMaxHitPoints(), "MaxHitPoints");
    pGFF->WriteFieldSHORT(&topStruct, GetStats()->GetCurrentHitPoints(), "PregameCurrent");
    pGFF->WriteFieldSHORT(&topStruct, nCurrentForce, "CurrentForce");
    pGFF->WriteFieldSHORT(&topStruct, GetStats()->GetBaseForcePoints(), "ForcePoints");
    pGFF->WriteFieldSHORT(&topStruct, GetStats()->GetMaxForcePoints(), "MaxForcePoints");

    CResList levelList;
    CResStruct levelStruct;
    pGFF->AddList(&levelList, &topStruct, "LvlStatList");
    pGFF->AddListElement(&levelStruct, &levelList, 0);
    {
        unsigned char nHitDie = g_pRules->m_lstClasses[GetStats()->GetClass(0)].m_nHitDie;
        pGFF->WriteFieldBYTE(&levelStruct, nHitDie, "LvlStatHitDie");
    }
    pGFF->WriteFieldBYTE(&levelStruct, GetStats()->GetClass(0), "LvlStatClass");
    {
        CResList knownList;
        CResStruct spellStruct;
        if (GetStats()->GetNumberKnownSpells(0, 0))
        {
            CExoString sKnownList;
            sKnownList.Format("%s%d", "KnownList", 0);
            pGFF->AddList(&knownList, &levelStruct, sKnownList.CStr());
        }
        for (unsigned char nSpell = 0; nSpell < GetStats()->GetNumberKnownSpells(0, 0); nSpell++)
        {
            pGFF->AddListElement(&spellStruct, &knownList, 0);
            pGFF->WriteFieldWORD(&spellStruct, (unsigned short)GetStats()->GetKnownSpell(0, 0, nSpell), "Spell");
        }
    }
    pGFF->WriteFieldWORD(&levelStruct, GetStats()->GetSkillPoints(), "SkillPoints");
    pGFF->AddList(&skillList, &levelStruct, "SkillList");
    for (nSkill = 0; nSkill < g_pRules->m_nNumSkills; nSkill++)
    {
        pGFF->AddListElement(&skillStruct, &skillList, 0);
        pGFF->WriteFieldBYTE(&skillStruct, GetStats()->GetSkillRank(nSkill), "Rank");
    }
    pGFF->AddList(&featList, &levelStruct, "FeatList");
    for (nFeat = 0; nFeat < (unsigned short)GetStats()->GetNumFeats(); nFeat++)
    {
        unsigned short nFeatId = GetStats()->GetFeat(nFeat);
        pGFF->AddListElement(&featStruct, &featList, 0);
        pGFF->WriteFieldWORD(&featStruct, nFeatId, "Feat");
    }

    pGFF->WriteFieldDWORD(&topStruct, GetStats()->GetExperience(), "Experience");
    {
        int nPortraitId = GetStats()->m_nPortraitId;
        pGFF->WriteFieldWORD(&topStruct, nPortraitId, "PortraitId");
    }
    pGFF->WriteFieldCResRef(&topStruct, GetStats()->GetPortrait(FALSE), "Portrait");
    {
        int nGoodEvil = GetStats()->m_nGoodEvilAlignment;
        pGFF->WriteFieldBYTE(&topStruct, nGoodEvil, "GoodEvil");
    }
    {
        int nBaseAlignment = GetStats()->m_nBaseCNPCAlignment;
        pGFF->WriteFieldCHAR(&topStruct, nBaseAlignment, "BaseCNPCAlignment");
    }
    {
        unsigned char nValue = GetStats()->m_nColorSkin;
        pGFF->WriteFieldBYTE(&topStruct, nValue, "Color_Skin");
    }
    {
        unsigned char nValue = GetStats()->m_nColorHair;
        pGFF->WriteFieldBYTE(&topStruct, nValue, "Color_Hair");
    }
    {
        unsigned char nValue = GetStats()->m_nColorTattoo1;
        pGFF->WriteFieldBYTE(&topStruct, nValue, "Color_Tattoo1");
    }
    {
        unsigned char nValue = GetStats()->m_nColorTattoo2;
        pGFF->WriteFieldBYTE(&topStruct, nValue, "Color_Tattoo2");
    }
    {
        unsigned char nPhenotype = GetStats()->m_nPhenotype;
        pGFF->WriteFieldINT(&topStruct, nPhenotype, "Phenotype");
    }
    {
        int nAppearance = GetStats()->m_nAppearance;
        pGFF->WriteFieldWORD(&topStruct, nAppearance, "Appearance_Type");
    }
    {
        unsigned char nValue = GetStats()->m_nAppearanceHead;
        pGFF->WriteFieldBYTE(&topStruct, nValue, "Appearance_Head");
    }
    {
        unsigned char nValue = GetStats()->m_nDuplicatingHead;
        pGFF->WriteFieldBYTE(&topStruct, nValue, "DuplicatingHead");
    }
    {
        BOOL bUseBackupHead = GetStats()->m_bUseBackupHead;
        pGFF->WriteFieldBYTE(&topStruct, bUseBackupHead, "UseBackupHead");
    }
    {
        unsigned char nValue = GetStats()->m_nTail;
        pGFF->WriteFieldBYTE(&topStruct, nValue, "Tail");
    }
    {
        unsigned char nValue = GetStats()->m_nWings;
        pGFF->WriteFieldBYTE(&topStruct, nValue, "Wings");
    }

    CResList* pItemList = new CResList;
    CResStruct itemStruct;
    pGFF->AddList(pItemList, &topStruct, "ItemList");
    for (unsigned char nItem = 0; nItem < (unsigned char)GetStats()->m_lstInventoryRes.num; nItem++)
    {
        pGFF->AddListElement(&itemStruct, pItemList, 0);
        CResRef resItem = GetStats()->m_lstInventoryRes[nItem];
        pGFF->WriteFieldCResRef(&itemStruct, resItem, "InventoryRes");
    }
    delete pItemList;

    CExoString sScript;
    sScript = "k_hen_heartbt01";
    pGFF->WriteFieldCResRef(&topStruct, sScript, "ScriptHeartbeat");
    sScript = "k_hen_percept01";
    pGFF->WriteFieldCResRef(&topStruct, sScript, "ScriptOnNotice");
    sScript = "k_def_spellat01";
    pGFF->WriteFieldCResRef(&topStruct, sScript, "ScriptSpellAt");
    sScript = "k_hen_attacked01";
    pGFF->WriteFieldCResRef(&topStruct, sScript, "ScriptAttacked");
    sScript = "k_def_damage01";
    pGFF->WriteFieldCResRef(&topStruct, sScript, "ScriptDamaged");
    sScript = "";
    pGFF->WriteFieldCResRef(&topStruct, sScript, "ScriptDisturbed");
    sScript = "k_hen_combend01";
    pGFF->WriteFieldCResRef(&topStruct, sScript, "ScriptEndRound");
    sScript = "k_hen_dialogue01";
    pGFF->WriteFieldCResRef(&topStruct, sScript, "ScriptDialogue");
    sScript = "k_hen_spawn01";
    pGFF->WriteFieldCResRef(&topStruct, sScript, "ScriptSpawn");
    sScript = "";
    pGFF->WriteFieldCResRef(&topStruct, sScript, "ScriptRested");
    sScript = "";
    pGFF->WriteFieldCResRef(&topStruct, sScript, "ScriptDeath");
    sScript = "k_def_userdef01";
    pGFF->WriteFieldCResRef(&topStruct, sScript, "ScriptUserDefine");
    sScript = "k_def_blocked01";
    pGFF->WriteFieldCResRef(&topStruct, sScript, "ScriptOnBlocked");
    sScript = "";
    pGFF->WriteFieldCResRef(&topStruct, sScript, "ScriptEndDialogue");

    CExoString sFileName;
    CExoString sPath;
    sPath = "temp";
    sFileName = sPath;
    sPath = CExoString("TEMP:") + sPath;
    pGFF->WriteGFFFile(sPath.CStr(), RESTYPE_BIC);
    delete pGFF;
}
// PC 0x0065FDE0 GOG 0x0065FBF0 Xbox 0x0003F1C0
BOOL CSWCCreature::SetAppearance(CCAppearanceInfo* pAppearance,
                              unsigned char nParts, BOOL bUpdateVisualEffects,
                              BOOL bKeepAlignment)
{
    unsigned short nLoopingAnimation;

    DetachVisualEffects();
    if ((nParts & APPEARANCE_PART_BODY) || (nParts & APPEARANCE_PART_HEAD))
    {
        nLoopingAnimation = GetLoopingAnimation();
        unsigned short nCurrentAnimation = GetCurrentAnimation();
    }

    if (nParts & APPEARANCE_PART_BODY)
    {
        Vector vPosition = m_vPosition;
        Vector vDesiredPosition = m_vDesiredPosition;
        Vector vOrientation = m_vOrientation;
        Vector vMoveOrientation = m_vMoveOrientation;
        Vector vDesiredOrientation = m_vDesiredOrientation;

        if (!m_pAppearance->CreateBodyAppearance(pAppearance))
            return FALSE;

        SetPosition(vPosition);
        m_vDesiredPosition = vDesiredPosition;
        SetOrientation(vOrientation);
        m_vMoveOrientation = normalize(vMoveOrientation);
        m_vDesiredOrientation = normalize(vDesiredOrientation);
    }

    if (nParts & APPEARANCE_PART_HEAD)
        m_pAppearance->CreateHeadAppearance(pAppearance);
    if (nParts & APPEARANCE_PART_TAIL)
        m_pAppearance->CreateTailAppearance(pAppearance);
    if (nParts & APPEARANCE_PART_WING)
        m_pAppearance->CreateWingAppearance(pAppearance);

    if ((nParts & APPEARANCE_PART_BODY) || (nParts & APPEARANCE_PART_HEAD))
    {
        SetLoopingAnimation(nLoopingAnimation);
        AbortFireForgetAnimation(FALSE);
    }

    UpdateShadowBlob();
    if (bUpdateVisualEffects)
        ReAttachVisualEffects();
    LoadRollingFootstepSound();
    if (!bKeepAlignment)
        m_pAppearance->SetAppearanceAlignment(m_pStats->m_nGoodEvilAlignment);
    m_pAppearance->ForceAnimate();
    return TRUE;
}
// PC 0x00660000 GOG 0x0065FE10 Xbox 0x0003F3E0
void CSWCCreature::UpdateWeaponClass()
{
    unsigned char nWieldClass = CSWCAnimBase::WIELD_CLASS_NONE;
    OBJECT_ID oidRightHand = GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND);
    OBJECT_ID oidLeftHand = GetEquippedItemID(INVENTORY_SLOT_LEFTHAND);
    unsigned char bLightsaber = 0;
    unsigned char nOffHandType = 0;
    if (oidRightHand == OBJECT_INVALID)
    {
        if (oidLeftHand == OBJECT_INVALID)
        {
            nWieldClass = CSWCAnimBase::WIELD_CLASS_UNARMED;
            GetAnimationBase()->m_nOffHandType = CSWCAnimBase::OFF_HAND_TYPE_UNARMED;
        }
        else
        {
            CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidLeftHand);
            if (pItem != NULL)
                nWieldClass = CSWCAnimBase::WIELD_CLASS_NONE;
        }
    }
    else
    {
        CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidRightHand);
        if (pItem != NULL)
        {
            CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType());
            CSWSItem* pServerItem = pItem->GetServerItem();
            if (pServerItem != NULL && pServerItem->IsLightsaber())
                bLightsaber = 1;
            if (oidLeftHand == OBJECT_INVALID)
            {
                switch (pBaseItem->m_nWeaponWield)
                {
                case CSWBaseItem::WEAPON_WIELD_ONE_HANDED_1:
                    nWieldClass = CSWCAnimBase::WIELD_CLASS_1;
                    break;
                case CSWBaseItem::WEAPON_WIELD_ONE_HANDED_2:
                    nWieldClass = CSWCAnimBase::WIELD_CLASS_2;
                    break;
                case CSWBaseItem::WIELD_DOUBLE_WEAPON:
                    nWieldClass = CSWCAnimBase::WIELD_CLASS_3;
                    break;
                case CSWBaseItem::WEAPON_WIELD_ONE_HANDED_4:
                    nWieldClass = CSWCAnimBase::WIELD_CLASS_4;
                    break;
                case CSWBaseItem::WEAPON_WIELD_5:
                    nWieldClass = CSWCAnimBase::WIELD_CLASS_5;
                    break;
                case CSWBaseItem::WEAPON_WIELD_6:
                    nWieldClass = CSWCAnimBase::WIELD_CLASS_6;
                    break;
                }
                nOffHandType = pBaseItem->m_nWeaponType;
                GetAnimationBase()->m_nOffHandType = nOffHandType;
            }
            else
            {
                pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidLeftHand);
                if (pItem != NULL)
                {
                    pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType());
                    if (bLightsaber)
                    {
                        pServerItem = pItem->GetServerItem();
                        if (pServerItem != NULL && !pServerItem->IsLightsaber())
                            bLightsaber = 0;
                    }
                    switch (pBaseItem->m_nWeaponWield)
                    {
                    case CSWBaseItem::WEAPON_WIELD_ONE_HANDED_2:
                        nWieldClass = CSWCAnimBase::WIELD_CLASS_DUAL_2;
                        break;
                    case CSWBaseItem::WEAPON_WIELD_ONE_HANDED_4:
                        nWieldClass = CSWCAnimBase::WIELD_CLASS_DUAL_4;
                        break;
                    }
                    nOffHandType = pBaseItem->m_nWeaponType;
                    GetAnimationBase()->m_nOffHandType = nOffHandType;
                }
            }
        }
    }
    GetAnimationBase()->m_nWieldClass = nWieldClass;
    GetAnimationBase()->m_bLightsaber = bLightsaber;
    if (GetServerCreature() != NULL && GetServerCreature()->GetStats() != NULL)
    {
        if (GetServerCreature()->GetStats()->HasFeat(CSWFeat::FEAT_COMPLEX_UNARMED_ANIMS))
            GetAnimationBase()->m_bComplexUnarmed = TRUE;
        else
            GetAnimationBase()->m_bComplexUnarmed = FALSE;
    }
}
// PC 0x00660250 GOG 0x00660060 Xbox 0x0003F630
void CSWCCreature::UpdateVisibleWeapons(unsigned long nSlot, CSWCItem* pItem, BOOL bInstant,
                                        BOOL bSuppressDraw)
{
    if (nSlot == INVENTORY_SLOT_RIGHTHAND || nSlot == INVENTORY_SLOT_LEFTHAND)
    {
        int nModelSlot;
        if (nSlot == INVENTORY_SLOT_RIGHTHAND)
            nModelSlot = CSWCAnimBase::MODEL_SLOT_RIGHTHAND;
        else
            nModelSlot = CSWCAnimBase::MODEL_SLOT_LEFTHAND;
        if (!bInstant)
        {
            CSWCAnimBase* pAnimationBase = GetAnimationBase();
            if (pAnimationBase->AnimationExists(CREATURE_ANIMATION_DRAW_WEAPON) == TRUE)
            {
                BOOL bDrawBlocked = m_bWeaponDrawBlocked;
                if (bSuppressDraw)
                    bDrawBlocked = TRUE;
                CSWCItem* pVisibleItem = NULL;
                CAurObject* pModel = GetModel(nModelSlot, TRUE);
                if (pModel != NULL && pModel->GetExternalDataType() == Gob::EXTERNAL_DATA_TYPE_CLIENT_ITEM)
                    pVisibleItem = (CSWCItem*)pModel->GetExternalData();

                if (pItem != pVisibleItem && !bDrawBlocked)
                {
                    CSWCAnimBase* pDrawAnimationBase = GetAnimationBase();
                    unsigned char nFadeState = m_nFadeState;
                    m_nAmbientPauseTimer = 0;
                    m_bAmbientPause = FALSE;
                    if (nFadeState != 0)
                        PlayDrawAnimation(CREATURE_ANIMATION_DRAW_WEAPON);
                    if (pVisibleItem != NULL)
                        pVisibleItem->PowerItem(FALSE, FALSE, TRUE, FALSE);
                }
            }
        }
    }
    SwitchWeaponEvent(NULL, NULL, this);
}
// PC 0x00660340 GOG 0x00660150 Xbox 0x0003F720
void CSWCCreature::SetStealthState(int nState, BOOL bSuppressAnimation)
{
    BOOL bStateChanged = FALSE;
    if (nState == 1)
    {
        if (m_nStealthState == 0)
        {
            bStateChanged = TRUE;
            PlaySoundSetSound(SOUNDSET_ENTER_STEALTH, TRUE);
#ifdef _XBOX
            AddVisualEffect(CSWCVisualEffectOnObject::VFX_STEALTH_FRAMEBUFFER,
                FALSE, OBJECT_INVALID, OBJECT_INVALID, 0, 0,
                Vector(0.0f, 0.0f, 0.0f));
#else
            if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nFrameBuffer &&
                AurCheckFrameBufferModificationsAvailable())
            {
                AddVisualEffect(CSWCVisualEffectOnObject::VFX_STEALTH_FRAMEBUFFER,
                    FALSE, OBJECT_INVALID, OBJECT_INVALID, 0, 0,
                    Vector(0.0f, 0.0f, 0.0f));
            }
            else
            {
                AddVisualEffect(CSWCVisualEffectOnObject::VFX_STEALTH_FALLBACK,
                    FALSE, OBJECT_INVALID, OBJECT_INVALID, 0, 0,
                    Vector(0.0f, 0.0f, 0.0f));
            }
#endif
        }
    }
    else if (nState == 0 && m_nStealthState == 1)
    {
        bStateChanged = TRUE;
#ifdef _XBOX
        DeleteVisualEffect(CSWCVisualEffectOnObject::VFX_STEALTH_FRAMEBUFFER);
#else
        if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nFrameBuffer &&
            AurCheckFrameBufferModificationsAvailable())
        {
            DeleteVisualEffect(CSWCVisualEffectOnObject::VFX_STEALTH_FRAMEBUFFER);
        }
        else
        {
            DeleteVisualEffect(CSWCVisualEffectOnObject::VFX_STEALTH_FALLBACK);
        }
#endif
        AddVisualEffect(CSWCVisualEffectOnObject::VFX_STEALTH_END,
            TRUE, OBJECT_INVALID, OBJECT_INVALID, 0, 0,
            Vector(0.0f, 0.0f, 0.0f));
    }
    m_nStealthState = nState;

    CSWSCreature* pServerCreature = GetServerCreature();
    if (pServerCreature == NULL)
    {
        return;
    }
    int nPUP = pServerCreature->m_nAssignedPup;
    if (bStateChanged && nPUP != -1)
    {
        CGameObject* pObject = g_pAppManager->m_pServerExoApp->GetGameObject(
            g_pAppManager->GetServerExoApp()->GetPartyTable()->GetPUPObject(nPUP, FALSE, TRUE));
        if (pObject != NULL)
        {
            CSWCCreature* pNPC = ((CSWSCreature*)pObject)->GetClientCreature();
            if (pNPC != NULL)
            {
                if (nState)
                {
                    PlaySoundSetSound(SOUNDSET_ENTER_STEALTH, TRUE);
#ifdef _XBOX
                    pNPC->AddVisualEffect(CSWCVisualEffectOnObject::VFX_STEALTH_FRAMEBUFFER,
                        FALSE, OBJECT_INVALID, OBJECT_INVALID, 0, 0,
                        Vector(0.0f, 0.0f, 0.0f));
#else
                    if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nFrameBuffer &&
                        AurCheckFrameBufferModificationsAvailable())
                    {
                        pNPC->AddVisualEffect(CSWCVisualEffectOnObject::VFX_STEALTH_FRAMEBUFFER,
                            FALSE, OBJECT_INVALID, OBJECT_INVALID, 0, 0,
                            Vector(0.0f, 0.0f, 0.0f));
                    }
                    else
                    {
                        pNPC->AddVisualEffect(CSWCVisualEffectOnObject::VFX_STEALTH_FALLBACK,
                            FALSE, OBJECT_INVALID, OBJECT_INVALID, 0, 0,
                            Vector(0.0f, 0.0f, 0.0f));
                    }
#endif
                }
                else
                {
#ifdef _XBOX
                    pNPC->DeleteVisualEffect(CSWCVisualEffectOnObject::VFX_STEALTH_FRAMEBUFFER);
#else
                    if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nFrameBuffer &&
                        AurCheckFrameBufferModificationsAvailable())
                    {
                        pNPC->DeleteVisualEffect(CSWCVisualEffectOnObject::VFX_STEALTH_FRAMEBUFFER);
                    }
                    else
                    {
                        pNPC->DeleteVisualEffect(CSWCVisualEffectOnObject::VFX_STEALTH_FALLBACK);
                    }
#endif
                    pNPC->AddVisualEffect(CSWCVisualEffectOnObject::VFX_STEALTH_END,
                        TRUE, OBJECT_INVALID, OBJECT_INVALID, 0, 0,
                        Vector(0.0f, 0.0f, 0.0f));
                }
            }
        }
    }
}

// PC 0x006605C0 GOG 0x006603D0 Xbox 0x0003F8C0
void CSWCCreature::UpdateRelativePerception(OBJECT_ID oidObject)
{
    CSWCArea* pArea;
    BOOL bShowInvisibility = FALSE;
    BOOL bHideInvisibility = FALSE;

    for (int i = 0; i < m_lstVisibilityList.num; i++)
    {
        CSWVisibilityNode* pNode = m_lstVisibilityList[i];
        if (pNode->m_oidObject == oidObject)
        {
            CSWCCreature* pCreature = g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(oidObject);
            if (pCreature == NULL)
                return;
            if ((pNode->m_bSeen == 0 && pNode->m_bHeard == 1) ||
                pNode->m_bInvisible == 1)
            {
                bShowInvisibility = TRUE;
            }
            else if (pNode->m_bSeen == 1 && pNode->m_bInvisible == 0)
            {
                bHideInvisibility = TRUE;
            }
            pArea = m_pArea;
            if (pArea->GetObjectsAtPositionVisible(pCreature->m_vPosition) != TRUE)
                return;
            if (bShowInvisibility == TRUE && !pCreature->m_bInvisibilityVisualApplied)
            {
                pCreature->AddVisualEffect(VFX_DUR_INVISIBILITY, FALSE, OBJECT_INVALID,
                    OBJECT_INVALID, 0, 0, Vector(0.0f, 0.0f, 0.0f));
                pCreature->m_bInvisibilityVisualApplied = TRUE;
            }
            else if (bHideInvisibility == TRUE && pCreature->m_bInvisibilityVisualApplied == TRUE)
            {
                pCreature->DeleteVisualEffect(VFX_DUR_INVISIBILITY);
                pCreature->m_bInvisibilityVisualApplied = FALSE;
            }
            return;
        }
    }
}
// PC 0x006642A0 GOG 0x00664050 Xbox 0x000434B0
CSWCCreature::CSWCCreature()
    : CSWCObject(CGameObject::OBJECT_TYPE_CREATURE)
{
    m_bPuppet = FALSE;
    m_bCombatMode = 0;
    m_bLevelUpSent = 1;
    m_bInParty = FALSE;
    m_bPuppet = FALSE;
    m_pSoundSet = NULL;
    m_nSoundSet = SOUNDSET_INVALID;
    m_pStats = new CSWCLevelUpStats(this);
    m_pWayPoints = NULL;
    m_pCurrentWayPoint = NULL;
    m_nWayPointCount = 0;
    m_nCurrentAnimation = CREATURE_ANIMATION_LOOPING_PAUSE;
    m_bConjuringCreature = FALSE;
    m_bWeaponDrawBlocked = FALSE;
    m_nWeaponDrawState = 0;
    m_bMovementSpeedLimited = FALSE;
    m_bOverrideLightsaberState = FALSE;
    m_oidVisibleRightWeapon = OBJECT_INVALID;
    m_oidVisibleLeftWeapon = OBJECT_INVALID;
    m_nDesiredPositionTimer = 0;
    m_apAttackData[0] = new CSWCCombatAttackData;
    m_apAttackData[1] = new CSWCCombatAttackData;
    for (int i = 0; i < EQUIPPED_ITEM_COUNT; i++)
    {
        m_aoidEquippedItems[i] = CGameObjectArray::INVALIDOBJID;
        m_abLastInstant[i] = FALSE;
    }

    unsigned long nDay;
    unsigned long nTime;
    g_pAppManager->GetClientExoApp()->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    m_nLastUpdateDay = nDay;
    m_nLastUpdateTime = nTime;
    m_pAppearance = new CSWCCreatureAppearance(this);
    if (m_pAppearance == NULL)
        return;

    m_nWayPointState = 0;
    m_nLastWayPointSequence = 0;
    m_nWayPointSequence = 0;
    m_nSpeedRampMode = SPEED_RAMP_FAST;
    m_bCustomSpeed = FALSE;
    m_vOrientation = Vector(1.0f, 0.0f, 0.0f);
    m_vMoveOrientation = Vector(1.0f, 0.0f, 0.0f);
    m_vDesiredOrientation = Vector(1.0f, 0.0f, 0.0f);
    m_nLoopingAnimation = CREATURE_ANIMATION_LOOPING_PAUSE;
    m_bBlurWeapon = FALSE;
    m_pLoopingSound = NULL;
    m_bLoopingSoundPlaying = FALSE;
    m_nLoopingSoundId = 0;
    m_bDeadSelectable = FALSE;
    m_bLoopingSoundEnabled = TRUE;
    m_pSpellCastVisual = new CSWCSpellCastVisual;
    m_oidLockTarget = CGameObjectArray::INVALIDOBJID;
    m_nWeaponOverlayState = 0xffff;
    m_nCombatState = 0;
    m_pWeaponOverlay = NULL;
    m_nDetectState = 0;
    m_nStealthState = 0;
    m_nParryState = 0;
    m_nPowerAttackState = 0;
    m_nImprovedPowerAttackState = 0;
    m_nCriticalStrikeState = 0;
    m_nRapidShotState = 0;
    m_nFlurryState = 0;
    m_bInvisibilityVisualApplied = FALSE;
    for (int j = 0; j < 12; j++)
        m_apOwnedObjects[j] = NULL;
    m_pBloodEffect = NULL;
    m_pHitEffect = NULL;
    m_pDeathEffect = NULL;
#ifdef _XBOX
    m_fInventoryUpdateTime = 0.0f;
#else
    m_nInventoryUpdateTime = 0;
#endif
    m_bWetFootstep = FALSE;
    m_fFootstepGroundHeight = 0.0f;
    for (int k = 0; k < 4; k++)
        m_apAttachedModels[k] = NULL;
    m_pMonkVisual = NULL;
    m_bMonkEyesLoaded = FALSE;
    m_bMonkEyes01Loaded = FALSE;
    m_nReputationToPlayer = HOSTILE_STATE_HOSTILE;
    m_nEncumbranceState = 0;
    m_nFootstepDelay = 200000;
    m_pPartyStatus = NULL;
    m_nGold = 0;
    m_nItemComponent = 0;
    m_nChemicals = 0;
    m_oidConjuringTarget = CGameObjectArray::INVALIDOBJID;
    m_nWeaponOverlayTimer = SWCCREATURE_WEAPON_OVERLAY_INTERVAL;
    m_nWeaponCheckTimer = 6000;
    m_pPendingAnimBase = NULL;
    m_fPendingSpeedFactor = 0.0f;
    m_nCameraFollowDelay = 0;
    m_bCameraFollowPending = FALSE;
    m_bCameraFollowSnap = FALSE;
    m_bDisguised = FALSE;
    m_bCommandable = FALSE;
    m_bExcited = FALSE;
    for (int nObject = 0; nObject < 4; nObject++)
        m_aoidRecentAttackers[nObject] = CGameObjectArray::INVALIDOBJID;
    m_nAmbientPauseTimer = 0;
    m_bAmbientPause = FALSE;
    m_nAmbientPauseDelay = 30000 * (rand() % 4 + 2);
    m_fCustomSpeed = 1.0f;
    m_oidArea = CGameObjectArray::INVALIDOBJID;
    m_pSpellLikeAbilityList = NULL;
    m_nMode = MODE_DEFAULT;
    m_nPreviousMode = 0;
    m_fSWAnimationSpeed = 0.0f;
    m_fSWTargetAnimationSpeed = 0.0f;
    m_fDriveTurnAngle = 0.0f;
    m_nFollowAnimation = CREATURE_ANIMATION_NO_IDLE_FALLBACK;
    m_nAttackAnimationOverride = 0;
    m_nEngagedState = 0;
    m_nCurrentAttackIndex = -1;
    m_nPreviousAttackIndex = -1;
    m_bCombatReady = FALSE;
    m_oidThrownLightsaber = OBJECT_INVALID;
    m_bEquippedItemsHidden = FALSE;
    m_bEquippedHeadItemHidden = FALSE;
    m_oidParentCorpse = OBJECT_INVALID;
    m_bDriveRunning = 0;
    m_oidLookAtTarget = OBJECT_INVALID;
    for (int nCallback = 0; nCallback < 17; nCallback++)
        m_apAnimationCallbacks[nCallback] = NULL;
    m_pRollingFootstepSound = NULL;
    m_fRollingFootstepPitchOffset = 0.0f;
    m_bRollingFootstepPlaying = FALSE;
    m_bRollingFootstepRunning = FALSE;
    m_nDrawAnimation = CREATURE_ANIMATION_CURRENT;
#ifndef _XBOX
    m_fFreeLookTurn = 0.0f;
#endif
    m_nWeaponSwitchDelay = -1;
    m_nLastAIUpdateTime = 0;
}
// PC 0x00664960 GOG 0x00664700 Xbox 0x00043BE0
CSWCCreature::~CSWCCreature()
{
    delete m_pRollingFootstepSound;
    delete m_pSpellLikeAbilityList;
    if (m_pSoundSet != NULL)
    {
        delete m_pSoundSet;
        m_pSoundSet = NULL;
    }
    if (m_pStats != NULL)
    {
        delete m_pStats;
        m_pStats = NULL;
    }
    if (m_pWeaponOverlay != NULL)
    {
        delete m_pWeaponOverlay;
        m_pWeaponOverlay = NULL;
    }
    if (m_pLoopingSound != NULL)
    {
        delete m_pLoopingSound;
        m_pLoopingSound = NULL;
    }
    delete m_pSpellCastVisual;
    delete m_pAppearance;
    if (m_pWayPoints != NULL)
        delete[] m_pWayPoints;
    UnloadModel();
    if (m_apAttackData[0] != NULL)
        delete m_apAttackData[0];
    if (m_apAttackData[1] != NULL)
        delete m_apAttackData[1];
    for (int i = 0; i < 12; ++i)
    {
        delete m_apOwnedObjects[i];
        m_apOwnedObjects[i] = NULL;
    }
    delete m_pBloodEffect;
    for (int j = 0; j < 4; ++j)
    {
        if (m_apAttachedModels[j] != NULL)
        {
            m_apAttachedModels[j]->AttachToScene(NULL);
            delete m_apAttachedModels[j];
            m_apAttachedModels[j] = NULL;
        }
    }
    if (m_pMonkVisual != NULL)
    {
        m_pMonkVisual->AttachToScene(NULL);
        delete m_pMonkVisual;
    }
    delete m_pHitEffect;
    delete m_pDeathEffect;
    if (m_pPartyStatus != NULL)
    {
        delete m_pPartyStatus;
        m_pPartyStatus = NULL;
    }
    m_oidThrownLightsaber = CGameObjectArray::INVALIDOBJID;
    ClearVisibilityList();
    g_pAppManager->GetClientExoApp()->ClearCachedCreatures(this);
}
// PC 0x00657AA0 GOG 0x00657950 Xbox 0x00037310
void CSWCCreature::SetSoundSet(unsigned short nSoundSet)
{
    if (nSoundSet != m_nSoundSet)
    {
        m_nSoundSet = nSoundSet;
        if (m_pSoundSet != NULL)
        {
            delete m_pSoundSet;
            m_pSoundSet = NULL;
        }
        if (m_nSoundSet != SOUNDSET_INVALID)
        {
            CSoundSetList* pSoundSetList =
                g_pAppManager->GetClientExoApp()->GetSoundSetList();
            if (pSoundSetList != NULL)
            {
                CResRef cSoundSet = pSoundSetList->GetSoundSet(m_nSoundSet);
                if (!(cSoundSet == ""))
                {
                    m_pSoundSet = new CSoundSet(cSoundSet);
                }
            }
        }
    }
}
// PC 0x00657B80 GOG 0x00657A30 Xbox 0x000373D0
BOOL CSWCCreature::GetSoundSetStrres(unsigned short nSound, STR_RES& strRes)
{
    if (m_nSoundSet == 0xFFFF)
    {
        return FALSE;
    }
    if (m_pSoundSet == NULL)
    {
        return FALSE;
    }
    if (m_pSoundSet->m_pRes->Demand() == NULL)
    {
        return FALSE;
    }
    m_pSoundSet->GetStrres(nSound, strRes);
    m_pSoundSet->m_pRes->Release();
    return TRUE;
}
// PC 0x00657BE0 GOG 0x00657A90 Xbox 0x00037430
void CSWCCreature::ResetUpdateTimes(unsigned long nDay, unsigned long nTime)
{
    m_nLastUpdateDay = nDay;
    m_nLastUpdateTime = nTime;
}
// PC 0x00657C00 GOG 0x00657AB0 Xbox 0x00037450
void CSWCCreature::ResetCameraToFollow()
{
    if (g_pAppManager->m_pClientExoApp->GetSWParty()->GetIndex(m_nId) == 0)
    {
        if (g_pAppManager->m_pClientExoApp->GetClientOptions()->m_nCameraMode ==
            CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED)
        {
            g_bShowIndicator = TRUE;
            g_pAppManager->m_pClientExoApp->GetModule()->RestoreCamera();
            g_pAppManager->m_pClientExoApp->SetInputClass(INPUT_CLASS_GAME, TRUE);
        }
        CSWCameraOnAStick* pCamera = reinterpret_cast<CSWCameraOnAStick*>(
            g_pAppManager->m_pClientExoApp->GetModule()->GetCamera()->GetBehavior(
                AUR_BEHAVIOR_CAMERA_ONASTICK));
        if (pCamera != NULL)
            pCamera->ClearLookAtTarget();
    }
}
// PC 0x00657C90 GOG 0x00657B40 Xbox 0x000374E0
void CSWCCreature::SetPosition(const Vector& vPosition)
{
    m_vPosition = vPosition;
    if (m_pArea != NULL)
    {
        m_pArea->GetObjectsAtPositionVisible(vPosition);
    }

    if (RenderPosition != 0)
    {
        AsSWCCreature();
    }

    if (m_pAnimBase != NULL && !m_bOutOfPlace)
    {
        m_pAnimBase->SetPosition(vPosition);
    }
    UpdateWalkMesh();
}
// PC 0x00657CF0 GOG 0x00657BA0 Xbox 0x00037540
void CSWCCreature::SetDesiredOrientationForLock()
{
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetClientExoApp()->GetGameObjectArray();
    if (pObjectArray == NULL)
        return;

    OBJECT_ID oidTarget = m_oidLockTarget;
    CGameObject* pObject;
    if (pObjectArray->GetGameObject(oidTarget, &pObject) ==
        CGameObjectArray::SUCCESS)
    {
        CSWCObject* pTarget = (CSWCObject*)pObject;
        if (pTarget != NULL)
        {
            Vector vDirection = pTarget->m_vPosition - m_vPosition;
            if (vDirection * vDirection > SWCCREATURE_LOCK_DIRECTION_EPSILON_SQUARED)
            {
                vDirection.m_fZ = 0.0f;
                SetDesiredStationaryOrientation(normalize(vDirection));
            }
        }
    }
    else
    {
        SetOrientation(m_vOrientation);
    }
}

// Dead code: not in the PC executable
BOOL CSWCCreature::TestAIStateActionGroup(int nGroup)
{
    if (nGroup == 0 &&
        (m_nReadyAnimationState == READY_ANIMATION_STATE_ATTACK ||
         m_nReadyAnimationState == READY_ANIMATION_STATE_3))
        return TRUE;
    if (nGroup == 1 &&
        (m_nReadyAnimationState == 0 || m_nReadyAnimationState == 1))
        return TRUE;
    if (nGroup == 3 && m_nReadyAnimationState == READY_ANIMATION_STATE_CAST_SPELL)
        return TRUE;
    if (nGroup == 2 &&
        (m_nReadyAnimationState == 10 || m_nReadyAnimationState == 11 ||
         m_nReadyAnimationState == 12 || m_nReadyAnimationState == 13 ||
         m_nReadyAnimationState == 15 || m_nReadyAnimationState == 16))
        return TRUE;
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CSWCCreature::CanUseMonkVisuals(BOOL bCheckWeapon)
{
    return FALSE;
}

// Dead code: not in the PC executable
void CSWCCreature::LoadMonkVisuals()
{
    unsigned short nAppearance = GetAppearance()->m_nAppearance;
    if (nAppearance != MONK_VISUAL_APPEARANCE_1 && nAppearance != MONK_VISUAL_APPEARANCE_2)
        return;

    unsigned char nAlignment = m_pStats->GetSimpleAlignmentGoodEvil();
    if ((nAlignment == ALIGNMENT_SIMPLE_EVIL && !m_bMonkEyesLoaded) ||
        (nAlignment != ALIGNMENT_SIMPLE_EVIL && !m_bMonkEyes01Loaded))
    {
        if (m_pMonkVisual != NULL)
        {
            delete m_pMonkVisual;
            m_pMonkVisual = NULL;
        }

        BOOL bEvil = m_pStats->GetSimpleAlignmentGoodEvil() == ALIGNMENT_SIMPLE_EVIL;
        m_pMonkVisual = NewCAurObject(bEvil ? "vfx_monkeyes" : "vfx_monkeyes01",
                                      "monkeyes", NULL, NULL);
        m_bMonkEyesLoaded = bEvil;
        m_bMonkEyes01Loaded = !bEvil;
        if (m_pMonkVisual != NULL)
        {
            m_pMonkVisual->AttachToObject(
                GetAnimationBase()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN), "HEADHOOK", 0);
            m_pMonkVisual->PlayAnimation("impact", 1.0f, 0, 0.0f);
        }
    }
}
// PC 0x00657DB0 GOG 0x00657C60 Xbox 0x00037620
void CSWCCreature::UnloadMonkVisuals()
{
    if (m_pMonkVisual != NULL)
    {
        m_pMonkVisual->AttachToScene(NULL);
        delete m_pMonkVisual;
        m_pMonkVisual = NULL;
        m_bMonkEyesLoaded = FALSE;
        m_bMonkEyes01Loaded = FALSE;
    }
}

// Dead code: not in the PC executable
void CSWCCreature::LoadSpecialAttacks(unsigned char nType)
{
    switch (nType)
    {
    case SPECIAL_ATTACK_VISUAL_KI_1:
    case SPECIAL_ATTACK_VISUAL_KI_2:
        if (m_apAttachedModels[SPECIAL_ATTACK_VISUAL_KI_1] == NULL)
            m_apAttachedModels[SPECIAL_ATTACK_VISUAL_KI_1] =
                NewCAurObject("vcm_monkki", "kistrike", NULL, NULL);
        if (m_apAttachedModels[SPECIAL_ATTACK_VISUAL_KI_2] == NULL)
            m_apAttachedModels[SPECIAL_ATTACK_VISUAL_KI_2] =
                NewCAurObject("vcm_monkki", "kistrike", NULL, NULL);
        break;
    case SPECIAL_ATTACK_VISUAL_STUN:
        if (m_apAttachedModels[SPECIAL_ATTACK_VISUAL_STUN] == NULL)
            m_apAttachedModels[SPECIAL_ATTACK_VISUAL_STUN] =
                NewCAurObject("vcm_monkstun", "stunfist", NULL, NULL);
        break;
    case SPECIAL_ATTACK_VISUAL_QUIVER:
        if (m_apAttachedModels[SPECIAL_ATTACK_VISUAL_QUIVER] == NULL)
            m_apAttachedModels[SPECIAL_ATTACK_VISUAL_QUIVER] =
                NewCAurObject("vcm_monkquiv", "quivpalm", NULL, NULL);
        break;
    }

    char* sHook;
    if (GetCurrentAnimation() == SPECIAL_ATTACK_ANIMATION_HAND_2 ||
        GetCurrentAnimation() == SPECIAL_ATTACK_ANIMATION_HAND_1 ||
        GetAnimationBase()->GetOverlayAnimationPlaying(SPECIAL_ATTACK_ANIMATION_HAND_OVERLAY) == TRUE)
        sHook = "rhand";
    else if (GetCurrentAnimation() == SPECIAL_ATTACK_ANIMATION_RIGHT_FOOT_1 ||
             GetCurrentAnimation() == SPECIAL_ATTACK_ANIMATION_RIGHT_FOOT_2)
        sHook = "rfoot_g";
    else if (GetCurrentAnimation() == SPECIAL_ATTACK_ANIMATION_LEFT_FOOT_2 ||
             GetCurrentAnimation() == SPECIAL_ATTACK_ANIMATION_LEFT_FOOT_3 ||
             GetCurrentAnimation() == SPECIAL_ATTACK_ANIMATION_LEFT_FOOT_1)
        sHook = "lfoot_g";
    else
        return;

    m_apAttachedModels[nType]->AttachToObject(
        GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE), sHook, 0);
}

// Dead code: not in the PC executable
void CSWCCreature::PlaySpecialAttacks(unsigned char nAttack)
{
    switch (nAttack)
    {
    case 0:
    case 1:
        if (m_apAttachedModels[0] != NULL)
        {
            m_apAttachedModels[0]->PlayAnimation("impact", 1.0f, 1, 0.0f);
        }
        if (m_apAttachedModels[1] != NULL)
        {
            m_apAttachedModels[1]->PlayAnimation("impact", 1.0f, 1, 0.0f);
        }
        break;
    case 2:
        if (m_apAttachedModels[2] != NULL)
        {
            m_apAttachedModels[2]->PlayAnimation("impact", 1.0f, 1, 0.0f);
        }
        break;
    case 3:
        if (m_apAttachedModels[3] != NULL)
        {
            m_apAttachedModels[3]->PlayAnimation("impact", 1.0f, 1, 0.0f);
        }
        break;
    }
}

// Dead code: not in the PC executable
void CSWCCreature::StopSpecialAttacks(unsigned char nType)
{
    switch (nType)
    {
    case SPECIAL_ATTACK_VISUAL_KI_1:
    case SPECIAL_ATTACK_VISUAL_KI_2:
        if (m_apAttachedModels[SPECIAL_ATTACK_VISUAL_KI_1] != NULL)
            m_apAttachedModels[SPECIAL_ATTACK_VISUAL_KI_1]->PlayAnimation("cessation", 1.0f, 1, 0.0f);
        if (m_apAttachedModels[SPECIAL_ATTACK_VISUAL_KI_2] != NULL)
            m_apAttachedModels[SPECIAL_ATTACK_VISUAL_KI_2]->PlayAnimation("cessation", 1.0f, 1, 0.0f);
        break;
    case SPECIAL_ATTACK_VISUAL_STUN:
        if (m_apAttachedModels[SPECIAL_ATTACK_VISUAL_STUN] != NULL)
            m_apAttachedModels[SPECIAL_ATTACK_VISUAL_STUN]->PlayAnimation("cessation", 1.0f, 1, 0.0f);
        break;
    case SPECIAL_ATTACK_VISUAL_QUIVER:
        if (m_apAttachedModels[SPECIAL_ATTACK_VISUAL_QUIVER] != NULL)
            m_apAttachedModels[SPECIAL_ATTACK_VISUAL_QUIVER]->PlayAnimation("cessation", 1.0f, 1, 0.0f);
        break;
    }
}
// PC 0x00657E00 GOG 0x00657CB0 Xbox 0x00037670
void CSWCCreature::HandleConjuringCreature()
{
    BOOL bConjuring = FALSE;
    CSWSpell* pSpell;

    if (m_nCurrentAnimation == CREATURE_ANIMATION_CONJURE_1 ||
        m_nCurrentAnimation == CREATURE_ANIMATION_CONJURE_2 ||
        m_nCurrentAnimation == CREATURE_ANIMATION_CONJURE_3 ||
        m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_1 ||
        m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_2 ||
        m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_3 ||
        m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_4 ||
        m_nCurrentAnimation == CREATURE_ANIMATION_THROW_SABER_LOOP ||
        m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_6 ||
        m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_7 ||
        m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_8 ||
        m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_9 ||
        m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_10 ||
        m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_11)
    {
        int nSpell = m_nConjuringSpell;
        bConjuring = TRUE;
        pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
    }

    if ((m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_1 ||
         m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_2 ||
         m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_3 ||
         m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_4 ||
         m_nCurrentAnimation == CREATURE_ANIMATION_THROW_SABER_LOOP ||
         m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_6 ||
         m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_7 ||
         m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_8 ||
         m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_9 ||
         m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_10 ||
         m_nCurrentAnimation == CREATURE_ANIMATION_SPELLCAST_11) &&
        !m_bConjuringCreature)
    {
        CSWCSpellCastVisual* pVisual = m_pSpellCastVisual;
        pVisual->m_nConjureTime = SPELL_VISUAL_CONJURE_DURATION;
        pVisual->m_nCastTime = SPELL_VISUAL_CONJURE_DURATION;
        m_pSpellCastVisual->m_bTimerRunning = FALSE;
        m_bConjuringCreature = TRUE;
    }

    if (bConjuring == TRUE)
    {
        if (!m_bConjuringCreature && pSpell != NULL)
        {
            CResRef cSound;
            cSound = "";
            if (g_pRules->m_lstRaces[m_pStats->m_nRace].m_bPlayerRace)
            {
                if (m_pAppearance->m_nGender == CCAppearanceInfo::GENDER_FEMALE)
                    cSound = pSpell->m_resConjureSoundFemale;
                else
                    cSound = pSpell->m_resConjureSoundMale;
            }
            CResRef cVocalization;
            cVocalization = pSpell->m_resConjureSoundVFX;
            m_pSpellCastVisual->UnloadConjureVisual();
            m_pSpellCastVisual->UnloadCastVisual();
            m_pSpellCastVisual->LoadConjureVisual(
                pSpell->m_resConjureHeadVisual, pSpell->m_resConjureHandVisual,
                pSpell->m_resConjureGroundVisual, cSound, cVocalization, this);
            CSWCSpellCastVisual* pVisual = m_pSpellCastVisual;
            pVisual->m_nConjureTime = SPELL_VISUAL_CONJURE_DURATION;
            pVisual->m_nCastTime = SPELL_VISUAL_CONJURE_DURATION;
            m_pSpellCastVisual->m_bTimerRunning = FALSE;
        }
    }
    else if (!bConjuring && m_bConjuringCreature == TRUE)
    {
        if (!m_pSpellCastVisual->m_bTimerRunning)
        {
            m_pSpellCastVisual->UnloadConjureVisual();
            m_pSpellCastVisual->UnloadCastVisual();
        }
        m_nConjuringSpell = CSWSpell::SPELL_INVALID;
    }

    m_pSpellCastVisual->UpdateTimer(m_nTimeDelta);
    m_bConjuringCreature = bConjuring;
}

// Dead code: not in the PC executable
void CSWCCreature::HandleSwitchWeapon()
{
}
// PC 0x006580D0 GOG 0x00657F80 Xbox 0x00037960
void CSWCCreature::MoveCreatureToPosition(const Vector& vPosition)
{
    if (m_nTimeDelta >= m_nDesiredPositionTimer)
    {
        m_nDesiredPositionTimer = 0;
        SetPosition(vPosition);
        return;
    }
    m_nDesiredPositionTimer -= m_nTimeDelta;
    Vector vDifference = m_vDesiredPosition - m_vPosition;
    if (vDifference * vDifference < SWCCREATURE_POSITION_EPSILON_SQUARED)
    {
        m_nDesiredPositionTimer = 0;
        SetPosition(vPosition);
        return;
    }
    if (vDifference.m_fX * vDifference.m_fX +
        vDifference.m_fY * vDifference.m_fY >=
            SWCCREATURE_POSITION_SNAP_DISTANCE_SQUARED)
    {
        m_nDesiredPositionTimer = 0;
        SetPosition(vPosition);
        return;
    }
    float fFraction = (float)m_nDesiredPositionTimer /
        (float)(m_nDesiredPositionTimer + m_nTimeDelta);
    SetPosition(vPosition + (m_vPosition - vPosition) * fFraction);
}
// PC 0x006581F0 GOG 0x006580A0 Xbox 0x00037C00
void CSWCCreature::ResetDesiredPositionTimer()
{
    this->m_nDesiredPositionTimer = 512;
}
// PC 0x00658200 GOG 0x006580B0 Xbox 0x00037C10
void CSWCCreature::ComputeZValue(CSWCArea* pArea, Vector* pPosition,
                                 float fCurrentZ, Vector* pNormal)
{
    if (g_pAppManager->GetServerExoApp() != NULL)
    {
        pPosition->m_fZ = 0.0f;
        pPosition->m_fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
            pArea->m_cAreaResRef, *pPosition, TRUE);
    }
}
// PC 0x00658240 GOG 0x006580F0 Xbox 0x00037C50
float CSWCCreature::ComputeSpeedFactor(float fSpeed)
{
    Vector* pWayPoint = m_pCurrentWayPoint;
    float fRampTime = SWCCREATURE_SPEED_RAMP_TIME;
    if (pWayPoint == NULL)
        return 0.0f;

    if (m_nSpeedRampMode == SPEED_RAMP_FAST)
        fRampTime = SWCCREATURE_FAST_SPEED_RAMP_TIME;

    float fDistance = 0.0f;
    Vector vPrevious = m_vDesiredPosition;
    do
    {
        Vector vWayPoint;
        vWayPoint = *pWayPoint;
        Vector vDelta(vWayPoint.m_fX - vPrevious.m_fX,
                      vWayPoint.m_fY - vPrevious.m_fY, 0.0f);
        fDistance = magnitude(vDelta) + fDistance;
        pWayPoint++;
        vPrevious = vWayPoint;
    }
    while (pWayPoint < m_pWayPoints + m_nWayPointCount);

    fSpeed *= 1000.0f;
    fSpeed /= SWCCREATURE_SLOWDOWN_SPEED_DIVISOR;
    float fFactor = 1.0f;
    if (fDistance <= fSpeed)
    {
        fFactor = fDistance / fSpeed;
        if (fFactor >= SWCCREATURE_MIN_SLOWDOWN_RATIO)
            fFactor = sqrt(fFactor);
        else
            fFactor = SWCCREATURE_MIN_SPEED_FACTOR;
        fFactor -= m_nTimeDelta / 1000.0f;
    }
    if (m_fSpeedFactor <= 1.0f)
    {
        fSpeed = m_nTimeDelta / fRampTime + m_fSpeedFactor;
        if (fFactor >= fSpeed)
            fFactor = fSpeed;
    }
    if (fFactor <= SWCCREATURE_MIN_SPEED_FACTOR)
        return SWCCREATURE_MIN_SPEED_FACTOR;
    return fFactor;
}
// PC 0x006583E0 GOG 0x00658290 Xbox 0x00037E20
void CSWCCreature::ClientServerSyncHandler_Animation(int nAnimation,
                                                     float fSpeed)
{
    m_fAnimationSpeed = fSpeed;
    if (nAnimation != 10009 && nAnimation != 10109 && nAnimation != 10012 &&
        nAnimation != 10011 && nAnimation != 10014 && nAnimation != 10006 &&
        nAnimation != 10008 && nAnimation != 10156)
    {
        if (nAnimation != GetCurrentAnimation())
        {
            if (AnimationFireAndForget(nAnimation))
            {
                AddFireForgetAnimation(nAnimation, NULL);
            }
            else
            {
                SetAnimation(nAnimation, 0, 0);
            }
        }
    }
}
// PC 0x00658470 GOG 0x00658320 Xbox 0x00037EB0
Vector* CSWCCreature::GetCurrentWayPoint()
{
    return this->m_pCurrentWayPoint;
}
// PC 0x00658480 GOG 0x00658330 Xbox 0x00037EC0
Vector* CSWCCreature::GetEndWayPoint()
{
    unsigned short nWayPointCount = m_nWayPointCount;

    if (nWayPointCount == 0)
    {
        return NULL;
    }
    else
    {
        return m_pWayPoints + nWayPointCount - 1;
    }
}
// PC 0x006584A0 GOG 0x00658350 Xbox 0x00037EE0
Vector* CSWCCreature::GetStartWayPoint()
{
    if ((this->m_nWayPointCount == 0))
    {
        return NULL;
    }
    else
    {
        return this->m_pWayPoints;
    }
}
// PC 0x006584C0 GOG 0x00658370 Xbox 0x00037F00
BOOL CSWCCreature::RequestModel(const CResRef& cModel, const CResRef& cTexture,
                              unsigned char nAnimType)
{
    if (m_pAnimBase == NULL || m_pAnimBase->m_nAnimationType != nAnimType)
    {
        switch (nAnimType)
        {
        case CSWCAnimBase::ANIMATION_TYPE_BASE:
            m_pPendingAnimBase = new CSWCAnimBase;
            break;
        case CSWCAnimBase::ANIMATION_TYPE_TAIL_WINGS:
            m_pPendingAnimBase = new CSWCAnimBaseTW;
            break;
        case CSWCAnimBase::ANIMATION_TYPE_HEAD:
            m_pPendingAnimBase = new CSWCAnimBaseHead;
            break;
        case CSWCAnimBase::ANIMATION_TYPE_WIELD:
            m_pPendingAnimBase = new CSWCAnimBaseWield;
            break;
        case CSWCAnimBase::ANIMATION_TYPE_BTYPE:
            m_pPendingAnimBase = new CSWCAnimBaseHeadWield;
            break;
        default:
            return FALSE;
        }
        if (m_pPendingAnimBase == NULL)
            return FALSE;

        m_pPendingAnimBase->Set(CSWAnimBase::VALUE_FIRST, 1850.0f);
        m_pPendingAnimBase->Set(CSWAnimBase::VALUE_SECOND, 6600.0f);
        m_pPendingAnimBase->Set(CSWAnimBase::VALUE_THIRD, 0.925f);
        m_pPendingAnimBase->Set(CSWAnimBase::VALUE_FOURTH, 3.3f);
        m_fPendingSpeedFactor = 0.0f;
        if (m_pAnimBase == NULL)
        {
            m_pAnimBase = m_pPendingAnimBase;
            m_fSpeedFactor = 0.0f;
            m_pPendingAnimBase = NULL;
        }
    }

    CExoString sName;
    cModel.CopyToString(sName);
    if (!CAuroraInterface::IsResident(sName.CStr()))
    {
        CAuroraInterface::RequestModel(sName.CStr());
        cTexture.CopyToString(sName);

        sName.GetLength();
        return TRUE;
    }
    return TRUE;
}
// PC 0x00658780 GOG 0x00658630 Xbox 0x00038110
BOOL CSWCCreature::MoveToNextWayPoint()
{
    unsigned short nWayPointCount = m_nWayPointCount;
    Vector* pCurrentWayPoint;

    if (nWayPointCount == 0)
    {
        return FALSE;
    }

    pCurrentWayPoint = m_pCurrentWayPoint;
    if (pCurrentWayPoint == m_pWayPoints + nWayPointCount - 1)
    {
        return FALSE;
    }

    m_pCurrentWayPoint = pCurrentWayPoint + 1;
    return TRUE;
}
// PC 0x006587C0 GOG 0x00658670 Xbox 0x00038150
int CSWCCreature::GetWayPoints(unsigned short* pnWayPointCount, Vector** ppWayPoints,
                               unsigned short* pnCurrentWayPoint)
{
    int nWayPoint;

    *pnWayPointCount = m_nWayPointCount;
    *ppWayPoints = m_pWayPoints;

    for (nWayPoint = 0; nWayPoint < m_nWayPointCount; nWayPoint++)
    {
        if (m_pWayPoints + nWayPoint == m_pCurrentWayPoint)
        {
            *pnCurrentWayPoint = nWayPoint;
            return nWayPoint;
        }
    }

    *pnCurrentWayPoint = 0;
    return nWayPoint;
}
// PC 0x00658820 GOG 0x006586D0 Xbox 0x000381B0
CExoString CSWCCreature::GetSaveCreatureFilename(const CExoString& sFirstName,
                                               const CExoString& sLastName)
{
    CExoString sBaseName;
    CExoString sFilename;
    int nSuffix = 1;
    CExoString sSuffix;

    sBaseName = GetStats()->GetFirstName() + GetStats()->GetLastName();
    sBaseName = sBaseName.SubString(0, 16);
    sBaseName.StripNonAlphaNumeric();
    if (sBaseName[0] == 0)
        sBaseName = "0";
    sFilename = sBaseName;

    while (1)
    {
        if (!g_pExoResMan->Exists(sFilename.CStr(), RESTYPE_BIC))
            break;
        sSuffix = CExoString(nSuffix);
        sBaseName = sBaseName.SubString(0, 16 - sSuffix.GetLength());
        sFilename = sBaseName + sSuffix;
        nSuffix++;
    }
    return sFilename;
}
// PC 0x00658AB0 GOG 0x00658960 Xbox 0x000383B0
void CSWCCreature::SetWayPoints(unsigned short nWayPointCount, Vector* pWayPoints)
{
    if (m_nWayPointCount == nWayPointCount)
    {
        memcpy(m_pWayPoints, pWayPoints, nWayPointCount * sizeof(Vector));
        m_pCurrentWayPoint = m_pWayPoints;
        return;
    }

    m_nWayPointCount = nWayPointCount;
    if (m_pWayPoints)
    {
        delete [] m_pWayPoints;
    }

    if (nWayPointCount == 0)
    {
        m_pWayPoints = NULL;
        m_pCurrentWayPoint = NULL;
        return;
    }

    m_pWayPoints = new Vector[nWayPointCount];
    m_pCurrentWayPoint = m_pWayPoints;
    if (m_pWayPoints)
    {
        memcpy(m_pWayPoints, pWayPoints, nWayPointCount * sizeof(Vector));
    }
}
// PC 0x00658BE0 GOG 0x00658A90 Xbox 0x00038490
void CSWCCreature::SetCreatureType(unsigned char nType)
{
    m_nCreatureType = nType;
    m_pAnimBase->m_nAnimSet = nType;
}
// PC 0x00658C00 GOG 0x00658AB0 Xbox 0x000384B0
void CSWCCreature::UnloadModel()
{
    HidePopUpBubble();

    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->UnloadModel();
        delete m_pAnimBase;
        m_pAnimBase = NULL;
    }
}
// PC 0x00658C30 GOG 0x00658AE0 Xbox 0x000384E0
BOOL CSWCCreature::RequestAppearance(CCAppearanceInfo* pAppearance,
                                     unsigned char nParts)
{
    if (nParts & APPEARANCE_PART_BODY)
        m_pAppearance->RequestBodyAppearance(pAppearance);
    if (nParts & APPEARANCE_PART_HEAD)
        m_pAppearance->RequestHeadAppearance(pAppearance);
    if (nParts & APPEARANCE_PART_TAIL)
        m_pAppearance->RequestTailAppearance(pAppearance);
    if (nParts & APPEARANCE_PART_WING)
        m_pAppearance->RequestWingAppearance(pAppearance);
    memcpy(m_aRequestedAppearance, pAppearance, sizeof(CCAppearanceInfo));
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CSWCCreature::ClientSideWalkCommand(Vector& vTarget, unsigned char nType, unsigned char nFlags)
{
    CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
    CSWCArea* pArea = pModule->GetArea();
    if (GetCurrentAnimation() == CREATURE_ANIMATION_LOOPING_DEAD ||
        GetCurrentAnimation() == CREATURE_ANIMATION_DEAD1 ||
        GetCurrentAnimation() == CREATURE_ANIMATION_DIE ||
        GetCurrentAnimation() == CREATURE_ANIMATION_DIE1 ||
        GetCurrentAnimation() == CREATURE_ANIMATION_DIE3 ||
        GetCurrentAnimation() == CREATURE_ANIMATION_LOOPING_DEAD_PRONE ||
        GetCurrentAnimation() == CREATURE_ANIMATION_SPELLCAST_1 ||
        GetCurrentAnimation() == CREATURE_ANIMATION_SPELLCAST_2 ||
        GetCurrentAnimation() == CREATURE_ANIMATION_SPELLCAST_3 ||
        GetCurrentAnimation() == CREATURE_ANIMATION_SPELLCAST_4 ||
        GetCurrentAnimation() == CREATURE_ANIMATION_THROW_SABER_LOOP ||
        GetCurrentAnimation() == CREATURE_ANIMATION_SPELLCAST_6 ||
        GetCurrentAnimation() == CREATURE_ANIMATION_SPELLCAST_7 ||
        GetCurrentAnimation() == CREATURE_ANIMATION_SPELLCAST_8 ||
        GetCurrentAnimation() == CREATURE_ANIMATION_SPELLCAST_9 ||
        GetCurrentAnimation() == CREATURE_ANIMATION_SPELLCAST_10 ||
        GetCurrentAnimation() == CREATURE_ANIMATION_SPELLCAST_11 ||
        GetCurrentAnimation() == CREATURE_ANIMATION_FIREFORGET_INJECT ||
        GetCurrentAnimation() == CREATURE_ANIMATION_STEALTH_TRANSITION ||
        GetCurrentAnimation() == CREATURE_ANIMATION_FIREFORGET_10071 ||
        pModule == NULL || !m_bCommandable || pModule->GetArea() == NULL)
    {
        return FALSE;
    }

    float fPersonalSpace = m_pAppearance->m_fPersonalSpace;
    float fHeight = m_pAppearance->GetHeight();
    Vector vFinal(0.0f, 0.0f, 0.0f);
    BOOL bFound = FALSE;
    float fSpeed = 1.0f;
    if (pArea->TestDirectLine(GetId(), m_vDesiredPosition, vTarget, fPersonalSpace, fHeight, 1, NULL) == 1)
    {
        vFinal = vTarget;
    }
    else
    {
        if (nFlags != 1 && nFlags != 2)
        {
            return FALSE;
        }

        Vector vDirection = vTarget - m_vPosition;
        vDirection.m_fZ = 0.0f;
        if (vDirection * vDirection == 0.0f)
        {
            vDirection = Vector(1.0f, 0.0f, 0.0f);
        }
        if (nFlags == 1 && !AnimationStationary(GetCurrentAnimation()) &&
            m_vMoveOrientation * normalize(vDirection) < 0.5f)
        {
            return FALSE;
        }

        float fFraction = 0.5f;
        for (float fStep = 0.25f; fStep > 0.005f; fStep *= 0.5f)
        {
            Vector vTest = m_vDesiredPosition + fFraction * (vTarget - m_vDesiredPosition);
            if (pArea->TestDirectLine(GetId(), m_vDesiredPosition, vTest, fPersonalSpace, fHeight, 1, NULL) == 1)
            {
                vFinal = vTest;
                fFraction += fStep;
                bFound = TRUE;
            }
            else
            {
                fFraction -= fStep;
            }
        }
        if (bFound)
        {
            g_pAppManager->GetClientExoApp()->m_pcExoAppInternal->ResetDrivingTimers(fFraction);
        }
        else if (nFlags == 2)
        {
            Vector vStart = m_vDesiredPosition;
            Vector vForward = normalize(vTarget - vStart);
            float fDistance = magnitude(vTarget - vStart);
            Vector vRight = normalize(Vector(vForward.m_fY, -vForward.m_fX, 0.0f));
            Vector vLeft = normalize(-1.0f * vRight);
            Vector vLeftOpen = vForward;
            Vector vRightOpen = vForward;
            BOOL bLeft = TRUE;
            BOOL bRight = TRUE;
            BOOL bLeftHit = FALSE;
            BOOL bRightHit = FALSE;
            for (int i = 0; i < 15 && (bLeft || bRight); i++)
            {
                Vector vLeftTest = normalize(vLeft + vLeftOpen);
                Vector vRightTest = normalize(vRight + vRightOpen);
                if (bLeft)
                {
                    bLeftHit = pArea->TestDirectLine(GetId(), vStart, m_vPosition + fDistance * vLeftTest,
                                                     fPersonalSpace, fHeight, 1, NULL);
                }
                if (bRight)
                {
                    bRightHit = pArea->TestDirectLine(GetId(), vStart, m_vPosition + fDistance * vRightTest,
                                                      fPersonalSpace, fHeight, 1, NULL);
                }
                if (bLeft)
                {
                    if (bLeftHit)
                    {
                        vLeft = vLeftTest;
                    }
                    else
                    {
                        bLeft = !bRightHit;
                        vLeftOpen = vLeftTest;
                    }
                }
                if (bRight)
                {
                    if (bRightHit)
                    {
                        vRight = vRightTest;
                    }
                    else
                    {
                        bRight = !bLeftHit;
                        vRightOpen = vRightTest;
                    }
                }
            }

            Vector vBest(0.0f, 0.0f, 0.0f);
            if (bLeft == bRight)
            {
                if (vLeft * vForward > vRight * vForward)
                {
                    vBest = vLeft;
                }
                else
                {
                    vBest = vRight;
                }
            }
            else if (bLeft)
            {
                vBest = vLeft;
            }
            else if (bRight)
            {
                vBest = vRight;
            }
            fSpeed = vBest * vForward;
            if (fSpeed <= 0.25f)
            {
                fSpeed = 0.25f;
            }
            vFinal = m_vPosition + (fDistance * fSpeed) * vBest;
            if (pArea->TestDirectLine(GetId(), vStart, vFinal, fPersonalSpace, fHeight, 1, NULL) != 1)
            {
                return FALSE;
            }
        }
        else
        {
            return FALSE;
        }
    }

    if (nFlags == 2)
    {
        m_bCustomSpeed = TRUE;
        m_fCustomSpeed = fSpeed;
    }
    else
    {
        m_bCustomSpeed = FALSE;
        if (nType == 1 && !m_bMovementSpeedLimited)
        {
            SetAnimation(CREATURE_ANIMATION_RUN, 0, 0);
        }
        else
        {
            SetAnimation(CREATURE_ANIMATION_WALK, 0, 0);
        }
    }

    Vector* pWayPoints = new Vector[2];
    pWayPoints[0] = m_vDesiredPosition;
    pWayPoints[1] = vFinal;
    SetWayPoints(2, pWayPoints);
    m_nSpeedRampMode = 0;
    delete[] pWayPoints;
    vTarget = vFinal;
    return TRUE;
}

// Dead code: not in the PC executable
int CSWCCreature::GetRelativeWeaponSize(CSWCItem* pItem)
{
    int nSize;
    g_pRules->m_p2DArrays->m_pAppearance->GetINTEntry(
        m_pAppearance->m_nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_SIZECATEGORY, &nSize);
    return g_pRules->m_pBaseItemArray->GetBaseItem(pItem->m_nBaseItem)->m_nWeaponSize - nSize;
}

// PC 0x00658CA0 GOG 0x00658B50 Xbox 0x00038550
void CSWCCreature::UpdateRelativePerception(CSWVisibilityNode* pNode)
{
    BOOL bInvisible = FALSE;
    BOOL bVisible = FALSE;
    OBJECT_ID oidObject = pNode->m_oidObject;
    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(oidObject);
    if (pCreature != NULL)
    {
        if ((pNode->m_bSeen == 0 && pNode->m_bHeard == 1) ||
            pNode->m_bInvisible == 1)
        {
            bInvisible = TRUE;
        }
        else if (pNode->m_bSeen == 1 && pNode->m_bInvisible == 0)
        {
            bVisible = TRUE;
        }
        CSWCArea* pArea = m_pArea;
        if (pArea->GetObjectsAtPositionVisible(pCreature->m_vPosition) == TRUE)
        {
            if (bInvisible == TRUE && !pCreature->m_bInvisibilityVisualApplied)
            {
                pCreature->AddVisualEffect(
                    VFX_DUR_INVISIBILITY,
                    FALSE, OBJECT_INVALID, OBJECT_INVALID, 0, 0,
                    Vector(0.0f, 0.0f, 0.0f));
                pCreature->m_bInvisibilityVisualApplied = TRUE;
            }
            else if (bVisible == TRUE && pCreature->m_bInvisibilityVisualApplied == TRUE)
            {
                pCreature->DeleteVisualEffect(
                    VFX_DUR_INVISIBILITY);
                pCreature->m_bInvisibilityVisualApplied = FALSE;
            }
        }
    }
}
// PC 0x00658DA0 GOG 0x00658C50 Xbox 0x00038650
OBJECT_ID CSWCCreature::GetEquippedItemID(unsigned long nSlot)
{
    switch (nSlot)
    {
    case 1:
        return m_aoidEquippedItems[0];
    case 2:
        return m_aoidEquippedItems[1];
    case 4:
        return m_aoidEquippedItems[2];
    case 8:
        return m_aoidEquippedItems[3];
    case 16:
        return m_aoidEquippedItems[4];
    case 32:
        return m_aoidEquippedItems[5];
    case 64:
        return m_aoidEquippedItems[6];
    case 128:
        return m_aoidEquippedItems[7];
    case 256:
        return m_aoidEquippedItems[8];
    case 512:
        return m_aoidEquippedItems[9];
    case 1024:
        return m_aoidEquippedItems[10];
    case 16384:
        return m_aoidEquippedItems[11];
    case 32768:
        return m_aoidEquippedItems[12];
    case 65536:
        return m_aoidEquippedItems[13];
    case 131072:
        return m_aoidEquippedItems[14];
    case 262144:
        return m_aoidEquippedItems[15];
    case 524288:
        return m_aoidEquippedItems[16];
    default:
        return CGameObjectArray::INVALIDOBJID;
    }
}
// PC 0x00658F50 GOG 0x00658E00 Xbox 0x00038800
void CSWCCreature::SetEquippedItemID(unsigned long nSlot, OBJECT_ID oidItem)
{
    switch (nSlot)
    {
    case 1:
        m_aoidEquippedItems[0] = oidItem;
        break;
    case 2:
        m_aoidEquippedItems[1] = oidItem;
        break;
    case 4:
        m_aoidEquippedItems[2] = oidItem;
        break;
    case 8:
        m_aoidEquippedItems[3] = oidItem;
        break;
    case 16:
        m_aoidEquippedItems[4] = oidItem;
        break;
    case 32:
        m_aoidEquippedItems[5] = oidItem;
        break;
    case 64:
        m_aoidEquippedItems[6] = oidItem;
        break;
    case 128:
        m_aoidEquippedItems[7] = oidItem;
        break;
    case 256:
        m_aoidEquippedItems[8] = oidItem;
        break;
    case 512:
        m_aoidEquippedItems[9] = oidItem;
        break;
    case 1024:
        m_aoidEquippedItems[10] = oidItem;
        break;
    case 16384:
        m_aoidEquippedItems[11] = oidItem;
        break;
    case 32768:
        m_aoidEquippedItems[12] = oidItem;
        break;
    case 65536:
        m_aoidEquippedItems[13] = oidItem;
        break;
    case 131072:
        m_aoidEquippedItems[14] = oidItem;
        break;
    case 262144:
        m_aoidEquippedItems[15] = oidItem;
        break;
    case 524288:
        m_aoidEquippedItems[16] = oidItem;
        break;
    }
}

// Dead code: not in the PC executable
void CSWCCreature::HandleItemProperties(CSWCItem* pItem, unsigned long nSlot)
{
}

// PC 0x00659140 GOG 0x00658FF0 Xbox 0x000389F0
void CSWCCreature::SetLastInstant(unsigned long nSlot, BOOL bLastInstant)
{
    switch (nSlot)
    {
    case 1:
        m_abLastInstant[0] = bLastInstant;
        break;
    case 2:
        m_abLastInstant[1] = bLastInstant;
        break;
    case 4:
        m_abLastInstant[2] = bLastInstant;
        break;
    case 8:
        m_abLastInstant[3] = bLastInstant;
        break;
    case 16:
        m_abLastInstant[4] = bLastInstant;
        break;
    case 32:
        m_abLastInstant[5] = bLastInstant;
        break;
    case 64:
        m_abLastInstant[6] = bLastInstant;
        break;
    case 128:
        m_abLastInstant[7] = bLastInstant;
        break;
    case 256:
        m_abLastInstant[8] = bLastInstant;
        break;
    case 512:
        m_abLastInstant[9] = bLastInstant;
        break;
    case 1024:
        m_abLastInstant[10] = bLastInstant;
        break;
    case 16384:
        m_abLastInstant[11] = bLastInstant;
        break;
    case 32768:
        m_abLastInstant[12] = bLastInstant;
        break;
    case 65536:
        m_abLastInstant[13] = bLastInstant;
        break;
    case 131072:
        m_abLastInstant[14] = bLastInstant;
        break;
    case 262144:
        m_abLastInstant[15] = bLastInstant;
        break;
    case 524288:
        m_abLastInstant[16] = bLastInstant;
        break;
    }
}
// PC 0x00659330 GOG 0x006591E0 Xbox 0x00038BE0
BOOL CSWCCreature::GetLastInstant(unsigned long nSlot)
{
    switch (nSlot)
    {
    case 1:
        return m_abLastInstant[0];
    case 2:
        return m_abLastInstant[1];
    case 4:
        return m_abLastInstant[2];
    case 8:
        return m_abLastInstant[3];
    case 16:
        return m_abLastInstant[4];
    case 32:
        return m_abLastInstant[5];
    case 64:
        return m_abLastInstant[6];
    case 128:
        return m_abLastInstant[7];
    case 256:
        return m_abLastInstant[8];
    case 512:
        return m_abLastInstant[9];
    case 1024:
        return m_abLastInstant[10];
    case 16384:
        return m_abLastInstant[11];
    case 32768:
        return m_abLastInstant[12];
    case 65536:
        return m_abLastInstant[13];
    case 131072:
        return m_abLastInstant[14];
    default:
        return FALSE;
    }
}
// PC 0x00659480 GOG 0x00659330 Xbox 0x00038D30
void CSWCCreature::SetItemUnEquippedByMe(OBJECT_ID oidItem)
{
    if (oidItem != CGameObjectArray::INVALIDOBJID)
    {
        CGameObject* pObject;
        CGameObjectArray* pObjectArray =
            g_pAppManager->m_pClientExoApp->GetGameObjectArray();
        unsigned char nResult = pObjectArray->GetGameObject(oidItem, &pObject);
        if (nResult == CGameObjectArray::SUCCESS)
        {
            CSWCItem* pItem = pObject->AsSWCItem();
#ifdef _XBOX
            CSWCCreature* pEquippedBy = pItem->GetEquippedBy();
#endif
            pItem->SetEquippedBy(NULL);
        }
    }
}
// PC 0x006594D0 GOG 0x00659380 Xbox 0x00038D80
OBJECT_ID CSWCCreature::GetAttackingWeapon(int nAttackType)
{
    switch (nAttackType)
    {
    case 1:
    case 6:
        return GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND);
    case 2:
        return GetEquippedItemID(INVENTORY_SLOT_LEFTHAND);
    case 3:
        return m_aoidEquippedItems[11];
    case 4:
        return m_aoidEquippedItems[12];
    case 5:
        return m_aoidEquippedItems[13];
    default:
        return OBJECT_INVALID;
    }
}
// PC 0x00659540 GOG 0x006593F0 Xbox 0x00038DF0
int CSWCCreature::ResolveAttackIndex(unsigned short nAnimation, BOOL bInCombat,
                                     int nPreviousIndex)
{
    int nAttackIndex;

    if (nAnimation == 10109 && !bInCombat)
    {
        for (nAttackIndex = m_nPreviousAttackIndex;
             nAttackIndex == m_nPreviousAttackIndex ||
             nAttackIndex == nPreviousIndex;
             nAttackIndex = rand() % 5)
        {
        }
    }
    else
    {
        nAttackIndex = rand() % 2;
    }
    m_nCurrentAttackIndex = nAttackIndex;
    m_nPreviousAttackIndex = nAttackIndex;
    return nAttackIndex;
}

// Dead code: not in the PC executable
BOOL CSWCCreature::IsRangedWeapon(unsigned char nWeaponWield)
{
    switch (nWeaponWield)
    {
    case CSWBaseItem::WEAPON_WIELD_5:
    case CSWBaseItem::WEAPON_WIELD_6:
    case CSWBaseItem::WEAPON_WIELD_THROWN:
    case 9:
        return TRUE;
    }
    return FALSE;
}
// PC 0x006606F0 GOG 0x00660500 Xbox 0x0003F9F0
void CSWCCreature::EquipToInventorySlot(unsigned long nSlot, CSWCItem* pItem, BOOL bSuppressDraw)
{
    CAurObject* pModel;
    OBJECT_ID oidItem;
    if (pItem != NULL)
    {
        pModel = pItem->GetModel(MODEL_SLOT_DEFAULT, TRUE);
        oidItem = pItem->GetId();
        pItem->SetEquippedBy(this);
    }
    else
    {
        pModel = NULL;
        oidItem = OBJECT_INVALID;
    }

    OBJECT_ID oidOldItem = GetEquippedItemID(nSlot);
    CSWCItem* pOldItem = g_pAppManager->m_pClientExoApp->GetItemByGameObjectID(oidOldItem);
    BOOL bUnloadOldItem = TRUE;
    BOOL bOldItemStillEquipped = FALSE;
    if (GetEquippedItemID(INVENTORY_SLOT_LEFTHAND) == oidOldItem ||
        GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND) == oidOldItem)
    {
        if (nSlot != INVENTORY_SLOT_RIGHTHAND && nSlot != INVENTORY_SLOT_LEFTHAND)
            bUnloadOldItem = FALSE;
    }

    if (nSlot == INVENTORY_SLOT_RIGHTHAND)
    {
        if (GetEquippedItemID(INVENTORY_SLOT_LEFTHAND) == oidOldItem ||
            m_aoidEquippedItems[15] == oidOldItem || m_aoidEquippedItems[16] == oidOldItem)
            bOldItemStillEquipped = TRUE;
    }
    else if (nSlot == INVENTORY_SLOT_LEFTHAND)
    {
        if (GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND) == oidOldItem ||
            m_aoidEquippedItems[15] == oidOldItem || m_aoidEquippedItems[16] == oidOldItem)
            bOldItemStillEquipped = TRUE;
    }
    else if (nSlot == INVENTORY_SLOT_RIGHTHAND2)
    {
        if (GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND) == oidOldItem ||
            GetEquippedItemID(INVENTORY_SLOT_LEFTHAND) == oidOldItem ||
            m_aoidEquippedItems[16] == oidOldItem)
            bOldItemStillEquipped = TRUE;
    }
    else if (nSlot == INVENTORY_SLOT_LEFTHAND2)
    {
        if (GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND) == oidOldItem ||
            GetEquippedItemID(INVENTORY_SLOT_LEFTHAND) == oidOldItem ||
            m_aoidEquippedItems[15] == oidOldItem)
            bOldItemStillEquipped = TRUE;
    }
    if (oidOldItem == CGameObjectArray::INVALIDOBJID)
        bOldItemStillEquipped = FALSE;

    if (nSlot != INVENTORY_SLOT_RIGHTHAND && nSlot != INVENTORY_SLOT_LEFTHAND &&
        nSlot != INVENTORY_SLOT_RIGHTHAND2 && nSlot != INVENTORY_SLOT_LEFTHAND2)
    {
        if (nSlot == INVENTORY_SLOT_ARMOUR)
        {
            if (pModel != NULL)
                pModel->AttachToScene(NULL);
            if (GetEquippedItemID(INVENTORY_SLOT_ARMOUR) != oidItem)
                SetItemUnEquippedByMe(GetEquippedItemID(INVENTORY_SLOT_ARMOUR));
            SetEquippedItemID(INVENTORY_SLOT_ARMOUR, oidItem);
        }
        else if (nSlot == INVENTORY_SLOT_HEAD)
        {
            if (GetEquippedItemID(INVENTORY_SLOT_HEAD) != oidItem)
                SetItemUnEquippedByMe(GetEquippedItemID(INVENTORY_SLOT_HEAD));
            SetEquippedItemID(INVENTORY_SLOT_HEAD, oidItem);
            if (pItem != NULL)
                pItem->m_oidVisibleOwner = m_nId;
        }
        else
        {
            if (GetEquippedItemID(nSlot) != oidItem)
                SetItemUnEquippedByMe(GetEquippedItemID(nSlot));
            SetEquippedItemID(nSlot, oidItem);
        }
    }
    else
    {
        if (GetEquippedItemID(nSlot) != oidItem)
        {
            if (nSlot == INVENTORY_SLOT_RIGHTHAND)
            {
                if ((GetEquippedItemID(INVENTORY_SLOT_LEFTHAND) == CGameObjectArray::INVALIDOBJID ||
                     GetEquippedItemID(INVENTORY_SLOT_LEFTHAND) != oidItem) &&
                    !bOldItemStillEquipped)
                    SetItemUnEquippedByMe(GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND));
            }
            else if (nSlot == INVENTORY_SLOT_LEFTHAND)
            {
                if ((GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND) == CGameObjectArray::INVALIDOBJID ||
                     GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND) != oidItem) &&
                    !bOldItemStillEquipped)
                    SetItemUnEquippedByMe(GetEquippedItemID(INVENTORY_SLOT_LEFTHAND));
            }
            else if (nSlot == INVENTORY_SLOT_RIGHTHAND2)
            {
                if ((m_aoidEquippedItems[16] == CGameObjectArray::INVALIDOBJID ||
                     m_aoidEquippedItems[16] != oidItem) &&
                    !bOldItemStillEquipped)
                    SetItemUnEquippedByMe(GetEquippedItemID(nSlot));
            }
            else if (nSlot == INVENTORY_SLOT_LEFTHAND2)
            {
                if ((m_aoidEquippedItems[15] == CGameObjectArray::INVALIDOBJID ||
                     m_aoidEquippedItems[15] != oidItem) &&
                    !bOldItemStillEquipped)
                    SetItemUnEquippedByMe(GetEquippedItemID(nSlot));
            }
        }
        SetEquippedItemID(nSlot, oidItem);
        if (nSlot == INVENTORY_SLOT_RIGHTHAND || nSlot == INVENTORY_SLOT_LEFTHAND)
        {
            UpdateWeaponClass();
            UpdateVisibleWeapons(nSlot, pItem, GetLastInstant(nSlot), bSuppressDraw);
            ResetAnimationState();
        }
    }

    if (pOldItem != NULL && pOldItem != pItem)
    {
        if (pOldItem->GetModel(MODEL_SLOT_DEFAULT, TRUE) != NULL && bUnloadOldItem)
            pOldItem->UnloadModel();
    }
    if (pItem != NULL)
        pItem->SetArea(NULL);
}
// PC 0x00664BC0 GOG 0x00664960 Xbox 0x00043E10
BOOL CSWCCreature::UpdateAttackData(unsigned short* pAnimation,
                                  CSWCCombatAttackData* pAttackData)
{
    CSWCObject* pGameObject = g_pAppManager->GetClientExoApp()->GetGameObject(
        pAttackData->m_oidAttackObject);
    if (pGameObject == NULL)
    {
        *pAnimation = ATTACK_ANIMATION_INVALID;
        pAttackData->m_nDamageAmount = ATTACK_ANIMATION_INVALID;
        return FALSE;
    }

    unsigned char nWieldClass = GetAnimationBase()->m_nWieldClass;
    CSWCObject* pTarget = pGameObject->AsSWCObject();
    int nAnimation;
    if (m_nAttackAnimationOverride != 0)
    {
        nAnimation = m_nAttackAnimationOverride;
        m_nAttackAnimationOverride = 0;
    }
    else
    {
        nAnimation = g_nCombatAnimation;
        if (g_nCombatAnimation == 0 || GetObjectId() != COMBAT_ANIMATION_OVERRIDE_OBJECT_ID)
        {
            if (pAttackData->m_nImpactVisual != 0)
            {
                nAnimation = UpdateRangedAttackData(
                    (unsigned short)pAttackData->m_nAttackFlags, nWieldClass);
            }
            else
            {
                BOOL bInCombat = InCreatureCombat(pTarget);
                nAnimation = UpdateMeleeAttackData(*pAnimation,
                    (unsigned short)pAttackData->m_nAttackFlags,
                    bInCombat, nWieldClass);
            }
        }
    }

    unsigned char nTargetWieldClass = pTarget->GetAnimationBase()->m_nWieldClass;
    if (pTarget != NULL && pTarget->AsSWCCreature() != NULL &&
        pTarget->AsSWCCreature()->IsCreature())
    {
        nTargetWieldClass = 0;
    }
    int nReaction = ResolveReactionAnimation(nAnimation,
        pAttackData->m_nDamageAmount, nTargetWieldClass);
    ResolveSpecialAttackVisuals((unsigned short)pAttackData->m_nAttackFlags,
        nWieldClass, pAttackData->m_nImpactVisual);
    *pAnimation = nAnimation;
    pAttackData->m_nDamageAmount = nReaction;
    return TRUE;
}
// PC 0x00660A50 GOG 0x00660860 Xbox 0x0003FD70
int CSWCCreature::UpdateMeleeAttackData(unsigned short nAnimation,
int nAttackType, BOOL bInCombat,
int nWieldClass)
{
    int nAttackAnimation = MELEE_ANIMATION_NONE;
    if (nAttackType != 0 && !IsCreature())
    {
        BOOL bCriticalStrike = nAttackType == CSWFeat::FEAT_MASTER_CRITICAL_STRIKE ||
            nAttackType == CSWFeat::FEAT_IMPROVED_CRITICAL_STRIKE ||
            nAttackType == CSWFeat::FEAT_CRITICAL_STRIKE;
        if (bCriticalStrike)
        {
#ifdef _XBOX
            int nVariant = g_pAppManager->GetClientExoApp()->GetSuperModelSet() - 1;
#else
            int nVariant = rand() % 3;
#endif
            switch (nWieldClass)
            {
            case CSWCAnimBase::WIELD_CLASS_1:
                nAttackAnimation = MELEE_ANIMATION_CRITICAL_WIELD_1;
                break;
            case CSWCAnimBase::WIELD_CLASS_2:
                nAttackAnimation = g_aMeleeCriticalWield2[nVariant];
                break;
            case CSWCAnimBase::WIELD_CLASS_3:
                nAttackAnimation = g_aMeleeCriticalWield3[nVariant];
                break;
            case CSWCAnimBase::WIELD_CLASS_DUAL_2:
                nAttackAnimation = g_aMeleeCriticalDual2[nVariant];
                break;
            case CSWCAnimBase::WIELD_CLASS_UNARMED:
                nAttackAnimation = g_aMeleeCriticalUnarmed[nVariant];
                break;
            }
        }
        else
        {
            BOOL bFlurry = nAttackType == CSWFeat::FEAT_WHIRLWIND_ATTACK ||
                nAttackType == CSWFeat::FEAT_IMPROVED_FLURRY ||
                nAttackType == CSWFeat::FEAT_FLURRY;
            if (bFlurry)
            {
#ifdef _XBOX
                int nVariant = g_pAppManager->GetClientExoApp()->GetSuperModelSet() - 1;
#else
                int nVariant = rand() % 3;
#endif
                switch (nWieldClass)
                {
                case CSWCAnimBase::WIELD_CLASS_1:
                    nAttackAnimation = MELEE_ANIMATION_FLURRY_WIELD_1;
                    break;
                case CSWCAnimBase::WIELD_CLASS_2:
                    nAttackAnimation = g_aMeleeFlurryWield2[nVariant];
                    break;
                case CSWCAnimBase::WIELD_CLASS_3:
                    nAttackAnimation = g_aMeleeFlurryWield3[nVariant];
                    break;
                case CSWCAnimBase::WIELD_CLASS_DUAL_2:
                    nAttackAnimation = g_aMeleeFlurryDual2[nVariant];
                    break;
                case CSWCAnimBase::WIELD_CLASS_UNARMED:
                    nAttackAnimation = g_aMeleeFlurryUnarmed[nVariant];
                    break;
                }
            }
            else
            {
                BOOL bPowerAttack = nAttackType == CSWFeat::FEAT_MASTER_POWER_ATTACK ||
                    nAttackType == CSWFeat::FEAT_IMPROVED_POWER_ATTACK ||
                    nAttackType == CSWFeat::FEAT_POWER_ATTACK;
                if (bPowerAttack)
                {
#ifdef _XBOX
                    int nVariant = g_pAppManager->GetClientExoApp()->GetSuperModelSet() - 1;
#else
                    int nVariant = rand() % 3;
#endif
                    switch (nWieldClass)
                    {
                    case CSWCAnimBase::WIELD_CLASS_1:
                        nAttackAnimation = MELEE_ANIMATION_POWER_WIELD_1;
                        break;
                    case CSWCAnimBase::WIELD_CLASS_2:
                        nAttackAnimation = g_aMeleePowerWield2[nVariant];
                        break;
                    case CSWCAnimBase::WIELD_CLASS_3:
                        nAttackAnimation = g_aMeleePowerWield3[nVariant];
                        break;
                    case CSWCAnimBase::WIELD_CLASS_DUAL_2:
                        nAttackAnimation = g_aMeleePowerDual2[nVariant];
                        break;
                    case CSWCAnimBase::WIELD_CLASS_UNARMED:
                        nAttackAnimation = g_aMeleePowerUnarmed[nVariant];
                        break;
                    }
                }
                else
                {
                    BOOL bShieldBreaker = nAttackType == -1 || nAttackType == CSWFeat::FEAT_SHIELD_BREAKER;
                    if (bShieldBreaker)
                    {
                        nAttackAnimation = MELEE_ANIMATION_SHIELD_BREAKER;
                    }
                    else if (nAttackType == CSWFeat::FEAT_FORCE_JUMP_MASTERY ||
                        nAttackType == CSWFeat::FEAT_FORCE_JUMP_ADVANCED ||
                        nAttackType == CSWFeat::FEAT_FORCE_JUMP)
                    {
                        switch (nWieldClass)
                        {
                        case CSWCAnimBase::WIELD_CLASS_2:
                            nAttackAnimation = MELEE_ANIMATION_JUMP_WIELD_2;
                            break;
                        case CSWCAnimBase::WIELD_CLASS_3:
                            nAttackAnimation = MELEE_ANIMATION_JUMP_WIELD_3;
                            break;
                        case CSWCAnimBase::WIELD_CLASS_DUAL_2:
                            nAttackAnimation = MELEE_ANIMATION_JUMP_DUAL_2;
                            break;
                        }
                    }
                }
            }
        }
    }
    else
    {
        if (nAnimation == CREATURE_ANIMATION_MELEE_SEQUENCE)
        {
            int nAttackIndex = m_nCurrentAttackIndex;
            if (bInCombat)
            {
                if (IsCreature())
                {
                    if (GetAnimationBase()->AnimationExists(
                            MELEE_ANIMATION_CREATURE_COMBAT))
                        nAttackAnimation = MELEE_ANIMATION_CREATURE_COMBAT + nAttackIndex;
                    else
                        nAttackAnimation = MELEE_ANIMATION_CREATURE + nAttackIndex;
                }
                else
                {
                    switch (nWieldClass)
                    {
                    case CSWCAnimBase::WIELD_CLASS_1:
                        nAttackAnimation = MELEE_ANIMATION_COMBAT_WIELD_1 + nAttackIndex;
                        break;
                    case CSWCAnimBase::WIELD_CLASS_2:
                        nAttackAnimation = MELEE_ANIMATION_COMBAT_WIELD_2 + nAttackIndex;
                        break;
                    case CSWCAnimBase::WIELD_CLASS_3:
                        nAttackAnimation = MELEE_ANIMATION_COMBAT_WIELD_3 + nAttackIndex;
                        break;
                    case CSWCAnimBase::WIELD_CLASS_DUAL_2:
                        nAttackAnimation = MELEE_ANIMATION_COMBAT_DUAL_2 + nAttackIndex;
                        break;
                    case CSWCAnimBase::WIELD_CLASS_UNARMED:
                        if (GetServerCreature()->GetStats()->HasFeat(CSWFeat::FEAT_COMPLEX_UNARMED_ANIMS))
                            nAttackAnimation = MELEE_ANIMATION_COMBAT_COMPLEX_UNARMED + nAttackIndex;
                        else
                            nAttackAnimation = MELEE_ANIMATION_COMBAT_UNARMED + nAttackIndex;
                        break;
                    }
                }
            }
            else
            {
                switch (nWieldClass)
                {
                case CSWCAnimBase::WIELD_CLASS_2:
                    nAttackAnimation = MELEE_ANIMATION_NONCOMBAT_WIELD_2 + nAttackIndex;
                    break;
                case CSWCAnimBase::WIELD_CLASS_3:
                    nAttackAnimation = MELEE_ANIMATION_NONCOMBAT_WIELD_3 + nAttackIndex;
                    break;
                case CSWCAnimBase::WIELD_CLASS_DUAL_2:
                    nAttackAnimation = MELEE_ANIMATION_NONCOMBAT_DUAL_2 + nAttackIndex;
                    break;
                case CSWCAnimBase::WIELD_CLASS_1:
                    nAttackAnimation = MELEE_ANIMATION_NONCOMBAT_WIELD_1 + nAttackIndex % 2;
                    break;
                case CSWCAnimBase::WIELD_CLASS_UNARMED:
                    if (GetServerCreature()->GetStats()->HasFeat(CSWFeat::FEAT_COMPLEX_UNARMED_ANIMS))
                    {
                        int nCount = 2;
                        if (m_pStats->GetLevel() >= 10)
                            nCount = 5;
                        else if (m_pStats->GetLevel() >= 7)
                            nCount = 4;
                        else if (m_pStats->GetLevel() >= 4)
                            nCount = 3;
                        nAttackAnimation =
                            MELEE_ANIMATION_NONCOMBAT_COMPLEX_UNARMED + nAttackIndex % nCount;
                    }
                    else
                        nAttackAnimation = MELEE_ANIMATION_NONCOMBAT_UNARMED + nAttackIndex % 2;
                    break;
                }
            }
        }
        else
        {
            int nAttackIndex = m_nCurrentAttackIndex;
            if (IsCreature())
            {
                nAttackAnimation = MELEE_ANIMATION_CREATURE + nAttackIndex;
            }
            else
            {
                int nVariant = rand() % 5;
                switch (nWieldClass)
                {
                case CSWCAnimBase::WIELD_CLASS_1:
                    nAttackAnimation = MELEE_ANIMATION_NORMAL_WIELD_1 + nAttackIndex;
                    break;
                case CSWCAnimBase::WIELD_CLASS_2:
                    nAttackAnimation = g_aMeleeNormalWield2[nVariant];
                    break;
                case CSWCAnimBase::WIELD_CLASS_3:
                    nAttackAnimation = g_aMeleeNormalWield3[nVariant];
                    break;
                case CSWCAnimBase::WIELD_CLASS_DUAL_2:
                    nAttackAnimation = g_aMeleeNormalDual2[nVariant];
                    break;
                case CSWCAnimBase::WIELD_CLASS_UNARMED:
                    if (GetServerCreature()->GetStats()->HasFeat(CSWFeat::FEAT_COMPLEX_UNARMED_ANIMS))
                        nAttackAnimation = g_aMeleeNormalUnarmed[nVariant];
                    else
                        nAttackAnimation = MELEE_ANIMATION_NORMAL_UNARMED + nAttackIndex;
                    break;
                }
            }
        }
    }
    return nAttackAnimation;
}
// PC 0x00660FC0 GOG 0x00660DD0 Xbox 0x000402E0
int CSWCCreature::UpdateRangedAttackData(int nAttackType, int nWieldClass)
{
    int nAnimation = RANGED_ANIMATION_NONE;
    BOOL bHumanoid = IsCreature() == FALSE;
    BOOL bPowerBlast = nAttackType == CSWFeat::FEAT_MASTER_POWER_BLAST ||
        nAttackType == CSWFeat::FEAT_IMPROVED_POWER_BLAST ||
        nAttackType == CSWFeat::FEAT_POWER_BLAST;
    if (bPowerBlast && bHumanoid)
    {
        switch (nWieldClass)
        {
        case CSWCAnimBase::WIELD_CLASS_4:
            nAnimation = RANGED_ANIMATION_POWER_BLAST_WIELD_4;
            break;
        case CSWCAnimBase::WIELD_CLASS_DUAL_4:
            nAnimation = RANGED_ANIMATION_POWER_BLAST_DUAL_4;
            break;
        case CSWCAnimBase::WIELD_CLASS_5:
            nAnimation = RANGED_ANIMATION_POWER_BLAST_WIELD_5;
            break;
        case CSWCAnimBase::WIELD_CLASS_6:
            nAnimation = RANGED_ANIMATION_POWER_BLAST_WIELD_6;
            break;
        }
    }
    else if (bPowerBlast)
    {
        nAnimation = RANGED_ANIMATION_POWER_BLAST_CREATURE;
    }
    else
    {
        BOOL bRapidShot = nAttackType == CSWFeat::FEAT_MULTI_SHOT ||
            nAttackType == CSWFeat::FEAT_IMPROVED_RAPID_SHOT ||
            nAttackType == CSWFeat::FEAT_RAPID_SHOT;
        if (bRapidShot && bHumanoid)
        {
            switch (nWieldClass)
            {
            case CSWCAnimBase::WIELD_CLASS_4:
                nAnimation = RANGED_ANIMATION_RAPID_SHOT_WIELD_4;
                break;
            case CSWCAnimBase::WIELD_CLASS_DUAL_4:
                nAnimation = RANGED_ANIMATION_RAPID_SHOT_DUAL_4;
                break;
            case CSWCAnimBase::WIELD_CLASS_5:
                nAnimation = RANGED_ANIMATION_RAPID_SHOT_WIELD_5;
                break;
            case CSWCAnimBase::WIELD_CLASS_6:
                nAnimation = RANGED_ANIMATION_RAPID_SHOT_WIELD_6;
                break;
            }
        }
        else if (bRapidShot)
        {
            nAnimation = RANGED_ANIMATION_RAPID_SHOT_CREATURE;
        }
        else
        {
            BOOL bSniperShot = nAttackType == CSWFeat::FEAT_MASTER_SNIPER_SHOT ||
                nAttackType == CSWFeat::FEAT_IMPROVED_SNIPER_SHOT ||
                nAttackType == CSWFeat::FEAT_SNIPER_SHOT;
            if (bSniperShot && bHumanoid)
            {
                switch (nWieldClass)
                {
                case CSWCAnimBase::WIELD_CLASS_4:
                    nAnimation = RANGED_ANIMATION_SNIPER_SHOT_WIELD_4;
                    break;
                case CSWCAnimBase::WIELD_CLASS_DUAL_4:
                    nAnimation = RANGED_ANIMATION_SNIPER_SHOT_DUAL_4;
                    break;
                case CSWCAnimBase::WIELD_CLASS_5:
                    nAnimation = RANGED_ANIMATION_SNIPER_SHOT_WIELD_5;
                    break;
                case CSWCAnimBase::WIELD_CLASS_6:
                    nAnimation = RANGED_ANIMATION_SNIPER_SHOT_WIELD_6;
                    break;
                }
            }
            else if (bSniperShot)
            {
                nAnimation = RANGED_ANIMATION_SNIPER_SHOT_CREATURE;
            }
            else
            {
                if (bHumanoid)
                {
                    switch (nWieldClass)
                    {
                    case CSWCAnimBase::WIELD_CLASS_4:
                        nAnimation = RANGED_ANIMATION_NORMAL_WIELD_4;
                        break;
                    case CSWCAnimBase::WIELD_CLASS_DUAL_4:
                        nAnimation = RANGED_ANIMATION_NORMAL_DUAL_4;
                        break;
                    case CSWCAnimBase::WIELD_CLASS_5:
                        nAnimation = RANGED_ANIMATION_NORMAL_WIELD_5;
                        break;
                    case CSWCAnimBase::WIELD_CLASS_6:
                        nAnimation = RANGED_ANIMATION_NORMAL_WIELD_6;
                        break;
                    }
                }
                else
                {
                    nAnimation = RANGED_ANIMATION_NORMAL_CREATURE;
                }
            }
        }
    }
    return nAnimation;
}
// PC 0x006611A0 GOG 0x00660FB0 Xbox 0x000404C0
unsigned short CSWCCreature::ResolveReactionAnimation(unsigned short nAnimation,
                                                      unsigned short nReaction,
                                                      int nWieldClass)
{
    if (nWieldClass == CSWCAnimBase::WIELD_CLASS_UNARMED &&
        GetServerCreature()->GetStats()->HasFeat(CSWFeat::FEAT_COMPLEX_UNARMED_ANIMS))
    {
        nWieldClass = CSWCAnimBase::WIELD_CLASS_UNARMED_207;
    }
    CExoString sAnimation(nAnimation);
    CExoString sColumn(nWieldClass);
    int nResolvedAnimation = 0;
    BOOL bResolveAnimation = TRUE;

    switch (nReaction)
    {
    case CREATURE_ANIMATION_COMBAT_READY:
        bResolveAnimation = FALSE;
        break;
    case CREATURE_ANIMATION_PARRY:
        sColumn = CExoString("Parry") + sColumn;
        break;
    case CREATURE_ANIMATION_DODGE:
        sColumn = CExoString("Dodge") + sColumn;
        break;
    case CREATURE_ANIMATION_DAMAGE:
        sColumn = CExoString("Damage") + sColumn;
        break;
    }

    if (bResolveAnimation)
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pCombatAnimations = p2DArrays->m_pCombatAnimations;
        pCombatAnimations->GetINTEntry(sAnimation, sColumn,
                                       &nResolvedAnimation);
    }
    else
    {
        nResolvedAnimation = CREATURE_ANIMATION_COMBAT_READY;
    }
    return (unsigned short)nResolvedAnimation;
}
// PC 0x006595A0 GOG 0x00659450 Xbox 0x00038E50
BOOL CSWCCreature::IsCreature()
{
    BOOL bCreature = FALSE;
    CExoString sModelType;
    CExoString sColumn("MODELTYPE");
    CSWCCreatureAppearance* pAppearance = m_pAppearance;
    unsigned short nAppearance = pAppearance->m_nAppearance;
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    C2DA* pTable = p2DArrays->m_pAppearance;
    pTable->GetCExoStringEntry(nAppearance, sColumn, &sModelType);

    char cModelType = sModelType[0];
    if (cModelType == CTwoDimArrays::APPEARANCE_MODELTYPE_S ||
        cModelType == CTwoDimArrays::APPEARANCE_MODELTYPE_L ||
        cModelType == CTwoDimArrays::APPEARANCE_MODELTYPE_LOWER_S ||
        cModelType == CTwoDimArrays::APPEARANCE_MODELTYPE_LOWER_L)
    {
        bCreature = TRUE;
    }
    return bCreature;
}
// PC 0x00659660 GOG 0x00659510 Xbox 0x00038EE0
BOOL CSWCCreature::InCreatureCombat(CSWCObject* pTarget)
{
    BOOL bInCombat = FALSE;
    if (pTarget != NULL)
    {
        if (IsCreature() ||
            (pTarget->AsSWCCreature() != NULL &&
             pTarget->AsSWCCreature()->IsCreature()))
            bInCombat = TRUE;
    }
    return bInCombat;
}
// PC 0x006613C0 GOG 0x006611D0 Xbox 0x00040670
void CSWCCreature::ResolveSpecialAttackVisuals(int nAttackType, int nWieldClass,
                                             BOOL bRanged)
{
    int nVisualEffect = 0;
    switch (nAttackType)
    {
    case CSWFeat::FEAT_IMPROVED_POWER_ATTACK:
        nVisualEffect = ResolveSpecialAttackVisualsMelee(nWieldClass,
            VFX_COM_POWER_ATTACK_IMPROVED_SABER,
            VFX_COM_POWER_ATTACK_IMPROVED_STAFF,
            VFX_COM_POWER_ATTACK_IMPROVED_SABER);
        break;
    case CSWFeat::FEAT_MASTER_POWER_ATTACK:
        nVisualEffect = ResolveSpecialAttackVisualsMelee(nWieldClass,
            VFX_COM_POWER_ATTACK_MASTERY_SABER,
            VFX_COM_POWER_ATTACK_MASTERY_STAFF,
            VFX_COM_POWER_ATTACK_MASTERY_SABER);
        break;
    case CSWFeat::FEAT_IMPROVED_CRITICAL_STRIKE:
        nVisualEffect = ResolveSpecialAttackVisualsMelee(nWieldClass,
            VFX_COM_CRITICAL_STRIKE_IMPROVED_SABER,
            VFX_COM_CRITICAL_STRIKE_IMPROVED_STAFF,
            VFX_COM_CRITICAL_STRIKE_IMPROVED_SABER);
        break;
    case CSWFeat::FEAT_MASTER_CRITICAL_STRIKE:
        nVisualEffect = ResolveSpecialAttackVisualsMelee(nWieldClass,
            VFX_COM_CRITICAL_STRIKE_MASTERY_SABER,
            VFX_COM_CRITICAL_STRIKE_MASTERY_STAFF,
            VFX_COM_CRITICAL_STRIKE_MASTERY_SABER);
        break;
    case CSWFeat::FEAT_IMPROVED_FLURRY:
        nVisualEffect = ResolveSpecialAttackVisualsMelee(nWieldClass,
            VFX_COM_FLURRY_IMPROVED_SABER,
            VFX_COM_FLURRY_IMPROVED_STAFF,
            VFX_COM_FLURRY_IMPROVED_SABER);
        break;
    case CSWFeat::FEAT_WHIRLWIND_ATTACK:
        nVisualEffect = ResolveSpecialAttackVisualsMelee(nWieldClass,
            VFX_COM_WHIRLWIND_STRIKE_SABER,
            VFX_COM_WHIRLWIND_STRIKE_STAFF,
            VFX_COM_WHIRLWIND_STRIKE_SABER);
        break;
    case CSWFeat::FEAT_SNIPER_SHOT:
        nVisualEffect = VFX_COM_SNIPER_SHOT;
        break;
    case CSWFeat::FEAT_IMPROVED_SNIPER_SHOT:
        nVisualEffect = VFX_COM_SNIPER_SHOT_IMPROVED;
        break;
    case CSWFeat::FEAT_MASTER_SNIPER_SHOT:
        nVisualEffect = VFX_COM_SNIPER_SHOT_MASTERY;
        break;
    case CSWFeat::FEAT_IMPROVED_RAPID_SHOT:
        nVisualEffect = VFX_COM_RAPID_SHOT_IMPROVED;
        break;
    case CSWFeat::FEAT_MULTI_SHOT:
        nVisualEffect = VFX_COM_MULTI_SHOT;
        break;
    case CSWFeat::FEAT_IMPROVED_POWER_BLAST:
        nVisualEffect = VFX_COM_POWER_BLAST_IMPROVED;
        break;
    case CSWFeat::FEAT_MASTER_POWER_BLAST:
        nVisualEffect = VFX_COM_POWER_BLAST_MASTERY;
        break;
    }

    if (nVisualEffect != 0)
    {
        CExoString sVisualEffect(nVisualEffect);
        CExoString sImpImpactNode;
        g_pRules->Get2DArrays()->GetVisualEffect()->GetCExoStringEntry(
            sVisualEffect, "Imp_Impact_Node", &sImpImpactNode);
        if (!sImpImpactNode.IsEmpty())
        {
            CExoString sHook;
            if (bRanged)
                sHook = "bullethook";
            else
                sHook = "root";

            CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND));
            if (pItem != NULL)
                pItem->SpawnVisualEffect(sImpImpactNode, sHook);

            if (nWieldClass == CSWCAnimBase::WIELD_CLASS_DUAL_2 ||
                nWieldClass == CSWCAnimBase::WIELD_CLASS_DUAL_4)
            {
                pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                    GetEquippedItemID(INVENTORY_SLOT_LEFTHAND));
                if (pItem != NULL)
                    pItem->SpawnVisualEffect(sImpImpactNode, sHook);
            }
        }
    }
}
// PC 0x006596B0 GOG 0x00659560 Xbox 0x00038F30
int CSWCCreature::ResolveSpecialAttackVisualsMelee(int nAttackType,
                                               int nType2Animation,
                                               int nType3Animation,
                                               int nType4Animation)
{
    int nAnimation = 0;

    switch (nAttackType)
    {
    case 2:
        nAnimation = nType2Animation;
        break;

    case 3:
        nAnimation = nType3Animation;
        break;

    case 4:
        nAnimation = nType4Animation;
        break;
    }
    return nAnimation;
}
// PC 0x006596E0 GOG 0x00659590 Xbox 0x00038F60
void CSWCCreature::SetNewLoopingCreatureSound(const CExoString& sSound)
{
    m_pLoopingSound = new CExoSoundSource(sSound);

    if (g_pAppManager->GetClientExoApp()->GetPlayerCreature() == this)
    {
        m_pLoopingSound->SetPriorityGroup(6);
    }
    else
    {
        m_pLoopingSound->SetPriorityGroup(7);
    }

    m_pLoopingSound->SetLooping(TRUE);
}
// PC 0x00659790 GOG 0x00659640 Xbox 0x00038FE0
void CSWCCreature::DeleteLoopingCreatureSound()
{
    m_pLoopingSound->Stop();
    if (m_pLoopingSound != NULL)
    {
        delete m_pLoopingSound;
    }
    m_pLoopingSound = NULL;
}
// PC 0x006597C0 GOG 0x00659670 Xbox 0x00039010
int CSWCCreature::GetArmourClass()
{
    if (m_pAppearance != NULL)
        return m_pAppearance->GetArmourClass();
    return 0;
}
// PC 0x006597E0 GOG 0x00659690 Xbox 0x00039030
void CSWCCreature::SetPortrait(const CResRef& cPortrait)
{
    if (GetPortrait(FALSE) != cPortrait)
    {
        m_pStats->m_cPortrait.CResRef::operator=(cPortrait);
        SetPopUpBubblePortrait(GetPortrait(TRUE));
    }
}
// PC 0x00659840 GOG 0x006596F0 Xbox 0x00039090
void CSWCCreature::SetPortraitId(unsigned short nPortraitId)
{
    if (m_pStats != NULL)
    {
        m_pStats->SetPortraitId(nPortraitId);
        SetPopUpBubblePortrait(GetPortrait(TRUE));
    }
}
// PC 0x00659880 GOG 0x00659730 Xbox 0x000390D0
void CSWCCreature::SetName(const CExoString& sFirstName,
                          const CExoString& sLastName)
{
    CExoString sBubbleText;
    m_pStats->SetName(sFirstName, sLastName);
    sBubbleText = "[";
    sBubbleText = sBubbleText + GetStats()->m_sFirstName + "]";
    SetPopUpBubbleDefaultText(sBubbleText);
    SetPopUpBubbleDefaultCreatureID(GetObjectId());
}
// PC 0x00659990 GOG 0x00659840 Xbox 0x000391A0
BOOL CSWCCreature::SpawnHitVisuals(unsigned char nMode,
                                 CSWCCombatAttackData* pAttackData,
                                 const Vector& vDirection,
                                 const CExoString& sHook)
{
    CExoString sImpactHook(sHook);
    switch (nMode)
    {
    case HIT_VISUAL_IMPACT:
    {
        CExoString sVisualEffect;
        if (pAttackData->m_nImpactVisual != 0)
            sVisualEffect = VFX_COM_BLASTER_IMPACT;
        else if (pAttackData->m_nImpactY == CSWSCombatRound::WEAPON_ATTACK_UNARMED)
            sVisualEffect = VFX_COM_SPARKS_LARGE;
        else
            sVisualEffect = VFX_COM_SPARKS_LIGHTSABER;

        CExoString sImpImpactNode;
        g_pRules->Get2DArrays()->GetVisualEffect()->GetCExoStringEntry(
            sVisualEffect, "imp_impact_node", &sImpImpactNode);

        int nVisual;
        for (nVisual = 0; nVisual < 12; nVisual++)
        {
            CAurObject* pVisual = m_apOwnedObjects[nVisual];
            if (pVisual != NULL)
            {
                float fTime = 0.0f;
                pVisual->GetAnimation("impact", &fTime, NULL);
                if (fTime != ANIMATION_TIME_UNAVAILABLE)
                    continue;
                delete pVisual;
                m_apOwnedObjects[nVisual] = NULL;
            }

            pVisual = NewCAurObject(
                sImpImpactNode.CStr(), "blood", NULL, NULL);
            if (pVisual == NULL)
                return FALSE;

            if (sImpactHook == "")
                sImpactHook = "impact";
            pVisual->AttachToObject(GetModel(MODEL_SLOT_DEFAULT, TRUE),
                sImpactHook.CStr(), Gob::ATTACH_NO_ORIENTATION);

            Vector vNormal;
            vNormal = normalize(vDirection);
            float fAngle = (float)acos(min(1.0f, vNormal * m_vOrientation));

            CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
            CSWCItem* pWeapon = pApp->GetItemByGameObjectID(
                GetAttackingWeapon((unsigned char)pAttackData->m_nImpactY));
            if (pWeapon != NULL)
                g_pRules->m_pBaseItemArray->GetBaseItem(pWeapon->GetBaseItemType());

            if (cross(vDirection, normalize(m_vOrientation)).m_fZ >= 0.0f)
                pVisual->SetOrientation(Quaternion(Vector(0.0f, 0.0f, 1.0f), -fAngle) *
                    Quaternion(Vector(1.0f, 0.0f, 0.0f), 1.0f));
            else
                pVisual->SetOrientation(Quaternion(Vector(0.0f, 0.0f, 1.0f), fAngle) *
                    Quaternion(Vector(1.0f, 0.0f, 0.0f), 1.0f));

            pVisual->PlayAnimation("impact", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f);
            m_apOwnedObjects[nVisual] = pVisual;
            return TRUE;
        }
        return TRUE;
    }
    default:
        return FALSE;
    }
}
// PC 0x00659FB0 GOG 0x00659E60 Xbox 0x000397F0
int CSWCCreature::PlaySwingSound(const CExoString& sSound,
                               CSWCCombatAttackData* pAttackData,
                               int nSoundCount)
{
    int nMaterial = 0;
    CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
        GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND));
    if (pItem != NULL && pItem->GetBaseItem() != NULL)
        nMaterial = pItem->GetBaseItem()->m_nWeaponMatType;

    pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
        GetEquippedItemID(INVENTORY_SLOT_LEFTHAND));
    if (pItem != NULL && pItem->GetBaseItem() != NULL)
    {
        CSWSItem* pServerItem = pItem->GetServerItem();
        if (pServerItem != NULL && pServerItem->IsLightsaber() == TRUE)
            nMaterial = pItem->GetBaseItem()->m_nWeaponMatType;
    }

    int nSound = rand() % nSoundCount;
    CExoString sResRef;
    CExoString sColumn(nSound);
    sColumn = sSound + sColumn;
    {
        CTwoDimArrays* pArrays = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(pArrays->m_pWeaponSounds);
        C2DA* pTable = pArrays->m_pWeaponSounds;
        pTable->GetCExoStringEntry(nMaterial, sColumn, &sResRef);
    }
    float fPitchOffset = 0.0f;
    {
        CTwoDimArrays* pArrays = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(pArrays->m_pWeaponSounds);
        C2DA* pTable = pArrays->m_pWeaponSounds;
        pTable->GetFLOATEntry(nMaterial, CTwoDimArrays::COL2DA_WEAPONSOUNDS_PITCHOFFSET, &fPitchOffset);
    }
    return g_pExoSound->Play3DOneShotSound(
        sResRef, m_vPosition, 1.5f, CExoSound::PRIORITY_GROUP_WEAPON_SWING,
        0, 0, 0.0f, fPitchOffset);
}
// PC 0x0065A180 GOG 0x0065A030 Xbox 0x00039990
BOOL CSWCCreature::ShowLightSaberContactVisual(CSWCCombatAttackData* pAttackData)
{
    Vector vPosition;
    Quaternion qOrientation;
    if (!GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE)->GetPartPosition("LightSaberHook", &vPosition,
                                          &qOrientation))
    {
        return FALSE;
    }
    m_pArea->ApplyFireAndForgetVisualEffect(VFX_COM_SPARKS_PARRY_METAL,
                                            vPosition);
    return TRUE;
}
// PC 0x0065A230 GOG 0x0065A0E0 Xbox 0x00039A30
void CSWCCreature::DoFootstepAudio(unsigned char nFootstep)
{
    if (nFootstep == 0)
    {
        OBJECT_ID oidCreature = m_nId;

        if (g_pAppManager->m_pClientExoApp->GetPlayerCreatureId() ==
            oidCreature)
        {
            int nRandom = rand();

            if (nRandom % 100 < 5)
            {
                CExoString sSound;

                sSound = "as_cv_florcreak";
                sSound = sSound + CExoString(rand() % 3 + 1);

                CResRef cResRef(sSound);
                g_pExoSound->Play3DOneShotSound(cResRef, m_vPosition, 0.0f, 19,
                                                0, 0, 0.0f, 0.0f);
            }
        }
    }
}
// PC 0x0065A370 GOG 0x0065A220 Xbox 0x00039B20
void CSWCCreature::StripEquippedItems()
{
    for (unsigned char nSlot = 0; nSlot < CSWInventory::TOTAL_SLOT_COUNT; nSlot++)
    {
        SetItemUnEquippedByMe(GetEquippedItemID(nSlot));
    }

    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->Wield(CGameObjectArray::INVALIDOBJID, "",
            CSWCAnimBase::WIELD_HAND_LEFT, 1.0f);
        m_pAnimBase->Wield(CGameObjectArray::INVALIDOBJID, "",
            CSWCAnimBase::WIELD_HAND_RIGHT, 1.0f);
    }
}
// PC 0x0065A480 GOG 0x0065A330 Xbox 0x00039C00
void GetPersonalRadius(CAurObject* pObject, char* sProperty, void* pData)
{
    float fRadius = 0.0f;
    CSWCCreature* pCreature = static_cast<CSWCCreature*>(
        pObject->GetExternalData());

    if (pCreature != NULL)
    {
        g_pRules->m_p2DArrays->m_pAppearance->GetFLOATEntry(
            pCreature->m_pAppearance->m_nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_PERSPACE, &fRadius);
        *static_cast<float*>(pData) = fRadius;
    }
}
// PC 0x0065A4D0 GOG 0x0065A380 Xbox 0x00039C50
void GetCreatureRadius(CAurObject* pObject, char* sProperty, void* pData)
{
    float fRadius = 0.0f;
    CSWCCreature* pCreature = static_cast<CSWCCreature*>(
        pObject->GetExternalData());
    if (pCreature != NULL)
    {
        g_pRules->m_p2DArrays->m_pAppearance->GetFLOATEntry(
            pCreature->m_pAppearance->m_nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_CREPERSPACE, &fRadius);
        *static_cast<float*>(pData) = fRadius;
    }

}
// PC 0x0065A520 GOG 0x0065A3D0 Xbox 0x00039CA0
void GetPath(CAurObject* pObject, char* sProperty, void* pData)
{
    CAurPathInfo* pPathInfo = static_cast<CAurPathInfo*>(pData);
    pPathInfo->m_nCoordinates = 0;
    pPathInfo->m_pfCoordinates = NULL;
}
// PC 0x0065A530 GOG 0x0065A3E0 Xbox 0x00039CB0
CSWCAnimBase* CSWCCreature::SetSpecialWalkAnimation(unsigned char nSpecialWalkAnimation)
{
    CSWCAnimBase* result;
    result = (this)->GetAnimationBase();
    result->m_nSpecialWalkAnimation = nSpecialWalkAnimation;
    return result;
}
// PC 0x0065A550 GOG 0x0065A400 Xbox 0x00039CD0
CSWCAnimBase* CSWCCreature::SetRunLooksAwful(BOOL bRunLooksAwful)
{
    CSWCAnimBase* result;
    result = (this)->GetAnimationBase();
    result->m_bRunLooksAwful = bRunLooksAwful;
    return result;
}
// PC 0x0065A570 GOG 0x0065A420 Xbox 0x00039CF0
void CSWCCreature::HideEquippedHeadItem()
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->HideHeadItem();
        m_bEquippedHeadItemHidden = TRUE;
    }
}
// PC 0x0065A590 GOG 0x0065A440 Xbox 0x00039D10
void CSWCCreature::ShowEquippedHeadItem()
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->ShowHeadItem();
        m_bEquippedHeadItemHidden = FALSE;
    }
}

// Dead code: not in the PC executable
void CSWCCreature::HideEquippedItemsForCasting(const CResRef& cResRight, const CResRef& cResLeft)
{
}

// PC 0x0065A5B0 GOG 0x0065A460 Xbox 0x00039D30
float CSWCCreature::GetHeadTurnHorizontal()
{
    float fHeadArc;
    unsigned short nAppearance = m_pAppearance->m_nAppearance;
    C2DA* pTable = g_pRules->m_p2DArrays->m_pAppearance;
    if (!pTable->GetFLOATEntry(
            nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_HEAD_ARC_H, &fHeadArc))
    {
        return 40.0f;
    }
    return fHeadArc;
}
// PC 0x006616B0 GOG 0x006614C0 Xbox 0x00040900
void CSWCCreature::ClearVisibilityList()
{
    for (int i = m_lstVisibilityList.num - 1; i >= 0; i--)
    {
        CSWVisibilityNode* pEntry = m_lstVisibilityList[i];

        m_lstVisibilityList.DelIndex(i);
        if (pEntry != NULL)
        {
            delete pEntry;
        }
    }
}
// PC 0x00661710 GOG 0x00661520 Xbox 0x00040960
void CSWCCreature::HideEquippedItems(const CResRef& cResRight,
                                     const CResRef& cResLeft)
{
    if (m_pAnimBase != NULL)
    {
        ComputeWeaponOverlays(FALSE, FALSE);
        m_pAnimBase->HideWieldedItems(cResRight, cResLeft);
        m_bEquippedItemsHidden = TRUE;
    }
}
// PC 0x00661750 GOG 0x00661560 Xbox 0x000409A0
void CSWCCreature::ShowEquippedItems()
{
    if (m_pAnimBase != NULL)
    {
        ComputeWeaponOverlays(TRUE, TRUE);
        m_pAnimBase->ShowWieldedItems();
        m_bEquippedItemsHidden = FALSE;

        if (m_oidThrownLightsaber != CGameObjectArray::INVALIDOBJID)
        {
            CSWCProjectile* pProjectile =
                g_pAppManager->m_pClientExoApp->GetProjectileByGameObjectID(
                    m_oidThrownLightsaber);
            if (pProjectile != NULL)
            {
                pProjectile->AttachToScene(NULL);
            }
            m_oidThrownLightsaber = CGameObjectArray::INVALIDOBJID;
        }
    }
}
// PC 0x00665ED0 GOG 0x00665C70 Xbox 0x00044D40
void CSWCCreature::SetCombatState(BOOL bState)
{
    if (NWCCREATURE_DEBUG)
    {
        EXOLOG("CSWCCreature::SetCombatState() can see %d\n", CanSee(NULL));
    }
    int nPreviousState = m_nCombatState;
    m_nCombatState = bState;
    if (bState)
        GetAnimationBase();

    if (nPreviousState != bState)
    {
        CSWSCreature* pServerCreature = GetServerCreature();
        if (pServerCreature != NULL)
        {
            if (!pServerCreature->GetDead())
            {
                if (!pServerCreature->GetDeadTemp())
                {
                    OBJECT_ID oidRightItem = GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND);
                    if (oidRightItem != OBJECT_INVALID)
                    {
                        CSWCObject* pRightItem = g_pAppManager->GetClientExoApp()->GetGameObject(oidRightItem);
                        if (pRightItem != NULL && pRightItem->AsSWCItem() != NULL)
                            pRightItem->AsSWCItem()->PowerItem(bState, FALSE, TRUE, FALSE);
                    }
                    OBJECT_ID oidLeftItem = GetEquippedItemID(INVENTORY_SLOT_LEFTHAND);
                    if (oidLeftItem != OBJECT_INVALID)
                    {
                        CSWCObject* pLeftItem = g_pAppManager->GetClientExoApp()->GetGameObject(oidLeftItem);
                        if (pLeftItem != NULL)
                        {
                            if (pLeftItem->AsSWCItem() != NULL)
                                pLeftItem->AsSWCItem()->PowerItem(bState, FALSE, TRUE, FALSE);
                        }
                    }
                }
            }
        }
    }
    if (bState)
    {
        LookAt(OBJECT_INVALID, 0.0f);
        m_bCombatReady = TRUE;
    }
    else
        m_bCombatReady = FALSE;
}

// Dead code: not in the PC executable
void CSWCCreature::SetDisableLookAt(BOOL bDisable)
{
    if (bDisable)
    {
        LookAt(OBJECT_INVALID, 0.0f);
        m_bCombatReady = TRUE;
    }
    else
        m_bCombatReady = FALSE;
}
// PC 0x00666020 GOG 0x00665DC0 Xbox 0x00044E90
void CSWCCreature::AddFireForgetAnimation(unsigned short nAnimation, void* pData)
{
    float fAnimationLength;
    float fSpeed;
    unsigned long nLength = FIRE_FORGET_DEFAULT_LENGTH;
    if (nAnimation == CREATURE_ANIMATION_FIREFORGET_HEAD_TURN_LEFT ||
        nAnimation == CREATURE_ANIMATION_FIREFORGET_HEAD_TURN_RIGHT ||
        nAnimation == CREATURE_ANIMATION_FIREFORGET_PAUSE_SCRATCH_HEAD ||
        nAnimation == CREATURE_ANIMATION_AMBIENT_PRESERVING_4 ||
        nAnimation == CREATURE_ANIMATION_FIREFORGET_PAUSE_BORED)
    {
        if (m_fAnimationSpeed != 0.0f)
            nLength = GetAnimationLength(nAnimation) / fabs(m_fAnimationSpeed);
        else
            nLength = GetAnimationLength(nAnimation);
        InsertFireForgetAnimation(nAnimation, nLength, m_fAnimationSpeed, pData, 0);
        if (pData == NULL && m_bAmbientPause)
        {
            m_nAmbientPauseTimer = 0;
            m_bAmbientPause = FALSE;
        }
    }
    else
    {
        if (m_bAmbientPause)
        {
            m_nAmbientPauseTimer = 0;
            m_bAmbientPause = FALSE;
        }
        if (pData != NULL)
        {
            CSWCCombatAttackData* pAttackData = (CSWCCombatAttackData*)pData;
            if (pAttackData->m_bHit == CSWCCombatAttackData::ANIMATION_EVENT_ATTACK)
            {
                ComputeWeaponOverlays(FALSE, TRUE);
                m_nEngagedState = nAnimation == CREATURE_ANIMATION_MELEE_SEQUENCE;
                unsigned short nAttackAnimation = nAnimation;
                if (UpdateAttackData(&nAttackAnimation, pAttackData))
                {
                    fAnimationLength = GetAnimationLength(nAttackAnimation);
                    nLength = pAttackData->m_nAttackDuration;
                    fSpeed = (float)nLength != 0.0f ?
                        fAnimationLength / (float)nLength : 0.0f;
                    AbortFireForgetAnimation(FALSE);
                    if (GetAnimationBase() != NULL &&
                        GetAnimationBase()->GetModel(CSWCObject::MODEL_SLOT_DEFAULT) != NULL)
                        GetAnimationBase()->GetModel(CSWCObject::MODEL_SLOT_DEFAULT)->PlayAnimation(
                            "NULL", 1.0f, 0, 0.0f);
                    InsertFireForgetAnimation(nAttackAnimation, nLength, fSpeed, pData, 0);
                    CSWCCreature* pTarget = g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
                        pAttackData->m_oidAttackObject);
                    if (pTarget != NULL)
                    {
                        if (nAnimation == CREATURE_ANIMATION_MELEE_SEQUENCE)
                        {
                            unsigned long nTargetLength = pAttackData->m_nAttackDuration;
                            fSpeed = (float)nTargetLength != 0.0f ?
                                fAnimationLength / (float)nTargetLength : 0.0f;
                            if (pAttackData->m_nImpactVisual)
                            {
                                if (AnimationLooping(pTarget->GetCurrentAnimation()) &&
                                    pAttackData->m_nDamageAmount != CREATURE_ANIMATION_COMBAT_READY)
                                    pTarget->InsertFireForgetAnimation(pAttackData->m_nDamageAmount,
                                        nTargetLength, fSpeed, NULL, 0);
                            }
                            else
                            {
                                nTargetLength = pAttackData->m_nAttackDuration;
                                fSpeed = (float)nTargetLength != 0.0f ?
                                    fAnimationLength / (float)nTargetLength : 0.0f;
                                if (pAttackData->m_nDamageAmount != CREATURE_ANIMATION_COMBAT_READY)
                                {
                                    pTarget->AbortFireForgetAnimation(FALSE);
                                    if (pTarget->GetAnimationBase() != NULL &&
                                        pTarget->GetAnimationBase()->GetModel(CSWCObject::MODEL_SLOT_DEFAULT) != NULL)
                                        pTarget->GetAnimationBase()->GetModel(CSWCObject::MODEL_SLOT_DEFAULT)->PlayAnimation(
                                            "NULL", 1.0f, 0, 0.0f);
                                    pTarget->InsertFireForgetAnimation(pAttackData->m_nDamageAmount,
                                        nTargetLength, fSpeed, NULL, 0);
                                }
                            }
                        }
                        else
                        {
                            if (AnimationLooping(pTarget->GetCurrentAnimation()) &&
                                pAttackData->m_nDamageAmount != CREATURE_ANIMATION_COMBAT_READY)
                            {
                                unsigned long nTargetLength = pAttackData->m_nAttackDuration;
                                fSpeed = (float)nTargetLength != 0.0f ?
                                    fAnimationLength / (float)nTargetLength : 0.0f;
                                pTarget->InsertFireForgetAnimation(pAttackData->m_nDamageAmount,
                                    nTargetLength, fSpeed, NULL, 0);
                            }
                            else
                            {
                                unsigned short nCurrentAnimation = pTarget->GetCurrentAnimation();
                            }
                        }
                    }
                    PlayHitSound(pAttackData, TRUE);
                    if (!pAttackData->m_nImpactVisual)
                    {
                        CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
                        if ((pPlayer != NULL && GetObjectId() == pPlayer->GetObjectId()) || rand() % 5 == 0)
                        {
                            int nVoice = rand() % 3;
                            unsigned short nSound = nVoice == 0 ? SOUNDSET_NASTY :
                                nVoice == 1 ? SOUNDSET_ATTACK_VOICE_2 : SOUNDSET_ATTACK_VOICE_3;
                            PlaySoundSetSound(nSound, TRUE);
                        }
                    }
                }
                else
                    delete pAttackData;
            }
            else if (pAttackData->m_bHit == CSWCCombatAttackData::ANIMATION_EVENT_SPELL)
            {
                if (nAnimation == CREATURE_ANIMATION_SPELLCAST_1 ||
                    nAnimation == CREATURE_ANIMATION_SPELLCAST_2 ||
                    nAnimation == CREATURE_ANIMATION_SPELLCAST_3 ||
                    nAnimation == CREATURE_ANIMATION_SPELLCAST_4 ||
                    nAnimation == CREATURE_ANIMATION_THROW_SABER_LOOP ||
                    nAnimation == CREATURE_ANIMATION_SPELLCAST_11)
                    nLength = FIRE_FORGET_SPELL_LENGTH;
                fAnimationLength = GetAnimationLength(nAnimation);
                fSpeed = (float)nLength != 0.0f ?
                    fAnimationLength / (float)nLength : 0.0f;
                InsertFireForgetAnimation(nAnimation, nLength, fSpeed, pData, 0);
            }
            else
            {
                if (pAttackData->m_bHit == CSWCCombatAttackData::ANIMATION_EVENT_SEQUENCE)
                {
                    nLength = GetAnimationLength(nAnimation);
                    if (nAnimation == CREATURE_ANIMATION_DIE ||
                        nAnimation == CREATURE_ANIMATION_DIE1 ||
                        nAnimation == CREATURE_ANIMATION_FIXED_SEQUENCE_3 ||
                        nAnimation == CREATURE_ANIMATION_FIXED_SEQUENCE_4)
                        nLength = FIRE_FORGET_SEQUENCE_LENGTH;
                    fAnimationLength = GetAnimationLength(nAnimation);
                    fSpeed = (float)nLength != 0.0f ?
                        fAnimationLength / (float)nLength : 0.0f;
                    InsertFireForgetAnimation(nAnimation, nLength, fSpeed, NULL, 0);
                    nLength = GetAnimationLength(nAnimation);
                    fAnimationLength = GetAnimationLength(pAttackData->m_nDamageAmount);
                    float fDuration = (float)pAttackData->m_nAnimationDelay + (float)nLength;
                    fSpeed = fDuration != 0.0f ? fAnimationLength / fDuration : 0.0f;
                    InsertFireForgetAnimation(pAttackData->m_nDamageAmount,
                        (unsigned long)fDuration, fSpeed, NULL, 0);
                }
                else if (pAttackData->m_bHit == CSWCCombatAttackData::ANIMATION_EVENT_TIMED)
                {
                    nLength = pAttackData->m_nAttackDuration;
                    fAnimationLength = GetAnimationLength(nAnimation);
                    fSpeed = (float)nLength != 0.0f ?
                        fAnimationLength / (float)nLength : 0.0f;
                    InsertFireForgetAnimation(nAnimation, nLength, fSpeed, NULL, 0);
                }
                else
                    return;
                delete pAttackData;
            }
        }
        else
        {
            if (m_fAnimationSpeed != 0.0f)
                nLength = GetAnimationLength(nAnimation) / fabs(m_fAnimationSpeed);
            else
                nLength = GetAnimationLength(nAnimation);
            if (nAnimation == CREATURE_ANIMATION_SHORT_IDLE)
                nLength = FIRE_FORGET_IDLE_LENGTH;
            InsertFireForgetAnimation(nAnimation, nLength, m_fAnimationSpeed, NULL, 0);
        }
    }
}
// PC 0x00664D00 GOG 0x00664AA0 Xbox 0x00043F50
BOOL CSWCCreature::PlayHitSound(CSWCCombatAttackData* pAttackData, BOOL bQueued)
{
    if (pAttackData != NULL)
    {
        CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(
            pAttackData->m_oidAttackObject);
        if (pObject != NULL && pObject->AsSWCObject() != NULL)
        {
            CSWCObject* pTarget = pObject->AsSWCObject();
            int nSoundAppearance = 0;
            int nMaterial = 0;
            CExoString sSound;
            float fPitchOffset = 0.0f;
            if (!bQueued && pAttackData->m_nImpactVisual == 0)
            {
                unsigned short nAppearance = GetAppearance()->m_nAppearance;
                {
                    CTwoDimArrays* pArrays = g_pRules->Get2DArrays();
                    C2DA* pTable = pArrays->m_pAppearance;
                    pTable->GetINTEntry(
                        nAppearance,
                        CTwoDimArrays::COL2DA_APPEARANCETABLE_SOUNDAPPTYPE,
                        &nSoundAppearance);
                }
                {
                    CTwoDimArrays* pArrays = g_pRules->Get2DArrays();
                    C2DA* pTable = pArrays->GetAppearanceSounds();
                    pTable->GetINTEntry(
                        nSoundAppearance, CTwoDimArrays::COL2DA_APPEARANCESOUNDS_WEAPON,
                        &nMaterial);
                }
                if (nMaterial == 0)
                {
                    unsigned long nSlot = 0;
                    if (pAttackData->m_nImpactY == CSWSCombatRound::WEAPON_ATTACK_RIGHTHAND ||
                        pAttackData->m_nImpactY == CSWSCombatRound::WEAPON_ATTACK_EXTRA_RIGHTHAND ||
                        GetAnimationBase()->m_nWieldClass == CSWCAnimBase::WIELD_CLASS_3)
                        nSlot = INVENTORY_SLOT_RIGHTHAND;
                    else if (pAttackData->m_nImpactY == CSWSCombatRound::WEAPON_ATTACK_LEFTHAND)
                        nSlot = INVENTORY_SLOT_LEFTHAND;
                    CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                        GetEquippedItemID(nSlot));
                    if (pItem != NULL)
                    {
                        int nBaseItem = pItem->GetBaseItemType();
                        CSWBaseItem* pBaseItem = g_pRules->GetBaseItemArray()->GetBaseItem(nBaseItem);
                        nMaterial = pBaseItem->m_nWeaponMatType;
                    }
                }
                if ((pAttackData->m_nAttackResult == ATTACK_RESULT_PARRIED ||
                     pAttackData->m_nAttackResult == ATTACK_RESULT_MISS) &&
                    pTarget->AnimationParry(pTarget->GetCurrentAnimation()))
                {
                    CExoString sColumn = CExoString("Parry") + CExoString(rand() % 2);
                    {
                        C2DA* pTable = g_pRules->Get2DArrays()->m_pWeaponSounds;
                        pTable->GetCExoStringEntry(
                            nMaterial, sColumn, &sSound);
                    }
                    {
                        C2DA* pTable = g_pRules->Get2DArrays()->m_pWeaponSounds;
                        pTable->GetFLOATEntry(
                            nMaterial, CTwoDimArrays::COL2DA_WEAPONSOUNDS_PITCHOFFSET,
                            &fPitchOffset);
                    }
                }
                else
                {
                    CExoString sColumn;
                    if (pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
                    {
                        CSWCCreature* pCreature = pTarget->AsSWCCreature();
                        if (pCreature->GetForceShield())
                            sColumn = "forcefield";
                        else if (pCreature->m_bStoneTexture || pCreature->m_bShadeTexture)
                            sColumn = "stone";
                        else if (pCreature->m_bBarkTexture)
                            sColumn = "wood";
                        else
                        {
                            unsigned short nAppearance = pCreature->GetAppearance()->m_nAppearance;
                            {
                                CTwoDimArrays* pArrays = g_pRules->Get2DArrays();
                                C2DA* pTable = pArrays->m_pAppearance;
                                pTable->GetINTEntry(
                                    nAppearance,
                                    CTwoDimArrays::COL2DA_APPEARANCETABLE_SOUNDAPPTYPE,
                                    &nSoundAppearance);
                            }
                            {
                                CTwoDimArrays* pArrays = g_pRules->Get2DArrays();
                                C2DA* pTable = pArrays->GetAppearanceSounds();
                                pTable->GetCExoStringEntry(
                                    nSoundAppearance, CTwoDimArrays::COL2DA_APPEARANCESOUNDS_ARMORTYPE,
                                    &sColumn);
                            }
                            if (sColumn.IsEmpty())
                            {
                                CSWCItem* pArmour = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                                    pCreature->GetEquippedItemID(INVENTORY_SLOT_ARMOUR));
                                if (pArmour != NULL)
                                    sColumn = pArmour->GetBaseItem()->m_sArmorType;
                            }
                            if (sColumn.IsEmpty())
                                sColumn = "leather";
                        }
                    }
                    else if (pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                    {
                        CSWCDoor* pDoor = pTarget->AsSWCDoor();
                        int nAppearanceType = pDoor->m_nAppearanceType;
                        if (nAppearanceType == 0)
                        {
                            unsigned char nGenericType = pDoor->m_nGenericType;
                            C2DA* pTable = g_pRules->Get2DArrays()->m_pGenericDoors;
                            pTable->GetINTEntry(
                                nGenericType, CTwoDimArrays::COL2DA_GENERICDOORS_SOUNDAPPTYPE,
                                &nSoundAppearance);
                        }
                        else
                        {
                            C2DA* pTable = g_pRules->Get2DArrays()->m_pDoorTypes;
                            pTable->GetINTEntry(
                                nAppearanceType, CTwoDimArrays::COL2DA_DOORTYPES_SOUNDAPPTYPE,
                                &nSoundAppearance);
                        }
                        {
                            C2DA* pTable = g_pRules->Get2DArrays()->m_pPlaceableSounds;
                            pTable->GetCExoStringEntry(
                                nSoundAppearance, CTwoDimArrays::COL2DA_PLACEABLESOUNDS_ARMORTYPE,
                                &sColumn);
                        }
                    }
                    else if (pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                    {
                        CSWCPlaceable* pPlaceable = pTarget->AsSWCPlaceable();
                        int nAppearance = pPlaceable->m_nAppearance;
                        {
                            C2DA* pTable = g_pRules->Get2DArrays()->m_pPlaceables;
                            pTable->GetINTEntry(
                                nAppearance, CTwoDimArrays::COL2DA_PLACEABLES_SOUNDAPPTYPE,
                                &nSoundAppearance);
                        }
                        {
                            C2DA* pTable = g_pRules->Get2DArrays()->m_pPlaceableSounds;
                            pTable->GetCExoStringEntry(
                                nSoundAppearance, CTwoDimArrays::COL2DA_PLACEABLESOUNDS_ARMORTYPE,
                                &sColumn);
                        }
                    }
                    sColumn = sColumn + CExoString(rand() % 2);
                    {
                        C2DA* pTable = g_pRules->Get2DArrays()->m_pWeaponSounds;
                        pTable->GetCExoStringEntry(
                            nMaterial, sColumn, &sSound);
                    }
                    {
                        C2DA* pTable = g_pRules->Get2DArrays()->m_pWeaponSounds;
                        pTable->GetFLOATEntry(
                            nMaterial, CTwoDimArrays::COL2DA_WEAPONSOUNDS_PITCHOFFSET,
                            &fPitchOffset);
                    }
                }
                sSound.CStr();
                g_pExoSound->Play3DOneShotSound(
                    sSound.CStr(), m_vPosition, 1.5f,
                    CExoSound::PRIORITY_GROUP_WEAPON_SWING, 0, 0, 0.0f, fPitchOffset);
            }
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x00665250 GOG 0x00664FF0 Xbox 0x00044430
CAurObject* CSWCCreature::GetModel(unsigned char nModel, BOOL bForceAppearanceUpdate)
{
    if (m_pAnimBase == NULL)
        return NULL;

    if (bForceAppearanceUpdate && m_nCameraFollowDelay > 0 &&
        nModel == 0xFF && m_pAnimBase->GetModel(CSWCObject::MODEL_SLOT_DEFAULT) == NULL)
    {
        ForceAppearanceUpdate();
        ReAttachCamera();
    }

    return m_pAnimBase->GetModel(nModel);
}

// Dead code: not in the PC executable
void CSWCCreature::ShowFeedbackBubbleText()
{
}

// PC 0x006652B0 GOG 0x00665050 Xbox 0x00044490
void CSWCCreature::CreateNewSpellLikeAbilityList()
{
    m_pSpellLikeAbilityList = new CExoArrayList<CSWCStats_SpellLikeAbility>(0);
}
// PC 0x00665300 GOG 0x006650A0 Xbox 0x000444C0
void CSWCCreature::DeleteSpellLikeAbilityList()
{
    if (m_pSpellLikeAbilityList != NULL)
    {
        m_pSpellLikeAbilityList->SetSize(0);
        delete m_pSpellLikeAbilityList;
        m_pSpellLikeAbilityList = NULL;
    }
}

// Dead code: not in the PC executable
unsigned char CSWCCreature::GetSpellLikeAbilityUsesLeft(unsigned long nSpell, unsigned char nCasterLevel)
{
    if (m_pSpellLikeAbilityList == NULL)
    {
        return 0;
    }
    unsigned char nUses = 0;
    for (int i = 0; i < m_pSpellLikeAbilityList->num; i++)
    {
        if ((*m_pSpellLikeAbilityList)[i].m_nSpell == nSpell &&
            (*m_pSpellLikeAbilityList)[i].m_nCasterLevel == nCasterLevel &&
            (*m_pSpellLikeAbilityList)[i].m_bReady)
        {
            nUses++;
        }
    }
    return nUses;
}

int SceneHitCheck(CAurScene* pScene, Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pHitInfo);
// PC 0x00665360 GOG 0x00665100 Xbox 0x00044520
BOOL CSWCCreature::CanSee(CSWCObject* pObject)
{
    if (pObject == NULL)
        return FALSE;

    Vector vStart = m_vPosition;
    Vector vEnd;
    vStart.m_fZ += NWC_CREATURE_SIGHT_HEIGHT;
    vEnd = pObject->m_vPosition;
    vEnd.m_fZ += pObject->GetCanSeeHeight();

    DefaultHitInfo.ClearOutput();
    DefaultHitInfo.m_bIgnoreCharacters = 1;
    DefaultHitInfo.m_lIgnoreObjects.m_nCount = 0;
    DefaultHitInfo.m_lIgnoreObjects.Add(GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE));
    CAurObject* pModel = GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, TRUE);
    if (pModel != NULL)
        DefaultHitInfo.m_lIgnoreObjects.Add(pModel);
    DefaultHitInfo.m_lIgnoreObjects.Add(pObject->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE));
    pModel = pObject->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, TRUE);
    if (pModel != NULL)
        DefaultHitInfo.m_lIgnoreObjects.Add(pModel);

    int nHit;
    do
    {
        DefaultHitInfo.ClearOutput();
        CAurScene* pScene = m_pArea->m_pScene;
        nHit = SceneHitCheck(pScene, vStart, vEnd,
                            NULL, &DefaultHitInfo);
        if (nHit == CHitInfo::HIT_GOB)
        {
            CSWCObject* pHitObject = (CSWCObject*)((CAurObject*)
                DefaultHitInfo.m_pOutputObject)->GetExternalData();
            if (pHitObject == NULL)
                nHit = CHitInfo::HIT_STATIC;
            else if (pHitObject->AsSWCDoor() != NULL)
            {
                CSWSDoor* pDoor = pHitObject->AsSWCDoor()->GetServerDoor();
                if (pDoor != NULL && pDoor->m_nOpenState == CSWSDoor::OPEN_STATE_CLOSED)
                    nHit = CHitInfo::HIT_STATIC;
                else
                    DefaultHitInfo.m_lIgnoreObjects.Add(
                        pHitObject->AsSWCDoor()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE));
            }
            else if (pHitObject->AsSWCPlaceable() != NULL)
                DefaultHitInfo.m_lIgnoreObjects.Add(
                    pHitObject->AsSWCPlaceable()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE));
            else
                break;
        }
    } while (nHit == CHitInfo::HIT_GOB);
    return nHit != CHitInfo::HIT_STATIC;
}
// PC 0x00665660 GOG 0x00665400 Xbox 0x0003ADA0
void CSWCCreature::ForceMenuAction(unsigned long nAction,
                                  CSWCCreature* pTarget)
{
    nAction &= ~CSWGuiInterfaceAction::SPELL_ACTION_MASK;
    if (nAction >= CSWSpell::FORM_SABER_I_SHII_CHO &&
        nAction <= CSWSpell::FORM_FORCE_IV_MASTERY)
    {
        ActionMenuForm(nAction, NULL);
        return;
    }
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage != NULL)
    {
        CSWCCreatureStats* pStats = pTarget->GetStats();
        unsigned char nClass;
        for (nClass = 0; nClass < 2; nClass++)
        {
            if (pStats->GetClass(nClass) == CLASS_TYPE_JEDIGUARDIAN ||
                pStats->GetClass(nClass) == CLASS_TYPE_JEDICONSULAR ||
                pStats->GetClass(nClass) == CLASS_TYPE_JEDISENTINEL ||
                pStats->GetClass(nClass) == CLASS_TYPE_JEDIWEAPONMASTER ||
                pStats->GetClass(nClass) == CLASS_TYPE_JEDIMASTER ||
                pStats->GetClass(nClass) == CLASS_TYPE_JEDIWATCHMAN ||
                pStats->GetClass(nClass) == CLASS_TYPE_SITHASSASSIN ||
                pStats->GetClass(nClass) == CLASS_TYPE_SITHMARAUDER ||
                pStats->GetClass(nClass) == CLASS_TYPE_SITHLORD)
                break;
        }
        if (nAction == CSWSpell::SPELL_WOOKIEE_RAGE_I ||
            nAction == CSWSpell::SPELL_WOOKIEE_RAGE_II ||
            nAction == CSWSpell::SPELL_WOOKIEE_RAGE_III ||
            nAction == CSWSpell::FORCE_POWER_DROID_CONFUSION ||
            nAction == CSWSpell::FORCE_POWER_DROID_TRICK)
        {
            Vector vTarget;
            OBJECT_ID oidCreature = m_nId;
            CSWCMessage* pCastMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
            if (pCastMessage != NULL)
            {
                pCastMessage->SendPlayerToServerInput_CastSpell(nAction, 0, 0, 0, FALSE,
                                                                vTarget, oidCreature);
            }
        }
        else if (nClass < 2)
        {
            int nFORCEHOSTILE;
            BOOL bFound;
            {
                CExoString sColumn("FORCEHOSTILE");
                CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                EXOXBOXASSERT(p2DArrays->m_pSpells);
                C2DA* pSpells = p2DArrays->m_pSpells;
                bFound = pSpells->GetINTEntry(
                    nAction, sColumn, &nFORCEHOSTILE);
            }

            BOOL bTutorialResult;
            if (bFound)
                bTutorialResult = g_pAppManager->GetClientExoApp()->ShowTutorialWindow(
                    CClientExoApp::TUTORIAL_HOSTILE_FORCE_POWER, GetObjectId(), nClass, nAction);
            else
                bTutorialResult = g_pAppManager->GetClientExoApp()->ShowTutorialWindow(
                    CClientExoApp::TUTORIAL_FORCE_POWER, GetObjectId(), nClass, nAction);
            if (!bTutorialResult)
            {
                Vector vTarget;
                PerformCastSpell(nAction, GetObjectId(), vTarget, nClass, 0, 0, FALSE);
            }
        }
        else if (pStats->m_nRace == CSWRace::CRACE_DROID)
        {
            pMessage->SendPlayerToServerInput_UseItem(nAction, 0, 0,
                                                     GetObjectId(), m_vPosition);
        }
    }
}
// PC 0x006658D0 GOG 0x00665670 Xbox 0x00042650
void CSWCCreature::ForceMenuHostileAction(unsigned long nAction,
                                         CSWCCreature* pTarget)
{
    if (pTarget != NULL)
    {
        pTarget->SetCombatMode(TRUE);
    }
    ForceMenuAction(nAction, pTarget);
}
#ifdef _XBOX
enum
{
    XBOX_TARGET_MENU_DEFAULT = 0,
    XBOX_TARGET_MENU_FORCE_POWERS = 1,
    XBOX_TARGET_MENU_MINES = 2,
    XBOX_TARGET_MENU_SELF_FORCE_POWERS = 3,
    XBOX_TARGET_MENU_USABLE_ITEMS = 4,
    XBOX_TARGET_MENU_STANCES = 5,
    XBOX_TARGET_MENU_BEHAVIORS = 6
};

enum
{
    XBOX_ACTION_SWITCH_WEAPONS = 1036,
    XBOX_STRREF_SWITCH_WEAPON = 48533,
    XBOX_STRREF_UNEQUIP_WEAPON = 48534,
    XBOX_STRREF_EQUIP_WEAPON = 48535,
    XBOX_STRREF_SWITCH_WEAPONS = 48536,
    XBOX_STRREF_UNEQUIP_WEAPONS = 48537,
    XBOX_STRREF_EQUIP_WEAPONS = 48538
};
#endif
// PC 0x00665900 GOG 0x006656A0 Xbox 0x00046990
void CSWCCreature::GetStances(CExoArrayList<CSWGuiInterfaceAction>& lstActions, int nMenu)
{
#ifdef _XBOX
    CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
#endif
    int nFirstAction = lstActions.num;
    CExoString sName;
#ifdef _XBOX
    if (nMenu == XBOX_TARGET_MENU_DEFAULT)
    {
        CSWSItem* pRightHand =
            (GetServerObject() != NULL ? GetServerObject()->AsSWSCreature() : NULL)->GetInventory()->GetItemInSlot(
                INVENTORY_SLOT_RIGHTHAND);
        CSWSItem* pRightHand2 =
            (GetServerObject() != NULL ? GetServerObject()->AsSWSCreature() : NULL)->GetInventory()->GetItemInSlot(
                INVENTORY_SLOT_RIGHTHAND2);
        CSWSItem* pLeftHand =
            (GetServerObject() != NULL ? GetServerObject()->AsSWSCreature() : NULL)->GetInventory()->GetItemInSlot(
                INVENTORY_SLOT_LEFTHAND);
        CSWSItem* pLeftHand2 =
            (GetServerObject() != NULL ? GetServerObject()->AsSWSCreature() : NULL)->m_pInventory->GetItemInSlot(
                INVENTORY_SLOT_LEFTHAND2);
        if (m_pArea != NULL)
        {
            CSWSArea* pServerArea = m_pArea->GetServerArea();
            if (pServerArea != NULL && !pServerArea->GetPlayerRestrictMode() && (pRightHand != NULL || pRightHand2 != NULL))
            {
                if (pRightHand != NULL)
                {
                    if (pRightHand2 != NULL)
                    {
                        if (pLeftHand == NULL && pLeftHand2 == NULL)
                            sName = pClientExoApp->GetGUIString(XBOX_STRREF_SWITCH_WEAPON);
                        else
                            sName = pClientExoApp->GetGUIString(XBOX_STRREF_SWITCH_WEAPONS);
                    }
                    else
                    {
                        if (pLeftHand != NULL)
                            sName = pClientExoApp->GetGUIString(XBOX_STRREF_UNEQUIP_WEAPONS);
                        else
                            sName = pClientExoApp->GetGUIString(XBOX_STRREF_UNEQUIP_WEAPON);
                    }
                }
                else
                {
                    if (pLeftHand2 != NULL)
                        sName = pClientExoApp->GetGUIString(XBOX_STRREF_EQUIP_WEAPONS);
                    else
                        sName = pClientExoApp->GetGUIString(XBOX_STRREF_EQUIP_WEAPON);
                }
                lstActions.SetSize(nFirstAction + 1);
                lstActions[nFirstAction].m_sName = sName;
                lstActions[nFirstAction].m_pfnAction = (PFNMENUACTION)&CSWCCreature::ActionMenuSwitchWeapons;
                lstActions[nFirstAction].m_oidTarget = (unsigned long)this;
                lstActions[nFirstAction].m_nAction = XBOX_ACTION_SWITCH_WEAPONS;
                lstActions[nFirstAction].m_resIcon = "i_swtchwpn";
            }
        }
        return;
    }
#endif
    m_pStats->GetMenuInfo(lstActions, CSWSpell::SUBRADIAL_TYPE_SELF_FORCE_POWER, 0, 0, 0,
        SWCCREATURE_SELF_FORCE_POWER_DISTANCE_SQUARED, 0, -1, 0, TRUE, 0, FALSE, 0);
    for (int i = nFirstAction; i < lstActions.num; i++)
    {
        lstActions[i].m_pfnAction = (PFNMENUACTION)&CSWCCreature::ActionMenuForm;
#ifdef _XBOX
        lstActions[i].m_oidTarget = (unsigned long)this;
#else
        lstActions[i].m_oidTarget = GetId();
#endif
        lstActions[i].m_nAction &= ~CSWGuiInterfaceAction::SPELL_ACTION_MASK;
        lstActions[i].m_bRevertActionBar = 1;
    }
}
// PC 0x006659F0 GOG 0x00665790 Xbox 0x00044820
void CSWCCreature::ActionMenuUseAttackFeat(unsigned long nFeat,
                                           CSWCCreature* pTarget)
{
    if (g_pRules->GetFeat((unsigned short)nFeat) != NULL)
    {
        OBJECT_ID oidCreature = m_nId;
        CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
        if (!pClientExoApp->ShowTutorialWindow(0, oidCreature, OBJECT_INVALID,
                                               (unsigned short)nFeat))
        {
            PerformCombatFeat((unsigned short)nFeat, pTarget);
        }
    }
}
// PC 0x00666680 GOG 0x00666420 Xbox 0x00045580
void CSWCCreature::EnableFeatForMenu(
    int nFeat, CExoArrayList<CSWGuiInterfaceAction>& lstActions,
    PFNMENUACTION pfnAction, CSWCCreature* pTarget)
{
    if (nFeat != -1)
    {
        CSWFeat* pFeat = g_pRules->GetFeat((unsigned short)nFeat);
        int nAction = lstActions.num;
        lstActions.SetSize(nAction + 1);
        unsigned long nNameStrRef = pFeat->m_nNameStrRef;
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        CExoString sName = pClient->GetGUIString(nNameStrRef);
        if (pTarget == this)
        {
            sName = sName + " (" +
                g_pAppManager->GetClientExoApp()->GetGUIString(CSWGuiInterfaceAction::STRREF_SELF) + ")";
        }
        nFeat |= CSWGuiInterfaceAction::FEAT_ACTION_MASK;
        lstActions[nAction].m_sName = sName;
        lstActions[nAction].m_pfnAction = pfnAction;
#ifdef _XBOX
        lstActions[nAction].m_oidTarget = (unsigned long)pTarget;
#else
        lstActions[nAction].m_oidTarget = pTarget->GetObjectId();
#endif
        lstActions[nAction].m_nAction = nFeat;
        lstActions[nAction].m_resIcon = pFeat->m_cIcon;
    }
}
// PC 0x00666870 GOG 0x00666610 Xbox 0x00045700
void CSWCCreature::GetEquipmentForcePowers(
    CExoArrayList<CSWGuiInterfaceAction>& lstActions,
    unsigned long nType, int nExclusion, unsigned long nItemMask)
{
    CExoArrayList<CSWCItem*> lstItems;
    CExoArrayList<short> lstPriorities;
    CExoArrayList<short> lstSlots;
    CSWCItem* pItem;
    CSWSpell* pSpell;

    for (int i = 0; i < EQUIPPED_MENU_ITEM_COUNT; i++)
    {
        pItem = g_pAppManager->GetClientExoApp()->
            GetItemByGameObjectID(m_aoidEquippedItems[i]);
        if (pItem == NULL)
            continue;
        pSpell = g_pRules->m_pSpellArray->GetSpell(
            pItem->GetActivePropertySpellID(0));
        if (pSpell == NULL || (nExclusion & pSpell->m_nExclusion))
            continue;

        int nSubRadialSpellCount = pSpell->m_nSubRadialSpellCount;
        for (int j = 0; j < nSubRadialSpellCount; j++)
        {
            int nPriority = (short)pSpell->GetSubRadialSpell((unsigned char)j);
            int nSlot = nPriority / 10;
            nPriority -= nSlot * 10;
            int nGroup = nSlot / 100;
            nSlot -= (short)nGroup * 100;
            if ((unsigned long)nGroup != nType)
                continue;

            BOOL bInserted = FALSE;
            for (int k = 0; k < lstItems.num && !bInserted; k++)
            {
                if (lstSlots[k] == nSlot)
                {
                    bInserted = TRUE;
                    if (lstPriorities[k] < nPriority)
                    {
                        lstPriorities[k] = nPriority;
                        lstItems[k] = pItem;
                    }
                }
                else if (lstSlots[k] > nSlot)
                {
                    bInserted = TRUE;
                    lstPriorities.Insert(nPriority, k);
                    lstSlots.Insert(nSlot, k);
                    lstItems.Insert(pItem, k);
                }
            }
            if (!bInserted)
            {
                lstItems.Add(pItem);
                lstPriorities.Add(nPriority);
                lstSlots.Add(nSlot);
            }
        }
    }

    int nAction = lstActions.num;
    for (int iItem = 0; iItem < lstItems.num; nAction++, iItem++)
    {
        pItem = lstItems[iItem];
        int nSpellID = pItem->GetActivePropertySpellID(0);
        pSpell = g_pRules->m_pSpellArray->GetSpell(nSpellID);
        lstActions.SetSize(nAction + 1);
        lstActions[nAction].m_sName = pSpell->GetSpellNameText();
        lstActions[nAction].m_nAction =
            pItem->GetId() | CSWGuiInterfaceAction::SPELL_ACTION_MASK;
        if (pSpell->m_resIcon == "")
            lstActions[nAction].m_resIcon = pItem->m_cIconResRef;
        else
            lstActions[nAction].m_resIcon = pSpell->m_resIcon;
        lstActions[nAction].m_nDisabledReason = CSWGuiInterfaceAction::DISABLED_REASON_NONE;

        CSWSItem* pServerItem = pItem->GetServerItem();
        CSWItemProperty* pProperty = NULL;
        if (pServerItem != NULL)
            pProperty = pServerItem->GetActiveProperty(0);
        BOOL bEnabled = TRUE;
        if (pServerItem != NULL && pProperty != NULL &&
            pServerItem->GetUsedActivePropertyUsesLeft(0) < 1 &&
            pProperty->m_nCostValue != CSWItemProperty::ACTIVATE_ITEM_UNLIMITED_ALT &&
            pProperty->m_nCostValue != CSWItemProperty::ACTIVATE_ITEM_UNLIMITED)
        {
            bEnabled = FALSE;
            lstActions[nAction].m_nDisabledReason = CSWGuiInterfaceAction::DISABLED_REASON_FORCE_POINTS;
        }
        if (nItemMask & pSpell->m_nForbidItemMask)
        {
            bEnabled = FALSE;
            lstActions[nAction].m_nDisabledReason = CSWGuiInterfaceAction::DISABLED_REASON_FORBIDDEN_ITEM;
        }
        if ((nItemMask & pSpell->m_nRequireItemMask) != pSpell->m_nRequireItemMask)
        {
            bEnabled = FALSE;
            lstActions[nAction].m_nDisabledReason = CSWGuiInterfaceAction::DISABLED_REASON_REQUIRED_ITEM;
        }
        lstActions[nAction].m_bEnabled = bEnabled;
    }
}
// PC 0x00666E40 GOG 0x00666BE0 Xbox 0x00045C20
void CSWCCreature::GetSwappableImplants(CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    CExoString sCurrentImplant("CANDEROUS_CUR_IMPLANT");
    char nImplant = 0;
    g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->GetValueNumber(
        sCurrentImplant, nImplant);
    if (nImplant != CANDEROUS_IMPLANT_REGEN && nImplant != CANDEROUS_IMPLANT_STR &&
        nImplant != CANDEROUS_IMPLANT_END && nImplant != CANDEROUS_IMPLANT_AGI)
    {
        nImplant = CANDEROUS_IMPLANT_REGEN;
        g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->SetValueNumber(
            sCurrentImplant, nImplant);
    }
    int nEntry = lstActions.num;
    lstActions.SetSize(nEntry + 1);
    lstActions[nEntry].m_sName = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_IMPLANT_NAME_REGEN);
    lstActions[nEntry].m_pfnAction = (PFNMENUACTION)&CSWCCreature::ActionMenuSwapImplantRegen;
#ifdef _XBOX
    lstActions[nEntry].m_oidTarget = (unsigned long)this;
#else
    lstActions[nEntry].m_oidTarget = GetId();
#endif
    lstActions[nEntry].m_nAction = ACTION_SWAP_IMPLANT_REGEN;
    lstActions[nEntry].m_resIcon = "ii_implant1_001";
    lstActions[nEntry].m_bRevertActionBar = 1;
    nEntry++;
    lstActions.SetSize(nEntry + 1);
    lstActions[nEntry].m_sName = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_IMPLANT_NAME_STR);
    lstActions[nEntry].m_pfnAction = (PFNMENUACTION)&CSWCCreature::ActionMenuSwapImplantStr;
#ifdef _XBOX
    lstActions[nEntry].m_oidTarget = (unsigned long)this;
#else
    lstActions[nEntry].m_oidTarget = GetId();
#endif
    lstActions[nEntry].m_nAction = ACTION_SWAP_IMPLANT_STR;
    lstActions[nEntry].m_resIcon = "ii_implant3_003";
    lstActions[nEntry].m_bRevertActionBar = 1;
    nEntry++;
    lstActions.SetSize(nEntry + 1);
    lstActions[nEntry].m_sName = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_IMPLANT_NAME_AGI);
    lstActions[nEntry].m_pfnAction = (PFNMENUACTION)&CSWCCreature::ActionMenuSwapImplantAgi;
#ifdef _XBOX
    lstActions[nEntry].m_oidTarget = (unsigned long)this;
#else
    lstActions[nEntry].m_oidTarget = GetId();
#endif
    lstActions[nEntry].m_nAction = ACTION_SWAP_IMPLANT_AGI;
    lstActions[nEntry].m_resIcon = "ii_implant2_002";
    lstActions[nEntry].m_bRevertActionBar = 1;
    nEntry++;
    lstActions.SetSize(nEntry + 1);
    lstActions[nEntry].m_sName = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_IMPLANT_NAME_END);
    lstActions[nEntry].m_pfnAction = (PFNMENUACTION)&CSWCCreature::ActionMenuSwapImplantEnd;
#ifdef _XBOX
    lstActions[nEntry].m_oidTarget = (unsigned long)this;
#else
    lstActions[nEntry].m_oidTarget = GetId();
#endif
    lstActions[nEntry].m_nAction = ACTION_SWAP_IMPLANT_END;
    lstActions[nEntry].m_resIcon = "ii_implant3_004";
    lstActions[nEntry].m_bRevertActionBar = 1;
}
// PC 0x00667220 GOG 0x00666FC0 Xbox 0x00045ED0
void CSWCCreature::GetWookieeRage(CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    int nEntry = lstActions.num;
    unsigned long nSpell;
    CSWFeat* pFeat;
    if (GetStats()->HasFeat(CSWFeat::FEAT_WOOKIEE_RAGE_III))
    {
        nSpell = CSWSpell::SPELL_WOOKIEE_RAGE_III;
        pFeat = g_pRules->GetFeat(CSWFeat::FEAT_WOOKIEE_RAGE_III);
    }
    else if (GetStats()->HasFeat(CSWFeat::FEAT_WOOKIEE_RAGE_II))
    {
        nSpell = CSWSpell::SPELL_WOOKIEE_RAGE_II;
        pFeat = g_pRules->GetFeat(CSWFeat::FEAT_WOOKIEE_RAGE_II);
    }
    else if (GetStats()->HasFeat(CSWFeat::FEAT_WOOKIEE_RAGE_I))
    {
        nSpell = CSWSpell::SPELL_WOOKIEE_RAGE_I;
        pFeat = g_pRules->GetFeat(CSWFeat::FEAT_WOOKIEE_RAGE_I);
    }
    else
    {
        return;
    }
    if (pFeat != NULL)
    {
        lstActions.SetSize(nEntry + 1);
        lstActions[nEntry].m_sName = pFeat->GetNameText();
        lstActions[nEntry].m_pfnAction = (PFNMENUACTION)&CSWCCreature::ForceMenuAction;
#ifdef _XBOX
        lstActions[nEntry].m_oidTarget = (unsigned long)this;
#else
        lstActions[nEntry].m_oidTarget = m_nId;
#endif
        lstActions[nEntry].m_nAction = nSpell | CSWGuiInterfaceAction::SPELL_ACTION_MASK;
        lstActions[nEntry].m_resIcon = pFeat->m_cIcon;
        lstActions[nEntry].m_nDisabledReason = CSWGuiInterfaceAction::DISABLED_REASON_NONE;
        lstActions[nEntry].m_bEnabled = 1;
    }
}
// PC 0x00667380 GOG 0x00667120 Xbox 0x00046000
void CSWCCreature::GetDroidConfusion(CExoArrayList<CSWGuiInterfaceAction>& lstActions,
                                     CSWCObject* pTarget)
{
    int nEntry = lstActions.num;
    char nConfusionActive;
    {
        CExoString sVariable("000_Droid_Conf_Active");
        g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->GetValueNumber(
            sVariable, nConfusionActive);
    }
    unsigned long nSpell;
    CSWFeat* pFeat;
    if (GetStats()->HasFeat(CSWFeat::FEAT_DROID_CONFUSION) && !nConfusionActive)
    {
        nSpell = CSWSpell::FORCE_POWER_DROID_CONFUSION;
        pFeat = g_pRules->GetFeat(CSWFeat::FEAT_DROID_CONFUSION);
    }
    else if (GetStats()->HasFeat(CSWFeat::FEAT_DROID_TRICK))
    {
        nSpell = CSWSpell::FORCE_POWER_DROID_TRICK;
        pFeat = g_pRules->GetFeat(CSWFeat::FEAT_DROID_TRICK);
    }
    else
    {
        return;
    }
    if (pFeat != NULL)
    {
        lstActions.SetSize(nEntry + 1);
        lstActions[nEntry].m_sName = pFeat->GetNameText();
        lstActions[nEntry].m_pfnAction = (PFNMENUACTION)&CSWCCreature::ForceMenuAction;
#ifdef _XBOX
        lstActions[nEntry].m_oidTarget = (unsigned long)pTarget;
#else
        lstActions[nEntry].m_oidTarget = pTarget->GetId();
#endif
        lstActions[nEntry].m_nAction = nSpell | CSWGuiInterfaceAction::SPELL_ACTION_MASK;
        lstActions[nEntry].m_resIcon = pFeat->m_cIcon;
        lstActions[nEntry].m_nDisabledReason = CSWGuiInterfaceAction::DISABLED_REASON_NONE;
        lstActions[nEntry].m_bEnabled = 1;
    }
}
// PC 0x00667500 GOG 0x006672A0 Xbox 0x00046150
void CSWCCreature::GetHostileForcePowers(
    CSWCObject* pTarget, CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    int nExclusion = 0;
    BOOL bBeastTarget = FALSE;
    CSWSCreature* pServerCreature = GetServerCreature();
    if (pServerCreature != NULL &&
        pServerCreature->GetArea()->GetPlayerRestrictMode() == 0)
    {
        if (pTarget->AsSWCCreature() != NULL)
        {
            if (pTarget->AsSWCCreature()->m_pStats->m_nRace == CSWRace::CRACE_DROID)
                nExclusion = CSWRace::CRACE_DROID_MASK;
            else if (pTarget->AsSWCCreature()->m_pStats->m_nRace == CSWRace::CRACE_HUMAN)
            {
                nExclusion = CSWRace::CRACE_HUMAN_MASK;
                if (pTarget->AsSWCCreature()->m_pStats->m_nSubraceIndex == SUBRACE_BEAST)
                    bBeastTarget = TRUE;
            }
        }
        else
            nExclusion = CSWRace::CRACE_PLACEABLE_MASK;

        unsigned long nItemMask = pServerCreature->GetForceItemMask();
        unsigned long nForcePoints;
        if (pServerCreature->m_bBodyFuel)
            nForcePoints = pServerCreature->GetCurrentHitPoints();
        else
            nForcePoints = (short)(pServerCreature->m_pStats->m_nCurrentForcePoints +
                pServerCreature->m_pStats->m_nTemporaryForcePoints);

        if ((GetStats()->HasFeat(CSWFeat::FEAT_DROID_TRICK) ||
             GetStats()->HasFeat(CSWFeat::FEAT_DROID_CONFUSION)) &&
            (nExclusion & CSWRace::CRACE_DROID_MASK))
        {
            GetDroidConfusion(lstActions, pTarget);
        }

        int nFirstAction = lstActions.num;
        if (GetStats()->m_nRace == CSWRace::CRACE_DROID)
            GetEquipmentForcePowers(lstActions, CSWSpell::SUBRADIAL_TYPE_HOSTILE_FORCE_POWER,
                nExclusion, nItemMask);
        else
        {
            Vector vDistance = pTarget->m_vPosition - m_vPosition;
            CSWSArea* pArea = GetServerCreature()->GetArea();
            int nRoomForceRating = 0;
            if (pArea != NULL)
                nRoomForceRating = pArea->GetRoomForceRating(GetServerCreature()->m_vPosition);
            int nHitPoints = 0;
            int nForm = 0;
            int nForceBodyLevel = -1;
            char nCharismaModifier = 0;
            if (pServerCreature != NULL)
            {
                for (int j = 0; j < pServerCreature->m_appliedEffects.num; j++)
                {
                    CGameEffect* pEffect = pServerCreature->m_appliedEffects[j];
                    if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_FORCE_BODY)
                    {
                        nForceBodyLevel = pEffect->GetInteger(0);
                        break;
                    }
                }
                nHitPoints = pServerCreature->GetCurrentHitPoints();
                nForm = pServerCreature->m_nCurrentForm;
                nCharismaModifier = pServerCreature->m_pStats->m_nCharismaModifier;
            }
            GetStats()->GetMenuInfo(lstActions, CSWSpell::SUBRADIAL_TYPE_HOSTILE_FORCE_POWER,
                nForcePoints, nExclusion, nItemMask, vDistance * vDistance,
                nRoomForceRating, nForceBodyLevel, nHitPoints, FALSE, nForm,
                bBeastTarget, nCharismaModifier);
        }
        for (int i = nFirstAction; i < lstActions.num; i++)
        {
            lstActions[i].m_pfnAction = (PFNMENUACTION)&CSWCCreature::ForceMenuHostileAction;
#ifdef _XBOX
            lstActions[i].m_oidTarget = (unsigned long)pTarget;
#else
            lstActions[i].m_oidTarget = pTarget->GetId();
#endif
        }
    }
}
enum
{
    XBOX_STRREF_STEALTH = 325,
    XBOX_STRREF_SET_MINE = 38008,
    XBOX_STRREF_CANNOT_SET_MINE = 47861
};

// Dead code: not in the PC executable
void CSWCCreature::GetMines(CExoArrayList<CSWGuiInterfaceAction>& lstActions)  // Xbox 0x00046480
{
    CSWSCreature* pCreature = GetServerCreature();
    if (pCreature != NULL &&
        pCreature->GetArea()->GetPlayerRestrictMode() == 0 &&
        GetStats()->GetCanUseSkill(CSWSkill::SKILL_DEMOLITIONS))
    {
        CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
        int nEntry = lstActions.num;
        int nLanguage = pClientExoApp->GetClientLanguage();
        CItemRepository* pRepository = pCreature->GetItemRepository(TRUE);
        CExoString sName;
        CExoString sStack;
        CExoString sSet;
        sSet.Format(" (%s)", pClientExoApp->GetGUIString(XBOX_STRREF_SET_MINE));
        for (unsigned long i = 0; i < pRepository->m_lstItems.num; i++)
        {
            CSWSItem* pItem = pRepository->ItemListGetItem(i);
            if (!pItem->m_bPlotObject &&
                pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_MINE)
            {
                pItem->m_sLocalizedName.GetString(nLanguage, &sName, 0);
                if (pItem->m_nStackSize > 1)
                    sStack.Format(" (%d)", pItem->m_nStackSize);
                else
                    sStack = "";
                sName = sName + sSet + sStack;
                lstActions.SetSize(nEntry + 1);
                lstActions[nEntry].m_sName = sName;
                lstActions[nEntry].m_pfnAction =
                    static_cast<PFNMENUACTION>(&CSWCCreature::ActionMenuSetMine);
                lstActions[nEntry].m_oidTarget = (OBJECT_ID)this;
                lstActions[nEntry].m_nAction = pItem->GetId() | OBJECT_LISTTYPE_MASK;
                lstActions[nEntry].m_resIcon = pItem->GetIcon();
                nEntry++;
            }
        }
    }
}

// Dead code: not in the PC executable
void CSWCCreature::ActionMenuSetMine(OBJECT_ID oidItem, CSWCCreature* pTarget)
{
    CServerExoApp* pServerExoApp = g_pAppManager->GetServerExoApp();
    CSWSCreature* pPlayer =
        pServerExoApp->GetCreatureByGameObjectID(pServerExoApp->GetPlayerCreatureId());
    if (pPlayer != NULL && pPlayer->GetArea() != NULL &&
        !pPlayer->GetArea()->GetPlayerCanSetMines())
    {
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->m_pClientExoApp->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(FALSE);
        pMessageBox->SetMessage(XBOX_STRREF_CANNOT_SET_MINE);
        pMessageBox->SetCallback(NULL, NULL, NULL);
        g_pAppManager->m_pClientExoApp->GetSWGuiManager()->AddPanel(pMessageBox, 1, TRUE);
        return;
    }
    oidItem &= ~OBJECT_LISTTYPE_MASK;
    if (!g_pAppManager->m_pClientExoApp->ShowTutorialWindow(2, m_nId, oidItem, 0))
    {
        CSWCMessage* pMessage = g_pAppManager->m_pClientExoApp->GetSWCMessage();
        if (pMessage != NULL)
        {
            pMessage->SendPlayerToServerInput_UseItem(oidItem, 0, 0, OBJECT_INVALID,
                                                     m_vPosition);
        }
    }
}

// PC 0x00667810 GOG 0x006675B0 Xbox 0x000466F0
void CSWCCreature::GetBehaviors(CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    C2DA* pAIScripts = g_pRules->Get2DArrays()->m_pAIScripts;
    CSWSCreature* pServerCreature = GetServerObject() != NULL
        ? GetServerObject()->AsSWSCreature() : NULL;
    CSWSCreatureStats* pServerStats = pServerCreature->m_pStats;
    int nCurrentState = pServerStats->m_nAIState;
    if (nCurrentState != AI_STATE_AGGRESSIVE && nCurrentState != AI_STATE_RANGED &&
        nCurrentState != AI_STATE_STATIONARY && nCurrentState != AI_STATE_SUPPORT)
    {
        pServerStats = GetServerCreature()->m_pStats;
        pServerStats->m_nAIState = AI_STATE_AGGRESSIVE;
    }
    int nEntry = lstActions.num;
    int nNameStrRef = -1;
    int nAIState = -1;
    for (int i = 0; i < pAIScripts->m_nNumRows; i++)
    {
        pAIScripts->GetINTEntry(i, "NAME_STRREF", &nNameStrRef);
        pAIScripts->GetINTEntry(i, "AISTATE", &nAIState);
        if (nAIState != AI_STATE_PASSIVE)
        {
            if (i == AI_SCRIPT_ROW_SUPPORT &&
                !CSWClass::IsJedi(GetStats()->GetClass(GetStats()->GetNumClasses() - 1)))
            {
                nNameStrRef = STRREF_BEHAVIOR_GRENADIER_NAME;
            }
            lstActions.SetSize(nEntry + 1);
            lstActions[nEntry].m_sName = g_pAppManager->GetClientExoApp()->GetGUIString(nNameStrRef);
            lstActions[nEntry].m_pfnAction = (PFNMENUACTION)&CSWCCreature::ActionMenuSelectBehavior;
            lstActions[nEntry].m_bRevertActionBar = 1;
#ifdef _XBOX
            lstActions[nEntry].m_oidTarget = (unsigned long)this;
#else
            lstActions[nEntry].m_oidTarget = GetId();
#endif
            switch (nAIState)
            {
            case AI_STATE_AGGRESSIVE:
                lstActions[nEntry].m_nAction = ACTION_BEHAVIOR_AGGRESSIVE;
                lstActions[nEntry].m_resIcon = "ib_aggressive";
                break;
            case AI_STATE_RANGED:
                lstActions[nEntry].m_nAction = ACTION_BEHAVIOR_RANGED;
                lstActions[nEntry].m_resIcon = "ib_ranged";
                break;
            case AI_STATE_STATIONARY:
                lstActions[nEntry].m_nAction = ACTION_BEHAVIOR_STATIONARY;
                lstActions[nEntry].m_resIcon = "ib_stationary";
                break;
            case AI_STATE_SUPPORT:
                lstActions[nEntry].m_nAction = ACTION_BEHAVIOR_SUPPORT;
                if (CSWClass::IsJedi(GetStats()->GetClass(GetStats()->GetNumClasses() - 1)))
                    lstActions[nEntry].m_resIcon = "ib_jedisupport";
                else
                    lstActions[nEntry].m_resIcon = "ib_grenadier";
                break;
            }
            nEntry++;
        }
    }
}
#ifndef _XBOX
void CSWCCreature::CreateUsableItemEntry(  // PC 0x00667B60 GOG 0x00667900
    CExoArrayList<CSWGuiInterfaceAction>& lstActions, CSWSItem* pItem,
    BOOL bEquipped, unsigned char nActionMask)
{
    int nEntry = lstActions.num;
    if (IsLeaderUsableItem(pItem, bEquipped, nActionMask))
    {
        CExoString sName;
        pItem->m_sLocalizedName.GetString(
            g_pAppManager->GetClientExoApp()->GetClientLanguage(), &sName, 0);
        if (pItem->GetStackSize() > 1)
        {
            if (bEquipped)
            {
                sName.Format("%s (%s) (%d)", sName.CStr(),
                    g_pAppManager->GetClientExoApp()->GetGUIString(
                        CSWGuiInterfaceAction::STRREF_SELF).CStr(),
                    pItem->GetStackSize());
            }
            else
            {
                sName.Format("%s (%d)", sName.CStr(), pItem->GetStackSize());
            }
        }
        else if (bEquipped)
        {
            sName.Format("%s (%s)", sName.CStr(),
                g_pAppManager->GetClientExoApp()->GetGUIString(
                    CSWGuiInterfaceAction::STRREF_SELF).CStr());
        }
        else
        {
            sName.Format("%s ", sName.CStr());
        }
        int nTokenStart = sName.Find('<');
        int nBraceStart = sName.Find('{');
        if (nTokenStart != -1 || nBraceStart != -1)
        {
            g_pSWTlkTable->ParseStr(sName,
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter(),
                0, 1);
        }
        int nNum = lstActions.num;
        lstActions.SetSize(nNum + 1);
        lstActions[nEntry].m_sName = sName;
        lstActions[nEntry].m_nAction = pItem->GetId() | OBJECT_LISTTYPE_MASK;
        if (nActionMask == 1)
            lstActions[nEntry].m_pfnAction = (PFNMENUACTION)&CSWCCreature::PartyMenuUseItemSelect;
        else
            lstActions[nEntry].m_pfnAction = (PFNMENUACTION)&CSWCCreature::PartyMenuUseItem;
        lstActions[nEntry].m_oidTarget = GetObjectId();
        lstActions[nEntry].m_resIcon = pItem->GetIcon();

        CSWBaseItem* pBaseItem = pItem->GetBaseItem();
        if (bEquipped &&
            pItem->GetBaseItem()->m_nItemType != CSWBaseItem::ITEM_TYPE_GRENADE_MODIFIER_48)
        {
            CSWItemProperty* pProperty;
            pItem->GetPropertyByType(&pProperty,
                CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM);
            lstActions[nEntry].m_bEnabled = (unsigned char)pProperty->m_bUseable;
        }
    }
}
#endif
// PC 0x00667E30 GOG 0x00667BD0 Xbox 0x00046ED0
void CSWCCreature::CreateHostileItemEntry(
    CExoArrayList<CSWGuiInterfaceAction>& lstActions, CSWSItem* pItem,
    CSWCCreature* pTarget)
{
    int nEntry = lstActions.num;
    if (IsHostileUsableItem(pItem))
    {
        CExoString sName;
        pItem->m_sLocalizedName.GetString(
            g_pAppManager->GetClientExoApp()->GetClientLanguage(), &sName, 0);
#ifdef _XBOX
        if (pItem->m_nStackSize > 1)
        {
            sName.Format("%s (%d)", sName.CStr(), pItem->m_nStackSize);
        }
#endif
        int nNum = lstActions.num;
        lstActions.SetSize(nNum + 1);
        lstActions[nEntry].m_sName = sName;
        lstActions[nEntry].m_nAction = pItem->GetId() | OBJECT_LISTTYPE_MASK;
        lstActions[nEntry].m_pfnAction =
            static_cast<PFNMENUACTION>(&CSWCCreature::PartyMenuUseHostileItem);
#ifdef _XBOX
        lstActions[nEntry].m_oidTarget = (unsigned long)pTarget;
#else
        lstActions[nEntry].m_oidTarget = pTarget->GetObjectId();
#endif
        lstActions[nEntry].m_resIcon = pItem->GetIcon();
#ifndef _XBOX
        int nStackSize = pItem->m_nStackSize;
        lstActions[nEntry].m_nStackSize = nStackSize;
#endif
    }
}
// PC 0x00667F40 GOG 0x00667CE0 Xbox 0x00046ED0
void CSWCCreature::CreateHostileItemEntry(
    CExoArrayList<CSWGuiInterfaceAction>& lstActions, CSWSItem* pItem,
    CSWCPlaceable* pTarget)
{
    int nEntry = lstActions.num;
    if (IsHostileUsableItem(pItem))
    {
        CExoString sName;
        pItem->m_sLocalizedName.GetString(
            g_pAppManager->GetClientExoApp()->GetClientLanguage(), &sName, 0);
        if (pItem->m_nStackSize > 1)
        {
            sName.Format("%s (%d)", sName.CStr(), pItem->m_nStackSize);
        }
        int nNum = lstActions.num;
        lstActions.SetSize(nNum + 1);
        lstActions[nEntry].m_sName = sName;
        lstActions[nEntry].m_nAction = pItem->GetId() | OBJECT_LISTTYPE_MASK;
        lstActions[nEntry].m_pfnAction =
            static_cast<PFNMENUACTION>(&CSWCCreature::PartyMenuUseHostileItem);
#ifdef _XBOX
        lstActions[nEntry].m_oidTarget = (unsigned long)pTarget;
#else
        lstActions[nEntry].m_oidTarget = pTarget->GetId();
#endif
        lstActions[nEntry].m_resIcon = pItem->GetIcon();
#ifndef _XBOX
        int nStackSize = pItem->m_nStackSize;
        lstActions[nEntry].m_nStackSize = nStackSize;
#endif
    }
}
// PC 0x00665A60 GOG 0x00665800 Xbox 0x00044890
void CSWCCreature::PartyMenuUseHostileItem(OBJECT_ID oidItem,
                                           CSWCCreature* pTarget)
{
    CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem != NULL &&
        (pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_HOSTILE_USABLE ||
         pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_HOSTILE_USABLE_49))
    {
        CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
        if (pClientExoApp->ShowTutorialWindow(1, GetObjectId(),
                                               pTarget->GetObjectId(), oidItem))
        {
            return;
        }
    }
    PerformUseHostileItem(oidItem, pTarget);
}
// PC 0x00665AE0 GOG 0x00665880 Xbox 0x00044990
void HitEvent(CAurObject* pObject, char* sEvent, void* pData)
{
    CSWCCombatAttackData* pAttackData = (CSWCCombatAttackData*)pData;
    CSWCObject* pAttacker = NULL;
    CSWCObject* pTarget = NULL;
    if (pAttackData != NULL)
    {
        pTarget = g_pAppManager->GetClientExoApp()->GetGameObject(
            pAttackData->m_oidAttackObject);
        pAttacker = g_pAppManager->GetClientExoApp()->GetGameObject(
            pAttackData->m_oidCreature);
    }
    if ((pAttackData == NULL || (pAttacker != NULL && pTarget != NULL)) &&
        pAttacker->AsSWCCreature() != NULL)
    {
        CSWCCreature* pCreature = pAttacker->AsSWCCreature();
        if (pAttackData->m_nImpactVisual == 0)
        {
            if (pAttackData->m_nAttackResult == ATTACK_RESULT_HIT_SUCCESSFUL ||
                pAttackData->m_nAttackResult == ATTACK_RESULT_CRITICAL_HIT ||
                pAttackData->m_nAttackResult == ATTACK_RESULT_AUTOMATIC_HIT ||
                pAttackData->m_nAttackResult == ATTACK_RESULT_ATTACK_RESISTED)
            {
                pCreature->PlayHitSound(pAttackData, FALSE);
                if (pTarget->AsSWCCreature() != NULL)
                {
                    CSWCCreature* pTargetCreature = pTarget->AsSWCCreature();
                    if (pTargetCreature->IsCreature())
                    {
                        CSWSCreature* pServerCreature = pTargetCreature->GetServerCreature();
                        if (pServerCreature == NULL || !pServerCreature->IsDebilitated())
                        {
                            if (pAttackData->m_nAttackFlags != 0)
                            {
                                pTarget->GetAnimationBase()->SetOverlayAnimation(
                                    CREATURE_ANIMATION_NONMELEE_DAMAGE, TRUE);
                            }
                            else if (pTargetCreature->m_nCreatureType !=
                                     CSWCCreature::CREATURE_TYPE_UNLIMITED_WIELD)
                            {
                                pTarget->GetAnimationBase()->SetOverlayAnimation(
                                    CREATURE_ANIMATION_NONMELEE_DAMAGE, TRUE);
                            }
                        }
                    }
                }
                if (pTarget->AsSWCCreature() != NULL &&
                    pTarget->AsSWCCreature()->GetStats()->GetCurrentHitPoints() > 0 &&
                    pAttackData->m_nImpactX == 0)
                {
                    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
                    if ((pPlayer != NULL && pTarget->GetId() == pPlayer->GetObjectId()) || rand() % 5 == 0)
                    {
                        unsigned short nSound = rand() % 2 ? SOUNDSET_PAIN_1 : SOUNDSET_PAIN_2;
                        pTarget->AsSWCCreature()->PlaySoundSetSound(nSound, TRUE);
                    }
                }
            }
            else if ((pAttackData->m_nAttackResult == ATTACK_RESULT_PARRIED &&
                      pTarget->AnimationParry(pTarget->GetCurrentAnimation())) ||
                     (pAttackData->m_nAttackResult == ATTACK_RESULT_MISS &&
                      pTarget->AnimationParry(pTarget->GetCurrentAnimation())))
            {
                pCreature->PlayHitSound(pAttackData, FALSE);
                BOOL bAbortOnParry;
                {
                    CExoString sColumn("ABORTONPARRY");
                    unsigned short nAppearance = pCreature->GetAppearance()->m_nAppearance;
                    CTwoDimArrays* pArrays = g_pRules->Get2DArrays();
                    C2DA* pTable = pArrays->m_pAppearance;
                    pTable->GetINTEntry(nAppearance, sColumn, &bAbortOnParry);
                }
                if (bAbortOnParry)
                {
                    pCreature->BlurWeapon(FALSE);
                    pCreature->AbortFireForgetAnimation(FALSE);
                }
                if (pAttackData->m_pNextAttack)
                    pTarget->AbortFireForgetAnimation(FALSE);
            }
            if (pAttackData->m_nAttackResult == ATTACK_RESULT_HIT_SUCCESSFUL ||
                pAttackData->m_nAttackResult == ATTACK_RESULT_CRITICAL_HIT ||
                pAttackData->m_nAttackResult == ATTACK_RESULT_AUTOMATIC_HIT ||
                pAttackData->m_nAttackResult == ATTACK_RESULT_ATTACK_RESISTED)
            {
                if (pTarget->AsSWCCreature() != NULL)
                {
                    CExoString sHook("impact");
                    pTarget->AsSWCCreature()->SpawnHitVisuals(
                        CSWCCreature::HIT_VISUAL_IMPACT, pAttackData,
                        pCreature->m_vPosition - pTarget->m_vPosition, sHook);
                }
                else if (pTarget->AsSWCDoor() != NULL && pTarget->GetArea() != NULL)
                {
                    Vector vPosition;
                    Quaternion qOrientation;
                    pTarget->GetAnimationBase()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN)
                        ->GetPartPosition("lookathook", &vPosition, &qOrientation);
                    pTarget->GetArea()->ApplyFireAndForgetVisualEffect(VFX_COM_SPARKS_LARGE, vPosition);
                    pTarget->GetArea()->ApplyFireAndForgetVisualEffect(VFX_COM_SPARKS_PARRY_METAL, vPosition);
                }
            }
        }
    }
}
// PC 0x006617C0 GOG 0x006615D0 Xbox 0x00040A10
BOOL CSWCCreature::LookAt(OBJECT_ID oidTarget, float fTime)
{
    CExoString sTargetPart;
    CExoString sHeadBone;
    if (m_bCombatReady || m_oidLookAtTarget == oidTarget ||
        m_bPlayedOutOfPlace || GetAppearance() == NULL)
        return FALSE;

    CAurObject* pHead = GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, FALSE);
    CAurObject* pBody = GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, FALSE);
    if (pHead == NULL && pBody == NULL)
        return FALSE;

    BOOL bHeadTrack;
    unsigned short nAppearance = m_pAppearance->m_nAppearance;
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    C2DA* pTable = p2DArrays->m_pAppearance;
    if (!pTable->GetINTEntry(nAppearance,
                             CTwoDimArrays::COL2DA_APPEARANCETABLE_HEADTRACK, &bHeadTrack))
        bHeadTrack = FALSE;
    if (!bHeadTrack || oidTarget == OBJECT_INVALID)
    {
        m_oidLookAtTarget = OBJECT_INVALID;
        if (pHead != NULL)
            pHead->EndLookAtAnimate();
        if (pBody != NULL)
            pBody->EndLookAtAnimate();
        return FALSE;
    }

    CSWCObject* pTarget = g_pAppManager->GetClientExoApp()->GetGameObject(oidTarget);
    if (pTarget == NULL)
        return FALSE;
    pTarget = pTarget->AsSWCObject();
    if (pTarget == NULL || pTarget->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, FALSE) == NULL)
        return FALSE;
    Vector vDistance = pTarget->m_vPosition - m_vPosition;
    if (vDistance * vDistance > fTime * fTime)
        return FALSE;

    if (g_sHeadTurnBone != "")
        sHeadBone = g_sHeadTurnBone;
    else
    {
        nAppearance = m_pAppearance->m_nAppearance;
        p2DArrays = g_pRules->m_p2DArrays;
        pTable = p2DArrays->m_pAppearance;
        if (!pTable->GetCExoStringEntry(nAppearance,
                                        CTwoDimArrays::COL2DA_APPEARANCETABLE_HEADBONE, &sHeadBone))
            sHeadBone = "hturn_g";
    }

    float fHorizontal = GetHeadTurnHorizontal();
    float fVertical = GetHeadTurnVertical();
    if (pTarget->m_nObjectType != SW_OBJECT_TYPE_CREATURE)
        sTargetPart = pTarget->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE)->GetModelName();
    else
        sTargetPart = "CAMERAHOOK";

    m_oidLookAtTarget = oidTarget;
    if (pHead != NULL)
        pHead->BeginLookAtAnimate(pTarget->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE),
            sTargetPart.CStr(), sHeadBone.CStr(), fHorizontal, fVertical, 0.25f, fTime);
    if (pBody != NULL)
        pBody->BeginLookAtAnimate(pTarget->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE),
            sTargetPart.CStr(), sHeadBone.CStr(), fHorizontal, fVertical, 0.25f, fTime);
    return TRUE;
}
// PC 0x0065A600 GOG 0x0065A4B0 Xbox 0x00039D30
float CSWCCreature::GetHeadTurnVertical()
{
    float fHeadArc;
    unsigned short nAppearance = m_pAppearance->m_nAppearance;
    C2DA* pTable = g_pRules->m_p2DArrays->m_pAppearance;
    if (!pTable->GetFLOATEntry(
            nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_HEAD_ARC_V, &fHeadArc))
    {
#ifdef _XBOX
        return 40.0f;
#else
        return 30.0f;
#endif
    }
    return fHeadArc;
}
// PC 0x0065A650 GOG 0x0065A500 Xbox 0x00039DC0
BOOL CSWCCreature::ApplyShadowBlob()
{
    CExoString sShadowModel;
    if (m_pAnimBase == NULL)
    {
        return FALSE;
    }

    int nSizeCategory;
    unsigned short nAppearance = GetAppearance()->m_nAppearance;
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    C2DA* pTable = p2DArrays->m_pAppearance;
    if (!pTable->GetINTEntry(nAppearance,
                             CTwoDimArrays::COL2DA_APPEARANCETABLE_SIZECATEGORY,
                             &nSizeCategory))
    {
        nSizeCategory = CREATURE_SIZE_MEDIUM;
    }

    switch (nSizeCategory)
    {
    case CREATURE_SIZE_TINY:
    case CREATURE_SIZE_SMALL:
        sShadowModel = "Fx_Shadow_S";
        break;
    case CREATURE_SIZE_LARGE:
    case CREATURE_SIZE_HUGE:
        sShadowModel = "Fx_Shadow_L";
        break;
    case CREATURE_SIZE_MEDIUM:
    default:
        sShadowModel = "Fx_Shadow_M";
        break;
    }

    BOOL bResult = m_pAnimBase->ApplyShadowBlob(sShadowModel);
    m_pAnimBase->SetShadowBlobOrientation(
        RotationArc(Vector(0.0f, 0.0f, 1.0f), m_vGroundNormal));
    if (!m_bShadowsVisible)
    {
        HideShadowBlob();
    }
    return bResult;
}
// PC 0x0065A7E0 GOG 0x0065A690 Xbox 0x00039F10
void CSWCCreature::RemoveShadowBlob()
{
    CSWCObject::RemoveShadowBlob();
}
// PC 0x0065A7F0 GOG 0x0065A6A0 Xbox 0x00039F20
void CSWCCreature::TurnOnShadows()
{
#ifdef _XBOX
    CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
        GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND));
    if (pItem != NULL)
    {
        pItem->TurnOnShadows();
    }

    pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
        GetEquippedItemID(INVENTORY_SLOT_LEFTHAND));
#else
    CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
    CSWCItem* pItem = pClientExoApp->GetItemByGameObjectID(
        GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND));
    if (pItem != NULL)
    {
        pItem->TurnOnShadows();
    }

    pClientExoApp = g_pAppManager->m_pClientExoApp;
    pItem = pClientExoApp->GetItemByGameObjectID(
        GetEquippedItemID(INVENTORY_SLOT_LEFTHAND));
#endif
    if (pItem != NULL)
    {
        pItem->TurnOnShadows();
    }

#ifdef _XBOX
    pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
        GetEquippedItemID(INVENTORY_SLOT_HEAD));
#else
    pClientExoApp = g_pAppManager->m_pClientExoApp;
    pItem = pClientExoApp->GetItemByGameObjectID(
        GetEquippedItemID(INVENTORY_SLOT_HEAD));
#endif
    if (pItem != NULL)
    {
        pItem->TurnOnShadows();
    }

    CSWCObject::TurnOnShadows();
}
// PC 0x0065A880 GOG 0x0065A730 Xbox 0x00039FB0
void CSWCCreature::TurnOffShadows()
{
#ifdef _XBOX
    CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
        GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND));
    if (pItem != NULL)
    {
        pItem->TurnOffShadows();
    }

    pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
        GetEquippedItemID(INVENTORY_SLOT_LEFTHAND));
#else
    CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
    CSWCItem* pItem = pClientExoApp->GetItemByGameObjectID(
        GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND));
    if (pItem != NULL)
    {
        pItem->TurnOffShadows();
    }

    pClientExoApp = g_pAppManager->m_pClientExoApp;
    pItem = pClientExoApp->GetItemByGameObjectID(
        GetEquippedItemID(INVENTORY_SLOT_LEFTHAND));
#endif
    if (pItem != NULL)
    {
        pItem->TurnOffShadows();
    }

#ifdef _XBOX
    pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
        GetEquippedItemID(INVENTORY_SLOT_HEAD));
#else
    pClientExoApp = g_pAppManager->m_pClientExoApp;
    pItem = pClientExoApp->GetItemByGameObjectID(
        GetEquippedItemID(INVENTORY_SLOT_HEAD));
#endif
    if (pItem != NULL)
    {
        pItem->TurnOffShadows();
    }

    CSWCObject::TurnOffShadows();
}
// PC 0x0065A910 GOG 0x0065A7C0 Xbox 0x0003A040
void CSWCCreature::UpdateShadowBlob()
{
    unsigned char nShadowMode = g_pAppManager->GetClientExoApp()
        ->GetClientOptions()->m_nObjectShadowMode;
    if (nShadowMode == CClientOptions::OBJECT_SHADOWS_ALL)
    {
        RemoveShadowBlob();
    }
    else if (nShadowMode == CClientOptions::OBJECT_SHADOWS_PLAYER)
    {
        if (GetObjectId() == g_pAppManager->GetClientExoApp()->GetPlayerCreatureId())
        {
            RemoveShadowBlob();
            if (g_pAppManager->GetClientExoApp()->GetModule() != NULL &&
                g_pAppManager->GetClientExoApp()->GetModule()->GetArea() != NULL)
            {
                g_pAppManager->GetClientExoApp()->GetModule();
            }
        }
        else
        {
            RemoveShadowBlob();
            ApplyShadowBlob();
        }
    }
    else
    {
        RemoveShadowBlob();
        ApplyShadowBlob();
    }

    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->SetShadowBlobOrientation(
            RotationArc(Vector(0.0f, 0.0f, 1.0f), m_vGroundNormal));
    }
}
// PC 0x0065AA20 GOG 0x0065A8D0 Xbox 0x0003A150
void CSWCCreature::ReAttachCamera()
{
    CSWCModule* pModule = g_pAppManager->m_pClientExoApp->GetModule();
#ifdef _XBOX
    if (m_nCameraFollowDelay == 0 &&
        this == g_pAppManager->m_pClientExoApp->GetPlayerCreature() &&
        m_bCameraFollowPending && pModule != NULL &&
        pModule->GetCamera() != NULL &&
        pModule->GetCamera()->GetBehavior(4205) == NULL &&
        pModule->GetCamera()->GetBehavior(4206) == NULL)
#else
    if (m_nCameraFollowDelay == 0 &&
        this == g_pAppManager->m_pClientExoApp->GetPlayerCreature() &&
        m_bCameraFollowPending && pModule != NULL &&
        pModule->GetCamera() != NULL &&
        pModule->GetCamera()->GetBehavior(4205) == NULL &&
        pModule->GetCamera()->GetBehavior(4206) == NULL)
#endif
    {
        pModule->SetCameraFollow(m_nId, m_bCameraFollowSnap);
        m_bCameraFollowPending = FALSE;
        m_bCameraFollowSnap = FALSE;
    }
}
// PC 0x005EE1C0 GOG 0x005EE1A0 Xbox 0x00149D70
void CSWCCreature::SetPopUpBubbleDecayTime(float fDecayTime)
{
}
// PC 0x0065AAC0 GOG 0x0065A970 Xbox 0x0003A1F0
BOOL CSWCCreature::Hilite(const Vector& vColor, unsigned char nModel,
                          float fSpeed, BOOL bPulse)
{
    if (m_pAnimBase != NULL)
    {
        return m_pAnimBase->Hilite(vColor, nModel, bPulse);
    }
    return FALSE;
}
// PC 0x0065AAF0 GOG 0x0065A9A0 Xbox 0x0003A220
BOOL CSWCCreature::UnHilite(unsigned char nMode)
{
    CSWCAnimBase* pAnimationBase = m_pAnimBase;

    if (pAnimationBase != NULL)
    {
        return pAnimationBase->UnHilite(nMode);
    }
    else
    {
        return FALSE;
    }
}

int SceneHitCheck(CAurScene* pScene, Vector vStart, Vector vEnd,
                  Vector* pHit, CHitInfo* pHitInfo);
// PC 0x0065AB10 GOG 0x0065A9C0 Xbox 0x0003A240
int CSWCCreature::StopAmbientPauseAnim()
{
    m_nAmbientPauseTimer = 0;
    m_bAmbientPause = FALSE;
    return 0;
}

inline CSWCArea* CSWCObject::GetArea() { return m_pArea; }
// PC 0x0065AB20 GOG 0x0065A9D0 Xbox 0x0003A250
void CSWCCreature::EvaluateNewWayPoints(int nWayPointCount, Vector* pWayPoints,
                                       int nPathType, const Vector& vPosition)
{
    Vector vGroundNormal;
    BOOL bPathFound = FALSE;
    BOOL bDeleteWayPoints = FALSE;
    int nNewWayPointCount;
    Vector* pNewWayPoints;

    if (!m_bCustomSpeed || nPathType == 0 || m_nLastWayPointSequence == nPathType)
    {
        if (nWayPointCount > 0 && GetArea() != NULL)
        {
            float fDistance = SWCCREATURE_WAYPOINT_LINE_DISTANCE;
            Vector vStart = m_vPosition;
            Vector vEnd = pWayPoints[0];
            if (GetArea()->TestDirectLine(GetObjectId(), vStart, vEnd, fDistance,
                                      SWCCREATURE_WAYPOINT_LINE_WIDTH, 0, NULL) == CSWSArea::DIRECT_LINE_CLEAR)
            {
                pNewWayPoints = pWayPoints;
                bPathFound = TRUE;
                bDeleteWayPoints = FALSE;
                nNewWayPointCount = nWayPointCount;
            }
            else
            {
                vStart = m_vPosition;
                vEnd = vPosition;
                if (GetArea()->TestDirectLine(GetObjectId(), vStart, vEnd, fDistance,
                                          SWCCREATURE_WAYPOINT_LINE_WIDTH, 0, NULL) == CSWSArea::DIRECT_LINE_CLEAR)
                {
                    nNewWayPointCount = nWayPointCount + 1;
                    bPathFound = TRUE;
                    bDeleteWayPoints = TRUE;
                    pNewWayPoints = new Vector[nNewWayPointCount];
                    pNewWayPoints[0] = vPosition;
                    memcpy(pNewWayPoints + 1, pWayPoints, nWayPointCount * sizeof(Vector));
                }
            }

            int nWayPoint = 1;
            while (!bPathFound && nWayPoint < nWayPointCount)
            {
                vStart = m_vPosition;
                vEnd = pWayPoints[nWayPoint];
                if (GetArea()->TestDirectLine(GetObjectId(), vStart, vEnd, fDistance,
                                          SWCCREATURE_WAYPOINT_LINE_WIDTH, 0, NULL) == CSWSArea::DIRECT_LINE_CLEAR)
                {
                    nNewWayPointCount = nWayPointCount - nWayPoint + 1;
                    bDeleteWayPoints = TRUE;
                    pNewWayPoints = new Vector[nNewWayPointCount];
                    memcpy(pNewWayPoints, pWayPoints + nWayPoint,
                           nNewWayPointCount * sizeof(Vector));
                    bPathFound = TRUE;
                }
                else
                    nWayPoint++;
            }

            if (!bPathFound)
            {
                if (GetEndWayPoint() != NULL)
                {
                    Vector vOldEnd;
                    Vector vNewEnd;
                    Vector* pEndWayPoint = GetEndWayPoint();
                    if (pEndWayPoint != NULL)
                    {
                        vOldEnd = *pEndWayPoint;
                        vNewEnd = pWayPoints[nWayPointCount - 1];
                    }
                    vStart = vOldEnd;
                    vEnd = vNewEnd;
                    if (GetArea()->TestDirectLine(GetObjectId(), vStart, vEnd, fDistance,
                                              SWCCREATURE_WAYPOINT_LINE_WIDTH, 0, NULL) == CSWSArea::DIRECT_LINE_CLEAR)
                    {
                        bDeleteWayPoints = TRUE;
                        unsigned short nOldWayPointCount;
                        unsigned short nCurrentWayPoint;
                        Vector* pOldWayPoints;
                        GetWayPoints(&nOldWayPointCount, &pOldWayPoints, &nCurrentWayPoint);
                        nNewWayPointCount = nOldWayPointCount - nCurrentWayPoint + 1;
                        pNewWayPoints = new Vector[nNewWayPointCount];
                        memcpy(pNewWayPoints, pOldWayPoints + nCurrentWayPoint,
                               (nNewWayPointCount - 1) * sizeof(Vector));
                        pNewWayPoints[nNewWayPointCount - 1] = vEnd;
                        bPathFound = TRUE;
                    }
                }
                if (!bPathFound)
                {
                    Vector vWayPoint = pWayPoints[0];
                    bDeleteWayPoints = FALSE;
                    ComputeZValue(GetArea(), &vWayPoint, vWayPoint.m_fZ, &vGroundNormal);
                    pNewWayPoints = pWayPoints;
                    nNewWayPointCount = nWayPointCount;
                    SetPosition(vPosition);
                    m_vDesiredPosition = vPosition;
                    SetGroundNormal(vGroundNormal);
                }
            }
        }

        if (g_pAppManager->GetClientExoApp()->GetCaptureEvents() == 1)
        {
            CExoString sEvent;
            sEvent.Format("%d %c %x %f %f %f\n",
                (unsigned int)(g_pAppManager->GetClientExoApp()->GetWorldTimer()->GetSnapshotTime() /
                               WORLD_TIMER_SNAPSHOT_TICKS_PER_MILLISECOND),
                CPlayBackEventNode::POSITION, GetObjectId(), m_vPosition.m_fX, m_vPosition.m_fY, m_vPosition.m_fZ);
            g_pAppManager->GetClientExoApp()->GetCaptureEventFile()->Write(sEvent);
        }
        SetWayPoints(nNewWayPointCount, pNewWayPoints);
        m_nSpeedRampMode = SPEED_RAMP_FAST;
        if (bDeleteWayPoints == TRUE && pNewWayPoints != NULL)
            delete [] pNewWayPoints;
    }
}
// PC 0x0065B0D0 GOG 0x0065AF80 Xbox 0x002217E0
void CSWCCreature::SetThrownLightsaber(OBJECT_ID oidThrownLightsaber)
{
    this->m_oidThrownLightsaber = oidThrownLightsaber;
}
// PC 0x00661B10 GOG 0x00661920 Xbox 0x00040D10
void CSWCCreature::ForceAppearanceUpdate()
{
    CSWCModule* pModule;
    CSWCArea* pArea;

    m_nCameraFollowDelay = 0;
    pModule = g_pAppManager->m_pClientExoApp->GetModule();
    m_pAppearance->m_nAppearance = m_nAppearance;
    SetAppearance((CCAppearanceInfo*)m_aRequestedAppearance, 0xEF, TRUE);
    if (pModule != NULL)
    {
        pArea = pModule->GetArea();
        if (pArea != NULL)
            AttachToScene(pArea->m_pScene);
    }
}
// PC 0x00661B80 GOG 0x00661990 Xbox 0x00040D80
CAurObject* CSWCCreature::GetCreatureLight(BOOL bRequireEnabled)
{
    CExoLinkedListNode* pPosition = m_lstVisualEffects.GetHeadPos();
    CSWCVisualEffectOnObject* pEffect = m_lstVisualEffects.GetHead();

    while (pPosition != NULL)
    {
        if (pEffect != NULL &&
            pEffect->GetHardCodedEffectClass() ==
                CSWCVisualEffectOnObject::HARDCODED_EFFECT_LIGHT &&
            !pEffect->m_bVisualEffectDone &&
            pEffect->m_bLightSourceApplied &&
            (!bRequireEnabled || pEffect->m_bLightSourceDynamic))
        {
            return pEffect->m_pEffectModel;
        }
        pEffect = m_lstVisualEffects.GetNext(pPosition);
    }
    return 0;
}
// PC 0x00661C00 GOG 0x00661A10 Xbox 0x00040E00
void CSWCCreature::SetArea(CSWCArea* pArea)
{
    CSWCObject::SetArea(pArea);
    UpdateAreaId();
}
// PC 0x0065B0E0 GOG 0x0065AF90 Xbox 0x0003A7C0
void CSWCCreature::UpdateAreaId()
{
    if (m_pArea != NULL)
    {
        m_oidArea = m_pArea->GetId();
    }
    else
    {
        m_oidArea = CGameObjectArray::INVALIDOBJID;
    }
}
// PC 0x0065B110 GOG 0x0065AFC0 Xbox 0x0003A7F0
void CSWCCreature::UpdatePopUpBubble()
{
    CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
    if (pModule != NULL && pModule->GetArea() != NULL)
    {
        if (m_oidArea == pModule->GetArea()->GetId())
        {
            CSWCObject::UpdatePopUpBubble();
        }
        else
        {
            HidePopUpBubble();
        }
    }
}

// Dead code: not in the PC executable
void CSWCCreature::PerformFeat(int nFeat, OBJECT_ID oidTarget)
{
    if (oidTarget != OBJECT_INVALID)
    {
        CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
        if (pMessage != NULL)
        {
            pMessage->SendPlayerToServerInput_UseFeat(nFeat, nFeat >> 16, oidTarget);
        }
    }
}

// PC 0x0065B150 GOG 0x0065B000 Xbox 0x0003A830
void CSWCCreature::PerformSkill(unsigned char nSkill, unsigned char nUseType,
                                OBJECT_ID oidTarget)
{
    if (oidTarget != CGameObjectArray::INVALIDOBJID)
    {
        CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();

        if (pMessage != NULL)
        {
            Vector vTarget;

            pMessage->SendPlayerToServerInput_UseSkill(nSkill, nUseType,
                                                       oidTarget, vTarget);
        }
    }
}

// Dead code: not in the PC executable
void CSWCCreature::PerformEmote(int nEmote)
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage != NULL)
    {
        pMessage->SendPlayerToServerInput_PlayAnimation(GetId(), m_vPosition, CCREATURE_EMOTE_ANIMATION[nEmote]);
        if (CCREATURE_EMOTE_SOUNDID[nEmote] != EMOTE_SOUND_INVALID)
        {
            pMessage->SendPlayerToServerQuickChat(CCREATURE_EMOTE_SOUNDID[nEmote]);
        }
    }
}
// PC 0x0065B1B0 GOG 0x0065B060 Xbox 0x0003A890
void CSWCCreature::PerformUseItem(OBJECT_ID oidItem, int nPropertyIndex,
                                  OBJECT_ID oidTarget,
                                  const Vector& vTarget)
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();

    if (pMessage != NULL)
    {
        pMessage->SendPlayerToServerInput_UseItem(oidItem, nPropertyIndex,
                                                  nPropertyIndex >> 16,
                                                  oidTarget, vTarget);
    }
}
// PC 0x0065B1F0 GOG 0x0065B0A0 Xbox 0x0003A8D0
void CSWCCreature::PerformGiveItem(OBJECT_ID oidItem,
                                   OBJECT_ID oidTarget, int nStack)
{
    CSWCMessage* pMessage = g_pAppManager->m_pClientExoApp->GetSWCMessage();

    if (pMessage != NULL)
    {
        pMessage->SendPlayerToServerInput_GiveItem(m_nId, oidItem, oidTarget,
                                                   nStack);
    }
}

// Dead code: not in the PC executable
void CSWCCreature::PerformEquipItem(OBJECT_ID oidItem, unsigned long nSlot)
{
    if (m_bDisguised)
    {
        g_pAppManager->m_pClientExoApp->AddFeedbackMessage(23, NULL, "");
        return;
    }
    CSWCItem* pItem = g_pAppManager->m_pClientExoApp->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        CSWCMessage* pMessage = g_pAppManager->m_pClientExoApp->GetSWCMessage();
        if (pMessage != NULL)
        {
            pItem->m_bAttached = TRUE;
            if (pItem->GetArea() != NULL)
            {
                pItem->m_nAttachSlot = nSlot;
            }
            if (pItem->m_nAttachSlot == INVENTORY_SLOT_INVALID)
            {
                pMessage->SendPlayerToServerInventory_Equip(oidItem, nSlot);
            }
            else
            {
                pMessage->SendPlayerToServerInventory_Pickup(oidItem,
                                                             CGameObjectArray::INVALIDOBJID);
            }
        }
    }
}

// Dead code: not in the PC executable
void CSWCCreature::PerformUnEquipItem(OBJECT_ID oidItem)
{
    if (m_bDisguised)
    {
        g_pAppManager->GetClientExoApp()->AddFeedbackMessage(CSWSCreature::FEEDBACK_ITEM_NO_USES, NULL, "");
        return;
    }

    CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        pItem->m_bAttached = TRUE;
        CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
        if (pMessage != NULL)
        {
            pMessage->SendPlayerToServerInventory_Unequip(oidItem, OBJECT_INVALID);
        }
    }
}

// Dead code: not in the PC executable
void CSWCCreature::PerformToggleEquip(OBJECT_ID oidItem, OBJECT_ID oidSecondaryItem)
{
    if (m_bDisguised)
    {
        g_pAppManager->GetClientExoApp()->AddFeedbackMessage(CSWSCreature::FEEDBACK_ITEM_NO_USES, NULL, "");
        return;
    }

    CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        pItem->m_bAttached = TRUE;
        CSWCItem* pSecondaryItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidSecondaryItem);
        if (pSecondaryItem != NULL)
        {
            pSecondaryItem->m_bAttached = TRUE;
        }
        CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
        if (pMessage != NULL)
        {
            pMessage->SendPlayerToServerInventory_EquipToggle(oidItem, oidSecondaryItem);
        }
    }
}

// Dead code: not in the PC executable
void CSWCCreature::PerformPickupItem(OBJECT_ID oidItem)
{
    CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        pItem->m_bAttached = TRUE;
        CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
        if (pMessage != NULL)
        {
            pMessage->SendPlayerToServerInventory_Pickup(oidItem,
                                                         CGameObjectArray::INVALIDOBJID);
        }
    }
}

// Dead code: not in the PC executable
void CSWCCreature::PerformDropItem(OBJECT_ID oidItem)
{
    Vector vPosition = m_vPosition;
    CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        pItem->m_bAttached = TRUE;
        CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
        if (pMessage != NULL)
        {
            pMessage->SendPlayerToServerInventory_Drop(oidItem, vPosition.m_fX,
                                                       vPosition.m_fY, vPosition.m_fZ);
        }
    }
}
// PC 0x0065B230 GOG 0x0065B0E0 Xbox 0x0003A910
void CSWCCreature::PerformAttack(OBJECT_ID oidTarget)
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();

    if (pMessage != NULL)
    {
        pMessage->SendPlayerToServerInput_Attack(oidTarget, 0);
    }
}

// Dead code: not in the PC executable
void CSWCCreature::PerformToggleMode(int nMode, OBJECT_ID oidTarget)
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage != NULL)
    {
        pMessage->SendPlayerToServerInput_ToggleMode(nMode, oidTarget);
    }
}

// Dead code: not in the PC executable
void CSWCCreature::PerformDialog(OBJECT_ID oidTarget)
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();

    if (pMessage != NULL)
    {
        pMessage->SendPlayerToServerInput_Dialog(oidTarget);
    }
}

// Dead code: not in the PC executable
void CSWCCreature::PerformExamine(OBJECT_ID oidTarget)
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();

    if (pMessage != NULL)
    {
        pMessage->SendPlayerToServerInput_Examine(oidTarget);
    }
}
// PC 0x0065B260 GOG 0x0065B110 Xbox 0x0003A940
void CSWCCreature::PerformCastSpell(unsigned long nSpell,
                                    OBJECT_ID oidTarget,
                                    const Vector& vTarget,
                                    unsigned char nMultiClass,
                                    unsigned char nDomainLevel,
                                    unsigned char nMetaMagic, BOOL bCheat)
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage != NULL)
    {
        pMessage->SendPlayerToServerInput_CastSpell(nSpell, nMultiClass,
                                                    nDomainLevel, nMetaMagic,
                                                    bCheat, vTarget, oidTarget);
    }
}

// Dead code: not in the PC executable
void CSWCCreature::PerformCastSpellLikeAbility(unsigned long nSpell, unsigned char nCasterLevel,
                                               OBJECT_ID oidTarget, const Vector& vTarget)
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage != NULL)
    {
        pMessage->SendPlayerToServerInput_CastSpellLikeAbility(nSpell, nCasterLevel, vTarget, oidTarget);
    }
}

// Dead code: not in the PC executable
void CSWCCreature::PerformQuickChat(int nQuickChat)
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage != NULL)
    {
        pMessage->SendPlayerToServerQuickChat(nQuickChat);
    }
}

// Dead code: not in the PC executable
void CSWCCreature::PerformCancelDisguise()
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage != NULL)
    {
        pMessage->SendPlayerToServerInput_CancelDisguise(m_nId);
    }
}

// Dead code: not in the PC executable
unsigned char CSWCCreature::CanDualWield(CSWCItem* pItem)
{
    CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(pItem->m_nBaseItem);
    if (pBaseItem == NULL)
    {
        return FALSE;
    }
    if (pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_TORCH)
    {
        return TRUE;
    }
    if (pBaseItem->m_nWeaponType == 0)
    {
        return FALSE;
    }
    int nRelativeSize = GetRelativeWeaponSize(pItem);
    if (pBaseItem->m_nRangedWeapon > 0)
    {
        return 2;
    }
    return nRelativeSize >= -2 && nRelativeSize <= 0;
}

// PC 0x0065B2A0 GOG 0x0065B150 Xbox 0x0003A980
int CSWCCreature::SetInParty(BOOL bInParty)
{
    if (m_bInParty != bInParty)
    {
        m_bInParty = bInParty;
        if (bInParty)
        {
            OBJECT_ID oidCreature = m_nId;
            return g_pAppManager->m_pClientExoApp->GetSWParty()->AddCharacter(
                oidCreature);
        }
        if (g_pAppManager->m_pClientExoApp->IsPlayerCreature(this))
        {
            g_pAppManager->m_pClientExoApp->GetSWParty()->SetLeader(-3);
        }
        OBJECT_ID oidCreature = m_nId;
        return g_pAppManager->m_pClientExoApp->GetSWParty()->RemoveCharacter(
            oidCreature);
    }
    return 1;
}
// PC 0x0065B330 GOG 0x0065B1E0 Xbox 0x0003AA10
CAurObject* CSWCCreature::GetCameraFollowPart()
{
    return m_pAppearance->GetCameraFollowPart();
}
// PC 0x0065B340 GOG 0x0065B1F0 Xbox 0x0003AA20
int CSWCCreature::GetFollowingBody()
{
    return m_pAppearance->GetFollowingBody();
}
// PC 0x0065B350 GOG 0x0065B200 Xbox 0x0003AA30
float CSWCCreature::GetHeadHeightOffset()
{
    return m_pAppearance->GetHeadHeightOffset();
}
// PC 0x0065B360 GOG 0x0065B210 Xbox 0x0003AA40
float CSWCCreature::GetCameraOffset()
{
    return m_pAppearance->GetCameraOffset();
}
// PC 0x0065B370 GOG 0x0065B220 Xbox 0x0003AA50
int CSWCCreature::GetPauseReadyAnimation()
{
    CServerExoApp* pServer;

    if (m_nCombatState != 0)
        return CREATURE_ANIMATION_COMBAT_READY;

    pServer = g_pAppManager->GetServerExoApp();
    if (pServer == NULL)
        return CREATURE_ANIMATION_LOOPING_PAUSE;

    OBJECT_ID oidObject = m_nId;
    if (pServer->IsInjured(oidObject))
    {
        if (g_pAppManager->m_pClientExoApp->GetClientOptions()->m_nCameraMode !=
                CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED ||
            this != g_pAppManager->m_pClientExoApp->GetSWParty()->GetCharacter(0))
        {
            return CREATURE_ANIMATION_INJURED_IDLE;
        }
    }

    return CREATURE_ANIMATION_LOOPING_PAUSE;
}
// PC 0x0065B3E0 GOG 0x0065B290 Xbox 0x0003AAC0
void CSWCCreature::SwitchMode(int nMode)
{
    switch (nMode)
    {
    case MODE_DEFAULT:
        m_nMode = MODE_DEFAULT;
        break;
    case MODE_SWDRIVE:
        m_nMode = MODE_SWDRIVE;
        break;
    case MODE_SWCOMBAT:
        m_nMode = MODE_SWCOMBAT;
        break;
    }
}

// Dead code: not in the PC executable
BOOL CSWCCreature::Moving()
{
    if (m_nMode == MODE_SWDRIVE)
    {
        return m_fSWAnimationSpeed != 0.0f;
    }
    return m_fSpeedFactor != 0.0f;
}
// PC 0x0065B420 GOG 0x0065B2D0 Xbox 0x0003AB00
void CSWCCreature::SetSWAnimationSpeed(float fSpeed, float fTargetSpeed)
{
    EXOXBOXASSERT(_finite(fTargetSpeed));
    EXOXBOXASSERT(_finite(fSpeed));
    m_fSWTargetAnimationSpeed = fTargetSpeed;
    m_fSWAnimationSpeed = fSpeed;
}
// PC 0x0065B440 GOG 0x0065B2F0 Xbox 0x0003AB60
BOOL CSWCCreature::IsDriveAnimationBlocked()
{
    int nEngagedState = m_nEngagedState;
    OBJECT_ID oidServer =
        g_pAppManager->m_pServerExoApp->ClientToServerObjectId(m_nId);

    if (g_pAppManager->GetServerExoApp()->IsActionsPending(oidServer))
    {
        nEngagedState = 1;
    }
    if (AnimationDialog(m_nCurrentAnimation))
    {
        return TRUE;
    }
    return nEngagedState;
}

// Dead code: not in the PC executable
void Swing(const CExoString& sSound, CSWCCombatAttackData* pAttackData,
           int nSoundCount)
{
    if (pAttackData != NULL)
    {
        CSWCCreature* pCreature =
            g_pAppManager->m_pClientExoApp->GetCreatureByGameObjectID(
                pAttackData->m_oidCreature);
        if (pCreature != NULL)
        {
            pCreature->PlaySwingSound(sSound, pAttackData, nSoundCount);
        }
    }
}
// PC 0x0065B490 GOG 0x0065B340 Xbox 0x0003ABB0
int CSWCCreature::SetEngagedState(int nState)
{
    this->m_nEngagedState = nState;
    return nState;
}
// PC 0x0065B4A0 GOG 0x0065B350 Xbox 0x0003ABC0
void CSWCCreature::SetQuededAnimationCallback()
{
    if (m_pQueuedAnimationCallback == NULL)
    {
        CAurObject* pModel = GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
        m_pQueuedAnimationCallback = pModel->RegisterCallBack(
            QueuedCallbackFunction, "*", AsSWCObject(), 9999.0f, false);
    }
}
// PC 0x0065B4F0 GOG 0x0065B3A0 Xbox 0x0003AC10
BOOL CSWCCreature::ClearQuededAnimationCallback()
{
    CAurObject* pModel = GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
    if (m_pQueuedAnimationCallback == NULL || pModel == NULL)
    {
        return FALSE;
    }

    pModel->DeregisterCallback(m_pQueuedAnimationCallback);
    m_pQueuedAnimationCallback = NULL;
    return TRUE;
}
// PC 0x0065B530 GOG 0x0065B3E0 Xbox 0x0003AC50
int SceneHitCheck(CAurScene* pScene, Vector vStart, Vector vEnd,
                  Vector* pHit, CHitInfo* pHitInfo)
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWRoomSurfaceMeshHitInfo hitInfo(
        SWROOMSURFACEMESH_ALL_MATERIALS_MASK);
    BOOL bHit = FALSE;

    if (pServer != NULL)
    {
        CSWSModule* pModule = pServer->GetModule();
        if (pModule != NULL)
        {
            CSWSArea* pArea = pModule->GetArea();
            if (pArea != NULL)
            {
                for (int nRoom = 0; pArea->GetRoom(nRoom) != NULL; nRoom++)
                {
                    hitInfo.ClearOutput();
                    if (pArea->GetRoom(nRoom)->CheckAABBAll(vStart, vEnd, hitInfo))
                    {
                        vEnd = hitInfo.m_vHitPosition;
                        bHit = TRUE;
                    }
                }
            }
        }
    }

    BOOL bStaticBSPParts = hitcheck_static_bsp_parts;
    hitcheck_static_bsp_parts = 0;
    int nSceneHit = pScene->HitCheck(vStart, vEnd, NULL, pHitInfo);
    hitcheck_static_bsp_parts = bStaticBSPParts;
    if (nSceneHit)
        return nSceneHit;
    return bHit;
}
// PC 0x0065B680 GOG 0x0065B530 Xbox 0x0003AFD0
void CSWCCreature::PartyMenuStealth(OBJECT_ID oidTarget,
                                    CSWCCreature* pTarget)
{
    if (g_pAppManager->GetServerExoApp()->GetPartyTable()->m_bSoloMode ||
        g_pAppManager->m_pClientExoApp->GetSWParty()->m_nCharacters == 1)
    {
        PerformSkill(2, 0, m_nId);
    }
    else
    {
        g_pAppManager->m_pClientExoApp->GetInGameGui()->ShowSoloModeQuery(1);
    }
}

// Dead code: not in the PC executable
void CSWCCreature::PartyMenuAwareness(OBJECT_ID oidTarget, CSWCCreature* pTarget)
{
    PerformSkill(CSWSkill::SKILL_AWARENESS, 0, m_nId);
}
// PC 0x0065B6E0 GOG 0x0065B590 Xbox 0x0003B070
int CSWCCreature::BarkString(OBJECT_ID oidObject, const CExoString& sText,
                             const CResRef& cSound, BOOL bForceVisible)
{
    LipSync(cSound);
    return BarkBubble(oidObject, sText, cSound, bForceVisible);
}
// PC 0x00661C40 GOG 0x00661A50 Xbox 0x00040E40
BOOL CSWCCreature::IsInjured()
{
    return GetServerCreature()->IsInjured();
}

inline CSWRoomSurfaceMesh* CSWSRoom::GetWalkMesh() { return m_pWalkMesh; }
// PC 0x00661C70 GOG 0x00661A80 Xbox 0x00040E70
BOOL CSWCCreature::SetPrecalculatedPosition(const Vector& vPosition)
{
    if (RenderClosestPathPoint)
    {
        g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->m_pSearchInfo =
            GetServerCreature()->GetPathfindInformation();
        unsigned long nPathPoint;
        if (g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->ClosestPathPoint(
                m_vPosition, nPathPoint))
        {
            unsigned long nPoint = nPathPoint;
            CSWSArea* pArea = g_pAppManager->GetServerExoApp()->GetModule()->GetArea();
            Vector vPoint(pArea->m_pPathPoints[nPoint].m_fX,
                          pArea->m_pPathPoints[nPoint].m_fY, 0.0f);
            g_pAppManager->GetServerExoApp()->ComputeHeight(
                g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(),
                vPoint, FALSE);
        }
    }

    if (RenderTriangles)
    {
        int nRoom = GetServerCreature()->GetArea()->GetRoomIndex(vPosition, FALSE);
        CSWSRoom* pRoom = GetServerCreature()->GetArea()->GetRoom(nRoom);
        Vector vFirst, vSecond, vThird;
        int nFirst, nSecond, nThird;
        if (pRoom != NULL)
        {
            CSWRoomSurfaceMesh* pMesh = pRoom->GetWalkMesh();
            int nTriangle = pMesh->FindTriangle(
                vPosition, TRUE, Vector(1.0f, 1.0f, 0.0f));
            pRoom->GetWalkMesh()->GetTriangleVertices(0, nTriangle,
                                                   &nFirst, &nSecond, &nThird);
            pRoom->GetWalkMesh()->GetVertex(nFirst, &vFirst);
            pRoom->GetWalkMesh()->GetVertex(nSecond, &vSecond);
            pRoom->GetWalkMesh()->GetVertex(nThird, &vThird);
        }
        Vector vStart = GetServerCreature()->m_vPosition;
        vStart.m_fZ += SWCCREATURE_TRIANGLE_RAY_HEIGHT;
        Vector vEnd = vStart + GetServerCreature()->m_vOrientation * 2.0f;
        Vector vHit;
        GetServerCreature()->GetArea()->ClearLineOfSight(vStart, vEnd, &vHit,
            NULL, OBJECT_INVALID, OBJECT_INVALID, FALSE, FALSE);
        if (pRoom != NULL)
        {
            CSWRoomSurfaceMeshHitInfo cMeshHit(SWROOMSURFACEMESH_ALL_MATERIALS_MASK);
            pRoom->GetWalkMesh()->CheckAABBAll(vStart, vEnd, cMeshHit);
            if (cMeshHit.m_nHitFace != -1)
            {
                pRoom->GetWalkMesh()->GetTriangleVertices(0, cMeshHit.m_nHitFace,
                                                       &nFirst, &nSecond, &nThird);
                pRoom->GetWalkMesh()->GetVertex(nFirst, &vFirst);
                pRoom->GetWalkMesh()->GetVertex(nSecond, &vSecond);
                pRoom->GetWalkMesh()->GetVertex(nThird, &vThird);
            }
        }
    }

    CSWSCreature* pServerCreature = GetServerCreature();
    if (pServerCreature != NULL)
    {
        if (pServerCreature->IsDebilitated(FALSE))
            return TRUE;
        if (!(pServerCreature->m_nAIState & CSWSCreature::AI_STATE_CAN_MOVE))
            return TRUE;
    }
    if (IsDriveAnimationBlocked())
        return TRUE;

    float fDistance = pServerCreature->GetPathfindInformation()->m_fPersonalSpace;
    CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
    Vector vDirection = normalize(vPosition - m_vPosition);
    int nResult = CSWSArea::DIRECT_LINE_BLOCKED_ROOM;
    if (m_nMode != MODE_SWDRIVE)
        return TRUE;
    if (pModule != NULL && pModule->GetArea() != NULL)
    {
        int nTries = 0;
        CWalkHitInfo cHit;
        static unsigned int WT[WALK_TRY_SQUARE_COUNT] =
            {-1, -1, -1, -1, -1, -1, -1, -1};
        if (renderwalktry && pModule != NULL)
        {
            for (int i = 0; i < WALK_TRY_SQUARE_COUNT; i++)
            {
                if (WT[i] != (unsigned int)-1)
                {
                    AurRemoveDrawableSquare(WT[i]);
                    WT[i] = -1;
                }
            }
        }

        Vector vPreviousNormal;
        Vector vReverse = normalize(m_vPosition - vPosition);
        CPathfindInformation* pPathfind =
            g_pAppManager->GetServerExoApp()->GetCreaturePathfindInformation(GetObjectId());
        if (pPathfind != NULL)
            pPathfind->m_oidMovingTo = OBJECT_INVALID;
        Vector vNewPosition = vPosition;
        do
        {
            nTries++;
            if (nResult != CSWSArea::DIRECT_LINE_BLOCKED_ROOM &&
                nResult != CSWSArea::DIRECT_LINE_BLOCKED_OBJECT &&
                nResult != CSWSArea::DIRECT_LINE_BLOCKED_CREATURE)
                break;
            if (renderwalktry)
            {
                Vector vSquare[4] =
                    {m_vPosition, m_vPosition, vNewPosition, vNewPosition};
                WT[nTries] = (AurAddDrawableSquare)((float*)vSquare,
                    nTries * SWCCREATURE_WALK_TRY_COLOR_STEP | SWCCREATURE_WALK_TRY_COLOR_MASK,
                    "nwccreature.cpp", 11925);
            }
            nResult = pModule->GetArea()->TestDirectLine(GetObjectId(), m_vPosition,
                vNewPosition, fDistance, pPathfind->GetHalfStep(), 1, &cHit);
            if (nResult == CSWSArea::DIRECT_LINE_BLOCKED_CREATURE)
            {
                CSWSCreature* pBlocker = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                    cHit.m_oidBlocker);
                if (pBlocker != NULL)
                {
                    pServerCreature->BumpFriends(pBlocker, m_vPosition, vNewPosition);
                    nResult = pModule->GetArea()->TestDirectLine(GetObjectId(), m_vPosition,
                        vNewPosition, fDistance, pPathfind->GetHalfStep(), 1, &cHit);
                    if (nResult == CSWSArea::DIRECT_LINE_BLOCKED_CREATURE &&
                        !pServerCreature->GetArea()->TestSafeLocationPoint(m_vPosition, pPathfind))
                    {
                        pServerCreature->GetArea()->ComputeSafeLocation(
                            m_vPosition, -1.01f, pPathfind, TRUE, &m_vPosition);
                        nResult = pModule->GetArea()->TestDirectLine(GetObjectId(), m_vPosition,
                            vNewPosition, fDistance, pPathfind->GetHalfStep(), 1, &cHit);
                    }
                }
            }
            if ((nResult == CSWSArea::DIRECT_LINE_BLOCKED_ROOM ||
                 nResult == CSWSArea::DIRECT_LINE_BLOCKED_OBJECT ||
                 nResult == CSWSArea::DIRECT_LINE_BLOCKED_CREATURE) &&
                cHit.m_nFailureReason == CWalkHitInfo::FAILURE_BLOCKED)
            {
                float fSide = vReverse * cross(zaxis, cHit.m_vNormal);
                float fPreviousSide = vReverse * cross(zaxis, vPreviousNormal);
                if (nTries > 1 && ((fSide > 0.0f && fPreviousSide < 0.0f) ||
                                  (fSide < 0.0f && fPreviousSide > 0.0f)))
                {
                    if (cHit.m_nIntersectionType != CWalkHitInfo::INTERSECTION_CORNER)
                        break;
                    Vector vOffset = cross(zaxis, vDirection) * SWCCREATURE_DRIVE_REVERSE_CORNER_OFFSET;
                    if (vDirection * Vector(-cHit.m_vDirection.m_fY,
                                              cHit.m_vDirection.m_fX, 0.0f) > 0.0f)
                        vNewPosition = m_vPosition + vOffset;
                    else
                        vNewPosition = m_vPosition - vOffset;
                }
                else
                {
                    Vector vAdjustedPosition;
                    if (cHit.m_nIntersectionType == CWalkHitInfo::INTERSECTION_CORNER)
                    {
                        Vector vOffset = cross(zaxis, vDirection) * SWCCREATURE_DRIVE_CORNER_OFFSET;
                        if (vDirection * Vector(-cHit.m_vNormal.m_fY,
                                                  cHit.m_vNormal.m_fX, 0.0f) > 0.0f)
                            vAdjustedPosition = m_vPosition - vOffset;
                        else
                            vAdjustedPosition = m_vPosition + vOffset;
                    }
                    else
                    {
                        Vector vToHit = cHit.m_vHitPosition - m_vPosition;
                        Vector vToDestination = vNewPosition - m_vPosition;
                        float fHitDistance = vToHit * vToHit;
                        float fDestinationDistance = vToDestination * vToDestination;
                        if (fHitDistance > fDestinationDistance)
                            vAdjustedPosition = vNewPosition - cHit.m_vNormal *
                                ((cHit.m_vHitPosition - vNewPosition) * cHit.m_vNormal);
                        else
                            vAdjustedPosition = vNewPosition - cHit.m_vNormal *
                                ((vNewPosition - cHit.m_vHitPosition) * cHit.m_vNormal);
                    }
                    vNewPosition = vAdjustedPosition;
                }
                vPreviousNormal = cHit.m_vNormal;
                if (renderintersects == 1)
                {
                    char sDebug[256];
                    sprintf(sDebug, "V1:%3.2f,%3.2f  V2:%3.2f,%3.2f IT:%d FR:%d PF:%d WT:%d",
                        cHit.m_vVertex1.m_fX, cHit.m_vVertex1.m_fY,
                        cHit.m_vVertex2.m_fX, cHit.m_vVertex2.m_fY,
                        cHit.m_nIntersectionType, cHit.m_nFailureReason, nResult, nTries);
                }
            }
        } while (nTries <= DRIVE_WALK_LAST_TRY);

        if (nResult == CSWSArea::DIRECT_LINE_CLEAR)
        {
            ComputeZValue(pModule->GetArea(), &vNewPosition, vNewPosition.m_fZ, NULL);
            g_pAppManager->GetServerExoApp()->UpdateSubareasOnMoveTo(m_nId,
                m_vPosition, vNewPosition);
            SetPosition(vNewPosition);
            m_vDesiredPosition = vNewPosition;
            g_pAppManager->GetServerExoApp()->UpDatePlayerPosition(m_nId,
                vNewPosition, m_vOrientation);
            CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
            pParty->m_cFollowPaths.ProcessPoint(vNewPosition, Yaw(m_vOrientation), fDistance);
            return TRUE;
        }
        return FALSE;
    }
    return TRUE;
}
// PC 0x00662AC0 GOG 0x006628D0 Xbox 0x00041D40
void CSWCCreature::DriveAnimationUpdate()
{
    if (AnimationDialog(m_nCurrentAnimation))
        return;

    if (g_pAppManager->GetServerExoApp() != NULL)
    {
        CSWSCreature* pCreature = GetServerCreature();
        if (pCreature != NULL &&
            (pCreature->GetDead() || pCreature->GetIsPCDying() ||
             pCreature->GetDeadTemp() || pCreature->IsDebilitated(FALSE) ||
             !(pCreature->m_nAIState & CSWSCreature::AI_STATE_CAN_MOVE)))
            return;
    }

    if (!AnimationStationary(m_nCurrentAnimation) && IsDriveAnimationBlocked())
    {
        m_pAnimBase->SetLean(0.0f);
        return;
    }

    float fDriveSpeed = m_pAppearance->m_fDriveMaxSpeed;
    CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
    if (m_bRunning && m_pAppearance->m_fDriveAnimWalk < m_fSWAnimationSpeed &&
        !m_pStats->HasFeat(CSWFeat::FEAT_STEALTH_RUN))
    {
        float fWalkSpeed = m_pAppearance->m_fDriveAnimWalk;
        m_fSWAnimationSpeed = fWalkSpeed;
    }

    if (m_fSWAnimationSpeed > 0.0f && m_fSWTargetAnimationSpeed > 0.0f)
    {
        m_nFollowAnimation = CREATURE_ANIMATION_DRIVE_DIAGONAL;
        m_fAnimationSpeed = m_fSWTargetAnimationSpeed / fDriveSpeed;
        SetAnimation(CREATURE_ANIMATION_DRIVE_DIAGONAL, 0, 0);
    }
    else if (m_fSWAnimationSpeed > 0.0f && m_fSWTargetAnimationSpeed < 0.0f)
    {
        m_nFollowAnimation = CREATURE_ANIMATION_DRIVE_DIAGONAL_REVERSE;
        float fReverseSpeed = -1.0f / fDriveSpeed;
        m_fAnimationSpeed = fReverseSpeed * m_fSWTargetAnimationSpeed;
        SetAnimation(CREATURE_ANIMATION_DRIVE_DIAGONAL_REVERSE, 0, 0);
    }
    else if (m_fSWAnimationSpeed > 0.0f && m_fSWTargetAnimationSpeed == 0.0f)
    {
        int nMovement = 0;
        int nAnimation = GetPauseReadyAnimation();
        float fAnimationSpeed;
        float fWalkThreshold = DriveWalkThreshold * fDriveSpeed;
        BOOL bTransition = FALSE;
        if (m_fSWAnimationSpeed > fWalkThreshold)
            nMovement = 1;

        switch (nMovement)
        {
        case 1:
            if (m_bInParty && IsInjured() &&
                (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode !=
                     CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED ||
                 this != g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0)))
                nAnimation = CREATURE_ANIMATION_INJURED_RUN;
            else
                nAnimation = m_bRunning && !m_pStats->HasFeat(CSWFeat::FEAT_STEALTH_RUN) ?
                    CREATURE_ANIMATION_SPECIAL_WALK : CREATURE_ANIMATION_RUN;
            m_bDriveRunning = 1;
            fDriveSpeed = m_pAppearance->m_fDriveAnimRun;
            fAnimationSpeed = m_fSWAnimationSpeed /
                (fDriveSpeed / (GetAnimationLength(nAnimation) * 0.001f));
            bTransition = TRUE;
            break;
        case 0:
            if (m_bInParty && IsInjured() &&
                (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode !=
                     CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED ||
                 this != g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0)))
                nAnimation = CREATURE_ANIMATION_INJURED_WALK;
            else
                nAnimation = m_bRunning && !m_pStats->HasFeat(CSWFeat::FEAT_STEALTH_RUN) ?
                    CREATURE_ANIMATION_SPECIAL_WALK : CREATURE_ANIMATION_WALK;
            m_bDriveRunning = 0;
            fDriveSpeed = m_pAppearance->m_fDriveAnimWalk;
            fAnimationSpeed = m_fSWAnimationSpeed /
                (fDriveSpeed / (GetAnimationLength(nAnimation) * 0.001f));
            bTransition = TRUE;
            break;
        }

        if (m_nFollowAnimation == CREATURE_ANIMATION_DRIVE_NO_TRANSITION)
            bTransition = FALSE;
        m_fAnimationSpeed = fAnimationSpeed;
        m_nFollowAnimation = nAnimation;
        SetAnimation(nAnimation, bTransition, 0);
    }
    else if (m_fSWAnimationSpeed == 0.0f && m_fSWTargetAnimationSpeed < 0.0f)
    {
        m_nFollowAnimation = CREATURE_ANIMATION_DRIVE_SIDEWAYS_REVERSE;
        float fReverseSpeed = -1.0f / fDriveSpeed;
        m_fAnimationSpeed = fReverseSpeed * m_fSWTargetAnimationSpeed;
        SetAnimation(CREATURE_ANIMATION_DRIVE_SIDEWAYS_REVERSE, 0, 0);
    }
    else if (m_fSWAnimationSpeed == 0.0f && m_fSWTargetAnimationSpeed > 0.0f)
    {
        m_nFollowAnimation = CREATURE_ANIMATION_DRIVE_SIDEWAYS;
        m_fAnimationSpeed = m_fSWTargetAnimationSpeed / fDriveSpeed;
        SetAnimation(CREATURE_ANIMATION_DRIVE_SIDEWAYS, 0, 0);
    }
    else if (m_fSWAnimationSpeed < 0.0f && m_fSWTargetAnimationSpeed > 0.0f)
    {
        m_nFollowAnimation = CREATURE_ANIMATION_DRIVE_DIAGONAL_REVERSE;
        float fReverseSpeed = -1.0f / fDriveSpeed;
        m_fAnimationSpeed = fReverseSpeed * m_fSWTargetAnimationSpeed;
        SetAnimation(CREATURE_ANIMATION_DRIVE_DIAGONAL_REVERSE, 0, 0);
    }
    else if (m_fSWAnimationSpeed < 0.0f && m_fSWTargetAnimationSpeed < 0.0f)
    {
        m_nFollowAnimation = CREATURE_ANIMATION_DRIVE_DIAGONAL;
        m_fAnimationSpeed = m_fSWTargetAnimationSpeed / fDriveSpeed;
        SetAnimation(CREATURE_ANIMATION_DRIVE_DIAGONAL, 0, 0);
    }
    else if (m_fSWAnimationSpeed < 0.0f && m_fSWTargetAnimationSpeed == 0.0f)
    {
        m_nFollowAnimation = CREATURE_ANIMATION_RUN;
        m_fAnimationSpeed = m_fSWAnimationSpeed / fDriveSpeed;
        SetAnimation(CREATURE_ANIMATION_RUN, 0, 0);
    }
    else
    {
        m_fAnimationSpeed = 1.0f;
        unsigned short nAnimation = GetPauseReadyAnimation();
        if (nAnimation == CREATURE_ANIMATION_COMBAT_READY ||
            nAnimation == CREATURE_ANIMATION_INJURED_IDLE ||
            g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode ==
                CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED ||
            (nAnimation == CREATURE_ANIMATION_LOOPING_PAUSE &&
             !AnimationPause(m_nCurrentAnimation)))
        {
            m_nFollowAnimation = nAnimation;
            SetAnimation(m_nFollowAnimation, 0, 0);
        }
    }
}
// PC 0x00663070 GOG 0x00662E80 Xbox 0x00042260
void CSWCCreature::FollowAnimationUpdate()
{
    if (GetServerCreature() != NULL &&
        (GetServerCreature()->GetDeadTemp() ||
         GetServerCreature()->GetDead() ||
         GetServerCreature()->IsDebilitated(FALSE)))
        return;

    BOOL bSetAnimation = TRUE;
    int nIndex = g_pAppManager->m_pClientExoApp->GetSWParty()->GetIndex(m_nId);
    if (nIndex == 1 || nIndex == 2)
    {
#ifdef _XBOX
        CSWParty* pXboxParty = g_pAppManager->GetClientExoApp()->GetSWParty();
        EXOXBOXASSERT(nIndex >= 0 && nIndex < 3);
        CSWPartyMemberData* pFollowData = &pXboxParty->m_aPartyMemberData[nIndex];
#else
        CSWPartyMemberData* pFollowData =
            &g_pAppManager->GetClientExoApp()->GetSWParty()->m_aPartyMemberData[nIndex];
#endif
        float fSpeed = pFollowData->m_fSpeed;
        float fWalkThreshold = m_fDriveSpeed;
        fWalkThreshold *= DriveWalkThreshold;
        float fAnimationSpeed = 0.0f;
        float fRunDistance;
        float fWalkDistance;
        fWalkDistance = m_pAppearance->m_fDriveAnimWalk * 1000.0f;
        fRunDistance = m_pAppearance->m_fDriveAnimRun * 1000.0f;
        int nAnimation;

        if (fSpeed <= SWCCREATURE_FOLLOW_SPEED_EPSILON)
        {
            if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState &&
                AnimationDialog(m_nCurrentAnimation))
            {

                bSetAnimation = FALSE;
            }
            else
            {
                nAnimation = GetPauseReadyAnimation();
                fAnimationSpeed = 1.0f;
            }
        }
        else
        {
            if (fSpeed >= fWalkThreshold)
            {
                if (m_bInParty && IsInjured() &&
                    (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode !=
                         CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED ||
                     this != g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0)))
                    nAnimation = CREATURE_ANIMATION_INJURED_RUN;
                else
                    nAnimation = (m_bRunning && !m_pStats->HasFeat(CSWFeat::FEAT_STEALTH_RUN)) ?
                        CREATURE_ANIMATION_SPECIAL_WALK : CREATURE_ANIMATION_RUN;
                fAnimationSpeed = fSpeed / (fRunDistance / (GetAnimationLength(nAnimation) * 0.001f));
            }
            else
            {
                if (m_bInParty && IsInjured() &&
                    (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode !=
                         CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED ||
                     this != g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0)))
                    nAnimation = CREATURE_ANIMATION_INJURED_WALK;
                else
                    nAnimation = (m_bRunning && !m_pStats->HasFeat(CSWFeat::FEAT_STEALTH_RUN)) ?
                        CREATURE_ANIMATION_SPECIAL_WALK : CREATURE_ANIMATION_WALK;
                fAnimationSpeed = fSpeed / (fWalkDistance / (GetAnimationLength(nAnimation) * 0.001f));
            }
        }

        m_fAnimationSpeed = fAnimationSpeed;
        m_nFollowAnimation = nAnimation;
        if (bSetAnimation)
            SetAnimation(nAnimation, 0, 0);
        RotateCreatureToOrientation(pFollowData->m_vFacing);
    }
}
// PC 0x00663360 GOG 0x00663170 Xbox 0x00042590
int CSWCCreature::CheckFeat(int nFeat1, int nFeat2, int nFeat3)
{
    int nFeat = -1;
    CSWSCreature* pServerCreature = GetServerCreature();
    if (pServerCreature != NULL && pServerCreature->m_pStats != NULL)
    {
        if (pServerCreature->m_pStats->HasFeat(nFeat1))
            nFeat = nFeat1;
        else if (pServerCreature->m_pStats->HasFeat(nFeat2))
            nFeat = nFeat2;
        else
        {
            CSWSCreatureStats* pStats = pServerCreature->m_pStats;
            if (pStats->HasFeat(nFeat3))
                nFeat = nFeat3;
        }
    }
    else
    {
        if (m_pStats->HasFeat(nFeat1))
            nFeat = nFeat1;
        else if (m_pStats->HasFeat(nFeat2))
            nFeat = nFeat2;
        else if (m_pStats->HasFeat(nFeat3))
            nFeat = nFeat3;
    }
    return nFeat;
}

#ifdef _XBOX
#include "exoinput.h"
#endif
// PC 0x00663420 GOG 0x00663230 Xbox 0x00042680
void CSWCCreature::ActionSwapImplant(int nAction)
{
    CExoString sCurrentImplant("CANDEROUS_CUR_IMPLANT");
    CExoString sPreviousImplant("CANDEROUS_P_IMPLANT");
    char nImplant = 0;
    g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->GetValueNumber(
        sCurrentImplant, nImplant);
    g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->SetValueNumber(
        sPreviousImplant, nImplant);
    char nNewImplant;
    unsigned long nStrRef;
    BOOL bValid = TRUE;
    switch (nAction)
    {
    case ACTION_SWAP_IMPLANT_REGEN:
        nNewImplant = CANDEROUS_IMPLANT_REGEN;
        nStrRef = STRREF_IMPLANT_REGEN;
        break;
    case ACTION_SWAP_IMPLANT_STR:
        nNewImplant = CANDEROUS_IMPLANT_STR;
        nStrRef = STRREF_IMPLANT_STR;
        break;
    case ACTION_SWAP_IMPLANT_END:
        nNewImplant = CANDEROUS_IMPLANT_END;
        nStrRef = STRREF_IMPLANT_END;
        break;
    case ACTION_SWAP_IMPLANT_AGI:
        nNewImplant = CANDEROUS_IMPLANT_AGI;
        nStrRef = STRREF_IMPLANT_AGI;
        break;
    default:
        bValid = FALSE;
        break;
    }
    if (bValid)
    {
        g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->SetValueNumber(
            sCurrentImplant, nNewImplant);
        CExoString sScript("a_swapimplant");
        g_pVirtualMachine->RunScript(&sScript, GetServerCreature()->GetId(), TRUE);
        CGuiInGame* pGui = g_pAppManager->GetClientExoApp()->GetInGameGui();
        CSWGuiMainInterface* pMainInterface = pGui->m_pMainInterface;
        pMainInterface->m_nFormMessage = nStrRef;
        pMainInterface->m_fFormMessageTime = SWCCREATURE_FORM_MESSAGE_DURATION;
    }
}
// PC 0x006635D0 GOG 0x006633E0 Xbox 0x000427F0
void CSWCCreature::ActionMenuSwapImplantRegen(unsigned long nAction, CSWCCreature* pInstigator)
{
    ActionSwapImplant(ACTION_SWAP_IMPLANT_REGEN);
}
// PC 0x006635E0 GOG 0x006633F0 Xbox 0x00042800
void CSWCCreature::ActionMenuSwapImplantStr(unsigned long nAction, CSWCCreature* pInstigator)
{
    ActionSwapImplant(ACTION_SWAP_IMPLANT_STR);
}
// PC 0x006635F0 GOG 0x00663400 Xbox 0x00042810
void CSWCCreature::ActionMenuSwapImplantAgi(unsigned long nAction, CSWCCreature* pInstigator)
{
    ActionSwapImplant(ACTION_SWAP_IMPLANT_AGI);
}
// PC 0x00663600 GOG 0x00663410 Xbox 0x00042820
void CSWCCreature::ActionMenuSwapImplantEnd(unsigned long nAction, CSWCCreature* pInstigator)
{
    ActionSwapImplant(ACTION_SWAP_IMPLANT_END);
}
// PC 0x00663610 GOG 0x00663420 Xbox 0x00042830
BOOL CSWCCreature::LipSync(const CResRef& cLip)
{
    if (!bLipDelayLoaded)
    {
        bLipDelayLoaded = true;
        CExoIni cIni;
        CExoString sValue;
        if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Sound Options", "Lip Delay"))
        {
            fLipDelay = sValue.AsFLOAT();
        }
    }

    CExoString sLip(cLip.GetResRefStr());
    CLIP* pLip = new CLIP;
    if (pLip != NULL)
    {
        if (pLip->LoadLip(sLip))
        {
            int nCount = pLip->GetNumVisemes();
            float fLength = pLip->GetAnimLength();
            float* pfTimes = new float[nCount];
            float* pfVisemes = new float[nCount];
            BOOL bResult = FALSE;

            for (int i = 0; i < nCount; i++)
            {
                pfTimes[i] = pLip->GetTimeIndex(i) * (1.0f / fLength);

                pfVisemes[i] = ((unsigned long)pLip->GetVisemeIndex(i) + 1.0f) *
                               LIP_VISEME_ANIMATION_SCALE;
            }

#ifdef _XBOX

            int nDebugOption = g_pExoInput->GetDebugOption();
            if (nDebugOption == 3)
            {
                fLength *= 2.0f / 3.0f;
            }
            else if (nDebugOption == 1)
            {
                fLength *= 4.0f / 3.0f;
            }
#endif
            if (pfTimes[0] == 0.0f &&
                !(pfTimes[nCount - 1] >= SWCCREATURE_LIPSYNC_END_TIME_MAX) &&
                !(pfTimes[nCount - 1] <= SWCCREATURE_LIPSYNC_END_TIME_MIN))
            {
                for (int j = 0; j < nCount; j++)
                {
                    pfTimes[j] = (pLip->GetTimeIndex(j) + fLipDelay) * (1.0f / fLength);
                }
                pfTimes[nCount - 1] = 1.0f;
                StopLipSync();
                bResult = m_pAnimBase->SetAnimationVisemes(pfTimes, pfVisemes,
                                                          nCount, fLength);
            }

            pLip->UnloadLip();
            delete pLip;
            delete[] pfTimes;
            if (pfVisemes != NULL)
            {
                delete[] pfVisemes;
            }
            return bResult;
        }
        delete pLip;
    }
    return FALSE;
}

// PC 0x0065B710 GOG 0x0065B5C0 Xbox 0x0003B0A0
BOOL CSWCCreature::StopLipSync()
{
    return m_pAnimBase->SetAnimationVisemes(NULL, NULL, 0, 0.0f);
}
// PC 0x0065B730 GOG 0x00693EF0 Xbox 0x00092C60
int CSWCCreature::BarkBubble(OBJECT_ID oidObject, const CExoString& sText,
                             const CResRef& cSound, BOOL bForceVisible)
{
    CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
    pClientExoApp->GetInGameGui()->ShowBarkBubble(oidObject, sText, cSound,
                                                  bForceVisible);
    return 1;
}
#ifndef _XBOX
BOOL CSWCCreature::IsLeaderUsableItem(CSWSItem* pItem, int nSlot,  // PC 0x00663950 GOG 0x00663760
                                    unsigned char nMask)
{
    if (pItem != NULL)
    {
        CSWSCreature* pCreature = GetServerCreature();
        int nRestrictMode = m_pArea->GetServerArea()->GetPlayerRestrictMode();
        if (pCreature == NULL)
            return FALSE;

        CSWItemProperty* pProperty;
        CSWBaseItem* pBaseItem;
        BOOL bUsable;
        if (pItem->m_bPlotObject)
        {
            if ((nMask & USABLE_ITEM_ACTION_MASK_MINES) &&
                pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_MINE)
            {
                bUsable = pItem->GetPropertyByType(&pProperty,
                         CSWItemProperty::ITEM_PROPERTY_TRAP)
                       ? ((unsigned char)pProperty->m_bUseable
                          ? pCreature->m_pStats->GetCanUseSkill(CSWSkill::SKILL_DEMOLITIONS) : FALSE)
                       : TRUE;
                if (!bUsable)
                    return FALSE;
                return pCreature->CanUseItem(pItem, TRUE);
            }
            else
            {
                if (!pItem->GetPropertyByType(&pProperty,
                                              CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM))
                    return FALSE;
                pBaseItem = pItem->GetBaseItem();
                if (pBaseItem != NULL)
                {
                    switch (pBaseItem->m_nItemType)
                    {
                    case CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_12:
                    case CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_13:
                    case CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_20:
                        if (!pCreature->m_pInventory->GetItemInInventory(pItem) ||
                            !(nMask & USABLE_ITEM_ACTION_MASK_OTHER))
                            return FALSE;
                        break;
                    default:
                        if (!(nMask & USABLE_ITEM_ACTION_MASK_OTHER))
                            return FALSE;
                        break;
                    }
                }
                CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(pProperty->m_nSubtype);
                if (pSpell != NULL && pSpell->m_nItemTargeting == CSWSpell::ITEM_TARGETING_PERSONAL)
                    return pCreature->CanUseItem(pItem, TRUE);
            }
        }
        else
        {
            if (nRestrictMode)
                return FALSE;
            if ((nMask & USABLE_ITEM_ACTION_MASK_MINES) &&
                pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_MINE)
            {
                bUsable = pItem->GetPropertyByType(&pProperty,
                         CSWItemProperty::ITEM_PROPERTY_TRAP)
                       ? ((unsigned char)pProperty->m_bUseable
                          ? pCreature->m_pStats->GetCanUseSkill(CSWSkill::SKILL_DEMOLITIONS) : FALSE)
                       : TRUE;
                if (!bUsable)
                    return FALSE;
                return pCreature->CanUseItem(pItem, TRUE);
            }
            else
            {
                if ((nMask & USABLE_ITEM_ACTION_MASK_MEDICAL) &&
                    (pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_STIMULANT ||
                     pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_REPAIR_KIT ||
                     pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_SQUAD_MEDPAC ||
                     pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_MEDPAC))
                {
                    if (pItem->GetPropertyByType(&pProperty,
                            CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM) &&
                        !(unsigned char)pProperty->m_bUseable)
                        return FALSE;
                    if (pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_MEDPAC)
                        return g_pAppManager->GetClientExoApp()->GetSWParty()->PartyHasRace(
                            CSWRace::CRACE_DROID) != FALSE;
                    return g_pAppManager->GetClientExoApp()->GetSWParty()->PartyHasRace(
                        CSWRace::CRACE_HUMAN) != FALSE;
                }
                if (!pItem->GetPropertyByType(&pProperty,
                                              CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM) ||
                    !(unsigned char)pProperty->m_bUseable)
                    return FALSE;
                pBaseItem = pItem->GetBaseItem();
                if (pBaseItem != NULL)
                {
                    switch (pBaseItem->m_nItemType)
                    {
                    case CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_12:
                    case CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_13:
                    case CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_20:
                        if (!pCreature->m_pInventory->GetItemInInventory(pItem) ||
                            !(nMask & USABLE_ITEM_ACTION_MASK_OTHER))
                            return FALSE;
                        break;
                    default:
                        if (!(nMask & USABLE_ITEM_ACTION_MASK_OTHER))
                            return FALSE;
                        break;
                    }
                }
                CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(pProperty->m_nSubtype);
                if (pSpell != NULL && pSpell->m_nItemTargeting == CSWSpell::ITEM_TARGETING_PERSONAL)
                    return pCreature->CanUseItem(pItem, TRUE);
            }
        }
    }
    return FALSE;
}
#endif
// PC 0x00663C20 GOG 0x00663A30 Xbox 0x00042D60
BOOL CSWCCreature::IsHostileUsableItem(CSWSItem* pItem)
{
    if (pItem != NULL && !m_pArea->GetServerArea()->GetPlayerRestrictMode())
    {
        if (pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_HOSTILE_USABLE)
        {
            return TRUE;
        }
        if (pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_HOSTILE_USABLE_49)
        {
            BOOL bUsable = FALSE;
            CSWSCreature* pServerCreature =
                GetServerObject() != NULL ? GetServerObject()->AsSWSCreature() : NULL;
            CSWSItem* pSlotItem = pServerCreature->m_pInventory->GetItemInSlot(
                INVENTORY_SLOT_NECK);
            if (pSlotItem != NULL &&
                pSlotItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_GRENADE_MODIFIER_48)
            {
                bUsable = TRUE;
            }
            else
            {
                pSlotItem = GetServerCreature()->GetInventory()->GetItemInSlot(
                    INVENTORY_SLOT_RIGHTRING);
                if (pSlotItem != NULL &&
                    pSlotItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_GRENADE_MODIFIER_48)
                {
                    bUsable = TRUE;
                }
            }
            return bUsable;
        }
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CSWCCreature::IsFriendlyUsableItem(CSWSItem* pItem)
{
    return FALSE;
}

#ifndef _XBOX
// Dead code: not in the PC executable
BOOL CSWCCreature::HasUsableItems(CSWCCreature* pLeader)
{
    CSWSCreature* pCreature = GetServerCreature();
    if (pCreature == NULL)
    {
        return FALSE;
    }
    int nRestrictMode = pCreature->GetArea()->GetPlayerRestrictMode();
    CItemRepository* pRepository = pLeader->GetServerCreature()->GetItemRepository(TRUE);

    if (pLeader == this && nRestrictMode == 0)
    {
        CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
            m_aoidEquippedItems[EQUIPPED_ITEM_RIGHTRING]);
        if (pItem != NULL && IsLeaderUsableItem(pItem->GetServerItem(), 0, 0xFF))
        {
            return TRUE;
        }
        pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
            m_aoidEquippedItems[EQUIPPED_ITEM_NECK]);
        if (pItem != NULL && IsLeaderUsableItem(pItem->GetServerItem(), 0, 0xFF))
        {
            return TRUE;
        }
        pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
            m_aoidEquippedItems[EQUIPPED_ITEM_ARMS]);
        if (pItem != NULL && IsLeaderUsableItem(pItem->GetServerItem(), 0, 0xFF))
        {
            return TRUE;
        }
    }

    for (unsigned int nItem = 0; nItem < pRepository->m_lstItems.num; nItem++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(nItem);
        if (pLeader == this)
        {
            if (IsLeaderUsableItem(pItem, 0, 0xFF))
            {
                return TRUE;
            }
        }
        else if (IsHostile() && IsHostileUsableItem(pItem))
        {
            return TRUE;
        }
    }
    return FALSE;
}
#endif
// PC 0x00663D00 GOG 0x00663B10 Xbox 0x00042E40
void CSWCCreature::PartyMenuUseItemSelect(OBJECT_ID oidItem, CSWCCreature* pTarget)
{
    int nTargetMember =
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMainInterface->m_nUseItemTargetMember;
    oidItem &= ~OBJECT_LISTTYPE_MASK;
    OBJECT_ID oidServerItem =
        g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidItem);
    if (g_pAppManager->GetClientExoApp()->GetSWParty()->m_nCharacters == 1 ||
        g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidServerItem)->GetBaseItem()->m_nItemType ==
            CSWBaseItem::ITEM_TYPE_SQUAD_MEDPAC)
    {
        CSWCCreature* pMember;
        if (nTargetMember != -1)
            pMember = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(nTargetMember);
        else
            pMember = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
        CSWSCreature* pServerCreature = pMember->GetServerCreature();
        CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidServerItem);
        if (pServerCreature->CanUseItem(pItem, FALSE))
        {
            OBJECT_ID oidCreature = m_nId;
            CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
            if (pMessage != NULL)
            {
                pMessage->SendPlayerToServerInput_UseItem(oidItem, 0, 0, oidCreature, m_vPosition);
            }
        }
        return;
    }
    if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMainInterface->m_bSelectingUseItemTarget)
    {
        if (nTargetMember == -1)
        {
            return;
        }
        OBJECT_ID oidTarget =
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(nTargetMember)->GetId();
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMainInterface->m_bSelectingUseItemTarget = FALSE;
        CSWSCreature* pServerCreature =
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(nTargetMember)->GetServerCreature();
        CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidServerItem);
        if (pServerCreature->CanUseItem(pItem, FALSE))
        {
            PerformUseItem(oidItem, 0, oidTarget,
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(nTargetMember)->m_vPosition);
        }
    }
    else if (g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidServerItem)->GetBaseItem()->m_nItemType ==
             CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_20)
    {
        PerformUseItem(oidItem, 0, m_nId, m_vPosition);
    }
    else
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMainInterface->m_oidUseItemPending = oidItem;
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMainInterface->m_bSelectingUseItemTarget = TRUE;
    }
#ifdef _XBOX
    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMainInterface->m_nUseItemTargetMember = 0;
#else
    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMainInterface->m_nUseItemTargetMember = -1;
#endif
}
void CSWCCreature::PerformUseHostileItem(OBJECT_ID oidItem,  // PC 0x00663F70 GOG 0x00663D80 Xbox 0x000430B0
                                        CSWCCreature* pTarget)
{
    if (pTarget != NULL)
    {
        pTarget->SetCombatMode(TRUE);
    }
    PartyMenuUseItem(oidItem, pTarget);
}
// PC 0x0065B760 GOG 0x0065B5E0 Xbox 0x0003B0C0
void CSWCCreature::PartyMenuUseItem(OBJECT_ID oidItem,
                                    CSWCCreature* pTarget)
{
    OBJECT_ID oidCreature = m_nId;
    oidItem &= ~OBJECT_LISTTYPE_MASK;

    if (pTarget->GetId() != oidCreature)
    {
        CSWCMessage* pMessage = g_pAppManager->m_pClientExoApp->GetSWCMessage();
        if (pMessage != NULL)
        {
            pMessage->SendPlayerToServerInput_UseItem(oidItem, 0, 0,
                                                     oidCreature,
                                                     m_vPosition);
        }
    }
    else
    {
        Vector vTarget;
        CSWCMessage* pMessage = g_pAppManager->m_pClientExoApp->GetSWCMessage();
        if (pMessage != NULL)
        {
            pMessage->SendPlayerToServerInput_UseItem(oidItem, 0, 0,
                                                     oidCreature, vTarget);
        }
    }
}
// PC 0x0065B7E0 GOG 0x0065B660 Xbox 0x0003B140
void CSWCCreature::ActionInitiateDialog(unsigned long nAction,
                                       CSWCCreature* pInstigator)
{
    if (!g_pAppManager->GetClientExoApp()->GetInGameGui()->GetCanClick() ||
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState ||
        m_nCombatState || GetServerObject() == NULL)
        return;

    GetServerObject()->ClearAllActions(TRUE);
    CSWCCreature* pLeader =
        g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
    if (pLeader != NULL && GetServerObject()->m_bDialogFaceSpeaker &&
        GetServerObject()->m_bCommandable)
    {
        Vector vLeaderPosition = pLeader->m_vPosition;
        Vector vPosition = m_vPosition;
        Vector vOrientation = vLeaderPosition - vPosition;
        if (GetServerObject() != NULL)
            GetServerObject()->SetOrientation(vOrientation);
    }
    g_pAppManager->GetClientExoApp()->GetSWCMessage()->
        SendPlayerToServerInput_Dialog(GetObjectId());
    g_pAppManager->GetClientExoApp()->GetInGameGui()->SetGlobalDialogState(1);
}
// PC 0x0065B940 GOG 0x0065B7C0 Xbox 0x0003B2B0
void CSWCCreature::SetAlignmentGoodEvil(short nAlignment)
{
    if (m_pStats != NULL)
    {
        int nValue;
        if (nAlignment >= 0)
        {
            nValue = nAlignment;
            if (nValue > 100)
                nValue = 100;
        }
        else
        {
            nValue = 0;
        }
        m_pStats->m_nGoodEvilAlignment = nValue;
    }
    if (m_pAppearance != NULL)
        m_pAppearance->SetAppearanceAlignment(nAlignment);
}
// PC 0x0065B980 GOG 0x0065B800 Xbox 0x0003B2F0
void CSWCCreature::SetBaseCNPCAlignment(short nAlignment)
{
    if (m_pStats != NULL)
    {
        int nValue;
        if (nAlignment >= -1)
        {
            nValue = nAlignment;
            if (nValue > 100)
            {
                nValue = 100;
            }
        }
        else
        {
            nValue = -1;
        }
        m_pStats->m_nBaseCNPCAlignment = nValue;
    }
}
// PC 0x0065B9C0 GOG 0x0065B840 Xbox 0x0003B330
void CSWCCreature::CGPauseCycle(float fTimeStep, BOOL bInitialize)
{
    if (m_pAnimBase != NULL)
    {
        unsigned char nCreatureType = m_pAnimBase->m_nAnimSet;
        if (nCreatureType == CREATURE_TYPE_UNLIMITED_WIELD)
        {
            CExoString sPause;
            CExoString sGesture;
            float fAnimationTime = 0.0f;
            float fAnimationLength = 0.0f;

            if (bInitialize)
            {
                switch (rand() % CG_PAUSE_COUNT)
                {
                case CG_PAUSE_1: sPause = "pause1"; break;
                case CG_PAUSE_2: sPause = "pause2"; break;
                }
                m_nAmbientPauseDelay = (rand() % 201 + 100) * 100;
                int nStartPercent = rand() % 100;
                CAurObject* pModel = m_pAnimBase->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN);
                if (pModel != NULL)
                {
                    pModel->GetAnimation(sPause.CStr(), &fAnimationTime,
                                        &fAnimationLength);
                    pModel->PlayAnimation(sPause.CStr(), 1.0f, Gob::ANIMATION_FLAG_OUT_OF_PLACE,
                                         nStartPercent * fAnimationLength * 0.01f);
                }
                pModel = m_pAnimBase->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD);
                if (pModel != NULL)
                {
                    pModel->PlayAnimation(sPause.CStr(), 1.0f, Gob::ANIMATION_FLAG_OUT_OF_PLACE,
                                         nStartPercent * fAnimationLength * 0.01f);
                }
            }
            else
            {
                m_nAmbientPauseTimer += (unsigned long)(fTimeStep * 1000.0f);
                if (m_nAmbientPauseTimer >= m_nAmbientPauseDelay)
                {
                    switch (rand() % CG_PAUSE_COUNT)
                    {
                    case CG_PAUSE_1: sPause = "pause1"; break;
                    case CG_PAUSE_2: sPause = "pause2"; break;
                    }
                    switch (rand() % CG_GESTURE_COUNT)
                    {
                    case CG_GESTURE_GREETING: sGesture = "greeting"; break;
                    case CG_GESTURE_HEAD_TURN_LEFT: sGesture = "hturnl"; break;
                    case CG_GESTURE_HEAD_TURN_RIGHT: sGesture = "hturnr"; break;
                    case CG_GESTURE_PAUSE_BORED: sGesture = "pausebrd"; break;
                    case CG_GESTURE_PAUSE_SHORT: sGesture = "pausesh"; break;
                    case CG_GESTURE_PAUSE_3: sGesture = "pause3"; break;
                    }
                    CAurObject* pModel = m_pAnimBase->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN);
                    if (pModel != NULL)
                    {
                        pModel->GetAnimation(sGesture.CStr(), &fAnimationTime,
                                            &fAnimationLength);
                        pModel->AddAnimationFlag(Gob::ANIMATION_FLAG_NO_LOOP);
                        pModel->PlayAnimation(sGesture.CStr(), 1.0f,
                                             Gob::ANIMATION_FLAG_QUEUE | Gob::ANIMATION_FLAG_NO_LOOP, 0.0f);
                        m_nAmbientPauseDelay += (unsigned long)(fAnimationLength * 1000.0f);
                        pModel->PlayAnimation(sPause.CStr(), 1.0f,
                                             Gob::ANIMATION_FLAG_QUEUE | Gob::ANIMATION_FLAG_RESTART, 0.0f);
                    }
                    pModel = m_pAnimBase->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD);
                    if (pModel != NULL)
                    {
                        pModel->AddAnimationFlag(Gob::ANIMATION_FLAG_NO_LOOP);
                        pModel->PlayAnimation(sGesture.CStr(), 1.0f,
                                             Gob::ANIMATION_FLAG_QUEUE | Gob::ANIMATION_FLAG_NO_LOOP, 0.0f);
                        pModel->PlayAnimation(sPause.CStr(), 1.0f,
                                             Gob::ANIMATION_FLAG_QUEUE | Gob::ANIMATION_FLAG_RESTART, 0.0f);
                    }
                    int nDelay = rand() % 201;
                    m_nAmbientPauseTimer = 0;
                    m_nAmbientPauseDelay = (nDelay + 100) * 100;
                }
            }
        }
    }
}
// PC 0x00663FA0 GOG 0x00663DB0 Xbox 0x000430E0
void CSWCCreature::ActionMenuAttack(unsigned long nAction,
                                    CSWCCreature* pInstigator)
{
    BOOL bResult;
    if (g_pAppManager->GetClientExoApp()->GetAttackMashTutorialTimer() > 0)
    {
        bResult = g_pAppManager->GetClientExoApp()->ShowTutorialWindow(
            CClientExoApp::TUTORIAL_ATTACK_MASH, pInstigator->GetObjectId(), GetObjectId(), 0);
        if (bResult)
        {
            return;
        }
    }
    bResult = g_pAppManager->GetClientExoApp()->ShowTutorialWindow(
        CClientExoApp::TUTORIAL_ATTACK, pInstigator->GetObjectId(), GetObjectId(), 0);
    if (bResult)
    {
        return;
    }
    pInstigator->SetCombatMode(TRUE);
    if (pInstigator->m_bInParty)
    {
        int nCharacters =
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetNumCharacters();
        for (int nIndex = 1; nIndex < nCharacters; nIndex++)
        {
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(nIndex)
                ->SetCombatMode(TRUE);
        }
    }
    g_pAppManager->GetClientExoApp()->SetAttackMashTutorialTimer(
        CClientExoApp::ATTACK_MASH_TUTORIAL_DELAY);
    g_pAppManager->GetClientExoApp()->GetSWCMessage()->
        SendPlayerToServerInput_Attack(GetObjectId(), 0);
}
// PC 0x00664080 GOG 0x00663E90 Xbox 0x000431C0
void CSWCCreature::ActionMenuForm(unsigned long nAction, CSWCCreature* pInstigator)
{
    CSWSCreature* pServerCreature = GetServerCreature();
    if (pServerCreature == NULL)
    {
        return;
    }
    pServerCreature->m_nCurrentForm = nAction;
    GetAnimationBase()->m_nCurrentForm = nAction;
    unsigned long nStrRef;
    switch (nAction)
    {
    case CSWSpell::FORM_SABER_I_SHII_CHO:
        nStrRef = STRREF_FORM_SABER_I_SHII_CHO;
        break;
    case CSWSpell::FORM_SABER_II_MAKASHI:
        nStrRef = STRREF_FORM_SABER_II_MAKASHI;
        break;
    case CSWSpell::FORM_SABER_III_SORESU:
        nStrRef = STRREF_FORM_SABER_III_SORESU;
        break;
    case CSWSpell::FORM_SABER_IV_ATARU:
        nStrRef = STRREF_FORM_SABER_IV_ATARU;
        break;
    case CSWSpell::FORM_SABER_V_SHIEN:
        nStrRef = STRREF_FORM_SABER_V_SHIEN;
        break;
    case CSWSpell::FORM_SABER_VI_NIMAN:
        nStrRef = STRREF_FORM_SABER_VI_NIMAN;
        break;
    case CSWSpell::FORM_SABER_VII_JUYO:
        nStrRef = STRREF_FORM_SABER_VII_JUYO;
        break;
    case CSWSpell::FORM_FORCE_I_FOCUS:
        nStrRef = STRREF_FORM_FORCE_I_FOCUS;
        break;
    case CSWSpell::FORM_FORCE_II_POTENCY:
        nStrRef = STRREF_FORM_FORCE_II_POTENCY;
        break;
    case CSWSpell::FORM_FORCE_III_AFFINITY:
        nStrRef = STRREF_FORM_FORCE_III_AFFINITY;
        break;
    case CSWSpell::FORM_FORCE_IV_MASTERY:
        nStrRef = STRREF_FORM_FORCE_IV_MASTERY;
        break;
    default:
        return;
    }
    CSWGuiMainInterface* pMainInterface =
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMainInterface;
    pMainInterface->m_nFormMessage = nStrRef;
    pMainInterface->m_fFormMessageTime = SWCCREATURE_FORM_MESSAGE_DURATION;
}
// PC 0x00664170 GOG 0x00663F80 Xbox 0x000432C0
int CSWCCreature::GetForceShield()
{
    CSWSCreature* pCreature = GetServerCreature();
    int nResult = 0;
    if (pCreature != NULL)
    {
        for (int i = 0; i < pCreature->m_appliedEffects.num; i++)
        {
            CGameEffect* pEffect = pCreature->m_appliedEffects[i];
            if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_FORCESHIELD)
            {
                nResult = pCreature->m_appliedEffects[i]->GetInteger(0);
                break;
            }
            if (pEffect->m_nType > CSWSEffectListHandler::EFFECT_FORCESHIELD)
                break;
        }
    }
    return nResult;
}
// PC 0x0065BD20 GOG 0x0065BBA0 Xbox 0x0003B670
CSWSCreature* CSWCCreature::GetServerCreature()
{
    if (GetServerObject() != NULL)
    {
        CSWSCreature* pCreature = GetServerObject()->AsSWSCreature();
        return pCreature;
    }
    return NULL;
}
// PC 0x0065BD40 GOG 0x0065BBC0 Xbox 0x0003B690
void CSWCCreature::AttachToScene(CAurScene* pScene)
{
    if (m_bInParty &&
        g_pAppManager->m_pClientExoApp->GetMiniGame() != NULL)
    {
        CSWCObject::AttachToScene(NULL);
    }
    else
    {
        CSWCObject::AttachToScene(pScene);
    }
}
// PC 0x0065BD80 GOG 0x0065BC00 Xbox 0x0003B7C0
void CSWCCreature::ActionMenuSelectBehavior(unsigned long nAction, CSWCCreature* pInstigator)
{
    CSWSCreature* pServerCreature = pInstigator->GetServerObject() != NULL
        ? pInstigator->GetServerObject()->AsSWSCreature() : NULL;
    if (pServerCreature != NULL)
    {
        CSWSCreatureStats* pStats = pServerCreature->m_pStats;
        if (pStats != NULL)
        {
            unsigned long nStrRef = 0xFFFFFFFF;
            int nTutorial = TUTORIAL_INVALID;
            switch (nAction)
            {
            case ACTION_BEHAVIOR_AGGRESSIVE:
                nStrRef = STRREF_BEHAVIOR_AGGRESSIVE;
                pStats->m_nAIState = AI_STATE_AGGRESSIVE;
                nTutorial = TUTORIAL_BEHAVIOR_AGGRESSIVE;
                break;
            case ACTION_BEHAVIOR_RANGED:
                nStrRef = STRREF_BEHAVIOR_RANGED;
                pStats->m_nAIState = AI_STATE_RANGED;
                nTutorial = TUTORIAL_BEHAVIOR_RANGED;
                break;
            case ACTION_BEHAVIOR_STATIONARY:
                nStrRef = STRREF_BEHAVIOR_STATIONARY;
                pStats->m_nAIState = AI_STATE_STATIONARY;
                nTutorial = TUTORIAL_BEHAVIOR_STATIONARY;
                break;
            case ACTION_BEHAVIOR_SUPPORT:
                int nClass = GetStats()->GetClass(GetStats()->m_nClassCount - 1);
                if (CSWClass::IsJedi(nClass))
                {
                    nStrRef = STRREF_BEHAVIOR_JEDI_SUPPORT;
                    nTutorial = TUTORIAL_BEHAVIOR_JEDI_SUPPORT;
                }
                else
                {
                    nStrRef = STRREF_BEHAVIOR_GRENADIER;
                    nTutorial = TUTORIAL_BEHAVIOR_GRENADIER;
                }
                pStats->m_nAIState = AI_STATE_SUPPORT;
                break;
            }
            g_pAppManager->m_pClientExoApp->ShowTutorialWindow(
                nTutorial, OBJECT_INVALID, OBJECT_INVALID, 0);
            CSWGuiMainInterface* pMainInterface =
                g_pAppManager->m_pClientExoApp->GetInGameGui()->m_pMainInterface;
            pMainInterface->m_nFormMessage = nStrRef;
            pMainInterface->m_fFormMessageTime = SWCCREATURE_FORM_MESSAGE_DURATION;
        }
    }
}
// PC 0x0065BEC0 GOG 0x0065BD40 Xbox 0x0003B900
void CSWCCreature::ActionMenuSwitchWeapons(unsigned long nAction,
                                           CSWCCreature* pInstigator)
{
    if (m_nWeaponSwitchDelay > 0)
    {
        return;
    }
    CSWSCreature* pServerCreature = GetServerCreature();
    if (pServerCreature != NULL && pServerCreature->GetArea() != NULL &&
        pServerCreature->GetArea()->GetPlayerRestrictMode())
    {
        return;
    }
    BOOL bInstant = FALSE;
    if (nAction == ACTION_SWITCH_WEAPONS_INSTANT)
    {
        bInstant = TRUE;
    }
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    pMessage->SendPlayerToServerInput_SwitchWeapons(m_nId, bInstant);
    m_nWeaponSwitchDelay = SWITCH_WEAPONS_DELAY;
}

// Dead code: not in the PC executable
void CSWCCreature::ActionInitiateCombatMode(unsigned long nAction, CSWCCreature* pInstigator)
{
    g_pAppManager->GetClientExoApp()->SetCombatMode(TRUE);
}
// PC 0x0065BF40 GOG 0x0065BDC0 Xbox 0x0003B980
void CSWCCreature::SetOverrideLightsaberState(BOOL bOverride, BOOL bPowered,
                                               BOOL bShowTransition)
{
    if (bOverride)
    {
#ifdef _XBOX
        CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
            GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND));
        if (pItem != NULL)
            pItem->PowerItem(bPowered, TRUE, bShowTransition, FALSE);

        pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
            GetEquippedItemID(INVENTORY_SLOT_LEFTHAND));
#else
        CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
        CSWCItem* pItem = pClientExoApp->GetItemByGameObjectID(
            GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND));
        if (pItem != NULL)
            pItem->PowerItem(bPowered, TRUE, bShowTransition, FALSE);

        pClientExoApp = g_pAppManager->m_pClientExoApp;
        pItem = pClientExoApp->GetItemByGameObjectID(
            GetEquippedItemID(INVENTORY_SLOT_LEFTHAND));
#endif
        if (pItem != NULL)
            pItem->PowerItem(bPowered, TRUE, bShowTransition, FALSE);
    }
}
// PC 0x0065BFB0 GOG 0x0065BE30
char CSWCCreature::GetTargetInterfaceTargetType(CSWCObject* pTarget)
{
    int nTargetType = TARGET_INTERFACE_INVALID;
    if (pTarget != NULL)
    {
        if (pTarget->AsSWCCreature() != NULL)
        {
            if (pTarget->AsSWCCreature()->IsHostile() ||
                g_pAppManager->m_pClientExoApp->GetTargetChanging())
                nTargetType = TARGET_INTERFACE_HOSTILE;
            else
                nTargetType = TARGET_INTERFACE_FRIENDLY;
        }
        else if (pTarget->AsSWCDoor() != NULL)
            nTargetType = TARGET_INTERFACE_DOOR_OR_CONTAINER;
        else if (pTarget->AsSWCPlaceable() != NULL)
        {
            CSWCPlaceable* pPlaceable = pTarget->AsSWCPlaceable();
            CSWSPlaceable* pServerPlaceable = NULL;
            if (pPlaceable != NULL)
                pServerPlaceable = pPlaceable->GetServerPlaceable();
            if (pServerPlaceable != NULL && pServerPlaceable->m_bHasInventory)
                nTargetType = TARGET_INTERFACE_DOOR_OR_CONTAINER;
            else
                nTargetType = TARGET_INTERFACE_FRIENDLY;
        }
        else if (pTarget->AsSWCTrigger() != NULL)
            nTargetType = TARGET_INTERFACE_TRIGGER;
    }
    else
        nTargetType = TARGET_INTERFACE_INVALID;
    return nTargetType;
}
// PC 0x0065C070 GOG 0x0065BEF0 Xbox 0x0003B9F0
int CSWCCreature::GetInterfaceTargetType(CSWCObject* pTarget)
{
    int nTargetType = INTERFACE_TARGET_NONE;
    if (pTarget != NULL)
    {
        if (pTarget->AsSWCCreature() != NULL)
        {
            if (pTarget->AsSWCCreature()->IsHostile() ||
                g_pAppManager->m_pClientExoApp->GetTargetChanging())
                nTargetType = INTERFACE_TARGET_HOSTILE;
            else
                nTargetType = INTERFACE_TARGET_FRIENDLY;
        }
        else if (pTarget->AsSWCDoor() != NULL)
            nTargetType = INTERFACE_TARGET_DOOR_OR_CONTAINER;
        else if (pTarget->AsSWCPlaceable() != NULL)
        {
            CSWCPlaceable* pPlaceable = pTarget->AsSWCPlaceable();
            CSWSPlaceable* pServerPlaceable = NULL;
            if (pPlaceable != NULL)
                pServerPlaceable = pPlaceable->GetServerPlaceable();
            if (pServerPlaceable != NULL && pServerPlaceable->m_bHasInventory)
                nTargetType = INTERFACE_TARGET_DOOR_OR_CONTAINER;
            else
                nTargetType = INTERFACE_TARGET_FRIENDLY;
        }
        else if (pTarget->AsSWCTrigger() != NULL)
            nTargetType = INTERFACE_TARGET_TRIGGER;
    }
    else
        nTargetType = INTERFACE_TARGET_NONE;
    return nTargetType;
}
// PC 0x0065C130 GOG 0x0065BFB0 Xbox 0x0003BB30
unsigned char CSWCCreature::GetReticlePoint(Vector& vPoint)
{
    unsigned char nResult = RETICLE_POINT_UNAVAILABLE;
    CAurObject* pModel = m_pAnimBase->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN);
    if (pModel != NULL)
    {
        Part* pPart = pModel->GetPart("head_g");
        if (pPart == NULL)
        {
            CAurObject* pHead = m_pAnimBase->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD);
            if (pHead != NULL)
            {
                pPart = pHead->GetPart("head_g");
            }
            if (pPart == NULL)
            {
                pPart = pModel->GetPart("rootdummy");
            }
        }
        if (pPart != NULL)
        {
            Quaternion qOrientation;
            pPart->GetWorld(vPoint, qOrientation);
            CAurCamera* pCamera =
                g_pAppManager->GetClientExoApp()->GetModuleCamera();
            Vector vView = -pCamera->GetOrientation().zdir();
            if (vView * vPoint > vView * pCamera->GetPosition())
            {
                nResult = RETICLE_POINT_IN_FRONT;
            }
            else
            {
                nResult = RETICLE_POINT_BEHIND;
            }
            vPoint = pCamera->MapToScreen(vPoint, true);
            vPoint.m_fX *=
                g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nWidth;
            vPoint.m_fY *=
                g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nHeight;
        }
    }
    return nResult;
}
// PC 0x0065C2E0 GOG 0x0065C160
unsigned char CSWCCreature::GetMenuPoint(Vector& vPoint)
{
    CAurCamera* pCamera = g_pAppManager->GetClientExoApp()->GetModuleCamera();
    Vector vDirection = -pCamera->GetOrientation().zdir();
    vPoint = m_vPosition;

    CSWSCreature* pCreature = GetServerCreature();
    if (pCreature != NULL &&
        (pCreature->m_sTag == "zaalbar" || pCreature->m_sTag == "hk47"))
    {
        vPoint.m_fZ += 2.0f;
    }
    else
    {
        vPoint.m_fZ += 1.75f;
    }

    unsigned char nResult = (vDirection * vPoint > vDirection * pCamera->GetPosition())
        ? MENU_POINT_IN_FRONT : MENU_POINT_BEHIND;
    vPoint = pCamera->MapToScreen(vPoint, true);
    vPoint.m_fX *= g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nWidth;
    vPoint.m_fY *= g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nHeight;
    return nResult;
}
// PC 0x0065C4A0 GOG 0x0065C320 Xbox 0x0003BD70
void CSWCCreature::Setup3DScene(CSWGui3DSceneView& cView,
                               CSWCCreature* pCreature,
                               CSWSCreature* pServerCreature, BOOL bAnimate)
{
    int nAlignment = pCreature != NULL ?
        pCreature->GetStats()->m_nGoodEvilAlignment : GetStats()->m_nGoodEvilAlignment;
    if (g_nHackAlignment != HACK_ALIGNMENT_DISABLED)
        nAlignment = g_nHackAlignment;

    CExoString sAnimation;
    CExoString sAlignmentAnimation;
    if (nAlignment == CSWCCreatureStats::GOOD_EVIL_DARK_SIDE)
        sAlignmentAnimation = "evil";
    else if (nAlignment == CSWCCreatureStats::GOOD_EVIL_LIGHT_SIDE)
        sAlignmentAnimation = "good";
    else
        sAlignmentAnimation.Format("align%d", nAlignment / 5 + 1);

    if (pServerCreature == NULL && g_pAppManager->GetServerExoApp() != NULL)
    {
        pServerCreature = pCreature != NULL ?
            pCreature->GetServerCreature() : GetServerCreature();
    }
    if (pServerCreature != NULL &&
        (pServerCreature->m_sTag == "t3m4" || pServerCreature->m_sTag == "hk47" ||
         pServerCreature->m_sTag == "3cfd"))
        sAnimation = "pause1";
    else if (nAlignment < CSWCCreatureStats::GOOD_EVIL_NEUTRAL_MIN)
        sAnimation = "evil";
    else if (nAlignment >= CSWCCreatureStats::GOOD_EVIL_LIGHT_SIDE_MIN)
        sAnimation = "good";
    else
        sAnimation = "neutral";

    CAurObject* pModel = GetAnimationBase()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN);
    if (pModel != NULL && bAnimate)
        pModel->PlayAnimation(sAnimation.CStr(), 1.0f,
                              Gob::ANIMATION_FLAG_OUT_OF_PLACE, 0.0f);
    pModel = GetAnimationBase()->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD);
    if (pModel != NULL && bAnimate)
        pModel->PlayAnimation(sAnimation.CStr(), 1.0f,
                              Gob::ANIMATION_FLAG_OUT_OF_PLACE, 0.0f);

    pModel = cView.m_cScene.GetModel(0);
    if (pModel != NULL)
    {
        float fLength;
        pModel->GetAnimation((char*)sAlignmentAnimation.CStr(), NULL, &fLength);
        if (fLength != Gob::ANIMATION_LENGTH_NOT_FOUND)
            pModel->PlayAnimation(sAlignmentAnimation.CStr(), 1.0f,
                                  Gob::ANIMATION_FLAG_OUT_OF_PLACE, 0.0f);
        else if (sAnimation.CompareNoCase("pause1"))
        {
            if (nAlignment < CSWCCreatureStats::GOOD_EVIL_NEUTRAL_MIN)
                sAlignmentAnimation = "evil";
            else if (nAlignment >= CSWCCreatureStats::GOOD_EVIL_LIGHT_SIDE_MIN)
                sAlignmentAnimation = "good";
            else
                sAlignmentAnimation = "neutral";
            pModel->PlayAnimation(sAlignmentAnimation.CStr(), 1.0f,
                                  Gob::ANIMATION_FLAG_OUT_OF_PLACE, 0.0f);
        }
        else
            pModel->PlayAnimation(sAnimation.CStr(), 1.0f,
                                  Gob::ANIMATION_FLAG_OUT_OF_PLACE, 0.0f);
        CExoString sCameraHook;
        if (pServerCreature != NULL)
        {
            if (pServerCreature->m_sTag == "t3m4" || pServerCreature->m_sTag == "3cfd")
                sCameraHook = "camerahookt";
            else if (pServerCreature->m_sTag == "hk47")
                sCameraHook = "camerahookh";
            else if (pServerCreature->m_sTag == "zaalbar")
                sCameraHook = "camerahookz";
            else
                sCameraHook = "camerahook";
        }
        else
            sCameraHook = "camerahook";
        if (pModel->GetPart((char*)sCameraHook.CStr()) == NULL)
            sCameraHook = "camerahook";
        CAurCamera* pCamera = cView.m_cScene.m_pCamera;
        pCamera->AttachToObject(pModel, sCameraHook.CStr(), Gob::ATTACH_TRANSLATE);
        cView.m_cScene.m_pCamera->SetViewAngle(22.726f);
        CAurBehaviorAttachTranslate* pNode =
            (CAurBehaviorAttachTranslate*)cView.m_cScene.m_pCamera->GetBehavior(CAurBehavior::TYPE_ATTACH_TRANSLATE);
        if (pNode != NULL)
        {
            pNode->m_nWorldSpace = 1;
            pNode->m_vTranslation = Vector(0.0f, 0.0f, GetHeadHeightOffset());
        }
    }
}
// PC 0x0065C8B0 GOG 0x0065C6C0 Xbox 0x0003C0D0
int CSWCCreature::GetFreeLookVideoEffect()
{
    int nVideoEffect = -1;
    if (GetAppearance() != NULL)
    {
        bool bFailed;
        {
            CExoString sColumn("FreeLookEffect");
            unsigned short nAppearance = GetAppearance()->m_nAppearance;
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pTable = p2DArrays->m_pAppearance;
            bFailed = !pTable->GetINTEntry(nAppearance, sColumn, &nVideoEffect);
        }
        if (bFailed)
            nVideoEffect = -1;
    }
    return nVideoEffect;
}
// PC 0x0065C970 GOG 0x0065C780 Xbox 0x0003C150
void CSWCCreature::UnRegisterCallbacks()
{
    CAurObject* pModel = m_pAnimBase->GetModel(CSWCObject::MODEL_SLOT_DEFAULT);
    if (pModel != NULL)
    {
        for (int nIndex = 0; nIndex < 17; nIndex++)
        {
            if (m_apAnimationCallbacks[nIndex] != NULL)
            {
                pModel->DeregisterCallback(m_apAnimationCallbacks[nIndex]);
            }
        }
    }
}
// PC 0x0065C9B0 GOG 0x0065C7C0 Xbox 0x0003C190
float CSWCCreature::GetDriveAcceleration()
{
    if (m_bRunning && !m_pStats->HasFeat(CSWFeat::FEAT_STEALTH_RUN))
        return SWCCREATURE_RUNNING_DRIVE_ACCELERATION;
    return m_pAppearance->m_fDriveAcceleration;
}
// PC 0x0065C9F0 GOG 0x0065C800 Xbox 0x0003C1D0
int CSWCCreature::LoadRollingFootstepSound()
{
    CExoString sSound;

    if (m_pRollingFootstepSound != NULL)
    {
        delete m_pRollingFootstepSound;
        m_pRollingFootstepSound = NULL;
    }

    int nFootstepType;
    unsigned short nAppearance = GetAppearance()->m_nAppearance;
    if (!g_pRules->Get2DArrays()->m_pAppearance->GetINTEntry(
            nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_FOOTSTEPTYPE, &nFootstepType))
        return 0;

#ifdef _XBOX
    CTwoDimArrays* pXbox2DArrays = g_pRules->Get2DArrays();
    EXOXBOXASSERT(pXbox2DArrays->m_pFootstepSounds);
    C2DA* pFootstepSounds = pXbox2DArrays->m_pFootstepSounds;
#else
    C2DA* pFootstepSounds = g_pRules->Get2DArrays()->m_pFootstepSounds;
#endif
    if (!pFootstepSounds->GetCExoStringEntry(
            nFootstepType, CTwoDimArrays::COL2DA_FOOTSTEPSOUNDS_ROLLING,
            &sSound))
        return 0;

    m_pRollingFootstepSound = new CExoSoundSource(sSound);
    m_pRollingFootstepSound->Set3D(TRUE);

    unsigned char nPriorityGroup;
    if (GetObjectId() ==
        g_pAppManager->GetClientExoApp()->GetPlayerCreatureId())
    {
        nPriorityGroup = CExoSound::PRIORITY_GROUP_PLAYER_FOOTSTEP;
    }
    else
    {
        int nSizeCategory;
        unsigned short nAppearance = GetAppearance()->m_nAppearance;
        g_pRules->Get2DArrays()->m_pAppearance->GetINTEntry(
            nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_SIZECATEGORY, &nSizeCategory);
        if (nSizeCategory == CREATURE_SIZE_TINY ||
            nSizeCategory == CREATURE_SIZE_SMALL ||
            nSizeCategory == CREATURE_SIZE_MEDIUM)
        {
            nPriorityGroup = CExoSound::PRIORITY_GROUP_CREATURE_FOOTSTEP;
        }
        else
        {
            nPriorityGroup = CExoSound::PRIORITY_GROUP_LARGE_CREATURE_FOOTSTEP;
        }
    }

    m_pRollingFootstepSound->SetPriorityGroup(nPriorityGroup);
    m_pRollingFootstepSound->SetLooping(TRUE);
    m_pRollingFootstepSound->SetPosition(m_vPosition, 1.5f);
    {
        CTwoDimArrays* pArrays = g_pRules->Get2DArrays();
        EXOXBOXASSERT(pArrays->m_pFootstepSounds);
        C2DA* pTable = pArrays->m_pFootstepSounds;
        pTable->GetFLOATEntry(
            nFootstepType, CTwoDimArrays::COL2DA_FOOTSTEPSOUNDS_PITCHOFFSET,
            &m_fRollingFootstepPitchOffset);
    }
    m_bRollingFootstepPlaying = FALSE;
    m_bRollingFootstepRunning = FALSE;
    return m_pRollingFootstepSound != NULL;
}
// PC 0x0065CC00 GOG 0x0065CA10 Xbox 0x0003C3C0
void CSWCCreature::PlayRollingFootstepSound(BOOL bRunning)
{
    if (m_pRollingFootstepSound)
    {
        m_pRollingFootstepSound->SetPosition(m_vPosition);

        if (!m_bRollingFootstepPlaying ||
            m_bRollingFootstepRunning != bRunning)
        {
            if (bRunning)
                m_pRollingFootstepSound->SetFixedVariance(
                    m_fRollingFootstepPitchOffset + 1.0f);
            else
                m_pRollingFootstepSound->SetFixedVariance(1.0f);

            m_pRollingFootstepSound->Play();
            m_bRollingFootstepPlaying = TRUE;
            m_bRollingFootstepRunning = bRunning;
        }
    }
}

// Dead code: not in the PC executable
void CSWCCreature::StopRollingFootstepSound()
{
    if (m_pRollingFootstepSound != NULL && m_bRollingFootstepPlaying)
    {
        m_pRollingFootstepSound->Stop();
        m_bRollingFootstepPlaying = FALSE;
        m_bRollingFootstepRunning = FALSE;
    }
}
// PC 0x0065CC80 GOG 0x0065CA90 Xbox 0x0003C440
void CSWCCreature::UpdateRollingFootstepSound()
{
    if (m_pRollingFootstepSound != NULL)
    {
        switch (GetCurrentAnimation())
        {
            case CREATURE_ANIMATION_WALK:
            case CREATURE_ANIMATION_WALK_BACKWARD:
            case CREATURE_ANIMATION_INJURED_WALK:
            case CREATURE_ANIMATION_SPECIAL_WALK:
                PlayRollingFootstepSound(FALSE);
                break;

            case CREATURE_ANIMATION_RUN:
            case CREATURE_ANIMATION_INJURED_RUN:
                PlayRollingFootstepSound(TRUE);
                break;

            default:
                if (m_pRollingFootstepSound != NULL && m_bRollingFootstepPlaying)
                {
                    m_pRollingFootstepSound->Stop();
                    m_bRollingFootstepPlaying = FALSE;
                    m_bRollingFootstepRunning = FALSE;
                }
                break;
        }
    }
}
// PC 0x0065CD90 GOG 0x0065CBA0 Xbox 0x0003C550
void CSWCCreature::SetLockOrientationToObject(OBJECT_ID oidTarget, BOOL bForce)
{
    if (g_pAppManager->m_pServerExoApp != NULL)
    {
        CSWSCreature* pCreature = g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
            g_pAppManager->m_pServerExoApp->ClientToServerObjectId(GetObjectId()));
        if (pCreature == NULL)
        {
            return;
        }
        if (!bForce)
        {
            if (pCreature->GetDead())
            {
                return;
            }
            if (pCreature->GetDeadTemp())
            {
                return;
            }
        }
        m_oidLockTarget = oidTarget;
    }
}
// PC 0x0065CDF0 GOG 0x0065CC00 Xbox 0x0003C5B0
float CSWCCreature::GetLightSaberThrowRate()
{
    if (GetServerCreature() != NULL)
    {
        return GetServerCreature()->m_fLightsaberThrowRate;
    }
    return 37.0f;
}

// Dead code: not in the PC executable
void CSWCCreature::SetLightSaberThrowRate(float fRate)
{
    if (GetServerCreature() != NULL)
    {
        GetServerCreature()->m_fLightsaberThrowRate = fRate;
    }
}
// PC 0x006641E0 GOG 0x00663FF0 Xbox 0x00043330
void CSWCCreature::PerformCombatFeat(unsigned short nFeat, CSWCCreature* pTarget)
{
    CSWCMessage* pMessage = g_pAppManager->m_pClientExoApp->GetSWCMessage();

    if (pMessage != NULL)
    {
        pMessage->SendPlayerToServerInput_Attack(m_nId, nFeat);
    }
    if (pTarget != NULL)
    {
        pTarget->SetCombatMode(TRUE);
    }
}

// Dead code: not in the PC executable
void CSWCCreature::ActionMenuUsePassiveFeat(unsigned long nFeat, CSWCCreature* pTarget)
{
    if (g_pRules->GetFeat((unsigned short)nFeat) != NULL)
    {
        CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
        if (pMessage != NULL)
        {
            pMessage->SendPlayerToServerInput_UseFeat((unsigned short)nFeat, 0, m_nId);
        }
    }
}
// PC 0x0065CE50 GOG 0x0065CC60 Xbox 0x0003C610
void CSWCCreature::SetCombatMode(BOOL bCombatMode)
{
    m_bCombatMode = bCombatMode;
    OBJECT_ID oidCreature = m_nId;
    if (oidCreature == g_pAppManager->m_pClientExoApp->GetPlayerCreatureId())
    {
        g_pAppManager->m_pClientExoApp->SetCombatMode(m_bCombatMode);
    }
}
// PC 0x0065CEB0 GOG 0x0065CCC0 Xbox 0x0003C670
void CSWCCreature::PlayDrawAnimation(unsigned short nValue)
{
    if (g_pAppManager->m_pClientExoApp->GetPausedByCombat())
    {
        m_nDrawAnimation = nValue;
    }
    else
    {
        if (g_pAppManager->m_pClientExoApp->GetPlayerMovementInput())
        {
            GetAnimationBase()->SetOverlayAnimation(
                GetAnimationBase()->ServerToClientAnimation(CREATURE_ANIMATION_OVERLAY_DRAW), TRUE);
            return;
        }
        InsertFireForgetAnimation(nValue, 1500, 1.0f, NULL, 0);
        m_nDrawAnimation = -1;
    }
}
// PC 0x0065CF40 GOG 0x0065CD50
BOOL CSWCCreature::IsStealthCapable()
{
    if (GetServerCreature() != NULL &&
        GetServerCreature()->GetArea()->GetPlayerRestrictMode() == 0 &&
        GetStats()->GetCanUseSkill(CSWSkill::SKILL_STEALTH))
    {
        BOOL bHasStealthDevice = FALSE;
        CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
            GetEquippedItemID(INVENTORY_SLOT_ARMS));
        if (pItem != NULL && pItem->GetBaseItem() != NULL)
        {
            bHasStealthDevice =
                pItem->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_STEALTH_DEVICE;
        }
        pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
            GetEquippedItemID(INVENTORY_SLOT_CREATUREARMOUR));
        if (pItem != NULL && pItem->GetBaseItem() != NULL)
        {
            bHasStealthDevice |=
                pItem->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_STEALTH_DEVICE;
        }
        if (GetServerCreature()->GetStats()->HasFeat(CSWFeat::FEAT_PERSONAL_CLOAKING_SHIELD))
            bHasStealthDevice |= TRUE;
        if (GetServerCreature()->GetStats()->HasSpell(0, CSWSpell::FORCE_POWER_FORCE_CAMOUFLAGE, FALSE) ||
            GetServerCreature()->GetStats()->HasSpell(0, CSWSpell::FORCE_POWER_IMPROVED_FORCE_CAMOUFLAGE, FALSE) ||
            GetServerCreature()->GetStats()->HasSpell(0, CSWSpell::FORCE_POWER_MASTER_FORCE_CAMOUFLAGE, FALSE) ||
            bHasStealthDevice)
            return TRUE;
    }
    return FALSE;
}
#ifndef _XBOX
void CSWCCreature::GetUsableItems(  // PC 0x00668080 GOG 0x00667E20
    CExoArrayList<CSWGuiInterfaceAction>& lstActions, unsigned char nActionMask)
{
    CSWSCreature* pServerCreature = GetServerCreature();
    if (pServerCreature != NULL)
    {
        if (pServerCreature->GetArea()->GetPlayerRestrictMode() == 0)
        {
            CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                GetEquippedItemID(INVENTORY_SLOT_RIGHTRING));
            if (pItem != NULL)
            {
                CSWSItem* pServerItem = pItem->GetServerItem();
                CreateUsableItemEntry(lstActions, pServerItem, TRUE, nActionMask);
            }

            OBJECT_ID oidItem = m_aoidEquippedItems[EQUIPPED_ITEM_NECK];
            pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
            if (pItem != NULL)
            {
                CSWSItem* pServerItem = pItem->GetServerItem();
                CreateUsableItemEntry(lstActions, pServerItem, TRUE, nActionMask);
            }

            oidItem = m_aoidEquippedItems[EQUIPPED_ITEM_ARMS];
            pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
            if (pItem != NULL)
            {
                CSWSItem* pServerItem = pItem->GetServerItem();
                CreateUsableItemEntry(lstActions, pServerItem, TRUE, nActionMask);
            }
        }

        CItemRepository* pRepository = pServerCreature->GetItemRepository(TRUE);
        for (unsigned long i = 0; i < pRepository->m_lstItems.num; i++)
        {
            CSWSItem* pItem = pRepository->ItemListGetItem(i);
            CreateUsableItemEntry(lstActions, pItem, FALSE, nActionMask);
        }
    }
}
#endif
void CSWCCreature::GetHostileItems(  // PC 0x006681A0 GOG 0x00667F40 Xbox 0x000470E0
    CExoArrayList<CSWGuiInterfaceAction>& lstActions, CSWCCreature* pTarget)
{
    CItemRepository* pRepository = GetServerCreature()->GetItemRepository(TRUE);

    for (unsigned long i = 0; i < pRepository->m_lstItems.num; i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        CreateHostileItemEntry(lstActions, pItem, pTarget);
    }
}
// PC 0x00668210 GOG 0x00667FB0 Xbox 0x000470E0
void CSWCCreature::GetHostileItems(
    CExoArrayList<CSWGuiInterfaceAction>& lstActions, CSWCPlaceable* pTarget)
{
    CItemRepository* pRepository = GetServerCreature()->GetItemRepository(TRUE);

    for (unsigned long i = 0; i < pRepository->m_lstItems.num; i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        CreateHostileItemEntry(lstActions, pItem, pTarget);
    }
}
// PC 0x0065D0F0 GOG 0x0065CF00
BOOL CSWCCreature::CanSwapWeapons()
{
    return TRUE;
}
// PC 0x0065D100 GOG 0x0065CF10 Xbox 0x0003C700
int CSWCCreature::GetMatchingEquippedItemCount(CSWSItem* pItem)
{
    int nCount = 0;
    for (int nIndex = 0; nIndex < EQUIPPED_ITEM_COUNT; nIndex++)
    {
        unsigned long nSlot = 1 << nIndex;
        if (nSlot != INVENTORY_SLOT_CREATUREWEAPON1 &&
            nSlot != INVENTORY_SLOT_CREATUREWEAPON2 &&
            nSlot != INVENTORY_SLOT_CREATUREWEAPON3 &&
            nSlot != INVENTORY_SLOT_CREATUREARMOUR)
        {
            CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
            CSWCItem* pEquipped =
                pClientExoApp->GetItemByGameObjectID(GetEquippedItemID(nSlot));
            if (pEquipped != NULL)
            {
                CSWSItem* pServerItem = pEquipped->GetServerItem();
                if (pServerItem != NULL &&
                    pServerItem->GetBaseItemType() == pItem->GetBaseItemType() &&
                    pServerItem->m_nModelVariation == pItem->m_nModelVariation &&
                    pItem->CompareItem(pServerItem))
                {
                    nCount++;
                }
            }
        }
    }
    return nCount;
}
// PC 0x00668280 GOG 0x00668020 Xbox 0x00047420
void CSWCCreature::GetCombatFeatsSkills(
    CExoArrayList<CSWGuiInterfaceAction>& lstActions, CSWCCreature* pTarget)
{
    CSWSCreature* pServerCreature = GetServerCreature();
    if (pServerCreature != NULL &&
        pServerCreature->GetArea()->GetPlayerRestrictMode() == 0)
    {
        OBJECT_ID oidWeapon = GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND);
        CSWCObject* pWeapon;
        CSWBaseItem* pBaseItem;
        int nFeat;
        if (oidWeapon != OBJECT_INVALID &&
            (pWeapon = g_pAppManager->GetClientExoApp()->GetGameObject(oidWeapon)) != NULL &&
            pWeapon->AsSWCItem() != NULL &&
            (pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(
                pWeapon->AsSWCItem()->GetBaseItemType())) != NULL &&
            pBaseItem->m_nRangedWeapon > 0)
        {
            nFeat = CheckFeat(CSWFeat::FEAT_MASTER_POWER_BLAST,
                CSWFeat::FEAT_IMPROVED_POWER_BLAST, CSWFeat::FEAT_POWER_BLAST);
            EnableFeatForMenu(nFeat, lstActions, (PFNMENUACTION)&CSWCCreature::ActionMenuUseAttackFeat, pTarget);
            nFeat = CheckFeat(CSWFeat::FEAT_MULTI_SHOT,
                CSWFeat::FEAT_IMPROVED_RAPID_SHOT, CSWFeat::FEAT_RAPID_SHOT);
            EnableFeatForMenu(nFeat, lstActions, (PFNMENUACTION)&CSWCCreature::ActionMenuUseAttackFeat, pTarget);
            nFeat = CheckFeat(CSWFeat::FEAT_MASTER_SNIPER_SHOT,
                CSWFeat::FEAT_IMPROVED_SNIPER_SHOT, CSWFeat::FEAT_SNIPER_SHOT);
            EnableFeatForMenu(nFeat, lstActions, (PFNMENUACTION)&CSWCCreature::ActionMenuUseAttackFeat, pTarget);
        }
        else
        {
            nFeat = CheckFeat(CSWFeat::FEAT_MASTER_CRITICAL_STRIKE,
                CSWFeat::FEAT_IMPROVED_CRITICAL_STRIKE, CSWFeat::FEAT_CRITICAL_STRIKE);
            EnableFeatForMenu(nFeat, lstActions, (PFNMENUACTION)&CSWCCreature::ActionMenuUseAttackFeat, pTarget);
            nFeat = CheckFeat(CSWFeat::FEAT_WHIRLWIND_ATTACK,
                CSWFeat::FEAT_IMPROVED_FLURRY, CSWFeat::FEAT_FLURRY);
            EnableFeatForMenu(nFeat, lstActions, (PFNMENUACTION)&CSWCCreature::ActionMenuUseAttackFeat, pTarget);
            nFeat = CheckFeat(CSWFeat::FEAT_MASTER_POWER_ATTACK,
                CSWFeat::FEAT_IMPROVED_POWER_ATTACK, CSWFeat::FEAT_POWER_ATTACK);
            EnableFeatForMenu(nFeat, lstActions, (PFNMENUACTION)&CSWCCreature::ActionMenuUseAttackFeat, pTarget);
            nFeat = CheckFeat(CSWFeat::FEAT_SHIELD_BREAKER, -1, -1);
            EnableFeatForMenu(nFeat, lstActions, (PFNMENUACTION)&CSWCCreature::ActionMenuUseAttackFeat, pTarget);
        }
    }
}

#ifndef _XBOX

// Dead code: not in the PC executable
void CSWCCreature::GetFriendlyInterfaceActions(
    CSWCObject* pTarget, int nType,
    CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    int nAction = lstActions.num;
    lstActions.SetSize(nAction + 1);
    lstActions[nAction].m_sName =
        g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRING_DIALOG);
    lstActions[nAction].m_pfnAction =
        (PFNMENUACTION)&CSWCCreature::ActionInitiateDialog;
#ifdef _XBOX
    lstActions[nAction].m_oidTarget = (unsigned long)this;
#else
    lstActions[nAction].m_oidTarget = m_nId;
#endif
    lstActions[nAction].m_nAction = CSWGuiInterfaceAction::ACTION_DIALOG;
    lstActions[nAction].m_resIcon = "i_dialog";
}
#endif
void CSWCCreature::GetHostileInterfaceActions(  // PC 0x00668470 GOG 0x00668210 Xbox 0x000477C0
    CSWCObject* pTarget, int nType,
    CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    CSWSCreature* pCreature = GetServerCreature();
    if (pCreature != NULL && pCreature->GetArea()->GetPlayerRestrictMode() == 0)
    {
        int nAction = lstActions.num;
        lstActions.SetSize(nAction + 1);
        lstActions[nAction].m_sName =
            g_pAppManager->GetClientExoApp()->GetGUIString(CSWGuiInterfaceAction::STRREF_ATTACK);
        lstActions[nAction].m_pfnAction =
            (PFNMENUACTION)&CSWCCreature::ActionMenuAttack;
#ifdef _XBOX
        lstActions[nAction].m_oidTarget = (unsigned long)this;
#else
        lstActions[nAction].m_oidTarget = m_nId;
#endif
        lstActions[nAction].m_nAction = CSWGuiInterfaceAction::ACTION_ATTACK;
        lstActions[nAction].m_resIcon = "i_attack";
    }
}
#ifndef _XBOX
void CSWCCreature::GetTargetActions(CSWCObject* pTarget, int nMenu,  // PC 0x00668580 GOG 0x00668320
                                    CExoArrayList<CSWGuiInterfaceAction>& lActions)
{
    switch (GetInterfaceTargetType(pTarget))
    {
    case INTERFACE_TARGET_DOOR_OR_CONTAINER:
        if (pTarget->AsSWCPlaceable() != NULL)
            pTarget->AsSWCPlaceable()->GetTargetActions(this, nMenu, lActions);
        else if (pTarget->AsSWCDoor() != NULL)
            pTarget->AsSWCDoor()->GetTargetActions(this, nMenu, lActions);
        break;
    case INTERFACE_TARGET_TRIGGER:
        if (pTarget->AsSWCTrigger() != NULL)
            pTarget->AsSWCTrigger()->GetTargetActions(this, nMenu, lActions);
        break;
    case INTERFACE_TARGET_FRIENDLY:
        if (pTarget->AsSWCPlaceable() != NULL)
        {
            if (pTarget->AsSWCPlaceable()->GetServerPlaceable() == NULL)
                break;
            BOOL bHostile = pTarget->AsSWCPlaceable()->IsHostile();
            int nReputation = pTarget->AsSWCPlaceable()->GetServerPlaceable()->GetReputation(
                GetServerObject()->GetId(), FALSE);
            if ((nMenu == 1 || nMenu == 2) &&
                pTarget->AsSWCPlaceable()->IsHostile() &&
                pTarget->AsSWCPlaceable()->GetServerPlaceable()->GetReputation(
                    GetServerObject()->GetId(), FALSE) <=
                    CSWSObject::MAX_HOSTILE_REPUTATION)
            {
                switch (nMenu)
                {
                case 1:
                    GetHostileForcePowers(pTarget, lActions);
                    break;
                case 2:
                    GetHostileItems(lActions, pTarget->AsSWCPlaceable());
                    break;
                }
            }
            else
                pTarget->AsSWCPlaceable()->GetTargetActions(this, nMenu, lActions);
        }
        break;
    case INTERFACE_TARGET_HOSTILE:

        switch (nMenu)
        {
        case 0:
            GetCombatFeatsSkills(lActions, pTarget->AsSWCCreature());
            pTarget->AsSWCCreature()->GetHostileInterfaceActions(this, 0, lActions);
            break;
        case 1:
            GetHostileForcePowers(pTarget, lActions);
            break;
        case 2:
            GetHostileItems(lActions, pTarget->AsSWCCreature());
            break;
        }
        break;
    }
}
// PC 0x006689D0 GOG 0x00668770
void CSWCCreature::GetPersonalActions(
    int nMenu, CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    switch (nMenu)
    {
    case PERSONAL_ACTION_FORCE_POWERS:
        GetSelfForcePowers(lstActions);
        return;
    case PERSONAL_ACTION_MEDICAL_ITEMS:
        GetUsableItems(lstActions, USABLE_ITEM_ACTION_MASK_MEDICAL);
        return;
    case PERSONAL_ACTION_MINES:
        GetUsableItems(lstActions, USABLE_ITEM_ACTION_MASK_MINES);
        return;
    case PERSONAL_ACTION_USABLE_ITEMS:
        GetUsableItems(lstActions, USABLE_ITEM_ACTION_MASK_OTHER);
        return;
    case PERSONAL_ACTION_STANCES:
        GetStances(lstActions, nMenu);
        return;
    case PERSONAL_ACTION_BEHAVIORS:
        GetBehaviors(lstActions);
        return;
    }
}
#endif
// PC 0x00668A50 GOG 0x006687F0 Xbox 0x00048100
void CSWCCreature::DoFootstepVisual(unsigned char nFootstep,
                                   BOOL bUpdateGroundHeight)
{
    CSWCVisualEffect* pEffect = new CSWCVisualEffect(TRUE);
    if (pEffect != NULL)
    {
        CExoString sModel;
        switch (nFootstep)
        {
        case FOOTSTEP_VISUAL_SPLASH: sModel = "fx_step_splash"; break;
        case FOOTSTEP_VISUAL_DUST: sModel = "fx_step_dust"; break;
        case FOOTSTEP_VISUAL_LEAF: sModel = "fx_step_leaf"; break;
        default: return;
        }
        if (pEffect->LoadModel(sModel, MODEL_SLOT_DEFAULT,
                               LOAD_MODEL_FLAG_VISUAL_EFFECT) && m_pArea != NULL)
        {
            Vector vPosition;
            if (m_nCurrentAnimation == CREATURE_ANIMATION_WALK ||
                m_nCurrentAnimation == CREATURE_ANIMATION_WALK_BACKWARD ||
                m_nCurrentAnimation == CREATURE_ANIMATION_RUN ||
                m_nCurrentAnimation == CREATURE_ANIMATION_FOOTSTEP_MOVE_10078 ||
                m_nCurrentAnimation == CREATURE_ANIMATION_FOOTSTEP_MOVE_10079 ||
                m_nCurrentAnimation == CREATURE_ANIMATION_FOOTSTEP_MOVE_10084 ||
                m_nCurrentAnimation == CREATURE_ANIMATION_FOOTSTEP_MOVE_10085 ||
                m_nCurrentAnimation == CREATURE_ANIMATION_FOOTSTEP_MOVE_10086 ||
                m_nCurrentAnimation == CREATURE_ANIMATION_FOOTSTEP_MOVE_10087)
            {
                if (GetModel(MODEL_SLOT_DEFAULT, TRUE))
                {
                    if (nFootstep == FOOTSTEP_VISUAL_SPLASH)
                    {
                        if (m_nCurrentAnimation == CREATURE_ANIMATION_WALK_BACKWARD)
                            vPosition = m_vPosition - m_vOrientation * 0.5f;
                        else
                            vPosition = m_vPosition + m_vOrientation * 0.5f;
                    }
                    else
                    {
                        if (m_nCurrentAnimation == CREATURE_ANIMATION_WALK_BACKWARD)
                            vPosition = m_vPosition - m_vOrientation * 0.1f;
                        else
                            vPosition = m_vPosition + m_vOrientation * 0.1f;
                    }
                    Vector vStart;
                    vStart.m_fX = m_vPosition.m_fX;
                    vStart.m_fY = m_vPosition.m_fY;
                    vStart.m_fZ = m_vPosition.m_fZ + 1.0f;
                    if ((bUpdateGroundHeight ||
                         fabs(m_vPosition.m_fZ - m_fFootstepGroundHeight) > 1.0) &&
                        m_pArea->m_pScene != NULL)
                    {
                        CHitInfo cHitInfo(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
                        Vector vHit;
                        cHitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
                        g_pAppManager->GetClientExoApp()->AddObjectModelDirectlyToIgnoreList(
                            GetObjectId(), &cHitInfo.m_lIgnoreObjects);
                        BOOL bStaticTriMeshParts = hitcheck_static_trimesh_parts;
                        hitcheck_static_trimesh_parts = 1;
                        if (m_pArea->m_pScene->HitCheck(vStart, m_vPosition, &vHit,
                                                       &cHitInfo))
                            m_fFootstepGroundHeight = vHit.m_fZ + 0.01f;
                        else
                            m_fFootstepGroundHeight = m_vPosition.m_fZ + 0.35f;
                        hitcheck_static_trimesh_parts = bStaticTriMeshParts;
                    }
                    if (nFootstep == FOOTSTEP_VISUAL_SPLASH)
                    {
                        Vector vSide = cross(Vector(0.0f, 0.0f, 1.0f), m_vOrientation);
                        if (vSide * vSide > 0.00001f)
                        {
                            vSide = normalize(vSide);
                            if (rand() % 2)
                                vPosition = vPosition + vSide * (float(rand() % 20) * 0.01f);
                            else
                                vPosition = vPosition - vSide * (float(rand() % 20) * 0.01f);
                        }
                        vPosition.m_fZ = m_fFootstepGroundHeight;
                    }
                }
            }
            else
                vPosition = m_vPosition;
            CAurScene* pScene = m_pArea->m_pScene;
            pEffect->AttachToScene(pScene);
            pEffect->m_bDeleteWhenFinished = TRUE;
            pEffect->m_bOneShot = TRUE;
            pEffect->SetPosition(vPosition);
            pEffect->SetOrientation(m_vOrientation);
            pEffect->SetAnimation(VFX_ANIMATION_START);
        }
    }
}
// PC 0x00668F20 GOG 0x00668CC0 Xbox 0x00048600
void CSWCCreature::PlayFootstep()
{
    CExoString sMaterial;
    CExoString sSound;
    float fPitchOffset = 0.0f;
    CSWCArea* pArea = m_pArea;
    if (pArea != NULL)
    {
        int nFootstepType;
        unsigned short nAppearance = GetAppearance()->m_nAppearance;
        g_pRules->Get2DArrays()->m_pAppearance->GetINTEntry(
            nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_FOOTSTEPTYPE,
            &nFootstepType);
        if (!g_pRules->Get2DArrays()->GetFootstepSounds()->GetCExoStringEntry(
                nFootstepType, CTwoDimArrays::COL2DA_FOOTSTEPSOUNDS_ROLLING,
                &sSound))
        {
            BOOL bSilentMove = FALSE;
            if (m_nStealthState == 1)
            {
                nFootstepType = CTwoDimArrays::FOOTSTEP_TYPE_STEALTH;
                CSWSCreature* pServerCreature = GetServerCreature();
                if (pServerCreature != NULL && pServerCreature->m_nSilentMove > 0)
                    bSilentMove = TRUE;
            }
            int nMaterial = pArea->GetSurfaceMaterial(m_vPosition);
            g_pRules->Get2DArrays()->GetSurfaceMaterial()->GetCExoStringEntry(
                nMaterial, CTwoDimArrays::COL2DA_SURFACEMATERIAL_NAME,
                &sMaterial);
            if (sMaterial != "")
                sMaterial = sMaterial + CExoString(rand() % 3);
            g_pRules->Get2DArrays()->GetFootstepSounds()->GetCExoStringEntry(
                nFootstepType, sMaterial, &sSound);
            g_pRules->Get2DArrays()->GetFootstepSounds()->GetFLOATEntry(
                nFootstepType, CTwoDimArrays::COL2DA_FOOTSTEPSOUNDS_PITCHOFFSET,
                &fPitchOffset);
            unsigned char nPriorityGroup;
            if (GetObjectId() ==
                g_pAppManager->GetClientExoApp()->GetPlayerCreatureId())
                nPriorityGroup = CExoSound::PRIORITY_GROUP_PLAYER_FOOTSTEP;
            else
            {
                int nSizeCategory;
                unsigned short nAppearance = GetAppearance()->m_nAppearance;
                g_pRules->Get2DArrays()->m_pAppearance->GetINTEntry(
                    nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_SIZECATEGORY,
                    &nSizeCategory);
                if (nSizeCategory == CREATURE_SIZE_TINY ||
                    nSizeCategory == CREATURE_SIZE_SMALL ||
                    nSizeCategory == CREATURE_SIZE_MEDIUM)
                    nPriorityGroup = CExoSound::PRIORITY_GROUP_CREATURE_FOOTSTEP;
                else
                    nPriorityGroup = CExoSound::PRIORITY_GROUP_LARGE_CREATURE_FOOTSTEP;
            }
            float fMaxDistance;
            float fMinDistance;
            Vector vListener;
            g_pExoSound->GetPriorityGroupDistance(nPriorityGroup,
                                                &fMaxDistance, &fMinDistance);
            g_pExoSound->GetListenerPosition(&vListener);
            float fDistance = magnitude(m_vPosition - vListener);
            if (fDistance > fMinDistance + 2.0f)
                return;
            {
                if (!bSilentMove)
                {
                    g_pExoSound->Play3DOneShotSound(sSound.CStr(), m_vPosition, 0.0f,
                        nPriorityGroup, 0, 0, 0.0f, fPitchOffset);
                }
                if (nFootstepType != CTwoDimArrays::FOOTSTEP_TYPE_NO_VISUAL_6 &&
                    nFootstepType != CTwoDimArrays::FOOTSTEP_TYPE_NO_VISUAL_7)
                {
                    if (nMaterial == CSWRoomSurfaceMesh::SURFACE_MATERIAL_DIRT)
                    {
                        DoFootstepVisual(FOOTSTEP_VISUAL_DUST, FALSE);
                        m_bWetFootstep = FALSE;
                    }
                    else if (nMaterial == CSWRoomSurfaceMesh::SURFACE_MATERIAL_WATER ||
                             nMaterial == CSWRoomSurfaceMesh::SURFACE_MATERIAL_PUDDLES ||
                             nMaterial == CSWRoomSurfaceMesh::SURFACE_MATERIAL_SWAMP ||
                             nMaterial == CSWRoomSurfaceMesh::SURFACE_MATERIAL_MUD)
                    {
                        DoFootstepVisual(FOOTSTEP_VISUAL_SPLASH, !m_bWetFootstep);
                        m_bWetFootstep = TRUE;
                    }
                    else if (nMaterial == CSWRoomSurfaceMesh::SURFACE_MATERIAL_WOOD)
                        DoFootstepAudio(0);
                    else
                        m_bWetFootstep = FALSE;
                }
                DoFootstepRumble(nFootstepType);
            }
        }
    }
}
// PC 0x00669300 GOG 0x006690A0 Xbox 0x000489B0
void CSWCCreature::AnimateFireAndForget()
{
    if (AnimationFireAndForget(m_nCurrentAnimation) == TRUE)
    {
        m_nFireForgetTimeLeft -= m_nTimeDelta;
        if (m_nFireForgetTimeLeft < 0)
        {
            if (AnimationOverlay(m_nCurrentAnimation))
                m_pAnimBase->SetOverlayAnimation(m_nCurrentAnimation, FALSE);
            m_nFireForgetTimeLeft = 0;
            SetAnimation(GetLoopingAnimation(), 0, 0);
        }
    }

    if (AnimationLooping(m_nCurrentAnimation) == TRUE)
    {
        unsigned short nAnimation;
        float fSpeed;
        unsigned long nLength;
        void* pData;
        if (GetTopFireForgetAnimation(&nAnimation, &fSpeed, &nLength, &pData) == TRUE)
        {
            CSWCCombatAttackData* pAttackData = NULL;
            CSWCCombatAttackData* pSpellData = NULL;
            if (AnimationAttack(nAnimation) ||
                nAnimation == CREATURE_ANIMATION_COMBAT_READY)
            {
                pAttackData = (CSWCCombatAttackData*)pData;
                if (pAttackData != NULL)
                    m_apAttackData[0]->Copy(pAttackData);
            }
            if (nAnimation == CREATURE_ANIMATION_FOOTSTEP_1 ||
                nAnimation == CREATURE_ANIMATION_FOOTSTEP_3 ||
                nAnimation == CREATURE_ANIMATION_FOOTSTEP_4 ||
                nAnimation == CREATURE_ANIMATION_FOOTSTEP_2)
            {
                PlayFootstep();
            }
            if (nAnimation == CREATURE_ANIMATION_SPELLCAST_1 ||
                nAnimation == CREATURE_ANIMATION_SPELLCAST_2 ||
                nAnimation == CREATURE_ANIMATION_SPELLCAST_3 ||
                nAnimation == CREATURE_ANIMATION_SPELLCAST_4 ||
                nAnimation == CREATURE_ANIMATION_THROW_SABER_LOOP ||
                nAnimation == CREATURE_ANIMATION_SPELLCAST_11)
            {
                pSpellData = (CSWCCombatAttackData*)pData;
                if (pSpellData != NULL)
                    m_apAttackData[1]->Copy(pSpellData);
            }
            TestAndReEquipweapons(m_nCurrentAnimation, nAnimation);
            m_nCurrentAnimation = nAnimation;
            if (AnimationHideEquippedItems(nAnimation))
                HideEquippedItems(CResRef(), CResRef());

            BOOL bOutOfPlace = FALSE;
            if (m_bOutOfPlace)
            {
                m_bOutOfPlace = FALSE;
                Vector vPosition = m_vPosition;
                Vector vOrientation = m_vOrientation;
                m_pAnimBase->SetPosition(vPosition);
                m_pAnimBase->SetOrientation(vOrientation);
                m_pAnimBase->SetAlwaysRender(FALSE);
                m_pAnimBase->SetInCutscene(FALSE);
                AbortFireForgetAnimation(FALSE);
            }
            if (AnimationPlayOutOfPlace(nAnimation))
            {
                bOutOfPlace = TRUE;
                m_bOutOfPlace = TRUE;
                Vector vPosition;
                Quaternion qOrientation;
                m_pAnimBase->SetPosition(vPosition);
                m_pAnimBase->SetOrientation(qOrientation);
                m_pAnimBase->SetAlwaysRender(TRUE);
                m_pAnimBase->SetInCutscene(TRUE);
                m_bPlayedOutOfPlace = TRUE;
            }
            if (AnimationOverlay(nAnimation))
                m_pAnimBase->SetOverlayAnimation(nAnimation, TRUE);
            else if (!bOutOfPlace)
                m_pAnimBase->SetAnimation(nAnimation, fSpeed,
                    Gob::ANIMATION_FLAG_NO_LOOP, 0);
            else
                m_pAnimBase->SetAnimation(nAnimation, fSpeed,
                    Gob::ANIMATION_FLAG_NO_LOOP | Gob::ANIMATION_FLAG_OUT_OF_PLACE, 0);

            m_nFireForgetTimeLeft = nLength;
            if (pData != NULL)
                PlayHitSound((CSWCCombatAttackData*)pData, TRUE);
            RemoveTopFireForgetAnimation();
            if (pAttackData != NULL)
                delete pAttackData;
            if (pSpellData != NULL)
                delete pSpellData;
        }
    }
}
// PC 0x00669600 GOG 0x006693A0 Xbox 0x00048CB0
void FootstepEvent(CAurObject* pObject, char* sEvent, void* pData)
{
    static_cast<CSWCCreature*>(pData)->PlayFootstep();
}
// PC 0x00669610 GOG 0x006693B0 Xbox 0x00048CC0
void CSWCCreature::AnimationUpdate()
{
    if (AnimationStationary(m_nCurrentAnimation) ||
        GetServerCreature() == NULL ||
        GetServerCreature()->m_nAnimationState != ANIMATION_STATE_MOVING)
    {
        if (m_oidLockTarget != CGameObjectArray::INVALIDOBJID)
            SetDesiredOrientationForLock();

        if (AnimationStationary(m_nCurrentAnimation))
            RotateCreatureToOrientation(m_vDesiredOrientation);
        else
            RotateCreatureToOrientation(m_vMoveOrientation);

        MoveCreatureToPosition(m_vDesiredPosition);
        if (!AnimationStationary(m_nCurrentAnimation))
        {
            int nAnimation = GetLoopingAnimation();
            SetAnimation(nAnimation, 0, 0);
        }

        AnimateFireAndForget();

        if (m_nCurrentAnimation == CREATURE_ANIMATION_COMBAT_READY &&
            m_nReadyAnimationState != READY_ANIMATION_STATE_ATTACK &&
            m_nReadyAnimationState != READY_ANIMATION_STATE_3 &&
            m_nReadyAnimationState != READY_ANIMATION_STATE_CAST_SPELL &&
            m_nCombatState != COMBAT_STATE_ACTIVE)
        {
            SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE, 0, 0);
        }

        if (AnimationPause(m_nCurrentAnimation) &&
            (m_nReadyAnimationState == READY_ANIMATION_STATE_ATTACK ||
             m_nReadyAnimationState == READY_ANIMATION_STATE_3 ||
             m_nReadyAnimationState == READY_ANIMATION_STATE_CAST_SPELL))
        {
            SetAnimation(CREATURE_ANIMATION_COMBAT_READY, 0, 0);
        }

        if (AnimationPause(m_nCurrentAnimation) &&
            m_nCurrentAnimation != CREATURE_ANIMATION_FIREFORGET_CHOKE)
        {
            OBJECT_ID oidObject = m_nId;
            CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
            if (!pServer->IsInjured(oidObject))
                return;
            if (g_pAppManager->m_pClientExoApp->GetClientOptions()->m_nCameraMode !=
                    CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED ||
                this != g_pAppManager->m_pClientExoApp->GetSWParty()->GetCharacter(0))
            {
                SetAnimation(CREATURE_ANIMATION_INJURED_IDLE, 0, 0);
            }
        }
    }
}
// PC 0x006697D0 GOG 0x00669570 Xbox 0x00048E80
void CSWCCreature::RegisterCallbacks()
{
    CAurObject* pModel = m_pAnimBase->GetModel(CSWCObject::MODEL_SLOT_DEFAULT);
    if (pModel != NULL)
    {
        m_apAnimationCallbacks[CALLBACK_FOOTSTEP] = pModel->RegisterCallBack(
            FootstepEvent, "snd_Footstep", this, SWCCREATURE_FOOTSTEP_CALLBACK_DELAY, false);
        m_apAnimationCallbacks[CALLBACK_HIT] = pModel->RegisterCallBack(
            HitEvent, "hit", m_apAttackData[0], AUR_CALLBACK_LONG_DELAY, false);
        m_apAnimationCallbacks[CALLBACK_HIT_GROUND] = pModel->RegisterCallBack(
            HitGroundEvent, "snd_hitground", this, AUR_CALLBACK_LONG_DELAY, false);
        m_apAnimationCallbacks[CALLBACK_SWING_SHORT] = pModel->RegisterCallBack(
            SwingShortEvent, "SwingShort", this, AUR_CALLBACK_LONG_DELAY, false);
        m_apAnimationCallbacks[CALLBACK_SWING_LONG] = pModel->RegisterCallBack(
            SwingLongEvent, "SwingLong", this, AUR_CALLBACK_LONG_DELAY, false);
        m_apAnimationCallbacks[CALLBACK_SWING_TWIRL] = pModel->RegisterCallBack(
            SwingTwirlEvent, "SwingTwirl", this, AUR_CALLBACK_LONG_DELAY, false);
        m_apAnimationCallbacks[CALLBACK_HIT_CLASH] = pModel->RegisterCallBack(
            HitClashEvent, "Clash", this, AUR_CALLBACK_LONG_DELAY, false);
        m_apAnimationCallbacks[CALLBACK_HIT_CONTACT] = pModel->RegisterCallBack(
            HitContactEvent, "Contact", this, AUR_CALLBACK_LONG_DELAY, false);
        m_apAnimationCallbacks[CALLBACK_HIT_PARRY] = pModel->RegisterCallBack(
            HitParryEvent, "HitParry", this, AUR_CALLBACK_LONG_DELAY, false);
        m_apAnimationCallbacks[CALLBACK_BLUR_START] = pModel->RegisterCallBack(
            Blur, "blur_start", this, AUR_CALLBACK_LONG_DELAY, false);
        m_apAnimationCallbacks[CALLBACK_BLUR_END] = pModel->RegisterCallBack(
            Unblur, "blur_end", this, AUR_CALLBACK_LONG_DELAY, false);
        m_apAnimationCallbacks[CALLBACK_DONE_ATTACK_01] = pModel->RegisterCallBack(
            Unblur, "doneattack01", this, AUR_CALLBACK_LONG_DELAY, false);
        m_apAnimationCallbacks[CALLBACK_DONE_ATTACK_02] = pModel->RegisterCallBack(
            Unblur, "doneattack02", this, AUR_CALLBACK_LONG_DELAY, false);
        m_apAnimationCallbacks[CALLBACK_GET_PERSONAL_RADIUS] = pModel->RegisterCallBack(
            ::GetPersonalRadius, "GetPersonalRadius", this, AUR_CALLBACK_LONG_DELAY, false);
        m_apAnimationCallbacks[CALLBACK_GET_CREATURE_RADIUS] = pModel->RegisterCallBack(
            ::GetCreatureRadius, "GetCreatureRadius", this, AUR_CALLBACK_LONG_DELAY, false);
        m_apAnimationCallbacks[CALLBACK_GET_PATH] = pModel->RegisterCallBack(
            ::GetPath, "GetPath", this, AUR_CALLBACK_LONG_DELAY, false);
    }
}
// PC 0x006699F0 GOG 0x00669790 Xbox 0x000490A0
void CSWCCreature::AIUpdate()
{
    unsigned long nTimer = g_pExoBase->m_pcExoTimers->GetLowResolutionTimer();
    if (m_nWeaponSwitchDelay != -1)
    {
        m_nWeaponSwitchDelay += m_nLastAIUpdateTime - nTimer;
        if (m_nWeaponSwitchDelay < 0)
            m_nWeaponSwitchDelay = 0;
    }
    m_nLastAIUpdateTime = nTimer;

    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    unsigned long nTime, nDay, nDeltaTime, nDeltaDay;
    pClient->GetActiveTimer(GetId())->GetWorldTime(&nDay, &nTime);
    pClient->GetWorldTimer()->SubtractWorldTimes(nDay, nTime,
        m_nLastUpdateDay, m_nLastUpdateTime, &nDeltaDay, &nDeltaTime);
    m_nTimeDelta = nDeltaTime;

    if (m_nFeedbackTime != 0)
    {
        if (m_nFeedbackTime > m_nTimeDelta)
            m_nFeedbackTime -= m_nTimeDelta;
        else
            m_nFeedbackTime = 0;
    }

    if (m_nDrawAnimation != CREATURE_ANIMATION_CURRENT &&
        !g_pAppManager->GetClientExoApp()->GetPausedByCombat())
        PlayDrawAnimation(m_nDrawAnimation);

    if (m_pAnimBase != NULL)
    {
        if (m_nCurrentAnimation == CREATURE_ANIMATION_LOOPING_PAUSE)
        {
            m_nAmbientPauseTimer += m_nTimeDelta;
            if (m_nAmbientPauseTimer >= m_nAmbientPauseDelay &&
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState == 0)
            {
                int nAnimation;
                if (m_pAnimBase->m_nAnimSet == 1)
                {
                    switch (rand() % 7)
                    {
                    case 0: nAnimation = 10053; break;
                    case 1: nAnimation = 10054; break;
                    case 2: nAnimation = 10055; break;
                    case 3: nAnimation = 10056; break;
                    default: nAnimation = 10147; break;
                    }
                }
                else
                {
                    switch (rand() % 5)
                    {
                    case 0: nAnimation = 10053; break;
                    case 1: nAnimation = 10054; break;
                    default: nAnimation = 10147; break;
                    }
                }
                AddFireForgetAnimation(nAnimation, &nAnimation);
                m_nAmbientPauseTimer = 0;

                m_nAmbientPauseDelay = 5000 * (rand() % 4 + 3);
            }
        }
        else
            m_nAmbientPauseTimer = 0;
    }

    UpdatePopUpBubble();

    if (!g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bShotCameraInitialized &&
        m_nMode == MODE_SWDRIVE && !IsDriveAnimationBlocked())
    {
        CClientExoApp* pDriveClient = g_pAppManager->GetClientExoApp();
        if (!pDriveClient->GetInGameGui()->IsInDialog(pDriveClient->GetPlayerCreatureId()))
        {
            AnimateFireAndForget();
            DriveAnimationUpdate();
        }
        else
            AnimationUpdate();
    }
    else if (m_bInParty)
    {
        int nIndex = g_pAppManager->GetClientExoApp()->GetSWParty()->GetIndex(GetId());
#ifdef _XBOX
        if (nIndex == 1 || nIndex == 2)
        {
            g_pAppManager->GetClientExoApp()->GetSWParty();
            EXOXBOXASSERT(nIndex >= 0 && nIndex < 3);
        }
#else
        if (nIndex == 1 || nIndex == 2)
            g_pAppManager->GetClientExoApp()->GetSWParty();
#endif
        CSWSCreature* pFollowingCreature;
        if (m_bInParty && (pFollowingCreature = GetServerCreature()) != NULL &&
            pFollowingCreature->GetCurrentlyFollowingLeader())
        {
            AnimateFireAndForget();
            FollowAnimationUpdate();
#ifndef _XBOX
            MoveCreatureToPosition(m_vDesiredPosition);
#endif
        }
        else
            AnimationUpdate();
    }
    else
        AnimationUpdate();

    if (GetId() != OBJECT_INVALID && m_pAnimBase != NULL &&
        GetId() == g_pAppManager->GetClientExoApp()->GetPlayerCreatureId())
        m_pAnimBase->Lean();

    if (!m_bOutOfPlace)
    {
        if ((m_pArea != NULL && m_pArea->GetIsObjectCorpse(GetId()) == TRUE) ||
            (GetServerCreature() != NULL &&
             (GetServerCreature()->GetDead() == TRUE || GetServerCreature()->GetDeadTemp() == TRUE)))
        {
            Vector vNormal = g_pAppManager->GetServerExoApp()->GetNormalOfPoint(m_vPosition);
            float fPitch = Pitch(vNormal);
            if (fPitch <= SWCCREATURE_CORPSE_GROUND_PITCH_MAX &&
                fPitch >= SWCCREATURE_CORPSE_GROUND_PITCH_MIN)
                GetAnimationBase()->SetGroundTilt(vNormal, m_vOrientation);
            else
                GetAnimationBase()->SetGroundTilt(zaxis, m_vOrientation);
        }
        else if (m_pAppearance->m_bGroundTilt)
        {
            Vector vNormal = g_pAppManager->GetServerExoApp()->GetNormalOfPoint(m_vPosition);
            if (Pitch(vNormal) > SWCCREATURE_GROUND_PITCH_MIN)
                GetAnimationBase()->SetGroundTilt(vNormal, m_vOrientation);
            else
                GetAnimationBase()->SetGroundTilt(zaxis, m_vOrientation);
        }
        else
            GetAnimationBase()->SetGroundTilt(zaxis, m_vOrientation);
    }

    HandleConjuringCreature();
    UpdateVisualEffectsList();
    if (m_nCombatState == COMBAT_STATE_ACTIVE)
    {
        CSWSCreature* pServerCreature = GetServerCreature();
        if (pServerCreature != NULL && pServerCreature->GetCurrentHitPoints() > 0)
        {
            CSWInventory* pInventory = pServerCreature->m_pInventory;
            if (pInventory != NULL)
            {
                CSWSItem* pRightItem = pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
                CSWSItem* pLeftItem = pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
                if (pRightItem != NULL)
                    pRightItem->PowerItem(TRUE, FALSE, TRUE);
                if (pLeftItem != NULL)
                    pLeftItem->PowerItem(TRUE, FALSE, TRUE);
            }
        }
    }
    g_pAppManager->GetClientExoApp()->GetActiveTimer(GetId())->GetWorldTime(&nDay, &nTime);
    m_nLastUpdateDay = nDay;
    m_nLastUpdateTime = nTime;

    if (m_pLoopingSound != NULL && !m_bLoopingSoundPlaying)
    {
        m_pLoopingSound->SetPosition(m_vPosition, 1.5f);
        m_pLoopingSound->Set3D(TRUE);
        m_pLoopingSound->Play();
        m_bLoopingSoundPlaying = TRUE;
    }

    m_nWeaponCheckTimer -= m_nTimeDelta;
    if (m_nWeaponCheckTimer <= 0)

        m_nWeaponCheckTimer = 6000;
    m_nWeaponOverlayTimer -= m_nTimeDelta;
    if (m_nWeaponOverlayTimer <= 0)
    {
        m_nWeaponOverlayTimer = SWCCREATURE_WEAPON_OVERLAY_INTERVAL;
        ComputeWeaponOverlays(TRUE, TRUE);
    }

    if (enablemodelrequest)
    {
        g_pAppManager->GetClientExoApp()->GetModule();
        if (m_nCameraFollowDelay > 0)
        {
            if (m_nCameraFollowDelay == 1)
                m_nCameraFollowDelay = 0;
            if (m_nCameraFollowDelay <= m_nTimeDelta)
                ForceAppearanceUpdate();
            else
                m_nCameraFollowDelay -= m_nTimeDelta;
        }
        ReAttachCamera();
    }

    if (FadeObject())
    {
        CClientAIMaster* pAIMaster = g_pAppManager->GetClientExoApp()->GetClientAIMaster();
        pAIMaster->m_lstObjects.RemoveObject(this);
        CGameObject* pObject;
        if (g_pAppManager->GetClientExoApp()->GetGameObjectArray()->Delete(GetId(), &pObject) ==
            CGameObjectArray::SUCCESS && pObject != NULL)
        {
            delete this;
            return;
        }
    }

    UpdateFloatyText();
    if ((m_nFadeState == FADE_STATE_VISIBLE &&
         g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCreatureWindMode ==
             CClientOptions::WIND_ALL) ||
        (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCreatureWindMode ==
             CClientOptions::WIND_PLAYER &&
         g_pAppManager->GetClientExoApp()->GetPlayerCreatureId() == GetId()))
        SetWind(TRUE, creaturewindintensity);
    else
        SetWind(FALSE, 0.0f);

    if (m_pAnimBase != NULL)
        m_pAnimBase->UpdateSound(GetId() == g_pAppManager->GetClientExoApp()->GetPlayerCreatureId());
    UpdateRollingFootstepSound();
}
// PC 0x0066A100 GOG 0x00669EA0 Xbox 0x000497A0
BOOL CSWCCreature::LoadModel(const CResRef& cModel, unsigned char nModel,
                          unsigned char nAnimType)
{
    if (m_pPendingAnimBase != NULL)
    {
        if (m_pAnimBase != NULL)
        {
            delete m_pAnimBase;
            m_pAnimBase = NULL;
        }
        m_pAnimBase = m_pPendingAnimBase;
        m_pPendingAnimBase = NULL;
        m_fSpeedFactor = m_fPendingSpeedFactor;
        m_fPendingSpeedFactor = 0.0f;
    }

    if (m_pAnimBase == NULL || m_pAnimBase->m_nAnimationType != nAnimType)
    {
        if (m_pAnimBase != NULL)
        {
            delete m_pAnimBase;
            m_pAnimBase = NULL;
        }
        switch (nAnimType)
        {
        case CSWCAnimBase::ANIMATION_TYPE_BASE:
            m_pAnimBase = new CSWCAnimBase;
            break;
        case CSWCAnimBase::ANIMATION_TYPE_TAIL_WINGS:
            m_pAnimBase = new CSWCAnimBaseTW;
            break;
        case CSWCAnimBase::ANIMATION_TYPE_HEAD:
            m_pAnimBase = new CSWCAnimBaseHead;
            break;
        case CSWCAnimBase::ANIMATION_TYPE_WIELD:
            m_pAnimBase = new CSWCAnimBaseWield;
            break;
        case CSWCAnimBase::ANIMATION_TYPE_BTYPE:
            m_pAnimBase = new CSWCAnimBaseHeadWield;
            break;
        default:
            return FALSE;
        }
        if (m_pAnimBase == NULL)
            return FALSE;

        m_pAnimBase->Set(CSWAnimBase::VALUE_FIRST, 1850.0f);
        m_pAnimBase->Set(CSWAnimBase::VALUE_SECOND, 6600.0f);
        m_pAnimBase->Set(CSWAnimBase::VALUE_THIRD, 0.925f);
        m_pAnimBase->Set(CSWAnimBase::VALUE_FOURTH, 3.3f);
        m_fSpeedFactor = 0.0f;
    }

    if (!m_pAnimBase->LoadModel(cModel, nModel))
    {
        char sError[256];
        sprintf(sError, "CSWCCreature::LoadModel(): Failed to load creature model '%s'.",
                cModel.GetResRefStr());
        return FALSE;
    }

    if (nModel == CSWCAnimBase::MODEL_SLOT_MAIN ||
        nModel == CSWCAnimBase::MODEL_SLOT_HEAD ||
        nModel == CSWCAnimBase::MODEL_TAIL ||
        nModel == CSWCAnimBase::MODEL_WINGS)
    {
        CAurObject* pModel = m_pAnimBase->GetModel(nModel);
        pModel->SetExternalData(this);
        pModel->SetExternalDataType(CGameObject::OBJECT_TYPE_CREATURE);
        if (nModel == CSWCAnimBase::MODEL_SLOT_MAIN)
        {
            Quaternion qOrientation;
            Vector vPosition;
            RegisterCallbacks();
            if (pModel->GetPartLocalPosition("headconjure", &vPosition, &qOrientation))
                m_fHeadHitHeight = vPosition.m_fZ - vPosition.m_fZ * 0.125f;
            else
                m_fHeadHitHeight = 2.1f;
        }
        CSWSCreature* pServerCreature = GetServerCreature();
        if (pServerCreature != NULL && pServerCreature->m_bHologram)
            pModel->EnableHologram(1);
        if (pServerCreature != NULL && pServerCreature->m_bWillNotRender)
            pModel->EnableRendering(0);
        else
            pModel->EnableRendering(1);
        if (pServerCreature != NULL && pServerCreature->m_bWillNotRender)
            pModel->EnableRendering(0);

        short nAlignment = m_pStats->m_nGoodEvilAlignment;
        pModel->SetAlignmentValue(nAlignment);
        float fRed;
        float fGreen;
        float fBlue;
        float fIntensity;
        if (nAlignment > 60)
        {
            fIntensity = (nAlignment - 60) * 0.025f;
            fBlue = 1.0f;
            fRed = fIntensity * 0.01f + (1.0f - fIntensity) * 0.65f;
            fGreen = fIntensity * 0.05f + (1.0f - fIntensity) * 0.65f;
        }
        else if (nAlignment > 40)
        {
            if (nAlignment >= 50)
            {
                fIntensity = (50 - nAlignment) * 0.1f;
                fBlue = 0.9f;
                fGreen = fRed = (1.0f - fIntensity) * 0.65f + fIntensity;
            }
            else
            {
                fIntensity = (nAlignment - 40) * 0.1f;
                fRed = 1.0f;
                fBlue = fGreen = (1.0f - fIntensity) * 0.65f + fIntensity;
            }
        }
        else
        {
            fIntensity = (40 - nAlignment) * 0.025f;
            fRed = 1.0f;
            fGreen = fIntensity * 0.05f + (1.0f - fIntensity) * 0.65f;
            fBlue = fIntensity * 0.01f + (1.0f - fIntensity) * 0.65f;
        }
        pModel->SetForceGlowColor(fRed, fGreen, fBlue, fIntensity);
        if (m_pStats->m_nRace != CSWRace::CRACE_DROID)
            pModel->EnableForceGlow(1);
        else
            pModel->EnableForceGlow(0);
        pModel->SetNonForceBlending(1);
        pServerCreature = GetServerCreature();
        if (pServerCreature != NULL)
        {
            short nMaxForcePoints = pServerCreature->GetMaxForcePoints();
            pModel->SetForcePoints(nMaxForcePoints);
        }
    }
    return TRUE;
}

#ifdef _XBOX

BOOL CSWCCreature::IsLeaderUsableItem(CSWSItem* pItem, int nSlot)  // Xbox 0x00042B40
{
    if (pItem != NULL)
    {
        CSWSCreature* pCreature = GetServerCreature();
        int nRestrictMode = m_pArea->GetServerArea()->GetPlayerRestrictMode();
        if (pCreature != NULL)
        {

        CSWItemProperty* pProperty;
        CSWBaseItem* pBaseItem;
        if (pItem->m_bPlotObject)
        {
            if (!pItem->GetPropertyByType(&pProperty,
                                          CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM))
                return FALSE;
            pBaseItem = pItem->GetBaseItem();
            if (pBaseItem != NULL)
            {
                switch (pBaseItem->m_nItemType)
                {
                case CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_12:
                case CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_13:
                case CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_20:
                    if (!pCreature->m_pInventory->GetItemInInventory(pItem))
                        return FALSE;
                    break;
                }
            }
            CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(pProperty->m_nSubtype);
            if (pSpell != NULL && pSpell->m_nItemTargeting == CSWSpell::ITEM_TARGETING_PERSONAL)
                return pCreature->CanUseItem(pItem, TRUE);
        }
        else
        {
            if (nRestrictMode)
                return FALSE;
            if (pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_STIMULANT ||
                pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_REPAIR_KIT ||
                pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_SQUAD_MEDPAC ||
                pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_MEDPAC)
            {
                if (pItem->GetPropertyByType(&pProperty,
                        CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM) &&
                    !(unsigned char)pProperty->m_bUseable)
                    return FALSE;
                if (pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_MEDPAC)
                    return g_pAppManager->GetClientExoApp()->GetSWParty()->PartyHasRace(
                        CSWRace::CRACE_DROID) != FALSE;
                return g_pAppManager->GetClientExoApp()->GetSWParty()->PartyHasRace(
                    CSWRace::CRACE_HUMAN) != FALSE;
            }
            if (!pItem->GetPropertyByType(&pProperty,
                                          CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM) ||
                !(unsigned char)pProperty->m_bUseable)
                return FALSE;
            pBaseItem = pItem->GetBaseItem();
            if (pBaseItem != NULL)
            {
                switch (pBaseItem->m_nItemType)
                {
                case CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_12:
                case CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_13:
                case CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_20:
                    if (!pCreature->m_pInventory->GetItemInInventory(pItem))
                        return FALSE;
                    break;
                }
            }
            CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(pProperty->m_nSubtype);
            if (pSpell != NULL && pSpell->m_nItemTargeting == CSWSpell::ITEM_TARGETING_PERSONAL)
                return pCreature->CanUseItem(pItem, TRUE);
        }
        }
    }
    return FALSE;
}
#include "nwsplayer.h"

void CSWCCreature::CreateUsableItemEntry(  // Xbox 0x00046C50
    CExoArrayList<CSWGuiInterfaceAction>& lstActions, CSWSItem* pItem, BOOL bEquipped)
{
    int nEntry = lstActions.num;
    if (IsLeaderUsableItem(pItem, bEquipped))
    {
        CExoString sName;
        pItem->m_sLocalizedName.GetString(
            g_pAppManager->GetClientExoApp()->GetClientLanguage(), &sName, 0);
        if (pItem->GetStackSize() > 1)
        {
            if (bEquipped)
            {
                sName.Format("%s (%s) (%d)", sName.CStr(),
                    g_pAppManager->GetClientExoApp()->GetGUIString(
                        CSWGuiInterfaceAction::STRREF_SELF).CStr(),
                    pItem->GetStackSize());
            }
            else
            {
                sName.Format("%s (%d)", sName.CStr(), pItem->GetStackSize());
            }
        }
        else if (bEquipped)
        {
            sName.Format("%s (%s)", sName.CStr(),
                g_pAppManager->GetClientExoApp()->GetGUIString(
                    CSWGuiInterfaceAction::STRREF_SELF).CStr());
        }
        else
        {
            sName.Format("%s ", sName.CStr());
        }
        int nTokenStart = sName.Find('<');
        int nBraceStart = sName.Find('{');
        if (nTokenStart != -1 || nBraceStart != -1)
        {
            g_pSWTlkTable->ParseStr(sName,
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter(),
                0, 1);
        }
        int nNum = lstActions.num;
        lstActions.SetSize(nNum + 1);
        lstActions[nEntry].m_sName = sName;
        lstActions[nEntry].m_nAction = pItem->GetId() | OBJECT_LISTTYPE_MASK;
        lstActions[nEntry].m_pfnAction = (PFNMENUACTION)&CSWCCreature::PartyMenuUseItemSelect;
        lstActions[nEntry].m_oidTarget = (unsigned long)this;
        lstActions[nEntry].m_resIcon = pItem->GetIcon();

        CSWBaseItem* pBaseItem = pItem->GetBaseItem();
        if (bEquipped &&
            pItem->GetBaseItem()->m_nItemType != CSWBaseItem::ITEM_TYPE_GRENADE_MODIFIER_48)
        {
            CSWItemProperty* pProperty;
            pItem->GetPropertyByType(&pProperty,
                CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM);
            lstActions[nEntry].m_bEnabled = (unsigned char)pProperty->m_bUseable;
        }
    }
}

void CSWCCreature::GetUsableItems(CExoArrayList<CSWGuiInterfaceAction>& lstActions)  // Xbox 0x00046FD0
{
    CSWSCreature* pServerCreature = GetServerCreature();
    if (pServerCreature != NULL)
    {
        if (pServerCreature->GetArea()->GetPlayerRestrictMode() == 0)
        {
            OBJECT_ID oidItem = m_aoidEquippedItems[EQUIPPED_ITEM_RIGHTRING];
            CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
            if (pItem != NULL)
            {
                CSWSItem* pServerItem = pItem->GetServerItem();
                CreateUsableItemEntry(lstActions, pServerItem, TRUE);
            }

            oidItem = m_aoidEquippedItems[EQUIPPED_ITEM_NECK];
            pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
            if (pItem != NULL)
            {
                CSWSItem* pServerItem = pItem->GetServerItem();
                CreateUsableItemEntry(lstActions, pServerItem, TRUE);
            }

            oidItem = m_aoidEquippedItems[EQUIPPED_ITEM_ARMS];
            pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
            if (pItem != NULL)
            {
                CSWSItem* pServerItem = pItem->GetServerItem();
                CreateUsableItemEntry(lstActions, pServerItem, TRUE);
            }
        }

        CItemRepository* pRepository = pServerCreature->GetItemRepository(TRUE);
        for (unsigned long i = 0; i < pRepository->m_lstItems.num; i++)
        {
            CSWSItem* pItem = pRepository->ItemListGetItem(i);
            CreateUsableItemEntry(lstActions, pItem, FALSE);
        }
    }
}

void CSWCCreature::GetNonCombatFeatsSkills(CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    CSWSCreature* pCreature = GetServerCreature();
    if (pCreature != NULL)
    {
        int nEntry = lstActions.num;
        CExoString sName;
        if (pCreature->GetArea()->GetPlayerRestrictMode() == 0 &&
            GetStats()->GetCanUseSkill(CSWSkill::SKILL_STEALTH))
        {
            BOOL bHasStealthDevice = FALSE;
            CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                GetEquippedItemID(INVENTORY_SLOT_ARMS));
            if (pItem != NULL && pItem->GetBaseItem() != NULL)
            {
                bHasStealthDevice =
                    pItem->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_STEALTH_DEVICE;
            }
            pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(
                GetEquippedItemID(INVENTORY_SLOT_CREATUREARMOUR));
            if (pItem != NULL && pItem->GetBaseItem() != NULL)
            {
                bHasStealthDevice |=
                    pItem->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_STEALTH_DEVICE;
            }
            if (pCreature->GetStats()->HasFeat(CSWFeat::FEAT_PERSONAL_CLOAKING_SHIELD))
                bHasStealthDevice |= 1;
            BOOL bHasCamouflage = FALSE;
            if (pCreature->GetStats()->HasSpell(0, CSWSpell::FORCE_POWER_FORCE_CAMOUFLAGE, FALSE) ||
                pCreature->GetStats()->HasSpell(0, CSWSpell::FORCE_POWER_IMPROVED_FORCE_CAMOUFLAGE, FALSE) ||
                pCreature->GetStats()->HasSpell(0, CSWSpell::FORCE_POWER_MASTER_FORCE_CAMOUFLAGE, FALSE))
                bHasCamouflage = TRUE;
            if (bHasStealthDevice || bHasCamouflage)
            {
                sName = g_pAppManager->GetClientExoApp()->GetGUIString(XBOX_STRREF_STEALTH) +
                        " (" +
                        g_pAppManager->GetClientExoApp()->GetGUIString(
                            CSWGuiInterfaceAction::STRREF_SELF) +
                        ")";
                lstActions.SetSize(nEntry + 1);
                lstActions[nEntry].m_sName = sName;
                lstActions[nEntry].m_pfnAction =
                    static_cast<PFNMENUACTION>(&CSWCCreature::PartyMenuStealth);
                lstActions[nEntry].m_oidTarget = (unsigned long)this;
                lstActions[nEntry].m_nAction = XBOX_ACTION_STEALTH;
                lstActions[nEntry].m_resIcon =
                    g_pRules->m_lstSkills[CSWSkill::SKILL_STEALTH].m_sIcon;
            }
        }
    }
}

void CSWCCreature::GetFriendlyInterfaceActions(  // Xbox 0x00047610
    CSWCObject* pTarget, int nType,
    CExoArrayList<CSWGuiInterfaceAction>& lstActions)
{
    int nAction = lstActions.num;
    CSWSCreature* pCreature = GetServerCreature();
    if (NWCCREATURE_DEBUG)
    {
        EXOLOG("CSWCCreature::GetFriendlyInterfaceActions() target %x type %d actions %d\n", pTarget->GetId(), nType, nAction);
    }
    if (pCreature != NULL && !pCreature->m_bConfused)
    {
        lstActions.SetSize(nAction + 1);
        lstActions[nAction].m_sName =
            g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRING_DIALOG);
        lstActions[nAction].m_pfnAction =
            (PFNMENUACTION)&CSWCCreature::ActionInitiateDialog;
        lstActions[nAction].m_oidTarget = (unsigned long)this;
        lstActions[nAction].m_nAction = CSWGuiInterfaceAction::ACTION_DIALOG;
        lstActions[nAction].m_resIcon = "i_dialog";
    }
    OBJECT_ID oidPlayer = g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
    CSWSPlayer* pServerPC = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidPlayer);
    OBJECT_ID oidServerPC = pServerPC->m_oidPCObject;
    OBJECT_ID oidPC = g_pAppManager->GetClientExoApp()->ServerToClientObjectId(oidServerPC);
    CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidPC);
    if (pObject != NULL && pObject->AsSWCCreature() != NULL)
    {
        CSWCCreature* pPC = pObject->AsSWCCreature();
        if (pTarget->GetId() != oidPC && pPC->m_bInParty &&
            pPC->GetServerCreature() != NULL && pPC->GetServerCreature()->GetDeadTemp() &&
            GetServerCreature() != NULL && !GetServerCreature()->m_bPartyInteract)
        {
            lstActions[nAction].m_bEnabled = 0;
            lstActions[nAction].m_nDisabledReason = CSWGuiInterfaceAction::DISABLED_REASON_DEAD;
        }
    }
}

void CSWCCreature::GetTargetActions(CSWCObject* pTarget, int nMenu,  // Xbox 0x00047B20
                                    CExoArrayList<CSWGuiInterfaceAction>& lActions)
{
    switch (GetInterfaceTargetType(pTarget))
    {
    case INTERFACE_TARGET_NONE:
        switch (nMenu)
        {
        case XBOX_TARGET_MENU_DEFAULT:
            GetNonCombatFeatsSkills(lActions);
            GetStances(lActions, XBOX_TARGET_MENU_DEFAULT);
            if (lActions.num < 1)
            {
                lActions.Allocate(1);
                lActions.num = 1;
                lActions[0].m_sName =
                    g_pAppManager->GetClientExoApp()->GetGUIString(CClientExoApp::GUI_STRING_NO_ACTION);
                lActions[0].m_pfnAction = NULL;
                lActions[0].m_oidTarget = 0;
                lActions[0].m_nAction = CSWGuiInterfaceAction::ACTION_NO_ACTION;
                lActions[0].m_resIcon = "i_noaction";
            }
            break;
        case XBOX_TARGET_MENU_STANCES:
            GetStances(lActions, XBOX_TARGET_MENU_STANCES);
            break;
        case XBOX_TARGET_MENU_MINES:
            GetMines(lActions);
            break;
        case XBOX_TARGET_MENU_USABLE_ITEMS:
            GetUsableItems(lActions);
            break;
        case XBOX_TARGET_MENU_SELF_FORCE_POWERS:
            GetSelfForcePowers(lActions);
            break;
        case XBOX_TARGET_MENU_BEHAVIORS:
            GetBehaviors(lActions);
            break;
        }
        break;
    case INTERFACE_TARGET_DOOR_OR_CONTAINER:
        switch (nMenu)
        {
        case XBOX_TARGET_MENU_DEFAULT:
            if (pTarget->AsSWCPlaceable() != NULL)
                pTarget->AsSWCPlaceable()->GetTargetActions(this, TARGET_ACTION_MENU_PRIMARY, lActions);
            else if (pTarget->AsSWCDoor() != NULL)
                pTarget->AsSWCDoor()->GetTargetActions(this, TARGET_ACTION_MENU_PRIMARY, lActions);
            GetNonCombatFeatsSkills(lActions);
            GetStances(lActions, XBOX_TARGET_MENU_DEFAULT);
            break;
        case XBOX_TARGET_MENU_STANCES:
            GetStances(lActions, XBOX_TARGET_MENU_STANCES);
            break;
        case XBOX_TARGET_MENU_MINES:
            if (pTarget->AsSWCPlaceable() != NULL)
                pTarget->AsSWCPlaceable()->GetTargetActions(this, TARGET_ACTION_MENU_MINES, lActions);
            else if (pTarget->AsSWCDoor() != NULL)
                pTarget->AsSWCDoor()->GetTargetActions(this, TARGET_ACTION_MENU_MINES, lActions);
            break;
        case XBOX_TARGET_MENU_USABLE_ITEMS:
            if (pTarget->AsSWCPlaceable() != NULL)
                pTarget->AsSWCPlaceable()->GetTargetActions(this, XBOX_TARGET_MENU_USABLE_ITEMS, lActions);
            else if (pTarget->AsSWCDoor() != NULL)
                pTarget->AsSWCDoor()->GetTargetActions(this, XBOX_TARGET_MENU_USABLE_ITEMS, lActions);
            GetUsableItems(lActions);
            break;
        case XBOX_TARGET_MENU_SELF_FORCE_POWERS:
            GetSelfForcePowers(lActions);
            break;
        case XBOX_TARGET_MENU_BEHAVIORS:
            GetBehaviors(lActions);
            break;
        }
        break;
    case INTERFACE_TARGET_TRIGGER:
        switch (nMenu)
        {
        case XBOX_TARGET_MENU_DEFAULT:
            if (pTarget->AsSWCTrigger() != NULL)
                pTarget->AsSWCTrigger()->GetTargetActions(this, TARGET_ACTION_MENU_PRIMARY, lActions);
            GetStances(lActions, XBOX_TARGET_MENU_DEFAULT);
            break;
        case XBOX_TARGET_MENU_STANCES:
            GetStances(lActions, XBOX_TARGET_MENU_STANCES);
            break;
        case XBOX_TARGET_MENU_MINES:
            GetMines(lActions);
            break;
        case XBOX_TARGET_MENU_FORCE_POWERS:
            if (pTarget->AsSWCTrigger() != NULL)
                pTarget->AsSWCTrigger()->GetTargetActions(this, TARGET_ACTION_MENU_SKILLS, lActions);
            break;
        case XBOX_TARGET_MENU_USABLE_ITEMS:
            GetUsableItems(lActions);
            break;
        case XBOX_TARGET_MENU_SELF_FORCE_POWERS:
            GetSelfForcePowers(lActions);
            break;
        case XBOX_TARGET_MENU_BEHAVIORS:
            GetBehaviors(lActions);
            break;
        }
        break;
    case INTERFACE_TARGET_FRIENDLY:
        switch (nMenu)
        {
        case XBOX_TARGET_MENU_DEFAULT:
            if (pTarget->AsSWCCreature() != NULL)
                pTarget->AsSWCCreature()->GetFriendlyInterfaceActions(this, 0, lActions);
            else if (pTarget->AsSWCPlaceable() != NULL)
                pTarget->AsSWCPlaceable()->GetTargetActions(this, TARGET_ACTION_MENU_PRIMARY, lActions);
            GetNonCombatFeatsSkills(lActions);
            GetStances(lActions, XBOX_TARGET_MENU_DEFAULT);
            break;
        case XBOX_TARGET_MENU_STANCES:
            GetStances(lActions, XBOX_TARGET_MENU_STANCES);
            break;
        case XBOX_TARGET_MENU_MINES:
            GetMines(lActions);
            if (pTarget->AsSWCPlaceable() != NULL &&
                pTarget->AsSWCPlaceable()->GetServerPlaceable() == NULL)
                break;
            if (pTarget->AsSWCPlaceable() != NULL &&
                pTarget->AsSWCPlaceable()->IsHostile() &&
                pTarget->AsSWCPlaceable()->GetServerPlaceable()->GetReputation(
                    GetServerObject()->GetId(), FALSE) <=
                    CSWSObject::MAX_HOSTILE_REPUTATION)
                GetHostileItems(lActions, (CSWCCreature*)pTarget->AsSWCPlaceable());
            break;
        case XBOX_TARGET_MENU_USABLE_ITEMS:
            GetUsableItems(lActions);
            break;
        case XBOX_TARGET_MENU_SELF_FORCE_POWERS:
            GetSelfForcePowers(lActions);
            break;
        case XBOX_TARGET_MENU_FORCE_POWERS:
            if (pTarget->AsSWCPlaceable() != NULL &&
                pTarget->AsSWCPlaceable()->IsHostile() &&
                pTarget->AsSWCPlaceable()->GetServerPlaceable()->GetReputation(
                    GetServerObject()->GetId(), FALSE) <=
                    CSWSObject::MAX_HOSTILE_REPUTATION)
                GetHostileForcePowers(pTarget, lActions);
            break;
        case XBOX_TARGET_MENU_BEHAVIORS:
            GetBehaviors(lActions);
            break;
        }
        break;
    case INTERFACE_TARGET_HOSTILE:
        switch (nMenu)
        {
        case XBOX_TARGET_MENU_DEFAULT:
            pTarget->AsSWCCreature()->GetHostileInterfaceActions(this, 0, lActions);
            GetCombatFeatsSkills(lActions, pTarget->AsSWCCreature());
            GetStances(lActions, XBOX_TARGET_MENU_DEFAULT);
            break;
        case XBOX_TARGET_MENU_STANCES:
            GetStances(lActions, XBOX_TARGET_MENU_STANCES);
            break;
        case XBOX_TARGET_MENU_MINES:
            GetHostileItems(lActions, pTarget->AsSWCCreature());
            GetMines(lActions);
            break;
        case XBOX_TARGET_MENU_USABLE_ITEMS:
            GetUsableItems(lActions);
            break;
        case XBOX_TARGET_MENU_SELF_FORCE_POWERS:
            GetSelfForcePowers(lActions);
            break;
        case XBOX_TARGET_MENU_FORCE_POWERS:
            GetHostileForcePowers(pTarget, lActions);
            break;
        case XBOX_TARGET_MENU_BEHAVIORS:
            GetBehaviors(lActions);
            break;
        }
        break;
    }
}

#endif
#if defined(_XBOX) && defined(_DEBUG)
#include "aurconsole.h"
#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* overrideheadturnbone(char* szArgs)
{
    static CExoString sResult;
    g_sHeadTurnBone = szArgs;
    sResult.Format("Overriding head turn bone with '%s'", szArgs);
    return sResult.CStr();
}
#endif

#if defined(_XBOX) && defined(_DEBUG)
ConsoleFunc ConFoverrideheadturnbone("overrideheadturnbone", overrideheadturnbone);
#endif

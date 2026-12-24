#include "gameobjectarray.h"
#include "nwscreature.h"
#include "nwsobject.h"
#include <stdlib.h>
#include <math.h>
#include "appmanager.h"
#include "serverexoapp.h"
#include "serverexoappinternal.h"
#include "serveraimaster.h"
#include "nwscombatround.h"
#include "nwseffect.h"
#include "nwseffectlist.h"
#include "nwsstore.h"
#include "nwitem.h"
#include "nwmessage.h"
#include "nwsparty.h"
#include "factionmanager.h"
#include "nwsplaceable.h"
#include "nwsdoor.h"
#include "nwsambientsound.h"
#include "worldtimer.h"
#include "twodimarray.h"
#include "partytables.h"
#include "resgff.h"
#include "nwscript.h"
#include "nwportrait.h"
#include "swmain.h"

#define ACTION_QUEUE_SIZE 10
#define CCMESSAGE_TYPE_FEEDBACK_SELF 4
#define COMBAT_ROUND_STRUCT_ID 0xCADA
#define NUM_DISEASE_PAYLOADS 4
#define REPUTATION_ACTION_SPELL_HARMFUL 0
#define REPUTATION_ACTION_SPELL_FRIENDLY 3
#define MOVE_FLAG_TIMEOUT 4

// PC 0x0050B650 GOG 0x0050B6B0 Xbox 0x00180910
void CSWSObject::SetSpellTargetPosition(const Vector& vPosition)
{
    m_vLastSpellTarget = vPosition;
}

#include "nwsitem.h"
#include "nwsplayer.h"
#include "nwstrigger.h"
#include "nwsarea.h"
#include "nwrules.h"
#include "nwfeat.h"
#include "twodimarrays.h"
#include "nwccreature.h"
#include "swparty.h"
#include "clientexoapp.h"
#include "serverinfo.h"
#include "guiingame.h"
#include "swguiabilitieschargen.h"
#include "pathfindinfo.h"
#include "nwsmodule.h"
#include "nwcmodule.h"
#include "nwjournal.h"
#include "nwsscriptevent.h"
#include "nwcreaturelevelstats.h"
#include "nwsspellimpact.h"
#include "nwcanimbase.h"
#include "clientoptions.h"
#include "nwsforcedaction.h"
#include "nwskill.h"
#include "nwsencounter.h"
#include "nwspell.h"
#include "nwclass.h"
#include "nwrace.h"

#define FORFEIT_NO_ITEMS 2
#define FORFEIT_NO_WEAPONS 4
#define FORFEIT_DXUN_SWORD_ONLY 8
#define FORFEIT_NO_ARMOR 16
#define FORFEIT_NO_RANGED 32
#define FORFEIT_NO_LIGHTSABER 64
#define FORFEIT_NO_ITEM_BUT_SHIELD 128
#define USER_DEFINED_EVENT_FORFEIT_VIOLATION 4001

#define NPC_ATTON 0
#define NPC_BAO_DUR 1
#define NPC_CANDEROUS 2
#define NPC_G0T0 3
#define NPC_HANDMAIDEN 4
#define NPC_HK_47 5
#define NPC_KREIA 6
#define NPC_MIRA 7
#define NPC_T3_M4 8
#define NPC_VISAS 9
#define NPC_HANHARR 10
#define NPC_DISCIPLE 11


BOOL g_bEnableCombatDebugging = FALSE;
BOOL g_bEnableSavingThrowDebugging = TRUE;
BOOL g_bEnableMovementSpeedDebugging = TRUE;
float fPartySprintFactor = 1.0f;
int RenderHP = 0;
int RenderQA = 0;
int RenderDEV = 0;
int ShowPath = 0;

int HurtPlayers = 0;
int RenderCombat = 0;
int ZeroForce = 0;

int g_nCreatureUnused = 0;

int g_nIncreaseDamage = 1;
BOOL bDisableBumping = TRUE;
float g_fInjuredLevel = 0.2f;
const float CSWSCreature::MOVE_AWAY_RADIUS = 40.0f;
const int CSWSCreature::XP_CALCULATIONS_HENCHMEN_ALLOWED = 1;
const float CSWSCreature::XP_CALCULATIONS_PC_BONUS_AMOUNT = 0.1f;
const float CSWSCreature::XP_CALCULATIONS_HENCHMEN_BONUS_AMOUNT = 0.05f;
const unsigned char CSWSCreature::XP_CALCULATIONS_MAX_XP_SCALE = 200;

#include "swgui.h"

#define NWSCREATURE_DEBUG 0
// PC 0x0050B8C0 GOG 0x0050B920 Xbox 0x001809C0
BOOL CSWSCreaturePartyFollowInfo::Save(CResGFF* pRes, CResStruct* pStruct)
{
    pRes->WriteFieldDWORD(pStruct, m_oidFollowObject, "FollowObject");
    pRes->WriteFieldVector(pStruct, m_vFollowLocation, "FollowLocation");
    pRes->WriteFieldVector(pStruct, m_vLastLeaderPosition, "LastLeaderPos");
    pRes->WriteFieldVector(pStruct, m_vLastFollowerPosition, "LastFollowerPos");
    pRes->WriteFieldFLOAT(pStruct, m_fMaxSpeed, "MaxSpeed");
    pRes->WriteFieldBYTE(pStruct, m_bStickToPosition, "StickToPos");
    pRes->WriteFieldDWORD(pStruct, m_nResult, "Result");
    pRes->WriteFieldDWORD(pStruct, m_nTimeElapsed, "TimeElapsed");
    return pRes->WriteFieldBYTE(pStruct, m_bInSafetyRange, "InSafetyRange");
}
// PC 0x0050B970 GOG 0x0050B9D0 Xbox 0x00180A70
BOOL CSWSCreaturePartyFollowInfo::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;

    m_oidFollowObject = pRes->ReadFieldDWORD(pStruct, "FollowObject", bSuccess, GetFollowObject());
    m_vFollowLocation = pRes->ReadFieldVector(pStruct, "FollowLocation", bSuccess,
                                              m_vFollowLocation);
    m_vLastLeaderPosition = pRes->ReadFieldVector(pStruct, "LastLeaderPos", bSuccess,
                                                  m_vLastLeaderPosition);
    m_vLastFollowerPosition = pRes->ReadFieldVector(pStruct, "LastFollowerPos", bSuccess,
                                                    m_vLastFollowerPosition);
    m_fMaxSpeed = pRes->ReadFieldFLOAT(pStruct, "MaxSpeed", bSuccess, GetMaxSpeed());
    m_bStickToPosition = pRes->ReadFieldBYTE(pStruct, "StickToPos", bSuccess, GetStickToPosition());
    m_nResult = pRes->ReadFieldDWORD(pStruct, "Result", bSuccess, GetResult());
    m_nTimeElapsed = pRes->ReadFieldDWORD(pStruct, "TimeElapsed", bSuccess, GetTimeElapsed());
    return m_bInSafetyRange = pRes->ReadFieldBYTE(pStruct, "InSafetyRange", bSuccess,
                                                  GetInSafetyRange());
}
// PC 0x00519950 GOG 0x005199B0
inline CSWSCreaturePartyFollowInfo::CSWSCreaturePartyFollowInfo() throw()
{
    Clear();
}
// PC 0x00510D70 GOG 0x00510DD0 Xbox 0x00185E90
inline void CSWSCreaturePartyFollowInfo::Clear()
{
    Vector vZero;

    m_vFollowLocation = vZero;
    m_vLastLeaderPosition = vZero;
    m_vLastFollowerPosition = vZero;
    m_oidFollowObject = OBJECT_INVALID;
    m_fMaxSpeed = 0.0f;
    m_bStickToPosition = FALSE;
    m_nResult = CSWSObject::ACTION_COMPLETE;
    m_nTimeElapsed = 0;
    m_bInSafetyRange = TRUE;
    if (NWSCREATURE_DEBUG)
    {
        CSWSScriptVar* pVars = NULL;
        delete[] pVars;
    }
}
// PC 0x0050BAB0 GOG 0x0050BB10 Xbox 0x00180BB0
void CSWSCreature::SetId(OBJECT_ID oidCreature)
{
    OBJECT_ID oidPrevious = m_nId;

    AddToVisibleList(oidCreature, TRUE, TRUE);
    m_nId = oidCreature;
    RemoveFromVisibleList(oidPrevious);
}
// PC 0x0050BAE0 GOG 0x0050BB40 Xbox 0x00180BE0
BOOL CSWSCreature::GetActivity(int nActivity)
{
    return (nActivity & m_nActivity) != 0;
}
// PC 0x004065A0 GOG 0x00406570 Xbox 0x00316120
BOOL CSWSCreature::GetUseMonkAbilities()
{
    return FALSE;
}
// Dead code: not in the PC executable
BOOL CSWSCreature::GetIsAlignmentRestricted(unsigned char nClass, unsigned char nAlignment)
{
    if (nClass >= m_pStats->m_nNumMultiClasses)
    {
        return 255;
    }
    CSWClass* pClass = &g_pRules->m_lstClasses[m_pStats->GetClass(nClass)];
    if (pClass != NULL)
    {
        switch (nAlignment)
        {
        case CSWSCreatureStats::ALIGNMENT_NEUTRAL:
            if (pClass->m_nAlignRestrict & 0x01)
            {
                return TRUE;
            }
            break;
        case CSWSCreatureStats::ALIGNMENT_GOOD:
            if (pClass->m_nAlignRestrict & 0x08)
            {
                return TRUE;
            }
            break;
        case CSWSCreatureStats::ALIGNMENT_EVIL:
            if (pClass->m_nAlignRestrict & 0x10)
            {
                return TRUE;
            }
            break;
        }
    }
    return FALSE;
}
// PC 0x006955A0 GOG 0x00695350 Xbox 0x0031ADD0
BOOL CSWSCreature::UseLoreOnItem(OBJECT_ID oidItem)
{
    return FALSE;
}
// PC 0x006955A0 GOG 0x00695350 Xbox 0x0031ADD0
BOOL CSWSCreature::LearnScroll(OBJECT_ID oidItem)
{
    return FALSE;
}
// PC 0x00510DF0 GOG 0x00510E50 Xbox 0x00185F10
void CSWSCreature::SetActivity(int nActivity, BOOL bValue, int nStealthModeValue)
{
    if ((nActivity & m_nActivitiesLocked) == nActivity)
    {
        return;
    }
    if (((nActivity & ACTIVITY_GROUP_LOW) && bValue == TRUE) ||
        (nActivity == ACTIVITY_GROUP_LOW && !bValue))
    {
        ClearActivities(ACTIVITY_GROUP_LOW);
    }
    if (((nActivity & ACTIVITY_GROUP_HIGH) && bValue == TRUE) ||
        (nActivity == ACTIVITY_GROUP_HIGH && !bValue))
    {
        ClearActivities(ACTIVITY_GROUP_HIGH);
    }
    int nChanged;
    if (bValue == TRUE)
    {
        nChanged = (m_nActivity & nActivity) == 0;
        m_nActivity |= nActivity;
    }
    else
    {
        nChanged = m_nActivity & nActivity;
        m_nActivity &= ~nActivity;
    }
    if (nChanged)
    {
        if (nActivity & ACTIVITY_STEALTH)
        {
            if (bValue == TRUE && !(m_nActivity & (ACTIVITY_DIALOG | ACTIVITY_REST)))
            {
                SetStealthMode(1, nStealthModeValue);
            }
            else if (!bValue)
            {
                SetStealthMode(0, nStealthModeValue);
            }
            else
            {
                m_nActivity &= ~nActivity;
            }
        }
        if (nActivity & ACTIVITY_DETECT)
        {
            SetDetectMode(bValue != FALSE);
        }
        if ((nActivity & ACTIVITY_DIALOG) && !bValue)
        {
            StopDialog();
        }
    }
}
// PC 0x00511060 GOG 0x005110C0 Xbox 0x00186180
BOOL CSWSCreature::AddMoveToPointActionToFront(
    unsigned short nGroupId, const Vector& vPosition, OBJECT_ID oidArea, OBJECT_ID oidTarget, BOOL bRun,
    float fRange, float fTimeout, BOOL bUsePath, int nMovementRate, int nMovementOption, BOOL bClientMoving, BOOL bStraightLine, BOOL bUsePoint,
    const Vector& vOrientation, unsigned long nForceDay, unsigned long nForceTime, BOOL bStopAtUseRange)
{
    int nMoveFlags = bRun | (bUsePath << MOVE_USE_PATH_SHIFT);
    if (fTimeout != 0.0f)
    {
        nMoveFlags |= MOVE_TIMEOUT_MASK;
    }
    nMoveFlags |= (nMovementOption & MOVE_MOVEMENT_OPTION_INPUT_MASK) << MOVE_MOVEMENT_OPTION_SHIFT;
    nMoveFlags |= bStraightLine << MOVE_STRAIGHT_LINE_SHIFT;
    if (bClientMoving)
    {
        nMoveFlags |= (bClientMoving & MOVE_CLIENT_INPUT_MASK) << MOVE_CLIENT_SHIFT;
    }
    nMoveFlags |= (bUsePoint & MOVE_USE_POINT_INPUT_MASK) << MOVE_USE_POINT_SHIFT;
    nMoveFlags |= (bStopAtUseRange & MOVE_STOP_AT_USE_RANGE_INPUT_MASK) << MOVE_STOP_AT_USE_RANGE_SHIFT;

    CPathfindInformation* pPathfindInformation = m_pcPathfindInformation;
    m_nAnimationState = ANIMATION_STATE_MOVE_PENDING;
    pPathfindInformation->m_bTimeout = FALSE;
    pPathfindInformation->m_nTimeoutDay = 0;
    pPathfindInformation->m_nTimeoutTime = 0;

    AddActionToFront(
        ACTION_MOVE_TO_POINT, nGroupId,
        ACTION_PARAM_FLOAT, (void*)&vPosition.m_fX,
        ACTION_PARAM_FLOAT, (void*)&vPosition.m_fY,
        ACTION_PARAM_FLOAT, (void*)&vPosition.m_fZ,
        ACTION_PARAM_OBJECT, &oidArea,
        ACTION_PARAM_OBJECT, &oidTarget,
        ACTION_PARAM_INTEGER, &nMoveFlags,
        ACTION_PARAM_FLOAT, &fRange,
        ACTION_PARAM_INTEGER, &nMovementRate,
        ACTION_PARAM_FLOAT, &fTimeout,
        ACTION_PARAM_FLOAT, (void*)&vOrientation.m_fX,
        ACTION_PARAM_FLOAT, (void*)&vOrientation.m_fY,
        ACTION_PARAM_INTEGER, &nForceDay,
        ACTION_PARAM_INTEGER, &nForceTime);
    SetLockOrientationToObject(OBJECT_INVALID, FALSE);
    return TRUE;
}
// PC 0x00511170 GOG 0x005111D0 Xbox 0x00186290
BOOL CSWSCreature::AddMoveToPointAction(
    unsigned short nGroupId, const Vector& vPosition, OBJECT_ID oidArea, OBJECT_ID oidTarget, BOOL bRun, float fRange, float fTimeout,
    BOOL bUsePath, int nMovementRate, int nMovementOption, BOOL bClientMoving, BOOL bStraightLine, BOOL bUsePoint, const Vector& vOrientation, unsigned long nForceDay, unsigned long nForceTime, BOOL bStopAtUseRange)
{
    int nFlags;
    CPathfindInformation* pPathfind;

    nFlags = bRun | (bUsePath << 1);
    if (fTimeout != 0.0f)
    {
        nFlags |= MOVE_FLAG_TIMEOUT;
    }
    nFlags |= (bStraightLine | ((nMovementOption & 7) << 1)) << 3;
    if (bClientMoving)
    {
        nFlags |= (bClientMoving & 3) << 7;
    }
    nFlags |= ((bUsePoint & 1) | ((bStopAtUseRange & 1) << 1)) << 9;

    pPathfind = m_pcPathfindInformation;
    m_nAnimationState = ANIMATION_STATE_MOVE_PENDING;
    pPathfind->m_bTimeout = FALSE;
    pPathfind->m_nTimeoutDay = 0;
    pPathfind->m_nTimeoutTime = 0;

    AddAction(ACTION_MOVE_TO_POINT, nGroupId, CSWSObject::ACTION_PARAM_FLOAT, (Vector*)&vPosition, CSWSObject::ACTION_PARAM_FLOAT,
              &((Vector*)&vPosition)->m_fY, CSWSObject::ACTION_PARAM_FLOAT, &((Vector*)&vPosition)->m_fZ, CSWSObject::ACTION_PARAM_OBJECT,
              &oidArea, CSWSObject::ACTION_PARAM_OBJECT, &oidTarget, CSWSObject::ACTION_PARAM_INTEGER, &nFlags, CSWSObject::ACTION_PARAM_FLOAT, &fRange, ACTION_PARAM_INTEGER,
              &nMovementRate, ACTION_PARAM_FLOAT, &fTimeout, CSWSObject::ACTION_PARAM_FLOAT, (Vector*)&vOrientation, CSWSObject::ACTION_PARAM_FLOAT,
              &((Vector*)&vOrientation)->m_fY, CSWSObject::ACTION_PARAM_INTEGER, &nForceDay, CSWSObject::ACTION_PARAM_INTEGER, &nForceTime);
    SetLockOrientationToObject(OBJECT_INVALID, FALSE);
    return TRUE;
}
// PC 0x0050BB00 GOG 0x0050BB60 Xbox 0x00180C00
void CSWSCreature::ClearActivities(int nActivity)
{
    if ((nActivity & ACTIVITY_STEALTH) && (m_nActivity & ACTIVITY_STEALTH) &&
        (m_nActivitiesLocked & ACTIVITY_STEALTH) != ACTIVITY_STEALTH)
    {
        SetActivity(ACTIVITY_STEALTH, FALSE, 0);
    }
    if ((nActivity & ACTIVITY_DIALOG) && (m_nActivity & ACTIVITY_DIALOG) &&
        (m_nActivitiesLocked & ACTIVITY_DIALOG) != ACTIVITY_DIALOG)
    {
        SetActivity(ACTIVITY_DIALOG, FALSE, 0);
    }
    if ((nActivity & ACTIVITY_REST) && (m_nActivity & ACTIVITY_REST) &&
        (m_nActivitiesLocked & ACTIVITY_REST) != ACTIVITY_REST)
    {
        SetActivity(ACTIVITY_REST, FALSE, 0);
    }
    if ((nActivity & ACTIVITY_BIT_4) && (m_nActivity & ACTIVITY_BIT_4) &&
        (m_nActivitiesLocked & ACTIVITY_BIT_4) != ACTIVITY_BIT_4)
    {
        SetActivity(ACTIVITY_BIT_4, FALSE, 0);
    }
    if ((nActivity & ACTIVITY_BIT_5) && (m_nActivity & ACTIVITY_BIT_5) &&
        (m_nActivitiesLocked & ACTIVITY_BIT_5) != ACTIVITY_BIT_5)
    {
        SetActivity(ACTIVITY_BIT_5, FALSE, 0);
    }
    if ((nActivity & ACTIVITY_BIT_6) && (m_nActivity & ACTIVITY_BIT_6) &&
        (m_nActivitiesLocked & ACTIVITY_BIT_6) != ACTIVITY_BIT_6)
    {
        SetActivity(ACTIVITY_BIT_6, FALSE, 0);
    }
    if ((nActivity & ACTIVITY_BIT_7) && (m_nActivity & ACTIVITY_BIT_7) &&
        (m_nActivitiesLocked & ACTIVITY_BIT_7) != ACTIVITY_BIT_7)
    {
        SetActivity(ACTIVITY_BIT_7, FALSE, 0);
    }
    if ((nActivity & ACTIVITY_POWER_ATTACK) && (m_nActivity & ACTIVITY_POWER_ATTACK) &&
        (m_nActivitiesLocked & ACTIVITY_POWER_ATTACK) != ACTIVITY_POWER_ATTACK)
    {
        SetActivity(ACTIVITY_POWER_ATTACK, FALSE, 0);
    }
    if ((nActivity & ACTIVITY_IMPROVED_POWER_ATTACK) && (m_nActivity & ACTIVITY_IMPROVED_POWER_ATTACK) &&
        (m_nActivitiesLocked & ACTIVITY_IMPROVED_POWER_ATTACK) != ACTIVITY_IMPROVED_POWER_ATTACK)
    {
        SetActivity(ACTIVITY_IMPROVED_POWER_ATTACK, FALSE, 0);
    }
    if ((nActivity & ACTIVITY_PARRY) && (m_nActivity & ACTIVITY_PARRY) &&
        (m_nActivitiesLocked & ACTIVITY_PARRY) != ACTIVITY_PARRY)
    {
        SetActivity(ACTIVITY_PARRY, FALSE, 0);
    }
    if ((nActivity & ACTIVITY_COUNTERSPELL) && (m_nActivity & ACTIVITY_COUNTERSPELL) &&
        (m_nActivitiesLocked & ACTIVITY_COUNTERSPELL) != ACTIVITY_COUNTERSPELL)
    {
        SetActivity(ACTIVITY_COUNTERSPELL, FALSE, 0);
    }
    if ((nActivity & ACTIVITY_FLURRY_OF_BLOWS) && (m_nActivity & ACTIVITY_FLURRY_OF_BLOWS) &&
        !(m_nActivitiesLocked & ACTIVITY_FLURRY_OF_BLOWS))
    {
        SetActivity(ACTIVITY_FLURRY_OF_BLOWS, FALSE, 0);
    }
    if ((nActivity & ACTIVITY_RAPID_SHOT) && (m_nActivity & ACTIVITY_RAPID_SHOT) &&
        !(m_nActivitiesLocked & ACTIVITY_RAPID_SHOT))
    {
        SetActivity(ACTIVITY_RAPID_SHOT, FALSE, 0);
    }
}
// PC 0x0050BCF0 GOG 0x0050BD50 Xbox 0x00180DF0
float CSWSCreature::ComputeSpellRange(CExoString sRange, OBJECT_ID oidTarget)
{
    float fRange = 0.0f;

    if (sRange == "P")
        sRange = "T";

    if (sRange == "P")
        fRange = g_pRules->m_afPrimaryRange[CSWRules::RANGE_PERSONAL];
    else if (sRange == "T")
        fRange = g_pRules->m_afPrimaryRange[CSWRules::RANGE_TOUCH];
    else if (sRange == "S")
        fRange = g_pRules->m_afPrimaryRange[CSWRules::RANGE_SHORT];
    else if (sRange == "M")
        fRange = g_pRules->m_afPrimaryRange[CSWRules::RANGE_MEDIUM];
    else if (sRange == "L")
        fRange = g_pRules->m_afPrimaryRange[CSWRules::RANGE_LONG];
    else if (sRange == "W")
        fRange = g_pRules->m_afPrimaryRange[CSWRules::RANGE_WEAPON];

    fRange += GetPathfindInformation()->GetCreaturePersonalSpace() - 0.1f;
    CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()
        ->GetCreatureByGameObjectID(oidTarget);
    if (pTarget != NULL)
        fRange += pTarget->GetPathfindInformation()->GetCreaturePersonalSpace() - 0.1f;

    return fRange;
}

// Dead code: not in the PC executable
float CSWSCreature::ComputeMinSpellRange(CExoString sRange, OBJECT_ID oidTarget)
{
    float fRange = 0.0f;

    if (sRange == "P")
        sRange = "T";

    if (sRange == "P")
        fRange = g_pRules->m_afSecondaryRange[CSWRules::RANGE_PERSONAL];
    else if (sRange == "T")
        fRange = g_pRules->m_afSecondaryRange[CSWRules::RANGE_TOUCH];
    else if (sRange == "S")
        fRange = g_pRules->m_afSecondaryRange[CSWRules::RANGE_SHORT];
    else if (sRange == "M")
        fRange = g_pRules->m_afSecondaryRange[CSWRules::RANGE_MEDIUM];
    else if (sRange == "L")
        fRange = g_pRules->m_afSecondaryRange[CSWRules::RANGE_LONG];
    else if (sRange == "W")
        fRange = g_pRules->m_afSecondaryRange[CSWRules::RANGE_WEAPON];

    fRange += GetPathfindInformation()->GetCreaturePersonalSpace() - 0.1f;
    CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()
        ->GetCreatureByGameObjectID(oidTarget);
    if (pTarget != NULL)
        fRange += pTarget->GetPathfindInformation()->GetCreaturePersonalSpace() - 0.1f;

    return fRange;
}
// PC 0x0050BE60 GOG 0x0050BEC0 Xbox 0x00180F40
BOOL CSWSCreature::AddDriveAction(unsigned short nGroupId,
                                  const Vector& vPosition, int nDirection,
                                  int nDriveMode, int nFlags, int nRepeat)
{
    int nArea;
    BOOL bForcedWalk;
    char bInterruptable;

    nArea = (int)(this)->GetArea();
    if (nArea == 0)
    {
        return nArea;
    }

    bForcedWalk = m_bForcedWalk;
    bInterruptable = TRUE;
    if (bForcedWalk)
    {
        nFlags &= 0xFFFDu;
    }

    (this)
        ->AddAction(ACTION_DRIVE, nGroupId, ACTION_PARAM_FLOAT, (Vector*)&vPosition, CSWSObject::ACTION_PARAM_FLOAT,
                    &((Vector*)&vPosition)->m_fY, CSWSObject::ACTION_PARAM_INTEGER, &nDirection, ACTION_PARAM_INTEGER,
                    &nDriveMode, ACTION_PARAM_INTEGER, &nFlags, ACTION_PARAM_INTEGER, &nRepeat, CSWSObject::ACTION_PARAM_INTEGER,
                    &bInterruptable, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    return TRUE;
}
// PC 0x0050BEF0 GOG 0x0050BF50 Xbox 0x00180FD0
BOOL CSWSCreature::AddPathfindingWaitActionToFront(unsigned short nGroupId)
{
    float fWaitTime = 0.3f;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();

    if (pServer->GetClientObjectByObjectId(m_nId) != NULL)
    {
        fWaitTime = 0.1f;
    }

    (this)
        ->AddActionToFront(ACTION_WAIT, nGroupId, ACTION_PARAM_FLOAT, &fWaitTime, 0, NULL, 0, NULL, 0, NULL, 0,
                           NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    return TRUE;
}
// PC 0x0050BF70 GOG 0x0050BFD0 Xbox 0x00181060
void CSWSCreature::SetSilentMove(BOOL bSilentMove)
{
    if (bSilentMove)
    {
        m_nSilentMove++;
    }
    else
    {
        m_nSilentMove--;
    }
}
// PC 0x0050BFA0 GOG 0x0050C000 Xbox 0x00181090
BOOL CSWSCreature::AddPickUpItemActions(OBJECT_ID oidItem,
                                      OBJECT_ID oidRepository,
                                      unsigned char nPanel)
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    if (pServer->GetItemByGameObjectID(oidItem) != NULL &&
        (this)->GetArea() != NULL && m_bCommandable)
    {
        (this)->AddAction(
            CSWSObject::ACTION_PICK_UP_ITEM, CSWSObject::ACTION_GROUP_NEW,
            CSWSObject::ACTION_PARAM_OBJECT, &oidItem,
            CSWSObject::ACTION_PARAM_OBJECT, &oidRepository,
            CSWSObject::ACTION_PARAM_INTEGER, &nPanel,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        return TRUE;
    }
    return FALSE;
}
// PC 0x0050C030 GOG 0x0050C090 Xbox 0x00181120
void CSWSCreature::ResetUpdateTimes(unsigned long nDay, unsigned long nTime)
{
    m_nLastHeartbeatScriptCalendarDay = nDay;
    m_nLastHeartbeatScriptTimeOfDay = nTime;
    m_nLastVisibleCreaturesCheckCalendarDay = nDay;
    m_nLastVisibleCreaturesCheckTimeOfDay = nTime;
    m_nLastUpdateCalendarDay = nDay;
    m_nLastUpdateTimeOfDay = nTime;
}
// PC 0x0050C060 GOG 0x0050C0C0 Xbox 0x001816A0
BOOL CSWSCreature::RangeWeaponEquipped()
{
    CSWSItem* pItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);

    if (pItem != NULL)
    {
        BOOL bRanged =
            g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType())
                ->m_nRangedWeapon > 0;
        return bRanged > 0;
    }

    return FALSE;
}
// PC 0x00519980 GOG 0x005199E0 Xbox 0x0018E510
CSWSCreature::CSWSCreature(OBJECT_ID oidCreature, BOOL bCharacterObject)
    : CSWSObject(CGameObject::OBJECT_TYPE_CREATURE, oidCreature, bCharacterObject)
{
    m_nRoomIndex = -1;
    m_nAssignedPup = -1;
    m_bIsPuppet = FALSE;
    m_bInParty = FALSE;
    m_nSoundSetFile = -1;
    m_pStats = new CSWSCreatureStats(this);
    m_pcPathfindInformation = new CPathfindInformation;
    m_pcPathfindInformation->m_oidSelf = GetId();
    m_pcCombatRound = new CSWSCombatRound(this);
    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddObject(this, 0);
    m_nAmbientAnimationState = AMBIENT_STATE_NORMAL;
    m_bCombatState = FALSE;
    SetAnimation(ANIMATION_COMBAT_READY);
    for (int i = 0; i < NUM_SCRIPTS; i++)
        m_sScripts[i] = "default";
    m_nLastHeartbeatScriptCalendarDay = 0;
    m_nLastHeartbeatScriptTimeOfDay = 0;
    m_nHeartbeatInterval = rand() % CREATURE_HEARTBEAT_RANDOM_INTERVAL + CREATURE_HEARTBEAT_BASE_INTERVAL;
    m_nLastVisibilityDay = 0;
    m_nLastVisibilityTime = 0;
    m_nVisibilityInterval = rand() % CREATURE_VISIBILITY_RANDOM_INTERVAL + CREATURE_VISIBILITY_BASE_INTERVAL;
    m_pInventory = new CSWInventory;
    m_pcItemRepository = new CItemRepository(m_nId, FALSE);
    memset(&m_cAppearanceInfo, 0, sizeof(m_cAppearanceInfo));
    m_cAppearanceInfo.m_oidAppearanceLeftHand = OBJECT_INVALID;
    m_cAppearanceInfo.m_oidAppearanceRightHand = OBJECT_INVALID;
    m_cAppearanceInfo.m_oidAppearanceArmour = OBJECT_INVALID;
    m_cAppearanceInfo.m_oidAppearanceHead = OBJECT_INVALID;
    m_cAppearanceInfo.m_nAppearancePart6 = 1;
    m_cAppearanceInfo.m_bUseBackupHead = FALSE;
    m_cAppearanceInfo.m_nAppearanceHead = 0xFF;
    m_oidLockOrientationToObject = CGameObjectArray::INVALIDOBJID;
    m_nLastSpellProjectileTime = 0;
    m_nPathRetryCount = 0;
    m_nInventoryIndex = 0;
    m_nInventoryContainerIndex = 0;
    m_oidInventoryContainer = CGameObjectArray::INVALIDOBJID;
    m_fDriveModeMoveFactor = 1.0f;
    m_fMovementRateFactor = 1.0f;
#ifndef _XBOX
    m_nAIState = AI_STATE_ALL;
#endif
    m_nActivity = 0;
    m_nActivitiesLocked = 0;
    m_bJumpedRecently = FALSE;
    m_bLightsaberThrow = FALSE;
    m_bDriveMode = FALSE;
#ifdef _XBOX
    m_nAIState = AI_STATE_ALL;
#endif
    m_nState = 0;
    m_nLastMineCheckCalendarDay = 0;
    m_nLastMineCheckTimeOfDay = 0;
    m_nLastDetectCheckDay = 0;
    m_nLastDetectCheckTime = 0;
    m_nDisarmable = 1;
    m_nDetectMode = 0;
    m_nStealthMode = 0;
    m_nSilentMove = 0;
    m_nCombatMode = SWSOBJECT_COMBAT_MODE_NONE;
    m_nDesiredCombatMode = 0;
    m_nCombatStateTimer = 0;
    m_bCombatStateHeld = FALSE;
    m_nLastActionQueueUpdateDay = 0;
    m_nLastActionQueueUpdateTimeOfDay = 0;
    m_bSilentMovePending = 0;
    m_bResolveInitiative = TRUE;
    m_oidDesiredArea = OBJECT_INVALID;
    m_vDesiredAreaLocation = Vector();
    m_bDesiredAreaUpdateComplete = TRUE;
    m_bCreationScriptFired = FALSE;
    m_nAIStateOutput = 0;
    m_nAIStateAction = AI_STATE_ACTION_NONE;
#ifdef _XBOX
    m_oidAIStateActee = OBJECT_INVALID;
    m_nCurrentAction = ACTION_TYPE_INVALID;
#else
    m_nCurrentAction = ACTION_TYPE_INVALID;
    m_oidAIStateActee = OBJECT_INVALID;
#endif
    m_oidCurrentActionTarget = OBJECT_INVALID;
    unsigned long nDay;
    unsigned long nTime;
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    m_nLastUpdateCalendarDay = nDay;
    m_nLastUpdateTimeOfDay = nTime;
    m_pCreatureList = NULL;
    m_oidEncounter = OBJECT_INVALID;
    m_nEffectSpellId = -1;
    AddToVisibleList(GetId(), TRUE, TRUE);
    m_nLastVisibleCreaturesCheckCalendarDay = 0;
    m_nLastVisibleCreaturesCheckTimeOfDay = 0;
    m_nAttackMovementTimer = CREATURE_ATTACK_MOVEMENT_INTERVAL;
    m_nInjuredAnimationTimer = 1000;
    m_bBroadcastedAOOTo = FALSE;
    m_nTimedAnimationRemaining = 0;
    m_nCustomScriptEventId = -1;
    m_nVisionType = 0;
    m_bSilent = FALSE;
    m_bHasted = FALSE;
    m_bSlowed = FALSE;
    m_nGuardStanceFeat = 0;
    m_bAssuredHit = FALSE;
    m_bAssuredDeflection = FALSE;
    m_bHasAssuredDeflection = FALSE;
    m_bTaunt = FALSE;
    m_nPoisonState = 0;
    m_bDiseased = FALSE;
    m_nPoisonEffectID = -1;
    m_nCurrentStance = 0xFF;
    m_nCurrentForm = 0;
    m_bHasLegs = TRUE;
    m_bHasArms = TRUE;
    m_nCreatureSize = 0;
    m_sModelType = "";
    m_fWeaponScale = 0.0f;
    m_fPreferredAttackDistance = 0.0f;
    m_oidCounterSpellTarget = OBJECT_INVALID;
    m_bPickPocketAnimationPlayed = FALSE;
    m_bPickPocketTransferStarted = FALSE;
    m_bHealAnimationPlayed = FALSE;
    m_bMineActionStarted = FALSE;
    m_bLockAnimationPlayed = FALSE;
    m_bUnlockObjectAnimationPlayed = FALSE;
    m_bDropAnimationPlayed = FALSE;
    m_bPickUpItemAnimationPlayed = FALSE;
    m_bUseObjectAnimationPlayed = FALSE;
    m_bDoorSaberAnimationPlayed = FALSE;
    m_nLastStealthCheckCalendarDay = 0;
    m_nLastStealthCheckTimeOfDay = 0;
    m_nMoveSilentlyCheckRoll = rand() % 10 + 1;
    m_nHideCheckRoll = rand() % 10 + 1;
    m_nSpotCheckRoll = rand() % 10 + 1;
    m_nListenCheckRoll = rand() % 10 + 1;
    for (int nSkill = 0; nSkill < CREATURE_SKILL_COOLDOWN_COUNT; nSkill++)
        m_anSkillCooldowns[nSkill] = 0;
    m_nExcitedStateTimer = 0;
    m_nMoveSpeedTimer = 0;
    m_nRestStartDay = 0;
    m_nRestStartTime = 0;
    m_nRestHitPointsGained = 0;
    m_nRestForcePointsGained = 0;
    m_oidAttackTarget = OBJECT_INVALID;
    m_oidAttemptedMovementTarget = OBJECT_INVALID;
    m_oidAttemptedAttackTarget = OBJECT_INVALID;
    m_oidAttemptedMoveToTarget = OBJECT_INVALID;
    m_vLastAttackPosition = Vector();
    m_oidAttemptedSpellTarget = OBJECT_INVALID;
    m_oidSpellTarget = OBJECT_INVALID;
    m_oidGoingToBeAttackedBy = OBJECT_INVALID;
    m_oidLastHostileTarget = OBJECT_INVALID;
    m_nAttackAction = -1;
    m_nLastAttackAction = -1;
    m_nCombatSpellId = -1;
    m_nLastForcePowerUsed = -1;
    m_nLastSpecialAttack = 0;
    m_nLastCombatFeatUsed = 0;
    m_nLastAttackType = 0;
    m_nLastForcePowerSuccessful = -1;
    m_oidHealTarget = OBJECT_INVALID;
    m_bForcedWalk = FALSE;
    m_nSpecialWalkAnimation = 0;
    m_bInvitedToParty = FALSE;
    m_oidInvitedBy = OBJECT_INVALID;
    m_bPassiveAttackBehaviour = FALSE;
    m_bLastSpellUnReadied = FALSE;
    m_pJournal = NULL;
    m_ScriptVars.m_pCreature = this;
    m_nGold = 0;
    m_nComponent = 0;
    m_nChemical = 0;
    m_pInvitationsOffered = NULL;
    m_pInvitationsIgnored = NULL;
    m_bPlayerCharacter = FALSE;
    m_nQueuedAnimation = -1;
    m_nQueuedAnimationSlot = 0xFF;
    m_bQueuedAnimationLooping = 0;
    m_bAlreadyRemovedFromEncounter = FALSE;
    m_nLastItemCastSpellLevel = -1;
    m_bLastItemCastSpell = FALSE;
    m_oidLastSpellCastItem = OBJECT_INVALID;
    m_oidLastMineDetected = OBJECT_INVALID;
    m_bItemCastSpellBroadcastAOO = FALSE;
    m_fSecondaryRange = 0.0f;
    m_fPrimaryRange = 0.0f;
    m_nEquippedWeight = 0;
    m_nEncumbranceState = 0;
    m_bLastPickupFailed = TRUE;
    m_nChecksVisibleList = rand() % 100;
    m_nChecksHeartbeat = rand() % 100;
    m_bInTransit = FALSE;
    m_bPMIsDisguised = FALSE;
    m_nPMAppearance = 0;
    m_bExcludeFromPartyUpdate = FALSE;
    m_bUpdateCombatInformation = FALSE;
    m_nCharacterSheetDisplayCount = 0;
    m_nBodyBag = 0;
    m_bFacingAndAnimationDone = FALSE;
    m_nLastAttackedDay = 0;
    m_nLastAttackedTime = 0;
    m_pFollowInfo = NULL;
    m_nAnimationState = ANIMATION_STATE_MOVE_UNINITIALIZED;
    m_nNextAttacker = 0;
    m_pAttackerList = NULL;
    SetFadeOutTime(8000);
    m_fForcedMovementDistance = 0.0f;
    m_fForcedMovementHeight = 0.0f;
    m_bBodyFuel = FALSE;
    m_bRun = FALSE;
    m_bVisibleListUpdatePending = FALSE;
    m_nAttackedPartyLeaderState = 0;
    SetActivity(ACTIVITY_DETECT, TRUE, 0);
    m_nJoiningXP = 0;
    m_bLastInstantEquipLeft = FALSE;
    m_bLastInstantEquipRight = FALSE;
    m_nUseItemTimer = 0;
    m_fLightsaberThrowRate = 37.0f;
    m_bForceEquipClothing = FALSE;
    m_nStealthModeValue = 0;
    m_nItemUseState = 0;
    m_bDisableInjuredAnim = FALSE;
    m_nPathBlockedCount = 0;
    m_nBonusForcePoints = 0;
    m_nTotalDefenseStartDay = 0;
    m_nTotalDefenseStartTime = 0;
    m_bPlayerCreated = FALSE;
    m_bPreDialogPositionSaved = FALSE;
    m_vPreDialogPosition = Vector(0.0f, 0.0f, 0.0f);
    m_vPreDialogOrientation = Vector(0.0f, 0.0f, 0.0f);
    m_bIgnoreCrePath = 0;
}
// PC 0x0051A4A0 GOG 0x0051A500 Xbox 0x0018F0B0
CSWSCreature::~CSWSCreature()
{
    CSWSFaction* pFaction;
    CSWSModule* pModule;
    CSWSCreatureStats* pStats;
    if (GetArea() != NULL)
    {
        RemoveFromArea();
    }

    int nItemCount = m_pcItemRepository->m_lstItems.num;
    for (int nItem = nItemCount - 1; nItem >= 0; nItem--)
    {
        CSWSItem* pItem = m_pcItemRepository->ItemListGetItem(nItem);
        if (pItem != NULL)
        {
            delete pItem;
        }
    }

    for (int nSlot = 0; nSlot < CSWInventory::TOTAL_SLOT_COUNT; nSlot++)
    {
        CSWSItem* pItem = m_pInventory->GetItemInSlot(1 << nSlot);
        if (pItem != NULL)
        {
            delete pItem;
        }
    }

    pFaction = GetFaction();
    if (pFaction != NULL && !m_bPlayerCharacter)
    {
        pFaction->RemoveMember(GetId());
        pStats = m_pStats;
        pStats->m_nFactionId = -1;
    }
    if (m_pStats != NULL)
    {
        delete m_pStats;
        m_pStats = NULL;
    }

    g_pAppManager->m_pServerExoApp->GetServerAIMaster()->RemoveObject(this);
    pModule = g_pAppManager->m_pServerExoApp->GetModule();
    if (pModule != NULL)
    {
        pModule->RemoveObjectFromLookupTable(m_sTag, GetId());
    }
    if (m_pcPathfindInformation != NULL)
    {
        delete m_pcPathfindInformation;
        m_pcPathfindInformation = NULL;
    }
    if (m_pcCombatRound != NULL)
    {
        delete m_pcCombatRound;
        m_pcCombatRound = NULL;
    }
    if (m_pcItemRepository != NULL)
    {
        delete m_pcItemRepository;
        m_pcItemRepository = NULL;
    }
    if (m_pInventory != NULL)
    {
        delete m_pInventory;
        m_pInventory = NULL;
    }
    if (m_pCreatureList != NULL)
    {
        delete m_pCreatureList;
        m_pCreatureList = NULL;
    }
    if (m_lstVisibilityList.num > 0)
    {
        for (int nNode = m_lstVisibilityList.num - 1; nNode >= 0; nNode--)
        {
            CSWVisibilityNode* pNode = m_lstVisibilityList[nNode];
            m_lstVisibilityList.DelIndex(nNode);
            if (pNode != NULL)
            {
                delete pNode;
            }
        }
    }
    if (m_pJournal != NULL)
    {
        delete m_pJournal;
        m_pJournal = NULL;
    }
    if (m_pFollowInfo != NULL)
    {
        delete m_pFollowInfo;
        m_pFollowInfo = NULL;
    }
    if (m_pAttackerList != NULL)
    {
        delete m_pAttackerList;
        m_pAttackerList = NULL;
    }
}
// PC 0x0051A800 GOG 0x0051A860 Xbox 0x0018F3C0
void CSWSCreature::ActionManager(unsigned long nAction)
{
    CServerExoApp* pServer;

    pServer = g_pAppManager->GetServerExoApp();
    CSWSPlayer* pPlayer = pServer->GetClientObjectByObjectId(m_nId);
    if (pPlayer != NULL)
    {
        ComputeAIState();
        if ((nAction == ACTION_MANAGER_SPELL || nAction == ACTION_MANAGER_DIALOG) && m_nAIStateAction < 10)
        {
            (this)->ClearAllActions(TRUE);
        }
        if (nAction == ACTION_MANAGER_REST || nAction == ACTION_MANAGER_COMBAT)
        {
            (this)->ClearAllActions(TRUE);
        }
    }
}
// PC 0x0051A860 GOG 0x0051A8C0 Xbox 0x0018F420
void CSWSCreature::ActivityManager(unsigned long nAction)
{
    if (NWSCREATURE_DEBUG)
    {
        EXOLOG("CSWSCreature::ActivityManager() following leader %d\n", GetCurrentlyFollowingLeader());
    }
    if (nAction != ACTIVITY_ACTION_COUNTERSPELL)
    {
        SetActivity(ACTIVITY_GROUP_HIGH, FALSE, 0);
    }
    if (nAction == ACTIVITY_ACTION_COUNTERSPELL)
    {
        ClearActivities(ACTIVITY_GROUP_BASIC);
    }
    else if (nAction == ACTIVITY_ACTION_CLEAR_MODES)
    {
        ClearActivities(ACTIVITY_GROUP_ALL_LOW);
    }
}
// PC 0x00511280 GOG 0x005112E0 Xbox 0x001863A0
BOOL CSWSCreature::ReplaceEquipItemActions(CSWSItem* pItem, unsigned long nSlot,
                                         BOOL bInstant, int nEquipFlags)
{
    OBJECT_ID oidItem = pItem->GetId();
    BOOL bReplaced = FALSE;
    CExoLinkedListNode* pPos;
    if (!bInstant && m_pcCombatRound->m_pScheduledActions != NULL)
    {
        pPos = m_pcCombatRound->m_pScheduledActions->GetHeadPos();
        while (pPos != NULL)
        {
            CSWSCombatRoundAction* pAction = m_pcCombatRound->m_pScheduledActions->GetAtPos(pPos);
            if (pAction != NULL && pAction->m_nActionType == CSWSCombatRoundAction::ACTION_EQUIP_ITEM &&
                (pAction->m_nInventorySlot == nSlot || pAction->m_oidTarget == oidItem))
            {
                bReplaced = TRUE;
                pAction->m_nInventorySlot = nSlot;
                pAction->m_oidTarget = oidItem;
                break;
            }
            m_pcCombatRound->m_pScheduledActions->GetNext(pPos);
        }
    }
    if (!bReplaced)
    {
        pPos = m_lQueuedActions.GetHeadPos();
        while (pPos != NULL)
        {
            CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pPos);
            if (pAction != NULL && pAction->m_nActionId == ACTION_EQUIP_ITEM)
            {
                OBJECT_ID oidQueuedItem;
                unsigned long nQueuedSlot;
                memcpy(&oidQueuedItem,
                       &pAction->m_pParameter[CSWSObjectActionNode::EQUIP_ITEM_PARAMETER],
                       sizeof(oidQueuedItem));
                memcpy(&nQueuedSlot,
                       &pAction->m_pParameter[CSWSObjectActionNode::EQUIP_SLOT_PARAMETER],
                       sizeof(nQueuedSlot));
                if (nQueuedSlot == nSlot || oidQueuedItem == oidItem)
                {
                    bReplaced = TRUE;
                    pAction->m_pParameter[CSWSObjectActionNode::EQUIP_SLOT_PARAMETER] = (void*)nSlot;
                    pAction->m_pParameter[CSWSObjectActionNode::EQUIP_ITEM_PARAMETER] = (void*)oidItem;
                    pAction->m_pParameter[CSWSObjectActionNode::EQUIP_FLAGS_PARAMETER] = (void*)nEquipFlags;
                    break;
                }
            }
            m_lQueuedActions.GetNext(pPos);
        }
    }
    return bReplaced;
}
// PC 0x00511390 GOG 0x005113F0 Xbox 0x001864B0
#ifdef _XBOX
BOOL CSWSCreature::AddEquipItemActions(CSWSItem* pItem,  // Xbox 0x001864B0
                                     unsigned long nInventorySlot,
                                     BOOL bAddToFront, BOOL bIgnoreCombatRound,
                                     int nEquipFlags, int nAttackFlags,
                                     BOOL bSkipInventoryCheck)
#else
BOOL CSWSCreature::AddEquipItemActions(CSWSItem* pItem,
                                     unsigned long nInventorySlot,
                                     BOOL bAddToFront, BOOL bIgnoreCombatRound,
                                     int nEquipFlags, int nAttackFlags,
                                     BOOL bSkipReplace, BOOL bSkipInventoryCheck)
#endif
{
    if (m_pInventory != NULL && !bSkipInventoryCheck &&
        (nInventorySlot == INVENTORY_SLOT_ARMOUR ||
         nInventorySlot == INVENTORY_SLOT_HEAD ||
         nInventorySlot == INVENTORY_SLOT_RIGHTHAND ||
         nInventorySlot == INVENTORY_SLOT_LEFTHAND) &&
        pItem != NULL && m_pInventory->GetItemInInventory(pItem))
    {
        return FALSE;
    }
    CSWSPlayer* pPlayer =
        g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
    CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
    OBJECT_ID oidItem = pItem->GetId();
    if (!m_bCommandable)
    {
        if (pPlayer != NULL && pMessage != NULL)
        {
            pMessage->SendServerToPlayerInventory_EquipCancel(
                pPlayer->m_nPlayerId, oidItem, nInventorySlot);
        }
        return FALSE;
    }
    if (m_bCombatState == TRUE && m_nItemUseState == COMBAT_STATE_NOTIFY &&
        nInventorySlot == INVENTORY_SLOT_ARMOUR)
    {
        if (pPlayer != NULL && pMessage != NULL)
        {
            pMessage->SendServerToPlayerInventory_EquipCancel(
                pPlayer->m_nPlayerId, oidItem, nInventorySlot);
        }
        SendFeedbackMessage(FEEDBACK_CANNOT_EQUIP_ARMOUR_IN_COMBAT, NULL);
        return FALSE;
    }
#ifdef _XBOX
    if (ReplaceEquipItemActions(pItem, nInventorySlot, bIgnoreCombatRound,
                                nEquipFlags))
#else
    if (!bSkipReplace &&
        ReplaceEquipItemActions(pItem, nInventorySlot, bIgnoreCombatRound,
                                nEquipFlags))
#endif
    {
        return TRUE;
    }
    if (m_bCombatState == TRUE && m_nItemUseState == COMBAT_STATE_NOTIFY &&
        !bIgnoreCombatRound)
    {
        m_pcCombatRound->AddEquipAction(oidItem, nInventorySlot, nEquipFlags,
                                       nAttackFlags);
        return TRUE;
    }
    if (bAddToFront)
    {
        AddActionToFront(CSWSObject::ACTION_EQUIP_ITEM,
            CSWSObject::ACTION_GROUP_NEW, CSWSObject::ACTION_PARAM_OBJECT,
            &oidItem, CSWSObject::ACTION_PARAM_INTEGER, &nInventorySlot,
            CSWSObject::ACTION_PARAM_INTEGER, &nEquipFlags,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        return TRUE;
    }
    AddAction(CSWSObject::ACTION_EQUIP_ITEM,
        CSWSObject::ACTION_GROUP_NEW, CSWSObject::ACTION_PARAM_OBJECT,
        &oidItem, CSWSObject::ACTION_PARAM_INTEGER, &nInventorySlot,
        CSWSObject::ACTION_PARAM_INTEGER, &nEquipFlags,
        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    return TRUE;
}
// PC 0x00511540 GOG 0x005115A0 Xbox 0x00186660
BOOL CSWSCreature::ReplaceUnequipItemActions(CSWSItem* pItem,
                                             OBJECT_ID oidTargetRepository,
                                             BOOL bUseActionQueue, int nFlags)
{
    OBJECT_ID oidItem = pItem->GetId();
    BOOL bReplaced = FALSE;
    CExoLinkedListNode* pPosition;

    if (!bUseActionQueue && m_pcCombatRound->m_pScheduledActions != NULL)
    {
        pPosition = m_pcCombatRound->m_pScheduledActions->GetHeadPos();
        while (pPosition != NULL)
        {
            CSWSCombatRoundAction* pAction =
                m_pcCombatRound->m_pScheduledActions->GetAtPos(pPosition);
            if (pAction != NULL &&
                pAction->m_nActionType == CSWSCombatRoundAction::ACTION_UNEQUIP_ITEM &&
                pAction->m_oidTarget == oidItem)
            {
                bReplaced = TRUE;
                pAction->m_oidTarget = oidItem;
                break;
            }
            m_pcCombatRound->m_pScheduledActions->GetNext(pPosition);
        }
    }

    if (!bReplaced)
    {
        pPosition = m_lQueuedActions.GetHeadPos();
        while (pPosition != NULL)
        {
            CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pPosition);
            if (pAction != NULL && pAction->m_nActionId == ACTION_UNEQUIP_ITEM &&
                (OBJECT_ID)pAction->m_pParameter[CSWSObjectActionNode::UNEQUIP_ITEM_PARAMETER] == oidItem)
            {
                bReplaced = TRUE;
                pAction->m_pParameter[CSWSObjectActionNode::UNEQUIP_ITEM_PARAMETER] = (void*)oidItem;
                pAction->m_pParameter[CSWSObjectActionNode::UNEQUIP_FLAGS_PARAMETER] = (void*)nFlags;
                break;
            }
            m_lQueuedActions.GetNext(pPosition);
        }
    }
    return bReplaced;
}
// PC 0x00511640 GOG 0x005116A0 Xbox 0x00186760
BOOL CSWSCreature::AddUnequipActions(CSWSItem* pItem,
                                     OBJECT_ID oidRepository,
                                     BOOL bFront, BOOL bInstant, int nFlags,
                                     BOOL bInstantSwitch, BOOL bMerge)
{
    OBJECT_ID oidItem = pItem->GetId();
    CSWSPlayer* pPlayer =
        g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
    CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
    if (!m_bCommandable)
    {
        return FALSE;
    }
    if (m_bCombatState == TRUE && m_nItemUseState == COMBAT_STATE_NOTIFY)
    {
        CSWSItem* pArmour = m_pInventory->GetItemInSlot(INVENTORY_SLOT_ARMOUR);
        if (pArmour != NULL && pArmour->GetId() == oidItem)
        {
            if (pPlayer != NULL && pMessage != NULL)
            {
                pMessage->SendServerToPlayerInventory_UnequipCancel(
                    pPlayer->m_nPlayerId, oidItem);
            }
            SendFeedbackMessage(FEEDBACK_CANNOT_UNEQUIP_ARMOUR_IN_COMBAT, NULL);
            return FALSE;
        }
    }
    if (!ReplaceUnequipItemActions(pItem, oidRepository, bInstant, nFlags))
    {
        if (m_bCombatState == TRUE && m_nItemUseState == COMBAT_STATE_NOTIFY && !bInstant)
        {
            m_pcCombatRound->AddUnequipAction(oidItem, oidRepository, nFlags);
            return TRUE;
        }
        int nActionFlags = nFlags;
        int nActionInstantSwitch = bInstantSwitch;
        int nActionMerge = bMerge;
        if (bFront)
        {
            AddActionToFront(ACTION_UNEQUIP_ITEM, ACTION_GROUP_NEW,
                             ACTION_PARAM_OBJECT, &oidItem,
                             ACTION_PARAM_OBJECT, &oidRepository,
                             ACTION_PARAM_INTEGER, &nActionFlags,
                             ACTION_PARAM_INTEGER, &nActionInstantSwitch,
                             ACTION_PARAM_INTEGER, &nActionMerge,
                             0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                             0, NULL);
        }
        else
        {
            AddAction(ACTION_UNEQUIP_ITEM, ACTION_GROUP_NEW,
                      ACTION_PARAM_OBJECT, &oidItem,
                      ACTION_PARAM_OBJECT, &oidRepository,
                      ACTION_PARAM_INTEGER, &nActionFlags,
                      ACTION_PARAM_INTEGER, &nActionInstantSwitch,
                      ACTION_PARAM_INTEGER, &nActionMerge,
                      0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                      0, NULL);
        }
    }
    return TRUE;
}
// PC 0x005117F0 GOG 0x00511850 Xbox 0x00186910
BOOL CSWSCreature::AddDropItemActions(OBJECT_ID oidItem,
                                    const Vector& vPosition,
                                    BOOL bDropSingleItem)
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    if (pServer->GetItemByGameObjectID(oidItem) == NULL ||
        GetArea() == NULL)
    {
        return FALSE;
    }
    if (m_bCombatState == TRUE)
    {
        CSWSItem* pArmour = m_pInventory->GetItemInSlot(INVENTORY_SLOT_ARMOUR);
        if (pArmour != NULL && pArmour->GetId() == oidItem)
        {
            SendFeedbackMessage(FEEDBACK_CANNOT_DROP_ARMOUR_IN_COMBAT, NULL);
            return FALSE;
        }
    }
    if (!m_bCommandable)
    {
        return FALSE;
    }
    AddAction(CSWSObject::ACTION_DROP_ITEM, CSWSObject::ACTION_GROUP_NEW,
              CSWSObject::ACTION_PARAM_OBJECT, &oidItem,
              CSWSObject::ACTION_PARAM_FLOAT, (Vector*)&vPosition,
              CSWSObject::ACTION_PARAM_FLOAT, (void*)&vPosition.m_fY,
              CSWSObject::ACTION_PARAM_FLOAT, (void*)&vPosition.m_fZ,
              CSWSObject::ACTION_PARAM_INTEGER, &bDropSingleItem,
              0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    return TRUE;
}
// PC 0x005118B0 GOG 0x00511910 Xbox 0x001869D0
BOOL CSWSCreature::AddHealActions(OBJECT_ID oidTarget, OBJECT_ID oidItem,
                                  int nItemProperty)
{

    if (!m_pStats->GetCanUseSkill(CSWRules::SKILL_TREAT_INJURY))
    {
        SendFeedbackMessage(FEEDBACK_CANNOT_USE_SKILL, NULL);
        return FALSE;
    }
    if (!m_bCommandable)
    {
        return FALSE;
    }
    BOOL bFirstAction = TRUE;
    (this)
        ->AddAction(ACTION_HEAL, ACTION_GROUP_NEW, CSWSObject::ACTION_PARAM_OBJECT, &oidTarget, CSWSObject::ACTION_PARAM_OBJECT, &oidItem, CSWSObject::ACTION_PARAM_INTEGER, &nItemProperty,
                    CSWSObject::ACTION_PARAM_INTEGER, &bFirstAction, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL);
    return TRUE;
}
// PC 0x00511940 GOG 0x005119A0 Xbox 0x00186A60
void CSWSCreature::HandleHPRegeneration()
{
    if (GetMaxHitPoints() == GetCurrentHitPoints(TRUE))
    {
        return;
    }
    BOOL bDisableRegen = g_pAppManager->GetServerExoApp()->GetPartyTable()->m_bDisableRegen;
    if (!bDisableRegen)
    {
        float fHPBase = 0.0f;
        float fTimePerHP = 0.0f;
        float fConModBonus = 0.0f;
        float fSkillRankBonus = 0.0f;
#ifdef _XBOX
        CTwoDimArrays* pArrays = g_pRules->Get2DArrays();
        EXOXBOXASSERT(pArrays->m_pRegeneration);
        C2DA* pRegeneration = pArrays->m_pRegeneration;
#else
        C2DA* pRegeneration = g_pRules->Get2DArrays()->m_pRegeneration;
#endif
        CExoString sValue("VALUE");

        pRegeneration->GetFLOATEntry("TimePerHP", sValue, &fTimePerHP);
        if (!GetCombatState() || m_nItemUseState == COMBAT_STATE_EQUIPMENT)
        {
            pRegeneration->GetFLOATEntry("OutOfCombatHPBase", sValue, &fHPBase);
        }
        else
        {
            pRegeneration->GetFLOATEntry("InCombatHPBase", sValue, &fHPBase);
        }
        pRegeneration->GetFLOATEntry("ConModBonus", sValue, &fConModBonus);
        pRegeneration->GetFLOATEntry("SkillRankBons", sValue, &fSkillRankBonus);

        fHPBase += GetStats()->m_nConstitutionModifier * fConModBonus;
        unsigned short nRace = GetStats()->m_nRace;
        if (nRace == CSWRace::CRACE_DROID)
        {
            fHPBase += GetStats()->GetSkillRank(CSWRules::SKILL_REPAIR, NULL) * fSkillRankBonus;
        }
        else
        {
            fHPBase += GetStats()->GetSkillRank(CSWRules::SKILL_TREAT_INJURY, NULL) * fSkillRankBonus;
        }

        if (GetStats()->HasFeat(CSWFeat::FEAT_REGENERATE_VITALITY_POINTS))
        {
            fHPBase += 0.5f;
        }

        for (int nEffect = 0; nEffect < m_appliedEffects.num; nEffect++)
        {
            CGameEffect* pEffect = m_appliedEffects[nEffect];
            if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_VPREGENMODIFIER)
            {
                float fModifier = pEffect->GetInteger(0) * 0.01f;
                fHPBase += fHPBase;
            }
        }

        if (0.0001f > fTimePerHP)
        {
            fTimePerHP = 0.0001f;
        }
#ifdef _XBOX
        float fRate = max(0.0001f, 1.0f / fTimePerHP);

        fRate = fRate * (m_nAIUpdateDifference * 0.001f) * fHPBase;
        if (fRate != 0.0)
        {
            int nAdjustment = (short)GetStats()->AdjustHPAccumulatorBy(fRate);
            nAdjustment += GetCurrentHitPoints(TRUE);
            int nNewHitPoints = (int)min(GetMaxHitPoints(), (float)nAdjustment);
            if (nNewHitPoints < 1)
            {
                nNewHitPoints = 1;
            }
            SetCurrentHitPoints(nNewHitPoints);
        }
#else
        float fRate = 1.0f / fTimePerHP;
        if (0.0001f > fRate)
        {
            fRate = 0.0001f;
        }

        float fAdjustment = fRate * (m_nAIUpdateDifference * 0.001f) * fHPBase;
        if (fAdjustment != 0.0)
        {
            int nAdjustment = (short)GetStats()->AdjustHPAccumulatorBy(fAdjustment);
            nAdjustment += GetCurrentHitPoints(TRUE);
            float fNewHitPoints = (float)nAdjustment;
            int nNewHitPoints = (int)min(GetMaxHitPoints(), fNewHitPoints);
            if (nNewHitPoints < 1)
            {
                nNewHitPoints = 1;
            }
            SetCurrentHitPoints(nNewHitPoints);
        }
#endif
    }
}
// PC 0x00511CC0 GOG 0x00511D20 Xbox 0x00186DA0
void CSWSCreature::SpawnInHeartbeatPerception(BOOL bForce)
{
    unsigned long nDay = 0, nTime = 0;
    unsigned long nElapsedDay = 0, nElapsedTime = 0;
    unsigned long nPerceptionElapsedDay = 0, nPerceptionElapsedTime = 0;
    CServerAIMaster* pAIMaster = g_pAppManager->GetServerExoApp()->GetServerAIMaster();
    g_pAppManager->GetServerExoApp()->GetActiveTimer(GetId())->GetWorldTime(&nDay, &nTime);
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->SubtractWorldTimes(
        nDay, nTime, m_nLastHeartbeatScriptCalendarDay, m_nLastHeartbeatScriptTimeOfDay, &nElapsedDay, &nElapsedTime);
    BOOL bCreationScriptFired = m_bCreationScriptFired;
    if (!bCreationScriptFired)
    {
        HandleAutoBalancing();
        CExoString& sSpawn = m_sScripts[SCRIPT_SPAWN];
        g_pVirtualMachine->RunScript(&sSpawn, m_nId, TRUE);
    }
    if ((bForce == TRUE && nElapsedTime >= m_nHeartbeatInterval) || !m_bCreationScriptFired)
    {
        m_nChecksHeartbeat++;
        if (m_nAILevel != CServerAIMaster::AI_LEVEL_EMPTY_AREA_CREATURE || m_nChecksHeartbeat >= (m_nHeartbeatInterval >> CREATURE_HEARTBEAT_COUNT_SHIFT) ||
            !m_bCreationScriptFired)
        {
            m_nChecksHeartbeat = 0;
            if ((!m_bCreationScriptFired || m_nLastHeartbeatScriptTimeOfDay != 0) &&
                !GetDead() && !GetIsPCDying())
            {
                int nDebilitated = m_nState;
                if (nDebilitated == CSWSEffectListHandler::STATE_CONFUSION ||
                    nDebilitated == CSWSEffectListHandler::STATE_DROID_CONFUSED)
                {
                    m_bCommandable = FALSE;
                }
                CExoString& sHeartbeat = m_sScripts[CREATURE_SCRIPT_HEARTBEAT];
                g_pVirtualMachine->RunScript(&sHeartbeat, m_nId, TRUE);
                unsigned char nStateScript = CREATURE_SCRIPT_HEARTBEAT;
                switch (m_nState)
                {
                case CREATURE_STATE_SCRIPT_STATE_11:
                    nStateScript = CREATURE_STATE_SCRIPT_OTHER;
                    break;
                case CSWSEffectListHandler::STATE_FEAR:
                    nStateScript = CREATURE_STATE_SCRIPT_FEAR;
                    break;
                case CSWSEffectListHandler::STATE_CONFUSION:
                case CSWSEffectListHandler::STATE_DROID_CONFUSED:
                    nStateScript = CREATURE_STATE_SCRIPT_CONFUSION;
                    break;
                }
                if (nStateScript != CREATURE_SCRIPT_HEARTBEAT)
                {
                    CExoString sScript;
                    g_pRules->Get2DArrays()->GetStateScripts()->GetCExoStringEntry(
                        nStateScript, "SCRIPTNAME", &sScript);
                    g_pVirtualMachine->RunScript(&sScript, m_nId, TRUE);
                    m_bCommandable = FALSE;
                }
                CleanInvitationLists();
            }
            m_nLastHeartbeatScriptCalendarDay = nDay;
            m_nLastHeartbeatScriptTimeOfDay = nTime;
            m_nHeartbeatInterval = rand() % CREATURE_HEARTBEAT_RANDOM_INTERVAL + CREATURE_HEARTBEAT_BASE_INTERVAL;
        }
    }
    g_pAppManager->GetServerExoApp()->GetActiveTimer(GetId())->GetWorldTime(&nDay, &nTime);
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->SubtractWorldTimes(
        nDay, nTime, m_nLastVisibilityDay, m_nLastVisibilityTime, &nElapsedDay, &nElapsedTime);
    if (!m_bCreationScriptFired ||
        (!m_bInParty && ((m_bPlayerCharacter && bForce == TRUE && nElapsedTime >= m_nVisibilityInterval) ||
                            (!m_bPlayerCharacter && bForce == TRUE && nElapsedTime >= CREATURE_IDLE_PERCEPTION_INTERVAL))))
    {
        UpdateVisibleList(VISIBLE_LIST_UPDATE_PARTY);
        m_nVisibilityInterval = rand() % CREATURE_VISIBILITY_RANDOM_INTERVAL + CREATURE_VISIBILITY_BASE_INTERVAL;
    }
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->SubtractWorldTimes(
        nDay, nTime, m_nLastVisibleCreaturesCheckCalendarDay, m_nLastVisibleCreaturesCheckTimeOfDay,
        &nPerceptionElapsedDay, &nPerceptionElapsedTime);
    if (!m_bCreationScriptFired ||
        (m_bPlayerCharacter && bForce == TRUE && nPerceptionElapsedTime >= CREATURE_ACTIVE_PERCEPTION_INTERVAL) ||
        (!m_bPlayerCharacter && bForce == TRUE && nPerceptionElapsedTime >= CREATURE_IDLE_PERCEPTION_INTERVAL))
    {
        m_nChecksVisibleList++;
        if (m_nAILevel != CServerAIMaster::AI_LEVEL_EMPTY_AREA_CREATURE || (int)m_nChecksVisibleList >= CREATURE_PERCEPTION_UPDATE_LIMIT || !m_bCreationScriptFired)
        {
            m_nChecksVisibleList = rand() % CREATURE_PERCEPTION_RANDOM_COUNT;
            if (m_nLastVisibleCreaturesCheckTimeOfDay != 0 || !m_bCreationScriptFired)
            {
                if (m_bInParty)
                    UpdateVisibleList(VISIBLE_LIST_UPDATE_ALL);
                else
                    UpdateVisibleList(VISIBLE_LIST_UPDATE_NONPARTY);
            }
            m_nLastVisibleCreaturesCheckCalendarDay = nDay;
            m_nLastVisibleCreaturesCheckTimeOfDay = nTime;
            CSWSArea* pArea = GetArea();
            if (pArea != NULL && pArea->m_nPlayersInArea == 0 && m_nAILevel != CServerAIMaster::AI_LEVEL_EMPTY_AREA_CREATURE)
                pAIMaster->SetAILevel(this, CServerAIMaster::AI_LEVEL_EMPTY_AREA_CREATURE);
        }
    }
    if (!m_bCreationScriptFired)
        m_bCreationScriptFired = TRUE;
}
// PC 0x00512120 GOG 0x00512180 Xbox 0x001871D0
void CSWSCreature::MergeItem(CSWSItem* pItem, CSWSItem* pMergeItem)
{
    CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType());
    if (pBaseItem->m_nMaxStackSize > 1)
    {
        if (pItem->MergeItem(pMergeItem))
        {
            RemoveItem(pMergeItem, FALSE, FALSE, NULL);
            delete pMergeItem;
        }
        else if (GetInventory()->GetItemInInventory(pItem) == TRUE)
        {
            BOOL bFound = FALSE;
            unsigned long nSlotFlag;
            for (int nSlot = 0; nSlot < CSWInventory::TOTAL_SLOT_COUNT; nSlot++)
            {
                CSWSItem* pEquippedItem = GetInventory()->GetItemInSlot(1 << nSlot);
                if (pEquippedItem != NULL && pEquippedItem->GetId() == pItem->GetId())
                {
                    bFound = TRUE;
                    nSlotFlag = 1 << nSlot;
                    break;
                }
            }
            if (bFound == TRUE)
            {
                AddEquipItemActions(pMergeItem, nSlotFlag, FALSE, FALSE, 0, 0, FALSE);
            }
        }
    }
}
void CSWSCreature::SplitItem(CSWSItem* pItem, int nCount)  // PC 0x005121F0 GOG 0x00512250 Xbox 0x001872A0
{
    CItemRepository* pRepository = GetItemRepository(TRUE);
    if (pItem->GetPossessor() != m_nId)
    {
        CGameObject* pPossessor = g_pAppManager->GetServerExoApp()->GetGameObject(pItem->GetPossessor());
        if (pPossessor->AsSWSItem() == NULL)
        {
            return;
        }
        CSWSItem* pContainer = pPossessor->AsSWSItem();
        if (pContainer->GetPossessor() == GetId() &&
            pContainer->m_pItemRepository != NULL)
        {
            pRepository = pContainer->m_pItemRepository;
        }
    }

    CSWSItem* pSplitItem = pItem->SplitItem(nCount);
    if (pSplitItem != NULL)
    {
        if (!pRepository->AddItem(&pSplitItem, FALSE, FALSE, TRUE))
        {
            pSplitItem->AddToArea(GetArea(), m_vPosition.m_fX, m_vPosition.m_fY,
                                  m_vPosition.m_fZ);
        }
    }
}
// PC 0x005122E0 GOG 0x00512340 Xbox 0x00187390
BOOL CSWSCreature::EvaluateLock(CSWSObject* pObject, BOOL bLocked)
{
    CServerAIMaster* pAIMaster = g_pAppManager->GetServerExoApp()->GetServerAIMaster();
    if (pObject->AsSWSDoor() != NULL)
    {
        CSWSDoor* pDoor = pObject->AsSWSDoor();
        BOOL bDoorLocked = pDoor->m_bLocked;
        if (bDoorLocked == bLocked)
        {
            return TRUE;
        }
        if (pDoor->m_sKeyName.IsEmpty())
        {
            return FALSE;
        }
        OBJECT_ID oidKey = GetItemRepository(TRUE)->FindItemWithTag(pDoor->m_sKeyName.LowerCase());
        CSWSItem* pKey = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidKey);
        if (pKey != NULL)
        {
            if ((unsigned char)pDoor->m_bAutoRemoveKey)
            {
                pAIMaster->AddEventDeltaTime(0, 0, GetId(), pKey->GetId(),
                    CServerAIMaster::EVENT_DECREMENT_STACKSIZE);
            }
            pDoor->m_bLocked = bLocked;
            SendFeedbackMessage(FEEDBACK_KEY_USED, NULL);
            return TRUE;
        }
        for (int nSlot = 0; nSlot < CSWInventory::TOTAL_SLOT_COUNT; nSlot++)
        {
            pKey = GetInventory()->GetItemInSlot(1 << nSlot);
            if (pKey != NULL && pKey->m_sTag == pDoor->m_sKeyName)
            {
                if ((unsigned char)pDoor->m_bAutoRemoveKey)
                {
                    pAIMaster->AddEventDeltaTime(0, 0, GetId(), pKey->GetId(),
                        CServerAIMaster::EVENT_DECREMENT_STACKSIZE);
                }
                pDoor->m_bLocked = bLocked;
                SendFeedbackMessage(FEEDBACK_KEY_USED, NULL);
                return TRUE;
            }
        }
    }
    else if (pObject->AsSWSPlaceable() != NULL)
    {
        CSWSPlaceable* pPlaceable = pObject->AsSWSPlaceable();
        if (pPlaceable->m_bLocked == bLocked)
        {
            return TRUE;
        }
        if (pPlaceable->m_sKeyName.IsEmpty())
        {
            return FALSE;
        }
        OBJECT_ID oidKey = GetItemRepository(TRUE)->FindItemWithTag(pPlaceable->m_sKeyName);
        CSWSItem* pKey = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidKey);
        if (pKey != NULL)
        {
            if (pPlaceable->m_bAutoRemoveKey)
            {
                pAIMaster->AddEventDeltaTime(0, 0, GetId(), pKey->GetId(),
                    CServerAIMaster::EVENT_DECREMENT_STACKSIZE);
            }
            pPlaceable->m_bLocked = bLocked;
            SendFeedbackMessage(FEEDBACK_KEY_USED, NULL);
            return TRUE;
        }
        for (int nSlot = 0; nSlot < CSWInventory::TOTAL_SLOT_COUNT; nSlot++)
        {
            pKey = GetInventory()->GetItemInSlot(1 << nSlot);
            if (pKey != NULL && pKey->m_sTag == pPlaceable->m_sKeyName)
            {
                if (pPlaceable->m_bAutoRemoveKey)
                {
                    pAIMaster->AddEventDeltaTime(0, 0, GetId(), pKey->GetId(),
                        CServerAIMaster::EVENT_DECREMENT_STACKSIZE);
                }
                pPlaceable->m_bLocked = bLocked;
                SendFeedbackMessage(FEEDBACK_KEY_USED, NULL);
                return TRUE;
            }
        }
    }
    return FALSE;
}
// PC 0x005125C0 GOG 0x00512620 Xbox 0x00187680
void CSWSCreature::SetAnimation(int nRequestedAnimation)
{
    int nAnimation = nRequestedAnimation;

    if (nAnimation == CREATURE_ANIMATION_COMBAT_READY ||
        nAnimation == CREATURE_ANIMATION_LOOPING_PAUSE)
    {
        switch (m_nAmbientAnimationState)
        {
        case AMBIENT_STATE_STUN: nAnimation = CREATURE_ANIMATION_LOOPING_PAUSE_DRUNK; break;
        case AMBIENT_STATE_CHOKE: nAnimation = CREATURE_ANIMATION_FIREFORGET_CHOKE; break;
        case AMBIENT_STATE_FORCE_PUSH: nAnimation = CREATURE_ANIMATION_FORCE_PUSH; break;
        case AMBIENT_STATE_10: nAnimation = CREATURE_ANIMATION_AMBIENT_10; break;
        case AMBIENT_STATE_FORCE_JUMP_TARGET: nAnimation = CREATURE_ANIMATION_FORCE_JUMP_TARGET; break;
        case AMBIENT_STATE_DEAD_FRONT: nAnimation = CREATURE_ANIMATION_LOOPING_DEAD; break;
        case AMBIENT_STATE_DEAD_BACK: nAnimation = CREATURE_ANIMATION_DEAD1; break;
        case AMBIENT_STATE_DEAD_PRONE: nAnimation = CREATURE_ANIMATION_LOOPING_DEAD_PRONE; break;
        case AMBIENT_STATE_WHIRLWIND: nAnimation = CREATURE_ANIMATION_WHIRLWIND; break;
        case AMBIENT_STATE_HORRIFIED: nAnimation = CREATURE_ANIMATION_LOOPING_HORROR; break;
        case AMBIENT_STATE_DROID_STUN: nAnimation = CREATURE_ANIMATION_LOOPING_DEACTIVATE; break;
        case AMBIENT_STATE_SLEEP: nAnimation = CREATURE_ANIMATION_LOOPING_SLEEP; break;
        case AMBIENT_STATE_HOLD: nAnimation = CREATURE_ANIMATION_PARALYZED; break;
        case AMBIENT_STATE_KNOCKDOWN: nAnimation = CREATURE_ANIMATION_LOOPING_PRONE; break;
        case AMBIENT_STATE_CRUSH: nAnimation = 10416; break;
        case AMBIENT_STATE_SIT_AND_MEDITATE: nAnimation = CREATURE_ANIMATION_LOOPING_SIT_AND_MEDITATE; break;
        default:
            nAnimation = int(m_bCombatState != FALSE) + CREATURE_ANIMATION_LOOPING_PAUSE;
            break;
        }
    }
    else if (nAnimation == CREATURE_ANIMATION_DEFAULT)
        nAnimation = CREATURE_ANIMATION_LOOPING_PAUSE;

    BOOL bInjured = FALSE;
    if (g_pAppManager->GetServerExoApp()->IsInjured(GetId()))
    {
        CSWCCreature* pCharacter = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
        if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode !=
                CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED ||
            (pCharacter != NULL &&
             g_pAppManager->GetClientExoApp()->ServerToClientObjectId(GetId()) !=
                 pCharacter->GetObjectId()))
        {
            bInjured = TRUE;
        }
    }
    if (bInjured)
    {
        if (nAnimation == CREATURE_ANIMATION_WALK)
            nAnimation = CREATURE_ANIMATION_INJURED_WALK;
        else if (nAnimation == CREATURE_ANIMATION_RUN)
            nAnimation = CREATURE_ANIMATION_INJURED_RUN;
    }
    else if ((nAnimation == CREATURE_ANIMATION_WALK ||
              nAnimation == CREATURE_ANIMATION_RUN) &&
             (m_nActivity & ACTIVITY_STEALTH) && !m_pStats->HasFeat(CSWFeat::FEAT_STEALTH_RUN))
        nAnimation = CREATURE_ANIMATION_STEALTH_WALK;

    if ((!GetDead() && !GetDeadTemp()) ||
        nAnimation == CREATURE_ANIMATION_LOOPING_DEAD ||
        nAnimation == CREATURE_ANIMATION_DEAD1 ||
        nAnimation == CREATURE_ANIMATION_LOOPING_DEAD_PRONE)
    {
        CSWCCreature* pClientCreature = GetClientCreature();
        if (pClientCreature == NULL ||
            !pClientCreature->AnimationFireAndForget(nAnimation) ||
            m_nAnimation != nAnimation)
            SetDirtyFlag(DIRTY_ANIMATION_INDEX);
        m_nAnimation = nAnimation;
    }
}
// PC 0x00512810 GOG 0x00512870 Xbox 0x001878D0
int CSWSCreature::GetPauseReadyAnimation()
{
    CSWCCreature* pClientCreature = GetClientCreature();

    if (pClientCreature != NULL)
    {
        return pClientCreature->GetPauseReadyAnimation();
    }
    return m_bCombatState ? 10001 : 10000;
}
// PC 0x0051AAE0 GOG 0x0051AB40 Xbox 0x0018F6A0
BOOL CSWSCreature::AddItemCastSpellActions(OBJECT_ID oidItem,
    int nItemProperty, int nItemOption, Vector vTarget, OBJECT_ID oidTarget,
    BOOL bItemOption, BOOL bTargetLocation, BOOL bCombatAction, BOOL bInstant)
{
    BOOL bPathfinding = TRUE;
    if (!bInstant)
    {
        m_pcCombatRound->AddSWItemSpellAction(oidItem, nItemProperty, nItemOption,
            vTarget, oidTarget, bTargetLocation, bItemOption);
        if (!m_bCombatState && m_pcCombatRound->GetActionPending())
        {
            ActionManager(ACTION_MANAGER_COMBAT);
        }
        if (GetNodeById(ACTION_COMBAT) == NULL)
        {
            BOOL bCombat = TRUE;
            AddAction(ACTION_COMBAT, ACTION_GROUP_NEW,
                ACTION_PARAM_INTEGER, &bCombat,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL);
        }
        return TRUE;
    }
    m_oidAttemptedSpellTarget = OBJECT_INVALID;
    m_oidSpellTarget = OBJECT_INVALID;
    float fX = vTarget.m_fX;
    float fY = vTarget.m_fY;
    float fZ = vTarget.m_fZ;
    if (oidTarget != OBJECT_INVALID)
    {
        CSWSObject* pTarget = (CSWSObject*)g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
        if (pTarget == NULL || pTarget->GetArea() != GetArea())
            return FALSE;
        vTarget = pTarget->m_vPosition;
        if (pTarget->AsSWSCreature() != NULL && pTarget->GetId() != GetId() && !GetInParty())
        {
            CSWVisibilityNode* pVisible = GetVisibleListElement(oidTarget);
            if (pVisible == NULL ||
                pVisible->m_nSanctuary == CSWVisibilityNode::SANCTUARY_SAVE_FAILED ||
                (pVisible->m_bInvisible && !pVisible->m_bSeen))
                return FALSE;
        }
    }
    CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem == NULL)
        return FALSE;
    CSWItemProperty* pProperty = pItem->GetActiveProperty(nItemProperty);

    unsigned long nSpellId;
    if (pProperty != NULL)
        nSpellId = pProperty->m_nSubtype;
    nSpellId = ConvertGrenadeSpellID(nSpellId);
    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpellId);
    if (pSpell == NULL || GetArea() == NULL || !m_bCommandable)
        return FALSE;
    OBJECT_ID oidArea = GetArea()->GetId();
    float fRange = ComputeSpellRange(pSpell->m_sRange, oidTarget);
    BOOL bRun = TRUE;
    BOOL bMoveAdded = FALSE;
    unsigned short nGroupId = ACTION_GROUP_NEW;
    BOOL bCheckRange = TRUE;
    if (!bCombatAction)
    {
        Vector vDelta = vTarget - m_vPosition;
        if (vDelta.m_fX * vDelta.m_fX + vDelta.m_fY * vDelta.m_fY +
            vDelta.m_fZ * vDelta.m_fZ > fRange * fRange)
        {
            AddMoveToPointAction(ACTION_GROUP_NEW, vTarget, oidArea, oidTarget,
                bRun, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE, Vector(), 0, 0, bPathfinding);
            bMoveAdded = TRUE;
            nGroupId = ACTION_GROUP_LAST;
        }
        if (oidTarget != OBJECT_INVALID)
        {
            BOOL bInstantCheck = FALSE;
            AddAction(ACTION_CHECK_MOVE_TO_OBJECT_RADIUS, nGroupId,
                ACTION_PARAM_OBJECT, &oidTarget,
                ACTION_PARAM_INTEGER, &bRun,
                ACTION_PARAM_FLOAT, &fRange,
                ACTION_PARAM_FLOAT, &fRange,
                ACTION_PARAM_INTEGER, &bCheckRange,
                ACTION_PARAM_INTEGER, &bInstantCheck,
                ACTION_PARAM_INTEGER, &bPathfinding,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL);
            if (!bMoveAdded)
                nGroupId = ACTION_GROUP_LAST;
            AddAction(ACTION_CHANGE_FACING_OBJECT, nGroupId,
                ACTION_PARAM_OBJECT, &oidTarget,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL);
        }
        else
        {
            AddAction(ACTION_CHECK_MOVE_TO_POINT_RADIUS, nGroupId,
                ACTION_PARAM_FLOAT, &fX,
                ACTION_PARAM_FLOAT, &fY,
                ACTION_PARAM_FLOAT, &fZ,
                ACTION_PARAM_OBJECT, &oidArea,
                ACTION_PARAM_OBJECT, &oidTarget,
                ACTION_PARAM_INTEGER, &bRun,
                ACTION_PARAM_FLOAT, &fRange,
                ACTION_PARAM_INTEGER, &bPathfinding,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL);
            if (!bMoveAdded)
                nGroupId = ACTION_GROUP_LAST;
            AddAction(ACTION_CHANGE_FACING_POINT, nGroupId,
                ACTION_PARAM_FLOAT, &fX,
                ACTION_PARAM_FLOAT, &fY,
                ACTION_PARAM_FLOAT, &fZ,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL);
        }
        AddAction(ACTION_ITEM_CAST_SPELL, nGroupId,
            ACTION_PARAM_OBJECT, &oidItem,
            ACTION_PARAM_INTEGER, &nItemProperty,
            ACTION_PARAM_INTEGER, &nItemOption,
            ACTION_PARAM_OBJECT, &oidTarget,
            ACTION_PARAM_FLOAT, &fX,
            ACTION_PARAM_FLOAT, &fY,
            ACTION_PARAM_FLOAT, &fZ,
            0, NULL,
            0, NULL,
            0, NULL,
            0, NULL,
            0, NULL,
            0, NULL);
    }
    else
    {
        AddActionToFront(ACTION_ITEM_CAST_SPELL, ACTION_GROUP_NEW,
            ACTION_PARAM_OBJECT, &oidItem,
            ACTION_PARAM_INTEGER, &nItemProperty,
            ACTION_PARAM_INTEGER, &nItemOption,
            ACTION_PARAM_OBJECT, &oidTarget,
            ACTION_PARAM_FLOAT, &fX,
            ACTION_PARAM_FLOAT, &fY,
            ACTION_PARAM_FLOAT, &fZ,
            0, NULL,
            0, NULL,
            0, NULL,
            0, NULL,
            0, NULL,
            0, NULL);
        if (oidTarget != OBJECT_INVALID)
        {
            AddActionToFront(ACTION_CHANGE_FACING_OBJECT, ACTION_GROUP_LAST,
                ACTION_PARAM_OBJECT, &oidTarget,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL);
            BOOL bInstantCheck = FALSE;
            AddActionToFront(ACTION_CHECK_MOVE_TO_OBJECT_RADIUS, ACTION_GROUP_LAST,
                ACTION_PARAM_OBJECT, &oidTarget,
                ACTION_PARAM_INTEGER, &bRun,
                ACTION_PARAM_FLOAT, &fRange,
                ACTION_PARAM_FLOAT, &fRange,
                ACTION_PARAM_INTEGER, &bCheckRange,
                ACTION_PARAM_INTEGER, &bInstantCheck,
                ACTION_PARAM_INTEGER, &bPathfinding,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL);
        }
        else
        {
            AddActionToFront(ACTION_CHANGE_FACING_POINT, ACTION_GROUP_LAST,
                ACTION_PARAM_FLOAT, &fX,
                ACTION_PARAM_FLOAT, &fY,
                ACTION_PARAM_FLOAT, &fZ,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL);
            AddActionToFront(ACTION_CHECK_MOVE_TO_POINT_RADIUS, ACTION_GROUP_LAST,
                ACTION_PARAM_FLOAT, &fX,
                ACTION_PARAM_FLOAT, &fY,
                ACTION_PARAM_FLOAT, &fZ,
                ACTION_PARAM_OBJECT, &oidArea,
                ACTION_PARAM_OBJECT, &oidTarget,
                ACTION_PARAM_INTEGER, &bRun,
                ACTION_PARAM_FLOAT, &fRange,
                ACTION_PARAM_INTEGER, &bPathfinding,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL, 0, NULL);
        }
        Vector vDelta = vTarget - m_vPosition;
        float fDistanceSquared = vDelta.m_fX * vDelta.m_fX + vDelta.m_fY * vDelta.m_fY +
            vDelta.m_fZ * vDelta.m_fZ;
        if (fDistanceSquared > fRange * fRange)
        {
            AddMoveToPointActionToFront(ACTION_GROUP_LAST, vTarget, oidArea, oidTarget, bRun, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE, Vector(), 0, 0, bPathfinding);
            if (GetInParty() && fDistanceSquared > 0.25f)
            {
                CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                int nIndex = pClient->GetSWParty()->GetIndex(
                    pClient->ServerToClientObjectId(GetId()));
                if (nIndex >= 0)
                {
#ifdef _XBOX
                    CSWPartyMemberData* pMember = pClient->GetSWParty()->GetMemberData(nIndex); pMember->SetCombatMessage(CSWPartyMemberData::COMBAT_MESSAGE_APPROACH_TARGET);
#else
                    CSWParty* pParty = pClient->GetSWParty(); pParty->m_aPartyMemberData[nIndex].SetCombatMessage(CSWPartyMemberData::COMBAT_MESSAGE_APPROACH_TARGET);
#endif
                }
            }
        }
    }
    if (!bTargetLocation)
        m_oidAttemptedSpellTarget = oidTarget;
    else
        m_oidAttemptedSpellTarget = GetArea()->GetId();
    return TRUE;
}
// PC 0x0051B2D0 GOG 0x0051B330 Xbox 0x0018FEB0
BOOL CSWSCreature::AddCastSpellActions(unsigned long nSpellId, int nMultiClass,
    int nSpellLevel, int nMetamagic, BOOL bOverride, Vector vTarget,
    OBJECT_ID oidTarget, int nActionFlags, BOOL bTargetLocation,
    BOOL bAddToFront, BOOL bFake, unsigned char nProjectilePath, BOOL bInstant,
    int nFeat, unsigned char nSpellLikeClass, BOOL bDirect)
{
    if (!bDirect)
    {
        m_pcCombatRound->AddSWSpellAction(nSpellId, nMultiClass, nSpellLevel,
            nMetamagic, bOverride, vTarget, oidTarget, bTargetLocation, bFake,
            nProjectilePath, bInstant, nFeat, nSpellLikeClass, nActionFlags);
        if (!m_bCombatState && !m_pcCombatRound->GetActionPending())
        {
            ActionManager(ACTION_MANAGER_COMBAT);
        }
        if (GetNodeById(ACTION_COMBAT) != NULL)
            return TRUE;
        BOOL bCombat = TRUE;
        AddAction(ACTION_COMBAT, ACTION_GROUP_NEW,
            ACTION_PARAM_INTEGER, &bCombat,
            0, NULL,
            0, NULL,
            0, NULL,
            0, NULL,
            0, NULL,
            0, NULL,
            0, NULL,
            0, NULL,
            0, NULL,
            0, NULL,
            0, NULL,
            0, NULL);
        return TRUE;
    }

    m_oidAttemptedSpellTarget = OBJECT_INVALID;
    m_oidSpellTarget = OBJECT_INVALID;
    int nSpellLikeClassValue = nSpellLikeClass;
    if (!bFake && !bOverride && nMultiClass != CASTING_CLASS_INNATE_FF)
    {
        CSWSCreatureStats* pStats = m_pStats;
        if (nMultiClass == CASTING_CLASS_INNATE_FE)
        {
            if (!pStats->GetIsInSpellLikeAbilityList(nSpellId))
                return FALSE;
        }
        else if (!pStats->GetSpellUsesLeft(nSpellId, nMultiClass, nSpellLevel, nMetamagic))
            return FALSE;
    }
    CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (!bFake && pObject != NULL && pObject->AsSWSCreature() != NULL &&
        pObject->GetId() != GetId() && !GetInParty())
    {
        CSWVisibilityNode* pVisible = GetVisibleListElement(oidTarget);
        if (pVisible == NULL ||
            pVisible->m_nSanctuary == CSWVisibilityNode::SANCTUARY_SAVE_FAILED ||
            (pVisible->m_bInvisible && !pVisible->m_bSeen))
            return FALSE;
    }
    float fX = vTarget.m_fX;
    float fY = vTarget.m_fY;
    float fZ = vTarget.m_fZ;
    if (oidTarget != OBJECT_INVALID)
    {
        CGameObject* pTargetObject;
        if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                oidTarget, &pTargetObject) != CGameObjectArray::SUCCESS)
            return FALSE;
        if (pTargetObject->m_nObjectType <= OBJECT_TYPE_AREA)
            return FALSE;
        CSWSArea* pTargetArea = ((CSWSObject*)pTargetObject)->GetArea();
        if (pTargetArea != GetArea())
            return FALSE;
        vTarget = ((CSWSObject*)pTargetObject)->m_vPosition;
    }
    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpellId);
    if (pSpell == NULL || GetArea() == NULL || !m_bCommandable)
        return FALSE;
    OBJECT_ID oidArea = GetArea()->GetId();
    float fRange = ComputeSpellRange(pSpell->m_sRange, oidTarget);
    BOOL bRun = TRUE;
    int nProjectileFlags = nProjectilePath;
    if (bFake)
        nProjectileFlags |= SWSOBJECT_CAST_SPELL_FAKE_FLAG;
    if (bInstant)
        nProjectileFlags |= SWSOBJECT_CAST_SPELL_INSTANT_FLAG;
    BOOL bMoveAdded = FALSE;
    unsigned short nGroupId = ACTION_GROUP_NEW;
    BOOL bCheckRange = TRUE;
    if (bInstant == TRUE)
    {
        if (bAddToFront)
        {
            AddActionToFront(ACTION_CAST_SPELL, ACTION_GROUP_NEW,
                ACTION_PARAM_INTEGER, &nSpellId,
                ACTION_PARAM_INTEGER, &nMultiClass,
                ACTION_PARAM_INTEGER, &nSpellLevel,
                ACTION_PARAM_INTEGER, &nMetamagic,
                ACTION_PARAM_INTEGER, &bOverride,
                ACTION_PARAM_OBJECT, &oidTarget,
                ACTION_PARAM_FLOAT, &fX,
                ACTION_PARAM_FLOAT, &fY,
                ACTION_PARAM_FLOAT, &fZ,
                ACTION_PARAM_INTEGER, &nProjectileFlags,
                ACTION_PARAM_INTEGER, &nFeat,
                ACTION_PARAM_INTEGER, &nSpellLikeClassValue,
                0, NULL);
        }
        else
        {
            AddAction(ACTION_CAST_SPELL, ACTION_GROUP_NEW,
                ACTION_PARAM_INTEGER, &nSpellId,
                ACTION_PARAM_INTEGER, &nMultiClass,
                ACTION_PARAM_INTEGER, &nSpellLevel,
                ACTION_PARAM_INTEGER, &nMetamagic,
                ACTION_PARAM_INTEGER, &bOverride,
                ACTION_PARAM_OBJECT, &oidTarget,
                ACTION_PARAM_FLOAT, &fX,
                ACTION_PARAM_FLOAT, &fY,
                ACTION_PARAM_FLOAT, &fZ,
                ACTION_PARAM_INTEGER, &nProjectileFlags,
                ACTION_PARAM_INTEGER, &nFeat,
                ACTION_PARAM_INTEGER, &nSpellLikeClassValue,
                0, NULL);
        }
        return TRUE;
    }
    if (!bAddToFront)
    {
        BOOL bPathfinding = TRUE;
        Vector vDelta = vTarget - m_vPosition;
        if (vDelta * vDelta > fRange * fRange)
        {
            AddMoveToPointAction(ACTION_GROUP_NEW, vTarget, oidArea, oidTarget,
                bRun, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE, Vector(), 0, 0, bPathfinding);
            bMoveAdded = TRUE;
            nGroupId = ACTION_GROUP_LAST;
            BOOL bInstantCheck = TRUE;
            if (oidTarget != OBJECT_INVALID)
            {
                AddAction(ACTION_CHECK_MOVE_TO_OBJECT_RADIUS, ACTION_GROUP_LAST,
                    ACTION_PARAM_OBJECT, &oidTarget,
                    ACTION_PARAM_INTEGER, &bRun,
                    ACTION_PARAM_FLOAT, &fRange,
                    ACTION_PARAM_FLOAT, &fRange,
                    ACTION_PARAM_INTEGER, &bCheckRange,
                    ACTION_PARAM_INTEGER, &bInstantCheck,
                    ACTION_PARAM_INTEGER, &bPathfinding,
                    0, NULL,
                    0, NULL,
                    0, NULL,
                    0, NULL,
                    0, NULL,
                    0, NULL);
            }
            else
            {
                AddAction(ACTION_CHECK_MOVE_TO_POINT_RADIUS, ACTION_GROUP_LAST,
                    ACTION_PARAM_FLOAT, &fX,
                    ACTION_PARAM_FLOAT, &fY,
                    ACTION_PARAM_FLOAT, &fZ,
                    ACTION_PARAM_OBJECT, &oidArea,
                    ACTION_PARAM_OBJECT, &oidTarget,
                    ACTION_PARAM_INTEGER, &bRun,
                    ACTION_PARAM_FLOAT, &fRange,
                    0, NULL,
                    0, NULL,
                    0, NULL,
                    0, NULL,
                    0, NULL,
                    0, NULL);
            }
        }
        if (oidTarget != OBJECT_INVALID)
        {
            AddAction(ACTION_CHANGE_FACING_OBJECT, nGroupId,
                ACTION_PARAM_OBJECT, &oidTarget,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL);
        }
        else
        {
            AddAction(ACTION_CHANGE_FACING_POINT, nGroupId,
                ACTION_PARAM_FLOAT, &fX,
                ACTION_PARAM_FLOAT, &fY,
                ACTION_PARAM_FLOAT, &fZ,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL);
        }
        if (!bMoveAdded)
            nGroupId = ACTION_GROUP_LAST;
        AddAction(ACTION_CAST_SPELL, nGroupId,
            ACTION_PARAM_INTEGER, &nSpellId,
            ACTION_PARAM_INTEGER, &nMultiClass,
            ACTION_PARAM_INTEGER, &nSpellLevel,
            ACTION_PARAM_INTEGER, &nMetamagic,
            ACTION_PARAM_INTEGER, &bOverride,
            ACTION_PARAM_OBJECT, &oidTarget,
            ACTION_PARAM_FLOAT, &fX,
            ACTION_PARAM_FLOAT, &fY,
            ACTION_PARAM_FLOAT, &fZ,
            ACTION_PARAM_INTEGER, &nProjectileFlags,
            ACTION_PARAM_INTEGER, &nFeat,
            ACTION_PARAM_INTEGER, &nSpellLikeClassValue,
            0, NULL);
    }
    else
    {
        BOOL bPathfinding = TRUE;
        AddActionToFront(ACTION_CAST_SPELL, ACTION_GROUP_NEW,
            ACTION_PARAM_INTEGER, &nSpellId,
            ACTION_PARAM_INTEGER, &nMultiClass,
            ACTION_PARAM_INTEGER, &nSpellLevel,
            ACTION_PARAM_INTEGER, &nMetamagic,
            ACTION_PARAM_INTEGER, &bOverride,
            ACTION_PARAM_OBJECT, &oidTarget,
            ACTION_PARAM_FLOAT, &fX,
            ACTION_PARAM_FLOAT, &fY,
            ACTION_PARAM_FLOAT, &fZ,
            ACTION_PARAM_INTEGER, &nProjectileFlags,
            ACTION_PARAM_INTEGER, &nFeat,
            ACTION_PARAM_INTEGER, &nSpellLikeClassValue,
            0, NULL);
        BOOL bInstantCheck = FALSE;
        if (oidTarget != OBJECT_INVALID)
        {
            AddActionToFront(ACTION_CHANGE_FACING_OBJECT, ACTION_GROUP_LAST,
                ACTION_PARAM_OBJECT, &oidTarget,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL);
            AddActionToFront(ACTION_CHECK_MOVE_TO_OBJECT_RADIUS, ACTION_GROUP_LAST,
                ACTION_PARAM_OBJECT, &oidTarget,
                ACTION_PARAM_INTEGER, &bRun,
                ACTION_PARAM_FLOAT, &fRange,
                ACTION_PARAM_FLOAT, &fRange,
                ACTION_PARAM_INTEGER, &bCheckRange,
                ACTION_PARAM_INTEGER, &bInstantCheck,
                ACTION_PARAM_INTEGER, &bPathfinding,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL);
        }
        else
        {
            AddActionToFront(ACTION_CHANGE_FACING_POINT, ACTION_GROUP_LAST,
                ACTION_PARAM_FLOAT, &fX,
                ACTION_PARAM_FLOAT, &fY,
                ACTION_PARAM_FLOAT, &fZ,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL);

            AddActionToFront(ACTION_CHECK_MOVE_TO_POINT_RADIUS, ACTION_GROUP_LAST,
                ACTION_PARAM_FLOAT, &fX,
                ACTION_PARAM_FLOAT, &fY,
                ACTION_PARAM_FLOAT, &fZ,
                ACTION_PARAM_OBJECT, &oidArea,
                ACTION_PARAM_OBJECT, &oidTarget,
                ACTION_PARAM_INTEGER, &bRun,
                ACTION_PARAM_FLOAT, &fRange,
                ACTION_PARAM_FLOAT, &bPathfinding,
                0, NULL,
                0, NULL,
                0, NULL,
                0, NULL, 0, NULL);
        }
        Vector vDelta = vTarget - m_vPosition;
        float fDistanceSquared = vDelta * vDelta;
        if (fDistanceSquared > fRange * fRange)
        {
            AddMoveToPointActionToFront(ACTION_GROUP_LAST, vTarget, oidArea, oidTarget, bRun, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE, Vector(), 0, 0, bPathfinding);
            if (GetInParty() && fDistanceSquared > 0.25f)
            {
                CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                OBJECT_ID oidClient = pClient->ServerToClientObjectId(GetId());
                int nIndex = pClient->GetSWParty()->GetIndex(oidClient);
                if (nIndex >= 0)
                {
#ifdef _XBOX
                    CSWPartyMemberData* pMember = pClient->GetSWParty()->GetMemberData(nIndex); pMember->SetCombatMessage(CSWPartyMemberData::COMBAT_MESSAGE_APPROACH_TARGET);
#else
                    CSWParty* pParty = pClient->GetSWParty(); pParty->m_aPartyMemberData[nIndex].SetCombatMessage(CSWPartyMemberData::COMBAT_MESSAGE_APPROACH_TARGET);
#endif
                }
            }
        }
    }
    if (!bTargetLocation)
        m_oidAttemptedSpellTarget = oidTarget;
    else
        m_oidAttemptedSpellTarget = GetArea()->GetId();
    return TRUE;
}
// PC 0x0051BC10 GOG 0x0051BC70 Xbox 0x00190800
BOOL CSWSCreature::AddMineActions(OBJECT_ID oidMine, unsigned char nAction,
                                  OBJECT_ID oidTarget, const Vector& vTarget,
                                  OBJECT_ID oidArea)
{
    float fX, fY, fZ;
    if (!m_bCommandable)
        return FALSE;
    if (nAction == ACTION_SET_MINE && GetArea() != NULL &&
        !GetArea()->GetPlayerCanSetMines())
        return FALSE;
    ActionManager(CSWSCreature::ACTION_MANAGER_DIALOG);
    CGameObject* pMine = g_pAppManager->GetServerExoApp()->GetGameObject(oidMine);
    if (pMine == NULL)
        return FALSE;
    CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if ((nAction == ACTION_DISARM_MINE || nAction == ACTION_RECOVER_MINE) &&
        ((pMine->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER &&
          !pMine->AsSWSTrigger()->m_bTrapDisarmable &&
          pMine->AsSWSTrigger()->GetTrapFlag() == TRUE) ||
         (pMine->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR &&
          !pMine->AsSWSDoor()->GetDisarmable() &&
          pMine->AsSWSDoor()->GetTrapped() == TRUE) ||
         (pMine->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE &&
          !pMine->AsSWSPlaceable()->m_bTrapDisarmable &&
          pMine->AsSWSPlaceable()->GetTrapFlag() == TRUE)))
        return FALSE;
    if (!m_pStats->GetCanUseSkill(CSWRules::SKILL_DEMOLITIONS))
        return FALSE;
    if (nAction == ACTION_SET_MINE)
    {
        fX = vTarget.m_fX;
        fY = vTarget.m_fY;
        fZ = vTarget.m_fZ;
        AddAction(ACTION_SET_MINE, ACTION_GROUP_NEW,
                  ACTION_PARAM_OBJECT, &oidMine, ACTION_PARAM_OBJECT, &oidTarget,
                  ACTION_PARAM_FLOAT, &fX, ACTION_PARAM_FLOAT, &fY,
                  ACTION_PARAM_FLOAT, &fZ,
                  0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        return TRUE;
    }
    else
    {
        AddAction(nAction, ACTION_GROUP_NEW, ACTION_PARAM_OBJECT, &oidMine,
                  0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                  0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    }
    return TRUE;
}
// PC 0x0051BE10 GOG 0x0051BE70 Xbox 0x00190A10
int CSWSCreature::AddCutsceneAttackActions(OBJECT_ID oidTarget, int nAnimation,
                                           int nAttackResult, int nDamage)
{
    m_pcCombatRound->AddCutsceneAttackAction(oidTarget, nAnimation, nAttackResult, nDamage);
    if (!m_bCombatState)
    {
        ActionManager(ACTION_MANAGER_COMBAT);
    }
    if ((this)->GetNodeById(ACTION_COMBAT) == NULL)
    {
        nDamage = 1;
        (this)
            ->AddAction(ACTION_COMBAT, ACTION_GROUP_NEW, CSWSObject::ACTION_PARAM_INTEGER, &nDamage, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    }
    return 1;
}
// PC 0x0051BEB0 GOG 0x0051BF10 Xbox 0x00190AB0
int CSWSCreature::AddCutsceneMoveActions(OBJECT_ID oidTarget,
                                         const Vector& vTarget, BOOL bRun)
{
    m_pcCombatRound->AddCutsceneMoveActions(oidTarget, vTarget, bRun);
    if (!m_bCombatState)
    {
        ActionManager(ACTION_MANAGER_COMBAT);
    }
    if ((this)->GetNodeById(ACTION_COMBAT) == NULL)
    {
        bRun = TRUE;
        (this)
            ->AddAction(ACTION_COMBAT, ACTION_GROUP_NEW, CSWSObject::ACTION_PARAM_INTEGER, &bRun, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    }
    return 1;
}
static inline unsigned __int64 GetEffectId(CGameEffect* pEffect)
{
    return pEffect->m_nID;
}
static inline unsigned short GetRace(CSWSCreatureStats* pStats)
{
    return pStats->m_nRace;
}
// PC 0x0051BF60 GOG 0x0051BFC0 Xbox 0x00190B60
void CSWSCreature::AddToArea(CSWSArea* pArea, float fX, float fY, float fZ,
                            BOOL bLoadingGame, BOOL bUpdateSubAreas)
{
    CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()
        ->GetClientObjectByObjectId(m_nId);
    if (GetArea() != pArea || bLoadingGame == TRUE)
    {
        RemoveFromArea();
    }

    CServerAIMaster* pAIMaster = g_pAppManager->GetServerExoApp()->GetServerAIMaster();
    CGameObjectArray* pObjectArray = g_pAppManager->GetServerExoApp()->GetObjectArray();
    CGameObject* pObject;
    for (int i = 0; i < m_aLinkedAreaOfEffectObjects.num; i++)
    {
        if (pObjectArray->GetGameObject(m_aLinkedAreaOfEffectObjects[i], &pObject) ==
                CGameObjectArray::SUCCESS &&
            pObject->AsSWSAreaOfEffectObject() != NULL)
        {
            pObject->AsSWSAreaOfEffectObject()->AddToArea(pArea, fX, fY, fZ);
        }
    }

    if (pArea != NULL)
    {
        CExoString sModuleName = g_pAppManager->GetServerExoApp()->GetModuleName();
        if (sModuleName.CompareNoCase("261tel"))
        {
            if (GetRace(GetStats()) != CSWRace::CRACE_DROID)
            {
                BOOL bFound = FALSE;
                for (int nEffect = 0; nEffect < m_appliedEffects.num; nEffect++)
                {
                    CGameEffect* pEffect = m_appliedEffects[nEffect];
                    if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_VISUALEFFECT &&
                        pEffect->GetInteger(0) == 7003)
                    {
                        bFound = TRUE;
                        break;
                    }
                }
                if (!bFound)
                {
                    CGameEffect* pVisualEffect = new CGameEffect;
                    pVisualEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
                    pVisualEffect->m_nSubType = CGameEffect::DURATION_TYPE_PERMANENT |
                        (pVisualEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
                    pVisualEffect->SetCreator(GetId());
                    pVisualEffect->SetInteger(0, 7003);
                    ApplyEffect(pVisualEffect);
                }
            }
        }
        else if (GetRace(GetStats()) != CSWRace::CRACE_DROID)
        {
            for (int nEffect = 0; nEffect < m_appliedEffects.num; nEffect++)
            {
                CGameEffect* pEffect = m_appliedEffects[nEffect];
                if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_VISUALEFFECT &&
                    pEffect->GetInteger(0) == 7003)
                {
                    RemoveEffectById(GetEffectId(pEffect));
                    break;
                }
            }
        }

        if (GetArea() != pArea && pArea->GetId() != m_oidDesiredArea &&
            pPlayer != NULL)
        {
            CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
            if (pMessage != NULL)
            {
                m_oidDesiredArea = pArea->GetId();
                m_vDesiredAreaLocation = Vector(fX, fY, fZ);
                m_bDesiredAreaUpdateComplete = FALSE;
                pMessage->SendServerToPlayerArea_ClientArea(
                    pPlayer, pArea, fX, fY, fZ, m_vOrientation, FALSE);
                SetArea(NULL);
                SetPosition(Vector(fX, fY, fZ), FALSE, TRUE, FALSE);
                return;
            }
        }

        SetPosition(Vector(fX, fY, fZ), TRUE, TRUE, FALSE);
        if (GetArea() != pArea || bLoadingGame == TRUE)
        {
            pArea->AddObjectToArea(m_nId, !bLoadingGame);
        }
        SetArea(pArea);
        if (m_nAILevel == CServerAIMaster::AI_LEVEL_EMPTY_AREA_CREATURE &&
            pArea->m_nPlayersInArea > 0 && pAIMaster != NULL)
        {
            pAIMaster->SetAILevel(this, CServerAIMaster::AI_LEVEL_OCCUPIED_AREA_CREATURE);
        }
        if (m_nAILevel == CServerAIMaster::AI_LEVEL_OCCUPIED_AREA_CREATURE &&
            pArea->m_nPlayersInArea == 0 && pAIMaster != NULL)
        {
            pAIMaster->SetAILevel(this, CServerAIMaster::AI_LEVEL_EMPTY_AREA_CREATURE);
        }
        if (bUpdateSubAreas)
        {
            UpdateSubareasOnJumpPosition(m_vPosition, pArea->GetId(),
                !g_pAppManager->GetServerExoApp()->GetLoadFromSaveGame());
        }
    }
}
// PC 0x00512850 GOG 0x005128B0 Xbox 0x00187910
void CSWSCreature::RemoveFromArea(BOOL bLoading)
{
    if (GetArea() != NULL)
    {
        GetArea()->RemoveObjectFromArea(m_nId);
    }

    if (!bLoading)
    {
        ClearVisibleList();
        if (GetArea() != NULL)
        {
            CSWSArea* pArea = GetArea();
            CServerAIMaster* pAIMaster =
                g_pAppManager->GetServerExoApp()->GetServerAIMaster();
            for (int i = 0; i < pArea->m_aGameObjects.num; i++)
            {
                CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()
                    ->GetCreatureByGameObjectID(pArea->m_aGameObjects[i]);
                if (pCreature != NULL)
                {
                    CSWVisibilityNode* pNode = pCreature->GetVisibleListElement(GetId());
                    if (pNode != NULL)
                    {
                        if (pNode->m_bHeard)
                        {
                            CScriptEvent* pEvent = new CScriptEvent;
                            pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PERCEPTION;
                            pEvent->SetInteger(0, CScriptEvent::PERCEPTION_EVENT_LOST_HEARING);
                            pEvent->SetObjectID(0, GetId());
                            pAIMaster->AddEventDeltaTime(0, 0, GetId(), pCreature->GetId(),
                                CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                        }
                        if (pNode->m_bSeen)
                        {
                            CScriptEvent* pEvent = new CScriptEvent;
                            pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PERCEPTION;
                            pEvent->SetInteger(0, CScriptEvent::PERCEPTION_EVENT_LOST_SIGHT);
                            pEvent->SetObjectID(0, m_nId);
                            pAIMaster->AddEventDeltaTime(0, 0, GetId(), pCreature->GetId(),
                                CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                        }
                        pCreature->RemoveFromVisibleList(m_nId);
                    }
                }
            }
        }
    }

    CGameObjectArray* pObjectArray = g_pAppManager->GetServerExoApp()->GetObjectArray();
    CGameObject* pObject;
    for (int j = 0; j < m_aLinkedAreaOfEffectObjects.num; j++)
    {
        unsigned char nResult = pObjectArray->GetGameObject(m_aLinkedAreaOfEffectObjects[j], &pObject);
        if (nResult == CGameObjectArray::SUCCESS &&
            pObject->AsSWSAreaOfEffectObject() != NULL)
        {
            pObject->AsSWSAreaOfEffectObject()->RemoveFromArea();
        }
    }
    SetArea(NULL);
    SetPosition(Vector(0.0f, 0.0f, 0.0f), TRUE, TRUE, FALSE);
}
static inline int GetMode(CSWCCreature* pCreature)
{
    return pCreature->m_nMode;
}
// PC 0x0051C380 GOG 0x0051C3E0 Xbox 0x00190F80
void CSWSCreature::UpdateMineCheck()
{
    Vector vNearest;
    Vector vPosition;
    unsigned long nDay, nTime, nElapsedDay, nElapsedTime;
    g_pAppManager->GetServerExoApp()->GetActiveTimer(GetId())->GetWorldTime(&nDay, &nTime);
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->SubtractWorldTimes(
        nDay, nTime, m_nLastMineCheckCalendarDay, m_nLastMineCheckTimeOfDay, &nElapsedDay, &nElapsedTime);
    unsigned long nInterval;
    float fDistanceSquared;
    if (GetDetectMode() == 0)
    {
        nInterval = CREATURE_MINE_CHECK_SLOW_INTERVAL;
        fDistanceSquared = NWSCREATURE_MINE_CHECK_NEAR_DISTANCE_SQUARED;
    }
    else
    {
        nInterval = CREATURE_MINE_CHECK_FAST_INTERVAL;
        fDistanceSquared = NWSCREATURE_MINE_CHECK_FAR_DISTANCE_SQUARED;
    }
    if (nElapsedTime >= nInterval)
    {
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->m_nLastEvent[CREATURE_LAST_EVENT_MINE_CHECK] = 1;
        CSWSArea* pArea = GetArea();
        if (pArea != NULL)
        {
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
            vPosition = m_vPosition;
            BOOL bInParty = m_bInParty;
            for (int nObject = 0; nObject < pArea->m_pTrapList.num; nObject++)
            {
                CGameObject* pObject = pServer->GetGameObject(pArea->m_pTrapList[nObject]);
                if (pObject == NULL)
                    continue;
                int nRoll;
                if (GetDetectMode() == DETECT_MODE_ACTIVE || GetDetectMode() == DETECT_MODE_AUTOMATIC)
                    nRoll = g_pRules->RollDice(1, CREATURE_MINE_DETECT_DIE) + CREATURE_MINE_DETECT_BONUS;
                else
                    nRoll = g_pRules->RollDice(1, CREATURE_MINE_DETECT_DIE);
                CSWCCreature* pClientCreature = GetClientCreature();
                if (GetStats()->GetIsPC() == TRUE && pClientCreature != NULL &&
                    GetMode(pClientCreature) == CSWCCreature::MODE_SWDRIVE)
                {
                    if (pClientCreature->m_bDriveRunning)
                        nRoll -= 5;
                }
                else if (m_bRun)
                    nRoll -= 5;
                if (pObject->AsSWSTrigger() != NULL)
                {
                    CSWSTrigger* pTrigger = pObject->AsSWSTrigger();
                    pTrigger->CalculateNearestPoint(vPosition, &vNearest);
                    if (!pTrigger->m_poidCreatures.Contains(GetId()) &&
                        pTrigger->m_bTrapDetectable == TRUE)
                    {
                        Vector vDelta;
                        vDelta = vPosition - vNearest;
                        if (vDelta * vDelta <= fDistanceSquared &&
                            pTrigger->GetReputation(GetId(), FALSE) < MIN_FRIENDLY_REPUTATION &&
                            pTrigger->GetFactionId() != GetFactionId())
                        {
                            if (nRoll + m_pStats->GetSkillRank(CSWRules::SKILL_AWARENESS, NULL) >= pTrigger->GetDetectDC() ||
                                pTrigger->m_bTrapFlagged == TRUE)
                            {
                                CSWCCMessageData* pData = NULL;
                                if (!pTrigger->m_bTrapFlagged)
                                {
                                    pData = new CSWCCMessageData;
                                    pData->SetObjectID(0, GetId());
                                    pData->SetObjectID(1, pTrigger->GetId());
                                    pData->SetInteger(0, nRoll);
                                    pData->SetInteger(1, m_pStats->GetSkillRank(CSWRules::SKILL_AWARENESS, NULL));
                                    pData->SetInteger(2, pTrigger->GetDetectDC());
                                    BroadcastMineDetectionData(pData);
                                    delete pData;
                                }
                                if (bInParty == TRUE)
                                {
                                    for (int i = 0; i < pParty->GetNumCharacters(); i++)
                                    {
                                        CSWCCreature* pMember = pParty->GetCharacter(i);
                                        OBJECT_ID oidMember = pServer->ClientToServerObjectId(pMember->GetId());
                                        pTrigger->m_poidCreatures.AddUnique(oidMember);
                                    }
                                }
                                else
                                    pTrigger->m_poidCreatures.AddUnique(GetId());
                            }
                        }
                    }
                }
                if (pObject->AsSWSDoor() != NULL)
                {
                    CSWSDoor* pDoor = pObject->AsSWSDoor();
                    if (!pDoor->m_poidCreatures.Contains(GetId()) &&
                        pDoor->m_bTrapDetectable == TRUE)
                    {
                        Vector vDelta;
                        vDelta = vPosition - pDoor->m_vPosition;
                        float fDistance = vDelta * vDelta;
                        if (fDistance <= fDistanceSquared &&
                            pObject->AsSWSDoor()->GetReputation(GetId(), FALSE) < MIN_FRIENDLY_REPUTATION &&
                            pObject->AsSWSDoor()->GetFactionId() != GetFactionId())
                        {
                            if (nRoll + m_pStats->GetSkillRank(CSWRules::SKILL_AWARENESS, NULL) >= pDoor->GetDetectDC() ||
                                (unsigned char)pDoor->m_bTrapFlagged == TRUE)
                            {
                                if (bInParty == TRUE)
                                {
                                    for (int i = 0; i < pParty->GetNumCharacters(); i++)
                                    {
                                        CSWCCreature* pMember = pParty->GetCharacter(i);
                                        OBJECT_ID oidMember = pServer->ClientToServerObjectId(pMember->GetId());
                                        pDoor->m_poidCreatures.AddUnique(oidMember);
                                    }
                                }
                                else
                                    pDoor->m_poidCreatures.AddUnique(GetId());
                            }
                        }
                    }
                }
                if (pObject->AsSWSPlaceable() != NULL)
                {
                    CSWSPlaceable* pPlaceable = pObject->AsSWSPlaceable();
                    if (!pPlaceable->m_poidCreatures.Contains(GetId()) &&
                        pPlaceable->m_bTrapDetectable == TRUE)
                    {
                        Vector vDelta;
                        vDelta = vPosition - pPlaceable->m_vPosition;
                        float fDistance = vDelta * vDelta;
                        if (fDistance <= fDistanceSquared &&
                            pObject->AsSWSPlaceable()->GetReputation(GetId(), FALSE) < MIN_FRIENDLY_REPUTATION &&
                            pObject->AsSWSPlaceable()->GetFactionId() != GetFactionId())
                        {
                            if (nRoll + m_pStats->GetSkillRank(CSWRules::SKILL_AWARENESS, NULL) >= pPlaceable->GetDetectDC() ||
                                (unsigned char)pPlaceable->m_bTrapFlagged == TRUE)
                            {
                                if (bInParty == TRUE)
                                {
                                    for (int i = 0; i < pParty->GetNumCharacters(); i++)
                                    {
                                        CSWCCreature* pMember = pParty->GetCharacter(i);
                                        OBJECT_ID oidMember = pServer->ClientToServerObjectId(pMember->GetId());
                                        pPlaceable->m_poidCreatures.AddUnique(oidMember);
                                    }
                                }
                                else
                                    pPlaceable->m_poidCreatures.AddUnique(GetId());
                            }
                        }
                    }
                }
            }
        }
        m_nLastMineCheckCalendarDay = nDay;
        m_nLastMineCheckTimeOfDay = nTime;
    }
}
// PC 0x0051FC00 GOG 0x0051FC60 Xbox 0x00194830
BOOL CSWSCreature::AddStanceActions(int nStance, OBJECT_ID oidTarget, int nAttackFlags,
                                    BOOL bClearActions, BOOL bAddToFront, BOOL bQueueAction)
{
    g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(m_nId);
    if (!m_bCommandable)
    {
        return FALSE;
    }

    switch (nStance)
    {
    case 0:
        if (!bQueueAction)
        {
            m_pcCombatRound->AddStanceAction(0, oidTarget, nAttackFlags);
            if (!m_bCombatState &&
                g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(m_nId) != NULL)
            {
                ComputeAIState();
                ClearAllActions(TRUE);
            }
            if (GetNodeById(ACTION_COMBAT) == NULL)
            {
                nStance = TRUE;
                AddActionToFront(ACTION_COMBAT, ACTION_GROUP_NEW,
                    ACTION_PARAM_INTEGER, &nStance,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            }
            return TRUE;
        }

        ComputeAIState();
        if (!m_bCommandable)
        {
            return FALSE;
        }
        if (bClearActions)
        {
            ClearAllActions(TRUE);
        }
        if (bAddToFront)
        {
            AddActionToFront(ACTION_STANCE_TOTAL_DEFENSE, ACTION_GROUP_NEW,
                ACTION_PARAM_OBJECT, &oidTarget,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        }
        else
        {
            AddAction(ACTION_STANCE_TOTAL_DEFENSE, ACTION_GROUP_NEW,
                ACTION_PARAM_OBJECT, &oidTarget,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        }
        BroadcastCombatStateToParty(m_nId);
        return TRUE;

    case 1:
        AddAction(ACTION_STANCE_MEDITATIVE, ACTION_GROUP_NEW,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        return TRUE;
    }
    return TRUE;
}
// PC 0x0051FDE0 GOG 0x0051FE40 Xbox 0x00194A10
BOOL CSWSCreature::AddAttackActions(OBJECT_ID oidTarget,
                                  unsigned short nSpecialAttack,
                                  int nAttackFlags, BOOL bPassive,
                                  BOOL bClearActions, BOOL bAddToFront,
                                  BOOL bQueueAction, int nActionType, int nAnimation,
                                  int nAnimationTime, int nAttacks, BOOL bUseAttackResult,
                                  int nAttackResult, int nAttackRollResult, int nDamage)
{
    if (!bQueueAction)
    {
        if (nAttackFlags != 0 && bClearActions)
        {
            ClearAllActions(TRUE);
            m_pcCombatRound->RemoveAllActions();
            m_pcCombatRound->ClearAllAttacks();
        }
        m_pcCombatRound->AddAttackAction(oidTarget, nSpecialAttack,
            nAttackFlags, CSWSCombatRound::ATTACK_ACTION_TIME, 1);
        if (!m_bCombatState)
        {
            ActionManager(ACTION_MANAGER_COMBAT);
        }
        if (GetNodeById(ACTION_COMBAT) == NULL)
        {
            BOOL bCombat = TRUE;
            AddActionToFront(ACTION_COMBAT, ACTION_GROUP_NEW,
                ACTION_PARAM_INTEGER, &bCombat,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        }
    }
    else
    {
        ComputeAIState();
        if (!m_bCommandable &&
            m_nState != CSWSEffectListHandler::STATE_CONFUSION &&
            m_nState != CSWSEffectListHandler::STATE_DROID_CONFUSED)
            return FALSE;
        CSWVisibilityNode* pVisible = GetVisibleListElement(oidTarget);
        if (pVisible != NULL &&
            pVisible->m_nSanctuary == CSWVisibilityNode::SANCTUARY_SAVE_FAILED)
            return FALSE;
        if (oidTarget != OBJECT_INVALID)
        {
            CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
            if (pObject != NULL && pObject->AsSWSCreature() != NULL &&
                GetAIStateReputation(oidTarget) == AI_STATE_REPUTATION_FRIEND &&
                m_nState != CSWSEffectListHandler::STATE_CONFUSION &&
                m_nState != CSWSEffectListHandler::STATE_DROID_CONFUSED)
            {
                SendFeedbackMessage(FEEDBACK_CANNOT_ATTACK_FRIEND, NULL);
                return FALSE;
            }
        }
        if (bClearActions)
            ClearAllActions(TRUE);
        if (oidTarget != OBJECT_INVALID)
        {
            if (bAddToFront)
            {
                AddActionToFront(ACTION_PHYSICAL_ATTACKS, ACTION_GROUP_NEW,
                    ACTION_PARAM_INTEGER, &bUseAttackResult, ACTION_PARAM_OBJECT, &oidTarget,
                    ACTION_PARAM_INTEGER, &nActionType, ACTION_PARAM_INTEGER, &nAnimation,
                    ACTION_PARAM_INTEGER, &nAnimationTime, ACTION_PARAM_INTEGER, &nAttacks,
                    ACTION_PARAM_INTEGER, &nSpecialAttack, ACTION_PARAM_INTEGER, &nAttackResult,
                    ACTION_PARAM_INTEGER, &nAttackRollResult, ACTION_PARAM_INTEGER, &nDamage,
                    0, NULL, 0, NULL, 0, NULL);
            }
            else
            {
                AddAction(ACTION_PHYSICAL_ATTACKS, ACTION_GROUP_NEW,
                    ACTION_PARAM_INTEGER, &bUseAttackResult, ACTION_PARAM_OBJECT, &oidTarget,
                    ACTION_PARAM_INTEGER, &nActionType, ACTION_PARAM_INTEGER, &nAnimation,
                    ACTION_PARAM_INTEGER, &nAnimationTime, ACTION_PARAM_INTEGER, &nAttacks,
                    ACTION_PARAM_INTEGER, &nSpecialAttack, ACTION_PARAM_INTEGER, &nAttackResult,
                    ACTION_PARAM_INTEGER, &nAttackRollResult, ACTION_PARAM_INTEGER, &nDamage,
                    0, NULL, 0, NULL, 0, NULL);
            }
            CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()
                ->GetCreatureByGameObjectID(oidTarget);
            if (pTarget != NULL && (pTarget->GetPlayerCharacter() == TRUE ||
                g_pAppManager->GetServerExoApp()->GetPartyTable()
                    ->GetIsLeader(pTarget->GetId()) == TRUE))
                pTarget->m_oidGoingToBeAttackedBy = GetId();
            BroadcastCombatStateToParty(GetId());
            if (pTarget != NULL)
                ResolveInitiative();
            if (!m_bCombatState && GetPlayerCharacter() == TRUE)
            {
                if (rand() % 4 < 3)
                    BroadcastBattleCry();
            }
            else if (GetInParty() == TRUE && rand() % 10 == 0)
                BroadcastBattleCry();
            if (m_oidAttemptedAttackTarget == OBJECT_INVALID)
                m_oidAttemptedAttackTarget = oidTarget;
            m_bPassiveAttackBehaviour = bPassive;
        }
        CSWSDoor* pDoor = g_pAppManager->GetServerExoApp()->GetDoorByGameObjectID(oidTarget);
        if (pDoor != NULL && pDoor->GetPlotObject() == TRUE)
        {
            CScriptEvent* pEvent = new CScriptEvent;
            pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_FAIL_TO_OPEN;
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
        }
        CSWSPlaceable* pPlaceable =
            g_pAppManager->GetServerExoApp()->GetPlaceableByGameObjectID(oidTarget);
        if (pPlaceable != NULL && pPlaceable->GetPlotObject() == TRUE)
        {
            CScriptEvent* pEvent = new CScriptEvent;
            pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_FAIL_TO_OPEN;
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
        }
    }
    return TRUE;
}
// PC 0x00525430 GOG 0x00525490 Xbox 0x0019A160
void CSWSCreature::AIUpdate()
{
    if (HurtPlayers != 0 && m_bInParty)
    {
        HurtPlayers = 0;
        SetCurrentHitPoints(1);
    }
    if (RenderAi != 0)
    {
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CSWSCreature* pPlayer = pServer->GetCreatureByGameObjectID(pServer->GetPlayerCreatureId());
        m_sTag.CStr();
        if (pPlayer != NULL)
            magnitude(m_vPosition - pPlayer->m_vPosition);
    }

    unsigned __int64 nUpdateStart = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CServerAIMaster* pAIMaster = pServer->GetServerAIMaster();
    CWorldTimer* pWorldTimer = pServer->GetWorldTimer();
    if ((GetStats()->GetIsPC() == TRUE || m_bInParty) &&
        m_nAILevel != CServerAIMaster::AI_LEVEL_PARTY_CREATURE)
        pAIMaster->SetAILevel(this, CServerAIMaster::AI_LEVEL_PARTY_CREATURE);
    SpawnInHeartbeatPerception(TRUE);

    unsigned long nDay = 0;
    unsigned long nTime = 0;
    unsigned long nElapsedDay = 0;
    unsigned long nElapsedTime = 0;
    pServer->GetActiveTimer(GetId())->GetWorldTime(&nDay, &nTime);
    pWorldTimer->SubtractWorldTimes(nDay, nTime, m_nLastUpdateCalendarDay, m_nLastUpdateTimeOfDay,
                                  &nElapsedDay, &nElapsedTime);
    m_nAIUpdateDifference = nElapsedTime;
    UpdateCombatRoundTimer();
    UpdateExcitedStateTimer();
    UpdateEffectList(nDay, nTime);
    RunActions(nDay, nTime, nUpdateStart);
    m_nLastUpdateCalendarDay = nDay;
    m_nLastUpdateTimeOfDay = nTime;

    CSWSArea* pArea = GetArea();
    if (pArea != NULL)
    {
        CSWSRoom* pRoom = NULL;
        Vector vPosition(m_vPosition);
        vPosition.m_fZ = pArea->ComputeHeight(m_vPosition, TRUE, &pRoom, &m_nRoomIndex);
        if (pRoom == NULL && m_bInParty)
        {
            if (GetId() != g_pAppManager->GetServerExoApp()->GetPlayerCreatureId() &&
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState == 0 &&
                !g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bAnimatedCut)
            {
                OBJECT_ID oidSelf = GetId();
                CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                OBJECT_ID oidClient = pClient->ServerToClientObjectId(oidSelf);
                int nIndex = pClient->GetSWParty()->GetIndex(oidClient);
                if (nIndex != -1)
                {
#ifdef _XBOX
                    CSWPartyMemberData* pMember = g_pAppManager->GetClientExoApp()->GetSWParty()->GetMemberData(nIndex);
#else
                    CSWPartyMemberData* pMember = &g_pAppManager->GetClientExoApp()->GetSWParty()->m_aPartyMemberData[nIndex];
#endif
                    if (pMember != NULL)
                    {
                        vPosition = pMember->m_vFollowPosition;
                        if (pArea->ComputeSafeLocation(vPosition, NWSCREATURE_PARTY_SAFE_LOCATION_RADIUS,
                            GetPathfindInformation(), TRUE, &vPosition))
                            vPosition.m_fZ = pArea->ComputeHeight(m_vPosition, TRUE, &pRoom, NULL);
                    }
                }
            }
        }
        if (m_nAnimationState == ANIMATION_STATE_FORCE_PUSH ||
            m_nAnimationState == ANIMATION_STATE_FORCE_JUMP)
        {
            float fHeight = m_fForcedMovementHeight;
            vPosition.m_fZ += fHeight;
        }
        SetPosition(vPosition, TRUE, FALSE, FALSE);
    }

    ComputeAIState();
    if (pArea != NULL)
        UpdateMineCheck();
    if (m_bCombatState == TRUE)
    {
        if (m_nItemUseState == COMBAT_STATE_NOTIFY)
            SetActivity(ACTIVITY_STEALTH, FALSE, 0);
        if (m_nCombatStateTimer <= 0)
            SetCombatState(FALSE, m_nItemUseState, FALSE);
        else if (!m_bCombatStateHeld)
            m_nCombatStateTimer -= m_nAIUpdateDifference;
    }
    if ((unsigned long)m_nUseItemTimer > 0)
    {
        if (m_nAIUpdateDifference >= (unsigned long)m_nUseItemTimer)
            m_nUseItemTimer = 0;
        else
            m_nUseItemTimer -= m_nAIUpdateDifference;
    }
    if (m_bCombatState == TRUE)
    {
        if (m_nAttackMovementTimer <= 0)
        {
            if (!GetDead())
                g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_END_ROUND], GetId(), TRUE);
            m_nAttackMovementTimer = CREATURE_ATTACK_MOVEMENT_INTERVAL;
        }
        m_nAttackMovementTimer -= m_nAIUpdateDifference;
    }

    if (!GetDead() && !GetDeadTemp() && m_bInParty)
    {
        HandleHPRegeneration();
        HandleFPRegeneration();
    }
    if (RenderHP != 0)
    {
        m_sTag.CStr();
        GetCurrentHitPoints();
        GetMaxHitPoints();
        GetMaxForcePoints();
    }

    OBJECT_ID oidPlayer = 0;
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    if (pClient != NULL)
    {
        CSWParty* pParty = pClient->GetSWParty();
        if (pParty != NULL)
        {
            CSWCCreature* pPlayer = pParty->GetCharacter(0);
            if (pPlayer != NULL)
            {
                oidPlayer = pPlayer->GetId();
                if (oidPlayer != 0)
                    oidPlayer = g_pAppManager->GetServerExoApp()->ClientToServerObjectId(pPlayer->GetId());
            }
        }
    }
    if ((RenderQA != 0 || RenderDEV != 0) && GetId() == oidPlayer &&
        g_pAppManager->GetClientExoApp()->GetModule() != NULL)
    {
        CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
        pModule->m_sModuleName.CStr();
    }

    if (m_bBroadcastedAOOTo == TRUE)
    {
        if (m_nTimedAnimationRemaining <= 0)
        {
            m_bBroadcastedAOOTo = FALSE;
            m_nTimedAnimationRemaining = 0;
        }
        else
            m_nTimedAnimationRemaining -= m_nAIUpdateDifference;
    }
    if (m_nAnimation == CREATURE_ANIMATION_RUN ||
        m_nAnimation == CREATURE_ANIMATION_FOOTSTEP_MOVE_10087 ||
        m_nAnimation == CREATURE_ANIMATION_FOOTSTEP_MOVE_10086)
    {
        if (m_nInjuredAnimationTimer <= 0)
            m_nInjuredAnimationTimer = CREATURE_INJURED_ANIMATION_INTERVAL;
        else
            m_nInjuredAnimationTimer -= m_nAIUpdateDifference;
    }
    if (m_bPlayerCharacter == TRUE)
    {
        unsigned long nPauseDay;
        unsigned long nPauseTime;
        unsigned long nQueueElapsedDay;
        unsigned long nQueueElapsedTime;
        pServer->GetPauseTimer()->GetWorldTime(&nPauseDay, &nPauseTime);
        pWorldTimer->SubtractWorldTimes(nPauseDay, nPauseTime,
            m_nLastActionQueueUpdateDay, m_nLastActionQueueUpdateTimeOfDay, &nQueueElapsedDay, &nQueueElapsedTime);
        if (nQueueElapsedTime >= CREATURE_PAUSED_QUEUE_INTERVAL)
        {
            UpdateActionQueue();
            m_nLastActionQueueUpdateDay = nPauseDay;
            m_nLastActionQueueUpdateTimeOfDay = nPauseTime;
        }
    }
    for (int i = 0; i < CREATURE_SKILL_COOLDOWN_COUNT; i++)
    {
        if (m_anSkillCooldowns[i] > 0)
        {
            if (m_anSkillCooldowns[i] > m_nAIUpdateDifference)
                m_anSkillCooldowns[i] -= m_nAIUpdateDifference;
            else
                m_anSkillCooldowns[i] = 0;
        }
    }
    if (g_bEnableMovementSpeedDebugging == TRUE)
    {
        if (m_nMoveSpeedTimer > m_nAIUpdateDifference)
            m_nMoveSpeedTimer -= m_nAIUpdateDifference;
        else
            m_nMoveSpeedTimer = CREATURE_MOVEMENT_DEBUG_INTERVAL;
    }
    if (m_bUpdateCombatInformation == TRUE)
    {
        GetStats()->UpdateCombatInformation();
        m_bUpdateCombatInformation = FALSE;
    }
    if (m_bCombatState == TRUE)
    {
        if (m_nAILevel == CServerAIMaster::AI_LEVEL_OCCUPIED_AREA_CREATURE ||
            m_nAILevel == CServerAIMaster::AI_LEVEL_EMPTY_AREA_CREATURE)
            pAIMaster->SetAILevel(this, CServerAIMaster::AI_LEVEL_NONPARTY_CREATURE);
    }
    else if (m_nAILevel == CServerAIMaster::AI_LEVEL_NONPARTY_CREATURE && pArea != NULL)
    {
        if (pArea->m_nPlayersInArea == 0)
            pAIMaster->SetAILevel(this, CServerAIMaster::AI_LEVEL_EMPTY_AREA_CREATURE);
        else
            pAIMaster->SetAILevel(this, CServerAIMaster::AI_LEVEL_OCCUPIED_AREA_CREATURE);
    }
    if (pArea != NULL)
    {
        if (pArea->m_bStealthXPEnabled)
        {
            if ((unsigned long)m_nAttackedPartyLeaderState > 0)
            {
                if ((unsigned long)m_nAttackedPartyLeaderState > m_nAIUpdateDifference && m_nAttackedPartyLeaderState != -1)
                {
                    m_nAttackedPartyLeaderState -= m_nAIUpdateDifference;
                }
                else
                {
                    unsigned long nExperience = pArea->m_nStealthXPCurrent;
                    if (nExperience < pArea->m_nStealthXPLoss)
                        nExperience = 0;
                    else
                        nExperience -= pArea->m_nStealthXPLoss;
                    pArea->SetCurrentStealthXP(nExperience);
                    m_nAttackedPartyLeaderState = 0;
                }
            }
        }
        else
        {
            m_nAttackedPartyLeaderState = 0;
        }
    }
}
// PC 0x00520250 GOG 0x005202B0 Xbox 0x00194E00
void CSWSCreature::HandleFPRegeneration()
{
    CSWSArea* pArea = GetArea();
    if (pArea != NULL)
    {
        int nMaxForcePoints = GetMaxForcePoints();
        if (nMaxForcePoints > 0)
        {
            int nMaxForce = GetStats()->m_nTemporaryForcePoints + nMaxForcePoints;
            int nRoomForceRating = pArea->GetRoomForceRating(m_vPosition);
#ifdef _XBOX
            CTwoDimArrays* pArrays = g_pRules->Get2DArrays();
            EXOXBOXASSERT(pArrays->m_pRegeneration);
            C2DA* pRegeneration = pArrays->m_pRegeneration;
#else
            C2DA* pRegeneration = g_pRules->Get2DArrays()->m_pRegeneration;
#endif
            CExoString sValue("VALUE");
            float fTimePerFP = 0.0f;
            float fFPBase = 0.0f;
            float fWisModBonus = 0.0f;

            pRegeneration->GetFLOATEntry("FPRegenTime", sValue, &fTimePerFP);
            if (!GetCombatState() || m_nItemUseState == COMBAT_STATE_EQUIPMENT)
            {
                pRegeneration->GetFLOATEntry("OutOfCombatFPBase", sValue, &fFPBase);
            }
            else if (m_nCurrentForm == CSWSpell::FORM_SABER_VI_NIMAN && IsWieldingLightsaber())
            {
                pRegeneration->GetFLOATEntry("OutOfCombatFPBase", sValue, &fFPBase);
                fFPBase *= 0.3f;
            }
            else if (m_nCurrentForm == CSWSpell::FORM_FORCE_III_AFFINITY)
            {
                pRegeneration->GetFLOATEntry("OutOfCombatFPBase", sValue, &fFPBase);
                fFPBase *= 0.6f;
            }
            else
            {
                pRegeneration->GetFLOATEntry("InCombatFPBase", sValue, &fFPBase);
            }
            pRegeneration->GetFLOATEntry("WisModBonus", sValue, &fWisModBonus);

#ifdef _XBOX
            unsigned char nAlignmentBand;
            CSWSCreatureStats* pStats = m_pStats;
            if (pStats->GetGoodEvilAlignment() <= 40)
            {
                nAlignmentBand = 3;
            }
            else
            {
                nAlignmentBand = (pStats->GetGoodEvilAlignment() >= 60) + 1;
            }
#else
            unsigned char nAlignmentBand;
            if (m_pStats->GetGoodEvilAlignment() <= 40)
            {
                nAlignmentBand = 3;
            }
            else
            {
                nAlignmentBand = (m_pStats->GetGoodEvilAlignment() >= 60) + 1;
            }
#endif

            fFPBase += GetStats()->m_nWisdomModifier * fWisModBonus;
            if (GetStats()->HasFeat(CSWFeat::FEAT_REGENERATE_FORCE_POINTS))
            {
                fFPBase += 0.25f;
            }

            for (int nEffect = 0; nEffect < m_appliedEffects.num; nEffect++)
            {
                if (m_appliedEffects[nEffect]->m_nType == CSWSEffectListHandler::EFFECT_FPREGENMODIFIER)
                {
                    fFPBase += m_appliedEffects[nEffect]->GetInteger(0) * 0.01f;
                }
            }

            if (m_nCurrentForm == CSWSpell::FORM_FORCE_I_FOCUS)
            {
                fFPBase += 0.5f;
            }

            float fRoomBonus = nRoomForceRating * fFPBase * 0.01f;
            if (nAlignmentBand == 2)
            {
                fFPBase += fRoomBonus;
            }
            else if (nAlignmentBand == 3)
            {
                fFPBase -= fRoomBonus;
            }

            if (0.0001f > fTimePerFP)
            {
                fTimePerFP = 0.0001f;
            }

            float fPerSecond = nMaxForce * (fFPBase / fTimePerFP);
            float fAdjustment = fPerSecond * (m_nAIUpdateDifference * 0.001f);
            if (fAdjustment != 0.0)
            {
                CSWSCreatureStats* pStats = m_pStats;
                int nForce = (short)pStats->AdjustFPAccumulatorBy(fAdjustment) +
                    (short)(pStats->m_nTemporaryForcePoints + pStats->m_nCurrentForcePoints);
                if (nForce < 0)
                {
                    nForce = 0;
                }
                if (nMaxForce < nForce)
                {
                    nForce = nMaxForce;
                }
                GetStats()->m_nCurrentForcePoints = nForce;
            }
        }
    }
}
// PC 0x00520620 GOG 0x00520680 Xbox 0x00195190
BOOL CSWSCreature::EquipItem(unsigned long nSlot, CSWSItem* pItem,
                          BOOL bApplyProperties, BOOL bLoading, BOOL bInstant)
{
    if (m_pInventory->GetItemInInventory(pItem))
    {
        UnequipItem(pItem);
    }
    if (nSlot != INVENTORY_SLOT_RIGHTHAND2 && nSlot != INVENTORY_SLOT_LEFTHAND2 &&
        bApplyProperties)
    {
        pItem->ApplyItemProperties(this, nSlot, bLoading);
    }
    m_pInventory->PutItemInSlot(nSlot, pItem);
    ComputeArmourClass(pItem, TRUE);
    GetStats()->UpdateCombatInformation();
    int nDialogState = g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState;
    if (nDialogState == 0 &&
        !bInstant && !bLoading &&
        (nSlot == INVENTORY_SLOT_RIGHTHAND || nSlot == INVENTORY_SLOT_LEFTHAND))
    {
        SetCombatState(TRUE, COMBAT_STATE_EQUIPMENT, FALSE);
    }
    if (nSlot != INVENTORY_SLOT_LEFTHAND2 && nSlot != INVENTORY_SLOT_RIGHTHAND2)
    {
        int nEquippedWeight = m_nEquippedWeight;
        m_nEquippedWeight = nEquippedWeight + pItem->GetWeight();
        CScriptEvent* pEvent = new CScriptEvent;
        CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_EQUIP_ITEM;
        pEvent->SetObjectID(0, pItem->GetId());
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, GetId(), pModule->GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
    }
    if (m_bInParty)
    {
        if (nSlot == INVENTORY_SLOT_RIGHTHAND || nSlot == INVENTORY_SLOT_LEFTHAND ||
            nSlot == INVENTORY_SLOT_ARMOUR)
        {
            CSWPartyTable* pPartyTable = g_pAppManager->m_pServerExoApp->GetPartyTable();
            if (pPartyTable != NULL)
            {
                BOOL bViolation = FALSE;
                if (nSlot == INVENTORY_SLOT_RIGHTHAND || nSlot == INVENTORY_SLOT_LEFTHAND)
                {
                    if (pPartyTable->m_nForfeitConditions & FORFEIT_NO_WEAPONS)
                    {
                        pPartyTable->m_nForfeitViolation = FORFEIT_NO_WEAPONS;
                        bViolation = TRUE;
                    }
                    else if ((pPartyTable->m_nForfeitConditions & FORFEIT_DXUN_SWORD_ONLY) &&
                             !pItem->m_sTag.CompareNoCase("pl_sword"))
                    {
                        pPartyTable->m_nForfeitViolation = FORFEIT_DXUN_SWORD_ONLY;
                        bViolation = TRUE;
                    }
                    else if ((pPartyTable->m_nForfeitConditions & FORFEIT_NO_RANGED) &&
                             pItem->GetBaseItem()->m_nRangedWeapon > 0)
                    {
                        pPartyTable->m_nForfeitViolation = FORFEIT_NO_RANGED;
                        bViolation = TRUE;
                    }
                    else if ((pPartyTable->m_nForfeitConditions & FORFEIT_NO_LIGHTSABER) &&
                             pItem->IsLightsaber())
                    {
                        pPartyTable->m_nForfeitViolation = FORFEIT_NO_LIGHTSABER;
                        bViolation = TRUE;
                    }
                }
                else if (nSlot == INVENTORY_SLOT_ARMOUR)
                {
                    if (pPartyTable->m_nForfeitConditions & FORFEIT_NO_ARMOR)
                    {
                        pPartyTable->m_nForfeitViolation = FORFEIT_NO_ARMOR;
                        bViolation = TRUE;
                    }
                }
                if (bViolation)
                {
                    CSWSArea* pArea = GetArea();
                    if (pArea != NULL)
                    {
                        CScriptEvent* pEvent = new CScriptEvent;
                        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_USER_DEFINED_EVENT;
                        pEvent->SetInteger(0, USER_DEFINED_EVENT_FORFEIT_VIOLATION);
                        OBJECT_ID oidArea = pArea->GetId();
                        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                            0, 0, oidArea, oidArea, CServerAIMaster::EVENT_SIGNAL_EVENT,
                            pEvent);
                    }
                }
            }
        }
    }
    if (nSlot == INVENTORY_SLOT_ARMOUR)
    {
        unsigned char nBodyVariation = pItem->m_nBodyVariation;
        short nAlignment = GetStats()->GetGoodEvilAlignment();
        if (m_sTag.CompareNoCase("handmaiden"))
        {
            if (nBodyVariation == CCAppearanceInfo::HANDMAIDEN_BODY_VARIATION_ROBED)
            {
                if (nAlignment <= CCAppearanceInfo::HANDMAIDEN_ALIGNMENT_DARK)
                {
                    if (GetStats()->m_nAppearance != CCAppearanceInfo::APPEARANCE_HANDMAIDEN_ROBED_DARK)
                    {
                        Disguise(CCAppearanceInfo::APPEARANCE_HANDMAIDEN_ROBED_DARK, NULL, FALSE, TRUE);
                    }
                }
                else if (GetStats()->m_nAppearance != CCAppearanceInfo::APPEARANCE_HANDMAIDEN_ROBED_LIGHT)
                {
                    Disguise(CCAppearanceInfo::APPEARANCE_HANDMAIDEN_ROBED_LIGHT, NULL, FALSE, TRUE);
                }
                return TRUE;
            }
            if (GetStats()->GetAppearanceType() != CCAppearanceInfo::APPEARANCE_HANDMAIDEN_DEFAULT)
            {
                Disguise(CCAppearanceInfo::APPEARANCE_HANDMAIDEN_DEFAULT, NULL, FALSE, TRUE);
            }
        }

        char sModelColumn[] = "ModelA";
        int nVariation = max(1, min(CCAppearanceInfo::BODY_VARIATION_L, nBodyVariation));
        sModelColumn[5] = 'A' + nVariation - 1;

        CExoString sEntry;
        bool bMissing;

        {
            CExoString sColumn(sModelColumn);
            bMissing = !g_pRules->Get2DArrays()->GetAppearance()->GetCExoStringEntry(
                GetStats()->GetAppearanceType(), sColumn, &sEntry);
        }
        if (bMissing)
        {
            sEntry = "";
        }
        if (sEntry[0] == '&')
        {
            sEntry = sEntry.SubString(1);
            int nAppearance = atoi(sEntry.CStr());
            if (nAppearance != 0 && GetStats()->m_nAppearance != nAppearance)
            {
                Disguise(nAppearance, NULL, FALSE, TRUE);
            }
        }
    }
    return TRUE;
}
// PC 0x0051CAA0 GOG 0x0051CB00 Xbox 0x001916B0
BOOL CSWSCreature::UnequipItem(CSWSItem* pItem)
{
    unsigned long nSlot = m_pInventory->FindSlot(pItem->GetBaseItemType());
    pItem->RemoveItemProperties(this, m_pInventory->GetSlotFromItem(pItem));
    m_pInventory->RemoveItem(pItem);
    ComputeArmourClass(pItem, TRUE);
    int nEquippedWeight = m_nEquippedWeight;
    m_bUpdateCombatInformation = TRUE;
    m_nEquippedWeight = nEquippedWeight - pItem->GetWeight();
    if (pItem->GetBaseItem() != NULL &&
        pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_STEALTH_DEVICE &&
        m_nStealthMode == TRUE)
    {
        ToggleMode(MODE_STEALTH);
    }
    if (nSlot == INVENTORY_SLOT_ARMOUR)
    {
        char sModelColumn[] = "ModelA";
        CExoString sEntry;
        bool bMissing;

        {
            CExoString sColumn(sModelColumn);
            bMissing = !g_pRules->Get2DArrays()->GetAppearance()->GetCExoStringEntry(
                GetStats()->GetAppearanceType(), sColumn, &sEntry);
        }
        if (bMissing)
        {
            sEntry = "";
        }
        if (sEntry[0] == '&')
        {
            sEntry = sEntry.SubString(1);
            int nAppearance = atoi(sEntry.CStr());
            if (nAppearance != 0 && GetStats()->m_nAppearance != nAppearance)
            {
                Disguise(nAppearance, NULL, FALSE, TRUE);
            }
        }
    }
    return TRUE;
}
// PC 0x0051CC90 GOG 0x0051CCF0 Xbox 0x00191860
BOOL CSWSCreature::ClearAction(CSWSObjectActionNode* pNode, BOOL bRemove)
{
    if (!pNode->m_bInterruptable)
        return FALSE;
    CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();

    CServerExoAppInternal* pInternal = g_pAppManager->GetServerExoApp()->m_pcExoAppInternal;
    CSWSPlayer* pPlayer = pInternal->GetClientObjectByObjectId(m_nId);
    if (pPlayer != NULL && pMessage != NULL)
    {
        if (pNode->m_nActionId == ACTION_EQUIP_ITEM)
        {
            OBJECT_ID oidItem;
            memcpy(&oidItem, &pNode->m_pParameter[0], sizeof(oidItem));
            unsigned long nSlot;
            memcpy(&nSlot, &pNode->m_pParameter[1], sizeof(nSlot));
            pMessage->SendServerToPlayerInventory_EquipCancel(pPlayer->m_nPlayerId,
                oidItem, nSlot);
        }
        else if (pNode->m_nActionId == ACTION_PICK_UP_ITEM)
        {
            OBJECT_ID oidItem;
            memcpy(&oidItem, &pNode->m_pParameter[0], sizeof(oidItem));
            pMessage->SendServerToPlayerInventory_PickupCancel(pPlayer->m_nPlayerId,
                oidItem);
        }
        else if (pNode->m_nActionId == ACTION_DROP_ITEM)
        {
            OBJECT_ID oidItem;
            memcpy(&oidItem, &pNode->m_pParameter[0], sizeof(oidItem));
            pMessage->SendServerToPlayerInventory_DropCancel(pPlayer->m_nPlayerId, oidItem);
        }
        else if (pNode->m_nActionId == ACTION_UNEQUIP_ITEM)
        {
            OBJECT_ID oidItem;
            memcpy(&oidItem, &pNode->m_pParameter[0], sizeof(oidItem));
            pMessage->SendServerToPlayerInventory_UnequipCancel(pPlayer->m_nPlayerId,
                oidItem);
        }
    }
    if (pNode->m_nActionId == ACTION_REST)
    {
        CancelRest(REST_CANCEL_ACTION);
    }
    else if (pNode->m_nActionId == ACTION_PHYSICAL_ATTACKS)
    {
        m_oidAttackTarget = OBJECT_INVALID;
        m_oidAttemptedAttackTarget = OBJECT_INVALID;
        SetAnimation(ANIMATION_IDLE);
        ProcessPendingCombatActions();
    }
    else if (pNode->m_nActionId == ACTION_MOVE_TO_POINT)
    {
        m_pcPathfindInformation->m_oidMovingTo = OBJECT_INVALID;
        m_pcPathfindInformation->m_oidUseTarget = OBJECT_INVALID;
        m_nAnimationState = ANIMATION_STATE_WALK;
    }
    else if (pNode->m_nActionId == ACTION_CAST_SPELL)
    {
        m_oidAttemptedSpellTarget = OBJECT_INVALID;
        m_oidSpellTarget = OBJECT_INVALID;
        m_pcCombatRound->RemoveSpellAction();
        m_bLastSpellUnReadied = FALSE;
        SetAnimation(ANIMATION_IDLE);
        ProcessPendingCombatActions();
    }
    else if (pNode->m_nActionId == ACTION_ITEM_CAST_SPELL)
    {
        m_oidAttemptedSpellTarget = OBJECT_INVALID;
        m_oidSpellTarget = OBJECT_INVALID;
        m_pcCombatRound->RemoveSpellAction();
        SetAnimation(ANIMATION_IDLE);
        m_bItemCastSpellBroadcastAOO = FALSE;
        ProcessPendingCombatActions();
    }
    else if (pNode->m_nActionId == ACTION_COUNTER_SPELL)
    {
        SetCombatMode(SWSOBJECT_COMBAT_MODE_NONE, TRUE);
    }
    else if (pNode->m_nActionId == ACTION_DROP_ITEM)
    {
        SetAnimation(ANIMATION_IDLE);
        m_bDropAnimationPlayed = FALSE;
    }
    else if (pNode->m_nActionId == ACTION_PICK_UP_ITEM)
    {
        SetAnimation(ANIMATION_IDLE);
        m_bPickUpItemAnimationPlayed = FALSE;
    }
    else if (pNode->m_nActionId == ACTION_SET_MINE ||
             pNode->m_nActionId == ACTION_DISARM_MINE ||
             pNode->m_nActionId == ACTION_RECOVER_MINE ||
             pNode->m_nActionId == ACTION_EXAMINE_MINE ||
             pNode->m_nActionId == ACTION_FLAG_MINE)
    {
        SetAnimation(ANIMATION_IDLE);
        StopGuiTimingBar();
        m_bMineActionStarted = FALSE;
        m_bFacingAndAnimationDone = FALSE;
    }
    else if (pNode->m_nActionId == ACTION_PICK_POCKET)
    {
        SetAnimation(ANIMATION_IDLE);
        m_bPickPocketAnimationPlayed = FALSE;
        m_bPickPocketTransferStarted = FALSE;
    }
    else if (pNode->m_nActionId == ACTION_HEAL)
    {
        SetAnimation(ANIMATION_IDLE);
        m_bHealAnimationPlayed = FALSE;
    }
    else if (pNode->m_nActionId == ACTION_UNLOCK_OBJECT)
    {
        SetAnimation(ANIMATION_IDLE);
        m_bUnlockObjectAnimationPlayed = FALSE;
        StopGuiTimingBar();
    }
    else if (pNode->m_nActionId == ACTION_DOOR_SABER)
    {
        SetAnimation(ANIMATION_IDLE);
        m_bDoorSaberAnimationPlayed = FALSE;
        StopGuiTimingBar();
    }
    else if (pNode->m_nActionId == ACTION_SWITCH_WEAPONS)
    {
        SetAnimation(ANIMATION_IDLE);
    }
    else if (pNode->m_nActionId == ACTION_STANCE_TOTAL_DEFENSE)
    {
        m_nCurrentStance = 0xFF;
        SetAnimation(ANIMATION_COMBAT_READY);
        ProcessPendingCombatActions();
    }
    else if (pNode->m_nActionId == ACTION_STANCE_MEDITATIVE)
    {
        m_nCurrentStance = 0xFF;
        RecomputeAmbientAnimationState();
        SetAnimation(ANIMATION_IDLE);
    }
    else if (pNode->m_nActionId == ACTION_LOCK_OBJECT)
    {
        SetAnimation(ANIMATION_IDLE);
        m_bLockAnimationPlayed = FALSE;
        StopGuiTimingBar();
    }
    else if (pNode->m_nActionId == ACTION_OPEN_DOOR)
    {
        SetAnimation(ANIMATION_IDLE);
        m_bOpenDoorAnimationPlayed = FALSE;
    }
    else if (pNode->m_nActionId == ACTION_FOLLOW_LEADER)
    {
        if (m_bInParty)
        {
            OBJECT_ID oidClient = g_pAppManager->GetClientExoApp()->ServerToClientObjectId(GetId()); int nIndex = g_pAppManager->GetClientExoApp()->GetSWParty()->GetIndex(oidClient);
            if (nIndex >= 0 && nIndex <= 2) {
#ifdef _XBOX
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetMemberData(nIndex)->Reset();
#else
                CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty(); EXOLOG("CSWSCreature::ClearAction: party %p", &pParty); pParty->m_aPartyMemberData[nIndex].Reset();
#endif
            }
        }
    }
    else if (pNode->m_nActionId == ACTION_FOLLOW_OWNER)
    {
        m_pcPathfindInformation->m_oidMovingTo = OBJECT_INVALID;
        m_pcPathfindInformation->m_oidUseTarget = OBJECT_INVALID;
        m_nAnimationState = ANIMATION_STATE_WALK;
    }
    else if (pNode->m_nActionId == ACTION_DIALOG_OBJECT)
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()->SetGlobalDialogState(0);
    }
    else if (pNode->m_nActionId == ACTION_RESUME_DIALOG)
    {
        m_bDialogPaused = FALSE;
    }
    else if (pNode->m_nActionId == ACTION_USE_OBJECT)
    {
        OBJECT_ID oidPlaceable = (OBJECT_ID)pNode->m_pParameter[0];
        CSWSPlaceable* pPlaceable = g_pAppManager->GetServerExoApp()->GetPlaceableByGameObjectID(oidPlaceable);
        if (pPlaceable != NULL && pPlaceable->m_bInventoryOpening)
        {
            pPlaceable->m_bInventoryOpening = FALSE;
            if (pPlaceable->GetAnimation() == PLACEABLE_ANIMATION_OPEN)
                pPlaceable->SetAnimation(PLACEABLE_ANIMATION_CLOSED);
            pPlaceable->m_fAnimSpeed = 1.0f;
        }
    }
    if (pMessage != NULL && pNode->m_nActionId == ACTION_MOVE_TO_POINT && bRemove)
        SetAnimation(ANIMATION_IDLE);
    if (GetLockOrientationToObject() != CGameObjectArray::INVALIDOBJID)
    {
        GetLockOrientationToObject();
        SetLockOrientationToObject(CGameObjectArray::INVALIDOBJID, FALSE);
    }
    if (bRemove == TRUE)
    {
        m_nStartActionCalendarDay = 0;
        m_nStartActionTimeOfDay = 0;
    }
    return TRUE;
}
// PC 0x0051D160 GOG 0x0051D1C0 Xbox 0x00191D30
void CSWSCreature::UpdateCombatRoundTimer()
{
    if (m_pcCombatRound != NULL)
    {
        if (!g_pAppManager->GetServerExoApp()->GetPauseState(
                CServerExoAppInternal::PAUSE_TYPE_COMBAT_MASK))
        {
            if (m_pcCombatRound->m_bRoundPaused)
            {
                if (!m_pcCombatRound->m_bInfinitePause)
                {
                    CSWSCombatAttackData* pAttack = m_pcCombatRound->GetAttack(
                        m_pcCombatRound->m_nCurrentAttack);
                    int nTimeRemaining = m_pcCombatRound->m_nPauseTimer - m_nAIUpdateDifference;
                    if (nTimeRemaining > 0)
                    {
                        m_pcCombatRound->DecrementPauseTimer(m_nAIUpdateDifference);
                        if (pAttack->m_lstSubAttacks.num > 0)
                        {
                            int nPauseTime = m_pcCombatRound->m_nPauseTimer;
                            if (pAttack->IsSubAttackReady(nPauseTime))
                            {
                                pAttack->ResolveTopSubAttackToAttack();
                                SignalDamage(pAttack->m_bRangedAttack, pAttack->m_oidReactObject);
                                pAttack->RemoveTopSubAttack();
                            }
                        }
                    }
                    else
                    {
                        while (pAttack->m_lstSubAttacks.num > 0)
                        {
                            pAttack->ResolveTopSubAttackToAttack();
                            SignalDamage(pAttack->m_bRangedAttack, pAttack->m_oidReactObject);
                            pAttack->RemoveTopSubAttack();
                        }
                        int nElapsedTime = -nTimeRemaining;
                        ResetCombatAnimations(nElapsedTime);
                        if (m_pcCombatRound->m_bMaster)
                        {
                            OBJECT_ID oidMasterTarget = m_pcCombatRound->m_oidMasterTarget;
                            CSWSCreature* pMaster = g_pAppManager->GetServerExoApp()
                                ->GetCreatureByGameObjectID(oidMasterTarget);
                            if (pMaster != NULL)
                                pMaster->ResetCombatAnimations(nElapsedTime);
                        }
                        OBJECT_ID oidTarget = m_pcCombatRound->m_oidRoundTarget;
                        CGameObject* pTarget = g_pAppManager->GetServerExoApp()
                            ->GetGameObject(oidTarget);
                        if (pTarget != NULL && pTarget->AsSWSObject() != NULL)
                        {
                            CSWSObject* pObject = pTarget->AsSWSObject();
                            if (pObject->GetDead() ||
                                (pObject->AsSWSCreature() != NULL &&
                                 pObject->AsSWSCreature()->GetDeadTemp()))
                                m_pcCombatRound->EndCombatRound(TRUE);
                        }
                    }
                }
                else
                    m_pcCombatRound->DecrementPauseTimer(m_nAIUpdateDifference);
            }
            else
                m_pcCombatRound->IncrementTimer(m_nAIUpdateDifference);
        }
    }
}
// PC 0x00512AD0 GOG 0x00512B30 Xbox 0x00187B40
BOOL CSWSCreature::ResetCombatAnimations(int nElapsedTime)
{
    BOOL bAnimationChanged = FALSE;

    m_pcCombatRound->SetRoundPaused(FALSE);
    m_pcCombatRound->SetPauseTimer(0);
    m_pcCombatRound->IncrementTimer(nElapsedTime);
    m_pcCombatRound->SetCurrentAction(0);
    m_bResolveInitiative = FALSE;

    if (!GetDead() && !GetIsPCDying() && !GetDeadTemp() &&
        AnimationStationary(GetAnimation()) && !IsDebilitated() &&
        !m_pcCombatRound->m_bUseAttackResult)
    {
        SetAnimation(GetPauseReadyAnimation());
        bAnimationChanged = TRUE;
    }
    return bAnimationChanged;
}

inline unsigned char CSWSCreature::GetStealthMode()
{
    return m_nStealthMode;
}
// PC 0x00520B00 GOG 0x00520B60 Xbox 0x00195610
void CSWSCreature::EventHandler(unsigned long nEventId, OBJECT_ID oidCaller,
                              void* pEventData, unsigned long nDay,
                              unsigned long nTime)
{
    if (!m_bCreationScriptFired)
        SpawnInHeartbeatPerception(FALSE);
    if (nEventId == CServerAIMaster::EVENT_APPLY_EFFECT)
    {
        if (pEventData != NULL)
        {
            CGameEffect* pEffect = static_cast<CGameEffect*>(pEventData);
            BOOL bLinked = FALSE;
            if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_LINK)
            {
                bLinked = TRUE;
                m_bPendingEffectRemoval = TRUE;
            }
            ApplyEffect(pEffect, FALSE, bLinked);
            if (bLinked)
                m_bPendingEffectRemoval = FALSE;
        }
        return;
    }
    else if (nEventId == CServerAIMaster::EVENT_REMOVE_EFFECT)
    {
        if (pEventData != NULL)
            RemoveEffectById(*static_cast<unsigned __int64*>(pEventData));
        return;
    }
    else if (nEventId == CServerAIMaster::EVENT_REMOVE_FROM_AREA)
    {
        if (pEventData != NULL)
            RemoveFromArea((int)pEventData);
        return;
    }
    else if (nEventId == CServerAIMaster::EVENT_PLAY_ANIMATION)
    {
        if (pEventData != NULL && !GetDead() && !GetIsPCDying() && !GetDeadTemp())
            SetAnimation((int)pEventData);
        return;
    }
    else if (nEventId == CServerAIMaster::EVENT_TIMED_EVENT)
    {
        if (pEventData != NULL)
            g_pVirtualMachine->RunScriptSituation(pEventData, GetId());
        return;
    }
    else if (nEventId == CServerAIMaster::EVENT_BROADCAST_AOO)
    {
        return;
    }
    else if (nEventId == CServerAIMaster::EVENT_BROADCAST_SAFE_PROJECTILE)
    {
        {
            CSWSCombatAttackData* pAttack = static_cast<CSWSCombatAttackData*>(pEventData);
            if (pAttack == NULL)
                return;
            CSWSCreature* pAttacker = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCaller);
            CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(pAttack->m_oidReactObject);
            if (pAttacker != NULL && pTarget != NULL)
            {
                CSWSItem* pAmmo = static_cast<CSWSItem*>(g_pAppManager->GetServerExoApp()->GetGameObject(pAttack->m_oidAmmoItem));
                if (pAmmo != NULL)
                {
                    CSWBaseItem* pBaseItem = pAmmo->GetBaseItem();
                    BroadcastSafeProjectile(oidCaller, pTarget->GetId(), pAttacker->m_vPosition,
                        pTarget->m_vPosition, pAttack->m_nReactionDelay,
                        pAttack->m_nAttackResult, 2, pBaseItem->m_nAmmunitionType, 0, 0);
                }
            }
            delete pAttack;
        }
        return;
    }
    else if (nEventId == CServerAIMaster::EVENT_FEEDBACK_MESSAGE)
    {
        {
            CSWCCMessageData* pData = static_cast<CSWCCMessageData*>(pEventData);
            if (pData == NULL)
                return;
            CSWSCreature* pCaller = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCaller);
            if (pData->m_nType == CSWCCMessageData::DATA_TYPE_SAVING_THROW)
            {
                BroadcastSavingThrowData(pData);
                if (pCaller != NULL)
                    pCaller->BroadcastSavingThrowData(pData);
                delete pData;
            }
            else if (pData->m_nType == CSWCCMessageData::DATA_TYPE_FEEDBACK)
            {
                if (pCaller != NULL)
                    pCaller->SendFeedbackMessage((unsigned short)pData->GetInteger(0), pData);
            }
            else if (pData->m_nType == CCMESSAGE_TYPE_FEEDBACK_SELF)
                SendFeedbackMessage((unsigned short)pData->GetInteger(0), pData);
            else
            {
                CSWCCMessageData* pCopy = new CSWCCMessageData;
                pData->CopyTo(pCopy);
                SendFeedbackMessage((unsigned short)pData->GetInteger(0), pData);
                if (pCaller != NULL)
                    pCaller->SendFeedbackMessage((unsigned short)pCopy->GetInteger(0), pCopy);
                else
                    delete pCopy;
            }
        }
        return;
    }
    else if (nEventId == CServerAIMaster::EVENT_ON_MELEE_ATTACKED)
    {
        {
            CSWSItem* pWeapon = NULL;
            CSWSCreature* pAttacker = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCaller);
            if (pEventData != NULL)
            {
                CSWSCombatAttackData* pAttack = static_cast<CSWSCombatAttackData*>(pEventData);
                CSWCCMessageData* pData = new CSWCCMessageData;
                pData->SetObjectID(0, oidCaller);
                pData->SetObjectID(1, GetId());
                if (g_bEnableCombatDebugging)
                    pData->SetString(0, pAttack->m_sAttackDebugText);
                delete pData;
                m_nAttackType = pAttack->m_nAttackType;
                m_nAttackMode = pAttack->m_nAttackMode;
                if (pAttack->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_RIGHTHAND ||
                    pAttack->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_EXTRA_RIGHTHAND)
                    pWeapon = pAttacker->GetInventory()->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
                else if (pAttack->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_LEFTHAND)
                    pWeapon = pAttacker->GetInventory()->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
                else if (pAttack->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_UNARMED ||
                         pAttack->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_EXTRA_UNARMED)
                    pWeapon = pAttacker->GetInventory()->GetItemInSlot(INVENTORY_SLOT_HANDS);
                else if (pAttack->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_CREATURE1)
                    pWeapon = pAttacker->GetInventory()->GetItemInSlot(INVENTORY_SLOT_CREATUREWEAPON1);
                else if (pAttack->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_CREATURE2)
                    pWeapon = pAttacker->GetInventory()->GetItemInSlot(INVENTORY_SLOT_CREATUREWEAPON2);
                else if (pAttack->m_nWeaponAttackType == CSWSCombatRound::WEAPON_ATTACK_CREATURE3)
                    pWeapon = pAttacker->GetInventory()->GetItemInSlot(INVENTORY_SLOT_CREATUREWEAPON3);
            }
            m_oidLastAttacker = oidCaller;
            SetLastHostileActor(oidCaller);
            if (pAttacker != NULL)
            {
                pAttacker->BroadcastCombatStateToParty(GetId());
                pAttacker->RemoveCombatInvisibilityEffects();
                if (pWeapon != NULL)
                    pAttacker->m_oidLastWeaponAttackedWith = pWeapon->GetId();
                else
                    pAttacker->m_oidLastWeaponAttackedWith = OBJECT_INVALID;
            }
            BroadcastCombatStateToParty(oidCaller);
            ResolveInitiative();
            if (!GetDead() && !GetDeadTemp())
            {
                g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ATTACKED], GetId(), TRUE);
                RemoveMindTrickEffects();
            }
        }
        return;
    }
    else if (nEventId == CServerAIMaster::EVENT_SPELL_IMPACT ||
             nEventId == CServerAIMaster::EVENT_ITEM_ON_HIT_SPELL_IMPACT)
    {
        {
            CSWSSpellScriptData* pSpell = static_cast<CSWSSpellScriptData*>(pEventData);
            if (pSpell != NULL && pSpell->m_oidCaster == oidCaller)
            {
                m_nLastSpellId = pSpell->m_nSpellId;
                m_oidLastSpellTarget = pSpell->m_oidTarget;
                SetSpellTargetPosition(pSpell->m_vTargetPosition);
                m_oidLastSpellCastItem = pSpell->m_oidItem;
                m_nLastSpellForcePointCost = pSpell->m_nFinalForceCost;
                if (pSpell->m_oidTarget != OBJECT_INVALID)
                {
                    CGameObject* pObject;
                    if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(pSpell->m_oidTarget, &pObject) == CGameObjectArray::SUCCESS &&
                        pObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
                    {
                        CSWSArea* pArea = static_cast<CSWSObject*>(pObject)->GetArea();
                        if (GetArea() == pArea)
                            SetSpellTargetPosition(static_cast<CSWSObject*>(pObject)->m_vPosition);
                    }
                }
                SetEffectSpellId(pSpell->m_nSpellId);
                m_nSavingThrowSpellId = pSpell->m_nSpellId;
                if (nEventId == CServerAIMaster::EVENT_ITEM_ON_HIT_SPELL_IMPACT)
                {
                    m_bLastItemCastSpell = TRUE;
                    m_nLastItemCastSpellLevel = pSpell->m_nCasterLevel;
                    CalculateLastSpellProjectileTime();
                }
                g_pVirtualMachine->RunScript(&pSpell->m_sScript, GetId(), TRUE);
                SetEffectSpellId(-1);
                m_nSavingThrowSpellId = -1;
                m_bLastItemCastSpell = FALSE;
                m_nLastItemCastSpellLevel = -1;
            }

            operator delete(pEventData);
        }
        return;
    }
    else if (nEventId == CServerAIMaster::EVENT_DESTROY_OBJECT)
    {
        {
            if (GetPlayerCharacter() == TRUE)
                EXOLOG("Creature: %x Tag: %s Received Destroy Event but cannot be destroyed, 'cuz it's a PC!",
                       GetId(), m_sTag.CStr());
            if (!m_bDestroyable)
                EXOLOG("Creature: %x Tag: %s Received Destroy Event but cannot be destroyed, 'cuz it's not destroyable!",
                       GetId(), m_sTag.CStr());

            if (m_bInParty)
                EXOLOG("Creature: %x Tag: %s Received Destroy Event but cannot be destroyed, 'cuz it's in the party!",
                       GetId(), m_sTag.CStr());
            if (GetPlayerCharacter() || !m_bDestroyable || m_bInParty)
                return;
            if (GetDead())
            {
                OBJECT_ID oidCreature = g_pAppManager->GetClientExoApp()->ServerToClientObjectId(GetId());
                CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                OBJECT_ID oidBodyBag = SpawnBodyBag();
                OBJECT_ID oidClientBodyBag = pClient->ServerToClientObjectId(oidBodyBag);
                CSWCCreature* pClientCreature = g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(oidCreature);
                if (pClientCreature != NULL)
                    pClientCreature->m_oidParentCorpse = oidClientBodyBag;
            }
            if (pEventData == NULL)
            {
                int nFadeDelay;
                BOOL bFadeDelay = g_pRules->Get2DArrays()->GetAppearance()->GetINTEntry(m_cAppearanceInfo.m_nAppearance,
                    "FadeDelayOnDeath", &nFadeDelay);
                if (bFadeDelay)
                {
                    SetFadeOutTime(nFadeDelay);
                    SetKeepCorpse(FALSE);
                }
                else
                    SetKeepCorpse(TRUE);
            }
            RemoveFromArea();
            if (GetArea() != NULL)
            {
                CExoArrayList<OBJECT_ID>* pTraps = &GetArea()->m_pTrapList;
                for (int i = 0; i < pTraps->num; i++)
                {
                    CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject((*pTraps)[i]);
                    if (pObject != NULL)
                    {
                        if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
                        {
                            if (pObject->AsSWSTrigger()->GetCreatureList()->Contains(GetId()))
                                pObject->AsSWSTrigger()->GetCreatureList()->Remove(GetId());
                        }
                        else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                        {
                            if (pObject->AsSWSDoor()->GetCreatureList()->Contains(GetId()))
                                pObject->AsSWSDoor()->GetCreatureList()->Remove(GetId());
                        }
                        else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                        {
                            if (pObject->AsSWSPlaceable()->GetCreatureList()->Contains(GetId()))
                                pObject->AsSWSPlaceable()->GetCreatureList()->Remove(GetId());
                        }
                    }
                }
            }
            if (!m_bAlreadyRemovedFromEncounter)
            {
                CSWSEncounter* pEncounter = g_pAppManager->GetServerExoApp()->GetEncounterByGameObjectID(m_oidEncounter);
                if (pEncounter != NULL)
                {
                    pEncounter->RemoveFromActiveCreatureCount(m_pStats->GetChallengeRating(), FALSE);
                    m_bAlreadyRemovedFromEncounter = TRUE;
                }
            }
            delete this;
        }
        return;
    }
    else if (nEventId == CServerAIMaster::EVENT_FORCED_ACTION)
    {
        {
            CSWSForcedAction* pAction = static_cast<CSWSForcedAction*>(pEventData);
            unsigned short nGroupId = pAction->m_nGroupId;
            if (CancelAction(0, nGroupId) == TRUE && pAction->m_nActionId == ACTION_MOVE_TO_POINT)
                ForceMoveToPoint(pAction);
            delete pAction;
        }
        return;
    }
    else if (nEventId == CServerAIMaster::EVENT_SIGNAL_EVENT)
    {
        {
            CScriptEvent* pEvent = static_cast<CScriptEvent*>(pEventData);
            switch (pEvent->m_nType)
            {
            case CSWSSCRIPTEVENT_EVENTTYPE_ON_PERCEPTION:
                m_oidLastPerception = pEvent->GetObjectID(0);
                if (pEvent->GetInteger(0) == CScriptEvent::PERCEPTION_EVENT_LOST_HEARING)
                {
                    m_bLastPerceptionInaudible = TRUE;
                    m_bLastPerceptionSeen = FALSE;
                    m_bLastPerceptionHeard = FALSE;
                    m_bLastPerceptionVanished = FALSE;
                }
                else if (pEvent->GetInteger(0) == CScriptEvent::PERCEPTION_EVENT_GAINED_HEARING)
                {
                    m_bLastPerceptionHeard = TRUE;
                    m_bLastPerceptionInaudible = FALSE;
                    m_bLastPerceptionSeen = FALSE;
                    m_bLastPerceptionVanished = FALSE;
                }
                else if (pEvent->GetInteger(0) == CScriptEvent::PERCEPTION_EVENT_LOST_SIGHT)
                {
                    m_bLastPerceptionHeard = FALSE;
                    m_bLastPerceptionInaudible = FALSE;
                    m_bLastPerceptionSeen = FALSE;
                    m_bLastPerceptionVanished = TRUE;
                }
                else if (pEvent->GetInteger(0) == CScriptEvent::PERCEPTION_EVENT_GAINED_SIGHT)
                {
                    m_bLastPerceptionInaudible = FALSE;
                    m_bLastPerceptionSeen = TRUE;
                    m_bLastPerceptionHeard = FALSE;
                    m_bLastPerceptionVanished = FALSE;
                }
                if (m_bInParty)
                {
                    OBJECT_ID oidClient = g_pAppManager->GetClientExoApp()->ServerToClientObjectId(GetId());
                    if (g_pAppManager->GetClientExoApp()->GetSWParty()->IsPartyMember(oidClient))
                        g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ON_NOTICE], GetId(), TRUE);
                }
                else
                    g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ON_NOTICE], GetId(), TRUE);
                break;
            case CSWSSCRIPTEVENT_EVENTTYPE_ON_PATH_BLOCKED:
                if (g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId()) == NULL)
                {
                    m_oidBlockingDoor = oidCaller;
                    g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ON_BLOCKED], GetId(), TRUE);
                }
                break;
            case CSWSSCRIPTEVENT_EVENTTYPE_ON_DIALOGUE:
                m_oidLastSpeaker = oidCaller;
                m_nMatchedPos = pEvent->GetInteger(1);
                m_sLastListenText = pEvent->GetString(0);
                g_pAppManager->GetServerExoApp()->SetLastConversation(pEvent->GetString(0));
                m_bPrivateConversation = pEvent->GetInteger(2);
                g_pAppManager->GetServerExoApp()->SetActionConversation(TRUE);
                g_pAppManager->GetServerExoApp()->SetIgnoreConversationStartRange(pEvent->GetInteger(3));
                ClearMatchedExpressionStrings();
                for (int i = 1; i < pEvent->GetInteger(0); i++)
                    AddMatchedExpressionString(pEvent->GetString(i));
                if (m_sScripts[SCRIPT_DIALOGUE].IsEmpty() || m_sScripts[SCRIPT_DIALOGUE] == "default")
                    m_sScripts[SCRIPT_DIALOGUE] = "k_hen_dialogue01";
                m_sScripts[SCRIPT_DIALOGUE].CStr();
                g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_DIALOGUE], GetId(), TRUE);
                break;
            case CSWSSCRIPTEVENT_EVENTTYPE_ON_USER_DEFINED_EVENT:
                m_nCustomScriptEventId = pEvent->GetInteger(0);
                g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_USER_DEFINED], GetId(), TRUE);
                break;
            case CSWSSCRIPTEVENT_EVENTTYPE_ON_SPELLCASTAT:
                {
                    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                    OBJECT_ID oidSource = pEvent->GetObjectID(0);
                    CGameObject* pSource = pServer->GetGameObject(oidSource);
                    if (pSource != NULL && pSource->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
                        m_oidLastSpellCaster = pEvent->GetObjectID(0);
                    else if (pSource != NULL && pSource->m_nObjectType == CGameObject::OBJECT_TYPE_AREAOFEFFECTOBJECT)
                    {
                        CSWSAreaOfEffectObject* pAreaEffect = pSource->AsSWSAreaOfEffectObject();
                        CSWSCreature* pCreator = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(pAreaEffect->GetCreator());
                        if (pCreator != NULL)
                            m_oidLastSpellCaster = pCreator->GetId();
                        else
                            m_oidLastSpellCaster = OBJECT_INVALID;
                    }
                    else
                        m_oidLastSpellCaster = OBJECT_INVALID;
                    m_nLastSpellCastAtMeId = pEvent->GetInteger(0);
                    m_bLastSpellCastAtMeHarmful = pEvent->GetInteger(1);
                    if (m_bLastSpellCastAtMeHarmful == TRUE)
                        SetLastHostileActor(m_oidLastSpellCaster);
                    if (!GetDead() && !GetDeadTemp())
                        g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_SPELL_AT], GetId(), TRUE);
                    OBJECT_ID oidCaster = m_oidLastSpellCaster;
                    CSWSCreature* pCaster = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCaster);
                    if (pCaster != NULL)
                    {
                        if (m_bLastSpellCastAtMeHarmful)
                        {
                            pCaster->BroadcastCombatStateToParty(GetId());
                            pCaster->ResolveInitiative();
                            pCaster->SetExcitedState(EXCITED_ACTION_ATTACK);
                            pCaster->RemoveCombatInvisibilityEffects();
                            BroadcastCombatStateToParty(pCaster->GetId());
                            ResolveInitiative();
                            SetExcitedState(EXCITED_ACTION_COMBAT);
                            oidCaster = m_oidLastSpellCaster;
                            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AdjustTargetAndWitnessReputations(GetId(), oidCaster, REPUTATION_ACTION_SPELL_HARMFUL);
                        }
                        else
                        {
                            oidCaster = m_oidLastSpellCaster;
                            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AdjustTargetAndWitnessReputations(GetId(), oidCaster, REPUTATION_ACTION_SPELL_FRIENDLY);
                        }
                    }
                }
                break;
            case CSWSSCRIPTEVENT_EVENTTYPE_ON_INVENTORY_DISTURBED:
                m_oidLastDisturbed = oidCaller;
                SetLastHostileActor(oidCaller);
                m_nInventoryDisturbType = pEvent->GetInteger(0);
                m_oidInventoryDisturbItem = pEvent->GetObjectID(0);
                g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_DISTURBED], GetId(), TRUE);
                break;
            }
            delete pEvent;
        }
        return;
    }
    else if (nEventId == CServerAIMaster::EVENT_CONTROLLER_RUMBLE)
    {
        g_pAppManager->GetClientExoApp()->PlayRumblePattern((int)pEventData);
        return;
    }
}
// PC 0x00525B40 GOG 0x00525BA0 Xbox 0x00181150
void CSWSCreature::HandleAlignmentInfluence()
{
    if (m_sTag.CompareNoCase("kreia"))
    {
        GetStats()->SetGoodEvilAlignment((char)GetStats()->m_nBaseCNPCAlignment);
        return;
    }

    C2DA* pInfluence = g_pRules->Get2DArrays()->m_pInfluence;
    if (pInfluence == NULL)
    {
        return;
    }

    CExoString sTag;
    int nRow = -1;
    for (int i = 0; i < pInfluence->m_nNumRows; i++)
    {
        pInfluence->GetCExoStringEntry(i, "Tag", &sTag);
        if (stricmp(sTag.CStr(), m_sTag.CStr()) == 0)
        {
            nRow = i;
            break;
        }
    }
    if (nRow == -1)
    {
        return;
    }

    char nPCAlignment = 0;
    char nInfluence = 0;
    char nCharismaBonus = 0;
    float fMultiplier = 1.0f;
    g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->GetValueNumber(
        "G_PC_Align_Val", nPCAlignment);
    short nBaseAlignment = GetStats()->m_nBaseCNPCAlignment;

    for (int nCharacter = 0; nCharacter < 3; nCharacter++)
    {
        CSWCCreature* pCharacter =
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(nCharacter);
        if (pCharacter == NULL)
        {
            continue;
        }
        CSWSCreature* pPC = pCharacter->GetServerCreature();
        if (pPC == NULL || !pPC->m_bPlayerCreated)
        {
            continue;
        }

        nCharismaBonus = pPC->GetStats()->m_nCharismaModifier * 3;
        char nLevelBonus = 0;
        if (pPC->GetStats()->HasFeat(CSWFeat::FEAT_DARK_SIDE_CORRUPTION))
        {
            CSWSCreatureStats* pStats = pPC->m_pStats;
            if (pStats->GetGoodEvilAlignment() <= 40)
            {
                for (unsigned char nClass = 0; nClass < 2; nClass++)
                {
                    if (pStats->GetClass(nClass) == CLASS_TYPE_SITHLORD)
                    {
                        int nLevel = pStats->GetClassLevel(nClass, FALSE);
                        if (nLevel >= 19)
                            nLevelBonus = 5;
                        else if (nLevel >= 15)
                            nLevelBonus = 4;
                        else if (nLevel >= 11)
                            nLevelBonus = 3;
                        else if (nLevel >= 7)
                            nLevelBonus = 2;
                        else if (nLevel >= 1)
                            nLevelBonus = 1;
                        break;
                    }
                }
            }
        }
        else if (pPC->GetStats()->HasFeat(CSWFeat::FEAT_LIGHT_SIDE_ENLIGHTENMENT))
        {
            CSWSCreatureStats* pStats = pPC->m_pStats;
            if (pStats->GetGoodEvilAlignment() >= 60)
            {
                for (unsigned char nClass = 0; nClass < 2; nClass++)
                {
                    if (pStats->GetClass(nClass) == CLASS_TYPE_JEDIMASTER)
                    {
                        int nLevel = pStats->GetClassLevel(nClass, FALSE);
                        if (nLevel >= 19)
                            nLevelBonus = 5;
                        else if (nLevel >= 15)
                            nLevelBonus = 4;
                        else if (nLevel >= 11)
                            nLevelBonus = 3;
                        else if (nLevel >= 7)
                            nLevelBonus = 2;
                        else if (nLevel >= 1)
                            nLevelBonus = 1;
                        break;
                    }
                }
            }
        }
        static const float fMultiplierPerBonus = 0.2f;
        fMultiplier = nLevelBonus * fMultiplierPerBonus + 1.0f;
        break;
    }

    CSWPartyTable* pPartyTable = g_pAppManager->GetServerExoApp()->GetPartyTable();
    int nNPC = pPartyTable->GetNPCID(GetId());
    if (nNPC == NPC_PLAYER)
    {
        if (m_sTag.CompareNoCase("atton"))
            nNPC = NPC_ATTON;
        else if (m_sTag.CompareNoCase("baodur"))
            nNPC = NPC_BAO_DUR;
        else if (m_sTag.CompareNoCase("mand"))
            nNPC = NPC_CANDEROUS;
        else if (m_sTag.CompareNoCase("g0t0"))
            nNPC = NPC_G0T0;
        else if (m_sTag.CompareNoCase("handmaiden"))
            nNPC = NPC_HANDMAIDEN;
        else if (m_sTag.CompareNoCase("hk47"))
            nNPC = NPC_HK_47;
        else if (m_sTag.CompareNoCase("kreia"))
            nNPC = NPC_KREIA;
        else if (m_sTag.CompareNoCase("mira"))
            nNPC = NPC_MIRA;
        else if (m_sTag.CompareNoCase("t3m4"))
            nNPC = NPC_T3_M4;
        else if (m_sTag.CompareNoCase("visasmarr"))
            nNPC = NPC_VISAS;
        else if (m_sTag.CompareNoCase("hanharr"))
            nNPC = NPC_HANHARR;
        else if (m_sTag.CompareNoCase("disciple"))
            nNPC = NPC_DISCIPLE;
        else
            return;
    }

    nInfluence = pPartyTable->GetInfluence(nNPC);
    if (nInfluence == -1)
    {
        int nBaseInfluence;
        pInfluence->GetINTEntry(nRow, "BaseInfluence", &nBaseInfluence);
        nInfluence = nBaseInfluence;
        pPartyTable->SetInfluence(nNPC, nInfluence);
    }

    int nTotalInfluence = nCharismaBonus + nInfluence;
    if (nTotalInfluence > 100)
    {
        nTotalInfluence = 100;
    }
    else if (nTotalInfluence < 0)
    {
        nTotalInfluence = 0;
    }

    float fAlignment = ((nTotalInfluence - 50) * fMultiplier * 0.02f) *
                       ((nPCAlignment - 50) * 0.02f);
    if (fAlignment <= 0.0f)
    {
        fAlignment = (fAlignment + 1.0f) * (char)nBaseAlignment;
    }
    else
    {
        fAlignment = fAlignment * (100 - (char)nBaseAlignment) + (char)nBaseAlignment;
    }

    char nNewAlignment;
    if (fAlignment > 100.0f)
    {
        nNewAlignment = 100;
    }
    else if (fAlignment < 0.0f)
    {
        nNewAlignment = 0;
    }
    else
    {
        nNewAlignment = (char)fAlignment;
    }
    GetStats()->SetGoodEvilAlignment(nNewAlignment);
    UpdatePureGoodEvilPowers();
}
// PC 0x00526130 GOG 0x00526190 Xbox 0x0019A880
float CSWSCreature::MaxCleaveRange(OBJECT_ID oidTarget, BOOL bBaseValue,
                                   BOOL bPassiveRange)
{
    return MaxAttackRange(oidTarget, bBaseValue, bPassiveRange) + 2.0f;
}

// PC 0x00526150 GOG 0x005261B0 Xbox 0x0019A8A0
BOOL CSWSCreature::LoadFromTemplate(const CResRef& cResRef, BOOL bLoadFromTemplate)
{
    CResGFF* pRes = new CResGFF(RESTYPE_UTC, "UTC ", cResRef);
    if (!pRes->m_bLoaded)
    {
        delete pRes;
        CExoString sError;
        sError.Format("Creature template '%s' doesn't exist.\n", cResRef.GetResRefStr());
        pRes = new CResGFF(RESTYPE_UTC, "UTC ", "NW_BADGER");
        if (!pRes->m_bLoaded)
        {
            delete pRes;
            return FALSE;
        }
    }

    CResStruct stCreature;
    pRes->GetTopLevelStruct(&stCreature);
    if (GetStats()->ReadStatsFromGff(pRes, &stCreature, &m_cAppearanceInfo) != 0)
    {
        delete pRes;
        return FALSE;
    }
    ReadScriptsFromGff(pRes, &stCreature);
    ReadItemsFromGff(pRes, &stCreature, FALSE, TRUE, bLoadFromTemplate);
    GetStats()->ReadSpellsFromGff(pRes, &stCreature);
    BOOL bSuccess;
    m_bPMIsDisguised = pRes->ReadFieldBYTE(&stCreature, "PM_IsDisguised", bSuccess);
    if (m_bPMIsDisguised)
        m_nPMAppearance = pRes->ReadFieldWORD(&stCreature, "PM_Appearance", bSuccess);
    int nStealthMode = pRes->ReadFieldBYTE(&stCreature, "StealthMode", bSuccess);
    SetActivity(ACTIVITY_STEALTH, nStealthMode, 0);
    LoadObjectState(pRes, &stCreature);

    Vector vPosition;
    Vector vOrientation;
    vPosition.m_fX = pRes->ReadFieldFLOAT(&stCreature, "XPosition", bSuccess);
    vPosition.m_fY = pRes->ReadFieldFLOAT(&stCreature, "YPosition", bSuccess);
    vPosition.m_fZ = pRes->ReadFieldFLOAT(&stCreature, "ZPosition", bSuccess);
    vOrientation.m_fX = pRes->ReadFieldFLOAT(&stCreature, "XOrientation", bSuccess);
    vOrientation.m_fY = pRes->ReadFieldFLOAT(&stCreature, "YOrientation", bSuccess);
    vOrientation.m_fZ = pRes->ReadFieldFLOAT(&stCreature, "ZOrientation", bSuccess);
    m_nJoiningXP = pRes->ReadFieldINT(&stCreature, "JoiningXP", bSuccess);
    SetPosition(vPosition, TRUE, TRUE, FALSE);
    if (vOrientation.m_fX != 0.0f || vOrientation.m_fY != 0.0f || vOrientation.m_fZ != 0.0f)
        SetOrientation(vOrientation);
    PostProcess();
    delete pRes;
    return TRUE;
}
// PC 0x005218E0 GOG 0x00521940 Xbox 0x00196400
float CSWSCreature::MaxAttackRange(OBJECT_ID oidTarget, BOOL bBaseValue,
                                   BOOL bPassiveRange)
{
    float fRange = 0.0f;
    CSWSItem* pItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);

    BOOL bMelee = TRUE;
    if (pItem != NULL)
    {
        BOOL bRanged = pItem->GetBaseItem()->m_nRangedWeapon > 0;
        if (bRanged > 0)
        {
            bMelee = FALSE;
            if (bPassiveRange)
            {
                return 20.0f;
            }

            fRange = pItem->GetBaseItem()->m_fMaxAttackRange;
            if (fRange == 0.0f)
            {
                fRange = 30.0f;
            }
            char nRank = m_pStats->GetSkillRank(CSWRules::SKILL_AWARENESS, NULL);
            if (nRank > 0)
            {
                return nRank + fRange;
            }
        }
    }

    if (bMelee)
    {
        if (bBaseValue)
        {
            Vector vPosition;
            GetUseRange(oidTarget, vPosition, fRange, FALSE);
            return fRange + 0.1f;
        }

        return DesiredAttackRange(oidTarget, bBaseValue) + 0.5f;
    }
    return fRange;
}
// PC 0x0051D330 GOG 0x0051D390 Xbox 0x00191EF0
float CSWSCreature::DesiredAttackRange(OBJECT_ID oidTarget, BOOL bBaseValue)
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    float fRange = 0.0f;
    CGameObject* pObject = pServer->GetGameObject(oidTarget);

    if (pObject != NULL)
    {
        if (pObject->AsSWSCreature() != NULL)
        {
            CSWSCreature* pCreature = pObject->AsSWSCreature();
            if (bBaseValue)
            {
                fRange = 1.4f;
            }
            else
            {
                fRange = 1.6f;
                float fHitRadius = 0.0f;
                g_pRules->m_p2DArrays->m_pAppearance->GetFLOATEntry(
                    m_cAppearanceInfo.m_nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_HITRADIUS,
                    &fHitRadius);
                fRange += fHitRadius;
                g_pRules->m_p2DArrays->m_pAppearance->GetFLOATEntry(
                    pCreature->m_cAppearanceInfo.m_nAppearance,
                    CTwoDimArrays::COL2DA_APPEARANCETABLE_HITRADIUS, &fHitRadius);
                fRange += fHitRadius;
            }
        }
        else
        {
            if (pObject->AsSWSDoor() != NULL)
            {
                Vector vPosition = pObject->AsSWSDoor()->m_vPosition;
                GetUseRange(oidTarget, vPosition, fRange, FALSE);
            }
            else if (pObject->AsSWSPlaceable() != NULL)
            {
                Vector vPosition = pObject->AsSWSPlaceable()->m_vPosition;
                GetUseRange(oidTarget, vPosition, fRange, FALSE);
            }
            else
            {
                fRange = 1.5f;
            }
        }
    }
    return fRange;
}
// PC 0x00512BA0 GOG 0x00512C00 Xbox 0x00187C10
void CSWSCreature::ComputeAIState()
{
    CExoLinkedListNode* pPos;
    CSWSObjectActionNode* pAction;
    OBJECT_ID oidTarget;

    m_nAIStateAction = AI_STATE_ACTION_NONE;
    m_oidAIStateActee = OBJECT_INVALID;
    pPos = m_lQueuedActions.GetHeadPos();
    while (pPos != NULL)
    {
        pAction = m_lQueuedActions.GetAtPos(pPos);
        oidTarget = OBJECT_INVALID;
        if (pAction->m_nActionId == ACTION_PHYSICAL_ATTACKS)
        {
            oidTarget = (OBJECT_ID)pAction->m_pParameter[0];
        }
        ComputeAIStateOnAction(pAction->m_nActionId, oidTarget);
        m_lQueuedActions.GetNext(pPos);
    }
    if (m_nCurrentAction != -1)
    {
        ComputeAIStateOnAction(m_nCurrentAction, m_oidCurrentActionTarget);
    }
}

// Dead code: not in the PC executable
BOOL CSWSCreature::TestAIStateAsMode(int nAIState)
{
    return nAIState < 10;
}
// PC 0x0050C0A0 GOG 0x0050C100 Xbox 0x001816E0
void CSWSCreature::ComputeAIStateOnAction(int nAction, OBJECT_ID oidTarget)
{
    if (nAction == ACTION_EQUIP_ITEM)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_EQUIP_ITEM;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_UNEQUIP_ITEM)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_UNEQUIP_ITEM;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_PICK_UP_ITEM)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_PICK_UP_ITEM;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_DROP_ITEM)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_DROP_ITEM;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_CAST_SPELL || nAction == ACTION_ITEM_CAST_SPELL)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_CAST_SPELL;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_OPEN_DOOR)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_OPEN_DOOR;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_CLOSE_DOOR)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_CLOSE_DOOR;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_DISARM_MINE)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_DISARM_MINE;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_RECOVER_MINE)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_RECOVER_MINE;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_FLAG_MINE)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_FLAG_MINE;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_EXAMINE_MINE)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_EXAMINE_MINE;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_SET_MINE)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_SET_MINE;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_GIVE_ITEM)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_GIVE_ITEM;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_TAKE_ITEM)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_TAKE_ITEM;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_UNLOCK_OBJECT)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_UNLOCK_OBJECT;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_LOCK_OBJECT)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_LOCK_OBJECT;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_USE_OBJECT)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_USE_OBJECT;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_ANIMAL_EMPATHY)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_ANIMAL_EMPATHY;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_REST)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_REST;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_PICK_POCKET)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_PICK_POCKET;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_HEAL)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_HEAL;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_DOOR_SABER)
    {
        if (m_nAIStateAction < 10)
        {
            m_nAIStateAction = AI_STATE_ACTION_DOOR_SABER;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }

    if (nAction == ACTION_PHYSICAL_ATTACKS)
    {
        if (m_nAIStateAction == AI_STATE_ACTION_NONE || m_nAIStateAction == AI_STATE_ACTION_MOVE)
        {
            m_nAIStateAction = AI_STATE_ACTION_ATTACK;
            m_oidAIStateActee = oidTarget;
        }
    }
    if ((nAction == ACTION_MOVE_TO_POINT || nAction == ACTION_DRIVE) && m_nAIStateAction == AI_STATE_ACTION_NONE)
    {
        m_nAIStateAction = AI_STATE_ACTION_MOVE;
        m_oidAIStateActee = OBJECT_INVALID;
    }
    if (nAction == ACTION_COUNTER_SPELL)
    {
        if (m_nAIStateAction == AI_STATE_ACTION_NONE || m_nAIStateAction == AI_STATE_ACTION_MOVE)
        {
            m_nAIStateAction = AI_STATE_ACTION_ATTACK;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_STANCE_TOTAL_DEFENSE)
    {
        if (m_nAIStateAction == AI_STATE_ACTION_NONE || m_nAIStateAction == AI_STATE_ACTION_MOVE)
        {
            m_nAIStateAction = AI_STATE_ACTION_STANCE;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
    else if (nAction == ACTION_STANCE_MEDITATIVE)
    {
        if (m_nAIStateAction == AI_STATE_ACTION_NONE)
        {
            m_nAIStateAction = AI_STATE_ACTION_STANCE;
            m_oidAIStateActee = OBJECT_INVALID;
        }
    }
}
// PC 0x0050C4B0 GOG 0x0050C510 Xbox 0x00181AF0
void CSWSCreature::ReadScriptsFromGff(CResGFF* pRes, CResStruct* pStruct)
{
    CExoString sScript;
    BOOL bSuccess;
    {
        CResRef cDefault(m_sScripts[0]);
        pRes->ReadFieldCResRef(pStruct, "ScriptHeartbeat", bSuccess, cDefault).CopyToString(sScript);
        m_sScripts[0] = sScript;
    }
    {
        CResRef cDefault(m_sScripts[1]);
        pRes->ReadFieldCResRef(pStruct, "ScriptOnNotice", bSuccess, cDefault).CopyToString(sScript);
        m_sScripts[1] = sScript;
    }
    {
        CResRef cDefault(m_sScripts[2]);
        pRes->ReadFieldCResRef(pStruct, "ScriptSpellAt", bSuccess, cDefault).CopyToString(sScript);
        m_sScripts[2] = sScript;
    }
    {
        CResRef cDefault(m_sScripts[3]);
        pRes->ReadFieldCResRef(pStruct, "ScriptAttacked", bSuccess, cDefault).CopyToString(sScript);
        m_sScripts[3] = sScript;
    }
    {
        CResRef cDefault(m_sScripts[4]);
        pRes->ReadFieldCResRef(pStruct, "ScriptDamaged", bSuccess, cDefault).CopyToString(sScript);
        m_sScripts[4] = sScript;
    }
    {
        CResRef cDefault(m_sScripts[5]);
        pRes->ReadFieldCResRef(pStruct, "ScriptDisturbed", bSuccess, cDefault).CopyToString(sScript);
        m_sScripts[5] = sScript;
    }
    {
        CResRef cDefault(m_sScripts[6]);
        pRes->ReadFieldCResRef(pStruct, "ScriptEndRound", bSuccess, cDefault).CopyToString(sScript);
        m_sScripts[6] = sScript;
    }
    {
        CResRef cDefault(m_sScripts[7]);
        pRes->ReadFieldCResRef(pStruct, "ScriptDialogue", bSuccess, cDefault).CopyToString(sScript);
        m_sScripts[7] = sScript;
    }
    {
        CResRef cDefault(m_sScripts[8]);
        pRes->ReadFieldCResRef(pStruct, "ScriptSpawn", bSuccess, cDefault).CopyToString(sScript);
        m_sScripts[8] = sScript;
    }
    {
        CResRef cDefault(m_sScripts[9]);
        pRes->ReadFieldCResRef(pStruct, "ScriptRested", bSuccess, cDefault).CopyToString(sScript);
        m_sScripts[9] = sScript;
    }
    {
        CResRef cDefault(m_sScripts[10]);
        pRes->ReadFieldCResRef(pStruct, "ScriptDeath", bSuccess, cDefault).CopyToString(sScript);
        m_sScripts[10] = sScript;
    }
    {
        CResRef cDefault(m_sScripts[11]);
        pRes->ReadFieldCResRef(pStruct, "ScriptUserDefine", bSuccess, cDefault).CopyToString(sScript);
        m_sScripts[11] = sScript;
    }
    {
        CResRef cDefault(m_sScripts[12]);
        pRes->ReadFieldCResRef(pStruct, "ScriptOnBlocked", bSuccess, cDefault).CopyToString(sScript);
        m_sScripts[12] = sScript;
    }
    {
        CResRef cDefault(m_sScripts[13]);
        pRes->ReadFieldCResRef(pStruct, "ScriptEndDialogue", bSuccess, cDefault).CopyToString(sScript);
        m_sScripts[13] = sScript;
    }
}
// PC 0x00512C30 GOG 0x00512C90 Xbox 0x00187CA0
void CSWSCreature::UpdateEffectPtrs()
{
    int nPreviousType = CSWSEffectListHandler::MAX_EFFECTS;

    for (int nEffect = 0; nEffect < m_appliedEffects.num; nEffect++)
    {
        int nType = m_appliedEffects[nEffect]->m_nType;

        if (nType != nPreviousType)
        {
            if (nType == CSWSEffectListHandler::EFFECT_AC_INCREASE)
            {
                m_pStats->m_nACVersusPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_ATTACK_INCREASE)
            {
                m_pStats->m_nAttackBonusPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_DAMAGE_REDUCTION)
            {
                m_pStats->m_nDamageReductionPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_DAMAGE_RESISTANCE)
            {
                m_pStats->m_nDamageResistancePtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_DAMAGE_INCREASE)
            {
                m_pStats->m_nDamageBonusPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_SET_AI_STATE)
            {
                m_pStats->m_nAIStatePtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_EFFECT_ICON)
            {
                m_pStats->m_nEffectIconPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_INVISIBILITY)
            {
                m_pStats->m_nInvisibilityPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_SANCTUARY)
            {
                m_pStats->m_nSanctuaryPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_ABILITY_INCREASE)
            {
                m_pStats->m_nAbilityPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_FORCE_RESISTANCE_INCREASE)
            {
                m_pStats->m_nForceResistancePtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_SEEINVISIBLE)
            {
                m_pStats->m_nSeeInvisiblePtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_ULTRAVISION)
            {
                m_pStats->m_nUltraVisionPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_MISS_CHANCE)
            {
                m_pStats->m_nMissChancePtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_CONCEALMENT)
            {
                m_pStats->m_nConcealmentPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_BLINDNESS)
            {
                m_pStats->m_nBlindnessPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_SETWALKANIMATION)
            {
                m_pStats->m_nWalkAnimationPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_SPELL_LEVEL_ABSORPTION)
            {
                m_pStats->m_nSpellLevelAbsorptionPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_SPELL_IMMUNITY)
            {
                m_pStats->m_nSpellImmunityPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_DAMAGE_SHIELD)
            {
                m_pStats->m_nDamageShieldPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_SKILL_INCREASE)
            {
                m_pStats->m_nSkillBonusPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_SAVING_THROW_INCREASE)
            {
                m_pStats->m_nSavingThrowBonusPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_HASTE)
            {
                m_pStats->m_nHastePtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_IMMUNITY)
            {
                m_pStats->m_nEffectImmunityPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_LIMIT_MOVEMENT_SPEED)
            {
                m_pStats->m_nLimitMovementSpeedPtr = nEffect;
            }
            else if (nType == CSWSEffectListHandler::EFFECT_MOVEMENT_SPEED_DECREASE)
            {
                m_pStats->m_nMovementSpeedDecreasePtr = nEffect;
            }
        }
        nPreviousType = nType;
    }
}
// PC 0x0051D470 GOG 0x0051D4D0 Xbox 0x001920A0
int CSWSCreature::LoadFollowInfo(CResGFF* pResGFF, CResStruct* pResStruct)
{
    CResStruct cFollowInfo;
    int nResult = pResGFF->GetStructFromStruct(&cFollowInfo, pResStruct,
                                                "FollowInfo");

    if (nResult != 0)
    {
        nResult = (int)m_pFollowInfo;
        if (nResult == NULL)
        {
            m_pFollowInfo = new CSWSCreaturePartyFollowInfo;
            return m_pFollowInfo->Load(pResGFF, &cFollowInfo);
        }
    }

    return nResult;
}

// Dead code: not in the PC executable
void CSWSCreature::SaveFollowInfo(CResGFF* pRes, CResStruct* pStruct)
{
    if (m_pFollowInfo != NULL)
    {
        CResStruct stFollow;
        pRes->AddStructToStruct(&stFollow, pStruct, "FollowInfo", 0);
        m_pFollowInfo->Save(pRes, &stFollow);
    }
}
// PC 0x0051D4D0 GOG 0x0051D530 Xbox 0x00192140
void CSWSCreature::ApplyDeathExperience()
{
    CSWPartyTable* pParty = g_pAppManager->GetServerExoApp()->GetPartyTable();
    if (GetPlayerCharacter() || (pParty != NULL && pParty->GetIsMember(GetId())))
        return;
    if (g_pAppManager->GetServerExoApp()->GetFactionManager()->
            GetNPCFactionReputation(GetFactionId(), 0) > 10)
        return;

    int nPercentXP = 0;
    float fExperience = CalculateDeathExperience();
#ifdef _XBOX
    CTwoDimArrays* pArraysForNPC = g_pRules->Get2DArrays();
    EXOXBOXASSERT(pArraysForNPC->m_pNPC);
    C2DA* pNPCTable = pArraysForNPC->m_pNPC;
#else
    C2DA* pNPCTable = g_pRules->Get2DArrays()->m_pNPC;
#endif
    pNPCTable->GetINTEntry(14, "PercentXP", &nPercentXP);
    if (nPercentXP > 0)
    {
        int nMembers = pParty->m_nNumMembers;
#ifdef _XBOX
        float fBonus = 1.0f + (nPercentXP / 100.0f) * nMembers;
#else
        double fBonus = 1.0f + (nPercentXP / 100.0f) * nMembers;
#endif
        fExperience *= fBonus;
    }
    int nExperience = (int)ceil(fExperience);
    pParty->DistributeExperience(nExperience, FALSE);

    CGameObject* pKiller;
    CSWSCreature* pCreature = NULL;
    OBJECT_ID oidKiller = m_oidLastKiller;
    if (g_pAppManager->GetServerExoApp()->GetObjectArray()->
            GetGameObject(oidKiller, &pKiller) == CGameObjectArray::SUCCESS)
    {
        if (pKiller->AsSWSTrigger() != NULL &&
            pKiller->AsSWSTrigger()->m_oidCreator != OBJECT_INVALID)
        {
            OBJECT_ID oidCreator = pKiller->AsSWSTrigger()->m_oidCreator;
            pKiller = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                oidCreator);
        }
        if (pKiller != NULL)
            pCreature = pKiller->AsSWSCreature();
    }
    if (pCreature == NULL)
    {
        pCreature = g_pAppManager->GetServerExoApp()->GetPlayerCreature();
        if (pCreature != NULL)
        {
            CSWCCMessageData* pMessageData = new CSWCCMessageData;
            pMessageData->SetObjectID(0, GetId());
            pMessageData->SetObjectID(1, pCreature->GetId());
            pMessageData->SetInteger(0, (int)fExperience);
            pCreature->BroadcastDeathDataToParty(pMessageData);
            delete pMessageData;
        }
    }
    else
    {
        CSWCCMessageData* pMessageData = new CSWCCMessageData;
        pMessageData->SetObjectID(0, GetId());
        pMessageData->SetObjectID(1, pCreature->GetId());
        pMessageData->SetInteger(0, (int)fExperience);
        pCreature->BroadcastDeathDataToParty(pMessageData);
        delete pMessageData;
    }
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    pClient->AddFloatyText(pClient->ServerToClientObjectId(GetId()),
                          CClientExoApp::FLOATY_TEXT_XP, nExperience);
}
// PC 0x00512F10 GOG 0x00512F70 Xbox 0x00187F80
void CSWSCreature::LoadJournal(CResGFF* pRes, CResStruct* pStruct)
{
    CSWSJournal* pJournal = GetJournal();
    if (pJournal == NULL || pJournal->m_lstEntries.num != 0)
        return;

    BOOL bSuccess;
    CResList lstEntries;
    if (!pRes->GetList(&lstEntries, pStruct, "JNL_Entries"))
        return;

    g_nJournalSortType = pRes->ReadFieldINT(
        pStruct, "JNL_SortOrder", bSuccess, g_nJournalSortType);

    CResStruct stEntry;
    int nCount;
    CExoString sPlotID;
    nCount = pRes->GetListCount(&lstEntries);
    for (int i = 0; i < nCount; i++)
    {
        pRes->GetListElement(&stEntry, &lstEntries, i);
        {
            CExoString sDefault("");
            sPlotID = pRes->ReadFieldCExoString(&stEntry, "JNL_PlotID",
                                                bSuccess, sDefault);
        }
        unsigned long nState =
            pRes->ReadFieldINT(&stEntry, "JNL_State", bSuccess);
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        pServer->GetPartyTable()->GetPartyJournal()->SetState(sPlotID, nState, TRUE);
        unsigned long nDate =
            pRes->ReadFieldDWORD(&stEntry, "JNL_Date", bSuccess);
        pServer = g_pAppManager->GetServerExoApp();
        pServer->GetPartyTable()->GetPartyJournal()->SetDate(sPlotID, nDate, TRUE);
        unsigned long nTime =
            pRes->ReadFieldDWORD(&stEntry, "JNL_Time", bSuccess);
        pServer = g_pAppManager->GetServerExoApp();
        pServer->GetPartyTable()->GetPartyJournal()->SetTime(sPlotID, nTime, TRUE);
    }
}
// PC 0x00513120 GOG 0x00513180 Xbox 0x00188140
float CSWSCreature::CalculateDeathExperience()
{
    CSWSPlayer* pPlayer =
        (CSWSPlayer*)g_pAppManager->GetServerExoApp()->GetPlayerList()->GetHead();
    OBJECT_ID oidPC = pPlayer->m_oidPCObject;
    CSWSCreature* pCreature =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
            oidPC);
    if (pCreature != NULL)
    {
        unsigned long nExperience = pCreature->GetStats()->m_nExperience;
        int nLevel;
        for (int nIndex = CSWRules::EXPERIENCE_TABLE_LAST_INDEX; nIndex >= 0; nIndex--)
        {
            if (nExperience >= (unsigned long)g_pRules->GetExperienceForLevel((unsigned char)nIndex))
            {
                nLevel = nIndex + 1;
                break;
            }
        }

        int nChallengeRating = (int)GetStats()->m_fChallengeRating;
        int nAutoBalance = m_nMultiplierSet;
        if (!m_bInParty && nAutoBalance != 0)
        {
            int nCRMod;
            {
                CExoString sColumn("CRMod");
                C2DA* pAutoBalance = g_pRules->Get2DArrays()->m_pAutoBalance;
                pAutoBalance->GetINTEntry(nAutoBalance, sColumn, &nCRMod);
            }
            char nPCLevel = m_nPCLevelAtSpawn;
            if ((unsigned char)nPCLevel < 1)
            {
                nPCLevel = 1;
            }
            nChallengeRating = nCRMod + nPCLevel;
            if (nChallengeRating < 0)
            {
                nChallengeRating = 0;
            }
        }
#ifdef _XBOX
        float fExperience = 0.0f;
        int nRow = nLevel - 1 > 30 ? 30 : nLevel - 1;
        int nColumn = nChallengeRating + 1 > 31 ? 31 : nChallengeRating + 1;
#else
        int nRow = nLevel - 1;
        float fExperience = 0.0f;
        if (nRow > 30)
        {
            nRow = 30;
        }
        int nColumn = nChallengeRating + 1;
        if (nColumn > 31)
        {
            nColumn = 31;
        }
#endif
#ifdef _XBOX
        CTwoDimArrays* pArraysForXp = g_pRules->Get2DArrays();
        EXOXBOXASSERT(pArraysForXp->m_pXpBase);
        C2DA* pXpBase = pArraysForXp->m_pXpBase;
#else
        C2DA* pXpBase = g_pRules->Get2DArrays()->m_pXpBase;
#endif
        pXpBase->GetFLOATEntry(
            nRow, nColumn, &fExperience);
        float fPercentXP = 0.0f;
        {
            CExoString sColumn("PercentXP");
#ifdef _XBOX
            CTwoDimArrays* pArraysForNPC = g_pRules->Get2DArrays();
            EXOXBOXASSERT(pArraysForNPC->m_pNPC);
            C2DA* pNPCTable = pArraysForNPC->m_pNPC;
#else
            C2DA* pNPCTable = g_pRules->Get2DArrays()->m_pNPC;
#endif
            pNPCTable->GetFLOATEntry(
                CSWPartyTable::PARTY_XP_ROW, sColumn, &fPercentXP);
        }
        return fExperience * (fPercentXP * 0.01f);
    }
    return 0.0f;
}
// PC 0x005132F0 GOG 0x00513350 Xbox 0x001882E0
float CSWSCreature::GetWalkRate()
{
    float fWalkRate;
    float fFactor;

    BOOL bIncludeFeats = TRUE;
    fWalkRate = m_pStats->m_fWalkRate;
    fFactor = GetMovementRateFactor(bIncludeFeats);
    fWalkRate = fWalkRate * fFactor * 1000.0f;
    if (fWalkRate <= 100.0f)
    {
        return 0.0f;
    }

    OBJECT_ID oidClient = g_pAppManager->GetClientExoApp()->ServerToClientObjectId(GetId());
    CSWCCreature* pCreature = g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(oidClient);
    CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
    if ((m_nActivity & ACTIVITY_STEALTH) != 0 && !m_pStats->HasFeat(CSWFeat::FEAT_STEALTH_RUN) && pCreature != NULL)
    {
        return pCreature->m_pAppearance->m_fDriveAnimWalk * 1000.0f;
    }
    return fWalkRate;
}
// PC 0x005133A0 GOG 0x00513400 Xbox 0x001883F0
float CSWSCreature::GetRunRate()
{
    float fRunRate;
    float fFactor;

    BOOL bIncludeFeats = TRUE;
    fRunRate = m_pStats->m_fRunRate;
    fFactor = GetMovementRateFactor(bIncludeFeats);
    fRunRate = fRunRate * fFactor * 1000.0f;
    return max(1000.0f, fRunRate);
}
// PC 0x0050C900 GOG 0x0050C960 Xbox 0x00181F10
BOOL CSWSCreature::IsWieldingLightsaber()
{
    CSWSItem* pItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    if (pItem != NULL && pItem->IsLightsaber())
    {
        return TRUE;
    }
    return FALSE;
}
// PC 0x0050C930 GOG 0x0050C990 Xbox 0x00181F40
int CSWSCreature::ConvertGrenadeSpellID(int nSpellID)
{
    enum
    {
        ITEM_ABILITY_GRENADE_FRAGMENTATION = 87,
        ITEM_ABILITY_GRENADE_STUN = 88,
        ITEM_ABILITY_GRENADE_THERMAL_DETONATOR = 89,
        ITEM_ABILITY_GRENADE_POISON = 90,
        ITEM_ABILITY_GRENADE_SONIC = 91,
        ITEM_ABILITY_GRENADE_ADHESIVE = 92,
        ITEM_ABILITY_GRENADE_CRYOBAN = 93,
        ITEM_ABILITY_GRENADE_FIRE = 94,
        ITEM_ABILITY_GRENADE_ION = 95,
        ITEM_ABILITY_GRENADE_SONIC_2 = 186,
        ITEM_ABILITY_GRENADE_SONIC_3 = 187,
        ITEM_ABILITY_GRENADE_LAUNCHED_STUN = 247,
        ITEM_ABILITY_GRENADE_LAUNCHED_THERMAL_DETONATOR = 248,
        ITEM_ABILITY_GRENADE_LAUNCHED_POISON = 249,
        ITEM_ABILITY_GRENADE_LAUNCHED_SONIC = 250,
        ITEM_ABILITY_GRENADE_LAUNCHED_ADHESIVE = 251,
        ITEM_ABILITY_GRENADE_LAUNCHED_CRYOBAN = 252,
        ITEM_ABILITY_GRENADE_LAUNCHED_FIRE = 253,
        ITEM_ABILITY_GRENADE_LAUNCHED_ION = 254,
        ITEM_ABILITY_GRENADE_LAUNCHED_SONIC_2 = 255,
        ITEM_ABILITY_GRENADE_LAUNCHED_SONIC_3 = 256
    };
    int nNewSpellID = nSpellID;
    CSWSItem* pItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_NECK);
    if (pItem == NULL ||
        pItem->GetBaseItem()->m_nItemType != CSWBaseItem::ITEM_TYPE_GRENADE_MODIFIER_48)
    {
        pItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTRING);
        if (pItem == NULL ||
            pItem->GetBaseItem()->m_nItemType != CSWBaseItem::ITEM_TYPE_GRENADE_MODIFIER_48)
        {
            return nNewSpellID;
        }
    }

    switch (nNewSpellID)
    {
    case ITEM_ABILITY_GRENADE_FRAGMENTATION:
        nNewSpellID = CSWSpell::ITEM_ABILITY_GRENADE_LAUNCHED_FRAGMENTATION;
        break;
    case ITEM_ABILITY_GRENADE_STUN:
        nNewSpellID = ITEM_ABILITY_GRENADE_LAUNCHED_STUN;
        break;
    case ITEM_ABILITY_GRENADE_THERMAL_DETONATOR:
        nNewSpellID = ITEM_ABILITY_GRENADE_LAUNCHED_THERMAL_DETONATOR;
        break;
    case ITEM_ABILITY_GRENADE_POISON:
        nNewSpellID = ITEM_ABILITY_GRENADE_LAUNCHED_POISON;
        break;
    case ITEM_ABILITY_GRENADE_SONIC:
        nNewSpellID = ITEM_ABILITY_GRENADE_LAUNCHED_SONIC;
        break;
    case ITEM_ABILITY_GRENADE_ADHESIVE:
        nNewSpellID = ITEM_ABILITY_GRENADE_LAUNCHED_ADHESIVE;
        break;
    case ITEM_ABILITY_GRENADE_CRYOBAN:
        nNewSpellID = ITEM_ABILITY_GRENADE_LAUNCHED_CRYOBAN;
        break;
    case ITEM_ABILITY_GRENADE_FIRE:
        nNewSpellID = ITEM_ABILITY_GRENADE_LAUNCHED_FIRE;
        break;
    case ITEM_ABILITY_GRENADE_ION:
        nNewSpellID = ITEM_ABILITY_GRENADE_LAUNCHED_ION;
        break;
    case ITEM_ABILITY_GRENADE_SONIC_2:
        nNewSpellID = ITEM_ABILITY_GRENADE_LAUNCHED_SONIC_2;
        break;
    case ITEM_ABILITY_GRENADE_SONIC_3:
        nNewSpellID = ITEM_ABILITY_GRENADE_LAUNCHED_SONIC_3;
        break;
    }
    return nNewSpellID;
}
float CSWSCreature::GetMovementRateFactor(BOOL bIncludeFeats)  // PC 0x0050CAC0 GOG 0x0050CB20 Xbox 0x001820D0
{
    float fMovementRateFactor;

    fMovementRateFactor = m_fMovementRateFactor;
    if (bIncludeFeats)
    {
        if (m_pStats->HasFeat(CSWFeat::FEAT_MOBILITY))
        {
            fMovementRateFactor += 0.1f;
        }
    }
#ifdef _XBOX
    if (fMovementRateFactor < 0.125f)
    {
        fMovementRateFactor = 0.125f;
    }
    else if (fMovementRateFactor > 1.5f)
    {
        fMovementRateFactor = 1.5f;
    }
#else
    if (fMovementRateFactor < 0.125f)
    {
        return 0.125f;
    }

    if (fMovementRateFactor > 1.5f)
    {
        return 1.5f;
    }
#endif

    return fMovementRateFactor;
}

// PC 0x0050CB40 GOG 0x0050CBA0 Xbox 0x00182140
void CSWSCreature::SetMovementRateFactor(float fMovementRateFactor)
{
    if (fMovementRateFactor < 0.125f)
    {
        fMovementRateFactor = 0.125f;
    }
    else if (fMovementRateFactor > 1.5f)
    {
        fMovementRateFactor = 1.5f;
    }
    m_fMovementRateFactor = fMovementRateFactor;
}

void CSWSCreature::BroadcastDamageDataToParty(CSWCCMessageData* pMessageData,  // PC 0x0050CB90 GOG 0x0050CBF0 Xbox 0x00182170
                                            BOOL bHealing)
{
    OBJECT_ID* pMembers;
    int nMember;
    CSWSPlayer* pPlayer;

    GetFaction()->GetMemberList(&pMembers);
    for (nMember = 0; nMember < GetFaction()->m_lstMembers.num; nMember++)
    {
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        pPlayer = pServer->GetClientObjectByObjectId(pMembers[nMember]);
        if (pPlayer != NULL)
        {
            CSWSObject* pGameObject = pPlayer->GetGameObject();
            if (pGameObject != NULL && m_oidArea == pGameObject->m_oidArea)
            {
                Vector vDifference = pGameObject->m_vPosition - m_vPosition;
                if (vDifference.m_fX * vDifference.m_fX +
                    vDifference.m_fY * vDifference.m_fY +
                    vDifference.m_fZ * vDifference.m_fZ <=
                    DAMAGE_BROADCAST_RANGE_SQUARED)
                {
                    if (!bHealing)
                    {
                        g_pAppManager->m_pServerExoApp->GetSWSMessage()
                            ->SendServerToPlayerCCMessage(pPlayer->GetPlayerId(),
                                CSWSMessage::CC_MESSAGE_DAMAGE, pMessageData, NULL);
                    }
                    else
                    {
                        g_pAppManager->m_pServerExoApp->GetSWSMessage()
                            ->SendServerToPlayerCCMessage(pPlayer->GetPlayerId(),
                                CSWSMessage::CC_MESSAGE_DAMAGE_WITHOUT_ATTACKER, pMessageData, NULL);
                    }
                }
            }
        }
    }
}
// PC 0x0050CC90 GOG 0x0050CCF0 Xbox 0x00182290
void CSWSCreature::BroadcastDeathDataToParty(CSWCCMessageData* pMessageData)
{
    OBJECT_ID* pMembers;
    int nMember;
    CSWSPlayer* pPlayer;
    unsigned long nPlayerId;

    if (GetFaction() != NULL)
    {
        GetFaction()->GetMemberList(&pMembers);
        for (nMember = 0; nMember < GetFaction()->m_lstMembers.num; nMember++)
        {
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            pPlayer = pServer->GetClientObjectByObjectId(pMembers[nMember]);
            if (pPlayer != NULL)
            {
                CSWSObject* pGameObject = pPlayer->GetGameObject();
                if (pGameObject != NULL && m_oidArea == pGameObject->m_oidArea)
                {
                    Vector vDifference = pPlayer->GetGameObject()->m_vPosition - m_vPosition;
                    if (vDifference.m_fX * vDifference.m_fX +
                        vDifference.m_fY * vDifference.m_fY +
                        vDifference.m_fZ * vDifference.m_fZ <=
                        NWSCREATURE_DEATH_BROADCAST_DISTANCE_SQUARED)
                    {
                        nPlayerId = pPlayer->m_nPlayerId;
                        g_pAppManager->GetServerExoApp()->GetSWSMessage()
                            ->SendServerToPlayerCCMessage(nPlayerId,
                                CSWSMessage::CC_MESSAGE_DEATH, pMessageData, NULL);
                    }
                }
            }
        }
    }
}
// PC 0x0050CDA0 GOG 0x0050CE00 Xbox 0x001823B0
void CSWSCreature::BroadcastFloatyData(CSWCCMessageData* pMessageData)
{
    OBJECT_ID* pMembers;
    unsigned long nPlayerId;

    GetFaction()->GetMemberList(&pMembers);
    for (int nMember = 0; nMember < GetFaction()->m_lstMembers.num; nMember++)
    {
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CSWSPlayer* pPlayer = pServer->GetClientObjectByObjectId(pMembers[nMember]);
        if (pPlayer != NULL)
        {
            CSWSObject* pGameObject = pPlayer->GetGameObject();
            if (pGameObject != NULL && m_oidArea == pGameObject->m_oidArea)
            {
                Vector vDifference = pPlayer->GetGameObject()->m_vPosition -
                                     m_vPosition;
                if (vDifference.m_fX * vDifference.m_fX +
                    vDifference.m_fY * vDifference.m_fY +
                    vDifference.m_fZ * vDifference.m_fZ <=
                    FLOATY_DATA_RANGE_SQUARED)
                {
                    nPlayerId = pPlayer->m_nPlayerId;
                    g_pAppManager->GetServerExoApp()->GetSWSMessage()
                        ->SendServerToPlayerCCMessage(nPlayerId,
                            CSWSMessage::CC_MESSAGE_FEEDBACK, pMessageData, NULL);
                }
            }
        }
    }
}
// PC 0x0050CE90 GOG 0x0050CEF0 Xbox 0x001824C0
void CSWSCreature::BroadcastSkillData(CSWCCMessageData* pMessageData)
{
    CSWSPlayer* pPlayer;
    unsigned long nPlayerId;

    pPlayer =
        g_pAppManager->m_pServerExoApp->GetClientObjectByObjectId(m_nId);
    if (pPlayer != NULL)
    {
        nPlayerId = pPlayer->m_nPlayerId;
        g_pAppManager->GetServerExoApp()->GetSWSMessage()
            ->SendServerToPlayerCCMessage(nPlayerId, CSWMessage::CC_MESSAGE_SKILL, pMessageData, NULL);
    }
    if (pMessageData != NULL)
    {
        delete pMessageData;
    }
}

// Dead code: not in the PC executable
void CSWSCreature::BroadcastForcePointUsageData(CSWCCMessageData* pData)
{
    OBJECT_ID* pMembers;

    GetFaction()->GetMemberList(&pMembers);
    for (int nMember = 0; nMember < GetFaction()->GetMemberCount(); nMember++)
    {
        CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()
            ->GetClientObjectByObjectId(pMembers[nMember]);
        if (pPlayer != NULL)
        {
            CSWSObject* pGameObject = pPlayer->GetGameObject();
            if (pGameObject != NULL && m_oidArea == pGameObject->m_oidArea)
            {
                g_pAppManager->GetServerExoApp()->GetSWSMessage()
                    ->SendServerToPlayerCCMessage(pPlayer->m_nPlayerId,
                        CSWSMessage::CC_MESSAGE_FORCE_POINTS_SPENT, pData, NULL);
            }
        }
    }
}
// PC 0x0050CEF0 GOG 0x0050CF50 Xbox 0x00182520
void CSWSCreature::BroadcastSavingThrowData(CSWCCMessageData* pMessageData)
{
    CSWSPlayer* pPlayer;
    CServerExoApp* pServer;
    unsigned long nPlayerId;

    pPlayer =
        g_pAppManager->m_pServerExoApp->GetClientObjectByObjectId(m_nId);
    if (pPlayer != NULL)
    {
        pServer = g_pAppManager->GetServerExoApp();
        nPlayerId = pPlayer->m_nPlayerId;
        pServer->GetSWSMessage()
            ->SendServerToPlayerCCMessage(nPlayerId, CSWMessage::CC_MESSAGE_SAVING_THROW, pMessageData, NULL);
    }
}
// PC 0x0050CF30 GOG 0x0050CF90 Xbox 0x00182560
void CSWSCreature::BroadcastStealthDetectionData(CSWCCMessageData* pMessageData)
{
    OBJECT_ID* pMembers;
    int nMember;
    CSWSPlayer* pPlayer;
    CSWSObject* pGameObject;
    CServerExoApp* pServer;
    unsigned long nPlayerId;

    GetFaction()->GetMemberList(&pMembers);
    for (nMember = 0; nMember < GetFaction()->m_lstMembers.num; nMember++)
    {
        pServer = g_pAppManager->GetServerExoApp();
        pPlayer = pServer->GetClientObjectByObjectId(pMembers[nMember]);
        if (pPlayer != NULL)
        {
            pGameObject = pPlayer->GetGameObject();
            if (pGameObject != NULL && m_oidArea == pGameObject->m_oidArea)
            {
                nPlayerId = pPlayer->m_nPlayerId;
                g_pAppManager->GetServerExoApp()->GetSWSMessage()
                    ->SendServerToPlayerCCMessage(nPlayerId, CSWMessage::CC_MESSAGE_STEALTH_DETECTION, pMessageData,
                                                  NULL);
            }
        }
    }
}
// PC 0x0050CFD0 GOG 0x0050D030 Xbox 0x00182600
void CSWSCreature::BroadcastMineDetectionData(CSWCCMessageData* pMessageData)
{
    OBJECT_ID* pMembers;
    int nMember;
    CSWSPlayer* pPlayer;
    CSWSObject* pGameObject;
    CServerExoApp* pServer;
    unsigned long nPlayerId;

    GetFaction()->GetMemberList(&pMembers);
    for (nMember = 0; nMember < GetFaction()->m_lstMembers.num; nMember++)
    {
        pServer = g_pAppManager->GetServerExoApp();
        pPlayer = pServer->GetClientObjectByObjectId(pMembers[nMember]);
        if (pPlayer != NULL)
        {
            pGameObject = pPlayer->GetGameObject();
            if (pGameObject != NULL && m_oidArea == pGameObject->m_oidArea)
            {
                nPlayerId = pPlayer->m_nPlayerId;
                g_pAppManager->GetServerExoApp()->GetSWSMessage()
                    ->SendServerToPlayerCCMessage(nPlayerId, CSWMessage::CC_MESSAGE_MINE_DETECTION, pMessageData,
                                                  NULL);
            }
        }
    }
}
// PC 0x0050D070 GOG 0x0050D0D0 Xbox 0x001826A0
void CSWSCreature::BroadcastBattleCry()
{
    if (GetArea() != NULL)
    {
        OBJECT_ID oidPlayerCreature = g_pAppManager->GetServerExoApp()
            ->GetPlayerCreatureId();
        CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()
            ->GetClientObjectByObjectId(oidPlayerCreature);
        if (pPlayer != NULL)
        {
            CSWSObject* pGameObject = pPlayer->GetGameObject();
            if (pGameObject != NULL && m_oidArea == pGameObject->m_oidArea)
            {
                Vector vDifference = pGameObject->m_vPosition - m_vPosition;
                if (vDifference.m_fX * vDifference.m_fX +
                    vDifference.m_fY * vDifference.m_fY +
                    vDifference.m_fZ * vDifference.m_fZ <=
                    BATTLE_CRY_RANGE_SQUARED)
                {
                    int nBattleCry = rand() % BATTLE_CRY_COUNT;
                    int nVoiceChat;
                    if (nBattleCry == 0)
                        nVoiceChat = BATTLE_CRY_VOICE_1;
                    else if (nBattleCry == 1)
                        nVoiceChat = BATTLE_CRY_VOICE_2;
                    else if (nBattleCry == 2)
                        nVoiceChat = BATTLE_CRY_VOICE_3;
                    else if (nBattleCry == 3)
                        nVoiceChat = BATTLE_CRY_VOICE_4;
                    else
                        nVoiceChat = BATTLE_CRY_VOICE_5;

                    OBJECT_ID oidCreature = m_nId;
                    g_pAppManager->GetServerExoApp()->GetSWSMessage()
                        ->SendServerToPlayerVoiceChat_Play(pPlayer,
                            oidCreature, nVoiceChat);
                }
            }
        }
    }
}
// PC 0x0050D170 GOG 0x0050D1D0 Xbox 0x001827B0
void CSWSCreature::BroadcastAttackSummaryToParty(CSWCCMessageData* pMessageData)
{
    CSWSFaction* pFaction = GetFaction();
    if (pFaction != NULL)
    {
        OBJECT_ID* pMembers = NULL;
        int nMembers = pFaction->GetMemberList(&pMembers);
        for (int nMember = 0; nMember < nMembers; nMember++)
        {
            CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()
                ->GetClientObjectByObjectId(pMembers[nMember]);
            if (pPlayer != NULL)
            {
                CSWSObject* pGameObject = pPlayer->GetGameObject();
                if (pGameObject != NULL && m_oidArea == pGameObject->m_oidArea)
                {
                    Vector vDifference = pGameObject->m_vPosition - m_vPosition;
                    if (vDifference.m_fX * vDifference.m_fX +
                        vDifference.m_fY * vDifference.m_fY +
                        vDifference.m_fZ * vDifference.m_fZ <=
                        ATTACK_SUMMARY_RANGE_SQUARED)
                    {
                        unsigned long nPlayerId = pPlayer->m_nPlayerId;
                        g_pAppManager->GetServerExoApp()->GetSWSMessage()
                            ->SendServerToPlayerCCMessage(nPlayerId,
                                CSWSMessage::CC_MESSAGE_ATTACK_SUMMARY,
                                pMessageData, NULL);
                    }
                }
            }
        }
    }
}
// PC 0x0050D270 GOG 0x0050D2D0 Xbox 0x001828C0
void CSWSCreature::BroadcastBreakdownMessage(unsigned char nMessageType,
                                            CSWCCMessageData* pMessageData)
{
    CSWSFaction* pFaction = GetFaction();
    if (pFaction != NULL)
    {
        OBJECT_ID* pMembers = NULL;
        int nMemberCount = pFaction->GetMemberList(&pMembers);
        for (int nMember = 0; nMember < nMemberCount; nMember++)
        {
            CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()
                ->GetClientObjectByObjectId(pMembers[nMember]);
            if (pPlayer != NULL)
            {
                CSWSObject* pGameObject = pPlayer->GetGameObject();
                if (pGameObject != NULL && m_oidArea == pGameObject->m_oidArea)
                {
                    Vector vDifference = pGameObject->m_vPosition - m_vPosition;
                    if (vDifference.m_fX * vDifference.m_fX +
                        vDifference.m_fY * vDifference.m_fY +
                        vDifference.m_fZ * vDifference.m_fZ <=
                        BREAKDOWN_BROADCAST_RANGE_SQUARED)
                    {
                        unsigned long nPlayerId = pPlayer->m_nPlayerId;
                        g_pAppManager->GetServerExoApp()->GetSWSMessage()
                            ->SendServerToPlayerCCMessage(nPlayerId,
                                nMessageType, pMessageData, NULL);
                    }
                }
            }
        }
    }
}
// PC 0x0050D370 GOG 0x0050D3D0 Xbox 0x001829D0
void CSWSCreature::BroadcastAttackBreakdown(OBJECT_ID oidTarget,
                                            CSWCCMessageData* pMessageData)
{
    CServerExoApp* pServer;
    CSWSCreature* pCreature;

    BroadcastBreakdownMessage(CSWMessage::CC_MESSAGE_ATTACK_BREAKDOWN, pMessageData);

    pServer = g_pAppManager->GetServerExoApp();
    pCreature = pServer->GetCreatureByGameObjectID(oidTarget);

    if (pCreature != NULL)
    {
        pCreature->BroadcastBreakdownMessage(CSWMessage::CC_MESSAGE_ATTACK_BREAKDOWN, pMessageData);
    }
}
// PC 0x0050D3B0 GOG 0x0050D410 Xbox 0x00182A10
void CSWSCreature::BroadcastThreatBreakdown(OBJECT_ID oidTarget,
                                            CSWCCMessageData* pMessageData)
{
    CServerExoApp* pServer;
    CSWSCreature* pCreature;

    BroadcastBreakdownMessage(CSWMessage::CC_MESSAGE_THREAT_BREAKDOWN, pMessageData);

    pServer = g_pAppManager->GetServerExoApp();
    pCreature = pServer->GetCreatureByGameObjectID(oidTarget);

    if (pCreature != NULL)
    {
        pCreature->BroadcastBreakdownMessage(CSWMessage::CC_MESSAGE_THREAT_BREAKDOWN, pMessageData);
    }
}
// PC 0x0050D3F0 GOG 0x0050D450 Xbox 0x00182A50
void CSWSCreature::BroadcastDefenseBreakdown(OBJECT_ID oidTarget,
                                             CSWCCMessageData* pMessageData)
{
    CServerExoApp* pServer;
    CSWSCreature* pCreature;

    BroadcastBreakdownMessage(CSWMessage::CC_MESSAGE_DEFENSE_BREAKDOWN, pMessageData);

    pServer = g_pAppManager->GetServerExoApp();
    pCreature = pServer->GetCreatureByGameObjectID(oidTarget);

    if (pCreature != NULL)
    {
        pCreature->BroadcastBreakdownMessage(CSWMessage::CC_MESSAGE_DEFENSE_BREAKDOWN, pMessageData);
    }
}
// PC 0x0050D430 GOG 0x0050D490 Xbox 0x00182A90
void CSWSCreature::BroadcastDamageBreakdown(OBJECT_ID oidTarget,
                                            CSWCCMessageData* pMessageData)
{
    CServerExoApp* pServer;
    CSWSCreature* pCreature;

    BroadcastBreakdownMessage(CSWMessage::CC_MESSAGE_DAMAGE_BREAKDOWN, pMessageData);

    pServer = g_pAppManager->GetServerExoApp();
    pCreature = pServer->GetCreatureByGameObjectID(oidTarget);

    if (pCreature != NULL)
    {
        pCreature->BroadcastBreakdownMessage(CSWMessage::CC_MESSAGE_DAMAGE_BREAKDOWN, pMessageData);
    }
}

// Dead code: not in the PC executable
void CSWSCreature::BroadcastCriticalHitBreakdown(OBJECT_ID oidTarget, CSWCCMessageData* pData)
{
    BroadcastBreakdownMessage(24, pData);

    CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidTarget);
    if (pCreature != NULL)
    {
        pCreature->BroadcastBreakdownMessage(24, pData);
    }
}
// PC 0x0050D470 GOG 0x0050D4D0 Xbox 0x00182AD0
void CSWSCreature::BroadcastEffectApplicationBreakdown(
    OBJECT_ID oidTarget, CSWCCMessageData* pMessageData)
{
    CServerExoApp* pServer;
    CSWSCreature* pCreature;

    BroadcastBreakdownMessage(CSWMessage::CC_MESSAGE_EFFECT_APPLICATION_BREAKDOWN, pMessageData);

    pServer = g_pAppManager->GetServerExoApp();
    pCreature = pServer->GetCreatureByGameObjectID(oidTarget);

    if (pCreature != NULL)
    {
        pCreature->BroadcastBreakdownMessage(CSWMessage::CC_MESSAGE_EFFECT_APPLICATION_BREAKDOWN, pMessageData);
    }
}
// PC 0x0050D4B0 GOG 0x0050D510 Xbox 0x00182B10
void CSWSCreature::BroadcastDeflectBreakdown(OBJECT_ID oidTarget,
                                             CSWCCMessageData* pMessageData)
{
    CServerExoApp* pServer;
    CSWSCreature* pCreature;

    BroadcastBreakdownMessage(CSWMessage::CC_MESSAGE_DEFLECT_BREAKDOWN, pMessageData);

    pServer = g_pAppManager->GetServerExoApp();
    pCreature = pServer->GetCreatureByGameObjectID(oidTarget);

    if (pCreature != NULL)
    {
        pCreature->BroadcastBreakdownMessage(CSWMessage::CC_MESSAGE_DEFLECT_BREAKDOWN, pMessageData);
    }
}
// PC 0x0050D4F0 GOG 0x0050D550 Xbox 0x00182B50
void CSWSCreature::BroadcastPoisoned(CSWCCMessageData* pMessageData)
{
    CSWSFaction* pFaction = GetFaction();
    if (pFaction != NULL)
    {
        OBJECT_ID* pMembers = NULL;
        int nMembers = pFaction->GetMemberList(&pMembers);
        for (int nMember = 0; nMember < nMembers; nMember++)
        {
            CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()
                ->GetClientObjectByObjectId(pMembers[nMember]);
            if (pPlayer != NULL)
            {
                CSWSObject* pGameObject = pPlayer->GetGameObject();
                if (pGameObject != NULL && m_oidArea == pGameObject->m_oidArea)
                {
                    Vector vDifference = pGameObject->m_vPosition - m_vPosition;
                    if (vDifference.m_fX * vDifference.m_fX +
                        vDifference.m_fY * vDifference.m_fY +
                        vDifference.m_fZ * vDifference.m_fZ <=
                        POISON_BROADCAST_RANGE_SQUARED)
                    {
                        unsigned long nPlayerId = pPlayer->m_nPlayerId;
                        g_pAppManager->GetServerExoApp()->GetSWSMessage()
                            ->SendServerToPlayerCCMessage(nPlayerId,
                                CSWSMessage::CC_MESSAGE_POISONED,
                                pMessageData, NULL);
                    }
                }
            }
        }
    }
}
// PC 0x0050D5F0 GOG 0x0050D650 Xbox 0x00182C60
BOOL CSWSCreature::ResolveInitiative()
{
    m_bResolveInitiative = m_bInParty == FALSE;
    return m_bResolveInitiative;
}
// PC 0x0050D610 GOG 0x0050D670 Xbox 0x00182C80
void CSWSCreature::ComputeArmourClass(CSWSItem* pItem, BOOL bEquipping,
                                      BOOL bLoading)
{
    CSWSItem* pArmour;
    CSWBaseItem* pBaseItem;
    unsigned char nBaseAC;

    pArmour = m_pInventory->GetItemInSlot(INVENTORY_SLOT_ARMOUR);
    nBaseAC = 0;
    if (pArmour != NULL)
    {
        pBaseItem = pArmour->GetBaseItem();
        if (pBaseItem != NULL)
        {
            nBaseAC = pBaseItem->m_nBaseAC;
        }
    }
    m_pStats->m_nACArmorBase = nBaseAC;
}
// PC 0x0050D670 GOG 0x0050D6D0 Xbox 0x00182CE0
BOOL CSWSCreature::UseFeat(unsigned short nFeat, unsigned short nAction,
                         OBJECT_ID oidTarget, OBJECT_ID oidArea)
{
    BOOL bUsed = FALSE;
    if (m_pStats->HasFeat(nFeat))
    {
        int nSuccessor = nFeat;
        unsigned short nSelectedFeat;
        do
        {
            nSelectedFeat = nSuccessor;
            nSuccessor = g_pRules->GetFeat(nSuccessor)->m_nSuccessor;
        }
        while (nSuccessor > 0 && m_pStats->HasFeat(nSuccessor));

        switch (nSelectedFeat)
        {
        case CSWFeat::FEAT_CRITICAL_STRIKE:
        case CSWFeat::FEAT_FLURRY:
        case CSWFeat::FEAT_IMPROVED_POWER_ATTACK:
        case CSWFeat::FEAT_IMPROVED_POWER_BLAST:
        case CSWFeat::FEAT_IMPROVED_CRITICAL_STRIKE:
        case CSWFeat::FEAT_IMPROVED_SNIPER_SHOT:
        case CSWFeat::FEAT_MULTI_SHOT:
        case CSWFeat::FEAT_POWER_ATTACK:
        case CSWFeat::FEAT_POWER_BLAST:
        case CSWFeat::FEAT_RAPID_SHOT:
        case CSWFeat::FEAT_SNIPER_SHOT:
        case CSWFeat::FEAT_WHIRLWIND_ATTACK:
        case CSWFeat::FEAT_MASTER_SNIPER_SHOT:
        case CSWFeat::FEAT_MASTER_CRITICAL_STRIKE:
        case CSWFeat::FEAT_MASTER_POWER_BLAST:
        case CSWFeat::FEAT_MASTER_POWER_ATTACK:
        case CSWFeat::FEAT_IMPROVED_FLURRY:
        case CSWFeat::FEAT_IMPROVED_RAPID_SHOT:
        case CSWFeat::FEAT_SHIELD_BREAKER:
            m_pcCombatRound->AddAttackAction(oidTarget, 0, nSelectedFeat,
                                             CSWSCombatRound::FEAT_ATTACK_TIME, 1);
            bUsed = TRUE;
            break;
        }
        switch (nSelectedFeat)
        {
        case CSWFeat::FEAT_ADVANCED_GUARD_STANCE:
        case CSWFeat::FEAT_MASTER_GUARD_STANCE:
        case CSWFeat::FEAT_GUARD_STANCE:
            if (m_nGuardStanceFeat != 0)
                m_nGuardStanceFeat = 0;
            else
                m_nGuardStanceFeat = nSelectedFeat;
            break;
        }
    }
    return bUsed;
}
// PC 0x0050D800 GOG 0x0050D860 Xbox 0x00182E80
void CSWSCreature::SetLockOrientationToObject(OBJECT_ID oidTarget, BOOL bForce)
{
    if (bForce || (!GetDead() && !GetDeadTemp()))
    {
        if (oidTarget == CGameObjectArray::INVALIDOBJID &&
            m_oidLockOrientationToObject != CGameObjectArray::INVALIDOBJID &&
            m_oidLockOrientationToObject != m_nId)
        {
            CGameObject* pObject;
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            if (pServer->GetObjectArray()->GetGameObject(
                    m_oidLockOrientationToObject, &pObject) == CGameObjectArray::SUCCESS &&
                pObject->m_nObjectType > CGameObject::OBJECT_TYPE_AREA)
            {
                Vector vDirection = ((CSWSObject*)pObject)->m_vPosition - m_vPosition;
                vDirection = normalize(vDirection);
                SetOrientation(vDirection);
            }
        }
        m_oidLockOrientationToObject = oidTarget;
    }
}
// PC 0x0050D900 GOG 0x0050D960 Xbox 0x00182FB0
BOOL CSWSCreature::AddAppearActions()
{
    if (!m_bCommandable)
    {
        return FALSE;
    }
    (this)
        ->AddAction(ACTION_APPEAR, ACTION_GROUP_NEW, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0,
                    NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    (this)->SetGroupInterruptable(m_nLastGroupId, FALSE);
    return TRUE;
}
// PC 0x0050D970 GOG 0x0050D9D0 Xbox 0x00183020
BOOL CSWSCreature::AddDisappearActions(BOOL bRemoveFromArea)
{
    if (!m_bCommandable)
        return FALSE;
    AddAction(ACTION_DISAPPEAR, ACTION_GROUP_NEW,
        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0,
        NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
    SetGroupInterruptable(m_nLastGroupId, FALSE);
    if (!bRemoveFromArea)
    {
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
            0, DISAPPEAR_ANIMATION_DURATION, GetId(), GetId(),
            CServerAIMaster::EVENT_DESTROY_OBJECT, (void*)bRemoveFromArea);
    }
    else
    {
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
            0, DISAPPEAR_ANIMATION_DURATION, GetId(), GetId(),
            CServerAIMaster::EVENT_REMOVE_FROM_AREA, (void*)bRemoveFromArea);
    }
    return TRUE;
}
// PC 0x0050DA20 GOG 0x0050DA80 Xbox 0x001830D0
void CSWSCreature::UpdateExcitedStateTimer()
{
    int nTimer = m_nExcitedStateTimer;

    if (nTimer != 0)
    {
        unsigned long nElapsed = m_nAIUpdateDifference;
        if (nTimer <= nElapsed)
        {

            m_nExcitedStateTimer = 0;
            CSWSPlayer* pPlayer = g_pAppManager->m_pServerExoApp->GetClientObjectByObjectId(m_nId);
            if (GetArea() != NULL && pPlayer != NULL &&
                GetArea()->m_pAmbientSound != NULL)
            {
                CSWSArea* pArea = GetArea();
                pArea->m_pAmbientSound->PlayBattleMusic(FALSE);
            }
        }
        else
        {
            nTimer -= nElapsed;
            m_nExcitedStateTimer = nTimer;
        }
    }}

#include "swactionnodeinl.h"
// PC 0x0050DAA0 GOG 0x0050DB00 Xbox 0x00183150
int CSWSCreature::GetRelativeWeaponSize(CSWSItem* pItem)
{
    int nBaseItem = pItem->GetBaseItemType();
    int nCreatureWeaponSize = m_nCreatureSize;
    int nRelativeWeaponSize =
        g_pRules->m_pBaseItemArray->GetBaseItem(nBaseItem)->m_nWeaponSize -
        nCreatureWeaponSize;

    if (nRelativeWeaponSize < -2 || nRelativeWeaponSize > 1)
    {
        return -10;
    }

    return nRelativeWeaponSize;
}
// PC 0x0050DAE0 GOG 0x0050DB40 Xbox 0x00183190
void CSWSCreature::SetAttemptedAttackTarget(OBJECT_ID oidTarget)
{
    m_oidAttemptedAttackTarget = oidTarget;
}
// PC 0x0050DAF0 GOG 0x0050DB50 Xbox 0x001831A0
short CSWSCreature::GetArmorClass()
{
    short nClassBonus = 0;
    for (int nClass = 0; nClass < m_pStats->m_nNumMultiClasses; nClass++)
    {
        unsigned char nClassType = m_pStats->GetClass(nClass);
        CSWClass* pClass = &g_pRules->m_lstClasses[nClassType];
        CSWSCreatureStats* pStats = m_pStats;
        nClassBonus += (short)pClass->GetArmorBonus(pStats->GetClassLevel(nClass, FALSE));
    }

    if (!m_bInParty)
    {
        int nAutoBalance = m_nMultiplierSet;
        if (nAutoBalance != 0)
        {
            C2DA* pAutoBalance = g_pRules->Get2DArrays()->m_pAutoBalance;
            float fArmorMult;
            pAutoBalance->GetFLOATEntry(nAutoBalance, "ArmorMult", &fArmorMult);
            unsigned char nLevel = m_nPCLevelAtSpawn;
            if (nLevel < 1)
            {
                nLevel = 1;
            }
            nClassBonus += (short)((char)nLevel * fArmorMult);
        }
    }

    CSWSCreatureStats* pStats = m_pStats;
    short nArmorClass = SW_BASE_ARMOR_CLASS + nClassBonus;
    nArmorClass += (short)(char)(pStats->m_nACArmorMod - pStats->m_nACArmorNeg + pStats->m_nACArmorBase)
                + (short)(char)(pStats->m_nACShieldMod - pStats->m_nACShieldNeg + pStats->m_nACShieldBase)
                + (short)(char)(pStats->m_nACDeflectionMod - pStats->m_nACDeflectionNeg);
    int nDodgeBonus = min(SW_MAX_AC_DODGE_BONUS,
                          pStats->m_nACDodgeMod - pStats->m_nACDodgeNeg);
    nArmorClass += (char)(pStats->GetACNaturalBase() + pStats->m_nACNaturalMod - pStats->m_nACNaturalNeg)
                + (short)(char)nDodgeBonus;
    nArmorClass += m_pStats->GetDEXMod(TRUE);
    nArmorClass += (short)m_pStats->GetTotalACFeatMod();
    if (IsDebilitated())
    {
        nArmorClass -= SW_DEBILITATED_AC_PENALTY;
    }
    return nArmorClass;
}
// PC 0x0050DCE0 GOG 0x0050DD40 Xbox 0x00183360
short CSWSCreature::GetMaxHitPoints(BOOL bIncludeFeats)
{
    int nBonus = 0;
    if (GetStats()->m_bIsPC == TRUE &&
        g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nControlledNPC == NPC_PLAYER)
    {
        short nMaxHitPoints = 0;
        unsigned char nLevels = GetStats()->GetLevel();
        for (int nLevel = 0; nLevel < nLevels; nLevel++)
        {
            CSWLevelStats* pLevelStats = GetStats()->GetLevelStats(nLevel);
            int nHitPoints = GetStats()->GetCONMod() +
                             pLevelStats->m_nHitDie;
            nHitPoints = max(1, nHitPoints);
            if (bIncludeFeats)
            {
                if (GetStats()->HasFeat(CSWFeat::FEAT_MASTER_TOUGHNESS))
                    nHitPoints += 2;
                else if (GetStats()->HasFeat(CSWFeat::FEAT_TOUGHNESS))
                    nHitPoints++;
            }
            nMaxHitPoints += nHitPoints;
        }
        if (GetStats()->HasFeat(CSWFeat::FEAT_WAR_VETERAN))
            nMaxHitPoints += 25;
        return nMaxHitPoints;
    }
    else
    {
        if (bIncludeFeats)
        {
            if (GetStats()->HasFeat(CSWFeat::FEAT_MASTER_TOUGHNESS))
                nBonus = 2;
            else if (GetStats()->HasFeat(CSWFeat::FEAT_TOUGHNESS))
                nBonus = 1;
        }
        if (GetStats()->HasFeat(CSWFeat::FEAT_WAR_VETERAN))
            nBonus += 25;
        if (GetStats()->HasFeat(CSWFeat::FEAT_WOOKIE_ENDURANCE_3))
            nBonus += 4;
        else if (GetStats()->HasFeat(CSWFeat::FEAT_WOOKIE_ENDURANCE_2))
            nBonus += 3;
        else if (GetStats()->HasFeat(CSWFeat::FEAT_WOOKIE_ENDURANCE))
            nBonus += 2;
        if (CSWSObject::GetMaxHitPoints(FALSE) +
            GetStats()->GetCONMod() * GetStats()->GetLevel() <
            GetStats()->GetLevel())
            return GetStats()->GetLevel() * nBonus + GetStats()->GetLevel();
        return CSWSObject::GetMaxHitPoints(FALSE) +
            (GetStats()->GetCONMod() + nBonus) * GetStats()->GetLevel();
    }
}
// PC 0x0050DEF0 GOG 0x0050DF50 Xbox 0x00183570
void CSWSCreature::SetPortraitId(unsigned short nPortraitId)
{
    CExoString sPortraitPrefix("po_");

    if (nPortraitId >= PORTRAIT_ID_FIRST_RESERVED)
    {
        CResRef cPortrait("");
        SetPortrait(cPortrait);
    }
    else
    {
        CExoString sBaseResRef;
        {
            CExoString sColumn("BaseResRef");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pPortraits = p2DArrays->m_pPortrait;
            pPortraits->GetCExoStringEntry(nPortraitId, sColumn, &sBaseResRef);
        }
        sBaseResRef = sBaseResRef;
        {
            CResRef cPortrait(sBaseResRef.CStr());
            SetPortrait(cPortrait);
        }
    }

    m_nPortraitId = nPortraitId;
}
// PC 0x0050E010 GOG 0x0050E070 Xbox 0x00183660
unsigned long CSWSCreature::GetDamageFlags()
{
    CSWSCombatAttackData* pAttack;
    CSWSItem* pWeapon;
    int nAttackType;

    pAttack = m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack);
    nAttackType = pAttack->m_nWeaponAttackType;
    pWeapon = m_pcCombatRound->GetCurrentAttackWeapon(nAttackType);

    if (pWeapon != NULL)
    {
        return pWeapon->GetDamageFlags();
    }

    return CSWSEffectListHandler::DAMAGE_FLAG_BLUDGEONING;
}
// PC 0x0050E050 GOG 0x0050E0B0 Xbox 0x001836A0
void CSWSCreature::UpdateAppearanceForEquippedItems()
{
    CSWSItem* pItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
    OBJECT_ID oidLeftHand = pItem != NULL ? pItem->GetId() :
        CGameObjectArray::INVALIDOBJID;

    pItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    OBJECT_ID oidRightHand = pItem != NULL ? pItem->GetId() :
        CGameObjectArray::INVALIDOBJID;

    pItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_ARMOUR);
    OBJECT_ID oidArmour = pItem != NULL ? pItem->GetId() :
        CGameObjectArray::INVALIDOBJID;

    pItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_HEAD);
    OBJECT_ID oidHead = pItem != NULL ? pItem->GetId() :
        CGameObjectArray::INVALIDOBJID;

    if (oidLeftHand != m_cAppearanceInfo.m_oidAppearanceLeftHand ||
        oidRightHand != m_cAppearanceInfo.m_oidAppearanceRightHand ||
        oidArmour != m_cAppearanceInfo.m_oidAppearanceArmour ||
        oidHead != m_cAppearanceInfo.m_oidAppearanceHead)
    {
        m_cAppearanceInfo.m_oidAppearanceLeftHand = oidLeftHand;
        m_cAppearanceInfo.m_oidAppearanceRightHand = oidRightHand;
        m_cAppearanceInfo.m_oidAppearanceArmour = oidArmour;
        m_cAppearanceInfo.m_oidAppearanceHead = oidHead;
    }
}

// Dead code: not in the PC executable
BOOL CSWSCreature::RequestBuy(OBJECT_ID oidItem, OBJECT_ID oidStore)
{
    CSWSItem* pItem =
        g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem == NULL)
    {
        return FALSE;
    }
    CSWSStore* pStore =
        g_pAppManager->m_pServerExoApp->GetStoreByGameObjectID(oidStore);
    if (pStore == NULL)
    {
        return FALSE;
    }
    if (!pStore->GetItemInInventory(oidItem))
    {
        return FALSE;
    }
    if (pItem->m_pItemRepository != NULL &&
        pItem->m_pItemRepository->GetNumItems() != 0)
    {
        SendFeedbackMessage(FEEDBACK_CANNOT_SELL_CONTAINER, NULL);
        return FALSE;
    }
    if (m_nGold < pStore->CalculateItemSellPrice(pItem, m_nId))
    {
        SendFeedbackMessage(FEEDBACK_NOT_ENOUGH_GOLD, NULL);
        return FALSE;
    }
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CSWSCreature::RequestSell(OBJECT_ID oidItem, OBJECT_ID oidStore)
{
    CSWSItem* pItem =
        g_pAppManager->m_pServerExoApp->GetItemByGameObjectID(oidItem);
    if (pItem == NULL)
    {
        return FALSE;
    }
    if (g_pAppManager->m_pServerExoApp->GetStoreByGameObjectID(oidStore) ==
        NULL)
    {
        return FALSE;
    }
    if (pItem->m_pItemRepository != NULL &&
        pItem->m_pItemRepository->GetNumItems() != 0)
    {
        SendFeedbackMessage(FEEDBACK_CANNOT_SELL_CONTAINER, NULL);
        return FALSE;
    }
    if (pItem->m_bPlotObject == TRUE)
    {
        SendFeedbackMessage(FEEDBACK_CANNOT_SELL_PLOT_ITEM, NULL);
        return FALSE;
    }
    if (GetItemRepository(TRUE)->GetItemInRepository(pItem))
    {
        return TRUE;
    }
    if (m_pInventory->GetItemInInventory(pItem) == TRUE)
    {
        return TRUE;
    }
    CSWSItem* pContainer = g_pAppManager->m_pServerExoApp->GetItemByGameObjectID(
        pItem->m_oidPossessor);
    if (pContainer == NULL)
    {
        return FALSE;
    }
    return GetItemRepository(TRUE)->GetItemInRepository(pContainer) != FALSE;
}
// PC 0x0050E110 GOG 0x0050E170 Xbox 0x00183760
void CSWSCreature::UpdatePersonalSpace()
{
    float fSpace = 0.6f;
    C2DA* pTable;

    pTable = g_pRules->m_p2DArrays->m_pAppearance;
    BOOL bFound = pTable->GetFLOATEntry(
            m_cAppearanceInfo.m_nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_PERSPACE,
            &fSpace);
    CPathfindInformation* pInfo = m_pcPathfindInformation;
    if (bFound == TRUE)
        pInfo->m_fPersonalSpace = fSpace;
    else
        pInfo->m_fPersonalSpace = 0.6f;
    pInfo->ComputeStepTolerance();

    pTable = g_pRules->m_p2DArrays->m_pAppearance;
    if (pTable->GetFLOATEntry(
            m_cAppearanceInfo.m_nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_CREPERSPACE,
            &fSpace) == TRUE)
        m_pcPathfindInformation->m_fCreaturePersonalSpace = fSpace;
    else
        m_pcPathfindInformation->m_fCreaturePersonalSpace = fSpace;

    pTable = g_pRules->m_p2DArrays->m_pAppearance;
    bFound = pTable->GetFLOATEntry(
            m_cAppearanceInfo.m_nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_CAMERASPACE,
            &fSpace);
    if (bFound == TRUE)
        m_pcPathfindInformation->m_fCameraSpace = fSpace;
    else
        m_pcPathfindInformation->m_fCameraSpace =
            m_pcPathfindInformation->GetCreaturePersonalSpace();

    pTable = g_pRules->m_p2DArrays->m_pAppearance;
    if (pTable->GetFLOATEntry(
            m_cAppearanceInfo.m_nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_HITDIST,
            &fSpace) == TRUE)
        m_pcPathfindInformation->m_fHitDistance = fSpace;
    else
        m_pcPathfindInformation->m_fHitDistance = 0.5f;

    pTable = g_pRules->m_p2DArrays->m_pAppearance;
    if (pTable->GetFLOATEntry(
            m_cAppearanceInfo.m_nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_HEIGHT,
            &fSpace) == TRUE)
        m_pcPathfindInformation->m_fHeight = fSpace;
    else
        m_pcPathfindInformation->m_fHeight = 1.0f;
}

// PC 0x0050E280 GOG 0x0050E2E0 Xbox 0x00183900
void CSWSCreature::UpdateAppearanceDependantInfo(BOOL bUpdateModel)
{
    int nHasLimbs;
    g_pRules->Get2DArrays()->GetAppearance()->GetINTEntry(
        m_cAppearanceInfo.m_nAppearance, "haslegs", &nHasLimbs);
    m_bHasLegs = nHasLimbs;
    g_pRules->Get2DArrays()->GetAppearance()->GetINTEntry(
        m_cAppearanceInfo.m_nAppearance, "hasarms", &nHasLimbs);
    m_bHasArms = nHasLimbs;

    BOOL bDisableInjuredAnim;
    g_pRules->Get2DArrays()->GetAppearance()->GetINTEntry(
        m_cAppearanceInfo.m_nAppearance,
        CTwoDimArrays::COL2DA_APPEARANCETABLE_DISABLEINJUREDANIM, &bDisableInjuredAnim);
    m_bDisableInjuredAnim = bDisableInjuredAnim;

    int nSize;
    g_pRules->Get2DArrays()->GetAppearance()->GetINTEntry(
        m_cAppearanceInfo.m_nAppearance,
        CTwoDimArrays::COL2DA_APPEARANCETABLE_SIZECATEGORY, &nSize);
    m_nCreatureSize = nSize;

    CExoString sModelType;
    g_pRules->Get2DArrays()->GetAppearance()->GetCExoStringEntry(
        m_cAppearanceInfo.m_nAppearance,
        CTwoDimArrays::COL2DA_APPEARANCETABLE_MODELTYPE, &sModelType);
    m_sModelType = sModelType;

    float fValue;
    if (g_pRules->Get2DArrays()->GetAppearance()->GetFLOATEntry(
            m_cAppearanceInfo.m_nAppearance, "weaponscale", &fValue) == TRUE)
        m_fWeaponScale = fValue;
    else
        m_fWeaponScale = 1.0f;

    if (bUpdateModel)
        m_pStats->SetMovementRate(CSWSCreatureStats::MOVEMENT_SPEED_DEFAULT);

    g_pRules->Get2DArrays()->GetAppearance()->GetFLOATEntry(
        m_cAppearanceInfo.m_nAppearance, "PREFATCKDIST", &fValue);
    m_fPreferredAttackDistance = fValue;
    m_bUpdateCombatInformation = TRUE;
}

// Dead code: not in the PC executable
void CSWSCreature::AddSpellWithPrerequisites(unsigned long nSpell)
{
    const int nNoPrerequisiteSpell = -1;
    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
    if (pSpell != NULL)
    {
        int* pNext = pSpell->m_aPrerequisites;
        if (*pNext != nNoPrerequisiteSpell)
        {
            int* pPrerequisite = pNext;
            do
            {
                unsigned long nPrerequisite = *pNext;
                if (!m_pStats->HasSpell(0, nPrerequisite, TRUE))
                {
                    AddSpellWithPrerequisites(nPrerequisite);
                }
                pNext = ++pPrerequisite;
            }
            while (*pNext != nNoPrerequisiteSpell);
        }
        m_pStats->AddKnownSpell(m_pStats->m_nNumMultiClasses - 1, nSpell);
    }
}
// PC 0x0050E510 GOG 0x0050E570 Xbox 0x00183B20
unsigned char CSWSCreature::GetDetectMode()
{
    if (GetAnimation() == CREATURE_ANIMATION_LOOPING_PAUSE && m_nDetectMode != DETECT_MODE_ACTIVE)
    {
        return DETECT_MODE_AUTOMATIC;
    }
    return m_nDetectMode;
}
// PC 0x0050E530 GOG 0x0050E590 Xbox 0x00183B40
CSWSJournal* CSWSCreature::GetJournal()
{
    return g_pAppManager->GetServerExoApp()->GetPartyTable()->GetPartyJournal();
}
// PC 0x0050E550 GOG 0x0050E5B0 Xbox 0x00183B60
BOOL CSWSCreature::GetIsWeaponEffective(OBJECT_ID oidTarget, BOOL bOffHand)
{
    CSWSObject* pTarget;
    CGameObject* pObject;
    int nDamage;
    CServerExoApp* pServer;

    pTarget = NULL;
    pServer = g_pAppManager->GetServerExoApp();
    pObject = pServer->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsSWSObject() != NULL)
    {
        pTarget = pObject->AsSWSObject();
        if (pTarget != NULL && pTarget->m_bPlotObject == TRUE)
        {
            return FALSE;
        }
    }
    nDamage = m_pStats->GetDamageRoll(pTarget, bOffHand, FALSE, FALSE, TRUE);
    return nDamage + CalculateMaxElementalDamage(pTarget, bOffHand) > 0;
}
// PC 0x005133E0 GOG 0x00513440 Xbox 0x00188480
void CSWSCreature::PostProcess()
{
    CServerAIMaster* pAIMaster =
        g_pAppManager->GetServerExoApp()->GetServerAIMaster();
    if (GetStats()->GetIsPC() == TRUE)
    {
        unsigned long nSlot = 1;
        pAIMaster->SetAILevel(this, CServerAIMaster::AI_LEVEL_PARTY_CREATURE);
        for (int nSlots = CSWInventory::TOTAL_SLOT_COUNT; nSlots != 0; nSlots--)
        {
            CSWSItem* pItem = m_pInventory->GetItemInSlot(nSlot);
            if (pItem != NULL)
                pItem->SetDropable(TRUE);
            nSlot *= 2;
        }
        for (unsigned int nItem = 0;
             nItem < (unsigned int)GetItemRepository(TRUE)->GetNumItems(); nItem++)
        {
            CSWSItem* pItem = GetItemRepository(TRUE)->ItemListGetItem(nItem);
            pItem->SetDropable(TRUE);
        }
    }

    g_pAppManager->GetServerExoApp()->GetModule()->AddObjectToLookupTable(
        m_sTag, GetId());
    m_bPlayerCharacter = GetStats()->GetIsPC();
    CFactionManager* pFactionManager =
        g_pAppManager->GetServerExoApp()->GetFactionManager();
    if (GetPlayerCharacter() == TRUE)
    {
        if (pFactionManager != NULL && pFactionManager->m_pPlayer != NULL)
            pFactionManager->m_pPlayer->AddMember(GetId());
        SetOriginalFactionId(0);
    }
    else
    {
        int nFactionId = m_pStats->m_nFactionId;
        m_pStats->m_nFactionId = INVALID_STANDARD_FACTION;
        CSWSFaction* pFaction = pFactionManager->GetFaction(nFactionId);
        if (pFaction != NULL)
        {
            pFaction->AddMember(GetId());
            SetOriginalFactionId(nFactionId);
        }
        else
        {
            CExoString sError;
            sError.Format("Cannot set creature %s to faction %d because faction does not exist! Setting to Hostile1.",
                          m_sTag.CStr(), nFactionId);
            pFaction = pFactionManager->GetFaction(STANDARD_FACTION_HOSTILE_1);
            EXOXBOXASSERT(pFaction);
            pFaction->AddMember(GetId());
            SetOriginalFactionId(STANDARD_FACTION_HOSTILE_1);
        }
    }

    UpdatePersonalSpace();
    m_bApplyingPostProcessEffects = TRUE;
    CGameEffect* pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_RACIAL_TYPE;
    pEffect->m_nSubType = CGameEffect::DURATION_TYPE_INNATE |
        (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
    pEffect->SetCreator(GetId());
    pEffect->SetInteger(0, m_pStats->m_nRace);
    ApplyEffect(pEffect);
    m_bApplyingPostProcessEffects = FALSE;
    if (GetCurrentHitPoints() < 1)
    {
        SetAnimation(CREATURE_ANIMATION_DEAD1);
        m_bCommandable = FALSE;
        if (!GetPlayerCharacter() || GetCurrentHitPoints() <= -10)
            m_nAIState = 0;
    }
    if (GetPlayerCharacter() == TRUE)
        m_bRaiseable = TRUE;
    UpdateAppearanceDependantInfo(FALSE);
}
// PC 0x00513700 GOG 0x00513760 Xbox 0x00188760
BOOL CSWSCreature::CancelAction(unsigned short nActionId,
                              unsigned short nGroupId)
{
    CExoLinkedList<CSWSObjectActionNode>* pActions = &m_lQueuedActions;
    CSWSObjectActionNode* pAction;
    CExoLinkedListNode* pPos;

    if (pActions != NULL)
    {
        pAction = pActions->GetHead();
        pPos = pActions->GetHeadPos();
    }

    BOOL bCancelled = FALSE;
    while (pAction != NULL)
    {
        if (pAction->m_nGroupActionId == nGroupId)
        {
            CExoLinkedListNode* pRemovePos = pPos;
            pAction = pActions->GetNext(pPos);
            CSWSObjectActionNode* pRemoveAction = pActions->GetAtPos(pRemovePos);
            if (ClearAction(pRemoveAction,
                            pRemoveAction == pActions->GetHead()) == TRUE)
            {
                delete pActions->Remove(pRemovePos);
                bCancelled = TRUE;
            }
        }
        else
        {
            pAction = pActions->GetNext(pPos);
        }
    }
    return bCancelled;
}
// PC 0x0050E5D0 GOG 0x0050E630 Xbox 0x00183BE0
BOOL CSWSCreature::ForceMoveToPoint(CSWSForcedAction* pForcedAction)
{
    CSWSObjectActionNode* pAction = new CSWSObjectActionNode;
    BOOL bWalkStraightLineToPoint = TRUE;
    float fRange = 1.0f;
    float fTimeout = 0.0f;
    OBJECT_ID oidTarget;

    pAction->m_bInterruptable = TRUE;
    if (pForcedAction->m_oidTargetObject == OBJECT_INVALID)
    {
        pAction->m_nActionId = ACTION_JUMP_TO_POINT;
        pAction->m_nGroupActionId = pForcedAction->m_nGroupId;
        oidTarget = pForcedAction->m_oidTargetArea;
        AddActionNodeParameter(pAction, 0, ACTION_PARAM_FLOAT,
                              &pForcedAction->GetTargetLocation());
        AddActionNodeParameter(pAction, 1, ACTION_PARAM_FLOAT,
                              &(&pForcedAction->GetTargetLocation())->m_fY);
        AddActionNodeParameter(pAction, 2, ACTION_PARAM_FLOAT,
                              &(&pForcedAction->GetTargetLocation())->m_fZ);
        AddActionNodeParameter(pAction, 3, ACTION_PARAM_OBJECT, &oidTarget);
        AddActionNodeParameter(pAction, 4, ACTION_PARAM_INTEGER,
                              &bWalkStraightLineToPoint);
        AddActionNodeParameter(pAction, 5, ACTION_PARAM_FLOAT, &fRange);
        AddActionNodeParameter(pAction, 6, ACTION_PARAM_FLOAT, &fTimeout);
        AIActionJumpToPoint(pAction);
    }
    else
    {
        pAction->m_nActionId = ACTION_JUMP_TO_OBJECT;
        pAction->m_nGroupActionId = pForcedAction->m_nGroupId;
        oidTarget = pForcedAction->m_oidTargetObject;
        AddActionNodeParameter(pAction, 0, ACTION_PARAM_OBJECT, &oidTarget);
        AddActionNodeParameter(pAction, 1, ACTION_PARAM_INTEGER,
                              &bWalkStraightLineToPoint);
        AIActionJumpToObject(pAction);
    }
    delete pAction;
    return TRUE;
}
// PC 0x0050E790 GOG 0x0050E7F0 Xbox 0x00183D70
int CSWSCreature::GetGold()
{
    if (m_bInParty)
    {
        return g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nGold;
    }

    return m_nGold;
}
// PC 0x005137E0 GOG 0x00513840 Xbox 0x00188840
BOOL CSWSCreature::DoSpotDetection(CSWSCreature* pCreature, BOOL bInvisible)
{
    BOOL bDetected = TRUE;
    int nCheck = 0;
    int nSpotRank;
    int nHideRank = 0;
    int nObserverStationary = 0;
    int nTargetStationary = 0;
    int nDistancePenalty = 0;
    int nBehindPenalty = 0;
    int nRunPenalty = 0;
    int nCombatPenalty = 0;
    Vector vPosition = m_vPosition;
    Vector vTarget = pCreature->m_vPosition;
    vPosition.m_fZ += 1.0f;
    vTarget.m_fZ += 1.0f;
    if (GetBlind())
        return FALSE;
    if (bInvisible)
        return FALSE;
    Vector vDelta = vPosition - vTarget;
    float fRange = GetSpotCheckDistance();
    if (vDelta * vDelta > fRange * fRange && !pCreature->m_bForceAlwaysUpdate)
        return FALSE;
    unsigned char nVisionFlags = m_nVisionType;
    if (nVisionFlags & VISION_TRUESEEING)
        return TRUE;
    if ((unsigned char)pCreature->GetStats()->GetSkillRank(
            CSWSkill::SKILL_STEALTH, AsSWSObject()) == 0 ||
        pCreature->m_nStealthMode == 0)
        return TRUE;

    if (pCreature->m_nStealthMode == 1)
    {
        nHideRank = pCreature->GetStats()->GetSkillRank(
            CSWSkill::SKILL_STEALTH, AsSWSObject());
        nCheck -= nHideRank;
        nCheck -= pCreature->m_nHideCheckRoll;
    }
    if (GetDetectMode() == DETECT_MODE_ACTIVE || GetDetectMode() == DETECT_MODE_AUTOMATIC)
    {
        nSpotRank = GetStats()->GetSkillRank(CSWSkill::SKILL_AWARENESS,
                                            pCreature->AsSWSObject());
        nCheck += nSpotRank;
    }
    else
    {
        nSpotRank = GetStats()->GetSkillRank(CSWSkill::SKILL_AWARENESS,
                                            pCreature->AsSWSObject()) / 2;
        nCheck += nSpotRank;
    }
    nCheck += m_nSpotCheckRoll;
    CSWCCreature* pClientCreature = GetClientCreature();
    if (GetStats()->GetIsPC() && pClientCreature != NULL &&
        GetMode(pClientCreature) == CSWCCreature::MODE_SWDRIVE)
    {
        if (pClientCreature->m_bDriveRunning)
        {
            nCheck -= 5;
            nRunPenalty = -5;
        }
    }
    else if (m_bRun)
    {
        nCheck -= 5;
        nRunPenalty = -5;
    }
    CSWSPlayer* pClient = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
    CSWSPlayer* pTargetClient = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(pCreature->GetId());
    if (pClient == NULL && pTargetClient != NULL)
    {
        Vector vDirection = pCreature->m_vPosition - m_vPosition;
        if (vDirection * vDirection > 0.0)
            vDirection = normalize(vDirection);
        else
            vDirection = m_vOrientation;
        float fDot = vDirection * normalize(m_vOrientation);
        float fAngle = acos(fDot);
        float fHalfAngle = GetStats()->m_fBlindSpot * 0.5f;
        float fMinAngle = 180.0f - fHalfAngle;
        float fMaxAngle = fHalfAngle + 180.0f;
        if (fMinAngle < 0.0f)
            fMinAngle = 0.0f;
        if (fMaxAngle > 360.0f)
            fMaxAngle = 360.0f;
        fMinAngle *= DEG_TO_RAD;
        fMaxAngle *= DEG_TO_RAD;
        if (fAngle >= fMinAngle && fAngle <= fMaxAngle)
        {
            nCheck -= 10;
            nBehindPenalty = -10;
        }
    }
    if (m_bCombatState)
    {
        nCheck -= 10;
        nCombatPenalty = -10;
    }
    if (pCreature->AnimationStationary(pCreature->GetAnimation()))
    {
        nCheck -= 5;
        nTargetStationary = 5;
    }
    if (AnimationStationary(GetAnimation()))
    {
        nCheck += 5;
        nObserverStationary = 5;
    }
    float fDistance = magnitude(m_vPosition - pCreature->m_vPosition) * 0.333333343f;
    if (fDistance > 2.0f)
    {
        int nPenalty = (int)(fDistance - 2.0f);
        nDistancePenalty = -nPenalty;
        nCheck -= nDistancePenalty;
    }
    if (nCheck <= 0)
    {
        bDetected = FALSE;
    }
    else
    {
        CSWCCMessageData* pData = new CSWCCMessageData;
        pData->SetObjectID(0, GetId());
        pData->SetObjectID(1, pCreature->GetId());
        pData->SetInteger(0, 1);
        pData->SetInteger(1, m_nSpotCheckRoll);
        pData->SetInteger(2, pCreature->m_nHideCheckRoll);
        pData->SetInteger(3, nSpotRank);
        pData->SetInteger(4, nHideRank);
        pData->SetInteger(5, nObserverStationary);
        pData->SetInteger(6, nTargetStationary);
        pData->SetInteger(7, nDistancePenalty);
        pData->SetInteger(8, nBehindPenalty);
        pData->SetInteger(9, nRunPenalty);
        pData->SetInteger(10, nCombatPenalty);
        if (g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId()) != NULL)
            BroadcastStealthDetectionData(pData);
        else if (g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(pCreature->GetId()) != NULL)
            pCreature->BroadcastStealthDetectionData(pData);
        delete pData;
    }
    return bDetected;
}
// PC 0x00513DA0 GOG 0x00513E00 Xbox 0x00188E30
void CSWSCreature::BroadcastVoiceChat(unsigned char nVoiceChat)
{
    if (GetArea() != NULL)
    {
        CExoArrayList<OBJECT_ID>* pObjects = &GetArea()->m_aGameObjects;
        for (int nObject = 0; nObject < pObjects->num; nObject++)
        {
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            CSWSPlayer* pPlayer = pServer
                ->GetClientObjectByObjectId((*pObjects)[nObject]);
            if (pPlayer != NULL)
            {
                CSWSObject* pGameObject = pPlayer->GetGameObject();
                if (pGameObject != NULL && m_oidArea == pGameObject->m_oidArea)
                {
                    Vector vDifference = pGameObject->m_vPosition - m_vPosition;
                    if (vDifference.m_fX * vDifference.m_fX +
                        vDifference.m_fY * vDifference.m_fY +
                        vDifference.m_fZ * vDifference.m_fZ <=
                        VOICE_CHAT_RANGE_SQUARED)
                    {
                        pServer = g_pAppManager->GetServerExoApp();
                        OBJECT_ID oidCreature = m_nId;
                        pServer->GetSWSMessage()
                            ->SendServerToPlayerVoiceChat_Play(pPlayer,
                                oidCreature, nVoiceChat);
                    }
                }
            }
        }
    }
}
static inline BOOL GetRoundStarted(CSWSCombatRound* pCombatRound)
{
    return pCombatRound->m_bRoundStarted;
}
// PC 0x00513E90 GOG 0x00513EF0 Xbox 0x00188F30
void CSWSCreature::SetCombatState(BOOL bCombatState, unsigned char nItemUseState,
                                  BOOL bCombatStateHeld)
{
    int nFaction = GetFaction()->m_nFactionId;
    if (nFaction == STANDARD_FACTION_NEUTRAL)
        bCombatState = FALSE;

    if (GetInParty() && !bCombatState)
        m_lVarTable.SetLocalNumber(8, 0);

    if (m_bCombatState != bCombatState && bCombatState == TRUE &&
        nItemUseState == COMBAT_STATE_NOTIFY && !GetInParty() && !GetPlayerCharacter() &&
        rand() % 10 < 3)
    {
        BroadcastBattleCry();
    }

    m_bCombatState = bCombatState;
    m_bCombatStateHeld = bCombatStateHeld;
    if (bCombatState)
    {
        m_nCombatStateTimer = 8000;
        if (m_nItemUseState != COMBAT_STATE_NOTIFY)
            m_nItemUseState = nItemUseState;
    }
    else
    {
        m_nCombatStateTimer = 0;
        m_nItemUseState = 0;
        m_bCombatStateHeld = FALSE;
        m_bResolveInitiative = TRUE;
        m_nAttackAction = -1;
        m_nLastAttackAction = -1;
        m_oidLastHostileTarget = OBJECT_INVALID;
        SetLastHostileActor(OBJECT_INVALID, TRUE);
        m_nCombatSpellId = -1;
        m_nLastForcePowerUsed = -1;
        m_nLastSpecialAttack = 0;
        m_nLastCombatFeatUsed = 0;
        GetCombatRound()->ClearAllAttacks();
        GetCombatRound()->RemoveAllActions();
        m_oidAttemptedAttackTarget = OBJECT_INVALID;
        m_oidAttackTarget = OBJECT_INVALID;
        m_oidAttemptedSpellTarget = OBJECT_INVALID;
        m_oidSpellTarget = OBJECT_INVALID;
        GetCombatRound()->m_oidRoundTarget = OBJECT_INVALID;

        CSWSCombatRound* pCombatRound = m_pcCombatRound;
        if (GetRoundStarted(pCombatRound))
        {
            CExoString sWarning;
            CExoString sTargetTag;
            CGameObject* pTarget = g_pAppManager->GetServerExoApp()->
                GetGameObject(pCombatRound->GetMasterID());
            if (pTarget != NULL && pTarget->AsSWSObject() != NULL)
            {
                sTargetTag = pTarget->AsSWSObject()->m_sTag;
                if (sTargetTag.m_sString == NULL || sTargetTag.m_sString[0] == 0)
                    sTargetTag = "NULL";
            }
            sWarning.Format("WARNING:  %x %s %d %d %d %d %x %s %x",
                GetId(), m_sTag.CStr(), pCombatRound->GetTimer(),
                pCombatRound->GetRoundLength(), pCombatRound->GetEngaged(),
                pCombatRound->GetMasterState(), pCombatRound->GetMasterID(),
                sTargetTag.CStr(), pTarget);
            m_pcCombatRound->EndCombatRound(FALSE);
        }
    }

    if (GetClientCreature() != NULL && nItemUseState == COMBAT_STATE_NOTIFY)
        GetClientCreature()->SetCombatState(bCombatState);
}
// PC 0x00514170 GOG 0x005141D0 Xbox 0x001891F0
void CSWSCreature::RecomputeAmbientAnimationState()
{
    if (GetDead() || GetIsPCDying() || GetDeadTemp())
    {
        if (m_nAmbientAnimationState != AMBIENT_STATE_DEAD_FRONT &&
            m_nAmbientAnimationState != AMBIENT_STATE_DEAD_BACK &&
            m_nAmbientAnimationState != AMBIENT_STATE_DEAD_PRONE)
        {
            SetAmbientAnimationState(AMBIENT_STATE_DEAD_FRONT);
        }
    }
    else if (m_nState == CSWSEffectListHandler::STATE_SLEEP)
        SetAmbientAnimationState(AMBIENT_STATE_SLEEP);
    else if (m_nState == CSWSEffectListHandler::STATE_STUN ||
             m_nState == CSWSEffectListHandler::STATE_MIND_TRICK ||
             m_nState == CSWSEffectListHandler::STATE_DROID_SCRAMBLE)
        SetAmbientAnimationState(AMBIENT_STATE_STUN);
    else if (m_nState == CSWSEffectListHandler::STATE_CHOKE)
        SetAmbientAnimationState(AMBIENT_STATE_CHOKE);
    else if (m_nState == CSWSEffectListHandler::STATE_FORCE_PUSH)
        SetAmbientAnimationState(AMBIENT_STATE_FORCE_PUSH);
    else if (m_nState == CSWSEffectListHandler::STATE_VARIANT_12)
        SetAmbientAnimationState(AMBIENT_STATE_10);
    else if (m_nState == CSWSEffectListHandler::STATE_FORCE_JUMP_TARGET)
        SetAmbientAnimationState(AMBIENT_STATE_FORCE_JUMP_TARGET);
    else if (m_nState == CSWSEffectListHandler::STATE_WHIRLWIND)
        SetAmbientAnimationState(AMBIENT_STATE_WHIRLWIND);
    else if (m_nState == CSWSEffectListHandler::STATE_HORRIFIED)
        SetAmbientAnimationState(AMBIENT_STATE_HORRIFIED);
    else if (m_nState == CSWSEffectListHandler::STATE_DROID_STUN)
        SetAmbientAnimationState(AMBIENT_STATE_DROID_STUN);
    else if (m_nState == CSWSEffectListHandler::STATE_HOLD)
        SetAmbientAnimationState(AMBIENT_STATE_HOLD);
    else if (m_nState == CSWSEffectListHandler::STATE_KNOCKDOWN)
        SetAmbientAnimationState(AMBIENT_STATE_KNOCKDOWN);
    else if (m_nState == CSWSEffectListHandler::STATE_CRUSH)
        SetAmbientAnimationState(AMBIENT_STATE_CRUSH);
    else
        SetAmbientAnimationState(AMBIENT_STATE_NORMAL);

    SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE);
}
// PC 0x00514340 GOG 0x005143A0 Xbox 0x001893C0
BOOL CSWSCreature::ToggleMode(unsigned char nMode)
{
    if (GetDead() || GetIsPCDying() || GetDeadTemp())
    {
        return FALSE;
    }

    if (nMode == MODE_STEALTH)
    {
        if (m_pStats->GetCanUseSkill(CSWRules::SKILL_STEALTH))
        {
            if (m_nStealthMode == STEALTH_MODE_ACTIVE)
            {
                SetActivity(ACTIVITY_STEALTH, FALSE, 0);
            }
            else if (m_bCombatState)
            {
                SendFeedbackMessage(FEEDBACK_CANNOT_STEALTH_IN_COMBAT, NULL);
            }
            else
            {
                SetActivity(ACTIVITY_STEALTH, TRUE, 0);
            }
        }
    }
    else if (nMode == MODE_PARRY)
    {
        if (m_nCombatMode == SWSOBJECT_COMBAT_MODE_PARRY)
            SetCombatMode(SWSOBJECT_COMBAT_MODE_NONE, TRUE);
        else
            SetCombatMode(SWSOBJECT_COMBAT_MODE_PARRY);
    }
    else if (nMode == MODE_POWER_ATTACK)
    {
        if (m_nCombatMode == SWSOBJECT_COMBAT_MODE_POWER_ATTACK)
            SetCombatMode(SWSOBJECT_COMBAT_MODE_NONE, TRUE);
        else
            SetCombatMode(SWSOBJECT_COMBAT_MODE_POWER_ATTACK);
    }
    else if (nMode == MODE_IMPROVED_POWER_ATTACK)
    {
        if (m_nCombatMode == SWSOBJECT_COMBAT_MODE_IMPROVED_POWER_ATTACK)
            SetCombatMode(SWSOBJECT_COMBAT_MODE_NONE, TRUE);
        else
            SetCombatMode(SWSOBJECT_COMBAT_MODE_IMPROVED_POWER_ATTACK);
    }
    else if (nMode == MODE_COUNTERSPELL)
    {
        if (m_nCombatMode == SWSOBJECT_COMBAT_MODE_COUNTERSPELL)
            SetCombatMode(SWSOBJECT_COMBAT_MODE_NONE, TRUE);
        else
            SetCombatMode(SWSOBJECT_COMBAT_MODE_COUNTERSPELL);
    }
    else if (nMode == MODE_FLURRY_OF_BLOWS)
    {
        if (m_nCombatMode == SWSOBJECT_COMBAT_MODE_FLURRY_OF_BLOWS)
            SetCombatMode(SWSOBJECT_COMBAT_MODE_NONE, TRUE);
        else
            SetCombatMode(SWSOBJECT_COMBAT_MODE_FLURRY_OF_BLOWS);
    }
    else if (nMode == MODE_RAPID_SHOT)
    {
        if (m_nCombatMode == SWSOBJECT_COMBAT_MODE_RAPID_SHOT)
            SetCombatMode(SWSOBJECT_COMBAT_MODE_NONE, TRUE);
        else
            SetCombatMode(SWSOBJECT_COMBAT_MODE_RAPID_SHOT);
    }
    return TRUE;
}

// Dead code: not in the PC executable
int CSWSCreature::ComputeTotalWeightCarried()
{
    return m_nEquippedWeight + GetItemRepository(TRUE)->CalculateContentsWeight();
}
// PC 0x00521A00 GOG 0x00521A60 Xbox 0x00196540
void CSWSCreature::UpdateAttributesOnEffect(CGameEffect* pEffect)
{
    int nAbility = -1;
    if (pEffect != NULL &&
        (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_ABILITY_INCREASE ||
         pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_ABILITY_DECREASE))
    {
        nAbility = pEffect->GetInteger(0);
    }

    if (nAbility == ABILITY_STRENGTH)
    {
        m_pStats->UpdateSTRModifier();
        m_bUpdateCombatInformation = TRUE;
    }
    if (nAbility == ABILITY_DEXTERITY)
    {
        m_pStats->UpdateDEXModifier();
        m_bUpdateCombatInformation = TRUE;
    }
    if (nAbility == ABILITY_CONSTITUTION)
    {
        GetIsPCDying();
        BOOL bWasDead = GetDead();
        BOOL bWasDeadTemp = GetDeadTemp();
        short nMaxHitPoints = GetMaxHitPoints();
        m_pStats->UpdateCONModifier();
        SetCurrentHitPoints(GetCurrentHitPoints(TRUE) - nMaxHitPoints + GetMaxHitPoints());
        if ((!bWasDead && GetDead()) || (!bWasDeadTemp && GetDeadTemp()))
        {
            CGameEffect* pDeath = new CGameEffect;
            pDeath->m_nType = CSWSEffectListHandler::EFFECT_DEATH;
            pDeath->m_nSubType =
                (pDeath->m_nSubType & ~CGameEffect::DURATION_MASK) |
                CGameEffect::DURATION_TYPE_INSTANTANEOUS;
            pDeath->SetCreator(pEffect->GetCreator());
            pDeath->SetInteger(1, 1);
            CServerAIMaster* pAIMaster = g_pAppManager->GetServerExoApp()->GetServerAIMaster();
            pAIMaster->AddEventDeltaTime(0, 0, pDeath->GetCreator(), GetId(),
                                         CServerAIMaster::EVENT_APPLY_EFFECT, pDeath);
        }
    }
    if (nAbility == ABILITY_INTELLIGENCE)
    {
        m_pStats->UpdateINTModifier();
        m_pStats->AdjustSpellUsesPerDay();
    }
    if (nAbility == ABILITY_WISDOM)
    {
        int nMaxForcePoints = GetMaxForcePoints();
        m_pStats->UpdateWISModifier();
        CSWSCreatureStats* pStats = m_pStats;
        int nForcePoints = pStats->m_nCurrentForcePoints;
        pStats->m_nCurrentForcePoints = nForcePoints - nMaxForcePoints + GetMaxForcePoints();
        m_pStats->AdjustSpellUsesPerDay();
    }
    if (nAbility == ABILITY_CHARISMA)
    {
        m_pStats->UpdateCHAModifier();
        m_pStats->AdjustSpellUsesPerDay();
    }
}
// PC 0x00521CE0 GOG 0x00521D40 Xbox 0x00196800
void CSWSCreature::ReadItemsFromGff(CResGFF* pRes, CResStruct* pStruct,
                                    BOOL bReadObjectIds, BOOL bLoadInventory,
                                    BOOL bLoadFromTemplate)
{
    CSWSItem* pItem;
    OBJECT_ID oidItem = OBJECT_INVALID;
    unsigned long nSlot;
    if (m_nCreatureSize == 0)
    {
        int nSizeCategory;
        g_pRules->Get2DArrays()->GetAppearance()->GetINTEntry(
            m_cAppearanceInfo.m_nAppearance,
            CTwoDimArrays::COL2DA_APPEARANCETABLE_SIZECATEGORY,
            &nSizeCategory);
        m_nCreatureSize = nSizeCategory;
    }

    CSWPartyTable* pPartyTable =
        g_pAppManager->GetServerExoApp()->GetPartyTable();
    BOOL bPartyRepository = FALSE;
    if (pPartyTable != NULL && pPartyTable->m_bInventoryDirty)
        bPartyRepository = TRUE;
    m_bForceEquipClothing = FALSE;

    CResList lstItems;
    CResStruct stItem;
    BOOL bSuccess;
    if (pRes->GetList(&lstItems, pStruct, "Equip_ItemList") == TRUE)
    {
        for (unsigned long i = 0; i < pRes->GetListCount(&lstItems); i++)
        {
            pRes->GetListElement(&stItem, &lstItems, i);
            if (bReadObjectIds)
                oidItem = pRes->ReadFieldDWORD(&stItem, "ObjectId", bSuccess,
                                               OBJECT_INVALID);

            if (g_pAppManager->GetServerExoApp()->GetGameObject(oidItem) == NULL)
            {
                pItem = new CSWSItem(oidItem);
                if (pItem == NULL)
                    continue;
                if (bLoadFromTemplate)
                {
                    CResRef cDefault("");
                    CResRef cTemplate = pRes->ReadFieldCResRef(
                        &stItem, "EquippedRes", bSuccess, cDefault);
                    if (!bSuccess || !pItem->LoadFromTemplate(cTemplate))
                    {
                        delete pItem;
                        pItem = NULL;
                    }
                    else
                    {
                        BOOL bDropable = pRes->ReadFieldBYTE(
                            &stItem, "Dropable", bSuccess);
                        pItem->SetDropable(bDropable);
                    }
                }
                else if (!pItem->LoadItem(pRes, &stItem))
                {
                    delete pItem;
                    pItem = NULL;
                }

                if (pItem != NULL)
                {
                    nSlot = pRes->GetElementType(&stItem);
                    pItem->SetPossessor(GetId(), bLoadInventory, FALSE,
                                        OBJECT_INVALID);
                    if (CanEquipItem(pItem, &nSlot, TRUE, TRUE, TRUE))
                        EquipItem(nSlot, pItem, TRUE, TRUE, FALSE);
                    else
                    {
                        if (nSlot == 2)
                            m_bForceEquipClothing = TRUE;
                        GetItemRepository(bPartyRepository)->AddItem(
                            &pItem, TRUE, FALSE, FALSE);
                    }
                }
            }
            else
            {
                pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
                if (pItem->GetPossessor() != GetId())
                    continue;
                nSlot = pRes->GetElementType(&stItem);
                pItem->SetPossessor(GetId(), bLoadInventory, FALSE,
                                    OBJECT_INVALID);
                if (CanEquipItem(pItem, &nSlot, TRUE, TRUE, TRUE))
                    EquipItem(nSlot, pItem, TRUE, TRUE, FALSE);
                else
                    GetItemRepository(TRUE)->AddItem(&pItem, TRUE, FALSE, TRUE);
            }
        }
    }

    if (pRes->GetList(&lstItems, pStruct, "ItemList") == TRUE)
    {
        for (unsigned long i = 0; i < pRes->GetListCount(&lstItems); i++)
        {
            pRes->GetListElement(&stItem, &lstItems, i);
            if (bReadObjectIds)
                oidItem = pRes->ReadFieldDWORD(&stItem, "ObjectId", bSuccess,
                                               OBJECT_INVALID);

            if (g_pAppManager->GetServerExoApp()->GetGameObject(oidItem) == NULL)
            {
                pItem = new CSWSItem(oidItem);
                if (pItem == NULL)
                    continue;
                if (bLoadFromTemplate)
                {
                    CResRef cDefault("");
                    CResRef cTemplate = pRes->ReadFieldCResRef(
                        &stItem, "InventoryRes", bSuccess, cDefault);
                    if (!bSuccess || !pItem->LoadFromTemplate(cTemplate))
                    {
                        delete pItem;
                        pItem = NULL;
                    }
                    else
                    {
                        BOOL bDropable = pRes->ReadFieldBYTE(
                            &stItem, "Dropable", bSuccess);
                        pItem->SetDropable(bDropable);
                    }
                }
                else if (!pItem->LoadItem(pRes, &stItem))
                {
                    delete pItem;
                    pItem = NULL;
                }

                if (pItem != NULL)
                {
                    if (GetItemRepository(TRUE)->AddItem(&pItem, FALSE, FALSE, TRUE) &&
                        pItem != NULL)
                        pItem->SetPossessor(GetId(), bLoadInventory, FALSE,
                                            OBJECT_INVALID);
                }
            }
            else
            {
                pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
                if (pItem->GetPossessor() != GetId())
                    continue;
                GetItemRepository(TRUE)->AddItem(&pItem, FALSE, FALSE, TRUE);
            }
        }
    }
}
// PC 0x00522340 GOG 0x005223A0 Xbox 0x00196E00
BOOL CSWSCreature::LoadCreature(CResGFF* pRes, CResStruct* pStruct, BOOL bIsSaveGame)
{
    BOOL bSuccess;
    m_oidArea = pRes->ReadFieldDWORD(pStruct, "AreaId", bSuccess);
    CSWSCreatureStats* pStats = m_pStats;
    if (pStats->ReadStatsFromGff(pRes, pStruct, &m_cAppearanceInfo) != 0)
        return FALSE;

    pRes->ReadFieldBYTE(pStruct, "DetectMode", bSuccess);
    SetActivity(ACTIVITY_DETECT, TRUE, 0);

    unsigned char nStealthMode =
        pRes->ReadFieldBYTE(pStruct, "StealthMode", bSuccess);
    SetActivity(ACTIVITY_STEALTH, nStealthMode, 0);

    m_nCreatureSize = pRes->ReadFieldINT(pStruct, "CreatureSize", bSuccess, 3);
    m_bDestroyable = pRes->ReadFieldBYTE(pStruct, "IsDestroyable", bSuccess, 1);
    m_bRaiseable = pRes->ReadFieldBYTE(pStruct, "IsRaiseable", bSuccess, 1);
    m_bDeadSelectable = pRes->ReadFieldBYTE(pStruct, "DeadSelectable", bSuccess, 1);
    m_nBonusForcePoints = pRes->ReadFieldINT(pStruct, "BonusForcePoints", bSuccess, 7);
    m_nAssignedPup = pRes->ReadFieldINT(pStruct, "AssignedPup", bSuccess, -1);
    m_bPlayerCreated = pRes->ReadFieldINT(pStruct, "PlayerCreated", bSuccess);

    unsigned char nAmbientState =
        pRes->ReadFieldBYTE(pStruct, "AmbientAnimState", bSuccess);
    if (nAmbientState == AMBIENT_STATE_DEAD_FRONT ||
        nAmbientState == AMBIENT_STATE_DEAD_BACK)
    {
        if (m_nAnimation == CREATURE_ANIMATION_LOOPING_PRONE || m_nAnimation == CREATURE_ANIMATION_WHIRLWIND ||
            m_nAnimation == CREATURE_ANIMATION_FORCE_PUSH)
            nAmbientState = AMBIENT_STATE_DEAD_PRONE;
    }
    m_nAmbientAnimationState = nAmbientState;

    SetAnimation(pRes->ReadFieldINT(pStruct, "Animation", bSuccess, ANIMATION_IDLE));

    BOOL bCreationScriptFired =
        pRes->ReadFieldBYTE(pStruct, "CreatnScrptFird", bSuccess);
    if (bSuccess == TRUE)
        m_bCreationScriptFired = bCreationScriptFired;
    else if (bIsSaveGame == TRUE)
        m_bCreationScriptFired = TRUE;

    ReadScriptsFromGff(pRes, pStruct);
    BOOL bLoadInventory = bIsSaveGame == FALSE;
    ReadItemsFromGff(pRes, pStruct, TRUE, bLoadInventory, FALSE);
    m_pStats->ReadSpellsFromGff(pRes, pStruct);

    m_bPMIsDisguised = pRes->ReadFieldBYTE(
        pStruct, "PM_IsDisguised", bSuccess);
    if (m_bPMIsDisguised)
        m_nPMAppearance = pRes->ReadFieldWORD(
            pStruct, "PM_Appearance", bSuccess);

    m_bListening = pRes->ReadFieldBYTE(pStruct, "Listening", bSuccess);
    LoadListenData(pRes, pStruct);
    m_bForceAlwaysUpdate = pRes->ReadFieldBYTE(pStruct, "ForceAlwaysUpdate", bSuccess);
    PostProcess();
    LoadFollowInfo(pRes, pStruct);
    LoadObjectState(pRes, pStruct);
    return TRUE;
}
// PC 0x00522670 GOG 0x005226D0 Xbox 0x00197130
BOOL CSWSCreature::SaveCreature(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bWasInParty = m_bInParty;
    BOOL bInParty = FALSE;
    SetInParty(bInParty, TRUE);
    m_pStats->SaveStats(pRes, pStruct);
    pRes->WriteFieldBYTE(pStruct, m_nDetectMode, "DetectMode");
    pRes->WriteFieldBYTE(pStruct, m_nStealthMode, "StealthMode");
    pRes->WriteFieldINT(pStruct, m_nCreatureSize, "CreatureSize");
    pRes->WriteFieldBYTE(pStruct, m_bDestroyable, "IsDestroyable");
    pRes->WriteFieldBYTE(pStruct, m_bRaiseable, "IsRaiseable");
    pRes->WriteFieldBYTE(pStruct, m_bDeadSelectable, "DeadSelectable");

    {
        CResRef cScript(m_sScripts[0]);
        pRes->WriteFieldCResRef(pStruct, cScript, "ScriptHeartbeat");
    }
    {
        CResRef cScript(m_sScripts[1]);
        pRes->WriteFieldCResRef(pStruct, cScript, "ScriptOnNotice");
    }
    {
        CResRef cScript(m_sScripts[2]);
        pRes->WriteFieldCResRef(pStruct, cScript, "ScriptSpellAt");
    }
    {
        CResRef cScript(m_sScripts[3]);
        pRes->WriteFieldCResRef(pStruct, cScript, "ScriptAttacked");
    }
    {
        CResRef cScript(m_sScripts[4]);
        pRes->WriteFieldCResRef(pStruct, cScript, "ScriptDamaged");
    }
    {
        CResRef cScript(m_sScripts[5]);
        pRes->WriteFieldCResRef(pStruct, cScript, "ScriptDisturbed");
    }
    {
        CResRef cScript(m_sScripts[6]);
        pRes->WriteFieldCResRef(pStruct, cScript, "ScriptEndRound");
    }
    {
        CResRef cScript(m_sScripts[7]);
        pRes->WriteFieldCResRef(pStruct, cScript, "ScriptDialogue");
    }
    {
        CResRef cScript(m_sScripts[8]);
        pRes->WriteFieldCResRef(pStruct, cScript, "ScriptSpawn");
    }
    {
        CResRef cScript(m_sScripts[9]);
        pRes->WriteFieldCResRef(pStruct, cScript, "ScriptRested");
    }
    {
        CResRef cScript(m_sScripts[10]);
        pRes->WriteFieldCResRef(pStruct, cScript, "ScriptDeath");
    }
    {
        CResRef cScript(m_sScripts[11]);
        pRes->WriteFieldCResRef(pStruct, cScript, "ScriptUserDefine");
    }
    {
        CResRef cScript(m_sScripts[12]);
        pRes->WriteFieldCResRef(pStruct, cScript, "ScriptOnBlocked");
    }
    {
        CResRef cScript(m_sScripts[13]);
        pRes->WriteFieldCResRef(pStruct, cScript, "ScriptEndDialogue");
    }

    CResList lstItems;
    CResStruct stItem;
    pRes->AddList(&lstItems, pStruct, "Equip_ItemList");
    unsigned long nSlot = 1;
    for (int i = 0; i < CSWInventory::TOTAL_SLOT_COUNT; i++)
    {
        CSWSItem* pItem = m_pInventory->GetItemInSlot(nSlot);
        if (pItem != NULL)
        {
            pRes->AddListElement(&stItem, &lstItems, nSlot);
            pRes->WriteFieldDWORD(&stItem, pItem->GetId(), "ObjectId");
            pItem->SaveItem(pRes, &stItem);
        }
        nSlot *= 2;
    }

    pRes->AddList(&lstItems, pStruct, "ItemList");
    for (unsigned long i = 0; i < GetItemRepository(TRUE)->GetNumItems(); i++)
    {
        CSWSItem* pItem = GetItemRepository(TRUE)->ItemListGetItem(i);
        pRes->AddListElement(&stItem, &lstItems, 0);
        pRes->WriteFieldDWORD(&stItem, pItem->GetId(), "ObjectId");
        pItem->SaveItem(pRes, &stItem);
    }

    CResList lstPerception;
    CResStruct stPerception;
    pRes->AddList(&lstPerception, pStruct, "PerceptionList");
    for (int i = 0; i < m_lstVisibilityList.num; i++)
    {
        CSWVisibilityNode* pNode = m_lstVisibilityList[i];
        if (pNode != NULL)
        {
            pRes->AddListElement(&stPerception, &lstPerception, 0);
            pRes->WriteFieldDWORD(&stPerception, pNode->m_oidObject,
                                  "ObjectId");
            unsigned char nPerception =
                pNode->m_bSeen | (pNode->m_bHeard << 1) |
                (pNode->m_nSanctuary << 2) | (pNode->m_bInvisible << 1);
            pRes->WriteFieldBYTE(&stPerception, nPerception,
                                 "PerceptionData");
        }
    }

    CResStruct stCombatRound;
    pRes->AddStructToStruct(&stCombatRound, pStruct, "CombatRoundData", COMBAT_ROUND_STRUCT_ID);
    if (m_pcCombatRound->m_bRoundStarted == TRUE)
        m_pcCombatRound->SaveCombatRound(pRes, &stCombatRound);

    pRes->WriteFieldDWORD(pStruct, m_oidArea, "AreaId");
    pRes->WriteFieldBYTE(pStruct, m_nAmbientAnimationState, "AmbientAnimState");
    pRes->WriteFieldINT(pStruct, m_nAnimation, "Animation");
    pRes->WriteFieldBYTE(pStruct, m_bCreationScriptFired, "CreatnScrptFird");
    pRes->WriteFieldBYTE(pStruct, m_bPMIsDisguised, "PM_IsDisguised");
    if (m_bPMIsDisguised == TRUE)
        pRes->WriteFieldWORD(pStruct, m_nPMAppearance, "PM_Appearance");
    pRes->WriteFieldBYTE(pStruct, m_bListening, "Listening");
    SaveListenData(pRes, pStruct);
    pRes->WriteFieldBYTE(pStruct, m_bForceAlwaysUpdate, "ForceAlwaysUpdate");
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fX, "XPosition");
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fY, "YPosition");
    pRes->WriteFieldFLOAT(pStruct, m_vPosition.m_fZ, "ZPosition");
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.m_fX, "XOrientation");
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.m_fY, "YOrientation");
    pRes->WriteFieldFLOAT(pStruct, m_vOrientation.m_fZ, "ZOrientation");
    pRes->WriteFieldINT(pStruct, m_nJoiningXP, "JoiningXP");
    pRes->WriteFieldINT(pStruct, m_nBonusForcePoints, "BonusForcePoints");
    pRes->WriteFieldINT(pStruct, m_nAssignedPup, "AssignedPup");
    pRes->WriteFieldINT(pStruct, m_bPlayerCreated, "PlayerCreated");
    SetInParty(bWasInParty, TRUE);

    SaveFollowInfo(pRes, pStruct);
    SaveObjectState(pRes, pStruct);
    return TRUE;
}
// PC 0x00526540 GOG 0x005265A0 Xbox 0x0019AC10
BOOL CSWSCreature::DoStealthDetection(CSWSCreature* pCreature, BOOL bCheckSpot,
                                      BOOL* pbSpotDetected,
                                      BOOL* pbListenDetected, BOOL bInvisible)
{
    BOOL bSpotDetected;
    CSWSArea* pArea;
    BOOL bListenDetected;

    bSpotDetected = FALSE;
    if (pCreature == NULL)
    {
        *pbSpotDetected = FALSE;
        *pbListenDetected = FALSE;
        return FALSE;
    }
    pArea = pCreature->GetArea();
    if (pArea != GetArea())
    {
        *pbSpotDetected = FALSE;
        *pbListenDetected = FALSE;
        return FALSE;
    }
    bListenDetected = DoListenDetection(pCreature, bInvisible);
    if (bCheckSpot)
    {
        bSpotDetected = DoSpotDetection(pCreature, bInvisible);
    }
    *pbListenDetected = bListenDetected;
    *pbSpotDetected = bSpotDetected;
    return bSpotDetected || bListenDetected;
}
// PC 0x00522D20 GOG 0x00522D80 Xbox 0x00197820
BOOL CSWSCreature::DoListenDetection(CSWSCreature* pCreature, BOOL bInvisible)
{
    Vector vHit1(0.0f, 0.0f, 0.0f);
    Vector vHit2(0.0f, 0.0f, 0.0f);
    int nCheck = 0;
    BOOL bDetected = TRUE;
    if (pCreature->m_bSilent)
        return FALSE;
    Vector vPosition = m_vPosition;
    Vector vTarget = pCreature->m_vPosition;
    vPosition.m_fZ += 1.5f;
    vTarget.m_fZ += 1.5f;
    Vector vDelta = vPosition - vTarget;
    if (bInvisible || GetBlind())
    {
        float fAttackRange = MaxAttackRange(pCreature->GetId());
        if (vDelta * vDelta > fAttackRange * fAttackRange)
            return FALSE;
        CSWVisibilityNode* pVisible = GetVisibleListElement(pCreature->GetId());
        if (pVisible != NULL && pVisible->m_nSanctuary == CSWVisibilityNode::SANCTUARY_SAVE_FAILED)
            return FALSE;
    }
    float fRange = GetListenCheckDistance();
    if (vDelta * vDelta > fRange * fRange)
        return FALSE;
    OBJECT_ID oidHit1;
    OBJECT_ID oidHit2;
    CSWSArea* pArea = GetArea();
    pArea->ClearLineOfSight(vPosition, vTarget, &vHit1, &oidHit1,
                                OBJECT_INVALID, OBJECT_INVALID, FALSE, FALSE);
    pArea->ClearLineOfSight(vTarget, vPosition, &vHit2, &oidHit2,
                                OBJECT_INVALID, OBJECT_INVALID, FALSE, FALSE);
    float fObstruction;
    if (oidHit1 == oidHit2)
    {
        if (oidHit1 != OBJECT_INVALID && oidHit2 != OBJECT_INVALID)
            fObstruction = 0.4f * 0.4f;
        else
            fObstruction = (vHit2 - vHit1) * (vHit2 - vHit1);
    }
    else
    {
        if (oidHit1 != OBJECT_INVALID)
        {
            CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidHit1);
            if (pObject != NULL && pObject->AsSWSObject() != NULL)
                vHit1 = pObject->AsSWSObject()->m_vPosition;
        }
        if (oidHit2 != OBJECT_INVALID)
        {

            CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidHit1);
            if (pObject != NULL && pObject->AsSWSObject() != NULL)
                vHit2 = pObject->AsSWSObject()->m_vPosition;
        }
        fObstruction = (vHit2 - vHit1) * (vHit2 - vHit1);
    }
    if (fObstruction > 0.0f)
    {
        if ((pArea->m_nFlags & CSWArea::AREA_FLAG_INTERIOR) || (pArea->m_nFlags & CSWArea::AREA_FLAG_UNDERGROUND))
        {
            CPathfindInformation* pInfo = pArea->m_pAreaPathfindInformation;
            pInfo->SetNewPointStartX(m_vPosition.m_fX);
            pInfo->SetNewPointStartY(m_vPosition.m_fY);
            pInfo->SetNewPointEndX(pCreature->m_vPosition.m_fX);
            pInfo->SetNewPointEndY(pCreature->m_vPosition.m_fY);
            if (pArea->PlotSoundPath(pInfo) == TRUE)
                nCheck = -2;
            else
                return FALSE;
        }
        else
            nCheck = -5 * (int)sqrt(fObstruction);
    }
    if (pCreature->GetStats()->GetSkillRank(
            CSWSkill::SKILL_STEALTH, AsSWSObject()) == 0 ||
        pCreature->m_nStealthMode == 0)
        return TRUE;
    if (pCreature->m_nStealthMode == STEALTH_MODE_ACTIVE)
    {
        nCheck -= pCreature->GetStats()->GetSkillRank(CSWSkill::SKILL_STEALTH, AsSWSObject());
        nCheck -= pCreature->m_nMoveSilentlyCheckRoll;
    }
    if (GetDetectMode() == DETECT_MODE_ACTIVE || GetDetectMode() == DETECT_MODE_AUTOMATIC)
        nCheck += GetStats()->GetSkillRank(CSWSkill::SKILL_AWARENESS,
                                          pCreature->AsSWSObject());
    else
        nCheck += GetStats()->GetSkillRank(CSWSkill::SKILL_AWARENESS,
                                          pCreature->AsSWSObject()) / 2;
    unsigned char nListenRoll = m_nListenCheckRoll;
    nCheck += pArea->m_nModListenCheck + nListenRoll;
    CSWCCreature* pClientCreature = GetClientCreature();
    if (GetStats()->GetIsPC() && pClientCreature != NULL &&
        GetMode(pClientCreature) == CSWCCreature::MODE_SWDRIVE)
    {
        if (pClientCreature->m_bDriveRunning)
            nCheck -= 5;
    }
    else if (m_bRun)
        nCheck -= 5;
    if (m_bCombatState)
        nCheck -= 10;
    if (pCreature->AnimationStationary(pCreature->GetAnimation()))
        nCheck -= 5;
    if (AnimationStationary(GetAnimation()))
        nCheck += 5;
    nCheck += (int)(magnitude(m_vPosition - pCreature->m_vPosition) * -0.333333343f);
    if (pCreature->m_nCreatureSize == 1)
        nCheck -= 8;
    else if (pCreature->m_nCreatureSize == 2)
        nCheck -= 4;
    else if (pCreature->m_nCreatureSize == 4)
        nCheck += 4;
    else if (pCreature->m_nCreatureSize == 5)
        nCheck += 8;
    nCheck += GetStats()->GetFavoredEnemyBonus(pCreature);
    if (bDetected == TRUE)
    {
        if (nCheck <= 0)
            bDetected = FALSE;
    }
    return bDetected;
}
// PC 0x0051D7A0 GOG 0x0051D800 Xbox 0x00192380
void CSWSCreature::BroadcastSpellCast(unsigned long nSpell, int nCastResult,
    unsigned char nClass, unsigned short nFeat, OBJECT_ID oidTarget)
{
    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpell);
    CSWSArea* pArea = GetArea();
    if (pArea != NULL)
    {
        CExoArrayList<OBJECT_ID>* pObjects = &pArea->m_aGameObjects;
        if (pObjects != NULL)
        {
            m_lstCreatureRequests.SetSize(0);
            CSWCCMessageData* pMessageData = new CSWCCMessageData;
            pMessageData->SetObjectID(CSWCCMessageData::SPELL_DATA_CASTER, m_nId);
            pMessageData->SetObjectID(CSWCCMessageData::SPELL_DATA_ITEM, OBJECT_INVALID);
            pMessageData->SetObjectID(CSWCCMessageData::SPELL_DATA_TARGET, oidTarget);
            pMessageData->SetInteger(CSWCCMessageData::SPELL_DATA_SPELL, nSpell);
            pMessageData->SetInteger(CSWCCMessageData::SPELL_DATA_CAST,
                CSWCCMessageData::SPELL_DATA_CAST_STARTED);
            for (int nObject = 0; nObject < pObjects->num; nObject++)
            {
                CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()
                    ->GetCreatureByGameObjectID((*pObjects)[nObject]);
                if (pCreature != NULL)
                {
                    Vector vDifference = pCreature->m_vPosition - m_vPosition;
                    float fRange = g_pRules->m_afPrimaryRange[CSWRules::RANGE_LONG];
                    if (!(vDifference * vDifference > fRange * fRange))
                    {
                        if (pSpell->m_nUserType == CSWSpell::USER_TYPE_FORCE_POWER &&
                            pSpell->m_nAltMessage == 0)
                        {
                            CSWVisibilityNode* pVisible = pCreature->GetVisibleListElement(GetId());
                            if (pVisible == NULL || !pVisible->m_bSeen)
                                continue;
                        }
                        else
                        {
                            m_lstCreatureRequests.Add(pCreature->GetId());
                        }
                    }
                }
            }
            delete pMessageData;
        }
    }
}
// PC 0x0051D9A0 GOG 0x0051DA00 Xbox 0x00192560
void CSWSCreature::BroadcastCombatStateToParty(OBJECT_ID oidTarget)
{
    CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()
        ->GetCreatureByGameObjectID(oidTarget);
    OBJECT_ID oidAttackTarget = OBJECT_INVALID;
    OBJECT_ID oidSpellTarget = OBJECT_INVALID;
    if (pTarget != NULL)
    {
        oidAttackTarget = pTarget->m_oidAttemptedAttackTarget;
        oidSpellTarget = pTarget->m_oidAttemptedSpellTarget;
    }

    if (GetReputation(oidTarget, FALSE) <= MAX_HOSTILE_REPUTATION ||
        oidTarget == GetId())
    {
        if (oidAttackTarget == GetId() || oidSpellTarget == GetId())
            SetCombatState(TRUE, COMBAT_STATE_NOTIFY);
        else
            SetCombatState(TRUE, COMBAT_STATE_EQUIPMENT);
    }

    if (!m_bPlotObject)
    {
        OBJECT_ID* pMembers;
        GetFaction()->GetMemberList(&pMembers);
        for (int nMember = 0; nMember < GetFaction()->GetMemberCount(); nMember++)
        {
            CGameObject* pGameObject = g_pAppManager->GetServerExoApp()
                ->GetGameObject(pMembers[nMember]);
            if (pGameObject != NULL && pGameObject->AsSWSObject() != NULL)
            {
                CSWSObject* pObject = pGameObject->AsSWSObject();
                Vector vDifference = m_vPosition - pObject->m_vPosition;
                float fDistance = 0.0f;
                if (GetInParty())
                    fDistance = NWSCREATURE_COMBAT_STATE_PARTY_RANGE;
                else if (pObject->AsSWSCreature() != NULL)
                    fDistance = pObject->AsSWSCreature()->GetSpotCheckDistance();
                else
                {
                    CExoString sColumn("PrimaryRange");
                    CTwoDimArrays* pArrays = g_pRules->m_p2DArrays;
                    EXOXBOXASSERT(pArrays->m_pRanges);
                    C2DA* pRanges = pArrays->m_pRanges;
                    pRanges->GetFLOATEntry(CTwoDimArrays::RANGES_COMBAT_BROADCAST_ROW,
                        sColumn, &fDistance);
                }

                if ((vDifference * vDifference <= fDistance * fDistance || m_bForceAlwaysUpdate) &&
                    pObject->AsSWSCreature()->GetReputation(oidTarget, FALSE) <=
                        MAX_HOSTILE_REPUTATION)
                {
                    if (oidAttackTarget == pObject->GetId() ||
                        oidSpellTarget == pObject->GetId())
                        pObject->AsSWSCreature()->SetCombatState(TRUE, COMBAT_STATE_NOTIFY);
                    else
                        pObject->AsSWSCreature()->SetCombatState(TRUE, COMBAT_STATE_EQUIPMENT);
                    pObject->AsSWSCreature()->SetExcitedState(
                        CTwoDimArrays::EXCITED_DURATION_COMBAT_ROW);
                }
            }
        }
    }
}
// PC 0x0051DC10 GOG 0x0051DC70 Xbox 0x001927E0
BOOL CSWSCreature::UseSkill(unsigned char nSkill, unsigned char nSubSkill,
                         OBJECT_ID oidTarget, const Vector& vTarget,
                         OBJECT_ID oidArea, OBJECT_ID oidItemUsed,
                         int nActivePropertyIndex)
{
    CGameObject* pObject;
    if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
            oidTarget, &pObject) != CGameObjectArray::SUCCESS && equal(vTarget, Vector()))
        return TRUE;

    if (!m_pStats->GetCanUseSkill(nSkill))
    {
        SendFeedbackMessage(FEEDBACK_CANNOT_USE_SKILL, NULL);
        return FALSE;
    }
    if (pObject != NULL && pObject->AsSWSCreature() != NULL &&
        g_pRules->m_lstSkills[nSkill].m_bHostileSkill &&
        GetAIStateReputation(oidTarget) == AI_STATE_REPUTATION_FRIEND)
    {
        SendFeedbackMessage(FEEDBACK_CANNOT_ATTACK_FRIEND, NULL);
        return FALSE;
    }

    switch (nSkill)
    {
    case CSWRules::SKILL_DEMOLITIONS:
        if (nSubSkill == CSWSkill::SUBSKILL_FLAGTRAP)
            AddMineActions(oidTarget, ACTION_FLAG_MINE, OBJECT_INVALID, vTarget, oidArea);
        else if (nSubSkill == CSWSkill::SUBSKILL_RECOVERTRAP)
            AddMineActions(oidTarget, ACTION_RECOVER_MINE, OBJECT_INVALID, vTarget, oidArea);
        else if (nSubSkill == CSWSkill::SUBSKILL_EXAMINETRAP)
            AddMineActions(oidTarget, ACTION_EXAMINE_MINE, OBJECT_INVALID, vTarget, oidArea);
        else
            AddMineActions(oidTarget, ACTION_DISARM_MINE, OBJECT_INVALID, vTarget, oidArea);
        break;
    case CSWRules::SKILL_TREAT_INJURY:
        AddHealActions(oidTarget, oidItemUsed, nActivePropertyIndex);
        break;
    case CSWRules::SKILL_STEALTH:
        if (m_pStats->GetCanUseSkill(CSWRules::SKILL_STEALTH))
            ToggleMode(MODE_STEALTH);
        break;
    case CSWRules::SKILL_SECURITY:
        ActionManager(CSWSCreature::ACTION_MANAGER_DIALOG);
        AddUnlockObjectAction(oidTarget, oidItemUsed, nActivePropertyIndex);
        break;
    case CSWRules::SKILL_AWARENESS:
        ToggleMode(0);
        break;
    }
    return TRUE;
}
// PC 0x0051DEA0 GOG 0x0051DF00 Xbox 0x00192BC0
BOOL CSWSCreature::UseItem(OBJECT_ID oidItem, unsigned char nItemProperty,
                           unsigned char nItemOption, OBJECT_ID oidTarget,
                           const Vector& vTarget, OBJECT_ID oidArea,
                           BOOL bItemOption)
{
    BOOL bTargetLocation = FALSE;
    CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
    CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pItem == NULL)
        return FALSE;
    if (!CanUseItem(pItem, FALSE, FALSE))
        return FALSE;
    CSWItemProperty* pProperty = pItem->GetActiveProperty(nItemProperty);
    if (pProperty == NULL)
        return FALSE;
    BOOL bResult = FALSE;
    {
        if ((pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
             (pItem->m_nUpgrades & (1 << pProperty->m_nUpgradeType))) &&
            pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM)
        {
            if ((unsigned char)pProperty->m_bUseable)
            {
                if (pTarget != NULL && pTarget->AsSWSCreature() != NULL)
                {
                    CSWVisibilityNode* pVisible = GetVisibleListElement(oidTarget);
                    if (pVisible != NULL &&
                        pVisible->m_nSanctuary == CSWVisibilityNode::SANCTUARY_SAVE_FAILED)
                        return ACTION_COMPLETE;
                }
                CSWBaseItem* pBaseItem = g_pRules->GetBaseItemArray()
                    ->GetBaseItem(pItem->GetBaseItemType());
                if (oidTarget == OBJECT_INVALID)
                    bTargetLocation = TRUE;
                bResult = AddItemCastSpellActions(oidItem, nItemProperty, nItemOption,
                    vTarget, oidTarget, bItemOption, bTargetLocation,
                    m_bCombatState && GetNodeById(ACTION_PHYSICAL_ATTACKS) != NULL,
                    FALSE);
            }
        }
        else if (pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_SECURITY_SPIKE)
            bResult = UseSkill(CSWRules::SKILL_SECURITY, 0, oidTarget, vTarget,
                               oidArea, oidItem, nItemProperty);
        else if (pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_TRAP)
            bResult = AddMineActions(pItem->GetId(), ACTION_SET_MINE,
                                     oidTarget, vTarget, oidArea);
    }
    if (m_bInParty)
    {
        CSWPartyTable* pPartyTable = g_pAppManager->GetServerExoApp()->GetPartyTable();
        if (pPartyTable != NULL)
        {
            BOOL bViolation = FALSE;
            if (pPartyTable->m_nForfeitConditions & FORFEIT_NO_ITEMS)
            {
                pPartyTable->m_nForfeitViolation = FORFEIT_NO_ITEMS;
                bViolation = TRUE;
            }
            else if ((pPartyTable->m_nForfeitConditions & FORFEIT_NO_ITEM_BUT_SHIELD) &&
                     pItem->GetBaseItem()->m_nItemType != CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_20)
            {
                pPartyTable->m_nForfeitViolation = FORFEIT_NO_ITEM_BUT_SHIELD;
                bViolation = TRUE;
            }
            if (bViolation)
            {
                CSWSArea* pArea = GetArea();
                if (pArea != NULL)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_USER_DEFINED_EVENT;
                    pEvent->SetInteger(0, USER_DEFINED_EVENT_FORFEIT_VIOLATION);
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, pArea->GetId(), pArea->GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT,
                        pEvent);
                }
            }
        }
    }
    return bResult;
}

// Dead code: not in the PC executable
void CSWSCreature::RestoreItemProperties()
{
    for (int nSlot = 0; nSlot < CSWInventory::TOTAL_SLOT_COUNT; nSlot++)
    {
        CSWSItem* pItem = m_pInventory->GetItemInSlot(1 << nSlot);
        if (pItem != NULL)
        {
            pItem->RestoreUsedActiveProperties(FALSE);
            pItem->UpdateUsedActiveProperties();
        }
    }

    CItemRepository* pRepository = GetItemRepository(TRUE);
    while (pRepository->GetNumItems() != 0)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(0);
        if (pItem != NULL)
        {
            pItem->RestoreUsedActiveProperties(FALSE);
            pItem->UpdateUsedActiveProperties();
        }
    }
}
// PC 0x0051E270 GOG 0x0051E2D0 Xbox 0x00192F70
void CSWSCreature::GetNearestObjects(float fHostileRange, float fRange,
                                     CExoArrayList<OBJECT_ID>& aForward,
                                     CExoArrayList<OBJECT_ID>& aNearest)
{
    int nIndex = 0;
    CSWSArea* pArea = GetArea();
    for (nIndex = 0; nIndex < pArea->m_aGameObjects.num; nIndex++)
    {
        if (pArea->m_aGameObjects[nIndex] == GetId())
            break;
    }
    aNearest.SetSize(0);
    if (nIndex >= pArea->m_aGameObjects.num)
        return;

    CExoArrayList<float> aAngles;
    CExoArrayList<float> aNearestDistances;
    CExoArrayList<float> aForwardDistances;
    Vector vDelta;
    BOOL bHostile;
    float fAngle;
    float fDistanceSquared;
    Vector vFacing = normalize(m_vOrientation);
    Vector vViewOrigin = vFacing * -NWSCREATURE_NEAREST_VIEW_ORIGIN_OFFSET + m_vPosition;
    float fFacing = Yaw(vFacing);
    BOOL bLeft = TRUE;
    BOOL bRight = TRUE;
    for (int nOffset = 1; bLeft || bRight; nOffset++)
    {
        if (bLeft)
        {
            if (nIndex - nOffset >= 0)
            {
                OBJECT_ID oidObject = pArea->m_aGameObjects[nIndex - nOffset];
                if (oidObject != GetId())
                {
                    CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidObject);
                    if (ValidNearestObjectType(pObject, bHostile))
                    {
                        vDelta = pObject->AsSWSObject()->m_vPosition - m_vPosition;
                        fDistanceSquared = vDelta * vDelta;
                        float fObjectRange = bHostile ? fHostileRange : fRange;
                        if (fDistanceSquared < fObjectRange * fObjectRange)
                        {
                            fAngle = Yaw(vDelta) - fFacing;
                            while (fAngle < 0.0f)
                                fAngle += 360.0f;
                            while (fAngle > 359.0f)
                                fAngle -= 360.0f;
                            int nInsert = 0;
                            while (nInsert < aAngles.num)
                            {
                                if (fAngle < aAngles[nInsert])
                                    break;
                                nInsert++;
                            }
                            if (nInsert < aAngles.num)
                            {
                                aAngles.Insert(fAngle, nInsert);
                                aNearestDistances.Insert(fDistanceSquared, nInsert);
                                aNearest.Insert(oidObject, nInsert);
                            }
                            else
                            {
                                aAngles.Add(fAngle);
                                aNearestDistances.Add(fDistanceSquared);
                                aNearest.Add(oidObject);
                            }
                            if (vDelta * m_vOrientation >= 0.0f)
                            {
                                vDelta = pObject->AsSWSObject()->m_vPosition - vViewOrigin;
                                vDelta.Normalize();
                                if (vDelta * m_vOrientation > NWSCREATURE_NEAREST_FRONT_DOT)
                                {
                                    int nForwardInsert;
                                    for (nForwardInsert = 0; nForwardInsert < aForwardDistances.num; nForwardInsert++)
                                    {
                                        if (fDistanceSquared < aForwardDistances[nForwardInsert])
                                            break;
                                    }
                                    if (nForwardInsert < aForwardDistances.num)
                                    {
                                        aForwardDistances.Insert(fDistanceSquared, nForwardInsert);
                                        aForward.Insert(oidObject, nForwardInsert);
                                    }
                                    else
                                    {
                                        aForwardDistances.Add(fDistanceSquared);
                                        aForward.Add(oidObject);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            else
                bLeft = FALSE;
        }
        if (bRight)
        {
            if (nIndex + nOffset < pArea->m_aGameObjects.num)
            {
                OBJECT_ID oidObject = pArea->m_aGameObjects[nIndex + nOffset];
                if (oidObject != GetId())
                {
                    CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidObject);
                    if (ValidNearestObjectType(pObject, bHostile))
                    {
                        vDelta = pObject->AsSWSObject()->m_vPosition - m_vPosition;
                        fDistanceSquared = vDelta * vDelta;
                        float fObjectRange = bHostile ? fHostileRange : fRange;
                        if (fDistanceSquared < fObjectRange * fObjectRange)
                        {
                            fAngle = Yaw(vDelta) - fFacing;
                            while (fAngle < 0.0f)
                                fAngle += 360.0f;
                            while (fAngle > 359.0f)
                                fAngle -= 360.0f;
                            int nInsert = 0;
                            while (nInsert < aAngles.num)
                            {
                                if (fAngle < aAngles[nInsert])
                                    break;
                                nInsert++;
                            }
                            if (nInsert < aAngles.num)
                            {
                                aAngles.Insert(fAngle, nInsert);
                                aNearestDistances.Insert(fDistanceSquared, nInsert);
                                aNearest.Insert(oidObject, nInsert);
                            }
                            else
                            {
                                aAngles.Add(fAngle);
                                aNearestDistances.Add(fDistanceSquared);
                                aNearest.Add(oidObject);
                            }
                            if (vDelta * m_vOrientation >= 0.0f)
                            {
                                vDelta = pObject->AsSWSObject()->m_vPosition - vViewOrigin;
                                vDelta.Normalize();
                                if (vDelta * m_vOrientation > NWSCREATURE_NEAREST_FRONT_DOT)
                                {
                                    int nForwardInsert;
                                    for (nForwardInsert = 0; nForwardInsert < aForwardDistances.num; nForwardInsert++)
                                    {
                                        if (fDistanceSquared < aForwardDistances[nForwardInsert])
                                            break;
                                    }
                                    if (nForwardInsert < aForwardDistances.num)
                                    {
                                        aForwardDistances.Insert(fDistanceSquared, nForwardInsert);
                                        aForward.Insert(oidObject, nForwardInsert);
                                    }
                                    else
                                    {
                                        aForwardDistances.Add(fDistanceSquared);
                                        aForward.Add(oidObject);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            else
                bRight = FALSE;
        }
    }
}
// PC 0x00514520 GOG 0x00514580 Xbox 0x001895A0
BOOL CSWSCreature::ValidNearestObjectType(CGameObject* pObject, BOOL& bHostile)
{
    if (pObject == NULL)
        return FALSE;

    BOOL bValid = FALSE;
    bHostile = FALSE;
    switch (pObject->m_nObjectType)
    {
    case SW_OBJECT_TYPE_CREATURE:
        {
            CSWSCreature* pCreature = pObject->AsSWSCreature();
            if (pCreature->GetDead() || pCreature->GetDeadTemp())
                break;
            CSWVisibilityNode* pNode = GetVisibleListElement(pCreature->GetId());
            if (pNode != NULL && pNode->m_bSeen)
                bValid = TRUE;
            else if (DoSpotDetection(pCreature, FALSE))
                bValid = TRUE;
            if (bValid)
            {
                if (GetAIStateReputation(pCreature->GetId()) == AI_STATE_REPUTATION_ENEMY)
                    bHostile = TRUE;
            }
        }
        break;
    case SW_OBJECT_TYPE_PLACEABLE:
        {
            CSWSPlaceable* pPlaceable = pObject->AsSWSPlaceable();
            if (pPlaceable == NULL || !pPlaceable->m_bUseable)
                break;
            bHostile = pPlaceable->m_bHostile &&
                pPlaceable->GetReputation(m_nId, FALSE) <= MAX_HOSTILE_REPUTATION;
            bValid = TRUE;
        }
        break;
    case SW_OBJECT_TYPE_DOOR:
        {
            CSWSDoor* pDoor = pObject->AsSWSDoor();
            if (pDoor == NULL || pDoor->m_nOpenState || pDoor->m_bStatic)
                break;
            bValid = TRUE;
        }
        break;
    case SW_OBJECT_TYPE_TRIGGER:
        {
            CSWSTrigger* pTrigger = pObject->AsSWSTrigger();
            if (pTrigger == NULL || !pTrigger->m_bTrap)
                break;
            if (!pTrigger->m_poidCreatures.Contains(m_nId) &&
                pTrigger->GetReputation(m_nId, FALSE) < MIN_FRIENDLY_REPUTATION &&
                pTrigger->GetFactionId() != m_pStats->m_nFactionId)
                break;
            bValid = TRUE;
        }
        break;
    default:
        bValid = FALSE;
        break;
    }
    return bValid;
}
// PC 0x005146D0 GOG 0x00514730 Xbox 0x00189750
OBJECT_ID CSWSCreature::GetNearestEnemy(float fRange, OBJECT_ID oidExclude,
                                           OBJECT_ID oidRelativeTo)
{
    CSWSArea* pArea = GetArea();
    if (pArea == NULL)
        return OBJECT_INVALID;

    int nIndex;
    for (nIndex = 0; nIndex < pArea->m_aGameObjects.num; nIndex++)
    {
        if (pArea->m_aGameObjects[nIndex] == GetId())
            break;
    }
    if (nIndex >= pArea->m_aGameObjects.num)
        return OBJECT_INVALID;

    float fNearest = fRange;
    BOOL bLeft = TRUE;
    BOOL bRight = TRUE;
    OBJECT_ID oidNearest = OBJECT_INVALID;
    Vector vHit;
    OBJECT_ID oidHit;
    for (int nOffset = 0; nIndex - nOffset >= 0 ||
         nIndex + nOffset < pArea->m_aGameObjects.num; nOffset++)
    {
        if (bLeft)
        {
            if (nIndex - nOffset >= 0)
            {
                OBJECT_ID oidObject = pArea->m_aGameObjects[nIndex - nOffset];
                CGameObject* pObject = g_pAppManager->m_pServerExoApp->
                    GetGameObject(oidObject);
                if (pObject != NULL && oidObject != GetId() && oidObject != oidExclude)
                {
                    BOOL bEnemy;
                    if (oidRelativeTo != OBJECT_INVALID)
                    {
                        bEnemy = pObject->AsSWSCreature() != NULL &&
                            pObject->AsSWSCreature()->GetAIStateReputation(oidRelativeTo) ==
                                AI_STATE_REPUTATION_ENEMY;
                    }
                    else
                    {
                        bEnemy = GetAIStateReputation(oidObject) == AI_STATE_REPUTATION_ENEMY;
                    }
                    if (pObject->AsSWSCreature() != NULL && bEnemy &&
                        !pObject->AsSWSCreature()->GetDead() &&
                        !pObject->AsSWSCreature()->GetIsPCDying() &&
                        !pObject->AsSWSCreature()->GetDeadTemp())
                    {
                        CSWVisibilityNode* pVisible = GetVisibleListElement(pObject->GetId());
                        if (pVisible != NULL && pVisible->m_bSeen)
                        {
                            Vector vOrigin;
                            if (oidRelativeTo != OBJECT_INVALID)
                            {
                                CSWSCreature* pRelativeTo = g_pAppManager->GetServerExoApp()->
                                    GetCreatureByGameObjectID(oidRelativeTo);
                                if (pRelativeTo != NULL)
                                    vOrigin = pRelativeTo->m_vPosition;
                            }
                            else
                            {
                                vOrigin = m_vPosition;
                            }
                            float fDistance = magnitude(vOrigin -
                                pObject->AsSWSCreature()->m_vPosition);
                            fDistance = fDistance - GetPathfindInformation()->GetCreaturePersonalSpace() -
                                pObject->AsSWSCreature()->GetPathfindInformation()->GetCreaturePersonalSpace();
                            if (fDistance < fNearest)
                            {
                                Vector vStart = m_vPosition;
                                vStart.m_fZ += 1.5f;
                                Vector vEnd = pObject->AsSWSCreature()->m_vPosition;
                                vEnd.m_fZ += 1.5f;
                                if (pArea->ClearLineOfSight(
                                        vStart, vEnd, &vHit, &oidHit, GetId(), oidObject, TRUE, FALSE))
                                {
                                    fNearest = fDistance;
                                    oidNearest = oidObject;
                                }
                            }
                        }
                    }
                    if (pObject->AsSWSObject() != NULL &&
                        m_vPosition.m_fX - pObject->AsSWSObject()->m_vPosition.m_fX > fNearest)
                    {
                        bLeft = FALSE;
                    }
                }
            }
            else
            {
                bLeft = FALSE;
            }
        }
        if (bRight)
        {
            if (nIndex + nOffset < pArea->m_aGameObjects.num)
            {
                OBJECT_ID oidObject = pArea->m_aGameObjects[nIndex + nOffset];
                CGameObject* pObject = g_pAppManager->GetServerExoApp()->
                    GetGameObject(oidObject);
                if (pObject != NULL && oidObject != GetId() && oidObject != oidExclude)
                {
                    BOOL bEnemy;
                    if (oidRelativeTo != OBJECT_INVALID)
                    {
                        bEnemy = pObject->AsSWSCreature() != NULL &&
                            pObject->AsSWSCreature()->GetAIStateReputation(oidRelativeTo) ==
                                AI_STATE_REPUTATION_ENEMY;
                    }
                    else
                    {
                        bEnemy = GetAIStateReputation(oidObject) == AI_STATE_REPUTATION_ENEMY;
                    }
                    if (pObject->AsSWSCreature() != NULL && bEnemy &&
                        !pObject->AsSWSCreature()->GetDead() &&
                        !pObject->AsSWSCreature()->GetIsPCDying() &&
                        !pObject->AsSWSCreature()->GetDeadTemp())
                    {
                        CSWVisibilityNode* pVisible = GetVisibleListElement(pObject->GetId());
                        if (pVisible != NULL && pVisible->m_bSeen)
                        {
                            Vector vOrigin;
                            if (oidRelativeTo != OBJECT_INVALID)
                            {
                                CSWSCreature* pRelativeTo = g_pAppManager->GetServerExoApp()->
                                    GetCreatureByGameObjectID(oidRelativeTo);
                                if (pRelativeTo != NULL)
                                    vOrigin = pRelativeTo->m_vPosition;
                            }
                            else
                            {
                                vOrigin = m_vPosition;
                            }
                            float fDistance = magnitude(vOrigin -
                                pObject->AsSWSCreature()->m_vPosition);
                            fDistance = fDistance - GetPathfindInformation()->GetCreaturePersonalSpace() -
                                pObject->AsSWSCreature()->GetPathfindInformation()->GetCreaturePersonalSpace();
                            if (fDistance < fNearest)
                            {
                                Vector vStart = vOrigin;
                                vStart.m_fZ += 1.5f;
                                Vector vEnd = pObject->AsSWSCreature()->m_vPosition;
                                vEnd.m_fZ += 1.5f;
                                if (pArea->ClearLineOfSight(
                                        vStart, vEnd, &vHit, &oidHit, GetId(), oidObject, TRUE, FALSE))
                                {
                                    fNearest = fDistance;
                                    oidNearest = oidObject;
                                }
                            }
                        }
                    }
                    if (pObject->AsSWSObject() != NULL &&
                        pObject->AsSWSObject()->m_vPosition.m_fX - m_vPosition.m_fX > fNearest)
                    {
                        bRight = FALSE;
                    }
                }
            }
            else
            {
                bRight = FALSE;
            }
        }
    }
    return oidNearest;
}

// Dead code: not in the PC executable
BOOL CSWSCreature::AddAnimalEmpathyAction(OBJECT_ID oidTarget)
{
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CSWSCreature::AddTauntActions(OBJECT_ID oidTarget)
{
    return FALSE;
}
// PC 0x00514D50 GOG 0x00514DB0 Xbox 0x00189E80
BOOL CSWSCreature::AddCounterSpellActions(OBJECT_ID oidTarget)
{
    Vector vTarget;
    if (oidTarget == OBJECT_INVALID)
        return FALSE;

    CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()
        ->GetCreatureByGameObjectID(oidTarget);
    if (pTarget == NULL)
        return FALSE;
    if (GetArea() == NULL)
        return FALSE;
    if (oidTarget == GetId())
        return FALSE;
    if (pTarget->GetArea() == NULL)
        return FALSE;
    {
        CSWSArea* pArea = pTarget->GetArea();
        if (pArea == NULL)
            return ACTION_IN_PROGRESS;

        OBJECT_ID oidArea = pArea->GetId();
        vTarget = pTarget->m_vPosition;
        float fRange = g_pRules->m_afPrimaryRange[CSWRules::RANGE_LONG];
        BOOL bRun = TRUE;
        BOOL bCheckRange = TRUE;
        if (!(m_nAIState & AI_STATE_CAN_MOVE))
            return FALSE;
        {
            AddActionToFront(ACTION_COUNTER_SPELL, ACTION_GROUP_NEW,
                ACTION_PARAM_OBJECT, &oidTarget,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            AddActionToFront(ACTION_CHECK_MOVE_TO_OBJECT_RADIUS, ACTION_GROUP_LAST,
                ACTION_PARAM_OBJECT, &oidTarget,
                ACTION_PARAM_INTEGER, &bRun,
                ACTION_PARAM_FLOAT, &fRange,
                ACTION_PARAM_FLOAT, &fRange,
                ACTION_PARAM_INTEGER, &bCheckRange,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            AddMoveToPointActionToFront(ACTION_GROUP_LAST, vTarget, oidArea,
                OBJECT_INVALID, bRun, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
                Vector(), 0, 0, FALSE);
            m_oidCounterSpellTarget = oidTarget;
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x00514F30 GOG 0x00514F90 Xbox 0x0018A060
void CSWSCreature::SetExcitedState(unsigned char nState)
{
    int nDuration;

    bool bFailed;
    {
        CExoString sColumn("DURATION");
        CTwoDimArrays* pArrays = g_pRules->m_p2DArrays;
        EXOXBOXASSERT(pArrays->m_pExcitedDuration);
        C2DA* pTable = pArrays->m_pExcitedDuration;
        bFailed = pTable->GetINTEntry(nState, sColumn, &nDuration) == FALSE;
    }
    if (bFailed)
        return;

    if ((unsigned long)nDuration > m_nExcitedStateTimer)
    {
        m_nExcitedStateTimer = nDuration;
        CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->
            GetClientObjectByObjectId(GetId());
        if (GetArea() != NULL && pPlayer != NULL &&
            GetArea()->m_pAmbientSound != NULL &&
            GetNearestEnemy(30.0f, OBJECT_INVALID, OBJECT_INVALID) != OBJECT_INVALID)
        {
            CSWSArea* pArea = GetArea();
            pArea->m_pAmbientSound->PlayBattleMusic(TRUE);
        }
    }
}
// PC 0x00515040 GOG 0x005150A0 Xbox 0x0018A140
void CSWSCreature::CancelRest(unsigned short nFeedback)
{
    SetAnimation(ANIMATION_IDLE);
    SendFeedbackMessage(nFeedback, NULL);
    if ((m_nActivitiesLocked & ACTIVITY_REST) == 0)
    {
        m_nActivity &= ~ACTIVITY_REST;
    }
    if (m_bPlayerCharacter)
    {
        CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
        CScriptEvent* pEvent = new CScriptEvent;
        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PLAYER_REST;
        pEvent->SetInteger(0, CScriptEvent::REST_EVENT_CANCELLED);
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventAbsoluteTime(
            0, 0, GetId(), pModule->GetId(),
            CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
        StopGuiTimingBar();
    }
}
// PC 0x00515120 GOG 0x00515180 Xbox 0x0018A1F0
void CSWSCreature::RemoveMindTrickEffects()
{
    for (int nEffect = 0;
         nEffect < m_appliedEffects.num &&
         m_appliedEffects[nEffect]->m_nType <= CSWSEffectListHandler::EFFECT_SETSTATE;
         nEffect++)
    {
        CGameEffect* pEffect = m_appliedEffects[nEffect];
        if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_SETSTATE &&
            (pEffect->GetInteger(0) == CSWSEffectListHandler::STATE_MIND_TRICK ||
             pEffect->GetInteger(0) == CSWSEffectListHandler::STATE_DROID_SCRAMBLE))
        {
            RemoveEffectById(pEffect->m_nID);
        }
    }
}
// PC 0x00515190 GOG 0x005151F0 Xbox 0x0018A260
int CSWSCreature::GetItemCount(BOOL bDropableOnly, BOOL bRepositoryOnly,
                             BOOL bNonPlotOnly)
{
    int nCount = 0;
    if (!bRepositoryOnly && m_pInventory != NULL)
    {
        for (unsigned int nSlot = 0;
             nSlot < CSWInventory::EQUIPMENT_SLOT_COUNT; nSlot++)
        {
            CSWInventory* pInventory = m_pInventory;
            CSWSItem* pItem = pInventory->GetItemInSlot(1 << nSlot);
            if (pItem != NULL &&
                (!bDropableOnly || pItem->m_bDropable) &&
                (!bNonPlotOnly || !pItem->m_bPlotObject))
            {
                nCount++;
            }
        }
    }

    CItemRepository* pRepository = GetItemRepository(TRUE);
    if (pRepository != NULL)
    {
        for (unsigned int nItem = 0; nItem < pRepository->m_lstItems.num;
             nItem++)
        {
            CSWSItem* pItem = pRepository->ItemListGetItem(nItem);
            if (pItem != NULL &&
                (!bDropableOnly || pItem->m_bDropable) &&
                (!bNonPlotOnly || !pItem->m_bPlotObject))
            {
                nCount++;
            }
        }
    }
    return nCount;
}
// PC 0x00515280 GOG 0x005152E0 Xbox 0x0018A350
void CSWSCreature::DoDamage(int nDamage, BOOL bSuppressFeedback)
{
    int nDamageAmount;
    CSWPartyTable* pParty = g_pAppManager->GetServerExoApp()->GetPartyTable();
#ifndef _XBOX
    float fMultiplier;
#endif
    if ((pParty != NULL && pParty->GetIsMember(GetId())) || GetPlayerCharacter())
    {
#ifdef _XBOX
        float fMultiplier;
#endif
        int nDifficulty = g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nDifficultyLevel;
        BOOL bFound;
        {
            CExoString sColumn("MULTIPLIER");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            EXOXBOXASSERT(p2DArrays->m_pDifficultyOptions);
            C2DA* pTable = p2DArrays->m_pDifficultyOptions;
            bFound = pTable->GetFLOATEntry(nDifficulty, sColumn, &fMultiplier);
        }
        if (bFound)
        {
            nDamageAmount = (int)(nDamage * fMultiplier);
        }
        else
        {
            nDamageAmount = nDamage;
        }
    }
    else
    {
        nDamageAmount = nDamage;
    }

    if (!GetInParty() && g_nIncreaseDamage > 1)
    {
        nDamageAmount *= g_nIncreaseDamage;
    }

    short nTemporaryHitPoints = m_nTemporaryHitPoints;
    if (nTemporaryHitPoints > 0)
    {
#ifdef _XBOX
        int nRemainingHitPoints = 0;
        int i;
        CExoArrayList<CGameEffect*>* pEffects = &AsSWSCreature()->m_appliedEffects;
#else
        int nRemainingHitPoints = 0;
        int i = 0;
        CExoArrayList<CGameEffect*>* pEffects = &AsSWSCreature()->m_appliedEffects;
#endif
        if (pEffects->num > 0)
        {
            for (i = m_pStats->m_nTempHitpointsPtr;
                 i < pEffects->num; i++)
            {
                CGameEffect* pEffect = (*pEffects)[i];
                if ((*pEffects)[i]->GetEffectType() > CSWSEffectListHandler::EFFECT_TEMPORARY_HITPOINTS)
                {
                    break;
                }
                if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_TEMPORARY_HITPOINTS)
                {
                    int nHitPoints = pEffect->GetInteger(0);
                    if (nHitPoints > nDamageAmount)
                    {
                        nHitPoints -= nDamageAmount;
                        nDamageAmount = 0;
                        pEffect->SetInteger(0, nHitPoints);
                        nRemainingHitPoints += nHitPoints;
                    }
                    else
                    {
                        unsigned __int64 nEffectId = pEffect->m_nID;
                        nDamageAmount -= nHitPoints;
                        AsSWSCreature()->RemoveEffectById(nEffectId);
                    }
                }
            }
        }
        m_nTemporaryHitPoints = nRemainingHitPoints;
    }

    if (g_pAppManager->GetServerExoApp()->GetDifficultyOption(
            CSWRules::DIFFICULTY_PC_MINIMUM_HP) == 1 &&
        GetPlayerCharacter() == TRUE && GetCurrentHitPoints(TRUE) - nDamageAmount < 1)
    {
        nDamageAmount = GetCurrentHitPoints(TRUE) - 1;
        if (nDamageAmount < 0)
        {
            nDamageAmount = 0;
        }
    }

    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    OBJECT_ID oidClient = pClient->ServerToClientObjectId(GetId());
    if (pClient->GetPlayerCreatureId() == oidClient && !bSuppressFeedback)
    {
        pClient->AddFloatyText(oidClient, CClientExoApp::FLOATY_TEXT_DAMAGE, nDamageAmount);
    }
    CSWSObject::DoDamage(nDamageAmount);
}
// PC 0x005154B0 GOG 0x00515510 Xbox 0x0018A560
BOOL CSWSCreature::EquipMostEffectiveArmor()
{
    if (m_pInventory == NULL || m_pcItemRepository == NULL)
        return FALSE;

    CSWSItem* pBestArmour = NULL;
    unsigned long nBestAC = 0;
    CSWSItem* pItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_ARMOUR);
    CSWSItem* pOldArmour = pItem;
    if (pItem != NULL &&
        g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType()) != NULL)
    {
        pBestArmour = pItem;
        nBestAC = pItem->m_nBaseAC;
        for (int nProperty = 0; nProperty < pItem->m_nPassiveProperties; nProperty++)
        {
            CSWItemProperty* pProperty = pItem->GetPassiveProperty(nProperty);
            if (pProperty != NULL &&
                pItem->GetIsUpgradeActive(pProperty->m_nUpgradeType) &&
                pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_AC_BONUS)
                nBestAC += pProperty->m_nCostValue;
        }
    }
    for (unsigned long nItem = 0; nItem < m_pcItemRepository->GetNumItems(); nItem++)
    {
        pItem = m_pcItemRepository->ItemListGetItem(nItem);
        if (pItem != NULL)
        {
            unsigned long nSlot = INVENTORY_SLOT_ARMOUR;
            if (pItem->GetBaseItem()->m_nItemType >= CSWBaseItem::ITEM_TYPE_ARMOR_FIRST &&
                pItem->GetBaseItem()->m_nItemType <= CSWBaseItem::ITEM_TYPE_ARMOR_LAST &&
                CanEquipItem(pItem, &nSlot, FALSE, FALSE, TRUE))
            {
                if (g_pRules->GetBaseItemArray()->GetBaseItem(pItem->GetBaseItemType()) != NULL)
                {
                    unsigned long nAC = pItem->m_nBaseAC;
                    for (int nProperty = 0; nProperty < pItem->m_nPassiveProperties; nProperty++)
                    {
                        CSWItemProperty* pProperty = pItem->GetPassiveProperty(nProperty);
                        if (pProperty != NULL &&
                            pItem->GetIsUpgradeActive(pProperty->m_nUpgradeType) &&
                            pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_AC_BONUS)
                            nAC += pProperty->m_nCostValue;
                    }
                    if (nAC > nBestAC)
                    {
                        pBestArmour = pItem;
                        nBestAC = nAC;
                    }
                }
            }
        }
    }
    if (pBestArmour != NULL)
    {
        if (pOldArmour != pBestArmour)
            AddEquipItemActions(pBestArmour, INVENTORY_SLOT_ARMOUR, FALSE, FALSE, FALSE, FALSE, FALSE);
        return TRUE;
    }
    return FALSE;
}
// PC 0x00515800 GOG 0x00515860 Xbox 0x0018A8B0
void CSWSCreature::AddGold(int nGold, BOOL bFeedback)
{
    int nNewGold = GetGold() + nGold;
    if (nNewGold > MAX_GOLD)
    {
        nNewGold = MAX_GOLD;
    }

    int nGoldAdded = nNewGold - GetGold();
    SetGold(nNewGold);

    if (bFeedback == TRUE && nGoldAdded != 0)
    {
        CSWCCMessageData* pMessageData = new CSWCCMessageData;
        pMessageData->SetInteger(0, nGoldAdded);
        SendFeedbackMessage(FEEDBACK_GOLD_ADDED, pMessageData);
    }
}
// PC 0x0051EC40 GOG 0x0051ECA0 Xbox 0x00193980
BOOL CSWSCreature::AddUseTalentAtLocationActions(
    int nTalentType, int nTalentId, const Vector& vTarget,
    unsigned char nMultiClass, OBJECT_ID oidItem, int nItemProperty,
    unsigned char nSpellOption11, unsigned char nSpellOption2)
{
    OBJECT_ID oidPowerItem;
    int nPowerItemProperty;

    if (m_bCommandable && GetArea() != NULL &&
        GetArea()->GetId() != OBJECT_INVALID)
    {
        if (nTalentType == CScriptTalent::TALENT_TYPE_SPELL)
        {
            if (oidItem != OBJECT_INVALID &&
                nItemProperty != ITEM_PROPERTY_INVALID)
            {
                ClearAllActions(TRUE);
                UseItem(oidItem, nItemProperty, 0, OBJECT_INVALID, vTarget,
                        GetArea()->GetId(), FALSE);
                return TRUE;
            }
            if (m_pStats->GetItemDetailsForPower(
                    nTalentId, oidPowerItem, nPowerItemProperty) == TRUE)
            {
                ClearAllActions(TRUE);
                UseItem(oidPowerItem, nPowerItemProperty, 0, OBJECT_INVALID,
                        vTarget, GetArea()->GetId(), FALSE);
                return TRUE;
            }
            AddCastSpellActions(nTalentId, nMultiClass, 0, nSpellOption2, FALSE,
                                vTarget, OBJECT_INVALID, 0, TRUE, FALSE, FALSE, 0, FALSE,
                                SPELL_ACTION_OPTION10_UNSET, nSpellOption11, FALSE);
        }
        return TRUE;
    }
    return FALSE;
}
// PC 0x0051EDB0 GOG 0x0051EE10 Xbox 0x00193AF0
void CSWSCreature::Rest(BOOL bRestingWithMaster)
{
    CExoString sRest;
    int nRestState = 0;
    if (!GetDead() && !GetIsPCDying())
    {
        int nPlayerState = GetPlayerCharacter();
        if (nPlayerState != 0 && GetArea() != NULL && GetArea()->m_bNoRest)
        {
            SendFeedbackMessage(FEEDBACK_REST_NOT_ALLOWED_IN_AREA, NULL);
        }
        else if (GetNearestEnemy(30.0f, OBJECT_INVALID, OBJECT_INVALID) != OBJECT_INVALID)
        {
            SendFeedbackMessage(FEEDBACK_REST_NOT_ALLOWED_ENEMIES, NULL);
        }
        else
        {
            ClearAllActions(TRUE);
            if (nPlayerState != 0 && m_nExcitedStateTimer > 0)
            {
                SendFeedbackMessage(FEEDBACK_REST_EXCITED_CANT_REST, NULL);
            }
            else
            {
                m_nRestStartDay = 0;
                m_nRestStartTime = 0;
                m_nRestHitPointsGained = 0;
                m_nRestForcePointsGained = 0;
                ClearActivities(ACTIVITY_GROUP_BASIC);
                SetActivity(ACTIVITY_REST, TRUE, 0);
                ActionManager(ACTION_MANAGER_REST);
                if (nPlayerState != 0)
                {
                    SendFeedbackMessage(FEEDBACK_REST_BEGINNING_REST, NULL);
                    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PLAYER_REST;
                    pEvent->SetInteger(0, CScriptEvent::REST_EVENT_STARTED);
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventAbsoluteTime(
                        0, 0, GetId(), pModule->GetId(),
                        CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                }
                AddAction(ACTION_REST, ACTION_GROUP_NEW,
                    ACTION_PARAM_INTEGER, &nPlayerState, ACTION_PARAM_INTEGER, &nRestState,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            }
        }
    }
}

// Dead code: not in the PC executable
void CSWSCreature::RemoveSleepEffects()
{
    for (int nEffect = 0;
         nEffect < m_appliedEffects.num &&
         m_appliedEffects[nEffect]->m_nType <= CSWSEffectListHandler::EFFECT_SETSTATE;
         nEffect++)
    {
        CGameEffect* pEffect = m_appliedEffects[nEffect];
        if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_SETSTATE &&
            pEffect->GetInteger(0) == CSWSEffectListHandler::STATE_SLEEP)
        {
            RemoveEffectById(pEffect->m_nID);
        }
    }
}

// Dead code: not in the PC executable
void CSWSCreature::RemoveBadEffects()
{
    int nEffect = 0;
    while (nEffect < m_appliedEffects.num &&
           m_appliedEffects[nEffect]->m_nType <= CSWSEffectListHandler::EFFECT_WOUNDING)
    {
        CGameEffect* pEffect = m_appliedEffects[nEffect];
        if ((pEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
                CGameEffect::DURATION_TYPE_TEMPORARY ||
            ((pEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
                 CGameEffect::DURATION_TYPE_PERMANENT &&
             ((pEffect->m_nSubType & CGameEffect::SUBTYPE_MASK) == SUBTYPE_EXTRAORDINARY ||
              (pEffect->m_nSubType & CGameEffect::SUBTYPE_MASK) == SUBTYPE_MAGICAL)))
        {
            RemoveEffectById(pEffect->m_nID);
            nEffect = 0;
        }
        else
        {
            nEffect++;
        }
    }
}
// PC 0x0051F050 GOG 0x0051F0B0 Xbox 0x00193D50
short CSWSCreature::GetMaxForcePoints()
{
    if (GetStats()->m_nRace == CSWRace::CRACE_DROID)
        return 0;

    unsigned char nCreatureLevel = GetStats()->GetLevel();
    if (GetStats()->m_bIsPC &&
        g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nControlledNPC == NPC_PLAYER)
    {
        int nClass = GetStats()->GetClass(GetStats()->m_nNumMultiClasses - 1);
        if (!CSWClass::IsJedi(nClass))
            return 0;

        int nForcePoints = 0;
        for (int nLevel = 0; nLevel < nCreatureLevel; nLevel++)
        {
            int nForceDie = GetStats()->GetLevelStats(nLevel)->GetForceDie();
            if (nForceDie)
            {
                nForceDie += GetStats()->GetWISMod();
                nForcePoints += max(1, nForceDie);
            }
        }
        if (GetStats()->HasFeat(CSWFeat::FEAT_FORCE_SENSITIVE))
            nForcePoints += CSWSCreatureStats::FORCE_SENSITIVE_FORCE_POINT_BONUS;
        nForcePoints += m_nBonusForcePoints;
        for (unsigned char nClass = 0; nClass < GetStats()->m_nNumMultiClasses; nClass++)
        {
            if ((GetStats()->GetClass(nClass) == CSWClass::CCLASS_JEDICONSULAR ||
                 GetStats()->GetClass(nClass) == CSWClass::CCLASS_SITHLORD ||
                 GetStats()->GetClass(nClass) == CSWClass::CCLASS_JEDIMASTER) &&
                HasEffect(CSWSEffectListHandler::EFFECT_PUREEVILPOWERS))
            {
                nForcePoints += CSWSEffectListHandler::PURE_EVIL_FORCE_POINT_BONUS;
                break;
            }
        }
        return max(0, nForcePoints);
    }
    else
    {
        short nForcePoints = GetStats()->m_nForcePoints;
        nForcePoints += GetStats()->GetWISMod() * nCreatureLevel;
        if (GetStats()->HasFeat(CSWFeat::FEAT_FORCE_SENSITIVE))
            nForcePoints += CSWSCreatureStats::FORCE_SENSITIVE_FORCE_POINT_BONUS;
        nForcePoints += m_nBonusForcePoints;
        for (unsigned char nClass = 0; nClass < GetStats()->m_nNumMultiClasses; nClass++)
        {
            if ((GetStats()->GetClass(nClass) == CSWClass::CCLASS_JEDICONSULAR ||
                 GetStats()->GetClass(nClass) == CSWClass::CCLASS_SITHLORD ||
                 GetStats()->GetClass(nClass) == CSWClass::CCLASS_JEDIMASTER) &&
                HasEffect(CSWSEffectListHandler::EFFECT_PUREEVILPOWERS))
            {
                nForcePoints += CSWSEffectListHandler::PURE_EVIL_FORCE_POINT_BONUS;
                break;
            }
        }
        if (GetStats()->GetIsJedi())
        {
            return max(nCreatureLevel, nForcePoints);
        }
        return 0;
    }
}

// Dead code: not in the PC executable
void CSWSCreature::SetBroadcastedAOOTo(BOOL bBroadcastedAOO)
{
    m_bBroadcastedAOOTo = bBroadcastedAOO;
    if (bBroadcastedAOO == TRUE)
    {
        m_nTimedAnimationRemaining = 1500;
    }
}
// PC 0x0051F370 GOG 0x0051F3D0 Xbox 0x00194070
int CSWSCreature::CalculateDamagePower(CSWSObject* pObject)
{
    int nDamage = 0;

    return GetTotalEffectBonus(EFFECT_BONUS_ATTACK, pObject, nDamage, FALSE, FALSE, 0, 0, EFFECT_BONUS_FILTER_ALL, EFFECT_BONUS_FILTER_ALL, FALSE);
}
// PC 0x0051F3B0 GOG 0x0051F410 Xbox 0x001940B0
BOOL CSWSCreature::TransferGold(OBJECT_ID oidTarget,
                              const Vector& vPosition, unsigned long nAmount)
{
    if (nAmount <= 0)
    {
        return FALSE;
    }

    int nGold = nAmount;
    if (nAmount > (unsigned long)GetGold())
    {
        nGold = GetGold();
    }

    CSWSItem* pGold = new CSWSItem(OBJECT_INVALID);
    CResRef cGoldResRef("g_i_credits001");
    pGold->LoadFromTemplate(cGoldResRef);
    pGold->m_nStackSize = nGold;
    pGold->SetPossessor(GetId(), FALSE, FALSE, OBJECT_INVALID);

    if (pGold != NULL)
    {
        if (oidTarget != OBJECT_INVALID)
        {
            CGameObject* pTarget =
                g_pAppManager->m_pServerExoApp->GetGameObject(oidTarget);
            if (pTarget != NULL)
            {
                if (pTarget->AsSWSCreature() != NULL)
                {
                    GetItemRepository(TRUE)->AddItem(&pGold, TRUE, FALSE, TRUE);
                    RemoveGold(nGold);
                    return TRUE;
                }
                else if (pTarget->AsSWSPlaceable() != NULL)
                {
                    CSWSPlaceable* pPlaceable = pTarget->AsSWSPlaceable();
                    if (!pPlaceable->m_bLocked)
                    {
                        AddGiveItemActions(pGold->GetId(), oidTarget, -1, FALSE);
                        return TRUE;
                    }
                }
                else if (pTarget->AsSWSItem() != NULL)
                {
                    if (g_pRules->m_pBaseItemArray->GetBaseItem(
                            pTarget->AsSWSItem()->GetBaseItemType())->m_bContainer)
                    {
                        AddGiveItemActions(pGold->GetId(), oidTarget, -1, FALSE);
                        return TRUE;
                    }
                }
            }
        }
        else
        {
            AddDropItemActions(pGold->GetId(), vPosition, TRUE);
            return TRUE;
        }
    }
    delete pGold;
    return FALSE;
}
// PC 0x00515920 GOG 0x00515980 Xbox 0x0018A990
void CSWSCreature::RemoveGold(int nGold, BOOL bFeedback)
{
    int nNewGold = GetGold();
    nNewGold -= nGold;
    if (nNewGold < 0)
    {
        nNewGold = 0;
    }

    int nGoldRemoved = GetGold() - nNewGold;
    SetGold(nNewGold);

    if (bFeedback == TRUE && nGoldRemoved != 0)
    {
        CSWCCMessageData* pMessageData = new CSWCCMessageData;
        pMessageData->SetInteger(0, nGoldRemoved);
        SendFeedbackMessage(FEEDBACK_GOLD_REMOVED, pMessageData);
    }
}

// Dead code: not in the PC executable
void CSWSCreature::CancelGoldTransfer(OBJECT_ID oidGold)
{
    CGameObject* pObject;
    if (g_pAppManager->m_pServerExoApp->GetObjectArray()->GetGameObject(
            oidGold, &pObject) == CGameObjectArray::SUCCESS)
    {
        CSWSItem* pItem = pObject->AsSWSItem();
        if (pItem != NULL &&
            pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_CREDITS)
        {
            GetItemRepository(TRUE)->AddItem(&pItem, TRUE, FALSE, TRUE);
        }
    }
}
// PC 0x0050E7C0 GOG 0x0050E820 Xbox 0x00183DA0
void CSWSCreature::SetGold(int nGold)
{
    if (nGold > MAX_GOLD)
    {
        nGold = MAX_GOLD;
    }

    if (m_bInParty)
    {
        g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nGold = nGold;
        return;
    }

    m_nGold = nGold;
}
// PC 0x00515A30 GOG 0x00515A90 Xbox 0x0018AA70
void CSWSCreature::AddComponent(int nComponent, BOOL bFeedback)
{
    int nNewComponent = GetComponent() + nComponent;
    if (nNewComponent > MAX_GOLD)
    {
        nNewComponent = MAX_GOLD;
    }

    int nComponentAdded = nNewComponent - GetComponent();
    SetComponent(nNewComponent);

    if (bFeedback == TRUE && nComponentAdded != 0)
    {
        CSWCCMessageData* pMessageData = new CSWCCMessageData;
        pMessageData->SetInteger(0, nComponentAdded);
        SendFeedbackMessage(FEEDBACK_COMPONENTS_ADDED, pMessageData);
    }
}
// PC 0x00515B50 GOG 0x00515BB0 Xbox 0x0018AB50
void CSWSCreature::AddChemical(int nChemical, BOOL bFeedback)
{
    int nNewChemical = GetChemical() + nChemical;
    if (nNewChemical > MAX_GOLD)
    {
        nNewChemical = MAX_GOLD;
    }

    int nChemicalAdded = nNewChemical - GetChemical();
    SetChemical(nNewChemical);

    if (bFeedback == TRUE && nChemicalAdded != 0)
    {
        CSWCCMessageData* pMessageData = new CSWCCMessageData;
        pMessageData->SetInteger(0, nChemicalAdded);
        SendFeedbackMessage(FEEDBACK_CHEMICALS_ADDED, pMessageData);
    }
}
// PC 0x0050E800 GOG 0x0050E860 Xbox 0x00183DE0
int CSWSCreature::GetComponent()
{
    if (m_bInParty)
    {
        return g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nItemComponent;
    }

    return m_nComponent;
}
// PC 0x0050E830 GOG 0x0050E890 Xbox 0x00183E10
void CSWSCreature::SetComponent(int nComponent)
{
    if (nComponent > MAX_GOLD)
    {
        nComponent = MAX_GOLD;
    }

    if (m_bInParty)
    {
        g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nItemComponent = nComponent;
        return;
    }

    m_nComponent = nComponent;
}
// PC 0x0050E870 GOG 0x0050E8D0 Xbox 0x00183E50
int CSWSCreature::GetChemical()
{
    if (m_bInParty)
    {
        return g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nItemChemical;
    }

    return m_nChemical;
}
// PC 0x0050E8A0 GOG 0x0050E900 Xbox 0x00183E80
void CSWSCreature::SetChemical(int nChemical)
{
    if (nChemical > MAX_GOLD)
    {
        nChemical = MAX_GOLD;
    }

    if (m_bInParty)
    {
        g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nItemChemical = nChemical;
        return;
    }

    m_nChemical = nChemical;
}

// Dead code: not in the PC executable
void CSWSCreature::PayToIdentifyItem(OBJECT_ID oidItem)
{
    CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
}
// PC 0x0050E8E0 GOG 0x0050E940 Xbox 0x00183EC0
BOOL CSWSCreature::DecrementSpellReadyCount(unsigned long nSpell,
                                            unsigned char nClass,
                                            unsigned char nSpellLevel,
                                            unsigned char nMetamagic,
                                            unsigned char nSpellLikeClass)
{
    if (m_bLastSpellUnReadied)
    {
        return TRUE;
    }

    if (nClass == 0xFE)
    {
        m_pStats->SetSpellLikeAbilityReady(nSpell, 0, nSpellLikeClass);
        return TRUE;
    }

    return m_pStats->UnReadySpell(nSpell);
}
// PC 0x0050E920 GOG 0x0050E980 Xbox 0x00183F00
void CSWSCreature::SendFeedbackMessage(unsigned short nMessage,
                                      CSWCCMessageData* pMessageData)
{
    CSWSPlayer* pPlayer =
        g_pAppManager->m_pServerExoApp->GetClientObjectByObjectId(m_nId);
    if (pPlayer != NULL)
    {
        if (pMessageData == NULL)
        {
            pMessageData = new CSWCCMessageData;
            pMessageData->SetInteger(CSWSMessage::FEEDBACK_INTEGER_MESSAGE, nMessage);
        }
        else
        {
            pMessageData->SetInteger(CSWSMessage::FEEDBACK_INTEGER_MESSAGE, nMessage);
        }
        CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
        pMessage->SendServerToPlayerCCMessage(pPlayer->m_nPlayerId,
            CSWSMessage::CC_MESSAGE_FEEDBACK, pMessageData, NULL);
    }
    if (pMessageData != NULL)
    {
        delete pMessageData;
    }
}
// PC 0x0050E9E0 GOG 0x0050EA40 Xbox 0x00183FA0
void CSWSCreature::AutoCloseGUIPanels(BOOL bForce)
{
    CSWSPlayer* pPlayer;
    CGameObject* pObject;
    CGameObjectArray* pObjectArray;
    OBJECT_ID oidContainer;

    pPlayer =
        g_pAppManager->m_pServerExoApp->GetClientObjectByObjectId(m_nId);
    if (pPlayer != NULL && pPlayer->m_pContainerGUI->m_oidContainer !=
                               CGameObjectArray::INVALIDOBJID)
    {
        pObjectArray = g_pAppManager->GetServerExoApp()->GetObjectArray();
        oidContainer = pPlayer->m_pContainerGUI->m_oidContainer;
        if (pObjectArray->GetGameObject(oidContainer, &pObject) ==
            CGameObjectArray::SUCCESS)
        {
            if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_ITEM)
            {
                CSWSItem* pItem = pObject->AsSWSItem();
                if (pItem != NULL)
                {
                    pItem->CloseInventory(m_nId);
                }
            }
            else if (pObject->m_nObjectType ==
                     CGameObject::OBJECT_TYPE_PLACEABLE)
            {
                CSWSPlaceable* pPlaceable = pObject->AsSWSPlaceable();
                if (pPlaceable != NULL)
                {
                    pPlaceable->CloseInventory(m_nId);
                }
            }
        }
    }
}
// PC 0x0050EA90 GOG 0x0050EAF0 Xbox 0x00184050
void CSWSCreature::CutWaypointPath()
{
    CPathfindInformation* pPathfind = m_pcPathfindInformation;
    pPathfind->m_nWayPointCutCount++;
    pPathfind->m_bWayPointCut = TRUE;
    m_pcPathfindInformation->m_nWayPointCutState = 0;
    m_pcPathfindInformation->m_nWayPointCutRemaining =
        (m_pcPathfindInformation->m_nWayPointCount -
         m_pcPathfindInformation->m_nCurrentWayPoint) >> 1;
    m_pcPathfindInformation->m_vWayPointOrigin = m_vPosition;
    m_pcPathfindInformation->m_vWayPointDirection = m_vOrientation;
}

// Dead code: not in the PC executable
void CSWSCreature::SetInTransit(BOOL bInTransit)
{
    if (m_bInTransit != bInTransit)
    {
        m_bInTransit = bInTransit;
        if (bInTransit)
        {
            SendFeedbackMessage(FEEDBACK_CHARACTER_INTRANSIT, NULL);
        }
        else
        {
            SendFeedbackMessage(FEEDBACK_CHARACTER_OUTTRANSIT, NULL);
        }
    }
}
// PC 0x0050EB20 GOG 0x0050EB80 Xbox 0x001840E0
BOOL CSWSCreature::Disguise(int nAppearance, CGameEffect* pEffect,
                            BOOL bKeepPosition, BOOL bPermanent)
{
    CExoString sModel;
    CSWSArea* pArea;

    if (m_bPMIsDisguised)
    {
        return FALSE;
    }

    if (!bPermanent)
    {
        m_nPMAppearance = GetStats()->m_nAppearance;
        GetStats()->m_nAppearance = nAppearance;
        m_cAppearanceInfo.m_nAppearance = nAppearance;
        m_bPMIsDisguised = TRUE;
    }
    else
    {
        GetStats()->m_nAppearance = nAppearance;
        m_cAppearanceInfo.m_nAppearance = nAppearance;
        m_nPMAppearance = GetStats()->GetAppearanceType();
        m_bPMIsDisguised = FALSE;
    }
    UpdatePersonalSpace();
    UpdateAppearanceDependantInfo(TRUE);
    if (!bKeepPosition)
    {
        pArea = (this)->GetArea();
        if (pArea != NULL)
        {
            CPathfindInformation* pPathfind = m_pcPathfindInformation;
            Vector vSafePosition;

            if (pArea->ComputeSafeLocation(m_vPosition, 20.0f, pPathfind, TRUE,
                                           &vSafePosition))
            {
                (this)->SetPosition(vSafePosition, TRUE, TRUE, FALSE);
            }
            else
            {
                vSafePosition = m_vPosition;
            }
        }
    }
    return TRUE;
}
// PC 0x0050ECA0 GOG 0x0050ED00 Xbox 0x00184200
int CSWSCreature::UnDisguise(CGameEffect* pEffect)
{
    CSWSArea* pArea;

    if (m_bPMIsDisguised)
    {
        m_pStats->m_nAppearance = m_nPMAppearance;
        m_cAppearanceInfo.m_nAppearance = m_nPMAppearance;
        UpdatePersonalSpace();
        UpdateAppearanceDependantInfo(TRUE);
        m_bPMIsDisguised = FALSE;
        pArea = (this)->GetArea();
        if (pArea != NULL)
        {
            CPathfindInformation* pPathfind = m_pcPathfindInformation;
            Vector vSafePosition;

            if (pArea->ComputeSafeLocation(m_vPosition, 20.0f, pPathfind, TRUE,
                                           &vSafePosition))
            {
                (this)->SetPosition(vSafePosition, TRUE, TRUE, FALSE);
            }
        }
    }
    return 1;
}
// PC 0x0050ED60 GOG 0x0050EDC0 Xbox 0x001842C0
BOOL CSWSCreature::GetBlind()
{
    unsigned char nFlags = m_nVisionType;
    return (nFlags & VISION_BLIND) != 0 ||
           ((nFlags & VISION_DARKNESS) != 0 &&
            (nFlags & VISION_ULTRAVISION) == 0);
}
// PC 0x0050ED80 GOG 0x0050EDE0 Xbox 0x001842E0
BOOL CSWSSpellScriptData::SaveData(CResGFF* pRes, CResStruct* pStruct)
{
    pRes->WriteFieldINT(pStruct, m_nSpellId, "SpellId");
    pRes->WriteFieldDWORD(pStruct, m_oidCaster, "CasterId");
    pRes->WriteFieldDWORD(pStruct, m_oidTarget, "TargetId");
    pRes->WriteFieldDWORD(pStruct, m_oidArea, "AreaId");
    pRes->WriteFieldDWORD(pStruct, m_oidItem, "ItemId");
    pRes->WriteFieldCExoString(pStruct, m_sScript, "Script");
    pRes->WriteFieldFLOAT(pStruct, m_vTargetPosition.m_fX, "TargetPosX");
    pRes->WriteFieldFLOAT(pStruct, m_vTargetPosition.m_fY, "TargetPosY");
    pRes->WriteFieldFLOAT(pStruct, m_vTargetPosition.m_fZ, "TargetPosZ");
    pRes->WriteFieldINT(pStruct, m_nFinalForceCost, "FinalForceCost");
    return TRUE;
}
// PC 0x0050EE50 GOG 0x0050EEB0 Xbox 0x001843B0
BOOL CSWSSpellScriptData::LoadData(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;

    m_nSpellId = pRes->ReadFieldINT(pStruct, "SpellId", bSuccess);
    m_oidCaster = pRes->ReadFieldDWORD(pStruct, "CasterId", bSuccess);
    m_oidTarget = pRes->ReadFieldDWORD(pStruct, "TargetId", bSuccess);
    m_oidArea = pRes->ReadFieldDWORD(pStruct, "AreaId", bSuccess);
    m_oidItem = pRes->ReadFieldDWORD(pStruct, "ItemId", bSuccess);

    {
        CExoString sScript("");
        m_sScript =
            pRes->ReadFieldCExoString(pStruct, "Script", bSuccess, sScript);
    }

    m_vTargetPosition.m_fX =
        pRes->ReadFieldFLOAT(pStruct, "TargetPosX", bSuccess);
    m_vTargetPosition.m_fY =
        pRes->ReadFieldFLOAT(pStruct, "TargetPosY", bSuccess);
    m_vTargetPosition.m_fZ =
        pRes->ReadFieldFLOAT(pStruct, "TargetPosZ", bSuccess);
    m_nFinalForceCost =
        pRes->ReadFieldINT(pStruct, "FinalForceCost", bSuccess);

    return TRUE;
}
// PC 0x00515C70 GOG 0x00515CD0 Xbox 0x0018AC30
int CSWSCreature::GetTotalEffectBonus(unsigned char nEffectType, CSWSObject* pObject,
    int& nCapped, BOOL bElementalDamage, BOOL bForceMax, unsigned char nSavingThrow, unsigned char nSpecificType,
    unsigned char nSkillType, unsigned char nAbilityScore, BOOL bOffHand, int* pnDamageBonus)
{
    nCapped = 0;
    CExoArrayList<CGameEffect*>& lstEffects = m_appliedEffects;
    int nAttack = GetCombatRound()->m_nCurrentAttack;
    CSWSCombatAttackData* pAttack = GetCombatRound()->GetAttack(nAttack);
    int nWeaponType = pAttack->m_nWeaponAttackType;
    if (nWeaponType == CSWSCombatRound::WEAPON_ATTACK_AUTOMATIC || bForceMax)
    {
        if (!bOffHand && m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND) != NULL)
            nWeaponType = CSWSCombatRound::WEAPON_ATTACK_RIGHTHAND;
        else if (!bOffHand)
            nWeaponType = CSWSCombatRound::WEAPON_ATTACK_UNARMED;
        else
            nWeaponType = CSWSCombatRound::WEAPON_ATTACK_LEFTHAND;
    }
    int nRace;
    int nAlignment;
    int nEffectRace;
    CSWSItem* pItem;
    int nEffect;
    BOOL bFound;
    if (pObject != NULL && pObject->AsSWSCreature() != NULL)
    {
        nRace = pObject->AsSWSCreature()->GetStats()->m_nRace;
        nAlignment = pObject->AsSWSCreature()->GetStats()->GetSimpleAlignmentGoodEvil();
    }
    else
    {
        nRace = -1;
        nAlignment = -1;
    }
    for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
    {
        m_nEffectBonus[nStack] = -1;
        m_nEffectPenalty[nStack] = -1;
        m_nEffectBonusSpell[nStack] = CGameEffect::SPELL_ID_INVALID;
        m_nEffectPenaltySpell[nStack] = CGameEffect::SPELL_ID_INVALID;
        m_oidEffectBonusCreator[nStack] = OBJECT_INVALID;
        m_oidEffectPenaltyCreator[nStack] = OBJECT_INVALID;
    }
    int nTotalBonus;
    int nTotalPenalty;
    switch (nEffectType)
    {
    case EFFECT_BONUS_ATTACK:
    {
        nTotalBonus = 0;
        nTotalPenalty = 0;
        int nPenalty = 0;
        int nBonus = 0;
        if (lstEffects.num > 0)
        {
            for (nEffect = GetStats()->m_nAttackBonusPtr;
                 nEffect < lstEffects.num; nEffect++)
            {
                CGameEffect* pEffect = lstEffects[nEffect];
                if (pEffect->GetEffectType() > CSWSEffectListHandler::EFFECT_ATTACK_DECREASE)
                    break;
                bFound = FALSE;
                int nEffectWeapon = pEffect->GetInteger(1);
                nEffectRace = pEffect->GetInteger(2);
                int nEffectAlignment = pEffect->GetInteger(4);
                BOOL bWeapon = FALSE;
                if (nEffectWeapon == CSWSEffectListHandler::ATTACK_BONUS_MISC || nEffectWeapon == nWeaponType)
                    bWeapon = TRUE;
                if (nWeaponType == CSWSCombatRound::WEAPON_ATTACK_EXTRA_RIGHTHAND && (nEffectWeapon == CSWSEffectListHandler::ATTACK_BONUS_ONHAND || nEffectWeapon == CSWSEffectListHandler::ATTACK_BONUS_CWEAPON1))
                    bWeapon = TRUE;
                if (nWeaponType == CSWSCombatRound::WEAPON_ATTACK_EXTRA_UNARMED && nEffectWeapon == CSWSEffectListHandler::ATTACK_BONUS_UNARMED)
                    bWeapon = TRUE;
                if (nEffectRace != g_pRules->GetNumRaces() && nEffectRace != nRace)
                    continue;
                if (nEffectAlignment != 0 && nEffectAlignment != nAlignment)
                    continue;
                if (bWeapon != TRUE)
                    continue;

                if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_ATTACK_INCREASE)
                {
                    if (nEffectWeapon != CSWSEffectListHandler::ATTACK_BONUS_MISC)
                    {
                        nBonus += pEffect->GetInteger(0);
                        continue;
                    }
                    if (pEffect->GetSpellId() != CGameEffect::SPELL_ID_INVALID)
                    {
                        for (int i = 0; i < EFFECT_STACK_COUNT; i++)
                        {
                            if (m_nEffectBonusSpell[i] == pEffect->GetSpellId())
                            {
                                bFound = TRUE;
                                if (m_nEffectBonus[i] < pEffect->GetInteger(0))
                                {
                                    m_nEffectBonus[i] = pEffect->GetInteger(0);
                                    break;
                                }
                            }
                        }
                    }
                    if (!bFound)
                    {
                        for (int i = 0; i < EFFECT_STACK_COUNT; i++)
                        {
                            if (m_nEffectBonus[i] == -1)
                            {
                                m_nEffectBonusSpell[i] = pEffect->GetSpellId();
                                m_nEffectBonus[i] = pEffect->GetInteger(0);
                                break;
                            }
                        }
                    }
                }
                else if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_ATTACK_DECREASE)
                {
                    if (nEffectWeapon != CSWSEffectListHandler::ATTACK_BONUS_MISC)
                    {
                        nPenalty += pEffect->GetInteger(0);
                        continue;
                    }
                    if (pEffect->GetSpellId() != CGameEffect::SPELL_ID_INVALID)
                    {
                        for (int i = 0; i < EFFECT_STACK_COUNT; i++)
                        {
                            if (m_nEffectPenaltySpell[i] == pEffect->GetSpellId())
                            {
                                bFound = TRUE;
                                if (m_nEffectPenalty[i] < pEffect->GetInteger(0))
                                {
                                    m_nEffectPenalty[i] = pEffect->GetInteger(0);
                                    break;
                                }
                            }
                        }
                    }
                    if (!bFound)
                    {
                        for (int i = 0; i < EFFECT_STACK_COUNT; i++)
                        {
                            if (m_nEffectPenalty[i] == -1)
                            {
                                m_nEffectPenaltySpell[i] = pEffect->GetSpellId();
                                m_nEffectPenalty[i] = pEffect->GetInteger(0);
                                break;
                            }
                        }
                    }
                }
            }
        }
        nTotalBonus += nBonus;
        nTotalPenalty += nPenalty;
        for (int i = 0; i < EFFECT_STACK_COUNT; i++)
        {
            if (m_nEffectBonus[i] != -1)
                nTotalBonus += m_nEffectBonus[i];
            if (m_nEffectPenalty[i] != -1)
                nTotalPenalty += m_nEffectPenalty[i];
        }
        if (nTotalBonus > EFFECT_ATTACK_LIMIT)
            nTotalBonus = EFFECT_ATTACK_LIMIT;
        if (nTotalPenalty > EFFECT_ATTACK_LIMIT)
            nTotalPenalty = EFFECT_ATTACK_LIMIT;
        return nTotalBonus - nTotalPenalty;
    }

case EFFECT_BONUS_DAMAGE:
{
    int anTypedBonus[CSWSCombatAttackData::DAMAGE_COUNT] = {0};
    int anTypedPenalty[CSWSCombatAttackData::DAMAGE_COUNT] = {0};
    int anBonusType[EFFECT_STACK_COUNT] = {0};
    int anPenaltyType[EFFECT_STACK_COUNT] = {0};
    int nNumDice;
    int nDie;
    int nDamageIndex;
    int nRank = 0;
    int nOldRank = 0;
    nNumDice = 0;
    nDie = 0;
    nTotalBonus = 0;
    nTotalPenalty = 0;
    int nEffectDamageBonus = 0;
    int nEffectDamagePenalty = 0;
    C2DA* pDamage = g_pRules->Get2DArrays()->m_pIPRPDamage;
    if (lstEffects.num > 0)
    {
        for (nEffect = GetStats()->m_nDamageBonusPtr;
             nEffect < lstEffects.num; nEffect++)
        {
            CGameEffect* pEffect = lstEffects[nEffect];
            if (pEffect->GetEffectType() > CSWSEffectListHandler::EFFECT_DAMAGE_DECREASE)
                break;
            bFound = FALSE;
            int nDamageType = pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_TYPE);
            nEffectRace = pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_RACIAL_GROUP);
            int nEffectAlignment = pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_ALIGNMENT_GROUP2);
            int nEffectWeapon = pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_WEAPON);
            BOOL bWeaponMatch = FALSE;
            if (nEffectWeapon == CSWSEffectListHandler::DAMAGE_BONUS_MISC)
                bWeaponMatch = TRUE;
            if (nEffectWeapon == nWeaponType)
                bWeaponMatch = TRUE;
            if (pObject != NULL && pObject->AsSWSItem() != NULL &&
                pObject->GetId() != pEffect->GetCreator())
                bWeaponMatch = FALSE;
            if (nWeaponType == CSWSCombatRound::WEAPON_ATTACK_EXTRA_RIGHTHAND &&
                (nEffectWeapon == CSWSEffectListHandler::DAMAGE_BONUS_ONHAND ||
                 nEffectWeapon == CSWSEffectListHandler::DAMAGE_BONUS_CWEAPON1))
                bWeaponMatch = TRUE;
            if (nWeaponType == CSWSCombatRound::WEAPON_ATTACK_EXTRA_UNARMED &&
                nEffectWeapon == CSWSEffectListHandler::DAMAGE_BONUS_UNARMED)
                bWeaponMatch = TRUE;

            if (!(((nEffectRace == g_pRules->GetNumRaces() || nEffectRace == nRace) &&
                   (nEffectAlignment == 0 || nEffectAlignment == nAlignment) && bWeaponMatch == TRUE &&
                   ((!bElementalDamage && (nDamageType & DAMAGE_TYPE_PHYSICAL_MASK)) || (nDamageType & ~DAMAGE_TYPE_PHYSICAL_MASK))) ||
                  (bElementalDamage == TRUE && !(nDamageType & DAMAGE_TYPE_PHYSICAL_MASK))))
                continue;
            nDamageIndex = Log_Base2(nDamageType);
            if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_DAMAGE_INCREASE)
            {
                if (nEffectWeapon != CSWSEffectListHandler::DAMAGE_BONUS_MISC)
                {
                    pDamage->GetINTEntry(pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_BONUS),
                                         "Rank", &nRank);
                    nOldRank = pEffect->GetInteger(CSWSEffectListHandler::DAMAGE_INTEGER_BONUS);
                    int nDamage = 0;
                    if (nOldRank > 5)
                    {
                        pDamage->GetINTEntry(nOldRank, "NumDice", &nNumDice);
                        pDamage->GetINTEntry(nOldRank, "Die", &nDie);
                        if (bForceMax)
                        {
                            nDamage = nNumDice * nDie;
                            nCapped += nNumDice - nDamage;
                        }
                        else
                        {
                            BOOL bCritical = pAttack->m_nAttackResult ==
                                CSWSCombatAttackData::ATTACK_RESULT_CRITICAL_HIT;
                            int nMultiplier = bCritical ? GetStats()->GetCriticalHitMultiplier(bOffHand) : 1;
                            for (int nRoll = nMultiplier; nRoll > 0; nRoll--)
                                nDamage += g_pRules->RollDice(nNumDice, nDie);
                        }
                    }
                    else
                        nDamage = nOldRank;
                    anTypedBonus[nDamageIndex] += nDamage;
                }
                else
                {
                    if (pEffect->GetSpellId() != CGameEffect::SPELL_ID_INVALID)
                    {
                        for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectBonusSpell[nStack] == pEffect->GetSpellId() &&
                                anBonusType[nStack] == nDamageType)
                            {
                                bFound = TRUE;
                                pDamage->GetINTEntry(m_nEffectBonus[nStack], "Rank", &nOldRank);
                                if (nRank > nOldRank)
                                {
                                    m_nEffectBonus[nStack] = pEffect->GetInteger(
                                        CSWSEffectListHandler::DAMAGE_INTEGER_BONUS);
                                    break;
                                }
                            }
                        }
                    }
                    if (!bFound)
                    {
                        for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectBonus[nStack] == -1)
                            {
                                m_nEffectBonusSpell[nStack] = pEffect->GetSpellId();
                                m_nEffectBonus[nStack] = pEffect->GetInteger(
                                    CSWSEffectListHandler::DAMAGE_INTEGER_BONUS);
                                anBonusType[nStack] = nDamageType;
                                break;
                            }
                        }
                    }
                }
            }
            else if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_DAMAGE_DECREASE)
            {
                if (nEffectWeapon != CSWSEffectListHandler::ATTACK_BONUS_MISC)
                {
                    int nPenaltyRank;
                    pDamage->GetINTEntry(anTypedPenalty[nDamageIndex], "Rank", &nPenaltyRank);
                    if (nRank > nPenaltyRank)
                        anTypedPenalty[nDamageIndex] = pEffect->GetInteger(
                            CSWSEffectListHandler::DAMAGE_INTEGER_BONUS);
                }
                else
                {
                    if (pEffect->GetSpellId() != CGameEffect::SPELL_ID_INVALID)
                    {
                        for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectPenaltySpell[nStack] == pEffect->GetSpellId() &&
                                anPenaltyType[nStack] == nDamageType)
                            {
                                bFound = TRUE;
                                pDamage->GetINTEntry(m_nEffectPenalty[nStack], "Rank", &nOldRank);
                                if (nRank > nOldRank)
                                {
                                    m_nEffectPenalty[nStack] = pEffect->GetInteger(
                                        CSWSEffectListHandler::DAMAGE_INTEGER_BONUS);
                                    break;
                                }
                            }
                        }
                    }
                    if (!bFound)
                    {
                        for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectPenalty[nStack] == -1)
                            {
                                m_nEffectPenaltySpell[nStack] = pEffect->GetSpellId();
                                m_nEffectPenalty[nStack] = pEffect->GetInteger(
                                    CSWSEffectListHandler::DAMAGE_INTEGER_BONUS);
                                anPenaltyType[nStack] = nDamageType;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    int nLastDamageType;
    for (int nType = 0; nType < CSWSCombatAttackData::DAMAGE_COUNT; nType++)
    {
        nLastDamageType = 1 << nType;
        int nDamage = anTypedBonus[nType];
        if (nDamage > 0)
        {
            if (pObject != NULL)
            {
                nDamage = pObject->DoDamageImmunity(this, nDamage, nLastDamageType, bForceMax, TRUE);
                nDamage = pObject->DoDamageResistance(this, nDamage, nLastDamageType, bForceMax, TRUE, FALSE);
            }
            if (!bForceMax)
                pAttack->AddDamage(nLastDamageType, nDamage, TRUE);
            nTotalBonus += nDamage;
        }
        nDamage = 0;
        if (anTypedPenalty[nType] > 0)
        {
            nDamage = anTypedPenalty[nType];
            pAttack->AddDamage(nLastDamageType, -nDamage, TRUE);
        }
        nTotalPenalty += nDamage;
    }
    for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
    {
        int nDamage = 0;
        if (m_nEffectBonus[nStack] != -1)
        {
            nDamageIndex = Log_Base2(anBonusType[nStack]);
            if (m_nEffectBonus[nStack] > 5)
            {
                pDamage->GetINTEntry(m_nEffectBonus[nStack], "NumDice", &nNumDice);
                pDamage->GetINTEntry(m_nEffectBonus[nStack], "Die", &nDie);
                if (bForceMax == TRUE)
                    nDamage = nNumDice * nDie;
                else
                    nDamage = g_pRules->RollDice(nNumDice, nDie);
                if (bElementalDamage == TRUE)
                {
                    if (nDamageIndex != CSWSCombatAttackData::DAMAGE_INDEX_BLUDGEONING &&
                        nDamageIndex != CSWSCombatAttackData::DAMAGE_INDEX_PIERCING &&
                        nDamageIndex != CSWSCombatAttackData::DAMAGE_INDEX_SLASHING)
                    {
                        if (pObject != NULL)
                        {
                            nDamage = pObject->DoDamageImmunity(this, nDamage, nLastDamageType, bForceMax, TRUE);
                            nDamage = pObject->DoDamageResistance(this, nDamage, nLastDamageType, bForceMax, TRUE, FALSE);
                        }
                        if (!bForceMax)
                            pAttack->AddDamage(anBonusType[nStack], nDamage, TRUE);
                        nEffectDamageBonus += nDamage;
                    }
                }
                else
                    nEffectDamageBonus += nDamage;
            }
            else
            {
                nDamage = m_nEffectBonus[nStack];
                if (bElementalDamage == TRUE)
                {
                    if (nDamageIndex != CSWSCombatAttackData::DAMAGE_INDEX_BLUDGEONING &&
                        nDamageIndex != CSWSCombatAttackData::DAMAGE_INDEX_PIERCING &&
                        nDamageIndex != CSWSCombatAttackData::DAMAGE_INDEX_SLASHING)
                    {
                        if (pObject != NULL)
                        {
                            nDamage = pObject->DoDamageImmunity(this, nDamage, nLastDamageType, bForceMax, TRUE);
                            nDamage = pObject->DoDamageResistance(this, nDamage, nLastDamageType, bForceMax, TRUE, FALSE);
                        }
                        if (!bForceMax)
                            pAttack->AddDamage(anBonusType[nStack], nDamage, TRUE);
                        nEffectDamageBonus += nDamage;
                    }
                }
                else
                    nEffectDamageBonus += nDamage;
            }
        }
        if (m_nEffectPenalty[nStack] != -1)
        {
            nDamageIndex = Log_Base2(anPenaltyType[nStack]);
            if (m_nEffectPenalty[nStack] > 5)
            {
                pDamage->GetINTEntry(m_nEffectPenalty[nStack], "NumDice", &nNumDice);
                pDamage->GetINTEntry(m_nEffectPenalty[nStack], "Die", &nDie);
                if (bForceMax == TRUE)
                    nDamage = nNumDice * nDie;
                else
                    nDamage = g_pRules->RollDice(nNumDice, nDie);
                if (bElementalDamage == TRUE)
                {
                    if (nDamageIndex != CSWSCombatAttackData::DAMAGE_INDEX_BLUDGEONING &&
                        nDamageIndex != CSWSCombatAttackData::DAMAGE_INDEX_PIERCING &&
                        nDamageIndex != CSWSCombatAttackData::DAMAGE_INDEX_SLASHING)
                        pAttack->AddDamage(anPenaltyType[nStack], -nDamage, TRUE);
                }
                else
                    nEffectDamagePenalty += nDamage;
            }
            else
            {
                nDamage = m_nEffectPenalty[nStack];
                if (bElementalDamage == TRUE)
                {
                    if (nDamageIndex != CSWSCombatAttackData::DAMAGE_INDEX_BLUDGEONING &&
                        nDamageIndex != CSWSCombatAttackData::DAMAGE_INDEX_PIERCING &&
                        nDamageIndex != CSWSCombatAttackData::DAMAGE_INDEX_SLASHING)
                        pAttack->AddDamage(anPenaltyType[nStack], -nDamage, TRUE);
                }
                else
                    nEffectDamagePenalty += nDamage;
            }
        }
    }
    int nBonusTotal = nEffectDamageBonus + nTotalBonus;
    int nPenaltyTotal = nEffectDamagePenalty + nTotalPenalty;
    if (pnDamageBonus != NULL)
        *pnDamageBonus = nEffectDamageBonus - nEffectDamagePenalty;
    if (nBonusTotal > EFFECT_BONUS_LIMIT)
        nBonusTotal = EFFECT_BONUS_LIMIT;
    if (nPenaltyTotal > EFFECT_BONUS_LIMIT)
        nPenaltyTotal = EFFECT_BONUS_LIMIT;
    return nBonusTotal - nPenaltyTotal;
}

case EFFECT_BONUS_SAVING_THROW:
{
    int nStack;
    if (lstEffects.num > 0)
    {
        for (nEffect = GetStats()->m_nSavingThrowBonusPtr;
             nEffect < lstEffects.num; nEffect++)
        {
            CGameEffect* pEffect = lstEffects[nEffect];
            if (pEffect->GetEffectType() > CSWSEffectListHandler::EFFECT_SAVING_THROW_DECREASE)
                break;
            bFound = FALSE;
            pEffect->GetInteger(0);
            int nSave = pEffect->GetInteger(1);
            int nVersus = pEffect->GetInteger(2);
            nEffectRace = pEffect->GetInteger(3);
            int nEffectAlignment = pEffect->GetInteger(5);
            if (nSave != 0 && nSave != nSavingThrow)
                continue;
            if (nVersus != 0 && nVersus != nSpecificType)
                continue;
            if (nEffectRace != g_pRules->GetNumRaces() && nEffectRace != nRace)
                continue;
            if (nEffectAlignment != 0 && nEffectAlignment != nAlignment)
                continue;
            if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_SAVING_THROW_INCREASE)
            {
                pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(pEffect->GetCreator());
                if (pItem != NULL)
                {
                    for (nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                    {
                        if (m_oidEffectBonusCreator[nStack] == pItem->GetId())
                        {
                            bFound = TRUE;
                            if (m_nEffectBonus[nStack] < pEffect->GetInteger(0))
                            {
                                m_nEffectBonus[nStack] = pEffect->GetInteger(0);
                                break;
                            }
                        }
                    }
                    if (!bFound)
                    {
                        for (nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectBonus[nStack] == -1)
                            {
                                m_oidEffectBonusCreator[nStack] = pItem->GetId();
                                m_nEffectBonus[nStack] = pEffect->GetInteger(0);
                                break;
                            }
                        }
                    }
                }
                else
                {
                    if (pEffect->GetSpellId() != CGameEffect::SPELL_ID_INVALID)
                    {
                        for (nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectBonusSpell[nStack] == pEffect->GetSpellId())
                            {
                                bFound = TRUE;
                                if (m_nEffectBonus[nStack] < pEffect->GetInteger(0))
                                {
                                    m_nEffectBonus[nStack] = pEffect->GetInteger(0);
                                    break;
                                }
                            }
                        }
                    }
                    if (!bFound)
                    {
                        for (nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectBonus[nStack] == -1)
                            {
                                m_nEffectBonusSpell[nStack] = pEffect->GetSpellId();
                                m_nEffectBonus[nStack] = pEffect->GetInteger(0);
                                break;
                            }
                        }
                    }
                }
            }
            else if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_SAVING_THROW_DECREASE)
            {
                pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(pEffect->GetCreator());
                if (pItem != NULL)
                {
                    for (nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                    {
                        if (m_oidEffectPenaltyCreator[nStack] == pItem->GetId())
                        {
                            bFound = TRUE;
                            if (m_nEffectPenalty[nStack] < pEffect->GetInteger(0))
                            {
                                m_nEffectPenalty[nStack] = pEffect->GetInteger(0);
                                break;
                            }
                        }
                    }
                    if (!bFound)
                    {
                        for (nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectPenalty[nStack] == -1)
                            {
                                m_oidEffectPenaltyCreator[nStack] = pItem->GetId();
                                m_nEffectPenalty[nStack] = pEffect->GetInteger(0);
                                break;
                            }
                        }
                    }
                }
                else
                {
                    if (pEffect->GetSpellId() != CGameEffect::SPELL_ID_INVALID)
                    {
                        for (nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectPenaltySpell[nStack] == pEffect->GetSpellId())
                            {
                                bFound = TRUE;
                                if (m_nEffectPenalty[nStack] < pEffect->GetInteger(0))
                                {
                                    m_nEffectPenalty[nStack] = pEffect->GetInteger(0);
                                    break;
                                }
                            }
                        }
                    }
                    if (!bFound)
                    {
                        for (nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectPenalty[nStack] == -1)
                            {
                                m_nEffectPenaltySpell[nStack] = pEffect->GetSpellId();
                                m_nEffectPenalty[nStack] = pEffect->GetInteger(0);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    nTotalBonus = nTotalPenalty = 0;
    for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
    {
        if (m_nEffectBonus[nStack] != -1)
            nTotalBonus += m_nEffectBonus[nStack];
        if (m_nEffectPenalty[nStack] != -1)
            nTotalPenalty += m_nEffectPenalty[nStack];
    }
    int nSurvivalBonus = 0;
    if (m_pStats->HasFeat(CSWFeat::FEAT_SURVIVAL))
    {
        float fHealth = (float)GetCurrentHitPoints() / (float)GetMaxHitPoints() * 100.0f;
        if (fHealth < 50.0f && fHealth >= 40.0f)
            nSurvivalBonus = 1;
        else if (fHealth < 40.0f && fHealth >= 30.0f)
            nSurvivalBonus = 2;
        else if (fHealth < 30.0f && fHealth >= 20.0f)
            nSurvivalBonus = 3;
        else if (fHealth < 20.0f && fHealth >= 10.0f)
            nSurvivalBonus = 4;
        else if (fHealth < 10.0f && fHealth >= 0.0f)
            nSurvivalBonus = 5;
    }
    nTotalBonus += nSurvivalBonus;
    if (nTotalBonus > EFFECT_SAVING_THROW_LIMIT)
        nTotalBonus = EFFECT_SAVING_THROW_LIMIT;
    if (nTotalPenalty > EFFECT_SAVING_THROW_LIMIT)
        nTotalPenalty = EFFECT_SAVING_THROW_LIMIT;
    return nTotalBonus - nTotalPenalty;
}

case EFFECT_BONUS_ABILITY:
{
    int nPenalty;
    int nBonus = nPenalty = 0;
    if (lstEffects.num > 0)
    {
        for (nEffect = GetStats()->m_nAbilityPtr;
             nEffect < lstEffects.num; nEffect++)
        {
            CGameEffect* pEffect = lstEffects[nEffect];
            if (pEffect->GetEffectType() > CSWSEffectListHandler::EFFECT_ABILITY_DECREASE)
                break;
            bFound = FALSE;
            int nAbility = pEffect->GetInteger(0);
            pEffect->GetInteger(1);
            if (nAbility != nAbilityScore)
                continue;
            if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_ABILITY_INCREASE)
            {
                pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(pEffect->GetCreator());
                if (pItem != NULL)
                {
                    for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                    {
                        if (m_oidEffectBonusCreator[nStack] == pItem->GetId())
                        {
                            bFound = TRUE;
                            if (m_nEffectBonus[nStack] < pEffect->GetInteger(1))
                            {
                                m_nEffectBonus[nStack] = pEffect->GetInteger(1);
                                break;
                            }
                        }
                    }
                    if (!bFound)
                    {
                        for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectBonus[nStack] == -1)
                            {
                                m_oidEffectBonusCreator[nStack] = pItem->GetId();
                                m_nEffectBonus[nStack] = pEffect->GetInteger(1);
                                break;
                            }
                        }
                    }
                }
                else
                {
                    if (pEffect->GetSpellId() != CGameEffect::SPELL_ID_INVALID)
                    {
                        for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectBonusSpell[nStack] == pEffect->GetSpellId())
                            {
                                bFound = TRUE;
                                if (m_nEffectBonus[nStack] < pEffect->GetInteger(1))
                                {
                                    m_nEffectBonus[nStack] = pEffect->GetInteger(1);
                                    break;
                                }
                            }
                        }
                    }
                    if (!bFound)
                    {
                        for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectBonus[nStack] == -1)
                            {
                                m_nEffectBonusSpell[nStack] = pEffect->GetSpellId();
                                m_nEffectBonus[nStack] = pEffect->GetInteger(1);
                                break;
                            }
                        }
                    }
                }
            }
            else if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_ABILITY_DECREASE)
            {
                pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(pEffect->GetCreator());
                if (pItem != NULL)
                {
                    for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                    {
                        if (m_oidEffectPenaltyCreator[nStack] == pItem->GetId())
                        {
                            bFound = TRUE;
                            m_nEffectPenalty[nStack] += pEffect->GetInteger(1);
                        }
                    }
                    if (!bFound)
                    {
                        for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectPenalty[nStack] == -1)
                            {
                                m_oidEffectPenaltyCreator[nStack] = pItem->GetId();
                                m_nEffectPenalty[nStack] = pEffect->GetInteger(1);
                                break;
                            }
                        }
                    }
                }
                else
                {
                    if (pEffect->GetSpellId() != CGameEffect::SPELL_ID_INVALID)
                    {
                        for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectPenaltySpell[nStack] == pEffect->GetSpellId())
                            {
                                bFound = TRUE;
                                m_nEffectPenalty[nStack] += pEffect->GetInteger(1);
                            }
                        }
                    }
                    if (!bFound)
                    {
                        for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectPenalty[nStack] == -1)
                            {
                                m_nEffectPenaltySpell[nStack] = pEffect->GetSpellId();
                                m_nEffectPenalty[nStack] = pEffect->GetInteger(1);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
    {
        if (m_nEffectBonus[nStack] != -1)
            nBonus += m_nEffectBonus[nStack];
        if (m_nEffectPenalty[nStack] != -1)
            nPenalty += m_nEffectPenalty[nStack];
    }
    if (nBonus > EFFECT_ABILITY_BONUS_LIMIT)
        nBonus = EFFECT_ABILITY_BONUS_LIMIT;
    if (nPenalty > EFFECT_ABILITY_PENALTY_LIMIT)
        nPenalty = EFFECT_ABILITY_PENALTY_LIMIT;
    return nBonus - nPenalty;
}

case EFFECT_BONUS_SKILL:
{
    int nPenalty;
    int nBonus = nPenalty = 0;
    if (lstEffects.num > 0)
    {
        for (nEffect = GetStats()->m_nSkillBonusPtr;
             nEffect < lstEffects.num; nEffect++)
        {
            CGameEffect* pEffect = lstEffects[nEffect];
            if (pEffect->GetEffectType() > CSWSEffectListHandler::EFFECT_SKILL_DECREASE)
                break;
            bFound = FALSE;
            int nSkill = pEffect->GetInteger(0);
            pEffect->GetInteger(1);
            nEffectRace = pEffect->GetInteger(2);
            int nEffectAlignment = pEffect->GetInteger(4);
            if ((nSkill != EFFECT_SKILL_ALL && nSkill != nSkillType) ||
                (nEffectRace != g_pRules->GetNumRaces() && nEffectRace != nRace) ||
                (nEffectAlignment != 0 && nEffectAlignment != nAlignment))
                continue;
            if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_SKILL_INCREASE)
            {
                pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(pEffect->GetCreator());
                if (pItem != NULL)
                {
                    for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                    {
                        if (m_oidEffectBonusCreator[nStack] == pItem->GetId())
                        {
                            bFound = TRUE;
                            if (m_nEffectBonus[nStack] < pEffect->GetInteger(1))
                            {
                                m_nEffectBonus[nStack] = pEffect->GetInteger(1);
                                break;
                            }
                        }
                    }
                    if (!bFound)
                    {
                        for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectBonus[nStack] == -1)
                            {
                                m_oidEffectBonusCreator[nStack] = pItem->GetId();
                                m_nEffectBonus[nStack] = pEffect->GetInteger(1);
                                break;
                            }
                        }
                    }
                }
                else
                {
                    if (pEffect->GetSpellId() != CGameEffect::SPELL_ID_INVALID)
                    {
                        for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectBonusSpell[nStack] == pEffect->GetSpellId())
                            {
                                bFound = TRUE;
                                if (m_nEffectBonus[nStack] < pEffect->GetInteger(1))
                                {
                                    m_nEffectBonus[nStack] = pEffect->GetInteger(1);
                                    break;
                                }
                            }
                        }
                    }
                    if (!bFound)
                    {
                        for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectBonus[nStack] == -1)
                            {
                                m_nEffectBonusSpell[nStack] = pEffect->GetSpellId();
                                m_nEffectBonus[nStack] = pEffect->GetInteger(1);
                                break;
                            }
                        }
                    }
                }
            }
            else if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_SKILL_DECREASE)
            {
                pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(pEffect->GetCreator());
                if (pItem != NULL)
                {
                    for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                    {
                        if (m_oidEffectPenaltyCreator[nStack] == pItem->GetId())
                        {
                            bFound = TRUE;
                            if (m_nEffectPenalty[nStack] < pEffect->GetInteger(1))
                            {
                                m_nEffectPenalty[nStack] = pEffect->GetInteger(1);
                                break;
                            }
                        }
                    }
                    if (!bFound)
                    {
                        for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectPenalty[nStack] == -1)
                            {
                                m_oidEffectPenaltyCreator[nStack] = pItem->GetId();
                                m_nEffectPenalty[nStack] = pEffect->GetInteger(1);
                                break;
                            }
                        }
                    }
                }
                else
                {
                    if (pEffect->GetSpellId() != CGameEffect::SPELL_ID_INVALID)
                    {
                        for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectPenaltySpell[nStack] == pEffect->GetSpellId())
                            {
                                bFound = TRUE;
                                if (m_nEffectPenalty[nStack] < pEffect->GetInteger(1))
                                {
                                    m_nEffectPenalty[nStack] = pEffect->GetInteger(1);
                                    break;
                                }
                            }
                        }
                    }
                    if (!bFound)
                    {
                        for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
                        {
                            if (m_nEffectPenalty[nStack] == -1)
                            {
                                m_nEffectPenaltySpell[nStack] = pEffect->GetSpellId();
                                m_nEffectPenalty[nStack] = pEffect->GetInteger(1);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    for (int nStack = 0; nStack < EFFECT_STACK_COUNT; nStack++)
    {
        if (m_nEffectBonus[nStack] != -1)
            nBonus += m_nEffectBonus[nStack];
        if (m_nEffectPenalty[nStack] != -1)
            nPenalty += m_nEffectPenalty[nStack];
    }
    if (nBonus > EFFECT_SKILL_LIMIT)
        nBonus = EFFECT_SKILL_LIMIT;
    if (nPenalty > EFFECT_SKILL_LIMIT)
        nPenalty = EFFECT_SKILL_LIMIT;
    return nBonus - nPenalty;
}
    default:
        return 0;
    }
    if (nTotalBonus > EFFECT_ATTACK_LIMIT)
        nTotalBonus = EFFECT_ATTACK_LIMIT;
    if (nTotalPenalty > EFFECT_ATTACK_LIMIT)
        nTotalPenalty = EFFECT_ATTACK_LIMIT;
    return nTotalBonus - nTotalPenalty;
}
// PC 0x00517C60 GOG 0x00517CC0 Xbox 0x0018C810
void CSWSCreature::RemoveCombatInvisibilityEffects()
{
    int nEffect;
    CGameEffect* pEffect;

    nEffect = m_pStats->m_nInvisibilityPtr;
    while (nEffect < m_appliedEffects.num &&
           m_appliedEffects[nEffect]->m_nType <=
               CSWSEffectListHandler::EFFECT_SANCTUARY)
    {
        pEffect = m_appliedEffects[nEffect];
        if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_INVISIBILITY &&
            pEffect->GetInteger(0) == 1)
        {
            (this)->RemoveEffectById(pEffect->m_nID);
        }
        else if (pEffect->m_nType == CSWSEffectListHandler::EFFECT_SANCTUARY)
        {
            (this)->RemoveEffectById(pEffect->m_nID);
        }
        else
        {
            nEffect++;
        }
    }
}
// PC 0x0051F5E0 GOG 0x0051F640 Xbox 0x001942A0
BOOL CSWSCreature::GetIsInUseRange(OBJECT_ID oidObject, float fRange,
                                 BOOL bCheckTransparentDoors, BOOL bDoorSaber)
{
    CGameObject* pObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidObject);
    Vector vUsePosition;
    {
        float fUseRange = 0.0f;

        if (pObject == NULL || pObject->AsSWSObject() == NULL ||
            pObject->AsSWSObject()->GetArea() == NULL)
        {
            return FALSE;
        }

        OBJECT_ID oidArea = m_oidArea;
        if (oidArea != pObject->AsSWSObject()->m_oidArea)
            return FALSE;

        fRange += 0.1f;
        if (pObject->AsSWSTrigger() != NULL &&
            pObject->AsSWSTrigger()->m_nTriggerType != 0)
        {
            return pObject->AsSWSTrigger()->InTrigger(m_vPosition);
        }

        GetUseRange(oidObject, vUsePosition, fUseRange, FALSE, bDoorSaber);
        Vector vHit;
        Vector vStart = m_vPosition;
        Vector vEnd = vUsePosition;
        vStart.m_fZ += 1.5f;
        vEnd.m_fZ += 1.5f;
        OBJECT_ID oidHit;
        if (pObject->AsSWSObject()->GetArea()->ClearLineOfSight(
                vStart, vEnd, &vHit, &oidHit, GetId(), oidObject, bCheckTransparentDoors, FALSE))
        {
            vStart.m_fZ = 0.0f;
            vEnd.m_fZ = 0.0f;
            Vector vDelta = vEnd - vStart;
            fRange += fUseRange;
            if (vDelta * vDelta <= fRange * fRange)
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}
// PC 0x0051F7C0 GOG 0x0051F820 Xbox 0x00194490
void CSWSCreature::PacifyCreature()
{
    CSWSArea* pArea = (this)->GetArea();
    if (pArea != NULL)
    {
        for (int nObject = 0; nObject < pArea->m_aGameObjects.num; nObject++)
        {
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(
                pArea->m_aGameObjects[nObject]);
            if (pCreature != NULL &&
                (pCreature->m_oidAttemptedAttackTarget == m_nId ||
                 pCreature->m_oidAttackTarget == m_nId ||
                 pCreature->m_oidAttemptedSpellTarget == m_nId ||
                 pCreature->m_oidSpellTarget == m_nId ||
                 (pCreature)->m_oidLastHostileActor == m_nId))
            {
                pCreature->SetCombatState(FALSE, COMBAT_STATE_NOTIFY);
                if ((pCreature)->m_oidLastHostileActor == m_nId)
                {
                    (pCreature)->SetLastHostileActor(OBJECT_INVALID, TRUE);
                }
                pCreature->ClearHostileActionsVersus(this);
            }
        }
    }
}
// PC 0x00523260 GOG 0x005232C0 Xbox 0x00197DB0
BOOL CSWSCreature::AddUseTalentOnObjectActions(
    int nTalentType, int nTalentId, OBJECT_ID oidTarget,
    unsigned char nMultiClass, OBJECT_ID oidItem, int nItemProperty,
    unsigned char nSpellOption11, unsigned char nSpellOption2)
{
    CSWSCreature* pTarget =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidTarget);
    if (pTarget == NULL)
    {
        return FALSE;
    }

    if (!m_bCommandable)
    {
        return FALSE;
    }

    Vector vTarget = pTarget->m_vPosition;
    OBJECT_ID oidArea = GetArea()->GetId();
    OBJECT_ID oidPowerItem;
    int nPowerItemProperty;

    switch (nTalentType)
    {
        case CScriptTalent::TALENT_TYPE_SPELL:
            if (oidItem != OBJECT_INVALID &&
                nItemProperty != ITEM_PROPERTY_INVALID)
            {
                UseItem(oidItem, nItemProperty, 0, oidTarget, vTarget,
                        oidArea, FALSE);
                return TRUE;
            }
            if (GetStats()->GetItemDetailsForPower(
                    nTalentId, oidPowerItem, nPowerItemProperty) == TRUE)
            {
                UseItem(oidPowerItem, nPowerItemProperty, 0, oidTarget,
                        vTarget, oidArea, FALSE);
                return TRUE;
            }
            AddCastSpellActions(nTalentId, nMultiClass, 0, nSpellOption2, FALSE,
                                vTarget, oidTarget, 0, FALSE, FALSE, FALSE, 0, FALSE, SPELL_ACTION_OPTION10_UNSET,
                                nSpellOption11, FALSE);
            return TRUE;
        case CScriptTalent::TALENT_TYPE_FEAT:
            AddAttackActions(oidTarget, nTalentId, 0, FALSE, TRUE, FALSE, FALSE, 1,
                             CSWSCombatRound::ATTACK_ANIMATION_DEFAULT, CSWSCombatRound::FEAT_ATTACK_TIME,
                             1, FALSE, 0, CSWSCombatRound::ATTACK_ACTION_OPTION_DEFAULT, 0);
            return TRUE;
        case CScriptTalent::TALENT_TYPE_SKILL:
            UseSkill(nTalentId, 0, oidTarget, vTarget, oidArea);
            return TRUE;
    }
    return TRUE;
}
// PC 0x00523410 GOG 0x00523470 Xbox 0x00197F60
BOOL CSWSCreature::EquipMostDamagingMeleeWeapon(OBJECT_ID oidTarget,
                                              BOOL bOffHand, BOOL bRecursive)
{
    CSWSObject* pTarget = NULL;
    CSWSCreature* pTargetCreature = NULL;

    if (GetItemRepository(TRUE) == NULL)
        return FALSE;

    CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsSWSObject() != NULL)
    {
        pTarget = pObject->AsSWSObject();
        if (pTarget->AsSWSCreature() != NULL)
            pTargetCreature = pTarget->AsSWSCreature();
    }

    unsigned long nSlot;
    if (!bOffHand)
    {
        int nAttackType = m_pcCombatRound->GetWeaponAttackType();
        if (nAttackType == CSWSCombatRound::WEAPON_ATTACK_CREATURE1)
            nSlot = INVENTORY_SLOT_CREATUREWEAPON1;
        else if (nAttackType == CSWSCombatRound::WEAPON_ATTACK_CREATURE2)
            nSlot = INVENTORY_SLOT_CREATUREWEAPON2;
        else if (nAttackType == CSWSCombatRound::WEAPON_ATTACK_CREATURE3)
            nSlot = INVENTORY_SLOT_CREATUREWEAPON3;
        else
            nSlot = INVENTORY_SLOT_RIGHTHAND;
    }
    else
        nSlot = INVENTORY_SLOT_LEFTHAND;

    CSWSItem* pOldWeapon = m_pInventory->GetItemInSlot(nSlot);
    if (pOldWeapon != NULL &&
        g_pRules->GetBaseItemArray()->GetBaseItem(pOldWeapon->GetBaseItemType())->m_nRangedWeapon > 0)
    {
        UnequipItem(pOldWeapon);
        GetItemRepository(TRUE)->AddItem(&pOldWeapon, FALSE, FALSE, TRUE);
        pOldWeapon = NULL;
        if (nSlot == INVENTORY_SLOT_RIGHTHAND)
        {
            CSWSItem* pOffHand = m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
            if (pOffHand != NULL)
            {
                UnequipItem(pOffHand);
                GetItemRepository(TRUE)->AddItem(&pOffHand, FALSE, FALSE, TRUE);
            }
        }
    }
    if (bOffHand == TRUE && pOldWeapon == NULL)
    {
        CSWSItem* pRightHand = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
        if (pRightHand != NULL &&
            g_pRules->m_pBaseItemArray->GetBaseItem(pRightHand->GetBaseItemType())->m_nWeaponWield == CSWBaseItem::WIELD_DOUBLE_WEAPON)
        {
            pOldWeapon = pRightHand;
            nSlot = INVENTORY_SLOT_RIGHTHAND;
        }
    }
    if (pOldWeapon != NULL)
    {
        UnequipItem(pOldWeapon);
        GetItemRepository(TRUE)->AddItem(&pOldWeapon, FALSE, FALSE, TRUE);
    }

    CSWSItem* pBestWeapon = NULL;
    GetStats()->GetDamageRoll(pTarget, FALSE, FALSE, FALSE, TRUE, TRUE);
    CalculateMaxElementalDamage(pTargetCreature, FALSE);
    int nBestDamage = 0;
    for (unsigned long nItem = 0; nItem < GetItemRepository(TRUE)->GetNumItems(); nItem++)
    {
        CSWSItem* pItem = GetItemRepository(TRUE)->ItemListGetItem(nItem);
        if (pItem != NULL)
        {
            CSWBaseItem* pBaseItem = g_pRules->GetBaseItemArray()->GetBaseItem(pItem->GetBaseItemType());
            if (pBaseItem != NULL && pBaseItem->m_nWeaponType != 0)
            {
                unsigned long nEquipSlot = nSlot;
                int nWeaponSize = GetRelativeWeaponSize(pItem);
                if ((!bOffHand && CanEquipItem(pItem, &nEquipSlot, FALSE, FALSE, TRUE)) ||
                    (bOffHand && CanEquipItem(pItem, &nEquipSlot, FALSE, FALSE, TRUE) == EQUIP_ITEM_OK))
                {
                    if (pBaseItem->m_nRangedWeapon <= 0 && pBaseItem->m_nWeaponType != 0 &&
                        (!bOffHand || (nWeaponSize < 1 && nWeaponSize != -10)))
                    {
                        EquipItem(nEquipSlot, pItem, TRUE, FALSE, FALSE);
                        int nDamage = GetStats()->GetDamageRoll(pTarget, bOffHand, FALSE, FALSE, TRUE, TRUE);
                        nDamage += CalculateMaxElementalDamage(pTargetCreature, bOffHand);
                        if (nDamage >= nBestDamage)
                        {
                            nBestDamage = nDamage;
                            pBestWeapon = pItem;
                        }
                        UnequipItem(pItem);
                    }
                }
            }
        }
    }
    if (pOldWeapon != NULL)
    {
        GetItemRepository(TRUE)->RemoveItem(pOldWeapon);
        EquipItem(nSlot, pOldWeapon, TRUE, FALSE, FALSE);
    }
    if (pBestWeapon == NULL)
    {
        if (pOldWeapon != NULL && oidTarget != OBJECT_INVALID && !bRecursive)
        {
            EquipMostDamagingMeleeWeapon(OBJECT_INVALID, bOffHand, TRUE);
            return TRUE;
        }
    }
    else if (pOldWeapon == NULL || pOldWeapon->GetId() != pBestWeapon->GetId())
        AddEquipItemActions(pBestWeapon, nSlot, FALSE, FALSE, FALSE, FALSE, FALSE);
    return TRUE;
}
// PC 0x00523950 GOG 0x005239B0 Xbox 0x001984A0
BOOL CSWSCreature::EquipMostDamagingRangedWeapon(OBJECT_ID oidTarget)
{
    CSWSCreature* pTargetCreature = NULL;
    CSWSItem* pOldWeapon = NULL;
    int nBestAttackModifier = -30;
    CSWSItem* pBestWeapon = NULL;

    if (GetItemRepository(TRUE) == NULL)
        return FALSE;

    CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsSWSObject() != NULL)
    {
        CSWSObject* pTarget = pObject->AsSWSObject();
        if (pTarget->AsSWSCreature() != NULL)
            pTargetCreature = pTarget->AsSWSCreature();
    }

    pOldWeapon = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    if (pOldWeapon != NULL)
    {
        CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(pOldWeapon->GetBaseItemType());
        if (pBaseItem != NULL && pBaseItem->m_nRangedWeapon > 0)
        {
            pBestWeapon = pOldWeapon;
            nBestAttackModifier = m_pStats->GetAttackModifierVersus(pTargetCreature);
        }
    }
    if (pOldWeapon != NULL)
    {
        UnequipItem(pOldWeapon);
        GetItemRepository(TRUE)->AddItem(&pOldWeapon, FALSE, FALSE, TRUE);
        CSWSItem* pOffHand = m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
        if (pOffHand != NULL)
        {
            UnequipItem(pOffHand);
            GetItemRepository(TRUE)->AddItem(&pOffHand, FALSE, FALSE, TRUE);
        }
    }

    unsigned long nEquipSlot;
    for (unsigned long nItem = 0; nItem < GetItemRepository(TRUE)->GetNumItems(); nItem++)
    {
        CSWSItem* pItem = GetItemRepository(TRUE)->ItemListGetItem(nItem);
        if (pItem != NULL)
        {
            CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType());
            if (pBaseItem != NULL && pBaseItem->m_nWeaponType != 0)
            {
                nEquipSlot = INVENTORY_SLOT_RIGHTHAND;
                if (CanEquipItem(pItem, &nEquipSlot, FALSE, FALSE, TRUE) &&
                    pBaseItem->m_nRangedWeapon > 0)
                {
                    EquipItem(nEquipSlot, pItem, TRUE, FALSE, FALSE);
                    int nAttackModifier = m_pStats->GetAttackModifierVersus(pTargetCreature);
                    if (nAttackModifier > nBestAttackModifier)
                    {
                        nBestAttackModifier = nAttackModifier;
                        pBestWeapon = pItem;
                    }
                    UnequipItem(pItem);
                }
            }
        }
    }
    if (pOldWeapon != NULL)
    {
        GetItemRepository(TRUE)->RemoveItem(pOldWeapon);
        EquipItem(INVENTORY_SLOT_RIGHTHAND, pOldWeapon, TRUE, FALSE, FALSE);
    }
    if (pBestWeapon != NULL && pOldWeapon != pBestWeapon)
    {
        unsigned long nSlot = INVENTORY_SLOT_RIGHTHAND;
        AddEquipItemActions(pBestWeapon, nSlot, FALSE, FALSE, FALSE, FALSE, FALSE);
        return TRUE;
    }
    return FALSE;
}
// PC 0x00523CF0 GOG 0x00523D50 Xbox 0x00198830
CExoArrayList<CGameEffect*> CSWSCreature::GetFilteredEffectList(unsigned char nType)
{
    CExoArrayList<CGameEffect*> lstEffects;
    BOOL bFound = FALSE;
    int nIndex;
    int nFiltered;
    CGameEffect* pEffect;
    CGameEffect* pPrevious;
    int nPreviousRank;
    CExoArrayList<CGameEffect*>* pEffects = &m_appliedEffects;
    switch (nType)
    {
    case FILTERED_EFFECT_ATTACK:
    {
        if (pEffects->num > 0)
        {
            for (nIndex = m_pStats->m_nAttackBonusPtr;
                 nIndex < pEffects->num &&
                 (*pEffects)[nIndex]->GetEffectType() <=
                     CSWSEffectListHandler::EFFECT_ATTACK_DECREASE; nIndex++)
            {
                pEffect = (*pEffects)[nIndex];
                if (pEffect->GetEffectType() != CSWSEffectListHandler::EFFECT_ATTACK_INCREASE &&
                    pEffect->GetEffectType() != CSWSEffectListHandler::EFFECT_ATTACK_DECREASE)
                    continue;
                for (nFiltered = 0; nFiltered < lstEffects.num; nFiltered++)
                {
                    bFound = FALSE;
                    pPrevious = lstEffects[nFiltered];
                    if (pPrevious->GetEffectType() == pEffect->m_nType &&
                        pPrevious->GetInteger(1) == pEffect->GetInteger(1) &&
                        pPrevious->GetInteger(2) == pEffect->GetInteger(2) &&
                        pPrevious->GetInteger(3) == pEffect->GetInteger(3) &&
                        pPrevious->GetInteger(4) == pEffect->GetInteger(4) &&
                        (pPrevious->GetSpellId() == CGameEffect::SPELL_ID_INVALID ||
                         pEffect->GetSpellId() == CGameEffect::SPELL_ID_INVALID ||
                         pPrevious->GetSpellId() == pEffect->GetSpellId()))
                    {
                        bFound = TRUE;
                        break;
                    }
                }
                if (bFound == TRUE)
                {
                    if (pEffect->GetInteger(0) > pPrevious->GetInteger(0))
                        lstEffects[nFiltered] = pEffect;
                }
                else
                {
                    lstEffects.Add(pEffect);
                }
            }
        }
        return lstEffects;
    }
    case FILTERED_EFFECT_DAMAGE:
    {
        if (pEffects->num > 0)
        {
            for (nIndex = m_pStats->m_nDamageBonusPtr;
                 nIndex < pEffects->num &&
                 (*pEffects)[nIndex]->GetEffectType() <=
                     CSWSEffectListHandler::EFFECT_DAMAGE_DECREASE; nIndex++)
            {
                bFound = FALSE;
                pEffect = (*pEffects)[nIndex];
                if (pEffect->GetEffectType() != CSWSEffectListHandler::EFFECT_DAMAGE_INCREASE &&
                    pEffect->GetEffectType() != CSWSEffectListHandler::EFFECT_DAMAGE_DECREASE)
                    continue;
                for (nFiltered = 0; nFiltered < lstEffects.num; nFiltered++)
                {
                    bFound = FALSE;
                    pPrevious = lstEffects[nFiltered];
                    if (pPrevious->GetEffectType() == pEffect->m_nType &&
                        pPrevious->GetInteger(1) == pEffect->GetInteger(1) &&
                        pPrevious->GetInteger(2) == pEffect->GetInteger(2) &&
                        pPrevious->GetInteger(3) == pEffect->GetInteger(3) &&
                        pPrevious->GetInteger(4) == pEffect->GetInteger(4) &&
                        pPrevious->GetInteger(5) == pEffect->GetInteger(5) &&
                        (pPrevious->GetSpellId() == CGameEffect::SPELL_ID_INVALID ||
                         pEffect->GetSpellId() == CGameEffect::SPELL_ID_INVALID ||
                         pPrevious->GetSpellId() == pEffect->GetSpellId()))
                    {
                        bFound = TRUE;
                        break;
                    }
                }
                if (bFound == TRUE)
                {
                    Log_Base2(pEffect->GetInteger(1));
                    int nRank;
                    {
                        CExoString sColumn("Rank");
                        C2DA* pTable = g_pRules->Get2DArrays()->m_pIPRPDamage;
                        pTable->GetINTEntry(pEffect->GetInteger(0), sColumn, &nRank);
                    }
                    {
                        CExoString sColumn("Rank");
                        C2DA* pTable = g_pRules->Get2DArrays()->m_pIPRPDamage;
                        pTable->GetINTEntry(pPrevious->GetInteger(0), sColumn, &nPreviousRank);
                    }
                    if (nRank > nPreviousRank)
                        lstEffects[nFiltered] = pEffect;
                }
                else
                {
                    lstEffects.Add(pEffect);
                }
            }
        }
        return lstEffects;
    }
    default:
        return lstEffects;
    }
}
// PC 0x005241A0 GOG 0x00524200 Xbox 0x00198C80
BOOL CSWSCreature::GetInvisible(CSWSObject* pObject)
{
    if (pObject->AsSWSCreature() != NULL)
    {
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        int nRace = pCreature->GetStats()->m_nRace;
        int nAlignment = pCreature->GetStats()->GetGoodEvilAlignment();
        for (int nEffect = GetStats()->m_nInvisibilityPtr;
             nEffect < m_appliedEffects.num &&
             m_appliedEffects[nEffect]->GetEffectType() <=
                 CSWSEffectListHandler::EFFECT_SANCTUARY; nEffect++)
        {
            CGameEffect* pEffect = m_appliedEffects[nEffect];
            if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_INVISIBILITY)
            {
                if ((nRace == pEffect->GetInteger(CSWSEffectListHandler::INVISIBILITY_INTEGER_RACIAL_GROUP) ||
                     g_pRules->GetNumRaces() == pEffect->GetInteger(CSWSEffectListHandler::INVISIBILITY_INTEGER_RACIAL_GROUP)) &&
                    (nAlignment == pEffect->GetInteger(CSWSEffectListHandler::INVISIBILITY_INTEGER_ALIGNMENT) ||
                     pEffect->GetInteger(CSWSEffectListHandler::INVISIBILITY_INTEGER_ALIGNMENT) == CSWSEffectListHandler::ALIGNMENT_ALL))
                {
                    if (pEffect->GetInteger(CSWSEffectListHandler::INVISIBILITY_INTEGER_TYPE) == CSWSEffectListHandler::INVISIBILITY_TYPE_NORMAL ||
                        pEffect->GetInteger(CSWSEffectListHandler::INVISIBILITY_INTEGER_TYPE) == CSWSEffectListHandler::INVISIBILITY_TYPE_IMPROVED)
                    {
                        if ((pCreature->m_nVisionType & (VISION_SEE_INVISIBLE | VISION_TRUESEEING)) != 0)
                        {
                            return FALSE;
                        }
                    }
                    else if (pEffect->GetInteger(CSWSEffectListHandler::INVISIBILITY_INTEGER_TYPE) == CSWSEffectListHandler::INVISIBILITY_TYPE_DARKNESS &&
                             (pCreature->m_nVisionType & (VISION_ULTRAVISION | VISION_TRUESEEING)) != 0)
                    {
                        return FALSE;
                    }
                    return TRUE;
                }
            }
            else if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_SANCTUARY &&
                     pCreature->GetAIStateReputation(GetId()) == AI_STATE_REPUTATION_ENEMY &&
                     (nRace == pEffect->GetInteger(CSWSEffectListHandler::SANCTUARY_INTEGER_RACIAL_GROUP) ||
                      g_pRules->GetNumRaces() == pEffect->GetInteger(CSWSEffectListHandler::SANCTUARY_INTEGER_RACIAL_GROUP)) &&
                     (nAlignment == pEffect->GetInteger(CSWSEffectListHandler::SANCTUARY_INTEGER_ALIGNMENT) ||
                      pEffect->GetInteger(CSWSEffectListHandler::SANCTUARY_INTEGER_ALIGNMENT) == CSWSEffectListHandler::ALIGNMENT_ALL))
            {
                CSWVisibilityNode* pNode = pCreature->GetVisibleListElement(GetId());
                if (pNode != NULL)
                {
                    unsigned char nSanctuary =
                        pNode->m_nSanctuary;
                    if (nSanctuary == CSWVisibilityNode::SANCTUARY_SAVE_FAILED)
                    {
                        if ((pCreature->m_nVisionType & VISION_TRUESEEING) != 0)
                        {
                            return FALSE;
                        }
                        return TRUE;
                    }
                    else if (nSanctuary == CSWVisibilityNode::SANCTUARY_SAVE_SUCCEEDED)
                    {
                        return FALSE;
                    }
                    else if (nSanctuary == CSWVisibilityNode::SANCTUARY_SAVE_NOT_ROLLED)
                    {
                        if (pCreature->SavingThrowRoll(SAVING_THROW_WILL,
                                pEffect->GetInteger(CSWSEffectListHandler::SANCTUARY_INTEGER_SAVE_DC), SAVING_THROW_TYPE_NONE) == SAVING_THROW_RESULT_FAILED)
                        {
                            PacifyCreature(pCreature->GetId());
                            pCreature->AddToVisibleList(GetId(), FALSE, FALSE,
                                CSWVisibilityNode::SANCTUARY_SAVE_FAILED);
                            return TRUE;
                        }
                        else
                        {
                            pCreature->AddToVisibleList(GetId(), FALSE, FALSE,
                                CSWVisibilityNode::SANCTUARY_SAVE_SUCCEEDED);
                        }
                    }
                }
                else
                {
                    if (pCreature->SavingThrowRoll(SAVING_THROW_WILL,
                            pEffect->GetInteger(CSWSEffectListHandler::SANCTUARY_INTEGER_SAVE_DC), SAVING_THROW_TYPE_NONE) == SAVING_THROW_RESULT_FAILED)
                    {
                        PacifyCreature(pCreature->GetId());
                        pCreature->AddToVisibleList(GetId(), FALSE, FALSE,
                            CSWVisibilityNode::SANCTUARY_SAVE_FAILED);
                        return TRUE;
                    }
                    else
                    {
                        pCreature->AddToVisibleList(GetId(), FALSE, FALSE,
                            CSWVisibilityNode::SANCTUARY_SAVE_SUCCEEDED);
                    }
                }
            }
        }
    }
    return FALSE;
}
#ifndef _XBOX

void CSWSCreature::GetSpikeDetails(CExoArrayList<CSWGuiInterfaceAction>& lstActions,
                                   unsigned char nSpikeType)
{
    CItemRepository* pRepository = GetItemRepository(TRUE);
    CExoString sName;
    int nLanguage = g_pAppManager->GetClientExoApp()->GetClientLanguage();
    int nAction = lstActions.num;

    if (pRepository == NULL)
    {
        return;
    }

    for (unsigned long i = 0; i < pRepository->m_lstItems.num; i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL &&
            pItem->GetBaseItem()->m_nItemType != CSWBaseItem::ITEM_TYPE_SPIKE)
        {
            continue;
        }

        CSWItemProperty* pProperty;
        if (nSpikeType == 1)
        {
            if (pItem->GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_SECURITY_SPIKE) &&
                pItem->GetPropertyByType(&pProperty, CSWItemProperty::ITEM_PROPERTY_SECURITY_SPIKE) &&
                pProperty != NULL)
            {
                lstActions.SetSize(nAction + 1);
                pItem->m_sLocalizedName.GetString(nLanguage, &sName, 0);
                lstActions[nAction].m_sName = sName;
                lstActions[nAction].m_nAction = pItem->GetId() | OBJECT_LISTTYPE_MASK;
                lstActions[nAction].m_resIcon = pItem->GetIcon();
                int nStackSize = pItem->m_nStackSize;
                if (nStackSize <= pItem->m_nCharges)
                {
                    nStackSize = pItem->m_nCharges;
                }
                lstActions[nAction].m_nStackSize = nStackSize;
                nAction++;
            }
        }
        else if (nSpikeType == 0)
        {
            if (pItem->GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_COMPUTER_SPIKE) &&
                pItem->GetPropertyByType(&pProperty, CSWItemProperty::ITEM_PROPERTY_COMPUTER_SPIKE) &&
                pProperty != NULL)
            {
                lstActions.SetSize(nAction + 1);
                pItem->m_sLocalizedName.GetString(nLanguage, &sName, 0);
                lstActions[nAction].m_sName = sName;
                lstActions[nAction].m_nAction = pItem->GetId() | OBJECT_LISTTYPE_MASK;
                lstActions[nAction].m_resIcon = pItem->GetIcon();
                nAction++;
            }
        }
    }
}
#endif
// PC 0x0051F880 GOG 0x0051F8E0 Xbox 0x00194550
void CSWSCreature::PacifyCreature(OBJECT_ID oidCreature)
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature = pServer->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL &&
        (pCreature->m_oidAttemptedAttackTarget == m_nId ||
         pCreature->m_oidAttackTarget == m_nId ||
         pCreature->m_oidAttemptedSpellTarget == m_nId ||
         pCreature->m_oidSpellTarget == m_nId ||
         (pCreature)->m_oidLastHostileActor == m_nId))
    {
        pCreature->SetCombatState(FALSE, COMBAT_STATE_NOTIFY);
        if ((pCreature)->m_oidLastHostileActor == m_nId)
        {
            (pCreature)->SetLastHostileActor(OBJECT_INVALID, TRUE);
        }
        pCreature->ClearHostileActionsVersus(this);
    }
}
// PC 0x0051F900 GOG 0x0051F960 Xbox 0x001945D0
void CSWSCreature::CancelCombat(BOOL bNotify)
{
    CSWCCreature* pClientCreature;

    (this)->ClearAllActions(TRUE);
    SetCombatState(FALSE, COMBAT_STATE_NOTIFY);
    (this)->SetLastHostileActor(OBJECT_INVALID,
                                             TRUE);
    ClearHostileActionsVersus(NULL);
    m_pcCombatRound->EndCombatRound(bNotify);
    m_pcCombatRound->m_oidRoundTarget = OBJECT_INVALID;

    pClientCreature = GetClientCreature();
    if (pClientCreature != NULL)
    {
        pClientCreature->SetCombatMode(FALSE);
    }
}

// Dead code: not in the PC executable
int CSWSCreature::GetTurnResistanceHD()
{
    return 0;
}
// PC 0x00517CF0 GOG 0x00517D50 Xbox 0x0018C8A0
BOOL CSWSCreature::GetUseRange(OBJECT_ID oidObject, Vector& vPosition,
                             float& fRange, BOOL bIgnorePreciseUse,
                             BOOL bDoorSaberRange)
{
    CGameObject* pObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidObject);
    fRange = GetPathfindInformation()->m_fPersonalSpace;
    if (pObject == NULL || pObject->AsSWSObject() == NULL ||
        pObject->AsSWSObject()->GetArea() == NULL)
    {
        return FALSE;
    }

    switch (pObject->m_nObjectType)
    {
    case SW_OBJECT_TYPE_CREATURE:
        if (oidObject == GetPathfindInformation()->m_oidUseTarget &&
            GetPathfindInformation()->m_oidUseTarget != OBJECT_INVALID)
            fRange = GetPathfindInformation()->m_fTargetUseRange;
        else
            fRange = GetPathfindInformation()->GetCreaturePersonalSpace() + 0.3f;
        vPosition = pObject->AsSWSObject()->m_vPosition;
        pObject->AsSWSCreature();
        fRange = 1.4f;
        return TRUE;

    case SW_OBJECT_TYPE_PLACEABLE:
        vPosition = pObject->AsSWSPlaceable()->GetNearestActionPoint(m_vPosition);
        if (pObject->AsSWSPlaceable()->m_bPreciseUse &&
            !bIgnorePreciseUse &&
            GetArea()->TestSafeLocationPoint(vPosition, GetPathfindInformation()) == TRUE)
            fRange = 0.1f;
        else
            fRange += 0.75f;
        if (pObject->AsSWSPlaceable()->m_bIsCorpse)
            fRange += 5.0f;
        return TRUE;

    case SW_OBJECT_TYPE_DOOR:
        {
            BOOL bDoorSaber = FALSE;
            CExoLinkedList<CSWSObjectActionNode>* pActions = &AsSWSObject()->m_lQueuedActions;
            if (pActions != NULL)
            {
                CSWSObjectActionNode* pAction = pActions->GetHead();
                CExoLinkedListNode* pPos = pActions->GetHeadPos();
                while (pAction != NULL)
                {
                    if ((unsigned short)pAction->m_nActionId == ACTION_DOOR_SABER)
                    {
                        bDoorSaber = TRUE;
                        break;
                    }
                    pAction = pActions->GetNext(pPos);
                }
            }
            vPosition = pObject->AsSWSDoor()->GetNearestActionPoint(m_vPosition);
            vPosition.m_fZ = pObject->AsSWSDoor()->GetArea()
                                ->ComputeHeight(vPosition, TRUE, NULL);
            if (oidObject == GetPathfindInformation()->m_oidUseTarget &&
                GetPathfindInformation()->m_oidUseTarget != OBJECT_INVALID)
            {
                float fTargetRange = GetPathfindInformation()->m_fTargetUseRange;
                fRange += fTargetRange;
            }
            else if (bDoorSaber || bDoorSaberRange)
            {
                fRange = 1.0f;
            }
            else
            {
                if (pObject->AsSWSDoor()->m_bPreciseUse &&
                    pObject->AsSWSDoor()->m_bLocked && !bIgnorePreciseUse &&
                    GetArea()->TestSafeLocationPoint(vPosition, GetPathfindInformation()) == TRUE)
                    fRange = 0.1f;
                else
                    fRange += 0.75f;
            }
        }
        return TRUE;

    case SW_OBJECT_TYPE_TRIGGER:
        {
            CSWSTrigger* pTrigger = pObject->AsSWSTrigger();
            if (pTrigger->m_nTriggerType != 0)
                vPosition = pTrigger->m_vPosition;
            else
            {
                pTrigger->CalculateNearestPoint(m_vPosition, &vPosition);
                fRange += 0.5f;
            }
        }
        return TRUE;

    default:
        vPosition = pObject->AsSWSObject()->m_vPosition;
        return TRUE;
    }
}
// PC 0x005180A0 GOG 0x00518100 Xbox 0x0018CC90
void CSWSCreature::ClearHostileActionsVersus(CSWSCreature* pCreature)
{
    CSWSObjectActionNode* pAction;
    int nGroups;
    CExoLinkedList<CSWSObjectActionNode>* pActions = &m_lQueuedActions;
    if (pActions != NULL)
    {
        nGroups = GetNumActionGroups();
        for (int nGroup = 0; nGroup < nGroups; nGroup++)
        {
            CExoLinkedListNode* pPosition = GetPositionByGroupIndex(nGroup);
            if (pPosition != NULL)
            {
                CSWSObjectActionNode* pNode = pActions->GetAtPos(pPosition);
                if (pNode != NULL)
                {
                    unsigned short nGroupId = pNode->m_nGroupActionId;
                    if (GetActionByGroupId(nGroupId, &pAction) != ACTION_TYPE_INVALID &&
                        pAction != NULL)
                    {
                        if (pAction->m_nActionId == ACTION_PHYSICAL_ATTACKS)
                        {
                            if (pCreature == NULL ||
                                (OBJECT_ID)pAction->m_pParameter[CSWSObjectActionNode::PHYSICAL_ATTACK_TARGET_PARAMETER] == pCreature->GetId())
                            {
                                RemoveGroup(nGroupId);
                                nGroup = 0;
                            }
                        }
                        else if (pAction->m_nActionId == ACTION_CAST_SPELL)
                        {
                            if (pCreature == NULL ||
                                (OBJECT_ID)pAction->m_pParameter[CSWSObjectActionNode::SPELL_TARGET_PARAMETER] == pCreature->GetId())
                            {
                                RemoveGroup(nGroupId);
                                nGroup = 0;
                            }
                        }
                        else if (pAction->m_nActionId == ACTION_ITEM_CAST_SPELL)
                        {
                            if (pCreature == NULL ||
                                (OBJECT_ID)pAction->m_pParameter[CSWSObjectActionNode::ITEM_SPELL_TARGET_PARAMETER] == pCreature->GetId())
                            {
                                RemoveGroup(nGroupId);
                                nGroup = 0;
                            }
                        }
                    }
                }
            }
        }
    }
}
// PC 0x00518170 GOG 0x005181D0 Xbox 0x0018CD60
BOOL CSWSCreature::GetIsCreatureBumpable(CSWSCreature* pCreature)
{
    if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState != 0)
        return FALSE;

    CSWCCreature* pCharacter = g_pAppManager->m_pClientExoApp->GetSWParty()->GetCharacter(0);
    if (pCharacter == NULL)
        return FALSE;

    if (g_pAppManager->GetClientExoApp()->ServerToClientObjectId(GetId()) == pCharacter->GetId() &&
        (pCreature->m_bInParty || pCreature->m_bIsPuppet))
        return TRUE;

    if (bDisableBumping)
        return FALSE;

    BOOL bBumpable = FALSE;
    if (GetReputation(pCreature->GetId(), FALSE) >= NWSCREATURE_BUMP_MIN_REPUTATION &&
        !pCreature->m_bInParty)
    {
        CExoLinkedList<CSWSObjectActionNode>* pActions = &pCreature->m_lQueuedActions;
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CSWSCreature* pPlayer = pServer->GetCreatureByGameObjectID(pServer->GetPlayerCreatureId());
        if (pPlayer != this && pPlayer == pCreature)
            bBumpable = FALSE;
        else if (pPlayer == this && pPlayer != pCreature)
        {
            bBumpable = pCreature->m_bInParty;
            CSWSObjectActionNode* pAction = pActions->GetHead();
            if (pAction != NULL &&
                (pAction->m_nActionId == ACTION_PHYSICAL_ATTACKS ||
                 pAction->m_nActionId == ACTION_COMBAT ||
                 pAction->m_nActionId == ACTION_CAST_SPELL ||
                 pAction->m_nActionId == ACTION_ITEM_CAST_SPELL))
                bBumpable = FALSE;
        }
        else if (pPlayer != this && pPlayer != pCreature)
        {
            bBumpable = FALSE;
            if (pActions != NULL &&
                pActions->IsEmpty() && !pCreature->m_bCombatState &&
                !pCreature->m_pcCombatRound->m_bRoundPaused)
                bBumpable = TRUE;
        }
    }
    return bBumpable;
}
// PC 0x005182D0 GOG 0x00518330 Xbox 0x0018CEC0
BOOL CSWSCreature::BumpFriends(CSWSCreature* pCreature, const Vector& vStart,
                             const Vector& vEnd)
{
    if (GetIsCreatureBumpable(pCreature))
    {
        CExoString sDebug;
        sDebug.Format("Bump! %x (%s) bumps %x (%s)\n", GetId(), m_sTag.CStr(),
                      pCreature->GetId(), pCreature->m_sTag.CStr());
        EXOLOG(sDebug.CStr());

        Vector vCreaturePosition = pCreature->m_vPosition;
        float fDistance = pCreature->GetPathfindInformation()->GetCreaturePersonalSpace();
        fDistance += 0.1f;
        fDistance += GetPathfindInformation()->GetCreaturePersonalSpace();
        Vector vProjection = lineproject(vStart, vEnd, vCreaturePosition);
        Vector vNormal = normalize(vCreaturePosition - vProjection);
        Vector vBumpPosition = vNormal * fDistance + vProjection;
        Vector vOldPosition = m_vPosition;
        SetPosition(vProjection, TRUE, FALSE, FALSE);

        float fMinHeight;
        float fMaxHeight;
        if (vBumpPosition.m_fZ < vCreaturePosition.m_fZ)
        {
            fMinHeight = vBumpPosition.m_fZ - 0.1f;
            fMaxHeight = pCreature->GetPathfindInformation()->m_fHeight;
            fMaxHeight += vBumpPosition.m_fZ;
        }
        else
        {
            fMinHeight = vCreaturePosition.m_fZ - 0.1f;
            fMaxHeight = pCreature->GetPathfindInformation()->m_fHeight;
            fMaxHeight += vCreaturePosition.m_fZ;
        }

        BOOL bSafe = GetArea()->ComputeSafeLocation(vBumpPosition, 5.0f,
            pCreature->GetPathfindInformation(), TRUE, &vBumpPosition);
        OBJECT_ID oidHit;
        BOOL bClear = GetArea()->NoNonWalkPolysInDoors(vCreaturePosition,
            vBumpPosition, fMinHeight, fMaxHeight,
            pCreature->GetPathfindInformation()->GetStepScale(), OBJECT_INVALID,
            oidHit, NULL, TRUE, FALSE) == TRUE;
        if (bSafe && bClear)
        {
            CExoLinkedList<CSWSObjectActionNode>* pActions = &pCreature->m_lQueuedActions;
            CSWSObjectActionNode* pAction = NULL;
            if (pActions != NULL)
            {
                pAction = pActions->GetHead();
                CExoLinkedListNode* pPos = pActions->GetHeadPos();
                while (pAction != NULL)
                {
                    int nActionType = (unsigned short)pAction->m_nActionId;
                    if (nActionType == ACTION_MOVE_TO_POINT ||
                        nActionType == ACTION_CHECK_MOVE_TO_OBJECT_RADIUS)
                    {
                        break;
                    }
                    pAction = pActions->GetNext(pPos);
                }
            }
            if (pAction == NULL)
            {
                pCreature->ClearAllActions(TRUE);
                pCreature->AddMoveToPointActionToFront(ACTION_GROUP_NEW, vBumpPosition,
                    pCreature->GetArea()->GetId(), OBJECT_INVALID, TRUE, 0, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
                    Vector(), 0, 0, FALSE);
            }
            sDebug.Format("Bumped %x ends up at %f,%f\n", pCreature->GetId(),
                          vBumpPosition.m_fX, vBumpPosition.m_fY);
            EXOLOG(sDebug.CStr());
            SetPosition(vOldPosition, TRUE, TRUE, FALSE);
            return TRUE;
        }

        else
        {
            Vector vSafePosition;
            if (GetArea()->ComputeSafeLocationInDirection(vEnd, -m_vOrientation,
                4.0f, pCreature->GetPathfindInformation(), TRUE, &vSafePosition) == TRUE)
            {
                pCreature->SetPosition(vSafePosition, TRUE, TRUE, FALSE);
                if (pCreature->GetInParty())
                {
                    int nMember = g_pAppManager->GetClientExoApp()->GetSWParty()->GetIndex(g_pAppManager->GetClientExoApp()->ServerToClientObjectId(pCreature->GetId()));
#ifdef _XBOX
                    g_pAppManager->GetClientExoApp()->GetSWParty()->GetMemberData(nMember)->m_nCharacterIndex = CSWPartyMemberData::FOLLOW_FIND_PATH;
#else
                    CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty(); pParty->m_aPartyMemberData[nMember].m_nCharacterIndex = CSWPartyMemberData::FOLLOW_FIND_PATH;
#endif
                }
                sDebug.Format("Bumped %x ends up at %f,%f\n", pCreature->GetId(),
                              vSafePosition.m_fX, vSafePosition.m_fY);
                EXOLOG(sDebug.CStr());
                SetPosition(vOldPosition, TRUE, TRUE, FALSE);
                return TRUE;
            }
            SetPosition(vOldPosition, TRUE, TRUE, FALSE);
        }
    }
    return FALSE;
}
// PC 0x00518740 GOG 0x005187A0 Xbox 0x0018D360
BOOL CSWSCreature::ApplyDiseasePayload(CGameEffect* pEffect,
                                       unsigned long nDay, unsigned long nTime)
{
    if (pEffect->GetEffectType() != CSWSEffectListHandler::EFFECT_DISEASE)
        return FALSE;

    BOOL bDamageApplied = TRUE;
    CWorldTimer* pActiveTimer =
        g_pAppManager->GetServerExoApp()->GetActiveTimer(GetId());
#ifdef _XBOX
    C2DA* pDisease = g_pRules->Get2DArrays()->GetDisease();
#else
    C2DA* pDisease = g_pRules->Get2DArrays()->m_pDisease;
#endif
    int nDisease = pEffect->GetInteger(0);
    int nSubsequentSave;
    pDisease->GetINTEntry(nDisease, "Subs_Save", &nSubsequentSave);
    if (SavingThrowRoll(SAVING_THROW_FORT, (unsigned short)nSubsequentSave,
                         SAVING_THROW_TYPE_DISEASE, pEffect->GetCreator()) != SAVING_THROW_RESULT_FAILED)
    {
        if (pEffect->GetInteger(1) == 1)
        {
            DisplayFloatyDataToSelf(0);
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, GetId(), GetId(), CServerAIMaster::EVENT_REMOVE_EFFECT, pEffect);
        }
        else
        {
            DisplayFloatyDataToSelf(0);
            pEffect->SetInteger(1, 1);
        }
        if (pEffect->GetInteger(2) == 0)
            pEffect->SetInteger(2, 1);
        bDamageApplied = FALSE;
    }
    else
    {
        CExoString sDice("Dice_");
        CExoString sDamage("Dam_");
        CExoString sType("Type_");
        int nDice, nDie, nAbility;
        for (int nPayload = 1; nPayload < NUM_DISEASE_PAYLOADS; nPayload++)
        {
            CExoString sPayload(nPayload);
            if (pDisease->GetINTEntry(nDisease, sDice + sPayload, &nDice) &&
                pDisease->GetINTEntry(nDisease, sDamage + sPayload, &nDie) &&
                pDisease->GetINTEntry(nDisease, sType + sPayload, &nAbility))
            {
                int nDamage = g_pRules->RollDice(
                    (unsigned char)nDie, (unsigned char)nDice);
                CGameEffect* pDamage = new CGameEffect;
                pDamage->SetCreator(pEffect->GetCreator());
                pDamage->m_fDuration = pEffect->m_fDuration;
                unsigned short nSubType = pEffect->m_nSubType & CGameEffect::SUBTYPE_MASK;
                pDamage->m_nSubType = (pDamage->m_nSubType & ~CGameEffect::SUBTYPE_MASK) | nSubType;
                unsigned short nDurationType = pEffect->m_nSubType & CGameEffect::DURATION_MASK;
                pDamage->m_nSubType = (pDamage->m_nSubType & ~CGameEffect::DURATION_MASK) | nDurationType;
                pDamage->m_nSpellId = pEffect->GetSpellId();
                pDamage->m_nType = CSWSEffectListHandler::EFFECT_ABILITY_DECREASE;
                pDamage->SetInteger(0, nAbility);
                pDamage->SetInteger(1, nDamage);
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, GetId(), GetId(), CServerAIMaster::EVENT_APPLY_EFFECT, pDamage);
            }
        }
        CGameEffect* pVisualEffect = new CGameEffect(pEffect);
        pVisualEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
        pVisualEffect->SetInteger(0, CSWSEffectListHandler::VFX_DISEASE_PAYLOAD);
        ApplyEffect(pVisualEffect);
        if (pEffect->GetInteger(2) == 0)
        {
            CExoString sScript;
            if (pDisease->GetCExoStringEntry(nDisease, "End_Incu_Script", &sScript))
                g_pVirtualMachine->RunScript(&sScript, GetId(), TRUE);
            pEffect->SetInteger(2, 1);
        }
        else
        {
            CExoString sScript;
            if (pDisease->GetCExoStringEntry(nDisease, "24_Hour_Script", &sScript))
                g_pVirtualMachine->RunScript(&sScript, GetId(), TRUE);
        }
        DisplayFloatyDataToSelf(0);
    }
    unsigned long nNextDay, nNextTime;
    unsigned long nHourLength =
        g_pAppManager->GetServerExoApp()->GetModule()->m_nMinutesPerHour *
        CWorldTimer::MILLISECONDS_IN_MINUTE;
    pActiveTimer->AddWorldTimes(nDay, nTime, 0, 24 * nHourLength, &nNextDay, &nNextTime);
    pEffect->SetInteger(3, nNextDay);
    pEffect->SetInteger(4, nNextTime);
    return bDamageApplied;
}
// PC 0x00518D20 GOG 0x00518D80 Xbox 0x0018D880
void CSWSCreature::ComputeModifiedMovementRate()
{
    BOOL bStealthMode = FALSE;
    if (m_nStealthMode == STEALTH_MODE_ACTIVE && !m_pStats->HasFeat(CSWFeat::FEAT_STEALTH_RUN))
        bStealthMode = TRUE;
    int nEffect = GetStats()->m_nLimitMovementSpeedPtr;
    int nNumEffects = m_appliedEffects.num;
    while (nEffect < nNumEffects &&
           m_appliedEffects[nEffect]->GetEffectType() <=
               CSWSEffectListHandler::EFFECT_LIMIT_MOVEMENT_SPEED)
    {
        CGameEffect* pEffect = m_appliedEffects[nEffect];
        if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_LIMIT_MOVEMENT_SPEED &&
            (pEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
                CGameEffect::DURATION_TYPE_INNATE && pEffect->GetInteger(0) == 1)
        {
            unsigned __int64 nEffectId = pEffect->m_nID;
            RemoveEffectById(nEffectId);
            nEffect = GetStats()->m_nLimitMovementSpeedPtr;
        }
        else
            nEffect++;
        nNumEffects = m_appliedEffects.num;
    }
    nEffect = GetStats()->m_nMovementSpeedDecreasePtr;
    while (nEffect < m_appliedEffects.num &&
           m_appliedEffects[nEffect]->GetEffectType() <=
               CSWSEffectListHandler::EFFECT_MOVEMENT_SPEED_DECREASE)
    {
        CGameEffect* pEffect = m_appliedEffects[nEffect];
        if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_MOVEMENT_SPEED_DECREASE &&
            (pEffect->m_nSubType & CGameEffect::DURATION_MASK) ==
                CGameEffect::DURATION_TYPE_INNATE && pEffect->GetCreator() == GetId())
        {
            unsigned __int64 nEffectId = pEffect->m_nID;
            RemoveEffectById(nEffectId);
            nEffect = GetStats()->m_nMovementSpeedDecreasePtr;
        }
        else
            nEffect++;
    }
    if (bStealthMode > 0)
    {
        CGameEffect* pEffect = new CGameEffect;
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_LIMIT_MOVEMENT_SPEED;
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_INNATE;
        pEffect->m_bExposed = FALSE;
        pEffect->SetCreator(GetId());
        pEffect->SetInteger(0, 1);
        ApplyEffect(pEffect);
    }
}
// PC 0x00518EF0 GOG 0x00518F50 Xbox 0x0018DA20
void CSWSCreature::UpdateActionQueue()
{
    CExoLinkedList<CSWSObjectActionNode>* pActions = &m_lQueuedActions;
    if (pActions != NULL)
    {
        int nCount;
        for (nCount = 0; nCount < ACTION_QUEUE_SIZE; nCount++)
        {
            m_pActionQueue[nCount].ClearData();
        }

        int nSkipped = 0;
        CSWSObjectActionNode* pNode;
        float fX;
        float fY;
        float fZ;
        for (nCount = 0; nCount < 10; nCount++)
        {
            CExoLinkedListNode* pPosition;
            unsigned short nType;
            pPosition = GetPositionByGroupIndex(nSkipped + nCount);
            if (pPosition != NULL)
                pNode = pActions->GetAtPos(pPosition);
            while (TRUE)
            {
                if (pPosition == NULL)
                    goto ClearRemaining;
                if (pNode != NULL)
                {
                    nType = GetActionByGroupId(pNode->m_nGroupActionId, &pNode);
                    if (nType != ACTION_TYPE_INVALID)
                        break;
                    nSkipped++;
                }
                pPosition = GetPositionByGroupIndex(nSkipped + nCount);
                if (pPosition != NULL)
                    pNode = pActions->GetAtPos(pPosition);
            }
            if (pNode == NULL)
                break;

            switch (nType)
            {
            case ACTION_MOVE_TO_POINT:
                {
                    memcpy(&fX, &pNode->m_pParameter[0], sizeof(float));
                    memcpy(&fY, &pNode->m_pParameter[1], sizeof(float));
                    memcpy(&fZ, &pNode->m_pParameter[2], sizeof(float));
                    OBJECT_ID oidTarget = (OBJECT_ID)pNode->m_pParameter[3];
                    Vector vPosition(fX, fY, fZ);
                    if ((((unsigned char)((unsigned long)pNode->m_pParameter[5] >> 6)) & 3) == 0)
                    {
                        m_pActionQueue[nCount].m_vLocation = vPosition;
                        m_pActionQueue[nCount].m_oidTarget = oidTarget;
                    }
                }
                break;
            case ACTION_CAST_SPELL:
                {
                    int nSpell = (int)pNode->m_pParameter[0];
                    OBJECT_ID oidTarget = (OBJECT_ID)pNode->m_pParameter[5];
                    memcpy(&fX, &pNode->m_pParameter[6], sizeof(float));
                    memcpy(&fY, &pNode->m_pParameter[7], sizeof(float));
                    memcpy(&fZ, &pNode->m_pParameter[8], sizeof(float));
                    Vector vPosition(fX, fY, fZ);
                    m_pActionQueue[nCount].m_nParameter = nSpell;
                    m_pActionQueue[nCount].m_oidTarget = oidTarget;
                    m_pActionQueue[nCount].m_vLocation = vPosition;
                }
                break;
            case ACTION_ITEM_CAST_SPELL:
                {
                    OBJECT_ID oidItem = (OBJECT_ID)pNode->m_pParameter[0];
                    int nProperty = (int)pNode->m_pParameter[1];
                    memcpy(&fX, &pNode->m_pParameter[4], sizeof(float));
                    OBJECT_ID oidTarget = (OBJECT_ID)pNode->m_pParameter[3];
                    memcpy(&fY, &pNode->m_pParameter[5], sizeof(float));
                    memcpy(&fZ, &pNode->m_pParameter[6], sizeof(float));
                    CSWSItem* pItem = g_pAppManager->GetServerExoApp()
                        ->GetItemByGameObjectID(oidItem);
                    if (pItem == NULL)
                        continue;
                    CSWItemProperty* pProperty = pItem->GetActiveProperty(nProperty);
                    if (pProperty == NULL)
                        continue;
                    unsigned short nSubtype = pProperty->m_nSubtype;
                    Vector vPosition(fX, fY, fZ);
                    m_pActionQueue[nCount].m_oidTarget = oidTarget;
                    m_pActionQueue[nCount].m_vLocation = vPosition;
                    m_pActionQueue[nCount].m_nParameter = nSubtype;
                }
                break;
            case ACTION_DROP_ITEM:
                memcpy(&fX, &pNode->m_pParameter[1], sizeof(float));
                memcpy(&fY, &pNode->m_pParameter[2], sizeof(float));
                memcpy(&fZ, &pNode->m_pParameter[3], sizeof(float));
                m_pActionQueue[nCount].m_vLocation = Vector(fX, fY, fZ);
                break;
            case ACTION_SET_MINE:
                {
                    memcpy(&fX, &pNode->m_pParameter[2], sizeof(float));
                    memcpy(&fY, &pNode->m_pParameter[3], sizeof(float));
                    memcpy(&fZ, &pNode->m_pParameter[4], sizeof(float));
                    Vector vPosition(fX, fY, fZ);
                    m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[1];
                    m_pActionQueue[nCount].m_vLocation = vPosition;
                }
                break;
            case ACTION_PICK_UP_ITEM:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_PHYSICAL_ATTACKS:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_OPEN_DOOR:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_CLOSE_DOOR:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_DIALOG_OBJECT:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_DISARM_MINE:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_RECOVER_MINE:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_FLAG_MINE:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_EXAMINE_MINE:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_UNLOCK_OBJECT:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_LOCK_OBJECT:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_USE_OBJECT:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_ANIMAL_EMPATHY:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_TAUNT:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_COUNTER_SPELL:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_PICK_POCKET:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_FORCE_FOLLOW_OBJECT:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_HEAL:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_BARK_STRING:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            case ACTION_DOOR_SABER:
                m_pActionQueue[nCount].m_oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
                break;
            }
            m_pActionQueue[nCount].m_nActionId = pNode->m_nGroupActionId;
            m_pActionQueue[nCount].m_nGroupActionId = GetAQActionIDByID(nType, FALSE);
        }
ClearRemaining:
        for (; nCount < ACTION_QUEUE_SIZE; nCount++)
        {
            m_pActionQueue[nCount].ClearData();
        }
    }
}
// PC 0x00519500 GOG 0x00519560 Xbox 0x0018E120
void CSWSCreature::ProcessPendingCombatActions()
{
    if (!m_pcCombatRound->GetActionPending())
    {
        return;
    }
    CExoLinkedList<CSWSCombatRoundAction>* pActions =
        m_pcCombatRound->m_pScheduledActions;
    if (pActions == NULL)
    {
        return;
    }
    CExoLinkedListNode* pPosition = pActions->GetTailPos();
    if (pPosition == NULL)
    {
        return;
    }
    CSWSCombatRoundAction* pAction = pActions->GetAtPos(pPosition);
    while (pPosition != NULL)
    {
        CExoLinkedListNode* pRemove = NULL;
        CSWSCombatRoundAction* pDelete = NULL;
        if (pAction->m_nActionType == CSWSCombatRoundAction::ACTION_EQUIP_ITEM)
        {
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()->
                GetItemByGameObjectID(pAction->m_oidTarget);
            if (pItem != NULL)
            {
                AddEquipItemActions(pItem, pAction->m_nInventorySlot, TRUE, TRUE,
                                    pAction->m_nEquipFlags,
                                    pAction->m_nAttackFlags, FALSE);
                pRemove = pPosition;
                pDelete = pAction;
            }
        }
        else if (pAction->m_nActionType ==
                 CSWSCombatRoundAction::ACTION_UNEQUIP_ITEM)
        {
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()->
                GetItemByGameObjectID(pAction->m_oidTarget);
            if (pItem != NULL)
            {
                AddUnequipActions(pItem, pAction->m_oidTargetRepository, TRUE,
                                  TRUE, pAction->m_nEquipFlags);
                pRemove = pPosition;
                pDelete = pAction;
            }
        }
        pAction = pActions->GetPrev(pPosition);
        if (pRemove != NULL)
        {
            pActions->Remove(pRemove);
            delete pDelete;
        }
    }
}
// PC 0x00519630 GOG 0x00519690 Xbox 0x0018E240
BOOL CSWSCreature::IsPartyVisible()
{
    for (int nNode = 0; nNode < m_lstVisibilityList.num; nNode++)
    {
        CSWVisibilityNode* pNode = m_lstVisibilityList[nNode];
        if (pNode->m_bSeen != 0)
        {
            OBJECT_ID oidObject = pNode->m_oidObject;
            CSWSCreature* pCreature =
                g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                    oidObject);
            if (pCreature != NULL && pCreature->m_bInParty)
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}
// PC 0x00519690 GOG 0x005196F0 Xbox 0x0018E2A0
BOOL CSWSCreature::RemoveAction(unsigned long nAction)
{
    CExoLinkedListNode* pPosition = m_lQueuedActions.GetHeadPos();
    BOOL bRemoved = FALSE;
    while (pPosition != NULL)
    {
        CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pPosition);
        if (pAction->m_nActionId == nAction && ClearAction(pAction, TRUE) == TRUE)
        {
            m_lQueuedActions.Remove(pPosition);
            delete pAction;
            bRemoved = TRUE;
            break;
        }
        m_lQueuedActions.GetNext(pPosition);
    }
    return bRemoved;
}
// PC 0x00519720 GOG 0x00519780 Xbox 0x0018E340
BOOL CSWSCreature::GetCurrentlyFollowingLeader()
{
    CSWSObjectActionNode* pAction;

#ifdef _XBOX
    CExoLinkedListNode* pPosition = m_lQueuedActions.GetHeadPos();
    if (pPosition != NULL)
    {
        pAction = m_lQueuedActions.GetAtPos(pPosition);
#else
    if (m_lQueuedActions.GetHeadPos() != NULL)
    {
        pAction = m_lQueuedActions.GetAtPos(m_lQueuedActions.GetHeadPos());
#endif
        if (pAction != NULL && pAction->m_nActionId == ACTION_FOLLOW_LEADER)
        {
            return TRUE;
        }
    }
    return FALSE;
}

// Dead code: not in the PC executable
void CSWSCreature::SaveAttackerList(CResGFF* pRes, CResStruct* pStruct)
{
    if (m_pAttackerList != NULL)
    {
        CResList lstAttackers;
        CResStruct stAttacker;
        pRes->AddList(&lstAttackers, pStruct, "AssociateList");
        for (int i = 0; i < m_pAttackerList->num; i++)
        {
            CSWSCreature* pAttacker = g_pAppManager->GetServerExoApp()
                ->GetCreatureByGameObjectID((*m_pAttackerList)[i]);
            if (pAttacker != NULL)
            {
                pRes->WriteFieldDWORD(&stAttacker, pAttacker->GetId(), "ObjectId");
            }
        }
    }
}

// Dead code: not in the PC executable
void CSWSCreature::LoadAttackerList(CResGFF* pRes, CResStruct* pStruct)
{
    CResList lstAttackers;
    if (pRes->GetList(&lstAttackers, pStruct, "AttackerList"))
    {
        m_pAttackerList = new CExoArrayList<OBJECT_ID>;
        for (unsigned long i = 0; i < pRes->GetListCount(&lstAttackers); i++)
        {
            CResStruct stAttacker;
            BOOL bSuccess;
            pRes->GetListElement(&stAttacker, &lstAttackers, i);
            m_pAttackerList->Add(pRes->ReadFieldDWORD(&stAttacker, "ObjectId", bSuccess,
                                                      OBJECT_INVALID));
        }
    }
}

// Dead code: not in the PC executable
int CSWSCreature::GetTotalACEffectBonus()
{
    CExoArrayList<CGameEffect*>* pEffects = &m_appliedEffects;
    if (pEffects == NULL)
    {
        return 0;
    }

    int nBonus = 0;
    if (pEffects->num > 0)
    {
        for (int nEffect = 0; nEffect < pEffects->num; nEffect++)
        {
            CGameEffect* pEffect = pEffects->element[nEffect];
            if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_AC_INCREASE)
            {
                nBonus += pEffect->GetInteger(CSWSEffectListHandler::AC_INTEGER_BONUS);
            }
            else if (pEffect->GetEffectType() == CSWSEffectListHandler::EFFECT_AC_DECREASE)
            {
                nBonus -= pEffect->GetInteger(CSWSEffectListHandler::AC_INTEGER_BONUS);
            }
        }
    }
    return nBonus;
}
// PC 0x0051F980 GOG 0x0051F9E0 Xbox 0x00194650
void CSWSCreature::SetInParty(BOOL bInParty, BOOL bUpdateAI)
{
    m_bInParty = bInParty;
    if (bUpdateAI)
    {
        if (bInParty)
        {
            if (m_pFollowInfo == NULL)
            {
                m_pFollowInfo = new CSWSCreaturePartyFollowInfo;
            }
            if (m_nAILevel != CServerAIMaster::AI_LEVEL_PARTY_CREATURE)
            {
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->SetAILevel(
                    this, CServerAIMaster::AI_LEVEL_PARTY_CREATURE);
                return;
            }
        }
        else
        {
            if (m_pFollowInfo != NULL)
            {
                delete m_pFollowInfo;
                m_pFollowInfo = NULL;
            }
            if (m_nAILevel != CServerAIMaster::AI_LEVEL_NONPARTY_CREATURE)
            {
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->SetAILevel(
                    this, CServerAIMaster::AI_LEVEL_NONPARTY_CREATURE);
                return;
            }
        }
    }
}
// PC 0x0051FA30 GOG 0x0051FA90
void CSWSCreature::AddPureGoodPowers()
{
    RemovePureGoodPowers();

    CGameEffect* pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_PUREGOODPOWERS;
    pEffect->m_nSubType = CGameEffect::DURATION_TYPE_INNATE |
        (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
    pEffect->SetCreator(m_nId);
    pEffect->m_nSubType &= ~CGameEffect::SUBTYPE_MASK;
    pEffect->m_nSpellId = CGameEffect::SPELL_ID_INVALID;
    CSWSObject::ApplyEffect(pEffect);
}
// PC 0x00519750 GOG 0x005197B0 Xbox 0x0018E370
void CSWSCreature::RemovePureGoodPowers()
{
    int nEffect;

    for (nEffect = 0; nEffect < m_appliedEffects.num; nEffect++)
    {
        if (m_appliedEffects[nEffect]->m_nType ==
            CSWSEffectListHandler::EFFECT_PUREGOODPOWERS)
        {
            (this)
                ->RemoveEffectById(m_appliedEffects[nEffect]->m_nID);
            return;
        }
    }
}
// PC 0x00524710 GOG 0x00524770 Xbox 0x00199200
void CSWSCreature::ForceEquipClothing()
{
    if (m_bForceEquipClothing)
    {
        CItemRepository* pRepository = GetItemRepository(TRUE);
        OBJECT_ID oidClothing =
            pRepository->FindItemWithTag("g_a_clothes01");
        CSWSItem* pItem = g_pAppManager->GetServerExoApp()
            ->GetItemByGameObjectID(oidClothing);

        if (pItem == NULL)
        {
            pItem = new CSWSItem(OBJECT_INVALID);
            if (pItem == NULL)
                goto Done;

            CResRef cTemplate("g_a_clothes01");
            if (!pItem->LoadFromTemplate(cTemplate))
            {
                delete pItem;
                goto Done;
            }

            pItem->SetDropable(TRUE);
            pItem->SetPossessor(GetId(), FALSE, FALSE, OBJECT_INVALID);
        }

        if (pRepository->GetItemInRepository(pItem))
        {
            pRepository->RemoveItem(pItem);
        }
        EquipItem(INVENTORY_SLOT_ARMOUR, pItem, TRUE, FALSE, FALSE);
Done:
        m_bForceEquipClothing = FALSE;
    }
}
// PC 0x00524890 GOG 0x005248F0 Xbox 0x00199350
void CSWSCreature::UpdatePureGoodEvilPowers()
{
    if (m_pStats != NULL)
    {
        if (m_pStats->GetGoodEvilAlignment() == 0)
        {
            RemovePureGoodPowers();
            AddPureEvilPowers();
        }
        else if (m_pStats->GetGoodEvilAlignment() == 100)
        {
            RemovePureEvilPowers();
            AddPureGoodPowers();
        }
        else
        {
            RemovePureGoodPowers();
            RemovePureEvilPowers();
        }
    }
}
// PC 0x0051FAE0 GOG 0x0051FB40
void CSWSCreature::AddPureEvilPowers()
{
    RemovePureEvilPowers();

    CGameEffect* pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_PUREEVILPOWERS;
    pEffect->m_nSubType = CGameEffect::DURATION_TYPE_INNATE |
        (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK);
    pEffect->SetCreator(m_nId);
    pEffect->m_nSubType &= ~CGameEffect::SUBTYPE_MASK;
    pEffect->m_nSpellId = CGameEffect::SPELL_ID_INVALID;
    CSWSObject::ApplyEffect(pEffect);
}
// PC 0x005197A0 GOG 0x00519800 Xbox 0x0018E3C0
void CSWSCreature::RemovePureEvilPowers()
{
    int nEffect;

    for (nEffect = 0; nEffect < m_appliedEffects.num; nEffect++)
    {
        if (m_appliedEffects[nEffect]->m_nType ==
            CSWSEffectListHandler::EFFECT_PUREEVILPOWERS)
        {
            (this)
                ->RemoveEffectById(m_appliedEffects[nEffect]->m_nID);
            return;
        }
    }
}
// PC 0x005197F0 GOG 0x00519850 Xbox 0x0018E410
BOOL CSWSCreature::HasEffect(int nEffectType)
{
    int nEffect;

    for (nEffect = 0; nEffect < m_appliedEffects.num; nEffect++)
    {
        if (m_appliedEffects[nEffect]->m_nType == nEffectType)
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x005248E0 GOG 0x00524940 Xbox 0x001993A0
BOOL CSWSCreature::RunEquip(OBJECT_ID oidItem, unsigned long nSlot, BOOL bInstant)
{
    CSWSItem* pOldItem;
    BOOL bUnequipped = FALSE;
    CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
    CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
    CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        BOOL bOwned = FALSE;
        CItemRepository* pRepository;
        if (pItem->GetPossessor() == GetId())
        {
            pRepository = GetItemRepository(TRUE);
            bOwned = TRUE;
        }
        else
        {
            CSWSItem* pContainer = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(pItem->GetPossessor());
            if (pContainer != NULL && pContainer->GetPossessor() == GetId())
            {
                pRepository = pContainer->m_pItemRepository;
                bOwned = TRUE;
            }
            else
            {
                CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
                CSWPartyTable* pPartyTable = g_pAppManager->GetServerExoApp()->GetPartyTable();
                CSWParty* pParty = pClient->GetSWParty();
                if (pParty->IsPartyMember(pClient->ServerToClientObjectId(GetId())) ||
                    pPartyTable->GetIsAvailable(GetId()))
                {
                    if (pParty->IsPartyMember(pClient->ServerToClientObjectId(pItem->GetPossessor())) ||
                        pPartyTable->GetIsAvailable(pItem->GetPossessor()))
                    {
                        pRepository = GetItemRepository(TRUE);
                        bOwned = TRUE;
                    }
                    else
                    {
                        pContainer = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(pItem->GetPossessor());
                        if (pContainer != NULL && pPartyTable->GetIsAvailable(pContainer->GetPossessor()))
                        {
                            pRepository = pContainer->m_pItemRepository;
                            bOwned = TRUE;
                        }
                    }
                }
            }
        }

        if (!bOwned)
        {
            if (pPlayer != NULL && pMessage != NULL)
                pMessage->SendServerToPlayerInventory_EquipCancel(pPlayer->m_nPlayerId, oidItem, nSlot);
            return FALSE;
        }

        unsigned char nResult = CanEquipItem(pItem, &nSlot, TRUE, FALSE, TRUE);
        if (nResult == EQUIP_ITEM_OK)
        {
            if (pItem->m_nStackSize > 1)
                pItem = pItem->SplitItem(1);
            if (pRepository->GetItemInRepository(pItem) == TRUE)
                pRepository->RemoveItem(pItem);
            if (pItem->GetPossessor() != GetId())
                pItem->SetPossessor(GetId(), FALSE, FALSE, OBJECT_INVALID);
            EquipItem(nSlot, pItem, TRUE, FALSE, bInstant);
            SetLastInstantEquip(m_pInventory->GetSlotFromItem(pItem), bInstant);
        }
        else if (nResult == EQUIP_ITEM_REPLACE || nResult == EQUIP_ITEM_REPLACE_HANDS ||
                 nResult == EQUIP_ITEM_REPLACE_HANDS2)
        {
            if (nResult == EQUIP_ITEM_REPLACE)
            {
                pOldItem = m_pInventory->GetItemInSlot(nSlot);
                if (pOldItem != NULL)
                {
                    if (g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType())->m_nMaxStackSize > 1)
                    {
                        if (!pOldItem->CompareItem(pItem))
                        {
                            UnequipItem(pOldItem);
                            if (!GetItemRepository(TRUE)->AddItem(&pOldItem, TRUE, FALSE, FALSE))
                            {
                                RemoveItem(pOldItem, FALSE, TRUE, NULL);
                                pOldItem->AddToArea(GetArea(), m_vPosition.m_fX, m_vPosition.m_fY,
                                                    m_vPosition.m_fZ + 0.2f);
                            }
                            bUnequipped = TRUE;
                        }
                    }
                    else
                    {
                        UnequipItem(pOldItem);
                        if (!GetItemRepository(TRUE)->AddItem(&pOldItem, TRUE, FALSE, FALSE))
                        {
                            RemoveItem(pOldItem, FALSE, TRUE, NULL);
                            pOldItem->AddToArea(GetArea(), m_vPosition.m_fX, m_vPosition.m_fY,
                                                m_vPosition.m_fZ + 0.2f);
                        }
                        bUnequipped = TRUE;
                    }
                }
            }
            else if (nResult == EQUIP_ITEM_REPLACE_HANDS)
            {
                pOldItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
                if (pOldItem != NULL)
                {
                    UnequipItem(pOldItem);
                    if (!GetItemRepository(TRUE)->AddItem(&pOldItem, TRUE, FALSE, FALSE))
                    {
                        RemoveItem(pOldItem, FALSE, TRUE, NULL);
                        pOldItem->AddToArea(GetArea(), m_vPosition.m_fX, m_vPosition.m_fY,
                                            m_vPosition.m_fZ + 0.2f);
                    }
                    bUnequipped = TRUE;
                }
                pOldItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
                if (pOldItem != NULL)
                {
                    UnequipItem(pOldItem);
                    if (!GetItemRepository(TRUE)->AddItem(&pOldItem, TRUE, FALSE, FALSE))
                    {
                        RemoveItem(pOldItem, FALSE, TRUE, NULL);
                        pOldItem->AddToArea(GetArea(), m_vPosition.m_fX, m_vPosition.m_fY,
                                            m_vPosition.m_fZ + 0.2f);
                    }
                    bUnequipped = TRUE;
                }
            }
            else
            {
                pOldItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND2);
                if (pOldItem != NULL)
                {
                    UnequipItem(pOldItem);
                    if (!GetItemRepository(TRUE)->AddItem(&pOldItem, TRUE, FALSE, FALSE))
                    {
                        RemoveItem(pOldItem, FALSE, TRUE, NULL);
                        pOldItem->AddToArea(GetArea(), m_vPosition.m_fX, m_vPosition.m_fY,
                                            m_vPosition.m_fZ + 0.2f);
                    }
                    bUnequipped = TRUE;
                }
                pOldItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND2);
                if (pOldItem != NULL)
                {
                    UnequipItem(pOldItem);
                    if (!GetItemRepository(TRUE)->AddItem(&pOldItem, TRUE, FALSE, FALSE))
                    {
                        RemoveItem(pOldItem, FALSE, TRUE, NULL);
                        pOldItem->AddToArea(GetArea(), m_vPosition.m_fX, m_vPosition.m_fY,
                                            m_vPosition.m_fZ + 0.2f);
                    }
                    bUnequipped = TRUE;
                }
            }

            if (bUnequipped == TRUE)
            {
                if (pItem->m_nStackSize > 1)
                    pItem = pItem->SplitItem(1);
                if (pRepository->GetItemInRepository(pItem) == TRUE)
                    pRepository->RemoveItem(pItem);
                if (pItem->GetPossessor() != GetId())
                    pItem->SetPossessor(GetId(), FALSE, FALSE, OBJECT_INVALID);
                EquipItem(nSlot, pItem, TRUE, FALSE, FALSE);
                SetLastInstantEquip(m_pInventory->GetSlotFromItem(pItem), bInstant);
            }
            else
            {
                if (pMessage != NULL && pPlayer != NULL)
                    pMessage->SendServerToPlayerInventory_EquipCancel(pPlayer->m_nPlayerId, oidItem, nSlot);
                return FALSE;
            }
        }
        else
        {
            if (pMessage != NULL && pPlayer != NULL)
                pMessage->SendServerToPlayerInventory_EquipCancel(pPlayer->m_nPlayerId, oidItem, nSlot);
            return FALSE;
        }

        CSWSItem* pRight = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
        CSWSItem* pLeft = m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
        if (m_nCombatMode == SWSOBJECT_COMBAT_MODE_FLURRY_OF_BLOWS)
        {
            if (pRight != NULL || pLeft != NULL)
                SetCombatMode(SWSOBJECT_COMBAT_MODE_NONE, TRUE);
        }
        else if (m_nCombatMode == SWSOBJECT_COMBAT_MODE_RAPID_SHOT)
        {
            if (pRight == NULL || g_pRules->m_pBaseItemArray->GetBaseItem(pRight->GetBaseItemType())->m_nRangedWeapon <= 0)
                SetCombatMode(SWSOBJECT_COMBAT_MODE_NONE, TRUE);
        }
        else if (m_nCombatMode == SWSOBJECT_COMBAT_MODE_POWER_ATTACK ||
                 m_nCombatMode == SWSOBJECT_COMBAT_MODE_IMPROVED_POWER_ATTACK ||
                 m_nCombatMode == SWSOBJECT_COMBAT_MODE_PARRY)
        {
            if (pRight != NULL && g_pRules->m_pBaseItemArray->GetBaseItem(pRight->GetBaseItemType())->m_nRangedWeapon > 0)
                SetCombatMode(SWSOBJECT_COMBAT_MODE_NONE, TRUE);
        }
        return TRUE;
    }

    if (pMessage != NULL && pPlayer != NULL)
        pMessage->SendServerToPlayerInventory_EquipCancel(pPlayer->m_nPlayerId, oidItem, nSlot);
    return FALSE;
}
// PC 0x00525000 GOG 0x00525060 Xbox 0x00199AE0
BOOL CSWSCreature::RunUnequip(OBJECT_ID oidItem, OBJECT_ID oidTarget,
                            BOOL bMerge, CSWSItem** ppItem, BOOL bInstant,
                            BOOL bInstantSwitch)
{
    CSWSPlayer* pPlayer;
    if (g_pAppManager->GetClientExoApp()->GetInGameGui() != NULL)
    {
        if (g_pAppManager->GetClientExoApp()->GetInGameGui()->GetTopMenuOverrideCharacter() != -1)
        {
            pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(
                g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                    g_pAppManager->GetServerExoApp()->GetPlayerCreatureId())->GetId());
        }
        else
        {
            pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
        }
    }
    else
    {
        pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
    }
    CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
    if (ppItem != NULL)
        *ppItem = NULL;

    CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem != NULL && pItem->GetPossessor() == m_nId &&
        m_pInventory->GetItemInInventory(pItem) == TRUE)
    {
        CItemRepository* pRepository = NULL;
        if (oidTarget == OBJECT_INVALID)
            pRepository = GetItemRepository(TRUE);
        else
        {
            CSWSItem* pContainer = g_pAppManager->GetServerExoApp()
                ->GetItemByGameObjectID(oidTarget);
            if (pContainer != NULL && pContainer->GetPossessor() == m_nId)
                pRepository = pContainer->m_pItemRepository;
        }
        if (pRepository == NULL)
        {
            if (pPlayer != NULL && pMessage != NULL)
                pMessage->SendServerToPlayerInventory_UnequipCancel(
                    pPlayer->m_nPlayerId, oidItem);
            return FALSE;
        }

        unsigned char nCanUnequip;
        CSWSItem* pRightItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
        CSWSItem* pLeftItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
        BOOL bWeapon2 = FALSE;
        if ((pRightItem == NULL || pRightItem->GetId() != pItem->GetId()) &&
            (pLeftItem == NULL || pLeftItem->GetId() != pItem->GetId()))
        {
            pRightItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND2);
            pLeftItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND2);
            if ((pRightItem != NULL && pRightItem->GetId() == pItem->GetId()) ||
                (pLeftItem != NULL && pLeftItem->GetId() == pItem->GetId()))
            {
                bWeapon2 = TRUE;
            }
        }
        if (!bWeapon2)
            nCanUnequip = CanUnEquipWeapon(pItem);
        else
            nCanUnequip = CanUnEquipWeapon2(pItem);
        if (nCanUnequip == CAN_UNEQUIP)
        {
            SetLastInstantEquip(GetInventory()->GetSlotFromItem(pItem), bInstant);
            UnequipItem(pItem);
            if (!pRepository->AddItem(&pItem, bMerge, FALSE, FALSE))
                pItem->AddToArea(GetArea(), m_vPosition.m_fX, m_vPosition.m_fY,
                                 m_vPosition.m_fZ + 0.2f);
            if (ppItem != NULL)
                *ppItem = pItem;
            if (oidTarget == OBJECT_INVALID)
                pItem->SetPossessor(m_nId, FALSE, FALSE, OBJECT_INVALID);
            else
                pItem->SetPossessor(oidTarget, FALSE, FALSE, OBJECT_INVALID);
            if (pPlayer != NULL && pMessage != NULL)
            {
                pMessage->SendServerToPlayerInventory_Unequip(
                    pPlayer->m_nPlayerId, oidItem, bInstant, bInstantSwitch);
                return TRUE;
            }
        }
        else if (nCanUnequip == CAN_UNEQUIP_MOVE_LEFT_HAND || nCanUnequip == CAN_UNEQUIP_MOVE_LEFT_HAND2)
        {
            SetLastInstantEquip(GetInventory()->GetSlotFromItem(pItem), bInstant);
            UnequipItem(pItem);
            if (!pRepository->AddItem(&pItem, bMerge, FALSE, FALSE))
                pItem->AddToArea(GetArea(), m_vPosition.m_fX, m_vPosition.m_fY,
                                 m_vPosition.m_fZ + 0.2f);
            CSWSItem* pLeftHand;
            if (nCanUnequip == CAN_UNEQUIP_MOVE_LEFT_HAND2)
                pLeftHand = GetInventory()->GetItemInSlot(INVENTORY_SLOT_LEFTHAND2);
            else
                pLeftHand = m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
            if (pLeftHand != NULL)
            {
                UnequipItem(pLeftHand);
                if (nCanUnequip == CAN_UNEQUIP_MOVE_LEFT_HAND2)
                    EquipItem(INVENTORY_SLOT_RIGHTHAND2, pLeftHand, TRUE, FALSE, FALSE);
                else
                    EquipItem(INVENTORY_SLOT_RIGHTHAND, pLeftHand, TRUE, FALSE, FALSE);
            }
            if (ppItem != NULL)
                *ppItem = pItem;
            if (oidTarget == OBJECT_INVALID)
                pItem->SetPossessor(m_nId, FALSE, FALSE, OBJECT_INVALID);
            else
                pItem->SetPossessor(oidTarget, FALSE, FALSE, OBJECT_INVALID);
            if (pPlayer != NULL && pMessage != NULL)
            {
                pMessage->SendServerToPlayerInventory_Unequip(
                    pPlayer->m_nPlayerId, pLeftHand->GetId(), bInstant, bInstantSwitch);
                pMessage->SendServerToPlayerInventory_Unequip(
                    pPlayer->m_nPlayerId, pItem->GetId(), bInstant, bInstantSwitch);
                return TRUE;
            }
        }
    }
    if (pPlayer != NULL && pMessage != NULL)
        pMessage->SendServerToPlayerInventory_UnequipCancel(
            pPlayer->m_nPlayerId, oidItem);
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CSWSCreature::AddPickPocketActions(OBJECT_ID oidTarget)
{
    return FALSE;
}
// PC 0x005265E0 GOG 0x00526640 Xbox 0x0019ACB0
void CSWSCreature::DoPerceptionUpdateOnCreature(CSWSCreature* pCreature)
{
    Vector vPosition;
    Vector vTarget;
    Vector vHit;
    OBJECT_ID oidHit;
    BOOL bAdded = FALSE;
    BOOL bRemoved = FALSE;
    BOOL bInvisible = FALSE;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    BOOL bSeen;
    BOOL bHeard;
    BOOL bPotentiallySeen;
    CServerAIMaster* pAIMaster = pServer->GetServerAIMaster();
    unsigned long nDay, nTime, nElapsedDays, nElapsedTime;
    g_pAppManager->GetServerExoApp()->GetActiveTimer()->GetWorldTime(&nDay, &nTime);
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->SubtractWorldTimes(nDay, nTime,
        m_nLastStealthCheckCalendarDay, m_nLastStealthCheckTimeOfDay, &nElapsedDays, &nElapsedTime);
    if (nElapsedTime >= 20000)
    {
        if (GetStealthMode() == STEALTH_MODE_ACTIVE)
        {
            m_nHideCheckRoll = rand() % 10 + 11;
            m_nMoveSilentlyCheckRoll = rand() % 10 + 11;
        }
        if (GetDetectMode() == DETECT_MODE_ACTIVE || GetDetectMode() == DETECT_MODE_AUTOMATIC)
        {
            m_nSpotCheckRoll = rand() % 20 + 1;
            m_nListenCheckRoll = rand() % 20 + 1;
        }
        else
        {
            m_nSpotCheckRoll = rand() % 10 + 1;
            m_nListenCheckRoll = rand() % 10 + 1;
        }
        m_nLastStealthCheckCalendarDay = nDay;
        m_nLastStealthCheckTimeOfDay = nTime;
    }
    CSWSArea* pArea = GetArea();
    if (pArea == NULL || pCreature->GetId() == GetId())
        return;
    float fSpotDistance = GetSpotCheckDistance();
    float fListenDistance = GetListenCheckDistance();
    float fRange = fSpotDistance >= fListenDistance ? fSpotDistance : fListenDistance;
    OBJECT_ID oidTarget = pCreature->GetId();
    vPosition = m_vPosition;
    vTarget = pCreature->m_vPosition;
    vPosition.m_fZ += 1.5f;
    vTarget.m_fZ += 1.5f;
    if (pCreature->GetArea() != pArea)
    {
        bPotentiallySeen = FALSE;
    }
    else
    {
        if (GetId() == pServer->GetPlayerCreatureId())
            bPotentiallySeen = TRUE;
        else
        {
            Vector vDelta = vPosition - vTarget;
            if (vDelta * vDelta >= fRange * fRange && !pCreature->m_bForceAlwaysUpdate)
                bPotentiallySeen = FALSE;
            else
                bPotentiallySeen = pArea->ClearLineOfSight(vPosition, vTarget, &vHit, &oidHit,
                                                           GetId(), oidTarget, TRUE, FALSE) == TRUE;
        }
        CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
        int nCreature;
        for (nCreature = 0; nCreature < pModule->m_pInvisibleCreaturesList.num; nCreature++)
        {
            CSWSCreature* pInvisible = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
                pModule->m_pInvisibleCreaturesList[nCreature]);
            if (pInvisible != NULL)
            {
                CSWSArea* pInvisibleArea = pInvisible->GetArea();
                if (pInvisibleArea != NULL && pArea->GetId() == pInvisibleArea->GetId())
                {
                    bInvisible = TRUE;
                    break;
                }
            }
        }
        if (GetBlind())
            bInvisible = TRUE;
        if (bInvisible == TRUE && !GetBlind())
            bInvisible = pCreature->GetInvisible(AsSWSObject()) & 1;
    }
    CSWVisibilityNode* pVisible = GetVisibleListElement(oidTarget);
    if (pVisible != NULL)
    {
        if (bInvisible != pVisible->m_bInvisible)
        {
            if (bInvisible == TRUE)
                ClearHostileActionsVersus(pCreature);
            pVisible->m_bInvisible = bInvisible;
        }
        bHeard = pVisible->m_bHeard;
        bSeen = pVisible->m_bSeen;
        if (bPotentiallySeen)
        {
            if (!pVisible->m_bSeen)
            {
                DoStealthDetection(pCreature, bPotentiallySeen, &bSeen, &bHeard, bInvisible);
                if (!pVisible->m_bHeard && bHeard)
                    bAdded = TRUE;
                if (!pVisible->m_bSeen && bSeen)
                    bAdded = TRUE;
            }
            if (pVisible->m_bSeen && bInvisible)
            {
                bSeen = FALSE;
                bRemoved = TRUE;
            }
            if (pVisible->m_bHeard && pCreature->m_bSilent)
            {
                bHeard = FALSE;
                bRemoved = TRUE;
            }
            if (bInvisible && (pVisible->m_bSeen || pVisible->m_bHeard))
                bRemoved = TRUE;
        }
        else
        {
            if (pVisible->m_bSeen)
            {
                bSeen = FALSE;
                bRemoved = TRUE;
            }
            DoStealthDetection(pCreature, FALSE, &bSeen, &bHeard, bInvisible);
            if (bHeard)
                bAdded = TRUE;
            else
                bRemoved = TRUE;
        }
    }
    else
    {
        if (bPotentiallySeen)
        {
            DoStealthDetection(pCreature, bPotentiallySeen, &bSeen, &bHeard, bInvisible);
            if (bSeen || bHeard)
                bAdded = TRUE;
        }
        else
        {
            DoStealthDetection(pCreature, FALSE, &bSeen, &bHeard, bInvisible);
            if (bHeard)
                bAdded = TRUE;
        }
    }
    OBJECT_ID oidClientTarget = g_pAppManager->GetClientExoApp()->ServerToClientObjectId(oidTarget);
    OBJECT_ID oidClient = g_pAppManager->GetClientExoApp()->ServerToClientObjectId(GetId());
    CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
    if (pParty != NULL && pParty->IsPartyMember(oidClient) && pParty->IsPartyMember(oidClientTarget))
    {
        bInvisible = FALSE;
        bSeen = TRUE;
        bHeard = TRUE;
        bAdded = TRUE;
        bRemoved = FALSE;
    }
    if (m_nState == CSWSEffectListHandler::STATE_MIND_TRICK ||
        m_nState == CSWSEffectListHandler::STATE_DROID_SCRAMBLE)
    {
        if (bSeen || bHeard)
        {
            int nReputation = GetReputation(pCreature->m_nId, FALSE);
            if (nReputation <= REPUTATION_HOSTILE_LIMIT && pCreature->GetStealthMode() != 1)
            {
                Vector vDelta = vPosition - vTarget;
                if (vDelta * vDelta <= 10.0f)
                    RemoveMindTrickEffects();
            }
        }
    }
    if (bRemoved)
    {
        pVisible = GetVisibleListElement(oidTarget);
        if (pVisible != NULL)
        {
            if (pVisible->m_bHeard && !bHeard && !m_bVisibleListUpdatePending)
            {
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PERCEPTION;
                pEvent->SetInteger(0, CScriptEvent::PERCEPTION_EVENT_LOST_HEARING);
                pEvent->SetObjectID(0, oidTarget);
                pAIMaster->AddEventDeltaTime(0, 0, oidTarget, GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
            if (pVisible->m_bSeen && !bSeen && !m_bVisibleListUpdatePending)
            {
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PERCEPTION;
                pEvent->SetInteger(0, CScriptEvent::PERCEPTION_EVENT_LOST_SIGHT);
                pEvent->SetObjectID(0, oidTarget);
                pAIMaster->AddEventDeltaTime(0, 0, oidTarget, m_nId, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
            pVisible->m_bSeen = bSeen & 1;
            pVisible->m_bHeard = bHeard & 1;
            if (!pVisible->m_bSeen && !pVisible->m_bHeard && !bInvisible)
                RemoveFromVisibleList(oidTarget);
        }
    }
    BOOL bNewlySeen = FALSE;
    if (bAdded)
    {
        pVisible = GetVisibleListElement(oidTarget);
        if (pVisible == NULL)
        {
            AddToVisibleList(oidTarget, bSeen, bHeard, CSWVisibilityNode::SANCTUARY_SAVE_NOT_ROLLED, bInvisible);
            if (bHeard && !m_bVisibleListUpdatePending)
            {
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PERCEPTION;
                pEvent->SetInteger(0, CScriptEvent::PERCEPTION_EVENT_GAINED_HEARING);
                pEvent->SetObjectID(0, oidTarget);
                pAIMaster->AddEventDeltaTime(0, 0, oidTarget, GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
            if (bSeen && !m_bVisibleListUpdatePending)
            {

                CScriptEvent* pEvent;
                OBJECT_ID oidSelf;
                pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PERCEPTION;
                pEvent->SetInteger(0, CScriptEvent::PERCEPTION_EVENT_GAINED_SIGHT);
                pEvent->SetObjectID(0, oidTarget);
                oidSelf = GetId();
                pAIMaster->AddEventDeltaTime(0, 0, oidTarget, oidSelf, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);

                if (pVisible != NULL && oidSelf != OBJECT_INVALID)
                    return;
            CheckLeaderState:
                if (pCreature->GetStats()->m_bIsPC ||
                    g_pAppManager->GetServerExoApp()->GetPartyTable()->GetIsLeader(pCreature->GetId()))
                    m_nAttackedPartyLeaderState = 6000;
            }
        }
        else
        {
            if (!pVisible->m_bSeen && bSeen)
            {
                pVisible->m_bSeen = 1;
                bNewlySeen = TRUE;
                if (!m_bVisibleListUpdatePending)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PERCEPTION;
                    pEvent->SetInteger(0, CScriptEvent::PERCEPTION_EVENT_GAINED_SIGHT);
                    pEvent->SetObjectID(0, oidTarget);
                    pAIMaster->AddEventDeltaTime(0, 0, oidTarget, GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                }
            }
            if (!pVisible->m_bHeard && bHeard)
            {
                pVisible->m_bHeard = 1;
                if (!m_bVisibleListUpdatePending)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PERCEPTION;
                    pEvent->SetInteger(0, CScriptEvent::PERCEPTION_EVENT_GAINED_HEARING);
                    pEvent->SetObjectID(0, oidTarget);
                    pAIMaster->AddEventDeltaTime(0, 0, oidTarget, GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                }
            }
            if (bNewlySeen)
                goto CheckLeaderState;
        }
    }
}
// PC 0x005EE1C0 GOG 0x005EE1A0 Xbox 0x00149D70
void CSWSCreature::BroadcastAttackOfOpportunity(OBJECT_ID oidTarget)
{
}
// PC 0x006049D0 GOG 0x006049B0 Xbox 0x000C4DE0
void CSWSCreature::BroadcastAttackDataToParty(CSWCCMessageData* pData,
                                            CSWSCombatAttackData* pAttack)
{
}
// PC 0x0050EFC0 GOG 0x0050F020 Xbox 0x001844F0
BOOL CSWSCreature::ApplyPoisonDamage(int nPoison, CGameEffect* pEffect,
                                     BOOL bLoadingModule, float fDamage)
{
    int nDamageMultiplier = (int)fDamage;
    unsigned long nSpellId = pEffect->GetSpellId();
#ifdef _XBOX
    CTwoDimArrays* pArraysForPoison = g_pRules->Get2DArrays();
    EXOXBOXASSERT(pArraysForPoison->m_pPoison);
    C2DA* pPoison = pArraysForPoison->m_pPoison;
#else
    C2DA* pPoison = g_pRules->Get2DArrays()->m_pPoison;
#endif
    if (pPoison == NULL)
        return FALSE;

    int nHPDamage, nFPDamage;
    int nSTRDamage, nDEXDamage, nCONDamage;
    int nINTDamage, nWISDamage, nCHADamage;
    pPoison->GetINTEntry(nPoison, "DAM_HP", &nHPDamage);
    pPoison->GetINTEntry(nPoison, "DAM_FP", &nFPDamage);
    pPoison->GetINTEntry(nPoison, "DAM_STR", &nSTRDamage);
    pPoison->GetINTEntry(nPoison, "DAM_DEX", &nDEXDamage);
    pPoison->GetINTEntry(nPoison, "DAM_CON", &nCONDamage);
    pPoison->GetINTEntry(nPoison, "DAM_INT", &nINTDamage);
    pPoison->GetINTEntry(nPoison, "DAM_WIS", &nWISDamage);
    pPoison->GetINTEntry(nPoison, "DAM_CHR", &nCHADamage);

    int nRemainingDuration = 0;
    int nDuration = 0;
    int nPoisonPeriod = 0;
    if (nSTRDamage > 0 || nDEXDamage > 0 || nCONDamage > 0 ||
        nINTDamage > 0 || nWISDamage > 0 || nCHADamage > 0)
    {
        pPoison->GetINTEntry(nPoison, "DURATION", &nDuration);
        pPoison->GetINTEntry(nPoison, "PERIOD", &nPoisonPeriod);
        nRemainingDuration = nDuration - nPoisonPeriod * (nDamageMultiplier - 1);
        CExoString sTrace;
        sTrace.Format("POISONTRACE: Ability Damage duration = %d seconds\n",
                      nRemainingDuration);
        sTrace.CStr();
    }
    if (nHPDamage > 0)
    {
        int nDamageFlags = CSWSEffectListHandler::DAMAGE_FLAG_POISON;
        int nDamagePower = CSWSEffectListHandler::DAMAGE_POWER_NORMAL;
        CGameEffect* pDamage = new CGameEffect(pEffect);
        pDamage->m_nType = CSWSEffectListHandler::EFFECT_DAMAGE;
        pDamage->m_nSubType =
            (pDamage->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
        pDamage->SetNumIntegers(CSWSEffectListHandler::APPLIED_DAMAGE_INTEGER_COUNT);
        for (int nType = 0; nType < CSWSEffectListHandler::APPLIED_DAMAGE_TYPE_COUNT; nType++)
            pDamage->SetInteger(nType, -1);
        pDamage->SetInteger(Log_Base2(nDamageFlags), nHPDamage);
        pDamage->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_BASE, nHPDamage);
        pDamage->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_ANIMATION_DELAY, 1000);
        pDamage->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_FLAGS, nDamageFlags);
        pDamage->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_POWER, nDamagePower);
        pDamage->SetInteger(CSWSEffectListHandler::APPLIED_DAMAGE_COMBAT, 1);
        CExoString sTrace;
        sTrace.Format("POISONTRACE: Applying HP damage: %d\n", nHPDamage);
        sTrace.CStr();
        CServerAIMaster* pAIMaster = g_pAppManager->GetServerExoApp()->GetServerAIMaster();
        pAIMaster->AddEventDeltaTime(0, 0, pDamage->GetCreator(), GetId(),
                                     CServerAIMaster::EVENT_APPLY_EFFECT, pDamage);
    }
    if (nFPDamage > 0)
    {
        CGameEffect* pDamage = new CGameEffect(pEffect);
        pDamage->m_nType = CSWSEffectListHandler::EFFECT_DAMAGEFORCEPOINTS;
        pDamage->SetInteger(0, nFPDamage);
        pDamage->m_nSubType =
            (pDamage->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
        CExoString sTrace;
        sTrace.Format("POISONTRACE: Applying FP damage: %d\n", nFPDamage);
        sTrace.CStr();
        ApplyEffect(pDamage, bLoadingModule);
    }
    if (nSTRDamage > 0 && nRemainingDuration > 0)
    {
        CGameEffect* pDamage = new CGameEffect(pEffect);
        pDamage->m_nType = CSWSEffectListHandler::EFFECT_ABILITY_DECREASE;
        pDamage->SetInteger(0, ABILITY_STRENGTH);
        pDamage->SetInteger(1, nDamageMultiplier * nSTRDamage);
        pDamage->m_nSubType =
            (pDamage->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_TEMPORARY;
        pDamage->m_fDuration = (float)nRemainingDuration;
        pDamage->m_bExposed = FALSE;
        RemoveEffectByType(nSpellId, CSWSEffectListHandler::EFFECT_ABILITY_DECREASE,
                            ABILITY_STRENGTH);
        CExoString sTrace;
        sTrace.Format("POISONTRACE: Applying STR damage: %d\n", nDamageMultiplier * nSTRDamage);
        sTrace.CStr();
        ApplyEffect(pDamage, bLoadingModule);
    }
    if (nDEXDamage > 0 && nRemainingDuration > 0)
    {
        CGameEffect* pDamage = new CGameEffect(pEffect);
        pDamage->m_nType = CSWSEffectListHandler::EFFECT_ABILITY_DECREASE;
        pDamage->SetInteger(0, ABILITY_DEXTERITY);
        pDamage->SetInteger(1, nDamageMultiplier * nDEXDamage);
        pDamage->m_nSubType =
            (pDamage->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_TEMPORARY;
        pDamage->m_fDuration = (float)nRemainingDuration;
        pDamage->m_bExposed = FALSE;
        RemoveEffectByType(nSpellId, CSWSEffectListHandler::EFFECT_ABILITY_DECREASE,
                            ABILITY_DEXTERITY);
        CExoString sTrace;
        sTrace.Format("POISONTRACE: Applying DEX damage: %d\n", nDamageMultiplier * nDEXDamage);
        sTrace.CStr();
        ApplyEffect(pDamage, bLoadingModule);
    }
    if (nCONDamage > 0 && nRemainingDuration > 0)
    {
        CGameEffect* pDamage = new CGameEffect(pEffect);
        pDamage->m_nType = CSWSEffectListHandler::EFFECT_ABILITY_DECREASE;
        pDamage->SetInteger(0, ABILITY_CONSTITUTION);
        pDamage->SetInteger(1, nDamageMultiplier * nCONDamage);
        pDamage->m_nSubType =
            (pDamage->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_TEMPORARY;
        pDamage->m_fDuration = (float)nRemainingDuration;
        pDamage->m_bExposed = FALSE;
        RemoveEffectByType(nSpellId, CSWSEffectListHandler::EFFECT_ABILITY_DECREASE,
                            ABILITY_CONSTITUTION);
        CExoString sTrace;
        sTrace.Format("POISONTRACE: Applying CON damage: %d\n", nDamageMultiplier * nCONDamage);
        sTrace.CStr();
        ApplyEffect(pDamage, bLoadingModule);
    }
    if (nINTDamage > 0 && nRemainingDuration > 0)
    {
        CGameEffect* pDamage = new CGameEffect(pEffect);
        pDamage->m_nType = CSWSEffectListHandler::EFFECT_ABILITY_DECREASE;
        pDamage->SetInteger(0, ABILITY_INTELLIGENCE);
        pDamage->SetInteger(1, nDamageMultiplier * nINTDamage);
        pDamage->m_nSubType =
            (pDamage->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_TEMPORARY;
        pDamage->m_fDuration = (float)nRemainingDuration;
        pDamage->m_bExposed = FALSE;
        RemoveEffectByType(nSpellId, CSWSEffectListHandler::EFFECT_ABILITY_DECREASE,
                            ABILITY_INTELLIGENCE);
        CExoString sTrace;
        sTrace.Format("POISONTRACE: Applying INT damage: %d\n", nDamageMultiplier * nINTDamage);
        sTrace.CStr();
        ApplyEffect(pDamage, bLoadingModule);
    }
    if (nWISDamage > 0 && nRemainingDuration > 0)
    {
        CGameEffect* pDamage = new CGameEffect(pEffect);
        pDamage->m_nType = CSWSEffectListHandler::EFFECT_ABILITY_DECREASE;
        pDamage->SetInteger(0, ABILITY_WISDOM);
        pDamage->SetInteger(1, nDamageMultiplier * nWISDamage);
        pDamage->m_nSubType =
            (pDamage->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_TEMPORARY;
        pDamage->m_fDuration = (float)nRemainingDuration;
        pDamage->m_bExposed = FALSE;
        RemoveEffectByType(nSpellId, CSWSEffectListHandler::EFFECT_ABILITY_DECREASE,
                            ABILITY_WISDOM);
        CExoString sTrace;
        sTrace.Format("POISONTRACE: Applying WIS damage: %d\n", nDamageMultiplier * nWISDamage);
        sTrace.CStr();
        ApplyEffect(pDamage, bLoadingModule);
    }
    if (nCHADamage > 0 && nRemainingDuration > 0)
    {
        CGameEffect* pDamage = new CGameEffect(pEffect);
        pDamage->m_nType = CSWSEffectListHandler::EFFECT_ABILITY_DECREASE;
        pDamage->SetInteger(0, ABILITY_CHARISMA);
        pDamage->SetInteger(1, nDamageMultiplier * nCHADamage);
        pDamage->m_nSubType =
            (pDamage->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_TEMPORARY;
        pDamage->m_fDuration = (float)nRemainingDuration;
        pDamage->m_bExposed = FALSE;
        RemoveEffectByType(nSpellId, CSWSEffectListHandler::EFFECT_ABILITY_DECREASE,
                            ABILITY_CHARISMA);
        CExoString sTrace;
        sTrace.Format("POISONTRACE: Applying CHR damage: %d\n", nDamageMultiplier * nCHADamage);
        sTrace.CStr();
        ApplyEffect(pDamage, bLoadingModule);
    }
    return TRUE;
}
// PC 0x0050FB30 GOG 0x0050FB90 Xbox 0x00184ED0
int CSWSCreature::GetBodyBagAppearance()
{
    int nAppearance;
    bool bFailed;
    {
        CExoString sColumn("Appearance");
#ifdef _XBOX
        CTwoDimArrays* pArraysForBodyBag = g_pRules->Get2DArrays();
        EXOXBOXASSERT(pArraysForBodyBag->m_pBodyBag);
        C2DA* pTable = pArraysForBodyBag->m_pBodyBag;
#else
        C2DA* pTable = g_pRules->Get2DArrays()->m_pBodyBag;
#endif
        bFailed = !pTable->GetINTEntry(m_nBodyBag, sColumn, &nAppearance);
    }
    if (bFailed)
    {
        int nBodyBag;
        {
            CExoString sColumn("Body_Bag");
            C2DA* pTable = g_pRules->Get2DArrays()->m_pAppearance;
            bFailed = !pTable->GetINTEntry(m_cAppearanceInfo.m_nAppearance, sColumn, &nBodyBag);
        }
        if (bFailed)
            nBodyBag = CTwoDimArrays::BODY_BAG_DEFAULT_ROW;
        {
            CExoString sColumn("Appearance");
#ifdef _XBOX
            CTwoDimArrays* pArraysForBodyBag = g_pRules->Get2DArrays();
            EXOXBOXASSERT(pArraysForBodyBag->m_pBodyBag);
            C2DA* pTable = pArraysForBodyBag->m_pBodyBag;
#else
            C2DA* pTable = g_pRules->Get2DArrays()->m_pBodyBag;
#endif
            bFailed = !pTable->GetINTEntry(nBodyBag, sColumn, &nAppearance);
        }
        if (bFailed)
            nAppearance = CTwoDimArrays::BODY_BAG_DEFAULT_APPEARANCE;
    }
    return nAppearance;
}
// PC 0x0050FC90 GOG 0x0050FCF0 Xbox 0x00184FF0
void CSWSCreature::RemoveSpellActionFromRound()
{
    if (m_pcCombatRound->GetSpellActionPending() == TRUE)
    {
        m_pcCombatRound->RemoveSpellAction();
    }
}
// PC 0x0050FCC0 GOG 0x0050FD20 Xbox 0x00185020
void CSWSCreature::StartGuiTimingBar(unsigned long nTime, unsigned char nType)
{
    CSWSPlayer* pPlayer;
    CSWSMessage* pMessage;

    if (m_bPlayerCharacter == TRUE)
    {
        pPlayer = g_pAppManager->m_pServerExoApp->GetClientObjectByObjectId(
            m_nId);
        pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
        if (pPlayer != NULL && pMessage != NULL)
        {
            pMessage->SendServerToPlayerGuiTimingEvent(pPlayer, TRUE, nType,
                                                       nTime);
        }
    }
}
// PC 0x0050FD10 GOG 0x0050FD70 Xbox 0x00185070
void CSWSCreature::StopGuiTimingBar()
{
    CSWSPlayer* pPlayer;
    CSWSMessage* pMessage;

    if (m_bPlayerCharacter == TRUE)
    {
        pPlayer = g_pAppManager->m_pServerExoApp->GetClientObjectByObjectId(
            m_nId);
        pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
        if (pPlayer != NULL && pMessage != NULL)
        {
            pMessage->SendServerToPlayerGuiTimingEvent(pPlayer, FALSE, 0);
        }
    }
}
// PC 0x0050FD60 GOG 0x0050FDC0 Xbox 0x001850C0
void CSWSCreature::SetInvitedToParty(BOOL bInvited)
{
    CServerExoApp* pServer;

    m_bInvitedToParty = bInvited;
    pServer = g_pAppManager->GetServerExoApp();
    pServer->GetWorldTimer()->GetWorldTime(&m_nInvitedToPartyDay,
                                           &m_nInvitedToPartyTimeOfDay);
}
// PC 0x0050FDA0 GOG 0x0050FE00 Xbox 0x00185100
void CSWSCreature::DisplayFloatyDataToSelf(STRREF nData)
{
    CSWSPlayer* pPlayer =
        g_pAppManager->m_pServerExoApp->GetClientObjectByObjectId(m_nId);
    if (pPlayer != NULL)
    {
        CSWCCMessageData* pMessageData = new CSWCCMessageData;
        if (pMessageData != NULL)
        {
            pMessageData->SetObjectID(0, m_nId);
            pMessageData->SetInteger(CSWSMessage::FEEDBACK_INTEGER_MESSAGE,
                                     FEEDBACK_FLOATY_DATA);
            pMessageData->SetInteger(0, nData);
            int nPlayerId = pPlayer->m_nPlayerId;
            g_pAppManager->GetServerExoApp()->GetSWSMessage()
                ->SendServerToPlayerCCMessage(nPlayerId,
                    CSWSMessage::CC_MESSAGE_FEEDBACK, pMessageData, NULL);
            delete pMessageData;
        }
    }
}
// PC 0x0050FE80 GOG 0x0050FEE0 Xbox 0x001851A0
void CSWSCreature::DumpToLog()
{

    EXOLOG("Dumping Creature : %x\n", m_nId);
    EXOLOG("Name: %s\n", m_pStats->GetFullName().CStr());
    EXOLOG("IsPC: %s\n", m_pStats->m_bIsPC ? "TRUE" : "FALSE");
    EXOLOG("STR: %d\n", m_pStats->GetSTRStat());
    EXOLOG("INT: %d\n", m_pStats->GetINTStat());
    EXOLOG("WIS: %d\n", m_pStats->GetWISStat());
    EXOLOG("DEX: %d\n", m_pStats->GetDEXStat());
    EXOLOG("CON: %d\n", m_pStats->GetCONStat());
    EXOLOG("CHR: %d\n", m_pStats->GetCHAStat());
}
// PC 0x0050FF20 GOG 0x0050FF80 Xbox 0x00185210
int CSWSCreature::CalculateSpellSaveDC(int nSpellId)
{
    char nWisdomModifier;
    char nCharismaModifier;
    int nDC;

    nCharismaModifier = m_pStats->m_nCharismaModifier;
    nWisdomModifier = m_pStats->m_nWisdomModifier;
    nDC = nWisdomModifier + m_pStats->GetLevel(TRUE) + nCharismaModifier + 5;
    if (nSpellId == 159 || nSpellId == 160 || nSpellId == 161)
    {
        nDC += 5;
    }
    if (m_pStats->HasFeat(CSWFeat::FEAT_FORCE_FOCUS_MASTERY))
    {
        nDC += 4;
    }
    else if (m_pStats->HasFeat(CSWFeat::FEAT_FORCE_FOCUS_ADVANCED))
    {
        nDC += 3;
    }
    else if (m_pStats->HasFeat(CSWFeat::FEAT_FORCE_FOCUS_SENSE))
    {
        nDC += 2;
    }
    return nDC;
}

// Dead code: not in the PC executable
int CSWSCreature::UpdateSpecialAttacks()
{
    return 0;
}
CItemRepository* CSWSCreature::GetItemRepository(BOOL bParty)  // PC 0x0050FFD0 GOG 0x00510030 Xbox 0x001852C0
{
    int nOverride =
        g_pAppManager->GetClientExoApp()->GetInGameGui()->GetTopMenuOverrideCharacter();
    if ((m_bInParty && bParty) || nOverride != -1)
    {
        return g_pAppManager->GetServerExoApp()->GetPartyTable()->GetPartyItems();
    }

    return m_pcItemRepository;
}
// PC 0x00510030 GOG 0x00510090 Xbox 0x00185320
void CSWSCreature::SetIsPuppet(BOOL bIsPuppet)
{
    m_bIsPuppet = bIsPuppet;
    if (bIsPuppet)
    {
        if (m_nAILevel != CServerAIMaster::AI_LEVEL_PARTY_CREATURE)
        {
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->SetAILevel(
                this, CServerAIMaster::AI_LEVEL_PARTY_CREATURE);
        }
    }
    else if (m_nAILevel != CServerAIMaster::AI_LEVEL_NONPARTY_CREATURE)
    {
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->SetAILevel(
            this, CServerAIMaster::AI_LEVEL_NONPARTY_CREATURE);
    }
}
// PC 0x00510090 GOG 0x005100F0 Xbox 0x00185380
void CSWSCreature::OnEndDialog(CSWSObject* pObject)
{
    g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_END_DIALOGUE], m_nId, TRUE);
    if (m_bPreDialogPositionSaved)
    {
        m_bPreDialogPositionSaved = FALSE;
        if (equal(m_vPreDialogPosition, m_vPosition))
        {
            SetOrientation(m_vPreDialogOrientation);
            if (GetClientObject() != NULL && GetClientObject()->AsSWCCreature() != NULL)
            {
                GetClientObject()->AsSWCCreature()->SetOrientation(m_vPreDialogOrientation);
            }
        }
    }
}

// Dead code: not in the PC executable
BOOL CSWSCreature::GetHasSpike(unsigned char nSpikeType)
{
    CItemRepository* pRepository = GetItemRepository(TRUE);
    if (pRepository == NULL)
    {
        return FALSE;
    }

    for (int i = 0; i < pRepository->GetNumItems(); i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL && pItem->GetBaseItem()->m_nItemType == CSWBaseItem::ITEM_TYPE_SPIKE)
        {
            if (nSpikeType == 0)
            {
                if (pItem->GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_COMPUTER_SPIKE))
                {
                    return TRUE;
                }
            }
            else if (nSpikeType == 1)
            {
                if (pItem->GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_SECURITY_SPIKE))
                {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}
void CSWSCreature::ReceiveExperience(int nExperience)  // PC 0x00510130 GOG 0x00510190 Xbox 0x00185420
{
    int nPercentXP = 100;
    int nPartyPercentXP = 100;
    float fPercent = 1.0f;
    if (!m_sTag.CompareNoCase("204_b4d4") && !m_sTag.CompareNoCase("remote"))
    {
        CSWPartyTable* pParty = g_pAppManager->GetServerExoApp()->GetPartyTable();
#ifdef _XBOX
        CTwoDimArrays* pArraysForNPC = g_pRules->Get2DArrays();
        EXOXBOXASSERT(pArraysForNPC->m_pNPC);
        C2DA* pNPCTable = pArraysForNPC->m_pNPC;
#else
        C2DA* pNPCTable = g_pRules->Get2DArrays()->m_pNPC;
#endif
        if (pParty != NULL)
        {
            int nNPC = pParty->GetNPCID(GetId());
            if (nNPC != -1 && pNPCTable != NULL)
            {
                pNPCTable->GetINTEntry(nNPC, "PercentXP", &nPercentXP);
                m_sTag.CStr();
                fPercent = nPercentXP * 0.01f;
            }
            {
                CExoString sColumn("PercentXP");
                pNPCTable->GetINTEntry(CSWPartyTable::PARTY_XP_ROW, sColumn,
                                      &nPartyPercentXP);
            }
            fPercent = (nPartyPercentXP / 100.0f) * fPercent;
        }
        m_sTag.CStr();
        GetStats()->AddExperience((unsigned long)ceil(nExperience * fPercent));
        if (m_bPlayerCreated)
        {
            char nPotentialLevel = GetStats()->GetPotentialLevel();
            g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->SetValueNumber(
                "G_PC_LEVEL", nPotentialLevel);
        }
    }
}
// PC 0x00510310 GOG 0x00510370 Xbox 0x001855D0
int CSWSCreature::GetForceItemMask()
{
    int nMask;
    int nSlot;
    CSWSItem* pItem;

    nMask = 0;
    for (nSlot = 0; nSlot < 20; nSlot++)
    {
        pItem = m_pInventory->GetItemInSlot(nSlot);
        if (pItem != NULL)
        {
            switch (pItem->GetBaseItem()->m_nItemType)
            {
            case 0x1F:
                nMask |= 0x01;
                break;
            case 0x20:
                nMask |= 0x02;
                break;
            case 0x21:
                nMask |= 0x04;
                break;
            case 0x22:
                nMask |= 0x08;
                break;
            case 0x23:
                nMask |= 0x10;
                break;
            case 0x24:
                nMask |= 0x20;
                break;
            case 0x27:
            case 0x28:
            case 0x29:
                nMask |= 0x40;
                break;
            }
        }
    }
    return nMask;
}

// Dead code: not in the PC executable
BOOL CSWSCreature::GetHasPlotItemUseableOnObject()
{
    CItemRepository* pRepository = GetItemRepository(TRUE);
    for (unsigned long i = 0; i < pRepository->m_lstItems.num; i++)
    {
        CSWItemProperty* pProperty;
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL && pItem->m_bPlotObject &&
            pItem->GetPropertyByType(&pProperty, CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM))
        {
            CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(pProperty->m_nSubtype);
            if (pSpell != NULL && pSpell->m_nItemTargeting == CSWSpell::ITEM_TARGETING_PLACEABLE)
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}
// PC 0x005103B0 GOG 0x00510410 Xbox 0x00185670
CSWCCreature* CSWSCreature::GetClientCreature()
{
    if ((this)->GetClientObject() != NULL)
    {
        return (this)->GetClientObject()->AsSWCCreature();
    }
    return NULL;
}
// PC 0x005103D0 GOG 0x00510430 Xbox 0x00185690
void CSWSCreature::AddPazaakCard(CSWSItem* pItem)
{
    int nCard;
    int nVariation = (unsigned char)pItem->m_nModelVariation;
    if (nVariation > 0 && nVariation <= 18)
    {
        nCard = (nVariation + 11) % 18;
    }
    else
    {
        nCard = 0;
        switch (nVariation)
        {
        case 19:
            nCard = 22;
            break;
        case 20:
            nCard = 19;
            break;
        case 21:
            nCard = 18;
            break;
        case 22:
            nCard = 20;
            break;
        case 23:
            nCard = 21;
            break;
        }
    }
    CSWPartyTable* pPartyTable =
        g_pAppManager->GetServerExoApp()->GetPartyTable();
    int nStackSize = pItem->m_nStackSize;
    pPartyTable->m_anPazaakCards[nCard] += nStackSize;

    CItemRepository* pRepository = GetItemRepository(TRUE);
    if (pRepository->FindItemWithBaseItemType(
            CSWBaseItem::ITEM_TYPE_PAZAAK_SIDE_DECK, 0) == OBJECT_INVALID)
    {
        CSWSItem* pSideDeck = new CSWSItem(OBJECT_INVALID);
        CResRef cTemplate("g_I_PazSidebd001");
        pSideDeck->LoadFromTemplate(cTemplate);
        pRepository->AddItem(&pSideDeck, TRUE, FALSE, TRUE);
    }
}
// PC 0x00510540 GOG 0x005105A0 Xbox 0x001857E0
int CSWSCreature::RemovePazaakCard(CSWSItem* pItem)
{
    int nCard = (unsigned char)pItem->m_nModelVariation - 1;
    CSWPartyTable* pPartyTable =
        g_pAppManager->GetServerExoApp()->GetPartyTable();
    int nAvailable = pPartyTable->m_anPazaakCards[nCard];
    int nStackSize = pItem->m_nStackSize;
    int nCards = nAvailable < nStackSize ? nAvailable : nStackSize;
    pPartyTable->m_anPazaakCards[nCard] = nAvailable - nCards;
    return nCards;
}
// PC 0x00510580 GOG 0x005105E0 Xbox 0x00185820
float CSWSCreature::GetSpotCheckDistance()
{
    float fDistance;
    CServerExoApp* pServer;
    CTwoDimArrays* p2DArrays;
    C2DA* pRanges;

    fDistance = m_fPrimaryRange;
    if (m_bCombatState)
    {
        pServer = g_pAppManager->GetServerExoApp();
        if (pServer->GetPlayerCreature() != this)
        {
            CExoString sColumn("PrimaryRange");

            p2DArrays = g_pRules->m_p2DArrays;
            EXOXBOXASSERT(p2DArrays->m_pRanges);
            pRanges = p2DArrays->m_pRanges;
            pRanges->GetFLOATEntry(18, sColumn, &fDistance);
        }
    }
    return fDistance;
}
// PC 0x00510630 GOG 0x00510690 Xbox 0x001858B0
float CSWSCreature::GetListenCheckDistance()
{
    float fDistance;
    CServerExoApp* pServer;
    CTwoDimArrays* p2DArrays;
    C2DA* pRanges;

    fDistance = m_fSecondaryRange;
    if (m_bCombatState)
    {
        pServer = g_pAppManager->GetServerExoApp();
        if (pServer->GetPlayerCreature() != this)
        {
            CExoString sColumn("SecondaryRange");

            p2DArrays = g_pRules->m_p2DArrays;
            EXOXBOXASSERT(p2DArrays->m_pRanges);
            pRanges = p2DArrays->m_pRanges;
            pRanges->GetFLOATEntry(18, sColumn, &fDistance);
        }
    }
    return fDistance;
}
// PC 0x005106E0 GOG 0x00510740 Xbox 0x00185940
BOOL CSWSCreature::GetLastInstantEquip(unsigned long nSlot)
{
    switch (nSlot)
    {
    case INVENTORY_SLOT_RIGHTHAND:
        return m_bLastInstantEquipRight;
    case INVENTORY_SLOT_LEFTHAND:
        return m_bLastInstantEquipLeft;
    }
    return FALSE;
}
// PC 0x00510710 GOG 0x00510770 Xbox 0x00185970
void CSWSCreature::SetLastInstantEquip(unsigned long nSlot, BOOL bLastInstant)
{
    switch (nSlot)
    {
    case INVENTORY_SLOT_RIGHTHAND:
        m_bLastInstantEquipRight = bLastInstant;
        break;
    case INVENTORY_SLOT_LEFTHAND:
        m_bLastInstantEquipLeft = bLastInstant;
        break;
    }
}
// PC 0x00510740 GOG 0x005107A0 Xbox 0x001859A0
void CSWSCreature::InstantUseItem(OBJECT_ID oidItem)
{
    CSWSItem* pItem;
    int nProperty;
    CSWItemProperty* pProperty;

    pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
    for (nProperty = 0; nProperty < pItem->m_nActiveProperties; nProperty++)
    {
        pProperty = pItem->GetActiveProperty(nProperty);
        if (pProperty->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM)
        {
            Vector vTarget;
            unsigned short nSpell = pProperty->m_nSubtype;

            (this)
                ->SpellCastAndImpact(nSpell, vTarget, GetId(),
                                     0, oidItem);
            pItem->DecrementUses(nProperty, GetId());
            if (m_bCombatState)
            {
                m_nUseItemTimer = 3000;
            }
            break;
        }
    }

    if (m_bInParty)
    {
        CSWPartyTable* pPartyTable = g_pAppManager->GetServerExoApp()->GetPartyTable();
        if (pPartyTable != NULL)
        {
            int nConditions = pPartyTable->m_nForfeitConditions;
            if (nConditions & FORFEIT_NO_ITEMS)
            {
                pPartyTable->m_nForfeitViolation = FORFEIT_NO_ITEMS;
                CSWSArea* pArea = GetArea();
                if (pArea != NULL)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_USER_DEFINED_EVENT;
                    pEvent->SetInteger(0, USER_DEFINED_EVENT_FORFEIT_VIOLATION);
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, pArea->GetId(), pArea->GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT,
                        pEvent);
                }
            }
        }
    }
}
// PC 0x005108C0 GOG 0x00510920 Xbox 0x00185AF0
void CSWSCreature::SetAmbientAnimationState(unsigned char nState)
{
    if ((nState == AMBIENT_STATE_DEAD_FRONT || nState == AMBIENT_STATE_DEAD_BACK) &&
        (m_nAnimation == CREATURE_ANIMATION_LOOPING_PRONE || m_nAnimation == CREATURE_ANIMATION_WHIRLWIND ||
         m_nAnimation == CREATURE_ANIMATION_FORCE_PUSH))
    {
        nState = AMBIENT_STATE_DEAD_PRONE;
    }
    m_nAmbientAnimationState = nState;
}
// PC 0x00510900 GOG 0x00510960 Xbox 0x00185B30
BOOL CSWSCreature::IsInjured()
{
    extern float g_fInjuredLevel;

#ifdef _XBOX
    if (m_bDisableInjuredAnim)
        return FALSE;
    float fCurrent = (float)(this)->GetCurrentHitPoints();
    float fRatio = fCurrent / (float)(this)->GetMaxHitPoints();
    if (fRatio < g_fInjuredLevel)
#else
    if (!m_bDisableInjuredAnim &&
        (float)(this)->GetCurrentHitPoints() /
                (float)(this)->GetMaxHitPoints() <
            g_fInjuredLevel)
#endif
    {
        return TRUE;
    }

    return FALSE;
}

// PC 0x00510970 GOG 0x005109D0 Xbox 0x00185B90
void CSWSCreature::HandleAutoBalancing()
{
    unsigned char nAutoBalance = m_nMultiplierSet;
    if (nAutoBalance != 0 && !m_bInParty)
    {
        C2DA* pAutoBalance = g_pRules->Get2DArrays()->m_pAutoBalance;
        char nPCLevel;
        g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->GetValueNumber(
            "G_PC_LEVEL", nPCLevel);
        int nBaseMaxHitPoints = CSWSObject::GetMaxHitPoints(FALSE);
        m_nPCLevelAtSpawn = nPCLevel;

        float fVPMult;
        pAutoBalance->GetFLOATEntry(nAutoBalance, "VPMult", &fVPMult);

        char nLevel = max(1, nPCLevel - 1);
        m_nMaxHitPoints = ((int)((nLevel - 1) * fVPMult) + 1) * nBaseMaxHitPoints;
        SetCurrentHitPoints(GetMaxHitPoints());
    }
}

// PC 0x00510AB0 GOG 0x00510B10 Xbox 0x00185C90
void CSWSCreature::ResetHeartbeatTimer()
{
    unsigned long nDay;
    unsigned long nTime;
    g_pAppManager->GetServerExoApp()->GetActiveTimer(GetId())->GetWorldTime(&nDay, &nTime);
    m_nLastHeartbeatScriptCalendarDay = nDay;
    m_nLastHeartbeatScriptTimeOfDay = nTime;
}
// PC 0x00510B00 GOG 0x00510B60 Xbox 0x00185CE0
CResRef CSWSCreature::GetPortraitBasedOnAlignment()
{
    CExoString sResRef;
    C2DA* pPortraits = g_pRules->Get2DArrays()->m_pPortrait;
    if (pPortraits == NULL)
    {
        return GetPortrait();
    }

    sResRef = "";
    int nAlignment = GetStats()->GetGoodEvilAlignment();
    if (nAlignment <= 10)
    {
        if (!pPortraits->GetCExoStringEntry(m_nPortraitId, "BaseResRefVVVE", &sResRef))
        {
            return GetPortrait();
        }
    }
    else if (nAlignment <= 20)
    {
        if (!pPortraits->GetCExoStringEntry(m_nPortraitId, "BaseResRefVVE", &sResRef))
        {
            return GetPortrait();
        }
    }
    else if (nAlignment <= 30)
    {
        if (!pPortraits->GetCExoStringEntry(m_nPortraitId, "BaseResRefVE", &sResRef))
        {
            return GetPortrait();
        }
    }
    else if (nAlignment <= 40)
    {
        if (!pPortraits->GetCExoStringEntry(m_nPortraitId, "BaseResRefE", &sResRef))
        {
            return GetPortrait();
        }
    }
    else
    {
        return GetPortrait();
    }
    return CResRef(sResRef);
}

#ifdef _XBOX
void CSWSCreature::GetSpikeDetails(CExoArrayList<CSWGuiInterfaceAction>& lstActions,  // Xbox 0x00198F70
                                   unsigned char nSpikeType)
{
    CItemRepository* pRepository = GetItemRepository(TRUE);
    CExoString sName;
    int nLanguage = g_pAppManager->GetClientExoApp()->GetClientLanguage();
    int nAction = lstActions.num;

    if (pRepository == NULL)
    {
        return;
    }

    for (unsigned long i = 0; i < pRepository->m_lstItems.num; i++)
    {
        CSWSItem* pItem = pRepository->ItemListGetItem(i);
        if (pItem != NULL &&
            pItem->GetBaseItem()->GetItemType() != CSWBaseItem::ITEM_TYPE_SPIKE)
        {
            continue;
        }

        CSWItemProperty* pProperty;
        if (nSpikeType == 1)
        {
            if (pItem->GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_SECURITY_SPIKE) &&
                pItem->GetPropertyByType(&pProperty, CSWItemProperty::ITEM_PROPERTY_SECURITY_SPIKE) &&
                pProperty != NULL)
            {
                lstActions.SetSize(nAction + 1);
                pItem->m_sLocalizedName.GetString(nLanguage, &sName, 0);
                if (pItem->m_nStackSize > 1)
                    sName.Format("%s (%d)", sName.CStr(), pItem->GetStackSize());
                else if (pItem->m_nCharges > 1)
                    sName.Format("%s (%d)", sName.CStr(), pItem->m_nCharges);
                lstActions[nAction].m_sName = sName;
                lstActions[nAction].m_nAction = pItem->GetId() | OBJECT_LISTTYPE_MASK;
                lstActions[nAction].m_resIcon = pItem->GetIcon();
                nAction++;
            }
        }
        else if (nSpikeType == 0)
        {
            if (pItem->GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_COMPUTER_SPIKE) &&
                pItem->GetPropertyByType(&pProperty, CSWItemProperty::ITEM_PROPERTY_COMPUTER_SPIKE) &&
                pProperty != NULL)
            {
                lstActions.SetSize(nAction + 1);
                pItem->m_sLocalizedName.GetString(nLanguage, &sName, 0);
                lstActions[nAction].m_sName = sName;
                lstActions[nAction].m_nAction = pItem->GetId() | OBJECT_LISTTYPE_MASK;
                lstActions[nAction].m_resIcon = pItem->GetIcon();
                nAction++;
            }
        }
    }
}
#endif

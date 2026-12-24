#include "nwsobject.h"
#include "clientexoapp.h"
#include "gameobjectarray.h"
#include "nwsarea.h"
#include "nwsencounter.h"
#include "serveraimaster.h"
#include "nwscombatround.h"
#include "nwitem.h"
#include "nwsitem.h"
#include "nwsdoor.h"
#include "nwsplaceable.h"
#include "pathfindinfo.h"
#include "appmanager.h"
#include "serverexoapp.h"
#include "serverexoappinternal.h"
#include "nwmessage.h"
#include "factionmanager.h"
#include "nwscreaturestats.h"
#include "nwclass.h"
#include "nwfeat.h"
#include "nwitem.h"
#include "worldtimer.h"
#include "swparty.h"
#include "nwccreature.h"
#include "nwsscriptevent.h"
#include "nwsplayer.h"
#include "nwsparty.h"
#include "nwseffect.h"
#include "nwsspellimpact.h"
#include "nwsmodule.h"
#include "nwrules.h"
#include "serverinfo.h"
#include "nwfeat.h"
#include "nwstrigger.h"
#include "twodimarrays.h"
#include "twodimarray.h"
#include "swmain.h"
#include "nwsforcedaction.h"
#include "nwscript.h"
#include "guiingame.h"
#include <math.h>
#include "nwspell.h"
#include "nwrace.h"
#include "aurdraw.h"

#define MOVE_ACTION_PARAMETER_TARGET 4
#define DRIVE_SLIDE_SEARCHES 15
#define DIFFICULTY_OPTION_NO_ATTACKS_OF_OPPORTUNITY 2

#ifdef _XBOX
template <> inline void CExoArrayList<CSWSInvitationDetails>::DelIndex(int nIndex);
#endif

#define NWSCREATUREAI_DEBUG 0

#define NWSCREATUREAI_DEBUG_LINE_HEIGHT 1.0f

#define NWSCREATUREAI_DEBUG_MARKER_SIZE 0.25f
#define NWSCREATUREAI_DEBUG_MARKER(vPoint) \
    AurDrawLine((vPoint) + Vector(-NWSCREATUREAI_DEBUG_MARKER_SIZE, 0.0f, 0.0f), (vPoint) + Vector(NWSCREATUREAI_DEBUG_MARKER_SIZE, 0.0f, 0.0f), 0); \
    AurDrawLine((vPoint) + Vector(0.0f, -NWSCREATUREAI_DEBUG_MARKER_SIZE, 0.0f), (vPoint) + Vector(0.0f, NWSCREATUREAI_DEBUG_MARKER_SIZE, 0.0f), 0); \
    AurDrawLine((vPoint) + Vector(0.0f, 0.0f, -NWSCREATUREAI_DEBUG_MARKER_SIZE), (vPoint) + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_MARKER_SIZE), 0); \
    AurDrawLine((vPoint) + Vector(-NWSCREATUREAI_DEBUG_MARKER_SIZE, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), (vPoint) + Vector(NWSCREATUREAI_DEBUG_MARKER_SIZE, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), 0); \
    AurDrawLine((vPoint) + Vector(0.0f, -NWSCREATUREAI_DEBUG_MARKER_SIZE, NWSCREATUREAI_DEBUG_LINE_HEIGHT), (vPoint) + Vector(0.0f, NWSCREATUREAI_DEBUG_MARKER_SIZE, NWSCREATUREAI_DEBUG_LINE_HEIGHT), 0); \
    AurDrawLine((vPoint) + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT - NWSCREATUREAI_DEBUG_MARKER_SIZE), (vPoint) + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT + NWSCREATUREAI_DEBUG_MARKER_SIZE), 0);

unsigned long AiTimeSlice = CSWSObject::AI_TIME_SLICE;
float GrenadeThrowThreshold = 10.0f;
BOOL bNoForceMoves = FALSE;
BOOL g_bRunSubAreaScripts = TRUE;

int ShowFailedPathfinds = 0;
int NPCTurbo = 0;
int FollowLeaderFullLogging = 0;
int RenderPartyFollow = 0;
int RenderParallelograms = 0;
float fSpringFactor = 0.5f;

int CreaturePartyIndex;
char sRet[255] = "                                                  ";
// Dead code: not in the PC executable
static Vector* AllocateVectorArray(int nCount)
{
    return new Vector[nCount];
}
// PC 0x00542060 GOG 0x00542180 Xbox 0x001CA980
unsigned long CSWSCreature::AIActionFlagMine(CSWSObjectActionNode* pAction)
{
    Vector vPosition;
    float fRange;
    ActivityManager(ACTIVITY_ACTION_OBJECT_INTERACTION);
    OBJECT_ID oidTarget = (OBJECT_ID)pAction->m_pParameter[0];
    CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pTarget == NULL)
    {
        StopGuiTimingBar();
        m_bMineActionStarted = FALSE;
        return ACTION_FAILED;
    }
    if (!GetIsInUseRange(oidTarget, 0.0f, FALSE))
    {
        GetUseRange(oidTarget, vPosition, fRange, FALSE);
        AddActionToFront(ACTION_FLAG_MINE, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        Vector vOrientation;
        AddMoveToPointActionToFront(pAction->m_nGroupActionId, vPosition,
            m_oidArea, OBJECT_INVALID, TRUE, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
            vOrientation, 0, 0, FALSE);
        return ACTION_COMPLETE;
    }
    if (!m_bMineActionStarted)
    {
        m_bMineActionStarted = TRUE;
        int nAnimation;
        if (pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR ||
            pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
            nAnimation = CREATURE_ANIMATION_LOOPING_GET_MID;
        else
            nAnimation = CREATURE_ANIMATION_LOOPING_GET_LOW;
        BOOL bLooping = TRUE;
        float fSpeed = 1.0f;
        float fDuration = 4.5f;
        AddActionToFront(ACTION_FLAG_MINE, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_PLAY_ANIMATION, pAction->m_nGroupActionId,
            ACTION_PARAM_INTEGER, &nAnimation, ACTION_PARAM_FLOAT, &fSpeed,
            ACTION_PARAM_FLOAT, &fDuration, ACTION_PARAM_INTEGER, &bLooping,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        StartGuiTimingBar(FLAG_MINE_DURATION, TRUE);
        return ACTION_COMPLETE;
    }

    int nSkillRank = m_pStats->GetSkillRank(CSWRules::SKILL_DEMOLITIONS, NULL);
    BOOL bOwnMine = FALSE;
    BOOL bTakeTwenty = FALSE;
    int nDC;
    int nRoll = 0;
    if (m_bCombatState)
        nRoll = rand() % 20 + 1;
    else
    {
        nRoll = 20;
        bTakeTwenty = TRUE;
    }
    if (pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
    {
        if (pTarget->AsSWSTrigger()->GetCreator() == m_nId)
        {
            pTarget->AsSWSTrigger()->m_bTrapFlagged = TRUE;
            bOwnMine = TRUE;
        }
        else
        {
            nDC = pTarget->AsSWSTrigger()->GetDisarmDC() - FLAG_MINE_DC_REDUCTION < 1
                ? 1 : pTarget->AsSWSTrigger()->GetDisarmDC() - FLAG_MINE_DC_REDUCTION;
            if (nSkillRank + nRoll >= nDC)
                pTarget->AsSWSTrigger()->m_bTrapFlagged = TRUE;
        }
    }
    else if (pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
    {
        nDC = pTarget->AsSWSDoor()->GetDisarmDC() - FLAG_MINE_DC_REDUCTION < 1
            ? 1 : pTarget->AsSWSDoor()->GetDisarmDC() - FLAG_MINE_DC_REDUCTION;
        if (nSkillRank + nRoll >= nDC)
            pTarget->AsSWSDoor()->m_bTrapFlagged = TRUE;
    }
    else if (pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
    {
        nDC = pTarget->AsSWSPlaceable()->GetDisarmDC() - FLAG_MINE_DC_REDUCTION < 1
            ? 1 : pTarget->AsSWSPlaceable()->GetDisarmDC() - FLAG_MINE_DC_REDUCTION;
        if (nSkillRank + nRoll >= nDC)
            pTarget->AsSWSPlaceable()->m_bTrapFlagged = TRUE;
    }

    CSWCCMessageData* pData = new CSWCCMessageData;
    pData->SetObjectID(CSWCCMessageData::SKILL_DATA_CREATURE, m_nId);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_NAME, 0);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_ROLL, nRoll);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_RANK, nSkillRank);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_DC, nDC);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_TAKE_20, bTakeTwenty);
    if (bOwnMine == TRUE)
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_OWN_MINE);
    else if (nSkillRank + nRoll >= nDC)
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_SUCCESS);
    else if (bTakeTwenty)
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_RETRY);
    else
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_FAILED);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_DESCRIPTION, CSWCCMessageData::SKILL_DATA_DEMOLITIONS_STRREF);
    BroadcastSkillData(pData);
    StopGuiTimingBar();
    m_bMineActionStarted = FALSE;
    return ACTION_COMPLETE;
}
// PC 0x00542570 GOG 0x00542690 Xbox 0x001CAE70
unsigned long CSWSCreature::AIActionExamineMine(CSWSObjectActionNode* pAction)
{
    Vector vTarget;
    float fRange;
    OBJECT_ID oidTarget;

    ActivityManager(ACTIVITY_ACTION_OBJECT_INTERACTION);
    oidTarget = (OBJECT_ID)pAction->m_pParameter[0];
    CGameObject* pTarget =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pTarget == NULL)
    {
        StopGuiTimingBar();
        m_bMineActionStarted = FALSE;
        return ACTION_FAILED;
    }

    if (!GetIsInUseRange(oidTarget, 0.0f, FALSE))
    {
        GetUseRange(oidTarget, vTarget, fRange, FALSE);
        AddActionToFront(ACTION_EXAMINE_MINE, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddMoveToPointActionToFront(pAction->m_nGroupActionId, vTarget, m_oidArea,
            OBJECT_INVALID, TRUE, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
            Vector(), 0, 0, FALSE);
    }
    else
    {
        if (!m_bMineActionStarted)
        {
            m_bMineActionStarted = TRUE;
            int nAnimation;
            if (pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR ||
                pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                nAnimation = CREATURE_ANIMATION_LOOPING_GET_MID;
            else
                nAnimation = CREATURE_ANIMATION_LOOPING_GET_LOW;
            BOOL bLooping = TRUE;
            float fSpeed = 1.0f;
            float fDuration = 4.5f;
            AddActionToFront(ACTION_EXAMINE_MINE, pAction->m_nGroupActionId,
                ACTION_PARAM_OBJECT, &oidTarget, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            AddActionToFront(ACTION_PLAY_ANIMATION, pAction->m_nGroupActionId,
                ACTION_PARAM_INTEGER, &nAnimation, ACTION_PARAM_FLOAT, &fSpeed,
                ACTION_PARAM_FLOAT, &fDuration, ACTION_PARAM_INTEGER, &bLooping,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL);
            AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pAction->m_nGroupActionId,
                ACTION_PARAM_OBJECT, &oidTarget, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            StartGuiTimingBar(EXAMINE_MINE_DURATION, TIMING_BAR_EXAMINE_MINE);
        }
        else
        {
            int nRoll;
            int nDC;
            char nRank = GetStats()->GetSkillRank(CSWRules::SKILL_DEMOLITIONS, NULL);
            int nSkill = nRank;
            BOOL bTakeTwenty = FALSE;
            BOOL bRecoverable = FALSE;
            BOOL bOwnMine = FALSE;
            if (m_bCombatState)
                nRoll = rand() % 20 + 1;
            else
            {
                nRoll = 20;
                bTakeTwenty = TRUE;
            }

            if (pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
            {
                if (pTarget->AsSWSTrigger()->GetCreator() == m_nId)
                {
                    bRecoverable = TRUE;
                    bOwnMine = TRUE;
                }
                else
                {
                    nDC = pTarget->AsSWSTrigger()->GetDisarmDC() - EXAMINE_MINE_DC_ADJUSTMENT < 1
                        ? 1 : pTarget->AsSWSTrigger()->GetDisarmDC() - EXAMINE_MINE_DC_ADJUSTMENT;
                    if (nRoll + nSkill >= nDC)
                        bRecoverable = TRUE;
                }
            }
            else if (pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
            {
                nDC = pTarget->AsSWSDoor()->GetDisarmDC() - EXAMINE_MINE_DC_ADJUSTMENT < 1
                    ? 1 : pTarget->AsSWSDoor()->GetDisarmDC() - EXAMINE_MINE_DC_ADJUSTMENT;
                if (nRoll + nSkill >= nDC)
                    bRecoverable = TRUE;
            }
            else if (pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
            {
                nDC = pTarget->AsSWSPlaceable()->GetDisarmDC() - EXAMINE_MINE_DC_ADJUSTMENT < 1
                    ? 1 : pTarget->AsSWSPlaceable()->GetDisarmDC() - EXAMINE_MINE_DC_ADJUSTMENT;
                if (nRoll + nSkill >= nDC)
                    bRecoverable = TRUE;
            }

            CSWCCMessageData* pData = new CSWCCMessageData;
            pData->SetObjectID(0, GetId());
            pData->SetInteger(CSWCCMessageData::SKILL_DATA_NAME,
                CSWCCMessageData::SKILL_DATA_EXAMINE_STRREF);
            pData->SetInteger(CSWCCMessageData::SKILL_DATA_ROLL, nRoll);
            pData->SetInteger(CSWCCMessageData::SKILL_DATA_RANK, nSkill);
            pData->SetInteger(CSWCCMessageData::SKILL_DATA_DC, nDC);
            pData->SetInteger(CSWCCMessageData::SKILL_DATA_TAKE_20, bTakeTwenty);
            if (bOwnMine == TRUE)
                pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT,
                    CSWCCMessageData::SKILL_RESULT_OWN_MINE);
            else if (nRoll + nSkill >= nDC)
                pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT,
                    CSWCCMessageData::SKILL_RESULT_SUCCESS);
            else if (bTakeTwenty)
                pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT,
                    CSWCCMessageData::SKILL_RESULT_RETRY);
            else
                pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT,
                    CSWCCMessageData::SKILL_RESULT_FAILED);
            pData->SetInteger(CSWCCMessageData::SKILL_DATA_DESCRIPTION,
                CSWCCMessageData::SKILL_DATA_DEMOLITIONS_STRREF);
            BroadcastSkillData(pData);
            CSWSPlayer* pPlayer =
                g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
            if (pPlayer != NULL)
                g_pAppManager->GetServerExoApp()->GetSWSMessage()->
                    SendServerToPlayerExamineGui_MineData(pPlayer, oidTarget,
                        this, bRecoverable);
            StopGuiTimingBar();
            m_bMineActionStarted = FALSE;
        }
    }

    return ACTION_COMPLETE;
}
// PC 0x00542AB0 GOG 0x00542BD0 Xbox 0x001CB370
void CSWSCreature::SetDetectMode(unsigned char nDetectMode)
{
    if (nDetectMode != m_nDetectMode)
    {
        m_nDetectMode = nDetectMode;
        ComputeModifiedMovementRate();
    }
}
// PC 0x00542AD0 GOG 0x00542BF0 Xbox 0x001CB390
void CSWSCreature::SetStealthMode(unsigned char nStealthMode, int nValue)
{
    if (nStealthMode != m_nStealthMode)
    {
        m_nStealthMode = nStealthMode;
        m_nStealthModeValue = nValue;
        ComputeModifiedMovementRate();
    }
}
// PC 0x00542B00 GOG 0x00542C20 Xbox 0x001CB3C0
void CSWSCreature::SetCombatMode(unsigned char nMode, BOOL bUpdate)
{
    unsigned char nOldMode;
    if (bUpdate == TRUE)
    {
        nOldMode = m_nCombatMode;
        if (nMode == SWSOBJECT_COMBAT_MODE_FLURRY_OF_BLOWS)
        {
            if (m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND) != NULL)
            {
                SendFeedbackMessage(FEEDBACK_COMBAT_MODE_WEAPON_INVALID, NULL);
                return;
            }
        }
        else if (nMode == SWSOBJECT_COMBAT_MODE_RAPID_SHOT)
        {
            CSWSItem* pWeapon = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
            if (pWeapon == NULL)
            {
                SendFeedbackMessage(FEEDBACK_COMBAT_MODE_WEAPON_INVALID, NULL);
                return;
            }
            if (g_pRules->m_pBaseItemArray->GetBaseItem(pWeapon->GetBaseItemType())->m_nRangedWeapon <= 0)
            {
                SendFeedbackMessage(FEEDBACK_COMBAT_MODE_WEAPON_INVALID, NULL);
                return;
            }
        }
        else if (nMode == SWSOBJECT_COMBAT_MODE_POWER_ATTACK ||
                 nMode == SWSOBJECT_COMBAT_MODE_IMPROVED_POWER_ATTACK ||
                 nMode == SWSOBJECT_COMBAT_MODE_PARRY)
        {
            CSWSItem* pWeapon = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
            if (pWeapon != NULL &&
                g_pRules->m_pBaseItemArray->GetBaseItem(pWeapon->GetBaseItemType())->m_nRangedWeapon > 0)
            {
                SendFeedbackMessage(FEEDBACK_COMBAT_MODE_WEAPON_INVALID, NULL);
                return;
            }
        }
        m_nCombatMode = nMode;
    }
    else if (nMode == SWSOBJECT_COMBAT_MODE_COUNTERSPELL &&
             m_nCombatMode != nMode)
    {
        nOldMode = m_nCombatMode;
        m_nCombatMode = nMode;
    }
    else
    {
        if (nMode == m_nCombatMode)
            return;
        if (m_pcCombatRound->m_bRoundStarted == TRUE)
        {
            m_nDesiredCombatMode = nMode;
            return;
        }
        if (nMode == SWSOBJECT_COMBAT_MODE_FLURRY_OF_BLOWS)
        {
            if (m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND) != NULL)
            {
                SendFeedbackMessage(FEEDBACK_COMBAT_MODE_WEAPON_INVALID, NULL);
                return;
            }
        }
        else if (nMode == SWSOBJECT_COMBAT_MODE_RAPID_SHOT)
        {
            CSWSItem* pWeapon = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
            if (pWeapon == NULL)
            {
                SendFeedbackMessage(FEEDBACK_COMBAT_MODE_WEAPON_INVALID, NULL);
                return;
            }
            if (g_pRules->m_pBaseItemArray->GetBaseItem(pWeapon->GetBaseItemType())->m_nRangedWeapon <= 0)
            {
                SendFeedbackMessage(FEEDBACK_COMBAT_MODE_WEAPON_INVALID, NULL);
                return;
            }
        }
        nOldMode = m_nCombatMode;
        m_nCombatMode = nMode;
    }

    if (nMode == SWSOBJECT_COMBAT_MODE_PARRY || nOldMode == SWSOBJECT_COMBAT_MODE_PARRY)
    {
        if (nMode == SWSOBJECT_COMBAT_MODE_PARRY)
            SetActivity(ACTIVITY_PARRY, TRUE, 0);
        else
            SetActivity(ACTIVITY_PARRY, FALSE, 0);
    }
    else if (nMode == SWSOBJECT_COMBAT_MODE_POWER_ATTACK || nOldMode == SWSOBJECT_COMBAT_MODE_POWER_ATTACK)
    {
        if (nMode == SWSOBJECT_COMBAT_MODE_POWER_ATTACK)
            SetActivity(ACTIVITY_POWER_ATTACK, TRUE, 0);
        else
            SetActivity(ACTIVITY_POWER_ATTACK, FALSE, 0);
    }
    else if (nMode == SWSOBJECT_COMBAT_MODE_IMPROVED_POWER_ATTACK || nOldMode == SWSOBJECT_COMBAT_MODE_IMPROVED_POWER_ATTACK)
    {
        if (nMode == SWSOBJECT_COMBAT_MODE_IMPROVED_POWER_ATTACK)
            SetActivity(ACTIVITY_IMPROVED_POWER_ATTACK, TRUE, 0);
        else
            SetActivity(ACTIVITY_IMPROVED_POWER_ATTACK, FALSE, 0);
    }
    else if (nMode == SWSOBJECT_COMBAT_MODE_COUNTERSPELL || nOldMode == SWSOBJECT_COMBAT_MODE_COUNTERSPELL)
    {
        if (nMode == SWSOBJECT_COMBAT_MODE_COUNTERSPELL)
            SetActivity(ACTIVITY_COUNTERSPELL, TRUE, 0);
        else
            SetActivity(ACTIVITY_COUNTERSPELL, FALSE, 0);
    }
    else if (nMode == SWSOBJECT_COMBAT_MODE_FLURRY_OF_BLOWS || nOldMode == SWSOBJECT_COMBAT_MODE_FLURRY_OF_BLOWS)
    {
        if (nMode == SWSOBJECT_COMBAT_MODE_FLURRY_OF_BLOWS)
            SetActivity(ACTIVITY_FLURRY_OF_BLOWS, TRUE, 0);
        else
            SetActivity(ACTIVITY_FLURRY_OF_BLOWS, FALSE, 0);
    }
    else if (nMode == SWSOBJECT_COMBAT_MODE_RAPID_SHOT || nOldMode == SWSOBJECT_COMBAT_MODE_RAPID_SHOT)
    {
        if (nMode == SWSOBJECT_COMBAT_MODE_RAPID_SHOT)
            SetActivity(ACTIVITY_RAPID_SHOT, TRUE, 0);
        else
            SetActivity(ACTIVITY_RAPID_SHOT, FALSE, 0);
    }
}
// PC 0x00542DF0 GOG 0x00542F10 Xbox 0x001CB6B0
unsigned long CSWSCreature::AIActionItemCastSpell(CSWSObjectActionNode* pAction)
{
    Vector vTarget;
    OBJECT_ID oidItem = (OBJECT_ID)pAction->m_pParameter[0];
    int nPropertyIndex = (int)pAction->m_pParameter[1];
    OBJECT_ID oidTarget = (OBJECT_ID)pAction->m_pParameter[3];
    float fX;
    memcpy(&fX, &pAction->m_pParameter[4], sizeof(float));
    float fY;
    memcpy(&fY, &pAction->m_pParameter[5], sizeof(float));
    float fZ;
    memcpy(&fZ, &pAction->m_pParameter[6], sizeof(float));
    unsigned long nStartDay, nStartTime;
    if (pAction->m_nNumParams < 9)
    {
        g_pAppManager->GetServerExoApp()->GetActiveTimer(GetId())->GetWorldTime(
            &nStartDay, &nStartTime);
        pAction->m_pParameter[7] = (void*)nStartDay;
        pAction->m_pParameter[8] = (void*)nStartTime;
        pAction->m_nNumParams = 9;
    }
    else
    {
        nStartDay = (unsigned long)pAction->m_pParameter[7];
        nStartTime = (unsigned long)pAction->m_pParameter[8];
    }

    unsigned long nEndTime = 0;
    BOOL bCastComplete = FALSE;
    unsigned short nEndAnimation = 0;
    if (pAction->m_nNumParams > 9)
    {
        bCastComplete = (int)pAction->m_pParameter[9];
        nEndAnimation = (unsigned short)pAction->m_pParameter[10];
        nEndTime = (unsigned long)pAction->m_pParameter[11];
    }
    if (GetInParty())
    {
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        int nIndex = pClient->GetSWParty()->GetIndex(
            pClient->ServerToClientObjectId(GetId()));
#ifdef _XBOX
        if (0 <= nIndex)
#else
        if (nIndex >= 0)
#endif
            pClient->GetSWParty()->GetMemberData(nIndex)->SetCombatMessage(CSWPartyMemberData::COMBAT_MESSAGE_ENGAGED);
    }
    m_nAttackMovementTimer = ITEM_CAST_AI_DELAY;
    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE)
    {
        SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE);
        m_bItemCastSpellBroadcastAOO = FALSE;
        RemoveSpellActionFromRound();
        ProcessPendingCombatActions();
        return ACTION_FAILED;
    }

    unsigned long nCurrentDay, nCurrentTime, nElapsedDay, nElapsedTime;
    g_pAppManager->GetServerExoApp()->GetActiveTimer(GetId())->GetWorldTime(
        &nCurrentDay, &nCurrentTime);
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->SubtractWorldTimes(
        nCurrentDay, nCurrentTime, nStartDay, nStartTime,
        &nElapsedDay, &nElapsedTime);
    if (bCastComplete)
    {
        if (nElapsedTime < nEndTime)
        {
            SetAnimation(nEndAnimation);
            return ACTION_IN_PROGRESS;
        }
        SetAnimation(GetPauseReadyAnimation());
        m_bItemCastSpellBroadcastAOO = FALSE;
        RemoveSpellActionFromRound();
        ProcessPendingCombatActions();
        return ACTION_COMPLETE;
    }

    CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (oidTarget != OBJECT_INVALID && pTarget == NULL)
    {
        SetAnimation(GetPauseReadyAnimation());
        m_bItemCastSpellBroadcastAOO = FALSE;
        RemoveSpellActionFromRound();
        ProcessPendingCombatActions();
        return ACTION_FAILED;
    }
    if (pTarget != NULL && pTarget->AsSWSCreature() != NULL &&
        (pTarget->AsSWSCreature()->GetDead() ||
         pTarget->AsSWSCreature()->GetDeadTemp()))
    {
        SetAnimation(GetPauseReadyAnimation());
        m_bItemCastSpellBroadcastAOO = FALSE;
        RemoveSpellActionFromRound();
        ProcessPendingCombatActions();
        return ACTION_FAILED;
    }
    if (oidTarget == OBJECT_INVALID)
        m_oidSpellTarget = GetAreaId();
    else
        m_oidSpellTarget = oidTarget;
    CSWSCreature* pTargetCreature = NULL;
    if (pTarget != NULL)
        pTargetCreature = pTarget->AsSWSCreature();

    CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem == NULL)
    {
        SetAnimation(GetPauseReadyAnimation());
        m_bItemCastSpellBroadcastAOO = FALSE;
        RemoveSpellActionFromRound();
        ProcessPendingCombatActions();
        return ACTION_FAILED;
    }
    CSWItemProperty* pProperty = pItem->GetActiveProperty(nPropertyIndex);
    if (pProperty == NULL)
    {
        SetAnimation(GetPauseReadyAnimation());
        m_bItemCastSpellBroadcastAOO = FALSE;
        RemoveSpellActionFromRound();
        ProcessPendingCombatActions();
        return ACTION_FAILED;
    }
    int nSpellId = ConvertGrenadeSpellID(pProperty->m_nSubtype);
    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpellId);
    if (pSpell == NULL)
    {
        SetAnimation(GetPauseReadyAnimation());
        m_bItemCastSpellBroadcastAOO = FALSE;
        RemoveSpellActionFromRound();
        ProcessPendingCombatActions();
        return ACTION_FAILED;
    }
    BOOL bHostile = pSpell->m_bHostileSetting;
    if (bHostile)
    {
        ActivityManager(ACTIVITY_ACTION_CLEAR_MODES);
        SetCombatState(TRUE, COMBAT_STATE_NOTIFY);
    }
    else
        ActivityManager(ACTIVITY_ACTION_OBJECT_INTERACTION);

    g_pAppManager->GetServerExoApp()->GetActiveTimer(GetId())->GetWorldTime(
        &nCurrentDay, &nCurrentTime);
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->SubtractWorldTimes(
        nCurrentDay, nCurrentTime, nStartDay, nStartTime,
        &nElapsedDay, &nElapsedTime);
    vTarget = Vector(fX, fY, fZ);
    CExoString sModelType;
    g_pRules->Get2DArrays()->GetAppearance()->GetCExoStringEntry(
        m_cAppearanceInfo.m_nAppearance, "MODELTYPE", &sModelType);
    BOOL bHumanoid = sModelType.CompareNoCase("B") || sModelType.CompareNoCase("F");
    pAction->m_bInterruptable = FALSE;
    BOOL bForceMaster = FALSE;
    unsigned short nAnimation;
    unsigned long nCastTime, nRoundTime;
    switch (pItem->GetBaseItem()->GetItemType())
    {
    case CSWBaseItem::ITEM_TYPE_STIMULANT:
    case CSWBaseItem::ITEM_TYPE_MEDPAC:
    case CSWBaseItem::ITEM_TYPE_REPAIR_KIT:
        if (bHumanoid)
        {
            nAnimation = pTargetCreature == this ? CREATURE_ANIMATION_FIREFORGET_INJECT : CREATURE_ANIMATION_THROW_SABER_LOOP;
        }
        else
        {
            nAnimation = CREATURE_ANIMATION_COMBAT_READY;
        }
        nCastTime = ITEM_CAST_USE_TIME;
        nRoundTime = ITEM_CAST_ROUND_TIME;
        break;
    case CSWBaseItem::ITEM_TYPE_HOSTILE_USABLE:
    case CSWBaseItem::ITEM_TYPE_HOSTILE_USABLE_49:
        if (bHumanoid)
        {
            CSWSItem* pModifier = m_pInventory->GetItemInSlot(INVENTORY_SLOT_NECK);
            if ((pModifier != NULL &&
                 pModifier->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_GRENADE_MODIFIER_48) ||
                ((pModifier = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTRING)) != NULL &&
                 pModifier->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_GRENADE_MODIFIER_48))
            {
                nAnimation = CREATURE_ANIMATION_WRIST_LAUNCH;
                nCastTime = ITEM_CAST_GRENADE_LAUNCH_TIME;
            }
            else
            {
                Vector vDelta = vTarget - m_vPosition;
                if (vDelta.m_fX * vDelta.m_fX + vDelta.m_fY * vDelta.m_fY +
                    vDelta.m_fZ * vDelta.m_fZ >= GrenadeThrowThreshold * GrenadeThrowThreshold)
                {
                    nAnimation = CREATURE_ANIMATION_FIREFORGET_THROW_HIGH;
                    nCastTime = ITEM_CAST_GRENADE_THROW_TIME;
                }
                else
                {
                    nAnimation = CREATURE_ANIMATION_FIREFORGET_THROW_LOW;
                    nCastTime = ITEM_CAST_GRENADE_TOSS_TIME;
                }
            }
        }
        else
        {
            nAnimation = CREATURE_ANIMATION_COMBAT_READY;
            nCastTime = ITEM_CAST_GRENADE_THROW_TIME;
        }
        nRoundTime = ITEM_CAST_ROUND_TIME;
        bForceMaster = TRUE;
        break;
    case CSWBaseItem::ITEM_TYPE_SQUAD_MEDPAC:
        nAnimation = bHumanoid ? CREATURE_ANIMATION_STEALTH_TRANSITION : CREATURE_ANIMATION_COMBAT_READY;
        nCastTime = ITEM_CAST_USE_TIME;
        nRoundTime = ITEM_CAST_ROUND_TIME;
        break;
    case CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_20:
        nAnimation = bHumanoid ? CREATURE_ANIMATION_STEALTH_TRANSITION : CREATURE_ANIMATION_COMBAT_READY;
        nCastTime = ITEM_CAST_EQUIPPED_USE_TIME;
        nRoundTime = ITEM_CAST_EQUIPPED_ROUND_TIME;
        break;
    case CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_12:
    {
        CSWCCreature* pClientCreature = GetClientCreature();
        nRoundTime = ITEM_CAST_ROUND_TIME;
        if (pClientCreature != NULL)
            nCastTime = (unsigned long)pClientCreature->GetAnimationLength(
                CREATURE_ANIMATION_ACTIVATE_ITEM) - ITEM_CAST_ANIMATION_MARGIN;
        else
            nCastTime = ITEM_CAST_EQUIPPED_FALLBACK_TIME;
        nAnimation = nElapsedTime < nCastTime ? CREATURE_ANIMATION_ACTIVATE_ITEM : CREATURE_ANIMATION_ACTIVATE_ITEM_END;
        break;
    }
    default:
    {
        nAnimation = CREATURE_ANIMATION_SPELLCAST_1;
        nCastTime = 1;
        int nSpellCastTime = pSpell->m_nCastTime;
        nRoundTime = nSpellCastTime + 1;
        break;
    }
    }

    if (!GetCombatRound()->m_bRoundStarted)
    {
        BOOL bEngaged = FALSE;
        BOOL bMaster;
        if (bForceMaster)
            bEngaged = bMaster = TRUE;
        else
        {
            bEngaged = GetCombatRound()->ResolveEngagedState(oidTarget);
            bMaster = GetCombatRound()->ResolveMasterState(oidTarget, bEngaged);
        }
        GetCombatRound()->StartCombatRound(oidTarget, bEngaged, bMaster, 0, FALSE);
        GetCombatRound()->SetSpellCastRound(0, 0);
        m_pcCombatRound->SetRoundPaused(TRUE, GetId());
        GetCombatRound()->SetPauseTimer(nRoundTime);
        GetCombatRound()->DecrementRoundLength(nRoundTime);
    }
    if (!m_bItemCastSpellBroadcastAOO)
    {

        if ((pItem->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_STIMULANT ||
             pItem->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_STIMULANT) &&
            (!m_bPlayerCharacter || !g_pAppManager->GetServerExoApp()->GetDifficultyOption(DIFFICULTY_OPTION_NO_ATTACKS_OF_OPPORTUNITY)))
            BroadcastAttackOfOpportunity(OBJECT_INVALID);
        m_bItemCastSpellBroadcastAOO = TRUE;
    }
    if (nElapsedTime < nCastTime)
    {
        if (pItem->GetUsedActivePropertyUsesLeft(nPropertyIndex) < 1 &&
            pProperty->m_nCostValue != CSWItemProperty::ACTIVATE_ITEM_UNLIMITED_ALT &&
            pProperty->m_nCostValue != CSWItemProperty::ACTIVATE_ITEM_UNLIMITED)
        {
            SetAnimation(GetPauseReadyAnimation());
            m_bItemCastSpellBroadcastAOO = FALSE;
            RemoveSpellActionFromRound();
            ProcessPendingCombatActions();
            SendFeedbackMessage(FEEDBACK_ITEM_NO_USES, NULL);
            return ACTION_FAILED;
        }
        m_nLastSpellId = nSpellId;
        m_oidLastSpellTarget = oidTarget;
        m_vLastSpellTarget = vTarget;
        m_bLastSpellCast = FALSE;
        m_oidLastSpellCastItem = oidItem;
        m_bLastItemCastSpell = FALSE;
        CalculateLastSpellProjectileTime();
        int nLevel = m_pStats->GetClassLevel(m_pStats->GetNumClasses() - 1, FALSE);
        m_nLastItemCastSpellLevel = nLevel;
        if (pTargetCreature != NULL &&
            (pItem->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_STIMULANT ||
             pItem->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_REPAIR_KIT ||
             pItem->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_SQUAD_MEDPAC))
            pTargetCreature->SetAnimation(nAnimation);
        else
            SetAnimation(nAnimation);
        return ACTION_IN_PROGRESS;
    }

    if (!m_bLastSpellCast)
    {
        m_nLastSpellId = nSpellId;
        m_oidLastSpellTarget = oidTarget;
        m_vLastSpellTarget = vTarget;
        m_bLastSpellCast = FALSE;
        m_oidLastSpellCastItem = oidItem;
        m_bLastItemCastSpell = TRUE;
        CalculateLastSpellProjectileTime();
        int nLevel = m_pStats->GetClassLevel(m_pStats->GetNumClasses() - 1, FALSE);
        m_nLastItemCastSpellLevel = nLevel;
        if (pTargetCreature != NULL &&
            (pItem->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_STIMULANT ||
             pItem->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_REPAIR_KIT ||
             pItem->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_SQUAD_MEDPAC))
            pTargetCreature->SetAnimation(nAnimation);
        else
            SetAnimation(nAnimation);
        GetCombatRound()->m_nNumActionsTaken = GetCombatRound()->GetNumActionsTaken() + 1;
        if (pItem->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_HOSTILE_USABLE &&
            nSpellId < CSWSpell::ITEM_ABILITY_GRENADE_LAUNCHED_FRAGMENTATION)
            SpellCastAndImpact(nSpellId, vTarget, OBJECT_INVALID, CASTING_CLASS_INNATE_FF, oidItem);
        else
            SpellCastAndImpact(nSpellId, vTarget, oidTarget, CASTING_CLASS_INNATE_FF, oidItem);
        if (GetCombatRound()->GetSpellActionPending() == TRUE)
            GetCombatRound()->RemoveSpellAction();
        if (!g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nDebugFlags)
            pItem->DecrementUses(nPropertyIndex, GetId());
        if (pItem->GetBaseItem()->GetItemType() == CSWBaseItem::ITEM_TYPE_EQUIPPED_ACTIVATION_12)
        {
            pAction->m_pParameter[9] = (void*)TRUE;
            *(unsigned short*)&pAction->m_pParameter[10] = CREATURE_ANIMATION_ACTIVATE_ITEM_END;
            pAction->m_pParameter[11] = (void*)nRoundTime;
            pAction->m_nNumParams = 12;
        }
    }
    if (nElapsedTime < nRoundTime)
        return ACTION_IN_PROGRESS;
    SetAnimation(GetPauseReadyAnimation());
    m_bItemCastSpellBroadcastAOO = FALSE;
    RemoveSpellActionFromRound();
    ProcessPendingCombatActions();
    return ACTION_COMPLETE;
}
// PC 0x00543920 GOG 0x00543A40 Xbox 0x001CC200
unsigned long CSWSCreature::AIActionChangeFacingObject(CSWSObjectActionNode* pAction)
{
    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE)
    {
        return CSWSObject::ACTION_FAILED;
    }

    CGameObject* pObject;
    OBJECT_ID oidTarget = (OBJECT_ID)pAction->m_pParameter[0];
    if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
            oidTarget, &pObject) != CGameObjectArray::SUCCESS ||
        pObject->m_nObjectType <= CGameObject::OBJECT_TYPE_AREA ||
        ((CSWSObject*)pObject)->GetArea() != GetArea())
    {
        return CSWSObject::ACTION_FAILED;
    }

    Vector vPoint = pObject->AsSWSObject()->m_vPosition;
    Vector vDirection = vPoint - m_vPosition;
    vDirection.m_fZ = 0.0f;
    if (vDirection.m_fX * vDirection.m_fX +
        vDirection.m_fY * vDirection.m_fY >= SWSCREATURE_FACING_EPSILON_SQUARED)
    {
        SetOrientation(normalize(vDirection));
    }

    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x00543A50 GOG 0x00543B70 Xbox 0x001CC340
unsigned long CSWSCreature::AIActionChangeFacingPoint(CSWSObjectActionNode* pAction)
{
    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE)
    {
        return CSWSObject::ACTION_FAILED;
    }

    float fX;
    float fY;
    float fZ;
    memcpy(&fX, &pAction->m_pParameter[0], sizeof(float));
    memcpy(&fY, &pAction->m_pParameter[1], sizeof(float));
    memcpy(&fZ, &pAction->m_pParameter[2], sizeof(float));
    Vector vPoint(fX, fY, fZ);
    Vector vDirection = vPoint - m_vPosition;
    vDirection.m_fZ = 0.0f;
    if (vDirection * vDirection >= SWSCREATURE_FACING_EPSILON_SQUARED)
    {
        SetOrientation(normalize(vDirection));
    }

    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x00543B20 GOG 0x00543C40 Xbox 0x001CC410
unsigned long CSWSCreature::AIActionCheckMoveAwayFromLocation(CSWSObjectActionNode* pAction)
{
    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE)
        return ACTION_FAILED;

    Vector vAway;
    CSWSArea* pArea = GetArea();
    memcpy(&vAway.m_fX, &pAction->m_pParameter[0], sizeof(float));
    memcpy(&vAway.m_fY, &pAction->m_pParameter[1], sizeof(float));
    memcpy(&vAway.m_fZ, &pAction->m_pParameter[2], sizeof(float));
    BOOL bRun = (int)pAction->m_pParameter[3];
    int nDistance = (int)pAction->m_pParameter[4];
    BOOL bOption = (int)pAction->m_pParameter[5];
    Vector vDelta = m_vPosition - vAway;
    if (vDelta.m_fX * vDelta.m_fX + vDelta.m_fY * vDelta.m_fY + vDelta.m_fZ * vDelta.m_fZ <= *(float*)&nDistance * *(float*)&nDistance)
    {
        Vector vDestination = pArea->ComputeAwayVector(
            m_vPosition, vAway, *(float*)&nDistance, m_pcPathfindInformation);
        OBJECT_ID oidArea = pArea->GetId();
        AddActionToFront(ACTION_CHECK_MOVE_AWAY_FROM_LOCATION, pAction->m_nGroupActionId,
            ACTION_PARAM_FLOAT, &vAway.m_fX, ACTION_PARAM_FLOAT, &vAway.m_fY,
            ACTION_PARAM_FLOAT, &vAway.m_fZ, ACTION_PARAM_INTEGER, &bRun,
            ACTION_PARAM_FLOAT, &nDistance, ACTION_PARAM_INTEGER, &bOption,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        Vector vOrientation;
        AddMoveToPointActionToFront(pAction->m_nGroupActionId, vDestination,
            oidArea, OBJECT_INVALID, bRun, 0.0f, 0.0f,
            FALSE, 0, 0, FALSE, TRUE, FALSE, vOrientation, 0, 0, FALSE);
        AddPathfindingWaitActionToFront(pAction->m_nGroupActionId);
    }
    return ACTION_COMPLETE;
}
// PC 0x00543CF0 GOG 0x00543E10 Xbox 0x001CC5F0
unsigned long CSWSCreature::AIActionCheckInterAreaPathfinding(CSWSObjectActionNode* pAction)
{
    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE)
        return ACTION_FAILED;
    if (GetArea() == NULL)
        return ACTION_IN_PROGRESS;

    int nAreas = m_pcPathfindInformation->m_nAreaPathLength;
    if (nAreas > 1)
    {
        int* pAreaPath = new int[nAreas - 1];
        int* pAreaPathCost = NULL;
        if (nAreas > 2)
        {
            pAreaPathCost = new int[nAreas - 2];
            for (int i = 0; i < nAreas - 2; i++)
                pAreaPathCost[i] = m_pcPathfindInformation->m_pAreaPath[i + 1];
        }
        for (int i = 0; i < nAreas - 1; i++)
            pAreaPath[i] = m_pcPathfindInformation->m_pAreaPath[i + 1];

        if (m_pcPathfindInformation->m_pAreaPath != NULL)
            delete[] m_pcPathfindInformation->m_pAreaPath;
        if (m_pcPathfindInformation->m_pAreaPathCost != NULL)
            delete[] m_pcPathfindInformation->m_pAreaPathCost;
        m_pcPathfindInformation->m_pAreaPathCost = pAreaPathCost;
        m_pcPathfindInformation->m_pAreaPath = pAreaPath;
        m_pcPathfindInformation->m_nAreaPathLength = nAreas - 1;

        if (GetArea() != NULL)
        {
            g_pAppManager->GetServerExoApp()->GetModule()->SetIntraAreaGoal(
                m_pcPathfindInformation);
            float fX = m_pcPathfindInformation->m_fNewPointEndX;
            float fY = m_pcPathfindInformation->m_fNewPointEndY;
            float fZ = m_pcPathfindInformation->m_fNewPointEndZ;
            OBJECT_ID oidArea = m_pcPathfindInformation->m_oidNewPointEndArea;
            m_pcPathfindInformation->m_fNewPointEndX = fX - 5.0f;
            m_pcPathfindInformation->m_bAreaLegStarted = TRUE;
            AddMoveToPointActionToFront(pAction->m_nGroupActionId, Vector(fX, fY, fZ),
                oidArea, OBJECT_INVALID, FALSE, 0.0f, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
                Vector(), 0, 0, FALSE);
            AddPathfindingWaitActionToFront(pAction->m_nGroupActionId);
        }
    }
    else
    {
        m_pcPathfindInformation->ResetInterAreaSearchData();
    }
    float fWait = 0.75f;
    AddActionToFront(ACTION_WAIT, pAction->m_nGroupActionId,
        ACTION_PARAM_FLOAT, &fWait, 0, NULL, 0, NULL, 0, NULL,
        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
        0, NULL, 0, NULL, 0, NULL);
    return ACTION_COMPLETE;
}
// PC 0x00543F80 GOG 0x005440A0 Xbox 0x001CC880
unsigned long CSWSCreature::AIActionCheckMoveToObject(CSWSObjectActionNode* pAction)
{
    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE)
        return ACTION_FAILED;

    OBJECT_ID oidTarget = (OBJECT_ID)pAction->m_pParameter[0];
    BOOL bRun = (int)pAction->m_pParameter[1];
    Vector vPosition;
    float fRange = 0.0f;
    CGameObject* pObject;

    if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
            oidTarget, &pObject) != CGameObjectArray::SUCCESS)
        return ACTION_FAILED;

    CSWSArea* pArea = ((CSWSObject*)pObject)->GetArea();
    GetUseRange(oidTarget, vPosition, fRange, FALSE);
    if (pArea == NULL)
    {
        if (pObject->AsSWSCreature() != NULL)
        {
            pArea = g_pAppManager->GetServerExoApp()->GetModule()->GetArea();
            vPosition = pObject->AsSWSCreature()->m_vDesiredAreaLocation;
        }
        if (pArea == NULL)
            return ACTION_FAILED;
    }

    if (pArea != GetArea() || !GetIsInUseRange(oidTarget, 0.0f, FALSE))
    {
        OBJECT_ID oidArea = pArea->GetId();
        AddActionToFront(ACTION_CHECK_MOVE_TO_OBJECT, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_INTEGER, &bRun,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        Vector vOrientation;
        AddMoveToPointActionToFront(pAction->m_nGroupActionId, vPosition,
            oidArea, oidTarget, bRun, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
            vOrientation, 0, 0, FALSE);
        AddPathfindingWaitActionToFront(pAction->m_nGroupActionId);
    }
    SetLockOrientationToObject(CGameObjectArray::INVALIDOBJID, FALSE);
    return ACTION_COMPLETE;
}
// PC 0x005441A0 GOG 0x005442C0 Xbox 0x001CCAA0
unsigned long CSWSCreature::AIActionCheckMoveToObjectRadius(CSWSObjectActionNode* pAction)
{
    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE)
        return ACTION_FAILED;

    OBJECT_ID oidTarget = (OBJECT_ID)pAction->m_pParameter[0];
    BOOL bRun = (int)pAction->m_pParameter[1];
    float fRange;
    memcpy(&fRange, &pAction->m_pParameter[2], sizeof(float));
    float fRadius;
    memcpy(&fRadius, &pAction->m_pParameter[3], sizeof(float));
    BOOL bCheckRange = (int)pAction->m_pParameter[4];
    BOOL bUseRange = FALSE;
    if (pAction->m_pParameter[5] != NULL)
        bUseRange = (int)pAction->m_pParameter[5];
    BOOL bStopAtUseRange = (int)pAction->m_pParameter[6];
    Vector vPosition;
    float fUseRange;
    CGameObject* pObject;

    if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
            oidTarget, &pObject) != CGameObjectArray::SUCCESS ||
            pObject == NULL || pObject->AsSWSObject() == NULL)
        return ACTION_FAILED;

    GetUseRange(oidTarget, vPosition, fUseRange, FALSE);
    CSWSArea* pArea = pObject->AsSWSObject()->GetArea();
    if (pObject->AsSWSObject()->GetArea() == NULL)
    {
        if (pObject->AsSWSCreature() == NULL)
            return ACTION_FAILED;
        pArea = g_pAppManager->GetServerExoApp()->GetModule()->GetArea();
        vPosition = pObject->AsSWSCreature()->m_vDesiredAreaLocation;
    }
    if (pArea == NULL || GetArea() == NULL)
        return ACTION_FAILED;

    BOOL bDifferentArea = pArea != GetArea();
    float fExtraRange = max(0.0f, fRadius - fUseRange);
    BOOL bInRange = GetIsInUseRange(oidTarget, fExtraRange, bUseRange);
    if (bDifferentArea || !bInRange)
    {
        OBJECT_ID oidArea = pArea->GetId();
        AddActionToFront(ACTION_CHECK_MOVE_TO_OBJECT_RADIUS, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_INTEGER, &bRun,
            ACTION_PARAM_FLOAT, &fRange, ACTION_PARAM_FLOAT, &fRadius,
            ACTION_PARAM_INTEGER, &bCheckRange, ACTION_PARAM_INTEGER, &bUseRange,
            ACTION_PARAM_INTEGER, &bStopAtUseRange, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        Vector vOrientation;
        AddMoveToPointActionToFront(pAction->m_nGroupActionId, vPosition,
            oidArea, oidTarget, bRun, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, TRUE,
            vOrientation, 0, 0, bStopAtUseRange);
        AddPathfindingWaitActionToFront(pAction->m_nGroupActionId);
    }
    return ACTION_COMPLETE;
}
// PC 0x00544460 GOG 0x00544580 Xbox 0x001CCD70
unsigned long CSWSCreature::AIActionCheckMoveToPoint(CSWSObjectActionNode* pAction)
{
    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE ||
        !(m_nAIState & AI_STATE_CAN_MOVE))
        return ACTION_FAILED;

    float fX;
    memcpy(&fX, &pAction->m_pParameter[0], sizeof(float));
    float fY;
    memcpy(&fY, &pAction->m_pParameter[1], sizeof(float));
    float fZ;
    memcpy(&fZ, &pAction->m_pParameter[2], sizeof(float));
    OBJECT_ID oidArea = (OBJECT_ID)pAction->m_pParameter[3];
    OBJECT_ID oidTarget = (OBJECT_ID)pAction->m_pParameter[4];
    BOOL bRun = (int)pAction->m_pParameter[5];
    CGameObject* pObject;
    unsigned char nResult = g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
            oidArea, &pObject);
    if (nResult != CGameObjectArray::SUCCESS)
        return ACTION_FAILED;

    float fRange = m_pcPathfindInformation->m_fPersonalSpace;
    BOOL bDifferentArea = GetArea() != NULL && oidArea != GetArea()->GetId();
    Vector vDelta = m_vPosition - Vector(fX, fY, fZ);
    if (bDifferentArea ||
        vDelta.m_fX * vDelta.m_fX + vDelta.m_fY * vDelta.m_fY +
            vDelta.m_fZ * vDelta.m_fZ >= (fRange * 2.0f) * (fRange * 2.0f))
    {
        AddActionToFront(ACTION_CHECK_MOVE_TO_POINT, pAction->m_nGroupActionId,
            ACTION_PARAM_FLOAT, &fX, ACTION_PARAM_FLOAT, &fY,
            ACTION_PARAM_FLOAT, &fZ, ACTION_PARAM_OBJECT, &oidArea,
            ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_INTEGER, (void*)bRun,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        Vector vOrientation;
        Vector vPosition(fX, fY, fZ);
        AddMoveToPointActionToFront(pAction->m_nGroupActionId, vPosition,
            oidArea, oidTarget, bRun, 0.0f, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
            vOrientation, 0, 0, FALSE);
        AddPathfindingWaitActionToFront(pAction->m_nGroupActionId);
    }
    return ACTION_COMPLETE;
}
// PC 0x00544690 GOG 0x005447B0 Xbox 0x001CCFB0
unsigned long CSWSCreature::AIActionCheckMoveToPointRadius(CSWSObjectActionNode* pAction)
{
    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE)
        return ACTION_FAILED;

    float fX;
    memcpy(&fX, &pAction->m_pParameter[0], sizeof(float));
    float fY;
    memcpy(&fY, &pAction->m_pParameter[1], sizeof(float));
    float fZ;
    memcpy(&fZ, &pAction->m_pParameter[2], sizeof(float));
    OBJECT_ID oidArea = (OBJECT_ID)pAction->m_pParameter[3];
    OBJECT_ID oidTarget = (OBJECT_ID)pAction->m_pParameter[4];
    BOOL bRun = (int)pAction->m_pParameter[5];
    float fRange;
    memcpy(&fRange, &pAction->m_pParameter[6], sizeof(float));
    BOOL bStopAtUseRange = (int)pAction->m_pParameter[7];
    CGameObject* pObject;
    unsigned char nResult = g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
            oidArea, &pObject);
    if (nResult != CGameObjectArray::SUCCESS)
        return ACTION_FAILED;

    BOOL bDifferentArea = GetArea() != NULL && oidArea != GetArea()->GetId();
    Vector vDelta = m_vPosition - Vector(fX, fY, fZ);
    if (bDifferentArea || vDelta.m_fX * vDelta.m_fX + vDelta.m_fY * vDelta.m_fY >
            (fRange + NWSCREATURE_POINT_RADIUS_TOLERANCE) *
            (fRange + NWSCREATURE_POINT_RADIUS_TOLERANCE))
    {
        AddActionToFront(ACTION_CHECK_MOVE_TO_POINT_RADIUS, pAction->m_nGroupActionId,
            ACTION_PARAM_FLOAT, &fX, ACTION_PARAM_FLOAT, &fY,
            ACTION_PARAM_FLOAT, &fZ, ACTION_PARAM_OBJECT, &oidArea,
            ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_INTEGER, &bRun,
            ACTION_PARAM_FLOAT, &fRange, ACTION_PARAM_INTEGER, &bStopAtUseRange,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        Vector vOrientation;
        Vector vPosition(fX, fY, fZ);
        AddMoveToPointActionToFront(pAction->m_nGroupActionId, vPosition,
            oidArea, oidTarget, bRun, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
            vOrientation, 0, 0, bStopAtUseRange);
        AddPathfindingWaitActionToFront(pAction->m_nGroupActionId);
    }
    return ACTION_COMPLETE;
}
// PC 0x005448B0 GOG 0x005449D0 Xbox 0x001CD1E0
unsigned long CSWSCreature::AIActionCheckMoveToFollowRadius(CSWSObjectActionNode* pAction)
{
    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE)
        return ACTION_FAILED;

    float fX;
    memcpy(&fX, &pAction->m_pParameter[0], sizeof(float));
    float fY;
    memcpy(&fY, &pAction->m_pParameter[1], sizeof(float));
    float fZ;
    memcpy(&fZ, &pAction->m_pParameter[2], sizeof(float));
    OBJECT_ID oidArea = (OBJECT_ID)pAction->m_pParameter[3];

    OBJECT_ID oidTarget = (OBJECT_ID)pAction->m_pParameter[4];
    int nMovementFlags = (int)pAction->m_pParameter[5];
    float fRadius;
    memcpy(&fRadius, &pAction->m_pParameter[6], sizeof(float));
    CGameObject* pObject;
    if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
            oidArea, &pObject) != CGameObjectArray::SUCCESS)
        return ACTION_FAILED;

    BOOL bDifferentArea = GetArea() != NULL && oidArea != GetArea()->GetId();
    Vector vDelta(m_vPosition.m_fX - fX, m_vPosition.m_fY - fY,
        m_vPosition.m_fZ - fZ);
    if (bDifferentArea || vDelta * vDelta > (fRadius + NWSCREATURE_FOLLOW_RADIUS_TOLERANCE) *
            (fRadius + NWSCREATURE_FOLLOW_RADIUS_TOLERANCE))
    {
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        OBJECT_ID oidCreature = pClient->ServerToClientObjectId(GetId());
        int nIndex = g_pAppManager->GetClientExoApp()->GetSWParty()->GetIndex(oidCreature);
        if (nIndex >= 0)
        {

#ifdef _XBOX
            CSWPartyMemberData* pMember = g_pAppManager->GetClientExoApp()->GetSWParty()->GetMemberData(nIndex); pMember->m_nCharacterIndex = CSWPartyMemberData::FOLLOW_FIND_PATH; pMember->m_nCharacterIndex = CSWPartyMemberData::FOLLOW_WAITING_FOR_PATH;
#else
            CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty(); pParty->m_aPartyMemberData[nIndex].m_nCharacterIndex = CSWPartyMemberData::FOLLOW_FIND_PATH;
            pParty->m_aPartyMemberData[nIndex].m_nCharacterIndex = CSWPartyMemberData::FOLLOW_WAITING_FOR_PATH;
#endif
        }
    }
    return ACTION_COMPLETE;
}
// PC 0x00544A30 GOG 0x00544B50 Xbox 0x001CD370
unsigned long CSWSCreature::AIActionEncounterCreatureDestroySelf()
{
    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE)
    {
        return CSWSObject::ACTION_FAILED;
    }

    CSWSEncounter* pEncounter = g_pAppManager->GetServerExoApp()->GetEncounterByGameObjectID(m_oidEncounter);
    if (pEncounter != NULL)
    {
        pEncounter->RemoveFromActiveCreatureCount(m_pStats->GetChallengeRating(), TRUE);
        m_bAlreadyRemovedFromEncounter = TRUE;
    }

    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    pServer->GetServerAIMaster()->AddEventDeltaTime(
        0, ENCOUNTER_CREATURE_DESTROY_DELAY, m_nId, m_nId,
        CServerAIMaster::EVENT_DESTROY_OBJECT);
    m_bCommandable = FALSE;
    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x00544AF0 GOG 0x00544C10 Xbox 0x001CD430
unsigned char CSWSCreature::CanEquipWeapon(CSWSItem* pItem,
                                         unsigned long* pnSlot,
                                         BOOL bCheckRestrictions, BOOL bFeedback)
{
    CSWSItem* pRightItem;
    CSWSItem* pLeftItem;
    CSWBaseItem* pRightBaseItem = NULL;
    CSWBaseItem* pLeftBaseItem = NULL;
    CSWBaseItem* pBaseItem;

    if (*pnSlot == INVENTORY_SLOT_RIGHTHAND ||
        *pnSlot == INVENTORY_SLOT_LEFTHAND)
    {
        pRightItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
        pLeftItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);
        if (pRightItem != NULL)
            pRightBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(
                pRightItem->GetBaseItemType());
        if (pLeftItem != NULL)
            pLeftBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(
                pLeftItem->GetBaseItemType());

        if (pItem != NULL)
        {
            pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(
                pItem->GetBaseItemType());
            if (pRightItem == NULL && pLeftItem == NULL)
            {
                if (*pnSlot == INVENTORY_SLOT_LEFTHAND)
                    *pnSlot = INVENTORY_SLOT_RIGHTHAND;
                return EQUIP_ITEM_OK;
            }
            else if (pRightItem != NULL && pLeftItem == NULL)
            {
                if (pBaseItem->GetIsTwoHanded() == TRUE)
                {
                    *pnSlot = INVENTORY_SLOT_RIGHTHAND;
                    return EQUIP_ITEM_REPLACE_HANDS;
                }
                if ((pRightBaseItem->m_nRangedWeapon > 0) ==
                    (pBaseItem->m_nRangedWeapon > 0))
                {
                    if (pRightBaseItem->GetIsOneHanded() == TRUE)
                    {
                        if (*pnSlot == INVENTORY_SLOT_LEFTHAND)
                            return EQUIP_ITEM_OK;
                        return EQUIP_ITEM_REPLACE;
                    }
                    *pnSlot = INVENTORY_SLOT_RIGHTHAND;
                    return EQUIP_ITEM_REPLACE;
                }
                *pnSlot = INVENTORY_SLOT_RIGHTHAND;
                return EQUIP_ITEM_REPLACE;
            }
            else if (pRightItem != NULL && pLeftItem != NULL)
            {
                if (pBaseItem->GetIsTwoHanded() == TRUE)
                {
                    *pnSlot = INVENTORY_SLOT_RIGHTHAND;
                    return EQUIP_ITEM_REPLACE_HANDS;
                }
                if ((pRightBaseItem->m_nRangedWeapon > 0) ==
                    (pBaseItem->m_nRangedWeapon > 0))
                    return EQUIP_ITEM_REPLACE;
                *pnSlot = INVENTORY_SLOT_RIGHTHAND;
                return EQUIP_ITEM_REPLACE_HANDS;
            }
        }
    }
    return 0;
}
// PC 0x00544C50 GOG 0x00544D70 Xbox 0x001CD590
unsigned char CSWSCreature::CanEquipWeapon2(CSWSItem* pItem,
                                          unsigned long* pnSlot,
                                          BOOL bCheckRestrictions, BOOL bFeedback)
{
    CSWSItem* pRightItem;
    CSWSItem* pLeftItem;
    CSWBaseItem* pRightBaseItem = NULL;
    CSWBaseItem* pLeftBaseItem = NULL;
    CSWBaseItem* pBaseItem;

    if (*pnSlot == INVENTORY_SLOT_RIGHTHAND2 ||
        *pnSlot == INVENTORY_SLOT_LEFTHAND2)
    {
        pRightItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND2);
        pLeftItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND2);
        if (pRightItem != NULL)
            pRightBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(
                pRightItem->GetBaseItemType());
        if (pLeftItem != NULL)
            pLeftBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(
                pLeftItem->GetBaseItemType());

        if (pItem != NULL)
        {
            pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(
                pItem->GetBaseItemType());
            if (pRightItem == NULL && pLeftItem == NULL)
            {
                if (*pnSlot == INVENTORY_SLOT_LEFTHAND2)
                    *pnSlot = INVENTORY_SLOT_RIGHTHAND2;
                return EQUIP_ITEM_OK;
            }
            else if (pRightItem != NULL && pLeftItem == NULL)
            {
                if (pBaseItem->GetIsTwoHanded() == TRUE)
                {
                    *pnSlot = INVENTORY_SLOT_RIGHTHAND2;
                    return EQUIP_ITEM_REPLACE_HANDS2;
                }
                if ((pRightBaseItem->m_nRangedWeapon > 0) ==
                    (pBaseItem->m_nRangedWeapon > 0))
                {
                    if (pRightBaseItem->GetIsOneHanded() == TRUE)
                    {
                        if (*pnSlot == INVENTORY_SLOT_LEFTHAND2)
                            return EQUIP_ITEM_OK;
                        return EQUIP_ITEM_REPLACE;
                    }
                    *pnSlot = INVENTORY_SLOT_RIGHTHAND2;
                    return EQUIP_ITEM_REPLACE;
                }
                *pnSlot = INVENTORY_SLOT_RIGHTHAND2;
                return EQUIP_ITEM_REPLACE;
            }
            else if (pRightItem != NULL && pLeftItem != NULL)
            {
                if (pBaseItem->GetIsTwoHanded() == TRUE)
                {
                    *pnSlot = INVENTORY_SLOT_RIGHTHAND2;
                    return EQUIP_ITEM_REPLACE_HANDS2;
                }
                if ((pRightBaseItem->m_nRangedWeapon > 0) ==
                    (pBaseItem->m_nRangedWeapon > 0))
                    return EQUIP_ITEM_REPLACE;
                *pnSlot = INVENTORY_SLOT_RIGHTHAND2;
                return EQUIP_ITEM_REPLACE_HANDS2;
            }
        }
    }
    return 0;
}
// PC 0x0054AD10 GOG 0x0054AE30 Xbox 0x001D3D50
unsigned long CSWSCreature::AIActionCheckMoveAwayFromObject(CSWSObjectActionNode* pAction)
{

    if (GetDead() == TRUE || CSWSObject::GetIsPCDying() == TRUE ||
        GetDeadTemp() == TRUE)
    {
        return CSWSObject::ACTION_FAILED;
    }

    OBJECT_ID oidFleeFrom = (OBJECT_ID)pAction->m_pParameter[0];
    BOOL bRun = (int)pAction->m_pParameter[1];
    float fMoveAwayRange;
    memcpy(&fMoveAwayRange, &pAction->m_pParameter[2], sizeof(float));
    int nRemainingChecks = (int)pAction->m_pParameter[3];
    Vector vFleeFrom;
    CGameObject* pTarget;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    if (pServer->GetObjectArray()->GetGameObject(oidFleeFrom, &pTarget) !=
        CGameObjectArray::SUCCESS)
    {
        return CSWSObject::ACTION_FAILED;
    }

    vFleeFrom = ((CSWSObject*)pTarget)->m_vPosition;
    CSWSArea* pArea = ((CSWSObject*)pTarget)->GetArea();
    CExoLinkedList<CSWSObjectActionNode>* pActions = &m_lQueuedActions;
    BOOL bCancelled;
    do
    {
        bCancelled = FALSE;
        if (pActions != NULL)
        {
            CSWSObjectActionNode* pQueuedAction = pActions->GetHead();
            CExoLinkedListNode* pPos = pActions->GetHeadPos();
            while (pQueuedAction != NULL && !bCancelled)
            {
                if (pQueuedAction->m_nActionId ==
                        CSWSObject::ACTION_CHECK_MOVE_AWAY_FROM_OBJECT)
                {
                    OBJECT_ID oidQueued = (OBJECT_ID)pQueuedAction->m_pParameter[0];
                    if (pQueuedAction == NULL && oidQueued != 0)
                        return CSWSObject::ACTION_FAILED;
                    if (oidQueued == oidFleeFrom)
                    {
                        CancelAction(0, pQueuedAction->m_nGroupActionId);
                        bCancelled = TRUE;
                    }
                    else
                    {
                        pQueuedAction = pActions->GetNext(pPos);
                    }
                }
                else
                {
                    pQueuedAction = pActions->GetNext(pPos);
                }
            }
        }
    }
    while (bCancelled == TRUE);

    Vector vDelta = m_vPosition - vFleeFrom;
    if (pArea == CSWSObject::GetArea() &&
        vDelta * vDelta <= fMoveAwayRange * fMoveAwayRange &&
        nRemainingChecks >= 1)
    {
        nRemainingChecks--;
        Vector vDestination = pArea->ComputeAwayVector(
            m_vPosition, vFleeFrom, fMoveAwayRange, m_pcPathfindInformation);
        OBJECT_ID oidArea = pArea->GetId();
        CSWSObject::AddActionToFront(
            CSWSObject::ACTION_CHECK_MOVE_AWAY_FROM_OBJECT, pAction->m_nGroupActionId,
            CSWSObject::ACTION_PARAM_OBJECT, &oidFleeFrom,
            CSWSObject::ACTION_PARAM_INTEGER, &bRun,
            CSWSObject::ACTION_PARAM_FLOAT, &fMoveAwayRange,
            CSWSObject::ACTION_PARAM_INTEGER, &nRemainingChecks,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        Vector vOrientation;
        AddMoveToPointActionToFront(
            pAction->m_nGroupActionId, vDestination, oidArea, OBJECT_INVALID, bRun,
            0.0f, 0.0f, FALSE, 0, FALSE, FALSE, TRUE, FALSE,
            vOrientation, 0, 0, FALSE);
        AddPathfindingWaitActionToFront(pAction->m_nGroupActionId);
    }
    return CSWSObject::ACTION_COMPLETE;
}
enum
{
    SET_MINE_DIFFICULTY_EASY = 0,
    SET_MINE_DIFFICULTY_HARD = 2,
    SET_MINE_DIFFICULTY_DC_MODIFIER = 5,
    SET_MINE_STRENGTH_MINOR = 0,
    SET_MINE_STRENGTH_AVERAGE = 3,
    SET_MINE_STRENGTH_DEADLY = 9,
    SET_MINE_STRENGTH_DEVASTATING = 12,
    SET_MINE_TRIGGER_DELAY = 3000
};
// PC 0x0054F440 GOG 0x0054F560 Xbox 0x001D8460
unsigned long CSWSCreature::AIActionSetMine(CSWSObjectActionNode* pAction)
{
    CExoString sTrapScript;
    CSWSTrigger* pTrigger = NULL;
    Vector vTarget;
    Vector vMoveTo;
    int nDetectDCMod;
    int nDisarmDCMod;

    ActivityManager(ACTIVITY_ACTION_OBJECT_INTERACTION);

    OBJECT_ID oidItem = (OBJECT_ID)pAction->m_pParameter[0];
    OBJECT_ID oidTarget = (OBJECT_ID)pAction->m_pParameter[1];
    float fX, fY, fZ;
    memcpy(&fX, &pAction->m_pParameter[2], sizeof(float));
    memcpy(&fY, &pAction->m_pParameter[3], sizeof(float));
    memcpy(&fZ, &pAction->m_pParameter[4], sizeof(float));
    Vector vPosition(fX, fY, fZ);
    vTarget = vPosition;

    CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem == NULL)
    {
        StopGuiTimingBar();
        m_bMineActionStarted = FALSE;
        return ACTION_FAILED;
    }

    CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pTarget == NULL)
    {
        if (equal(vTarget, Vector()))
        {
            m_bMineActionStarted = FALSE;
            return ACTION_FAILED;
        }
    }
    else
        vTarget = pTarget->AsSWSObject()->m_vPosition;

    if (GetArea() != NULL && !GetArea()->GetPlayerCanSetMines())
    {
        StopGuiTimingBar();
        m_bMineActionStarted = FALSE;
        return ACTION_FAILED;
    }

    float fRange;
    BOOL bInRange;
    if (pTarget == NULL)
    {
        vMoveTo = vTarget - normalize(m_vPosition - vTarget);
        Vector vDifference = m_vPosition - vMoveTo;
        bInRange = vDifference * vDifference < 2.25f;
    }
    else
    {
        GetUseRange(oidTarget, vMoveTo, fRange, FALSE);
        bInRange = GetIsInUseRange(oidTarget, 0.5f, FALSE);
    }

    if (!bInRange)
    {
        AddActionToFront(ACTION_SET_MINE, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidItem, ACTION_PARAM_OBJECT, &oidTarget,
            ACTION_PARAM_FLOAT, &fX, ACTION_PARAM_FLOAT, &fY, ACTION_PARAM_FLOAT, &fZ,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        if (pTarget == NULL)
        {
            AddActionToFront(ACTION_CHANGE_FACING_POINT, pAction->m_nGroupActionId,
                ACTION_PARAM_FLOAT, &fX, ACTION_PARAM_FLOAT, &fY, ACTION_PARAM_FLOAT, &fZ,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        }
        else
        {
            AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pAction->m_nGroupActionId,
                ACTION_PARAM_OBJECT, &oidTarget, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        }
        if (pTarget == NULL)
        {
            Vector vOrientation;
            AddMoveToPointActionToFront(pAction->m_nGroupActionId, vMoveTo, GetAreaId(),
                OBJECT_INVALID, TRUE, 1.0f, 0.0f, FALSE, 0, FALSE, FALSE, FALSE, FALSE,
                vOrientation, 0, 0, FALSE);
        }
        else
        {
            Vector vOrientation;
            AddMoveToPointActionToFront(pAction->m_nGroupActionId, vMoveTo, GetAreaId(),
                oidTarget, TRUE, fRange, 0.0f, FALSE, 0, FALSE, FALSE, FALSE, FALSE,
                vOrientation, 0, 0, FALSE);
        }
        m_bFacingAndAnimationDone = TRUE;
        return ACTION_COMPLETE;
    }

    if (!m_bFacingAndAnimationDone)
    {
        AddActionToFront(ACTION_SET_MINE, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidItem, ACTION_PARAM_OBJECT, &oidTarget,
            ACTION_PARAM_FLOAT, &fX, ACTION_PARAM_FLOAT, &fY, ACTION_PARAM_FLOAT, &fZ,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        m_bFacingAndAnimationDone = TRUE;
        return ACTION_COMPLETE;
    }

    if (!m_bMineActionStarted)
    {
        m_bMineActionStarted = TRUE;
        int nAnimation = CREATURE_ANIMATION_MINE_ARM;
        BOOL bWait = TRUE;
        float fSpeed = 1.0f;
        float fDuration = 2.0f;
        AddActionToFront(ACTION_SET_MINE, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidItem, ACTION_PARAM_OBJECT, &oidTarget,
            ACTION_PARAM_FLOAT, &fX, ACTION_PARAM_FLOAT, &fY, ACTION_PARAM_FLOAT, &fZ,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_PLAY_ANIMATION, pAction->m_nGroupActionId,
            ACTION_PARAM_INTEGER, &nAnimation, ACTION_PARAM_FLOAT, &fSpeed,
            ACTION_PARAM_FLOAT, &fDuration, ACTION_PARAM_INTEGER, &bWait,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        StartGuiTimingBar(SET_MINE_TIMING_DURATION, GUI_TIMING_SET_MINE);
        return ACTION_COMPLETE;
    }

    int nTrapType = pItem->GetActiveProperty(0)->m_nSubtype;
    int nMineStrength = SET_MINE_STRENGTH_MINOR;
    switch (nTrapType)
    {
    case TRAP_BASE_TYPE_FRAGMENTATION_MINE_MINOR:
    case TRAP_BASE_TYPE_LASER_SLICING_MINOR:
    case TRAP_BASE_TYPE_SONIC_CHARGE_MINOR:
        nMineStrength = SET_MINE_STRENGTH_MINOR;
        break;
    case TRAP_BASE_TYPE_FRAGMENTATION_MINE_AVERAGE:
    case TRAP_BASE_TYPE_LASER_SLICING_AVERAGE:
    case TRAP_BASE_TYPE_SONIC_CHARGE_AVERAGE:
        nMineStrength = SET_MINE_STRENGTH_AVERAGE;
        break;
    case TRAP_BASE_TYPE_FRAGMENTATION_MINE_DEADLY:
    case TRAP_BASE_TYPE_LASER_SLICING_DEADLY:
    case TRAP_BASE_TYPE_SONIC_CHARGE_DEADLY:
    case TRAP_BASE_TYPE_FRAGMENTATION_MINE_STRONG:
    case TRAP_BASE_TYPE_LASER_SLICING_STRONG:
    case TRAP_BASE_TYPE_SONIC_CHARGE_STRONG:
        nMineStrength = SET_MINE_STRENGTH_DEADLY;
        break;
    case TRAP_BASE_TYPE_FRAGMENTATION_MINE_DEVASTATING:
    case TRAP_BASE_TYPE_LASER_SLICING_DEVASTATING:
    case TRAP_BASE_TYPE_SONIC_CHARGE_DEVASTATING:
        nMineStrength = SET_MINE_STRENGTH_DEVASTATING;
        break;
    }
    int nSetDC;
    g_pRules->Get2DArrays()->GetTraps()->GetINTEntry(nTrapType, "SetDC", &nSetDC);
    int nDifficultyModifier = 0;
    switch (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nDifficultyLevel)
    {
    case SET_MINE_DIFFICULTY_EASY:
        nDifficultyModifier = -SET_MINE_DIFFICULTY_DC_MODIFIER;
        break;
    case SET_MINE_DIFFICULTY_HARD:
        nDifficultyModifier = SET_MINE_DIFFICULTY_DC_MODIFIER;
        break;
    }
    nSetDC += nDifficultyModifier;
    if (nSetDC < 1)
        nSetDC = 1;
    int nSkill = m_pStats->GetSkillRank(CSWRules::SKILL_DEMOLITIONS, NULL);
    BOOL bTakeTwenty = FALSE;
    int nRoll;
    if (!m_bCombatState || pTarget != NULL)
    {
        nRoll = 20;
        bTakeTwenty = TRUE;
    }
    if (!bTakeTwenty)
        nRoll = rand() % 20 + 1;
    nRoll += nSkill;
    BOOL bCriticalFailure = FALSE;
    BOOL bSuccess = FALSE;
    if (nRoll >= nSetDC)
        bSuccess = TRUE;
    else if (!bTakeTwenty && nRoll < nSetDC - SET_MINE_CRITICAL_FAILURE_MARGIN)
        bCriticalFailure = TRUE;
    if (bSuccess || bCriticalFailure)
    {
        g_pRules->Get2DArrays()->GetTraps()->GetINTEntry(nTrapType, "DetectDCMod", &nDetectDCMod);
        g_pRules->Get2DArrays()->GetTraps()->GetINTEntry(nTrapType, "DisarmDCMod", &nDisarmDCMod);
        g_pRules->Get2DArrays()->GetTraps()->GetCExoStringEntry(nTrapType, "TrapScript", &sTrapScript);
        if (pTarget != NULL && pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
        {
            CSWSDoor* pDoor = pTarget->AsSWSDoor();
            if (!pDoor->m_bTrapFlag)
            {
                pDoor->m_bTrapFlag = TRUE;
                pDoor->m_nTrapType = nTrapType;
                pDoor->m_asScripts[CSWSDoor::SCRIPT_ON_TRAP_TRIGGERED] = sTrapScript;
                pDoor->SetDetectDC(nDetectDCMod + nRoll);
                pDoor->SetDisarmDC(nRoll + nDisarmDCMod);
                pDoor->m_bTrapDetectable = TRUE;
                pDoor->m_bTrapDisarmable = FALSE;
                pDoor->m_bTrapOneShot = TRUE;
                int nOwnerSkill = m_pStats->GetSkillRank(CSWRules::SKILL_DEMOLITIONS, NULL);
                pDoor->m_nOwnerDemolitionsSkill = nOwnerSkill;
                OBJECT_ID oidDoor = pDoor->GetId();
                CSWSArea* pArea = GetArea();
                pArea->m_pTrapList.Add(oidDoor);

                pTrigger = new CSWSTrigger(OBJECT_INVALID);
                pTrigger->SetCreator(GetId());
                pTrigger->m_nTrapType = nTrapType;
                pTrigger->m_bTrap = TRUE;
                pTrigger->SetPosition(pDoor->m_vPosition, TRUE, TRUE, FALSE);
                pTrigger->m_nFaction = GetFactionId();
                pTrigger->m_bTrapDisarmable = FALSE;
                pTrigger->m_bTrapDetectable = FALSE;
                pTrigger->m_bPartyInteract = FALSE;
                int nTrapName = 0;
                g_pRules->Get2DArrays()->GetTraps()->GetINTEntry(nTrapType, "TrapName", &nTrapName);
                pTrigger->m_lsLocalizedName.m_dwStringRef = nTrapName;
                OBJECT_ID oidTrigger = pTrigger->GetId();
                CSWSArea* pTriggerArea = GetArea();
                pTriggerArea->m_pTrapList.Add(oidTrigger);
                CSWSArea* pGeometryArea = GetArea();
                pTrigger->CreateNewGeometry(2.0f, vTarget, pGeometryArea);
                pTrigger->AddToArea(GetArea(), pDoor->m_vPosition.m_fX,
                    pDoor->m_vPosition.m_fY, pDoor->m_vPosition.m_fZ);
                pDoor->m_pTrapTrigger = pTrigger;
                if (!bCriticalFailure)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_MINE_TRIGGERED;
                    pEvent->SetInteger(0, TRUE);
                    pEvent->SetInteger(1, FALSE);
                    pEvent->SetInteger(2, TRUE);
                    pEvent->SetInteger(3, nMineStrength);
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, SET_MINE_TRIGGER_DELAY, GetId(), oidTarget,
                        CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                }
            }
        }
        else if (pTarget != NULL && pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
        {
            CSWSPlaceable* pPlaceable = pTarget->AsSWSPlaceable();
            if (!pPlaceable->m_nTrapFlag)
            {
                pPlaceable->m_nTrapType = nTrapType;
                pPlaceable->m_nTrapFlag = TRUE;
                pPlaceable->m_sScripts[CSWSPlaceable::SCRIPT_ONTRAPTRIGGERED] = sTrapScript;
                unsigned char nDetectDC = nDetectDCMod + nRoll;
                pPlaceable->m_nTrapDetectDC = nDetectDC;
                unsigned char nDisarmDC = nRoll + nDisarmDCMod;
                pPlaceable->m_nDisarmDC = nDisarmDC;
                pPlaceable->m_bTrapDetectable = TRUE;
                pPlaceable->m_bTrapDisarmable = FALSE;
                pPlaceable->m_bTrapOneShot = TRUE;
                int nOwnerSkill = m_pStats->GetSkillRank(CSWRules::SKILL_DEMOLITIONS, NULL);
                pPlaceable->m_nOwnerDemolitionsSkill = nOwnerSkill;
                OBJECT_ID oidPlaceable = pPlaceable->GetId();
                CSWSArea* pArea = GetArea();
                pArea->m_pTrapList.Add(oidPlaceable);

                pTrigger = new CSWSTrigger(OBJECT_INVALID);
                pTrigger->SetCreator(GetId());
                pTrigger->m_nTrapType = nTrapType;
                pTrigger->m_bTrap = TRUE;
                pTrigger->SetPosition(pPlaceable->m_vPosition, TRUE, TRUE, FALSE);
                pTrigger->m_nFaction = GetFactionId();
                pTrigger->m_bTrapDisarmable = FALSE;
                pTrigger->m_bTrapDetectable = FALSE;
                pTrigger->m_bPartyInteract = FALSE;
                int nTrapName = 0;
                g_pRules->Get2DArrays()->GetTraps()->GetINTEntry(nTrapType, "TrapName", &nTrapName);
                pTrigger->m_lsLocalizedName.m_dwStringRef = nTrapName;
                OBJECT_ID oidTrigger = pTrigger->GetId();
                CSWSArea* pTriggerArea = GetArea();
                pTriggerArea->m_pTrapList.Add(oidTrigger);
                CSWSArea* pGeometryArea = GetArea();
                pTrigger->CreateNewGeometry(2.0f, vTarget, pGeometryArea);
                pTrigger->AddToArea(GetArea(), pPlaceable->m_vPosition.m_fX,
                    pPlaceable->m_vPosition.m_fY, pPlaceable->m_vPosition.m_fZ);
                pPlaceable->m_pTrapTrigger = pTrigger;
                if (!bCriticalFailure)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_MINE_TRIGGERED;
                    pEvent->SetInteger(0, TRUE);
                    pEvent->SetInteger(1, FALSE);
                    pEvent->SetInteger(2, TRUE);
                    pEvent->SetInteger(3, nMineStrength);
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, SET_MINE_TRIGGER_DELAY, GetId(), oidTarget,
                        CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                }
            }
        }
        else
        {
            pTrigger = new CSWSTrigger(OBJECT_INVALID);
            pTrigger->SetCreator(GetId());
            pTrigger->m_nTrapType = nTrapType;
            pTrigger->m_asScripts[CSWSTrigger::SCRIPT_ONTRAPTRIGGERED] = sTrapScript;
            int nDetectDC = nDetectDCMod + nRoll;
            pTrigger->m_nTrapDetectDC = nDetectDC;
            int nDisarmDC = nRoll + nDisarmDCMod;
            pTrigger->m_nTrapDisarmDC = nDisarmDC;
            pTrigger->m_bTrap = TRUE;
            pTrigger->m_bTrapDetectable = TRUE;
            pTrigger->m_bTrapDisarmable = TRUE;
            pTrigger->SetPosition(m_vPosition, TRUE, TRUE, FALSE);

            pTrigger->m_nFaction = GetFactionId();
            int nOwnerSkill = m_pStats->GetSkillRank(CSWRules::SKILL_DEMOLITIONS, NULL);
            pTrigger->m_nOwnerDemolitionsSkill = nOwnerSkill;
            int nTrapName = 0;
            g_pRules->Get2DArrays()->GetTraps()->GetINTEntry(nTrapType, "TrapName", &nTrapName);
            pTrigger->m_lsLocalizedName.m_dwStringRef = nTrapName;
            CSWSArea* pGeometryArea = GetArea();
            pTrigger->CreateNewGeometry(2.0f, vTarget, pGeometryArea);
            pTrigger->AddToArea(GetArea(), m_vPosition.m_fX, m_vPosition.m_fY, m_vPosition.m_fZ);
            OBJECT_ID oidTrigger = pTrigger->GetId();
            CSWSArea* pArea = GetArea();
            pArea->m_pTrapList.Add(oidTrigger);
        }
        if (GetItemRepository(TRUE)->GetItemInRepository(pItem, TRUE))
        {
            if (pItem->m_nStackSize > 1)
                pItem->m_nStackSize--;
            else if (RemoveItem(pItem, TRUE, TRUE, NULL))
            {
                CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
                if (pPlayer != NULL)
                    g_pAppManager->GetServerExoApp()->GetSWSMessage()->SendServerPlayerItemUpdate_DestroyItem(pPlayer, pItem->GetId());
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, GetId(), pItem->GetId(), CServerAIMaster::EVENT_DESTROY_OBJECT);
            }
        }
        CScriptEvent* pLoseEvent = new CScriptEvent;
        pLoseEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_LOSE_ITEM;
        pLoseEvent->SetObjectID(0, pItem->GetId());
        g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, GetId(), g_pAppManager->GetServerExoApp()->GetModule()->GetId(),
            CServerAIMaster::EVENT_SIGNAL_EVENT, pLoseEvent);

        if (bCriticalFailure)
        {
            if (pTarget == NULL && pTrigger != NULL)
            {
                pTrigger->m_bTrap = TRUE;
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_OBJECT_ENTER;
                pEvent->SetObjectID(0, GetId());
                pEvent->SetInteger(0, TRUE);
                pEvent->SetInteger(1, TRUE);
                pEvent->SetInteger(2, TRUE);
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, GetId(), pTrigger->GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
            else if (pTarget->AsSWSPlaceable() != NULL || pTarget->AsSWSDoor() != NULL)
            {
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_MINE_TRIGGERED;
                pEvent->SetInteger(0, TRUE);
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
        }
    }

    CSWCCMessageData* pData = new CSWCCMessageData;
    pData->SetObjectID(CSWCCMessageData::SKILL_DATA_CREATURE, GetId());
    if (pTarget != NULL && (pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE ||
                           pTarget->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR))
        pData->SetObjectID(CSWCCMessageData::SKILL_DATA_TARGET, pTarget->GetId());
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_NAME, CSWCCMessageData::SKILL_DATA_SET_STRREF);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_ROLL, nRoll - nSkill);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_RANK, nSkill);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_DC, nSetDC);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_TAKE_20, bTakeTwenty);
    if (bSuccess)
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_SUCCESS);
    else if (bTakeTwenty)
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_RETRY);
    else if (bCriticalFailure)
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_CRITICAL_FAILURE);
    else
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_FAILED);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_DESCRIPTION, CSWCCMessageData::SKILL_DATA_DEMOLITIONS_STRREF);
    BroadcastSkillData(pData);
    BroadcastVoiceChat(bSuccess ? VOICE_SET_MINE_SUCCESS : VOICE_SET_MINE_FAILURE);
    ClearActivities(ACTIVITY_DETECT | ACTIVITY_DIALOG | ACTIVITY_REST);
    RemoveCombatInvisibilityEffects();
    StopGuiTimingBar();
    m_bMineActionStarted = FALSE;
    m_bFacingAndAnimationDone = FALSE;
    return ACTION_COMPLETE;
}
// PC 0x00550620 GOG 0x00550740 Xbox 0x001D9530
unsigned char CSWSCreature::CanEquipItem(CSWSItem* pItem,
                                        unsigned long* pnSlot,
                                        BOOL bCheckRestrictions,
                                        BOOL bLoading, BOOL bFeedback)
{
    if (bCheckRestrictions == TRUE && m_pStats->m_bIsPC == TRUE && !bLoading)
    {
        if (m_pStats->GetLevel() < pItem->GetMinEquipLevel() &&
            g_pAppManager->GetServerExoApp()->GetServerInfo()
                ->m_bItemLevelRestrictions)
        {
            if (bFeedback == TRUE)
            {
                SendFeedbackMessage(FEEDBACK_ITEM_LEVEL_RESTRICTION, NULL);
            }
            return 0;
        }
    }

    unsigned char nResult;
    if (pItem->m_bNonEquippable)
    {
        return 0;
    }
    if (!CheckProficiencies(pItem, *pnSlot))
    {
        return 0;
    }
    if (!CheckItemAlignmentRestrictions(pItem))
    {
        if (bCheckRestrictions == TRUE && bFeedback == TRUE)
        {
            SendFeedbackMessage(FEEDBACK_ITEM_ALIGNMENT_RESTRICTION, NULL);
        }
        return 0;
    }
    else if (!CheckItemClassRestrictions(pItem))
    {
        if (bCheckRestrictions == TRUE && bFeedback == TRUE)
        {
            SendFeedbackMessage(FEEDBACK_ITEM_CLASS_RESTRICTION, NULL);
        }
        return 0;
    }
    else if (!CheckItemRaceRestrictions(pItem, TRUE))
    {
        if (bCheckRestrictions == TRUE && bFeedback == TRUE)
        {
            SendFeedbackMessage(FEEDBACK_ITEM_RACE_RESTRICTION, NULL);
        }
        return 0;
    }
    else if (!CheckItemFeatRestrictions(pItem))
    {
        if (bCheckRestrictions == TRUE && bFeedback == TRUE)
        {
            SendFeedbackMessage(FEEDBACK_ITEM_FEAT_RESTRICTION, NULL);
        }
        return 0;
    }
    else if (!CheckItemGenderRestrictions(pItem))
    {
        if (bCheckRestrictions == TRUE && bFeedback == TRUE)
        {
            SendFeedbackMessage(FEEDBACK_ITEM_GENDER_RESTRICTION, NULL);
        }
        return 0;
    }
    else if (!CheckItemPCRestrictions(pItem))
    {
        if (bCheckRestrictions == TRUE && bFeedback == TRUE)
        {
            SendFeedbackMessage(FEEDBACK_ITEM_PC_RESTRICTION, NULL);
        }
        return 0;
    }
    else if (!CheckItemAttributeRestrictions(pItem))
    {
        if (bCheckRestrictions == TRUE && bFeedback == TRUE)
        {
            SendFeedbackMessage(FEEDBACK_ITEM_ATTRIBUTE_RESTRICTION, NULL);
        }
        return 0;
    }
    else if (!CheckItemCNPCRestrictions(pItem))
    {
        if (bCheckRestrictions == TRUE && bFeedback == TRUE)
        {
            SendFeedbackMessage(FEEDBACK_ITEM_CNPC_RESTRICTION, NULL);
        }
        return 0;
    }
    else
    {
        switch (*pnSlot)
        {
        case INVENTORY_SLOT_RIGHTHAND:
        case INVENTORY_SLOT_LEFTHAND:
            nResult = CanEquipWeapon(pItem, pnSlot, bCheckRestrictions, bFeedback);
            break;
        case INVENTORY_SLOT_RIGHTHAND2:
        case INVENTORY_SLOT_LEFTHAND2:
            nResult = CanEquipWeapon2(pItem, pnSlot, bCheckRestrictions, bFeedback);
            break;
        default:
            nResult = CanEquipMiscellaneous(pItem, pnSlot,
                                           bCheckRestrictions, bFeedback);
            break;
        }
        unsigned long nSlot = *pnSlot;
        if (nSlot == INVENTORY_SLOT_RIGHTHAND2)
        {
            *pnSlot = INVENTORY_SLOT_RIGHTHAND2 | INVENTORY_SLOT_RIGHTHAND;
        }
        else if (nSlot == INVENTORY_SLOT_LEFTHAND2)
        {
            *pnSlot = INVENTORY_SLOT_LEFTHAND2 | INVENTORY_SLOT_LEFTHAND;
        }
        BOOL bCanEquip = FALSE;
        CSWBaseItem* pBaseItem =
            g_pRules->GetBaseItemArray()->GetBaseItem(pItem->GetBaseItemType());
        if (pBaseItem != NULL)
        {
            bCanEquip = (pBaseItem->GetEquipableSlots() & *pnSlot) != 0;
        }
        *pnSlot = nSlot;
        if (!bCanEquip)
        {
            nResult = 0;
        }
    }
    return nResult;
}
// PC 0x0054AFD0 GOG 0x0054B0F0 Xbox 0x001D4030
unsigned char CSWSCreature::CanEquipMiscellaneous(CSWSItem* pItem,
                                                  unsigned long* pnSlot,
                                                  BOOL bCheckRestrictions, BOOL bFeedback)
{
    if (!CheckProficiencies(pItem, *pnSlot))
    {
        if (bCheckRestrictions == TRUE && bFeedback == TRUE)
        {
            SendFeedbackMessage(FEEDBACK_ITEM_PROFICIENCY_REQUIRED, NULL);
        }
        return 0;
    }

    if (m_pInventory->GetItemInSlot(*pnSlot) != NULL)
    {
        if (bCheckRestrictions == TRUE && bFeedback == TRUE)
        {
            SendFeedbackMessage(FEEDBACK_EQUIPPED_ITEM_SWAPPED, NULL);
        }
        return EQUIP_ITEM_REPLACE;
    }

    return EQUIP_ITEM_OK;
}
// PC 0x00544DC0 GOG 0x00544EE0 Xbox 0x001CD700
BOOL CSWSCreature::CheckProficiencies(CSWSItem* pItem, unsigned long nSlot)
{
    int i;

    if (g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType())->GetEquipableSlots() == 0)
    {
        return FALSE;
    }

    if (m_pStats->HasFeat(CSWFeat::FEAT_PROFICIENCY_ALL))
    {
        return TRUE;
    }

    for (i = 0; i < g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType())->m_nRequiredFeatCount; i++)
    {
        if (!m_pStats->HasFeat(g_pRules->m_pBaseItemArray->GetBaseItem(pItem->GetBaseItemType())->GetRequiredFeat(i)))
        {
            return FALSE;
        }
    }

    return TRUE;
}
// PC 0x0054B050 GOG 0x0054B170 Xbox 0x001D40B0
BOOL CSWSCreature::AcquireItem(CSWSItem** ppItem, OBJECT_ID oidCaller,
                               OBJECT_ID oidRepository, BOOL bDisplayFeedback)
{
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    CSWSItem* pContainer = NULL;
    CItemRepository* pRepository = NULL;

    if ((*ppItem)->GetPossessor() != oidCaller)
    {
        pContainer = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(
            (*ppItem)->GetPossessor());
        if (pContainer == NULL || pContainer->GetPossessor() != oidCaller)
        {
            return FALSE;
        }
        oidCaller = (*ppItem)->GetPossessor();
    }

    if (oidRepository == OBJECT_INVALID)
    {
        pRepository = GetItemRepository(TRUE);
    }
    else
    {
        pContainer =
            g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidRepository);
        if (pContainer != NULL)
        {
            pRepository = pContainer->m_pItemRepository;
        }
    }

    CGameObject* pPossessor = g_pAppManager->GetServerExoApp()->GetGameObject(oidCaller);
    if (pPossessor != NULL)
    {
        if (pPossessor->m_nObjectType == SW_OBJECT_TYPE_CREATURE)
        {
            pPossessor->AsSWSCreature()->RemoveItem(*ppItem, FALSE, TRUE, NULL);
        }
        else if (pPossessor->m_nObjectType == SW_OBJECT_TYPE_PLACEABLE)
        {
            pPossessor->AsSWSPlaceable()->RemoveItem(*ppItem);
        }
        else if (pPossessor->m_nObjectType == SW_OBJECT_TYPE_ITEM &&
                 pPossessor->AsSWSItem()->m_pItemRepository != NULL)
        {
            CSWSItem* pItem = pPossessor->AsSWSItem();
            pItem->m_pItemRepository->RemoveItem(*ppItem);
        }
    }
    else if (pContainer != NULL &&
             g_pRules->m_pBaseItemArray->GetBaseItem((*ppItem)->GetBaseItemType())
                 ->m_bContainer &&
             g_pRules->m_pBaseItemArray->GetBaseItem(pContainer->GetBaseItemType())
                 ->m_bContainer)
    {
        return FALSE;
    }

    BOOL bResult = pRepository->AddItem(ppItem, TRUE, bDisplayFeedback, TRUE);
    if (bResult == TRUE)
    {
        if (pPossessor == NULL && *ppItem != NULL)
        {
            (*ppItem)->RemoveFromArea();
        }
        if (oidRepository == CGameObjectArray::INVALIDOBJID)
        {
            if (*ppItem != NULL)
            {
                (*ppItem)->SetPossessor(m_nId, TRUE, bDisplayFeedback, OBJECT_INVALID);
            }
        }
        else if (*ppItem != NULL)
        {
            (*ppItem)->SetPossessor(oidRepository, TRUE, bDisplayFeedback, OBJECT_INVALID);
        }
    }
    return bResult;
}
// PC 0x0054B230 GOG 0x0054B350 Xbox 0x001D4290
unsigned long CSWSCreature::AIActionRandomWalk(CSWSObjectActionNode* pAction)
{
    float fWait = NWSCREATURE_RANDOM_WALK_WAIT;
    float fX;
    memcpy(&fX, &pAction->m_pParameter[0], sizeof(float));
    float fY;
    memcpy(&fY, &pAction->m_pParameter[1], sizeof(float));
    float fZ;
    memcpy(&fZ, &pAction->m_pParameter[2], sizeof(float));
    OBJECT_ID oidArea = (OBJECT_ID)pAction->m_pParameter[3];
    CSWSArea* pArea = g_pAppManager->GetServerExoApp()->GetAreaByGameObjectID(oidArea);
    if (pArea == NULL)
        return ACTION_FAILED;

    while (!m_lQueuedActions.IsEmpty())
        delete m_lQueuedActions.RemoveHead();

    if (m_nAILevel > CServerAIMaster::AI_LEVEL_EMPTY_AREA_CREATURE)
    {
        AddActionToFront(ACTION_RANDOM_WALK, pAction->m_nGroupActionId,
            ACTION_PARAM_FLOAT, &fX, ACTION_PARAM_FLOAT, &fY,
            ACTION_PARAM_FLOAT, &fZ, ACTION_PARAM_OBJECT, &oidArea,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_WAIT, pAction->m_nGroupActionId,
            ACTION_PARAM_FLOAT, &fWait, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL);

        Vector vDestination(fX, fY, 0.0f);
        Vector vDirection;
        vDestination.m_fX += rand() % NWSCREATURE_RANDOM_WALK_RANGE -
            NWSCREATURE_RANDOM_WALK_OFFSET;
        vDestination.m_fY += rand() % NWSCREATURE_RANDOM_WALK_RANGE -
            NWSCREATURE_RANDOM_WALK_OFFSET;
        vDestination.m_fZ = pArea->ComputeHeight(vDestination, TRUE, NULL);
        vDirection = vDestination - m_vPosition;
        float fDistance = magnitude(vDirection);
        float fOriginalDistance = fDistance;
        float fMinimumDistance = fDistance * NWSCREATURE_RANDOM_WALK_MINIMUM_FRACTION;
        vDirection = normalize(vDirection);
        pArea->m_pSearchInfo = m_pcPathfindInformation;
        float fRadius = m_pcPathfindInformation->m_fPersonalSpace;
        float fWidth = m_pcPathfindInformation->m_fHeight;
        int nAttempts = NWSCREATURE_RANDOM_WALK_MAX_ATTEMPTS;
        while (pArea->TestDirectLine(m_vPosition, vDestination,
                   fRadius, fWidth, 0, NULL) != CSWSArea::DIRECT_LINE_CLEAR)
        {
            fDistance *= NWSCREATURE_RANDOM_WALK_SHORTEN_FACTOR;
            if (fDistance < fMinimumDistance)
            {

                rand();
                vDirection = cross(Vector(0.0f, 0.0f, 1.0f), vDirection);
                vDirection = cross(Vector(0.0f, 0.0f, 1.0f), vDirection);
                vDirection = -vDirection;
                fDistance = fOriginalDistance;
            }
            vDestination = m_vPosition + vDirection * fDistance;
            if (fDistance < NWSCREATURE_RANDOM_WALK_MINIMUM_DISTANCE || nAttempts-- < 0)
                return ACTION_COMPLETE;
            fRadius = m_pcPathfindInformation->m_fPersonalSpace;
            fWidth = m_pcPathfindInformation->m_fHeight;
        }
        AddMoveToPointActionToFront(pAction->m_nGroupActionId, vDestination,
            oidArea, OBJECT_INVALID, FALSE, 0.0f, 0.0f,
            FALSE, 0, 0, FALSE, TRUE, FALSE, Vector(), 0, 0, FALSE);
        return ACTION_COMPLETE;
    }
    else
    {
        fWait = NWSCREATURE_RANDOM_WALK_IDLE_WAIT;
        AddActionToFront(ACTION_RANDOM_WALK, pAction->m_nGroupActionId,
            ACTION_PARAM_FLOAT, &fX, ACTION_PARAM_FLOAT, &fY,
            ACTION_PARAM_FLOAT, &fZ, ACTION_PARAM_OBJECT, &oidArea,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_WAIT, pAction->m_nGroupActionId,
            ACTION_PARAM_FLOAT, &fWait, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL);
    }
    return ACTION_COMPLETE;
}
// PC 0x0054B740 GOG 0x0054B860 Xbox 0x001D4850
BOOL CSWSCreature::HandleSubAreaStateChanges(
    CExoArrayList<OBJECT_ID>* pNewSubAreas,
    CExoArrayList<OBJECT_ID>* pIntersectingSubAreas,
    BOOL bCheckTriggerType, BOOL bRunScripts)
{
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    BOOL bChanged = FALSE;
    int i;
    for (i = 0; i < m_aInSubAreas.num; i++)
    {
        CGameObject* pObject;
        if (!pNewSubAreas->Contains(m_aInSubAreas[i]))
        {
            if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                    m_aInSubAreas[i], &pObject) == CGameObjectArray::SUCCESS)
            {
                if (pObject->AsSWSDoor() == NULL && bRunScripts)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_OBJECT_EXIT;
                    pEvent->SetObjectID(0, m_nId);
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, m_nId, m_aInSubAreas[i],
                        CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                }
                bChanged = TRUE;
            }
        }
    }
    for (i = 0; i < pNewSubAreas->num; i++)
    {
        OBJECT_ID oidSubArea = (*pNewSubAreas)[i];
        if (!m_aInSubAreas.Contains(oidSubArea))
        {
            BOOL bEntered = TRUE;
            CGameObject* pObject;
            if (pObjectArray->GetGameObject(oidSubArea, &pObject) ==
                    CGameObjectArray::SUCCESS && bRunScripts)
            {
                CScriptEvent* pEvent = new CScriptEvent;
                if ((bCheckTriggerType && pObject->AsSWSTrigger() != NULL &&
                     pObject->AsSWSTrigger()->m_nTriggerType != 0) ||
                    pObject->AsSWSDoor() != NULL)
                {
                    if (m_bInParty &&
                        g_pAppManager->GetClientExoApp()->GetSWParty()->GetIndex(
                            g_pAppManager->GetClientExoApp()->ServerToClientObjectId(GetId())) == 0)
                    {
                        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_CLICK;
                    }
                    else if (m_bInParty)
                    {
                        bEntered = FALSE;
                    }
                }
                else
                {
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_OBJECT_ENTER;
                }
                if (bEntered)
                {
                    pEvent->SetObjectID(0, m_nId);
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, m_nId, oidSubArea, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                }
                else
                {
                    delete pEvent;
                }
            }
            bChanged = bEntered;
        }
    }
    if (pIntersectingSubAreas != NULL)
    {
        for (i = 0; i < pIntersectingSubAreas->num; i++)
        {
            OBJECT_ID oidSubArea = (*pIntersectingSubAreas)[i];
            if (!m_aInSubAreas.Contains(oidSubArea))
            {
                if (pNewSubAreas->Contains(oidSubArea))
                    continue;
                CGameObject* pObject;
                if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                        oidSubArea, &pObject) != CGameObjectArray::SUCCESS ||
                    !bRunScripts)
                    continue;
                CScriptEvent* pEnterEvent = new CScriptEvent;
                if ((bCheckTriggerType && pObject->AsSWSTrigger() != NULL &&
                     pObject->AsSWSTrigger()->m_nTriggerType != 0) ||
                    pObject->AsSWSDoor() != NULL)
                    pEnterEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_CLICK;
                else
                    pEnterEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_OBJECT_ENTER;
                pEnterEvent->SetObjectID(0, m_nId);
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, m_nId, oidSubArea, CServerAIMaster::EVENT_SIGNAL_EVENT, pEnterEvent);
                CScriptEvent* pExitEvent = new CScriptEvent;
                pExitEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_OBJECT_EXIT;
                pExitEvent->SetObjectID(0, m_nId);
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, m_nId, oidSubArea, CServerAIMaster::EVENT_SIGNAL_EVENT, pExitEvent);
            }
            else
            {
                if (!pNewSubAreas->Contains(oidSubArea))
                    continue;
                CGameObject* pObject;
                if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                        oidSubArea, &pObject) != CGameObjectArray::SUCCESS ||
                    !bRunScripts)
                    continue;
                CScriptEvent* pExitEvent = new CScriptEvent;
                pExitEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_OBJECT_EXIT;
                pExitEvent->SetObjectID(0, m_nId);
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, m_nId, oidSubArea, CServerAIMaster::EVENT_SIGNAL_EVENT, pExitEvent);
                CScriptEvent* pEnterEvent = new CScriptEvent;
                if ((bCheckTriggerType && pObject->AsSWSTrigger() != NULL &&
                     pObject->AsSWSTrigger()->m_nTriggerType != 0) ||
                    pObject->AsSWSDoor() != NULL)
                    pEnterEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_CLICK;
                else
                    pEnterEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_OBJECT_ENTER;
                pEnterEvent->SetObjectID(0, m_nId);
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, m_nId, oidSubArea, CServerAIMaster::EVENT_SIGNAL_EVENT, pEnterEvent);
            }
        }
    }
    return bChanged;
}
// PC 0x0054BD50 GOG 0x0054BE70 Xbox 0x001D4DB0
BOOL CSWSCreature::WalkUpdateLocationDistance(float fDistance, Vector* pvPosition,
    Vector* pvDirection, CExoArrayList<OBJECT_ID>* pIntersectingSubAreas)
{
    CSWSArea* pArea = GetArea();
    if (pArea == NULL)
        return FALSE;
    int nPoints = m_pcPathfindInformation->m_nWayPointCount;
    int nCurrentPoint = m_pcPathfindInformation->m_nCurrentWayPoint;
    float fDistanceLeft = fDistance;
    Vector vPosition = m_vPosition;
    Vector vNext;
    Vector vDifference;
    Vector vStart;
    Vector vEnd;
    BOOL bAtEnd = FALSE;
    Vector vOldDirection = m_vOrientation;
    *pvDirection = vOldDirection;
    int nPoint = nCurrentPoint;
    if (nCurrentPoint == nPoints || nPoints == 0)
        bAtEnd = TRUE;
    if (m_pcPathfindInformation->m_oidMovingTo != OBJECT_INVALID)
    {
        OBJECT_ID oidTarget = m_pcPathfindInformation->m_oidMovingTo;
        Vector vTarget;
        float fUseRange = 0.0f;
        if (GetUseRange(oidTarget, vTarget, fUseRange, FALSE))
        {
            Vector vDelta = m_vPosition - vTarget;
            if (vDelta.m_fX * vDelta.m_fX + vDelta.m_fY * vDelta.m_fY + vDelta.m_fZ * vDelta.m_fZ <= fUseRange * fUseRange)
            {
                SetAnimation(GetPauseReadyAnimation());
                *pvPosition = m_vPosition;
                return TRUE;
            }
        }
    }
    if (m_pcPathfindInformation->m_bStopAtUseRange)
    {
        Vector vTarget;
        float fUseRange = 0.0f;
        if (m_pcPathfindInformation->m_oidMovingTo != OBJECT_INVALID &&
            GetUseRange(m_pcPathfindInformation->m_oidMovingTo,
                        vTarget, fUseRange, FALSE) &&
            m_pcPathfindInformation->m_fPointTolerance > fUseRange)
        {
            Vector vDelta = m_vPosition - vTarget;
            Vector vEye = m_vPosition;
            vEye.m_fZ += 1.5f;
            Vector vTargetEye = vTarget;
            vTargetEye.m_fZ += 1.5f;
            Vector vHit;
            OBJECT_ID oidHit;
            if (vDelta.m_fX * vDelta.m_fX + vDelta.m_fY * vDelta.m_fY + vDelta.m_fZ * vDelta.m_fZ <= m_pcPathfindInformation->m_fPointTolerance *
                                   m_pcPathfindInformation->m_fPointTolerance)
            {
                OBJECT_ID oidTarget = m_pcPathfindInformation->m_oidMovingTo;
                if (GetArea()->ClearLineOfSight(vEye, vTargetEye, &vHit, &oidHit, GetId(),
                        oidTarget, FALSE, FALSE) &&
                    GetArea()->NoNonWalkPolysDetailed(vEye, vTargetEye,
                        vEye.m_fZ - 0.01f, vEye.m_fZ + 0.01f,
                        m_pcPathfindInformation->GetStepScale(), OBJECT_INVALID,
                        oidHit, TRUE, NULL, FALSE, NULL, FALSE) == TRUE)
                {
                    SetAnimation(GetPauseReadyAnimation());
                    *pvPosition = m_vPosition;
                    return TRUE;
                }
            }
        }
    }

    OBJECT_ID oidBlockingCreature;
    BOOL bBlocked = FALSE;
    while (!bBlocked && nPoint < nPoints)
    {
        vNext = Vector(m_pcPathfindInformation->m_pWayPoints[nPoint],
                       m_pcPathfindInformation->m_pWayPoints[nPoint + 1], 0.0f);
        vDifference = vNext - vPosition;
        vDifference.m_fZ = 0.0f;
        float fSegmentSquared = vDifference * vDifference;
        float fDistanceSquared = fDistanceLeft * fDistanceLeft;
        float fStep;
        if (fDistanceSquared > fSegmentSquared && fSegmentSquared != 0.0f)
            fStep = sqrt(fSegmentSquared);
        else
            fStep = fDistanceLeft;
        vStart = vPosition;
        vStart.m_fZ = pArea->ComputeHeight(vStart, TRUE, NULL);
        vEnd = vPosition + fStep * normalize(vDifference);
        vEnd.m_fZ = pArea->ComputeHeight(vEnd, TRUE, NULL);
        Vector vHit;
        if (fSegmentSquared > 0.0f && fStep > 0.0f &&
            !WalkUpdateLocationTestDistance(vStart, vEnd, &vHit, &oidBlockingCreature))
        {
            bBlocked = TRUE;
        }
        else
        {
            if (fDistanceSquared <= fSegmentSquared)
            {
                if (fSegmentSquared != 0.0f)
                {
                    Vector vNewPosition = vPosition + fDistanceLeft * normalize(vDifference);
                    pArea->IntersectingLineSegment(vPosition, vNewPosition, pIntersectingSubAreas);
                    *pvDirection = normalize(vDifference);
                    vPosition = vNewPosition;
                    vPosition.m_fZ = GetArea()->ComputeHeight(vPosition, TRUE, NULL);
                }
                bAtEnd = FALSE;
                break;
            }
            pArea->IntersectingLineSegment(vPosition, vNext, pIntersectingSubAreas);
            fDistanceLeft -= magnitude(vDifference);
            vPosition = vNext;
            vPosition.m_fZ = GetArea()->ComputeHeight(vPosition, TRUE, NULL);
            nPoint += 2;
            m_pcPathfindInformation->m_nCurrentWayPoint = nPoint;
            if (nPoint == nPoints)
            {
                if (vDifference * vDifference != 0.0f)
                    *pvDirection = normalize(vDifference);
                bAtEnd = TRUE;
                break;
            }
        }
    }
    if (bBlocked)
    {
        int nBumpCount = m_pcPathfindInformation->m_nBumpCount + 1;
        m_pcPathfindInformation->m_nBumpCount = nBumpCount;
        if (nBumpCount > 5)
        {
            m_pcPathfindInformation->m_nWayPointCount = 0;
            delete[] m_pcPathfindInformation->m_pWayPoints;
            m_pcPathfindInformation->m_pWayPoints = NULL;
            SetAnimation(GetPauseReadyAnimation());
            m_pcPathfindInformation->HandlePathfindError(1,
                "aborted walking, Maximum number of bumps happened");
            *pvPosition = m_vPosition;
            return TRUE;
        }
        if (m_pcPathfindInformation->m_oidMovingTo != OBJECT_INVALID &&
            oidBlockingCreature == m_pcPathfindInformation->m_oidMovingTo)
        {
            m_pcPathfindInformation->m_nWayPointCount = 0;
            delete[] m_pcPathfindInformation->m_pWayPoints;
            m_pcPathfindInformation->m_pWayPoints = NULL;
            SetAnimation(GetPauseReadyAnimation());
            *pvPosition = m_vPosition;
            return TRUE;
        }
        CSWSCreature* pBlockingCreature = g_pAppManager->GetServerExoApp()
            ->GetCreatureByGameObjectID(oidBlockingCreature);
        if (pBlockingCreature != NULL &&
            (oidBlockingCreature != m_pcPathfindInformation->m_oidBlockingCreature ||
             (m_pcPathfindInformation->m_vBlockingCreaturePosition - pBlockingCreature->m_vPosition) *
             (m_pcPathfindInformation->m_vBlockingCreaturePosition - pBlockingCreature->m_vPosition) >
                0.00001f))
        {
            *pvPosition = m_vPosition;
            CAvoidCreature avoidCreature;
            avoidCreature.m_bAvoidLeft = m_pcPathfindInformation->m_nAvoidSide;
            int nResult = avoidCreature.PlotPathAroundCreature(this, pBlockingCreature);
            if (nResult == CAvoidCreature::AVOIDCREATURE_FAILED)
            {
                m_pcPathfindInformation->SetBlockingCreature(OBJECT_INVALID);
                SetAnimation(GetPauseReadyAnimation());
                m_pcPathfindInformation->HandlePathfindError(1,
                    "aborted walking, we are totaly blocked. can't get around this creature at all.");
                *pvPosition = m_vPosition;
                if (GetId() == g_pAppManager->GetServerExoApp()->GetPlayerCreatureId())
                    g_pAppManager->GetClientExoApp()->GetInGameGui()->SetCombatMessage(GUI_STRREF_PATH_TO_TARGET_BLOCKED);
                return TRUE;
            }
            if (m_pcPathfindInformation->m_nAvoidSide != avoidCreature.m_bAvoidLeft)
                m_pcPathfindInformation->m_nAvoidSide = avoidCreature.m_bAvoidLeft;
            if (m_vOrientation * pBlockingCreature->m_vOrientation < 0.0f)
                pBlockingCreature->GetPathfindInformation()->m_nAvoidSide =
                    m_pcPathfindInformation->m_nAvoidSide;
            else
                pBlockingCreature->GetPathfindInformation()->m_nAvoidSide =
                    m_pcPathfindInformation->m_nAvoidSide == 0;
            if (nResult == CAvoidCreature::AVOIDCREATURE_ENDINHEX)
            {
                SetAnimation(GetPauseReadyAnimation());
                return TRUE;
            }
            return FALSE;
        }
        SetAnimation(GetPauseReadyAnimation());
        m_pcPathfindInformation->HandlePathfindError(1,
            "aborted walking, Bumped into this creature at this position already.");
        *pvPosition = m_vPosition;
        return TRUE;
    }
    if (nPoints == 4)
    {
        vNext = Vector(m_pcPathfindInformation->m_pWayPoints[2],
                       m_pcPathfindInformation->m_pWayPoints[3], 0.0f);
        vDifference = vNext - m_vPosition;
        vDifference.m_fZ = 0.0f;
        if (AnimationWalking(GetAnimation()) && vDifference.m_fZ * vDifference.m_fZ + vDifference.m_fY * vDifference.m_fY + vDifference.m_fX * vDifference.m_fX <= 4.0f &&
            vOldDirection.m_fX * pvDirection->m_fX +
            vOldDirection.m_fY * pvDirection->m_fY < -0.707f)
        {
            *pvDirection = Vector(-pvDirection->m_fX, -pvDirection->m_fY, 0.0f);
            if (m_nAnimation != CREATURE_ANIMATION_WALK_BACKWARD)
                SetAnimation(CREATURE_ANIMATION_WALK_BACKWARD);
        }
    }
    if (GetArea() != NULL)
        vPosition.m_fZ = GetArea()->ComputeHeight(vPosition, TRUE, NULL);
    *pvPosition = vPosition;
    return bAtEnd;
}
// PC 0x0054C9B0 GOG 0x0054CAD0 Xbox 0x001D5B10
unsigned long CSWSCreature::AIActionPickUpItem(CSWSObjectActionNode* pAction)
{
    Vector vDestination;
    Vector vSafePosition;
    ActivityManager(ACTIVITY_ACTION_OBJECT_INTERACTION);

    OBJECT_ID oidItem = (OBJECT_ID)pAction->m_pParameter[0];
    OBJECT_ID oidRepository = (OBJECT_ID)pAction->m_pParameter[1];
    unsigned char bDisplayFeedback = (unsigned char)pAction->m_pParameter[3];
    CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
    CServerExoAppInternal* pAppInternal = g_pAppManager->GetServerExoApp()->m_pcExoAppInternal;
    CSWSPlayer* pPlayer = pAppInternal->GetClientObjectByObjectId(m_nId);
    CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);

    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE || pItem == NULL)
    {
        if (pMessage != NULL && pPlayer != NULL)
            pMessage->SendServerToPlayerInventory_PickupCancel(pPlayer->m_nPlayerId, oidItem);
        m_bPickUpItemAnimationPlayed = FALSE;
    }
    else if (pItem->m_oidPossessor == OBJECT_INVALID)
    {
        Vector vDelta = m_vPosition - pItem->m_vPosition;
        if (vDelta * vDelta > 1.21f)
        {
            BOOL bRun;
            if (vDelta * vDelta >= 4.0f)
                bRun = TRUE;
            AddActionToFront(ACTION_PICK_UP_ITEM, pAction->m_nGroupActionId,
                ACTION_PARAM_OBJECT, &oidItem, ACTION_PARAM_OBJECT, &oidRepository,
                ACTION_PARAM_INTEGER, &bDisplayFeedback, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pAction->m_nGroupActionId,
                ACTION_PARAM_OBJECT, &oidItem, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL);
            vDelta = normalize(m_vPosition - pItem->m_vPosition);
            vDestination = pItem->m_vPosition + vDelta * 1.0f;
            if (GetArea()->ComputeSafeLocation(vDestination, 0.5f,
                    GetPathfindInformation(), TRUE, &vSafePosition) == TRUE)
                vDestination = vSafePosition;
            else
                vDestination = pItem->m_vPosition;
            AddMoveToPointActionToFront(pAction->m_nGroupActionId, vDestination,
                m_oidArea, OBJECT_INVALID, bRun, 0.0f, 0.0f,
                FALSE, 0, 0, FALSE, FALSE, FALSE, Vector(0.0f, 0.0f, 0.0f), 0, 0, FALSE);
            return ACTION_COMPLETE;
        }
        else if (!m_bPickUpItemAnimationPlayed)
        {
            m_bPickUpItemAnimationPlayed = TRUE;
            BOOL bLoop = TRUE;
            float fSpeed = 1.0f;
            float fDuration = 1.5f;
            int nAnimation = vDestination.m_fZ > 1.0f ?
                CREATURE_ANIMATION_LOOPING_GET_MID : CREATURE_ANIMATION_LOOPING_GET_LOW;
            AddActionToFront(ACTION_PICK_UP_ITEM, pAction->m_nGroupActionId,
                ACTION_PARAM_OBJECT, &oidItem, ACTION_PARAM_OBJECT, &oidRepository,
                ACTION_PARAM_INTEGER, &bDisplayFeedback, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            AddActionToFront(ACTION_PLAY_ANIMATION, pAction->m_nGroupActionId,
                ACTION_PARAM_INTEGER, &nAnimation, ACTION_PARAM_FLOAT, &fSpeed,
                ACTION_PARAM_FLOAT, &fDuration, ACTION_PARAM_INTEGER, &bLoop,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL);
            AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pAction->m_nGroupActionId,
                ACTION_PARAM_OBJECT, &oidItem, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL);
            return ACTION_COMPLETE;
        }
        else if (AcquireItem(&pItem, OBJECT_INVALID,
                     oidRepository, bDisplayFeedback) == TRUE)
        {
            if (pPlayer != NULL && pMessage != NULL)
                pMessage->SendServerToPlayerInventory_Pickup(pPlayer->m_nPlayerId, oidItem);
            m_bPickUpItemAnimationPlayed = FALSE;
            return ACTION_COMPLETE;
        }
        else
        {
            if (pPlayer != NULL && pMessage != NULL)
                pMessage->SendServerToPlayerInventory_PickupCancel(pPlayer->m_nPlayerId, oidItem);
            m_bPickUpItemAnimationPlayed = FALSE;
            return ACTION_FAILED;
        }
    }
    return ACTION_FAILED;
}
// PC 0x0054CE90 GOG 0x0054CFB0 Xbox 0x001D6070
void CSWSCreature::ClearVisibleList()
{
    CSWVisibilityNode* pNode;

    for (int i = m_lstVisibilityList.num - 1; i >= 0; i--)
    {
        if (m_lstVisibilityList[i]->m_oidObject != m_nId)
        {
            pNode = m_lstVisibilityList[i];
            m_lstVisibilityList.DelIndex(i);
            if (pNode != NULL)
            {
                delete pNode;
            }
        }
    }
}
// PC 0x00551610 GOG 0x00551730 Xbox 0x001DA5A0
BOOL CSWSCreature::UpdateSubareasOnMoveTo(
    const Vector& vFrom, const Vector& vTo, BOOL bUseIntersectList,
    CExoArrayList<OBJECT_ID>* pIntersectList, BOOL bCheckTriggerType)
{
    CExoArrayList<OBJECT_ID> lstNewSubAreas;
    g_pAppManager->GetServerExoApp()->GetObjectArray();
    CSWSArea* pArea = GetArea();
    if (pArea == NULL)
        return FALSE;

    BOOL bChanged = FALSE;
    BOOL bWasInSubAreas = m_aInSubAreas.num > 0;
    BOOL bInSubAreas = pArea->InSubAreas(vTo, &lstNewSubAreas);
    if (!bUseIntersectList)
    {
        CExoArrayList<OBJECT_ID> lstIntersectingSubAreas;
        pArea->IntersectingLineSegment(vFrom, vTo, &lstIntersectingSubAreas);
        if ((bWasInSubAreas || bInSubAreas) &&
            HandleSubAreaStateChanges(&lstNewSubAreas, &lstIntersectingSubAreas,
                                      bCheckTriggerType, TRUE) == TRUE)
        {
            m_aInSubAreas = lstNewSubAreas;
            bChanged = TRUE;
        }
    }
    else
    {
        if ((bWasInSubAreas || bInSubAreas) &&
            HandleSubAreaStateChanges(&lstNewSubAreas, pIntersectList,
                                      bCheckTriggerType, TRUE) == TRUE)
        {
            m_aInSubAreas = lstNewSubAreas;
            bChanged = TRUE;
        }
    }
    return bChanged;
}
// PC 0x005517A0 GOG 0x005518C0 Xbox 0x001DA6F0
BOOL CSWSCreature::UpdateSubareasOnJumpPosition(const Vector& vPosition,
                                                OBJECT_ID oidArea,
                                                BOOL bRunScripts)
{
    CExoArrayList<OBJECT_ID> lstNewSubAreas;
#ifndef _XBOX
    CGameObject* pObject;
#endif
    CSWSArea* pArea;
    BOOL bReturn;
    BOOL bWasInSubAreas;
    BOOL bInSubAreas;

    CGameObjectArray* pObjectArray = g_pAppManager->GetServerExoApp()->GetObjectArray();
    if (g_bRunSubAreaScripts)
    {
        bRunScripts = TRUE;
    }

    if (oidArea != CGameObjectArray::INVALIDOBJID)
    {
#ifdef _XBOX
        CGameObject* pObject;
#endif
        pObjectArray->GetGameObject(oidArea, &pObject);
        pArea = pObject->AsSWSArea();
    }
    else
    {
        pArea = NULL;
    }

    bReturn = FALSE;
    bWasInSubAreas = m_aInSubAreas.num > 0;
    if (pArea != NULL)
    {
        bInSubAreas = pArea->InSubAreas(vPosition, &lstNewSubAreas);
    }
    else
    {
        bInSubAreas = FALSE;
    }

    for (int i = 0; i < m_aLinkedAreaOfEffectObjects.num; i++)
    {
        CSWSAreaOfEffectObject* pAreaOfEffect = g_pAppManager->GetServerExoApp()
            ->GetAreaOfEffectByGameObjectID(m_aLinkedAreaOfEffectObjects[i]);
        if (pAreaOfEffect != NULL)
        {
            pAreaOfEffect->JumpToPoint(pArea, vPosition);
            lstNewSubAreas.AddUnique(m_aLinkedAreaOfEffectObjects[i]);
        }
    }

    if (bWasInSubAreas || bInSubAreas)
    {
        if (HandleSubAreaStateChanges(&lstNewSubAreas, NULL, FALSE, bRunScripts) == TRUE)
        {
            m_aInSubAreas = lstNewSubAreas;
            bReturn = TRUE;
        }
    }
    return bReturn;
}
// PC 0x00551970 GOG 0x00551A90 Xbox 0x001DA890
int CSWSCreature::WalkUpdateLocation()
{
    if (m_nAIUpdateDifference == 0)
        return CSWSObject::ACTION_IN_PROGRESS;

    float fRate;
    float fAnimationDistance;
    if (GetAnimation() == CREATURE_ANIMATION_WALK ||
        GetAnimation() == CREATURE_ANIMATION_WALK_BACKWARD)
    {
        fRate = GetWalkRate();
        C2DA* pAppearance = g_pRules->Get2DArrays()->m_pAppearance;
        pAppearance->GetFLOATEntry(
            m_cAppearanceInfo.m_nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_WALKDIST,
            &fAnimationDistance);
    }
    else if (GetAnimation() == CREATURE_ANIMATION_RUN)
    {
        fRate = GetRunRate();
        C2DA* pAppearance = g_pRules->Get2DArrays()->m_pAppearance;
        pAppearance->GetFLOATEntry(
            m_cAppearanceInfo.m_nAppearance, CTwoDimArrays::COL2DA_APPEARANCETABLE_RUNDIST,
            &fAnimationDistance);
    }
    fAnimationDistance *= 1000.0f;

    float fSpeedFactor = 1.0f;
    float fWalkDistance = ComputeTotalWalkDistance();
    float fDistanceScale = fRate * 1000.0f / 2000000.0f;
    if (fWalkDistance <= fDistanceScale)
    {
        float fFactor = fWalkDistance / fDistanceScale;
        float fNewSpeedFactor;
        if (fFactor >= 0.01f)
            fNewSpeedFactor = sqrt(fFactor);
        else
            fNewSpeedFactor = 0.1f;
        fSpeedFactor = fNewSpeedFactor - m_nAIUpdateDifference * 0.001f;
    }
    if (m_fMovementRate <= 1.0f)
    {
        float fMaximumSpeedFactor = m_nAIUpdateDifference * 0.001f + m_fMovementRate;
        if (fSpeedFactor >= fMaximumSpeedFactor)
            fSpeedFactor = fMaximumSpeedFactor;
    }
    if (fSpeedFactor <= 0.1f)
        fSpeedFactor = 0.1f;

    fRate = (fSpeedFactor + m_fMovementRate) * m_nAIUpdateDifference * fRate *
            0.5f;
    fRate *= 0.000001f;
    m_fMovementRate = fSpeedFactor;
    if (NPCTurbo)
        fRate *= 15.0;

    Vector vPosition;
    Vector vDirection;
    CExoArrayList<OBJECT_ID> lstIntersectingSubAreas;
    int nWayPoint = m_pcPathfindInformation->m_nCurrentWayPoint;
    BOOL bAtEnd = WalkUpdateLocationDistance(fRate, &vPosition, &vDirection,
                                           &lstIntersectingSubAreas);
    float fHeight = vPosition.m_fZ - m_vPosition.m_fZ;
    if (fHeight <= -0.001f || fHeight >= 0.001f)
    {
        Vector vSlope(fRate, 0.0f, fHeight);
        Vector vSlopeDisplacement = fRate * normalize(vSlope);
        CPathfindInformation* pPathfindInformation = m_pcPathfindInformation;
        float fSlopeDistance = vSlopeDisplacement.m_fX;
        pPathfindInformation->m_nCurrentWayPoint = nWayPoint;
        bAtEnd = WalkUpdateLocationDistance(fSlopeDistance, &vPosition,
                                            &vDirection, &lstIntersectingSubAreas);
    }
    AutoCloseGUIPanels();
    UpdateSubareasOnMoveTo(m_vPosition, vPosition, TRUE,
                          &lstIntersectingSubAreas);
    SetPosition(vPosition, TRUE, TRUE, FALSE);
    vDirection.m_fZ = 0.0f;
    vDirection.Normalize();
    SetOrientation(vDirection);

    if (GetInParty() &&
        g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0) != NULL)
    {
        CSWCCreature* pCharacter =
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
        if (GetId() == g_pAppManager->GetServerExoApp()->ClientToServerObjectId(pCharacter->GetId()))
        {
            CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
            pParty->m_cFollowPaths.ProcessPoint(vPosition, Yaw(vDirection), 0.5f);
        }
    }

    OBJECT_ID oidTarget = m_pcPathfindInformation->m_oidMovingTo;
    CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pTarget != NULL)
    {
        if (pTarget->m_nObjectType == SW_OBJECT_TYPE_TRIGGER)
        {
            if (!pTarget->AsSWSTrigger()->GetTrapFlag() &&
                GetIsInUseRange(oidTarget, 0.0f, FALSE))
            {
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_CLICKED;
                pEvent->SetObjectID(0, m_nId);
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, m_nId, oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE);
                return CSWSObject::ACTION_COMPLETE;
            }
        }
        else if (pTarget->m_nObjectType == SW_OBJECT_TYPE_DOOR)
        {
            CSWSDoor* pDoor = pTarget->AsSWSDoor();
            if (pDoor->GetIsLinked() && GetIsInUseRange(oidTarget, 0.0f, FALSE))
            {
                if (pDoor->m_nOpenState == CSWSDoor::OPEN_STATE_CLOSED)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PATH_BLOCKED;
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, oidTarget, m_nId, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                    return CSWSObject::ACTION_IN_PROGRESS;
                }
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_CLICKED;
                pEvent->SetObjectID(0, m_nId);
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, m_nId, oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE);
                return CSWSObject::ACTION_COMPLETE;
            }
        }
    }
    if (bAtEnd == TRUE)
    {
        m_pcPathfindInformation->ResetAtEndOfPath();
        SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE);
        return CSWSObject::ACTION_COMPLETE;
    }
    return CSWSObject::ACTION_IN_PROGRESS;
}
// PC 0x00551F30 GOG 0x00552050 Xbox 0x001DAE60
int CSWSCreature::WalkUpdateLocation_QuickWalk_ForcePushed()
{
    int nResult = ACTION_IN_PROGRESS;
    float fLength, fRate;
    if (m_nAnimationState == ANIMATION_STATE_FORCE_PUSH)
    {
        fLength = 5.0f;
        fRate = 25.0f;
    }
    else
    {
        float* pfPath = GetPathfindInformation()->m_pWayPoints;
        Vector vStart(pfPath[0], pfPath[1], 0.0f);
        Vector vEnd(pfPath[2], pfPath[3], 0.0f);
        Vector vDifference = vEnd - vStart;
        fLength = sqrtf(vDifference * vDifference);
        fRate = fLength / 0.33f;
    }
    float fDistance = fRate * m_nWalkElapsedTime / 1000.0f;
    if (fDistance != 0.0f)
    {
        Vector vPosition, vDirection;
        CExoArrayList<OBJECT_ID> lstIntersectingSubAreas;
        BOOL bAtEnd = WalkUpdateLocationDistance(fDistance, &vPosition, &vDirection,
                                                &lstIntersectingSubAreas);
        if (!bAtEnd)
        {
            UpdateSubareasOnMoveTo(m_vPosition, vPosition, TRUE, &lstIntersectingSubAreas);
            float fOldDistance = m_fForcedMovementDistance;
            float fFraction = fOldDistance / fLength;

            float fPeakHeight = 0.0f;
            float fHeight = fPeakHeight * fFraction * fFraction * -4.0f;
            fHeight += fPeakHeight * fFraction * 4.0f;
            if (GetId() == g_pAppManager->GetServerExoApp()->GetPlayerCreatureId())
            {
                float fStepScale = GetPathfindInformation()->m_fPersonalSpace;
                CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
                pParty->m_cFollowPaths.ProcessPoint(vPosition, Yaw(m_vOrientation), fStepScale);
            }
            SetPosition(vPosition, TRUE, TRUE, FALSE);
            m_fForcedMovementHeight = fHeight;
            m_fForcedMovementDistance = fOldDistance + fDistance;
        }
        else
        {
            if (GetId() == g_pAppManager->GetServerExoApp()->GetPlayerCreatureId())
            {
                float fStepScale = GetPathfindInformation()->m_fPersonalSpace;
                CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
                pParty->m_cFollowPaths.ProcessPoint(vPosition, Yaw(m_vOrientation), fStepScale);
            }
            SetPosition(vPosition, TRUE, TRUE, FALSE);
            m_fForcedMovementDistance = 0.0f;
            nResult = ACTION_COMPLETE;
        }
    }
    return nResult;
}
// PC 0x005521C0 GOG 0x005522E0 Xbox 0x001DB060
int CSWSCreature::WalkUpdateLocation_QuickWalk_FollowLeader()
{
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    OBJECT_ID oidClient = pClient->ServerToClientObjectId(GetId());
    int nMember = g_pAppManager->m_pClientExoApp->GetSWParty()->GetIndex(oidClient);
    if (nMember == -1)
        return ACTION_IN_PROGRESS;
    if (nMember == 0)
        return ACTION_COMPLETE;
    CSWParty* pParty = g_pAppManager->m_pClientExoApp->GetSWParty();
    EXOXBOXASSERT(nMember >= 0 && nMember < 3);
    CSWPartyMemberData* pMember = &pParty->m_aPartyMemberData[nMember];
    CSWPartyFollowDataArray* pFollowPaths = &pParty->m_cFollowPaths;
    if (pMember->m_bUpdateLastPosition)
    {
        pMember->m_vLastPosition = m_vPosition;
        pMember->m_bUpdateLastPosition = FALSE;
    }
    if (RenderPartyFollow)
    {
        EXOLOG("Party follow: leader at %f %f\n", g_pAppManager->m_pClientExoApp->GetSWParty()->m_vLeaderFollowPosition.m_fX,
            g_pAppManager->m_pClientExoApp->GetSWParty()->m_vLeaderFollowPosition.m_fY);
        CreaturePartyIndex = nMember;
        EXOLOG("Party follow: %s\n", m_sTag.CStr());
        EXOLOG("Party follow: formation distance %f\n", magnitude(pMember->m_vFormationPosition - pMember->m_vFollowPosition));
        AurDrawLine(pMember->m_vFollowPosition - m_vPosition, pMember->m_vFormationPosition - m_vPosition, nMember);
#ifndef _XBOX
        AurDrawLine(pMember->m_vFormationPosition - m_vPosition, pMember->m_vLastPosition - m_vPosition, nMember);
        AurDrawLine(pMember->m_vLastPosition - m_vPosition, pMember->m_vFollowPosition - m_vPosition, nMember);
#endif
    }
    if (m_nWalkElapsedTime == 0.0f)
        return ACTION_IN_PROGRESS;
    Vector vDifference = pMember->m_vFormationPosition - pMember->m_vFollowPosition;
    float fDistanceSquared = vDifference * vDifference;
#ifdef _XBOX
    Vector vFromLast;
    vFromLast = pMember->m_vFormationPosition - pMember->m_vLastPosition;
#else
    Vector vFromLast = pMember->m_vFormationPosition - pMember->m_vLastPosition;
#endif
    float fRate;
#ifdef _XBOX
    float fSpeed;
#endif
    if (!(fDistanceSquared >= 16.0) && !(vFromLast * vFromLast >= 100.0f))
    {
        if (pClient->GetSWParty()->GetCharacter(0)->GetSWAnimationSpeed() > 0.1f)
        {
            fRate = pClient->GetSWParty()->GetCharacter(0)->GetSWAnimationSpeed() * 1000.0f;
        }
        else
        {
            Vector vBack = pMember->m_vFollowPosition - pMember->m_vFormationPosition;
            if (vBack * vBack >= 0.001f)
            {
#ifdef _XBOX
                fSpeed = pMember->m_fSpeed;
#else
                float fSpeed = pMember->m_fSpeed;
#endif
                if (fSpeed > GetWalkRate() * 0.9f)
                    fRate = pMember->m_fSpeed;
                else
                    fRate = GetWalkRate() * 0.9f;
                if (FollowLeaderFullLogging)
                    EXOLOG("Party follow: creature %p, leader %p\n", GetClientCreature(), pClient->GetSWParty()->GetCharacter(0));
            }
            else
            {
                if (fDistanceSquared <= 4.0f)
                    fRate = GetRunRate() * DriveWalkThreshold;
                else
                    fRate = GetRunRate();
                if (FollowLeaderFullLogging)
                    EXOLOG("Party follow: creature %p, leader %p\n", GetClientCreature(), pClient->GetSWParty()->GetCharacter(0));
            }
        }
    }
    else if (pClient->GetSWParty()->GetCharacter(0)->GetSWAnimationSpeed() > 0.1f)
    {
        fRate = max(GetRunRate(), pClient->GetSWParty()->GetCharacter(0)->GetSWAnimationSpeed() * 1000.0f);
    }
    else
        fRate = GetRunRate();
    if (FollowLeaderFullLogging)
        EXOLOG("Party follow: %x creature %p, leader %p\n", GetId(), GetClientCreature(), pClient->GetSWParty()->GetCharacter(0));
    float fMaximumSpeed = fRate;
    if (fDistanceSquared <= 1.0f)
        fRate *= 0.9f;
    else if (fDistanceSquared <= 225.0f)
        fRate *= 1.2f;
    else
        fRate *= 1.5f;
    float fDistance = (m_nWalkElapsedTime * fRate) * 0.000001f;
    Vector vOldPosition = m_vPosition;
    int nOtherMember = 0;
    if (nMember == 1)
        nOtherMember = 2;
    else if (nMember == 2)
        nOtherMember = 1;
#ifdef _XBOX
    CSWParty* pOtherParty = g_pAppManager->m_pClientExoApp->GetSWParty();
    EXOXBOXASSERT(nOtherMember >= 0 && nOtherMember < 3);
    g_pAppManager->m_pServerExoApp->ClientToServerObjectId(
        pOtherParty->m_aPartyMemberData[nOtherMember].m_oidCreature);
#else
    g_pAppManager->m_pServerExoApp->ClientToServerObjectId(
        g_pAppManager->GetClientExoApp()->GetSWParty()->m_aPartyMemberData[nOtherMember].m_oidCreature);
#endif
    m_pcPathfindInformation->m_oidIgnoreCreature = OBJECT_INVALID;
    GetArea()->m_pSearchInfo = GetPathfindInformation();
    pMember->m_fOffsetScale = 1.0f;
    int nResult = ACTION_IN_PROGRESS;
    while (nResult == ACTION_IN_PROGRESS && fDistance >= 0.0f)
    {
        pMember->m_nStepCount++;
        switch (pMember->m_nCharacterIndex)
        {
        case CSWPartyMemberData::FOLLOW_UNINITIALIZED:
            pMember->m_vLastPosition = m_vPosition;
            pMember->m_nCharacterIndex = CSWPartyMemberData::FOLLOW_WAITING_FOR_PATH;
            break;
        case CSWPartyMemberData::FOLLOW_FIND_PATH:
            nResult = WalkUpdateLocation_QuickWalk_FollowLeader_FindPath(pMember, pFollowPaths, fDistance, nMember);
            break;
        case CSWPartyMemberData::FOLLOW_OFFSET:
            nResult = WalkUpdateLocation_QuickWalk_FollowLeader_Offset(pMember, pFollowPaths, fDistance, nMember);
            break;
        case CSWPartyMemberData::MOVING_TO_PATH:
            nResult = WalkUpdateLocation_QuickWalk_FollowLeader_Moving_To_Path(pMember, pFollowPaths, fDistance, nMember);
            break;
        case CSWPartyMemberData::FOLLOW_PATH:
            nResult = WalkUpdateLocation_QuickWalk_FollowLeader_Following_Path(pMember, pFollowPaths, fDistance, nMember);
            break;
        case CSWPartyMemberData::MOVING_TO_OFFSET:
            nResult = WalkUpdateLocation_QuickWalk_FollowLeader_Moving_To_Offset(pMember, pFollowPaths, fDistance, nMember);
            break;
        case CSWPartyMemberData::FOLLOW_WAITING_FOR_PATH:
            nResult = WalkUpdateLocation_QuickWalk_FollowLeader_WaitingForPath(pMember, pFollowPaths, fDistance, nMember);
            break;
        case CSWPartyMemberData::FOLLOW_OFFSET_WAIT_DEST:
            nResult = WalkUpdateLocation_QuickWalk_FollowLeader_OffsetWaitDest(pMember, pFollowPaths, fDistance, nMember);
            pMember->m_nStepCount = 0;
            break;
        case CSWPartyMemberData::FOLLOW_PATH_WAIT_DEST:
            nResult = WalkUpdateLocation_QuickWalk_FollowLeader_PathWaitDest(pMember, pFollowPaths, fDistance, nMember);
            pMember->m_nStepCount = 0;
            break;
        case CSWPartyMemberData::FOLLOW_TO_OFFSET_WAIT_DEST:
            nResult = WalkUpdateLocation_QuickWalk_FollowLeader_ToOffsetWaitDest(pMember, pFollowPaths, fDistance, nMember);
            pMember->m_nStepCount = 0;
            break;
        case CSWPartyMemberData::FOLLOW_TO_PATH_WAIT_DEST:
            nResult = WalkUpdateLocation_QuickWalk_FollowLeader_ToPathWaitDest(pMember, pFollowPaths, fDistance, nMember);
            pMember->m_nStepCount = 0;
            break;
        case CSWPartyMemberData::FOLLOW_TELEPORT_FORWARD:
            nResult = WalkUpdateLocation_QuickWalk_FollowLeader_TeleportForward(pMember, pFollowPaths, fDistance, nMember);
            pMember->m_nStepCount = 0;
            break;
        }
        if (pMember->m_nStepCount > 50)
        {
            pMember->m_nCharacterIndex = CSWPartyMemberData::FOLLOW_UNINITIALIZED;
            pMember->m_nStepCount = 0;
        }
    }
    Vector vCorrection = pMember->m_vLastPosition - m_vPosition;
    if (vCorrection * vCorrection >= 0.001f)
    {
        float fRadius = m_pcPathfindInformation->m_fPersonalSpace;
        float fHalfStep = m_pcPathfindInformation->m_fHeight;
        if (GetArea()->TestDirectLine(pMember->m_vLastPosition, m_vPosition,
                                      fRadius, fHalfStep, 0, NULL) == CSWSArea::DIRECT_LINE_CLEAR)
        {
            vCorrection.m_fZ = 0.0f;
            vCorrection.m_fX *= fSpringFactor;
            vCorrection.m_fY *= fSpringFactor;
            Vector vPosition = m_vPosition + vCorrection;
            vPosition.m_fZ = GetArea()->ComputeHeight(vPosition, TRUE, NULL);
            SetPosition(vPosition, TRUE, TRUE, FALSE);
        }
        else if (GetArea()->TestSafeLocationPoint(pMember->m_vLastPosition, GetPathfindInformation()) == TRUE)
            SetPosition(pMember->m_vLastPosition, TRUE, TRUE, FALSE);
        else
            pMember->m_nStepCount++;
    }
    else
    {
        float fRadius = m_pcPathfindInformation->m_fPersonalSpace;
        float fHalfStep = m_pcPathfindInformation->m_fHeight;
        if (GetArea()->TestDirectLine(pMember->m_vLastPosition, m_vPosition,
                                      fRadius, fHalfStep, 0, NULL) == CSWSArea::DIRECT_LINE_CLEAR)
            SetPosition(pMember->m_vLastPosition, TRUE, TRUE, FALSE);
    }
    g_pAppManager->GetServerExoApp()->UpdateSubareasOnMoveTo(GetId(), vOldPosition, m_vPosition);
    Vector vNewPosition = m_vPosition;
#ifdef _XBOX
    Vector vLastPosition = vOldPosition;
    Vector vMovement(vNewPosition.m_fX - vLastPosition.m_fX,
                     vNewPosition.m_fY - vLastPosition.m_fY, 0.0f);
#else
    Vector vMovement(vNewPosition.m_fX - vOldPosition.m_fX,
                     vNewPosition.m_fY - vOldPosition.m_fY, 0.0f);
#endif
    float fMovement = magnitude(vMovement);
    Vector vLeaderDirection = normalize(pParty->GetCharacter(0)->m_vPosition - m_vPosition);
    if (vMovement.m_fX == 0.0f && vMovement.m_fY == 0.0f)
    {
        float fDot = vLeaderDirection * m_vOrientation;
        float fHeadLimit = cos(GetClientCreature()->GetHeadTurnHorizontal() * DEG_TO_RAD);
        if ((fDot < fHeadLimit && fDot >= 0.0f) || (-fHeadLimit < fDot && fDot <= 0.0f))
            pMember->m_vFacing = vLeaderDirection;
        GetClientCreature()->LookAt(pParty->GetCharacter(0)->GetId(), 8.0f);
    }
    else
    {
        GetClientCreature()->LookAt(OBJECT_INVALID, 8.0f);
        SetOrientation(normalize(vMovement));
        pMember->m_nStepCount = 0;
        pMember->m_vFacing = m_vOrientation;
    }
#ifdef _XBOX
    float fNewSpeed = fMovement * 1000000.0f / m_nWalkElapsedTime;
    double dSpeed = fNewSpeed;
    float fRounded = (float)dSpeed;
    fSpeed = pMember->m_fSpeed;
    if (fRounded <= 0.0001)
        fSpeed = fRounded;
    else
        fSpeed = (fSpeed + (float)dSpeed) * 0.5f;
#else
    float fNewSpeed = fMovement * 1000000.0f / m_nWalkElapsedTime;
    float fOldSpeed;
    memcpy(&fOldSpeed, &pMember->m_fSpeed, sizeof(float));
    double dSpeed = fNewSpeed;
    if (!(dSpeed <= 0.0001))
        dSpeed = (fOldSpeed + fNewSpeed) * 0.5f;
    float fSpeed = (float)dSpeed;
#endif
    if (fSpeed < 10.0f)
        fSpeed = 0.0f;
    fSpeed = min(fMaximumSpeed, fSpeed);
    pMember->m_fSpeed = fSpeed;
    return nResult;
}
// PC 0x005508D0 GOG 0x005509F0 Xbox 0x001D97E0
int CSWSCreature::WalkUpdateLocation_QuickWalk_FollowLeader_FindPath(
    CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
    float& fDistance, int nMemberIndex)
{
    g_pAppManager->GetClientExoApp()->GetSWParty()->RecaulateFollowPoint();
    Vector vPathPosition = pMember->m_vFormationPosition;
    int nPathIndex = pMember->m_nFormationPathIndex;
    float fFacing = pPaths->GetPathData(nPathIndex)->m_fFacing;
    Vector vOffsetPosition = vPathPosition +
        Quaternion(Vector(0.0f, 0.0f, 1.0f), DegToRad(fFacing)) *
            pMember->m_vFormationOffset;
    vOffsetPosition.m_fZ = GetArea()->ComputeHeight(vOffsetPosition, TRUE, NULL);
    AurDrawLine(vPathPosition + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT),
        vOffsetPosition + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), 0);
    pMember->m_vFollowPosition = vPathPosition;
    pMember->m_nFollowPathIndex = nPathIndex;
    m_pcPathfindInformation->SetBlockingCreature(OBJECT_INVALID);

    OBJECT_ID oidTarget = OBJECT_INVALID;
    BOOL bMoveRun = TRUE;
    float fRange = NWSCREATURE_FOLLOW_DESTINATION_RANGE;
    OBJECT_ID oidArea = GetArea()->GetId();
    BOOL bCommandable = m_bCommandable;
    m_bCommandable = TRUE;
    CSWSObjectActionNode* pAction = GetAction(ACTION_FOLLOW_LEADER);
    unsigned long nGroupId = ACTION_GROUP_NEW;
    if (pAction != NULL)
        nGroupId = pAction->m_nGroupActionId;

    if (GetArea()->TestSafeLocationPoint(vOffsetPosition, m_pcPathfindInformation))
    {
        AddActionToFront(ACTION_CHECK_MOVE_TO_FOLLOW_RADIUS, nGroupId,
            ACTION_PARAM_FLOAT, &vOffsetPosition.m_fX,
            ACTION_PARAM_FLOAT, &vOffsetPosition.m_fY,
            ACTION_PARAM_FLOAT, &vOffsetPosition.m_fZ,
            ACTION_PARAM_OBJECT, &oidArea, ACTION_PARAM_OBJECT, &oidTarget,
            ACTION_PARAM_INTEGER, &bMoveRun, ACTION_PARAM_FLOAT, &fRange,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddMoveToPointActionToFront(ACTION_GROUP_LAST, vOffsetPosition,
            m_oidArea, OBJECT_INVALID, TRUE, 0.0f,
            NWSCREATURE_FOLLOW_PATH_TIMEOUT, FALSE, 0, 0, FALSE, FALSE, FALSE,
            Vector(), 0, 0, FALSE);
        pMember->m_nCharacterIndex = CSWPartyMemberData::FOLLOW_OFFSET_WAIT_DEST;
    }
    else
    {
        GetArea()->ComputeSafeLocation(vPathPosition,
            NWSCREATURE_FOLLOW_SAFE_SEARCH_RADIUS, m_pcPathfindInformation,
            FALSE, &vPathPosition);
        AddActionToFront(ACTION_CHECK_MOVE_TO_FOLLOW_RADIUS, nGroupId,
            ACTION_PARAM_FLOAT, &vPathPosition.m_fX,
            ACTION_PARAM_FLOAT, &vPathPosition.m_fY,
            ACTION_PARAM_FLOAT, &vPathPosition.m_fZ,
            ACTION_PARAM_OBJECT, &oidArea, ACTION_PARAM_OBJECT, &oidTarget,
            ACTION_PARAM_INTEGER, &bMoveRun, ACTION_PARAM_FLOAT, &fRange,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddMoveToPointActionToFront(ACTION_GROUP_LAST, vPathPosition,
            m_oidArea, OBJECT_INVALID, TRUE, 0.0f,
            NWSCREATURE_FOLLOW_PATH_TIMEOUT, FALSE, 0, 0, FALSE, FALSE, FALSE,
            Vector(), 0, 0, FALSE);
        pMember->m_nCharacterIndex = CSWPartyMemberData::FOLLOW_PATH_WAIT_DEST;
    }
    m_nAnimationState = ANIMATION_STATE_MOVE_UNINITIALIZED;
    m_bCommandable = bCommandable;
    OBJECT_ID oidLeader = g_pAppManager->GetClientExoApp()->
        GetSWParty()->m_aPartyMemberData[0].m_oidCreature;
    oidLeader = g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidLeader);
    CSWSCreature* pLeader = g_pAppManager->GetServerExoApp()->
        GetCreatureByGameObjectID(oidLeader);
    if (pLeader != NULL)
        pMember->m_vLeaderPosition = pLeader->m_vPosition;
    pMember->m_bUpdateLastPosition = TRUE;
    return ACTION_COMPLETE;
}
// PC 0x00550DA0 GOG 0x00550EC0 Xbox 0x001D9D50
void CSWSCreature::SetVisibilityList(CExoArrayList<CSWVisibilityNode*>* pList)
{
    m_lstVisibilityList.SetSize(0);
    if (pList != NULL)
    {
        if (pList->num <= 0)
            return;
        for (int i = 0; i < pList->num; i++)
        {
            m_lstVisibilityList.Add(pList->element[i]);
        }
    }
}
// PC 0x00550E20 GOG 0x00550F40 Xbox 0x001D9DD0
void CSWSCreature::UpdateVisibleList(unsigned char nUpdateType)
{
    int i;
    int nIndex;
    CServerExoApp* pServer;
    CSWSCreature* pCreature;
    OBJECT_ID oidCreature;
    CSWSArea* pArea = GetArea();
    if (pArea != NULL)
    {
        pServer = g_pAppManager->GetServerExoApp();
        CGameObjectArray* pObjectArray = pServer->GetObjectArray();
        pServer->GetServerAIMaster()->m_nLastEvent[CServerAIMaster::LAST_EVENT_PERCEPTION] = 1;

        if (!m_bPlayerCharacter && GetDead() == TRUE)
            return;

        float fDistance = (GetSpotCheckDistance() >= GetListenCheckDistance()) ?
            GetSpotCheckDistance() : GetListenCheckDistance();
        float fDistanceSquared = fDistance * fDistance;

        if (nUpdateType == VISIBLE_LIST_UPDATE_PARTY)
        {
            if (!m_bInParty)
            {
                CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
                if (pParty != NULL)
                {
                    for (i = 0; i < pParty->m_nCharacters; i++)
                    {
                        EXOXBOXASSERT(i >= 0 && i < 3);
                        oidCreature = pParty->m_aPartyMemberData[i].m_oidCreature;
                        oidCreature = pServer->ClientToServerObjectId(oidCreature);
                        pCreature =
                            pServer->GetCreatureByGameObjectID(oidCreature);
                        if (pCreature != NULL)
                        {
                            Vector vDifference = pCreature->m_vPosition - m_vPosition;
                            if (GetVisibleListElement(oidCreature) != NULL ||
                                vDifference * vDifference <= fDistanceSquared ||
                                pCreature->m_bForceAlwaysUpdate)
                            {
                                DoPerceptionUpdateOnCreature(pCreature);
                            }
                        }
                    }
                }
            }
        }
        else
        {
            if (m_lstVisibilityList.num > 0)
            {
                for (i = m_lstVisibilityList.num - 1; i >= 0; i--)
                {
                    oidCreature = m_lstVisibilityList[i]->m_oidObject;
                    if (oidCreature != m_nId)
                    {
                        pCreature =
                            pServer->GetCreatureByGameObjectID(oidCreature);
                        if (pCreature != NULL)
                        {
                            if (nUpdateType == VISIBLE_LIST_UPDATE_ALL ||
                                (nUpdateType == VISIBLE_LIST_UPDATE_NONPARTY &&
                                 !pCreature->m_bInParty))
                            {
                                DoPerceptionUpdateOnCreature(pCreature);
                            }
                        }
                        else
                        {
                            RemoveFromVisibleList(oidCreature);
                        }
                    }
                }
            }

            float fMinX = m_vPosition.m_fX - fDistance;
            float fMaxX = m_vPosition.m_fX + fDistance;
            if (!pArea->GetFirstObjectIndiceByX(&nIndex, fMinX))
                return;

            while (nIndex < pArea->m_aGameObjects.num)
            {
                oidCreature = pArea->m_aGameObjects[nIndex];
                if (oidCreature != m_nId)
                {
                    pCreature =
                        pServer->GetCreatureByGameObjectID(oidCreature);
                    if (pCreature != NULL)
                    {
                        if (pCreature->m_vPosition.m_fX > fMaxX)
                            break;

                        Vector vDifference = pCreature->m_vPosition - m_vPosition;
                        if (GetVisibleListElement(oidCreature) == NULL &&
                            (vDifference * vDifference <= fDistanceSquared ||
                             pCreature->m_bForceAlwaysUpdate) &&
                            (nUpdateType == VISIBLE_LIST_UPDATE_ALL ||
                             (nUpdateType == VISIBLE_LIST_UPDATE_NONPARTY &&
                              !pCreature->m_bInParty)))
                        {
                            DoPerceptionUpdateOnCreature(pCreature);
                        }
                    }
                }
                nIndex++;
            }
        }
    }
    m_bVisibleListUpdatePending = FALSE;
}
// PC 0x0054CF00 GOG 0x0054D020 Xbox 0x001D60E0
void CSWSCreature::RemoveFromVisibleList(OBJECT_ID oidObject)
{
    CSWVisibilityNode* pNode;

    if (m_lstVisibilityList.num > 0)
    {
        for (int i = m_lstVisibilityList.num - 1; i >= 0; i--)
        {
            if (m_lstVisibilityList[i]->m_oidObject == oidObject)
            {
                pNode = m_lstVisibilityList[i];
                m_lstVisibilityList.DelIndex(i);
                if (pNode != NULL)
                {
                    delete pNode;
                }
            }
        }
    }
}
// PC 0x0054CF80 GOG 0x0054D0A0 Xbox 0x001D6160
BOOL CSWSCreature::CheckVisibleList(OBJECT_ID oidObject)
{

    for (int i = 0; i < m_lstVisibilityList.num; i++)
    {
        if (m_lstVisibilityList[i]->m_oidObject == oidObject)
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x0054CFC0 GOG 0x0054D0E0 Xbox 0x001D61A0
CSWVisibilityNode* CSWSCreature::GetVisibleListElement(OBJECT_ID oidObject)
{

    for (int i = 0; i < m_lstVisibilityList.num; i++)
    {
        if (m_lstVisibilityList[i]->m_oidObject == oidObject)
        {
            return m_lstVisibilityList[i];
        }
    }
    return NULL;
}
// PC 0x0054D000 GOG 0x0054D120 Xbox 0x001D61E0
unsigned long CSWSCreature::AIActionHeal(CSWSObjectActionNode* pAction)
{
    if ((GetDead() == TRUE && GetIsPCDying() == TRUE) || GetDeadTemp() == TRUE)
        return ACTION_FAILED;

    ActivityManager(ACTIVITY_ACTION_OBJECT_INTERACTION);
    OBJECT_ID oidTarget = (OBJECT_ID)pAction->m_pParameter[0];
    OBJECT_ID oidItem = (OBJECT_ID)pAction->m_pParameter[1];
    int nHealOption = (int)pAction->m_pParameter[2];
    BOOL bApproach = (int)pAction->m_pParameter[3];
    CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidTarget);
    if (pTarget == NULL)
    {
        m_bHealAnimationPlayed = FALSE;
        return ACTION_FAILED;
    }
    CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem == NULL)
    {
        m_bHealAnimationPlayed = FALSE;
        return ACTION_FAILED;
    }

    Vector vTarget;
    BOOL bRun;
    BOOL bCheckRange;
    float fRange;
    if (!GetIsInUseRange(oidTarget, 0.0f, FALSE) && bApproach)
    {
        bRun = TRUE;
        bCheckRange = TRUE;
        bApproach = FALSE;
        AsSWSCreature()->GetUseRange(oidTarget, vTarget, fRange, FALSE);
        AddActionToFront(ACTION_HEAL, pAction->m_nGroupActionId, ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_OBJECT, &oidItem, ACTION_PARAM_INTEGER, &nHealOption, ACTION_PARAM_INTEGER, &bApproach, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pAction->m_nGroupActionId, ACTION_PARAM_OBJECT, &oidTarget, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_CHECK_MOVE_TO_OBJECT_RADIUS, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_INTEGER, &bRun,
            ACTION_PARAM_FLOAT, &fRange, ACTION_PARAM_FLOAT, &fRange,
            ACTION_PARAM_INTEGER, &bCheckRange, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddMoveToPointActionToFront(pAction->m_nGroupActionId, vTarget, m_oidArea,
            oidTarget, bRun, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
            Vector(), 0, 0, FALSE);
        return ACTION_COMPLETE;
    }

    int nSkillRank = GetStats()->GetSkillRank(CSWRules::SKILL_TREAT_INJURY,
                                            pTarget->AsSWSObject());
    if (!m_bHealAnimationPlayed)
    {
        m_bHealAnimationPlayed = TRUE;
        BOOL bLoop = TRUE;
        int nAnimation = CREATURE_ANIMATION_SPELLCAST_1;
        float fSpeed = 1.0f;
        float fDuration = 2.0f;
        AddActionToFront(ACTION_HEAL, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_OBJECT, &oidItem,
            ACTION_PARAM_INTEGER, &nHealOption, ACTION_PARAM_INTEGER, &bApproach,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_PLAY_ANIMATION, pAction->m_nGroupActionId,
            ACTION_PARAM_INTEGER, &nAnimation, ACTION_PARAM_FLOAT, &fSpeed,
            ACTION_PARAM_FLOAT, &fDuration, ACTION_PARAM_INTEGER, &bLoop,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        return ACTION_COMPLETE;
    }

    int nRoll = g_pRules->RollDice(1, SKILL_CHECK_DIE_SIDES);
    BOOL bTakeTwenty;
    if (m_bCombatState == TRUE)
        bTakeTwenty = FALSE;
    else
    {
        bTakeTwenty = TRUE;
        nRoll = SKILL_CHECK_DIE_SIDES;
    }

    int i = 0;
    CGameEffect* pAffliction = NULL;
    while (i < pTarget->m_appliedEffects.num)
    {
        if (pTarget->m_appliedEffects[i]->GetEffectType() > CSWSEffectListHandler::EFFECT_POISON)
            break;
        if (pTarget->m_appliedEffects[i]->GetEffectType() == CSWSEffectListHandler::EFFECT_POISON)
        {
            pAffliction = pTarget->m_appliedEffects[i];
            break;
        }
        else if (pTarget->m_appliedEffects[i]->GetEffectType() == CSWSEffectListHandler::EFFECT_DISEASE)
        {
            pAffliction = pTarget->m_appliedEffects[i];
            break;
        }
        i++;
    }
    int nSaveDC = 0;
    if (pAffliction != NULL)
    {
        if (pAffliction->GetEffectType() == CSWSEffectListHandler::EFFECT_POISON)
        {
            int nPoison = pAffliction->GetInteger(0);
            CExoString sColumn("Save_DC");
#ifdef _XBOX
            g_pRules->Get2DArrays()->GetPoison()->GetINTEntry(nPoison, sColumn, &nSaveDC);
#else
            C2DA* pPoison = g_pRules->Get2DArrays()->m_pPoison;
            pPoison->GetINTEntry(nPoison, sColumn, &nSaveDC);
#endif
        }
        else if (pAffliction->GetEffectType() == CSWSEffectListHandler::EFFECT_DISEASE)
        {
            int nDisease = pAffliction->GetInteger(0);
            CExoString sColumn("Subs_Save");
#ifdef _XBOX
            g_pRules->Get2DArrays()->GetDisease()->GetINTEntry(nDisease, sColumn, &nSaveDC);
#else
            C2DA* pDisease = g_pRules->Get2DArrays()->m_pDisease;
            pDisease->GetINTEntry(nDisease, sColumn, &nSaveDC);
#endif
        }
        if (nSaveDC < 1)
            nSaveDC = 1;
    }
    if (pAffliction == NULL)
    {
        SendFeedbackMessage(FEEDBACK_HEAL_NO_AFFLICTION, NULL);
        if (pTarget->GetCurrentHitPoints() >= pTarget->GetMaxHitPoints())
        {
            SendFeedbackMessage(FEEDBACK_HEAL_ALREADY_FULL, NULL);
            return ACTION_FAILED;
        }
    }
    else
    {
        if (nSkillRank + nRoll >= nSaveDC)
        {
            unsigned __int64 nEffectId = pAffliction->m_nID;
            pTarget->RemoveEffectById(nEffectId);
        }
    }

    CSWCCMessageData* pData = new CSWCCMessageData;
    pData->SetObjectID(CSWCCMessageData::SKILL_DATA_CREATURE, GetId());
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_NAME, CSWCCMessageData::SKILL_DATA_TREAT_INJURY_STRREF);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_ROLL, nRoll);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_RANK, nSkillRank);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_DC, nSaveDC);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_TAKE_20, bTakeTwenty);
    int nTotal = nSkillRank + nRoll;
    if (nTotal >= nSaveDC)
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_SUCCESS);
    else if (bTakeTwenty)
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_RETRY);
    else
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_FAILED);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_DESCRIPTION, CSWCCMessageData::SKILL_DATA_TREAT_INJURY_STRREF);
    BroadcastSkillData(pData);

    if (GetItemRepository(TRUE)->GetItemInRepository(pItem, TRUE) == TRUE)
    {
        if (pItem->m_nStackSize > 1)
            pItem->m_nStackSize--;
        else if (RemoveItem(pItem, TRUE, TRUE, NULL))
        {
            CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
            if (pPlayer != NULL)
                g_pAppManager->GetServerExoApp()->GetSWSMessage()->SendServerPlayerItemUpdate_DestroyItem(pPlayer, pItem->GetId());
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, GetId(), pItem->GetId(), CServerAIMaster::EVENT_DESTROY_OBJECT);
        }
    }

    CGameEffect* pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_HEAL;
    pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
        CGameEffect::DURATION_TYPE_INSTANTANEOUS;
    pEffect->SetCreator(GetId());
    pEffect->SetInteger(0, nTotal);
    pTarget->ApplyEffect(pEffect);
    pEffect = new CGameEffect;
    pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
    pEffect->m_nSubType = (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
        CGameEffect::DURATION_TYPE_INSTANTANEOUS;
    pEffect->SetCreator(GetId());
    pEffect->SetInteger(0, VFX_IMP_HEALING_SMALL);
    pTarget->ApplyEffect(pEffect);
    m_bHealAnimationPlayed = FALSE;
    return ACTION_COMPLETE;
}
// PC 0x00544E80 GOG 0x00544FA0 Xbox 0x001CD7C0
BOOL CSWSCreature::RemoveItem(CSWSItem* pItem, BOOL bMerge, BOOL bDisplayFeedback,
                              CSWSItem** ppItem)
{
    CGameObject* pObject;
    CSWSItem* pContainer;

    if (pItem == NULL)
    {
        return FALSE;
    }

    if (m_pInventory->GetItemInInventory(pItem) == TRUE)
    {
        RunUnequip(pItem->GetId(), OBJECT_INVALID, bMerge, ppItem, FALSE);
        if (ppItem != NULL)
        {
            pItem = *ppItem;
        }
    }

    BOOL bInRepository = FALSE;
    if (pItem->m_oidPossessor == m_nId)
    {
        bInRepository = TRUE;
    }
    else
    {
        CGameObject* pPossessor =
            g_pAppManager->GetServerExoApp()->GetGameObject(pItem->m_oidPossessor);
        CGameObject* pSelf = g_pAppManager->GetServerExoApp()->GetGameObject(GetId());
        if (pPossessor != NULL && pPossessor->AsSWSCreature() != NULL &&
            pPossessor->AsSWSCreature()->GetInParty() &&
            pSelf != NULL && pSelf->AsSWSCreature() != NULL &&
            pSelf->AsSWSCreature()->GetInParty())
        {
            bInRepository = TRUE;
        }
    }
    if (bInRepository)
    {
        if (GetItemRepository(TRUE)->GetItemInRepository(pItem) == TRUE)
        {
            GetItemRepository(TRUE)->RemoveItem(pItem);
        }
    }
    else
    {
        pObject = g_pAppManager->m_pServerExoApp->GetGameObject(pItem->GetPossessor());
        if (pObject == NULL || pObject->m_nObjectType != CGameObject::OBJECT_TYPE_ITEM)
        {
            return FALSE;
        }
        pContainer = pObject->AsSWSItem();
        if (pContainer->m_oidPossessor != m_nId)
        {
            return FALSE;
        }
        pContainer->m_pItemRepository->RemoveItem(pItem);
    }

    pItem->SetPossessor(OBJECT_INVALID, TRUE, bDisplayFeedback, OBJECT_INVALID);
    return TRUE;
}
// PC 0x00544FD0 GOG 0x005450F0 Xbox 0x001CD910
unsigned long CSWSCreature::AIActionEquipItem(CSWSObjectActionNode* pAction)
{
    ActivityManager(ACTIVITY_ACTION_OBJECT_INTERACTION);
    if (pAction->m_nNumParams < 3)
        return ACTION_FAILED;

    OBJECT_ID oidItem =
        (OBJECT_ID)pAction->m_pParameter[CSWSObjectActionNode::EQUIP_ITEM_PARAMETER];
    unsigned long nInventorySlot =
        (unsigned long)pAction->m_pParameter[CSWSObjectActionNode::EQUIP_SLOT_PARAMETER];
    BOOL bInstant = (int)pAction->m_pParameter[CSWSObjectActionNode::EQUIP_FLAGS_PARAMETER];
    if (!GetDead() && !GetIsPCDying() && !GetDeadTemp())
    {
        if (RunEquip(oidItem, nInventorySlot, bInstant) == TRUE)
            return ACTION_COMPLETE;
    }

    CSWSPlayer* pPlayer =
        g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
    CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
    if (pMessage != NULL && pPlayer != NULL)
    {
        pMessage->SendServerToPlayerInventory_EquipCancel(
            pPlayer->m_nPlayerId, oidItem, nInventorySlot);
    }
    return ACTION_FAILED;
}
// PC 0x00545090 GOG 0x005451B0 Xbox 0x001CD9D0
unsigned long CSWSCreature::AIActionAreaWait(CSWSObjectActionNode*)
{
    if (!m_bPlayerCharacter)
    {
        return CSWSObject::ACTION_FAILED;
    }

    if ((this)->GetArea() == NULL)
    {
        return CSWSObject::ACTION_IN_PROGRESS;
    }

    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x005450C0 GOG 0x005451E0 Xbox 0x001CDA00
void CSWSCreature::TerminateClientSidePath(int nPathType)
{
    CServerExoAppInternal* pServer =
        g_pAppManager->GetServerExoApp()->m_pcExoAppInternal;
    CSWSPlayer* pPlayer = pServer->GetClientObjectByObjectId(m_nId);

    if (pPlayer != NULL)
    {
        CLastUpdateObject* pLastUpdateObject =
            pPlayer->GetLastUpdateObject(m_nId);
        if (pLastUpdateObject != NULL)
        {
            pLastUpdateObject->m_vOrientation = Vector(0.0f, 0.0f, 0.0f);
            pLastUpdateObject->m_nAnimation = 0xFFFF;
            pLastUpdateObject->m_nPlayerPathNumber = nPathType - 1;
        }
    }
}
// PC 0x00545140 GOG 0x00545260 Xbox 0x001CDA70
unsigned long CSWSCreature::AIActionPartyFollowLeader(CSWSObjectActionNode*)
{
    if (m_bInParty && m_pFollowInfo != NULL &&
        GetDead() != TRUE && GetIsPCDying() != TRUE &&
        GetDeadTemp() != TRUE && m_pcPathfindInformation != NULL &&
        (m_nAIState & AI_STATE_CAN_MOVE))
    {
        if (GetArea() == NULL)
        {
            return CSWSObject::ACTION_IN_PROGRESS;
        }

        OBJECT_ID oidLeader = g_pAppManager->GetClientExoApp()->GetSWParty()
                                      ->m_aPartyMemberData[0].m_oidCreature;
        if (g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidLeader) != GetId())
        {
            m_nAnimationState = 3;
            return CSWSObject::ACTION_IN_PROGRESS;
        }
    }

    return CSWSObject::ACTION_FAILED;
}
// PC 0x005451E0 GOG 0x00545300 Xbox 0x001CDB10
unsigned long CSWSCreature::AIActionFollowOwner(CSWSObjectActionNode* pNode)
{
    if (m_bIsPuppet && !GetDead() && !GetDeadTemp() &&
        (m_nAIState & AI_STATE_CAN_MOVE))
    {
        float fFollowDistance;
        if (GetArea() == NULL)
        {
            EXOLOG("AIActionFollowOwner: no area\n");
        }
        else
        {
            memcpy(&fFollowDistance, &pNode->m_pParameter[0], sizeof(float));
            CSWPartyTable* pPartyTable = g_pAppManager->GetServerExoApp()->GetPartyTable();
            if (pPartyTable == NULL)
            {
                return CSWSObject::ACTION_IN_PROGRESS;
            }
            CSWSCreature* pOwner = pPartyTable->GetPUPOwner(pPartyTable->GetPUPID(GetId()));
            if (pOwner == NULL)
            {
                return CSWSObject::ACTION_IN_PROGRESS;
            }
            Vector vOwner = pOwner->m_vPosition;
            Vector vPosition = m_vPosition;
            if (magnitude(Vector(vOwner.m_fX - vPosition.m_fX,
                    vOwner.m_fY - vPosition.m_fY, 0.0f)) >= fFollowDistance)
            {
                Vector vDestination = pOwner->m_vPosition;
                OBJECT_ID oidOwnerArea = pOwner->GetArea()->GetId();
                AddMoveToPointAction(ACTION_GROUP_NEW, vDestination, oidOwnerArea,
                    pOwner->GetId(), TRUE, fFollowDistance, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
                    Vector(), 0, 0, FALSE);
                AddAction(ACTION_FOLLOW_OWNER, ACTION_GROUP_NEW, ACTION_PARAM_FLOAT,
                    &fFollowDistance, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                return CSWSObject::ACTION_COMPLETE;
            }
            return CSWSObject::ACTION_IN_PROGRESS;
        }
        return CSWSObject::ACTION_IN_PROGRESS;
    }
    return CSWSObject::ACTION_FAILED;
}

// Dead code: not in the PC executable
BOOL CSWSCreature::PlotPathFromTo(const Vector& vStart, const Vector& vEnd)
{
    if (m_pcPathfindInformation->m_bNewPoints)
    {
        m_pcPathfindInformation->m_oidSelf = GetId();
        m_pcPathfindInformation->m_oidMovingTo = OBJECT_INVALID;
        m_bDriveMode = FALSE;
        m_pcPathfindInformation->SetNewPointEndX(vEnd.m_fX);
        m_pcPathfindInformation->SetNewPointEndY(vEnd.m_fY);
        m_pcPathfindInformation->SetNewPointEndZ(vEnd.m_fZ);
        m_pcPathfindInformation->m_oidNewPointEndArea = GetArea()->GetId();
        m_pcPathfindInformation->SetNewPointStartX(vStart.m_fX);
        m_pcPathfindInformation->SetNewPointStartY(vStart.m_fY);
        m_pcPathfindInformation->SetNewPointStartZ(vStart.m_fZ);
        m_pcPathfindInformation->m_oidNewPointStartArea = GetArea()->GetId();
        m_pcPathfindInformation->m_bFullComplete = FALSE;
    }
    else if (m_pcPathfindInformation->m_bFullComplete)
    {
        return TRUE;
    }

    m_pcPathfindInformation->m_bWalkStraightLineOnly = FALSE;
    return g_pAppManager->GetServerExoApp()->GetModule()->PlotPath(m_pcPathfindInformation, 1000);
}
// PC 0x005453D0 GOG 0x005454F0 Xbox 0x001CDD20
float CSWSCreature::ComputeTotalWalkDistance()
{
    int nFirstPoint = m_pcPathfindInformation->m_nCurrentWayPoint;
    int nPointCount = m_pcPathfindInformation->m_nWayPointCount;
    float fDistance = 0.0f;
    int nPoint = nFirstPoint;
    BOOL bDone = FALSE;

    while (!bDone)
    {
        if (nPoint < nPointCount)
        {
            float* pPoints = m_pcPathfindInformation->m_pWayPoints;
            float fX = pPoints[nPoint];
            float fY = pPoints[nPoint + 1];
            Vector vCurrent(fX, fY, 0.0f);
            if (nPoint == nFirstPoint)
            {
                fDistance += magnitude(vCurrent - m_vPosition);
            }
            else
            {
                fDistance += magnitude(vCurrent -
                    Vector(pPoints[nPoint - 2], pPoints[nPoint - 1], 0.0f));
            }
            nPoint += 2;
        }
        else
        {
            bDone = TRUE;
        }
    }
    return fDistance;
}
// PC 0x005454A0 GOG 0x005455C0 Xbox 0x001CDE00
int CSWSCreature::WalkUpdateLocation_QuickWalk_FollowLeader_Offset(
    CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
    float& fDistance, int nMemberIndex)
{
    CWalkHitInfo hitInfo;
    Vector vFollowPosition;
    Vector vPosition;
    int nPathIndex;
    int nFormationPathIndex = pMember->m_nFormationPathIndex;
    int nFollowPathIndex = pMember->m_nFollowPathIndex;
    pPaths->AdvancePointOnPath(fDistance, nMemberIndex, pMember->m_vFollowPosition,
        nFollowPathIndex, pMember->m_vFormationPosition,
        nFormationPathIndex, vFollowPosition, nPathIndex);
    {
        float fRadius = m_pcPathfindInformation->m_fPersonalSpace;
        float fWidth = m_pcPathfindInformation->m_fHeight;
        GetArea()->TestDirectLine(pMember->m_vFollowPosition,
            vFollowPosition, fRadius, fWidth, 0, &hitInfo);
    }
    int nPreviousIndex = nPathIndex - 1;
    if (nPreviousIndex < 0)
        nPreviousIndex += 100;
    float fFacing = pPaths->GetPathData(nPathIndex)->m_fFacing;
    float fPreviousFacing = pPaths->GetPathData(nPreviousIndex)->m_fFacing;
    Vector vOffset = pMember->m_vFormationOffset;
    Vector vPathPosition = pPaths->GetPathData(nPathIndex)->m_vPosition;
    Vector vPreviousPosition = pPaths->GetPathData(nPreviousIndex)->m_vPosition;
    AurDrawLine(vPathPosition + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT),
        vPreviousPosition + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), 0);
    Vector vInterpolated = vFollowPosition;
    Vector vOffsetPosition = vPathPosition +
        Quaternion(Vector(0.0f, 0.0f, 1.0f), DegToRad(fFacing)) * vOffset;
    Vector vPreviousOffsetPosition = vPreviousPosition +
        Quaternion(Vector(0.0f, 0.0f, 1.0f), DegToRad(fPreviousFacing)) * vOffset;
    float fDistanceFromPrevious = magnitude(vInterpolated - vPreviousPosition);
    float fPathLength = magnitude(vPathPosition - vPreviousPosition);
    float fFraction = fDistanceFromPrevious / fPathLength;
    Vector vOffsetDelta = vOffsetPosition - vPreviousOffsetPosition;
    vOffsetDelta *= fFraction;
    vInterpolated = vOffsetDelta + vPreviousOffsetPosition;
    vPosition = vInterpolated;
    if (GetArea() != NULL)
        vPosition.m_fZ = GetArea()->ComputeHeight(vPosition, TRUE, NULL);
    AurDrawLine(vPosition, vPosition + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), 0);
    float fPathLengthSquared =
        (vPreviousPosition - vPathPosition) * (vPreviousPosition - vPathPosition);
    pMember->m_fOffsetScale =
        ((vPreviousOffsetPosition - vOffsetPosition) *
         (vPreviousOffsetPosition - vOffsetPosition)) / fPathLengthSquared;
    {
        float fRadius = m_pcPathfindInformation->m_fPersonalSpace;
        float fWidth = m_pcPathfindInformation->m_fHeight;
        if (GetArea()->TestDirectLine(pMember->m_vLastPosition, vPosition,
                fRadius, fWidth, 0, &hitInfo) != CSWSArea::DIRECT_LINE_CLEAR)
        {
            pMember->m_nCharacterIndex = CSWPartyMemberData::MOVING_TO_PATH;
            return ACTION_IN_PROGRESS;
        }
    }
    int nLineResult;
    {
        float fRadius = m_pcPathfindInformation->m_fPersonalSpace;
        float fWidth = m_pcPathfindInformation->m_fHeight;
        nLineResult = GetArea()->TestDirectLine(vPosition, vFollowPosition,
            fRadius, fWidth, 0, &hitInfo);
    }
    OBJECT_ID oidBlocker = g_pAppManager->GetClientExoApp()->
        ServerToClientObjectId(hitInfo.m_oidBlocker);
    if (nLineResult == CSWSArea::DIRECT_LINE_BLOCKED_CREATURE)
    {
        if (!g_pAppManager->GetClientExoApp()->GetSWParty()->IsPartyMember(oidBlocker))
        {
            pMember->m_nCharacterIndex = CSWPartyMemberData::MOVING_TO_PATH;
            return ACTION_IN_PROGRESS;
        }
    }
    else if (nLineResult != CSWSArea::DIRECT_LINE_CLEAR)
    {
        if (nLineResult == CSWSArea::DIRECT_LINE_BLOCKED_CREATURE && nFollowPathIndex == nFormationPathIndex)
            return ACTION_FAILED;
        pMember->m_nCharacterIndex = CSWPartyMemberData::MOVING_TO_PATH;
        return ACTION_IN_PROGRESS;
    }
    pMember->m_vLastPosition = vPosition;
    pMember->m_nStepCount = 0;
    pMember->m_vFollowPosition = vFollowPosition;
    pMember->m_nFollowPathIndex = nPathIndex;
    return ACTION_COMPLETE;
}
// PC 0x00545C70 GOG 0x00545D90 Xbox 0x001CE7B0
int CSWSCreature::WalkUpdateLocation_QuickWalk_FollowLeader_Moving_To_Path(
    CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
    float& fDistance, int nMemberIndex)
{
    float fMoveDistance = fDistance * NWSCREATURE_FOLLOW_PATH_SPEED_FACTOR;
    Vector vFollowPosition = pMember->m_vFollowPosition;
    Vector vDelta = vFollowPosition - pMember->m_vLastPosition;
    Vector vDirection = normalize(vDelta);
    Vector vPosition;
    int nFollowState = pMember->m_nCharacterIndex;
    int nResult;
    float fDistanceSquared = vDelta * vDelta;
    if (fDistanceSquared <= fMoveDistance * fMoveDistance)
    {
        vPosition = vFollowPosition;
        fDistance -= (float)sqrt(fDistanceSquared) /
            NWSCREATURE_FOLLOW_PATH_SPEED_FACTOR;
        nFollowState = CSWPartyMemberData::FOLLOW_PATH;
        nResult = CSWSObject::ACTION_IN_PROGRESS;
    }
    else
    {
        vPosition = pMember->m_vLastPosition + vDirection * fMoveDistance;
        fDistance = 0.0f;
        nResult = CSWSObject::ACTION_COMPLETE;
    }

    CWalkHitInfo hitInfo;
    float fRadius = m_pcPathfindInformation->m_fPersonalSpace -
        NWSCREATURE_FOLLOW_LINE_RADIUS_MARGIN;
    float fWidth = m_pcPathfindInformation->m_fHeight;
    int nLineResult = CSWSObject::GetArea()->TestDirectLine(
        pMember->m_vLastPosition, vPosition, fRadius, fWidth, 0, &hitInfo);
    BOOL bPartyMember = FALSE;
    if (nLineResult == CSWSArea::DIRECT_LINE_BLOCKED_CREATURE)
    {
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        bPartyMember = pClient->GetSWParty()->
            IsPartyMember(pClient->
                ServerToClientObjectId(hitInfo.m_oidBlocker));
    }
    else if (nLineResult == CSWSArea::DIRECT_LINE_CLEAR)
    {
        pMember->m_nFollowPathElapsedTime = 0;
        pMember->m_vLastPosition = vPosition;
        pMember->m_nCharacterIndex = nFollowState;
        return nResult;
    }

    if (nLineResult == CSWSArea::DIRECT_LINE_BLOCKED_CREATURE && !bPartyMember)
    {
        pMember->m_nCharacterIndex = CSWPartyMemberData::FOLLOW_TELEPORT_FORWARD;
    }
    else
    {
        CScriptEvent* pEvent = new CScriptEvent;
        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PATH_BLOCKED;
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        pServer->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, hitInfo.m_oidBlocker, m_nId,
            CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
    }
    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x00545F70 GOG 0x00546090 Xbox 0x001CEAB0
int CSWSCreature::WalkUpdateLocation_QuickWalk_FollowLeader_Following_Path(
    CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
    float& fDistance, int nMemberIndex)
{
    Vector vPosition;
    int nPositionIndex;
    int nFormationIndex = pMember->m_nFormationPathIndex;
    int nFollowIndex = pMember->m_nFollowPathIndex;
    float fRemainingDistance = pPaths->AdvancePointOnPath(fDistance, nMemberIndex,
        pMember->m_vFollowPosition, nFollowIndex,
        pMember->m_vFormationPosition, nFormationIndex,
        vPosition, nPositionIndex);
    unsigned long nElapsedTime = m_nWalkElapsedTime;
    pMember->m_nFollowPathElapsedTime += nElapsedTime;

    EXOLOG("Following path: step %f %f\n", GetPathfindInformation()->m_fPersonalSpace,
        GetPathfindInformation()->m_fHeight);
    CWalkHitInfo hitInfo;
    int nLineResult;
    {
        float fRadius = m_pcPathfindInformation->m_fPersonalSpace -
            NWSCREATURE_FOLLOW_LINE_RADIUS_MARGIN;
        float fWidth = m_pcPathfindInformation->m_fHeight;
        nLineResult = CSWSObject::GetArea()->TestDirectLine(
            pMember->m_vFollowPosition, vPosition, fRadius, fWidth, 0, &hitInfo);
    }
    BOOL bPartyMember = FALSE;
    if (nLineResult == CSWSArea::DIRECT_LINE_BLOCKED_CREATURE)
    {
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        bPartyMember = pClient->GetSWParty()->IsPartyMember(
            pClient->ServerToClientObjectId(hitInfo.m_oidBlocker));
    }
    if (nLineResult == CSWSArea::DIRECT_LINE_BLOCKED_CREATURE && !bPartyMember)
    {
        if (pMember->m_nFollowPathIndex != nPositionIndex)
        {
            int nEndIndex = nPositionIndex;
            nPositionIndex = pMember->m_nFollowPathIndex;
            vPosition = pPaths->GetPathData(nPositionIndex)->m_vPosition;
            if (equal(vPosition, m_vPosition))
            {
                if (nPositionIndex + 1 <= nEndIndex)
                {
                    nPositionIndex++;
                    if (nPositionIndex >= CSWPartyFollowDataArray::MAX_PATH_POINTS)
                        nPositionIndex = 0;
                    vPosition = pPaths->GetPathData(nPositionIndex)->m_vPosition;
                }
            }
        }
        {
            float fRadius = m_pcPathfindInformation->m_fPersonalSpace -
                NWSCREATURE_FOLLOW_LINE_RADIUS_MARGIN;
            float fWidth = m_pcPathfindInformation->m_fHeight;
            nLineResult = CSWSObject::GetArea()->TestDirectLine(
                pMember->m_vFollowPosition, vPosition, fRadius, fWidth, 0, &hitInfo);
        }
        if (nLineResult == CSWSArea::DIRECT_LINE_BLOCKED_CREATURE)
        {
            CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
            bPartyMember = pClient->GetSWParty()->IsPartyMember(
                pClient->ServerToClientObjectId(hitInfo.m_oidBlocker));
        }
    }

    if (nLineResult == CSWSArea::DIRECT_LINE_CLEAR)
    {
        AurDrawLine(pMember->m_vLastPosition, vPosition, 0);
        pMember->m_vFollowPosition = vPosition;
        pMember->m_nFollowPathIndex = nPositionIndex;
        pMember->m_vLastPosition = vPosition;
        pMember->m_nStepCount = 0;
        fDistance = fRemainingDistance;

        AurDrawLine(vPosition, m_vPosition);
        float fFacing = pPaths->GetPathData(nPositionIndex)->m_fFacing;
        Vector vRotatedOffset;
        AurDrawLine(vPosition, vPosition + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), 0);
        vRotatedOffset = Quaternion(Vector(0.0f, 0.0f, 1.0f), DegToRad(fFacing)) *
            pMember->m_vFormationOffset;
        Vector vOffsetPosition = vPosition + vRotatedOffset;
        AurDrawLine(vPosition + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT),
            m_vPosition + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), 0);
        CWalkHitInfo offsetHitInfo;
        int nOffsetResult;
        {
            float fRadius = m_pcPathfindInformation->m_fPersonalSpace;
            float fWidth = GetPathfindInformation()->m_fHeight;
            nOffsetResult = CSWSObject::GetArea()->TestDirectLine(vPosition,
                vOffsetPosition, fRadius, fWidth, 0, &offsetHitInfo);
        }
        if (nOffsetResult == CSWSArea::DIRECT_LINE_CLEAR)
        {
            float fPathDistance = 0.0f;
            BOOL bFinished = FALSE;
            BOOL bClear = TRUE;
            int nPathIndex = pMember->m_nFollowPathIndex;
            Vector vPreviousPosition = vOffsetPosition;
            while (!bFinished && fPathDistance <= NWSCREATURE_FOLLOW_OFFSET_LOOKAHEAD)
            {
                CSWPartyFollowData* pPathPoint = pPaths->GetPathData(nPathIndex);
                float fPathFacing = pPathPoint->m_fFacing;
                Vector vNextPosition;
                Vector vPathOffset;
                if (nPathIndex == pMember->m_nFormationPathIndex)
                {
                    vPathOffset = Quaternion(Vector(0.0f, 0.0f, 1.0f), DegToRad(fPathFacing)) *
                        pMember->m_vFormationOffset;
                    vNextPosition = pMember->m_vFormationPosition + vPathOffset;
                    vNextPosition = vPreviousPosition +
                        normalize(vNextPosition - vPreviousPosition) *
                            (NWSCREATURE_FOLLOW_OFFSET_LOOKAHEAD - fPathDistance);
                    bFinished = TRUE;
                }
                else
                {
                    vPathOffset = Quaternion(Vector(0.0f, 0.0f, 1.0f), DegToRad(fPathFacing)) *
                        pMember->m_vFormationOffset;
                    vNextPosition = vPathOffset +
                        pPaths->GetPathData(nPathIndex)->m_vPosition;
                }
                if (equal(vPreviousPosition, vNextPosition))
                    return CSWSObject::ACTION_COMPLETE;
                float fPathRadius = m_pcPathfindInformation->m_fPersonalSpace;
                float fPathWidth = m_pcPathfindInformation->m_fHeight;
                if (CSWSObject::GetArea()->TestDirectLine(vPreviousPosition,
                        vNextPosition, fPathRadius, fPathWidth, 0, NULL) !=
                        CSWSArea::DIRECT_LINE_CLEAR)
                {
                    bFinished = TRUE;
                    bClear = FALSE;
                }
                fPathDistance += magnitude(vNextPosition - vPreviousPosition);
                vPreviousPosition = vNextPosition;
                nPathIndex++;
                if (nPathIndex >= CSWPartyFollowDataArray::MAX_PATH_POINTS)
                    nPathIndex = 0;
            }
            if (bClear == TRUE && pMember->m_nFollowPathElapsedTime >=
                    NWSCREATURE_FOLLOW_OFFSET_DELAY)
            {
                pMember->m_nCharacterIndex = CSWPartyMemberData::MOVING_TO_OFFSET;
                fDistance = 0.0f;
            }
        }
    }
    else if (nLineResult == CSWSArea::DIRECT_LINE_BLOCKED_CREATURE)
    {
        if (!bPartyMember)
            pMember->m_nCharacterIndex = CSWPartyMemberData::FOLLOW_TELEPORT_FORWARD;
    }
    else
    {
        fDistance = 0.0f;
        CScriptEvent* pEvent = new CScriptEvent;
        pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PATH_BLOCKED;
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        pServer->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, hitInfo.m_oidBlocker, m_nId,
            CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
    }
    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x00546B40 GOG 0x00546C60 Xbox 0x001CF890
int CSWSCreature::WalkUpdateLocation_QuickWalk_FollowLeader_Moving_To_Offset(
    CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
    float& fDistance, int nMemberIndex)
{
    CWalkHitInfo hitInfo;
    float fMoveDistance = fDistance;
    fMoveDistance *= NWSCREATURE_FOLLOW_PATH_SPEED_FACTOR;
    int nPathIndex = pMember->m_nFollowPathIndex;
    float fFacing = pPaths->GetPathData(nPathIndex)->m_fFacing;
    Vector vAxis;
    vAxis = Vector(0.0f, 0.0f, 1.0f);
    Vector vFollowPosition = pMember->m_vFollowPosition +
        Quaternion(vAxis, DegToRad(fFacing)) *
        pMember->m_vFormationOffset;
    Vector vDelta = vFollowPosition - pMember->m_vLastPosition;
    Vector vDirection = normalize(vDelta);
    Vector vPosition;
    int nFollowState = pMember->m_nCharacterIndex;
    int nResult;
    float fDistanceSquared = vDelta * vDelta;
    if (fDistanceSquared <= fMoveDistance * fMoveDistance)
    {
        vPosition = vFollowPosition;
        nFollowState = CSWPartyMemberData::FOLLOW_OFFSET;
        fDistance -= (float)sqrt(fDistanceSquared) /
            NWSCREATURE_FOLLOW_PATH_SPEED_FACTOR;
        nResult = CSWSObject::ACTION_IN_PROGRESS;
    }
    else
    {
        vPosition = pMember->m_vLastPosition + normalize(vDelta) * fMoveDistance;
        fDistance = 0.0f;
        nResult = CSWSObject::ACTION_COMPLETE;
    }

    {
        float fRadius = m_pcPathfindInformation->m_fPersonalSpace;
        fRadius -= NWSCREATURE_FOLLOW_LINE_RADIUS_MARGIN;
        float fWidth = m_pcPathfindInformation->m_fHeight;
        if (CSWSObject::GetArea()->TestDirectLine(
                pMember->m_vLastPosition, vPosition, fRadius, fWidth, 0, &hitInfo) ==
            CSWSArea::DIRECT_LINE_CLEAR)
        {
            pMember->m_vLastPosition = vPosition;
            pMember->m_nCharacterIndex = nFollowState;
            return nResult;
        }
    }

    int nLineResult;
    {
        float fRadius = m_pcPathfindInformation->m_fPersonalSpace;
        fRadius -= NWSCREATURE_FOLLOW_LINE_RADIUS_MARGIN;
        float fWidth = m_pcPathfindInformation->m_fHeight;
        nLineResult = CSWSObject::GetArea()->TestDirectLine(
            pMember->m_vLastPosition, pMember->m_vFollowPosition,
            fRadius, fWidth, 0, &hitInfo);
    }
    if (nLineResult == CSWSArea::DIRECT_LINE_BLOCKED_CREATURE)
    {
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        if (pClient->GetSWParty()->IsPartyMember(
                pClient->ServerToClientObjectId(hitInfo.m_oidBlocker)))
            return CSWSObject::ACTION_COMPLETE;
    }
    else if (nLineResult == CSWSArea::DIRECT_LINE_CLEAR)
    {
        pMember->m_nCharacterIndex = CSWPartyMemberData::MOVING_TO_PATH;
        return CSWSObject::ACTION_IN_PROGRESS;
    }
    pMember->m_nCharacterIndex = CSWPartyMemberData::FOLLOW_TELEPORT_FORWARD;
    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x00546FD0 GOG 0x005470F0 Xbox 0x001CFDF0
int CSWSCreature::WalkUpdateLocation_QuickWalk_FollowLeader_WaitingForPath(
    CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
    float& fDistance, int nMemberIndex)
{
    if (pPaths->m_nPathDataCount >= 5)
    {
        float fFollowDistance = pMember->m_fFollowDistance;
        int nPathIndex;
        Vector vFollowPosition;
        if (pPaths->GetPointBackFromStart(fFollowDistance, vFollowPosition,
                                        nPathIndex, 0))
        {
            pMember->m_vFollowPosition = vFollowPosition;
            pMember->m_nFollowPathIndex = nPathIndex;
            pMember->m_vFormationPosition = pMember->m_vFollowPosition;
            pMember->m_nFormationPathIndex = pMember->m_nFollowPathIndex;

            Vector vLeaderPosition = g_pAppManager->GetClientExoApp()->
                GetSWParty()->GetCharacter(0)->m_vPosition;
            Vector vLeaderDelta = vLeaderPosition - m_vPosition;
            AurDrawLine(pMember->m_vLastPosition + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT),
                vFollowPosition + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), 0);
            float fLeaderDistance2 = vLeaderDelta * vLeaderDelta;
            if (pMember->m_bWaitingForLeader &&
                fLeaderDistance2 <
                    NWSCREATURE_FOLLOW_PATH_WAIT_DISTANCE_SQUARED)
            {
                return CSWSObject::ACTION_COMPLETE;
            }
            pMember->m_bWaitingForLeader = FALSE;

            CWalkHitInfo hitInfo;
            int nFollowIndex = pMember->m_nFollowPathIndex;
            float fFacing = pPaths->GetPathData(nFollowIndex)->m_fFacing;
            Vector vFormationPosition = pMember->m_vFollowPosition +
                Quaternion(Vector(0.0f, 0.0f, 1.0f), DegToRad(fFacing)) *
                    pMember->m_vFormationOffset;
            {
                float fRadius = m_pcPathfindInformation->m_fPersonalSpace - NWSCREATURE_FOLLOW_LINE_RADIUS_MARGIN;
                float fWidth = m_pcPathfindInformation->m_fHeight;
                if (CSWSObject::GetArea()->TestDirectLine(pMember->m_vLastPosition,
                        vFormationPosition, fRadius, fWidth, 0, &hitInfo) ==
                        CSWSArea::DIRECT_LINE_CLEAR)
                {
                    pMember->m_nCharacterIndex = CSWPartyMemberData::MOVING_TO_OFFSET;
                    return CSWSObject::ACTION_COMPLETE;
                }
            }
            {
                float fPathRadius = m_pcPathfindInformation->m_fPersonalSpace;
                fPathRadius -= NWSCREATURE_FOLLOW_LINE_RADIUS_MARGIN;
                float fPathWidth = m_pcPathfindInformation->m_fHeight;
                if (CSWSObject::GetArea()->TestDirectLine(pMember->m_vLastPosition,
                        pMember->m_vFollowPosition, fPathRadius, fPathWidth,
                        0, &hitInfo) == CSWSArea::DIRECT_LINE_CLEAR)
                {
                    pMember->m_nCharacterIndex = CSWPartyMemberData::MOVING_TO_PATH;
                    return CSWSObject::ACTION_COMPLETE;
                }
            }
            pMember->m_nCharacterIndex = CSWPartyMemberData::FOLLOW_FIND_PATH;
            return CSWSObject::ACTION_IN_PROGRESS;
        }
    }
    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x00547360 GOG 0x00547480 Xbox 0x001D02A0
int CSWSCreature::WalkUpdateLocation_QuickWalk_FollowLeader_OffsetWaitDest(
    CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
    float& fDistance, int nMemberIndex)
{
    int nStartIndex = pMember->m_nFollowPathIndex;
    int nWaitIndex = pMember->m_nFormationPathIndex;
    int nPathIndex = nStartIndex;
    while (nPathIndex != pPaths->m_nCurrentPathData)
    {
        if (nPathIndex == nWaitIndex)
        {
            if (nWaitIndex == nStartIndex)
            {
                Vector vPath = pPaths->GetPathData(nStartIndex)->m_vPosition;
                Vector vFollow = vPath - pMember->m_vFollowPosition;
                Vector vFormation = vPath - pMember->m_vFormationPosition;
                if (vFollow * vFollow > vFormation * vFormation)
                {
                    pMember->m_nCharacterIndex = 1;
                    return CSWSObject::ACTION_IN_PROGRESS;
                }
                return CSWSObject::ACTION_COMPLETE;
            }
            pMember->m_nCharacterIndex = 1;
            return CSWSObject::ACTION_IN_PROGRESS;
        }
        nPathIndex++;
        if (nPathIndex >= 100)
        {
            nPathIndex = 0;
        }
    }
    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x00547440 GOG 0x00547560 Xbox 0x001D03A0
int CSWSCreature::WalkUpdateLocation_QuickWalk_FollowLeader_PathWaitDest(
    CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
    float& fDistance, int nMemberIndex)
{
    int nStartIndex = pMember->m_nFollowPathIndex;
    int nWaitIndex = pMember->m_nFormationPathIndex;
    int nPathIndex = nStartIndex;
    while (nPathIndex != pPaths->m_nCurrentPathData)
    {
        if (nPathIndex == nWaitIndex)
        {
            if (nWaitIndex == nStartIndex)
            {
                Vector vPath = pPaths->GetPathData(nStartIndex)->m_vPosition;
                Vector vFollow = vPath - pMember->m_vFollowPosition;
                Vector vFormation = vPath - pMember->m_vFormationPosition;
                if (vFollow * vFollow > vFormation * vFormation)
                {
                    pMember->m_nCharacterIndex = CSWPartyMemberData::FOLLOW_PATH;
                    return CSWSObject::ACTION_IN_PROGRESS;
                }
                return CSWSObject::ACTION_COMPLETE;
            }
            pMember->m_nCharacterIndex = CSWPartyMemberData::FOLLOW_PATH;
            return CSWSObject::ACTION_IN_PROGRESS;
        }
        nPathIndex++;
        if (nPathIndex >= 100)
        {
            nPathIndex = 0;
        }
    }
    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x00547520 GOG 0x00547640 Xbox 0x001D04A0
int CSWSCreature::WalkUpdateLocation_QuickWalk_FollowLeader_ToOffsetWaitDest(
    CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
    float& fDistance, int nMemberIndex)
{
    int nStartIndex = pMember->m_nFollowPathIndex;
    int nWaitIndex = pMember->m_nFormationPathIndex;
    int nPathIndex = nStartIndex;
    while (nPathIndex != pPaths->m_nCurrentPathData)
    {
        if (nPathIndex == nWaitIndex)
        {
            if (nWaitIndex == nStartIndex)
            {
                Vector vPath = pPaths->GetPathData(nStartIndex)->m_vPosition;
                Vector vFollow = vPath - pMember->m_vFollowPosition;
                Vector vFormation = vPath - pMember->m_vFormationPosition;
                if (vFollow * vFollow > vFormation * vFormation)
                {
                    pMember->m_nCharacterIndex = CSWPartyMemberData::MOVING_TO_OFFSET;
                    return CSWSObject::ACTION_IN_PROGRESS;
                }
                return CSWSObject::ACTION_COMPLETE;
            }
            pMember->m_nCharacterIndex = CSWPartyMemberData::MOVING_TO_OFFSET;
            return CSWSObject::ACTION_IN_PROGRESS;
        }
        nPathIndex++;
        if (nPathIndex >= 100)
        {
            nPathIndex = 0;
        }
    }
    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x00547600 GOG 0x00547720 Xbox 0x001D05A0
int CSWSCreature::WalkUpdateLocation_QuickWalk_FollowLeader_ToPathWaitDest(
    CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
    float& fDistance, int nMemberIndex)
{
    int nStartIndex = pMember->m_nFollowPathIndex;
    int nWaitIndex = pMember->m_nFormationPathIndex;
    int nPathIndex = nStartIndex;
    while (nPathIndex != pPaths->m_nCurrentPathData)
    {
        if (nPathIndex == nWaitIndex)
        {
            if (nWaitIndex == nStartIndex)
            {
                Vector vPath = pPaths->GetPathData(nStartIndex)->m_vPosition;
                Vector vFollow = vPath - pMember->m_vFollowPosition;
                Vector vFormation = vPath - pMember->m_vFormationPosition;
                if (vFollow * vFollow > vFormation * vFormation)
                {
                    pMember->m_nCharacterIndex = CSWPartyMemberData::MOVING_TO_PATH;
                    return CSWSObject::ACTION_IN_PROGRESS;
                }
                return CSWSObject::ACTION_COMPLETE;
            }
            pMember->m_nCharacterIndex = CSWPartyMemberData::MOVING_TO_PATH;
            return CSWSObject::ACTION_IN_PROGRESS;
        }
        nPathIndex++;
        if (nPathIndex >= 100)
        {
            nPathIndex = 0;
        }
    }
    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x005476E0 GOG 0x00547800 Xbox 0x001D06A0
int CSWSCreature::WalkUpdateLocation_QuickWalk_FollowLeader_TeleportForward(
    CSWPartyMemberData* pMember, CSWPartyFollowDataArray* pPaths,
    float& fDistance, int nMemberIndex)
{
    int nPathIndex = pMember->m_nFollowPathIndex;
    int nCurrentPath = pPaths->m_nCurrentPathData;
    pPaths->GetPathData(pMember->m_nFormationPathIndex);
    Vector vPosition = pPaths->GetPathData(nPathIndex)->m_vPosition;
    if (++nPathIndex >= 100)
    {
        nPathIndex = 0;
    }
    vPosition = pPaths->GetPathData(nPathIndex)->m_vPosition;
    CPathfindInformation* pPathfind = m_pcPathfindInformation;
    while (!GetArea()->TestSafeLocationPoint(vPosition, pPathfind) &&
        nPathIndex != nCurrentPath)
    {
        if (++nPathIndex >= 100)
        {
            nPathIndex = 0;
        }
        vPosition = pPaths->GetPathData(nPathIndex)->m_vPosition;
        pPathfind = m_pcPathfindInformation;
    }
    if (nPathIndex != nCurrentPath)
    {
        pMember->m_nFollowPathIndex = nPathIndex;
        pMember->m_vFollowPosition = vPosition;
        pMember->m_vLastPosition = vPosition;
        fDistance = 0.0f;
        pMember->m_nCharacterIndex = CSWPartyMemberData::MOVING_TO_PATH;
    }
    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x00547810 GOG 0x00547930 Xbox 0x001D07D0
float CSWSCreature::ComputeSpeedFactor(float fDistance, int nTime)
{
    float fSpeedFactor;
    float fFactor;
#ifndef _XBOX
    float fNewSpeedFactor;
#endif
    float fWalkDistance;
    float fDistanceScale;
    float fMaximumSpeedFactor;

    fWalkDistance = ComputeTotalWalkDistance();
    fDistanceScale = fDistance;
    fDistanceScale *= 1000.0f;
    fDistanceScale *= 0.0000005f;
    fSpeedFactor = 1.0f;

    if (fWalkDistance <= fDistanceScale)
    {
        fFactor = fWalkDistance / fDistanceScale;
#ifdef _XBOX
        if (fFactor >= 0.01f)
        {
            fSpeedFactor = sqrt(fFactor);
        }
        else
        {
            fSpeedFactor = 0.1f;
        }
        fSpeedFactor -= nTime * 0.001f;
#else
        if (fFactor >= 0.01f)
        {
            fNewSpeedFactor = sqrt(fFactor);
        }
        else
        {
            fNewSpeedFactor = 0.1f;
        }
        fSpeedFactor = fNewSpeedFactor - nTime * 0.001f;
#endif
    }

    if (m_fMovementRate <= 1.0f)
    {
        fMaximumSpeedFactor = nTime * 0.001f + m_fMovementRate;
        if (fSpeedFactor >= fMaximumSpeedFactor)
        {
            fSpeedFactor = fMaximumSpeedFactor;
        }
    }

    if (fSpeedFactor <= 0.1f)
    {
#ifdef _XBOX
        fSpeedFactor = 0.1f;
#else
        return 0.1f;
#endif
    }
    return fSpeedFactor;
}
// PC 0x005478D0 GOG 0x005479F0 Xbox 0x001D08A0
BOOL CSWSCreature::WalkUpdateLocationTestDistance(
    const Vector& vStart, const Vector& vEnd,
    Vector* pvHitPosition, OBJECT_ID* poidHitCreature)
{
    BOOL bCanWalk = TRUE;
    if (GetArea() != NULL)
    {
        OBJECT_ID oidOldTarget = m_pcPathfindInformation->m_oidMovingTo;
        m_pcPathfindInformation->m_oidMovingTo = CGameObjectArray::INVALIDOBJID;
        float fMinHeight;
        float fMaxHeight;
        if (vStart.m_fZ < vEnd.m_fZ)
        {
            fMinHeight = vStart.m_fZ;
            fMaxHeight = vEnd.m_fZ;
        }
        else
        {
            fMinHeight = vEnd.m_fZ;
            fMaxHeight = vStart.m_fZ;
        }
        fMinHeight -= NWSCREATURE_WALK_HEIGHT_MARGIN;
        float fHalfStep = m_pcPathfindInformation->m_fHeight;
        float fTop = fHalfStep + fMaxHeight + NWSCREATURE_WALK_HEIGHT_MARGIN;
        OBJECT_ID oidHitObject = OBJECT_INVALID;
        OBJECT_ID oidHitCreature = OBJECT_INVALID;
        CWalkHitInfo hitInfo;
        OBJECT_ID oidIgnore = m_pcPathfindInformation->m_oidIgnoreDoor;
        float fRadius = m_pcPathfindInformation->m_fPersonalSpace;
        BOOL bNoNonWalkPolys = GetArea()->NoNonWalkPolysDetailed(
            vStart, vEnd, fMinHeight, fTop,
            fRadius,
            oidIgnore, oidHitObject,
            TRUE, NULL, FALSE, &hitInfo, FALSE);
        if (!bNoNonWalkPolys || !GetArea()->NoCreaturesOnLine(
                vStart, vEnd, m_pcPathfindInformation, TRUE, FALSE,
                &oidHitCreature, TRUE, &hitInfo))
        {
            bCanWalk = FALSE;
            if (poidHitCreature != NULL)
                *poidHitCreature = oidHitCreature;
            if (pvHitPosition != NULL)
                *pvHitPosition = hitInfo.m_vHitPosition;
            if (oidHitCreature != OBJECT_INVALID)
            {
                CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()->
                    GetCreatureByGameObjectID(oidHitCreature);
                if (pCreature != NULL && BumpFriends(pCreature, vEnd, vStart))
                {
                    OBJECT_ID oidBlocker;
                    if (GetArea()->NoCreaturesOnLine(
                            vStart, vEnd, m_pcPathfindInformation, TRUE, FALSE,
                            &oidBlocker, FALSE, NULL) == TRUE)
                        bCanWalk = TRUE;
                }
            }
            else if (!bNoNonWalkPolys && oidHitObject != OBJECT_INVALID)
            {
                CSWSDoor* pDoor = g_pAppManager->GetServerExoApp()->
                    GetDoorByGameObjectID(oidHitObject);
                if (pDoor != NULL && pDoor->GetAnimation() == DOOR_ANIMATION_CLOSED)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PATH_BLOCKED;
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, oidHitObject, GetId(), CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                }
            }
        }
        m_pcPathfindInformation->m_oidMovingTo = oidOldTarget;
    }
    return bCanWalk;
}
// PC 0x00547BE0 GOG 0x00547D00 Xbox 0x001D0B40
unsigned long CSWSCreature::AIActionForceFollowObject(CSWSObjectActionNode* pAction)
{
    if (GetDead() || GetIsPCDying() || GetDeadTemp())
        return ACTION_FAILED;

    OBJECT_ID oidTarget;
    BOOL bRun;
    float fWait = NWSCREATURE_FORCE_FOLLOW_WAIT;
    Vector vOffset;
    BOOL bFollowing;
    Vector vLastPosition;

    EXOXBOXASSERT(pAction->m_nNumParams == 7);
    oidTarget = (OBJECT_ID)pAction->m_pParameter[0];
    bRun = (int)pAction->m_pParameter[1];
    vOffset.m_fX = *(float*)&pAction->m_pParameter[2];
    vOffset.m_fY = *(float*)&pAction->m_pParameter[3];
    bFollowing = (int)pAction->m_pParameter[4];
    vLastPosition.m_fX = *(float*)&pAction->m_pParameter[5];
    vLastPosition.m_fY = *(float*)&pAction->m_pParameter[6];

    EXOXBOXASSERT(vOffset.m_fX <= 100000.0f && vOffset.m_fX >= -100000.0f && vOffset.m_fY <= 100000.0f && vOffset.m_fY >= -100000.0f);
    CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pObject == NULL || pObject->AsSWSObject() == NULL)
        return ACTION_FAILED;

    Vector vLeaderPosition = g_pAppManager->GetClientExoApp()->GetSWParty()->m_vLeaderFollowPosition;
    NWSCREATUREAI_DEBUG_MARKER(vLeaderPosition)
    CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
    Vector vPosition = vLeaderPosition + pParty->m_qLeaderFacing * vOffset;
    AurDrawLine(vLeaderPosition + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), vPosition + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), 0);
    OBJECT_ID oidArea = pObject->AsSWSObject()->m_oidArea;
    Vector vDelta = vPosition - vLastPosition;

    if (!bFollowing)
    {
        bFollowing = vDelta * vDelta <=
            NWSCREATURE_FORCE_FOLLOW_POSITION_TOLERANCE *
            NWSCREATURE_FORCE_FOLLOW_POSITION_TOLERANCE;
        AddActionToFront(ACTION_FORCE_FOLLOW_OBJECT, ACTION_GROUP_NEW,
            ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_INTEGER, &bRun,
            ACTION_PARAM_FLOAT, &vOffset.m_fX, ACTION_PARAM_FLOAT, &vOffset.m_fY,
            ACTION_PARAM_INTEGER, &bFollowing, ACTION_PARAM_FLOAT, &vPosition.m_fX,
            ACTION_PARAM_FLOAT, &vPosition.m_fY,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        if (m_bInParty)
            fWait = NWSCREATURE_FORCE_FOLLOW_PARTY_WAIT;
        AddActionToFront(ACTION_WAIT, pAction->m_nGroupActionId,
            ACTION_PARAM_FLOAT, &fWait, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        AddMoveToPointActionToFront(pAction->m_nGroupActionId, vPosition,
            oidArea, oidTarget, bRun, 0.0f, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
            vOffset, 0, 0, FALSE);
        return ACTION_COMPLETE;
    }
    else
    {
        float fRange = g_pAppManager->GetClientExoApp()->GetSWParty()->GetFollowRange();
        if (vDelta * vDelta >= fRange * fRange)
        {
            bFollowing = FALSE;
            AddActionToFront(ACTION_FORCE_FOLLOW_OBJECT, ACTION_GROUP_NEW,
                ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_INTEGER, &bRun,
                ACTION_PARAM_FLOAT, &vOffset.m_fX, ACTION_PARAM_FLOAT, &vOffset.m_fY,
                ACTION_PARAM_INTEGER, &bFollowing, ACTION_PARAM_FLOAT, &vPosition.m_fX,
                ACTION_PARAM_FLOAT, &vPosition.m_fY,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            if (m_bInParty)
                fWait = NWSCREATURE_FORCE_FOLLOW_PARTY_WAIT;
            AddActionToFront(ACTION_WAIT, pAction->m_nGroupActionId,
                ACTION_PARAM_FLOAT, &fWait, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL);
            AddMoveToPointActionToFront(pAction->m_nGroupActionId, vPosition,
                oidArea, oidTarget, bRun, 0.0f, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
                vOffset, 0, 0, FALSE);
            return ACTION_COMPLETE;
        }
    }
    return ACTION_IN_PROGRESS;
}
// PC 0x005480C0 GOG 0x005481E0 Xbox 0x001D1070
unsigned long CSWSCreature::AIActionCheckForceFollowObject(CSWSObjectActionNode* pAction)
{
#ifdef _XBOX
    Vector vPosition = m_vPosition;
    OBJECT_ID oidTarget = (unsigned long)pAction->m_pParameter[0];
    Vector vDestination;
    BOOL bRun = (int)pAction->m_pParameter[1];
    BOOL bStarted = FALSE;
    memcpy(&vDestination.m_fX, &pAction->m_pParameter[2], sizeof(float));
    memcpy(&vDestination.m_fY, &pAction->m_pParameter[3], sizeof(float));
#else
    Vector vPosition = m_vPosition;
    OBJECT_ID oidTarget = (OBJECT_ID)pAction->m_pParameter[0];
    BOOL bRun = (int)pAction->m_pParameter[1];
    Vector vDestination;
    memcpy(&vDestination.m_fX, &pAction->m_pParameter[2], sizeof(float));
    memcpy(&vDestination.m_fY, &pAction->m_pParameter[3], sizeof(float));
    BOOL bStarted = FALSE;
#endif

    EXOXBOXASSERT(vDestination.m_fX <= 100000.0f && vDestination.m_fX >= -100000.0f && vDestination.m_fY <= 100000.0f && vDestination.m_fY >= -100000.0f);
    AddActionToFront(ACTION_CHECK_FORCE_FOLLOW_OBJECT, ACTION_GROUP_NEW,
        ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_INTEGER, &bRun,
        ACTION_PARAM_FLOAT, &vDestination.m_fX,
        ACTION_PARAM_FLOAT, &vDestination.m_fY,
        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
        0, NULL, 0, NULL, 0, NULL);
    AddActionToFront(ACTION_FORCE_FOLLOW_OBJECT, ACTION_GROUP_NEW,
        ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_INTEGER, &bRun,
        ACTION_PARAM_FLOAT, &vDestination.m_fX,
        ACTION_PARAM_FLOAT, &vDestination.m_fY,
        ACTION_PARAM_INTEGER, &bStarted,
        ACTION_PARAM_FLOAT, &vPosition.m_fX,
        ACTION_PARAM_FLOAT, &vPosition.m_fY,
        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);

    return ACTION_COMPLETE;
}
// PC 0x005481D0 GOG 0x005482F0 Xbox 0x001D11B0
unsigned long CSWSCreature::AIActionOrientCamera(CSWSObjectActionNode* pAction)
{
    int nX;
    int nY;
    int nZ;

    int nUpdateMask = (int)pAction->m_pParameter[0];
    nX = (int)pAction->m_pParameter[1];
    nY = (int)pAction->m_pParameter[2];
    nZ = (int)pAction->m_pParameter[3];
    int nMode = (int)pAction->m_pParameter[4];
    CSWSPlayer* pPlayer =
        g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(m_nId);

    if (pPlayer != NULL)
    {
        CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
        if (pMessage != NULL)
        {
            pMessage->SendServerToPlayerCamera_ChangeLocation(
                pPlayer, nUpdateMask, *(float*)&nX, *(float*)&nY,
                *(float*)&nZ, nMode);
        }
    }

    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x00548240 GOG 0x00548360 Xbox 0x001D1220
unsigned long CSWSCreature::AIActionDropItem(CSWSObjectActionNode* pAction)
{
    CItemRepository* pRepository = NULL;
    Vector vPosition;
    BOOL bItemOwned = FALSE;

    ActivityManager(ACTIVITY_ACTION_OBJECT_INTERACTION);

    OBJECT_ID oidItem = (OBJECT_ID)pAction->m_pParameter[0];
    float fX;
    float fY;
    float fZ;
    memcpy(&fX, &pAction->m_pParameter[1], sizeof(float));
    memcpy(&fY, &pAction->m_pParameter[2], sizeof(float));
    memcpy(&fZ, &pAction->m_pParameter[3], sizeof(float));
    BOOL bGold = (int)pAction->m_pParameter[4];
    vPosition = Vector(fX, fY, fZ);

    CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
    CSWSPlayer* pPlayer =
        g_pAppManager->GetServerExoApp()->GetExoAppInternal()->GetClientObjectByObjectId(m_nId);

    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE)
    {
        if (pMessage != NULL && pPlayer != NULL)
            pMessage->SendServerToPlayerInventory_DropCancel(pPlayer->m_nPlayerId, oidItem);
        m_bFacingAndAnimationDone = FALSE;
        return ACTION_FAILED;
    }

    CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem != NULL)
    {
        if (pItem->GetPossessor() == GetId())
        {
            bItemOwned = TRUE;
            pRepository = GetItemRepository(TRUE);
        }
        else
        {
            CSWSItem* pContainer = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(
                pItem->GetPossessor());
            if (pContainer != NULL)
            {
                if (pContainer->GetPossessor() == GetId())
                {
                    pRepository = pContainer->m_pItemRepository;
                    bItemOwned = TRUE;
                }
                else
                {
                    if (pMessage != NULL && pPlayer != NULL)
                        pMessage->SendServerToPlayerInventory_DropCancel(pPlayer->m_nPlayerId, oidItem);
                    m_bFacingAndAnimationDone = FALSE;
                    return ACTION_FAILED;
                }
            }
            else
            {
                if (pMessage != NULL && pPlayer != NULL)
                    pMessage->SendServerToPlayerInventory_DropCancel(pPlayer->m_nPlayerId, oidItem);
                m_bFacingAndAnimationDone = FALSE;
                return ACTION_FAILED;
            }
        }
    }

    Vector vDifference = m_vPosition - vPosition;
    float fDistanceSquared = vDifference * vDifference;
    if (fDistanceSquared > NWSCREATURE_DROP_ITEM_DISTANCE_SQUARED)
    {
        BOOL bRun;
        if (fDistanceSquared >= NWSCREATURE_DROP_ITEM_RUN_DISTANCE_SQUARED)
            bRun = TRUE;
        AddActionToFront(ACTION_DROP_ITEM, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidItem, ACTION_PARAM_FLOAT, &fX,
            ACTION_PARAM_FLOAT, &fY, ACTION_PARAM_FLOAT, &fZ,
            ACTION_PARAM_INTEGER, &bGold, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_CHANGE_FACING_POINT, pAction->m_nGroupActionId,
            ACTION_PARAM_FLOAT, &vPosition.m_fX, ACTION_PARAM_FLOAT, &vPosition.m_fY,
            ACTION_PARAM_FLOAT, &vPosition.m_fZ, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        vDifference = normalize(m_vPosition - vPosition);
        vPosition = vPosition + vDifference * 1.0f;
        AddMoveToPointActionToFront(pAction->m_nGroupActionId, vPosition, m_oidArea,
            OBJECT_INVALID, bRun, 0.0f, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
            Vector(0.0f, 0.0f, 0.0f), 0, 0, FALSE);
        return ACTION_COMPLETE;
    }

    if (!m_bFacingAndAnimationDone)
    {
        BOOL bWait = TRUE;
        float fSpeed = 1.0f;
        float fDuration = 1.5f;
        int nAnimation = vPosition.m_fZ > 1.0f ?
            CREATURE_ANIMATION_LOOPING_GET_MID : CREATURE_ANIMATION_LOOPING_GET_LOW;
        AddActionToFront(ACTION_DROP_ITEM, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidItem, ACTION_PARAM_FLOAT, &fX,
            ACTION_PARAM_FLOAT, &fY, ACTION_PARAM_FLOAT, &fZ,
            ACTION_PARAM_INTEGER, &bGold, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_PLAY_ANIMATION, pAction->m_nGroupActionId,
            ACTION_PARAM_INTEGER, &nAnimation, ACTION_PARAM_FLOAT, &fSpeed,
            ACTION_PARAM_FLOAT, &fDuration, ACTION_PARAM_INTEGER, &bWait,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_CHANGE_FACING_POINT, pAction->m_nGroupActionId,
            ACTION_PARAM_FLOAT, &vPosition.m_fX, ACTION_PARAM_FLOAT, &vPosition.m_fY,
            ACTION_PARAM_FLOAT, &vPosition.m_fZ, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        m_bFacingAndAnimationDone = TRUE;
        return ACTION_COMPLETE;
    }

    m_bFacingAndAnimationDone = FALSE;
    if (pRepository != NULL)
    {
        if (bItemOwned == TRUE && !bGold)
        {
            if (pItem->m_pItemRepository != NULL && pPlayer->m_pContainerGUI != NULL &&
                pPlayer->m_pContainerGUI->m_oidContainer == pItem->GetId())
                pItem->CloseInventory(GetId());
            if (RemoveItem(pItem, TRUE, TRUE, NULL) == TRUE)
            {
                pItem->AddToArea(GetArea(), fX, fY, fZ);
                if (pPlayer != NULL && pMessage != NULL)
                    pMessage->SendServerToPlayerInventory_Drop(pPlayer->m_nPlayerId, pItem->GetId());
                return ACTION_COMPLETE;
            }
        }
        if (bGold == TRUE)
        {
            RemoveGold(pItem->m_nStackSize);
            pItem->SetPossessor(OBJECT_INVALID, FALSE, FALSE, OBJECT_INVALID);
            pItem->AddToArea(GetArea(), fX, fY, fZ);
            if (pPlayer != NULL && pMessage != NULL)
                pMessage->SendServerToPlayerInventory_Drop(pPlayer->m_nPlayerId, pItem->GetId());
            return ACTION_COMPLETE;
        }
    }
    if (pMessage != NULL && pPlayer != NULL)
        pMessage->SendServerToPlayerInventory_DropCancel(pPlayer->m_nPlayerId, oidItem);
    return ACTION_FAILED;
}
// PC 0x00548840 GOG 0x00548960 Xbox 0x001D1880
unsigned char CSWSCreature::CanUnEquipWeapon(CSWSItem* pItem)
{

    CSWSItem* pRightItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND);
    CSWSItem* pLeftItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND);

    if (pRightItem != NULL && pRightItem->GetId() == pItem->GetId() &&
        pLeftItem != NULL &&
        g_pRules->m_pBaseItemArray->GetBaseItem(pLeftItem->GetBaseItemType())
                ->m_nWeaponType != 0)
    {
        CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(
            m_nId);
        if (pPlayer != NULL)
        {
            pPlayer->m_pInventoryGUI->m_pLastUpdateObject->m_oidSlot[4] =
                OBJECT_INVALID;
            pPlayer->m_pInventoryGUI->m_pLastUpdateObject->m_oidSlot[5] =
                OBJECT_INVALID;
        }
        return CAN_UNEQUIP_MOVE_LEFT_HAND;
    }

    return CAN_UNEQUIP;
}
// PC 0x005488D0 GOG 0x005489F0 Xbox 0x001D1910
unsigned char CSWSCreature::CanUnEquipWeapon2(CSWSItem* pItem)
{
    CSWSItem* pRightItem;
    CSWSItem* pLeftItem;
    CSWSPlayer* pPlayer;

    pRightItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_RIGHTHAND2);
    pLeftItem = m_pInventory->GetItemInSlot(INVENTORY_SLOT_LEFTHAND2);

    if (pRightItem != NULL && pRightItem->GetId() == pItem->GetId() &&
        pLeftItem != NULL &&
        g_pRules->m_pBaseItemArray->GetBaseItem(pLeftItem->GetBaseItemType())
                ->m_nWeaponType != 0)
    {
        pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(
            m_nId);
        if (pPlayer != NULL)
        {
            pPlayer->m_pInventoryGUI->m_pLastUpdateObject->m_oidSlot[15] =
                OBJECT_INVALID;
            pPlayer->m_pInventoryGUI->m_pLastUpdateObject->m_oidSlot[16] =
                OBJECT_INVALID;
        }
        return CAN_UNEQUIP_MOVE_LEFT_HAND2;
    }

    return CAN_UNEQUIP;
}
// PC 0x00548960 GOG 0x00548A80 Xbox 0x001D19A0
unsigned long CSWSCreature::AIActionUnequipItem(CSWSObjectActionNode* pAction)
{
    OBJECT_ID oidItem;
    OBJECT_ID oidTarget;
    BOOL bInstant;
    CSWSPlayer* pPlayer;

    ActivityManager(ACTIVITY_ACTION_OBJECT_INTERACTION);

    oidItem = (OBJECT_ID)pAction->m_pParameter[0];
    oidTarget = (OBJECT_ID)pAction->m_pParameter[1];
    bInstant = (int)pAction->m_pParameter[2];
    BOOL bInstantSwitch = (int)pAction->m_pParameter[3];
    BOOL bMerge = (int)pAction->m_pParameter[4];

    if (!GetDead() && !GetIsPCDying() && !GetDeadTemp())
    {
        if (RunUnequip(oidItem, oidTarget, bMerge, NULL, bInstant, bInstantSwitch) == TRUE)
        {
            return CSWSObject::ACTION_COMPLETE;
        }
    }

    pPlayer =
        g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
    CSWSMessage* pMessage = g_pAppManager->GetServerExoApp()->GetSWSMessage();
    if (pPlayer != NULL && pMessage != NULL)
    {
        pMessage->SendServerToPlayerInventory_UnequipCancel(
            pPlayer->m_nPlayerId, oidItem);
    }

    return CSWSObject::ACTION_FAILED;
}
// PC 0x00548A30 GOG 0x00548B50 Xbox 0x001D1A70
unsigned long CSWSCreature::AIActionWaitForEndOfRound(CSWSObjectActionNode*)
{
    if ((this)->GetDead() == TRUE ||
        (this)->GetIsPCDying() == TRUE ||
        GetDeadTemp() == TRUE)
    {
        return CSWSObject::ACTION_FAILED;
    }

    if (m_pcCombatRound->m_bRoundStarted != TRUE ||
        m_pcCombatRound->GetSpellActionPending())
    {
        return CSWSObject::ACTION_COMPLETE;
    }

    return CSWSObject::ACTION_IN_PROGRESS;
}
// PC 0x00548AA0 GOG 0x00548BC0 Xbox 0x001D1AE0
CSWSFaction* CSWSCreature::GetFaction()
{
    CFactionManager* pFactionManager;

#ifdef _XBOX
    CServerExoAppInternal* pInternal =
        g_pAppManager->GetServerExoApp()->m_pcExoAppInternal;
    EXOXBOXASSERT(pInternal);
    pFactionManager = pInternal->m_pFactionManager;
    EXOXBOXASSERT(pFactionManager);
#else
    pFactionManager =
        g_pAppManager->GetServerExoApp()->m_pcExoAppInternal->m_pFactionManager;
#endif
    return pFactionManager->GetFaction(m_pStats->m_nFactionId);
}
// PC 0x00548AD0 GOG 0x00548BF0 Xbox 0x001D1B20
int CSWSCreature::GetCreatureReputation(OBJECT_ID oidCreature, int nFaction)
{
    int nFaction1;
    int nFaction2;
    CSWSCreature* pCreature;
    CServerExoApp* pServer;

    nFaction1 = m_pStats->m_nFactionId;
    pServer = g_pAppManager->GetServerExoApp();
    nFaction2 = nFaction;
    pCreature = pServer->GetCreatureByGameObjectID(oidCreature);
    if (m_bInParty)
    {
        if (pCreature != NULL && pCreature->m_bInParty)
        {
            return REPUTATION_MAX;
        }
    }
    if (m_bInParty)
    {
        nFaction1 = 0;
    }
    if (pCreature != NULL && pCreature->m_bInParty)
    {
        nFaction2 = 0;
    }
#ifdef _XBOX
    CServerExoAppInternal* pInternal = g_pAppManager->GetServerExoApp()->m_pcExoAppInternal;
    EXOXBOXASSERT(pInternal);
    return pInternal->m_pFactionManager
#else
    return g_pAppManager->m_pServerExoApp->m_pcExoAppInternal->m_pFactionManager
#endif
        ->GetNPCFactionReputation(nFaction2, nFaction1);
}
// PC 0x00548B50 GOG 0x00548C70 Xbox 0x001D1BB0
void CSWSCreature::AdjustReputation(int nFaction, int nAdjustment)
{
    CFactionManager* pFactionManager;

#ifdef _XBOX
    CServerExoAppInternal* pInternal =
        g_pAppManager->GetServerExoApp()->m_pcExoAppInternal;
    EXOXBOXASSERT(pInternal);
    pFactionManager = pInternal->m_pFactionManager;
    EXOXBOXASSERT(pFactionManager);
#else
    pFactionManager =
        g_pAppManager->GetServerExoApp()->m_pcExoAppInternal->m_pFactionManager;
#endif
    if (pFactionManager->GetIsNPCFaction(nFaction))
    {
        int nFactionId = m_pStats->m_nFactionId;
        int nReputation = pFactionManager->GetNPCFactionReputation(
            nFactionId, nFaction);
        if (m_pStats->m_nFactionId != nFaction)
        {
            pFactionManager->SetNPCFactionReputation(
                m_pStats->m_nFactionId, nFaction, nReputation + nAdjustment);
        }
    }
}

extern BOOL g_bRunSubAreaScripts;
// PC 0x00548BB0 GOG 0x00548CD0 Xbox 0x001D1DB0
unsigned long CSWSCreature::AIActionPickPocket(CSWSObjectActionNode*)
{
    return CSWSObject::ACTION_FAILED;
}
// PC 0x00548BB0 GOG 0x00548CD0 Xbox 0x001D1DB0
unsigned long CSWSCreature::AIActionAnimalEmpathy(CSWSObjectActionNode*)
{
    return CSWSObject::ACTION_FAILED;
}
// PC 0x00548BB0 GOG 0x00548CD0 Xbox 0x001D1DB0
unsigned long CSWSCreature::AIActionTaunt(CSWSObjectActionNode*)
{
    return CSWSObject::ACTION_FAILED;
}
// PC 0x00548BC0 GOG 0x00548CE0 Xbox 0x001D1C20
unsigned long CSWSCreature::AIActionRest(CSWSObjectActionNode*)
{
    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x00548BD0 GOG 0x00548CF0 Xbox 0x001D1C30
unsigned long CSWSCreature::AIActionAppear(CSWSObjectActionNode*)
{
    CServerExoApp* pServerApp;
    unsigned long nDay;
    unsigned long nTime;
    unsigned long nElapsedDays;
    unsigned long nElapsedTime;

    pServerApp = g_pAppManager->GetServerExoApp();
    pServerApp->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    pServerApp = g_pAppManager->GetServerExoApp();
    pServerApp->GetWorldTimer()->SubtractWorldTimes(
        nDay, nTime, m_nStartActionCalendarDay, m_nStartActionTimeOfDay, &nElapsedDays, &nElapsedTime);
    if (nElapsedTime < APPEAR_ANIMATION_DURATION)
    {
        m_fAnimSpeed = 1.0f;
        SetAnimation(CREATURE_ANIMATION_APPEAR);
        return CSWSObject::ACTION_IN_PROGRESS;
    }

    if (AsSWSCreature() != NULL)
    {
        m_fAnimSpeed = 1.0f;
        SetAnimation(CREATURE_ANIMATION_COMBAT_READY);
    }
    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x00548C90 GOG 0x00548DB0 Xbox 0x001D1CF0
unsigned long CSWSCreature::AIActionDisappear(CSWSObjectActionNode*)
{
    CServerExoApp* pServerApp;
    unsigned long nDay;
    unsigned long nTime;
    unsigned long nElapsedDays;
    unsigned long nElapsedTime;

    pServerApp = g_pAppManager->GetServerExoApp();
    pServerApp->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    pServerApp = g_pAppManager->GetServerExoApp();
    pServerApp->GetWorldTimer()->SubtractWorldTimes(
        nDay, nTime, m_nStartActionCalendarDay, m_nStartActionTimeOfDay, &nElapsedDays, &nElapsedTime);
    if (nElapsedTime < DISAPPEAR_ANIMATION_DURATION)
    {
        m_fAnimSpeed = 1.0f;
        SetAnimation(CREATURE_ANIMATION_DISAPPEAR);
        return CSWSObject::ACTION_IN_PROGRESS;
    }

    if (AsSWSCreature() != NULL)
    {
        m_fAnimSpeed = 1.0f;
        SetAnimation(CREATURE_ANIMATION_COMBAT_READY);
    }
    return CSWSObject::ACTION_COMPLETE;
}
// PC 0x00548D50 GOG 0x00548E70 Xbox 0x001D1DC0
unsigned long CSWSCreature::AIActionCounterSpell(CSWSObjectActionNode* pAction)
{
    OBJECT_ID oidTarget;
    float fRange;
    BOOL bRun;
    BOOL bCheckRange;
    Vector vTarget;
    if ((GetDead() == TRUE && GetIsPCDying() == TRUE) || GetDeadTemp() == TRUE)
        return ACTION_FAILED;

    ActivityManager(ACTIVITY_ACTION_COUNTERSPELL);
    oidTarget = (OBJECT_ID)pAction->m_pParameter[0];
    CSWSCreature* pTarget =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidTarget);
    if (pTarget == NULL || pTarget->GetDead() || pTarget->GetIsPCDying() ||
        pTarget->GetDeadTemp())
        return ACTION_FAILED;

    CSWSArea* pArea = pTarget->GetArea();
    if (pArea != NULL)
    {
        vTarget = pTarget->m_vPosition;
        fRange = g_pRules->m_afPrimaryRange[CSWRules::RANGE_LONG];
        bRun = TRUE;
        bCheckRange = TRUE;
        Vector vDelta = m_vPosition - vTarget;
        if (pArea->GetId() == GetArea()->GetId() &&
            !(vDelta.m_fX * vDelta.m_fX + vDelta.m_fY * vDelta.m_fY +
                vDelta.m_fZ * vDelta.m_fZ > fRange * fRange))
        {
            BroadcastCombatStateToParty(oidTarget);
            ResolveInitiative();
            SetCombatMode(SWSOBJECT_COMBAT_MODE_COUNTERSPELL);
            if (m_oidCounterSpellTarget != oidTarget)
                m_oidCounterSpellTarget = oidTarget;
            if (GetLockOrientationToObject() != oidTarget)
                SetLockOrientationToObject(oidTarget, FALSE);
            return ACTION_IN_PROGRESS;
        }
        if (!(m_nAIState & AI_STATE_CAN_MOVE))
        {
            SendFeedbackMessage(FEEDBACK_CANNOT_MOVE, NULL);
            return ACTION_FAILED;
        }
        AddActionToFront(ACTION_COUNTER_SPELL, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_CHECK_MOVE_TO_OBJECT_RADIUS, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, ACTION_PARAM_INTEGER, &bRun,
            ACTION_PARAM_FLOAT, &fRange, ACTION_PARAM_FLOAT, &fRange,
            ACTION_PARAM_INTEGER, &bCheckRange, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
        AddMoveToPointActionToFront(pAction->m_nGroupActionId, vTarget, pArea->GetId(),
            oidTarget, bRun, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
            Vector(), 0, 0, FALSE);
        AddPathfindingWaitActionToFront(pAction->m_nGroupActionId);
        return ACTION_COMPLETE;
    }
    return ACTION_IN_PROGRESS;
}
// PC 0x00549080 GOG 0x005491A0 Xbox 0x001D2130
unsigned long CSWSCreature::AIActionStanceTotalDefense(CSWSObjectActionNode* pNode)
{
    m_nAttackMovementTimer = ATTACK_MOVEMENT_TIMEOUT;
    if (GetInParty())
    {
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        int nMember = pClient->GetSWParty()->GetIndex(pClient->ServerToClientObjectId(GetId()));
        if (nMember >= 0)
        {
            CSWParty* pParty = pClient->GetSWParty();
            pParty->m_aPartyMemberData[nMember].SetCombatMessage(
                CSWPartyMemberData::COMBAT_MESSAGE_ENGAGED);
        }
    }
    BOOL bDeadTemp = GetDeadTemp();
    if (GetDead() || bDeadTemp)
    {
        CancelAllCombatModes(1);
        return CSWSObject::ACTION_FAILED;
    }
    if (m_pcCombatRound == NULL)
    {
        CancelAllCombatModes(1);
        return CSWSObject::ACTION_FAILED;
    }
    if (g_pAppManager->GetServerExoApp()->GetPauseState(
            CServerExoAppInternal::PAUSE_TYPE_COMBAT_MASK) ||
        m_pcCombatRound->m_bRoundPaused)
    {
        return CSWSObject::ACTION_IN_PROGRESS;
    }
    OBJECT_ID oidTarget = (OBJECT_ID)pNode->m_pParameter[0];
    if (m_nTotalDefenseStartDay == 0 && m_nTotalDefenseStartTime == 0)
    {
        SetAnimation(CREATURE_ANIMATION_COMBAT_READY);
        SetAttemptedAttackTarget(oidTarget);
        SetLockOrientationToObject(oidTarget, FALSE);
        ActivityManager(ACTIVITY_ACTION_COUNTERSPELL);
    }
    if (m_nCurrentStance != 0)
    {
        m_nCurrentStance = 0;
    }
    if (!m_pcCombatRound->m_bRoundStarted)
    {
        BOOL bEngaged = GetCombatRound()->ResolveEngagedState(oidTarget);
        BOOL bMaster = GetCombatRound()->ResolveMasterState(oidTarget, bEngaged);
        if (bEngaged)
        {
            if (bMaster)
            {
                g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(
                    (unsigned long*)&m_nTotalDefenseStartDay, (unsigned long*)&m_nTotalDefenseStartTime);
                GetCombatRound()->StartCombatRound(oidTarget, bEngaged, bMaster, 0, FALSE);
                CSWSCreature* pTarget =
                    g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidTarget);
                if (pTarget != NULL)
                {
                    pTarget->m_pcCombatRound->StartCombatRound(GetId(), bEngaged, FALSE, 0, FALSE);
                    pTarget->m_bResolveInitiative = TRUE;
                }
            }
        }
        else
        {
            g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(
                (unsigned long*)&m_nTotalDefenseStartDay, (unsigned long*)&m_nTotalDefenseStartTime);
            GetCombatRound()->StartCombatRound(oidTarget, bEngaged, bMaster, 0, FALSE);
        }
    }
    if (!m_pcCombatRound->m_bRoundStarted)
    {
        return CSWSObject::ACTION_IN_PROGRESS;
    }
    unsigned long nDay, nTime;
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    unsigned long nElapsedDays, nElapsedTime;
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->SubtractWorldTimes(
        nDay, nTime, m_nTotalDefenseStartDay, m_nTotalDefenseStartTime, &nElapsedDays, &nElapsedTime);
    if (nElapsedTime >= 1500)
    {
        m_nTotalDefenseStartTime = 0;
        m_nCurrentStance = -1;
        m_nTotalDefenseStartDay = 0;
        return CSWSObject::ACTION_COMPLETE;
    }
    return CSWSObject::ACTION_IN_PROGRESS;
}
// PC 0x00549350 GOG 0x00549470 Xbox 0x001D2410
BOOL CSWSCreature::CheckItemAlignmentRestrictions(CSWSItem* pItem)
{
    if (!pItem->GetPropertyByTypeExists(
            CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_ALIGNMENT_GROUP))
    {
        return TRUE;
    }
    if (m_pStats->HasFeat(CSWFeat::FEAT_PROFICIENCY_ALL))
    {
        return TRUE;
    }

    short nAlignment = m_pStats->m_nAlignmentGoodEvil;
    for (int i = 0; i < pItem->m_nPassiveProperties; i++)
    {
        CSWItemProperty* pProperty = pItem->GetPassiveProperty(i);
        if (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
            (pItem->m_nUpgrades & (1 << pProperty->m_nUpgradeType)))
        {
            if (pItem->GetPassiveProperty(i)->m_nPropertyName ==
                CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_ALIGNMENT_GROUP)
            {
                switch (pItem->GetPassiveProperty(i)->m_nSubtype)
                {
                case 0:
                    return TRUE;
                case 1:
                    if (nAlignment < 60 && nAlignment > 40)
                        return TRUE;
                    break;
                case 2:
                    if (nAlignment >= 60)
                        return TRUE;
                    break;
                case 3:
                    if (nAlignment <= 40)
                        return TRUE;
                    break;
                case 4:
                    if (nAlignment == 0)
                        return TRUE;
                    break;
                case 5:
                    if (nAlignment == 100)
                        return TRUE;
                    break;
                }
            }
        }
    }
    return FALSE;
}
// PC 0x00549450 GOG 0x00549570 Xbox 0x001D2510
BOOL CSWSCreature::CheckItemRaceRestrictions(CSWSItem* pItem, BOOL bEnforceRace)
{
    BOOL bCheckDroidOrHuman = TRUE;
    if (pItem->GetPropertyByTypeExists(
            CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM))
    {
        CSWItemProperty* pProperty = NULL;
        pItem->GetPropertyByType(&pProperty,
                                 CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM,
                                 0x81);
        if (pProperty != NULL)
        {
            bCheckDroidOrHuman = FALSE;
        }
    }

    unsigned char nDroidOrHuman = pItem->GetBaseItem()->m_nDroidOrHuman;
    if (nDroidOrHuman != 0 && bCheckDroidOrHuman)
    {
        switch (nDroidOrHuman)
        {
        case 1:
            if (m_pStats->m_nRace != CSWRace::CRACE_HUMAN)
            {
                return bEnforceRace == FALSE;
            }
            break;
        case 2:
            if (m_pStats->m_nRace != CSWRace::CRACE_DROID)
            {
                return bEnforceRace == FALSE;
            }
            break;
        default:
            return FALSE;
        }
    }

    unsigned char nSubrace = m_pStats->m_nSubraceIndex;
    if (pItem->GetBaseItem()->m_nDenySubrace & (1 << nSubrace))
    {
        return FALSE;
    }

    if (!pItem->GetPropertyByTypeExists(
            CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_RACIAL_TYPE) &&
        !pItem->GetPropertyByTypeExists(
            CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_SUBRACE))
    {
        return TRUE;
    }

    for (int i = 0; i < pItem->m_nPassiveProperties; i++)
    {
        CSWItemProperty* pProperty = pItem->GetPassiveProperty(i);
        if (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
            (pItem->m_nUpgrades & (1 << pProperty->m_nUpgradeType)))
        {
            if (pItem->GetPassiveProperty(i)->m_nPropertyName ==
                CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_RACIAL_TYPE)
            {
                unsigned short nRaceRestriction =
                    pItem->GetPassiveProperty(i)->m_nSubtype;
                EXOLOG("Checking for property %d, subtype %d\n",
                       CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_RACIAL_TYPE, nRaceRestriction);
                unsigned short nRace = m_pStats->m_nRace;
                if (nRace == pItem->GetPassiveProperty(i)->m_nSubtype)
                {
                    return TRUE;
                }
            }
        }
        pProperty = pItem->GetPassiveProperty(i);
        if (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
            (pItem->m_nUpgrades & (1 << pProperty->m_nUpgradeType)))
        {
            if (pItem->GetPassiveProperty(i)->m_nPropertyName ==
                CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_SUBRACE)
            {
                unsigned short nSubraceRestriction =
                    pItem->GetPassiveProperty(i)->m_nSubtype;
                EXOLOG("Checking for property %d, subtype %d\n",
                       CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_SUBRACE, nSubraceRestriction);
                if (m_pStats->m_nRace != CSWRace::CRACE_DROID)
                {
                    unsigned char nSubrace = m_pStats->m_nSubraceIndex;
                    if (nSubrace == pItem->GetPassiveProperty(i)->m_nSubtype)
                    {
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}
// PC 0x00549630 GOG 0x00549750 Xbox 0x001D26F0
BOOL CSWSCreature::CheckItemFeatRestrictions(CSWSItem* pItem)
{
    if (!pItem->GetPropertyByTypeExists(CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_FEAT))
    {
        return TRUE;
    }
    if (m_pStats->HasFeat(CSWFeat::FEAT_PROFICIENCY_ALL))
    {
        return TRUE;
    }

    for (int i = 0; i < pItem->m_nPassiveProperties; i++)
    {
        CSWItemProperty* pProperty = pItem->GetPassiveProperty(i);
        if (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
            (pItem->m_nUpgrades & (1 << pProperty->m_nUpgradeType)))
        {
            if (pItem->GetPassiveProperty(i)->m_nPropertyName == CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_FEAT)
            {
                unsigned short nFeat = pItem->GetPassiveProperty(i)->m_nSubtype;
                if (m_pStats->GetFeatRemainingUses(nFeat) <= 0)
                {
                    return FALSE;
                }
            }
        }
    }
    return TRUE;
}
// PC 0x005496E0 GOG 0x00549800 Xbox 0x001D27A0
BOOL CSWSCreature::CheckItemGenderRestrictions(CSWSItem* pItem)
{
    if (!pItem->GetPropertyByTypeExists(
            CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_GENDER))
    {
        return TRUE;
    }

    for (int i = 0; i < pItem->m_nPassiveProperties; i++)
    {
        CSWItemProperty* pProperty = pItem->GetPassiveProperty(i);
        if (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
            (pItem->m_nUpgrades & (1 << pProperty->m_nUpgradeType)))
        {
            if (pItem->GetPassiveProperty(i)->m_nPropertyName ==
                CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_GENDER)
            {
                int nGender = pItem->GetPassiveProperty(i)->m_nSubtype;
                int nMyGender = GetGender();
                if (nGender != nMyGender &&
                    ((nGender != 0 && nGender != 1) || nMyGender != 2))
                {
                    return FALSE;
                }
            }
        }
    }
    return TRUE;
}
// PC 0x00549790 GOG 0x005498B0 Xbox 0x001D2850
BOOL CSWSCreature::CheckItemPCRestrictions(CSWSItem* pItem)
{
    CExoString sExpectedTag;

    if (!pItem->GetPropertyByTypeExists(
            CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_PC))
    {
        return TRUE;
    }
    unsigned char bAllowed = 0;
    int nRestrictions = 0;
    if (pItem->m_nPassiveProperties > 0)
    {
        for (int i = 0; i < pItem->m_nPassiveProperties; i++)
        {
            CSWItemProperty* pProperty = pItem->GetPassiveProperty(i);
            if (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                (pItem->m_nUpgrades & (1 << pProperty->m_nUpgradeType)))
            {
                if (pItem->GetPassiveProperty(i)->m_nPropertyName ==
                    CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_PC)
                {
                    nRestrictions++;
                    CSWItemProperty* pRestriction = pItem->GetPassiveProperty(i);
                    int nSubtype = pRestriction->m_nSubtype;
                    if (nSubtype == 0)
                    {
                        if (m_bPlayerCreated)
                        {
                            bAllowed = 1;
                        }
                    }
                    else
                    {
                        g_pRules->Get2DArrays()->GetIPRPPC()->GetCExoStringEntry(
                            nSubtype, "ExpectedTag", &sExpectedTag);
                        if (stricmp(sExpectedTag.CStr(), m_sTag.CStr()) == 0)
                        {
                            bAllowed = 1;
                        }
                    }
                }
            }
        }
    }
    if (nRestrictions > 0)
    {
        if (!bAllowed)
        {
            return FALSE;
        }
        return TRUE;
    }
    return TRUE;
}
// PC 0x00549930 GOG 0x00549A50 Xbox 0x001D29A0
BOOL CSWSCreature::CheckItemAttributeRestrictions(CSWSItem* pItem)
{
    if (pItem->GetPropertyByTypeExists(
            CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_ATTRIBUTE))
    {
        for (int i = 0; i < pItem->m_nPassiveProperties; i++)
        {
            CSWItemProperty* pProperty = pItem->GetPassiveProperty(i);
            if (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
                (pItem->m_nUpgrades & (1 << pProperty->m_nUpgradeType)))
            {
                if (pItem->GetPassiveProperty(i)->m_nPropertyName ==
                    CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_ATTRIBUTE)
                {
                    int nAbility = pItem->GetPassiveProperty(i)->m_nSubtype;
                    int nRequired;
                    int nScore;
                    {
                        CExoString sColumn("Value");
                        unsigned short nCostValue =
                            pItem->GetPassiveProperty(i)->m_nCostValue;
                        g_pRules->Get2DArrays()->GetIPRPCostTable(CSWSItem::ATTRIBUTE_REQUIREMENT_COST_TABLE)->GetINTEntry(
                            nCostValue, sColumn, &nRequired);
                    }
                    switch (nAbility)
                    {
                    case CSWRules::ABILITY_STRENGTH:
                        nScore = m_pStats->m_nStrengthBase;
                        break;
                    case CSWRules::ABILITY_DEXTERITY:
                        nScore = m_pStats->m_nDexterityBase;
                        break;
                    case CSWRules::ABILITY_CONSTITUTION:
                        nScore = m_pStats->m_nConstitutionBase;
                        break;
                    case CSWRules::ABILITY_INTELLIGENCE:
                        nScore = m_pStats->m_nConstitutionBase;
                        break;
                    case CSWRules::ABILITY_WISDOM:
                        nScore = m_pStats->m_nWisdomBase;
                        break;
                    case CSWRules::ABILITY_CHARISMA:
                        nScore = m_pStats->m_nCharismaBase;
                        break;
                    }
                    if (nScore < nRequired)
                    {
                        return FALSE;
                    }
                }
            }
        }
    }
    return TRUE;
}
// PC 0x00549AF0 GOG 0x00549C10 Xbox 0x001D2B20
BOOL CSWSCreature::CheckItemCNPCRestrictions(CSWSItem* pItem)
{
    if (m_sTag.CompareNoCase("baodur"))
    {
        int nBaseItem = pItem->GetBaseItemType();
        if (nBaseItem == BASE_ITEM_JEDI_ROBE ||
            nBaseItem == BASE_ITEM_JEDI_KNIGHT_ROBE ||
            nBaseItem == BASE_ITEM_JEDI_MASTER_ROBE ||
            nBaseItem == BASE_ITEM_SONIC_GRENADE_TYPE2 ||
            nBaseItem == BASE_ITEM_ARMOR_ARMD_FLIGHT_SUIT ||
            nBaseItem == BASE_ITEM_RESTRICTIVE_JEDI_ROBE ||
            nBaseItem == BASE_ITEM_SLAVE_OUTFIT ||
            nBaseItem == BASE_ITEM_ARMOR_ZEISON_SHA)
        {
            return FALSE;
        }
    }
    return TRUE;
}
// PC 0x00549B40 GOG 0x00549C60 Xbox 0x001D2B70
void CSWSCreature::SetFormation(OBJECT_ID oidLeader, int nFormation,
                                int nPosition)
{
    CSWSObject* pLeader = static_cast<CSWSObject*>(
        g_pAppManager->GetServerExoApp()->GetGameObject(oidLeader));
    if (pLeader == NULL)
    {
        return;
    }
    CExoString sAngleColumn;
    sAngleColumn.Format("ANGLE_%d", nPosition);
    CExoString sDistanceColumn;
    sDistanceColumn.Format("DISTANCE_%d", nPosition);
    int nAngle, nDistance;
    if (!g_pRules->Get2DArrays()->GetFormations()->GetINTEntry(
            nFormation, sAngleColumn, &nAngle) ||
        !g_pRules->Get2DArrays()->GetFormations()->GetINTEntry(
            nFormation, sDistanceColumn, &nDistance))
    {
        return;
    }
    Vector vPosition;
    Vector vOffset((float)nDistance, 0.0f, 0.0f);
    Quaternion qRotation(Vector(0.0f, 0.0f, 1.0f),
        (Yaw(pLeader->m_vOrientation) + nAngle) * DEG_TO_RAD);
    vPosition = pLeader->m_vPosition + qRotation * vOffset;
    float fFacingX = vPosition.m_fX + pLeader->m_vOrientation.m_fX;
    float fFacingY = vPosition.m_fY + pLeader->m_vOrientation.m_fY;
    float fFacingZ = vPosition.m_fZ + pLeader->m_vOrientation.m_fZ;
    AddMoveToPointAction(ACTION_GROUP_NEW, vPosition, pLeader->GetAreaId(),
        OBJECT_INVALID, TRUE, 0.0f, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
        Vector(), 0, 0, FALSE);
    AddAction(ACTION_CHANGE_FACING_POINT, ACTION_GROUP_LAST,
        ACTION_PARAM_FLOAT, &fFacingX,
        ACTION_PARAM_FLOAT, &fFacingY,
        ACTION_PARAM_FLOAT, &fFacingZ,
        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
        0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
}
// PC 0x00549F80 GOG 0x0054A0A0 Xbox 0x001D2FC0
void CSWSCreature::UnsummonMyself()
{
    CExoString sScript;
    g_pAppManager->GetServerExoApp()->GetSWSMessage();
    ClearAllActions(TRUE);
    CSWSArea* pArea = GetArea();
    if (pArea != NULL)
    {
        CGameEffect* pEffect = new CGameEffect;
        pEffect->m_nType = CSWSEffectListHandler::EFFECT_VISUALEFFECT;
        pEffect->m_nSubType =
            (pEffect->m_nSubType & ~CGameEffect::DURATION_MASK) |
            CGameEffect::DURATION_TYPE_INSTANTANEOUS;
        pArea->ApplyEffect(pEffect, m_vPosition, m_vOrientation);
    }
    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
        0, 0, m_nId, m_nId, CServerAIMaster::EVENT_DESTROY_OBJECT);
}
// PC 0x0054D7B0 GOG 0x0054D8D0 Xbox 0x001D6900
unsigned long CSWSCreature::AIActionStanceMeditative(CSWSObjectActionNode* pNode)
{
    BOOL bDeadTemp = GetDeadTemp();
    if (GetDead() || bDeadTemp)
    {
        return CSWSObject::ACTION_FAILED;
    }
    ActivityManager(ACTIVITY_ACTION_OBJECT_INTERACTION);
    if (m_nCurrentStance != 1)
    {
        m_nCurrentStance = 1;
        RecomputeAmbientAnimationState();
        return CSWSObject::ACTION_IN_PROGRESS;
    }
    if (m_lQueuedActions.Count() > 1)
    {
        m_nCurrentStance = -1;
        RecomputeAmbientAnimationState();
        return CSWSObject::ACTION_COMPLETE;
    }
    return CSWSObject::ACTION_IN_PROGRESS;
}
// PC 0x0054D850 GOG 0x0054D970 Xbox 0x001D69A0
BOOL CSWSCreature::CheckItemClassRestrictions(CSWSItem* pItem)
{
    if (NWSCREATUREAI_DEBUG)
    {
        EXOLOG("CSWSCreature::CheckItemClassRestrictions() skill %d\n", CheckUseMagicDeviceSkill(pItem, 0));
    }
    if (!pItem->GetPropertyByTypeExists(
            CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_CLASS))
    {
        return TRUE;
    }
    if (m_pStats->HasFeat(CSWFeat::FEAT_PROFICIENCY_ALL))
    {
        return TRUE;
    }

    for (int i = 0; i < pItem->m_nPassiveProperties; i++)
    {
        CSWItemProperty* pProperty = pItem->GetPassiveProperty(i);
        if (pProperty->m_nUpgradeType == CSWItemProperty::UPGRADE_TYPE_NONE ||
            (pItem->m_nUpgrades & (1 << pProperty->m_nUpgradeType)))
        {
            if (pItem->GetPassiveProperty(i)->m_nPropertyName ==
                CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_CLASS)
            {
                pProperty = pItem->GetPassiveProperty(i);
                unsigned short nClassRestriction = pProperty->m_nSubtype;
                EXOLOG("Checking for property %d, subtype %d\n",
                       CSWItemProperty::ITEM_PROPERTY_USE_LIMITATION_CLASS, nClassRestriction);
                for (int nClass = 0; nClass < m_pStats->m_nNumMultiClasses; nClass++)
                {
                    if (nClassRestriction == m_pStats->GetClass(nClass))
                    {
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}
// PC 0x00551150 GOG 0x00551270 Xbox 0x001DA1B0
void CSWSCreature::AddToVisibleList(OBJECT_ID oidObject, BOOL bSeen, BOOL bHeard,
                                  unsigned char nSanctuary, BOOL bInvisible)
{
    if (!CheckVisibleList(oidObject))
    {
        CSWVisibilityNode* pNode = new CSWVisibilityNode;
        pNode->m_oidObject = oidObject;
        pNode->m_bSeen = bSeen;
        pNode->m_bHeard = bHeard;
        pNode->m_nSanctuary = nSanctuary;
        pNode->m_bInvisible = bInvisible;
        m_lstVisibilityList.Add(pNode);
    }
}
// PC 0x00551200 GOG 0x00551320 Xbox 0x001DA260
unsigned long CSWSCreature::AIActionSurrenderToEnemies(CSWSObjectActionNode*)
{
    if (m_bPlayerCharacter == TRUE)
    {
        return CSWSObject::ACTION_FAILED;
    }

    SurrenderToEnemies(FALSE);
    return CSWSObject::ACTION_COMPLETE;
}

// Dead code: not in the PC executable
void CSWSCreature::PossessCreature(OBJECT_ID oidCreature)
{
    if (oidCreature != OBJECT_INVALID)
    {
        CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(oidCreature);
        if (pPlayer != NULL && pPlayer->m_pPlayerLUO != NULL)
        {
            pPlayer->m_pPlayerLUO->ClearVisibilityList();
        }
        if (pPlayer != NULL && pPlayer->m_pPlayerLUO != NULL)
        {
            pPlayer->m_pPlayerLUO->ClearActionQueue();
        }
    }
}

// Dead code: not in the PC executable
void CSWSCreature::UnpossessCreature()
{
    CSWSPlayer* pPlayer = g_pAppManager->GetServerExoApp()->GetClientObjectByObjectId(GetId());
    if (pPlayer != NULL && pPlayer->m_pPlayerLUO != NULL)
    {
        pPlayer->m_pPlayerLUO->ClearVisibilityList();
    }
    if (pPlayer != NULL && pPlayer->m_pPlayerLUO != NULL)
    {
        pPlayer->m_pPlayerLUO->ClearActionQueue();
    }
}
// PC 0x00551220 GOG 0x00551340 Xbox 0x001DA280
BOOL CSWSCreature::CanUseItem(CSWSItem* pItem, BOOL bIgnoreIdentifiedFlag,
                              BOOL bCheckFullHealth)
{
    if (NWSCREATUREAI_DEBUG)
    {
        unsigned long nSlot;
        EXOLOG("CSWSCreature::CanUseItem() can equip %d\n", CanEquipItem(pItem, &nSlot, FALSE, FALSE, FALSE));
    }
    BOOL bCanUse = TRUE;
    if (pItem == NULL)
    {
        return FALSE;
    }
    if (!CheckItemAlignmentRestrictions(pItem))
    {
        bCanUse = FALSE;
    }
    else if (!CheckItemClassRestrictions(pItem))
    {
        bCanUse = FALSE;
    }
    else if (!CheckItemRaceRestrictions(pItem, bCheckFullHealth))
    {
        bCanUse = FALSE;
    }
    else
    {
        int nItemType = pItem->GetBaseItem()->m_nItemType;
        if (bCheckFullHealth &&
            (nItemType == CSWBaseItem::ITEM_TYPE_REPAIR_KIT ||
             nItemType == CSWBaseItem::ITEM_TYPE_MEDPAC) &&
            GetCurrentHitPoints() == GetMaxHitPoints())
        {
            bCanUse = FALSE;
        }
        else if (!CheckItemFeatRestrictions(pItem))
        {
            bCanUse = FALSE;
        }
        else if (!CheckItemGenderRestrictions(pItem))
        {
            bCanUse = FALSE;
        }
        else if (!CheckItemPCRestrictions(pItem))
        {
            bCanUse = FALSE;
        }
        else if (!CheckItemAttributeRestrictions(pItem))
        {
            bCanUse = FALSE;
        }
        else if (!CheckItemCNPCRestrictions(pItem))
        {
            bCanUse = FALSE;
        }
    }
    if (m_bPlayerCharacter == TRUE)
    {
        if (m_pStats->GetLevel() < pItem->GetMinEquipLevel() &&
            g_pAppManager->GetServerExoApp()->GetServerInfo()->m_bItemLevelRestrictions)
        {
            bCanUse = FALSE;
        }
    }
    if (bCanUse == TRUE)
    {
        CSWBaseItem* pBaseItem = g_pRules->GetBaseItemArray()->GetBaseItem(pItem->GetBaseItemType());
        if (pBaseItem != NULL &&
            pBaseItem->m_nWeaponWield != CSWBaseItem::WIELD_SIZE_UNRESTRICTED &&
            pBaseItem->m_nWeaponType != 0)
        {
            int nCreatureSize = m_nCreatureSize;
            if (g_pRules->GetBaseItemArray()->GetBaseItem(pItem->GetBaseItemType())->GetWeaponSize() -
                    nCreatureSize > 1)
            {
                bCanUse = FALSE;
            }
        }
        int nSlots = pBaseItem->GetEquipableSlots();
        for (int i = 0; i < CSWInventory::TOTAL_SLOT_COUNT; i++)
        {
            if (nSlots & (1 << i))
            {
                if (!CheckProficiencies(pItem, 1 << i))
                {
                    bCanUse = FALSE;
                }
                break;
            }
        }
    }
    return bCanUse;
}
// PC 0x0054D940 GOG 0x0054DA60 Xbox 0x001D6AA0
BOOL CSWSCreature::GetIsInInvitationsOffered(OBJECT_ID oidCreature)
{
    CServerExoApp* pServerApp;
    unsigned long nDay;
    unsigned long nTime;
    unsigned long nElapsedDays;
    unsigned long nElapsedTime;

    if (m_pInvitationsOffered != NULL)
    {
        for (int i = m_pInvitationsOffered->num - 1; i >= 0; i--)
        {
            if ((*m_pInvitationsOffered)[i].m_oidCreature == oidCreature)
            {
                pServerApp = g_pAppManager->GetServerExoApp();
                pServerApp->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
                pServerApp = g_pAppManager->GetServerExoApp();
                pServerApp->GetWorldTimer()->SubtractWorldTimes(
                    nDay, nTime, (*m_pInvitationsOffered)[i].m_nDay,
                    (*m_pInvitationsOffered)[i].m_nTime, &nElapsedDays, &nElapsedTime);
                if (nElapsedTime > INVITATION_OFFER_TIMEOUT)
                {
                    m_pInvitationsOffered->DelIndex(i);
                }
                else
                {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}
// PC 0x0054DA20 GOG 0x0054DB40 Xbox 0x001D6B80
void CSWSCreature::RemoveFromInvitationsOffered(OBJECT_ID oidCreature)
{

    if (m_pInvitationsOffered != NULL)
    {
        for (int i = m_pInvitationsOffered->num - 1; i >= 0; i--)
        {
            if ((*m_pInvitationsOffered)[i].m_oidCreature == oidCreature)
            {
                m_pInvitationsOffered->DelIndex(i);
            }
        }
    }
}
// PC 0x0054DA70 GOG 0x0054DB90 Xbox 0x001D6BD0
BOOL CSWSCreature::GetIsInInvitationsIgnored(OBJECT_ID oidCreature)
{
    CServerExoApp* pServerApp;
    unsigned long nDay;
    unsigned long nTime;
    unsigned long nElapsedDays;
    unsigned long nElapsedTime;

    if (m_pInvitationsIgnored != NULL)
    {
        for (int i = m_pInvitationsIgnored->num - 1; i >= 0; i--)
        {
            if ((*m_pInvitationsIgnored)[i].m_oidCreature == oidCreature)
            {
                pServerApp = g_pAppManager->GetServerExoApp();
                pServerApp->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
                pServerApp = g_pAppManager->GetServerExoApp();
                pServerApp->GetWorldTimer()->SubtractWorldTimes(
                    nDay, nTime, (*m_pInvitationsIgnored)[i].m_nDay,
                    (*m_pInvitationsIgnored)[i].m_nTime, &nElapsedDays, &nElapsedTime);
                if (nElapsedTime > INVITATION_IGNORE_TIMEOUT)
                {
                    m_pInvitationsIgnored->DelIndex(i);
                }
                else
                {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}
// PC 0x0054DB50 GOG 0x0054DC70 Xbox 0x001D6CB0
void CSWSCreature::CleanInvitationLists()
{
    unsigned long nDay;
    unsigned long nTime;
    unsigned long nElapsedDays;
    unsigned long nElapsedTime;

    g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    if (m_pInvitationsOffered != NULL)
    {
        int nInvited = m_pInvitationsOffered->num;
        for (int i = nInvited - 1; i >= 0; i--)
        {
            g_pAppManager->GetServerExoApp()->GetWorldTimer()->SubtractWorldTimes(
                nDay, nTime, (*m_pInvitationsOffered)[i].m_nDay,
                (*m_pInvitationsOffered)[i].m_nTime, &nElapsedDays, &nElapsedTime);
            if (nElapsedTime > INVITATION_OFFER_TIMEOUT)
            {
                CSWSCreature* pInvitee = g_pAppManager->GetServerExoApp()
                    ->GetCreatureByGameObjectID((*m_pInvitationsOffered)[i].m_oidCreature);
                if (pInvitee != NULL)
                {
                    pInvitee->SetInvitedToParty(FALSE);
                }
                m_pInvitationsOffered->DelIndex(i);
                CSWCCMessageData* pData = new CSWCCMessageData;
                pData->SetObjectID(CSWCCMessageData::INVITATION_INVITER, GetId());
                pInvitee->SendFeedbackMessage(FEEDBACK_INVITATION_EXPIRED, pData);
            }
        }
    }
    if (m_pInvitationsIgnored != NULL)
    {
        for (int i = m_pInvitationsIgnored->num - 1; i >= 0; i--)
        {
            g_pAppManager->GetServerExoApp()->GetWorldTimer()->SubtractWorldTimes(
                nDay, nTime, (*m_pInvitationsIgnored)[i].m_nDay,
                (*m_pInvitationsIgnored)[i].m_nTime, &nElapsedDays, &nElapsedTime);
            if (nElapsedTime > INVITATION_IGNORE_TIMEOUT)
            {
                m_pInvitationsIgnored->DelIndex(i);
            }
        }
    }
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->SubtractWorldTimes(
        nDay, nTime, m_nInvitedToPartyDay, m_nInvitedToPartyTimeOfDay,
        &nElapsedDays, &nElapsedTime);
    if (nElapsedTime > INVITATION_OFFER_TIMEOUT)
    {
        SetInvitedToParty(FALSE);
    }
}
// PC 0x0054A080 Xbox 0x000F8B80
template <> inline void CExoArrayList<CSWSInvitationDetails>::DelIndex(int nIndex)
{
    num--;
    for (; nIndex < num; nIndex++)
    {
        element[nIndex] = element[nIndex + 1];
    }
}
// PC 0x0054A0D0 GOG 0x0054A1F0 Xbox 0x001D3080
CAvoidCreature::CAvoidCreature()
{
    m_bAvoidLeft = FALSE;
    Reset();
}
static inline int GetRequireItemMask(CSWSpell* pSpell) { return pSpell->m_nRequireItemMask; }
// PC 0x0054A110 GOG 0x0054A230 Xbox 0x001D3120
unsigned long CSWSCreature::AIActionCastSpell(CSWSObjectActionNode* pAction)
{
    Vector vTarget;
    CExoString sSpell;
    if (GetInParty())
    {
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        int nIndex = pClient->GetSWParty()->GetIndex(
            pClient->ServerToClientObjectId(GetId()));
#ifdef _XBOX
        if (0 <= nIndex)
#else
        if (nIndex >= 0)
#endif
            pClient->GetSWParty()->GetMemberData(nIndex)->SetCombatMessage(CSWPartyMemberData::COMBAT_MESSAGE_ENGAGED);
    }
    m_nAttackMovementTimer = 3000;
    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE)
    {
        RemoveSpellActionFromRound();
        ProcessPendingCombatActions();
        return ACTION_FAILED;
    }

    unsigned long nSpellId = (unsigned long)pAction->m_pParameter[0];
    int nMultiClass = (int)pAction->m_pParameter[1];
    int nSpellLevel = (int)pAction->m_pParameter[2];
    int nMetamagic = (int)pAction->m_pParameter[3];
    BOOL bOverride = (int)pAction->m_pParameter[4];
    OBJECT_ID oidTarget = (OBJECT_ID)pAction->m_pParameter[5];
    int nX = (int)pAction->m_pParameter[6];
    int nY = (int)pAction->m_pParameter[7];
    int nZ = (int)pAction->m_pParameter[8];
    vTarget = Vector(*(float*)&nX, *(float*)&nY, *(float*)&nZ);
    unsigned long nProjectilePath = (unsigned long)pAction->m_pParameter[9];
    int nFeat = (int)pAction->m_pParameter[10];
    int nSpellLikeClass = (int)pAction->m_pParameter[11];
    BOOL bFake = (nProjectilePath & SWSOBJECT_CAST_SPELL_FAKE_FLAG) != 0;
    BOOL bInstant = (nProjectilePath & SWSOBJECT_CAST_SPELL_INSTANT_FLAG) != 0;
    unsigned char nProjectileType = (unsigned char)nProjectilePath ?
        SPELL_PROJECTILE_TYPE_CUSTOM_PATH : SPELL_PROJECTILE_TYPE_NORMAL;
    if (oidTarget != OBJECT_INVALID)
        SetLockOrientationToObject(oidTarget, FALSE);
    else
    {
        Vector vDirection = vTarget - m_vPosition;
        if (!vDirection.IsZero())
        {
            vDirection.Normalize();
            SetOrientation(vDirection);
        }
    }
    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpellId);
    if (pSpell == NULL)
    {
        RemoveSpellActionFromRound();
        ProcessPendingCombatActions();
        return ACTION_FAILED;
    }
    int nForceItemMask = GetForceItemMask();
    if ((nForceItemMask & pSpell->m_nForbidItemMask) ||
        (nForceItemMask & GetRequireItemMask(pSpell)) != pSpell->m_nRequireItemMask)
    {
#ifdef _XBOX
Failed:
#endif
        RemoveSpellActionFromRound();
        ProcessPendingCombatActions();
        return ACTION_FAILED;
    }
    if (nFeat != -1 && GetStats()->GetFeatRemainingUses(nFeat) <= 0)
    {
        RemoveSpellActionFromRound();
        ProcessPendingCombatActions();
        return ACTION_FAILED;
    }
    if (oidTarget == OBJECT_INVALID)
        m_oidSpellTarget = GetAreaId();
    else
        m_oidSpellTarget = oidTarget;
    CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (oidTarget != OBJECT_INVALID && pTarget == NULL)
    {
        RemoveSpellActionFromRound();
        ProcessPendingCombatActions();
        return ACTION_FAILED;
    }
    if (pTarget != NULL && pTarget->AsSWSCreature() != NULL &&
        (pTarget->AsSWSCreature()->GetDead() || pTarget->AsSWSCreature()->GetDeadTemp()))
    {
        RemoveSpellActionFromRound();
        ProcessPendingCombatActions();
        return ACTION_FAILED;
    }
    bool bKeepStealth = false;
    if (nSpellId == CSWSpell::FORCE_POWER_MIND_TRICK ||
        nSpellId == CSWSpell::FORCE_POWER_CONFUSION ||
        nSpellId == CSWSpell::FORCE_POWER_BEAST_TRICK ||
        nSpellId == CSWSpell::FORCE_POWER_BEAST_CONFUSION ||
        nSpellId == CSWSpell::FORCE_POWER_DROID_TRICK ||
        nSpellId == CSWSpell::FORCE_POWER_DROID_CONFUSION)
    {
        bKeepStealth = true;
        if (GetActivity(ACTIVITY_STEALTH))
            m_nActivitiesLocked |= ACTIVITY_STEALTH;
    }
    if (!bFake && g_pAppManager->GetClientExoApp()->GetInGameGui()->m_nGlobalDialogState == 0)
        ActivityManager(ACTIVITY_ACTION_CLEAR_MODES);
    if (bKeepStealth && (m_nActivitiesLocked & ACTIVITY_STEALTH))
        m_nActivitiesLocked &= ~ACTIVITY_STEALTH;
    if (bInstant == TRUE)
    {
        m_pcCombatRound->StartCombatRound(oidTarget, FALSE, FALSE, 0, FALSE);
        m_pcCombatRound->SetRoundPaused(TRUE);
        m_pcCombatRound->SetPauseTimer(1500);
        SetAnimation(10009);
        m_pcCombatRound->GetAttack(m_pcCombatRound->m_nCurrentAttack)->m_nAttackType = CSWFeat::FEAT_POWER_ATTACK;
        ResolveAttack(oidTarget, 1, 1500, FALSE, 0, CSWSCombatAttackData::ATTACK_RESULT_MISS, 0);
        m_bLastSpellCast = FALSE;
        SpellCastAndImpact(nSpellId, Vector(), oidTarget, nMultiClass);
        m_bLastSpellCast = FALSE;
        return ACTION_COMPLETE;
    }
    int nConjureTime = pSpell->m_nConjureTime;
    int nCastTime = pSpell->m_nCastTime;
    int nCatchTime = pSpell->m_nCatchTime;
    if (!m_pcCombatRound->m_bRoundStarted)
    {
        BOOL bEngaged = m_pcCombatRound->ResolveEngagedState(oidTarget);
        BOOL bMaster = GetCombatRound()->ResolveMasterState(oidTarget, bEngaged);
        m_pcCombatRound->StartCombatRound(oidTarget, bEngaged, bMaster, 0, FALSE);
        GetCombatRound()->SetSpellCastRound(nSpellId, bFake);
        m_pcCombatRound->SetRoundPaused(TRUE, GetId());
        GetCombatRound()->SetPauseTimer(nCastTime + nCatchTime + nConjureTime);
        int nRoundTime = nCastTime + nCatchTime + nConjureTime;
        GetCombatRound()->DecrementRoundLength(nRoundTime);
        if (bEngaged && pTarget != NULL && pTarget->AsSWSCreature() != NULL &&
            m_nId != oidTarget && !bFake)
        {
            CSWSCreature* pCreature = pTarget->AsSWSCreature();
            pCreature->GetCombatRound()->StartCombatRound(GetId(), bEngaged, !bMaster, 0, FALSE);
            pCreature->m_pcCombatRound->SetRoundPaused(TRUE, pCreature->GetId());
            pCreature->m_pcCombatRound->SetPauseTimer(nRoundTime);
            pCreature->GetCombatRound()->DecrementRoundLength(nRoundTime);
        }
        if (!bFake)
            BroadcastSpellCast(nSpellId, nMetamagic, nMultiClass, nFeat, oidTarget);
    }
    else if (!m_pcCombatRound->m_bRoundPaused && m_pcCombatRound->m_nNumActionsTaken < 1)
    {
        m_pcCombatRound->SetSpellCastRound(nSpellId, bFake);
        GetCombatRound()->SetRoundPaused(TRUE, GetId());
        GetCombatRound()->SetPauseTimer(nCastTime + nCatchTime + nConjureTime);
        int nRoundTime = nCastTime + nCatchTime + nConjureTime;
        GetCombatRound()->DecrementRoundLength(nRoundTime);
        if (GetCombatRound()->m_bEngaged && pTarget != NULL && pTarget->AsSWSCreature() != NULL)
        {
            CSWSCreature* pCreature = pTarget->AsSWSCreature();
            OBJECT_ID nId = pCreature->GetId();
            CSWSCombatRound* pcCombatRound = pCreature->GetCombatRound();
            pcCombatRound->SetRoundPaused(TRUE, nId);
            pCreature->GetCombatRound()->SetPauseTimer(nRoundTime);
            pCreature->GetCombatRound()->DecrementRoundLength(nRoundTime);
        }
    }
    unsigned long nDay, nTime, nElapsedDays, nElapsedTime;
    OBJECT_ID nId = m_nId;
    g_pAppManager->GetServerExoApp()->GetActiveTimer(nId)->GetWorldTime(&nDay, &nTime);
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->SubtractWorldTimes(
        nDay, nTime, m_nStartActionCalendarDay, m_nStartActionTimeOfDay, &nElapsedDays, &nElapsedTime);
    if (nElapsedTime == 0)
    {
        m_nLastSpellId = nSpellId;
        m_nLastSpellLevel = nSpellLevel;
        m_oidLastSpellTarget = oidTarget;
        m_vLastSpellTarget = vTarget;
        m_bLastSpellCast = FALSE;
        m_nLastSpellForcePointCost = 0;
    }
    if (nElapsedTime < nConjureTime)
    {
        short nConjureAnim = pSpell->m_nConjureAnim;
        if (nConjureAnim == 3)
            SetAnimation(CREATURE_ANIMATION_CONJURE_3);
        else if (nConjureAnim == 2)
            SetAnimation(CREATURE_ANIMATION_CONJURE_2);
        else if (nConjureAnim == 1)
            SetAnimation(CREATURE_ANIMATION_CONJURE_1);
        else if (nConjureAnim == 7)
            SetAnimation(10162);
        else
            SetAnimation(CREATURE_ANIMATION_CONJURE_1);
        return ACTION_IN_PROGRESS;
    }
    if (pAction->m_bInterruptable == TRUE)
    {
        BOOL bEngaged = GetCombatRound()->m_bEngaged;
        pAction->m_bInterruptable = bEngaged != FALSE;
        if (!bFake)
        {
            if (GetArea() == NULL)
            {
                RemoveSpellActionFromRound();
                ProcessPendingCombatActions();
                return ACTION_FAILED;
            }
            if (nMultiClass != 255 && !m_bLastSpellUnReadied)
            {
                if (!bOverride)
                {
#ifdef _XBOX
                    if (DecrementSpellReadyCount(nSpellId, nMultiClass, nSpellLevel,
                            nMetamagic, nSpellLikeClass))
                        ;
                    else
                        goto Failed;
#else
                    if (!DecrementSpellReadyCount(nSpellId, nMultiClass, nSpellLevel,
                            nMetamagic, nSpellLikeClass))
                    {
                        RemoveSpellActionFromRound();
                        ProcessPendingCombatActions();
                        return ACTION_FAILED;
                    }
#endif
                }
                else
                {
                    if (nSpellLevel == 0)
                        pSpell->GetSpellLevel(GetStats()->GetClass(nMultiClass));
                    g_pRules->GetMetaMagicLevelCost(nMetamagic);
                }
                m_bLastSpellUnReadied = TRUE;
            }
            for (int i = 0; i < m_appliedEffects.num; i++)
            {
                if (m_appliedEffects.element[i]->m_nType == CSWSEffectListHandler::EFFECT_ENTANGLE)
                {
                    SetAnimation(CREATURE_ANIMATION_COMBAT_READY);
                    SetLockOrientationToObject(CGameObjectArray::INVALIDOBJID, FALSE);
                    m_bLastSpellUnReadied = FALSE;
                    if (!bInstant)
                        SendFeedbackMessage(FEEDBACK_CAST_ENTANGLE_CONCENTRATION_FAILURE, NULL);
#ifdef _XBOX
                    goto Failed;
#else
                    RemoveSpellActionFromRound();
                    ProcessPendingCombatActions();
                    return ACTION_FAILED;
#endif
                }
            }
        }
        m_nLastSpellCastMultiClass = nMultiClass;
        m_oidLastSpellCastItem = CGameObjectArray::INVALIDOBJID;
        m_bLastSpellCastSpontaneous = bOverride;
        m_nLastSpellCastMetaType = nMetamagic;
        CalculateLastSpellProjectileTime(nProjectilePath);
    }
    if (nElapsedTime >= nConjureTime + nCastTime && m_bLastSpellCast)
    {
        if (nElapsedTime < nConjureTime + nCastTime + nCatchTime)
        {
            if (pSpell->m_nCatchAnim == 0)
                SetAnimation(10161);
            m_bLastSpellUnReadied = FALSE;
            ProcessPendingCombatActions();
            RemoveSpellActionFromRound();
            return ACTION_FAILED;
        }
        SetAnimation(GetPauseReadyAnimation());
        SetLockOrientationToObject(CGameObjectArray::INVALIDOBJID, FALSE);
        m_bLastSpellUnReadied = FALSE;
        if (nFeat != -1)
            m_pStats->DecrementFeatRemainingUses(nFeat);
        RemoveSpellActionFromRound();
        ProcessPendingCombatActions();
        return ACTION_COMPLETE;
    }
    else
    {
        short nCastAnim = pSpell->m_nCastAnim;
        if (nCastAnim == 2)
            SetAnimation(CREATURE_ANIMATION_SPELLCAST_2);
        else if (nCastAnim == 1)
            SetAnimation(CREATURE_ANIMATION_SPELLCAST_1);
        else if (nCastAnim == 3)
            SetAnimation(CREATURE_ANIMATION_SPELLCAST_3);
        else if (nCastAnim == 4)
            SetAnimation(CREATURE_ANIMATION_SPELLCAST_4);
        else if (nCastAnim == 7)
            SetAnimation(CREATURE_ANIMATION_THROW_SABER_LOOP);
        else if (nCastAnim != 8 && nCastAnim != 9)
        {
            if (nCastAnim == 10)
                SetAnimation(CREATURE_ANIMATION_LOOPING_RAGE);
            else if (nCastAnim == 12)
                SetAnimation(CREATURE_ANIMATION_MONSTER_FIDGET);
            else if (nCastAnim == 11)
                SetAnimation(CREATURE_ANIMATION_FORCE_CRUSH);
            else
                SetAnimation(CREATURE_ANIMATION_THROW_SABER_LOOP);
        }
        if (!m_bLastSpellCast)
        {
            if (bFake)
            {
                CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
                CSWSObject* pServerObject;
                if (pObject != NULL && (pServerObject = pObject->AsSWSObject()) != NULL)
                    BroadcastSafeProjectile(GetId(), oidTarget, m_vPosition, pServerObject->m_vPosition,
                        m_nLastSpellProjectileTime, nProjectileType, nSpellId, 0, nProjectilePath, 0, 0);
                else
                    BroadcastSafeProjectile(GetId(), oidTarget, m_vPosition, m_vLastSpellTarget,
                        m_nLastSpellProjectileTime, nProjectileType, nSpellId, 0, nProjectilePath, 0, 0);
                m_bLastSpellCast = TRUE;
            }
            else
            {
                m_pcCombatRound->m_nNumActionsTaken = m_pcCombatRound->GetNumActionsTaken() + 1;
                SpellCastAndImpact(nSpellId, vTarget, oidTarget, nMultiClass,
                    OBJECT_INVALID, FALSE, FALSE, nProjectilePath, bInstant);
            }
        }
        return ACTION_IN_PROGRESS;
    }
}
// PC 0x0054DDB0 GOG 0x0054DED0 Xbox 0x001D6EE0
int CSWSCreature::GetNumInvited()
{
    if (NWSCREATUREAI_DEBUG)
    {
        EXOLOG("CSWSCreature::GetNumInvited() invitation offered %d\n", GetIsInInvitationsOffered(OBJECT_INVALID));
    }
    if (m_pInvitationsOffered != NULL)
    {
        return m_pInvitationsOffered->num;
    }
    return 0;
}

// Dead code: not in the PC executable
int CSWSCreature::GetStandardFactionReputation(int nStandardFaction)
{
    int nReputation = -1;

    if (m_pStats->m_bIsPC)
    {
        if (nStandardFaction >= 0 && m_pCreatureList != NULL &&
            nStandardFaction < m_pCreatureList->num)
        {
            nReputation = (*m_pCreatureList)[nStandardFaction - 1];
        }
    }
    else
    {
        CServerExoAppInternal* pInternal =
            g_pAppManager->GetServerExoApp()->m_pcExoAppInternal;
        if (pInternal != NULL)
        {
            nReputation = pInternal->m_pFactionManager->GetNPCFactionReputation(
                nStandardFaction, m_pStats->m_nFactionId);
        }
    }
    return nReputation;
}

// Dead code: not in the PC executable
void CSWSCreature::SetStandardFactionReputation(int nStandardFaction, int nReputation)
{
    if (nReputation < 0)
    {
        nReputation = REPUTATION_MIN;
    }
    else if (nReputation > REPUTATION_MAX)
    {
        nReputation = REPUTATION_MAX;
    }

    if (m_pStats->m_bIsPC)
    {
        if (nStandardFaction >= 0 && m_pCreatureList != NULL &&
            nStandardFaction < m_pCreatureList->num)
        {
            (*m_pCreatureList)[nStandardFaction - 1] = nReputation;
        }
    }
    else
    {
        CServerExoAppInternal* pInternal =
            g_pAppManager->GetServerExoApp()->m_pcExoAppInternal;
        if (pInternal != NULL)
        {
            pInternal->m_pFactionManager->SetNPCFactionReputation(
                m_pStats->m_nFactionId, nStandardFaction, nReputation);
        }
    }
}
// PC 0x0054DDD0 GOG 0x0054DEF0 Xbox 0x001D6F00
BOOL CSWSCreature::HasAction(unsigned long nAction)
{
    if (m_lQueuedActions.GetHeadPos() != NULL)
    {
        CExoLinkedListNode* pPos = m_lQueuedActions.GetHeadPos();

        while (pPos != NULL)
        {
            CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pPos);

            if (pAction->m_nActionId == nAction)
            {
                return TRUE;
            }
            m_lQueuedActions.GetNext(pPos);
        }
    }
    return FALSE;
}
// PC 0x0054DE30 GOG 0x0054DF50 Xbox 0x001D6F60
CSWSObjectActionNode* CSWSCreature::GetAction(unsigned long nAction)
{
    if (m_lQueuedActions.GetHeadPos() != NULL)
    {
        CExoLinkedListNode* pPos = m_lQueuedActions.GetHeadPos();

        while (pPos != NULL)
        {
            CSWSObjectActionNode* pAction = m_lQueuedActions.GetAtPos(pPos);

            if (pAction->m_nActionId == nAction)
            {
                return pAction;
            }
            m_lQueuedActions.GetNext(pPos);
        }
    }
    return NULL;
}

// Dead code: not in the PC executable
BOOL CSWSCreature::TestLocationAgainstEscapeLocation(int nIndex, float fDistance, const Vector& vLocation)
{
    int nMember = 0;
    if (nIndex == 1)
    {
        nMember = 2;
    }
    else if (nIndex == 2)
    {
        nMember = 1;
    }

    Vector vFollowDelta = g_pAppManager->GetClientExoApp()->GetSWParty()
        ->GetMemberData(nMember)->m_vFollowPosition - vLocation;
    Vector vFormationDelta = g_pAppManager->GetClientExoApp()->GetSWParty()
        ->GetMemberData(nMember)->m_vFormationPosition - vLocation;

    return nMember != 0 &&
           vFollowDelta * vFollowDelta > fDistance * fDistance &&
           vFormationDelta * vFormationDelta > fDistance * fDistance;
}
// PC 0x0054DE80 GOG 0x0054DFA0 Xbox 0x001D6FB0
void CSWSCreature::SurrenderToEnemies(BOOL bKeepOwnEffects)
{
    CancelCombat(FALSE);
    ClearAllEffects(bKeepOwnEffects);

    Vector vPosition = m_vPosition;
    float fDistance = CSWSArea::MAX_OBJECT_VISIBLE_DISTANCE;
    float fMaxX = vPosition.m_fX + fDistance;
    CSWSArea* pArea = GetArea();
#ifndef _XBOX
    int nIndex;
#endif
#ifdef _XBOX
    if (pArea != NULL)
    {
        int nIndex;
        if (pArea->GetFirstObjectIndiceByX(&nIndex, vPosition.m_fX - fDistance) == TRUE)
        {
            int nObjectCount = pArea->m_aGameObjects.num;
            while (nIndex < nObjectCount)
            {
                CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()->
                    GetCreatureByGameObjectID(pArea->m_aGameObjects[nIndex]);
                if (pCreature != NULL && m_nId != pCreature->GetId())
                {
                    if (pCreature->m_vPosition.m_fX > fMaxX)
                        break;
                    Vector vDifference = pCreature->m_vPosition - vPosition;
                    if (vDifference * vDifference <= fDistance * fDistance &&
                        GetReputation(pCreature->GetId(), FALSE) <= MAX_HOSTILE_REPUTATION)
                    {
                        pCreature->CancelCombat(FALSE);
                        pCreature->ClearAllEffects(bKeepOwnEffects);
                    }
                }
                nObjectCount = pArea->m_aGameObjects.num;
                nIndex++;
            }
        }
    }
#else
    if (pArea != NULL &&
        pArea->GetFirstObjectIndiceByX(&nIndex, vPosition.m_fX - fDistance) == TRUE)
    {
        int nObjectCount = pArea->m_aGameObjects.num;
        while (nIndex < nObjectCount)
        {
            CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()->
                GetCreatureByGameObjectID(pArea->m_aGameObjects[nIndex]);
            if (pCreature != NULL && m_nId != pCreature->GetId())
            {
                if (pCreature->m_vPosition.m_fX > fMaxX)
                    break;
                Vector vDifference = pCreature->m_vPosition - vPosition;
                if (vDifference * vDifference <= fDistance * fDistance &&
                    GetReputation(pCreature->GetId(), FALSE) <= MAX_HOSTILE_REPUTATION)
                {
                    pCreature->CancelCombat(FALSE);
                    pCreature->ClearAllEffects(bKeepOwnEffects);
                }
            }
            nObjectCount = pArea->m_aGameObjects.num;
            nIndex++;
        }
    }
#endif

    if (g_pAppManager->GetServerExoApp()->GetFactionManager() != NULL &&
        g_pAppManager->GetServerExoApp()->GetFactionManager()->m_pNeutral != NULL)
    {
        g_pAppManager->GetServerExoApp()->GetFactionManager()->m_pNeutral->
            AddMember(GetId());
    }
}
// PC 0x0054E020 GOG 0x0054E140 Xbox 0x001D7170
BOOL CSWSCreature::GetUserActionsPending()
{
    CExoLinkedListNode* pPos = m_pcCombatRound->m_pScheduledActions->GetHeadPos();
    if (pPos == NULL)
    {
        return FALSE;
    }

    CSWSCombatRoundAction* pAction =
        m_pcCombatRound->m_pScheduledActions->GetAtPos(pPos);
    while (pAction != NULL)
    {
        CGameObject* pTarget = NULL;
        if (pAction->m_oidTarget != OBJECT_INVALID)
        {
            pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(pAction->m_oidTarget);
            if (pTarget != NULL && pTarget->AsSWSCreature() != NULL &&
                pTarget->AsSWSCreature()->GetDead())
            {
                pTarget = NULL;
            }
        }

        CGameObject* pSpellTarget = NULL;
        if (pAction->m_oidSpellTarget != OBJECT_INVALID)
        {
            pSpellTarget = g_pAppManager->GetServerExoApp()->GetGameObject(pAction->m_oidSpellTarget);
            if (pSpellTarget != NULL && pSpellTarget->AsSWSCreature() != NULL &&
                pSpellTarget->AsSWSCreature()->GetDead())
            {

                pTarget = NULL;
            }
        }

        if (pAction->m_nAttackFlags != 0 && pTarget != NULL && pSpellTarget != NULL)
        {
            return TRUE;
        }
        pAction = m_pcCombatRound->m_pScheduledActions->GetNext(pPos);
    }
    return FALSE;
}
// PC 0x0054E130 GOG 0x0054E250 Xbox 0x001D7280
unsigned long CSWSCreature::AIActionRecoverMine(CSWSObjectActionNode* pAction)
{
    int nDC = 0;
    Vector vPosition;
    float fRange;
    ActivityManager(ACTIVITY_ACTION_OBJECT_INTERACTION);
    OBJECT_ID oidTarget = (OBJECT_ID)pAction->m_pParameter[0];
    CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pTarget == NULL)
    {
        StopGuiTimingBar();
        m_bMineActionStarted = FALSE;
        return ACTION_FAILED;
    }
    BOOL bAwardExperience = TRUE;
    if (!GetIsInUseRange(oidTarget, NWSCREATURE_MINE_USE_RANGE_MARGIN, FALSE))
    {
        GetUseRange(oidTarget, vPosition, fRange, FALSE);
        fRange += NWSCREATURE_MINE_USE_RANGE_MARGIN;
        AddActionToFront(ACTION_RECOVER_MINE, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        Vector vOrientation;
        AddMoveToPointActionToFront(pAction->m_nGroupActionId, vPosition,
            m_oidArea, OBJECT_INVALID, TRUE, fRange, 0.0f, FALSE, 0, 0, FALSE, FALSE, FALSE,
            vOrientation, 0, 0, FALSE);
        return ACTION_COMPLETE;
    }
    if (!m_bMineActionStarted)
    {
        m_bMineActionStarted = TRUE;
        int nAnimation;
        if (pTarget->m_nObjectType == OBJECT_TYPE_DOOR ||
            pTarget->m_nObjectType == OBJECT_TYPE_PLACEABLE)
            nAnimation = CREATURE_ANIMATION_LOOPING_GET_MID;
        else
            nAnimation = CREATURE_ANIMATION_MINE_DISARM_4;
        BOOL bLooping = TRUE;
        float fSpeed = 1.0f;
        float fDuration = NWSCREATURE_MINE_ACTION_DURATION;
        AddActionToFront(ACTION_RECOVER_MINE, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_PLAY_ANIMATION, pAction->m_nGroupActionId,
            ACTION_PARAM_INTEGER, &nAnimation, ACTION_PARAM_FLOAT, &fSpeed,
            ACTION_PARAM_FLOAT, &fDuration, ACTION_PARAM_INTEGER, &bLooping,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pAction->m_nGroupActionId,
            ACTION_PARAM_OBJECT, &oidTarget, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL);
        StartGuiTimingBar(MINE_RECOVERY_TIME, MINE_RECOVERY_GUI_TYPE);
        return ACTION_COMPLETE;
    }

    int nRank = GetStats()->GetSkillRank(CSWRules::SKILL_DEMOLITIONS, NULL);
    int nRoll;
    BOOL bSuccess = FALSE;
    BOOL bAutoRoll = FALSE;
    BOOL bOwnTrap = FALSE;
    if (m_bCombatState)
        nRoll = rand() % SKILL_CHECK_DIE_SIDES + 1;
    else
    {
        nRoll = SKILL_CHECK_DIE_SIDES;
        bAutoRoll = TRUE;
    }
    CSWSItem* pItem;
    unsigned char nTrapType;
    if (pTarget->m_nObjectType == OBJECT_TYPE_TRIGGER)
    {
        OBJECT_ID oidCreator = pTarget->AsSWSTrigger()->GetCreator();
        CSWSCreature* pCreator = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCreator);
        if (pTarget->AsSWSTrigger()->GetCreator() == m_nId ||
            ((g_pAppManager->GetServerExoApp()->GetPartyTable()->GetIsMember(
                pTarget->AsSWSTrigger()->GetCreator()) ||
              (pCreator != NULL && pCreator->GetStats()->GetIsPC())) &&
             (g_pAppManager->GetServerExoApp()->GetPartyTable()->GetIsMember(GetId()) ||
              GetStats()->GetIsPC())))
        {
            bSuccess = TRUE;
            bAwardExperience = FALSE;
            bOwnTrap = TRUE;
            nTrapType = pTarget->AsSWSTrigger()->m_nTrapType;
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_DESTROY_OBJECT);
            pTarget->AsSWSTrigger()->SetFadeOutTime(MINE_RECOVERY_FADE_TIME);
        }
        else
        {
            nDC = pTarget->AsSWSTrigger()->GetDisarmDC() + MINE_RECOVERY_DC_INCREASE < 1
                ? 1 : pTarget->AsSWSTrigger()->GetDisarmDC() + MINE_RECOVERY_DC_INCREASE;
            if (nRoll + nRank >= nDC)
            {
                bSuccess = TRUE;
                nTrapType = pTarget->AsSWSTrigger()->m_nTrapType;
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_DESTROY_OBJECT);
                pTarget->AsSWSTrigger()->SetFadeOutTime(MINE_RECOVERY_FADE_TIME);
            }
        }
    }
    else if (pTarget->m_nObjectType == OBJECT_TYPE_DOOR)
    {
        nDC = pTarget->AsSWSDoor()->GetDisarmDC() + MINE_RECOVERY_DC_INCREASE < 1
            ? 1 : pTarget->AsSWSDoor()->GetDisarmDC() + MINE_RECOVERY_DC_INCREASE;
        if (nRoll + nRank >= nDC)
        {
            bSuccess = TRUE;
            nTrapType = pTarget->AsSWSDoor()->m_nTrapType;
            CScriptEvent* pEvent = new CScriptEvent;
            pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_DISARM;
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
        }
    }
    else if (pTarget->m_nObjectType == OBJECT_TYPE_PLACEABLE)
    {
        nDC = pTarget->AsSWSPlaceable()->GetDisarmDC() + MINE_RECOVERY_DC_INCREASE < 1
            ? 1 : pTarget->AsSWSPlaceable()->GetDisarmDC() + MINE_RECOVERY_DC_INCREASE;
        if (nRoll + nRank >= nDC)
        {
            bSuccess = TRUE;
            nTrapType = pTarget->AsSWSPlaceable()->m_nTrapType;
            CScriptEvent* pEvent = new CScriptEvent;
            pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_DISARM;
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
        }
    }
    if (bSuccess)
    {
        CExoString sResRef;
        pItem = new CSWSItem(OBJECT_INVALID);
        if (g_pRules->Get2DArrays()->GetTraps()->GetCExoStringEntry(nTrapType, "ResRef", &sResRef))
        {
            CResRef cResRef(sResRef.CStr());
            pItem->LoadFromTemplate(cResRef);
            if (GetItemRepository(TRUE)->AddItem(&pItem, TRUE, FALSE, TRUE) && pItem != NULL)
                pItem->SetPossessor(GetId(), TRUE, TRUE, OBJECT_INVALID);
            CExoArrayList<OBJECT_ID>* pTraps = GetArea() != NULL ? &GetArea()->m_pTrapList : NULL;
            if (pTraps != NULL)
            {
                CSWSArea* pArea = GetArea();
                if (pArea->m_pTrapList.Contains(oidTarget) == TRUE)
                {
                    CSWSArea* pTrapArea = GetArea();
                    pTrapArea->m_pTrapList.Remove(oidTarget);
                }
            }
        }
        if (GetInParty() && bAwardExperience)
        {
            CSWSCreature* pPlayer = g_pAppManager->GetServerExoApp()->GetPlayerCreature();
            int nExperience;
            if (nDC < pPlayer->m_pStats->GetLevel() + MINE_XP_HARD_LEVEL_MARGIN)
                nExperience = MINE_XP_PER_LEVEL * pPlayer->m_pStats->GetLevel();
            else
                nExperience = MINE_XP_PER_LEVEL_HARD * pPlayer->m_pStats->GetLevel();
            g_pAppManager->GetServerExoApp()->GetPartyTable()->DistributeExperience(nExperience, TRUE);
        }
    }
    else if (nRoll + nRank < nDC - MINE_TRIGGER_FAILURE_MARGIN)
    {
        if (pTarget->AsSWSTrigger() != NULL)
        {
            CScriptEvent* pEvent = new CScriptEvent;
            pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_OBJECT_ENTER;
            pEvent->SetObjectID(0, GetId());
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
        }
        else if (pTarget->AsSWSPlaceable() != NULL || pTarget->AsSWSDoor() != NULL)
        {
            CScriptEvent* pEvent = new CScriptEvent;
            pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_MINE_TRIGGERED;
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
        }
    }
    CSWCCMessageData* pData = new CSWCCMessageData;
    pData->SetObjectID(CSWCCMessageData::SKILL_DATA_CREATURE, GetId());
    pData->SetObjectID(CSWCCMessageData::SKILL_DATA_TARGET, oidTarget);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_NAME, CSWCCMessageData::SKILL_DATA_RECOVER_STRREF);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_ROLL, nRoll);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_RANK, nRank);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_DC, nDC);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_TAKE_20, bAutoRoll);
    if (bOwnTrap == TRUE)
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_OWN_MINE);
    else if (bSuccess == TRUE)
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_SUCCESS);
    else if (bAutoRoll && nRoll + nRank < nDC)
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_RETRY);
    else if (nRoll + nRank < nDC - MINE_RECOVERY_FEEDBACK_FAILURE_MARGIN)
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_CRITICAL_FAILURE);
    else if (nRoll + nRank < nDC)
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_FAILED);
    pData->SetInteger(CSWCCMessageData::SKILL_DATA_DESCRIPTION, CSWCCMessageData::SKILL_DATA_DEMOLITIONS_STRREF);
    BroadcastSkillData(pData);
    StopGuiTimingBar();
    m_bMineActionStarted = FALSE;
    return ACTION_COMPLETE;
}
// PC 0x0054EB00 GOG 0x0054EC20 Xbox 0x001D7BB0
unsigned long CSWSCreature::AIActionDisarmMine(CSWSObjectActionNode* pAction)
{
    int nRoll;
    Vector vPosition;
    float fRange;
    ActivityManager(ACTIVITY_ACTION_OBJECT_INTERACTION);
    OBJECT_ID oidTarget = (OBJECT_ID)pAction->m_pParameter[0];
    CGameObject* pObject = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    unsigned long nResult;
    if (pObject == NULL)
    {
        StopGuiTimingBar();
        m_bMineActionStarted = FALSE;
        nResult = ACTION_FAILED;
    }
    else
    {
        if (!GetIsInUseRange(oidTarget, 0.25f, FALSE))
        {
            GetUseRange(oidTarget, vPosition, fRange, FALSE);
            fRange += 0.25f;
            AddActionToFront(ACTION_DISARM_MINE, pAction->m_nGroupActionId,
                             ACTION_PARAM_OBJECT, &oidTarget,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pAction->m_nGroupActionId,
                             ACTION_PARAM_OBJECT, &oidTarget,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            AddMoveToPointActionToFront(pAction->m_nGroupActionId, vPosition, m_oidArea,
                OBJECT_INVALID, TRUE, fRange, 0.0f, FALSE, 0, FALSE, FALSE, FALSE,
                FALSE, Vector(), 0, 0, FALSE);
            return ACTION_COMPLETE;
        }
        if (!m_bMineActionStarted)
        {
            m_bMineActionStarted = TRUE;
            int nAnimation;
            if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
                nAnimation = CREATURE_ANIMATION_UNLOCK_DOOR;
            else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
                nAnimation = CREATURE_ANIMATION_UNLOCK_CONTAINER;
            else
                nAnimation = CREATURE_ANIMATION_MINE_DISARM_1;
            BOOL bLoop = TRUE;
            float fSpeed = 1.0f;
            float fDuration = 4.5f;
            AddActionToFront(ACTION_DISARM_MINE, pAction->m_nGroupActionId,
                             ACTION_PARAM_OBJECT, &oidTarget,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            AddActionToFront(ACTION_PLAY_ANIMATION, pAction->m_nGroupActionId,
                ACTION_PARAM_INTEGER, &nAnimation, ACTION_PARAM_FLOAT, &fSpeed,
                ACTION_PARAM_FLOAT, &fDuration, ACTION_PARAM_INTEGER, &bLoop,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL);
            AddActionToFront(ACTION_CHANGE_FACING_OBJECT, pAction->m_nGroupActionId,
                             ACTION_PARAM_OBJECT, &oidTarget,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
            StartGuiTimingBar(DISARM_TIMING_DURATION, DISARM_TIMING_TYPE);
            return ACTION_COMPLETE;
        }

        int nDC;
        int nRank = m_pStats->GetSkillRank(CSWRules::SKILL_DEMOLITIONS, NULL);
        BOOL bTakeTwenty = FALSE;
        BOOL bSuccess = FALSE;
        BOOL bOwnMine = FALSE;
        if (m_bCombatState)
            nRoll = rand() % SKILL_CHECK_DIE_SIDES + 1;
        else
        {
            nRoll = SKILL_CHECK_DIE_SIDES;
            bTakeTwenty = TRUE;
        }

        if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
        {
            OBJECT_ID oidCreator = pObject->AsSWSTrigger()->GetCreator();
            CSWSCreature* pCreator = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCreator);
            if (pObject->AsSWSTrigger()->GetCreator() == m_nId ||
                ((g_pAppManager->GetServerExoApp()->GetPartyTable()->GetIsMember(
                    pObject->AsSWSTrigger()->GetCreator()) ||
                  (pCreator != NULL && pCreator->GetStats()->GetIsPC())) &&
                 (g_pAppManager->GetServerExoApp()->GetPartyTable()->GetIsMember(GetId()) ||
                  GetStats()->GetIsPC())))
            {
                bOwnMine = TRUE;
                bSuccess = TRUE;
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_DISARM;
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_DESTROY_OBJECT);
                pObject->AsSWSTrigger()->SetFadeOutTime(DISARM_FADE_OUT_TIME);
            }
            else
            {
                if (pObject->AsSWSTrigger()->GetDisarmDC() < DISARM_MINIMUM_DC)
                    nDC = DISARM_MINIMUM_DC;
                else
                    nDC = pObject->AsSWSTrigger()->GetDisarmDC();
                if (nDC <= DISARM_MAXIMUM_DC && nRoll + nRank >= nDC)
                {
                    bSuccess = TRUE;
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_DISARM;
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_DESTROY_OBJECT);
                    pObject->AsSWSTrigger()->SetFadeOutTime(DISARM_FADE_OUT_TIME);
                }
            }
        }
        else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
        {
            if (pObject->AsSWSDoor()->GetDisarmDC() >= DISARM_MINIMUM_DC)
                nDC = pObject->AsSWSDoor()->GetDisarmDC();
            else
                nDC = DISARM_MINIMUM_DC;
            if (nDC <= DISARM_MAXIMUM_DC && nRoll + nRank >= nDC)
            {
                bSuccess = TRUE;
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_DISARM;
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
        }
        else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
        {
            if (pObject->AsSWSPlaceable()->GetDisarmDC() >= DISARM_MINIMUM_DC)
                nDC = pObject->AsSWSPlaceable()->GetDisarmDC();
            else
                nDC = DISARM_MINIMUM_DC;
            if (nDC <= DISARM_MAXIMUM_DC && nRoll + nRank >= nDC)
            {
                bSuccess = TRUE;
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_DISARM;
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            }
        }

        if (bSuccess)
        {
            CExoArrayList<OBJECT_ID>* pTraps = GetArea() != NULL ? &GetArea()->m_pTrapList : NULL;
            if (pTraps != NULL)
            {
                CSWSArea* pArea = GetArea();
                if (pArea->m_pTrapList.Contains(oidTarget) == TRUE)
                {
                    CSWSArea* pTrapArea = GetArea();
                    pTrapArea->m_pTrapList.Remove(oidTarget);
                }
            }
            if (GetInParty())
            {
                CSWSCreature* pPlayer = g_pAppManager->GetServerExoApp()->GetPlayerCreature();
                int nExperience;
                if (nDC < pPlayer->m_pStats->GetLevel() + MINE_XP_HARD_LEVEL_MARGIN)
                    nExperience = MINE_XP_PER_LEVEL * pPlayer->m_pStats->GetLevel();
                else
                    nExperience = MINE_XP_PER_LEVEL_HARD * pPlayer->m_pStats->GetLevel();
                g_pAppManager->GetServerExoApp()->GetPartyTable()->DistributeExperience(nExperience, TRUE);
            }
        }
        else
        {
            GetClientCreature()->PlaySoundSetSound(DISARM_FAILED_SOUND, TRUE);
            if (nRoll + nRank < nDC - DISARM_CRITICAL_FAILURE_MARGIN)
            {
                if (pObject->AsSWSTrigger() != NULL)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_OBJECT_ENTER;
                    pEvent->SetObjectID(0, GetId());
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                }
                else if (pObject->AsSWSPlaceable() != NULL || pObject->AsSWSDoor() != NULL)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_MINE_TRIGGERED;
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, GetId(), oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                }
            }
        }
        CSWCCMessageData* pData = new CSWCCMessageData;
        pData->SetObjectID(CSWCCMessageData::SKILL_DATA_CREATURE, GetId());
        pData->SetObjectID(CSWCCMessageData::SKILL_DATA_TARGET, oidTarget);
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_NAME, CSWCCMessageData::SKILL_DATA_DISARM_STRREF);
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_ROLL, nRoll);
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_RANK, nRank);
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_DC, nDC);
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_TAKE_20, bTakeTwenty);
        if (bOwnMine == TRUE)
            pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_OWN_MINE);
        else if (bSuccess == TRUE)
            pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_SUCCESS);
        else if (bTakeTwenty && nRoll + nRank < nDC)
            pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_RETRY);
        else if (nRoll + nRank < nDC - DISARM_CRITICAL_FAILURE_MARGIN)
            pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_CRITICAL_FAILURE);
        else if (nRoll + nRank < nDC)
            pData->SetInteger(CSWCCMessageData::SKILL_DATA_RESULT, CSWCCMessageData::SKILL_RESULT_FAILED);
        pData->SetInteger(CSWCCMessageData::SKILL_DATA_DESCRIPTION, CSWCCMessageData::SKILL_DATA_DEMOLITIONS_STRREF);
        BroadcastSkillData(pData);
        StopGuiTimingBar();
        m_bMineActionStarted = FALSE;
        nResult = ACTION_COMPLETE;
    }
    return nResult;
}
// PC 0x005513E0 GOG 0x00551500 Xbox 0x001DA440
void CSWSCreature::AddToInvitationsOffered(OBJECT_ID oidCreature)
{
    unsigned long nDay;
    unsigned long nTime;
    CSWSInvitationDetails invitation;

    g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    invitation.m_oidCreature = oidCreature;
    invitation.m_nDay = nDay;
    invitation.m_nTime = nTime;

    if (m_pInvitationsOffered == NULL)
    {
        m_pInvitationsOffered = new CExoArrayList<CSWSInvitationDetails>(0);
    }
    m_pInvitationsOffered->Add(invitation);
}
// PC 0x00552B90 GOG 0x00552CB0 Xbox 0x001DBB20
unsigned long CSWSCreature::DriveUpdateLocation(BOOL bRun)
{
    if (m_nAIUpdateDifference == 0)
        return ACTION_IN_PROGRESS;
    if (m_pcPathfindInformation->m_pWayPoints == NULL)
        return ACTION_FAILED;
    int nResult = ACTION_IN_PROGRESS;
    Vector vPosition;
    float fRate = bRun ? GetRunRate() : GetWalkRate();
    if (GetAnimation() == CREATURE_ANIMATION_FOOTSTEP_MOVE_10078 ||
        GetAnimation() == CREATURE_ANIMATION_FOOTSTEP_MOVE_10079)
        fRate = 1600.0f;
    float fMoveFactor = m_fDriveModeMoveFactor;
    fRate *= fMoveFactor;
    Vector vTarget(m_pcPathfindInformation->m_pWayPoints[0],
                   m_pcPathfindInformation->m_pWayPoints[1], 0.0f);
    vTarget.m_fZ = GetArea()->ComputeHeight(vTarget, FALSE, NULL);
    Vector vDelta = vTarget - m_vPosition;
    Vector vDirection = normalize(vDelta);
    float fDistance = m_nAIUpdateDifference * fRate;
    fDistance /= 1000000.0f;
    if (fDistance * fDistance >= vDelta * vDelta)
    {
        vPosition = vTarget;
        nResult = ACTION_COMPLETE;
    }
    else
        vPosition = m_vPosition + vDirection * fDistance;
    if (!GetArea()->NoCreaturesOnLine(m_vPosition, vPosition,
            GetPathfindInformation(), TRUE, FALSE, NULL, FALSE, NULL))
        return ACTION_FAILED;
    AutoCloseGUIPanels();
    UpdateSubareasOnMoveTo(m_vPosition, vPosition, FALSE, NULL, TRUE);
    OBJECT_ID oidDoor = GetArea()->GetDoorCrossed(m_vPosition, vPosition);
    if (oidDoor != OBJECT_INVALID)
    {
        CSWSDoor* pDoor = g_pAppManager->GetServerExoApp()->GetDoorByGameObjectID(oidDoor);
        if (pDoor != NULL && pDoor->GetIsLinked() && pDoor->m_nOpenState != CSWSDoor::OPEN_STATE_CLOSED)
        {
            CScriptEvent* pEvent = new CScriptEvent;
            pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_CLICK;
            pEvent->SetObjectID(0, GetId());
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                0, 0, m_nId, oidDoor, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
            return ACTION_FAILED;
        }
    }
    vPosition.m_fZ = GetArea()->ComputeHeight(vPosition, FALSE, NULL);
    SetPosition(vPosition, TRUE, TRUE, FALSE);
    return nResult;
}
// PC 0x00552ED0 GOG 0x00552FF0 Xbox 0x001DBE70
BOOL CSWSCreature::ReplyToInvitation(int nReply, OBJECT_ID oidInviter)
{
    BOOL bReturn;

    bReturn = FALSE;
    CSWSCreature* pInviter = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidInviter);
    if (pInviter != NULL && pInviter->GetIsInInvitationsOffered(GetId()) == TRUE &&
        m_oidInvitedBy == oidInviter)
    {
        switch (nReply)
        {
        case INVITATION_REPLY_ACCEPT:
            if (pInviter->GetFaction() != NULL)
            {
                pInviter->GetFaction()->AddMember(GetId());
                bReturn = TRUE;
            }
            break;
        case INVITATION_REPLY_REJECT:
            bReturn = TRUE;
            break;
        case INVITATION_REPLY_IGNORE:
            AddToInvitationsIgnored(oidInviter);
            bReturn = TRUE;
            break;
        }
        if (bReturn)
        {
            pInviter->RemoveFromInvitationsOffered(GetId());
            SetInvitedToParty(FALSE);
            m_oidInvitedBy = OBJECT_INVALID;
        }
    }
    return bReturn;
}
// PC 0x005514B0 GOG 0x005515D0 Xbox 0x001DA4F0
void CSWSCreature::AddToInvitationsIgnored(OBJECT_ID oidCreature)
{
    unsigned long nDay;
    unsigned long nTime;
    CSWSInvitationDetails invitation;

    g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    invitation.m_oidCreature = oidCreature;
    invitation.m_nDay = nDay;
    invitation.m_nTime = nTime;

    if (m_pInvitationsIgnored == NULL)
    {
        m_pInvitationsIgnored = new CExoArrayList<CSWSInvitationDetails>(0);
    }
    m_pInvitationsIgnored->Add(invitation);
}
// PC 0x00552F80 GOG 0x005530A0 Xbox 0x001DBF20
unsigned long CSWSCreature::AIActionJumpToObject(CSWSObjectActionNode* pAction)
{
    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE ||
        m_pcPathfindInformation == NULL)
        return ACTION_FAILED;

    OBJECT_ID oidTarget = (OBJECT_ID)pAction->m_pParameter[0];
    BOOL bCheckObjects = TRUE;
    if (pAction->m_nNumParams > 1)
        bCheckObjects = (int)pAction->m_pParameter[1];

    CGameObject* pObject =
        g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pObject == NULL || pObject->AsSWSObject() == NULL)
        return ACTION_FAILED;

    CSWSArea* pArea = pObject->AsSWSObject()->GetArea();
    Vector vPosition;
    Vector vOrientation;
    Vector vSafePosition;
    switch (pObject->m_nObjectType)
    {
    case SW_OBJECT_TYPE_DOOR:
        {
            CSWSDoor* pDoor = pObject->AsSWSDoor();
            CSWSDoor* pTargetDoor = pObject->AsSWSDoor();
            Vector vApproach = pDoor->m_vPosition - pTargetDoor->m_vOrientation;
            vPosition = pDoor->GetNearestActionPoint(vApproach, TRUE);
            vPosition = vPosition -
                (2.0f * m_pcPathfindInformation->GetCreaturePersonalSpace()) *
                pDoor->m_vOrientation;
            vOrientation = normalize(vPosition - pDoor->m_vPosition);
        }
        break;
    case SW_OBJECT_TYPE_WAYPOINT:
        vPosition = pObject->AsSWSObject()->m_vPosition;
        vOrientation = pObject->AsSWSObject()->m_vOrientation;
        break;
    default:
        vPosition = ((CSWSObject*)pObject)->m_vPosition;
        {
            CSWSObject* pTarget = pObject->AsSWSObject();
            vOrientation = normalize(pTarget->m_vPosition - vPosition);
        }
        break;
    }

    if (pArea == NULL)
    {
        if (pObject->AsSWSCreature() == NULL)
            return ACTION_FAILED;
        CSWSCreature* pCreature = pObject->AsSWSCreature();
        OBJECT_ID oidArea = pCreature->m_oidDesiredArea;
        pArea = g_pAppManager->GetServerExoApp()->GetAreaByGameObjectID(oidArea);
        vPosition = pCreature->m_vDesiredAreaLocation;
        if (pArea == NULL)
            return ACTION_FAILED;
    }

    m_pcPathfindInformation->ResetInterTileSearchData();
    m_pcPathfindInformation->ResetGridSearchData();
    m_pcPathfindInformation->m_oidSelf = GetId();
    if (pArea->ComputeSafeLocation(vPosition, JUMP_TO_OBJECT_SEARCH_RADIUS,
            m_pcPathfindInformation, bCheckObjects, &vSafePosition) == TRUE)
    {
        AutoCloseGUIPanels(FALSE);
        CutWaypointPath();
        float fX = m_vOrientation.m_fX;
        float fY = m_vOrientation.m_fY;
        OBJECT_ID oidLeader = g_pAppManager->GetClientExoApp()->
            GetSWParty()->m_aPartyMemberData[0].m_oidCreature;
        if (GetId() == g_pAppManager->GetServerExoApp()->ClientToServerObjectId(
                oidLeader))
        {
            g_pAppManager->GetClientExoApp()->GetSWParty()->ResetAllFollowData(
                vSafePosition, Yaw(normalize(Vector(fX, fY, 0.0f))), TRUE);
        }
        CServerExoAppInternal* pServer = g_pAppManager->GetServerExoApp()->
            m_pcExoAppInternal;
        CSWSPlayer* pPlayer = pServer->GetClientObjectByObjectId(m_nId);
        SetOrientation(vOrientation);
        if (pArea == GetArea())
        {
            SetPosition(vSafePosition, TRUE, TRUE, FALSE);
            UpdateSubareasOnJumpPosition(vSafePosition, pArea->GetId(), TRUE);
        }
        else
        {
            if (pPlayer != NULL)
                UpdateSubareasOnJumpPosition(vSafePosition, OBJECT_INVALID, TRUE);
            AddToArea(pArea, vSafePosition.m_fX, vSafePosition.m_fY,
                vSafePosition.m_fZ, FALSE, FALSE);
            if (pPlayer == NULL)
                UpdateSubareasOnJumpPosition(vSafePosition, pArea->GetId(), TRUE);
            else
            {
                AddActionToFront(ACTION_AREA_WAIT, pAction->m_nGroupActionId,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL);
            }
        }
        AddActionToFront(ACTION_CHECK_INTER_AREA_PATHFINDING, pAction->m_nGroupActionId,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
            0, NULL);
        m_bJumpedRecently = TRUE;
        return ACTION_COMPLETE;
    }
    m_pcPathfindInformation->ResetInterAreaSearchData();
    return ACTION_FAILED;
}
// PC 0x00553480 GOG 0x005535A0 Xbox 0x001DC520
unsigned long CSWSCreature::AIActionJumpToPoint(CSWSObjectActionNode* pAction)
{
    if (GetDead() != TRUE && GetIsPCDying() != TRUE && GetDeadTemp() != TRUE &&
        m_pcPathfindInformation != NULL)
    {
        if (GetArea() == NULL &&
            g_pAppManager->GetServerExoApp()->GetModule()->IsObjectInLimbo(GetId()))
        {
            g_pAppManager->GetServerExoApp()->GetModule()->RemoveObjectFromLimbo(GetId());
        }

        BOOL bUseSafeLocation = TRUE;
        float fRadius = JUMP_TO_OBJECT_SEARCH_RADIUS;
        float fOrientationX = m_vOrientation.m_fX;
        float fOrientationY = m_vOrientation.m_fY;
        float fX;
        memcpy(&fX, &pAction->m_pParameter[0], sizeof(float));
        float fY;
        memcpy(&fY, &pAction->m_pParameter[1], sizeof(float));
        float fZ;
        memcpy(&fZ, &pAction->m_pParameter[2], sizeof(float));
        OBJECT_ID oidArea = (OBJECT_ID)pAction->m_pParameter[3];
        if (pAction->m_nNumParams >= 5)
            bUseSafeLocation = (int)pAction->m_pParameter[4];
        if (pAction->m_nNumParams >= 6)
            memcpy(&fRadius, &pAction->m_pParameter[5], sizeof(float));
        if (pAction->m_nNumParams >= 7)
        {
            memcpy(&fOrientationX, &pAction->m_pParameter[6], sizeof(float));
            memcpy(&fOrientationY, &pAction->m_pParameter[7], sizeof(float));
        }
        EXOLOG("\nJumping to Point %f %f %f, Area %x\n", fX, fY, fZ, oidArea);

        CSWSArea* pArea = GetArea();
        CGameObject* pObject;
        unsigned char nResult = g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject(
                oidArea, &pObject);
        if (nResult == CGameObjectArray::SUCCESS &&
            pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_AREA)
        {
            pArea = pObject->AsSWSArea();
            m_pcPathfindInformation->ResetInterTileSearchData();
            m_pcPathfindInformation->ResetGridSearchData();
            Vector vSafePosition;
            m_pcPathfindInformation->m_oidSelf = GetId();
            if (pArea->ComputeSafeLocation(Vector(fX, fY, fZ), fRadius,
                    m_pcPathfindInformation, bUseSafeLocation != FALSE, &vSafePosition) == TRUE)
            {
                EXOLOG("Jumping To Point:Found safe point at %f %f\n", vSafePosition.m_fX, vSafePosition.m_fY);
                AutoCloseGUIPanels(FALSE);
                CutWaypointPath();
                OBJECT_ID oidLeader = g_pAppManager->GetClientExoApp()->GetSWParty()->m_aPartyMemberData[0].m_oidCreature;
                if (GetId() == g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidLeader))
                {
                    g_pAppManager->GetClientExoApp()->GetSWParty()->ResetAllFollowData(
                        vSafePosition, Yaw(normalize(Vector(fOrientationX, fOrientationY, 0.0f))), TRUE);
                }
                CServerExoAppInternal* pServer = g_pAppManager->GetServerExoApp()->m_pcExoAppInternal;
                CSWSPlayer* pPlayer = pServer->GetClientObjectByObjectId(m_nId);
                if (pArea == GetArea())
                {
                    SetPosition(vSafePosition, TRUE, TRUE, FALSE);
                    UpdateSubareasOnJumpPosition(vSafePosition, pArea->GetId(), TRUE);
                }
                else
                {
                    if (pPlayer != NULL)
                        UpdateSubareasOnJumpPosition(vSafePosition, OBJECT_INVALID, TRUE);
                    AddToArea(pArea, vSafePosition.m_fX, vSafePosition.m_fY, vSafePosition.m_fZ, FALSE, FALSE);
                    if (pPlayer == NULL)
                        UpdateSubareasOnJumpPosition(vSafePosition, pArea->GetId(), TRUE);
                    else
                    {
                        AddActionToFront(ACTION_AREA_WAIT, pAction->m_nGroupActionId,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                            0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                    }
                }
                SetOrientation(normalize(Vector(fOrientationX, fOrientationY, 0.0f)));
                AddActionToFront(ACTION_CHECK_INTER_AREA_PATHFINDING, pAction->m_nGroupActionId,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL,
                    0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL);
                m_bJumpedRecently = TRUE;
                return ACTION_COMPLETE;
            }
            EXOLOG("Jumping To Point:Cannot find safe point\n");
            m_pcPathfindInformation->ResetInterAreaSearchData();
        }
    }
    return ACTION_FAILED;
}

// Dead code: not in the PC executable
BOOL CSWSCreature::CheckUseMagicDeviceSkill(CSWSItem* pItem, int nRestrictionType)
{
    return FALSE;
}
// PC 0x00553850 GOG 0x00553970 Xbox 0x001DC920
int CSWSCreature::WalkUpdateLocation_QuickWalk(BOOL bResetTime)
{
    if (m_nClientState == 0)
        return ACTION_COMPLETE;
    int nAnimationState = m_nAnimationState;
    if (nAnimationState == 1 ||
        GetDead() || GetIsPCDying() || GetDeadTemp())
        return ACTION_COMPLETE;
    unsigned long nDay = 0, nTime = 0, nElapsedDays = 0;
    g_pAppManager->GetServerExoApp()->GetActiveTimer(GetId())->GetWorldTime(&nDay, &nTime);
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->SubtractWorldTimes(
        nDay, nTime, m_nLastWalkDay, m_nLastWalkTime, &nElapsedDays, &m_nWalkElapsedTime);
    if (bResetTime)
    {
        m_nWalkElapsedTime = 0;
        m_nLastWalkDay = nDay;
        m_nLastWalkTime = nTime;
    }
    if (m_nAnimationState == 3)
    {
        int nResult = WalkUpdateLocation_QuickWalk_FollowLeader();
        m_nLastWalkDay = nDay;
        m_nLastWalkTime = nTime;
        return nResult;
    }
    if (m_nAnimationState == ANIMATION_STATE_HOLD)
    {
        int nResult = ACTION_IN_PROGRESS;
        m_nLastWalkDay = nDay;
        m_nLastWalkTime = nTime;
        return nResult;
    }
    if (m_nAnimationState == ANIMATION_STATE_FORCE_PUSH ||
        m_nAnimationState == ANIMATION_STATE_FORCE_JUMP ||
        m_nAnimationState == ANIMATION_STATE_FORCE_JUMP_TARGET)
    {
        int nResult = WalkUpdateLocation_QuickWalk_ForcePushed();
        m_nLastWalkDay = nDay;
        m_nLastWalkTime = nTime;
        return nResult;
    }
    if (GetPathfindInformation()->m_bTimeout)
    {
        unsigned long nCurrentDay, nCurrentTime;
        g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(
            &nCurrentDay, &nCurrentTime);
        unsigned long nTimeoutTime = GetPathfindInformation()->m_nTimeoutTime;
        unsigned long nTimeoutDay = GetPathfindInformation()->m_nTimeoutDay;
        if (g_pAppManager->GetServerExoApp()->GetWorldTimer()->CompareWorldTimes(
                nCurrentDay, nCurrentTime, nTimeoutDay, nTimeoutTime) >= 0)
        {
            GetPathfindInformation()->HandlePathfindError(0,
                "Force Timeout, executing a forced move to point.");
            Vector vTarget(GetPathfindInformation()->m_fNewPointEndX,
                            GetPathfindInformation()->m_fNewPointEndY,
                            GetPathfindInformation()->m_fNewPointEndZ);
            OBJECT_ID oidArea = GetPathfindInformation()->m_oidNewPointEndArea;
            CSWSForcedAction forcedAction;
            forcedAction.m_oidTargetArea = oidArea;
            forcedAction.m_vTargetLocation = vTarget;
            forcedAction.m_oidTargetObject =
                GetPathfindInformation()->m_oidMovingTo;
            m_nAnimationState = ANIMATION_STATE_MOVE_COMPLETE;
            ForceMoveToPoint(&forcedAction);
            CSWSObjectActionNode* pAction = m_lQueuedActions.RemoveHead();
            if (pAction->m_nActionId == ACTION_MOVE_TO_POINT)
            {
                m_pCurrentActionNode = NULL;
                delete pAction;
                m_nStartActionCalendarDay = 0;
                m_nStartActionTimeOfDay = 0;
            }
            else
                m_lQueuedActions.AddHead(pAction);
            SetAnimation(GetPauseReadyAnimation());
            CPathfindInformation* pPathfind = GetPathfindInformation();
            pPathfind->m_bTimeout = FALSE;
            pPathfind->m_nTimeoutDay = 0;
            pPathfind->m_nTimeoutTime = 0;
            return ACTION_COMPLETE;
        }
    }
    if (m_nWalkElapsedTime == 0)
        return ACTION_IN_PROGRESS;
    m_nLastWalkDay = nDay;
    m_nLastWalkTime = nTime;
    CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
    float fRate;
    if (GetActivity(ACTIVITY_STEALTH) && !m_pStats->HasFeat(CSWFeat::FEAT_STEALTH_RUN))
        fRate = GetWalkRate();
    else if (!m_bRun)
    {
        if (m_nAIState & AI_STATE_CAN_MOVE)
            SetAnimation(CREATURE_ANIMATION_WALK);
        fRate = GetWalkRate();
    }
    else
    {
        if (m_nAIState & AI_STATE_CAN_MOVE)
            SetAnimation(CREATURE_ANIMATION_RUN);
        fRate = GetRunRate();
    }
    if (fRate == 0.0f)
        return ACTION_IN_PROGRESS;
    if (GetInParty() && HasAction(ACTION_FOLLOW_LEADER))
    {
        int nMember = g_pAppManager->GetClientExoApp()->GetSWParty()->GetIndex(GetClientCreature()->GetId());
        if (nMember >= 0)
        {
#ifdef _XBOX
            CSWPartyMemberData* pMember = pParty->GetMemberData(nMember);
#else
            CSWPartyMemberData* pMember = &pParty->m_aPartyMemberData[nMember];
#endif
            Vector vDifference = pMember->m_vFollowPosition - pMember->m_vFormationPosition;
            float fSquaredDistance = vDifference * vDifference;
            float fFollowRate;
            if (fSquaredDistance >= 0.001f)
            {
                fFollowRate = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0)->GetSWAnimationSpeed();
                if (GetRunRate() > fFollowRate * 1000.0f) fRate = (GetRunRate());
                else fRate = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0)->GetSWAnimationSpeed() * 1000.0f;
            }
            if (fSquaredDistance <= 1.0f) fRate = (fRate * 0.9f); else if (fSquaredDistance <= 225.0f) fRate = (fRate * 1.2f); else fRate = (fRate * 1.5f);
        }
    }
    float fSpeedFactor = ComputeSpeedFactor(fRate, m_nWalkElapsedTime);
    fRate = (fSpeedFactor + m_fMovementRate) * m_nWalkElapsedTime * fRate;
    fRate *= 0.5f;
    fRate *= 0.000001f;
    if (NPCTurbo)
        fRate *= 15.0;
    m_fMovementRate = fSpeedFactor;
    Vector vPosition, vDirection;
    CExoArrayList<OBJECT_ID> lstIntersectingSubAreas;
    int nPoint = m_pcPathfindInformation->m_nCurrentWayPoint;
    BOOL bAtEnd = WalkUpdateLocationDistance(fRate, &vPosition, &vDirection, &lstIntersectingSubAreas);
    float fHeight = vPosition.m_fZ - m_vPosition.m_fZ;
    if (fHeight <= -0.001f || fHeight >= 0.001f)
    {
        Vector vSlope(fRate, 0.0f, fHeight);
        Vector vSlopeDisplacement = fRate * normalize(vSlope);
        GetPathfindInformation()->m_nCurrentWayPoint = nPoint;
        bAtEnd = WalkUpdateLocationDistance(vSlopeDisplacement.m_fX,
            &vPosition, &vDirection, &lstIntersectingSubAreas);
    }
    AutoCloseGUIPanels();
    UpdateSubareasOnMoveTo(m_vPosition, vPosition, TRUE, &lstIntersectingSubAreas);
    SetPosition(vPosition, TRUE, TRUE, FALSE);
    if (GetInParty())
    {
        OBJECT_ID oidClient = g_pAppManager->GetClientExoApp()->ServerToClientObjectId(GetId());
        int nMember = g_pAppManager->GetClientExoApp()->GetSWParty()->GetIndex(oidClient);
        if (nMember != -1)
        {
#ifdef _XBOX
            CSWParty* pCurrentParty = g_pAppManager->GetClientExoApp()->GetSWParty();
            CSWPartyMemberData* pMember = pCurrentParty->GetMemberData(nMember);
#else
            CSWParty* pCurrentParty = g_pAppManager->GetClientExoApp()->GetSWParty(); CSWPartyMemberData* pMember = &pCurrentParty->m_aPartyMemberData[nMember];
#endif
            if (pMember != NULL)
                pMember->m_vLastPosition = vPosition;
        }
    }
    vDirection.m_fZ = 0.0f;
    vDirection.Normalize();
    SetOrientation(vDirection);
    if (m_bInParty)
    {
        if (g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0) != NULL)
        {
            CSWCCreature* pLeader =
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
            if (GetId() == g_pAppManager->GetServerExoApp()
                    ->ClientToServerObjectId(pLeader->GetId()))
            {
                CSWParty* pLeaderParty = g_pAppManager->GetClientExoApp()->GetSWParty();
                pLeaderParty->m_cFollowPaths.ProcessPoint(vPosition, Yaw(vDirection), 0.5f);
                CSWCCreature* pClientCreature = GetClientCreature();
                if (pClientCreature != NULL)
                    pClientCreature->ResetCameraToFollow();
            }
        }
        if (m_bInParty)
        {
            OBJECT_ID oidClient = g_pAppManager->GetClientExoApp()->ServerToClientObjectId(GetId());
            int nMember = g_pAppManager->GetClientExoApp()->GetSWParty()->GetIndex(oidClient);
            if (nMember != -1)
            {
                CSWParty* pCurrentParty = g_pAppManager->GetClientExoApp()->GetSWParty();
#ifdef _XBOX
                CSWPartyMemberData* pMember = pCurrentParty->GetMemberData(nMember);
#else
                CSWPartyMemberData* pMember = &pCurrentParty->m_aPartyMemberData[nMember];
#endif
                CSWPartyFollowDataArray* pFollowPaths = &pCurrentParty->m_cFollowPaths;
                OBJECT_ID oidLeaderClient = pCurrentParty->m_aPartyMemberData[0].m_oidCreature;
                OBJECT_ID oidLeader = g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidLeaderClient);
                CSWSCreature* pLeader = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidLeader);
                Vector vDifference;
                if (pLeader != NULL)
                {
#ifdef _XBOX
                    if (pLeader == NULL && pFollowPaths != NULL)
                        return ACTION_FAILED;
#endif
                    vDifference = pLeader->m_vPosition - pMember->m_vLeaderPosition;
                    if (HasAction(ACTION_FOLLOW_LEADER) && !bAtEnd && vDifference * vDifference >= NWSCREATURE_FOLLOW_PATH_WAIT_DISTANCE_SQUARED)
                    {
                        g_pAppManager->GetClientExoApp()->GetSWParty()->RecaulateFollowPoint();
                        Vector vFollowPosition = pMember->m_vFormationPosition;
                        int nFollowPoint = pMember->m_nFormationPathIndex;
                        float fFacing = pFollowPaths->GetPathData(nFollowPoint)->m_fFacing;
                        pMember->m_vFollowPosition = vFollowPosition;
                        pMember->m_nFollowPathIndex = nFollowPoint;
                        Vector vOffsetPosition = vFollowPosition + Quaternion(Vector(0.0f, 0.0f, 1.0f), DegToRad(fFacing)) * pMember->m_vFormationOffset;
                        vOffsetPosition.m_fZ = GetArea()->ComputeHeight(vOffsetPosition, TRUE, NULL);
                        Vector vSafePosition;
                        BOOL bSafe = FALSE;
                        if (pMember->m_nCharacterIndex == CSWPartyMemberData::FOLLOW_OFFSET_WAIT_DEST && GetArea()->TestSafeLocationPoint(vOffsetPosition, m_pcPathfindInformation))
                        {
                            vSafePosition = vOffsetPosition;
                            bSafe = TRUE;
                        }
                        else if (pMember->m_nCharacterIndex == CSWPartyMemberData::FOLLOW_PATH_WAIT_DEST &&
                            GetArea()->TestSafeLocationPoint(vFollowPosition, m_pcPathfindInformation))
                        {
                            vSafePosition = vFollowPosition;
                            bSafe = TRUE;
                        }
                        if (bSafe)
                        {
                            m_nAnimationState = ANIMATION_STATE_MOVE_UNINITIALIZED;
                            GetPathfindInformation()->m_vTargetPosition = vSafePosition;
                            CSWSObjectActionNode* pAction = GetAction(ACTION_MOVE_TO_POINT);
                            if (pAction != NULL)
                            {
                                pAction->m_pParameter[0] = *(void**)&vSafePosition.m_fX;
                                pAction->m_pParameter[1] = *(void**)&vSafePosition.m_fY;
                                pAction->m_pParameter[2] = *(void**)&vSafePosition.m_fZ;
                            }
                        }
                        return ACTION_IN_PROGRESS;
                    }
                }
                if (HasAction(ACTION_MOVE_TO_POINT) && !bAtEnd)
                {
                    CSWSObjectActionNode* pMoveAction = GetAction(ACTION_MOVE_TO_POINT);
                    Vector vDestination;
                    (void)&vDestination.m_fZ;
                    if (pMoveAction != NULL)
                    {
                        *(void**)&vDestination.m_fX = pMoveAction->m_pParameter[0];
                        *(void**)&vDestination.m_fY = pMoveAction->m_pParameter[1];
                        *(void**)&vDestination.m_fZ = pMoveAction->m_pParameter[2];
                    }
                    m_nAnimationState = ANIMATION_STATE_MOVE_UNINITIALIZED;
                    GetPathfindInformation()->m_vTargetPosition = vDestination;
                }
            }
        }
    }
    OBJECT_ID oidTarget = m_pcPathfindInformation->m_oidMovingTo;
    CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (pTarget != NULL)
    {
        if (pTarget->m_nObjectType == SW_OBJECT_TYPE_TRIGGER)
        {
            if (!pTarget->AsSWSTrigger()->m_bTrap &&
                GetIsInUseRange(oidTarget, 0.0f, FALSE))
            {
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_CLICK;
                pEvent->SetObjectID(0, m_nId);
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, m_nId, oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE);
                return ACTION_COMPLETE;
            }
        }
        else if (pTarget->m_nObjectType == SW_OBJECT_TYPE_DOOR)
        {
            CSWSDoor* pDoor = pTarget->AsSWSDoor();
            if (pDoor->GetIsLinked() && GetIsInUseRange(oidTarget, 0.0f, FALSE))
            {
                if (pDoor->m_nOpenState == CSWSDoor::OPEN_STATE_CLOSED)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PATH_BLOCKED;
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, oidTarget, m_nId, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                    SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE);
                    return ACTION_IN_PROGRESS;
                }
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_CLICK;
                pEvent->SetObjectID(0, m_nId);
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, m_nId, oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE);
                return ACTION_COMPLETE;
            }
        }
        else if (pTarget->m_nObjectType == SW_OBJECT_TYPE_CREATURE)
        {
            Vector vTarget = pTarget->AsSWSCreature()->m_vPosition;
#ifdef _XBOX
            Vector vLastTarget = m_pcPathfindInformation->m_vTargetPosition;
#else
            Vector vLastTarget = GetPathfindInformation()->m_vTargetPosition;
#endif
            Vector vTargetDifference = vTarget - vLastTarget;
#ifdef _XBOX
            AurDrawLine(vTarget, vTarget + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), 0);
            AurDrawLine(vLastTarget, vLastTarget + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), 0);
            AurDrawLine(vLastTarget + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), vTarget + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), 0);
            AurDrawLine(m_vPosition + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), vTarget + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), 0);
            AurDrawLine(m_vPosition + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), vLastTarget + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), 0);
#endif
            if (vTargetDifference * vTargetDifference >=
                NWSCREATURE_WALK_TARGET_REFRESH_DISTANCE_SQUARED)
            {
                m_nAnimationState = ANIMATION_STATE_MOVE_UNINITIALIZED;
                GetPathfindInformation()->m_vTargetPosition = vTarget;
                return ACTION_IN_PROGRESS;
            }
        }
    }
    if (bAtEnd == TRUE && m_nAnimationState != ANIMATION_STATE_MOVE_PENDING)
    {
        GetPathfindInformation()->ResetAtEndOfPath();
        m_nAnimationState = ANIMATION_STATE_MOVE_COMPLETE;
        m_nPathBlockedCount = 0;
        if (m_lQueuedActions.GetHeadPos() != NULL)
        {
            CSWSObjectActionNode* pAction = m_lQueuedActions.RemoveHead();
            if (pAction->m_nActionId == ACTION_MOVE_TO_POINT)
            {
                m_pCurrentActionNode = NULL;
                delete pAction;
                m_nStartActionCalendarDay = 0;
                m_nStartActionTimeOfDay = 0;
            }
            else
                m_lQueuedActions.AddHead(pAction);
        }
        SetAnimation(GetPauseReadyAnimation());
        return ACTION_COMPLETE;
    }
    return ACTION_IN_PROGRESS;
}
// PC 0x00554710 GOG 0x00554830 Xbox 0x001DD850
unsigned long CSWSCreature::AIActionDrive(CSWSObjectActionNode* pAction)
{
    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE)
        return ACTION_FAILED;
    Vector vRequested;
    memcpy(&vRequested.m_fX, &pAction->m_pParameter[0], sizeof(float));
    memcpy(&vRequested.m_fY, &pAction->m_pParameter[1], sizeof(float));
    int nDirection = (int)pAction->m_pParameter[2];
    int nDriveMode = (int)pAction->m_pParameter[3];
    unsigned long nFlags = (unsigned long)pAction->m_pParameter[4];
    int nRepeat = (int)pAction->m_pParameter[5];
    BOOL bNewPath = (int)pAction->m_pParameter[6];
    CSWSArea* pArea = GetArea();
    if (pArea == NULL)
        return ACTION_FAILED;
    m_bDriveMode = TRUE;
    if (m_bForcedWalk == TRUE && (nFlags & DRIVE_RUN) == DRIVE_RUN)
        nFlags = (nFlags & ~DRIVE_RUN) | DRIVE_FORWARD;
    Vector vDestination = m_vPosition;
    if (bNewPath)
    {
        m_fDriveModeMoveFactor = 1.0f;
        pAction->m_pParameter[6] = NULL;
        EXOLOG("AIActionDrive: new path at %f %f %f\n",
            m_vPosition.m_fX, m_vPosition.m_fY, m_vPosition.m_fZ);
        double fAngle = (nDirection / 10.0) * NWSCREATURE_DRIVE_RADIANS_PER_DEGREE;
        Vector vFacing(cos(fAngle), sin(fAngle), 0.0f);
        float fMovementFactor = 1.0f;
        float fDistance = 0.0f;
        Vector vMovement;
        if (nFlags & DRIVE_STRAFE_LEFT)
        {
            vMovement += Vector(-vFacing.m_fY, vFacing.m_fX, 0.0f);
            fDistance = 0.8f;
        }
        else if (nFlags & DRIVE_STRAFE_RIGHT)
        {
            vMovement += Vector(vFacing.m_fY, -vFacing.m_fX, 0.0f);
            fDistance = 0.8f;
        }
        if ((nFlags & DRIVE_RUN) == DRIVE_RUN)
        {
            vMovement += vFacing;
            fDistance = GetRunRate() * 0.0004f;
        }
        else if (nFlags & DRIVE_FORWARD)
        {
            vMovement += vFacing;
            fDistance = GetWalkRate() * 0.0004f;
        }
        else if (nFlags & DRIVE_BACKWARD)
        {
            vMovement -= vFacing;
            fDistance = GetWalkRate() * 0.0004f;
        }
        if (nFlags & DRIVE_TURN_LEFT)
        {
            Quaternion qTurn = YawPitchRoll(30.0f, 0.0f, 0.0f);
            vMovement = qTurn * vMovement;
            vFacing = qTurn * vFacing;
        }
        else if (nFlags & DRIVE_TURN_RIGHT)
        {
            Quaternion qTurn = YawPitchRoll(-30.0f, 0.0f, 0.0f);
            vMovement = qTurn * vMovement;
            vFacing = qTurn * vFacing;
        }
        vFacing.Normalize();
        SetOrientation(vFacing);
        vMovement.Normalize();
        Vector vSafePosition;
        Vector vDelta = vRequested - m_vPosition;
        if (vDelta * vDelta > 0.25f &&
            pArea->ComputeSafeLocation(
                vRequested, 0.5f, GetPathfindInformation(), FALSE, &vSafePosition))
            SetPosition(vSafePosition, TRUE, TRUE, FALSE);
        else
            vSafePosition = m_vPosition;
        float fStartX = m_vPosition.m_fX;
        float fStartY = m_vPosition.m_fY;
        float fRadius = GetPathfindInformation()->m_fPersonalSpace;
        float fWidth = GetPathfindInformation()->m_fHeight;
        m_fDriveModeMoveFactor = 1.0f;
        vSafePosition += vMovement * fDistance;
        vSafePosition.m_fZ = GetArea()->ComputeHeight(vSafePosition, FALSE, NULL);
        BOOL bFound = FALSE;
        OBJECT_ID oidBlocker;
        if (!pArea->NoCreaturesOnLine(m_vPosition, vSafePosition,
                GetPathfindInformation(), TRUE, FALSE, &oidBlocker, FALSE, NULL) &&
            oidBlocker != OBJECT_INVALID)
        {
            CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()->
                GetCreatureByGameObjectID(oidBlocker);
            if (pCreature != NULL)
                BumpFriends(pCreature, m_vPosition, vSafePosition);
        }
        if (pArea->TestDirectLine(Vector(fStartX, fStartY, 0.0f), vSafePosition,
                fRadius, fWidth, 0, NULL) == CSWSArea::DIRECT_LINE_CLEAR)
        {
            vDestination = vSafePosition;
            bFound = TRUE;
        }
        else
        {
            float fFraction = 0.5f;
            float fStep = 0.25f;
            Vector vTrial;
            do
            {
                vTrial = m_vPosition + (vSafePosition - m_vPosition) * fFraction;
                if (pArea->TestDirectLine(Vector(fStartX, fStartY, 0.0f), vTrial,
                        fRadius, fWidth, 0, NULL) == CSWSArea::DIRECT_LINE_CLEAR)
                {
                    vDestination = vTrial;
                    fFraction += fStep;
                    bFound = TRUE;
                }
                else
                    fFraction -= fStep;
                fStep *= 0.5f;
            } while (fStep > 0.005f);
            if (bFound == TRUE && nRepeat > 1)
                pAction->m_pParameter[5] = (void*)(nRepeat - 1);
            if (!bFound)
            {
                Vector vRight = normalize(Vector(vMovement.m_fY, -vMovement.m_fX, 0.0f));
                Vector vLeft = normalize(vRight * -1.0f);
                Vector vLeftBlocked = vMovement;
                Vector vRightBlocked = vMovement;
                BOOL bSearchLeft = TRUE;
                BOOL bSearchRight = TRUE;
                BOOL bLeftClear;
                BOOL bRightClear;
                Vector vLeftTrial;
                Vector vRightTrial;
                for (int nSearch = 0; nSearch < DRIVE_SLIDE_SEARCHES; nSearch++)
                {
                    if (!bSearchLeft && !bSearchRight)
                        break;
                    vLeftTrial = normalize(vLeft + vLeftBlocked);
                    vRightTrial = normalize(vRight + vRightBlocked);
                    if (bSearchLeft)
                    {
                        vTrial = m_vPosition + vLeftTrial * fDistance;
                        bLeftClear = pArea->TestDirectLine(Vector(fStartX, fStartY, 0.0f),
                            vTrial, fRadius, fWidth, 0, NULL) == CSWSArea::DIRECT_LINE_CLEAR;
                    }
                    if (bSearchRight)
                    {
                        vTrial = m_vPosition + vRightTrial * fDistance;
                        bRightClear = pArea->TestDirectLine(Vector(fStartX, fStartY, 0.0f),
                            vTrial, fRadius, fWidth, 0, NULL) == CSWSArea::DIRECT_LINE_CLEAR;
                    }
                    if (bSearchLeft)
                    {
                        if (bLeftClear)
                            vLeft = vLeftTrial;
                        else
                        {
                            bSearchLeft = !bRightClear;
                            vLeftBlocked = vLeftTrial;
                        }
                    }
                    if (bSearchRight)
                    {
                        if (bRightClear)
                            vRight = vRightTrial;
                        else
                        {
                            bSearchRight = !bLeftClear;
                            vRightBlocked = vRightTrial;
                        }
                    }
                }
                Vector vSlide;
                if (bSearchLeft == bSearchRight)
                {
                    if (vLeft * vMovement > vRight * vMovement)
                        vSlide = vLeft;
                    else
                        vSlide = vRight;
                }
                else if (bSearchLeft)
                    vSlide = vLeft;
                else if (bSearchRight)
                    vSlide = vRight;
                fMovementFactor = vSlide * vMovement;
                fMovementFactor = max(fMovementFactor, 0.25f);
                vDestination = m_vPosition + vSlide * (fDistance * fMovementFactor);
                bFound = pArea->TestDirectLine(Vector(fStartX, fStartY, 0.0f), vDestination,
                    fRadius, fWidth, 0, NULL) == CSWSArea::DIRECT_LINE_CLEAR;
            }
        }
        if (bFound == TRUE)
        {
            AurDrawLine(m_vPosition + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT),
                vDestination + Vector(0.0f, 0.0f, NWSCREATUREAI_DEBUG_LINE_HEIGHT), 0);
            m_fDriveModeMoveFactor = fMovementFactor;
            float* pfPath = new float[2];
            pfPath[0] = vDestination.m_fX;
            pfPath[1] = vDestination.m_fY;
            GetPathfindInformation()->m_nWayPointCount = 2;
            GetPathfindInformation()->m_pWayPoints = pfPath;
            GetPathfindInformation()->m_bClientMoving = TRUE;
            GetPathfindInformation()->m_oidSelf = GetId();
            GetPathfindInformation()->m_oidMovingTo = OBJECT_INVALID;
            GetPathfindInformation()->m_bReversePoints = FALSE;
            GetPathfindInformation()->m_oidNewPointEndArea = m_oidArea;
            GetPathfindInformation()->SetNewPointEndX(vDestination.m_fX);
            GetPathfindInformation()->SetNewPointEndY(vDestination.m_fY);
            GetPathfindInformation()->SetNewPointEndZ(vDestination.m_fZ);
            GetPathfindInformation()->SetNewPointStartX(m_vPosition.m_fX);
            GetPathfindInformation()->SetNewPointStartY(m_vPosition.m_fY);
            GetPathfindInformation()->SetNewPointStartZ(m_vPosition.m_fZ);
            GetPathfindInformation()->m_nCurrentWayPoint = 0;
            GetPathfindInformation()->m_nMovementRate = nDriveMode;
        }
        else
        {
            GetPathfindInformation()->m_nMovementRate = nDriveMode;
            TerminateClientSidePath(nDriveMode);
            m_bDriveMode = FALSE;
            SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE);
            return ACTION_FAILED;
        }
    }
    Vector vTarget(GetPathfindInformation()->m_fNewPointEndX,
                   GetPathfindInformation()->m_fNewPointEndY,
                   GetPathfindInformation()->m_fNewPointEndZ);
    vDestination = vTarget;
    BOOL bRun = FALSE;
    unsigned short nAnimation = CREATURE_ANIMATION_RUN;
    if (nFlags & DRIVE_STRAFE_LEFT)
        nAnimation = CREATURE_ANIMATION_FOOTSTEP_MOVE_10078;
    else if (nFlags & DRIVE_STRAFE_RIGHT)
        nAnimation = CREATURE_ANIMATION_FOOTSTEP_MOVE_10079;
    if ((nFlags & DRIVE_RUN) == DRIVE_RUN)
    {
        bRun = TRUE;
        if (nFlags & DRIVE_STRAFE_LEFT)
            nAnimation = CREATURE_ANIMATION_FOOTSTEP_MOVE_10086;
        else
            nAnimation = (nFlags & DRIVE_STRAFE_RIGHT) ?
                CREATURE_ANIMATION_FOOTSTEP_MOVE_10087 : CREATURE_ANIMATION_RUN;
    }
    else if (nFlags & DRIVE_FORWARD)
    {
        if (nFlags & DRIVE_STRAFE_LEFT)
            nAnimation = CREATURE_ANIMATION_FOOTSTEP_MOVE_10084;
        else
            nAnimation = (nFlags & DRIVE_STRAFE_RIGHT) ?
                CREATURE_ANIMATION_FOOTSTEP_MOVE_10085 : CREATURE_ANIMATION_WALK;
    }
    else if (nFlags & DRIVE_BACKWARD)
        nAnimation = CREATURE_ANIMATION_WALK_BACKWARD;
    SetAnimation(nAnimation);
    int nResult = DriveUpdateLocation(bRun);
    if (nResult != ACTION_IN_PROGRESS)
    {
        if (nRepeat > 1 && nResult == ACTION_COMPLETE)
        {
            double fDirection = atan2(m_vOrientation.m_fY, m_vOrientation.m_fX) * 57.29577951308232;
            if (fDirection < 0.0)
                fDirection += 360.0;
            AddDriveAction(pAction->m_nGroupActionId, m_vPosition,
                (unsigned short)(10 * (int)fDirection),
                nDriveMode, nFlags, nRepeat - 1);
        }
        else
        {
            m_bDriveMode = FALSE;
            SetAnimation(CREATURE_ANIMATION_LOOPING_PAUSE);
        }
    }
    return nResult;
}

unsigned long CSWSCreature::AIActionMoveToPoint(CSWSObjectActionNode* pAction)  // PC 0x005559F0 GOG 0x00555B10 Xbox 0x001DEF50
{
    if (GetDead() == TRUE || GetIsPCDying() == TRUE || GetDeadTemp() == TRUE)
        return ACTION_FAILED;

    int nAnimationState = m_nAnimationState;
    if (GetClientState() != 0)
    {
        if (nAnimationState == ANIMATION_STATE_MOVING || nAnimationState == ANIMATION_STATE_FORCE_PUSH || nAnimationState == ANIMATION_STATE_FORCE_JUMP || nAnimationState == ANIMATION_STATE_FORCE_JUMP_TARGET)
            return ACTION_IN_PROGRESS;
    }
    else
        m_nAnimationState = ANIMATION_STATE_MOVE_UNINITIALIZED;

    if (GetPathfindInformation() == NULL)
        return ACTION_FAILED;

    float fX;
    float fY;
    float fZ;
    memcpy(&fX, &pAction->m_pParameter[0], sizeof(float));
    memcpy(&fY, &pAction->m_pParameter[1], sizeof(float));
    memcpy(&fZ, &pAction->m_pParameter[2], sizeof(float));
    Vector vDestination(fX, fY, fZ);
    OBJECT_ID oidArea = (OBJECT_ID)pAction->m_pParameter[3];
    unsigned long nForceDay = 0;
    unsigned long nForceTime = 0;
    Vector vOrientation;
    OBJECT_ID oidTarget;
    if (pAction->m_nNumParams >= 5)
        oidTarget = (OBJECT_ID)pAction->m_pParameter[MOVE_ACTION_PARAMETER_TARGET];
    else
        oidTarget = OBJECT_INVALID;
    int nFlags;
    if (pAction->m_nNumParams >= 6)
        nFlags = (int)pAction->m_pParameter[5];
    else
        nFlags = 0;
    BOOL bRun = (nFlags & MOVE_RUN_MASK) > 0;
    BOOL bUsePath = (nFlags >> MOVE_USE_PATH_SHIFT) & 1;
    BOOL bTimeout = (nFlags >> MOVE_TIMEOUT_SHIFT) & 1;
    int nMovementOption = (nFlags >> MOVE_MOVEMENT_OPTION_SHIFT) & MOVE_MOVEMENT_OPTION_INPUT_MASK;
    BOOL bClientMoving = (nFlags >> MOVE_CLIENT_SHIFT) & MOVE_CLIENT_INPUT_MASK;
    BOOL bStraightLine = (nFlags >> MOVE_STRAIGHT_LINE_SHIFT) & 1;
    BOOL bUsePoint = (nFlags >> MOVE_USE_POINT_SHIFT) & MOVE_USE_POINT_INPUT_MASK;
    BOOL bStopAtUseRange = (nFlags >> MOVE_STOP_AT_USE_RANGE_SHIFT) & MOVE_STOP_AT_USE_RANGE_INPUT_MASK;
    m_pcPathfindInformation->m_bStopAtUseRange = bStopAtUseRange;
    if (m_bForcedWalk == TRUE)
        bRun = FALSE;

    float fRange;
    if (pAction->m_nNumParams >= 7)
    {
        memcpy(&fRange, &pAction->m_pParameter[6], sizeof(float));
        Vector vDelta = vDestination - m_vPosition;
        Vector vHit;
        OBJECT_ID oidHit;
        if (GetArea() == NULL ||
            (vDelta.m_fX * vDelta.m_fX + vDelta.m_fY * vDelta.m_fY + vDelta.m_fZ * vDelta.m_fZ < fRange * fRange &&
             !GetArea()->ClearLineOfSight(m_vPosition, vDestination, &vHit, &oidHit, OBJECT_INVALID, OBJECT_INVALID, FALSE, FALSE)))
            fRange = 0.0f;
    }
    else
        fRange = 0.0f;
    int nMovementRate;
    if (pAction->m_nNumParams >= 8)
        nMovementRate = (int)pAction->m_pParameter[7];
    else
        nMovementRate = 0;
    float fTimeout;
    if (pAction->m_nNumParams >= 9)
        memcpy(&fTimeout, &pAction->m_pParameter[8], sizeof(float));
    else
        fTimeout = 0.0f;
    if (pAction->m_nNumParams >= 10)
    {
        EXOXBOXASSERT(pAction->m_nNumParams >= 11);
        memcpy(&vOrientation.m_fX, &pAction->m_pParameter[9], sizeof(float));
        memcpy(&vOrientation.m_fY, &pAction->m_pParameter[10], sizeof(float));
    }
    if (pAction->m_nNumParams >= 12)
    {
        EXOXBOXASSERT(pAction->m_nNumParams >= 13);
        nForceDay = (unsigned long)pAction->m_pParameter[11];
        nForceTime = (unsigned long)pAction->m_pParameter[12];
    }
    unsigned long nDay;
    unsigned long nTime;
    if (nForceDay > 0 && nForceTime > 0)
    {
        g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
        if (g_pAppManager->GetServerExoApp()->GetWorldTimer()->CompareWorldTimes( nDay, nTime, nForceDay, nForceTime) >= 0)
        {
            m_pcPathfindInformation->HandlePathfindError(0, "Force Timeout, executing a forced move to point.");
            CSWSForcedAction action;
            action.m_oidTargetArea = oidArea;
            action.m_vTargetLocation.m_fX = vDestination.m_fX;
            action.m_vTargetLocation.m_fY = vDestination.m_fY;
            action.m_vTargetLocation.m_fZ = vDestination.m_fZ;
            action.m_oidTargetObject = oidTarget;
            m_nAnimationState = ANIMATION_STATE_MOVE_COMPLETE;
            ForceMoveToPoint(&action);
            return ACTION_COMPLETE;
        }
    }
    if (bTimeout == TRUE && fTimeout > 0.0f)
    {
        g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
        g_pAppManager->GetServerExoApp()->GetWorldTimer()->AddWorldTimes( nDay, nTime, 0, (unsigned long)(fTimeout * 1000.0f), &nForceDay, &nForceTime);
        AddMoveToPointActionToFront(pAction->m_nGroupActionId, vDestination, oidArea, oidTarget, bRun, fRange, 0.0f, bUsePath, nMovementRate, nMovementOption, bClientMoving, bStraightLine, bUsePoint, vOrientation, nForceDay, nForceTime, bStopAtUseRange);
        CPathfindInformation* pPathfind = m_pcPathfindInformation;
        pPathfind->m_bTimeout = FALSE;
        pPathfind->m_nTimeoutDay = 0;
        pPathfind->m_nTimeoutTime = 0;
        m_nAnimationState = ANIMATION_STATE_MOVE_COMPLETE;
        return ACTION_COMPLETE;
    }

    CGameObject* pObject;
    if (g_pAppManager->GetServerExoApp()->GetObjectArray()->GetGameObject( oidTarget, &pObject) == CGameObjectArray::SUCCESS)
    {
        switch (pObject->m_nObjectType)
        {
        case SW_OBJECT_TYPE_TRIGGER:
        {
            Vector vNearest;
            m_pcPathfindInformation->SetTargetPosition( pObject->AsSWSTrigger()->m_vPosition);
            if (pObject->AsSWSTrigger()->GetTrapFlag())
            {
                pObject->AsSWSTrigger()->CalculateNearestPoint(m_vPosition, &vNearest);
                vDestination = vNearest + normalize(m_vPosition - vNearest) * NWSCREATURE_MOVE_TRIGGER_OFFSET;
                AddMoveToPointActionToFront(pAction->m_nGroupActionId, vDestination, oidArea, OBJECT_INVALID, bRun, fRange, 0.0f, bUsePath, nMovementRate, nMovementOption, bClientMoving, bStraightLine, bUsePoint, vOrientation, nForceDay, nForceTime, FALSE);
                return ACTION_COMPLETE;
            }
            if (GetIsInUseRange(oidTarget, 0.0f, FALSE))
            {
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_CLICK;
                pEvent->SetObjectID(0, GetId());
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime( 0, 0, m_nId, oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                return ACTION_COMPLETE;
            }
            break;
        }
        case SW_OBJECT_TYPE_CREATURE:
        {
            if (g_pAppManager->GetServerExoApp()->GetModule() == NULL)
                break;
            CSWSCreature* pTarget = pObject->AsSWSCreature();
            const Vector& vTargetPosition = pTarget->m_vPosition;
            m_pcPathfindInformation->SetTargetPosition(vTargetPosition);
            if (pTarget->GetArea() == NULL)
            {
                Vector vTarget = pTarget->m_vDesiredAreaLocation;
                Vector vDelta = vTarget - vDestination;
                if (oidArea != pTarget->m_oidDesiredArea || vDelta.m_fX * vDelta.m_fX + vDelta.m_fY * vDelta.m_fY +
                        vDelta.m_fZ * vDelta.m_fZ > NWSCREATURE_MOVE_DISAPPEAR_TOLERANCE_SQUARED)
                {
                    AddMoveToPointActionToFront(pAction->m_nGroupActionId, vTarget,
                        pTarget->m_oidDesiredArea, oidTarget, bRun, fRange,
                        0.0f, bUsePath, nMovementRate, nMovementOption,
                        bClientMoving, bStraightLine, bUsePoint, vOrientation,
                        nForceDay, nForceTime, FALSE);
                    return ACTION_COMPLETE;
                }
            }
            else
            {
                OBJECT_ID oidTargetArea = pTarget->GetArea()->GetId();
                Vector vTarget = vTargetPosition;
                if (vOrientation.m_fX != 0.0f || vOrientation.m_fY != 0.0f)
                {
                    Vector vLeader = g_pAppManager->GetClientExoApp()->GetSWParty()->m_vLeaderFollowPosition;
                    CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
                    vTarget = vLeader + pParty->m_qLeaderFacing * vOrientation;
                    oidTarget = OBJECT_INVALID;
                }
                float fTargetDistance = magnitude(m_vPosition - vTarget) /
                    NWSCREATURE_MOVE_TARGET_DISTANCE_DIVISOR;
                if (!(fTargetDistance > NWSCREATURE_MOVE_TARGET_MIN_DISTANCE))
                    fTargetDistance = NWSCREATURE_MOVE_TARGET_MIN_DISTANCE;
                Vector vTargetDelta = vDestination - vTarget;
                if (oidTargetArea != oidArea ||
                    vTargetDelta.m_fX * vTargetDelta.m_fX +
                    vTargetDelta.m_fY * vTargetDelta.m_fY + vTargetDelta.m_fZ * vTargetDelta.m_fZ >
                    fTargetDistance * fTargetDistance)
                {
                    pTarget->GetArea()->ComputeSafeLocation(vTarget,
                        NWSCREATURE_MOVE_SAFE_LOCATION_RADIUS, GetPathfindInformation(), TRUE, &vTarget);
                    Vector vDelta = vTargetPosition - vTarget;
                    if (vTargetDelta.m_fX * vTargetDelta.m_fX +
                        vTargetDelta.m_fY * vTargetDelta.m_fY + vTargetDelta.m_fZ * vTargetDelta.m_fZ >
                        vDelta.m_fX * vDelta.m_fX + vDelta.m_fY * vDelta.m_fY +
                        vDelta.m_fZ * vDelta.m_fZ)
                    {
                        AddMoveToPointActionToFront(pAction->m_nGroupActionId, vTarget,
                            oidTargetArea, oidTarget, bRun, fRange, 0.0f, bUsePath,
                            nMovementRate, nMovementOption, bClientMoving, bStraightLine,
                            bUsePoint, vOrientation, nForceDay, nForceTime, FALSE);
                        return ACTION_COMPLETE;
                    }
                }
                Vector vUsePosition;
                float fUseRange;
                GetUseRange(oidTarget, vUsePosition, fUseRange, FALSE);
                if (vOrientation.m_fX == 0.0f && vOrientation.m_fY == 0.0f)
                {
                    if (GetIsInUseRange(oidTarget, fRange - fUseRange, FALSE))
                    {
                        GetPathfindInformation()->ResetAtEndOfPath();
                        SetAnimation(ANIMATION_IDLE);
                        m_nAnimationState = ANIMATION_STATE_MOVE_COMPLETE;
                        return ACTION_COMPLETE;
                    }
                }
                else
                {
                    Vector vDelta = m_vPosition - vTarget;
                    if (vDelta.m_fX * vDelta.m_fX + vDelta.m_fY * vDelta.m_fY +
                        vDelta.m_fZ * vDelta.m_fZ < NWSCREATURE_MOVE_FORMATION_TOLERANCE_SQUARED)
                    {
                        m_pcPathfindInformation->ResetAtEndOfPath();
                        m_nAnimationState = ANIMATION_STATE_MOVE_COMPLETE;
                        SetAnimation(ANIMATION_IDLE);
                        return ACTION_COMPLETE;
                    }
                }
            }
            break;
        }
        case SW_OBJECT_TYPE_DOOR:
        {
            CSWSDoor* pDoor = pObject->AsSWSDoor();
            m_pcPathfindInformation->SetTargetPosition(pDoor->m_vPosition);
            if (pDoor->GetIsLinked() && GetIsInUseRange(oidTarget, 0.0f, FALSE))
            {
                if (pDoor->m_nOpenState == CSWSDoor::OPEN_STATE_CLOSED)
                {
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_PATH_BLOCKED;
                    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                        0, 0, oidTarget, m_nId, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                    return ACTION_IN_PROGRESS;
                }
                CScriptEvent* pEvent = new CScriptEvent;
                pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_CLICK;
                pEvent->SetObjectID(0, GetId());
                g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddEventDeltaTime(
                    0, 0, m_nId, oidTarget, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                SetAnimation(ANIMATION_IDLE);
                GetPathfindInformation()->ResetGridSearchData();
                GetPathfindInformation()->ResetWayPointData();
                GetPathfindInformation()->ResetInterTileSearchData();
                m_nAnimationState = ANIMATION_STATE_MOVE_COMPLETE;
                return ACTION_COMPLETE;
            }
            if (!bUsePoint)
            {
                pObject->AsSWSDoor();
                Vector vUsePosition;
                float fUseRange;
                GetUseRange(oidTarget, vUsePosition, fUseRange, FALSE);
                if (fRange != fUseRange || magnitude(vUsePosition - vDestination) >
                    NWSCREATURE_MOVE_USE_POINT_TOLERANCE)
                {
                    AddMoveToPointActionToFront(pAction->m_nGroupActionId, vUsePosition,
                        oidArea, oidTarget, bRun, fUseRange, 0.0f, bUsePath,
                        nMovementRate, nMovementOption, bClientMoving, bStraightLine,
                        TRUE, vOrientation, nForceDay, nForceTime, FALSE);
                    m_nAnimationState = ANIMATION_STATE_MOVE_COMPLETE;
                    return ACTION_COMPLETE;
                }
            }
            break;
        }
        case SW_OBJECT_TYPE_PLACEABLE:
        {
            m_pcPathfindInformation->SetTargetPosition(pObject->AsSWSPlaceable()->m_vPosition);
            if (!bUsePoint)
            {
                pObject->AsSWSPlaceable();
                Vector vUsePosition;
                float fUseRange;
                GetUseRange(oidTarget, vUsePosition, fUseRange, FALSE);
                if (fRange != fUseRange || magnitude(vUsePosition - vDestination) >
                    NWSCREATURE_MOVE_USE_POINT_TOLERANCE)
                {
                    AddMoveToPointActionToFront(pAction->m_nGroupActionId, vUsePosition,
                        oidArea, oidTarget, bRun, fUseRange, 0.0f, bUsePath,
                        nMovementRate, nMovementOption, bClientMoving, bStraightLine,
                        TRUE, vOrientation, nForceDay, nForceTime, FALSE);
                    m_nAnimationState = ANIMATION_STATE_MOVE_COMPLETE;
                    return ACTION_COMPLETE;
                }
            }
            break;
        }
        }
    }

    if (!(m_nAIState & AI_STATE_CAN_MOVE))
    {
        if (bUsePath == TRUE)
            TerminateClientSidePath(nMovementRate);
        m_pcPathfindInformation->HandlePathfindError(0,
            "I have no legs! I can't feel my legs!!!!");
        return ACTION_FAILED;
    }
    if (GetArea() == NULL)
        return ACTION_IN_PROGRESS;
    if (GetArea() != NULL && GetArea()->GetId() == oidArea)
    {
        Vector vDelta = vDestination - m_vPosition;
        float fDistance2 = vDelta * vDelta;
        if (fDistance2 <= NWSCREATURE_MOVE_POINT_TOLERANCE_SQUARED)
        {
            if (GetArea()->TestSafeLocationPoint(vDestination, GetPathfindInformation()))
                SetPosition(vDestination, TRUE, TRUE, FALSE);
            else
                m_pcPathfindInformation->HandlePathfindError(0,
                    "Bailed the desired position is unsafe.");
            SetAnimation(ANIMATION_COMBAT_READY);
            return ACTION_COMPLETE;
        }
    }
    GetPathfindInformation()->m_bClientMoving = bUsePath != FALSE;
    m_pcPathfindInformation->m_oidSelf = m_nId;
    GetPathfindInformation()->m_oidMovingTo = oidTarget;
    m_bDriveMode = FALSE;
    Vector vPathDestination;
    OBJECT_ID oidPathArea;
    if (!GetPathfindInformation()->m_bReversePoints)
    {
        vPathDestination = Vector(GetPathfindInformation()->m_fNewPointEndX,
            GetPathfindInformation()->m_fNewPointEndY, GetPathfindInformation()->m_fNewPointEndZ);
        oidPathArea = GetPathfindInformation()->m_oidNewPointEndArea;
    }
    else
    {
        vPathDestination = Vector(GetPathfindInformation()->m_fNewPointStartX,
            GetPathfindInformation()->m_fNewPointStartY, GetPathfindInformation()->m_fNewPointStartZ);
        oidPathArea = GetPathfindInformation()->m_oidNewPointStartArea;
    }
    Vector vPathDelta = Vector(fX, fY, fZ) - vPathDestination;
    if (oidPathArea != oidArea || vPathDelta.m_fX * vPathDelta.m_fX +
        vPathDelta.m_fY * vPathDelta.m_fY + vPathDelta.m_fZ * vPathDelta.m_fZ >=
        NWSCREATURE_MOVE_POINT_TOLERANCE_SQUARED)
    {
        GetPathfindInformation()->SetNewPointEndX(fX);
        GetPathfindInformation()->SetNewPointEndY(fY);
        GetPathfindInformation()->SetNewPointEndZ(fZ);
        GetPathfindInformation()->m_oidNewPointEndArea = oidArea;
        CPathfindInformation* pPathfind = m_pcPathfindInformation;
        pPathfind->m_fPointTolerance = fRange;
        pPathfind->ComputeStepTolerance();
        GetPathfindInformation()->SetNewPointStartX(m_vPosition.m_fX);
        GetPathfindInformation()->SetNewPointStartY(m_vPosition.m_fY);
        GetPathfindInformation()->SetNewPointStartZ(m_vPosition.m_fZ);
        m_pcPathfindInformation->m_oidNewPointStartArea = m_oidArea;
        GetPathfindInformation()->m_bNewPoints = TRUE;
        GetPathfindInformation()->m_bFullComplete = FALSE;
    }
    int nResult;
    if (!GetPathfindInformation()->m_bFullComplete)
    {
        GetPathfindInformation()->m_bWalkStraightLineOnly = bStraightLine;
        m_pcPathfindInformation->m_nBumpCount = 0;
        Vector vDelta = vDestination - m_vPosition;
        if (m_oidAttemptedAttackTarget != OBJECT_INVALID &&
            vDelta.m_fX * vDelta.m_fX + vDelta.m_fY * vDelta.m_fY +
            vDelta.m_fZ * vDelta.m_fZ < NWSCREATURE_MOVE_ATTACK_TARGET_RANGE_SQUARED)
            m_pcPathfindInformation->m_bUsePlotGridPath = TRUE;
        if (m_nClientState != 0)
            m_nAnimationState = ANIMATION_STATE_MOVE_PENDING;
        if (m_bIgnoreCrePath)
            m_pcPathfindInformation->m_bIgnoreCreatures = TRUE;
        nResult = g_pAppManager->GetServerExoApp()->GetModule()->PlotPath(
            m_pcPathfindInformation, AiTimeSlice);
        GetPathfindInformation()->m_bWalkStraightLineOnly = FALSE;
        if (nResult == ACTION_COMPLETE)
        {
            OBJECT_ID oidPathTarget = GetPathfindInformation()->m_oidMovingTo;
            m_oidAttemptedMovementTarget = oidPathTarget;
            m_pcPathfindInformation->SetBlockingCreature(OBJECT_INVALID);
            if (oidPathTarget != oidTarget)
                pAction->m_pParameter[MOVE_ACTION_PARAMETER_TARGET] = (void*)oidPathTarget;
            GetPathfindInformation()->m_nMovementRate = (unsigned char)nMovementRate;
            GetPathfindInformation()->m_nCurrentWayPoint = 0;
            if (bRun)
            {
                SetAnimation(CREATURE_ANIMATION_RUN);
                m_bRun = TRUE;
                ActivityManager(ACTIVITY_ACTION_MOVEMENT);
            }
            else
            {
                SetAnimation(CREATURE_ANIMATION_WALK);
                m_bRun = FALSE;
                ActivityManager(ACTIVITY_ACTION_MOVEMENT);
            }
            if (m_nClientState != 0)
            {
                g_pAppManager->GetServerExoApp()->GetActiveTimer(GetId())->GetWorldTime(
                    &m_nLastWalkDay, &m_nLastWalkTime);
                m_nAnimationState = ANIMATION_STATE_MOVING;
                nResult = WalkUpdateLocation_QuickWalk(TRUE);
            }
            else
                nResult = WalkUpdateLocation();
            g_pAppManager->GetServerExoApp()->m_pcExoAppInternal->GetClientObjectByObjectId(GetId());
        }
        else if (nResult == ACTION_FAILED)
        {
            m_pcPathfindInformation->HandlePathfindError(0,
                "The Path find has Failed... Why?");
            if (m_nClientState != 0)
                m_nAnimationState = ANIMATION_STATE_MOVE_PENDING;
            GetPathfindInformation()->m_nMovementRate = (unsigned char)nMovementRate;
            SetAnimation(ANIMATION_IDLE);
            if (bUsePath == TRUE)
                TerminateClientSidePath(nMovementRate);
            GetPathfindInformation()->SetNewPointEndX(m_vPosition.m_fX);
            GetPathfindInformation()->SetNewPointEndY(m_vPosition.m_fY);
            GetPathfindInformation()->SetNewPointEndZ(m_vPosition.m_fZ);
            m_pcPathfindInformation->m_oidNewPointEndArea = GetArea()->GetId();
            if (!bNoForceMoves && nForceDay > 0 && nForceTime > 0)
            {
                SetPosition(vDestination, TRUE, TRUE, FALSE);
                return ACTION_COMPLETE;
            }
        }
    }
    else
    {
        if (bRun)
            SetAnimation(CREATURE_ANIMATION_RUN);
        else
            SetAnimation(CREATURE_ANIMATION_WALK);
        g_pAppManager->GetServerExoApp()->GetActiveTimer(GetId())->GetWorldTime(
            &m_nLastWalkDay, &m_nLastWalkTime);
        ActivityManager(ACTIVITY_ACTION_MOVEMENT);
        m_nAnimationState = ANIMATION_STATE_MOVING;
        if (m_nClientState != 0)
            nResult = ACTION_IN_PROGRESS;
        else
            nResult = WalkUpdateLocation();
    }
    return nResult;
}

#if defined(_XBOX) && defined(_DEBUG)
#include <stdio.h>
#include "aurconsole.h"

#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
static char* Draw_Marker(char* szArgs)
{
    float fX = 0.0f;
    float fY = 0.0f;
    if (sscanf(szArgs, "%f %f", &fX, &fY) != 2)
        return "usage: Draw_Marker X Y";
    Vector vMarker(fX, fY, 0.0f);
    vMarker.m_fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
        g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(), vMarker, 1);
    return " ";
}
#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
static char* Draw_Line(char* szArgs)
{
    float fX1 = 0.0f;
    float fY1 = 0.0f;
    float fX2 = 0.0f;
    float fY2 = 0.0f;
    if (sscanf(szArgs, "%f %f %f %f", &fX1, &fY1, &fX2, &fY2) != 4)
        return "usage: Draw_Line X Y";
    Vector vLine[2] = { Vector(fX1, fY1, 0.0f), Vector(fX2, fY2, 0.0f) };
    vLine[0].m_fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
        g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(), vLine[0], 1);
    vLine[1].m_fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
        g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(), vLine[1], 1);
    return " ";
}
#endif

// Dead code: not in the PC executable
static char* TestLocationIsSafe(char* szArgs)
{
    float fX = 0.0f;
    float fY = 0.0f;
    OBJECT_ID oidCreature = OBJECT_INVALID;
    if (sscanf(szArgs, "%f %f %d", &fX, &fY, &oidCreature) != 3 ||
        oidCreature == OBJECT_INVALID)
        return "usage: TestLocationIsSafe X Y ObjectId";
    Vector vLocation(fX, fY, 0.0f);
    vLocation.m_fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
        g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(), vLocation, 1);
    CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL &&
        g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->TestSafeLocationPoint(
            vLocation, pCreature->GetPathfindInformation()))
        sprintf(sRet, "Good");
    else
        sprintf(sRet, "Invalid Location");
    return sRet;
}
// Dead code: not in the PC executable
static char* LocateNearestPathPoint(char* szArgs)
{
    float fX = 0.0f;
    float fY = 0.0f;
    OBJECT_ID oidCreature = OBJECT_INVALID;
    if (sscanf(szArgs, "%f %f %d", &fX, &fY, &oidCreature) != 3 ||
        oidCreature == OBJECT_INVALID)
        return "usage: LocateNearestPathPoint X Y ObjectId";
    Vector vLocation(fX, fY, 0.0f);
    vLocation.m_fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
        g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(), vLocation, 1);
    CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCreature);
    unsigned long nPathPoint = 0xffffffff;
    if (g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->ClosestPathPoint(vLocation, nPathPoint))
    {
        sprintf(sRet, "Good %d", nPathPoint);
        CSWSAreaPathPoint* pPoint =
            &g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->m_pPathPoints[nPathPoint];
        Vector vPoint(pPoint->m_fX, pPoint->m_fY, 0.0f);
        vPoint.m_fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
            g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(), vPoint, 1);
        return sRet;
    }
    sprintf(sRet, "Invalid Location");
    return sRet;
}
#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
static char* ValidateCreaturePath(char* szArgs)
{
    OBJECT_ID oidCreature = OBJECT_INVALID;
    int nArgs = sscanf(szArgs, "%d", &oidCreature);
    if (oidCreature == 99999)
        oidCreature = g_pAppManager->GetServerExoApp()->GetPlayerCreatureId();
    if (nArgs == 1 && oidCreature != OBJECT_INVALID)
    {
        g_pAppManager->GetServerExoApp()->DebugValidatePath(oidCreature, FALSE);
        return "done";
    }
    return "usage: LocateNearestPathPoint ObjectId";
}
#endif

#if defined(_XBOX) && defined(_DEBUG)

ConsoleFunc ConVRenderParallelograms("RenderParallelograms", &RenderParallelograms);
ConsoleFunc ConFDraw_Marker("Draw_Marker", Draw_Marker);
ConsoleFunc ConFDraw_Line("Draw_Line", Draw_Line);
ConsoleFunc ConFTestLocationIsSafe("TestLocationIsSafe", TestLocationIsSafe);
ConsoleFunc ConFLocateNearestPathPoint("LocateNearestPathPoint", LocateNearestPathPoint);
ConsoleFunc ConFValidateCreaturePath("ValidateCreaturePath", ValidateCreaturePath);
#endif

///////////////////////////////////////////////////////////////////////////////
//  cbehaviorcombatcamera.cpp
//  The camera of the combat mode: it keeps the two fighters in view and moves
//  on a rectangle around them.
///////////////////////////////////////////////////////////////////////////////
#include <float.h>
#include <math.h>
#include <windows.h>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../exoinput/inputclass.h"
#include "Lti/RenderSystem.h"
#include "cbehaviorcombatcamera.h"
#include "artplaceable.h"
#include "canimbase.h"
#include "cappbase.h"
#include "carea.h"
#include "ccampaign.h"
#include "ccombat.h"
#include "ccombatanimation.h"
#include "ccombatinput.h"
#include "CCreature.h"
#include "ccreatureappearance.h"
#include "ccollisionmesh.h"
#include "cplayercontrol.h"
#include "cplayercreature.h"
#include "croom.h"
#include "crules.h"
#include "cguimanager.h"
#include "cguicontrol.h"
#include "xbinput.h"
#include "cstatuslist.h"
#include "ctrigger.h"

#define CAMMOVEBEHAVIOR_COLUMN_FOLLOWPLAYER 1
#define CAMMOVEBEHAVIOR_COLUMN_DISTFACTOR 2
#define CAMMOVEBEHAVIOR_COLUMN_CAMERAHEIGHT 3
#define CAMMOVEBEHAVIOR_COLUMN_TARGETHEIGHT 4
#define CAMMOVEBEHAVIOR_COLUMN_CAMANGLE 5
#define CAMMOVEBEHAVIOR_COLUMN_OPPOSITEANGLE 6
#define CAMMOVEBEHAVIOR_COLUMN_FINDANGLE 7
#define CAMMOVEBEHAVIOR_COLUMN_FORCEANGLE 8
#define CAMERA_HOOK                         "camerahook"
#define HALO_HOOK                           "halohook"

#define ACTION_COMBAT_CAMERA                2
#define COMBAT_BUTTON_CAMERA                0x10

#define CAMERA_GROUND_HEIGHT_INVALID        -9.0f

#define COMBAT_CAMERA_ANGLE_EXACT           0
#define COMBAT_CAMERA_ANGLE_KEEP            1
#define COMBAT_CAMERA_ANGLE_STEPS           2

#define COMBAT_CAMERA_MAX_ANGLE             90.0f
#define COMBAT_CAMERA_ANGLE_TOLERANCE       10.0f
#define COMBAT_CAMERA_ANGLE_PER_METER       7.4166665f
#define COMBAT_CAMERA_MAX_DISTANCE          12.0f
#define COMBAT_CAMERA_MAX_ORBIT_SPEED       10.0f
#define COMBAT_CAMERA_TIME_STEP             0.033f
#define COMBAT_CAMERA_EDGE_DISTANCE         0.5625f
#define COMBAT_CAMERA_ORBIT_EDGE_DISTANCE   0.0625f

const float COMBAT_CAMERA_TURN_RATE = 100.0f;
#define COMBAT_CAMERA_WIDTH                 0.35f
#define COMBAT_CAMERA_HIT_NONE              0
#define COMBAT_CAMERA_HIT_WALL              1
#define COMBAT_CAMERA_HIT_PLACEABLE         2

// How the objects between the camera and the fighters fade, a step a frame
#define TRANSPARENCY_STEP                   0.05f
#define PLACEABLE_MIN_ALPHA                 0.25f
#define CREATURE_MIN_ALPHA                  0.6f
#define CREATURE_HIT_RANGE                  2.0f

#define TARGET_ORIENTATION_FRONT            0
#define TARGET_ORIENTATION_BEHIND           1
#define TARGET_ORIENTATION_LEFT             2
#define TARGET_ORIENTATION_RIGHT            3

extern int WindowActive;

// What the camera stick gave the last time

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00412500
BOOL CCameraCombat::IsOrbiting()
{
    return m_nOrbitInput != 0 || m_nOrbitAngle != 0;
}

// Dead code: not in the PC executable
char* fComCamDistFactor(char* sArguments)
{
    static char sResult[64];
    float fFactor;
    CCameraCombat* pCamera = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCamTransitionManager()->GetCombatCamera();
    if (sscanf(sArguments, "%f", &fFactor) > 0)
    {
        pCamera->m_fDesiredFocus[0] = fFactor;
        _snprintf(sResult, sizeof(sResult), "Sussess!");
    }
    else
    {
        _snprintf(sResult, sizeof(sResult), "CCameraCombat::InvalidParameter");
    }
    sResult[sizeof(sResult) - 1] = 0;
    return sResult;
}

// Dead code: not in the PC executable
char* fComCamHeightFactor(char* sArguments)
{
    static char sResult[64];
    float fFactor;
    CCameraCombat* pCamera = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCamTransitionManager()->GetCombatCamera();
    if (sscanf(sArguments, "%f", &fFactor) > 0)
    {
        pCamera->m_fDesiredFocus[1] = fFactor;
        _snprintf(sResult, sizeof(sResult), "Sussess!");
    }
    else
    {
        _snprintf(sResult, sizeof(sResult), "CCameraCombat::InvalidParameter");
    }
    sResult[sizeof(sResult) - 1] = 0;
    return sResult;
}

// Dead code: not in the PC executable
char* fComCamViewHeightFactor(char* sArguments)
{
    static char sResult[64];
    float fFactor;
    CCameraCombat* pCamera = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCamTransitionManager()->GetCombatCamera();
    if (sscanf(sArguments, "%f", &fFactor) > 0)
    {
        pCamera->m_fDesiredFocus[2] = fFactor;
        _snprintf(sResult, sizeof(sResult), "Sussess!");
    }
    else
    {
        _snprintf(sResult, sizeof(sResult), "CCameraCombat::InvalidParameter");
    }
    sResult[sizeof(sResult) - 1] = 0;
    return sResult;
}

// Dead code: not in the PC executable
char* ComCamOrbitAngle(char* sArguments)
{
    static char sResult[64];
    float fAngle;
    BOOL bForce = FALSE;
    CCameraCombat* pCamera = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCamTransitionManager()->GetCombatCamera();
    if (sscanf(sArguments, "%f %d", &fAngle, &bForce) > 0)
    {
        if (bForce || (fAngle >= -COMBAT_CAMERA_MAX_ANGLE && fAngle <= COMBAT_CAMERA_MAX_ANGLE))
        {
            pCamera->SetOrbitAngle(fAngle);
            pCamera->m_fMaxAngle = fAngle;
            _snprintf(sResult, sizeof(sResult), "Sussess!");
        }
        else
        {
            _snprintf(sResult, sizeof(sResult), "ERROR: Angle must be in the range [%.2f, %.2f]", -COMBAT_CAMERA_MAX_ANGLE, COMBAT_CAMERA_MAX_ANGLE);
        }
    }
    else
    {
        _snprintf(sResult, sizeof(sResult), "CCameraCombat::m_fOrbitAngle == %.2f", pCamera->m_fDefaultAngle);
    }
    sResult[sizeof(sResult) - 1] = 0;
    return sResult;
}

// Dead code: not in the PC executable
char* ComCamSpeed(char* sArguments)
{
    static char sResult[64];
    float fSpeed;
    CCameraCombat* pCamera = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCamTransitionManager()->GetCombatCamera();
    if (sscanf(sArguments, "%f", &fSpeed) == 1)
    {
        if (fSpeed >= 0.0f && fSpeed <= 1.0f)
        {
            pCamera->m_fFocusSpeed = fSpeed;
            _snprintf(sResult, sizeof(sResult), "Sussess!");
        }
        else
        {
            _snprintf(sResult, sizeof(sResult), "ERROR: Speed must be in the range [0, 1]");
        }
    }
    else
    {
        _snprintf(sResult, sizeof(sResult), "CCameraCombat::m_fMoveSpeed == %.2f", pCamera->m_fFocusSpeed);
    }
    sResult[sizeof(sResult) - 1] = 0;
    return sResult;
}

// PC 0x00417260
CCameraCombat::CCameraCombat(CAurObject* pCamera, const CObjectId& oidTarget1, const CObjectId& oidTarget2)
    : CBehaviourCamera(pCamera)
{
    m_fMinHeight = 3.0f;
    m_fHeightOffset = 1.5f;
    m_fMaxHeight = 3.0f;
    m_fFocusSpeed = 0.25f;
    m_fAngleSpeed = 5.0f;
    m_fDefaultAngle = COMBAT_CAMERA_MAX_ANGLE;
    m_fMaxAngle = 45.0f;
    m_bFirstUpdate = 1;
    m_fWidth = 0.35f;
    m_bEdgesMoved = 0;
    m_nAngleFrames = 0;
    m_nLastBehavior = -1;
    m_nOrbitInput = 0;
    m_nOrbitAngle = 0;
    m_pMoveCamera = new CCombatMoveCamera(pCamera);
    m_pMoveCamera->m_pCombatCamera = this;
    SetTargets(oidTarget1, oidTarget2, TRUE);
    SetBehaviorParameters(TRUE);
    m_fFocus[0] = m_fDesiredFocus[0];
    m_fFocus[1] = m_fDesiredFocus[1];
    m_fFocus[2] = m_fDesiredFocus[2];
    m_fAngle = m_fDefaultAngle;
    m_bOrbiting = 0;
    m_bKeepFocus = FALSE;
    m_bKeepAngle = 0;
    m_pTarget1 = NULL;
    m_pTarget2 = NULL;
    m_fOrbitSpeed = 0.0f;
    m_fOrbitRadius = 0.0f;
    m_fAngleStep = 0.0f;
    m_bIgnoreMinDistance = 0;
    m_bHoldOrbitPosition = 0;
    m_bAngleUpdatePending = 0;
    m_bOrbitRecovery = 0;
    m_nOrbitRecoveryFrames = 0;
    m_nPreviousBehavior = 0;
    m_fTargetRadius = 2.0f;
    m_fViewAngle = 55.0f;
    m_nDefaultBehavior = 1;
}

// PC 0x00412520
BOOL CCameraCombat::IsPlayerDoingCombatMove(CPlayerCreature* pPlayer)
{
    if (pPlayer != NULL && pPlayer->GetAnimBase() != NULL && pPlayer->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY) != NULL)
    {
        if (!pPlayer->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->IsInViewVolume())
        {
            return FALSE;
        }
    }
    if (pPlayer->m_pCombatAnimation->IsAnimationPlaying() && !pPlayer->GetStatus(STATUS_EVASION) && !pPlayer->GetStatus(STATUS_DAMAGE_REACTION_LARGE))
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00414B90
int CCameraCombat::PlaceableHitCheck(Vector vPosition, CWalkHitInfo* pHitInfo)
{
    int nHit = COMBAT_CAMERA_HIT_NONE;
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (pArea)
    {
        CleanPlaceableTransparencyFlag();
        m_fWidth = COMBAT_CAMERA_WIDTH;
        pHitInfo->m_nCheckType = CWalkHitInfo::CHECK_LINE_OF_SIGHT;
        Vector vTarget(0.0f, 0.0f, 0.0f);
        if (m_pTarget1 && !m_pTarget1->AsCArtPlaceable())
        {
            vTarget = m_pMoveCamera->GetCameraHookPosition(m_pTarget1, FALSE);
            if (!pArea->NoPlaceablesOnLine(vTarget, vPosition, m_fWidth, pHitInfo, TRUE, CObjectId::INVALID_OID) && m_pTarget1->AsCPlayerCreature())
            {
                nHit = COMBAT_CAMERA_HIT_PLACEABLE;
            }
        }
        if (nHit == COMBAT_CAMERA_HIT_NONE && m_pTarget2 && !m_pTarget2->AsCArtPlaceable())
        {
            vTarget = m_pMoveCamera->GetCameraHookPosition(m_pTarget2, FALSE);
            if (!pArea->NoPlaceablesOnLine(vTarget, vPosition, m_fWidth, pHitInfo, TRUE, CObjectId::INVALID_OID) && m_pTarget1->AsCPlayerCreature())
            {
                nHit = COMBAT_CAMERA_HIT_PLACEABLE;
            }
        }
        if (!SetPlaceableTransparency() && nHit == COMBAT_CAMERA_HIT_PLACEABLE)
        {
            nHit = pArea->NoPlaceablesOnLine(m_vLookAtPosition, vPosition, m_fWidth, pHitInfo, TRUE, CObjectId::INVALID_OID) ? COMBAT_CAMERA_HIT_NONE : COMBAT_CAMERA_HIT_PLACEABLE;
        }
        else
        {
            nHit = COMBAT_CAMERA_HIT_NONE;
        }
    }
    return nHit;
}

// PC 0x00413020
void CCameraCombat::CleanPlaceableTransparencyFlag()
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    unsigned long nArea = pCampaign->GetActiveArea()->m_oidSelf.GetIndex();
    unsigned long nIterator;
    for (CGameObject* pObject = pCampaign->GetFirst(nArea, OBJECT_TYPE_PLACEABLE, nIterator); pObject != NULL; pObject = pCampaign->GetNext(nArea, OBJECT_TYPE_PLACEABLE, nIterator))
    {
        if (pObject->AsCArtPlaceable())
        {
            pObject->AsCArtPlaceable()->m_bBlocksLine = FALSE;
        }
    }
}

// PC 0x004130B0
BOOL CCameraCombat::SetPlaceableTransparency()
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    unsigned long nArea = pCampaign->GetActiveArea()->m_oidSelf.GetIndex();
    BOOL bTransparent = FALSE;
    unsigned long nIterator;
    float fAlpha;
    float fNewAlpha;
    for (CGameObject* pObject = pCampaign->GetFirst(nArea, OBJECT_TYPE_PLACEABLE, nIterator); pObject != NULL; pObject = pCampaign->GetNext(nArea, OBJECT_TYPE_PLACEABLE, nIterator))
    {
        if (pObject->AsCArtPlaceable()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
        {
            if (pObject->AsCArtPlaceable()->m_bBlocksLine)
            {
                fNewAlpha = pObject->AsCArtPlaceable()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetModAlpha();
                fAlpha = fNewAlpha;
                fNewAlpha = max(fNewAlpha - TRANSPARENCY_STEP, PLACEABLE_MIN_ALPHA);
                if (fAlpha != fNewAlpha)
                {
                    pObject->AsCArtPlaceable()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(fNewAlpha);
                }
                bTransparent = TRUE;
            }
            else
            {
                fNewAlpha = pObject->AsCArtPlaceable()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetModAlpha();
                fAlpha = fNewAlpha;
                fNewAlpha = min(fNewAlpha + TRANSPARENCY_STEP, pObject->AsCArtPlaceable()->GetDefaultAlpha());
                if (fAlpha != fNewAlpha)
                {
                    pObject->AsCArtPlaceable()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(fNewAlpha);
                }
            }
        }
    }
    return bTransparent;
}

// PC 0x004132A0
BOOL CCameraCombat::CreatureHitCheck(Vector vPosition)
{
    Vector vDistance;
    BOOL bHit = FALSE;
    Vector vCamera = vPosition;
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    CPlayerCreature* pPlayer = pCampaign->GetPlayerCreature();
    for (int i = 0; i < pPlayer->m_pTriggerList->m_lTriggers.GetSize(); i++)
    {
        CTrigger* pCombatArea = pPlayer->m_pTriggerList->GetCombatArea(i, TRUE);
        if (pCombatArea)
        {
            int nParticipants = pCombatArea->m_pCombatAreaInfo->m_lParticipants.GetSize();
            CObjectId oidParticipant;
            for (int n = 0; n < nParticipants; n++)
            {
                oidParticipant = pCombatArea->m_pCombatAreaInfo->GetParticipant(n);
                CCreature* pCreature = pCampaign->GetCreature(oidParticipant);
                if (pCreature && pCreature->GetAnimBase() && pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY) && pCreature->m_fDestAlpha == 1.0f)
                {
                    float fRange = pCreature->GetPersonalSpace();
                    if ((fRange >= 1.0f || pCreature->GetIsNeutral()) && !pCreature->GetDead() && pCreature->IsActive())
                    {
                        if (m_nOrbitAngle != 0 && pCreature->GetMainCombatTarget() == pPlayer->m_oidSelf)
                        {
                            pCreature->GetAnimBase()->FadeAlpha(1.0f, 1.0f);
                        }
                        else
                        {
                            Vector vCreature = pCreature->m_cPositional.m_vPosition;
                            vDistance = Vector(vCamera.m_fX - vCreature.m_fX, vCamera.m_fY - vCreature.m_fY, 0.0f);
                            float fNewAlpha = pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetModAlpha();
                            float fAlpha = fNewAlpha;
                            fRange += CREATURE_HIT_RANGE;
                            if (vDistance * vDistance < fRange * fRange)
                            {
                                fNewAlpha = fNewAlpha - TRANSPARENCY_STEP;
                                bHit = TRUE;
                            }
                            else
                            {
                                fNewAlpha = fNewAlpha + TRANSPARENCY_STEP;
                            }
                            fNewAlpha = min(fNewAlpha, 1.0f);
                            fNewAlpha = max(fNewAlpha, CREATURE_MIN_ALPHA);
                            if (fNewAlpha != fAlpha)
                            {
                                pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(fNewAlpha);
                                if (pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
                                {
                                    pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(fNewAlpha);
                                }
                            }
                        }
                    }
                    else if (fRange >= 1.0f || pCreature->GetIsNeutral())
                    {
                        pCreature->GetAnimBase()->FadeAlpha(1.0f, 1.0f);
                    }
                }
            }
        }
    }
    return bHit;
}

// PC 0x00413610
void CCameraCombat::ResetAlpha()
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    unsigned long nArea = pCampaign->GetActiveArea()->m_oidSelf.GetIndex();
    unsigned long nIterator = 0;
    CleanPlaceableTransparencyFlag();
    for (CGameObject* pObject = pCampaign->GetFirst(nArea, OBJECT_TYPE_PLACEABLE, nIterator); pObject != NULL; pObject = pCampaign->GetNext(nArea, OBJECT_TYPE_PLACEABLE, nIterator))
    {
        if (pObject->AsCArtPlaceable()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
        {
            CAnimBase* pAnimBase = pObject->AsCArtPlaceable()->GetAnimBase();
            pAnimBase->FadeAlpha(pObject->AsCArtPlaceable()->GetDefaultAlpha(), 1.0f);
        }
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    for (int i = 0; i < pPlayer->m_pTriggerList->m_lTriggers.GetSize(); i++)
    {
        CTrigger* pCombatArea = pPlayer->m_pTriggerList->GetCombatArea(i, FALSE);
        if (pCombatArea)
        {
            int nParticipants = pCombatArea->m_pCombatAreaInfo->m_lParticipants.GetSize();
            CObjectId oidParticipant;
            for (int n = 0; n < nParticipants; n++)
            {
                oidParticipant = pCombatArea->m_pCombatAreaInfo->GetParticipant(n);
                CCreature* pCreature = pCampaign->GetCreature(oidParticipant);
                if (pCreature && pCreature->IsActive() && !pCreature->GetStatus(STATUS_STUNNED) && !pCreature->GetStatus(STATUS_KNOCKED_DOWN) &&
                    pCreature->GetAnimBase() && pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY) && pCreature->m_fDestAlpha == 1.0f &&
                    (pCreature->GetPersonalSpace() >= 1.0f || pCreature->GetIsNeutral()))
                {
                    if (pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetModAlpha() < 1.0f)
                    {
                        pCreature->GetAnimBase()->FadeAlpha(1.0f, 1.0f);
                    }
                }
            }
        }
    }
}

// PC 0x00414D40
int CCameraCombat::CameraHitCheck(Vector& vStart, Vector& vEnd, CWalkHitInfo* pHitInfo)
{
    int nHit = COMBAT_CAMERA_HIT_NONE;
    int nPlaceableHit = PlaceableHitCheck(vEnd, pHitInfo);
    if (nPlaceableHit != COMBAT_CAMERA_HIT_NONE)
    {
        nHit = nPlaceableHit;
    }
    else
    {
        CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
        if (pArea)
        {
            CRoom* pRoom = pArea->GetRoom(vStart, NULL, NULL);
            float fClosest = FLT_MAX;
            Vector vClosest(0.0f, 0.0f, 0.0f);
            if (pRoom)
            {
                CRoom** ppRooms = pRoom->GetListOfIntersectingRooms(vStart, vEnd);
                if (!pRoom->NoNonWalkPolysOnRoom(vStart, vEnd, min(vStart.m_fZ, vEnd.m_fZ) - 1.0f, max(vStart.m_fZ, vEnd.m_fZ) + 1.0f, m_fWidth, pHitInfo))
                {
                    nHit = COMBAT_CAMERA_HIT_WALL;
                    float fDistance = fastmag(vStart - pHitInfo->m_vHitPosition);
                    if (fDistance < fClosest)
                    {
                        fClosest = fDistance;
                        vClosest = pHitInfo->m_vHitPosition;
                    }
                }
                if (ppRooms)
                {
                    for (int i = 0; ppRooms[i]; i++)
                    {
                        if (!ppRooms[i]->NoNonWalkPolysOnRoom(vStart, vEnd, min(vStart.m_fZ, vEnd.m_fZ) - 1.0f, max(vStart.m_fZ, vEnd.m_fZ) + 1.0f, m_fWidth, pHitInfo))
                        {
                            nHit = COMBAT_CAMERA_HIT_WALL;
                            float fDistance = fastmag(vStart - pHitInfo->m_vHitPosition);
                            if (fDistance < fClosest)
                            {
                                fClosest = fDistance;
                                vClosest = pHitInfo->m_vHitPosition;
                            }
                        }
                    }
                }
                if (ppRooms && nHit == COMBAT_CAMERA_HIT_WALL)
                {
                    pHitInfo->m_vHitPosition = vClosest;
                }
            }
        }
    }
    return nHit;
}

// PC 0x00417420
void CCameraCombat::Activate(BOOL bInstant)
{
    m_pMoveCamera->m_nBehavior = 0;
    m_bFirstUpdate = 1;
    m_fWidth = COMBAT_CAMERA_WIDTH;
    SetBehaviorParameters(TRUE);
    m_fFocus[0] = m_fDesiredFocus[0];
    m_fFocus[1] = m_fDesiredFocus[1];
    m_fFocus[2] = m_fDesiredFocus[2];
    if (!bInstant)
    {
        UpdateAngle(COMBAT_CAMERA_ANGLE_STEPS, TRUE, FALSE);
        if (m_fAngle < 0.0f)
        {
            m_fDefaultAngle = -fabs(m_fDefaultAngle);
            m_fMaxAngle = m_fDefaultAngle;
        }
    }
    m_vSmoothedTarget = Vector(0.0f, 0.0f, 0.0f);
    m_vClippedPosition = Vector(FLT_MAX, FLT_MAX, FLT_MAX);
    m_nOrbitInput = 0;
    m_nOrbitAngle = 0;
    m_fOrbitSpeed = 0.0f;
    m_fOrbitRadius = 0.0f;
    m_bHoldOrbitPosition = 0;
    m_bAngleUpdatePending = 0;
    m_fViewAngle = g_pAppBase->GetCampaign()->GetCamera()->GetViewAngle();
    m_bOrbitRecovery = 0;
    m_nOrbitRecoveryFrames = 0;
    unsigned long nIterator = 0;
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    unsigned long nArea = pCampaign->GetActiveArea()->m_oidSelf.GetIndex();
    for (CGameObject* pObject = pCampaign->GetFirst(nArea, OBJECT_TYPE_PLACEABLE, nIterator); pObject != NULL; pObject = pCampaign->GetNext(nArea, OBJECT_TYPE_PLACEABLE, nIterator))
    {
        pObject->AsCArtPlaceable()->StoreAlpha();
    }
    m_nAngleFrames = 0;
}

// PC 0x00414FD0
void CCameraCombat::UpdateAngle(int nMethod, BOOL bInstant, BOOL bLimit)
{
    if (m_bOrbiting)
    {
        return;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer && pPlayer->GetAnimBase() && pPlayer->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
    {
        Vector vDirection = pPlayer->m_cPositional.m_vOrientation;
        if ((m_bFirstUpdate || m_bKeepFocus || m_bKeepAngle || bLimit) && pPlayer->GetMainCombatTarget() != CObjectId::INVALID_OID)
        {
            CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(pPlayer->GetMainCombatTarget());
            if (pTarget)
            {
                vDirection = m_pMoveCamera->GetCameraHookPosition(pTarget, TRUE) - m_pMoveCamera->GetCameraHookPosition(pPlayer, TRUE);
                vDirection.m_fZ = 0.0f;
                vDirection.Normalize();
            }
        }
        else if (m_oidTarget1 != CObjectId::INVALID_OID && m_oidTarget2 != CObjectId::INVALID_OID)
        {
            Vector vEdge1 = m_pMoveCamera->m_vEdges[0];
            Vector vEdge2 = m_pMoveCamera->m_vEdges[1];
            vDirection = vEdge2 - vEdge1;
            vDirection.m_fZ = 0.0f;
            vDirection.Normalize();
        }
        Vector vCamera = -m_pObject->GetOrientation().zdir();
        vCamera.m_fZ = 0.0f;
        vCamera.Normalize();
        m_fAngle = FindNewAngle(vDirection, vCamera, nMethod, bInstant);
        m_fAngle = max(1.0f, m_fAngle);
        float fMaxAngle = ConstraintAngle(TRUE);
        if ((m_bFirstUpdate || m_pMoveCamera->m_bResetEdges || bLimit || bInstant) && fMaxAngle < m_fAngle)
        {
            m_fAngle = fMaxAngle;
        }
        Vector vPlayer = m_pMoveCamera->GetCameraHookPosition(pPlayer, FALSE);
        Vector vPosition = m_pObject->GetPosition();
        Vector vDistance(vPlayer.m_fX - vPosition.m_fX, vPlayer.m_fY - vPosition.m_fY, 0.0f);
        if (fastmag(vDistance) < 0.26f)
        {
            vPosition = vPosition - vCamera;
        }
        if (FindTarget1Orientation(vDirection, vPlayer, vPosition, TRUE) == TARGET_ORIENTATION_LEFT)
        {
            m_fAngle = -m_fAngle;
        }
    }
    else
    {
        m_fAngle = 5.0f;
    }
}

// PC 0x00418580
int CCameraCombat::Control(float fTimeStep)
{
    UpdateShake(fTimeStep);
    if (m_oidTarget1 == CObjectId::INVALID_OID && m_oidTarget2 == CObjectId::INVALID_OID)
    {
        return FALSE;
    }
    return SetCameraPosition(fTimeStep);
}

// PC 0x00417780
void CCameraCombat::GetCameraPosition(Vector& vPosition, Vector& vTarget)
{
    Vector vNormal(0.0f, 0.0f, 0.0f);
    m_pTarget1 = g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget1);
    m_pTarget2 = g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget2);
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (!pPlayer)
    {
        return;
    }
    BOOL bAngleReset = FALSE;
    while (TRUE)
    {
        SetMemberVariables(pPlayer);
        AdjustCameraFocusFactors(pPlayer);
        Vector* pRectangle = m_pMoveCamera->GetCameraRectangle(m_oidTarget1, m_oidTarget2);
        if (!pRectangle)
        {
            return;
        }
        Vector vWidth(pRectangle[3] - pRectangle[0]);
        Vector vCenter; vCenter = vWidth * 0.5f + pRectangle[0];
        vNormal = cross(vWidth, Vector(0.0f, 0.0f, 1.0f));
        vNormal.Normalize();
        float fHalfWidth = sqrt(vWidth.m_fX * vWidth.m_fX + vWidth.m_fY * vWidth.m_fY) * 0.5f;
        float fHeight = (pRectangle[1].m_fZ - pRectangle[0].m_fZ + pRectangle[2].m_fZ - pRectangle[3].m_fZ) * 0.5f;
        float fOffset = fHeight * m_fFocus[1];
        float fFocusHeight = fHeight * m_fFocus[2];
        float fViewAngle = m_pObject->AsCAurCamera()->GetViewAngle() * DEG_TO_RAD;
        float fVerticalAngle = fViewAngle * 0.3f;
        EXOASSERT(fVerticalAngle > 0.0f);


        EXOASSERT(fViewAngle * 0.4f > 0.0f);
        float fDistance = fHalfWidth / tan(fVerticalAngle);
        float fHeightDistance = fFocusHeight * 3.0776806f;
        fDistance = max(fDistance, fHeightDistance);
        fDistance *= m_fFocus[0];
        float fMinDistance = 0.6f;
        if (fabs(m_fAngle) == 1.0f)
        {
            fMinDistance = 1.2f;
        }
        fMinDistance += fastmag(m_pMoveCamera->m_vRectangle[0] - m_pMoveCamera->m_vRectangle[3]);
        fDistance = max(fDistance, fMinDistance);
        float fCameraDistance = min(20.0f, fDistance);
        fCameraDistance = max(5.0f, fCameraDistance);
        vPosition = vNormal * fCameraDistance + vCenter;
        vCenter.m_fZ += fFocusHeight;
        vPosition.m_fZ = CheckHeight(vPosition) + fOffset;
        m_fHeightOffset = fOffset;
        Vector vFocus = vCenter;
        if (pPlayer->m_oidSelf == m_oidTarget1 || pPlayer->m_oidSelf == m_oidTarget2)
        {
            vFocus = m_pMoveCamera->GetCameraHookPosition(pPlayer, FALSE);
            vFocus.m_fZ = vCenter.m_fZ;
        }
        vPosition = ClipCamera(vPosition, vFocus);
        if (bAngleReset || (!m_nOrbitInput && !m_nOrbitAngle))
        {
            if (m_pTransitionManager->m_nPreviousCameraType == BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA)
            {
                m_vSmoothedTarget = vTarget = m_pObject->GetPosition();
            }
            else
            {
                m_vSmoothedTarget = vTarget = vCenter;
            }
            return;
        }
        bAngleReset = TRUE;
        if (fabs(m_fAngle) > 5.0f)
        {
            m_fAngle = 5.0f;
        }
        else
        {
            m_fAngle = fabs(m_fAngle);
        }
        Vector vDirection = pPlayer->m_cPositional.m_vOrientation;
        if (m_pTarget1 && m_pTarget2)
        {
            if (m_pTarget1 == pPlayer)
            {
                vDirection = m_pTarget2->GetCGameObject_Positional()->m_vPosition - pPlayer->m_cPositional.m_vPosition;
            }
            else
            {
                vDirection = m_pTarget1->GetCGameObject_Positional()->m_vPosition - pPlayer->m_cPositional.m_vPosition;
            }
            vDirection.m_fZ = 0.0f;
            vDirection.Normalize();
        }
        Vector vPlayer = pPlayer->m_cPositional.m_vPosition;
        if (FindTarget1Orientation(vDirection, vPlayer, vPosition, bAngleReset) == TARGET_ORIENTATION_LEFT)
        {
            m_fAngle = -m_fAngle;
        }
        m_fMaxAngle = m_fAngle;
        m_fDefaultAngle = m_fAngle;
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00417DE0
BOOL CCameraCombat::SetCameraPosition(float fTimeStep)
{
    //
    if ((!g_pAppBase->GetGamePaused() && !g_pAppBase->GetPauseRequested()) || g_pAppBase->m_bCombatPaused)
    {
        if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP))
        {
            CGuiManager::m_MouseInfo.HideMouseCursor();
            if (WindowActive && RenderSystem::pCurDev->m_cPresent.Windowed)
            {
                SetCursorPos(RenderSystem::r_settings.m_nWidth / 2, RenderSystem::r_settings.m_nHeight / 2);
            }
        }
    }
    Vector vPosition(0.0f, 0.0f, 0.0f);
    Vector vNormal(0.0f, 0.0f, 0.0f);
    m_pTarget1 = g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget1);
    m_pTarget2 = g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget2);
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (!pPlayer)
    {
        return TRUE;
    }
    SetMemberVariables(pPlayer);
    const CActionTrigger* pActions = g_pAppBase->m_cXbInput.m_cCombatInput.m_aActions;
    if (AdjustOrbitAngle(pActions))
    {
        return TRUE;
    }
    AdjustCameraFocusFactors(pPlayer);
    Vector* pRectangle = m_pMoveCamera->GetCameraRectangle(m_oidTarget1, m_oidTarget2);
    if (!pRectangle)
    {
        return FALSE;
    }
    if (m_bHoldOrbitPosition)
    {
        if (!m_bEdgesMoved)
        {
            return TRUE;
        }
        m_bHoldOrbitPosition = 0;
    }
    Vector vWidth = pRectangle[3] - pRectangle[0];
    Vector vCenter; vCenter = vWidth * 0.5f + pRectangle[0];
    vNormal = cross(vWidth, Vector(0.0f, 0.0f, 1.0f));
    vNormal.Normalize();
    float fHalfWidth = sqrt(vWidth.m_fX * vWidth.m_fX + vWidth.m_fY * vWidth.m_fY) * 0.5f;
    float fHeight = (pRectangle[1].m_fZ - pRectangle[0].m_fZ + pRectangle[2].m_fZ - pRectangle[3].m_fZ) * 0.5f + 0.75f;
    float fOffset = fHeight * m_fFocus[1];
    float fFocusHeight = fHeight * m_fFocus[2];
    float fViewAngle = m_pObject->AsCAurCamera()->GetViewAngle() * DEG_TO_RAD;
    float fVerticalAngle = fViewAngle * 0.3f;
    EXOASSERT(fVerticalAngle > 0.0f);


    EXOASSERT(fViewAngle * 0.4f > 0.0f);
    float fDistance = fHalfWidth / tan(fVerticalAngle);
    float fHeightDistance = fFocusHeight * 3.0776806f;
    fDistance = max(fDistance, fHeightDistance);
    fDistance *= m_fFocus[0];
    if (!m_bIgnoreMinDistance)
    {
        float fMinDistance = 0.6f;
        if (fabs(m_fAngle) == 1.0f)
        {
            fMinDistance = 1.2f;
        }
        fMinDistance += fastmag(m_pMoveCamera->m_vRectangle[0] - m_pMoveCamera->m_vRectangle[3]);
        fDistance = max(fDistance, fMinDistance);
    }
    float fCameraDistance;
    if (20.0f < fDistance)
    {
        fCameraDistance = 20.0f;
    }
    else
    {
        fCameraDistance = fDistance;
        if (5.0f > fDistance)
        {
            fCameraDistance = 5.0f;
        }
    }
    CPlayerCreature* pCreature = g_pAppBase->GetCampaign()->GetPlayerCreature();
    vPosition = pCreature->m_cPositional.m_vPosition - pCreature->m_cPositional.m_vOrientation * fCameraDistance;
    vCenter.m_fZ += fFocusHeight;
    vPosition.m_fZ = CheckHeight(vPosition); vPosition.m_fZ += fOffset;
    m_fHeightOffset = fOffset;
    Vector vFocus = vCenter;
    if (pPlayer->m_oidSelf == m_oidTarget1 || pPlayer->m_oidSelf == m_oidTarget2)
    {
        vFocus = m_pMoveCamera->GetCameraHookPosition(pPlayer, FALSE);
        vFocus.m_fZ = vCenter.m_fZ;
    }
    vPosition = ClipCamera(vPosition, vFocus);
    CreatureHitCheck(vPosition);
    if (m_bFirstUpdate)
    {
        vPosition = InterpolatePosition(fTimeStep, vPosition, 400.0f, 20.0f);
    }
    if (m_nOrbitInput && m_bOrbiting)
    {
        vPosition = InterpolatePosition(fTimeStep, vPosition, 400.0f, 20.0f);
    }
    else if (pPlayer->GetStatus(STATUS_EVASION, 0) && !m_bOrbitRecovery)
    {
        vPosition = InterpolatePosition(fTimeStep, vPosition, 49.0f, 14.0f);
    }
    else if (m_pMoveCamera->GetInStairs() && pPlayer->GetStatus(STATUS_EVASION, 1))
    {
        vPosition = InterpolatePosition(fTimeStep, vPosition, 100.0f, 20.0f);
    }
    else if (pPlayer->GetStatus(STATUS_EVASION) || m_bOrbitRecovery)
    {
        vPosition = InterpolatePosition(fTimeStep, vPosition, 20.0f, 8.94f);
    }
    else if (pPlayer->GetStatus(STATUS_DAMAGE_REACTION_LARGE) || pPlayer->IsMoving())
    {
        vPosition = InterpolatePosition(fTimeStep, vPosition, 49.0f, 14.0f);
    }
    else if (IsPlayerDoingCombatMove(pPlayer))
    {
        if (pPlayer->GetStatus(STATUS_ATTACK_OPENING))
        {
            if (m_bAngleUpdatePending)
            {
                UpdateAngle(COMBAT_CAMERA_ANGLE_EXACT, TRUE, FALSE);
            }
            m_bAngleUpdatePending = 0;
        }
        else
        {
            m_bAngleUpdatePending = 1;
        }
        vPosition = InterpolatePosition(fTimeStep, vPosition, 100.0f, 20.0f);
    }
    else if (!pPlayer->GetStatus(STATUS_NO_COMBAT_WALK))
    {
        if (m_bAngleUpdatePending)
        {
            if (!m_nOrbitAngle)
            {
                UpdateAngle(COMBAT_CAMERA_ANGLE_EXACT, TRUE, FALSE);
            }
            m_bAngleUpdatePending = 0;
        }
        vPosition = InterpolatePosition(fTimeStep, vPosition, 100.0f, 20.0f);
    }
    m_pObject->SetPosition(vPosition);
    SetCameraOrientation(vPosition, vCenter, fTimeStep, pPlayer);
    m_bFirstUpdate = 0;
    AdjustCameraAngle(fCameraDistance);
    return TRUE;
}

//
// PC 0x00413880
void CCameraCombat::SetCameraOrientation(Vector vPosition, Vector vTarget, float fTimeStep, CPlayerCreature* pPlayer)
{
    Vector vDirection(0.0f, 0.0f, 0.0f);
    if ((m_fOrbitSpeed > 1.0f || m_bOrbitRecovery) && !pPlayer->GetStatus(STATUS_EVASION) && !pPlayer->GetStatus(STATUS_DAMAGE_REACTION_LARGE))
    {
        m_vSmoothedTarget = (vTarget - m_vSmoothedTarget) * 0.05f + m_vSmoothedTarget;
        if (!m_bOrbitRecovery)
        {
            m_nOrbitRecoveryFrames = 60;
        }
        m_bOrbitRecovery = 1;
    }
    else if (!pPlayer->GetStatus(STATUS_EVASION) && !pPlayer->GetStatus(STATUS_DAMAGE_REACTION_LARGE) && !pPlayer->IsMoving())
    {
        m_vSmoothedTarget = (vTarget - m_vSmoothedTarget) * 0.15f + m_vSmoothedTarget;
    }
    else
    {
        m_vSmoothedTarget = (vTarget - m_vSmoothedTarget) * 0.25f + m_vSmoothedTarget;
        m_bOrbitRecovery = 0;
        m_nOrbitRecoveryFrames = 0;
    }
    if (m_bOrbitRecovery && m_fOrbitSpeed == 1.0f)
    {
        float fDistance = fastmag(vTarget - m_vSmoothedTarget);
        m_nOrbitRecoveryFrames--;
        if (fDistance < 0.1f || m_nOrbitRecoveryFrames <= 0)
        {
            m_bOrbitRecovery = 0;
            m_nOrbitRecoveryFrames = 0;
        }
    }
    vTarget = m_vSmoothedTarget;
    m_vLookAtPosition = m_vSmoothedTarget;
    vDirection = vTarget - vPosition;
    vDirection.Normalize();
    float fBlend = 1.0f - powf(0.5f, fTimeStep * COMBAT_CAMERA_TURN_RATE);

    if (pPlayer)
    {
        m_pObject->GetScene()->SetSceneFocus(m_pMoveCamera->GetCameraHookPosition(pPlayer, FALSE));
    }
    else
    {
        m_pObject->GetScene()->SetSceneFocus(m_pMoveCamera->GetCameraHookPosition(m_pTarget1, FALSE));
        vDirection = pPlayer->m_cPositional.m_vOrientation;
    }
    Quaternion qLook = CAurCamera::GetLookAtOrientation(vDirection, zaxis);
    Quaternion qCamera = YawPitchRoll(m_fShakeYaw, m_fShakePitch, 0.0f) * qLook;
    m_pObject->SetOrientation(normalize(slerp(m_pObject->GetOrientation(), qCamera, fBlend)));
}

// PC 0x00415360
Vector CCameraCombat::ClipCamera(Vector& vStart, Vector& vEnd)
{
    BOOL bHit = FALSE;
    if (!m_pTarget1 && !m_pTarget2)
    {
        return vStart;
    }
    CWalkHitInfo cHitInfo;
    Vector vPosition = vStart;
    Vector vDirection = vStart - vEnd;
    cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_LINE_OF_SIGHT;
    cHitInfo.m_bIgnoreHeight = FALSE;
    m_fWidth = COMBAT_CAMERA_WIDTH;
    int nHit = CameraHitCheck(vEnd, vStart, &cHitInfo);
    if (nHit != COMBAT_CAMERA_HIT_NONE)
    {
        Vector vHit = cHitInfo.m_vHitPosition;
        float fDistance = fastmag(vHit - vStart);
        if (nHit == COMBAT_CAMERA_HIT_PLACEABLE)
        {
            fDistance += 0.2f;
        }
        Vector vOffset = fastnormalize(vDirection) * fDistance;
        vPosition -= vOffset;
        bHit = TRUE;
    }
    m_nOrbitAngle = 0;
    if (bHit)
    {
        m_nOrbitInput = 1;
        Vector vDistance(0.0f, 0.0f, 0.0f);
        float fDistance = FLT_MAX;
        if (m_pTarget1->AsCPlayerCreature())
        {
            vDistance = vPosition - m_pTarget1->GetPosition();
            vDistance.m_fZ = 0.0f;
            fDistance = magnitude(vDistance);
        }
        else if (m_pTarget2->AsCPlayerCreature())
        {
            vDistance = vPosition - m_pTarget2->GetPosition();
            vDistance.m_fZ = 0.0f;
            fDistance = magnitude(vDistance);
        }
        if (fDistance < m_fTargetRadius)
        {
            m_nOrbitAngle = 1;
            m_vClippedPosition = vPosition;
        }
        else
        {
            m_vClippedPosition = Vector(FLT_MAX, FLT_MAX, FLT_MAX);
        }
    }
    else if (m_fOrbitSpeed == 1.0f)
    {
        vPosition.m_fZ = vStart.m_fZ;
        m_nOrbitInput = 0;
        Vector vDistance(0.0f, 0.0f, 0.0f);
        float fDistance = FLT_MAX;
        if (m_pTarget1->AsCPlayerCreature())
        {
            vDistance = m_vClippedPosition - m_pMoveCamera->GetCameraHookPosition(m_pTarget1, FALSE);
            vDistance.m_fZ = 0.0f;
            fDistance = magnitude(vDistance);
        }
        else if (m_pTarget2->AsCPlayerCreature())
        {
            vDistance = m_vClippedPosition - m_pMoveCamera->GetCameraHookPosition(m_pTarget2, FALSE);
            vDistance.m_fZ = 0.0f;
            fDistance = magnitude(vDistance);
        }
        if (fDistance < m_fTargetRadius)
        {
            m_nOrbitInput = 1;
            m_nOrbitAngle = 1;
        }
        else
        {
            m_vClippedPosition = Vector(FLT_MAX, FLT_MAX, FLT_MAX);
        }
    }
    else
    {
        m_vClippedPosition = Vector(FLT_MAX, FLT_MAX, FLT_MAX);
    }
    float fHeight = g_pAppBase->GetCampaign()->GetActiveArea()->ComputeHeight(vPosition, TRUE, FALSE);
    if (fHeight != CAMERA_GROUND_HEIGHT_INVALID)
    {
        if (vPosition.m_fZ < fHeight)
        {
            vPosition.m_fZ += fHeight - vPosition.m_fZ;
        }
        else if (vPosition.m_fZ > fHeight + 6.0f)
        {
            vPosition.m_fZ = vStart.m_fZ;
        }
    }
    else
    {
        vPosition.m_fZ = vStart.m_fZ;
    }
    vPosition.m_fZ = CheckHeight(vPosition);
    return vPosition;
}

// PC 0x00413DB0
void CCameraCombat::SetMemberVariables(CPlayerCreature* pPlayer)
{
    m_fTargetRadius = 2.0f;
    if (m_pTarget1 != NULL && m_pTarget2 != NULL)
    {
        m_fTargetRadius += m_pTarget1->GetPersonalSpace();
        m_fTargetRadius += m_pTarget2->GetPersonalSpace();
    }
    Vector vCamera = m_pObject->GetPosition();
    vCamera.m_fZ = 0.0f;
    Vector vPlayer = m_pMoveCamera->GetCameraHookPosition(pPlayer, FALSE);
    vPlayer.m_fZ = 0.0f;
    m_fPlayerDistance = fastmag(vCamera - vPlayer);
    m_fFocusSpeed = 0.25f;
    if (pPlayer->GetStatus(STATUS_NO_COMBAT_WALK))
    {
        if (pPlayer->m_oidSelf == m_oidTarget1)
        {
            m_oidTarget2 = CObjectId::INVALID_OID;
        }
        else
        {
            m_oidTarget1 = CObjectId::INVALID_OID;
        }
    }
}

// PC 0x00415880
BOOL CCameraCombat::AdjustCameraAngle(float fDistance)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (!m_bOrbiting && !IsPlayerDoingCombatMove(pPlayer) && !m_bOrbitRecovery)
    {
        float fLimit = ConstraintAngle(FALSE);
        if (m_fAngle < 0.0f)
        {
            fLimit = -fLimit;
        }
        if (m_pMoveCamera->IsFreeBehavior() || m_pMoveCamera->m_nBehavior == COMBAT_CAMERA_BEHAVIOR_FOCUS)
        {
            if (m_nOrbitAngle)
            {
                Vector vDistance = m_pObject->GetPosition() - g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.m_vPosition;
                vDistance.m_fZ = 0.0f;
                if (fastmag(vDistance) < fDistance)
                {
                    if (m_fDefaultAngle > 0.0f)
                    {
                        m_fDefaultAngle = 1.0f;
                    }
                    else
                    {
                        m_fDefaultAngle = -1.0f;
                    }
                }
            }
            else
            {
                m_fDefaultAngle = m_fMaxAngle;
            }
        }
        if (m_bEdgesMoved || m_bKeepFocus || m_bKeepAngle || IsOrbiting() || fabs(m_fAngle) > fabs(fLimit))
        {
            float fStep;
            if (!m_pMoveCamera->IsFreeBehavior() && m_pMoveCamera->m_nBehavior != COMBAT_CAMERA_BEHAVIOR_FOCUS && m_bKeepFocus)
            {
                if (m_pMoveCamera->m_nBehavior == COMBAT_CAMERA_BEHAVIOR_ROTATION)
                {
                    fStep = 5.0f;
                }
                else
                {
                    fStep = m_fAngleStep;
                }
                m_nAngleFrames = 0;
            }
            else if (!m_pMoveCamera->IsFreeBehavior() && m_pMoveCamera->m_nBehavior != COMBAT_CAMERA_BEHAVIOR_FOCUS && m_bKeepAngle)
            {
                fStep = 0.0f;
                UpdateAngle(COMBAT_CAMERA_ANGLE_EXACT, TRUE, FALSE);
                m_nAngleFrames = 0;
            }
            else if (m_nOrbitAngle)
            {
                if (!IsPlayerDoingCombatMove(pPlayer) && fabs(m_fDefaultAngle) == 1.0f)
                {
                    fStep = 10.0f;
                }
                else
                {
                    fStep = 0.0f;
                }
                m_nAngleFrames = 0;
            }
            else if (fabs(m_fAngle) > fabs(fLimit))
            {
                fStep = 5.0f;
                m_nAngleFrames = 0;
            }
            else
            {
                fStep = 0.0f;
            }
            if (m_pMoveCamera->m_nBehavior == COMBAT_CAMERA_BEHAVIOR_ROTATION)
            {
                m_fDefaultAngle = -m_fDefaultAngle;
            }
            else if (fStep > 0.0f)
            {
                float fGoal = m_fDefaultAngle;
                if (fabs(m_fDefaultAngle) > fabs(fLimit) || fabs(m_fAngle) > fabs(fLimit))
                {
                    fGoal = fLimit;
                }
                if (m_fAngle > fGoal)
                {
                    m_fAngle -= fStep;
                    m_fAngle = max(m_fAngle, fGoal);
                    if (m_fAngle == 0.0f)
                    {
                        m_fAngle = -1.0f;
                    }
                }
                else if (m_fAngle < fGoal)
                {
                    m_fAngle += fStep;
                    m_fAngle = min(m_fAngle, fGoal);
                    if (m_fAngle == 0.0f)
                    {
                        m_fAngle = 1.0f;
                    }
                }
            }
        }
    }
    return FALSE;
}

// PC 0x004125B0
float CCameraCombat::FindNewAngle(Vector vFirst, Vector vSecond, int nMethod, BOOL bLimit)
{
    float fDot = vFirst * vSecond;
    float fAngle = m_fAngle;
    if (nMethod == COMBAT_CAMERA_ANGLE_EXACT)
    {
        fAngle = floor(fabs(acos(fDot) * (180.0f / PI)));
        if (!bLimit || fAngle < COMBAT_CAMERA_MAX_ANGLE)
        {
            return fAngle;
        }
        return COMBAT_CAMERA_MAX_ANGLE;
    }
    else if (nMethod == COMBAT_CAMERA_ANGLE_KEEP)
    {
        fAngle = floor(fabs(acos(fDot) * (180.0f / PI)));
        float fCurrent = fabs((double)m_fAngle);
        if (fAngle >= fCurrent - COMBAT_CAMERA_ANGLE_TOLERANCE && fAngle <= fCurrent + COMBAT_CAMERA_ANGLE_TOLERANCE)
        {
            return fCurrent;
        }
    }
    else if (nMethod == COMBAT_CAMERA_ANGLE_STEPS)
    {
        if (fDot > 0.9962f)
        {
            return 1.0f;
        }
        if (fDot > 0.9659f)
        {
            return 5.0f;
        }
        if (fDot > 0.7071f)
        {
            return 25.0f;
        }
        if (fDot > 0.4226f)
        {
            return 45.0f;
        }
        if (fDot > 0.0f)
        {
            return 65.0f;
        }
        return COMBAT_CAMERA_MAX_ANGLE;
    }
    return fAngle;
}

// PC 0x00412720
void CCameraCombat::AdjustCameraFocusFactors(CPlayerCreature* pPlayer)
{
    if (m_nOrbitAngle != 0 && !m_bKeepFocus)
    {
        float fFocusY = m_fFocus[1];
        float fFocusZ = m_fFocus[2];
        if (!g_pAppBase->m_bCombatPaused)
        {
            fFocusY = 1.0f;
            fFocusZ = 0.9f;
        }
        m_fFocus[0] += (m_fDesiredFocus[0] - m_fFocus[0]) * m_fFocusSpeed;
        m_fFocus[1] += (fFocusY - m_fFocus[1]) * m_fFocusSpeed;
        m_fFocus[2] += (fFocusZ - m_fFocus[2]) * m_fFocusSpeed;
    }
    else
    {
        m_fFocus[0] += (m_fDesiredFocus[0] - m_fFocus[0]) * m_fFocusSpeed;
        m_fFocus[1] += (m_fDesiredFocus[1] - m_fFocus[1]) * m_fFocusSpeed;
        m_fFocus[2] += (m_fDesiredFocus[2] - m_fFocus[2]) * m_fFocusSpeed;
    }
}

// PC 0x004127F0
float CCameraCombat::CheckHeight(Vector vPosition)
{
    float fResult = vPosition.m_fZ;
    float fHeight = vPosition.m_fZ;
    CGameObject* pTarget = m_pTarget1;
    if (pTarget == NULL)
    {
        pTarget = m_pTarget2;
    }
    if (pTarget != NULL)
    {
        const Vector& vTarget = pTarget->GetPosition();
        fHeight = g_pAppBase->GetCampaign()->GetActiveArea()->ComputeHeight(vTarget, TRUE, FALSE);
    }
    if (fHeight != CAMERA_GROUND_HEIGHT_INVALID)
    {
        if (fHeight - 1.0f > vPosition.m_fZ)
        {
            fResult = fHeight;
        }
        else if (vPosition.m_fZ > fHeight + m_fMaxHeight)
        {
            fResult = fHeight + m_fMaxHeight;
        }
    }
    return fResult;
}

// Dead code: not in the PC executable
void CCameraCombat::AdjustViewAngle(Vector& vPosition, Vector& vTarget, float fDistance)
{
    CAurCamera* pCamera = g_pAppBase->GetCampaign()->GetCamera();
    float fViewAngle = pCamera->GetViewAngle();
    if (m_bEdgesMoved)
    {
        Vector vDistance = vPosition - vTarget;
        vDistance.m_fZ = 0.0f;
        float fChange = fDistance - fastmag(vDistance);
        if (m_nOrbitAngle)
        {
            if (fChange > 1.0f)
            {
                float fSlope = (60.0f - m_fViewAngle) * 0.5f;
                float fNewAngle = min(fChange * fSlope + (m_fViewAngle - 0.5f * fSlope), 60.0f);
                if (fNewAngle >= fViewAngle)
                {
                    fNewAngle = min(fNewAngle, fViewAngle + 0.5f);
                }
                else
                {
                    fNewAngle = fViewAngle - 0.1f;
                }
                pCamera->SetViewAngle(fNewAngle);
            }
        }
        else if (fChange < 0.8f && fChange > 0.0f)
        {
            if (fViewAngle != m_fViewAngle)
            {
                pCamera->SetViewAngle(max(fViewAngle - 0.05f, m_fViewAngle));
            }
        }
    }
}

void CCameraCombat::AdjustDistance(const CActionTrigger* pTrigger)
{
}

void CCameraCombat::SetOrbitAngle(float fOrbitAngle)
{
    if (fOrbitAngle > COMBAT_CAMERA_MAX_ANGLE)
    {
        fOrbitAngle = COMBAT_CAMERA_MAX_ANGLE;
    }
    else if (fOrbitAngle < -COMBAT_CAMERA_MAX_ANGLE)
    {
        fOrbitAngle = -COMBAT_CAMERA_MAX_ANGLE;
    }
    m_fDefaultAngle = fOrbitAngle;
}

// PC 0x004128C0
BOOL CCameraCombat::LineIntersect2D(Vector vStart1, Vector vDirection1, Vector vStart2, Vector vDirection2, Vector& vIntersection)
{
    float fSlope1;
    float fOffset1;
    float fSlope2;
    float fOffset2;
    if (vDirection1.m_fX != 0.0f)
    {
        fSlope1 = vDirection1.m_fY / vDirection1.m_fX;
        fOffset1 = vStart1.m_fY - vStart1.m_fX * fSlope1;
    }
    else
    {
        fSlope1 = FLT_MAX;
        fOffset1 = -FLT_MAX;
    }
    if (vDirection2.m_fX != 0.0f)
    {
        fSlope2 = vDirection2.m_fY / vDirection2.m_fX;
        fOffset2 = vStart2.m_fY - vStart2.m_fX * fSlope2;
    }
    else
    {
        fSlope2 = FLT_MAX;
        fOffset2 = -FLT_MAX;
    }
    if (fSlope1 != fSlope2)
    {
        float fX = (fOffset2 - fOffset1) / (fSlope1 - fSlope2);
        vIntersection.m_fX = fX;
        vIntersection.m_fY = fX * fSlope1 + fOffset1;
        return TRUE;
    }
    return FALSE;
}

// PC 0x00413EA0
float CCameraCombat::ConstraintAngle(BOOL bInstant)
{
    float fDistance = COMBAT_CAMERA_MAX_DISTANCE;
    if (!bInstant)
    {
        if (m_pTarget1 && m_pTarget2 &&
            ((m_pTarget1->AsCCreature() && m_pTarget1->AsCCreature()->GetStatus(STATUS_DAMAGE_REACTION_LARGE)) ||
             (m_pTarget2->AsCCreature() && m_pTarget2->AsCCreature()->GetStatus(STATUS_DAMAGE_REACTION_LARGE))))
        {
            fDistance = fastmag(m_pMoveCamera->GetCameraHookPosition(m_pTarget1, FALSE) - m_pMoveCamera->GetCameraHookPosition(m_pTarget2, FALSE));
        }
        else
        {
            fDistance = fastmag(m_pMoveCamera->GetEdge(0) - m_pMoveCamera->GetEdge(1));
        }
    }
    else
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer && pPlayer->GetMainCombatTarget() != CObjectId::INVALID_OID)
        {
            CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(pPlayer->GetMainCombatTarget());
            if (pTarget)
            {
                fDistance = fastmag(m_pMoveCamera->GetCameraHookPosition(pPlayer, FALSE) - m_pMoveCamera->GetCameraHookPosition(pTarget, FALSE));
            }
        }
    }
    float fAngle = COMBAT_CAMERA_MAX_ANGLE - fDistance * COMBAT_CAMERA_ANGLE_PER_METER;
    if (!(fAngle < COMBAT_CAMERA_MAX_ANGLE))
    {
        return COMBAT_CAMERA_MAX_ANGLE;
    }
    if (!(fAngle > 1.0f))
    {
        return 1.0f;
    }
    return fAngle;
}

// PC 0x00415BF0
int CCameraCombat::AdjustOrbitAngle(const CActionTrigger* pTrigger)
{
    static float fLastYaw = 0.0f;
    Quaternion qRotation;
    float fInput = pTrigger[ACTION_COMBAT_CAMERA].m_fValue;
    g_pAppBase->GetCampaign()->GetPlayerCreature();
    float fAngle = (fLastYaw + fInput) / 2.0f;
    fAngle *= 0.1f;
    if (fAngle < -89.5f)
    {
        fAngle = -89.5f;
    }
    else if (fAngle > 89.5f)
    {
        fAngle = 89.5f;
    }
    if (g_pAppBase->GetCombat() && (g_pAppBase->GetCombat()->m_pCombatInput->m_nButtons & COMBAT_BUTTON_CAMERA) &&
        !g_pAppBase->GetCampaign()->GetPlayerCreature()->GetStatus(STATUS_EVASION) && fAngle != 0.0f)
    {
        m_bOrbiting = 1;
        if (m_fOrbitRadius <= 0.0f)
        {
            m_fOrbitRadius = m_fPlayerDistance;
            float fRadius = 1.0f;
            if (m_pTarget1)
            {
                fRadius += m_pTarget1->GetPersonalSpace();
            }
            if (m_pTarget2)
            {
                fRadius += m_pTarget2->GetPersonalSpace();
            }
            m_fOrbitRadius = max(m_fOrbitRadius, fRadius);
        }
        if (m_nOrbitAngle && m_fOrbitSpeed == COMBAT_CAMERA_MAX_ORBIT_SPEED)
        {
            m_fOrbitSpeed = max(1.0f, m_fOrbitSpeed - 1.0f);
        }
        fAngle = fAngle * m_fOrbitSpeed * -COMBAT_CAMERA_TIME_STEP;
        fLastYaw = fInput;
        qRotation = Quaternion(zaxis, fAngle);
        m_fOrbitSpeed += 1.0f;
        if (m_fOrbitSpeed > COMBAT_CAMERA_MAX_ORBIT_SPEED)
        {
            m_fOrbitSpeed = COMBAT_CAMERA_MAX_ORBIT_SPEED;
        }
        m_fOrbitReleaseTime = -11.0f;
    }
    else if (m_fOrbitReleaseTime <= -10.0f)
    {
        m_fOrbitReleaseTime = 0.5f;
    }
    else if (m_fOrbitReleaseTime > 0.0f)
    {
        m_fOrbitReleaseTime -= COMBAT_CAMERA_TIME_STEP;
    }
    else if (m_fOrbitReleaseTime <= 0.0f)
    {
        m_bOrbiting = 0;
        if (m_fOrbitSpeed > 1.0f)
        {
            fAngle = fLastYaw * m_fOrbitSpeed * -COMBAT_CAMERA_TIME_STEP;
            qRotation = Quaternion(zaxis, fAngle);
            m_fOrbitSpeed -= 1.0f;
            if (m_fOrbitSpeed < 1.0f)
            {
                m_fOrbitSpeed = 1.0f;
            }
            UpdateAngle(COMBAT_CAMERA_ANGLE_EXACT, FALSE, FALSE);
            m_fMaxAngle = m_fAngle;
            m_fDefaultAngle = m_fAngle;
            m_bHoldOrbitPosition = 1;
        }
    }
    if (m_fOrbitSpeed > 1.0f)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        Vector vTarget = m_pMoveCamera->GetCameraHookPosition(pPlayer, FALSE);
        float fHeight = vTarget.m_fZ;
        vTarget.m_fZ = 0.0f;
        Vector vPosition = m_pObject->GetPosition();
        vPosition.m_fZ = 0.0f;
        Vector vDirection = vTarget - vPosition;
        vDirection.Normalize();
        vPosition = vTarget - vDirection * m_fOrbitRadius;
        vPosition.m_fZ = m_pObject->GetPosition().m_fZ;
        vTarget.m_fZ = (fHeight - m_vLookAtPosition.m_fZ) * 0.25f + m_vLookAtPosition.m_fZ;
        m_vLookAtPosition.m_fZ = vTarget.m_fZ;
        Vector vOffset;
        vOffset.m_fX = vPosition.m_fX - vTarget.m_fX;
        vOffset.m_fY = vPosition.m_fY - vTarget.m_fY;
        vOffset.m_fZ = vPosition.m_fZ - vTarget.m_fZ;
        Vector vCamera = qRotation * vOffset + vTarget;
        vCamera = ClipCamera(vCamera, vTarget);
        CreatureHitCheck(vCamera);
        vCamera = InterpolatePosition(COMBAT_CAMERA_TIME_STEP, vCamera, 225.0f, 30.0f);
        m_pObject->SetPosition(vCamera);
        SetCameraOrientation(vCamera, vTarget, COMBAT_CAMERA_TIME_STEP, pPlayer);
    }
    else
    {
        m_bOrbiting = 0;
        m_fOrbitRadius = 0.0f;
    }
    return m_bOrbiting;
}

//
// PC 0x00412970
Vector CCameraCombat::Rotate2D(Vector& vDirection, float fDegrees)
{
    Vector vRotated;
    float fRadians = fDegrees * DEG_TO_RAD;
    float fCosine = cos(fRadians);
    float fSine = sin(fRadians);
    vRotated.m_fX = fCosine * vDirection.m_fX - fSine * vDirection.m_fY;
    vRotated.m_fY = fSine * vDirection.m_fX + fCosine * vDirection.m_fY;
    vRotated.m_fZ = vDirection.m_fZ;
    vRotated.Normalize();
    return vRotated;
}

// Dead code: not in the PC executable
BOOL CCameraCombat::IsBetween(CGameObject* pObject, CGameObject* pFirst, CGameObject* pSecond)
{
    if (!pObject || !pFirst || !pSecond)
    {
        return FALSE;
    }
    Vector vDirection = m_pObject->GetOrientation().ydir();
    Vector vObject = m_pMoveCamera->GetCameraHookPosition(pObject, FALSE);
    Vector vFirst = m_pMoveCamera->GetCameraHookPosition(pFirst, FALSE);
    Vector vSecond = m_pMoveCamera->GetCameraHookPosition(pSecond, FALSE);
    Vector vDistance = vObject - vFirst;
    vDistance.m_fZ = 0.0f;
    float fFirstDistance = magnitude(vDistance);
    int nFirstSide = FindTarget1Orientation(vDirection, vObject, vFirst, TRUE);
    Vector vOther = vObject - vSecond;
    vOther.m_fZ = 0.0f;
    float fSecondDistance = magnitude(vOther);
    int nSecondSide = FindTarget1Orientation(vDirection, vObject, vSecond, TRUE);
    return nFirstSide != nSecondSide && (fFirstDistance > 2.5f || fSecondDistance > 2.5f);
}

// PC 0x004162F0
void CCameraCombat::SetTargets(const CObjectId& oidTarget1, const CObjectId& oidTarget2, BOOL bInstant)
{
    if (oidTarget1 != CObjectId::INVALID_OID && oidTarget2 != CObjectId::INVALID_OID)
    {
        if (bInstant)
        {
            m_pMoveCamera->m_bResetEdges = TRUE;
            m_pMoveCamera->m_nResetEdgesFrames = 60;
        }
        if (m_oidTarget1 != oidTarget1 || m_oidTarget2 != oidTarget2)
        {
            CGameObject* pOldTarget = NULL;
            CGameObject* pNewTarget = NULL;
            unsigned long oidPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_oidSelf.m_nId;
            if (oidPlayer == m_oidTarget1.m_nId && oidPlayer == oidTarget1.m_nId)
            {
                pOldTarget = g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget2);
                pNewTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget2);
            }
            else if (oidPlayer == m_oidTarget1.m_nId && oidPlayer == oidTarget2.m_nId)
            {
                pOldTarget = g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget2);
                pNewTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget1);
            }
            else if (oidPlayer == m_oidTarget2.m_nId && oidPlayer == oidTarget1.m_nId)
            {
                pOldTarget = g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget1);
                pNewTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget2);
            }
            else if (oidPlayer == m_oidTarget2.m_nId && oidPlayer == oidTarget2.m_nId)
            {
                pOldTarget = g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget1);
                pNewTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget1);
            }
            if (pOldTarget != NULL && pNewTarget != NULL)
            {
                UpdateAngle(COMBAT_CAMERA_ANGLE_STEPS, TRUE, TRUE);
            }
        }
    }
    m_oidTarget1 = oidTarget1;
    m_oidTarget2 = oidTarget2;
}

// PC 0x004129E0
int CCameraCombat::FindTarget1Orientation(Vector& vDirection, Vector& vTarget1, Vector& vTarget2, BOOL bSideOnly)
{
    vDirection.m_fZ = 0.0f;
    vDirection.Normalize();
    Vector vToTarget = vTarget2 - vTarget1;
    vToTarget.m_fZ = 0.0f;
    vToTarget.Normalize();
    float fDot = vToTarget * vDirection;
    if (fDot > 0.7 && !bSideOnly)
    {
        return TARGET_ORIENTATION_FRONT;
    }
    if (fDot < -0.7 && !bSideOnly)
    {
        return TARGET_ORIENTATION_BEHIND;
    }
    if (vToTarget.m_fY * vDirection.m_fX - vToTarget.m_fX * vDirection.m_fY < 0.0f)
    {
        return TARGET_ORIENTATION_RIGHT;
    }
    return TARGET_ORIENTATION_LEFT;
}

// PC 0x00412AB0
CCameraCombat::~CCameraCombat()
{
    if (m_pMoveCamera != NULL)
    {
        delete m_pMoveCamera;
        m_pMoveCamera = NULL;
    }
    if (g_pAppBase->GetCampaign()->GetPlayerCreature()->m_pPlayerControl != NULL)
    {
        CPlayerControl* pControl = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPlayerControl();
        pControl->SetEnabled(TRUE);
    }
    if (m_pTransitionManager != NULL)
    {
        m_pTransitionManager->CleanCameraPointer(GetType());
    }
}

// PC 0x004140E0
void CCameraCombat::SetBehaviorParameters(BOOL bInstant)
{
    float fDistanceFactor = 0.0f;
    float fHeightFactor = 0.0f;
    float fTargetHeight = 0.0f;
    BOOL bFollowPlayer = FALSE;
    float fAngle = 0;
    BOOL bMirror = FALSE;
    int nKeepAngle = 0;
    int nRow = m_pMoveCamera->GetBehavior();
    C2DA* pTable = g_pRules->Get2DArrays()->GetCamMoveBehaviorTable();
    pTable->GetINTEntry(nRow, CAMMOVEBEHAVIOR_COLUMN_FOLLOWPLAYER, &bFollowPlayer);
    pTable->GetFLOATEntry(nRow, CAMMOVEBEHAVIOR_COLUMN_TARGETHEIGHT, &fTargetHeight);
    pTable->GetINTEntry(nRow, CAMMOVEBEHAVIOR_COLUMN_OPPOSITEANGLE, &bMirror);
    pTable->GetINTEntry(nRow, CAMMOVEBEHAVIOR_COLUMN_FINDANGLE, &nKeepAngle);
    if ((bInstant && m_pMoveCamera->IsFreeBehavior()) ||
        !m_pMoveCamera->IsFreeBehavior())
    {
        pTable->GetFLOATEntry(nRow, CAMMOVEBEHAVIOR_COLUMN_DISTFACTOR, &fDistanceFactor);
        pTable->GetFLOATEntry(nRow, CAMMOVEBEHAVIOR_COLUMN_CAMERAHEIGHT, &fHeightFactor);
        pTable->GetFLOATEntry(nRow, CAMMOVEBEHAVIOR_COLUMN_CAMANGLE, &fAngle);
        if (m_pMoveCamera->IsFreeBehavior())
        {
            m_fFreeDistanceFactor = fDistanceFactor;
            m_fFreeHeightFactor = fHeightFactor;
            m_fMaxAngle = fAngle;
        }
    }
    else
    {
        fDistanceFactor = m_fFreeDistanceFactor;
        fHeightFactor = m_fFreeHeightFactor;
        fAngle = fabs(m_fMaxAngle);
    }
    m_fDesiredFocus[0] = fDistanceFactor;
    m_fDesiredFocus[1] = fHeightFactor;
    m_fDesiredFocus[2] = fTargetHeight;
    m_bKeepFocus = FALSE;
    m_bKeepAngle = 0;
    if (nKeepAngle)
    {
        m_bKeepAngle = nKeepAngle;
    }
    else if (fAngle != 0.0f)
    {
        if (!bInstant && !m_pMoveCamera->IsFreeBehavior())
        {
            fAngle = ConstraintAngle(FALSE);
        }
        if (m_fAngle < 0.0f)
        {
            if (bMirror)
            {
                m_fDefaultAngle = fAngle;
            }
            else
            {
                m_fDefaultAngle = -fAngle;
            }
            m_fMaxAngle = m_fDefaultAngle;
        }
        else
        {
            if (bMirror)
            {
                m_fDefaultAngle = -fAngle;
            }
            else
            {
                m_fDefaultAngle = fAngle;
            }
            m_fMaxAngle = m_fDefaultAngle;
        }
        bInstant = FALSE;
        pTable->GetINTEntry(nRow, CAMMOVEBEHAVIOR_COLUMN_FORCEANGLE, &bInstant);
        if (bInstant)
        {
            m_fAngle = m_fDefaultAngle;
        }
        m_fAngleStep = fabs((m_fAngle - m_fDefaultAngle) * 0.1f);
        if (!m_pMoveCamera->IsFreeBehavior())
        {
            m_bKeepFocus = TRUE;
        }
    }
    m_pMoveCamera->m_bFollowPlayer = bFollowPlayer;
}

// PC 0x004143B0
void CCameraCombat::SetCombatCameraBehavior(int nBehavior, BOOL bInstant)
{
    if (nBehavior == 0)
    {
        if (g_pAppBase->GetFocusCreature() != CObjectId::INVALID_OID)
        {
            nBehavior = COMBAT_CAMERA_BEHAVIOR_FOCUS;
        }
        else
        {
            switch (m_nDefaultBehavior)
            {
            case 0:
                nBehavior = COMBAT_CAMERA_BEHAVIOR_DEFAULTCLOSE;
                break;
            case 2:
                nBehavior = COMBAT_CAMERA_BEHAVIOR_DEFAULTFAR;
                break;
            }
        }
    }
    if (m_pMoveCamera->m_nBehavior != nBehavior)
    {
        m_pMoveCamera->m_nBehavior = nBehavior;
        SetBehaviorParameters(bInstant);
    }
}

// PC 0x00412B60
CCombatMoveCamera::CCombatMoveCamera(CAurObject* pCamera)
{
    m_pCamera = pCamera;
    m_nBehavior = 0;
    m_fHeight = 0.0f;
    m_bPositiveAngle = 0;
    m_nResetEdgesFrames = 0;
}

CCombatMoveCamera::~CCombatMoveCamera()
{
}

// PC 0x00417620
Vector* CCombatMoveCamera::GetCameraRectangle(CObjectId oidTarget1, CObjectId oidTarget2)
{
    m_oidTarget1 = oidTarget1;
    m_oidTarget2 = oidTarget2;
    m_pTarget1 = m_pCombatCamera->m_pTarget1;
    m_pTarget2 = m_pCombatCamera->m_pTarget2;
    CPlayerCreature* pPlayer = NULL;
    if (m_pTarget1->AsCPlayerCreature())
    {
        pPlayer = m_pTarget1->AsCPlayerCreature();
    }
    else if (m_pTarget2->AsCPlayerCreature())
    {
        pPlayer = m_pTarget2->AsCPlayerCreature();
    }
    if (m_bFollowPlayer && m_nBehavior != COMBAT_CAMERA_BEHAVIOR_NOTARGET)
    {
        if (pPlayer != NULL)
        {
            return OneTargetRectFollowPlayer(pPlayer->m_oidSelf);
        }
        return m_vRectangle;
    }
    if (m_pTarget1 != NULL && m_pTarget2 != NULL)
    {
        if ((m_pTarget1->AsCCreature() && m_pTarget1->AsCCreature()->GetIsStunnedOrKnockedDown()) || (m_pTarget2->AsCCreature() && m_pTarget2->AsCCreature()->GetIsStunnedOrKnockedDown()))
        {
            return OneTargetRectFollowPlayer(pPlayer->m_oidSelf);
        }
        if (m_nBehavior == COMBAT_CAMERA_BEHAVIOR_NOTARGET)
        {
            m_pCombatCamera->SetCombatCameraBehavior(COMBAT_CAMERA_BEHAVIOR_DEFAULT, FALSE);
        }
        return TwoTargetRect();
    }
    if (m_nBehavior != COMBAT_CAMERA_BEHAVIOR_NOTARGET)
    {
        m_pCombatCamera->SetCombatCameraBehavior(COMBAT_CAMERA_BEHAVIOR_NOTARGET, FALSE);
    }
    if (m_pTarget1 != NULL)
    {
        oidTarget1 = m_oidTarget1;
    }
    else
    {
        oidTarget1 = m_oidTarget2;
    }
    return OneTargetRect(oidTarget1);
}

//
// PC 0x00416450
Vector* CCombatMoveCamera::TwoTargetRect()
{
    float fHeight = m_fHeight;
    if (m_pTarget1 == NULL || m_pTarget2 == NULL || (!m_pTarget1->AsCPlayerCreature() && !m_pTarget2->AsCPlayerCreature()))
    {
        return m_vRectangle;
    }

    m_pCombatCamera->m_bEdgesMoved = 0;
    CGameObject* pPlayer;
    CGameObject* pOpponent;
    if (m_pTarget1->AsCPlayerCreature())
    {
        m_vLastOpponentPosition = GetCameraHookPosition(m_pTarget2, TRUE);
        pPlayer = m_pTarget1;
        pOpponent = m_pTarget2;
    }
    else
    {
        m_vLastOpponentPosition = GetCameraHookPosition(m_pTarget1, TRUE);
        pPlayer = m_pTarget2;
        pOpponent = m_pTarget1;
    }
    if (m_pCombatCamera->m_bFirstUpdate && pPlayer != NULL && pPlayer->AsCCreature() && pOpponent != NULL)
    {
        SetDefaultEdgesPosition(pPlayer, pOpponent);
    }

    // The edge behind the player follows the player
    float fEdgeDistance = COMBAT_CAMERA_EDGE_DISTANCE;
    Vector vPlayer;
    if (m_pCombatCamera->m_nOrbitAngle)
    {
        Vector vPosition = GetCameraHookPosition(pPlayer, TRUE);
        vPosition += pPlayer->GetOrientation() * 0.4f;
        vPlayer = vPosition;
        if (!m_pCombatCamera->IsPlayerDoingCombatMove(pPlayer->AsCPlayerCreature()))
        {
            fEdgeDistance = COMBAT_CAMERA_ORBIT_EDGE_DISTANCE;
        }
    }
    else
    {
        Vector vPosition = GetCameraHookPosition(pPlayer, TRUE);
        Vector vDirection = vPosition - m_vEdges[1];
        vDirection.Normalize();
        vPlayer = vPosition + vDirection * 0.5f;
    }
    Vector vMove = vPlayer - m_vEdges[0];
    float fDistance = fastmag(vMove);
    if (fDistance > fEdgeDistance + 0.0001f)
    {
        vMove.Normalize();
        if (m_pCombatCamera->m_nOrbitAngle)
        {
            if (m_pCombatCamera->m_fDefaultAngle == -1.0f)
            {
                Vector vOrientation = pPlayer->GetOrientation();
                vOrientation.m_fZ = 0.0f;
                Vector vSide = cross(zaxis, vOrientation);
                m_vEdges[0] = vPlayer - vSide * 0.2f;
            }
            else if (m_pCombatCamera->m_fDefaultAngle == 1.0f)
            {
                Vector vOrientation = pPlayer->GetOrientation();
                vOrientation.m_fZ = 0.0f;
                Vector vSide = cross(zaxis, vOrientation) * -1.0f;
                m_vEdges[0] = vPlayer - vSide * 0.2f;
            }
            else
            {
                m_vEdges[0] = m_vEdges[0] + vMove * (fDistance - fEdgeDistance);
            }
        }
        else if (!m_pCombatCamera->m_nOrbitAngle)
        {
            m_vEdges[0] = m_vEdges[0] + vMove * (fDistance - fEdgeDistance);
        }
        m_pCombatCamera->m_bEdgesMoved = 1;
    }

    // The other edge follows the opponent
    vMove = GetCameraHookPosition(pOpponent, TRUE) - m_vEdges[1];
    fDistance = fastmag(vMove);
    if (fDistance > COMBAT_CAMERA_EDGE_DISTANCE + 0.0001f)
    {
        vMove.Normalize();
        m_vEdges[1] = m_vEdges[1] + vMove * (fDistance - COMBAT_CAMERA_EDGE_DISTANCE);
        m_pCombatCamera->m_bEdgesMoved = 1;
    }
    RepositionEdge();

    // The height of the smaller of the two
    float fHeightStep = 0.3f;
    if (m_pTarget1->AsCCreature() && m_pTarget2->AsCCreature())
    {
        if (m_pTarget1->GetAnimBase() && m_pTarget1->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY) && m_pTarget2->GetAnimBase() && m_pTarget2->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
        {
            if (m_pCombatCamera->m_nOrbitAngle)
            {
                fHeightStep = 0.1f;
                Vector vHalo(0.0f, 0.0f, 0.0f);
                pPlayer->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetPartPosition(HALO_HOOK, &vHalo, NULL);
                fHeight = vHalo.m_fZ - pPlayer->GetPosition().m_fZ;
            }
            else
            {
                CCreatureAppearance* pAppearance1 = m_pTarget1->AsCCreature()->m_pAppearance;
                CCreatureAppearance* pAppearance2 = m_pTarget2->AsCCreature()->m_pAppearance;
                float fHeight1 = pAppearance1->GetHeight();
                float fHeight2 = pAppearance2->GetHeight();
                Vector vHalo;
                vHalo.m_fX = vHalo.m_fY = vHalo.m_fZ = 0.0f;
                if (fHeight2 < fHeight1)
                {
                    m_pTarget1->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetPartPosition(HALO_HOOK, &vHalo, NULL);
                    fHeight = vHalo.m_fZ - m_pTarget1->GetPosition().m_fZ;
                }
                else
                {
                    m_pTarget2->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetPartPosition(HALO_HOOK, &vHalo, NULL);
                    fHeight = vHalo.m_fZ - m_pTarget2->GetPosition().m_fZ;
                }
            }
        }
    }
    else
    {
        if (m_pCombatCamera->m_nOrbitAngle)
        {
            fHeightStep = 0.1f;
        }
        Vector vHalo(0.0f, 0.0f, 0.0f);
        pPlayer->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetPartPosition(HALO_HOOK, &vHalo, NULL);
        fHeight = vHalo.m_fZ - pPlayer->GetPosition().m_fZ;
    }

    if (m_pCombatCamera->m_fPlayerDistance <= 2.0f || (m_fHeight - fHeight > 0.5f && GetInStairs()))
    {
        if ((m_pCombatCamera->m_nOrbitInput || m_pCombatCamera->m_nOrbitAngle) && !m_pCombatCamera->m_bKeepFocus)
        {
            float fMinHeight = pPlayer->GetPersonalSpace() + 0.8f;
            if (GetInStairs() && (pPlayer->AsCCreature()->GetStatus(STATUS_EVASION) || pPlayer->AsCCreature()->IsMoving()))
            {
                fMinHeight += 0.5f;
            }
            if (fHeight < fMinHeight || pPlayer->AsCCreature()->GetStatus(STATUS_EVASION) || pPlayer->AsCCreature()->GetStatus(STATUS_DAMAGE_REACTION) || pPlayer->AsCCreature()->GetStatus(STATUS_DAMAGE_REACTION_LARGE))
            {
                fHeight = min(m_fHeight, fMinHeight);
            }
        }
    }
    fHeight = min(fHeight, 2.5f);

    // The height changes in steps
    float fChange = fHeight - m_fHeight;
    fHeight = m_fHeight;
    if (fChange > fHeightStep)
    {
        if (fChange < 0.0f)
        {
            fChange = 0.0f;
        }
        fHeight = fHeight + min(fChange, 0.15f);
    }
    else if (fChange < -fHeightStep)
    {
        float fStep = max(fChange, -0.15f);
        if (m_pCombatCamera->m_nOrbitAngle && (m_pCombatCamera->m_fPlayerDistance < 1.0f || pPlayer->AsCCreature()->GetStatus(STATUS_EVASION, 1)))
        {
            fStep = fChange;
            float fGround = g_pAppBase->GetCampaign()->GetActiveArea()->ComputeHeight(m_vRectangle[1], TRUE, FALSE);
            fChange = (fChange + fHeight) + m_vRectangle[1].m_fZ;
            if (fChange < fGround + 0.3f)
            {
                fStep = fChange - (fGround + 0.3f);
            }
        }
        fHeight = fHeight + fStep;
    }
    m_fHeight = (fHeight - m_fHeight) * 0.25f + m_fHeight;
    m_vRectangle[1].m_fZ += m_fHeight;
    m_vRectangle[2].m_fZ += m_fHeight;
    return m_vRectangle;
}

// PC 0x00412BF0
BOOL CCombatMoveCamera::GetInStairs()
{
    BOOL bInStairs = FALSE;
    if (m_pTarget1 != NULL && m_pTarget2 != NULL && m_pCombatCamera->m_fAngle < 45.0f)
    {
        float fHeight1 = m_pTarget1->GetPosition().m_fZ;
        float fHeight2 = m_pTarget2->GetPosition().m_fZ;
        float fDifference = m_pTarget1->AsCPlayerCreature() ? fHeight1 - fHeight2 : fHeight2 - fHeight1;
        if (fDifference > 0.1f || fDifference < -0.4f)
        {
            bInStairs = TRUE;
        }
    }
    return bInStairs;
}

// PC 0x00416E00
Vector* CCombatMoveCamera::OneTargetRectFollowPlayer(CObjectId oidTarget)
{
    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pTarget && pTarget->GetAnimBase() && pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
    {
        Vector vLast = m_vLastOpponentPosition;
        Vector vDirection = vLast - GetCameraHookPosition(pTarget, TRUE);
        vDirection.Normalize();
        m_vEdges[0] = GetCameraHookPosition(pTarget, TRUE);
        m_vEdges[1] = vDirection * 2.0f + GetCameraHookPosition(pTarget, TRUE);
        m_pCombatCamera->m_bEdgesMoved = 1;
        if (pTarget->GetAnimBase() && pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
        {
            Vector vHalo(0.0f, 0.0f, 0.0f);
            pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetPartPosition(HALO_HOOK, &vHalo, NULL);
            float fHeight = vHalo.m_fZ - pTarget->GetPosition().m_fZ;
            if (fHeight > m_fHeight)
            {
                m_fHeight = fHeight;
            }
            else if (fHeight < m_fHeight - 0.5f)
            {
                m_fHeight = m_fHeight - 0.05f;
            }
        }
        RepositionEdge();
        m_vRectangle[1].m_fZ += m_fHeight;
        m_vRectangle[2].m_fZ += m_fHeight;
    }
    return m_vRectangle;
}

// PC 0x00417010
Vector* CCombatMoveCamera::OneTargetRect(CObjectId oidTarget)
{
    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pTarget && pTarget->GetAnimBase() && pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
    {
        Vector vDirection = pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetOrientation().ydir();
        vDirection.Normalize();
        vDirection = vDirection * 5.0f + GetCameraHookPosition(pTarget, TRUE);
        float fSpeed = fastmag(m_vEdges[0] - GetCameraHookPosition(pTarget, TRUE));
        if (!(fSpeed < 0.1f))
        {
            fSpeed = 0.1f;
        }
        m_vEdges[0] = GetCameraHookPosition(pTarget, TRUE);
        m_vEdges[1] = (vDirection - m_vEdges[1]) * fSpeed + m_vEdges[1];
        m_pCombatCamera->m_bEdgesMoved = 1;
        if (pTarget->AsCCreature()->m_pAppearance)
        {
            float fHeight = pTarget->AsCCreature()->m_pAppearance->GetHeight();
            if (fHeight > m_fHeight)
            {
                m_fHeight = fHeight;
            }
            else if (fHeight < m_fHeight - 0.5f)
            {
                m_fHeight = m_fHeight - 0.05f;
            }
        }
        RepositionEdge();
        m_vRectangle[1].m_fZ += m_fHeight;
        m_vRectangle[2].m_fZ += m_fHeight;
    }
    return m_vRectangle;
}

// PC 0x00414440
void CCombatMoveCamera::RepositionEdge()
{
    Vector vOld[COMBAT_CAMERA_RECTANGLE_POINTS] = { m_vRectangle[0], m_vRectangle[0], m_vRectangle[3], m_vRectangle[3] };
    float fCameraAngle = m_pCombatCamera->GetAngle();
    float fAngle;
    if (fCameraAngle > 0.0f)
    {
        m_vRectangle[0] = m_vEdges[0];
        m_vRectangle[1] = m_vEdges[0];
        m_vRectangle[2] = m_vEdges[1];
        m_vRectangle[3] = m_vEdges[1];
        m_bPositiveAngle = 1;
        fAngle = fCameraAngle;
    }
    else
    {
        m_vRectangle[0] = m_vEdges[1];
        m_vRectangle[1] = m_vEdges[1];
        m_vRectangle[2] = m_vEdges[0];
        m_vRectangle[3] = m_vEdges[0];
        m_bPositiveAngle = 0;
        fAngle = fCameraAngle + 180.0f;
    }
    Vector vDirection = m_pCombatCamera->Rotate2D(m_vEdges[1] - m_vEdges[0], fAngle);
    Vector vCorner = m_vEdges[1];
    if (m_pCombatCamera->LineIntersect2D(m_vEdges[1], -vDirection, m_vEdges[0], m_pCombatCamera->Rotate2D(vDirection, -90.0f), vCorner) == TRUE)
    {
        float fHeight;
        if (fabs(m_pCombatCamera->m_fAngle) != 1.0f && m_pTarget1 && m_pTarget2 && m_pTarget1->AsCPlayerCreature())
        {
            if (m_pTarget1->GetPosition().m_fZ > m_pTarget2->GetPosition().m_fZ || m_pTarget1->AsCPlayerCreature()->GetStatus(STATUS_EVASION, 1))
            {
                fHeight = m_pTarget1->GetPosition().m_fZ;
            }
            else
            {
                fHeight = m_pTarget2->GetPosition().m_fZ;
            }
        }
        else if (fabs(m_pCombatCamera->m_fAngle) != 1.0f && m_pTarget1 && m_pTarget2 && m_pTarget2->AsCPlayerCreature())
        {
            if (m_pTarget2->GetPosition().m_fZ > m_pTarget1->GetPosition().m_fZ || m_pTarget2->AsCPlayerCreature()->GetStatus(STATUS_EVASION, 1))
            {
                fHeight = m_pTarget2->GetPosition().m_fZ;
            }
            else
            {
                fHeight = m_pTarget1->GetPosition().m_fZ;
            }
        }
        else
        {
            fHeight = g_pAppBase->GetCampaign()->GetActiveArea()->ComputeHeight(vCorner, TRUE, FALSE);
            if (fHeight != CAMERA_GROUND_HEIGHT_INVALID && fabs(fHeight - m_pTarget1->GetPosition().m_fZ) < 1.5f)
            {
                vCorner.m_fZ = fHeight;
            }
        }
        if (m_bPositiveAngle)
        {
            m_vRectangle[2] = vCorner;
            m_vRectangle[3] = vCorner;
        }
        else
        {
            m_vRectangle[0] = vCorner;
            m_vRectangle[1] = vCorner;
        }
    }
    if (!m_pCombatCamera->m_bFirstUpdate)
    {
        float fHeightSpeed = 0.05f;
        float fSpeed = 0.5f;
        GetRectangleUpdateSpeed(vOld, fSpeed, fHeightSpeed);
        int nNear1 = 0;
        int nNear2 = 1;
        int nFar1 = 3;
        int nFar2 = 2;
        if (!m_bPositiveAngle)
        {
            nNear1 = 3;
            nNear2 = 2;
            nFar1 = 0;
            nFar2 = 1;
        }
        m_vRectangle[nFar2] = fHeightSpeed * (m_vRectangle[nFar2] - vOld[nFar2]) + vOld[nFar2];
        m_vRectangle[nFar1] = fHeightSpeed * (m_vRectangle[nFar1] - vOld[nFar1]) + vOld[nFar1];
        m_vRectangle[nNear1] = fSpeed * (m_vRectangle[nNear1] - vOld[nNear1]) + vOld[nNear1];
        m_vRectangle[nNear2] = fSpeed * (m_vRectangle[nNear2] - vOld[nNear2]) + vOld[nNear2];
    }
    else
    {
        m_bResetEdges = FALSE;
        m_nResetEdgesFrames = 0;
    }
}

// PC 0x00414A10
void CCombatMoveCamera::SetDefaultEdgesPosition(CGameObject* pTarget1, CGameObject* pTarget2)
{
    if (pTarget1 != NULL && pTarget2 != NULL)
    {
        Vector vTarget1 = GetCameraHookPosition(pTarget1, TRUE);
        Vector vTarget2 = GetCameraHookPosition(pTarget2, TRUE);
        Vector vDirection = vTarget1 - vTarget2;
        vDirection.Normalize();
        m_vEdges[0] = vTarget1 + vDirection;
        m_vEdges[1] = vTarget2 + vDirection * -1.0f;
        if (!pTarget2->AsCCreature())
        {
            m_fHeight = pTarget1->AsCCreature()->GetAppearance()->GetHeight();
        }
        else
        {
            CCreatureAppearance* pAppearance1 = pTarget1->AsCCreature()->GetAppearance();
            CCreatureAppearance* pAppearance2 = pTarget2->AsCCreature()->GetAppearance();
            if (pAppearance1->GetHeight() > pAppearance2->GetHeight())
            {
                m_fHeight = pTarget1->AsCCreature()->GetAppearance()->GetHeight();
            }
            else
            {
                m_fHeight = pTarget2->AsCCreature()->GetAppearance()->GetHeight();
            }
        }
        m_pCombatCamera->m_bEdgesMoved = 1;
    }
}

// PC 0x00412C90
void CCombatMoveCamera::GetRectangleUpdateSpeed(Vector* pRectangle, float& fSpeed, float& fHeightSpeed)
{
    fHeightSpeed = 0.5f;
    fSpeed = 0.5f;
    if (m_pTarget1 != NULL && m_pTarget2 != NULL)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        float fLength = fastmag(m_vRectangle[0] - m_vRectangle[3]);
        if (m_pCombatCamera->m_bOrbiting || g_pAppBase->m_bCombatPaused)
        {
            fHeightSpeed = 1.0f;
            fSpeed = 1.0f;
        }
        else if (m_bFollowPlayer)
        {
            fHeightSpeed = 0.05f;
        }
        else if (m_bResetEdges)
        {
            float fDistance1 = fastmag(pRectangle[0] - m_vRectangle[0]);
            float fDistance2 = fastmag(pRectangle[3] - m_vRectangle[3]);
            if ((fDistance1 > 0.05f || fDistance2 > 0.05f) && m_nResetEdgesFrames > 0)
            {
                fHeightSpeed = 0.1f;
                m_nResetEdgesFrames--;
            }
            else
            {
                m_bResetEdges = FALSE;
                m_nResetEdgesFrames = 0;
            }
            if (!pPlayer->GetStatus(STATUS_EVASION))
            {
                fSpeed = fHeightSpeed;
            }
        }
        else
        {
            if (pPlayer->GetStatus(STATUS_EVASION, 0))
            {
                fHeightSpeed = 0.25f;
                fSpeed = 0.25f;
            }
            if (pPlayer->GetStatus(STATUS_EVASION, 1) || pPlayer->GetStatus(STATUS_DAMAGE_REACTION_LARGE))
            {
                fSpeed = 0.5f;
                fHeightSpeed = 0.5f;
            }
            else
            {
                float fPlayerDistance = fastmag(m_vRectangle[0] - pPlayer->m_cPositional.m_vPosition);
                if (m_pCombatCamera->IsPlayerDoingCombatMove(pPlayer) && !pPlayer->GetStatus(STATUS_ATTACK_OPENING))
                {
                    fHeightSpeed = 0.05f;
                    fSpeed = 0.05f;
                }
                else if (m_pCombatCamera->IsPlayerDoingCombatMove(pPlayer) && m_pCombatCamera->m_nOrbitAngle)
                {
                    fHeightSpeed = 0.05f;
                    fSpeed = 0.05f;
                }
                else
                {
                    fHeightSpeed = 0.25f;
                    fSpeed = 0.25f;
                }
            }
        }
        if (fLength < 1.0f)
        {
            fHeightSpeed = fSpeed;
        }
    }
}

// PC 0x00412F00
Vector CCombatMoveCamera::GetCameraHookPosition(CGameObject* pObject, BOOL bGroundHeight)
{
    Vector vPosition;
    if (pObject != NULL)
    {
        if (pObject->AsCCreature() && pObject->AsCCreature()->m_pAppearance && pObject->AsCCreature()->m_pAppearance->GetCameraFollowPart())
        {
            Gob* pModel = (Gob*)pObject->AsCCreature()->m_pAppearance->GetCameraFollowPart();
            pModel->GetPartPosition(CAMERA_HOOK, &vPosition, NULL);
            if (bGroundHeight)
            {
                vPosition.m_fZ = pObject->GetPosition().m_fZ;
            }
        }
        else
        {
            vPosition = pObject->GetPosition();
        }
    }
    return vPosition;
}

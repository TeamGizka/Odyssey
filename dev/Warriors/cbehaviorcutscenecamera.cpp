///////////////////////////////////////////////////////////////////////////////
//  cbehaviorcutscenecamera.cpp
//
//  The camera of the cutscenes and conversations: the moves the scripts ask
//  for, one flag each, and the shots of the dialog.
///////////////////////////////////////////////////////////////////////////////

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <windows.h>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/partcollision.h"
#include "../exosound/exosound.h"
#include "cbehaviorcutscenecamera.h"
#include "cappbase.h"
#include "carea.h"
#include "ccampaign.h"
#include "ccollisionmesh.h"
#include "ccamerawaypoint.h"
#include "cdfighter.h"
#include "CCreature.h"
#include "cgameobject_ai.h"
#include "cmovedata.h"
#include "cplayercreature.h"
#include "croom.h"
#include "cguimanager.h"
#include "cwaypoint.h"
#include "cguicontrol.h"
#include "Lti/RenderSystem.h"

extern int WindowActive;

// The size of a head where the model has no collision part for it
#define CUTSCENE_HEAD_RADIUS            0.15f
#define CREATURE_HEAD_HEIGHT            1.5f            // above the position of a creature
#define CUTSCENE_BODY_HEADS             3.0f
#define CUTSCENE_EYE_HEIGHT             0.8f
#define CUTSCENE_CAMERA_RADIUS          0.25f
#define CUTSCENE_MAX_SHOT_DISTANCE      3.05f
#define CUTSCENE_SHOT_DEBUG             0

#define CAMERA_HIT_NONE                 0
#define CAMERA_HIT_ROOM                 1
#define CAMERA_HIT_PLACEABLE            2
#define CAMERA_HIT_CREATURE             3

#define CDTREE_PART_HEAD                10

#define CUTSCENE_RANDOM_SEED            15221

#define DIALOG_SHOT_AXIS_LENGTH         1.4f
#define DIALOG_SHOT_HALF_ANGLE          (PI / 8.0f)             // half of 45 degrees

#define MICROSECONDS_PER_SECOND         1000000

// PC 0x0041BC80
CCutsceneCamera::CCutsceneCamera(CAurObject* pCamera, CObjectId oidOwner)
    : CBehaviourCamera(pCamera)
{
    m_pCamera = pCamera->AsCAurCamera();
    m_fViewAngle = m_pCamera->GetViewAngle();
    m_oidMoveTarget = CObjectId::INVALID_OID;
    m_oidTarget = CObjectId::INVALID_OID;
    m_oidTarget2 = CObjectId::INVALID_OID;
    m_nState = 0;
    m_nLastState = 0;
    m_nPauseState = 0;
    m_nPauseCount = 0;
    m_pOwner = g_pAppBase->GetCampaign()->GetGameObject(oidOwner);
    m_nCameraMode = 0;
    m_nRandomSeed = CUTSCENE_RANDOM_SEED;
    m_pCommandQueue = new CCutsceneCommandQueue(this);
    m_cBank.m_fTimeLeft = -1.0f;
    m_fPanTimeLeft = -1.0f;
    m_cTilt.m_fTimeLeft = -1.0f;
    m_nLastShotType = DIALOGSHOT_RANDOM;
    m_nLastShotLength = DIALOGSHOT_RANDOM;
    m_nLastEmphasis = DIALOGSHOT_RANDOM;
    m_bLastReactive = FALSE;
    m_oidSpeaker = CObjectId::INVALID_OID;
    m_oidListener = CObjectId::INVALID_OID;
    m_bPanRelative = TRUE;
    m_bTargetValid = FALSE;
    m_nRepeatedShots = 0;
    m_nShotSide = DIALOGSHOT_SIDE_AUTO;
    m_nDialogSide = DIALOGSHOT_SIDE_AUTO;
    m_oidSideSpeaker = CObjectId::INVALID_OID;
    m_fTargetOffset = 0.0f;
    m_nTrackStyle = CUTSCENE_TRACK_LOOK_AT;
    m_bFallbackShot = FALSE;
    m_vStartPosition = m_pCamera->GetPosition();
    m_qStartPose = m_pCamera->GetOrientation();
}

// PC 0x0041C000
CCutsceneCamera::~CCutsceneCamera()
{
    if (m_pCamera != NULL)
    {
        m_pCamera->SetViewAngle(m_fViewAngle);
    }
    if (m_pCommandQueue != NULL)
    {
        delete m_pCommandQueue;
        m_pCommandQueue = NULL;
    }
    if (m_pTransitionManager != NULL)
    {
        m_pTransitionManager->CleanCameraPointer(GetType());
    }
}

// PC 0x00419800
void CCutsceneCamera::Reset(CAurObject* pCamera, CObjectId oidOwner)
{
    m_pCamera = pCamera->AsCAurCamera();
    m_fViewAngle = m_pCamera->GetViewAngle();
    m_oidMoveTarget = CObjectId::INVALID_OID;
    m_oidTarget = CObjectId::INVALID_OID;
    m_oidTarget2 = CObjectId::INVALID_OID;
    m_nState = 0;
    m_nLastState = 0;
    m_nPauseState = 0;
    m_nPauseCount = 0;
    m_pOwner = g_pAppBase->GetCampaign()->GetGameObject(oidOwner);
    m_nCameraMode = 0;
    m_nRandomSeed = CUTSCENE_RANDOM_SEED;
    if (m_pCommandQueue != NULL)
    {
        delete m_pCommandQueue;
        m_pCommandQueue = new CCutsceneCommandQueue(this);
    }
    m_cBank.m_fTimeLeft = -1.0f;
    m_fPanTimeLeft = -1.0f;
    m_cTilt.m_fTimeLeft = -1.0f;
    m_nLastShotType = DIALOGSHOT_RANDOM;
    m_nLastShotLength = DIALOGSHOT_RANDOM;
    m_nLastEmphasis = DIALOGSHOT_RANDOM;
    m_bLastReactive = FALSE;
    m_oidSpeaker = CObjectId::INVALID_OID;
    m_oidListener = CObjectId::INVALID_OID;
    m_nRepeatedShots = 0;
    m_nShotSide = DIALOGSHOT_SIDE_AUTO;
    m_nDialogSide = DIALOGSHOT_SIDE_AUTO;
    m_oidSideSpeaker = CObjectId::INVALID_OID;
    m_fTargetOffset = 0.0f;
    m_nTrackStyle = CUTSCENE_TRACK_LOOK_AT;
    m_cTruck.m_bSmooth = FALSE;
    m_cDolly.m_bSmooth = FALSE;
    m_cBoom.m_bSmooth = FALSE;
    m_bPanSmooth = FALSE;
    m_cTilt.m_bSmooth = FALSE;
    m_cBank.m_bSmooth = FALSE;
    m_bTargetValid = FALSE;
}

// PC 0x00419990
void CCutsceneCamera::SetPauseConversationStateOn(unsigned long nState)
{
    if (m_pOwner != NULL)
    {
        if (m_nPauseState & nState)
        {
            SetPauseConversationStateOff(nState);
        }
        CGameObject* pOwner = m_pOwner;
        unsigned long oidOwner = pOwner->GetCGameObject_AI() ? pOwner->GetCGameObject_AI()->m_oidConversationOwner : 0xFFFFFFFF;
        if (oidOwner == m_pOwner->m_oidSelf.m_nId)
        {
            if (m_pOwner->GetCGameObject_AI()->m_bInConversation > 0)
            {
                CGameObject_AI* pAI = m_pOwner->GetCGameObject_AI();
            pAI->m_bInConversation = pAI->m_bInConversation + 1;
            }
            else
            {
                m_pOwner->GetCGameObject_AI()->m_bInConversation = TRUE;
            }
        }
        m_nPauseState |= nState;
        m_nPauseCount++;
    }
}

// PC 0x00418710
void CCutsceneCamera::SetPauseConversationStateOff(unsigned long nState)
{
    if (m_pOwner != NULL && (m_nPauseState & nState))
    {
        CGameObject_AI* pAI = m_pOwner->GetCGameObject_AI();
        pAI->m_bInConversation -= pAI->m_bInConversation < 1 ? pAI->m_bInConversation : 1;
        m_nPauseState &= ~nState;
        m_nPauseCount--;
    }
}

// PC 0x00418760
void CCutsceneCamera::SetDesiredTargetOrientation(Vector vTarget, int nTrackStyle)
{
    float fYaw;
    float fPitch;
    Vector vCamera = m_pCamera->GetPosition();
    Vector vDirection = vTarget - vCamera;
    m_vTargetPosition = vTarget;
    if (nTrackStyle == CUTSCENE_TRACK_KEEP_YAW)
    {
        fYaw = Yaw(m_pCamera->GetOrientation());
    }
    else
    {
        fYaw = Yaw(normalize(vDirection));
    }
    if (nTrackStyle == CUTSCENE_TRACK_KEEP_PITCH)
    {
        fPitch = Pitch(m_pCamera->GetOrientation());
    }
    else
    {
        fPitch = Pitch(vDirection) + 90.0f;
    }
    if (nTrackStyle == CUTSCENE_TRACK_LOOK_AT)
    {
        m_qDesiredOrientation = CAurCamera::GetLookAtOrientation(vDirection, zaxis);
    }
    else
    {
        m_qDesiredOrientation = YawPitchRoll(fYaw, fPitch, 0.0f);
    }
}

// PC 0x00418880
void CCutsceneCamera::ClearTarget(BOOL bInstant)
{
    m_nState &= ~CUTSCENE_CAMERA_TARGET_OBJECT;
    ClearState(CUTSCENE_CAMERA_TARGET_POSITION);
    m_fTargetElapsed = 0.0f;
    m_fTargetTime = 0.0f;
    m_oidMoveTarget = CObjectId::INVALID_OID;
    m_oidTarget = CObjectId::INVALID_OID;
    m_oidTarget2 = CObjectId::INVALID_OID;
    m_bTargetValid = bInstant;
    m_fTargetOffset = 0.0f;
    m_nTrackStyle = CUTSCENE_TRACK_LOOK_AT;
}

// PC 0x004188E0
void CCutsceneCamera::StopOrbit()
{
    m_fOrbitSpeed = 0.0f;
    ClearState(CUTSCENE_CAMERA_ORBIT);
}

// PC 0x00419A40
void CCutsceneCamera::TargetPosition(Vector vPosition, float fTime, BOOL bPauseConversation)
{
    SetDesiredTargetOrientation(vPosition, CUTSCENE_TRACK_LOOK_AT);
    if (fTime <= 0.0f)
    {
        m_pCamera->SetOrientation(m_qDesiredOrientation);
    }
    else
    {
        m_fTargetTime = fTime;
        m_fTargetElapsed = 0.0f;
        m_qStartOrientation = m_pCamera->GetOrientation();
    }
    if (bPauseConversation)
    {
        SetPauseConversationStateOn(CUTSCENE_CAMERA_TARGET_POSITION);
    }
    m_vCurrentTarget = vPosition;
    m_bTargetValid = TRUE;
    SetState(CUTSCENE_CAMERA_TARGET_POSITION);
}

// PC 0x00419BC0
bool CCutsceneCamera::TargetObject(CObjectId oidTarget, float fTime, float fOffset, int nTrackStyle, BOOL bPauseConversation)
{
    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    m_oidTarget = oidTarget;
    m_oidTarget2 = CObjectId::INVALID_OID;
    m_fTargetOffset = fOffset;
    m_nTrackStyle = nTrackStyle;
    if (pTarget != NULL && pTarget->GetCGameObject_Positional())
    {
        SetDesiredTargetOrientation(GetIdealTargetPosition(pTarget, NULL, m_fTargetOffset), nTrackStyle);
        if (fTime <= 0.0f)
        {
            m_pCamera->SetOrientation(m_qDesiredOrientation);
        }
        else
        {
            m_fTargetTime = fTime;
            m_fTargetElapsed = 0.0f;
            m_qStartOrientation = m_pCamera->GetOrientation();
        }
        if (bPauseConversation)
        {
            SetPauseConversationStateOn(CUTSCENE_CAMERA_TARGET_OBJECT);
        }
        SetState(CUTSCENE_CAMERA_TARGET_OBJECT);
        m_vCurrentTarget = GetIdealTargetPosition(pTarget, NULL, m_fTargetOffset);
        m_bTargetValid = TRUE;
        return true;
    }
    return false;
}

// PC 0x00419D40
bool CCutsceneCamera::TargetMidpoint(CObjectId oidTarget, CObjectId oidTarget2, float fTime, BOOL bPauseConversation)
{
    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    CGameObject* pTarget2 = g_pAppBase->GetCampaign()->GetGameObject(oidTarget2);
    m_oidTarget = oidTarget;
    m_oidTarget2 = oidTarget2;
    m_fTargetOffset = 0.0f;
    m_nTrackStyle = CUTSCENE_TRACK_LOOK_AT;
    if (pTarget != NULL && pTarget->GetCGameObject_Positional() && pTarget2 != NULL && pTarget2->GetCGameObject_Positional())
    {
        SetDesiredTargetOrientation(GetIdealTargetPosition(pTarget, pTarget2, 0.0f), CUTSCENE_TRACK_LOOK_AT);
        if (fTime <= 0.0f)
        {
            m_pCamera->SetOrientation(m_qDesiredOrientation);
        }
        else
        {
            m_fTargetTime = fTime;
            m_fTargetElapsed = 0.0f;
            m_qStartOrientation = m_pCamera->GetOrientation();
        }
        if (bPauseConversation)
        {
            SetPauseConversationStateOn(CUTSCENE_CAMERA_TARGET_OBJECT);
        }
        SetState(CUTSCENE_CAMERA_TARGET_OBJECT);
        m_vCurrentTarget = GetIdealTargetPosition(pTarget, pTarget2, 0.0f);
        m_bTargetValid = TRUE;
        return true;
    }
    return false;
}

// PC 0x00418900
Vector CCutsceneCamera::GetIdealTargetPosition(CGameObject* pTarget, CGameObject* pTarget2, float fOffset)
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    if (pTarget != NULL)
    {
        if (pTarget->GetCGameObject_Positional() && pTarget2 != NULL && pTarget2->GetCGameObject_Positional())
        {
            Vector vTarget = pTarget->GetCGameObject_Positional()->m_vPosition;
            Vector vTarget2 = pTarget2->GetCGameObject_Positional()->m_vPosition;
            if (pTarget->AsCCreature())
            {
                vTarget.m_fZ += CREATURE_HEAD_HEIGHT;
            }
            if (pTarget2->AsCCreature())
            {
                vTarget2.m_fZ += CREATURE_HEAD_HEIGHT;
            }
            vPosition = normalize(vTarget2 - vTarget) * magnitude(vTarget2 - vTarget) * 0.5f + vTarget;
        }
        else if (pTarget->GetCGameObject_Positional())
        {
            if (pTarget->AsCCreature())
            {
                vPosition.m_fZ += CREATURE_HEAD_HEIGHT;
            }
            const Vector& vTarget = pTarget->GetCGameObject_Positional()->m_vPosition;
            vPosition.m_fX = vTarget.m_fX;
            vPosition.m_fY = vTarget.m_fY;
            vPosition.m_fZ += vTarget.m_fZ;
        }
    }
    vPosition.m_fZ += fOffset;
    return vPosition;
}

// PC 0x00419EE0
void CCutsceneCamera::MoveToPosition(Vector vPosition, float fOffset, float fTime, BOOL bPauseConversation, BOOL bSmooth)
{
    if (fTime <= 0.0f)
    {
        m_pCamera->SetPosition(vPosition);
    }
    else
    {
        float fDistance = magnitude(m_pCamera->GetPosition() - vPosition);
        m_cMove.m_bSmooth = bSmooth;
        m_cMove.m_vDestination = vPosition;
        m_cMove.m_vStart = m_pCamera->GetPosition();
        m_cMove.m_fTimeLeft = fTime;
        m_cMove.m_fTime = fTime;
        if (!m_cMove.m_bSmooth)
        {
            m_cMove.m_fAcceleration = 0.0f;
            m_cMove.m_fSpeed = (fDistance - fOffset) / fTime;
        }
        else
        {
            m_cMove.m_fSpeed = 0.0f;
            m_cMove.m_fAcceleration = (magnitude(m_cMove.m_vDestination - m_pCamera->GetPosition()) - fOffset) / (fTime * fTime * 0.25f);
        }
        if (bPauseConversation)
        {
            SetPauseConversationStateOn(CUTSCENE_CAMERA_MOVE);
        }
        SetState(CUTSCENE_CAMERA_MOVE);
    }
}

// PC 0x0041A070
bool CCutsceneCamera::MoveToObject(CObjectId oidTarget, float fOffset, float fTime, BOOL bPauseConversation, BOOL bSmooth)
{
    m_oidMoveTarget = oidTarget;
    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(m_oidMoveTarget);
    if (pTarget != NULL && pTarget->GetPositional())
    {
        m_vTargetPosition = GetIdealTargetPosition(pTarget, NULL, 0.0f);
        if (fTime <= 0.0f)
        {
            m_pCamera->SetPosition(m_vTargetPosition);
        }
        else
        {
            float fDistance = magnitude(m_pCamera->GetPosition() - m_vTargetPosition);
            m_cMove.m_bSmooth = bSmooth;
            m_cMove.m_fTimeLeft = fTime;
            m_cMove.m_fTime = fTime;
            m_cMove.m_vDestination = m_vTargetPosition;
            m_cMove.m_vStart = m_pCamera->GetPosition();
            if (!m_cMove.m_bSmooth)
            {
                m_cMove.m_fAcceleration = 0.0f;
                m_cMove.m_fSpeed = (fDistance - fOffset) / fTime;
            }
            else
            {
                m_cMove.m_fSpeed = 0.0f;
                m_cMove.m_fAcceleration = (magnitude(m_cMove.m_vDestination - m_pCamera->GetPosition()) - fOffset) / (fTime * fTime * 0.25f);
            }
            if (bPauseConversation)
            {
                SetPauseConversationStateOn(CUTSCENE_CAMERA_MOVE_TO_OBJECT);
            }
            SetState(CUTSCENE_CAMERA_MOVE_TO_OBJECT);
        }
        return true;
    }
    return false;
}

void CCutsceneCamera::SetOrientation(Vector vOrientation, float fTime, BOOL bPauseConversation)
{
    float fPitch = Pitch(vOrientation) + 90.0f;
    float fYaw = Yaw(vOrientation);
    SetOrientation(YawPitchRoll(fYaw, fPitch, 0.0f), fTime, bPauseConversation);
    if (bPauseConversation)
    {
        SetPauseConversationStateOn(CUTSCENE_CAMERA_ORIENTATION);
    }
    SetState(CUTSCENE_CAMERA_ORIENTATION);
}

// PC 0x0041A260
void CCutsceneCamera::SetOrientation(Quaternion qOrientation, float fTime, BOOL bPauseConversation)
{
    if (bPauseConversation)
    {
        SetPauseConversationStateOn(CUTSCENE_CAMERA_ORIENTATION);
    }
    if (fTime <= 0.0f)
    {
        m_pCamera->SetOrientation(qOrientation);
    }
    else
    {
        m_fTargetTime = fTime;
        m_fTargetElapsed = 0.0f;
        m_qStartOrientation = m_pCamera->GetOrientation();
        m_qDesiredOrientation = qOrientation;
        SetState(CUTSCENE_CAMERA_ORIENTATION);
    }
}

// PC 0x00418B00
void CCutsceneCamera::OrbitPosition(Vector vPosition, float fSpeed)
{
    Vector vDirection = m_pCamera->GetPosition() - vPosition;
    m_vOrbitDirection = cross(normalize(vDirection), Vector(0.0f, 0.0f, 1.0f));
    m_vOrbitDirection = normalize(m_vOrbitDirection) * fSpeed;
    m_vOrbitCenter = vPosition;
    m_fOrbitSpeed = fSpeed;
    SetState(CUTSCENE_CAMERA_ORBIT);
}

void CCutsceneCamera::SmoothPath(CObjectId oidWaypoint1, CObjectId oidWaypoint2, CObjectId oidWaypoint3, CObjectId oidWaypoint4, CObjectId oidWaypoint5, CObjectId oidWaypoint6, CObjectId oidWaypoint7, CObjectId oidWaypoint8, float fTime, BOOL bPauseConversation)
{
    m_cSmoothPath.Clear();
    m_cSmoothPath.AddPath(oidWaypoint1, oidWaypoint2, oidWaypoint3, oidWaypoint4, oidWaypoint5, oidWaypoint6, oidWaypoint7, oidWaypoint8, fTime);
    if (bPauseConversation)
    {
        SetPauseConversationStateOn(CUTSCENE_CAMERA_SMOOTH_PATH);
    }
    SetState(CUTSCENE_CAMERA_SMOOTH_PATH);
}

void CCutsceneSmoothPath::AddPath(CObjectId oidWaypoint1, CObjectId oidWaypoint2, CObjectId oidWaypoint3, CObjectId oidWaypoint4, CObjectId oidWaypoint5, CObjectId oidWaypoint6, CObjectId oidWaypoint7, CObjectId oidWaypoint8, float fTime)
{
    m_oidWaypoints[0] = oidWaypoint1;
    m_oidWaypoints[1] = oidWaypoint2;
    m_oidWaypoints[2] = oidWaypoint3;
    m_oidWaypoints[3] = oidWaypoint4;
    m_oidWaypoints[4] = oidWaypoint5;
    m_oidWaypoints[5] = oidWaypoint6;
    m_oidWaypoints[6] = oidWaypoint7;
    m_oidWaypoints[7] = oidWaypoint8;
    for (int i = 0; i < MAX_SMOOTH_PATH_WAYPOINTS; i++)
    {
        if (m_oidWaypoints[i] != CObjectId::INVALID_OID)
        {
            m_nNumWaypoints++;
        }
    }
    m_fElapsed = 0.0f;
    m_fTime = fTime;
}

// PC 0x00418C00
bool CCutsceneCamera::OrbitObject(CObjectId oidTarget, float fSpeed)
{
    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    m_oidTarget = oidTarget;
    m_oidTarget2 = CObjectId::INVALID_OID;
    m_fTargetOffset = 0.0f;
    m_nTrackStyle = CUTSCENE_TRACK_LOOK_AT;
    if (pTarget != NULL && &pTarget->GetCGameObject_Positional()->m_vPosition != NULL)
    {
        Vector vDirection = m_pCamera->GetPosition() - pTarget->GetCGameObject_Positional()->m_vPosition;
        m_vOrbitDirection = cross(normalize(vDirection), Vector(0.0f, 0.0f, 1.0f));
        m_vOrbitDirection = normalize(m_vOrbitDirection) * fSpeed;
        m_vOrbitCenter = pTarget->GetCGameObject_Positional()->m_vPosition;
        m_fOrbitSpeed = fSpeed;
        SetState(CUTSCENE_CAMERA_ORBIT);
    }
    return false;
}

// PC 0x0041A330
void CCutsceneCamera::Truck(float fDistance, float fTime, BOOL bPauseConversation, BOOL bSmooth)
{
    Vector vPosition;
    vPosition = m_pCamera->GetPosition();
    vPosition = normalize(m_pCamera->GetOrientation().xdir()) * fDistance + vPosition;
    if (fTime <= 0.0f)
    {
        m_pCamera->SetPosition(vPosition);
    }
    else
    {
        fDistance = magnitude(m_pCamera->GetPosition() - vPosition);
        m_cTruck.m_bSmooth = bSmooth;
        m_cTruck.m_vDestination = vPosition;
        m_cTruck.m_vStart = m_pCamera->GetPosition();
        m_cTruck.m_fTimeLeft = fTime;
        m_cTruck.m_fTime = fTime;
        if (!m_cTruck.m_bSmooth)
        {
            m_cTruck.m_fAcceleration = 0.0f;
            m_cTruck.m_fSpeed = fDistance / fTime;
        }
        else
        {
            m_cTruck.m_fSpeed = 0.0f;
            m_cTruck.m_fAcceleration = magnitude(m_cTruck.m_vDestination - m_pCamera->GetPosition()) / (fTime * fTime * 0.25f);
        }
        if (bPauseConversation)
        {
            SetPauseConversationStateOn(CUTSCENE_CAMERA_TRUCK);
        }
        SetState(CUTSCENE_CAMERA_TRUCK);
    }
}

// PC 0x0041A580
void CCutsceneCamera::Dolly(float fDistance, float fTime, BOOL bPauseConversation, BOOL bSmooth)
{
    Vector vPosition;
    vPosition = m_pCamera->GetPosition();
    vPosition = normalize(m_pCamera->GetOrientation().zdir()) * -fDistance + vPosition;
    if (fTime <= 0.0f)
    {
        m_pCamera->SetPosition(vPosition);
    }
    else
    {
        fDistance = magnitude(m_pCamera->GetPosition() - vPosition);
        m_cDolly.m_bSmooth = bSmooth;
        m_cDolly.m_vDestination = vPosition;
        m_cDolly.m_vStart = m_pCamera->GetPosition();
        m_cDolly.m_fTimeLeft = fTime;
        m_cDolly.m_fTime = fTime;
        if (!m_cDolly.m_bSmooth)
        {
            m_cDolly.m_fAcceleration = 0.0f;
            m_cDolly.m_fSpeed = fDistance / fTime;
        }
        else
        {
            m_cDolly.m_fSpeed = 0.0f;
            m_cDolly.m_fAcceleration = magnitude(m_cDolly.m_vDestination - m_pCamera->GetPosition()) / (fTime * fTime * 0.25f);
        }
        if (bPauseConversation)
        {
            SetPauseConversationStateOn(CUTSCENE_CAMERA_DOLLY);
        }
        SetState(CUTSCENE_CAMERA_DOLLY);
    }
}

// PC 0x0041A7D0
void CCutsceneCamera::Boom(float fDistance, float fTime, BOOL bPauseConversation, BOOL bSmooth)
{
    Vector vPosition;
    vPosition = m_pCamera->GetPosition();
    vPosition = Vector(0.0f, 0.0f, 1.0f) * fDistance + vPosition;
    if (fTime <= 0.0f)
    {
        m_pCamera->SetPosition(vPosition);
    }
    else
    {
        fDistance = magnitude(m_pCamera->GetPosition() - vPosition);
        m_cBoom.m_bSmooth = bSmooth;
        m_cBoom.m_vDestination = vPosition;
        m_cBoom.m_vStart = m_pCamera->GetPosition();
        m_cBoom.m_fTimeLeft = fTime;
        m_cBoom.m_fTime = fTime;
        if (!m_cBoom.m_bSmooth)
        {
            m_cBoom.m_fAcceleration = 0.0f;
            m_cBoom.m_fSpeed = fDistance / fTime;
        }
        else
        {
            m_cBoom.m_fSpeed = 0.0f;
            m_cBoom.m_fAcceleration = magnitude(m_cBoom.m_vDestination - m_pCamera->GetPosition()) / (fTime * fTime * 0.25f);
        }
        if (bPauseConversation)
        {
            SetPauseConversationStateOn(CUTSCENE_CAMERA_BOOM);
        }
        SetState(CUTSCENE_CAMERA_BOOM);
    }
}

// PC 0x0041A9C0
void CCutsceneCamera::Pan(float fDegrees, float fTime, BOOL bPauseConversation, BOOL bRelative, BOOL bSmooth)
{
    float fYaw = Yaw(m_pCamera->GetOrientation());
    float fPitch = Pitch(m_pCamera->GetOrientation());
    float fRoll = Roll(m_pCamera->GetOrientation());
    if (fTime <= 0.0f)
    {
        if (bRelative)
        {
            Quaternion qOrientation = m_pCamera->GetOrientation();
            Quaternion qPan(m_pCamera->GetUpDir(), fDegrees * DEG_TO_RAD);
            m_pCamera->SetOrientation(qPan * qOrientation);
        }
        else
        {
            Quaternion qOrientation = m_pCamera->GetOrientation();
            Quaternion qPan(zaxis, fDegrees * DEG_TO_RAD);
            m_pCamera->SetOrientation(qPan * qOrientation);
        }
    }
    else
    {
        m_bPanRelative = bRelative;
        m_fPanTimeLeft = fTime;
        m_fPanSpeed = -(fDegrees / fTime);
        m_bPanSmooth = bSmooth;
        m_fPanTime = fTime;
        m_fPanAcceleration = -(fDegrees / (fTime * fTime * 0.25f));
        m_fPanTurned = 0.0f;
        if (bPauseConversation)
        {
            SetPauseConversationStateOn(CUTSCENE_CAMERA_PAN);
        }
        SetState(CUTSCENE_CAMERA_PAN);
    }
}

// PC 0x0041AD10
void CCutsceneCamera::Tilt(float fDegrees, float fTime, BOOL bPauseConversation, BOOL bSmooth)
{
    float fYaw = Yaw(m_pCamera->GetOrientation());
    float fPitch = Pitch(m_pCamera->GetOrientation());
    float fRoll = Roll(m_pCamera->GetOrientation());
    Quaternion qCamera = m_pCamera->GetOrientation();
    if (fTime <= 0.0f)
    {
        m_pCamera->SetOrientation(LocalYawPitchRoll(qCamera, 0.0f, fDegrees, 0.0f) * qCamera);
    }
    else
    {
        m_cTilt.m_fTimeLeft = fTime;
        m_cTilt.m_fSpeed = fDegrees / fTime;
        m_cTilt.m_bSmooth = bSmooth;
        m_cTilt.m_fTime = fTime;
        m_cTilt.m_fAcceleration = fDegrees / (fTime * fTime * 0.25f);
        m_cTilt.m_fTurned = 0.0f;
        if (bPauseConversation)
        {
            SetPauseConversationStateOn(CUTSCENE_CAMERA_TILT);
        }
        SetState(CUTSCENE_CAMERA_TILT);
    }
}

// PC 0x0041AF10
void CCutsceneCamera::Bank(float fDegrees, float fTime, BOOL bPauseConversation, BOOL bSmooth)
{
    Quaternion qCamera;
    qCamera = m_pCamera->GetOrientation();
    if (fTime <= 0.0f)
    {
        m_pCamera->SetOrientation(LocalYawPitchRoll(qCamera, 0.0f, 0.0f, fDegrees) * qCamera);
    }
    else
    {
        m_cBank.m_fTimeLeft = fTime;
        m_cBank.m_fSpeed = fDegrees / fTime;
        m_cBank.m_bSmooth = bSmooth;
        m_cBank.m_fTime = fTime;
        m_cBank.m_fAcceleration = fDegrees / (fTime * fTime * 0.25f);
        m_cBank.m_fTurned = 0.0f;
        if (bPauseConversation)
        {
            SetPauseConversationStateOn(CUTSCENE_CAMERA_BANK);
        }
        SetState(CUTSCENE_CAMERA_BANK);
    }
}

// PC 0x0041B0D0
void CCutsceneCamera::Zoom(float fAmount, float fTime, BOOL bPauseConversation, BOOL bSmooth)
{
    if (fTime <= 0.0f)
    {
        m_pCamera->SetViewAngle(m_pCamera->GetViewAngle() - fAmount);
        m_cZoom.m_fTimeLeft = 0.0f;
    }
    else
    {
        m_cZoom.m_fTimeLeft = fTime;
        m_cZoom.m_fSpeed = -(fAmount / fTime);
        m_cZoom.m_bSmooth = bSmooth;
        m_cZoom.m_fTime = fTime;
        m_cZoom.m_fAcceleration = -(fAmount / (fTime * fTime * 0.25f));
        m_cZoom.m_fTurned = 0.0f;
        if (bPauseConversation)
        {
            SetPauseConversationStateOn(CUTSCENE_CAMERA_ZOOM);
        }
        SetState(CUTSCENE_CAMERA_ZOOM);
    }
}

// PC 0x0041B190
void CCutsceneCamera::SetZoom(float fValue, float fTime, BOOL bPauseConversation, BOOL bSmooth)
{
    if (fValue <= -1.0f)
    {
        fValue = m_fViewAngle;
    }
    if (fTime <= 0.0f)
    {
        m_pCamera->SetViewAngle(fValue);
        m_cZoom.m_fTimeLeft = 0.0f;
    }
    else
    {
        m_cZoom.m_fTimeLeft = fTime;
        m_cZoom.m_fSpeed = -((m_pCamera->GetViewAngle() - fValue) / fTime);
        m_cZoom.m_bSmooth = bSmooth;
        m_cZoom.m_fTime = fTime;
        m_cZoom.m_fAcceleration = -((m_pCamera->GetViewAngle() - fValue) / (fTime * fTime * 0.25f));
        m_cZoom.m_fTurned = 0.0f;
        if (bPauseConversation)
        {
            SetPauseConversationStateOn(CUTSCENE_CAMERA_SET_ZOOM);
        }
        SetState(CUTSCENE_CAMERA_SET_ZOOM);
    }
}

// PC 0x00418D60
void CCutsceneCamera::Stop()
{
    m_nLastState = 0;
    m_nState = 0;
    m_fTargetElapsed = 0.0f;
    m_fTargetTime = 0.0f;
    m_oidMoveTarget = CObjectId::INVALID_OID;
    m_oidTarget = CObjectId::INVALID_OID;
    m_oidTarget2 = CObjectId::INVALID_OID;
    m_bTargetValid = FALSE;
    m_fTargetOffset = 0.0f;
    m_nTrackStyle = CUTSCENE_TRACK_LOOK_AT;
    m_bPanRelative = TRUE;
}

// PC 0x0041C0A0
void CCutsceneCamera::LoadCameraWaypoint(CObjectId oidCameraWaypoint, float fTime, BOOL bQueued, BOOL bSmooth)
{
    if (m_fShakePitch != 0.0f || m_fShakeYaw != 0.0f)
    {
        Pan(m_fShakeYaw, 0.0f, FALSE, TRUE, FALSE);
        Tilt(-m_fShakePitch, 0.0f, FALSE, FALSE);
    }
    if (bQueued)
    {
        m_pCommandQueue->AddWaypointCommand(oidCameraWaypoint, fTime);
        return;
    }
    CGameObject* pWaypoint = g_pAppBase->GetCampaign()->GetGameObject(oidCameraWaypoint);
    if (pWaypoint->AsCCameraWaypoint())
    {
        ClearTarget(FALSE);
        Stop();
        Vector vDirection(0.0f, 0.0f, 0.0f);
        pWaypoint->AsCCameraWaypoint();
        vDirection = pWaypoint->AsCCameraWaypoint()->m_cPositional.m_vOrientation;
        g_pExoSound->m_fMicDistance = pWaypoint->AsCCameraWaypoint()->m_fMicDistance;
        CCameraWaypoint* pCameraWaypoint = pWaypoint->AsCCameraWaypoint();
        MoveToPosition(pCameraWaypoint->m_cPositional.GetPosition(), 0.0f, fTime, FALSE, bSmooth);
        vDirection = normalize(vDirection);
        float fPitch = Pitch(vDirection) + 90.0f;
        SetOrientation(YawPitchRoll(Yaw(vDirection), fPitch, 0.0f), fTime, FALSE);
        float fFieldOfView = pWaypoint->AsCCameraWaypoint()->m_fFieldOfView;
        if (fFieldOfView != m_pCamera->GetViewAngle())
        {
            CCameraWaypoint* pZoomWaypoint = pWaypoint->AsCCameraWaypoint();
            SetZoom(pZoomWaypoint->m_fFieldOfView, fTime, FALSE, bSmooth);
        }
    }
    if (m_fShakePitch != 0.0f || m_fShakeYaw != 0.0f)
    {
        Pan(-m_fShakeYaw, 0.0f, FALSE, TRUE, FALSE);
        Tilt(m_fShakePitch, 0.0f, FALSE, FALSE);
    }
    m_nShotSide = DIALOGSHOT_SIDE_AUTO;
    m_nDialogSide = DIALOGSHOT_SIDE_AUTO;
    m_oidSideSpeaker = CObjectId::INVALID_OID;
}

// PC 0x00418DC0
float CCutsceneCamera::GetHeadRadius(CGameObject* pObject)
{
    if (pObject->IsActive() && (pObject->AsCCreature() || pObject->AsCPlayerCreature()))
    {
        PartCollision* pHead = pObject->AsCCreature()->m_pCdFighter->m_ppParts[CDTREE_PART_HEAD];
        if (pHead != NULL)
        {
            return pHead->GetRadius();
        }
    }
    return CUTSCENE_HEAD_RADIUS;
}

// PC 0x00418E20
float CCutsceneCamera::GetBodyRadius(CGameObject* pObject)
{
    if (pObject->IsActive() && (pObject->AsCCreature() || pObject->AsCPlayerCreature()))
    {
        PartCollision* pHead = pObject->AsCCreature()->m_pCdFighter->m_ppParts[CDTREE_PART_HEAD];
        if (pHead != NULL)
        {
            return pHead->GetRadius() * CUTSCENE_BODY_HEADS;
        }
    }
    return CUTSCENE_HEAD_RADIUS * CUTSCENE_BODY_HEADS;
}

// PC 0x00418E80
Vector CCutsceneCamera::GetHeadPosition(CGameObject* pObject, BOOL bAnimated)
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    Quaternion qOrientation;
    CExoString sBone;
    if (!bAnimated)
    {
        sBone = "headbone";
    }
    else
    {
        sBone = "camerahook";
    }
    if (pObject->IsActive() && pObject->AsCCreature() && pObject->AsCCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetPartPosition(sBone.CStr(), &vPosition, &qOrientation))
    {
        pObject->AsCCreature()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetPartPosition(sBone.CStr(), &vPosition, &qOrientation);
        vPosition.m_fZ += 0.025f;
    }
    else if (pObject->GetCGameObject_Positional())
    {
        vPosition = pObject->GetCGameObject_Positional()->m_vPosition;
        vPosition.m_fZ += CREATURE_HEAD_HEIGHT;
    }
    return vPosition;
}

// PC 0x00419030
Vector CCutsceneCamera::GetBodyPosition(CGameObject* pObject, BOOL bAnimated)
{
    Vector vPosition;
    if (pObject->IsActive() && pObject->AsCCreature())
    {
        vPosition = GetHeadPosition(pObject, bAnimated);
        vPosition.m_fZ -= GetHeadRadius(pObject);
    }
    else if (&pObject->GetCGameObject_Positional()->m_vPosition != NULL)
    {
        vPosition = pObject->GetCGameObject_Positional()->m_vPosition;
        vPosition.m_fZ += GetHeadRadius(pObject);
    }
    return vPosition;
}

// PC 0x00419100
float CCutsceneCamera::GetEmphasisAngle(unsigned char nEmphasis)
{
    switch (nEmphasis)
    {
    case DIALOGSHOT_EMPHASIS_FULL:
        return 0.0f;
    case DIALOGSHOT_EMPHASIS_TWOTHIRDS:
        return m_pCamera->GetViewAngle() * (1.0f / 6.0f);
    case DIALOGSHOT_EMPHASIS_ONEHALF:
        return m_pCamera->GetViewAngle() * 0.25f;
    }
    return 0.0f;
}

float CCutsceneCamera::GetOffCenterAngle(unsigned char nEmphasis)
{
    switch (nEmphasis)
    {
    case DIALOGSHOT_EMPHASIS_FULL:
        return 0.0f;
    case DIALOGSHOT_EMPHASIS_TWOTHIRDS:
        return m_pCamera->GetViewAngle() / 6.0f;
    case DIALOGSHOT_EMPHASIS_ONEHALF:
        return m_pCamera->GetViewAngle() / 4.0f;
    }
    return 0.0f;
}

float CCutsceneCamera::GetSeperationAngle(unsigned char nEmphasis)
{
    switch (nEmphasis)
    {
    case DIALOGSHOT_EMPHASIS_FULL:
        return 0.0f;
    case DIALOGSHOT_EMPHASIS_TWOTHIRDS:
        return m_pCamera->GetViewAngle() / 2.0f;
    case DIALOGSHOT_EMPHASIS_ONEHALF:
        return m_pCamera->GetViewAngle() / 2.0f;
    }
    return 0.0f;
}

// PC 0x00419140
float CCutsceneCamera::GetUnitPlaneLength(unsigned char nEmphasis)
{
    switch (nEmphasis)
    {
    case DIALOGSHOT_EMPHASIS_FULL:
        return 1.0f;
    case DIALOGSHOT_EMPHASIS_TWOTHIRDS:
    {
        float fAngle = m_pCamera->GetViewAngle() * (1.0f / 6.0f);
        return 1.0f / cos(fAngle * DEG_TO_RAD);
    }
    case DIALOGSHOT_EMPHASIS_ONEHALF:
    {
        float fAngle = m_pCamera->GetViewAngle() * 0.25f;
        return 1.0f / cos(fAngle * DEG_TO_RAD);
    }
    }
    return 1.0f;
}

float CCutsceneCamera::GetHeadBodyInterp(unsigned char nShotLength)
{
    switch (nShotLength)
    {
    case DIALOGSHOT_LENGTH_EXTREMECLOSEUP:
        return 0.0f;
    case DIALOGSHOT_LENGTH_CLOSEUP:
        return 0.0f;
    case DIALOGSHOT_LENGTH_CLOSE:
        return 0.25f;
    case DIALOGSHOT_LENGTH_MEDCLOSE:
        return 0.333f;
    case DIALOGSHOT_LENGTH_MEDIUM:
        return 0.5f;
    case DIALOGSHOT_LENGTH_MEDFULL:
        return 0.75f;
    case DIALOGSHOT_LENGTH_FULL:
        return 1.0f;
    case DIALOGSHOT_LENGTH_LONG:
        return 1.0f;
    }
    return 0.25f;
}

float CCutsceneCamera::GetScreenInterp(unsigned char nShotLength)
{
    switch (nShotLength)
    {
    case DIALOGSHOT_LENGTH_EXTREMECLOSEUP:
        return 1.5f;
    case DIALOGSHOT_LENGTH_CLOSEUP:
    case DIALOGSHOT_LENGTH_CLOSE:
    case DIALOGSHOT_LENGTH_MEDCLOSE:
    case DIALOGSHOT_LENGTH_MEDIUM:
    case DIALOGSHOT_LENGTH_MEDFULL:
    case DIALOGSHOT_LENGTH_FULL:
        return 1.0f;
    case DIALOGSHOT_LENGTH_LONG:
        return 0.5f;
    }
    return 1.0f;
}

void CCutsceneCamera::SetPseudoRandomParameters(unsigned char& nShotType, unsigned char& nShotLength, unsigned char& nEmphasis, float fDistance, float fHeight, CGameObject* pSpeaker, float fHeadHeight, BOOL bNewConversation, CGameObject* pListener)
{
}

// PC 0x004191A0
float CCutsceneCamera::GetShotFraction(unsigned char nShotLength)
{
    switch (nShotLength)
    {
    case DIALOGSHOT_LENGTH_EXTREMECLOSEUP:
    case DIALOGSHOT_LENGTH_CLOSEUP:
        return 0.0f;
    case DIALOGSHOT_LENGTH_MEDCLOSE:
        return 0.333f;
    case DIALOGSHOT_LENGTH_MEDIUM:
        return 0.5f;
    case DIALOGSHOT_LENGTH_MEDFULL:
        return 0.75f;
    case DIALOGSHOT_LENGTH_FULL:
    case DIALOGSHOT_LENGTH_LONG:
        return 1.0f;
    case DIALOGSHOT_LENGTH_CLOSE:
    default:
        return 0.25f;
    }
}

// PC 0x00419210
float CCutsceneCamera::GetShotScale(unsigned char nShotLength)
{
    switch (nShotLength)
    {
    case DIALOGSHOT_LENGTH_EXTREMECLOSEUP:
        return 1.5f;
    case DIALOGSHOT_LENGTH_CLOSEUP:
    case DIALOGSHOT_LENGTH_CLOSE:
    case DIALOGSHOT_LENGTH_MEDCLOSE:
    case DIALOGSHOT_LENGTH_MEDIUM:
    case DIALOGSHOT_LENGTH_MEDFULL:
    case DIALOGSHOT_LENGTH_FULL:
        return 1.0f;
    case DIALOGSHOT_LENGTH_LONG:
        return 0.5f;
    }
    return 1.0f;
}

// PC 0x0041B270
void CCutsceneCamera::SetPseudoRandomParametersAlternate(unsigned char& nShotType, unsigned char& nShotLength, unsigned char& nEmphasis, float fDistance, float fHeight, CGameObject* pSpeaker, float fHeadHeight, BOOL bNewConversation, CGameObject* pListener)
{
    CResRef cConversation;
    CExoString sConversation;
    unsigned int nSum = 0;
    int i = 0;
    BOOL bShotType = FALSE;
    BOOL bShotLength = FALSE;
    BOOL bEmphasis = FALSE;
    if (nShotType == DIALOGSHOT_RANDOM)
    {
        bShotType = TRUE;
    }
    if (nShotLength == DIALOGSHOT_RANDOM)
    {
        bShotLength = TRUE;
    }
    if (nEmphasis == DIALOGSHOT_RANDOM)
    {
        bEmphasis = TRUE;
    }
    int nShot = 2;
    if (bShotType)
    {
        if (bNewConversation)
        {
            if (m_pOwner)
            {
                cConversation = m_pOwner->GetCGameObject_AI()->GetConversationResref();
                cConversation.CopyToString(sConversation);
            }
            if (sConversation.GetLength() <= 0)
            {
                sConversation = "WTFOMGLOL!!!11ONE!";
            }
            for (; i < sConversation.GetLength(); i++)
            {
                int nCharacter = sConversation[i];
                nSum += nCharacter * (_Pow_int(10, i) + 1);
            }
            m_nRandomSeed = abs((int)(m_nRandomSeed + nSum));
            nShot = 2;
        }
        else
        {
            nShot = m_nRandomSeed % 4;
        }
    }
    m_nRandomSeed++;
    int nSeed = m_nRandomSeed;
    int nConstraint = g_pAppBase->GetCampaign()->m_nDialogShotConstraint;
    if ((nConstraint && (nConstraint & 2)) || (nConstraint & 5))
    {
        // [INFERRED] no debug name for the flag: the image writes shot 3 before it tests the constraint, then chooses again when it does not fit
        BOOL bFound = FALSE;
        if (!(nShot == 2 && (nConstraint & nShot)) && nSeed % 3 == 0)
        {
            nShot = 3;
            if (nConstraint & 1)
            {
                bFound = TRUE;
            }
        }
        if (!bFound)
        {
            if (nSeed % 3 == 0)
            {
                nShot = 2;
                if (!(nConstraint & nShot))
                {
                    nShot = 0;
                }
            }
            else
            {
                nShot = 0;
            }
        }
    }
    if (bShotType)
    {
        if (nShot == 3)
        {
            if (fDistance > CUTSCENE_MAX_SHOT_DISTANCE)
            {
                nShotType--;
            }
        }
        else if (nShot == 2 && (fDistance > CUTSCENE_MAX_SHOT_DISTANCE || fHeight > 0.5f || fHeadHeight > 0.5f))
        {
            nShot = 1;
        }
    }
    if (pListener && bShotType && pSpeaker->m_oidSelf == pListener->m_oidSelf)
    {
        nShotType = DIALOGSHOT_SHOT_STANDARD;
    }
    switch (nShot)
    {
    case 0:
    case 1:
        if (bShotType)
        {
            nShotType = DIALOGSHOT_SHOT_STANDARD;
        }
        if (bEmphasis)
        {
            nEmphasis = DIALOGSHOT_EMPHASIS_TWOTHIRDS;
        }
        break;
    case 2:
        if (bShotType)
        {
            nShotType = DIALOGSHOT_SHOT_OVERTHESHOULDER;
        }
        if (bEmphasis)
        {
            nEmphasis = DIALOGSHOT_EMPHASIS_ONEHALF;
        }
        break;
    case 3:
        if (bShotType)
        {
            nShotType = DIALOGSHOT_SHOT_TWOSHOT;
        }
        if (bEmphasis)
        {
            nEmphasis = DIALOGSHOT_EMPHASIS_FULL;
        }
        break;
    default:
        if (bShotType)
        {
            nShotType = DIALOGSHOT_SHOT_POINTOFVIEW;
        }
        if (bEmphasis)
        {
            nEmphasis = DIALOGSHOT_EMPHASIS_ONEHALF;
        }
        break;
    }
    int nLength = m_nRandomSeed % 4;
    if (nLength != 0 && nLength != 1)
    {
        if (nSum % 4 == 2)
        {
            if (bShotLength)
            {
                nShotLength = DIALOGSHOT_LENGTH_MEDCLOSE;
            }
        }
        else if (bShotLength)
        {
            nShotLength = DIALOGSHOT_LENGTH_MEDIUM;
        }
    }
    else if (bShotLength)
    {
        nShotLength = DIALOGSHOT_LENGTH_CLOSE;
    }
    if (g_pAppBase->GetCampaign()->m_nDialogShotConstraint && nShotLength < g_pAppBase->GetCampaign()->GetDialogShotConstraintMinLength())
    {
        nShotLength = g_pAppBase->GetCampaign()->GetDialogShotConstraintMinLength();
    }
}

// PC 0x0041C4F0
BOOL CCutsceneCamera::DialogShotCamera(unsigned char nShotType, unsigned char nShotLength, unsigned char nEmphasis, float fHeight, BOOL bReactive, CObjectId oidSpeaker, CObjectId oidListener, int bAnimated, int nSide)
{
    BOOL bReversed = FALSE;
    BOOL bNewConversation = FALSE;
    BOOL bSameObject = FALSE;
    BOOL bShotGiven = FALSE;
    if (nShotType != DIALOGSHOT_RANDOM)
    {
        bShotGiven = TRUE;
    }
    m_pOwner = g_pAppBase->GetCampaign()->GetGameObject(CObjectId(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetConversationOwner()));
    if (m_pOwner == NULL && oidSpeaker == CObjectId::INVALID_OID && oidListener == CObjectId::INVALID_OID)
    {
        return FALSE;
    }
    Stop();

    // The two who talk, and which of them the shot shows
    CObjectId oidFirst = oidSpeaker;
    CObjectId oidSecond = oidListener;
    if (oidSpeaker == CObjectId::INVALID_OID)
    {
        oidFirst = CObjectId(m_pOwner->GetCGameObject_AI()->GetConversationSpeaker());
    }
    if (oidListener == CObjectId::INVALID_OID)
    {
        oidSecond = CObjectId(m_pOwner->GetCGameObject_AI()->GetConversationListener());
    }
    CGameObject* pSpeaker = g_pAppBase->GetCampaign()->GetGameObject(oidFirst);
    CGameObject* pListener = g_pAppBase->GetCampaign()->GetGameObject(oidSecond);
    if (oidFirst == oidSecond)
    {
        bSameObject = TRUE;
    }
    if (pSpeaker == NULL || pListener == NULL)
    {
        return FALSE;
    }
    if (m_oidSpeaker == CObjectId::INVALID_OID && m_oidListener == CObjectId::INVALID_OID)
    {
        bNewConversation = TRUE;
    }
    SetPseudoRandomParametersAlternate(nShotType, nShotLength, nEmphasis, magnitude(pSpeaker->GetCGameObject_Positional()->GetPosition() - pListener->GetCGameObject_Positional()->GetPosition()),
        fabs(pSpeaker->GetCGameObject_Positional()->GetPosition().m_fZ - pListener->GetCGameObject_Positional()->GetPosition().m_fZ), pSpeaker,
        fabs(GetHeadPosition(pSpeaker, bAnimated).m_fZ - GetHeadPosition(pListener, bAnimated).m_fZ), bNewConversation, pListener);
    if (nShotType == 1)
    {
        bReactive = !bReactive;
    }
    if (!bReactive)
    {
        pSpeaker = g_pAppBase->GetCampaign()->GetGameObject(oidFirst);
        pListener = g_pAppBase->GetCampaign()->GetGameObject(oidSecond);
    }
    else
    {
        pSpeaker = g_pAppBase->GetCampaign()->GetGameObject(oidSecond);
        pListener = g_pAppBase->GetCampaign()->GetGameObject(oidFirst);
    }

    // The axis of the shots stays while the same two talk
    Vector vSide;
    Vector vUp(0.0f, 0.0f, 0.0f);
    Vector vAxis(vUp.m_fX, vUp.m_fY, 0.0f);
    CGameObject* pLastSpeaker = g_pAppBase->GetCampaign()->GetGameObject(m_oidSpeaker);
    CGameObject* pLastListener = g_pAppBase->GetCampaign()->GetGameObject(m_oidListener);
    CGameObject* pAxisSpeaker = g_pAppBase->GetCampaign()->GetGameObject(m_oidAxisSpeaker);
    CGameObject* pAxisListener = g_pAppBase->GetCampaign()->GetGameObject(m_oidAxisListener);
    if (!((pSpeaker == pLastSpeaker || pSpeaker == pLastListener) && (pListener == pLastSpeaker || pListener == pLastListener)) || bSameObject)
    {
        if (bSameObject)
        {
            if (pSpeaker->GetPositional())
            {
                const Vector& vPosition = pSpeaker->GetCGameObject_Positional()->GetPosition();
                vAxis = pSpeaker->GetCGameObject_Positional()->GetPosition() + normalize(pSpeaker->GetCGameObject_Positional()->GetOrientation()) * DIALOG_SHOT_AXIS_LENGTH - vPosition;
            }
        }
        else
        {
            vAxis = pListener->GetCGameObject_Positional()->GetPosition() - pSpeaker->GetCGameObject_Positional()->GetPosition();
        }
        m_vShotAxis = vAxis;
        m_oidAxisSpeaker = pSpeaker->m_oidSelf;
        m_oidAxisListener = pListener->m_oidSelf;
        m_nRepeatedShots = 0;
        if (m_nLastShotType != DIALOGSHOT_SHOT_POINTOFVIEW)
        {
            m_nShotSide = DIALOGSHOT_SIDE_AUTO;
            m_nDialogSide = DIALOGSHOT_SIDE_AUTO;
        }
    }
    else
    {
        if ((!((pSpeaker == pLastListener && pListener == pLastSpeaker) || bReactive || m_bLastReactive || m_nRepeatedShots >= 2) || (m_nLastShotType == 0 && nShotType == 0)) && !bShotGiven)
        {
            if ((pSpeaker == pLastSpeaker && pListener == pLastListener) || (pSpeaker == pLastListener && pListener == pLastSpeaker && m_nLastShotType == 0 && nShotType == 0))
            {
                m_pCamera->SetPosition(m_vStartPosition);
                m_pCamera->SetOrientation(m_qStartPose);
                m_nRepeatedShots++;
                return TRUE;
            }
        }
        else
        {
            if (pAxisListener == NULL && pAxisSpeaker == NULL)
            {
                vAxis = m_vShotAxis;
            }
            else
            {
                vAxis = pAxisListener->GetCGameObject_Positional()->GetPosition() - pAxisSpeaker->GetCGameObject_Positional()->GetPosition();
            }
            m_nRepeatedShots = 0;
        }
        if (pAxisSpeaker != pSpeaker)
        {
            bReversed = TRUE;
        }
    }

    // What the shot shows lies between the body and the head
    vUp = Vector(0.0f, 0.0f, 1.0f);
    vSide = cross(vAxis, vUp) / magnitude(cross(vAxis, vUp));
    float fFraction = GetShotFraction(nShotLength);
    Vector vTarget;
    vTarget = fFraction * GetBodyPosition(pSpeaker, bAnimated) + (1.0f - fFraction) * GetHeadPosition(pSpeaker, bAnimated);
    float fRadius = GetBodyRadius(pSpeaker) * fFraction + GetHeadRadius(pSpeaker) * (1.0f - fFraction);
    float fPlaneLength = GetUnitPlaneLength(nEmphasis);
    float fEmphasisAngle = GetEmphasisAngle(nEmphasis);
    float fScale = GetShotScale(nShotLength);
    float fTan = (float)tan(DIALOG_SHOT_HALF_ANGLE);
    float fDistance = (fPlaneLength * fRadius) / (fTan * fScale);
    Vector vRight = cross(normalize(vAxis) * DIALOG_SHOT_AXIS_LENGTH, Vector(0.0f, 0.0f, -fDistance));
    Vector vLeft = cross(normalize(-vAxis) * DIALOG_SHOT_AXIS_LENGTH, Vector(0.0f, 0.0f, -fDistance));

    // The side of the axis the camera is on
    if (m_nShotSide == DIALOGSHOT_SIDE_AUTO && nSide == DIALOGSHOT_SIDE_AUTO)
    {
        float fRightDistance = fastmag(vTarget + vSide - m_pCamera->GetPosition());
        float fLeftDistance = fastmag(-vSide + vTarget - m_pCamera->GetPosition());
        CExoString sSide;
        if (fRightDistance < fLeftDistance)
        {
            m_nShotSide = DIALOGSHOT_SIDE_LEFT;
        }
        else
        {
            m_nShotSide = DIALOGSHOT_SIDE_RIGHT;
        }
        m_oidSideSpeaker = pSpeaker->m_oidSelf;
    }
    else if (nSide != DIALOGSHOT_SIDE_AUTO)
    {
        m_nShotSide = nSide;
    }
    if (m_oidSideSpeaker == pSpeaker->m_oidSelf && m_nShotSide != DIALOGSHOT_SIDE_AUTO)
    {
        m_nDialogSide = m_nShotSide == DIALOGSHOT_SIDE_RIGHT ? DIALOGSHOT_SIDE_RIGHT : DIALOGSHOT_SIDE_LEFT;
    }
    else
    {
        m_nDialogSide = m_nShotSide == DIALOGSHOT_SIDE_RIGHT ? DIALOGSHOT_SIDE_LEFT : DIALOGSHOT_SIDE_RIGHT;
    }
    Vector vOffset;
    if (m_nShotSide == DIALOGSHOT_SIDE_LEFT)
    {
        vOffset = vLeft;
        vAxis = -vAxis;
        bReversed = bReversed != TRUE;
    }
    else
    {
        vOffset = vRight;
    }

    float fAngle;
    int nType = nShotType;
    switch (nType)
    {
    case DIALOGSHOT_SHOT_OVERTHESHOULDER:
        fAngle = 55.0f;
        break;
    case DIALOGSHOT_SHOT_POINTOFVIEW:
        fAngle = -90.0f;
        break;
    case DIALOGSHOT_SHOT_STANDARD:
        fAngle = -72.0f;
        break;
    case DIALOGSHOT_SHOT_TWOSHOT:
    case DIALOGSHOT_SHOT_PROFILE:
        fAngle = 0.0f;
        break;
    default:
        fAngle = -45.0f;
        break;
    }
    if (bReversed)
    {
        fAngle = -fAngle;
    }
    float fPan = -fEmphasisAngle;
    if (bReversed)
    {
        fPan = -fPan;
    }
    float fHalfAngle = (fAngle * DEG_TO_RAD) * 0.5f;
    float fY = (float)sin(fHalfAngle);
    float fX = (float)sin(fHalfAngle);
    float fZ = (float)sin(fHalfAngle);
    vOffset = Quaternion(cos(fHalfAngle), vUp.m_fX * fX, vUp.m_fY * fY, vUp.m_fZ * fZ) * vOffset;
    if (nShotType == DIALOGSHOT_SHOT_TWOSHOT)
    {
        if (nShotLength < DIALOGSHOT_LENGTH_MEDCLOSE)
        {
            vOffset = vSide * magnitude(vAxis) * 1.5f;
        }
        else
        {
            vOffset = vSide * magnitude(vAxis) * 2.0f;
        }
        if (m_nShotSide == DIALOGSHOT_SIDE_RIGHT)
        {
            vOffset = -vOffset;
        }
        if (bReversed)
        {
            vTarget = vTarget - vAxis * 0.5f;
        }
        else
        {
            vTarget = vTarget + vAxis * 0.5f;
        }
    }

    m_pCamera->SetPosition(vOffset + vTarget);
    Boom(fHeight, 0.0f, FALSE, FALSE);
    TargetPosition(vTarget, 0.0f, FALSE);
    ClearTarget(TRUE);
    Pan(-fPan, 0.0f, FALSE, FALSE, FALSE);

    // A shot something stands in is replaced once by a plain one
    BOOL bClear = ValidateShot(vOffset + vTarget, vTarget, pSpeaker, pListener, bAnimated, nType);
    if (!bClear)
    {
        g_pExoBase->GetExoDebug()->m_sLogDirectory.DummyFormat("DialogShot LOS not clear! Choosing fallback shot.");
    }
    if (!bClear && !m_bFallbackShot)
    {
        m_bFallbackShot = TRUE;
        DialogShotCamera(DIALOGSHOT_SHOT_STANDARD, DIALOGSHOT_LENGTH_CLOSE, DIALOGSHOT_EMPHASIS_TWOTHIRDS, 0.0f, FALSE, CObjectId::INVALID_OID, CObjectId::INVALID_OID, FALSE, 0);
        g_pExoBase->GetExoDebug()->m_sLogDirectory.DummyFormat("CBehaviorCutsceneCamera::DialogShot Fallback shot used.\n");
    }
    else
    {
        m_bFallbackShot = FALSE;
    }

    m_oidSpeaker = pSpeaker->m_oidSelf;
    m_oidListener = pListener->m_oidSelf;
    m_vSpeakerPosition = pSpeaker->GetCGameObject_Positional()->GetPosition();
    m_vListenerPosition = pListener->GetCGameObject_Positional()->GetPosition();
    m_nLastShotType = nShotType;
    m_nLastShotLength = nShotLength;
    m_nLastEmphasis = nEmphasis;
    m_bLastReactive = bReactive;
    m_vStartPosition = m_pCamera->GetPosition();
    m_qStartPose = m_pCamera->GetOrientation();
    PrintDialogShotDebug(pSpeaker, pListener, nShotType, nShotLength, nEmphasis, fHeight, bReactive, vTarget);
    return bClear;
}

// PC 0x0041C310
BOOL CCutsceneCamera::ValidateShot(const Vector& vPosition, const Vector& vTarget, CGameObject* pSpeaker, CGameObject* pListener, int nMode, int nCheck)
{
    CWalkHitInfo cHitInfo;
    Vector vCamera = vPosition;
    Vector vHit;
    Vector vEye;
    vEye = pSpeaker->GetCGameObject_Positional()->m_vPosition;
    vEye.m_fZ += CUTSCENE_EYE_HEIGHT;
    BOOL bHit = CameraHitCheck(vCamera, vEye, vHit, pSpeaker, pListener, pSpeaker->m_oidSelf);
    if (!bHit && (nCheck == 1 || nCheck == 0))
    {
        vEye = pListener->GetCGameObject_Positional()->m_vPosition;
        vEye.m_fZ += CUTSCENE_EYE_HEIGHT;
        bHit = CameraHitCheck(vCamera, vEye, vHit, pSpeaker, pListener, pListener->m_oidSelf);
    }
    return !bHit;
}

// PC 0x0041B620
int CCutsceneCamera::CameraHitCheck(Vector& vStart, Vector& vEnd, Vector& vHit, CGameObject* pSpeaker, CGameObject* pListener, CObjectId oidTarget)
{
    int nHit = CAMERA_HIT_NONE;
    BOOL bPlaceablesClear = TRUE;
    Vector vPlaceableHit(0.0f, 0.0f, 0.0f);
    float fPlaceableDistance = FLT_MAX;
    BOOL bCreaturesClear = TRUE;
    Vector vCreatureHit(0.0f, 0.0f, 0.0f);
    float fCreatureDistance = FLT_MAX;
    BOOL bRoomClear = TRUE;
    Vector vRoomHit(0.0f, 0.0f, 0.0f);
    float fRoomDistance = FLT_MAX;
    CWalkHitInfo cHitInfo;
    cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_LINE_OF_SIGHT;
    cHitInfo.m_bIgnoreHeight = FALSE;
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (pArea)
    {
        if (!pArea->NoPlaceablesOnLine(vStart, vEnd, CUTSCENE_CAMERA_RADIUS, &cHitInfo, FALSE, CObjectId::INVALID_OID))
        {
            bPlaceablesClear = FALSE;
            vPlaceableHit = cHitInfo.m_vHitPosition;
        }
        CObjectId oidBlocker = CObjectId::INVALID_OID;
        CGameObject* pHenchman = g_pAppBase->GetCampaign()->GetGameObject(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCurrentHenchmenObjectId());
        BOOL bHenchmanCollides = FALSE;
        if (pHenchman && pHenchman->GetBit(GAMEOBJECT_BIT_NO_COLLIDE))
        {
            pHenchman->ClearBit(GAMEOBJECT_BIT_NO_COLLIDE);
            bHenchmanCollides = TRUE;
        }
        if (!pArea->NoCreaturesOnLine(vStart, vEnd, NULL, CObjectId::INVALID_ID, TRUE, FALSE, &oidBlocker, FALSE, &cHitInfo))
        {
            bCreaturesClear = FALSE;
            vCreatureHit = cHitInfo.m_vHitPosition;
            if (cHitInfo.m_oidBlocker == pSpeaker->m_oidSelf.m_nId || cHitInfo.m_oidBlocker == pListener->m_oidSelf.m_nId)
            {
                bCreaturesClear = TRUE;
            }
        }
        if (pHenchman && !pHenchman->GetBit(GAMEOBJECT_BIT_NO_COLLIDE) && bHenchmanCollides)
        {
            pHenchman->SetBit(GAMEOBJECT_BIT_NO_COLLIDE);
        }
        CRoom* pRoom = pArea->GetRoom(vStart, NULL, NULL);
        CRoom** ppRooms;
        if ((pRoom && (ppRooms = pRoom->GetListOfIntersectingRooms(vStart, vEnd)) != NULL) || (ppRooms = pRoom->GetListOfIntersectingRooms(vEnd, vStart)) != NULL)
        {
            fRoomDistance = FLT_MAX;
            for (int i = 0; ppRooms[i]; i++)
            {
                if (!ppRooms[i]->NoNonWalkPolysOnRoom(vStart, vEnd, min(vStart.m_fZ, vEnd.m_fZ) - 1.0f, max(vStart.m_fZ, vEnd.m_fZ) + 1.0f, CUTSCENE_CAMERA_RADIUS, &cHitInfo))
                {
                    bRoomClear = FALSE;
                    float fDistance = fastmag(vStart - cHitInfo.m_vHitPosition);
                    if (fDistance < fRoomDistance)
                    {
                        fRoomDistance = fDistance;
                        vRoomHit = cHitInfo.m_vHitPosition;
                    }
                }
                else if (!ppRooms[i]->NoNonWalkPolysOnRoom(vEnd, vStart, min(vStart.m_fZ, vEnd.m_fZ) - 1.0f, max(vStart.m_fZ, vEnd.m_fZ) + 1.0f, CUTSCENE_CAMERA_RADIUS, &cHitInfo))
                {
                    bRoomClear = FALSE;
                    float fDistance = fastmag(vStart - cHitInfo.m_vHitPosition);
                    if (fDistance < fRoomDistance)
                    {
                        fRoomDistance = fDistance;
                        vRoomHit = cHitInfo.m_vHitPosition;
                    }
                }
            }
        }
        if (!bPlaceablesClear || !bCreaturesClear || !bRoomClear)
        {
            if (!bPlaceablesClear)
            {
                fPlaceableDistance = fastmag(vStart - vPlaceableHit);
            }
            if (!bCreaturesClear)
            {
                fCreatureDistance = fastmag(vStart - vCreatureHit);
            }
            if (!bRoomClear)
            {
                fRoomDistance = fastmag(vStart - vRoomHit);
            }
            if (fPlaceableDistance < fCreatureDistance && fPlaceableDistance < fRoomDistance)
            {
                vHit = vPlaceableHit;
                nHit = CAMERA_HIT_PLACEABLE;
            }
            else if (fCreatureDistance < fPlaceableDistance && fCreatureDistance < fRoomDistance)
            {
                vHit = vCreatureHit;
                nHit = CAMERA_HIT_CREATURE;
            }
            else
            {
                vHit = vRoomHit;
                nHit = CAMERA_HIT_ROOM;
            }
        }
    }
    return nHit;
}

BOOL CCutsceneCamera::HitCheckCreatures(Vector& vPosition, CWalkHitInfo* pHitInfo, CGameObject* pSpeaker, CGameObject* pListener)
{
    float fX = vPosition.m_fX;
    float fY = vPosition.m_fY;
    Vector vDirection(0.0f, 0.0f, 0.0f);
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    unsigned long nIterator;
    CObjectId oidArea = pCampaign->GetActiveArea()->m_oidSelf;
    CCreature* pCreature = (CCreature*)pCampaign->GetFirst(oidArea.m_nId, OBJECT_TYPE_CREATURE, nIterator);
    while (pCreature)
    {
        if (!pCreature->GetDead() && pCreature->IsActive() && pCreature->m_oidSelf != pSpeaker->m_oidSelf && pCreature->m_oidSelf != pListener->m_oidSelf)
        {
            float fPersonalSpace = pCreature->GetPersonalSpace();
            float fRadius = fPersonalSpace + CUTSCENE_CAMERA_RADIUS;
            vDirection.m_fX = fX - pCreature->m_cPositional.m_vPosition.m_fX;
            vDirection.m_fY = fY - pCreature->m_cPositional.m_vPosition.m_fY;
            vDirection.m_fZ = 0.0f;
            float fDistance = vDirection * vDirection;
            if (fDistance < fRadius * fRadius)
            {
                if (pHitInfo)
                {
                    Vector vCreature = pCreature->m_cPositional.m_vPosition;
                    vDirection /= sqrtf(fDistance);
                    pHitInfo->m_oidBlocker = pCreature->m_oidSelf.m_nId;
                    pHitInfo->SetHitInfo(CWalkHitInfo::FAILURE_BLOCKED, vCreature + fPersonalSpace * vDirection, vDirection, vCreature, vPosition, CWalkHitInfo::INTERSECTION_LINE, vDirection);
                }
                return FALSE;
            }
        }
        pCreature = (CCreature*)pCampaign->GetNext(oidArea.m_nId, OBJECT_TYPE_CREATURE, nIterator);
    }
    return TRUE;
}

// PC 0x00419260
void CCutsceneCamera::PrintDialogShotDebug(CGameObject* pSpeaker, CGameObject* pListener, unsigned char nShotType, unsigned char nShotLength, unsigned char nEmphasis, float fHeight, BOOL bReactive, Vector& vTarget)
{
    CExoString sShotType;
    CExoString sShotLength;
    CExoString sEmphasis;
    CExoString sSpeaker;
    CExoString sListener;
    CExoString sSide;
    if (CUTSCENE_SHOT_DEBUG)
    {
        sSide = bReactive ? "reactive" : "";
    }
}

// PC 0x00419330
Vector CCutsceneCamera::GetYawPitchRoll()
{
    return m_pCamera->GetLookDir();
}

// PC 0x0041D690
int CCutsceneCamera::Control(float fTimeStep)
{
    Vector vMove(0.0f, 0.0f, 0.0f);
    float fPosition;
    Quaternion qCamera(1.0f, 0.0f, 0.0f, 0.0f);
    if (g_pAppBase->m_pGuiManager->GetPanel(PANEL_INPUT_PANIC))
    {
        return 0;
    }
    if ((!g_pAppBase->IsPaused() || g_pAppBase->m_bCombatPaused) && g_pAppBase->GetCampaign()->m_nHexGridSize <= 0 && !g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION) &&
        !g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP) && !g_pAppBase->GetGuiManager()->GetPanel(PANEL_STYLE_SELECT_QUICK) && !g_pAppBase->GetGuiManager()->GetPanel(PANEL_RESERVED20) &&
        !g_pAppBase->m_pGuiManager->GetPanel(PANEL_MG_SPECIAL_SELECT))
    {
        CGuiManager::m_MouseInfo.HideMouseCursor();
        if (WindowActive && RenderSystem::pCurDev->m_cPresent.Windowed)
        {
            SetCursorPos(RenderSystem::r_settings.m_nWidth / 2, RenderSystem::r_settings.m_nHeight / 2);
        }
    }

    // The shake of the last frame is taken back
    if (m_fShakePitch != 0.0f || m_fShakeYaw != 0.0f)
    {
        Pan(m_fShakeYaw, 0.0f, FALSE, TRUE, FALSE);
        Tilt(-m_fShakePitch, 0.0f, FALSE, FALSE);
    }

    if ((m_nState & CUTSCENE_CAMERA_MOVE) || (m_nState & CUTSCENE_CAMERA_MOVE_TO_OBJECT))
    {
        m_cMove.m_fTimeLeft -= fTimeStep;
        if (m_cMove.m_fTimeLeft <= 0.0f)
        {
            if (m_nState & CUTSCENE_CAMERA_MOVE)
            {
                SetPauseConversationStateOff(CUTSCENE_CAMERA_MOVE);
                ClearState(CUTSCENE_CAMERA_MOVE);
            }
            else
            {
                SetPauseConversationStateOff(CUTSCENE_CAMERA_MOVE_TO_OBJECT);
                ClearState(CUTSCENE_CAMERA_MOVE_TO_OBJECT);
            }
            m_cMove.m_fTimeLeft = 0.0f;
        }
        else
        {
            if (m_cMove.m_bSmooth)
            {
                if (m_cMove.m_fTimeLeft < m_cMove.m_fTime * 0.5f)
                {
                    m_cMove.m_fSpeed -= fTimeStep * m_cMove.m_fAcceleration;
                }
                else
                {
                    m_cMove.m_fSpeed += fTimeStep * m_cMove.m_fAcceleration;
                }
            }
            const Vector& vPath = m_cMove.m_vDestination - m_cMove.m_vStart;
            vMove += normalize(vPath) * m_cMove.m_fSpeed;
        }
    }
    if (m_nState & CUTSCENE_CAMERA_TRUCK)
    {
        m_cTruck.m_fTimeLeft -= fTimeStep;
        if (m_cTruck.m_fTimeLeft <= 0.0f)
        {
            SetPauseConversationStateOff(CUTSCENE_CAMERA_TRUCK);
            ClearState(CUTSCENE_CAMERA_TRUCK);
            m_cTruck.m_fTimeLeft = 0.0f;
            m_cTruck.m_fSpeed = 0.0f;
            m_cTruck.m_bSmooth = FALSE;
        }
        else
        {
            if (m_cTruck.m_bSmooth)
            {
                if (m_cTruck.m_fTimeLeft < m_cTruck.m_fTime * 0.5f)
                {
                    m_cTruck.m_fSpeed -= fTimeStep * m_cTruck.m_fAcceleration;
                }
                else
                {
                    m_cTruck.m_fSpeed += fTimeStep * m_cTruck.m_fAcceleration;
                }
            }
            const Vector& vPath = m_cTruck.m_vDestination - m_cTruck.m_vStart;
            vMove += normalize(vPath) * m_cTruck.m_fSpeed;
        }
    }
    if (m_nState & CUTSCENE_CAMERA_DOLLY)
    {
        m_cDolly.m_fTimeLeft -= fTimeStep;
        if (m_cDolly.m_fTimeLeft <= 0.0f)
        {
            SetPauseConversationStateOff(CUTSCENE_CAMERA_DOLLY);
            ClearState(CUTSCENE_CAMERA_DOLLY);
            m_cDolly.m_fTimeLeft = 0.0f;
            m_cDolly.m_fSpeed = 0.0f;
            m_cDolly.m_bSmooth = FALSE;
        }
        else
        {
            if (m_cDolly.m_bSmooth)
            {
                if (m_cDolly.m_fTimeLeft < m_cDolly.m_fTime * 0.5f)
                {
                    m_cDolly.m_fSpeed -= fTimeStep * m_cDolly.m_fAcceleration;
                }
                else
                {
                    m_cDolly.m_fSpeed += fTimeStep * m_cDolly.m_fAcceleration;
                }
            }
            const Vector& vPath = m_cDolly.m_vDestination - m_cDolly.m_vStart;
            vMove += normalize(vPath) * m_cDolly.m_fSpeed;
        }
    }
    if (m_nState & CUTSCENE_CAMERA_BOOM)
    {
        m_cBoom.m_fTimeLeft -= fTimeStep;
        if (m_cBoom.m_fTimeLeft <= 0.0f)
        {
            SetPauseConversationStateOff(CUTSCENE_CAMERA_BOOM);
            ClearState(CUTSCENE_CAMERA_BOOM);
            m_cBoom.m_fTimeLeft = 0.0f;
            m_cBoom.m_fSpeed = 0.0f;
            m_cBoom.m_bSmooth = FALSE;
        }
        else
        {
            if (m_cBoom.m_bSmooth)
            {
                if (m_cBoom.m_fTimeLeft < m_cBoom.m_fTime * 0.5f)
                {
                    m_cBoom.m_fSpeed -= fTimeStep * m_cBoom.m_fAcceleration;
                }
                else
                {
                    m_cBoom.m_fSpeed += fTimeStep * m_cBoom.m_fAcceleration;
                }
            }
            const Vector& vPath = m_cBoom.m_vDestination - m_cBoom.m_vStart;
            vMove += normalize(vPath) * m_cBoom.m_fSpeed;
        }
    }
    if (m_nState & CUTSCENE_CAMERA_ORBIT)
    {
        vMove += m_vOrbitDirection;
        OrbitPosition(m_vOrbitCenter, m_fOrbitSpeed);
    }
    if (m_nState & CUTSCENE_CAMERA_SMOOTH_PATH)
    {
        if (!m_cSmoothPath.IsFinished())
        {
            m_pCamera->SetPosition(m_cSmoothPath.Update(fTimeStep));
        }
        else
        {
            m_cSmoothPath.Clear();
            ClearState(CUTSCENE_CAMERA_SMOOTH_PATH);
        }
    }
    vMove *= fTimeStep;
    if (!(m_nState & CUTSCENE_CAMERA_SMOOTH_PATH))
    {
        m_pCamera->SetPosition(vMove + m_pCamera->GetPosition());
    }

    // The rooms around the target, or around the object nearest to the camera, are drawn
    if (IsTargetValid())
    {
        SetVectorZ(m_vCurrentTarget, g_pAppBase->GetCampaign()->GetActiveArea()->ComputeHeight(m_vCurrentTarget, FALSE, FALSE));
        CAurScene* pScene = m_pCamera->AsCAurObject()->GetScene();
        pScene->SetSceneFocus(m_vCurrentTarget);
    }
    else
    {
        Vector vFocus;
        vFocus = m_pCamera->GetPosition();
        CAurObject* pObject = m_pCamera->AsCAurObject()->GetScene()->GetClosestVisibleObjectToObject(m_pCamera->AsCAurObject());
        vFocus = pObject->GetPosition();
        m_pCamera->AsCAurObject()->GetScene()->SetSceneFocus(vFocus);
    }

    if (m_nState & CUTSCENE_CAMERA_PAN)
    {
        m_fPanTimeLeft -= fTimeStep;
        if (m_fPanTimeLeft <= 0.0f)
        {
            SetPauseConversationStateOff(CUTSCENE_CAMERA_PAN);
            ClearState(CUTSCENE_CAMERA_PAN);
            m_fPanSpeed = 0.0f;
            m_fPanTimeLeft = 0.0f;
            m_bPanRelative = TRUE;
            m_bPanSmooth = FALSE;
        }
        else
        {
            if (m_bPanRelative)
            {
                qCamera = m_pCamera->GetOrientation();
            }
            else
            {
                qCamera = YawPitchRoll(0.0f, 90.0f, 0.0f);
            }
            if (!m_bPanSmooth)
            {
                m_fPanTurned = m_fPanSpeed;
            }
            else if (m_fPanTime * 0.5f > m_fPanTimeLeft)
            {
                m_fPanTurned -= fTimeStep * m_fPanAcceleration;
            }
            else
            {
                m_fPanTurned += fTimeStep * m_fPanAcceleration;
            }
            m_pCamera->SetOrientation(LocalYawPitchRoll(qCamera, fTimeStep * m_fPanTurned, 0.0f, 0.0f) * m_pCamera->GetOrientation());
        }
    }
    if (m_nState & CUTSCENE_CAMERA_TILT)
    {
        m_cTilt.m_fTimeLeft -= fTimeStep;
        if (m_cTilt.m_fTimeLeft <= 0.0f)
        {
            SetPauseConversationStateOff(CUTSCENE_CAMERA_TILT);
            ClearState(CUTSCENE_CAMERA_TILT);
            m_cTilt.m_fSpeed = 0.0f;
            m_cTilt.m_fTimeLeft = 0.0f;
            m_cTilt.m_bSmooth = FALSE;
        }
        else
        {
            qCamera = m_pCamera->GetOrientation();
            if (!m_cTilt.m_bSmooth)
            {
                m_cTilt.m_fTurned = m_cTilt.m_fSpeed;
            }
            else if (m_cTilt.m_fTime * 0.5f > m_cTilt.m_fTimeLeft)
            {
                m_cTilt.m_fTurned -= fTimeStep * m_cTilt.m_fAcceleration;
            }
            else
            {
                m_cTilt.m_fTurned += fTimeStep * m_cTilt.m_fAcceleration;
            }
            m_pCamera->SetOrientation(LocalYawPitchRoll(qCamera, 0.0f, fTimeStep * m_cTilt.m_fTurned, 0.0f) * qCamera);
        }
    }
    if (m_nState & CUTSCENE_CAMERA_BANK)
    {
        m_cBank.m_fTimeLeft -= fTimeStep;
        if (m_cBank.m_fTimeLeft <= 0.0f)
        {
            SetPauseConversationStateOff(CUTSCENE_CAMERA_BANK);
            ClearState(CUTSCENE_CAMERA_BANK);
            m_cBank.m_fSpeed = 0.0f;
            m_cBank.m_fTimeLeft = 0.0f;
            m_cBank.m_bSmooth = FALSE;
        }
        else
        {
            qCamera = m_pCamera->GetOrientation();
            if (!m_cBank.m_bSmooth)
            {
                m_cBank.m_fTurned = m_cBank.m_fSpeed;
            }
            if (m_cBank.m_fTimeLeft < m_cBank.m_fTime * 0.5f)
            {
                m_cBank.m_fTurned -= fTimeStep * m_cBank.m_fAcceleration;
            }
            else
            {
                m_cBank.m_fTurned += fTimeStep * m_cBank.m_fAcceleration;
            }
            m_pCamera->SetOrientation(LocalYawPitchRoll(qCamera, 0.0f, 0.0f, fTimeStep * m_cBank.m_fTurned) * qCamera);
        }
    }
    if (m_nState & CUTSCENE_CAMERA_ORIENTATION)
    {
        m_fTargetElapsed += fTimeStep;
        if (m_fTargetElapsed >= m_fTargetTime)
        {
            m_fTargetElapsed = m_fTargetTime;
        }
        fPosition = m_fTargetElapsed / m_fTargetTime;
        m_pCamera->SetOrientation(slerp(m_qStartOrientation, m_qDesiredOrientation, fPosition));
        if (fPosition >= 1.0f)
        {
            SetPauseConversationStateOff(CUTSCENE_CAMERA_ORIENTATION);
            ClearState(CUTSCENE_CAMERA_ORIENTATION);
        }
    }
    if ((m_nState & CUTSCENE_CAMERA_TARGET_POSITION) || (m_nState & CUTSCENE_CAMERA_TARGET_OBJECT))
    {
        m_fTargetElapsed += fTimeStep;
        if (m_fTargetElapsed >= m_fTargetTime)
        {
            m_fTargetElapsed = m_fTargetTime;
        }
        if (m_oidTarget != CObjectId::INVALID_OID)
        {
            CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget);
            CGameObject* pTarget2 = NULL;
            if (m_oidTarget2 != CObjectId::INVALID_OID)
            {
                pTarget2 = g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget2);
            }
            m_vTargetPosition = GetIdealTargetPosition(pTarget, pTarget2, m_fTargetOffset);
        }
        SetDesiredTargetOrientation(m_vTargetPosition, m_nTrackStyle);
        fPosition = m_fTargetElapsed / m_fTargetTime;
        if (fPosition < 1.0)
        {
            m_pCamera->SetOrientation(slerp(m_qStartOrientation, m_qDesiredOrientation, fPosition));
        }
        else
        {
            m_pCamera->SetOrientation(m_qDesiredOrientation);
        }
        if (fPosition >= 1.0)
        {
            if (m_nState & CUTSCENE_CAMERA_TARGET_POSITION)
            {
                SetPauseConversationStateOff(CUTSCENE_CAMERA_TARGET_POSITION);
            }
            else
            {
                SetPauseConversationStateOff(CUTSCENE_CAMERA_TARGET_OBJECT);
            }
        }
    }
    if ((m_nState & CUTSCENE_CAMERA_ZOOM) || (m_nState & CUTSCENE_CAMERA_SET_ZOOM))
    {
        m_cZoom.m_fTimeLeft -= fTimeStep;
        if (m_cZoom.m_fTimeLeft < 0.0f)
        {
            m_cZoom.m_fTimeLeft = 0.0f;
            m_cZoom.m_fSpeed = 0.0f;
            SetPauseConversationStateOff(CUTSCENE_CAMERA_ZOOM);
            SetPauseConversationStateOff(CUTSCENE_CAMERA_SET_ZOOM);
            ClearState(CUTSCENE_CAMERA_ZOOM);
            ClearState(CUTSCENE_CAMERA_SET_ZOOM);
        }
        else
        {
            if (!m_cZoom.m_bSmooth)
            {
                m_cZoom.m_fTurned = m_cZoom.m_fSpeed;
            }
            if (m_cZoom.m_fTimeLeft < m_cZoom.m_fTime * 0.5f)
            {
                m_cZoom.m_fTurned -= fTimeStep * m_cZoom.m_fAcceleration;
            }
            else
            {
                m_cZoom.m_fTurned += fTimeStep * m_cZoom.m_fAcceleration;
            }
            m_pCamera->SetViewAngle(m_pCamera->GetViewAngle() + fTimeStep * m_cZoom.m_fTurned);
        }
    }

    m_pCommandQueue->Update();
    UpdateShake(fTimeStep);
    if (m_fShakePitch != 0.0f || m_fShakeYaw != 0.0f)
    {
        Pan(-m_fShakeYaw, 0.0f, FALSE, TRUE, FALSE);
        Tilt(m_fShakePitch, 0.0f, FALSE, FALSE);
    }
    return 0;
}

// PC 0x00419350
CCutsceneCommandQueue::CCutsceneCommandQueue(CCutsceneCamera* pCamera)
{
    m_pCamera = pCamera;
    m_nStartTime = g_pExoBase->m_pExoTimers->GetHighResolutionTimer();
    m_nNextTime = m_nStartTime;
}

// PC 0x004193C0
CCutsceneCommandQueue::~CCutsceneCommandQueue()
{
    while (m_lCommands.GetHeadPos() != NULL)
    {
        delete (CCutsceneCommand*)m_lCommands.RemoveHead();
    }
}

void CCutsceneCommandQueue::ClearCommandQueue()
{
    while (m_lCommands.GetHeadPos() != NULL)
    {
        delete (CCutsceneCommand*)m_lCommands.RemoveHead();
    }
}

// PC 0x0041C440
void CCutsceneCommandQueue::Update()
{
    unsigned __int64 nTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
    if (nTime >= m_nNextTime && m_lCommands.Count() > 0)
    {
        CCutsceneCommand* pCommand = (CCutsceneCommand*)m_lCommands.RemoveHead();
        if (pCommand != NULL)
        {
            m_pCamera->LoadCameraWaypoint(pCommand->m_oidWaypoint, pCommand->m_fTime, FALSE, FALSE);
            m_nNextTime = nTime + (unsigned __int64)pCommand->m_fTime * MICROSECONDS_PER_SECOND;
            delete pCommand;
        }
    }
}

// PC 0x0041BB90
void CCutsceneCommandQueue::AddWaypointCommand(CObjectId oidWaypoint, float fTime)
{
    CCutsceneCommand* pCommand = new CCutsceneCommand;
    pCommand->m_nType = 0;
    pCommand->m_oidWaypoint = oidWaypoint;
    pCommand->m_fTime = fTime;
    m_lCommands.AddTail(pCommand);
}

char* cutscenecam(char* sArguments)
{
    if (strcmp(sArguments, "1") == 0)
    {
        g_pAppBase->GetCampaign()->StartCutscene(CObjectId::INVALID_OID, FALSE, FALSE, -1.0f, -1.0f, FALSE);
        return "Cutscene Started.";
    }
    g_pAppBase->GetCampaign()->EndCutscene(TRUE, FALSE, TRUE);
    return "Cutscene Done.";
}

char* cutscenecam_movetopoint(char* sArguments)
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    float fOffset = 0.0f;
    float fTime = 0.0f;
    if (sscanf(sArguments, "%f %f %f %f %f", &vPosition.m_fX, &vPosition.m_fY, &vPosition.m_fZ, &fOffset, &fTime) != 5)
    {
        return "Usage: cutscenecam_movetopoint posx posy posz offset time(sec) smooth";
    }

    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->MoveToPosition(vPosition, fOffset, fTime, FALSE, TRUE);
    return "ok";
}

char* cutscenecam_movetoobject(char* sArguments)
{
    char szTag[128];
    float fTime = 0.0f;
    float fOffset = 0.0f;
    if (sscanf(sArguments, "%s %f %f", szTag, &fOffset, &fTime) != 3)
    {
        return "Usage: cutscenecam_movetoobject tag offset time(sec)";
    }

    CObjectId oidTarget = g_pAppBase->GetCampaign()->FindObjectInTagLookup(szTag, 0, 0);
    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->MoveToObject(oidTarget, fOffset, fTime, FALSE, TRUE);
    return "ok";
}

char* cutscenecam_orbitpoint(char* sArguments)
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    float fSpeed = 0.0f;
    if (sscanf(sArguments, "%f %f %f %f", &vPosition.m_fX, &vPosition.m_fY, &vPosition.m_fZ, &fSpeed) != 4)
    {
        return "Usage: cutscenecam_orbitpoint posx posy posz speed(m/sec)";
    }

    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->OrbitPosition(vPosition, fSpeed);
    return "ok";
}

char* cutscenecam_orbitobject(char* sArguments)
{
    float fSpeed = 0.0f;
    if (sscanf(sArguments, "%f", &fSpeed) != 1)
    {
        return "Usage: cutscenecam_orbitobject speed(m/sec)";
    }

    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->OrbitObject(pPlayer->GetId(), fSpeed);
    return "ok";
}

char* cutscenecam_targetpoint(char* sArguments)
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    float fTime = 0.0f;
    if (sscanf(sArguments, "%f %f %f %f", &vPosition.m_fX, &vPosition.m_fY, &vPosition.m_fZ, &fTime) != 4)
    {
        return "Usage: cutscenecam_targetpoint posx posy posz time(sec)";
    }

    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->TargetPosition(vPosition, fTime, FALSE);
    return "ok";
}

char* cutscenecam_targetobject(char* sArguments)
{
    float fTime = 0.0f;
    float fOffset = 0.0f;
    int nTrackStyle = 0;
    if (sscanf(sArguments, "%f %f %d", &fTime, &fOffset, &nTrackStyle) != 3)
    {
        return "Usage: cutscenecam_targetobject time(sec) offset trackstyle(0,1,2)";
    }

    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->TargetObject(pPlayer->GetId(), fTime, fOffset, nTrackStyle, FALSE);
    return "ok";
}

char* cutscenecam_orient(char* sArguments)
{
    Vector vOrientation(0.0f, 0.0f, 0.0f);
    float fTime = 0.0f;
    if (sscanf(sArguments, "%f %f %f %f", &vOrientation.m_fX, &vOrientation.m_fY, &vOrientation.m_fZ, &fTime) != 4)
    {
        return "Usage: cutscenecam_movetopoint yaw pitch roll time(sec)";
    }

    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->SetOrientation(vOrientation, fTime, FALSE);
    return "ok";
}

char* cutscenecam_truck(char* sArguments)
{
    float fDistance = 0.0f;
    float fTime = 0.0f;
    if (sscanf(sArguments, "%f %f", &fDistance, &fTime) != 2)
    {
        return "Usage: cutscenecam_truck distance time(sec)";
    }

    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->Truck(fDistance, fTime, FALSE, TRUE);
    return "ok";
}

char* cutscenecam_dolly(char* sArguments)
{
    float fDistance = 0.0f;
    float fTime = 0.0f;
    if (sscanf(sArguments, "%f %f", &fDistance, &fTime) != 2)
    {
        return "Usage: cutscenecam_dolly distance time(sec)";
    }

    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->Dolly(fDistance, fTime, FALSE, TRUE);
    return "ok";
}

char* cutscenecam_boom(char* sArguments)
{
    float fDistance = 0.0f;
    float fTime = 0.0f;
    if (sscanf(sArguments, "%f %f", &fDistance, &fTime) != 2)
    {
        return "Usage: cutscenecam_boom distance time(sec)";
    }

    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->Boom(fDistance, fTime, FALSE, TRUE);
    return "ok";
}

char* cutscenecam_pan(char* sArguments)
{
    float fDegrees = 0.0f;
    float fTime = 0.0f;
    if (sscanf(sArguments, "%f %f", &fDegrees, &fTime) != 2)
    {
        return "Usage: cutscenecam_pan degrees time(sec)";
    }

    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->Pan(fDegrees, fTime, FALSE, FALSE, TRUE);
    return "ok";
}

char* cutscenecam_tilt(char* sArguments)
{
    float fDegrees = 0.0f;
    float fTime = 0.0f;
    if (sscanf(sArguments, "%f %f", &fDegrees, &fTime) != 2)
    {
        return "Usage: cutscenecam_tilt degrees time(sec)";
    }

    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->Tilt(fDegrees, fTime, FALSE, TRUE);
    return "ok";
}

char* cutscenecam_roll(char* sArguments)
{
    float fDegrees = 0.0f;
    float fTime = 0.0f;
    if (sscanf(sArguments, "%f %f", &fDegrees, &fTime) != 2)
    {
        return "Usage: cutscenecam_roll degrees time(sec)";
    }

    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->Bank(fDegrees, fTime, FALSE, TRUE);
    return "ok";
}

char* cutscenecam_cleartarget(char* sArguments)
{
    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->ClearTarget(FALSE);
    return "ok";
}

char* cutscenecam_zoom(char* sArguments)
{
    float fAmount = 0.0f;
    float fTime = 0.0f;
    if (sscanf(sArguments, "%f %f", &fAmount, &fTime) != 2)
    {
        return "Usage: cutscenecam_zoom amount(degrees) time(sec)";
    }

    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->Zoom(fAmount, fTime, FALSE, TRUE);
    return "ok";
}

char* cutscenecam_setzoom(char* sArguments)
{
    float fValue = 0.0f;
    float fTime = 0.0f;
    if (sscanf(sArguments, "%f %f", &fValue, &fTime) != 2)
    {
        return "Usage: cutscenecam_zoom targetvalue(degrees) time(sec)";
    }

    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->SetZoom(fValue, fTime, FALSE, TRUE);
    return "ok";
}

char* cutscenecam_stop(char* sArguments)
{
    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->Stop();
    return "ok";
}

char* cutscenecam_cameraanimation(char* sArguments)
{
    char szAnimation[128];
    char szModel[128];
    float fFOV = 0.0f;
    int nPauseConversation = 0;
    int nLooping = 0;
    if (sscanf(sArguments, "%s %s %f %d %d", szModel, szAnimation, &fFOV, &nLooping, &nPauseConversation) != 5)
    {
        return "Usage: cutscenecam_cameraanimation model animation FOV bLooping bPauseConversation";
    }

    CExoString sModel(szModel);
    CExoString sAnimation(szAnimation);
    g_pAppBase->GetCampaign()->CutsceneCameraAnimation(sModel, sAnimation, fFOV, nLooping != 0, nPauseConversation != 0);
    return "ok";
}

char* cutscenecam_stuntanimation(char* sArguments)
{
    char szAnimation[128];
    char szModel[128];
    int nLooping = 0;
    int nPauseConversation = 0;
    int nMoveToOrigin = 0;
    if (sscanf(sArguments, "%s %s %d %d %d", szModel, szAnimation, &nLooping, &nMoveToOrigin, &nPauseConversation) != 5)
    {
        return "Usage: cutscenecam_stuntanimation model animation bLooping bMoveToOrigin nPauseConvo NOTE* Target must be player!";
    }

    CExoString sModel(szModel);
    CExoString sAnimation(szAnimation);
    g_pAppBase->GetCampaign()->CutsceneStuntModelAnimation(g_pAppBase->GetCampaign()->GetPlayerCreature()->m_oidSelf, sModel, sAnimation, nLooping != 0, nMoveToOrigin != 0, nPauseConversation != 0, 1.0f);
    return "ok";
}

char* cutscenecam_dialogshot(char* sArguments)
{
    int nShotType = 0;
    int nShotLength = 0;
    int nEmphasis = 0;
    int nReactive = 0;
    float fHeight = 0.0f;
    if (sscanf(sArguments, "%d %d %d %f %d", &nShotType, &nShotLength, &nEmphasis, &fHeight, &nReactive) != 5)
    {
        return "Usage: cutscenecam_dialogshot shottype shotsize emphasis height breactive";
    }

    CObjectId oidSpeaker = CObjectId::INVALID_OID;
    CObjectId oidListener = CObjectId::INVALID_OID;
    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->DialogShotCamera(nShotType, nShotLength, nEmphasis, fHeight, nReactive, oidSpeaker, oidListener, 0, 0);
    return "ok";
}

char* cutscenecam_camera(char* sArguments)
{
    char szTag[255];
    float fTime;
    int nQueued = 0;
    if (sscanf(sArguments, "%s %f %d", szTag, &fTime, &nQueued) != 3)
    {
        return "Usage: cutscenecam_camera tag time queued";
    }

    CGameObject* pWaypoint = g_pAppBase->GetCampaign()->GetObjectByTag(szTag, g_pAppBase->GetCampaign()->GetActiveAreaIndex(), OBJECT_TYPE_CAMERAWAYPOINT);
    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->LoadCameraWaypoint(pWaypoint->GetId(), fTime, nQueued != 0, FALSE);
    return "ok";
}

char* cutscenecam_propload(char* sArguments)
{
    CResRef cResRef;
    char szResRef[128];
    char szTag[128];
    if (sscanf(sArguments, "%s %s", szResRef, szTag) != 2)
    {
        return "Usage: cutscenecam_propload resref tag";
    }

    cResRef = szResRef;
    CExoString sTag(szTag);
    g_pAppBase->GetCampaign()->CutscenePropLoad(cResRef, sTag);
    return "ok";
}

// PC 0x0041BBD0
CCutsceneSmoothPath::CCutsceneSmoothPath()
{
    Clear();
}

// PC 0x00419430
void CCutsceneSmoothPath::Clear()
{
    m_oidWaypoints[0] = CObjectId::INVALID_OID;
    m_oidWaypoints[1] = CObjectId::INVALID_OID;
    m_oidWaypoints[2] = CObjectId::INVALID_OID;
    m_oidWaypoints[3] = CObjectId::INVALID_OID;
    m_oidWaypoints[4] = CObjectId::INVALID_OID;
    m_oidWaypoints[5] = CObjectId::INVALID_OID;
    m_oidWaypoints[6] = CObjectId::INVALID_OID;
    m_oidWaypoints[7] = CObjectId::INVALID_OID;
    m_fElapsed = 0.0f;
    m_fTime = 0.0f;
    m_nNumWaypoints = 0;
}

// PC 0x00419480
Vector CCutsceneSmoothPath::Update(float fTimeStep)
{
    float fFraction = 0.0f;
    if (m_fTime >= 0.0f)
    {
        fFraction = m_fElapsed / m_fTime;
    }
    Vector vPrevious(0.0f, 0.0f, 0.0f);
    Vector vStart(0.0f, 0.0f, 0.0f);
    Vector vEnd(0.0f, 0.0f, 0.0f);
    Vector vNext(0.0f, 0.0f, 0.0f);
    int nWaypoint = (int)(m_nNumWaypoints * fFraction);
    float fStepTime = m_fTime / m_nNumWaypoints;
    float fStep = (m_fElapsed - nWaypoint * fStepTime) / ((nWaypoint + 1) * fStepTime - nWaypoint * fStepTime);
    float fStep2 = fStep * fStep;
    float fStep3 = fStep2 * fStep;
    CCameraWaypoint* pWaypoint;
    if (nWaypoint == 0)
    {
        pWaypoint = g_pAppBase->GetCampaign()->GetGameObject(m_oidWaypoints[0])->AsCCameraWaypoint();
        if (pWaypoint != NULL)
        {
            vPrevious = pWaypoint->m_cPositional.m_vPosition;
        }
    }
    else
    {
        pWaypoint = g_pAppBase->GetCampaign()->GetGameObject(m_oidWaypoints[nWaypoint - 1])->AsCCameraWaypoint();
        if (pWaypoint != NULL)
        {
            vPrevious = pWaypoint->m_cPositional.m_vPosition;
        }
    }
    pWaypoint = g_pAppBase->GetCampaign()->GetGameObject(m_oidWaypoints[nWaypoint])->AsCCameraWaypoint();
    if (pWaypoint != NULL)
    {
        vStart = pWaypoint->m_cPositional.m_vPosition;
    }
    if (nWaypoint + 1 < m_nNumWaypoints)
    {
        pWaypoint = g_pAppBase->GetCampaign()->GetGameObject(m_oidWaypoints[nWaypoint + 1])->AsCCameraWaypoint();
        if (pWaypoint != NULL)
        {
            vEnd = pWaypoint->m_cPositional.m_vPosition;
        }
    }
    else
    {
        pWaypoint = g_pAppBase->GetCampaign()->GetGameObject(m_oidWaypoints[nWaypoint])->AsCCameraWaypoint();
        if (pWaypoint != NULL)
        {
            vEnd = pWaypoint->m_cPositional.m_vPosition;
        }
    }
    if (nWaypoint + 2 < m_nNumWaypoints)
    {
        pWaypoint = g_pAppBase->GetCampaign()->GetGameObject(m_oidWaypoints[nWaypoint + 2])->AsCCameraWaypoint();
        if (pWaypoint != NULL)
        {
            vNext = pWaypoint->m_cPositional.m_vPosition;
        }
    }
    else
    {
        pWaypoint = g_pAppBase->GetCampaign()->GetGameObject(m_oidWaypoints[nWaypoint])->AsCCameraWaypoint();
        if (pWaypoint != NULL)
        {
            vNext = pWaypoint->m_cPositional.m_vPosition;
        }
    }
    Vector vPosition;
    vPosition = (fStep2 - fStep3 * 0.5f - fStep * 0.5f) * vPrevious + (fStep3 * 1.5f - fStep2 * 2.5f + 1.0f) * vStart + (fStep2 * 2.0f - fStep3 * 1.5f + fStep * 0.5f) * vEnd + (fStep3 * 0.5f - fStep2 * 0.5f) * vNext;
    m_fElapsed += fTimeStep;
    return vPosition;
}

char* cutscenecam_propunload(char* sArguments)
{
    char szTag[128];
    if (sscanf(sArguments, "%s", szTag) != 1)
    {
        return "Usage: cutscenecam_propunload tag";
    }

    CExoString sTag(szTag);
    g_pAppBase->GetCampaign()->CutscenePropUnload(sTag);
    return "ok";
}

char* cutscenecam_propattach(char* sArguments)
{
    char szTag[128];
    char szAttachTo[128];
    char szPart[128];
    if (sscanf(sArguments, "%s %s %s", szTag, szAttachTo, szPart) != 3)
    {
        return "Usage: cutscenecam_propattach tag attachtotag partname";
    }

    CExoString sTag(szTag);
    CExoString sAttachTo(szAttachTo);
    CExoString sPart(szPart);
    g_pAppBase->GetCampaign()->CutscenePropAttach(sTag, sAttachTo, sPart);
    return "ok";
}

char* cutscenecam_propdetach(char* sArguments)
{
    char szTag[128];
    if (sscanf(sArguments, "%s", szTag) != 1)
    {
        return "Usage: cutscenecam_propattach tag";
    }

    CExoString sTag(szTag);
    g_pAppBase->GetCampaign()->CutscenePropDetach(sTag);
    return "ok";
}

char* cutscenecam_propsetposition(char* sArguments)
{
    char szTag[128];
    Vector vPosition(0.0f, 0.0f, 0.0f);
    if (sscanf(sArguments, "%s %f %f %f", szTag, &vPosition.m_fX, &vPosition.m_fY, &vPosition.m_fZ) != 4)
    {
        return "Usage: cutscenecam_propsetposition proptag posx posy posz";
    }

    CExoString sTag(szTag);
    g_pAppBase->GetCampaign()->CutscenePropSetPosition(sTag, vPosition);
    return "ok";
}

char* cutscenecam_propsetorientation(char* sArguments)
{
    char szTag[128];
    Vector vOrientation(0.0f, 0.0f, 0.0f);
    if (sscanf(sArguments, "%s %f %f %f", szTag, &vOrientation.m_fX, &vOrientation.m_fY, &vOrientation.m_fZ) != 4)
    {
        return "Usage: cutscenecam_propsetposition proptag orientx orienty orientz";
    }

    CExoString sTag(szTag);
    g_pAppBase->GetCampaign()->CutscenePropSetOrientation(sTag, vOrientation);
    return "ok";
}

char* cutscenecam_propplayanimation(char* sArguments)
{
    char szTag[128];
    char szAnimation[128];
    int nLooping = 0;
    if (sscanf(sArguments, "%s %s %d", szTag, szAnimation, &nLooping) != 3)
    {
        return "Usage: cutscenecam_propplayanimation proptag animation blooping";
    }

    CExoString sTag(szTag);
    CExoString sAnimation(szAnimation);
    g_pAppBase->GetCampaign()->CutscenePropPlayAnimation(sTag, sAnimation, nLooping != 0);
    return "ok";
}

char* setcamera(char* sArguments)
{
    char szTag[128];
    Vector vPosition(0.0f, 0.0f, 0.0f);
    Vector vOrientation(0.0f, 0.0f, 0.0f);
    float fFieldOfView;
    float fMicDistance;
    CObjectId oidCamera;
    if (sscanf(sArguments, "%s %f %f %f %f %f %f %f %f", szTag, &vPosition.m_fX, &vPosition.m_fY, &vPosition.m_fZ, &vOrientation.m_fX, &vOrientation.m_fY, &vOrientation.m_fZ, &fFieldOfView, &fMicDistance) != 9)
    {
        return "Usage: setcamera cameratag pos.x pos.y pos.z dir.x dir.y dir.z fov micdistance";
    }

    CExoString sTag(szTag);
    oidCamera = g_pAppBase->GetCampaign()->FindObjectInTagLookup(sTag.LowerCase(), 0, OBJECT_TYPE_CAMERAWAYPOINT);
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCamera);
    if (pObject)
    {
        pObject->AsCCameraWaypoint()->m_cPositional.SetPosition(vPosition);
        pObject->AsCCameraWaypoint()->m_cPositional.SetOrientation(vOrientation);
        pObject->AsCCameraWaypoint()->m_fFieldOfView = fFieldOfView;
        pObject->AsCCameraWaypoint()->m_fMicDistance = fMicDistance;
    }
    else
    {
        pObject = g_pAppBase->GetCampaign()->CreateDynamicGameObject(CResRef(""), OBJECT_TYPE_CAMERAWAYPOINT);
        if (pObject)
        {
            pObject->AsCCameraWaypoint()->m_sTag = sTag;
            pObject->AsCCameraWaypoint()->m_cPositional.SetPosition(vPosition);
            pObject->AsCCameraWaypoint()->m_cPositional.SetOrientation(vOrientation);
            pObject->AsCCameraWaypoint()->m_fFieldOfView = fFieldOfView;
            pObject->AsCCameraWaypoint()->m_fMicDistance = fMicDistance;
            pObject->AsCCameraWaypoint()->Activate();
            g_pAppBase->GetCampaign()->AddObjectToTagLookup(pObject->GetTag(), pObject->GetId().GetId(), 1);
        }
    }
    return "ok";
}

char* setwaypoint(char* sArguments)
{
    char szTag[128];
    Vector vPosition(0.0f, 0.0f, 0.0f);
    Vector vOrientation(0.0f, 0.0f, 0.0f);
    if (sscanf(sArguments, "%s %f %f %f %f %f %f", szTag, &vPosition.m_fX, &vPosition.m_fY, &vPosition.m_fZ, &vOrientation.m_fX, &vOrientation.m_fY, &vOrientation.m_fZ) != 7)
    {
        return "Usage: setwaypoint waypointtag pos.x pos.y pos.z dir.x dir.y dir.z";
    }

    CExoString sTag(szTag);
    CObjectId oidWaypoint = g_pAppBase->GetCampaign()->FindObjectInTagLookup(sTag.LowerCase(), 0, OBJECT_TYPE_WAYPOINT);
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidWaypoint);
    if (pObject)
    {
        CWaypoint* pWaypoint = pObject->AsCWaypoint();
        pWaypoint->m_cPositional.SetPositionWithHeightCheck(vPosition, pWaypoint->GetArea());
        pObject->AsCWaypoint()->m_cPositional.SetOrientation(vOrientation);
    }
    else
    {
        pObject = g_pAppBase->GetCampaign()->CreateDynamicGameObject(CResRef(""), OBJECT_TYPE_WAYPOINT);
        if (pObject)
        {
            pObject->AsCWaypoint()->m_sTag = sTag;
            pObject->AsCWaypoint()->SetPosition(vPosition);
            pObject->AsCWaypoint()->m_cPositional.SetOrientation(vOrientation);
            pObject->AsCWaypoint()->Activate();
            g_pAppBase->GetCampaign()->AddObjectToTagLookup(pObject->GetTag(), pObject->GetId().GetId(), 1);
        }
    }
    return "ok";
}

char* cutscenecam_enablecameradebugmode(char* sArguments)
{
    return "CameraDebugMode Enabled: Push Y to ACTIVATE the debug camera.";
}

char* cutscenecam_disablecameradebugmode(char* sArguments)
{
    return "ok";
}

char* cutscenecam_targetmidpoint(char* sArguments)
{
    char szTag1[128];
    char szTag2[128];
    float fTime = 0.0f;
    if (sscanf(sArguments, "%s %s %f", szTag1, szTag2, &fTime) != 3)
    {
        return "Usage: cutscenecam_midpoint tag1 tag2 time(sec)";
    }

    CExoString sTag1(szTag1);
    CExoString sTag2(szTag2);
    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->TargetMidpoint(g_pAppBase->GetCampaign()->FindObjectInTagLookup(sTag1.LowerCase(), 0, 0), g_pAppBase->GetCampaign()->FindObjectInTagLookup(sTag2.LowerCase(), 0, 0), 0.0f, FALSE);
    return "ok";
}

char* cutscenecam_smooth(char* sArguments)
{
    float fTime = 0.0f;
    if (sscanf(sArguments, "%f ", &fTime) != 1)
    {
        return "Usage: cutscenecam_smooth fTime";
    }

    g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->SmoothPath(
        g_pAppBase->GetCampaign()->FindObjectInTagLookup("c1", 0, 0),
        g_pAppBase->GetCampaign()->FindObjectInTagLookup("c2", 0, 0),
        g_pAppBase->GetCampaign()->FindObjectInTagLookup("c3", 0, 0),
        g_pAppBase->GetCampaign()->FindObjectInTagLookup("c4", 0, 0),
        g_pAppBase->GetCampaign()->FindObjectInTagLookup("c5", 0, 0),
        g_pAppBase->GetCampaign()->FindObjectInTagLookup("c6", 0, 0),
        g_pAppBase->GetCampaign()->FindObjectInTagLookup("c7", 0, 0),
        g_pAppBase->GetCampaign()->FindObjectInTagLookup("c8", 0, 0),
        fTime, FALSE);
    return "ok";
}

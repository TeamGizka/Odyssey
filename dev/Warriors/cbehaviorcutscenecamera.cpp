///////////////////////////////////////////////////////////////////////////////
//  cbehaviorcutscenecamera.cpp
//
//  The camera of the cutscenes and conversations: the moves the scripts ask
//  for, one flag each, and the shots of the dialog.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/partcollision.h"
#include "cbehaviourcamera.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccollisionmesh.h"
#include "cdfighter.h"
#include "CCreature.h"
#include "cgameobject_ai.h"
#include "cplayercreature.h"

// The size of a head where the model has no collision part for it
#define CUTSCENE_HEAD_RADIUS            0.15f
#define CUTSCENE_BODY_HEADS             3.0f
#define CUTSCENE_EYE_HEIGHT             0.8f

#define CDTREE_PART_HEAD                10

#define CUTSCENE_RANDOM_SEED            15221

#define MICROSECONDS_PER_SECOND         1000000

// PC 0x00418700
int CCutsceneCamera::GetType()
{
    return BEHAVIOUR_TYPE_CUTSCENE_CAMERA;
}

// PC 0x00418710
void CCutsceneCamera::SetPauseConversationStateOff(unsigned int nState)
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
void CCutsceneCamera::ClearTarget(int bInstant)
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

// TODO 0x00418900 CCutsceneCamera::GetIdealTargetPosition(CGameObject*, CGameObject*, float)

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

// TODO 0x00418E80 CCutsceneCamera::GetHeadPosition(CGameObject*, int)

// PC 0x00419030
Vector CCutsceneCamera::GetBodyPosition(CGameObject* pObject, int bAnimated)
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
    case 0:
        return 0.0f;
    case 1:
        return m_pCamera->GetViewAngle() * (1.0f / 6.0f);
    case 2:
        return m_pCamera->GetViewAngle() * 0.25f;
    }
    return 0.0f;
}

// PC 0x00419140
float CCutsceneCamera::GetUnitPlaneLength(unsigned char nEmphasis)
{
    switch (nEmphasis)
    {
    case 0:
        return 1.0f;
    case 1:
        return 1.0f / cos(m_pCamera->GetViewAngle() * (1.0f / 6.0f) * DEG_TO_RAD);
    case 2:
        return 1.0f / cos(m_pCamera->GetViewAngle() * 0.25f * DEG_TO_RAD);
    }
    return 1.0f;
}

// PC 0x004191A0
float CCutsceneCamera::GetShotFraction(unsigned char nShotLength)
{
    switch (nShotLength)
    {
    case 0:
    case 1:
        return 0.0f;
    case 3:
        return 0.333f;
    case 4:
        return 0.5f;
    case 5:
        return 0.75f;
    case 6:
    case 7:
        return 1.0f;
    case 2:
    default:
        return 0.25f;
    }
}

// PC 0x00419210
float CCutsceneCamera::GetShotScale(unsigned char nShotLength)
{
    switch (nShotLength)
    {
    case 0:
        return 1.5f;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        return 1.0f;
    case 7:
        return 0.5f;
    }
    return 1.0f;
}

// PC 0x00419260
void CCutsceneCamera::PrintDialogShotDebug(CGameObject* pSpeaker, CGameObject* pListener, unsigned char nShotType, unsigned char nShotLength, unsigned char nEmphasis, float fHeight, int nMode, int nSide)
{
    CExoString sShotType;
    CExoString sShotLength;
    CExoString sEmphasis;
    CExoString sSpeaker;
    CExoString sListener;
    CExoString sSide;
}

// PC 0x00419330
Vector CCutsceneCamera::GetYawPitchRoll()
{
    return m_pCamera->GetLookDir();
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

// PC 0x00419430
void CCutsceneSmoothPath::Reset()
{
    for (int i = 0; i < MAX_SMOOTH_PATH_WAYPOINTS; i++)
    {
        m_oidWaypoints[i] = CObjectId::INVALID_OID;
    }
    m_fTime = 0.0f;
    m_fElapsed = 0.0f;
    m_nNumWaypoints = 0;
}

// TODO 0x00419480 CCutsceneSmoothPath::Update(float)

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
    m_nLastShotType = CUTSCENE_SHOT_NONE;
    m_nLastShotLength = CUTSCENE_SHOT_NONE;
    m_nLastEmphasis = CUTSCENE_SHOT_NONE;
    m_nReserved516 = 0;
    m_oidSpeaker = CObjectId::INVALID_OID;
    m_oidListener = CObjectId::INVALID_OID;
    m_nReserved520 = 0;
    m_nReserved524 = 0;
    m_nDialogSide = 0;
    m_oidReserved532 = CObjectId::INVALID_OID;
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
void CCutsceneCamera::SetPauseConversationStateOn(unsigned int nState)
{
    if (m_pOwner != NULL)
    {
        if (m_nPauseState & nState)
        {
            SetPauseConversationStateOff(nState);
        }
        CGameObject* pOwner = m_pOwner;
        unsigned long oidOwner = pOwner->GetCGameObject_AI() ? pOwner->GetCGameObject_AI()->m_oidConversationOwner.m_nId : 0xFFFFFFFF;
        if (oidOwner == m_pOwner->m_oidSelf.m_nId)
        {
            if (m_pOwner->GetCGameObject_AI()->m_bInConversation > 0)
            {
                m_pOwner->GetCGameObject_AI()->m_bInConversation += 1;
            }
            else
            {
                m_pOwner->GetCGameObject_AI()->m_bInConversation = 1;
            }
        }
        m_nPauseState |= nState;
        m_nPauseCount++;
    }
}

// PC 0x00419A40
void CCutsceneCamera::TargetPosition(Vector vPosition, float fTime, int bPauseConversation)
{
    Vector vTarget = vPosition;
    Vector vCamera = m_pCamera->GetPosition();
    Vector vDirection = vTarget - vCamera;
    m_vTargetPosition = vPosition;
    float fYaw = Yaw(normalize(vDirection));
    float fPitch = Pitch(vDirection);
    m_qDesiredOrientation = CAurCamera::GetLookAtOrientation(vDirection, zaxis);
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
bool CCutsceneCamera::TargetObject(CObjectId oidTarget, float fTime, float fOffset, int nTrackStyle, int bPauseConversation)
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

// TODO 0x00419D40 CCutsceneCamera::TargetMidpoint(CObjectId, CObjectId, float, int)

// PC 0x00419EE0
void CCutsceneCamera::MoveToPosition(Vector vPosition, float fOffset, float fTime, int bPauseConversation, int bSmooth)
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
        m_cMove.m_fTime = fTime;
        m_cMove.m_fTimeLeft = fTime;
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

// TODO 0x0041A070 CCutsceneCamera::MoveToObject(CObjectId, float, float, int, int)

// PC 0x0041A260
void CCutsceneCamera::SetOrientation(Quaternion qOrientation, float fTime, int bPauseConversation)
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

// TODO 0x0041A330 CCutsceneCamera::Truck(float, float, int, int)

// TODO 0x0041A580 CCutsceneCamera::Dolly(float, float, int, int)

// TODO 0x0041A7D0 CCutsceneCamera::Boom(float, float, int, int)

// TODO 0x0041A9C0 CCutsceneCamera::Pan(float, float, int, int, int)

// TODO 0x0041AD10 CCutsceneCamera::Tilt(float, float, int, int)

// PC 0x0041AF10
void CCutsceneCamera::Bank(float fDegrees, float fTime, int bPauseConversation, int bSmooth)
{
    Quaternion qCamera;
    qCamera = m_pCamera->GetOrientation();
    if (fTime <= 0.0f)
    {
        m_pCamera->SetOrientation(qCamera * LocalYawPitchRoll(qCamera, 0.0f, 0.0f, fDegrees));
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
void CCutsceneCamera::Zoom(float fAmount, float fTime, int bPauseConversation, int bSmooth)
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
void CCutsceneCamera::SetZoom(float fValue, float fTime, int bPauseConversation, int bSmooth)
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

// TODO 0x0041B270 CCutsceneCamera::SetPseudoRandomParametersAlternate(unsigned char&, unsigned char&, unsigned char&, float&)

// TODO 0x0041B620 CCutsceneCamera::CameraHitCheck(Vector&, Vector&, Vector&, CGameObject*, CGameObject*, CObjectId)

// PC 0x0041BB90
void CCutsceneCommandQueue::AddWaypoint(CObjectId oidWaypoint, float fTime)
{
    CCutsceneCommand* pCommand = new CCutsceneCommand;
    pCommand->m_fTime = fTime;
    pCommand->m_nType = 0;
    pCommand->m_oidWaypoint = oidWaypoint;
    m_lCommands.AddTail(pCommand);
}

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
    m_nLastShotType = CUTSCENE_SHOT_NONE;
    m_nLastShotLength = CUTSCENE_SHOT_NONE;
    m_nLastEmphasis = CUTSCENE_SHOT_NONE;
    m_nReserved516 = 0;
    m_oidSpeaker = CObjectId::INVALID_OID;
    m_oidListener = CObjectId::INVALID_OID;
    m_bPanRelative = TRUE;
    m_bTargetValid = FALSE;
    m_nReserved520 = 0;
    m_nReserved524 = 0;
    m_nDialogSide = 0;
    m_oidReserved532 = CObjectId::INVALID_OID;
    m_fTargetOffset = 0.0f;
    m_nTrackStyle = CUTSCENE_TRACK_LOOK_AT;
    m_nReserved564 = 0;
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
        m_pTransitionManager->CleanCameraPointer(BEHAVIOUR_TYPE_CUTSCENE_CAMERA);
    }
}

// TODO 0x0041C0A0 CCutsceneCamera::LoadCameraWaypoint(CObjectId, float, int, int)

// PC 0x0041C310
BOOL CCutsceneCamera::ValidateShot(const Vector& vPosition, const Vector& vTarget, CGameObject* pSpeaker, CGameObject* pListener, int nMode, unsigned int nCheck)
{
    CWalkHitInfo cHitInfo;
    Vector vCamera = vPosition;
    Vector vHit;
    Vector vEye;
    vEye = pSpeaker->GetCGameObject_Positional()->m_vPosition;
    vEye.m_fZ += CUTSCENE_EYE_HEIGHT;
    int bHit = CameraHitCheck(vCamera, vEye, vHit, pSpeaker, pListener, pSpeaker->m_oidSelf);
    if (!bHit && nCheck <= 1)
    {
        vEye = pListener->GetCGameObject_Positional()->m_vPosition;
        vEye.m_fZ += CUTSCENE_EYE_HEIGHT;
        bHit = CameraHitCheck(vCamera, vEye, vHit, pSpeaker, pListener, pListener->m_oidSelf);
    }
    return !bHit;
}

// PC 0x0041C440
void CCutsceneCommandQueue::Update()
{
    unsigned __int64 nTime = g_pExoBase->m_pExoTimers->GetHighResolutionTimer();
    if (nTime >= m_nNextTime && (unsigned long)m_lCommands.m_nCount > 0)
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

// TODO 0x0041C4F0 CCutsceneCamera::DialogShotCamera(unsigned char, unsigned char, unsigned char, float, int, CObjectId, CObjectId, int, int)

// TODO 0x0041D690 CCutsceneCamera::Control(float)

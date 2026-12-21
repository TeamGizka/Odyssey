///////////////////////////////////////////////////////////////////////////////
//  cbehaviourcamera.cpp
//
//  The camera behaviours outside combat and cutscenes: the exploration
//  camera, the first person view, the free camera, the camera on a track and
//  the move from one of them to the next.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include <stdlib.h>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/auremitter.h"
#include "cappbase.h"
#include "carea.h"
#include "cbehaviourcamera.h"
#include "ccamerakingdom.h"
#include "cameraparameters.h"
#include "beziertrack.h"
#include "ccampaign.h"
#include "cplayercreature.h"

#define CAMERA_HOOK                     "camerahook"

#define CAMERA_MAX_TIME_STEP            0.05f
#define CAMERA_GROUND_HEIGHT_INVALID    -9.0f

#define FIRST_PERSON_CAMERA_PITCH       90.0f
#define FIRST_PERSON_CAMERA_OFFSET      0.25f

#define KINGDOM_CAMERA_MIN_PITCH        82.0f
#define KINGDOM_CAMERA_MAX_PITCH        102.5f
#define KINGDOM_CAMERA_MAX_HEIGHT       2.0f
#define KINGDOM_CAMERA_MIN_DISTANCE     3.0f
#define KINGDOM_CAMERA_CLIP_DISTANCE    0.1f
#define KINGDOM_CAMERA_MAX_CLIMB        3.0f

#define CAMERA_TRANSITION_TIME          0.3f

// PC 0x0041E810
int CCameraFirstPerson::GetType()
{
    return BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA;
}

// PC 0x0041E820
int CFlyCamera::GetType()
{
    return BEHAVIOUR_TYPE_FIXED_CAMERA;
}

// PC 0x0041E830
int CCameraKingdom::GetType()
{
    return BEHAVIOUR_TYPE_EXPLORE_CAMERA;
}

// PC 0x0041E840
int CCameraTrackFollower::GetType()
{
    return BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA;
}

// PC 0x0041E850
int CCameraTransition::GetType()
{
    return BEHAVIOUR_TYPE_ORBIT_CAMERA;
}

// PC 0x0041E860
CBehaviourCamera::~CBehaviourCamera()
{
}

// PC 0x0041E870
void CBehaviourCamera::Shake(int nShakeType, int nDelay, int nDuration)
{
    m_nShakeType = nShakeType;
    m_nShakeDelay = nDelay;
    m_nShakeDuration = nDuration;
}

// PC 0x0041E890
void CBehaviourCamera::UpdateShake(float fTimeStep)
{
    int nMilliseconds = (int)(fTimeStep * 1000.0f);
    if (m_nShakeDuration > 0)
    {
        if (m_nShakeDelay > 0)
        {
            if (m_nShakeDelay <= nMilliseconds)
            {
                nMilliseconds -= m_nShakeDelay;
                m_nShakeDelay = 0;
            }
            else
            {
                m_nShakeDelay -= nMilliseconds;
            }
        }
        if (m_nShakeDelay == 0)
        {
            if (m_nShakeDuration <= nMilliseconds)
            {
                m_nShakeDuration = 0;
                m_nShakeType = 0;
                m_fShakeYaw = 0.0f;
                m_fShakePitch = 0.0f;
            }
            else
            {
                float fDuration = (float)m_nShakeDuration;
                float fAngle = (cos(TWO_PI * m_nShakeDuration / m_nShakeDuration) + 1.0f) * sin(fDuration * CAMERA_SHAKE_PERIOD) * CAMERA_SHAKE_ANGLE;
                m_fShakeYaw = ((rand() + 1) % 2 - 1) * fAngle;
                m_fShakePitch = ((rand() + 1) % 2 - 1) * fAngle;
                m_nShakeDuration -= nMilliseconds;
            }
        }
    }
}

// PC 0x0041E990
Vector CBehaviourCamera::InterpolatePosition(float fTimeStep, Vector vPosition, float fSpring, float fDamping)
{
    Vector vNewPosition = m_pObject->GetPosition();
    float fStep = fTimeStep < CAMERA_MAX_TIME_STEP ? fTimeStep : CAMERA_MAX_TIME_STEP;
    Vector vOffset = m_pObject->GetPosition() - vPosition;
    Vector vForce = vOffset * -fSpring - m_vVelocity * fDamping;
    m_vVelocity += vForce * fStep;
    vNewPosition += m_vVelocity * fStep;
    return vNewPosition;
}

// PC 0x0041EAE0
float CCameraKingdom::GetCameraGroundHeight(Vector& vPosition)
{
    if (m_pCamera == NULL)
    {
        return 0.0f;
    }
    if (g_pAppBase->GetCampaign() == NULL || g_pAppBase->GetCampaign()->GetActiveArea() == NULL)
    {
        return m_fGroundHeight;
    }
    float fHeight = g_pAppBase->GetCampaign()->GetActiveArea()->ComputeHeight(vPosition, TRUE, FALSE);
    float fTargetHeight = g_pAppBase->GetCampaign()->GetActiveArea()->ComputeHeight(m_vTargetPosition, TRUE, FALSE);
    m_fCameraGroundHeight = fHeight;
    if (m_bFixedHeight == TRUE)
    {
        if (fHeight != CAMERA_GROUND_HEIGHT_INVALID)
        {
            if (fHeight < fTargetHeight)
            {
                fHeight = (fTargetHeight - fHeight) * 0.5f + fHeight;
            }
            return fHeight;
        }
        if (m_vTargetPosition.m_fZ - m_fTargetHeight - m_fHeightOffset - m_fDesiredDistance > m_fGroundHeight)
        {
            return fTargetHeight;
        }
        return m_fGroundHeight;
    }
    if (fHeight != CAMERA_GROUND_HEIGHT_INVALID)
    {
        if (fHeight - fTargetHeight > 1.0f)
        {
            return fHeight;
        }
        return fTargetHeight;
    }
    if (fTargetHeight < m_fGroundHeight)
    {
        return m_fGroundHeight;
    }
    return fTargetHeight;
}

// TODO 0x0041EC40 CCameraTrackFollower::GetCameraPointOnTrack(Vector*)

// PC 0x0041EE90
void CCameraTrackFollower::HandleInput(float fMoveX, float fMoveY, const CActionTrigger* pTrigger, float fTimeStep)
{
}

// PC 0x0041EEA0
CCameraFirstPerson::CCameraFirstPerson(CAurObject* pCamera, CAurObject* pTarget)
    : CBehaviourCamera(pCamera)
{
    m_pTarget = pTarget;
    m_pCamera = pCamera;
    m_bActive = FALSE;
    m_fLastTurn = 0.0f;
    m_fLastLook = 0.0f;
}

// PC 0x0041EED0
CCameraFirstPerson::~CCameraFirstPerson()
{
    if (m_pTransitionManager != NULL)
    {
        m_pTransitionManager->CleanCameraPointer(BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA);
    }
}

// TODO 0x0041EF40 CCameraFirstPerson::HandleInput(float, float, float, float, float)

// PC 0x0041F280
void CCameraFirstPerson::Activate(float fYaw, float fPitch)
{
    m_fYaw = fYaw;
    m_fPitch = FIRST_PERSON_CAMERA_PITCH;
    if (m_pTarget->GetScene() != NULL)
    {
        m_pTarget->AttachToScene(NULL, 3);
    }
    m_bActive = TRUE;
}

// PC 0x0041F2C0
Vector CCameraFirstPerson::GetPosition(float fTimeStep)
{
    Vector vPosition;
    Vector vHook;
    Quaternion qHook;
    m_pTarget->GetPartPosition(CAMERA_HOOK, &vHook, &qHook);
    vPosition = m_pTarget->GetOrientation().ydir();
    vPosition.Normalize();
    vPosition *= FIRST_PERSON_CAMERA_OFFSET;
    vPosition += vHook;
    if (m_bActive && m_pCamera->GetScene() != NULL)
    {
        m_pCamera->GetScene()->SetSceneFocus(m_pTarget->GetPosition());
    }
    return vPosition;
}

// TODO 0x0041F450 CCameraFirstPerson::Deactivate()

// PC 0x0041F830
void CCameraTransition::Deactivate()
{
    m_bActive = FALSE;
    m_bToHeadCam = FALSE;
    m_bFadeTarget = FALSE;
}

// PC 0x0041F850
float CCameraTransition::GetBlendFactor(float fTimeStep)
{
    float fBlend;
    switch (m_nBlendType)
    {
    case CAMERA_BLEND_SINE:
    {
        float fScale = 1.0f / m_fDuration;
        fBlend = sin((m_fElapsed + fTimeStep) * fScale * HALF_PI) - sin(m_fElapsed * fScale * HALF_PI);
        break;
    }
    case CAMERA_BLEND_SQUARE:
    {
        float fScale = 1.0f / m_fDuration;
        float fEnd = (m_fElapsed + fTimeStep) * fScale;
        float fStart = m_fElapsed * fScale;
        fBlend = fEnd * fEnd - fStart * fStart;
        break;
    }
    case CAMERA_BLEND_SQUARE_ROOT:
    {
        float fScale = 1.0f / m_fDuration;
        fBlend = sqrt((m_fElapsed + fTimeStep) * fScale) - sqrt(m_fElapsed * fScale);
        break;
    }
    default:
        fBlend = fTimeStep / m_fDuration;
        break;
    }
    m_fElapsed += fTimeStep;
    return fBlend;
}

// PC 0x0041F920
void CCameraTransition::SetTransitionToHeadCam(int bHeadCam)
{
    m_bFadeTarget = bHeadCam;
    m_bToHeadCam = bHeadCam;
    Vector vDirection = m_pCamera->GetPosition() - m_vTargetPosition;
    vDirection.Normalize();
    m_fYaw = Yaw(vDirection) + 180.0f;
    m_fPitch = 90.0f - Pitch(vDirection);
}

// PC 0x0041F9B0
CFlyCamera::CFlyCamera(CAurObject* pCamera, CAurObject* pTarget)
    : CBehaviourCamera(pCamera)
{
    m_pCamera = pCamera;
    m_pTarget = pTarget;
}

// PC 0x0041F9E0
CFlyCamera::~CFlyCamera()
{
    if (m_pTransitionManager != NULL)
    {
        m_pTransitionManager->CleanCameraPointer(BEHAVIOUR_TYPE_FIXED_CAMERA);
    }
}

// TODO 0x0041FA50 CFlyCamera::HandleInput(float, float, float, float, float)

// PC 0x0041FF70
void CCameraKingdom::Reset()
{
    m_fLastLook = 0.0f;
    m_fLastTurn = 0.0f;
    m_fLook = 0.0f;
    m_fTurn = 0.0f;
    m_fFollowDelay = (float)g_pAppBase->m_cXbInput.m_cInputSettings.m_anOptions[INPUT_OPTION_CAMERA_DELAY];
    if (m_fPitch < KINGDOM_CAMERA_MIN_PITCH)
    {
        m_fPitch = KINGDOM_CAMERA_MIN_PITCH;
    }
    else if (m_fPitch > KINGDOM_CAMERA_MAX_PITCH)
    {
        m_fPitch = KINGDOM_CAMERA_MAX_PITCH;
    }
    m_fDistance = m_fDesiredDistance;
    m_fHeight = m_fDesiredHeight;
    m_fYaw = 0.0f;
    m_nReserved132 = 1;
    m_bFixedHeight = TRUE;
    m_pParameters = NULL;
    Vector vPosition = m_pTarget->GetPosition();
    m_fGroundHeight = vPosition.m_fZ;
    m_fCameraGroundHeight = vPosition.m_fZ;
    m_fTargetHeight = 0.0f;
    m_bOrbiting = FALSE;
    m_bTargetMoving = FALSE;
    m_bClipped = FALSE;
    m_bTargetStrafing = FALSE;
    m_vReserved96 = Vector(0.0f, 0.0f, 0.0f);
    m_nReserved248 = 0;
    m_fClipDistance = KINGDOM_CAMERA_CLIP_DISTANCE;
    m_nReserved240 = 1;
    m_fOrbitSpeed = 1.0f;
    m_vOrbitPosition = Vector(0.0f, 0.0f, 0.0f);
}

// TODO 0x004200E0 CCameraKingdom::PointToTarget(float)

// TODO 0x00420330 CCameraKingdom::CameraHitCheck(Vector&, Vector&, Vector&)

// TODO 0x00420730 CCameraKingdom::ClipCamera(Vector&)

// PC 0x00420910
float CCameraKingdom::GetDesiredCameraHeight(Vector vPosition, int bFollow)
{
    if (!bFollow || m_bFixedHeight)
    {
        return GetCameraGroundHeight(m_pTarget->GetPosition()) + KINGDOM_CAMERA_MAX_HEIGHT;
    }
    float fGroundHeight = m_fGroundHeight;
    float fDistance = 1.0f > m_fDesiredDistance - 0.05f ? 1.0f : m_fDesiredDistance - 0.05f;
    float fDifference = 0.0f;
    if (m_fDistance < fDistance && m_bClipped)
    {
        float fTargetHeight = m_vTargetPosition.m_fZ - m_fTargetHeight - m_fHeightOffset;
        float fHeight = fGroundHeight + m_fDesiredHeight;
        fDifference = (fTargetHeight - fHeight) / fDistance * m_fDistance + (fHeight - fTargetHeight);
    }
    float fDesiredHeight = fGroundHeight + m_fDesiredHeight - fDifference;
    float fClimb = fabs(m_vTargetPosition.m_fZ - fDesiredHeight);
    if (fClimb > KINGDOM_CAMERA_MAX_CLIMB)
    {
        if (m_vTargetPosition.m_fZ > fDesiredHeight)
        {
            fDesiredHeight += fClimb - KINGDOM_CAMERA_MAX_CLIMB;
        }
        else
        {
            fDesiredHeight -= fClimb - KINGDOM_CAMERA_MAX_CLIMB;
        }
    }
    if (fDesiredHeight < m_fCameraGroundHeight)
    {
        fDesiredHeight = m_fCameraGroundHeight + 0.5f;
    }
    return fDesiredHeight + 0.5f;
}

// TODO 0x00420A30 CCameraKingdom::GetCameraPosition(Vector, int)

// TODO 0x00420F60 CCameraKingdom::Control(float)

// PC 0x004211E0
void CCameraTrackFollower::PointToTarget()
{
    if (m_pTarget != NULL && m_pCamera != NULL)
    {
        Vector vDirection = m_pCamera->GetPosition() - m_vTargetPosition;
        vDirection.Normalize();
        m_fYaw = Yaw(vDirection) + 180.0f;
        m_fPitch = 90.0f - Pitch(vDirection);
        m_pCamera->SetOrientation(YawPitchRoll(m_fYaw, m_fPitch, 0.0f));
        m_pTarget->GetScene()->SetSceneFocus(m_pTarget->GetPosition());
    }
}

// PC 0x00421300
int CCameraFirstPerson::Control(float fTimeStep)
{
    if (m_bActive)
    {
        Vector vPosition;
        vPosition = GetPosition(fTimeStep);
        m_pCamera->SetPosition(vPosition);
    }
    return TRUE;
}

// TODO 0x00421350 CCameraTransition::PointToTarget(float)

// TODO 0x004215A0 CCameraKingdom::OrbitCam(float, float)

// TODO 0x00421AD0 CCameraKingdom::FinishOrbitCam(float)

// PC 0x00421CB0
void CCameraKingdom::SetDefaultCamPosition(int bInstant)
{
    if (m_pTarget != NULL && m_pCamera != NULL)
    {
        Vector vPosition = GetCameraPosition(m_pCamera->GetPosition(), TRUE);
        m_pCamera->SetPosition(vPosition);
        PointToTarget(0.0f);
    }
}

// PC 0x00421D30
int CCameraTrackFollower::Control(float fTimeStep)
{
    Vector vProjected;
    if (m_pTrack != NULL && CAurBehavior::Control(fTimeStep))
    {
        if (m_pTarget == NULL)
        {
            m_pCamera->SetBehavior(NULL, TRUE);
            return TRUE;
        }
        m_fTimeStep = fTimeStep;
        if (m_pTargetPart != NULL)
        {
            Quaternion qTarget;
            m_pTargetPart->GetWorld(m_vTargetPosition, qTarget);
        }
        else
        {
            Vector vHook;
            m_pTarget->GetPartPosition(CAMERA_HOOK, &vHook, NULL);
            m_vTargetPosition = vHook;
        }
        m_vTargetPosition.m_fZ += m_fTargetHeight;
        if (m_pTrack->m_nReserved384 == 0)
        {
            Vector vPosition;
            GetCameraPointOnTrack(&vPosition);
            m_pCamera->SetPosition(vPosition);
        }
        if (m_pTrack->m_nReserved388)
        {
            m_pTrack->ProjectPointToCurve(m_vTargetPosition, vProjected, FALSE);
            m_vTargetPosition = vProjected;
        }
        PointToTarget();
    }
    return TRUE;
}

// TODO 0x00421EC0 CCameraTransition::Control(float)

// TODO 0x004223B0 CCameraKingdom::HandleInput(float, float, CActionTrigger const*, float)

// PC 0x004228A0
CCameraKingdom::CCameraKingdom(CAurObject* pCamera, CAurObject* pTarget, float fDistance, float fHeight)
    : CBehaviourCamera(pCamera)
{
    m_pCamera = pCamera;
    m_pTarget = pTarget;
    AddDependency(pTarget);
    m_pObject = pCamera;
    m_fDesiredDistance = fDistance;
    m_fDesiredHeight = fHeight;
    m_fDesiredHeight = m_fDesiredHeight < KINGDOM_CAMERA_MAX_HEIGHT ? m_fDesiredHeight : KINGDOM_CAMERA_MAX_HEIGHT;
    m_vReserved96 = Vector(0.0f, 0.0f, 0.0f);
    m_fMinDistance = KINGDOM_CAMERA_MIN_DISTANCE;
    m_bOrbiting = FALSE;
    m_bTargetMoving = FALSE;
    m_fClipDistance = KINGDOM_CAMERA_CLIP_DISTANCE;
    m_bClipped = FALSE;
    m_nReserved240 = 0;
    m_fOrbitSpeed = 1.0f;
    m_fOrbitDirection = 0.0f;
    m_nReserved248 = 0;
    m_vOrbitPosition = Vector(0.0f, 0.0f, 0.0f);
    m_nOrbitTarget = 0;
    Reset();
}

// PC 0x00422AD0
void CCameraKingdom::ResetPosition()
{
    SetDefaultCamPosition(FALSE);
}

// PC 0x00422AE0
CCameraKingdom::~CCameraKingdom()
{
    if (m_pTransitionManager != NULL)
    {
        m_pTransitionManager->CleanCameraPointer(BEHAVIOUR_TYPE_EXPLORE_CAMERA);
    }
}

// TODO 0x00422B90 CCameraKingdom::Activate(CCameraParameters*, CAurObject*, CAurObject*, int)

// PC 0x00422DF0
CCameraTrackFollower::CCameraTrackFollower(CAurObject* pCamera, CAurObject* pTarget, CAurPart* pTargetPart)
    : CBehaviourCamera(pCamera)
{
    m_pCamera = pCamera;
    m_pTarget = pTarget;
    m_pTargetPart = pTargetPart;
    AddDependency(pTarget);
    m_fTimeStep = 0.0f;
    m_fYaw = 0.0f;
    m_fPitch = 0.0f;
    m_fDistance = 0.0f;
    m_pTrack = NULL;
    m_pParameters = NULL;
    m_fTargetHeight = 0.0f;
}

// PC 0x00422F20
CCameraTrackFollower::~CCameraTrackFollower()
{
    if (m_pTransitionManager != NULL)
    {
        m_pTransitionManager->CleanCameraPointer(BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA);
    }
}

// PC 0x00422FD0
Vector CCameraTrackFollower::Activate(CCameraParameters* pParameters, CAurObject* pCamera, CAurObject* pTarget)
{
    if (pCamera != NULL && pTarget != NULL)
    {
        RemoveDependency(pTarget);
        m_pCamera = pCamera;
        m_pTarget = pTarget;
        AddDependency(pTarget);
    }
    m_pTrack = NULL;
    m_fTimeStep = 0.0f;
    m_fYaw = 0.0f;
    m_fPitch = 0.0f;
    m_fDistance = 0.0f;
    m_fTargetHeight = 0.0f;
    m_pParameters = pParameters;
    Vector vPosition;
    m_pTrack = pParameters->m_pBezierTrack;
    if (m_pTrack != NULL)
    {
        Vector vCamera = m_pCamera->GetPosition();
        m_pTrack->ComputeTrackDirection();
        m_pTrack->SetCurrentCurve(0);
        if (m_pTrack->m_nReserved384 == 1)
        {
            m_pTrack->BezierGetPointOnCurve(0, 0.0f, &vPosition);
        }
        else
        {
            m_pTrack->ProjectPointToCurve(vCamera, vPosition, TRUE);
        }
    }
    return vPosition;
}

// PC 0x004230D0
CCameraTransition::CCameraTransition(CAurObject* pCamera, CAurObject* pTarget)
    : CBehaviourCamera(pCamera)
{
    m_pTarget = pTarget;
    m_pCamera = pCamera;
    m_vPosition.m_fX = 0.0f;
    m_pParameters = NULL;
    m_bActive = FALSE;
    m_nReserved84 = 0;
    m_fElapsed = 0.0f;
    m_bToHeadCam = FALSE;
    m_bFadeTarget = FALSE;
    m_pTrack = NULL;
    m_fYaw = 0.0f;
    m_fPitch = 0.0f;
    m_vPosition.m_fY = 0.0f;
    m_nBlendType = CAMERA_BLEND_SINE;
    m_fDuration = CAMERA_TRANSITION_TIME;
    m_vPosition.m_fZ = 0.0f;
}

// PC 0x00423240
CCameraTransition::~CCameraTransition()
{
    if (m_pTransitionManager != NULL)
    {
        m_pTransitionManager->CleanCameraPointer(BEHAVIOUR_TYPE_ORBIT_CAMERA);
    }
}

// TODO 0x004232F0 CCameraTransition::Activate(Vector, CCameraParameters*, Vector&, CAurObject*, CAurObject*)

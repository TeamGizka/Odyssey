///////////////////////////////////////////////////////////////////////////////
//  cbehaviourcamera.cpp
//
//  The camera behaviours outside combat and cutscenes: the exploration
//  camera, the first person view, the free camera, the camera on a track and
//  the move from one of them to the next.
///////////////////////////////////////////////////////////////////////////////

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <dinput.h>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/auremitter.h"
#include "../Aurora/aurparse.h"
#include "cappbase.h"
#include "carea.h"
#include "Lti/RenderSystem.h"
#include "cbehaviourcamera.h"
#include "ccamerakingdom.h"
#include "ccameraonastick.h"
#include "cameraparameters.h"
#include "beziertrack.h"
#include "ccampaign.h"
#include "ccollisionmesh.h"
#include "cgui.h"
#include "cguimanager.h"
#include "cplayercreature.h"
#include "croom.h"
#include "crules.h"
#include "cstatuslist.h"
#include "../exoinput/inputclass.h"

char* firstword(char* sMessage);

#define CAMERA_HOOK                     "camerahook"

#define CAMERA_MAX_TIME_STEP            0.05f
#define CAMERA_GROUND_HEIGHT_INVALID    -9.0f

#define CAMERA_HIT_NONE                 0
#define CAMERA_HIT_ROOM                 1
#define CAMERA_HIT_PLACEABLE            2
#define CAMERA_HIT_CREATURE             3

#define FIRST_PERSON_CAMERA_PITCH       90.0f
#define FIRST_PERSON_CAMERA_MIN_PITCH   60.0f
#define FIRST_PERSON_CAMERA_MAX_PITCH   120.0f
#define FIRST_PERSON_CAMERA_MAX_TURN    89.5f           // in one frame
#define FIRST_PERSON_CAMERA_OFFSET      0.25f

#define CAMERA_STYLE_TABLE              2               // of the game's tables
#define ON_A_STICK_CAMERA_START_HEIGHT  1.5f
#define ON_A_STICK_CAMERA_INPUT_SCALE   75.0f
#define ON_A_STICK_CAMERA_MAX_CHECKS    2
#define ON_A_STICK_CAMERA_SPEED         7.0f
#define ON_A_STICK_CAMERA_BLOCKED_SCALE 5.0f
#define CAMERA_COLLISION_LIFT_CLEARANCE 0.15f
#define STATIC_TRACKER_CAMERA_VIEW_ANGLE 45.0f
const float LOOSE_FOLLOW_CAMERA_TURN = 30.0f;       // degrees each second, back to the target
const float ON_A_STICK_CAMERA_FOLLOW_SPEED = 20.0f;
const float CAMERA_PERSONAL_SPACE = 0.35f;
const float KINGDOM_CAMERA_MIN_ORBIT_SPEED = 1.0f;
const float KINGDOM_CAMERA_MAX_ORBIT_SPEED = 15.0f;
const float KINGDOM_CAMERA_ORBIT_STEP = 1.0f;
const float FLY_CAMERA_SPEED = 15.0f;
#define KINGDOM_CAMERA_FOLLOW_DELAY     11.0f
#define KINGDOM_CAMERA_PAUSED_TURN      0.325f          // the turn counts less while the game is paused
#define KINGDOM_CAMERA_COMBAT_DISTANCE  5.0f
#define KINGDOM_CAMERA_MIN_PITCH        82.0f
#define KINGDOM_CAMERA_PITCH_SPEED      35.0f           // degrees each second, back to the level view
#define KINGDOM_CAMERA_MAX_PITCH        102.5f
#define KINGDOM_CAMERA_MAX_HEIGHT       2.0f
#define KINGDOM_CAMERA_MIN_DISTANCE     3.0f
#define KINGDOM_CAMERA_CLIP_DISTANCE    0.1f
#define KINGDOM_CAMERA_MAX_CLIMB        3.0f
#define CAMERA_TRANSITION_TIME          0.3f
#define CAMERA_COMBAT_TRANSITION_TIME   1.0f
#define CAMERA_TRANSITION_MAX_DISTANCE  4.0f            // from the player
#define STATUS_NEAR_WALL                60
#define ACTION_CAMERA_TURN              2
#define ACTION_CAMERA_LOOK              3
extern int WindowActive;
extern unsigned char* g_KeyState;
extern CAurScene* g_pScene;

static int KingdomHandleInputWasCalled = FALSE;       // PC 0x0076C5B0, the look input counts this frame
float CameraLookUp = 30.0f;
float CameraLookDown = 30.0f;
float CameraRotate = 90.0f;
int CameraStyle = -1;

// PC 0x0041E860
CBehaviourCamera::~CBehaviourCamera()
{
}

// PC 0x0041E870
void CBehaviourCamera::Shake(int nShakeType, int nDelay, int nDuration)
{
    m_cShake.m_nType = nShakeType;
    m_cShake.m_nDelay = nDelay;
    m_cShake.m_nDuration = nDuration;
}

// PC 0x0041E890
void CBehaviourCamera::UpdateShake(float fTimeStep)
{
    int nMilliseconds = (int)(fTimeStep * 1000.0f);
    if (m_cShake.m_nDuration > 0)
    {
        if (m_cShake.m_nDelay > 0)
        {
            if (m_cShake.m_nDelay <= nMilliseconds)
            {
                nMilliseconds -= m_cShake.m_nDelay;
                m_cShake.m_nDelay = 0;
            }
            else
            {
                m_cShake.m_nDelay -= nMilliseconds;
            }
        }
        if (m_cShake.m_nDelay == 0)
        {
            if (m_cShake.m_nDuration <= nMilliseconds)
            {
                m_cShake.m_nDuration = 0;
                m_cShake.m_nType = 0;
                m_fShakeYaw = 0.0f;
                m_fShakePitch = 0.0f;
            }
            else
            {
                float fDuration = (float)m_cShake.m_nDuration;
                float fAngle = (cos(TWO_PI * m_cShake.m_nDuration / m_cShake.m_nDuration) + 1.0f) * sin(fDuration * CAMERA_SHAKE_PERIOD) * CAMERA_SHAKE_ANGLE;
                m_fShakeYaw = ((rand() + 1) % 2 - 1) * fAngle;
                m_fShakePitch = ((rand() + 1) % 2 - 1) * fAngle;
                m_cShake.m_nDuration -= nMilliseconds;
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

CCameraLooseFollow::CCameraLooseFollow(CAurObject* pCamera, CAurObject* pTarget)
    : CBehaviourCamera(pCamera)
{
    AddDependency(pTarget);
    m_pTarget = pTarget;
    m_pCamera = pCamera->AsCAurCamera();
    m_vPosition = pTarget->GetPosition();
    m_fSpring = 750.0f;
    m_fDistance = 8.0f;
    m_fYaw = 0.0f;
    m_fPitch = 70.0f;
    m_vOffset = Vector(0.0f, 0.0f, 1.0f);
    m_fTurn = 0.0f;
    m_fTilt = 0.0f;
    m_fSpeed = 0.0f;
    m_fMinYaw = 0.0f;
    m_fMaxYaw = 360.0f;
    m_fClampYaw = 0.0f;
    m_fMinPitch = 45.0f;
    m_fMaxPitch = 70.0f;
    m_fClampPitch = 1.0f;
    m_fMinDistance = 6.0f;
    m_fMaxDistance = 9.0f;
    m_fClampDistance = 1.0f;
    m_fViewBorder = 1.5f;
    m_fReserved168 = 4.0f;
    m_fReserved172 = 1.0f;
    m_bTargetChanged = FALSE;
    m_bCenterOnTarget = TRUE;
    m_bCentering = FALSE;
}

CCameraLooseFollow::~CCameraLooseFollow()
{
}

void CCameraLooseFollow::Message(char* sMessage)
{
}

int CCameraLooseFollow::Control(float fTimeStep)
{
    Quaternion qOrientation;
    if (CAurBehavior::Control(fTimeStep))
    {
        if (m_pTarget == NULL)
        {
            m_pObject->SetBehavior(NULL, TRUE);
            return 1;
        }
        if (m_pCamera == NULL)
        {
            AurPostString("There is no Spoon!", 0, 7, 15.0f);
        }
        else if (m_pCamera->ViewVolumeSet() && !m_bCenterOnTarget && !m_bCentering)
        {
            Vector vTarget = m_pTarget->GetPosition();
            Vector vCamera = m_pObject->GetPosition();
            Vector vDirection = -m_pObject->GetOrientation().zdir();
            vTarget.m_fZ = 0.0f;
            vCamera.m_fZ = 0.0f;
            vDirection.m_fZ = 0.0f;
            vDirection.Normalize();
            Vector vToTarget = vTarget - vCamera;
            vToTarget.Normalize();
            float fDot = vToTarget * vDirection;
            float fSide = cross(vDirection, vToTarget).m_fZ;
            float fDistance = (vTarget - vCamera) * vDirection;
            char szText[256];
            sprintf(szText, " %f  %f ", fDot, acos(fDot) * 180.0 / 3.14159265);
            float fAngle = (float)acos(fDot) * 180.0f / 3.14159265f;
            AurPostString(szText, 0, 8, 15.0f);
            if (fDistance > m_fMaxDistance || fDistance < m_fMinDistance)
            {
                if (fDistance > m_fMaxDistance)
                {
                    m_pObject->SetPosition(m_pObject->GetPosition() + vDirection * (fDistance - m_fMaxDistance));
                }
                else
                {
                    m_pObject->SetPosition(m_pObject->GetPosition() - vDirection * (m_fMinDistance - fDistance));
                }
                m_fTurn = fSide < 0.0f ? -fAngle : fAngle;
            }
            Plane cRight = m_pCamera->GetViewVolume(3);
            if (cRight.m_vNormal * m_pTarget->GetPosition() + cRight.m_fDistance + m_fViewBorder > 0.0f)
            {
                m_fTurn = -LOOSE_FOLLOW_CAMERA_TURN;
                AurPostString("Outside right plane!!", 0, 7, 0.2f);
            }
            Plane cLeft = m_pCamera->GetViewVolume(2);
            if (cLeft.m_vNormal * m_pTarget->GetPosition() + cLeft.m_fDistance + m_fViewBorder > 0.0f)
            {
                m_fTurn = LOOSE_FOLLOW_CAMERA_TURN;
                AurPostString("Outside left plane!!", 0, 7, 0.2f);
            }
        }
        else
        {
            AurPostString("View volume not set! Camera can't track", 0, 7, 1.0f);
        }
        m_fYaw += fTimeStep * m_fTurn;
        m_fTurn = 0.0f;
        if (m_fClampYaw != 0.0f)
        {
            m_fYaw = max(m_fMinYaw, min(m_fYaw, m_fMaxYaw));
        }
        m_fDistance *= (float)pow(2.0f, fTimeStep * m_fSpeed * -0.5f);
        m_fSpeed = 0.0f;
        if (m_fClampDistance != 0.0f)
        {
            m_fDistance = max(m_fMinDistance, min(m_fDistance, m_fMaxDistance));
        }
        float fAmount = 1.0f - (float)pow(0.5f, fTimeStep * m_fSpring);
        qOrientation = YawPitchRoll(m_fYaw, m_fPitch, 0.0f);
        m_pObject->SetOrientation(normalize(slerp(m_pObject->GetOrientation(), qOrientation, fAmount)));
        if (m_bTargetChanged)
        {
            m_bTargetChanged = FALSE;
            m_bCentering = TRUE;
        }
        if (m_bCenterOnTarget)
        {
            m_vTargetPosition = m_pTarget->GetPosition() + m_vOffset;
            m_bCenterOnTarget = FALSE;
            m_bCentering = TRUE;
        }
        if (m_bCentering)
        {
            Vector vPosition = (1.0f - fAmount) * m_vPosition + fAmount * m_vTargetPosition;
            m_pObject->SetPosition(vPosition + m_pObject->GetOrientation().zdir() * m_fDistance);
            m_vPosition = vPosition;
            Vector vFinal = m_vTargetPosition + m_pObject->GetOrientation().zdir() * m_fDistance;
            if (equal(vFinal, m_pObject->GetPosition()))
            {
                m_bCentering = FALSE;
                m_fSpring = 5.0f;
            }
        }
    }
    return 1;
}

void CCameraLooseFollow::CenterOnTarget()
{
    m_bCenterOnTarget = TRUE;
}

CCameraOnAStick::CCameraOnAStick(CAurObject* pCamera, CAurObject* pTarget)
    : CBehaviourCamera(pCamera)
{
    m_pCamera = pCamera;
    AddDependency(pTarget);
    m_pTarget = pTarget;
    m_nStyle = CAMERA_STYLE_UNINITIALIZED;
    UpdateCameraStyle();
    m_vPlayerOrientation = Vector(0.0f, 0.0f, 0.0f);
    m_bUsePlayerOrientation = FALSE;
    m_fMaximumDistance = 100.0f;
    m_fHeight = 1.0f;
    m_fTargetHeight = 2.0f;
    m_fDist = 2.5f;
    m_fPitch = 90.0f;
    m_fTilt = 0.0f;
    m_fDesiredPitch = m_fPitch;
    m_fTurn = 0.0f;

    Quaternion qTarget = m_pTarget->GetOrientation();
    m_qLastOrientation = YawPitchRoll(Yaw(normalize(qTarget.zdir())), m_fPitch, 0.0f);
    m_pObject->SetOrientation(qTarget);
    Vector vPosition = m_pTarget->GetPosition();
    vPosition.m_fZ += ON_A_STICK_CAMERA_START_HEIGHT;
    vPosition -= qTarget.ydir();
    m_pObject->SetPosition(vPosition);
    m_vLastPosition = m_vInitialPosition = m_vDesiredPosition = vPosition;
    m_bResetToTargetOrientation = TRUE;
    m_vInitialPosition.m_fX = FLT_MAX;
}

void CCameraOnAStick::UpdateCameraStyle()
{
    SetCameraStyle(BEHAVIOUR_TYPE_ON_A_STICK_CAMERA);
}

CCameraOnAStick::CCameraOnAStick(CCameraSettings* pSettings)
    : CBehaviourCamera(pSettings->m_pCamera)
{
    m_pTarget = pSettings->m_pTarget;
    m_pCamera = pSettings->m_pCamera;
    m_nHeightMode = pSettings->m_nHeightMode;
    m_fTargetHeight = pSettings->m_fTargetHeight;
    m_nStyle = CAMERA_STYLE_UNINITIALIZED;
    SetCameraStyle(pSettings->m_nStyle);
    AddDependency(m_pTarget);
    m_vPlayerOrientation = Vector(0.0f, 0.0f, 0.0f);
    m_bUsePlayerOrientation = FALSE;
    m_fMaximumDistance = 100.0f;
    m_fTilt = 0.0f;
    m_fDesiredPitch = m_fPitch;
    m_fTurn = 0.0f;

    Quaternion qTarget = m_pTarget->GetOrientation();
    m_qLastOrientation = YawPitchRoll(Yaw(normalize(qTarget.zdir())), m_fPitch, 0.0f);
    m_pObject->SetOrientation(qTarget);
    Vector vPosition = m_pTarget->GetPosition();
    vPosition.m_fZ += ON_A_STICK_CAMERA_START_HEIGHT;
    vPosition -= qTarget.ydir();
    m_pObject->SetPosition(vPosition);
    m_vLastPosition = m_vInitialPosition = m_vDesiredPosition = vPosition;
    m_bResetToTargetOrientation = TRUE;
}

void CCameraOnAStick::SetCameraStyle(int nStyle)
{
    if (m_nStyle != nStyle)
    {
        C2DA* p2DA = g_pRules->Get2DArrays()->m_l2DAs[CAMERA_STYLE_TABLE];
        if (p2DA == NULL)
        {
            m_nStyle = CAMERA_STYLE_UNINITIALIZED;
            m_fDist = 6.25f;
            m_fSpeed = 20.0f;
            m_fPitch = 80.0f;
            m_fHeight = 3.5f;
        }
        else if (nStyle <= p2DA->GetNumRows())
        {
            float fViewAngle;
            m_nStyle = nStyle;
            p2DA->GetFLOATEntry(m_nStyle, "DISTANCE", &m_fDist);
            p2DA->GetFLOATEntry(m_nStyle, "SPEED", &m_fSpeed);
            p2DA->GetFLOATEntry(m_nStyle, "PITCH", &m_fPitch);
            p2DA->GetFLOATEntry(m_nStyle, "HEIGHT", &m_fHeight);
            p2DA->GetFLOATEntry(m_nStyle, "TILTUP", &CameraLookUp);
            p2DA->GetFLOATEntry(m_nStyle, "TILTDOWN", &CameraLookDown);
            p2DA->GetFLOATEntry(m_nStyle, "TILTSPEED", &m_fTiltSpeed);
            p2DA->GetFLOATEntry(m_nStyle, "ROTATION", &CameraRotate);
            p2DA->GetFLOATEntry(m_nStyle, "VIEWANGLE", &fViewAngle);
            if (fViewAngle == 0.0f)
            {
                fViewAngle = 55.0f;
            }
            m_pCamera->AsCAurCamera()->SetViewAngle(fViewAngle);
        }
    }
}

CCameraOnAStick::~CCameraOnAStick()
{
}

void CCameraOnAStick::Message(char* sMessage)
{
    if (stricmp("m_fDist", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 7, m_fDist);
    }
    if (stricmp("m_fSpeed", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 8, m_fSpeed);
    }
    if (stricmp("m_fPitch", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 8, m_fPitch);
    }
    if (stricmp("m_fHeight", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 9, m_fHeight);
    }
}

int CCameraOnAStick::Control(float fTimeStep)
{
    if (!g_pAppBase->IsPaused() || g_pAppBase->m_bCombatPaused)
    {
        CGuiManager::m_MouseInfo.HideMouseCursor();
        if (WindowActive && RenderSystem::pCurDev->m_cPresent.Windowed)
        {
            SetCursorPos(RenderSystem::r_settings.m_nWidth / 2, RenderSystem::r_settings.m_nHeight / 2);
        }
    }
    if (CameraStyle != -1)
    {
        SetCameraStyle(CameraStyle);
        CameraStyle = -1;
    }
    if (CAurBehavior::Control(fTimeStep))
    {
        if (m_pTarget == NULL)
        {
            m_pObject->SetBehavior(NULL, TRUE);
            return 1;
        }
        if (m_vInitialPosition.m_fX >= FLT_MAX)
        {
            Quaternion qTarget = m_pTarget->GetOrientation();
            m_qLastOrientation = YawPitchRoll(Yaw(normalize(qTarget.zdir())), m_fPitch, 0.0f);
            m_pObject->SetOrientation(qTarget);
            Vector vPosition = m_pTarget->GetPosition();
            vPosition.m_fZ += ON_A_STICK_CAMERA_START_HEIGHT;
            vPosition -= qTarget.ydir();
            m_pObject->SetPosition(vPosition);
            m_vLastPosition = m_vInitialPosition = m_vDesiredPosition = vPosition;
        }
        if (fabs(m_fTurn) > 1.0f)
        {
            m_fTurn /= ON_A_STICK_CAMERA_INPUT_SCALE;
        }
        if (fabs(m_fTilt) > 1.0f)
        {
            m_fTilt /= ON_A_STICK_CAMERA_INPUT_SCALE;
        }

        Vector vCamera = m_pObject->GetPosition();
        Vector vTarget = m_pTarget->GetPosition();
        vTarget.m_fZ += m_fTargetHeight;
        float fAngle = 0.0f;
        if (m_fTurn != 0.0f)
        {
            fAngle = DegToRad(CameraRotate * fTimeStep * m_fTurn);
        }
        Vector vDirection = vTarget - m_vDesiredPosition;
        vDirection.m_fZ = 0.0f;
        vCamera.m_fZ = vTarget.m_fZ + m_fHeight;
        Vector vDesired = vTarget + normalize(-vDirection) * m_fDist;
        vDesired.m_fZ += m_fHeight;
        vDesired.m_fZ = g_pAppBase->GetCampaign()->GetActiveArea()->ComputeHeight(vDesired, FALSE, FALSE) +
            ON_A_STICK_CAMERA_START_HEIGHT + m_fHeight;
        Vector vLine = vTarget - vDesired;
        float fPitch = (float)asin(vLine.m_fZ / magnitude(vLine)) * 180.0f / 3.14159265f + 90.0f;
        char szText[256];
        sprintf(szText, "%f", fPitch);
        AurPostString(szText, 2, 0, 5.0f);
        m_vDesiredPosition = vDesired;
        vDirection = vTarget - vCamera;
        if (m_fTurn != 0.0f)
        {
            m_fTurn = 0.0f;
            Quaternion qTurn(Vector(0.0f, 0.0f, 1.0f), fAngle);
            vDesired = vTarget + qTurn * (vDesired - vTarget);
            m_vDesiredPosition = vDesired;
        }

        // Pull the camera in front of what stands between it and the target
        Vector vHitRight;
        Vector vHitLeft;
        Vector vHitUp;
        Vector vHitDown;
        CHitInfo cHitInfo(0, 0);
        cHitInfo.m_bIgnoreCharacters = TRUE;
        cHitInfo.m_lIgnoreObjects.Add(m_pTarget);
        BOOL bContinue = TRUE;
        int nChecks = ON_A_STICK_CAMERA_MAX_CHECKS;
        while (bContinue && nChecks-- > 0)
        {
            cHitInfo.ClearOutput();
            Vector vDelta = vDesired - vTarget;
            Vector vOffset = CAMERA_PERSONAL_SPACE * normalize(cross(zaxis, vTarget - vDesired));

            Vector vProbeRight = vDesired + vOffset;
            cHitInfo.ClearOutput();
            BOOL bHitRight = m_pObject->GetScene()->HitCheck(vTarget, vProbeRight, &vHitRight, &cHitInfo);

            Vector vProbeLeft = vDesired - vOffset;
            cHitInfo.ClearOutput();
            BOOL bHitLeft = m_pObject->GetScene()->HitCheck(vTarget, vProbeLeft, &vHitLeft, &cHitInfo);

            Vector vVertical = Vector(0.0f, 0.0f, 1.0f) * CAMERA_PERSONAL_SPACE;
            Vector vProbeUp = vDesired + vVertical;
            cHitInfo.ClearOutput();
            BOOL bHitUp = m_pObject->GetScene()->HitCheck(vTarget, vProbeUp, &vHitUp, &cHitInfo);

            Vector vProbeDown = vDesired - vVertical;
            cHitInfo.ClearOutput();
            BOOL bHitDown = m_pObject->GetScene()->HitCheck(vTarget, vProbeDown, &vHitDown, &cHitInfo);

            bContinue = bHitRight || bHitLeft || bHitUp || bHitDown;
            if (bContinue)
            {
                float fTargetDistance = magnitude(vDelta);
                float fDistance = 0.0f;
                if (bHitRight)
                {
                    fDistance = max(fDistance, magnitude(vHitRight - vProbeRight));
                }
                if (bHitLeft)
                {
                    fDistance = max(fDistance, magnitude(vHitLeft - vProbeLeft));
                }
                if (bHitUp)
                {
                    fDistance = max(fDistance, magnitude(vHitUp - vProbeUp));
                }
                if (bHitDown)
                {
                    fDistance = max(fDistance, magnitude(vHitDown - vProbeDown));
                }
                Vector vCorrection = fDistance * normalize(vDelta);
                vDesired -= vCorrection;
                vCorrection = normalize(m_pTarget->GetOrientation().zdir()) *
                    ((fDistance / fTargetDistance) * (CAMERA_PERSONAL_SPACE + CAMERA_COLLISION_LIFT_CLEARANCE));
                vDesired += vCorrection;
            }
        }

        // Move there step by step, faster when the straight way is blocked
        if (!m_bResetToTargetOrientation)
        {
            BOOL bBlocked = m_pObject->GetScene()->HitCheck(m_vLastPosition, vDesired, NULL, NULL);
            float fAmount = fTimeStep * ON_A_STICK_CAMERA_SPEED;
            if (bBlocked)
            {
                fAmount *= ON_A_STICK_CAMERA_BLOCKED_SCALE;
            }
            Vector vMove = vDesired - m_vLastPosition;
            Vector vStep = vMove * fAmount;
            if (vStep * vStep > vMove * vMove)
            {
                vStep = vMove;
            }
            vDesired = m_vLastPosition + vStep;
        }
        m_vLastPosition = vDesired;
        m_pObject->SetPosition(vDesired);

        vDirection = vTarget - vDesired;
        vDirection.m_fZ = 0.0f;
        if (m_bUsePlayerOrientation && m_vPlayerOrientation * m_vPlayerOrientation > 0.0f)
        {
            m_pObject->SetOrientation(YawPitchRoll(Yaw(normalize(m_vPlayerOrientation)), m_fPitch, 0.0f));
            m_qLastOrientation = m_pObject->GetOrientation();
        }
        else
        {
            m_qLastOrientation = YawPitchRoll(Yaw(normalize(vDirection)), m_fPitch, 0.0f);
        }
        m_vInitialPosition = vTarget;
        if (m_fTilt > 0.0f)
        {
            m_fDesiredPitch = min(m_fPitch + CameraLookUp, m_fDesiredPitch + m_fTiltSpeed * m_fTilt * fTimeStep);
        }
        if (m_fTilt < 0.0f)
        {
            m_fDesiredPitch = max(m_fPitch - CameraLookDown, m_fDesiredPitch + m_fTiltSpeed * m_fTilt * fTimeStep);
        }
        else
        {
            float fDifference = fPitch - m_fDesiredPitch;
            if (fDifference > 0.0f || fDifference < 0.0f)
            {
                m_fDesiredPitch += fDifference * (m_fTiltSpeed / 10.0f) * fTimeStep;
            }
        }
        m_fTilt = 0.0f;
        m_qLastOrientation = YawPitchRoll(Yaw(m_qLastOrientation), m_fDesiredPitch, 0.0f);
        if (m_bResetToTargetOrientation)
        {
            m_bResetToTargetOrientation = FALSE;
            m_pObject->SetOrientation(m_qLastOrientation);
        }
    }
    return 1;
}

int CCameraOnAStick::CameraFreeStyleControl(float fTimeStep)
{
    if (m_fTurn != 0.0f)
    {
        m_pObject->SetPosition(m_pObject->GetPosition() + fTimeStep * Vector(1.0f, 0.0f, 0.0f) * m_fTurn);
    }
    if (m_fTilt < 0.0f)
    {
        m_pObject->SetPosition(m_pObject->GetPosition() + fTimeStep * Vector(0.0f, -1.0f, 0.0f));
    }
    if (m_fTilt > 0.0f)
    {
        m_pObject->SetPosition(m_pObject->GetPosition() + fTimeStep * Vector(0.0f, 1.0f, 0.0f));
    }
    m_fTurn = 0.0f;
    m_fTilt = 0.0f;
    return 0;
}

void CCameraOnAStick::SaveCameraSettings(CCameraSettings* pSettings)
{
    pSettings->m_bValid = TRUE;
    pSettings->m_pCamera = m_pCamera;
    pSettings->m_pTarget = m_pTarget;
    pSettings->m_nHeightMode = m_nHeightMode;
    pSettings->m_nStyle = m_nStyle;
    pSettings->m_fTargetHeight = m_fTargetHeight;
}

void CCameraOnAStick::ChangeTarget(CAurObject* pTarget, BOOL bSnap)
{
    if (m_pTarget != pTarget)
    {
        RemoveDependency(m_pTarget);
        AddDependency(pTarget);
    }
    m_pTarget = pTarget;
    if (bSnap == TRUE)
    {
        Vector vDirection;
        Quaternion qOrientation = YawPitchRoll(0.0f, m_fPitch, 0.0f);
        m_nReserved68 = 0;
        m_pObject->SetOrientation(qOrientation);
        vDirection = qOrientation.zdir();
        vDirection.m_fZ = 0.0f;
        vDirection.Normalize();
        Vector vPosition = m_pTarget->GetPosition() + m_fDist * vDirection;
        vPosition.m_fZ = m_fHeight;
        m_pObject->SetPosition(vPosition);
        m_vInitialPosition = vPosition;
    }
}

CCameraStaticTracker::CCameraStaticTracker(CAurObject* pCamera, CAurObject* pTarget)
    : CBehaviourCamera(pCamera)
{
    AddDependency(pTarget);
    m_pTarget = pTarget;
    Init();
    PointToTarget(0.0f);
}

void CCameraStaticTracker::Init()
{
    m_fTrackSpeed = 10.0f;
    m_fMinPitch = 45.0f;
    m_vOffset = Vector(0.0f, 0.0f, 1.0f);
    m_bZoom = FALSE;
}

void CCameraStaticTracker::PointToTarget(float fTimeStep)
{
    Vector vCamera = m_pObject->GetPosition();
    Vector vDirection = m_pTarget->GetPosition() + m_vOffset - vCamera;
    float fDistance = magnitude(vDirection);
    char szText[1024];
    sprintf(szText, "dist = %f", fDistance);
    AurPostString(szText, 3, 17, 10.0f);
    if (m_bZoom)
    {
        float fViewAngle = min(STATIC_TRACKER_CAMERA_VIEW_ANGLE, 90.0f / (fDistance * 0.125f));
        m_pObject->AsCAurCamera()->SetViewAngle(fViewAngle);
    }
    float fPitch = Pitch(vDirection) + 90.0f;
    fPitch = max(m_fMinPitch, fPitch);
    m_qOrientation = YawPitchRoll(Yaw(normalize(vDirection)), fPitch, 0.0f);
    if (fTimeStep != 0.0f)
    {
        float fAmount = 1.0f - (float)pow(0.5f, fTimeStep * m_fTrackSpeed);
        m_pObject->SetOrientation(normalize(slerp(m_pObject->GetOrientation(), m_qOrientation, fAmount)));
    }
    else
    {
        m_pObject->SetOrientation(normalize(m_qOrientation));
    }
}

void CCameraStaticTracker::Message(char* sMessage)
{
    if (stricmp("m_fTrackSpeed", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 13, m_fTrackSpeed);
    }
    if (stricmp("m_fMinPitch", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 11, m_fMinPitch);
    }
    if (stricmp("m_vOffset", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 9, m_vOffset);
    }
}

CCameraStaticTracker::CCameraStaticTracker(CAurObject* pCamera, CAurObject* pTarget, Vector vPosition)
    : CBehaviourCamera(pCamera)
{
    AddDependency(pTarget);
    m_pTarget = pTarget;
    Init();
    SetPosition(vPosition);
    PointToTarget(0.0f);
}

void CCameraStaticTracker::SetPosition(Vector vPosition)
{
    m_pObject->SetPosition(vPosition);
}

void CCameraStaticTracker::SetOffset(Vector vOffset)
{
    m_vOffset = vOffset;
}

int CCameraStaticTracker::Control(float fTimeStep)
{
    if (CAurBehavior::Control(fTimeStep))
    {
        PointToTarget(fTimeStep);
    }
    return 1;
}

CBehaviourCameraFollow::CBehaviourCameraFollow(CAurObject* pCamera, CAurObject* pTarget)
    : CBehaviourCamera(pCamera)
{
    AddDependency(pTarget);
    m_pTarget = pTarget;
    m_vPosition = pTarget->GetPosition();
    m_fSpring = 750.0f;
    m_fDistance = 8.0f;
    m_fYaw = 0.0f;
    m_fPitch = 45.0f;
    m_vOffset = Vector(0.0f, 0.0f, 1.0f);
    m_fTurn = 0.0f;
    m_fTilt = 0.0f;
    m_fSpeed = 0.0f;
    m_fMinYaw = 0.0f;
    m_fMaxYaw = 360.0f;
    m_fClampYaw = 0.0f;
    m_fMinPitch = 0.0f;
    m_fMaxPitch = 360.0f;
    m_fClampPitch = 0.0f;
    m_fMinDistance = 0.0f;
    m_fMaxDistance = 10.0f;
    m_fClampDistance = 0.0f;
}

CBehaviourCameraFollow::~CBehaviourCameraFollow()
{
}

void CBehaviourCameraFollow::Message(char* sMessage)
{
    if (stricmp("turn", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 4, m_fTurn);
    }
    if (stricmp("spring", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 6, m_fSpring);
    }
    if (stricmp("dist", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 4, m_fDistance);
    }
    if (stricmp("offset", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 6, m_vOffset);
    }
    if (stricmp("yaw", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 3, m_fYaw);
    }
    if (stricmp("pitch", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 5, m_fPitch);
    }
    if (stricmp("tilt", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 4, m_fTilt);
    }
    if (stricmp("speed", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 5, m_fSpeed);
    }
    if (stricmp("minyaw", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 6, m_fMinYaw);
    }
    if (stricmp("maxyaw", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 6, m_fMaxYaw);
    }
    if (stricmp("minpitch", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 8, m_fMinPitch);
    }
    if (stricmp("maxpitch", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 8, m_fMaxPitch);
    }
    if (stricmp("mindist", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 7, m_fMinDistance);
    }
    if (stricmp("maxdist", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 7, m_fMaxDistance);
    }
    if (stricmp("clampyaw", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 8, m_fClampYaw);
    }
    if (stricmp("clamppitch", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 10, m_fClampPitch);
    }
    if (stricmp("clampdist", firstword(sMessage)) == 0)
    {
        Parse(sMessage + 9, m_fClampDistance);
    }
}

int CBehaviourCameraFollow::Control(float fTimeStep)
{
    Quaternion qOrientation;
    if (CAurBehavior::Control(fTimeStep))
    {
        if (m_pTarget == NULL)
        {
            m_pObject->SetBehavior(NULL, TRUE);
            return 1;
        }
        m_fYaw += fTimeStep * m_fTurn;
        m_fTurn = 0.0f;
        if (m_fClampYaw != 0.0f)
        {
            m_fYaw = max(m_fMinYaw, min(m_fYaw, m_fMaxYaw));
        }
        m_fPitch += fTimeStep * m_fTilt;
        m_fTilt = 0.0f;
        if (m_fClampPitch != 0.0f)
        {
            m_fPitch = max(m_fMinPitch, min(m_fPitch, m_fMaxPitch));
        }
        m_fDistance *= (float)pow(2.0f, fTimeStep * m_fSpeed * -0.5f);
        m_fSpeed = 0.0f;
        if (m_fClampDistance != 0.0f)
        {
            m_fDistance = max(m_fMinDistance, min(m_fDistance, m_fMaxDistance));
        }
        float fAmount = 1.0f - (float)pow(0.5f, fTimeStep * m_fSpring);
        Vector vTarget = m_pTarget->GetPosition() + m_vOffset;
        Vector vPosition = (1.0f - fAmount) * m_vPosition + fAmount * vTarget;
        qOrientation = YawPitchRoll(m_fYaw, m_fPitch, 0.0f);
        m_pObject->SetOrientation(normalize(slerp(m_pObject->GetOrientation(), qOrientation, fAmount)));
        m_pObject->SetPosition(vPosition + m_pObject->GetOrientation().zdir() * m_fDistance);
        m_vPosition = vPosition;
    }
    return 1;
}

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
    m_fOrbitSpeed = KINGDOM_CAMERA_MIN_ORBIT_SPEED;
    m_fOrbitDirection = 0.0f;
    m_nReserved248 = 0;
    m_vOrbitPosition = Vector(0.0f, 0.0f, 0.0f);
    m_nOrbitTarget = 0;
    Reset();
}

// PC 0x0041FF70
void CCameraKingdom::Reset()
{
    m_fLastLook = 0.0f;
    m_fLastTurn = 0.0f;
    m_fLook = 0.0f;
    m_fTurn = 0.0f;
    m_fFollowDelay = (float)g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.m_anOptions[INPUT_OPTION_CAMERA_DELAY];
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
    m_fOrbitSpeed = KINGDOM_CAMERA_MIN_ORBIT_SPEED;
    m_vOrbitPosition = Vector(0.0f, 0.0f, 0.0f);
}

// PC 0x00422AE0
CCameraKingdom::~CCameraKingdom()
{
    if (m_pTransitionManager != NULL)
    {
        m_pTransitionManager->CleanCameraPointer(BEHAVIOUR_TYPE_EXPLORE_CAMERA);
    }
}

// PC 0x004223B0
void CCameraKingdom::HandleInput(float fMoveX, float fMoveY, const CActionTrigger* pTrigger, float fTimeStep)
{
    if (g_pAppBase && g_pAppBase->GetGuiManager() && g_pAppBase->GetGuiManager()->AsWarriorsManager() && g_pAppBase->GetGuiManager()->AsWarriorsManager()->IsPanelOpen(PANEL_PAUSED))
    {
        return;
    }
    if (!m_pTarget || !m_pCamera)
    {
        return;
    }
    float fTurn = pTrigger[ACTION_CAMERA_TURN].m_fValue;
    float fLook = pTrigger[ACTION_CAMERA_LOOK].m_fValue;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (g_pAppBase->GetGamePaused())
    {
        fTurn *= KINGDOM_CAMERA_PAUSED_TURN;
    }
    m_fLastTurn = m_fTurn;
    m_fLastLook = m_fLook;
    m_fTurn = fTurn;
    m_fLook = fLook;
    KingdomHandleInputWasCalled = TRUE;
    if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP))
    {
        if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION) &&
            !g_pAppBase->GetGuiManager()->GetPanel(PANEL_STYLE_SELECT_QUICK) &&
            !g_pAppBase->GetGuiManager()->GetPanel(PANEL_MG_SPECIAL_SELECT))
        {
            CGuiManager::m_MouseInfo.HideMouseCursor();
        }
        if (WindowActive && RenderSystem::pCurDev->m_cPresent.Windowed)
        {
            SetCursorPos(RenderSystem::r_settings.m_nWidth / 2, RenderSystem::r_settings.m_nHeight / 2);
        }
    }
    CObjectId oidSelected = pPlayer->GetSelectedObjectId();
    if ((m_nOrbitTarget == 1 && oidSelected != CObjectId::INVALID_OID) || m_nOrbitTarget == 2)
    {
        if (fTurn == 0.0f && fLook == 0.0f && fMoveX == 0.0f && fMoveY == 0.0f)
        {
            CGameObject* pSelected = g_pAppBase->GetCampaign()->GetGameObject(oidSelected);
            if (pSelected || m_nOrbitTarget == 2)
            {
                Vector vCamera = pPlayer->m_cPositional.m_vPosition - m_pCamera->GetPosition();
                vCamera.m_fZ = 0.0f;
                vCamera.Normalize();
                Vector vTarget(0.0f, 0.0f, 0.0f);
                if (m_nOrbitTarget == 2)
                {
                    vTarget = ((CGameObject*)pPlayer)->GetOrientation();
                }
                else
                {
                    vTarget = pSelected->GetPosition() - pPlayer->m_cPositional.m_vPosition;
                }
                vTarget.m_fZ = 0.0f;
                vTarget.Normalize();
                float fCosine = vCamera.m_fX * vTarget.m_fX + vCamera.m_fY * vTarget.m_fY;
                float fLimit = 45.0f;
                if (m_nOrbitTarget == 2)
                {
                    fLimit = 30.0f;
                }
                float fSide = vTarget.m_fY * vCamera.m_fX - vCamera.m_fY * vTarget.m_fX;
                float fAngle = (float)acos(fCosine) * RAD_TO_DEG - m_fOrbitSpeed;
                if (fAngle > fLimit)
                {
                    if (fSide < 0.0f)
                    {
                        fTurn = 1.0f;
                    }
                    else
                    {
                        fTurn = -1.0f;
                    }
                }
                else if (m_fOrbitDirection * m_fOrbitSpeed > fAngle)
                {
                    if (fSide >= 0.0f)
                    {
                        fAngle *= -1.0f;
                    }
                    FinishOrbitCam(fAngle);
                }
            }
        }
        else
        {
            m_nOrbitTarget = 0;
        }
    }
    OrbitCam(fTurn, fLook);
    if (fMoveX == 0.0f && fMoveY == 0.0f)
    {
        m_bTargetMoving = FALSE;
        m_bTargetStrafing = FALSE;
    }
    else
    {
        m_bTargetMoving = TRUE;
        if (fMoveY != 0.0f)
        {
            m_bTargetStrafing = TRUE;
        }
        else
        {
            m_bTargetStrafing = FALSE;
        }
    }
}

// PC 0x004215A0
void CCameraKingdom::OrbitCam(float fTurn, float fLook)
{
    int bPanelOpen = g_pAppBase && g_pAppBase->GetGuiManager() && g_pAppBase->GetGuiManager()->AsWarriorsManager() &&
        (g_pAppBase->GetGuiManager()->AsWarriorsManager()->IsPanelOpen(PANEL_STYLE_SELECT_QUICK) ||
         g_pAppBase->GetGuiManager()->AsWarriorsManager()->IsPanelOpen(PANEL_HIDE_LOAD) ||
         g_pAppBase->GetGuiManager()->AsWarriorsManager()->IsPanelOpen(PANEL_HINT) ||
         g_pAppBase->GetGuiManager()->AsWarriorsManager()->IsPanelOpen(PANEL_CONFIRMATION));
    if (!g_pAppBase->GetCampaign()->GetPlayerCreature()->m_bRestoreCameraPending && (!g_pAppBase->GetGamePaused() || bPanelOpen))
    {
        if (m_fOrbitSpeed > KINGDOM_CAMERA_MIN_ORBIT_SPEED)
        {
            m_bOrbiting = TRUE;
            Quaternion qOrientation = YawPitchRoll(m_fOrbitDirection, 0.0f, 0.0f);
            Vector vOffset = qOrientation * yaxis * m_fDesiredDistance;
            Vector vPosition = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.m_vPosition - vOffset;
            vPosition.m_fZ = GetDesiredCameraHeight(vPosition, FALSE);
            m_vOrbitPosition = vPosition;
            m_fOrbitSpeed -= KINGDOM_CAMERA_ORBIT_STEP;
            if (m_fOrbitSpeed < KINGDOM_CAMERA_MIN_ORBIT_SPEED)
            {
                m_fOrbitSpeed = KINGDOM_CAMERA_MIN_ORBIT_SPEED;
            }
        }
        else
        {
            m_bOrbiting = FALSE;
        }
    }
    else
    {
        m_bOrbiting = TRUE;
        m_fOrbitDirection -= fTurn;
        if (m_fOrbitDirection > 180.0f)
        {
            m_fOrbitDirection -= 360.0f;
        }
        else if (m_fOrbitDirection < -180.0f)
        {
            m_fOrbitDirection += 360.0f;
        }
        Quaternion qOrientation = YawPitchRoll(m_fOrbitDirection, 0.0f, 0.0f);
        Vector vOffset = qOrientation * yaxis * m_fDesiredDistance;
        Vector vPosition = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.m_vPosition - vOffset;
        vPosition.m_fZ = GetDesiredCameraHeight(vPosition, FALSE);
        m_vOrbitPosition = vPosition;
        m_fOrbitSpeed += KINGDOM_CAMERA_ORBIT_STEP;
        if (m_fOrbitSpeed > KINGDOM_CAMERA_MAX_ORBIT_SPEED)
        {
            m_fOrbitSpeed = KINGDOM_CAMERA_MAX_ORBIT_SPEED;
        }
    }
}

// PC 0x00421AD0
void CCameraKingdom::FinishOrbitCam(float fDegrees)
{
    m_bOrbiting = TRUE;
    const Vector& vAxis = zaxis;
    Quaternion qTurn(vAxis, fDegrees);
    CAurObject* pCamera = m_pCamera;
    Vector vPosition = qTurn * (pCamera->GetPosition() - m_vTargetPosition) + m_vTargetPosition;
    vPosition.m_fZ = GetDesiredCameraHeight(vPosition, FALSE);
    m_vOrbitPosition = vPosition;
    m_fOrbitSpeed = KINGDOM_CAMERA_MIN_ORBIT_SPEED;
    m_fOrbitDirection = 0.0f;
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
            fTargetHeight = fHeight;
        }
        else if (!(m_vTargetPosition.m_fZ - m_fTargetHeight - m_fHeightOffset - m_fDesiredDistance > m_fGroundHeight))
        {
            fTargetHeight = m_fGroundHeight;
        }
    }
    else if (fHeight != CAMERA_GROUND_HEIGHT_INVALID)
    {
        if (fHeight - fTargetHeight > 1.0f)
        {
            fTargetHeight = fHeight;
        }
    }
    else if (fTargetHeight < m_fGroundHeight)
    {
        fTargetHeight = m_fGroundHeight;
    }
    return fTargetHeight;
}

void CCameraKingdom::Get2DDistance(Vector& vFrom, Vector& vTo)
{
    Vector vDifference = vFrom - vTo;
    vDifference.m_fZ = 0.0f;
    fastmag(vDifference);
}

// PC 0x004200E0
void CCameraKingdom::PointToTarget(float fTimeStep)
{
    if (m_pTarget != NULL && m_pCamera != NULL)
    {
        Vector vDirection = m_pCamera->GetPosition() - m_vTargetPosition;
        vDirection.Normalize();
        m_fYaw = Yaw(vDirection) + 180.0f;
        float fLastLook = m_fLastLook;
        float fTilt = (fLastLook + m_fLook) * 0.5f;
        fTilt *= 0.1f;
        if (m_fLook == 0.0f && m_fLastLook == 0.0f)
        {
            if (g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.GetLastUsedDevice())
            {
                if (m_fPitch < KINGDOM_CAMERA_MIN_PITCH)
                {
                    m_fPitch += g_pAppBase->GetFrameTime() * KINGDOM_CAMERA_PITCH_SPEED;
                    if (m_fPitch > KINGDOM_CAMERA_MIN_PITCH)
                    {
                        m_fPitch = KINGDOM_CAMERA_MIN_PITCH;
                    }
                }
                else if (m_fPitch > KINGDOM_CAMERA_MIN_PITCH)
                {
                    m_fPitch -= g_pAppBase->GetFrameTime() * KINGDOM_CAMERA_PITCH_SPEED;
                    if (m_fPitch < KINGDOM_CAMERA_MIN_PITCH)
                    {
                        m_fPitch = KINGDOM_CAMERA_MIN_PITCH;
                    }
                }
            }
        }
        else if (KingdomHandleInputWasCalled)
        {
            m_nReserved164 = 0;
            m_fPitch -= fTilt;
        }
        if (m_fPitch < KINGDOM_CAMERA_MIN_PITCH)
        {
            m_fPitch = KINGDOM_CAMERA_MIN_PITCH;
        }
        else if (m_fPitch > KINGDOM_CAMERA_MAX_PITCH)
        {
            m_fPitch = KINGDOM_CAMERA_MAX_PITCH;
        }
        KingdomHandleInputWasCalled = FALSE;
        Quaternion qCamera = YawPitchRoll(m_fYaw, m_fPitch, 0.0f);
        m_pCamera->SetOrientation(qCamera);
        m_pTarget->GetScene()->SetSceneFocus(m_pTarget->GetPosition());
    }
}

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

BOOL CCameraKingdom::HitCheckCreatures(Vector& vPosition, CWalkHitInfo* pHitInfo)
{
    return TRUE;
}

// PC 0x00420330
int CCameraKingdom::CameraHitCheck(Vector& vStart, Vector& vEnd, Vector& vHit)
{
    int nHit = CAMERA_HIT_NONE;
    int bPlaceablesClear = TRUE;
    Vector vPlaceableHit(0.0f, 0.0f, 0.0f);
    float fPlaceableDistance = FLT_MAX;
    Vector vCreatureHit(0.0f, 0.0f, 0.0f);
    int bRoomClear = TRUE;
    Vector vRoomHit(0.0f, 0.0f, 0.0f);
    float fRoomDistance = FLT_MAX;
    CWalkHitInfo cHitInfo;
    cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_LINE_OF_SIGHT;
    cHitInfo.m_bIgnoreHeight = FALSE;
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (pArea)
    {
        if (!pArea->NoPlaceablesOnLine(vStart, vEnd, m_fClipDistance, &cHitInfo, FALSE, CObjectId::INVALID_OID))
        {
            bPlaceablesClear = FALSE;
            vPlaceableHit = cHitInfo.m_vHitPosition;
        }
        CRoom* pRoom = pArea->GetRoom(vStart, NULL, NULL);
        if (pRoom)
        {
            CRoom** ppRooms = pRoom->GetListOfIntersectingRooms(vStart, vEnd);
            if (!pRoom->NoNonWalkPolysOnRoom(vStart, vEnd, min(vStart.m_fZ, vEnd.m_fZ) - 1.0f, max(vStart.m_fZ, vEnd.m_fZ) + 1.0f, m_fClipDistance, &cHitInfo))
            {
                bRoomClear = FALSE;
                float fDistance = fastmag(vStart - cHitInfo.m_vHitPosition);
                if (fDistance < fRoomDistance)
                {
                    fRoomDistance = fDistance;
                    vRoomHit = cHitInfo.m_vHitPosition;
                }
            }
            if (ppRooms)
            {
                for (int i = 0; ppRooms[i]; i++)
                {
                    if (!ppRooms[i]->NoNonWalkPolysOnRoom(vStart, vEnd, min(vStart.m_fZ, vEnd.m_fZ) - 1.0f, max(vStart.m_fZ, vEnd.m_fZ) + 1.0f, m_fClipDistance, &cHitInfo))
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
        }
        if (!bPlaceablesClear || !bRoomClear)
        {
            if (!bPlaceablesClear)
            {
                fPlaceableDistance = fastmag(vStart - vPlaceableHit);
            }
            if (!bRoomClear)
            {
                fRoomDistance = fastmag(vStart - vRoomHit);
            }
            if (fPlaceableDistance < FLT_MAX && fPlaceableDistance < fRoomDistance)
            {
                vHit = vPlaceableHit;
                nHit = CAMERA_HIT_PLACEABLE;
            }
            else if (FLT_MAX < fPlaceableDistance && FLT_MAX < fRoomDistance)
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

// PC 0x00420730
Vector CCameraKingdom::ClipCamera(Vector& vPosition)
{
    if (m_pTarget == NULL || m_pCamera == NULL)
    {
        return Vector(0.0f, 0.0f, 0.0f);
    }
    if (!m_bOrbiting && !m_bTargetMoving && fastmag(vPosition - m_pCamera->GetPosition()) < 0.000005)
    {
        return vPosition;
    }
    Vector vClipped;
    vClipped = vPosition;
    m_vCameraOffset = vPosition - m_vTargetPosition;
    m_bClipped = FALSE;
    m_fClipDistance = 0.1f;
    Vector vHit(0.0f, 0.0f, 0.0f);
    if (CameraHitCheck(m_vTargetPosition, vPosition, vHit))
    {
        float fDistance = fastmag(vHit - vPosition) + 0.1f;
        Vector vOffset = fDistance * fastnormalize(m_vCameraOffset);
        vClipped -= vOffset;
        m_bClipped = TRUE;
    }
    return vClipped;
}

// PC 0x00420910
float CCameraKingdom::GetDesiredCameraHeight(Vector vPosition, int bFollow)
{
    if (!bFollow || m_bFixedHeight)
    {
        float fHeight = GetCameraGroundHeight(m_pTarget->GetPosition());
        return fHeight + KINGDOM_CAMERA_MAX_HEIGHT;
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

// PC 0x00420A30
Vector CCameraKingdom::GetCameraPosition(Vector vPosition, int bInstant)
{
    Vector vCamera(0.0f, 0.0f, 0.0f);
    Vector vDirection = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.m_vOrientation;
    vDirection.Normalize();
    Vector vTarget = m_vTargetPosition;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer && pPlayer->GetStatus(STATUS_NEAR_WALL))
    {
        if (!equal(m_vReserved96, Vector(0.0f, 0.0f, 0.0f)))
        {
            vTarget = m_vReserved96;
        }
    }
    Vector vOffset;
    vOffset = vTarget - vPosition;
    vOffset.m_fZ = 0.0f;
    m_fDistance = fastmag(vOffset);
    m_fDistance = min(m_fDistance, m_fDesiredDistance * 2.0f);
    if (bInstant)
    {
        vCamera = vTarget - vDirection * m_fDesiredDistance;
    }
    else
    {
        vOffset.Normalize();
        vCamera = vTarget - vOffset * m_fDesiredDistance;
        fastmag(m_vLastTargetPosition - vTarget);
        float fDelay = KINGDOM_CAMERA_FOLLOW_DELAY - m_fFollowDelay;
        vCamera = vCamera - vDirection * fDelay;
        vOffset = vCamera - vTarget;
        if (fastmag(vOffset) > m_fDesiredDistance)
        {
            vOffset.Normalize();
            vCamera = vOffset * m_fDesiredDistance + vTarget;
        }
    }
    m_bClipped = FALSE;
    vCamera.m_fZ = GetDesiredCameraHeight(vCamera, TRUE);
    Vector vClipped;
    vClipped = ClipCamera(vCamera);
    if (m_bClipped && m_bTargetStrafing && m_fDesiredDistance - 0.05f < m_fDistance && fastmag(m_vLastTargetDirection - m_vTargetDirection) > 0.05f)
    {
        Vector vForward = m_pTarget->GetOrientation().ydir();
        vForward.Normalize();
        vCamera = vCamera - vForward;
        vCamera = ClipCamera(vCamera);
    }
    else
    {
        vCamera = vClipped;
    }
    float fGround = GetCameraGroundHeight(m_pTarget->GetPosition());
    vCamera.m_fZ = fGround + KINGDOM_CAMERA_MAX_HEIGHT;
    m_nReserved240 = 0;
    vCamera = ClipCamera(vCamera);
    m_fHeight = m_fGroundHeight - vCamera.m_fZ;
    return vCamera;
}

// PC 0x00420F60
int CCameraKingdom::Control(float fTimeStep)
{
    if (CAurBehavior::Control(fTimeStep))
    {
        if (!(fTimeStep < CAMERA_MAX_TIME_STEP))
        {
            fTimeStep = CAMERA_MAX_TIME_STEP;
        }
        m_vLastTargetPosition = m_vTargetPosition;
        Vector vHook;
        m_pTarget->GetPartPosition(CAMERA_HOOK, &vHook, NULL);
        m_vTargetPosition = vHook;
        if (m_vTargetPosition.m_fZ - m_pTarget->GetPosition().m_fZ > KINGDOM_CAMERA_MAX_HEIGHT && g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCombatState() != 0)
        {
            m_vTargetPosition.m_fZ = m_pTarget->GetPosition().m_fZ + KINGDOM_CAMERA_MAX_HEIGHT;
        }
        else
        {
            m_vTargetPosition.m_fZ += (m_fTargetHeight + m_fHeightOffset);
        }
        m_vLastTargetDirection = m_vTargetDirection;
        m_vTargetDirection = m_pTarget->GetOrientation().ydir();
        UpdateShake(fTimeStep);
        if (m_pTarget == NULL)
        {
            m_pCamera->SetBehavior(NULL, TRUE);
            return 1;
        }
        Vector vCamera = m_pCamera->GetPosition();
        Vector vPosition;
        if (m_bOrbiting)
        {
            vPosition = m_vOrbitPosition;
        }
        else
        {
            Vector vDesired;
            vDesired = GetCameraPosition(vCamera, FALSE);
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            BOOL bFocusMode = pPlayer->GetStatus(STATUS_FOCUS_MODE);
            if (bFocusMode == TRUE || bFocusMode)
            {
                vPosition = InterpolatePosition(fTimeStep, vDesired, 400.0f, ON_A_STICK_CAMERA_FOLLOW_SPEED);
            }
            else
            {
                vPosition = InterpolatePosition(fTimeStep, vDesired, 400.0f, ON_A_STICK_CAMERA_FOLLOW_SPEED);
            }
        }
        m_pCamera->SetPosition(vPosition);
        PointToTarget(fTimeStep);
    }
    return 1;
}

// PC 0x00422B90
void CCameraKingdom::Activate(CCameraParameters* pParameters, CAurObject* pCamera, CAurObject* pTarget, int bReset)
{
    if (bReset)
    {
        Reset();
    }
    RemoveDependency(m_pTarget);
    m_pCamera = pCamera;
    m_pTarget = pTarget;
    m_pObject = pCamera;
    AddDependency(m_pTarget);
    m_pParameters = pParameters;
    m_fMinDistance = pParameters->m_fMaxHeight;
    m_bFixedHeight = pParameters->m_bGroundFollow;
    m_fDesiredDistance = pParameters->m_fDistance;
    m_fDesiredHeight = pParameters->m_fHeight;
    m_fDesiredHeight = m_fDesiredHeight < KINGDOM_CAMERA_MAX_HEIGHT ? m_fDesiredHeight : KINGDOM_CAMERA_MAX_HEIGHT;
    m_fTargetHeight = pParameters->m_fTargetHeight;
    m_fHeightOffset = 0.0f;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer && pPlayer->m_nCombatState && !m_pTransitionManager->m_bInvulnerable)
    {
        m_fDesiredDistance = KINGDOM_CAMERA_COMBAT_DISTANCE;
        Vector vCamera = m_pCamera->GetPosition();
        m_fDesiredHeight = m_pCamera->GetPosition().m_fZ - GetCameraGroundHeight(vCamera);
        if (pPlayer->GetStatus(STATUS_EVASION, 1))
        {
            m_fDesiredHeight = min(2.5f, m_fDesiredHeight);
        }
        m_fDesiredHeight = max(1.5f, m_fDesiredHeight);
        m_fDesiredHeight = m_fDesiredHeight < KINGDOM_CAMERA_MAX_HEIGHT ? m_fDesiredHeight : KINGDOM_CAMERA_MAX_HEIGHT;
    }
    Vector vHook(0.0f, 0.0f, 0.0f);
    m_pTarget->GetPartPosition(CAMERA_HOOK, &vHook, NULL);
    m_vTargetPosition = vHook;
    m_vTargetPosition.m_fZ += m_fTargetHeight + m_fHeightOffset;
}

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

void CCameraTrackFollower::Reset()
{
    m_pTrack = NULL;
    m_pParameters = NULL;
    m_fDistance = 0.0f;
    m_fTargetHeight = 0.0f;
    m_fPitch = 0.0f;
    m_fYaw = 0.0f;
    m_fTimeStep = 0.0f;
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
        if (m_pTrack->m_bStationary == 1)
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

// PC 0x0041EC40
void CCameraTrackFollower::GetCameraPointOnTrack(Vector* pPosition)
{
    Vector vCamera;
    Vector vCameraOnLine;
    Vector vToTarget;
    Vector vTargetOnLine;
    float fMinDistance = m_pTrack->m_fTargetDistance;
    *pPosition = m_pCamera->GetPosition();
    vCamera = *pPosition - m_pTrack->m_vPathOffset;
    m_pTrack->ProjectPointToTrackLine(m_vTargetPosition, vTargetOnLine);
    m_pTrack->ProjectPointToTrackLine(vCamera, vCameraOnLine);
    vToTarget = vTargetOnLine - vCameraOnLine;
    m_fDistance = magnitude(vToTarget);
    vToTarget /= m_fDistance;
    if (m_fDistance != fMinDistance)
    {
        vCameraOnLine = vTargetOnLine - vToTarget * fMinDistance;
        m_pTrack->ProjectPointToTrackLine(vCameraOnLine, vCamera);
        m_pTrack->ProjectPointToCurve(vCamera, vCameraOnLine, FALSE);
        *pPosition = vCamera + m_pTrack->m_vPathOffset;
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
        if (m_pTrack->m_bStationary == 0)
        {
            Vector vPosition;
            GetCameraPointOnTrack(&vPosition);
            m_pCamera->SetPosition(vPosition);
        }
        if (m_pTrack->m_nTargetType)
        {
            m_pTrack->ProjectPointToCurve(m_vTargetPosition, vProjected, FALSE);
            m_vTargetPosition = vProjected;
        }
        PointToTarget();
    }
    return TRUE;
}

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

// PC 0x0041EF40
void CCameraFirstPerson::HandleInput(float fMoveX, float fMoveY, float fTurn, float fLook, float fTimeStep)
{
    CGuiManager::m_MouseInfo.HideMouseCursor();
    if (WindowActive && RenderSystem::pCurDev->m_cPresent.Windowed)
    {
        SetCursorPos(RenderSystem::r_settings.m_nWidth / 2, RenderSystem::r_settings.m_nHeight / 2);
    }
    float fPitchChange = (fLook + m_fLastLook) / 2.0f;
    fPitchChange /= 3.0f;
    if (fPitchChange < -FIRST_PERSON_CAMERA_MAX_TURN)
    {
        fPitchChange = -FIRST_PERSON_CAMERA_MAX_TURN;
    }
    else if (fPitchChange > FIRST_PERSON_CAMERA_MAX_TURN)
    {
        fPitchChange = FIRST_PERSON_CAMERA_MAX_TURN;
    }
    float fYawChange = (fTurn + m_fLastTurn) / 2.0f;
    fYawChange /= 3.0f;
    if (fYawChange < -FIRST_PERSON_CAMERA_MAX_TURN)
    {
        fYawChange = -FIRST_PERSON_CAMERA_MAX_TURN;
    }
    else if (fYawChange > FIRST_PERSON_CAMERA_MAX_TURN)
    {
        fYawChange = FIRST_PERSON_CAMERA_MAX_TURN;
    }
    m_fLastLook = fLook;
    m_fLastTurn = fTurn;
    m_fYaw -= fYawChange;
    if (m_fYaw >= 180.0f)
    {
        m_fYaw -= 360.0f;
    }
    else if (m_fYaw <= -180.0f)
    {
        m_fYaw += 360.0f;
    }
    m_fPitch -= fPitchChange;
    if (m_fPitch < FIRST_PERSON_CAMERA_MIN_PITCH)
    {
        m_fPitch = FIRST_PERSON_CAMERA_MIN_PITCH;
    }
    else if (m_fPitch > FIRST_PERSON_CAMERA_MAX_PITCH)
    {
        m_fPitch = FIRST_PERSON_CAMERA_MAX_PITCH;
    }
    Quaternion qOrientation = YawPitchRoll(m_fYaw, m_fPitch, 0.0f);
    Vector vDirection = qOrientation * -zaxis;
    g_pAppBase->GetCampaign()->GetPlayerCreature()->SetOrientation(vDirection, TRUE, FALSE, 360.0f);
    g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCGameObject_Positional()->SetOrientation(vDirection);
    m_pCamera->SetOrientation(YawPitchRoll(m_fYaw, m_fPitch, 0.0f));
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

// PC 0x0041F450
void CCameraFirstPerson::Deactivate()
{
    g_pAppBase->GetCampaign()->GetPlayerCreature();
    m_pTarget->AttachToScene(g_pScene, 0);
    if (m_pTransitionManager->GetCameraType() == BEHAVIOUR_TYPE_EXPLORE_CAMERA)
    {
        Quaternion qOrientation = YawPitchRoll(m_fYaw, m_fPitch, 0.0f);
        Vector vDirection = qOrientation * zaxis;
        g_pAppBase->GetCampaign()->GetPlayerCreature()->SetOrientation(vDirection, TRUE, FALSE, 360.0f);
        ((CGameObject*)g_pAppBase->GetCampaign()->GetPlayerCreature())->SetOrientation(vDirection);
    }
    else if (m_pTransitionManager->GetCameraType() == BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA)
    {
        Quaternion qOrientation = YawPitchRoll(m_fYaw, m_fPitch, 0.0f);
        Vector vDirection = qOrientation * -zaxis;
        g_pAppBase->GetCampaign()->GetPlayerCreature()->SetOrientation(vDirection, TRUE, FALSE, 360.0f);
        ((CGameObject*)g_pAppBase->GetCampaign()->GetPlayerCreature())->SetOrientation(vDirection);
    }
    m_bActive = FALSE;
}

float CCameraFirstPerson::GetPitch(float fTimeStep, float fLook, float fPitch)
{
    fPitch += fLook * -ON_A_STICK_CAMERA_INPUT_SCALE * fTimeStep;
    if (fPitch < FIRST_PERSON_CAMERA_MIN_PITCH)
    {
        fPitch = FIRST_PERSON_CAMERA_MIN_PITCH;
    }
    else if (fPitch > FIRST_PERSON_CAMERA_MAX_PITCH)
    {
        fPitch = FIRST_PERSON_CAMERA_MAX_PITCH;
    }
    return fPitch;
}

float CCameraFirstPerson::GetYaw(float fTimeStep, float fTurn, float fYaw)
{
    fYaw += fTurn * -ON_A_STICK_CAMERA_INPUT_SCALE * fTimeStep;
    if (fYaw >= 180.0f)
    {
        fYaw -= 360.0f;
    }
    else if (fYaw <= -180.0f)
    {
        fYaw += 360.0f;
    }
    return fYaw;
}

// PC 0x004230D0
CCameraTransition::CCameraTransition(CAurObject* pCamera, CAurObject* pTarget)
    : CBehaviourCamera(pCamera)
{
    m_pTarget = pTarget;
    m_pCamera = pCamera;
    m_pParameters = NULL;
    m_bActive = FALSE;
    m_nReserved84 = 0;
    m_fElapsed = 0.0f;
    m_bToHeadCam = FALSE;
    m_bFadeTarget = FALSE;
    m_pTrack = NULL;
    m_fYaw = 0.0f;
    m_fPitch = 0.0f;
    m_nBlendType = CAMERA_BLEND_SINE;
    m_fDuration = CAMERA_TRANSITION_TIME;
    m_vPosition = Vector(0.0f, 0.0f, 0.0f);
}

// PC 0x00423240
CCameraTransition::~CCameraTransition()
{
    if (m_pTransitionManager != NULL)
    {
        m_pTransitionManager->CleanCameraPointer(BEHAVIOUR_TYPE_ORBIT_CAMERA);
    }
}

// PC 0x004232F0
void CCameraTransition::Activate(Vector vPosition, CCameraParameters* pParameters, Vector& vTargetPosition, CAurObject* pCamera, CAurObject* pTarget)
{
    m_pTarget = pTarget;
    m_pCamera = pCamera;
    m_pObject = pCamera;
    if (!pParameters || fastmag(m_pCamera->GetPosition() - vPosition) < 0.0001f)
    {
        m_pCamera->SetPosition(vPosition);
        Deactivate();
        return;
    }
    m_pParameters = pParameters;
    m_vPosition = vPosition;
    m_fTargetHeight = pParameters->m_fTargetHeight;
    if (m_bFadeTarget)
    {
        m_pTrack = NULL;
    }
    else
    {
        m_pTrack = pParameters->m_pBezierTrack;
    }
    if (pParameters->m_fTransitionTime > 0.0f && !m_bFadeTarget &&
        (m_pTransitionManager->m_nCameraType == BEHAVIOUR_TYPE_EXPLORE_CAMERA || m_pTransitionManager->m_nCameraType == BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA))
    {
        m_nBlendType = pParameters->m_nBlendType;
        m_fDuration = pParameters->m_fTransitionTime;
    }
    else
    {
        if (m_pTransitionManager->m_nCameraType == BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA || m_pTransitionManager->m_nPreviousCameraType == BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA)
        {
            m_nBlendType = CAMERA_BLEND_SINE;
            m_fDuration = CAMERA_TRANSITION_TIME;
        }
        else if (m_pTransitionManager->m_nCameraType == BEHAVIOUR_TYPE_COMBAT_CAMERA || m_pTransitionManager->m_nPreviousCameraType == BEHAVIOUR_TYPE_COMBAT_CAMERA)
        {
            m_nBlendType = CAMERA_BLEND_SINE;
            m_fDuration = CAMERA_COMBAT_TRANSITION_TIME;
        }
        else
        {
            m_nBlendType = CAMERA_BLEND_SINE;
            m_fDuration = CAMERA_TRANSITION_TIME;
        }
    }
    if (m_pTrack)
    {
        m_vPosition = m_pTrack->m_vPathOffset + m_vPosition;
    }
    if (m_fDuration > 0.0f)
    {
        Vector vTarget(0.0f, 0.0f, 0.0f);
        if (m_pTarget)
        {
            m_pTarget->GetPartPosition(CAMERA_HOOK, &vTarget, NULL);
            vTarget.m_fZ += m_fTargetHeight;
        }
        else
        {
            vTarget = vTargetPosition;
        }
        m_vTargetPosition = vTarget;
        m_vMove = m_vPosition - m_pCamera->GetPosition();
        m_vTargetMove = Vector(0.0f, 0.0f, 0.0f);
        if (m_pTrack && m_pTrack->m_nTargetType)
        {
            m_pTrack->ProjectPointToCurve(m_vTargetPosition, m_vTargetMove, FALSE);
            m_vTargetMove = m_vTargetMove - m_vTargetPosition;
        }
        else
        {
            m_vTargetMove = m_vTargetPosition - vTargetPosition;
        }
        m_fElapsed = 0.0f;
        m_bActive = TRUE;
    }
    else
    {
        m_pCamera->SetPosition(vPosition);
        Deactivate();
    }
}

// PC 0x0041F830
void CCameraTransition::Deactivate()
{
    m_bActive = FALSE;
    m_bToHeadCam = FALSE;
    m_bFadeTarget = FALSE;
}

// PC 0x00421EC0
int CCameraTransition::Control(float fTimeStep)
{
    if ((!g_pAppBase->GetGamePaused() && !g_pAppBase->GetPauseRequested()) || g_pAppBase->m_bCombatPaused)
    {
        CGuiManager::m_MouseInfo.HideMouseCursor();
        if (WindowActive && RenderSystem::pCurDev->m_cPresent.Windowed)
        {
            SetCursorPos(RenderSystem::r_settings.m_nWidth / 2, RenderSystem::r_settings.m_nHeight / 2);
        }
    }
    if (!m_pParameters)
    {
        return FALSE;
    }
    Vector vTrack(0.0f, 0.0f, 0.0f);
    Vector vTarget(0.0f, 0.0f, 0.0f);
    if (m_pTarget)
    {
        m_pTarget->GetPartPosition(CAMERA_HOOK, &vTarget, NULL);
        vTarget.m_fZ += m_fTargetHeight;
    }
    else
    {
        vTarget = m_vTargetPosition;
    }
    if (m_bFadeTarget)
    {
        Vector vFlatTarget = vTarget;
        Vector vCamera = m_pCamera->GetPosition();
        vFlatTarget.m_fZ = 0.0f;
        vCamera.m_fZ = 0.0f;
        float fDistance = fastmag(vFlatTarget - vCamera);
        if (m_pTarget && fDistance < 1.0f && m_pTarget->GetModAlpha() > 0.0f)
        {
            m_pTarget->SetModAlpha(0.0f);
        }
    }
    if (m_bActive && m_fDuration > 0.0f)
    {
        float fBlend = GetBlendFactor(fTimeStep);
        Vector vPosition;
        if (m_pTrack && m_pTrack->m_bStationary == 1)
        {
            vPosition = m_pCamera->GetPosition() + m_vMove * fBlend;
        }
        else
        {
            Vector vChange(0.0f, 0.0f, 0.0f);
            if (!m_pTrack)
            {
                vChange = vTarget;
                vChange = vChange - m_vTargetPosition;
            }
            vPosition = (vChange + m_vMove) * fBlend + m_pCamera->GetPosition();
        }
        if (m_fElapsed >= m_fDuration)
        {
            if (m_pTrack && m_pTrack->m_bStationary == 0)
            {
                m_pCamera->SetPosition(vPosition);
            }
            else
            {
                m_pCamera->SetPosition(m_vPosition);
            }
        }
        else
        {
            m_pCamera->SetPosition(vPosition);
        }
        if (m_pTrack && m_pTrack->m_nTargetType)
        {
            Vector vPoint = vTarget;
            vPoint.m_fZ += m_fTargetHeight;
            m_pTrack->ProjectPointToCurve(vPoint, vTrack, FALSE);
            vPoint = vTrack - m_vTargetPosition;
            m_vTargetPosition = m_vTargetPosition + vPoint + m_vTargetMove * fBlend;
        }
        else
        {
            m_vTargetPosition = vTarget;
            m_vTargetPosition.m_fZ += m_fTargetHeight;
        }
        PointToTarget(fTimeStep);
        Vector vPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.m_vPosition;
        Vector vCamera = m_pCamera->GetPosition();
        float fDistance = fastmag(vPlayer - vCamera);
        if (m_fElapsed >= m_fDuration || fDistance > CAMERA_TRANSITION_MAX_DISTANCE)
        {
            Deactivate();
        }
    }
    return TRUE;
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

// PC 0x00421350
void CCameraTransition::PointToTarget(float fTimeStep)
{
    if (m_pCamera == NULL || m_bToHeadCam)
    {
        if (m_bToHeadCam && m_pCamera != NULL)
        {
            m_pCamera->SetOrientation(YawPitchRoll(Yaw(g_pAppBase->GetCampaign()->GetPlayerCreature()->CPlayerCreature::GetCGameObject_Positional()->m_vOrientation), 90.0f, 0.0f));
        }
        return;
    }
    Vector vDirection = m_vTargetPosition - m_pCamera->GetPosition();
    vDirection.Normalize();
    Quaternion qLook = CAurCamera::GetLookAtOrientation(vDirection, zaxis);
    Quaternion qCamera = slerp(m_pObject->GetOrientation(), qLook, 1.0f - (float)pow(0.5f, fTimeStep * 1000.0f));
    m_pCamera->SetOrientation(qCamera);
    if (m_pTarget != NULL && m_pTarget->GetScene() != NULL)
    {
        m_pTarget->GetScene()->SetSceneFocus(m_pTarget->GetPosition());
    }
    else
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        m_pObject->GetScene()->SetSceneFocus(pPlayer->CPlayerCreature::GetCGameObject_Positional()->m_vPosition);
    }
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

// PC 0x0041FA50
void CFlyCamera::HandleInput(float fMoveForward, float fMoveSide, float fTurn, float fLook, float fTimeStep)
{
    if (!m_pTarget || !m_pCamera)
    {
        return;
    }
    if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP))
    {
        CGuiManager::m_MouseInfo.HideMouseCursor();
        if (WindowActive && RenderSystem::pCurDev->m_cPresent.Windowed)
        {
            SetCursorPos(RenderSystem::r_settings.m_nWidth / 2, RenderSystem::r_settings.m_nHeight / 2);
        }
    }
    Quaternion qCamera = m_pCamera->GetOrientation();
    Vector vRight = qCamera.xdir();
    Vector vForward = qCamera.ydir();
    if (fabs(vRight.m_fZ) > 0.7f)
    {
        Vector vUp = qCamera.zdir();
        if (vUp.m_fZ >= 0.0f)
        {
            vRight = normalize(cross(vForward, zaxis));
        }
        else
        {
            vRight = normalize(cross(vForward, -zaxis));
        }
    }
    else
    {
        vRight = normalize(Vector(vRight.m_fX, vRight.m_fY, 0.0f));
    }
    Vector vLevel = cross(zaxis, vRight);
    m_fPitch = atan2(vForward.m_fZ, vForward * vLevel) * RAD_TO_DEG;
    m_fYaw = atan2(vRight.m_fY, vRight.m_fX) * RAD_TO_DEG;
    Vector vPosition = m_pCamera->GetPosition();
    Vector vDirection(-sin(DegToRad(m_fYaw)), cos(DegToRad(m_fYaw)), 0.0f);
    if (m_bMoveVertical)
    {
        vPosition.m_fZ -= fMoveForward * fTimeStep * FLY_CAMERA_SPEED;
    }
    else
    {
        vPosition += qCamera.getmatrix() * Vector(0.0f, 0.0f, fMoveForward * fTimeStep * FLY_CAMERA_SPEED);
    }
    vPosition += cross(vDirection, Vector(0.0f, 0.0f, fMoveSide * fTimeStep * FLY_CAMERA_SPEED));
    if (g_KeyState[DIK_C])
    {
        vPosition.m_fZ -= 0.5f;
    }
    else if (g_KeyState[DIK_B])
    {
        vPosition.m_fZ += 0.5f;
    }
    m_pCamera->SetPosition(vPosition);
    m_fPitch -= fLook * fTimeStep * 360.0f;
    m_fYaw -= fTurn * fTimeStep * 360.0f;
    m_fPitch = m_fPitch < 0.0f ? 0.0f : (m_fPitch > FIRST_PERSON_CAMERA_MAX_PITCH ? FIRST_PERSON_CAMERA_MAX_PITCH : m_fPitch);
    m_pCamera->SetOrientation(YawPitchRoll(m_fYaw, m_fPitch, 0.0f));
}

void CFlyCamera::Activate(float fYaw, float fPitch)
{
    m_fYaw = fYaw;
    m_fPitch = fPitch;
}

#pragma optimize("s", on)

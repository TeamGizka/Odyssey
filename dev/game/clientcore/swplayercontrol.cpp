#include "swplayercontrol.h"
#include "aurcamera.h"
#include "serverexoapp.h"
#include <float.h>
#include <math.h>
#include "appmanager.h"
#include "clientexoapp.h"
#include "nwcarea.h"
#include "nwcmodule.h"
#include "swguiabilitieschargen.h"
#include "swminigame.h"
#include "nwccreature.h"
#include "nwrules.h"
#include "nwccreaturestats.h"
#include "nwfeat.h"

const int CSWPlayerControl::SWDRIVE_FORWARD = 1;
const int CSWPlayerControl::SWDRIVE_BACKWARD = 2;
const int CSWPlayerControl::SWDRIVE_STRAFELEFT = 16;
const int CSWPlayerControl::SWDRIVE_STRAFERIGHT = 32;
const int CSWPlayerControl::SWDRIVE_TURN = 256;
const int CSWPlayerControl::SWDRIVE_UP = 4096;
const int CSWPlayerControl::SWDRIVE_DOWN = 8192;

float fCombatTurnSpeed = 900.0f;

BOOL g_bShowDrivingSpeed = FALSE;

int turbo = 0;
float turbospeed = 15.0f;
// PC 0x006CEAA0 GOG 0x006CE7A0 Xbox 0x0008EDB0
int CSWPlayerControl::Initialize()
{
    m_oidPlayer = OBJECT_INVALID;
    m_pCamera = NULL;
    m_bEnabled = FALSE;
    return 0;
}
// PC 0x006CEAB0 GOG 0x006CE7B0 Xbox 0x0008EDC0
void CSWPlayerControl::SetEnabled(BOOL bEnabled)
{
    m_bEnabled = bEnabled;
    if (m_oidPlayer != OBJECT_INVALID)
    {
        CSWCCreature* pCreature =
            g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
                m_oidPlayer);
        if (pCreature != NULL)
        {
            if (m_bEnabled)
            {
                pCreature->SwitchMode(CSWCCreature::MODE_SWDRIVE);
            }
            else
            {
                pCreature->SwitchMode(CSWCCreature::MODE_DEFAULT);
            }
        }
    }
}
// PC 0x006CEB10 GOG 0x006CE810 Xbox 0x0008EE20
void CSWPlayerControl::SetPlayer(OBJECT_ID oidPlayer)
{
    CClientExoApp* pClientExoApp;
    if (m_oidPlayer != OBJECT_INVALID)
    {
        pClientExoApp = g_pAppManager->GetClientExoApp();
        CSWCCreature* pCreature =
            pClientExoApp->GetCreatureByGameObjectID(m_oidPlayer);
        if (pCreature != NULL)
        {
            pCreature->SwitchMode(CSWCCreature::MODE_DEFAULT);
        }
    }
    m_oidPlayer = oidPlayer;
    if (oidPlayer != OBJECT_INVALID && m_bEnabled)
    {
        pClientExoApp = g_pAppManager->GetClientExoApp();
        CSWCCreature* pCreature =
            pClientExoApp->GetCreatureByGameObjectID(oidPlayer);
        if (pCreature != NULL)
        {
            pCreature->SwitchMode(CSWCCreature::MODE_SWDRIVE);
        }
    }
}
// PC 0x006CEB80 GOG 0x006CE880 Xbox 0x0008EE90
int CSWPlayerControl::SetCamera(CAurCamera* pCamera)
{
    m_pCamera = pCamera;
    return (int)pCamera;
}

#define SWPLAYERCONTROL_DEFAULT_ACCELERATION 20.0f

// Dead code: not in the PC executable
float CSWPlayerControlCamRelative::GetAcceleration()
{
    if (GetPlayer() != NULL)
    {
        return GetPlayer()->GetDriveAcceleration();
    }
    return SWPLAYERCONTROL_DEFAULT_ACCELERATION;
}

// Dead code: not in the PC executable
void CSWPlayerControlCamRelative::SetAcceleration(float fAcceleration)
{
    if (GetPlayer() != NULL)
    {
        GetPlayer()->m_pAppearance->m_fDriveAcceleration = fAcceleration;
    }
}
// PC 0x006CEB90 GOG 0x006CE890 Xbox 0x0008EEA0
void CSWPlayerControlCamRelative::Init()
{
    m_fTurnRate = 480.0f;
#ifdef _XBOX
    CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
    int nRow = pModule->GetArea()->m_nCameraStyle;
#else
    CSWCArea* pArea = g_pAppManager->GetClientExoApp()->GetModule()->m_pArea;
    int nRow = pArea->m_nCameraStyle;
#endif
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    EXOXBOXASSERT(p2DArrays->m_pCameraStyle);
    C2DA* pTable = p2DArrays->m_pCameraStyle;
    {
        CExoString sColumn("MaxTurnRate");
        pTable->GetFLOATEntry(nRow, sColumn, &m_fMaxTurnRate);
    }
    {
        CExoString sColumn("MinTurnRate");
        pTable->GetFLOATEntry(nRow, sColumn, &m_fMinTurnRate);
    }
    m_vFacing = Vector();
#ifndef _XBOX
    m_integrator.m_fMaximumVelocity = g_pAppManager->GetClientExoApp()->GetClientOptions()->GetCameraKeyboardDPS();
    m_integrator.m_fMaximumAcceleration =
        g_pAppManager->GetClientExoApp()->GetClientOptions()
            ->GetCameraKeyboardAcceleration();
    float fDeceleration =
        g_pAppManager->GetClientExoApp()->GetClientOptions()
            ->GetCameraKeyboardDeceleration();
    m_integrator.m_fMaximumDeceleration = fDeceleration;
#endif
}
// PC 0x006CECE0 GOG 0x006CE9E0 Xbox 0x0008EF70
float CSWPlayerControlCamRelative::GetMaxSpeed()
{
    if (turbo ||
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCheatFlags)
    {
        return turbospeed;
    }

    if (GetPlayer() != NULL)
    {
        g_pAppManager->GetClientExoApp()->GetSWParty();
        CSWCCreature* pCreature = GetPlayer();
        if (pCreature->m_bRunning &&
            !GetPlayer()->GetStats()->HasFeat(CSWFeat::FEAT_STEALTH_RUN))
        {
            pCreature = GetPlayer();
            return pCreature->m_pAppearance->m_fDriveAnimWalk;
        }
        pCreature = GetPlayer();
        return pCreature->m_pAppearance->m_fDriveMaxSpeed;
    }
    return 6.0f;
}

#ifndef _XBOX
// Dead code: not in the PC executable
void CSWPlayerControlCamRelative::SetTurnVelocity(float fVelocity)
{
    m_integrator.SetVelocity(fVelocity);
}
#endif
// PC 0x006CEDB0 GOG 0x006CEAB0 Xbox 0x0008F040
void CSWPlayerControlCamRelative::ResetDriveAcceleration()
{
    m_stateB.m_vRate = Vector();
    m_stateB.m_vValue = Vector();
    m_stateA.m_vRate = Vector();
    m_stateA.m_vValue = Vector();
    m_vTarget = Vector();
    m_vFacing = Vector();
}

// Dead code: not in the PC executable
CSWPlayerControl::CSWPlayerControl()
{
    m_oidPlayer = OBJECT_INVALID;
    m_pCamera = NULL;
    m_bEnabled = FALSE;
}

// Dead code: not in the PC executable
CSWPlayerControl::CSWPlayerControl(OBJECT_ID oidPlayer, CAurCamera* pCamera)
{
    m_oidPlayer = OBJECT_INVALID;
    m_pCamera = NULL;
    m_bEnabled = FALSE;
    SetPlayer(oidPlayer);
    m_pCamera = pCamera;
}

// Dead code: not in the PC executable
CSWPlayerControlCamRelative::CSWPlayerControlCamRelative()
{
    Init();
}
// PC 0x006CEF70 GOG 0x006CEC70 Xbox 0x0008F1E0
CSWPlayerControlCamRelative::CSWPlayerControlCamRelative(
    OBJECT_ID oidPlayer, CAurCamera* pCamera)
    : CSWPlayerControl(oidPlayer, pCamera)
{
    Init();
}
// PC 0x006CF060 GOG 0x006CED60 Xbox 0x0008F330
inline Vector CSWPlayerControlCamRelative::GetAcceleration(
    CSWMGPhysicsState& state, const Vector& vTarget)
{
    float fAcceleration;
    if (GetPlayer() != NULL)
    {
        CSWCCreature* pCreature = GetPlayer();
        fAcceleration = pCreature->GetDriveAcceleration();
    }
    else
    {
        fAcceleration = 25.0f;
    }
    float fMaxSpeed = GetMaxSpeed();
    if (fMaxSpeed <= 1.8f)
    {
        fAcceleration = fAcceleration * fMaxSpeed * 0.55555558f;
    }
    float fDrag = fAcceleration / fMaxSpeed;
    return fAcceleration * vTarget - fDrag * state.m_vValue;
}
// PC 0x006CF130 GOG 0x006CEE30 Xbox 0x0008F420
int CSWPlayerControlCamRelative::Control(float fTimeStep)
{
    float fTime = 1.0f < fTimeStep ? 1.0f : fTimeStep;
#ifdef _XBOX
    if (m_oidPlayer != OBJECT_INVALID && m_pCamera != NULL &&
        g_pAppManager->m_pServerExoApp != NULL)
#else
    if (m_oidPlayer != OBJECT_INVALID && m_pCamera != NULL &&
        g_pAppManager->GetServerExoApp() != NULL)
#endif
    {
        CSWCCreature* pPlayer = GetPlayer();
        CSWSCreature* pServerPlayer = pPlayer->GetServerCreature();
        if (pServerPlayer == NULL)
            return 0;
        if (pPlayer == NULL)
            return 0;
        if (pServerPlayer->GetDead())
            return 0;
        if (pServerPlayer->GetIsPCDying())
            return 0;
        if (pServerPlayer->GetDeadTemp())
            return 0;
        {
#ifndef _XBOX
            CClientOptions* pOptions = g_pAppManager->GetClientExoApp()->GetClientOptions();
            if (pOptions->m_nCameraMode ==
                CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED)
            {
                float fTurn = m_integrator.Update(
                    Vector(0.0f, pPlayer->m_fFreeLookTurn, 0.0f),
                    fTime, TRUE, FALSE, FALSE, FALSE).m_vRate.m_fY;
                pPlayer->m_fFreeLookTurn = 0.0f;
                Quaternion qOrientation = pointto(pPlayer->m_vOrientation);
                qOrientation = YawPitchRoll(Yaw(qOrientation) + fTurn,
                                           Pitch(qOrientation), Roll(qOrientation));
                pPlayer->SetOrientation(qOrientation.zdir());
                pServerPlayer->SetOrientation(qOrientation.zdir());
            }
#endif

#ifdef _XBOX
            float fLeftRight = m_fLeftRight;
            float fUpDown = m_fUpDown;
            Vector vInput(-fLeftRight, fUpDown, 0.0f);
#else
            Vector vInput(-m_fLeftRight, m_fUpDown, 0.0f);
#endif
            if (vInput.m_fX != 0.0f && vInput.m_fY != 0.0f)
                vInput.Normalize();
#ifndef _XBOX
            if (m_bPlayerWalking)
                vInput *= 0.5f;
#endif

            Vector vCameraDirection = m_pCamera->GetOrientation().zdir();
            vCameraDirection.m_fZ = 0.0f;
            if (vCameraDirection.m_fX != 0.0f && vCameraDirection.m_fY != 0.0f)
                vCameraDirection.Normalize();
            Quaternion qCamera = YawPitchRoll(Yaw(vCameraDirection), 0.0f, 0.0f);
            unsigned char bStopped = vInput.IsZero();
            pPlayer->m_fDriveTurnAngle = 0.0f;
#ifdef _XBOX
            if (GetEnabled() && !bStopped)
#else
            if (m_bEnabled && !bStopped)
#endif
            {
                Vector vDirection = qCamera * vInput;
                pointto(vDirection);
                float fYaw = Yaw(vDirection);
                float fCurrentYaw = Yaw(pPlayer->m_vOrientation);
                if (fCurrentYaw < 0.0f)
                    fCurrentYaw += 360.0f;
                float fDesiredYaw = (fYaw < 0.0f) ? (fYaw + 360.0f) : fYaw;

                float fDifference;
                if (fDesiredYaw > fCurrentYaw)
                {
                    fDifference = fDesiredYaw - fCurrentYaw;
                    if (fDifference <= 180.0f)
                        m_fTurnDirection = 1.0f;
                    else
                        m_fTurnDirection = -1.0f;
                }
                else
                {
                    fDifference = fCurrentYaw - fDesiredYaw;
                    if (fDifference <= 180.0f)
                        m_fTurnDirection = -1.0f;
                    else
                        m_fTurnDirection = 1.0f;
                }
                if (fDifference > 180.0f)
                    fDifference = 360.0f - fDifference;
                pPlayer->m_fDriveTurnAngle = fDifference * m_fTurnDirection;
                if (fabs(fDifference) > SWPLAYERCONTROL_TURN_EPSILON &&
                    fabs(pPlayer->GetSWAnimationSpeed()) > SWPLAYERCONTROL_TURN_EPSILON)
                {
                    float fSpeed = magnitude(m_stateB.m_vValue);
                    float fScale = 1.0f - fSpeed / GetMaxSpeed();
#ifdef _XBOX
                    float fTurnRate = m_fMinTurnRate +
                        (m_fMaxTurnRate - m_fMinTurnRate) * fScale;
                    float fTurn = fTurnRate * fTime * m_fTurnDirection;
#else
                    float fTurn = (m_fMinTurnRate +
                        (m_fMaxTurnRate - m_fMinTurnRate) * fScale) *
                        fTime * m_fTurnDirection;
#endif
                    if (fTurn > fDifference)
                        fTurn = fDifference;
                    else if (fTurn < -fDifference)
                        fTurn = -fDifference;
                    Quaternion qTurn = YawPitchRoll(fTurn, 0.0f, 0.0f);
                    vDirection = normalize(qTurn * pPlayer->m_vOrientation);
                    if (pServerPlayer->m_nAIState & CSWSCreature::AI_STATE_CAN_MOVE)
                    {
                        pPlayer->SetOrientation(vDirection);
                        pPlayer->SetDesiredWalkOrientation(vDirection);
                    }
                    m_vFacing = vDirection;
                }
            }

            float fAnimationSpeed = 0.0f;
            if (bStopped &&
                (m_stateB.m_vValue.m_fX != 0.0f || m_stateB.m_vValue.m_fY != 0.0f) &&
                fabs(m_stateB.m_vValue.m_fX) < SWPLAYERCONTROL_STOP_SPEED &&
                fabs(m_stateB.m_vValue.m_fY) < SWPLAYERCONTROL_STOP_SPEED)
            {
                m_stateB.m_vValue = Vector();
                m_stateA = m_stateB;
            }
            else
            {
                if (vInput.m_fX == 0.0f && vInput.m_fY != 0.0f)
                    m_stateB.m_vValue.m_fX = 0.0f;
                if (vInput.m_fY == 0.0f && vInput.m_fX != 0.0f)
                    m_stateB.m_vValue.m_fY = 0.0f;

                CSWMGPhysicsState state, k1, k2, k3, k4;
                Vector vMidTarget = (vInput + m_vTarget) * 0.5f;
                k1 = GetDerivative(m_stateB.m_vValue,
                                   GetAcceleration(m_stateB, m_vTarget)) * fTime;
                state = m_stateB + k1 * 0.5f;
                k2 = GetDerivative(state.m_vValue,
                                   GetAcceleration(state, vMidTarget)) * fTime;
                state = m_stateB + k2 * 0.5f;
                k3 = GetDerivative(state.m_vValue,
                                   GetAcceleration(state, vMidTarget)) * fTime;
                state = m_stateB + k3;
                k4 = GetDerivative(state.m_vValue,
                                   GetAcceleration(state, vInput)) * fTime;
                m_stateA = m_stateB + k1 / 6.0f + k2 / 3.0f +
                           k3 / 3.0f + k4 / 6.0f;
                m_vTarget = vInput;
                Vector vDisplacement = m_stateA.m_vRate - m_stateB.m_vRate;
                float fMinimumDisplacement = SWPLAYERCONTROL_FAST_DISPLACEMENT_SQUARED;
                if (GetMaxSpeed() < SWPLAYERCONTROL_FAST_SPEED)
                    fMinimumDisplacement = 0.0f;
                if (vDisplacement.m_fX * vDisplacement.m_fX +
                    vDisplacement.m_fY * vDisplacement.m_fY +
                    vDisplacement.m_fZ * vDisplacement.m_fZ > fMinimumDisplacement)
                {
                    pPlayer->SetOrientation(normalize(Vector(pPlayer->m_vOrientation.m_fX,
                                        pPlayer->m_vOrientation.m_fY, 0.0f)));
                    vDisplacement = pPlayer->m_vOrientation * magnitude(vDisplacement);
#ifdef _XBOX
                    EXOLOG("Camera relative: moving player %x\n", pPlayer->GetId());
                    Vector vPosition = pPlayer->m_vPosition + vDisplacement;
                    magnitude(pPlayer->m_vPosition - vPosition);
#else
                    Vector vPosition = pPlayer->m_vPosition + vDisplacement;
                    float fDistance = magnitude(pPlayer->m_vPosition - vPosition);
#endif
                    fAnimationSpeed = magnitude(m_stateA.m_vValue);
                    if (_finite(fAnimationSpeed) && fAnimationSpeed > 1.0f)
                    {
                        if (!pPlayer->SetPrecalculatedPosition(vPosition))
                            m_vFacing = Vector();
                        pPlayer->ResetCameraToFollow();
                    }
                    else
                        fAnimationSpeed = 0.0f;
                }
                else if (g_pAppManager->m_pClientExoApp->GetClientOptions()->m_nCameraMode ==
                         CClientOptions::CAMERA_MODE_COMBAT_FACING)
                {
                    OBJECT_ID oidTarget = g_pAppManager->GetServerExoApp()->
                        ClientToServerObjectId(g_pAppManager->GetClientExoApp()->GetLastTarget());
                    CSWSCreature* pTarget = g_pAppManager->GetServerExoApp()->
                        GetCreatureByGameObjectID(oidTarget);
                    if (pTarget != NULL &&
                        pServerPlayer->GetReputation(pTarget->GetId(), FALSE) <=
                            CSWSObject::MAX_HOSTILE_REPUTATION &&
                        !pPlayer->IsDriveAnimationBlocked())
                    {
                        Vector vDirection = pTarget->m_vPosition - pServerPlayer->m_vPosition;
                        Vector vOrientation = pServerPlayer->m_vOrientation;
                        float fDifference = Yaw(vDirection) - Yaw(vOrientation);
                        if (fDifference > 180.0f)
                            fDifference -= 360.0f;
                        if (fDifference < -180.0f)
                            fDifference += 360.0f;
                        if (fDifference < 0.0f)
                        {
                            float fTurn = -fCombatTurnSpeed * fTime;
                            if (fDifference < fTurn)
                                fDifference = fTurn;
                        }
                        else
                        {
                            float fTurn = fCombatTurnSpeed * fTime;
                            if (fDifference > fTurn)
                                fDifference = fTurn;
                        }
                        Vector vFacing = YawPitchRoll(fDifference, 0.0f, 0.0f) * vOrientation;
                        pServerPlayer->SetOrientation(vFacing);
                        pPlayer->SetOrientation(vFacing);
                    }
                }
                m_stateB = m_stateA;
            }
            pPlayer->SetSWAnimationSpeed(fAnimationSpeed, 0.0f);
            if (fAnimationSpeed > 1.0f)
                pPlayer->GetAnimationBase()->SetLean(0.0f);
            else
                pPlayer->GetAnimationBase()->SetLean(0.0f);
            return 1;
        }
    }
    return 0;
}

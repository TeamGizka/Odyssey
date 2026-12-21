///////////////////////////////////////////////////////////////////////////////
//  cplayercontrol.cpp
//
//  Moves the player relative to the camera while he explores.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurcamera.h"
#include "cplayercontrol.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccombat.h"
#include "ccombatanimation.h"
#include "ccombatstyles.h"
#include "CCreature.h"
#include "ccreatureappearance.h"
#include "cplayercreature.h"
#include "cstatuslist.h"
#include "cmovedata.h"
#include "cmovementsystem.h"
#include "cbehaviourcamera.h"

// The speeds of a control without a player
#define DEFAULT_MAX_SPEED               6.0f
#define DEFAULT_MAX_ACCELERATION        25.0f

// In combat the player runs this much faster than the style walks
#define COMBAT_RUN_SPEED_FACTOR         1.333f

#define PLAYER_TURN_SPEED               540.0f

// 60 degrees; within them a run is one towards the combat target
#define COMBAT_FORWARD_ANGLE            1.047198f
#define WALK_SPEED_FACTOR               0.25f
#define INPUT_OPTION_RESERVED6          6   // not named yet
#define AREA_INDEX_TURNED_CAMERA        81  // the area with the camera above the player

extern float g_fCombatRunDelay;
extern float g_fTimeInCombatDirectionForward;
float g_fLJoystickScale = 1.0f;

// PC 0x00462F50
CPlayerMoveState::CPlayerMoveState(Vector vVelocity, Vector vPosition)
{
    m_vVelocity = vVelocity;
    m_vPosition = vPosition;
}

// PC 0x00462FA0
CPlayerMoveState operator+(const CPlayerMoveState& cLeft, const CPlayerMoveState& cRight)
{
    return CPlayerMoveState(cLeft.m_vVelocity + cRight.m_vVelocity, cLeft.m_vPosition + cRight.m_vPosition);
}

// PC 0x00463030
CPlayerMoveState operator*(const CPlayerMoveState& cState, float fScale)
{
    return CPlayerMoveState(cState.m_vVelocity * fScale, cState.m_vPosition * fScale);
}

// PC 0x004630C0
CPlayerMoveState operator/(const CPlayerMoveState& cState, float fScale)
{
    if (fScale != 0.0f)
    {
        return CPlayerMoveState(cState.m_vVelocity / fScale, cState.m_vPosition / fScale);
    }
    return CPlayerMoveState(Vector(0.0f, 0.0f, 0.0f), Vector(0.0f, 0.0f, 0.0f));
}

// PC 0x004631C0
CPlayerMoveState GetDerivative(const CPlayerMoveState& cState, Vector vAcceleration)
{
    return CPlayerMoveState(vAcceleration, cState.m_vVelocity);
}

// PC 0x00463210
void CPlayerControlCamRelative::Clean()
{
    m_vDirection = Vector(0.0f, 0.0f, 0.0f);
    m_vReserved132 = Vector(0.0f, 0.0f, 0.0f);
    m_vReserved144 = Vector(0.0f, 0.0f, 0.0f);
    m_fUpDown = 0.0f;
    m_fLeftRight = 0.0f;
    m_fTurnSpeed = PLAYER_TURN_SPEED;
    m_fReserved160 = 0.0f;
    m_bCameraTransition = FALSE;
    m_fReserved28 = 0.0f;
    m_fReserved32 = 0.0f;
}

// PC 0x00463290
float CPlayerControlCamRelative::GetMaxSpeed()
{
    if (GetPlayer())
    {
        if (m_pPlayer->m_nCombatState && m_pPlayer->m_pCombatAnimation->IsMovementAllowed())
        {
            return g_pAppBase->GetCombat()->m_pCombatStyles->GetStyleTree()->GetStyleGroup(m_pPlayer->GetCurrentStyle())->m_fCombatWalkSpeed * COMBAT_RUN_SPEED_FACTOR;
        }
        float fMaxSpeed = GetPlayer()->m_pAppearance->m_fRunSpeed;
        if (GetPlayer()->AsCPlayerCreature()->GetStatus(STATUS_FOCUS_MODE))
        {
            fMaxSpeed += fMaxSpeed;
        }
        return fMaxSpeed;
    }
    return DEFAULT_MAX_SPEED;
}

// PC 0x00463350
void CPlayerControlCamRelative::SetMaxSpeed(float fMaxSpeed)
{
    if (GetPlayer())
    {
        GetPlayer()->m_pAppearance->m_fRunSpeed = fMaxSpeed;
    }
}

// PC 0x00463380
void CPlayerControlCamRelative::UpDown(float fValue)
{
    m_fUpDown = fValue;
}

// PC 0x00463390
void CPlayerControlCamRelative::SetPlayer(CObjectId oidPlayer)
{
    m_oidPlayer = oidPlayer;
}

// PC 0x004633B0
CPlayerControlCamRelative::CPlayerControlCamRelative(const CObjectId& oidPlayer, CAurCamera* pCamera)
{
    Clean();
    m_pCamera = pCamera;
    m_oidPlayer = oidPlayer;
}

inline float CPlayerControlCamRelative::GetMaxAcceleration()
{
    return GetPlayer() ? GetPlayer()->m_pAppearance->m_fRunAcceleration : DEFAULT_MAX_ACCELERATION;
}

// PC 0x004634B0
Vector CPlayerControlCamRelative::GetAcceleration(const Vector& vVelocity, const Vector& vDirection)
{
    Vector vDrag = vVelocity * (GetMaxAcceleration() / GetMaxSpeed());
    return vDirection * GetMaxAcceleration() - vDrag;
}

// PC 0x006767D0
void CPlayerControl::SetEnabled(int bEnabled)
{
    m_bEnabled = bEnabled;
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00463570
int CPlayerControlCamRelative::ControlExplore(float fTime)
{
    m_pPlayer = (CCreature*)g_pAppBase->GetCampaign()->GetGameObject(m_oidPlayer);
    EXOASSERT(m_pPlayer);
    CPlayerCreature* pPlayerCreature = g_pAppBase->GetCampaign()->GetPlayerCreature();

    // the input is turned from the view of the player into the world
    Vector vFacing(0.0f, 0.0f, 0.0f);
    vFacing = m_pPlayer->m_cPositional.m_vOrientation;
    vFacing.m_fZ = 0.0f;
    if (vFacing.m_fX != 0.0f || vFacing.m_fY != 0.0f)
    {
        vFacing.Normalize();
    }
    Vector vInput(m_fLeftRight, -m_fUpDown, 0.0f);
    Quaternion qFacing = YawPitchRoll(Yaw(vFacing), 0.0f, 0.0f);
    if (m_fLeftRight != 0.0f || m_fUpDown != 0.0f)
    {
        vInput.Normalize();
    }
    if (!g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.m_anOptions[INPUT_OPTION_RESERVED6] && !m_pPlayer->m_nCombatState && vInput.m_fY < 0.0f)
    {
        vInput.m_fX = 0.0f;
    }
    CMoveDataCreature cMoveData(m_pPlayer);
    cMoveData.m_fTime = fTime;
    float fAmount = (fabsf(m_fLeftRight) + fabsf(m_fUpDown)) * g_fLJoystickScale;
    if (1.0f < fAmount)
    {
        fAmount = 1.0f;
    }
    if (m_pPlayer->GetStatus(STATUS_NO_COMBAT_WALK))
    {
        fAmount = 1.0f;
    }
    Vector vOrientation(0.0f, 0.0f, 0.0f);
    Vector vVelocity(0.0f, 0.0f, 0.0f);
    if (m_pPlayer->GetMainCombatTarget() != CObjectId::INVALID_OID)
    {
        // the player looks at the one he fights
        CCreature* pTarget = (CCreature*)g_pAppBase->GetCampaign()->GetGameObject(m_pPlayer->GetMainCombatTarget());
        vOrientation = pTarget->m_cPositional.m_vPosition - m_pPlayer->m_cPositional.m_vPosition;
        if (m_pPlayer->GetStatus(STATUS_FORWARD_RUN))
        {
            Vector vWorld = qFacing * vInput;
            Quaternion qArc = RotationArc(vWorld, vOrientation);
            float fAngle = 2.0f * (float)atan2(sqrt(qArc.m_fX * qArc.m_fX + qArc.m_fY * qArc.m_fY + qArc.m_fZ * qArc.m_fZ), qArc.m_fW);
            if (fabsf(fAngle) < COMBAT_FORWARD_ANGLE)
            {
                vOrientation = vWorld;
            }
            else
            {
                g_fTimeInCombatDirectionForward = g_fCombatRunDelay;
            }
        }
        vOrientation.m_fZ = 0.0f;
        vOrientation.Normalize();
        if (g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_CUTSCENE_CAMERA && g_pAppBase->GetCampaign()->GetActiveAreaIndex() == AREA_INDEX_TURNED_CAMERA)
        {
            // the input keeps its sense while the player passes under the camera
            float fYaw = Yaw(vOrientation);
            if (fYaw >= -90.0f && fYaw <= 90.0f)
            {
                m_nReserved24 = TRUE;
                m_fReserved32 = m_fLeftRight;
                if (!(m_fReserved28 < 0.0f && m_fLeftRight < 0.0f) && !(m_fReserved28 > 0.0f && m_fLeftRight > 0.0f))
                {
                    m_fReserved28 = 0.0f;
                    vInput = -vInput;
                }
            }
            else
            {
                m_fReserved28 = m_fLeftRight;
                m_nReserved24 = FALSE;
                if ((m_fReserved32 < 0.0f && m_fLeftRight < 0.0f) || (m_fReserved32 > 0.0f && m_fLeftRight > 0.0f))
                {
                    vInput = -vInput;
                }
                else
                {
                    m_fReserved32 = 0.0f;
                }
            }
        }
        vVelocity = (qFacing * vInput) * (cMoveData.m_fMaxVelocity * fAmount);
    }
    else
    {
        Vector vForward(0.0f, 1.0f, 0.0f);
        vOrientation = vFacing;
        if (pPlayerCreature && m_bEnabled)
        {
            // the camera input turns the player
            float fTurn = (pPlayerCreature->m_fPreviousTurnInput + pPlayerCreature->m_fTurnInput) * 0.5f * 0.5f;
            if (fTurn < -89.5f)
            {
                fTurn = -89.5f;
            }
            else if (fTurn > 89.5f)
            {
                fTurn = 89.5f;
            }
            Vector vCurrent = cMoveData.m_vOrientation;
            float fYaw = Yaw(vCurrent) - fTurn;
            Quaternion qTurn = YawPitchRoll(fYaw, 0.0f, 0.0f);
            vForward = qTurn * Vector(0.0f, 1.0f, 0.0f);
            vOrientation = vForward;
        }
        Quaternion qOrientation = YawPitchRoll(Yaw(vOrientation), 0.0f, 0.0f);
        if (g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_CUTSCENE_CAMERA && g_pAppBase->GetCampaign()->GetActiveAreaIndex() == AREA_INDEX_TURNED_CAMERA)
        {
            float fYaw = Yaw(vOrientation);
            Quaternion qRoll = YawPitchRoll(0.0f, 0.0f, fYaw);
            vInput = qRoll * vInput;
            vInput.m_fX = -vInput.m_fX;
            if (fYaw >= -90.0f && fYaw <= 90.0f)
            {
                m_nReserved24 = TRUE;
                vInput.m_fY = -vInput.m_fY;
            }
            else
            {
                m_nReserved24 = FALSE;
            }
        }
        Vector vWorld = qOrientation * vInput;
        vWorld.Normalize();
        cMoveData.m_vInputDirection = vInput;
        float fSpeed;
        if (pPlayerCreature->m_nReserved2428 && !pPlayerCreature->m_nCombatState)
        {
            fSpeed = cMoveData.m_fMaxVelocity * fAmount * WALK_SPEED_FACTOR;
        }
        else
        {
            fSpeed = cMoveData.m_fMaxVelocity * fAmount;
        }
        vVelocity = vWorld * fSpeed;
        if (g_pAppBase->GetCampaign()->m_pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_CUTSCENE_CAMERA && g_pAppBase->GetCampaign()->GetActiveAreaIndex() == AREA_INDEX_TURNED_CAMERA)
        {
            float fYaw = Yaw(vOrientation);
            float fTurned = fabsf(fYaw);
            Vector vAlong(m_fLeftRight, -m_fUpDown, 0.0f);
            Vector vAcross(-m_fUpDown, m_fLeftRight, 0.0f);
            Quaternion qYaw = YawPitchRoll(fYaw, 0.0f, 0.0f);
            if (fTurned > 45.0f && fTurned < 135.0f)
            {
                if (fYaw > 0.0f)
                {
                    vAcross.m_fY = -vAcross.m_fY;
                    vAcross = -vAcross;
                }
                else
                {
                    vAcross.m_fY = -m_fLeftRight;
                }
                vVelocity = qYaw * vAcross;
            }
            else
            {
                if (fTurned <= 45.0f)
                {
                    vAlong = -vAlong;
                }
                vVelocity = qYaw * vAlong;
            }
            vVelocity.Normalize();
            vVelocity = vVelocity * (cMoveData.m_fMaxVelocity * fAmount);
        }
    }
    if (IsNan(vVelocity))
    {
        vVelocity = Vector(0.0f, 0.0f, 0.0f);
    }

    // the first frame of an evasion pushes the player off
    static int bEvading = FALSE;
    if (pPlayerCreature->GetStatus(STATUS_EVASION))
    {
        if (!bEvading)
        {
            bEvading = TRUE;
            vVelocity.m_fY += 1.0f;
        }
    }
    else
    {
        bEvading = FALSE;
    }
    cMoveData.m_vDesiredOrientation = vOrientation;
    cMoveData.SetDesiredVelocity(vVelocity);
    cMoveData.m_bTestTriggers = TRUE;
    if (cMoveData.m_bValid)
    {
        CMovementSystem cMovementSystem;
        int nMoved = cMovementSystem.Move(cMoveData);
        if (m_pPlayer->AsCPlayerCreature())
        {
            m_pPlayer->AsCPlayerCreature()->SetStuckThisFrame(nMoved == 0);
        }
    }
    if (m_fLeftRight == 0.0f && m_fUpDown == 0.0f)
    {
        m_pPlayer->SetAnimationSpeed(0.0f, 0.0f);
        m_pPlayer->PlayAnimationBySpeed(0, FALSE);
    }
    return TRUE;
}


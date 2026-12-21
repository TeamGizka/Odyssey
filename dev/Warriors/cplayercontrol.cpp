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

// The speeds of a control without a player
#define DEFAULT_MAX_SPEED               6.0f
#define DEFAULT_MAX_ACCELERATION        25.0f

// In combat the player runs this much faster than the style walks
#define COMBAT_RUN_SPEED_FACTOR         1.333f

#define PLAYER_TURN_SPEED               540.0f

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
    if (fScale == 0.0f)
    {
        return CPlayerMoveState(Vector(0.0f, 0.0f, 0.0f), Vector(0.0f, 0.0f, 0.0f));
    }
    return CPlayerMoveState(cState.m_vVelocity / fScale, cState.m_vPosition / fScale);
}

// PC 0x004631C0
CPlayerMoveState GetDerivative(const CPlayerMoveState& cState, Vector vAcceleration)
{
    return CPlayerMoveState(vAcceleration, cState.m_vVelocity);
}

// PC 0x00463210
void CPlayerControlCamRelative::Clean()
{
    m_vDirection = Vector();
    m_vReserved132 = Vector();
    m_vReserved144 = Vector();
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

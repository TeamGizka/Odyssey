///////////////////////////////////////////////////////////////////////////////
//  cmovedata_creature.cpp
//
//  A step of a creature: its speed limits, the direction its combat
//  animation runs in, and the jitter the player's creature is kept from.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "cmovedata.h"
#include "CCreature.h"
#include "cappbase.h"
#include "canimbase.h"
#include "ccampaign.h"
#include "ccombatanimation.h"
#include "ccreatureappearance.h"
#include "cplayercreature.h"

// The directions of a combat movement (GetCombatMovementDirection)
#define COMBAT_DIRECTION_FORWARD        0
#define COMBAT_DIRECTION_BACK           1
#define COMBAT_DIRECTION_LEFT           2
#define COMBAT_DIRECTION_RIGHT          3
#define COMBAT_DIRECTION_FORWARD_LEFT   4
#define COMBAT_DIRECTION_FORWARD_RIGHT  5
#define COMBAT_DIRECTION_BACK_LEFT      6
#define COMBAT_DIRECTION_BACK_RIGHT     7

#define ANIMATION_TURN_LEFT             38
#define ANIMATION_TURN_RIGHT            39
#define ANIMATION_RUN_TURN              312
#define ANIMATION_RUN_START_TURN        318

#define INPUT_DEAD_ZONE                 0.1
#define AREA_INDEX_ARENA                81

#define MATERIAL_MASK_WALKABLE          1
#define MATERIAL_MASK_PLAYER            4
#define MATERIAL_MASK_NONBLOCKING_PLAYER 3

float g_fCombatRunDelay = 0.2f;
int g_nLastCombatMoveDirection = -1;
float g_fTimeInCombatDirectionForward = 0.2f;
float g_fLastEightWayAngle = 0.0f;
float g_fLastRequestedAngle = 0.0f;
float g_fTimeUntilDirectionChangeAllowed = 0.0f;

const float COMBAT_JITTER_HOLD_TIME = 1.0f;          // seconds
const float COMBAT_JITTER_ANGLE = 0.087266460f;     // five degrees

// Keeps the direction of a combat move for a moment when the requested angle hardly changes
void PreventCombatMoveJittering(const Vector& vOrientation, const Vector& vMovement, float& fAngle, int& nDirection)
{
    float fRequestedAngle = radiandifference_fast(vOrientation, vMovement);
    if (fRequestedAngle < 0.0f)
    {
        fRequestedAngle += TWO_PI;
    }
    if (nDirection != g_nLastCombatMoveDirection && nDirection != -1 && g_nLastCombatMoveDirection != -1)
    {
        if (fabs(fRequestedAngle - g_fLastRequestedAngle) < COMBAT_JITTER_ANGLE && g_fTimeUntilDirectionChangeAllowed > 0.0f)
        {
            nDirection = g_nLastCombatMoveDirection;
            fAngle = g_fLastEightWayAngle;
            g_fTimeUntilDirectionChangeAllowed -= g_pAppBase->GetFrameTime();
        }
        else
        {
            g_fTimeUntilDirectionChangeAllowed = COMBAT_JITTER_HOLD_TIME;
            g_fLastEightWayAngle = fAngle;
            g_fLastRequestedAngle = fRequestedAngle;
        }
    }
    else
    {
        if (g_fTimeUntilDirectionChangeAllowed > 0.0f)
        {
            g_fTimeUntilDirectionChangeAllowed -= g_pAppBase->GetFrameTime();
        }
        g_fLastRequestedAngle = fRequestedAngle;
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0045BFD0
CMoveDataCreature::CMoveDataCreature(CCreature* pCreature)
    : CMoveData(NULL)
{
    m_pCreature = pCreature;
    BOOL bValid;
    if (!pCreature)
    {
        bValid = FALSE;
    }
    else if (!pCreature->GetCombatAnimation()->IsMovementAllowed())
    {
        bValid = FALSE;
    }
    else
    {
        m_vPosition = pCreature->m_cPositional.m_vPosition;
        m_vDesiredPosition = pCreature->m_cPositional.m_vPosition;
        m_vVelocity = pCreature->m_cPositional.m_vPosition - pCreature->m_vFarPosition;
        m_fAcceleration = pCreature->GetAppearance()->m_fRunAcceleration;
        m_vOrientation = pCreature->m_cPositional.GetOrientation();
        m_vDesiredOrientation = pCreature->m_cPositional.GetOrientation();
        m_fSpinRate = (float)pCreature->GetAppearance()->m_nSpinRate;
        m_fPersonalSpace = pCreature->GetPersonalSpace();
        m_fHeight = 0.5f;
        m_pArea = pCreature->GetArea();
        m_oidSelf = CObjectId(pCreature->GetId());
        m_pPathInfo = &pCreature->m_cPathInfo;
        m_fTimeFactor = pCreature->GetTimeFactor();
        m_fMaxVelocity = pCreature->GetMaxMovementSpeed(TRUE);
        if (pCreature->GetCombatState())
        {
            m_nCombatState = 1;
            if (pCreature->AsCPlayerCreature())
            {
                m_fSpinRate *= 2.0f;
            }
        }
        else
        {
            m_nCombatState = 0;
        }
        bValid = TRUE;
    }
    m_vInputDirection = Vector(0.0f, 0.0f, 0.0f);
    m_bValid = bValid;
}

// PC 0x0045C720
void CMoveDataCreature::SetDesiredVelocity(const Vector& vVelocity)
{
    Vector vNewVelocity = vVelocity;
    if (m_pCreature->GetUseCombatWalk())
    {
        float fAngle;
        int nDirection;
        GetCombatMovementDirection(m_pCreature->m_cPositional.GetOrientation(), vVelocity, &fAngle, &nDirection);
        if (m_pCreature->AsCPlayerCreature())
        {
            g_nLastCombatMoveDirection = nDirection;
            g_fLastEightWayAngle = fAngle;
            if (nDirection == COMBAT_DIRECTION_FORWARD || (nDirection > COMBAT_DIRECTION_RIGHT && nDirection <= COMBAT_DIRECTION_FORWARD_RIGHT))
            {
                g_fTimeInCombatDirectionForward -= g_pAppBase->GetFrameTime();
            }
            else
            {
                g_fTimeInCombatDirectionForward = g_fCombatRunDelay;
            }
        }
        vNewVelocity = Quaternion(-zaxis, fAngle * DEG_TO_RAD) * m_pCreature->m_cPositional.GetOrientation();
        vNewVelocity *= magnitude(vVelocity);
    }
    m_vDesiredVelocity = vNewVelocity;
}

// PC 0x0045C980
void CMoveDataCreature::ApplyNewValuesToObject(const Vector& vPosition, const Vector& vOrientation, const Vector& vVelocity)
{
    if (m_pCreature)
    {
        bool bPlayer = m_pCreature == g_pAppBase->GetCampaign()->GetPlayerCreature();
        CCreature* pCreature = m_pCreature;
        float fSpeed = magnitude(Vector(vVelocity.m_fX, vVelocity.m_fY, 0.0f));
        if (fSpeed <= 0.0f)
        {
            const Vector& vCurrentOrientation = m_pCreature->m_cPositional.GetOrientation();
            bool bTurnInPlace = false;
            if (!equal(vOrientation, vCurrentOrientation) && m_pCreature->GetLockOnTarget() == -1)
            {
                float fDifference = radiandifference_fast(vOrientation, m_pCreature->m_cPositional.GetOrientation());
                if (fDifference / m_pCreature->GetTimeFactor() > PI / 4.0f)
                {
                    bTurnInPlace = true;
                }
            }
            if (bTurnInPlace)
            {
                unsigned short nAnimation;
                bool bRunning;
                {
                    CCreature* pTurningCreature = m_pCreature;
                    Vector vMovement = m_pCreature->m_cPositional.m_vPosition - m_pCreature->m_vFarPosition;
                    float fWalkSpeed = pTurningCreature->GetAppearance()->GetWalkSpeed();
                    bRunning = fastmag(vMovement) > fWalkSpeed;
                }
                if (bRunning)
                {
                    nAnimation = ANIMATION_RUN_TURN;
                }
                else
                {
                    nAnimation = cross(m_pCreature->m_cPositional.GetOrientation(), vOrientation).m_fZ < 0.0f ? ANIMATION_TURN_RIGHT : ANIMATION_TURN_LEFT;
                }
                if (!m_pCreature->GetAnimBase()->IsAnimationPlaying(ANIMATION_TURN_RIGHT) && !m_pCreature->GetAnimBase()->IsAnimationPlaying(ANIMATION_TURN_LEFT) && !m_pCreature->GetAnimBase()->IsAnimationPlaying(ANIMATION_RUN_TURN))
                {
                    m_pCreature->m_cAnimationController.SetAnimation(nAnimation, 1.0f, FALSE, 0.0f, NULL);
                }
            }
            else
            {
                m_pCreature->SetPosition(vPosition, FALSE);
                m_pCreature->SetOrientation(vOrientation, TRUE, FALSE, 360.0f);
            }
        }
        else
        {
            int nDirection = COMBAT_DIRECTION_FORWARD;
            if (m_pCreature->GetUseCombatWalk() || bPlayer)
            {
                GetCombatMovementDirection(m_pCreature->GetAnimBase()->GetOrientation(), vVelocity, NULL, &nDirection);
            }
            bool bSetPosition = true;
            if (nDirection != COMBAT_DIRECTION_FORWARD && bPlayer)
            {
                if (pCreature->GetCombatState() && pCreature->GetMainCombatTarget() != CObjectId::INVALID_ID)
                {
                    if (!(fabs(m_vInputDirection.m_fX) >= INPUT_DEAD_ZONE || nDirection == COMBAT_DIRECTION_LEFT || nDirection == COMBAT_DIRECTION_RIGHT || nDirection == COMBAT_DIRECTION_FORWARD_LEFT || nDirection == COMBAT_DIRECTION_FORWARD_RIGHT))
                    {
                        if (m_vInputDirection.m_fY > 0.0f)
                        {
                            nDirection = COMBAT_DIRECTION_FORWARD;
                        }
                        else
                        {
                            nDirection = COMBAT_DIRECTION_BACK;
                        }
                    }
                }
                else if (!(fabs(m_vInputDirection.m_fX) >= INPUT_DEAD_ZONE))
                {
                    if (!pCreature->GetCombatState())
                    {
                        if (nDirection == COMBAT_DIRECTION_FORWARD_LEFT || nDirection == COMBAT_DIRECTION_FORWARD_RIGHT)
                        {
                            nDirection = COMBAT_DIRECTION_FORWARD;
                        }
                        else if (nDirection == COMBAT_DIRECTION_BACK_LEFT || nDirection == COMBAT_DIRECTION_BACK_RIGHT)
                        {
                            nDirection = COMBAT_DIRECTION_BACK;
                        }
                    }
                    else if (nDirection != COMBAT_DIRECTION_LEFT && nDirection != COMBAT_DIRECTION_RIGHT)
                    {
                        if (g_pAppBase->GetCampaign()->GetActiveAreaIndex() != AREA_INDEX_ARENA || !m_pCreature->GetCombatState())
                        {
                            nDirection = COMBAT_DIRECTION_FORWARD;
                        }
                    }
                }
                else
                {
                    if (fabs(m_vInputDirection.m_fY) >= 0.1f)
                    {
                        nDirection = COMBAT_DIRECTION_FORWARD;
                    }
                }
                if ((m_pCreature->m_cAnimationController.GetCurrentAnimation() == ANIMATION_RUN || m_pCreature->m_cAnimationController.GetCurrentAnimation() == ANIMATION_PAUSE) && (nDirection == COMBAT_DIRECTION_BACK || nDirection == COMBAT_DIRECTION_LEFT || nDirection == COMBAT_DIRECTION_RIGHT))
                {
                    bSetPosition = false;
                }
            }
            if (bSetPosition)
            {
                m_pCreature->SetPosition(vPosition, FALSE);
                m_pCreature->SetOrientation(vOrientation, TRUE, FALSE, 360.0f);
            }
            m_pCreature->SetAnimationSpeed(fSpeed / m_pCreature->GetTimeFactor(), 0.0f);
            if ((nDirection != COMBAT_DIRECTION_FORWARD && !pCreature->GetCombatState()) || (pCreature->GetCombatState() && pCreature->GetMainCombatTarget() == CObjectId::INVALID_OID))
            {
                m_pCreature->SetAnimationSpeed(fSpeed / m_pCreature->GetTimeFactor() * 0.5f, 0.0f);
            }
            m_pCreature->PlayAnimationBySpeed(nDirection, FALSE);
        }
    }
}

// PC 0x0045C190
void CMoveDataCreature::GetCombatMovementDirection(Vector vOrientation, Vector vMovement, float* pfAngle, int* pnDirection)
{
    float fDirection;
    int nDirection;

    vOrientation.Normalize();
    vMovement.Normalize();
    float fAngle = radiandifference_fast(vOrientation, vMovement) * RAD_TO_DEG;
    if (cross_z(vOrientation, vMovement) > 0.0f)
    {
        fAngle = 360.0f - fAngle;
    }
    if (fAngle >= 337.5f || fAngle < 22.5f)
    {
        fDirection = 0.0f;
        nDirection = COMBAT_DIRECTION_FORWARD;
    }
    else if (fAngle >= 247.5f && fAngle < 292.5f)
    {
        fDirection = 270.0f;
        nDirection = COMBAT_DIRECTION_LEFT;
    }
    else if (fAngle >= 157.5f && fAngle < 202.5f)
    {
        fDirection = 180.0f;
        nDirection = COMBAT_DIRECTION_BACK;
    }
    else if (fAngle >= 67.5f && fAngle < 112.5f)
    {
        fDirection = 90.0f;
        nDirection = COMBAT_DIRECTION_RIGHT;
    }
    else if (fAngle >= 22.5f && fAngle < 67.5f)
    {
        fDirection = 45.0f;
        nDirection = COMBAT_DIRECTION_FORWARD_RIGHT;
    }
    else if (fAngle >= 292.5f && fAngle < 337.5f)
    {
        fDirection = 315.0f;
        nDirection = COMBAT_DIRECTION_FORWARD_LEFT;
    }
    else if (fAngle >= 112.5f && fAngle < 157.5f)
    {
        fDirection = 135.0f;
        nDirection = COMBAT_DIRECTION_BACK_RIGHT;
    }
    else if (fAngle >= 202.5f && fAngle < 247.5f)
    {
        fDirection = 225.0f;
        nDirection = COMBAT_DIRECTION_BACK_LEFT;
    }
    else
    {
        EXOASSERTMSG(FALSE, "Error in CMoveDataCreature::GetCombatMovementDirection.  mpeters");
        fDirection = 0.0f;
        nDirection = COMBAT_DIRECTION_FORWARD;
    }
    if (pnDirection)
    {
        *pnDirection = nDirection;
    }
    if (pfAngle)
    {
        *pfAngle = fDirection;
    }
}

// PC 0x0045CE20
BOOL CMoveDataCreature::UseOwnRules()
{
    return UseTurnAnim() != FALSE;
}

// PC 0x0045C3A0
BOOL CMoveDataCreature::UseTurnAnim()
{
    BOOL bTurning = FALSE;

    if (radiandifference_fast(GetOrientation(), GetDesiredOrientation()) > HALF_PI)
    {
        unsigned short nAnimation;
        m_pCreature->SetStatus(STATUS_SCRIPTED_MOVE_HOLD, FALSE, -1, 2.0f);
        float fRunSpeed = m_pCreature->GetAppearance()->GetCombatRunSpeed();
        if (magnitude(m_vVelocity) > fRunSpeed)
        {
            nAnimation = ANIMATION_RUN_TURN;
        }
        else
        {
            float fDesiredRunSpeed = m_pCreature->GetAppearance()->GetCombatRunSpeed();
            if (magnitude(m_vDesiredVelocity) >= fDesiredRunSpeed)
            {
                nAnimation = ANIMATION_RUN_START_TURN;
            }
            else if (cross(GetOrientation(), GetDesiredOrientation()).m_fZ < 0.0f)
            {
                nAnimation = ANIMATION_TURN_RIGHT;
            }
            else
            {
                nAnimation = ANIMATION_TURN_LEFT;
            }
        }
        bTurning = TRUE;
        if (!m_pCreature->GetAnimBase()->IsAnimationPlaying(ANIMATION_TURN_RIGHT) && !m_pCreature->GetAnimBase()->IsAnimationPlaying(ANIMATION_TURN_LEFT) && !m_pCreature->GetAnimBase()->IsAnimationPlaying(ANIMATION_RUN_TURN) && !m_pCreature->GetAnimBase()->IsAnimationPlaying(ANIMATION_RUN_START_TURN))
        {
            bTurning = m_pCreature->m_cAnimationController.SetAnimation(nAnimation, 1.0f, FALSE, 0.0f, NULL);
        }
    }
    return bTurning;
}

// PC 0x0045C580
BOOL CMoveDataCreature::ShouldPreventJitter() const
{
    if (!m_pCreature)
    {
        return FALSE;
    }
    CPlayerCreature* pPlayer = m_pCreature->AsCPlayerCreature();
    if (!pPlayer)
    {
        return FALSE;
    }
    return pPlayer->ShouldPreventJitter();
}

// PC 0x0045C5B0
Vector CMoveDataCreature::GetJitterPreviousMovement() const
{
    if (!m_pCreature)
    {
        return Vector(0.0f, 0.0f, 0.0f);
    }
    CPlayerCreature* pPlayer = m_pCreature->AsCPlayerCreature();
    if (!pPlayer)
    {
        return Vector(0.0f, 0.0f, 0.0f);
    }
    return pPlayer->GetJitterPreviousMovement();
}

// PC 0x0045C5F0
Vector CMoveDataCreature::GetJitterPreviousDesiredMovement() const
{
    if (!m_pCreature)
    {
        return Vector(0.0f, 0.0f, 0.0f);
    }
    CPlayerCreature* pPlayer = m_pCreature->AsCPlayerCreature();
    if (!pPlayer)
    {
        return Vector(0.0f, 0.0f, 0.0f);
    }
    return pPlayer->GetJitterPreviousDesiredMovement();
}

// PC 0x0045C630
int CMoveDataCreature::GetJitterFrameCount() const
{
    if (!m_pCreature)
    {
        return 0;
    }
    CPlayerCreature* pPlayer = m_pCreature->AsCPlayerCreature();
    if (!pPlayer)
    {
        return 0;
    }
    return pPlayer->GetJitterFrameCount();
}

// PC 0x0045C660
void CMoveDataCreature::ClearJittering()
{
    if (m_pCreature)
    {
        CPlayerCreature* pPlayer = m_pCreature->AsCPlayerCreature();
        if (pPlayer)
        {
            pPlayer->ClearJittering();
        }
    }
}

// PC 0x0045C690
void CMoveDataCreature::SetJittering(const Vector& vMovement, const Vector& vDesiredMovement, int nFrameCount)
{
    if (m_pCreature)
    {
        CPlayerCreature* pPlayer = m_pCreature->AsCPlayerCreature();
        if (pPlayer)
        {
            pPlayer->SetJittering(vMovement, vDesiredMovement, nFrameCount);
        }
    }
}

// PC 0x0045C6C0
int CMoveDataCreature::GetBlockingMaterialMask()
{
    if (m_pCreature && m_pCreature->AsCPlayerCreature())
    {
        return MATERIAL_MASK_PLAYER;
    }
    return MATERIAL_MASK_WALKABLE;
}

// PC 0x0045C6F0
int CMoveDataCreature::GetNonBlockingMaterialMask()
{
    if (m_pCreature && m_pCreature->AsCPlayerCreature())
    {
        return MATERIAL_MASK_NONBLOCKING_PLAYER;
    }
    return 0;
}

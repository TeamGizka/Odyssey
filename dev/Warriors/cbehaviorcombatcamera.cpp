///////////////////////////////////////////////////////////////////////////////
//  cbehaviorcombatcamera.cpp
//
//  The camera of the combat mode: it keeps the two fighters in view and moves
//  on a rectangle around them.
///////////////////////////////////////////////////////////////////////////////

#include <float.h>
#include <math.h>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "ccameracombat.h"
#include "artplaceable.h"
#include "canimbase.h"
#include "cappbase.h"
#include "carea.h"
#include "ccampaign.h"
#include "ccombatanimation.h"
#include "CCreature.h"
#include "ccreatureappearance.h"
#include "cplayercontrol.h"
#include "cplayercreature.h"
#include "cstatuslist.h"

#define CAMERA_HOOK                         "camerahook"

#define CAMERA_GROUND_HEIGHT_INVALID        -9.0f

#define COMBAT_CAMERA_BEHAVIOR_DEFAULT      1
#define COMBAT_CAMERA_BEHAVIOR_ONE_TARGET   6
#define COMBAT_CAMERA_BEHAVIOR_NO_FOCUS     9
#define COMBAT_CAMERA_BEHAVIOR_CLOSE        10

#define COMBAT_CAMERA_ANGLE_EXACT           0
#define COMBAT_CAMERA_ANGLE_KEEP            1
#define COMBAT_CAMERA_ANGLE_STEPS           2

#define COMBAT_CAMERA_MAX_ANGLE             90.0f
#define COMBAT_CAMERA_ANGLE_TOLERANCE       10.0f

#define TARGET_ORIENTATION_FRONT            0
#define TARGET_ORIENTATION_BEHIND           1
#define TARGET_ORIENTATION_LEFT             2
#define TARGET_ORIENTATION_RIGHT            3

// PC 0x004124F0
int CCameraCombat::GetType()
{
    return BEHAVIOUR_TYPE_COMBAT_CAMERA;
}

// PC 0x00412500
BOOL CCameraCombat::IsOrbiting()
{
    return m_nOrbitInput != 0 || m_nOrbitAngle != 0;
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

// PC 0x004125B0
float CCameraCombat::FindNewAngle(Vector vFirst, Vector vSecond, int nMethod, int bLimit)
{
    float fDot = vFirst * vSecond;
    float fAngle = m_fAngle;
    if (nMethod == COMBAT_CAMERA_ANGLE_EXACT)
    {
        fAngle = floor(fabs(acos(fDot) * RAD_TO_DEG));
        if (!bLimit || fAngle < COMBAT_CAMERA_MAX_ANGLE)
        {
            return fAngle;
        }
        return COMBAT_CAMERA_MAX_ANGLE;
    }
    else if (nMethod == COMBAT_CAMERA_ANGLE_KEEP)
    {
        fAngle = floor(fabs(acos(fDot) * RAD_TO_DEG));
        float fCurrent = fabs(m_fAngle);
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
    float fZ = vPosition.m_fZ;
    float fHeight = fZ;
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
    if (fHeight == CAMERA_GROUND_HEIGHT_INVALID)
    {
        return fZ;
    }
    if (fHeight - 1.0f > fZ)
    {
        return fHeight;
    }
    if (fZ > fHeight + m_fMaxHeight)
    {
        return fHeight + m_fMaxHeight;
    }
    return fZ;
}

// PC 0x004128C0
BOOL CCameraCombat::FindIntersection(Vector vStart1, Vector vDirection1, Vector vStart2, Vector vDirection2, Vector& vIntersection)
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

// PC 0x004129E0
int CCameraCombat::FindTarget1Orientation(Vector& vDirection, Vector& vTarget1, Vector& vTarget2, int bSideOnly)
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
    if (g_pAppBase->GetCampaign()->GetPlayerCreature()->m_pReserved2028 != NULL)
    {
        CPlayerControl* pControl = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPlayerControl();
        pControl->SetEnabled(TRUE);
    }
    if (m_pTransitionManager != NULL)
    {
        m_pTransitionManager->CleanCameraPointer(BEHAVIOUR_TYPE_COMBAT_CAMERA);
    }
}

// PC 0x00412B60
CCombatMoveCamera::CCombatMoveCamera(CAurObject* pCamera)
{
    m_pCamera = pCamera;
    m_nBehavior = 0;
    m_fHeight = 0.0f;
    m_nReserved108 = 0;
    m_nReserved132 = 0;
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

// TODO 0x00412C90 CCombatMoveCamera::GetRectangleUpdateSpeed(Vector*, float&, float&)

// PC 0x00412F00
Vector CCombatMoveCamera::GetCameraHookPosition(CGameObject* pObject, int bGroundHeight)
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

// PC 0x00413020
void CCameraCombat::CleanPlaceableTransparencyFlag()
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    unsigned int nArea = pCampaign->GetActiveArea()->m_oidSelf.GetIndex();
    unsigned int nIterator;
    for (CGameObject* pObject = pCampaign->GetFirst(nArea, OBJECT_TYPE_PLACEABLE, nIterator); pObject != NULL; pObject = pCampaign->GetNext(nArea, OBJECT_TYPE_PLACEABLE, nIterator))
    {
        if (pObject->AsCArtPlaceable())
        {
            pObject->AsCArtPlaceable()->m_bBlocksLine = FALSE;
        }
    }
}

// TODO 0x004130B0 CCameraCombat::SetPlaceableTransparency()

// TODO 0x004132A0 CCameraCombat::CreatureHitCheck(Vector)

// TODO 0x00413610 CCameraCombat::ResetAlpha()

// TODO 0x00413880 CCameraCombat::SetCameraOrientation(Vector, Vector, float, CPlayerCreature*)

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

// TODO 0x00413EA0 CCameraCombat::ConstraintAngle(int)

// TODO 0x004140E0 CCameraCombat::SetBehaviorParameters(int)

// PC 0x004143B0
void CCameraCombat::SetCombatCameraBehavior(int nBehavior, int bInstant)
{
    if (nBehavior == 0)
    {
        if (g_pAppBase->GetFocusCreature() != CObjectId::INVALID_OID)
        {
            nBehavior = COMBAT_CAMERA_BEHAVIOR_DEFAULT;
        }
        else
        {
            switch (m_nDefaultBehavior)
            {
            case 0:
                nBehavior = COMBAT_CAMERA_BEHAVIOR_NO_FOCUS;
                break;
            case 2:
                nBehavior = COMBAT_CAMERA_BEHAVIOR_CLOSE;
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

// TODO 0x00414440 CCombatMoveCamera::RepositionEdge()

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
            m_fHeight = pTarget1->AsCCreature()->m_pAppearance->GetHeight();
        }
        else
        {
            CCreatureAppearance* pAppearance1 = pTarget1->AsCCreature()->m_pAppearance;
            CCreatureAppearance* pAppearance2 = pTarget2->AsCCreature()->m_pAppearance;
            if (pAppearance1->GetHeight() > pAppearance2->GetHeight())
            {
                m_fHeight = pTarget1->AsCCreature()->m_pAppearance->GetHeight();
            }
            else
            {
                m_fHeight = pTarget2->AsCCreature()->m_pAppearance->GetHeight();
            }
        }
        m_pCombatCamera->m_nReserved124 = 1;
    }
}

// TODO 0x00414B90 CCameraCombat::PlaceableHitCheck(Vector, CWalkHitInfo*)

// TODO 0x00414D40 CCameraCombat::CameraHitCheck(Vector&, Vector&, CWalkHitInfo*)

// TODO 0x00414FD0 CCameraCombat::UpdateAngle(int, int, int)

// TODO 0x00415360 CCameraCombat::ClipCamera(Vector&, Vector&)

// TODO 0x00415880 CCameraCombat::AdjustCameraAngle(float)

// TODO 0x00415BF0 CCameraCombat::AdjustOrbitAngle(CActionTrigger const*)

// PC 0x004162F0
void CCameraCombat::SetTargets(const CObjectId& oidTarget1, const CObjectId& oidTarget2, int bInstant)
{
    if (oidTarget1 != CObjectId::INVALID_OID && oidTarget2 != CObjectId::INVALID_OID)
    {
        if (bInstant)
        {
            m_pMoveCamera->m_bResetEdges = TRUE;
            m_pMoveCamera->m_nReserved132 = 60;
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

// TODO 0x00416450 CCombatMoveCamera::TwoTargetRect()

// TODO 0x00416E00 CCombatMoveCamera::OneTargetRectFollowPlayer(CObjectId)

// TODO 0x00417010 CCombatMoveCamera::OneTargetRect(CObjectId)

// PC 0x00417260
CCameraCombat::CCameraCombat(CAurObject* pCamera, const CObjectId& oidTarget1, const CObjectId& oidTarget2)
    : CBehaviourCamera(pCamera)
{
    m_fReserved72 = 3.0f;
    m_fReserved80 = 1.5f;
    m_fMaxHeight = 3.0f;
    m_fFocusSpeed = 0.25f;
    m_fReserved92 = 5.0f;
    m_fDefaultAngle = COMBAT_CAMERA_MAX_ANGLE;
    m_fMaxAngle = 45.0f;
    m_nReserved120 = 1;
    m_fReserved128 = 0.35f;
    m_nReserved124 = 0;
    m_nReserved100 = 0;
    m_nReserved104 = -1;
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
    m_nReserved200 = 0;
    m_bKeepFocus = FALSE;
    m_nReserved208 = 0;
    m_pTarget1 = NULL;
    m_pTarget2 = NULL;
    m_nReserved224 = 0;
    m_nReserved228 = 0;
    m_nReserved192 = 0;
    m_nReserved212 = 0;
    m_nReserved244 = 0;
    m_nReserved248 = 0;
    m_nReserved256 = 0;
    m_nReserved260 = 0;
    m_nReserved268 = 0;
    m_fTargetRadius = 2.0f;
    m_fViewAngle = 55.0f;
    m_nDefaultBehavior = 1;
}

// TODO 0x00417420 CCameraCombat::Activate(int)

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
    if (m_bFollowPlayer && m_nBehavior != COMBAT_CAMERA_BEHAVIOR_ONE_TARGET)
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
        if (m_nBehavior == COMBAT_CAMERA_BEHAVIOR_ONE_TARGET)
        {
            m_pCombatCamera->SetCombatCameraBehavior(0, FALSE);
        }
        return TwoTargetRect();
    }
    if (m_nBehavior != COMBAT_CAMERA_BEHAVIOR_ONE_TARGET)
    {
        m_pCombatCamera->SetCombatCameraBehavior(COMBAT_CAMERA_BEHAVIOR_ONE_TARGET, FALSE);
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

// PC 0x00417770
void CCameraCombat::ResetPosition()
{
    Activate(TRUE);
}

// TODO 0x00417780 CCameraCombat::GetCameraPosition(Vector&, Vector&)

// TODO 0x00417DE0 CCameraCombat::SetCameraPosition(float)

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

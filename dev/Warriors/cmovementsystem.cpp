///////////////////////////////////////////////////////////////////////////////
//  cmovementsystem.cpp
//
//  Moves the objects of an area: the turn and speed limits of an object and
//  the walls and creatures in its way.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "cmovementsystem.h"
#include "cmovedata.h"
#include "CCreature.h"
#include "cappbase.h"
#include "carea.h"
#include "canimbase.h"
#include "ccampaign.h"
#include "ccollisionmesh.h"
#include "cplayercreature.h"

#define HEIGHT_NOT_FOUND            -9.0f
#define MAX_MOVE_ATTEMPTS           5
#define WALL_CLEARANCE              0.01f
#define MAX_JITTER_ANGLE            135.0f
#define SAFE_LOCATION_RADIUS        1000.0f
#define LINE_START_BLOCKED          -5
#define MOVE_INPUT_DEAD_ZONE        0.1f
#define STATUS_NEAR_WALL            60
#define AREA_ARENA                  81
#define AREA_POP_BATTLE2            58

// PC 0x0045CF30
void CMovementSystem::GetResultingPositionAndVelocity(const Vector& vAcceleration, const Vector& vVelocity, Vector* pvPosition, Vector* pvVelocity, float fMaxVelocity, float fTime)
{
    *pvVelocity = vVelocity + vAcceleration * fTime;
    *pvPosition += *pvVelocity * fTime;
}

void CMovementSystem::ApplyAcceleration_Standard(const Vector& vAcceleration, const Vector& vVelocity, Vector* pvPosition, Vector* pvVelocity, float fMaxVelocity, float fTime)
{
    *pvVelocity = vAcceleration * fTime + vVelocity;
    *pvPosition += *pvVelocity * fTime;
}

// PC 0x0045CFC0
void CMovementSystem::ApplyAcceleration_RK4(const Vector& vAcceleration, Vector* pvPosition, Vector* pvVelocity, float fMaxVelocity, float fTime)
{
    Vector vPosition = *pvPosition;
    Vector vVelocity = *pvVelocity;
    Vector vPosition1;
    Vector vVelocity1;
    Vector vPosition2;
    Vector vVelocity2;
    Vector vPosition3;
    Vector vVelocity3;
    Vector vPosition4;
    Vector vVelocity4;
    vPosition1 = vVelocity * fTime;
    vVelocity1 = vAcceleration * fTime;
    vPosition2 = vAcceleration * fTime + vPosition1 / 2.0f;
    vVelocity2 = vAcceleration * fTime;
    vPosition3 = vAcceleration * fTime + vPosition2 / 2.0f;
    vVelocity3 = vAcceleration * fTime;
    vPosition4 = vAcceleration * fTime + vPosition3;
    vVelocity4 = vAcceleration * fTime;
    vPosition += vPosition1 / 6.0f + vPosition2 / 3.0f + vPosition3 / 3.0f + vPosition4 / 6.0f;
    vVelocity += vVelocity1 / 6.0f + vVelocity2 / 3.0f + vVelocity3 / 3.0f + vVelocity4 / 6.0f;
    *pvPosition = vPosition;
    *pvVelocity = vVelocity;
}

// PC 0x0045D420
float CMovementSystem::GetDegreesBetweenVectors(const Vector& vFirst, const Vector& vSecond)
{
    Vector vA = vFirst;
    vA.FastNormalize();
    Vector vB = vSecond;
    vB.FastNormalize();
    return radiandifference_fast(vA, vB) * RAD_TO_DEG;
}

// PC 0x0045E9F0
int CMovementSystem::Move(CMoveData& cMoveData)
{
    if (cMoveData.CheckPositionOnly())
    {
        if (cMoveData.m_pArea)
        {
            int bReached;
            Vector vPosition;
            vPosition = FindClosestPosition(cMoveData, cMoveData.GetDesiredPosition(), bReached);
            cMoveData.ApplyNewValuesToObject(vPosition, cMoveData.GetOrientation(), cMoveData.GetVelocity());
            return bReached;
        }
        return FALSE;
    }
    else
    {
        if ((cMoveData.m_nMoveFlags & MOVE_FLAG_FORCED) || cMoveData.m_bValid)
        {
            if (cMoveData.m_nCombatState == 1)
            {
                return MoveExplore(cMoveData);
            }
            else if (cMoveData.m_nCombatState == 0)
            {
                return MoveExplore(cMoveData);
            }
        }
        return FALSE;
    }
}

// PC 0x0045D6B0
Vector CMovementSystem::FindClosestPosition(CMoveData& cMoveData, const Vector& vDesired, int& bReached)
{
    Vector vResult;
    if (cMoveData.m_nMoveFlags & MOVE_FLAG_NO_COLLISION)
    {
        bReached = TRUE;
        vResult = vDesired;
    }
    else
    {
        CWalkHitInfo cHitInfo;
        Vector vStart = cMoveData.GetPosition();
        Vector vEnd = vDesired;
        Vector vNormal(0.0f, 0.0f, 0.0f);
        int bWalkable;
        int bDrivable;

        switch (cMoveData.GetNonBlockingMaterialMask())
        {
        default:
            bWalkable = TRUE;
            bDrivable = FALSE;
            break;
        case CWalkHitInfo::CHECK_DRIVABLE:
            bWalkable = FALSE;
            bDrivable = TRUE;
            break;
        case CWalkHitInfo::CHECK_ALL_MATERIALS:
            bWalkable = FALSE;
            bDrivable = FALSE;
            break;
        }
        vStart.m_fZ = cMoveData.GetArea()->ComputeHeight(vStart, bWalkable, bDrivable);
        if (vStart.m_fZ == HEIGHT_NOT_FOUND)
        {
            CWalkHitInfo cSafeHitInfo;
            cSafeHitInfo.m_nCheckType = cMoveData.GetNonBlockingMaterialMask();
            Vector vSafe(0.0f, 0.0f, 0.0f);
            if (cMoveData.GetArea() && cMoveData.GetArea()->ComputeSafeLocation(vStart, SAFE_LOCATION_RADIUS, cMoveData.GetPathInfo(), FALSE, &vSafe, &cSafeHitInfo, TRUE, TRUE, TRUE))
            {
                bReached = FALSE;
                vStart = vSafe;
            }
        }

        BOOL bStartBlocked = FALSE;
        BOOL bBlocked = FALSE;
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(CObjectId(cMoveData.m_oidSelf));
        if (pCreature)
        {
            pCreature->SetStatus(STATUS_NEAR_WALL, FALSE, -1, 2.0f);
            pCreature->AsCPlayerCreature();
        }

        int nResult;
        for (int nAttempt = 0; nAttempt < MAX_MOVE_ATTEMPTS; nAttempt++)
        {
            cHitInfo.Reset();
            cHitInfo.m_bIgnoreHeight = TRUE;
            cHitInfo.m_nCheckType = cMoveData.GetBlockingMaterialMask();
            cHitInfo.m_nReserved104 = cMoveData.GetTestTriggers();

            nResult = cMoveData.GetArea()->TestDirectLine(vStart, vEnd, cMoveData.GetPersonalSpace(), cMoveData.GetHeight(), &cHitInfo, cMoveData.m_oidSelf, FALSE);
            if (nResult == 1)
            {
                vEnd.m_fZ = cMoveData.GetArea()->ComputeHeight(vEnd, bWalkable, bDrivable);
                if (vEnd.m_fZ == HEIGHT_NOT_FOUND)
                {
                    // [INFERRED] The earlier text of this place, kept disabled: the Xbox demo build runs these
                    // statements here, the retail builds only take the height of the start.
                    if (FALSE)
                    {
                        CWalkHitInfo cSafeHitInfo;
                        cSafeHitInfo.m_nCheckType = cMoveData.GetNonBlockingMaterialMask();
                        cMoveData.GetArea()->ComputeSafeLocation(vStart, SAFE_LOCATION_RADIUS, cMoveData.GetPathInfo(), FALSE, &vEnd, &cSafeHitInfo, TRUE, TRUE, TRUE);
                        if (!equal(vEnd, vStart))
                        {
                            vEnd = cMoveData.GetPosition();
                        }
                    }
                    else
                    {
                        vEnd.m_fZ = vStart.m_fZ;
                    }
                }
                bReached = TRUE;
                break;
            }
            bBlocked = TRUE;
            if (cHitInfo.m_nFailureReason != CWalkHitInfo::FAILURE_BLOCKED)
            {
                vEnd = cMoveData.GetPosition();
                break;
            }

            Vector vMoved = vEnd;
            Vector vHit = cHitInfo.m_vHitPosition;
            vNormal = cHitInfo.m_vNormal;
            vNormal.m_fZ = 0.0f;
            vMoved.m_fZ = 0.0f;
            vHit.m_fZ = 0.0f;
            vNormal.FastNormalize();
            Vector vProjected;
            vProjected = vMoved - vNormal * ((vMoved - vHit) * vNormal);
            if (nAttempt == 0)
            {
                if (cMoveData.GetArea()->TestDirectLine(vStart, vStart + xaxis * 0.001f, cMoveData.GetPersonalSpace(), cMoveData.GetHeight(), &cHitInfo, cMoveData.m_oidSelf, FALSE) != 1)
                {
                    bStartBlocked = TRUE;
                }
            }
            if (bStartBlocked)
            {
                Vector vNewStart = vHit + vNormal * (cMoveData.GetPersonalSpace() + WALL_CLEARANCE);
                vNewStart.m_fZ = cMoveData.GetArea()->ComputeHeight(vStart, bWalkable, bDrivable);
                vStart = vNewStart;
            }
            float fOffset = cMoveData.GetPersonalSpace();
            if (nResult == LINE_START_BLOCKED)
            {
                fOffset = 0.0f;
            }
            vEnd = vProjected + vNormal * (fOffset + WALL_CLEARANCE);
            vEnd.m_fZ = cMoveData.GetArea()->ComputeHeight(vEnd, bWalkable, bDrivable);
            if (vEnd.m_fZ == HEIGHT_NOT_FOUND)
            {
                vEnd.m_fZ = vStart.m_fZ;
            }
            if (pCreature)
            {
                pCreature->SetStatus(STATUS_NEAR_WALL, TRUE, -1, 2.0f);
            }
        }
        if (nResult != 1)
        {
            vResult = cMoveData.GetPosition();
            cMoveData.ClearJittering();
            bReached = FALSE;
        }
        else
        {
            if (cMoveData.ShouldPreventJitter())
            {
                bool bDegenerate = false;
                Vector vPreviousMovement = cMoveData.GetJitterPreviousMovement();
                Vector vMovement = vEnd - cMoveData.GetPosition();
                float fAngle = radiandifference(vPreviousMovement, vMovement, &bDegenerate, 0.01f);
                if (!bDegenerate && fabs(fAngle * RAD_TO_DEG) > MAX_JITTER_ANGLE)
                {
                    Vector vDesiredMovement = vDesired - cMoveData.GetPosition();
                    Vector vPreviousDesired = cMoveData.GetJitterPreviousDesiredMovement();
                    vMovement.Normalize();
                    vDesiredMovement = vMovement * (vDesiredMovement * vMovement);
                    vPreviousDesired = vMovement * (vPreviousDesired * vMovement);
                    fAngle = radiandifference(vDesiredMovement, vPreviousDesired, &bDegenerate, 0.01f);
                    if (!bDegenerate && !(fabs(fAngle) > HALF_PI))
                    {
                        vEnd = cMoveData.GetPosition();
                        cMoveData.SetJittering(cMoveData.GetJitterPreviousMovement(), cMoveData.GetJitterPreviousDesiredMovement(), cMoveData.GetJitterFrameCount() + 1);
                        bReached = FALSE;
                        goto Done;
                    }
                }
            }
            if (!bBlocked)
            {
                cMoveData.ClearJittering();
            }
            else
            {
                cMoveData.SetJittering(vEnd - cMoveData.GetPosition(), vDesired - cMoveData.GetPosition(), 0);
            }
Done:
            vResult = vEnd;
        }
    }
    return vResult;
}

// PC 0x0045E070
Vector CMovementSystem::ModifyOrientation(CMoveData& cMoveData)
{
    Vector vOrientation;
    if (cMoveData.m_nMoveFlags & MOVE_FLAG_INSTANT_TURN)
    {
        vOrientation = cMoveData.GetDesiredOrientation();
    }
    else if (equal(cMoveData.GetOrientation(), cMoveData.GetDesiredOrientation()))
    {
        vOrientation = cMoveData.GetDesiredOrientation();
    }
    else
    {
        float fDegrees = cMoveData.m_fSpinRate * cMoveData.m_fTime;
        vOrientation = ApplySpinRate(cMoveData.GetOrientation(), cMoveData.GetDesiredOrientation(), fDegrees);
    }
    return vOrientation;
}

// PC 0x0045E150
Vector CMovementSystem::ModifyVelocity(CMoveData& cMoveData)
{
    Vector vVelocity;
    if (equal(cMoveData.GetVelocity(), Vector(0.0f, 0.0f, 0.0f)))
    {
        vVelocity = cMoveData.GetDesiredVelocity();
    }
    else if (equal(cMoveData.GetDesiredVelocity(), Vector(0.0f, 0.0f, 0.0f)))
    {
        vVelocity = cMoveData.GetDesiredVelocity();
    }
    else if (cMoveData.m_nMoveFlags & MOVE_FLAG_INSTANT_TURN)
    {
        vVelocity = cMoveData.GetDesiredVelocity();
    }
    else
    {
        float fDegrees = cMoveData.m_fSpinRate * cMoveData.m_fTime;
        vVelocity = ApplySpinRate(cMoveData.GetVelocity(), cMoveData.GetDesiredVelocity(), fDegrees);
    }
    float fSpeed = magnitude(vVelocity);
    if (fSpeed > cMoveData.m_fMaxVelocity)
    {
        vVelocity *= cMoveData.m_fMaxVelocity / fSpeed;
    }
    return vVelocity;
}

// PC 0x0045D480
Vector CMovementSystem::ApplySpinRate(const Vector& vCurrent, const Vector& vDesired, float fDegrees)
{
    Vector vResult;
    if (fabs(GetDegreesBetweenVectors(vCurrent, vDesired)) <= fDegrees)
    {
        vResult = vDesired;
    }
    else
    {
        float fY = vDesired.m_fY;
        if (fY * vCurrent.m_fX - vCurrent.m_fY * vDesired.m_fX < 0.0f)
        {
            fDegrees = -fDegrees;
        }
        vResult = Quaternion(zaxis, fDegrees * DEG_TO_RAD) * vCurrent;
        vResult.Normalize();
    }
    return vResult;
}

BOOL CMovementSystem::IsValidMove(CMoveData& cMoveData)
{
    if (cMoveData.m_nMoveFlags & MOVE_FLAG_FORCED)
    {
        return TRUE;
    }
    return cMoveData.m_bValid != FALSE;
}

// PC 0x0045D640
BOOL CMovementSystem::IsStandingStill(CMoveData& cMoveData)
{
    return cMoveData.GetDesiredVelocity().IsZero();
}

// PC 0x0045E300
int CMovementSystem::MoveExplore(CMoveData& cMoveData)
{
    int bReached;

    if (cMoveData.UseOwnRules())
    {
        return TRUE;
    }
    if (IsStandingStill(cMoveData))
    {
        cMoveData.SetDesiredVelocity(Vector(0.0f, 0.0f, 0.0f));
    }

    Vector vFacing(0.0f, 0.0f, 0.0f);
    CMoveDataCreature cCreatureData(NULL);
    if (cMoveData.IsCMoveDataCreature())
    {
        memcpy(&cCreatureData, &cMoveData, sizeof(CMoveDataCreature));
        if (cCreatureData.m_pCreature->AsCPlayerCreature() && g_pAppBase->GetCampaign()->m_nHexGridSize <= 0)
        {
            vFacing = cCreatureData.GetDesiredOrientation();
            float fYaw = Yaw(vFacing);
            float fPitch = Pitch(vFacing);
            if (fabs(cCreatureData.m_vInputDirection.m_fY) >= MOVE_INPUT_DEAD_ZONE)
            {
                float fCosine = cCreatureData.m_vInputDirection * yaxis;
                float fAngle = (float)acos(fCosine < -1.0f ? -1.0f : fCosine > 1.0f ? 1.0f : fCosine);
                if (cCreatureData.m_vInputDirection.m_fX >= MOVE_INPUT_DEAD_ZONE)
                {
                    fYaw -= fAngle * RAD_TO_DEG;
                }
                else if (cCreatureData.m_vInputDirection.m_fX <= -MOVE_INPUT_DEAD_ZONE)
                {
                    fYaw += fAngle * RAD_TO_DEG;
                }
                else if (cCreatureData.m_vInputDirection.m_fY != 0.0f && cCreatureData.m_pCreature->AsCPlayerCreature()->m_nCombatState)
                {
                    fYaw += fAngle * RAD_TO_DEG;
                }
            }
            Quaternion qFacing;
            qFacing = YawPitchRoll(fYaw, fPitch, 0.0f);
            vFacing = qFacing * yaxis;
        }
    }

    Vector vOrientation = ModifyOrientation(cMoveData);
    Vector vVelocity = cMoveData.m_vVelocity;
    Vector vNewVelocity = ModifyVelocity(cMoveData);
    Vector vNewPosition = cMoveData.m_vPosition;
    float fSpeed = magnitude(cMoveData.m_vVelocity);
    if (cMoveData.m_fAcceleration >= magnitude(cMoveData.m_vDesiredVelocity) - fSpeed)
    {
        vNewPosition += vNewVelocity * cMoveData.m_fTime;
    }
    else
    {
        float fAcceleration = cMoveData.m_fAcceleration;
        Vector vAcceleration = vNewVelocity * (fAcceleration / fastmag(vNewVelocity));
        if (!cMoveData.m_bUseRungeKutta)
        {
            GetResultingPositionAndVelocity(vAcceleration, vVelocity, &vNewPosition, &vNewVelocity, cMoveData.m_fMaxVelocity, cMoveData.m_fTime);
        }
        else
        {
            ApplyAcceleration_RK4(vAcceleration, &vNewPosition, &vNewVelocity, cMoveData.m_fMaxVelocity, cMoveData.m_fTime);
        }
    }

    Vector vPosition(0.0f, 0.0f, 0.0f);
    if (equal(vNewPosition, cMoveData.GetPosition()))
    {
        vPosition = vNewPosition;
        vNewVelocity = Vector(0.0f, 0.0f, 0.0f);
        bReached = TRUE;
    }
    else
    {
        vPosition = FindClosestPosition(cMoveData, vNewPosition, bReached);
        float fTime = cMoveData.m_fTime;
        vNewVelocity = (vPosition - cMoveData.GetPosition()) / fTime;
    }
    cMoveData.ApplyNewValuesToObject(vPosition, vOrientation, vNewVelocity);
    if (cMoveData.IsCMoveDataCreature() && cCreatureData.m_pCreature && cCreatureData.m_pCreature->AsCPlayerCreature())
    {
        CCampaign* pCampaign = g_pAppBase->GetCampaign();
        unsigned long nArea = pCampaign->GetActiveAreaIndex();
        CPlayerCreature* pPlayer = pCampaign->GetPlayerCreature();
        if (CObjectId(cMoveData.m_oidSelf).m_nId != pPlayer->m_oidSelf.m_nId || cMoveData.m_nCombatState != 1 || g_pAppBase->GetCampaign()->GetPlayerCreature()->GetMainCombatTarget() != CObjectId::INVALID_OID || (nArea != AREA_ARENA && (nArea != AREA_POP_BATTLE2 || !g_pAppBase->m_bIsInPOPBattle2)))
        {
            cCreatureData.m_pCreature->AsCPlayerCreature()->GetAnimBase()->SetOrientation(vFacing);
        }
    }
    return bReached;
}

BOOL CMovementSystem::ShouldNotMoveYet(CMoveData& cMoveData)
{
    return cMoveData.m_vDesiredVelocity.IsZero();
}

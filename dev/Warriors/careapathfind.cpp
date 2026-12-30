///////////////////////////////////////////////////////////////////////////////
//  careapathfind.cpp
//
//  The line, height and safe location tests of an area.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include <float.h>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "artplaceable.h"
#include "WalkMeshHitTest.h"
#include "ctrigger.h"
#include "CCreature.h"
#include "croom.h"
#include "croomsurfacemesh.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "cstatuslist.h"
#include "carea.h"
#include "pathfind.h"
#include "../Aurora/aurora.h"

#define AREA_ROOM_PROBE_HEIGHT              1000.0f
#define AREA_HEIGHT_INVALID                 -9.0f
#define AREA_HEIGHT_PROBE_WIDTH             0.01f
#define AREA_LINE_MAX_ROOT                  1.01f
#define AREA_LINE_NO_ROOT                   1.001f
#define AREA_LINE_BOX_MARGIN                1.0f
#define AREA_LINE_HEIGHT_MARGIN             0.2f
#define AREA_LINE_ROOM_MARGIN               0.01f
#define AREA_PLACEABLE_MARGIN               0.1f
#define AREA_PLACEABLE_MAX_DISTANCE         9999999.0f
#define AREA_SAFE_LOCATION_VERTICAL_RADIUS  0.1f
#define AREA_SAFE_LOCATION_INITIAL_RADIUS   1.0f
#define AREA_SAFE_DIRECTION_STEP_ALLOWANCE  0.01

// The results of TestDirectLine
#define DIRECT_LINE_CLEAR                   1
#define DIRECT_LINE_BLOCKED_ROOM            -1
#define DIRECT_LINE_BLOCKED_CREATURE        -3
#define DIRECT_LINE_BLOCKED_PLACEABLE       -4
#define DIRECT_LINE_BLOCKED_TRIGGER         -5

// The directions ComputeAwayVector tries, sixteen round the circle
#define AWAY_DIRECTION_COUNT                16
#define AREA_AWAY_ANGLE_STEP                0.39269909f
#define AREA_AWAY_LINE_HEIGHT               0.5f
#define AREA_AWAY_MINIMUM_FRACTION          0.005f
#define AREA_AWAY_REVERSE_WEIGHT            256.0f
#define AREA_AWAY_REVERSE_DIAGONAL_WEIGHT   64.0f
#define AREA_AWAY_SIDE_WEIGHT               16.0f
#define AREA_AWAY_FORWARD_DIAGONAL_WEIGHT   4.0f

// PC 0x00411380
Vector CArea::ComputeAwayVector(Vector vStart, Vector vAwayFrom, float fRange, float fPersonalSpace, unsigned long oidMover)
{
    CGrid* pGrid = g_pAppBase->GetCampaign()->GetActiveArea()->GetGrid();
    Vector vDifference = vAwayFrom - vStart;
    float fOriginalDistance = magnitude(vDifference);
    vDifference.m_fZ = 0.0f;
    Vector vDirection = normalize(vDifference);
    float fBestScore = 0.0f;
    Vector vBest = vStart;
    for (int nDirection = 0; nDirection < AWAY_DIRECTION_COUNT; nDirection++)
    {
        float fAngle = nDirection * AREA_AWAY_ANGLE_STEP;
        Vector vRotated((float)(cos(fAngle) * vDirection.m_fX + sin(fAngle) * vDirection.m_fY), (float)(cos(fAngle) * vDirection.m_fY - sin(fAngle) * vDirection.m_fX), 0.0f);

        Vector vCandidate = vStart + fRange * vRotated;

        if (magnitude(vAwayFrom - vCandidate) < fRange)
            vCandidate = vCandidate + fRange * vRotated;

        int nCell = pGrid->GetCellAtPoint(vCandidate.m_fX, vCandidate.m_fY, FALSE);
        if (nCell == -1 || pGrid->m_pCosts[nCell] == PATH_COST_INVALID || pGrid->m_pCosts[nCell] == PATH_COST_BLOCKED ||
            TestDirectLine(vStart, vCandidate, fPersonalSpace, AREA_AWAY_LINE_HEIGHT, NULL, oidMover, FALSE) != DIRECT_LINE_CLEAR)
        {
            // Come closer until the line is clear
            BOOL bFound = FALSE;
            float fFraction = 1.0f;
            while (fFraction >= AREA_AWAY_MINIMUM_FRACTION)
            {
                if (bFound)
                {
                    break;
                }
                vCandidate = vStart + (fRange * vRotated) * fFraction;
                nCell = pGrid->GetCellAtPoint(vCandidate.m_fX, vCandidate.m_fY, FALSE);
                if (nCell != -1 && pGrid->m_pCosts[nCell] != PATH_COST_INVALID && pGrid->m_pCosts[nCell] != PATH_COST_BLOCKED)
                {
                    if (TestDirectLine(vStart, vCandidate, fPersonalSpace, AREA_AWAY_LINE_HEIGHT, NULL, oidMover, FALSE) == DIRECT_LINE_CLEAR)
                    {
                        bFound = TRUE;
                    }
                }
                fFraction *= 0.5f;
            }
            if (bFound != TRUE)
            {
                continue;
            }
            if (!(magnitude(vAwayFrom - vCandidate) >= fOriginalDistance))
            {
                continue;
            }
        }

        float fScore = magnitude(vCandidate - vAwayFrom);
        if (nDirection == 4)
        {
            fScore *= AREA_AWAY_REVERSE_WEIGHT;
        }
        else if (nDirection == 3 || nDirection == 5)
        {
            fScore *= AREA_AWAY_REVERSE_DIAGONAL_WEIGHT;
        }
        else if (nDirection == 2 || nDirection == 6)
        {
            fScore *= AREA_AWAY_SIDE_WEIGHT;
        }
        else if (nDirection == 1 || nDirection == 7)
        {
            fScore *= AREA_AWAY_FORWARD_DIAGONAL_WEIGHT;
        }
        if (fScore >= fBestScore)
        {
            fBestScore = fScore;
            vBest = vCandidate;
        }
    }
    return vBest;
}

// PC 0x00410080
float CArea::ComputeHeight(Vector vPosition, BOOL bWalkable, BOOL bDrivable)
{
    float fHeight = AREA_HEIGHT_INVALID;
    CRoomSurfaceMeshHitInfo cRoomHit(0xFFFFFFFF, REQUIREMENT_LIST_ALL);
    cRoomHit.ClearAll(0xFFFFFFFF, REQUIREMENT_LIST_ALL);
    CRoom* pRoom = NULL;
    for (int nRoom = 0; nRoom < m_nRooms && pRoom == NULL; nRoom++)
    {
        pRoom = GetRoom(nRoom)->m_pWalkMesh ? GetRoom(nRoom) : NULL;
    }
    if (pRoom == NULL)
        return AREA_HEIGHT_INVALID;

    if (bDrivable)
        cRoomHit.m_nMaterialMask = pRoom->m_pWalkMesh->GetDrivableMaterialMask();
    else if (bWalkable)
        cRoomHit.m_nMaterialMask = pRoom->m_pWalkMesh->GetWalkableMaterialMask();
    else
        cRoomHit.m_nMaterialMask = 0;

    pRoom = GetRoom(vPosition, &cRoomHit, NULL);
    if (pRoom)
    {
        if (bDrivable)
        {
            if (pRoom->m_pWalkMesh->TriangleIsDrivable(cRoomHit.m_nHitFace))
                fHeight = cRoomHit.m_vHitPosition.m_fZ;
        }
        else if (bWalkable)
        {
            if (pRoom->m_pWalkMesh->TriangleIsWalkable(cRoomHit.m_nHitFace))
                fHeight = cRoomHit.m_vHitPosition.m_fZ;
        }
        else
        {
            fHeight = cRoomHit.m_vHitPosition.m_fZ;
        }

        Vector vTop(vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ + AREA_ROOM_PROBE_HEIGHT);
        Vector vBottom(vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ - AREA_ROOM_PROBE_HEIGHT);
        CWalkHitInfo cHitInfo;
        cHitInfo.m_bIgnoreHeight = FALSE;
        if (bWalkable)
            cHitInfo.m_nCheckType = WALKMESH_CHECK_WALKABLE;
        else
            cHitInfo.m_nCheckType = bDrivable ? WALKMESH_CHECK_DRIVABLE : WALKMESH_CHECK_ALL;
        if (!NoPlaceablesOnLine(vTop, vBottom, AREA_HEIGHT_PROBE_WIDTH, &cHitInfo, FALSE, CObjectId::INVALID_OID))
        {
            if (cHitInfo.m_vHitPosition.m_fZ > fHeight)
                fHeight = cHitInfo.m_vHitPosition.m_fZ;
        }
    }
    return fHeight;
}

// PC 0x00410360
BOOL CArea::TestSafeLocationPoint(Vector vPosition, CPathInfo* pPathInfo, CRoom* pRoom, CWalkHitInfo* pHitInfo, BOOL bTestCreatures, BOOL bTestPlaceables, BOOL bTestGrid)
{
    float fRadius = pPathInfo->m_pCreature->GetPersonalSpace();
    Vector vStart = vPosition;
    float fMinHeight = vPosition.m_fZ - AREA_SAFE_LOCATION_VERTICAL_RADIUS;
    Vector vEnd = vPosition;
    float fArriveDistance = pPathInfo->m_fArriveDistance;
    float fMaxHeight = fArriveDistance + fMinHeight + AREA_SAFE_LOCATION_VERTICAL_RADIUS;
    if (vPosition.m_fZ <= AREA_HEIGHT_INVALID)
        return FALSE;
    if (pRoom == NULL)
    {
        pRoom = GetRoom(vPosition, NULL, NULL);
        if (pRoom == NULL)
            return FALSE;
    }

    BOOL bRoomClear = FALSE;
    while (!bRoomClear)
    {
        CWalkHitInfo cRoomHit;
        int nCheckType = pHitInfo ? pHitInfo->m_nCheckType : WALKMESH_CHECK_NONE;
        cRoomHit.m_nCheckType = pHitInfo ? GetOppositeWalkMeshCheck(nCheckType) : WALKMESH_CHECK_NONE;
        cRoomHit.m_bIgnoreHeight = TRUE;
        if (!pRoom->NoNonWalkPolysOnRoom(vStart, vEnd, fMinHeight, fMaxHeight, fRadius, &cRoomHit))
            return FALSE;
        bRoomClear = TRUE;
    }
    if (bTestCreatures)
    {
        if (!NoCreaturesOnLine(vStart, vEnd, pPathInfo, pPathInfo->m_pCreature->GetId(), TRUE, FALSE, NULL, FALSE, NULL))
            return FALSE;
    }
    {
        CWalkHitInfo cHitInfo;
        int nCheckType = pHitInfo ? pHitInfo->m_nCheckType : WALKMESH_CHECK_NONE;
        cHitInfo.m_nCheckType = pHitInfo ? GetOppositeWalkMeshCheck(nCheckType) : WALKMESH_CHECK_NONE;
        cHitInfo.m_bIgnoreHeight = TRUE;
        if (bTestPlaceables)
        {
            if (!NoPlaceablesOnLine(vStart, vEnd, fRadius, &cHitInfo, FALSE, pPathInfo->m_pCreature->GetId()))
                return FALSE;
        }
    }

    if (!bTestGrid)
        return TRUE;
    if (pPathInfo->m_pCreature->AsCPlayerCreature() && !pPathInfo->m_pCreature->AsCPlayerCreature()->m_nReserved4828)
        return TRUE;
    if (pPathInfo->m_pCreature->AsCCreature() && !pPathInfo->m_pCreature->AsCCreature()->CheckHexGrid())
        return TRUE;
    CGrid* pGrid = &g_pAppBase->GetCampaign()->GetActiveArea()->m_cGrid;
    if (pGrid)
    {
        int nCell = pGrid->GetCellAtPoint(vPosition.m_fX, vPosition.m_fY, FALSE);
        if (nCell == -1)
            return FALSE;
        unsigned char nCost = pGrid->m_pCosts[nCell];
        if (nCost == PATH_COST_BLOCKED || nCost == PATH_COST_INVALID)
            return FALSE;
    }
    return TRUE;
}

// PC 0x00411860
BOOL CArea::ComputeSafeLocationInDirection(Vector vPosition, Vector vDirection, float fRadius, CPathInfo* pPathInfo, BOOL bCheckLine, Vector* pvSafe, CWalkHitInfo* pHitInfo, BOOL bTestCreatures, BOOL bTestPlaceables, BOOL bTestGrid)
{
    float fStep = pPathInfo->m_pCreature->GetPersonalSpace();
    Vector vCandidate;
    vCandidate = vPosition + vDirection;
    CRoom* pRoom = GetRoom(vCandidate, NULL, NULL);
    if (pRoom)
    {
        vCandidate.m_fZ = pRoom->ComputeHeight(vCandidate, FALSE, FALSE);
        if (TestSafeLocationPoint(vCandidate, pPathInfo, pRoom, pHitInfo, bTestCreatures, bTestPlaceables, bTestGrid) == TRUE)
        {
            *pvSafe = vCandidate;
            return TRUE;
        }
    }

    Vector vForward = normalize(Vector(vDirection.m_fX, vDirection.m_fY, 0.0f));
    Vector vSide(vForward.m_fY, -vForward.GetX(), 0.0f);
    for (float fDistance = fStep; fDistance < fRadius; fDistance += fStep)
    {
        int nSteps = (int)((fDistance + AREA_SAFE_DIRECTION_STEP_ALLOWANCE) / fStep);
        for (int nSide = -nSteps; nSide <= nSteps; nSide++)
        {
            vCandidate = vPosition + vForward * (float)nSteps + vSide * (float)nSide;
            pRoom = GetRoom(vCandidate, NULL, NULL);
            if (pRoom)
            {
                vCandidate.m_fZ = pRoom->ComputeHeight(vCandidate, FALSE, FALSE);
                if (TestSafeLocationPoint(vCandidate, pPathInfo, pRoom, pHitInfo, bTestCreatures, bTestPlaceables, bTestGrid) == TRUE)
                {
                    *pvSafe = vCandidate;
                    return TRUE;
                }
            }
        }
    }
    return ComputeSafeLocation(vPosition, fRadius, pPathInfo, bCheckLine, pvSafe, pHitInfo, bTestCreatures, bTestPlaceables, bTestGrid);
}

// PC 0x004106B0
BOOL CArea::ComputeSafeLocation(Vector vPosition, float fRadius, CPathInfo* pPathInfo, BOOL bCheckLine, Vector* pvSafe, CWalkHitInfo* pHitInfo, BOOL bTestCreatures, BOOL bTestPlaceables, BOOL bTestGrid)
{
    float fStep = pPathInfo->m_pCreature->GetPersonalSpace();
    CRoomSurfaceMeshHitInfo cHitInfo(0xFFFFFFFF, REQUIREMENT_LIST_ALL);
    cHitInfo.m_nMaterialMask = 0;
    Vector vTest = vPosition;
    CRoom* pRoom = GetRoom(vTest, &cHitInfo, NULL);
    if (pRoom)
    {
        vTest.m_fZ = cHitInfo.m_vHitPosition.m_fZ;
        if (TestSafeLocationPoint(vTest, pPathInfo, pRoom, pHitInfo, bTestCreatures, bTestPlaceables, bTestGrid) == TRUE)
        {
            *pvSafe = vTest;
            return TRUE;
        }
    }

    for (float fDistance = AREA_SAFE_LOCATION_INITIAL_RADIUS; fDistance < fRadius; fDistance += fStep)
    {
        float fMinX = vPosition.m_fX - fDistance;
        float fMaxX = vPosition.m_fX + fDistance;
        float fMinY = vPosition.m_fY - fDistance;
        float fMaxY = vPosition.m_fY + fDistance;
        float fX;
        float fY;
        for (fX = fMinX; fX <= fMaxX; fX += fStep)
        {
            for (fY = fMinY; fY <= fMaxY; fY += fMaxY - fMinY)
            {
                vTest.m_fX = fX;
                vTest.m_fY = fY;
                vTest.m_fZ = 0.0f;
                pRoom = GetRoom(vTest, NULL, NULL);
                if (pRoom)
                {
                    vTest.m_fZ = pRoom->ComputeHeight(vTest, FALSE, FALSE);
                    if (TestSafeLocationPoint(vTest, pPathInfo, pRoom, pHitInfo, bTestCreatures, bTestPlaceables, bTestGrid) == TRUE)
                    {
                        *pvSafe = vTest;
                        return TRUE;
                    }
                }
            }
        }
        for (fX = fMinX; fX <= fMaxX; fX += fMaxX - fMinX)
        {
            for (fY = fMinY + fStep; fY <= fMaxY - fStep; fY += fStep)
            {
                vTest.m_fX = fX;
                vTest.m_fY = fY;
                vTest.m_fZ = 0.0f;
                pRoom = GetRoom(vTest, NULL, NULL);
                if (pRoom)
                {
                    vTest.m_fZ = pRoom->ComputeHeight(vTest, FALSE, FALSE);
                    if (TestSafeLocationPoint(vTest, pPathInfo, pRoom, pHitInfo, bTestCreatures, bTestPlaceables, bTestGrid) == TRUE)
                    {
                        *pvSafe = vTest;
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

BOOL CArea::ResolveSubAreaTransitions(const Vector& vFrom, const Vector& vTo, CExoArrayList<CObjectId>* plEntered, CExoArrayList<CObjectId>* plExited, BOOL bIgnoreFrom)
{
    if (vFrom != vTo || bIgnoreFrom)
    {
        CExoArrayList<CObjectId> lInsideFrom;
        CExoArrayList<CObjectId> lInsideTo;
        InSubAreas(vTo, &lInsideTo, TRUE);
        if (!bIgnoreFrom)
            InSubAreas(vFrom, &lInsideFrom, TRUE);
        lInsideFrom.Difference(lInsideTo, *plExited);
        lInsideTo.Difference(lInsideFrom, *plEntered);
        return plEntered->num > 0 || plExited->num > 0;
    }
    return FALSE;
}

// PC 0x00410A70
BOOL CArea::InSubAreas(Vector vPosition, CExoArrayList<CObjectId>* plSubAreas, BOOL bAll)
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    BOOL bInSubArea = FALSE;
    unsigned long nArea = pCampaign->GetActiveAreaIndex();
    for (unsigned int i = 0; i < pCampaign->GetTotalListSize(nArea, OBJECT_TYPE_TRIGGER); i++)
    {
        CTrigger* pTrigger = (CTrigger*)pCampaign->GetTotalGameObject(nArea, OBJECT_TYPE_TRIGGER, i);
        if (!pTrigger->GetId().GetDeleted() && pTrigger->InTrigger(vPosition))
        {
            bInSubArea = TRUE;
            if (plSubAreas && bAll)
                plSubAreas->Add(pTrigger->GetId());
        }
    }
    return bInSubArea;
}

// PC 0x00411C00
BOOL CArea::ResolveSubAreaTransitions(const Vector& vPosition, CExoArrayList<CObjectId>* plExited, CExoArrayList<CObjectId>* plEntered)
{
    CExoArrayList<CObjectId> lInside;
    CExoArrayList<CObjectId> lExited;
    InSubAreas(vPosition, &lInside, TRUE);
    lInside.Difference(*plExited, *plEntered);
    plExited->Difference(lInside, lExited);
    *plExited = lExited;
    return plEntered->num > 0 || lExited.num > 0;
}

// PC 0x00411D70
BOOL CArea::ResolveSubAreaTransitionsIntersect(const Vector& vFrom, const Vector& vTo, CExoArrayList<CObjectId>* plExited, CExoArrayList<CObjectId>* plEntered)
{
    CExoArrayList<CObjectId> lInsideFrom;
    CExoArrayList<CObjectId> lInsideTo;
    CExoArrayList<CObjectId> lCrossed;
    CExoArrayList<CObjectId> lResult;
    IntersectSubAreas(vFrom, vTo, &lCrossed, TRUE);
    InSubAreas(vFrom, &lInsideFrom, TRUE);
    InSubAreas(vTo, &lInsideTo, TRUE);
    int i;
    lCrossed.Difference(lInsideFrom, lResult);
    for (i = 0; i < lResult.num; i++)
    {
        plEntered->AddUnique(lResult[i]);
    }
    lCrossed.Difference(lInsideTo, lResult);
    for (i = 0; i < lResult.num; i++)
    {
        plExited->AddUnique(lResult[i]);
    }
    return plEntered->num > 0 || plExited->num > 0;
}

// PC 0x0040EEF0
BOOL CArea::NoCreaturesOnLine(const Vector& vStart, const Vector& vEnd, CPathInfo* pPathInfo, CObjectId oidIgnore, BOOL bIgnorePlayer, BOOL bIgnoreHenchmen, CObjectId* pBlocker, BOOL bTestOnly, CWalkHitInfo* pHitInfo)
{
    float fRoot = AREA_LINE_NO_ROOT;
    float fRadius;
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidIgnore);
    if (pCreature == NULL)
    {
        fRadius = 0.0f;
    }
    else
    {
        fRadius = pCreature->GetPersonalSpace();
        if (pCreature->GetIsStunnedOrKnockedDown())
            return TRUE;
        if (pCreature->GetStatusFlag(STATUS_EVASION) != 2 && pCreature->GetStatus(STATUS_EVASION) && pCreature->GetCombatState())
            return TRUE;
    }

    Vector vOffset;
    Vector vPosition;
    Vector vDirection = vEnd - vStart;
    vDirection.m_fZ = 0.0f;
    float fNearest = AREA_LINE_NO_ROOT;
    CCreature* pNearest = NULL;
    Vector vFrom = vStart;
    float fA;
    float fB;
    float fC;
    unsigned long nIterator;
    CCreature* pOther = (CCreature*)GetFirstObject(OBJECT_TYPE_CREATURE, nIterator);
    while (pOther)
    {
        if (oidIgnore == pOther->GetId() || pOther->GetIsStunnedOrKnockedDown() ||
            !pOther->IsActive() || pOther->GetBit(GAMEOBJECT_BIT_NO_COLLIDE))
        {
            pOther = (CCreature*)GetNextObject(OBJECT_TYPE_CREATURE, nIterator);
            continue;
        }
        if (pCreature && pCreature->GetMainCombatTarget() == pOther->GetId() &&
            pOther->GetStatus(STATUS_EVASION) && pOther->GetStatusFlag(STATUS_EVASION) != 2)
        {
            pOther = (CCreature*)GetNextObject(OBJECT_TYPE_CREATURE, nIterator);
            continue;
        }

        float fSpace = pOther->GetPersonalSpace();
        vPosition = pOther->m_cPositional.m_vPosition;
        vOffset = vFrom - vPosition;
        vOffset.m_fZ = 0.0f;
        fA = vDirection * vDirection;
        fB = 2.0f * (vDirection * vOffset);
        fC = vOffset.m_fX * vOffset.m_fX + vOffset.m_fY * vOffset.m_fY - (fSpace + fRadius) * (fSpace + fRadius);
        if (fC <= 0.0f)
        {
            if (!pHitInfo && !pBlocker)
                return FALSE;
            fNearest = 0.0f;
            pNearest = pOther;
            break;
        }
        if (fA != 0.0f && GetLowestRoot(fA, fB, fC, AREA_LINE_MAX_ROOT, &fRoot))
        {
            if (!pHitInfo && !pBlocker)
                return FALSE;
            if (fRoot < fNearest)
            {
                fNearest = fRoot;
                pNearest = pOther;
            }
        }
        pOther = (CCreature*)GetNextObject(OBJECT_TYPE_CREATURE, nIterator);
    }

    if (pCreature && !pCreature->AsCPlayerCreature())
    {
        CCreature* pPlayer = (CCreature*)GetFirstObject(OBJECT_TYPE_PLAYERCREATURE, nIterator);
        if (pPlayer)
        {
            if (pCreature->GetMainCombatTarget() == pPlayer->GetId() && pPlayer->GetStatus(STATUS_EVASION) &&
                pPlayer->GetStatusFlag(STATUS_EVASION) != 2)
            {
                return TRUE;
            }
            float fSpace = pPlayer->GetPersonalSpace();
            vPosition = pPlayer->m_cPositional.m_vPosition;
            vOffset = vFrom - vPosition;
            vOffset.m_fZ = 0.0f;
            fA = vDirection * vDirection;
            fB = 2.0f * (vDirection * vOffset);
            fC = vOffset.m_fX * vOffset.m_fX + vOffset.m_fY * vOffset.m_fY - (fSpace + fRadius) * (fSpace + fRadius);
            if (fC <= 0.0f)
            {
                if (!pHitInfo && !pBlocker)
                    return FALSE;
                fNearest = 0.0f;
                pNearest = pPlayer;
            }
            else if (fA != 0.0f && GetLowestRoot(fA, fB, fC, fRoot, &fRoot))
            {
                if (!pHitInfo && !pBlocker)
                    return FALSE;
                if (fRoot < fNearest)
                {
                    fNearest = fRoot;
                    pNearest = pPlayer;
                }
            }
        }
    }

    if (pNearest)
    {
        if (pBlocker)
            *pBlocker = pNearest->GetId();
        if (pHitInfo)
        {
            vPosition = pNearest->m_cPositional.m_vPosition;
            vOffset = vFrom - vPosition;
            vOffset.m_fZ = 0.0f;
            float fLength = magnitude(vOffset);
            vOffset /= fLength;
            fNearest *= fLength;
            pHitInfo->m_oidBlocker = pNearest->GetId().m_nId;
            float fSpace = pNearest->GetPersonalSpace();
            pHitInfo->SetHitInfo(CWalkHitInfo::FAILURE_BLOCKED, vPosition + vOffset * fSpace, vOffset, vPosition, vFrom,
                                 CWalkHitInfo::INTERSECTION_LINE, vOffset);
            pHitInfo->m_fHitDistance = fNearest * fNearest;
        }
        return FALSE;
    }
    return TRUE;
}

// PC 0x0040F770
BOOL CArea::NoTriggersOnLine(const Vector& vStart, const Vector& vEnd, CObjectId oidIgnore, CWalkHitInfo* pHitInfo)
{
    BOOL bClear = TRUE;
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    unsigned long nArea = pCampaign->GetActiveAreaIndex();
    float fMinX = min(vStart.m_fX, vEnd.m_fX) - AREA_LINE_BOX_MARGIN;
    float fMaxX = max(vStart.m_fX, vEnd.m_fX) + AREA_LINE_BOX_MARGIN;
    float fMinY = min(vStart.m_fY, vEnd.m_fY) - AREA_LINE_BOX_MARGIN;
    float fMaxY = max(vStart.m_fY, vEnd.m_fY) + AREA_LINE_BOX_MARGIN;
    Vector vHit;
    Vector vNormal;
    unsigned int nTriggers = pCampaign->GetTotalListSize(nArea, OBJECT_TYPE_TRIGGER);
    for (unsigned int i = 0; i < nTriggers; i++)
    {
        CTrigger* pTrigger = (CTrigger*)pCampaign->GetTotalGameObject(nArea, OBJECT_TYPE_TRIGGER, i);
        if (pTrigger->GetId().GetDeleted() || fMaxX < pTrigger->m_cGeometry.m_fMinX || pTrigger->m_cGeometry.m_fMaxX < fMinX ||
            fMaxY < pTrigger->m_cGeometry.m_fMinY || pTrigger->m_cGeometry.m_fMaxY < fMinY)
        {
            continue;
        }
        BOOL bBlocksExit = !pTrigger->IsExitable(oidIgnore);
        BOOL bBlocksEntry = !pTrigger->IsEnterable(oidIgnore);
        if ((bBlocksExit || bBlocksEntry) && pTrigger->IntersectTrigger(vStart, vEnd, &vHit, &vNormal))
        {
            BOOL bInside = pTrigger->InTrigger(vStart);
            if ((bInside && bBlocksExit) || (!bInside && bBlocksEntry))
            {
                if (vNormal * (vStart - vHit) < 0.0f)
                    vNormal = -vNormal;
                pHitInfo->SetHitInfo(CWalkHitInfo::FAILURE_BLOCKED, vHit, vNormal, vStart, vHit, CWalkHitInfo::INTERSECTION_LINE, vNormal);
                pHitInfo->m_fHitDistance = magnitudesqr(vHit - vStart);
                bClear = FALSE;
            }
        }
    }
    return bClear;
}

// PC 0x00410B60
BOOL CArea::IntersectSubAreas(Vector vStart, Vector vEnd, CExoArrayList<CObjectId>* plSubAreas, BOOL bAll)
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    BOOL bIntersect = FALSE;
    unsigned long nArea = pCampaign->GetActiveAreaIndex();
    float fMinX = min(vStart.m_fX, vEnd.m_fX) - AREA_LINE_BOX_MARGIN;
    float fMaxX = max(vStart.m_fX, vEnd.m_fX) + AREA_LINE_BOX_MARGIN;
    float fMinY = min(vStart.m_fY, vEnd.m_fY) - AREA_LINE_BOX_MARGIN;
    float fMaxY = max(vStart.m_fY, vEnd.m_fY) + AREA_LINE_BOX_MARGIN;
    for (unsigned int i = 0; i < pCampaign->GetTotalListSize(nArea, OBJECT_TYPE_TRIGGER); i++)
    {
        CTrigger* pTrigger = (CTrigger*)pCampaign->GetTotalGameObject(nArea, OBJECT_TYPE_TRIGGER, i);
        if (pTrigger->GetId().GetDeleted() || fMaxX < pTrigger->m_cGeometry.m_fMinX || pTrigger->m_cGeometry.m_fMaxX < fMinX ||
            fMaxY < pTrigger->m_cGeometry.m_fMinY || pTrigger->m_cGeometry.m_fMaxY < fMinY)
        {
            continue;
        }
        if (pTrigger->IntersectTrigger(vStart, vEnd, NULL, NULL))
        {
            bIntersect = TRUE;
            if (plSubAreas && bAll)
                plSubAreas->Add(pTrigger->GetId());
        }
    }
    return bIntersect;
}

// PC 0x00410D30
BOOL CArea::TestDirectLine(const Vector& vStart, const Vector& vEnd, const float& fWidth, float fHeight, CWalkHitInfo* pHitInfo, CObjectId oidIgnore, BOOL bTestOnly)
{
    Vector vPosition = vStart;
    Vector vFrom;
    Vector vTo;
    CRoomSurfaceMeshHitInfo cStartHit(0xFFFFFFFF, REQUIREMENT_LIST_ALL);
    CRoomSurfaceMeshHitInfo cEndHit(0xFFFFFFFF, REQUIREMENT_LIST_ALL);
    cStartHit.m_nMaterialMask = 0;
    cEndHit.m_nMaterialMask = 0;
    CRoom* pRoom = GetRoom(vPosition, &cStartHit, NULL);
    CRoom* pStartRoom = pRoom;
    float fMinHeight = 0.0f;
    float fMaxHeight = 0.0f;
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidIgnore);
    if (pCreature && pCreature->GetStatus(STATUS_EVADING))
        return DIRECT_LINE_CLEAR;

    CWalkHitInfo cRoomInfo;
    CWalkHitInfo cPlaceableInfo;
    CWalkHitInfo cCreatureInfo;
    CWalkHitInfo cTriggerInfo;
    if (pHitInfo)
    {
        cRoomInfo = *pHitInfo;
        cPlaceableInfo = *pHitInfo;
        cCreatureInfo = *pHitInfo;
        cTriggerInfo = *pHitInfo;
    }
    BOOL bNoCreatures = FALSE;
    BOOL bNoRoom = FALSE;
    BOOL bNoTriggers = FALSE;
    cPlaceableInfo.m_oidBlocker = CObjectId::INVALID_ID;
    cCreatureInfo.m_oidBlocker = CObjectId::INVALID_ID;
    cTriggerInfo.m_oidBlocker = CObjectId::INVALID_ID;
    cPlaceableInfo.m_fHitDistance = FLT_MAX;
    cCreatureInfo.m_fHitDistance = FLT_MAX;
    cTriggerInfo.m_fHitDistance = FLT_MAX;
    vFrom = vStart;
    vTo = vEnd;
    BOOL bNoPlaceables = fWidth >= 0.0f && NoPlaceablesOnLine(vFrom, vTo, fWidth, &cPlaceableInfo, FALSE, oidIgnore);
    if (oidIgnore != CObjectId::INVALID_OID)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidIgnore);
        if (pObject == NULL || !pObject->AsCCreature() || pObject->GetBit(GAMEOBJECT_BIT_NO_COLLIDE) || bTestOnly ||
            (pObject->AsCCreature()->GetStatusFlag(STATUS_EVASION) != 2 && pObject->AsCCreature()->GetStatus(STATUS_EVASION) &&
             pObject->AsCCreature()->GetCombatState()))
        {
            bNoCreatures = TRUE;
        }
        else
        {
            if (pObject->AsCCreature())
                bNoCreatures = fWidth > 0.0f && NoCreaturesOnLine(vFrom, vTo, NULL, oidIgnore, TRUE, FALSE, NULL, TRUE, &cCreatureInfo);
        }
    }
    else
    {
        bNoCreatures = fWidth > 0.0f && NoCreaturesOnLine(vFrom, vTo, NULL, oidIgnore, TRUE, FALSE, NULL, TRUE, &cCreatureInfo);
    }
    if (pHitInfo)
    {
        int nCheckTriggers = pHitInfo->m_nReserved104;
        if (nCheckTriggers && oidIgnore != CObjectId::INVALID_OID)
            bNoTriggers = NoTriggersOnLine(vFrom, vTo, oidIgnore, &cTriggerInfo);
    }

    vFrom = vStart;
    vTo = vEnd;
    cEndHit.ClearAll(0xFFFFFFFF, REQUIREMENT_LIST_ALL);
    cEndHit.m_nMaterialMask = 0;
    CRoom* pEndRoom = GetRoom(vEnd, &cEndHit, NULL);
    CRoom** ppRooms = pRoom->GetListOfIntersectingRooms(vFrom, vTo);
    if (pEndRoom == NULL)
    {
        pEndRoom = pRoom;
        cEndHit = cStartHit;
    }
    fMinHeight = min(cStartHit.m_vHitPosition.m_fZ, cEndHit.m_vHitPosition.m_fZ) - AREA_LINE_ROOM_MARGIN;
    fMaxHeight = max(cStartHit.m_vHitPosition.m_fZ, cEndHit.m_vHitPosition.m_fZ) + fHeight + AREA_LINE_ROOM_MARGIN;
    int nResult = DIRECT_LINE_CLEAR;
    int nRoom = 0;
    while (nResult == DIRECT_LINE_CLEAR)
    {
        if (pRoom)
        {
            if (pHitInfo)
                cRoomInfo = *pHitInfo;
            cRoomInfo.m_oidBlocker = CObjectId::INVALID_ID;
            cRoomInfo.m_fHitDistance = FLT_MAX;
            bNoRoom = pRoom->NoNonWalkPolysOnRoom(vFrom, vTo, fMinHeight, fMaxHeight, fWidth, &cRoomInfo);
            if (bNoRoom)
            {
                if (ppRooms)
                {
                    if (ppRooms[nRoom] == pStartRoom)
                        nRoom++;
                    pRoom = ppRooms[nRoom++];
                }
                else
                {
                    pRoom = NULL;
                }
            }
            else
            {
                nResult = DIRECT_LINE_BLOCKED_ROOM;
            }
        }
        else
        {
            if (bNoRoom)
            {
                if (pHitInfo)
                    pHitInfo->m_nReserved100 = (int)pEndRoom;
                nResult = DIRECT_LINE_CLEAR;
            }
            else
            {
                nResult = DIRECT_LINE_BLOCKED_ROOM;
            }
            break;
        }
    }

    float fNearest = FLT_MAX;
    if (!bNoPlaceables && cPlaceableInfo.m_fHitDistance < fNearest)
    {
        if (pHitInfo)
            *pHitInfo = cPlaceableInfo;
        fNearest = cPlaceableInfo.m_fHitDistance;
        nResult = DIRECT_LINE_BLOCKED_PLACEABLE;
    }
    if (!bNoRoom && cRoomInfo.m_fHitDistance < fNearest)
    {
        if (pHitInfo)
        {
            *pHitInfo = cRoomInfo;
            pHitInfo->m_nReserved100 = (int)pRoom;
        }
        fNearest = cRoomInfo.m_fHitDistance;
        nResult = DIRECT_LINE_BLOCKED_ROOM;
    }
    if (!bNoCreatures && cCreatureInfo.m_fHitDistance < fNearest)
    {
        if (pHitInfo)
            *pHitInfo = cCreatureInfo;
        fNearest = cCreatureInfo.m_fHitDistance;
        nResult = DIRECT_LINE_BLOCKED_CREATURE;
    }
    if (!bNoTriggers && cTriggerInfo.m_fHitDistance < fNearest)
    {
        if (pHitInfo)
            *pHitInfo = cTriggerInfo;
        nResult = DIRECT_LINE_BLOCKED_TRIGGER;
    }
    return nResult;
}

// PC 0x0040FAC0
BOOL CArea::NoPlaceablesOnLine(Vector& vStart, Vector& vEnd, float fWidth, CWalkHitInfo* pHitInfo, BOOL bTestOnly, CObjectId oidIgnore)
{
    BOOL bClear = TRUE;
    float fNearest = AREA_PLACEABLE_MAX_DISTANCE;
    Vector vOffset;
    Vector vDirection = vEnd - vStart;
    float fA = vDirection * vDirection;
    Vector vLocalMin;
    Vector vLocalMax;
    Vector vCenter;
    Vector vMin;
    Vector vMax;
    float fMinHeight;
    float fMaxHeight;
    unsigned long nIterator;
    CGameObject* pObject = GetFirstObject(OBJECT_TYPE_PLACEABLE, nIterator);
    while (pObject)
    {
        CArtPlaceable* pPlaceable = pObject->AsCArtPlaceable();
        if (pPlaceable && pPlaceable->GetSurfaceMesh() && pPlaceable->GetId() != oidIgnore)
        {
            float fRadius;
            pPlaceable->GetSurfaceMesh()->GetMeshRadius(fRadius);
            if (fRadius > 0.000001f)
            {
                pPlaceable->GetSurfaceMesh()->GetMeshLocalCenter(vCenter);
                vCenter += pPlaceable->m_cPositional.m_vPosition;
                vOffset = vStart - vCenter;
                float fB = vDirection * vOffset;
                fRadius = fRadius + fWidth + AREA_PLACEABLE_MARGIN;
                float fC = vOffset * vOffset - fRadius * fRadius;
                if (fA != 0.0f ? fB * fB >= fC * fA : fC <= 0.0f)
                {
                    pPlaceable->GetSurfaceMesh()->SetWorldPosition(pPlaceable->m_cPositional.m_vPosition);
                    Quaternion qOrientation = pPlaceable->m_cAnimBase.GetModel(ANIMBASE_MODEL_BODY)->GetOrientation();
                    pPlaceable->GetSurfaceMesh()->SetOrientation(qOrientation);
                    if (pPlaceable->GetSurfaceMesh()->GetMeshBoundingBoxLocal(vLocalMin, vLocalMax))
                    {
                        Quaternion qRotation = pPlaceable->m_cAnimBase.GetModel(ANIMBASE_MODEL_BODY)->GetOrientation();
                        Matrix mRotation = qRotation.getmatrix();
                        GetRotatedAABB(mRotation, vLocalMin, vLocalMax, vMin, vMax);
                        vMin += pPlaceable->m_cPositional.m_vPosition;
                        vMax += pPlaceable->m_cPositional.m_vPosition;
                        if (CapsuleAABBIntersect(vStart, vEnd, fWidth, vMin, vMax))
                        {
                            CWalkHitInfo cHitInfo;
                            if (pHitInfo)
                            {
                                cHitInfo.m_nCheckType = pHitInfo->m_nCheckType;
                                cHitInfo.m_bIgnoreHeight = pHitInfo->m_bIgnoreHeight;
                            }
                            fMinHeight = min(vStart.m_fZ, vEnd.m_fZ) - fWidth - AREA_LINE_HEIGHT_MARGIN;
                            fMaxHeight = max(vStart.m_fZ, vEnd.m_fZ) + fWidth + AREA_LINE_HEIGHT_MARGIN;
                            if (!pPlaceable->GetSurfaceMesh()->NoNonWalkPolys(vStart, vEnd, fMinHeight, fMaxHeight, fWidth, &cHitInfo))
                            {
                                bClear = FALSE;
                                Vector vHit = cHitInfo.m_vHitPosition;
                                Vector vDistance = vHit - vStart;
                                float fDistance = vDistance * vDistance;
                                if (bTestOnly && pPlaceable->m_bTransparent)
                                {
                                    pPlaceable->m_bBlocksLine = TRUE;
                                }
                                if (fDistance < fNearest)
                                {
                                    fNearest = fDistance;
                                    if (pHitInfo == NULL)
                                    {
                                        return FALSE;
                                    }
                                    *pHitInfo = cHitInfo;
                                    pHitInfo->m_oidBlocker = pPlaceable->GetId().m_nId;
                                    pHitInfo->m_fHitDistance = fDistance;
                                }
                            }
                        }
                    }
                }
            }
        }
        pObject = GetNextObject(OBJECT_TYPE_PLACEABLE, nIterator);
    }
    return bClear;
}

// PC 0x0040F550
CRoom* CArea::GetRoom(const Vector& vPosition, CRoomSurfaceMeshHitInfo* pHitInfo, CRoom* pHint)
{
    Vector vTop(vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ + AREA_ROOM_PROBE_HEIGHT);
    Vector vBottom(vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ - AREA_ROOM_PROBE_HEIGHT);
    CRoomSurfaceMeshHitInfo cHitInfo(0xFFFFFFFF, REQUIREMENT_LIST_ALL);
    cHitInfo.ClearAll(0xFFFFFFFF, REQUIREMENT_LIST_ALL);
    cHitInfo.m_nMaterialMask = 0;
    CRoom* pFound = NULL;
    if (pHitInfo == NULL)
        pHitInfo = &cHitInfo;
    for (int nRoom = 0; nRoom < m_nRooms; nRoom++)
    {
        if (m_pRooms[nRoom].m_vBoundingBoxMin.m_fX <= vPosition.m_fX && vPosition.m_fX <= m_pRooms[nRoom].m_vBoundingBoxMax.m_fX &&
                m_pRooms[nRoom].m_vBoundingBoxMin.m_fY <= vPosition.m_fY && vPosition.m_fY <= m_pRooms[nRoom].m_vBoundingBoxMax.m_fY &&
                &m_pRooms[nRoom] != pHint && m_pRooms[nRoom].CheckAABBAll(vTop, vBottom, *pHitInfo))
        {
            pFound = &m_pRooms[nRoom];
            break;
        }
    }
    return pFound;
}

#pragma optimize("s", on)

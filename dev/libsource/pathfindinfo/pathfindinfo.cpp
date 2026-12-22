#include "pathfindinfo.h"
#include "appmanager.h"
#include "nwccreature.h"
#include "serverexoapp.h"
#include "nwsmodule.h"
#include "nwsarea.h"
#include "nwsobject.h"
#include "nwscript.h"

int nPlotPathAroundCreatureCount = 0;

int nPlotPathAroundCreatureFailCount = 0;
float fPlotAroundCreatureAditionalSpace = 0.2f;

BOOL bRenderHexTest;
int RenderHex;
#include <float.h>
#include <math.h>
#include <string.h>

const int CPathfindInformation::PATH_POINT_STARTPOINTS = 1;
const int CPathfindInformation::PATH_POINT_GRIDSTART = 2;
const int CPathfindInformation::PATH_POINT_GRIDEND = 3;
const int CPathfindInformation::PATH_POINT_PATHFIND = 4;
const int CPathfindInformation::PATH_POINT_SMOOTH = 5;
const int CPathfindInformation::SMOOTHING_START = 0;
const int CPathfindInformation::SMOOTHING_STEP_1 = 1;
const int CPathfindInformation::SMOOTHING_STEP_2 = 2;
const int CPathfindInformation::SMOOTHING_STEP_3 = 3;
const int CPathfindInformation::SMOOTHING_STEP_4 = 4;

Vector cross(const Vector& vLeft, const Vector& vRight);
Vector normalize(const Vector& vVector);
// PC 0x0061BC10 GOG 0x0061BBF0 Xbox 0x0016FA20
void CPathfindInformation::ResetInterTileSearchData()
{
    if (m_pTileOpen != NULL)
    {
        delete m_pTileOpen;
    }
    if (m_pTileClosed != NULL)
    {
        delete m_pTileClosed;
    }
    if (m_pTileParent != NULL)
    {
        delete m_pTileParent;
    }
    if (m_pTileCost != NULL)
    {
        delete m_pTileCost;
    }
    m_nField_C0 = 0;
    m_pTileOpen = NULL;
    m_pTileClosed = NULL;
    m_nField_CC = 0;
    m_pTileParent = NULL;
    m_pTileCost = NULL;
    ResetIntraTileSearchData();
}
// PC 0x0061BCD0 GOG 0x0061BCB0 Xbox 0x00170760
int CAvoidCreature::FindEntryAndExit(CPathfindInformation* pInfo)
{
    int nIntersections = 0;
    Vector vFrom;
    Vector vTo;
    if (pInfo == NULL || pInfo->m_pWayPoints == NULL || pInfo->m_nWayPointCount == 0)
    {
        return 0;
    }
    float* pWayPoints = pInfo->m_pWayPoints;
    float* pPoint = pWayPoints;
    vFrom = Vector(pPoint[0], pPoint[1], 0.0f);
    for (int nPoint = 2; nPoint < pInfo->m_nWayPointCount; nPoint += 2)
    {
        pPoint = &pWayPoints[nPoint];
        vTo = Vector(pPoint[0], pPoint[1], 0.0f);
        Vector vIntersection;
        for (int nSide = 0; nSide < 6; nSide++)
        {
            Vector vFromFirst = vFrom - m_vHexPoints[nSide];
            Vector vFromSecond = vFrom - m_vHexPoints[(nSide + 1) % 6];
            Vector vToFirst = vTo - m_vHexPoints[nSide];
            Vector vToSecond = vTo - m_vHexPoints[(nSide + 1) % 6];
            BOOL bFromFirst = vFromFirst * vFromFirst < AVOID_CREATURE_POINT_TOLERANCE_SQUARED;
            BOOL bFromSecond = vFromSecond * vFromSecond < AVOID_CREATURE_POINT_TOLERANCE_SQUARED;
            BOOL bToFirst = vToFirst * vToFirst < AVOID_CREATURE_POINT_TOLERANCE_SQUARED;
            BOOL bToSecond = vToSecond * vToSecond < AVOID_CREATURE_POINT_TOLERANCE_SQUARED;
            if (bFromFirst + bFromSecond + bToFirst + bToSecond >= 2)
            {
                if (nIntersections == 0 && (bFromFirst || bFromSecond))
                {
                    m_nExitSide = nSide;
                    m_nExitSegment = nPoint / 2;
                    m_vExitPoint = vFrom;
                    nIntersections = 1;
                }
                if (bToFirst || bToSecond)
                {
                    m_nExitSide = nSide;
                    m_nExitSegment = nPoint / 2;
                    m_vExitPoint = vTo;
                    nIntersections++;
                }
            }
            if (IntersectLineSegments2d(vFrom, vTo, m_vHexPoints[nSide],
                                       m_vHexPoints[(nSide + 1) % 6], vIntersection))
            {
                if (nIntersections == 0)
                {
                    m_nExitSide = nSide;
                    m_nExitSegment = nPoint / 2;
                    m_vExitPoint = vIntersection;
                    nIntersections = 1;
                    break;
                }
                else if (nIntersections >= 1)
                {
                    m_nEntrySide = m_nExitSide;
                    m_nEntrySegment = m_nExitSegment;
                    m_vEntryPoint = m_vExitPoint;
                    m_nExitSide = nSide;
                    m_nExitSegment = nPoint / 2;
                    m_vExitPoint = vIntersection;
                    nIntersections++;
                    break;
                }
            }
        }
        vFrom = vTo;
    }
    BOOL bFound;
    if (m_nEntrySide == -1 && m_nExitSide == -1)
    {
        bFound = FALSE;
    }
    else
    {
        if (m_nEntrySide == -1)
        {
            Vector vPoint(pWayPoints[max(0, pInfo->m_nCurrentWayPoint - 2)],
                          pWayPoints[max(1, pInfo->m_nCurrentWayPoint - 1)], 0.0f);
            m_nEntrySide = GetClosestPointTo(vPoint);
            m_nEntrySegment = max((pInfo->m_nCurrentWayPoint - 2) / 2, 0);
            m_vEntryPoint = m_vHexPoints[m_nEntrySide];
            nIntersections++;
        }
        if (m_nExitSide == -1)
        {
            Vector vPoint(pWayPoints[pInfo->m_nWayPointCount - 2],
                          pWayPoints[pInfo->m_nWayPointCount - 1], 0.0f);
            m_nExitSide = GetClosestPointTo(vPoint);
            m_nExitSegment = pInfo->m_nWayPointCount / 2;
            m_vExitPoint = m_vHexPoints[m_nExitSide];
            nIntersections++;
        }
        bFound = nIntersections >= 2;
        equal(m_vExitPoint, m_vEntryPoint);
    }
    return bFound;
}
// PC 0x0061C200 GOG 0x0061C1E0 Xbox 0x00170CD0
Vector* CAvoidCreature::FindPath(int& nPoints)
{
    int nEntrySide = m_nEntrySide;
    int nExitSide = m_nExitSide;
    if (nEntrySide == nExitSide)
    {
        Vector* pPath = new Vector[2];
        pPath[0] = m_vEntryPoint;
        pPath[1] = m_vExitPoint;
        nPoints = 2;
        return pPath;
    }
    if (m_bAvoidLeft)
    {
        return FindPath_Left(nPoints);
    }
    return FindPath_Right(nPoints);
}
// PC 0x0061C2E0 GOG 0x0061C2C0 Xbox 0x00170D60
BOOL CAvoidCreature::IsPathClear(OBJECT_ID oidCreature, Vector* pPoints,
                                 int nPoints, OBJECT_ID& oidBlocker)
{
    oidBlocker = OBJECT_INVALID;
    Vector vFrom = pPoints[0];
    Vector vTo;
    for (int i = 1; i < nPoints; i++)
    {
        memcpy(&vTo, &pPoints[i], sizeof(vTo));
        if (!SideClearOfObstructions(oidCreature, vFrom, vTo, oidBlocker))
        {
            return FALSE;
        }
        vFrom = vTo;
    }
    return TRUE;
}
// PC 0x006049D0 GOG 0x006049B0 Xbox 0x000C4DE0
void CPathfindInformation::HandlePathfindError(int nError, char* szMessage)
{
}
// PC 0x0061A130 GOG 0x0061A110 Xbox 0x0016E410
void CPathfindInformation::DeleteFirstTileFValueAlternatives()
{
    if (m_pcFirstTileFValueComputedAlternatives != NULL)
    {
        for (int i = 0; i < m_nFirstTileCount; i++)
        {
            if (m_pcFirstTileFValueComputedAlternatives[i] != NULL)
            {
                delete m_pcFirstTileFValueComputedAlternatives[i];
                m_pcFirstTileFValueComputedAlternatives[i] = NULL;
            }
        }
        if (m_pFirstTileFValue != NULL)
        {
            delete m_pFirstTileFValue;
            m_pFirstTileFValue = NULL;
        }
        if (m_pFirstTileFValue2 != NULL)
        {
            delete m_pFirstTileFValue2;
            m_pFirstTileFValue2 = NULL;
        }
        m_nFirstTileCount = 0;
        delete m_pcFirstTileFValueComputedAlternatives;
        m_pcFirstTileFValueComputedAlternatives = NULL;
    }
}

const float CAvoidCreature::LINEFACTOR = 0.86602497f;
const int CAvoidCreature::AVOIDCREATURE_SUCSESS = 1;
const int CAvoidCreature::AVOIDCREATURE_FAILED = 0;
const int CAvoidCreature::AVOIDCREATURE_STARTINHEX = -1;
const int CAvoidCreature::AVOIDCREATURE_ENDINHEX = -2;

// Dead code: not in the PC executable
void CPathfindInformation::ResetIntraTileSearchData()
{
    if (m_pcFirstTileFValueComputedAlternatives != NULL)
    {
        DeleteFirstTileFValueAlternatives();
    }
    m_nField_D8 = 0;
    m_nField_DC = 0;
    m_nField_E0 = 0;
    if (m_pField_F4 != NULL)
    {
        delete m_pField_F4;
    }
    m_pField_F4 = NULL;
}

// Dead code: not in the PC executable
void CPathfindInformation::GetFirstTileFValueAlternatives(
    int nTile, int* pnFValue, int* pnFValue2,
    CPathfindInfoIntraTileSuccessors** ppSuccessors)
{
    *pnFValue = m_pFirstTileFValue[nTile];
    *pnFValue2 = m_pFirstTileFValue2[nTile];
    *ppSuccessors = m_pcFirstTileFValueComputedAlternatives[nTile];
}

// Dead code: not in the PC executable
void CPathfindInformation::SetFirstTileFValueAlternatives(
    int nTile, int nFValue, int nFValue2,
    CPathfindInfoIntraTileSuccessors* pSuccessors)
{
    m_pFirstTileFValue[nTile] = nFValue;
    m_pFirstTileFValue2[nTile] = nFValue2;
    m_pcFirstTileFValueComputedAlternatives[nTile] = pSuccessors;
}

// Dead code: not in the PC executable
void CPathfindInformation::CreateFirstTileFValueAlternatives(int nCount)
{
    if (m_pcFirstTileFValueComputedAlternatives != NULL)
    {
        DeleteFirstTileFValueAlternatives();
    }
    m_pcFirstTileFValueComputedAlternatives =
        new CPathfindInfoIntraTileSuccessors*[nCount];
    for (int i = 0; i < nCount; i++)
    {
        m_pcFirstTileFValueComputedAlternatives[i] = NULL;
    }
    m_pFirstTileFValue = new int[nCount];
    m_pFirstTileFValue2 = new int[nCount];
    m_nFirstTileCount = nCount;
}
// PC 0x0061A1D0 GOG 0x0061A1B0 Xbox 0x0016E4B0
void CPathfindInformation::FlipStartEndPoints()
{
    float fTemp = m_fNewPointEndX;
    m_fNewPointEndX = m_fNewPointStartX;
    m_fNewPointStartX = fTemp;
    fTemp = m_fNewPointEndY;
    m_fNewPointEndY = m_fNewPointStartY;
    m_fNewPointStartY = fTemp;
    fTemp = m_fNewPointEndZ;
    m_fNewPointEndZ = m_fNewPointStartZ;
    m_fNewPointStartZ = fTemp;

    int nArea = m_oidNewPointEndArea;
    m_oidNewPointEndArea = m_oidNewPointStartArea;
    m_oidNewPointStartArea = nArea;
}
// PC 0x0061A210 GOG 0x0061A1F0 Xbox 0x0016E500
void CPathfindInformation::FlipTempEndPoints()
{
    float fTemp = m_fNewPointEndX;
    m_fNewPointEndX = m_fTempPointEndX;
    m_fTempPointEndX = fTemp;
    fTemp = m_fNewPointEndY;
    m_fNewPointEndY = m_fTempPointEndY;
    m_fTempPointEndY = fTemp;
    fTemp = m_fNewPointEndZ;
    m_fNewPointEndZ = m_fTempPointEndZ;
    m_fTempPointEndZ = fTemp;
    fTemp = m_fPointTolerance;
    m_fPointTolerance = m_fTempPointTolerance;
    m_fTempPointTolerance = fTemp;

    int nArea = m_oidNewPointEndArea;
    m_oidNewPointEndArea = m_oidTempPointEndArea;
    m_oidTempPointEndArea = nArea;
}
// PC 0x0061A250 GOG 0x0061A230 Xbox 0x0016E550
void CPathfindInformation::ComputeStepTolerance()
{
#ifdef _XBOX
    if (m_fPersonalSpace == 0.0f)
    {
        m_nStepTolerance = (int)m_fPointTolerance;
    }
    else
    {
        m_nStepTolerance = (int)(m_fPointTolerance / m_fPersonalSpace);
    }
#else
    if (m_fPersonalSpace != 0.0f)
    {
        m_nStepTolerance = (int)(m_fPointTolerance / m_fPersonalSpace);
    }
    else
    {
        m_nStepTolerance = (int)m_fPointTolerance;
    }
#endif
}
// PC 0x0061A280 GOG 0x0061A260 Xbox 0x0016E820
void CPathfindInformation::Shutdown()
{
    if (m_pWayPoints != NULL)
    {
        delete m_pWayPoints;
    }
    if (m_pWayPointsTemp != NULL)
    {
        delete m_pWayPointsTemp;
    }
    if (m_pAreaPath != NULL)
    {
        delete m_pAreaPath;
    }
    if (m_pAreaPathCost != NULL)
    {
        delete m_pAreaPathCost;
    }
    if (m_pAreaList != NULL)
    {
        delete m_pAreaList;
    }
    if (m_pTileOpen != NULL)
    {
        delete m_pTileOpen;
    }
    if (m_pTileClosed != NULL)
    {
        delete m_pTileClosed;
    }
    if (m_pTileParent != NULL)
    {
        delete m_pTileParent;
    }
    if (m_pTileCost != NULL)
    {
        delete m_pTileCost;
    }
    if (m_pcFirstTileFValueComputedAlternatives != NULL)
    {
        DeleteFirstTileFValueAlternatives();
    }
    if (m_pFirstTileFValue != NULL)
    {
        delete m_pFirstTileFValue;
        m_pFirstTileFValue = NULL;
    }
    if (m_pFirstTileFValue2 != NULL)
    {
        delete m_pFirstTileFValue2;
        m_pFirstTileFValue2 = NULL;
    }
    if (m_pGridTransTable != NULL)
    {
        delete m_pGridTransTable;
        m_pGridTransTable = NULL;
    }
    if (m_pfSmoothIntermediatePoints != NULL)
    {
        delete m_pfSmoothIntermediatePoints;
        m_pfSmoothIntermediatePoints = NULL;
    }
    if (m_pPathPointDFSPath != NULL)
    {
        delete m_pPathPointDFSPath;
        m_pPathPointDFSPath = NULL;
    }
    m_pPathPointDFSPath = NULL;
    if (m_pfSmoothFirstPoints != NULL)
    {
        m_nSmoothFirstCount = 0;
        delete m_pfSmoothFirstPoints;
        m_pfSmoothFirstPoints = NULL;
    }
    m_pfSmoothFirstPoints = NULL;
    if (m_pfSmoothSecondPoints != NULL)
    {
        m_nSmoothSecondCount = 0;
        delete m_pfSmoothSecondPoints;
        m_pfSmoothSecondPoints = NULL;
    }
    m_pfSmoothSecondPoints = NULL;
    if (m_pfSmoothFinalPoints != NULL)
    {
        m_nSmoothFinalCount = 0;
        delete m_pfSmoothFinalPoints;
        m_pfSmoothFinalPoints = NULL;
    }
    m_pfSmoothFinalPoints = NULL;
}
// PC 0x0061A440 GOG 0x0061A420 Xbox 0x0016E9E0
void CPathfindInformation::ResetGridSearchData()
{
    Vector vGridStart;
    vGridStart.m_fX = 0.0f;
    vGridStart.m_fY = 0.0f;
    vGridStart.m_fZ = 0.0f;
    m_vGridStart = vGridStart;
    Vector vGridEnd;
    vGridEnd.m_fX = 0.0f;
    vGridEnd.m_fY = 0.0f;
    vGridEnd.m_fZ = 0.0f;
    m_vGridEnd = vGridEnd;
    m_fField_164 = 700.0f;
    m_nGridTransTableDepth = 0;
    m_nGridDFSBestPathLength = 0;
    if (m_pGridDFSBestPath != NULL)
    {
        delete m_pGridDFSBestPath;
    }
    m_pGridDFSBestPath = NULL;
    m_nGridDFSBestDistance = 700;
    m_fPathPointDFSBestDistance = 100000.0f;
}
// PC 0x0061A500 GOG 0x0061A4E0 Xbox 0x0016EAB0
void CPathfindInformation::ResetWayPointData()
{
    Vector vOrigin;
    Vector vDirection;
    if (m_pWayPoints != NULL)
    {
        delete m_pWayPoints;
    }
    if (m_pWayPointsTemp != NULL)
    {
        delete m_pWayPointsTemp;
    }
    m_nWayPointCount = 0;
    m_pWayPoints = NULL;
    m_nWayPointTempCount = 0;
    m_pWayPointsTemp = NULL;
    m_nCurrentWayPoint = 0;
    m_bWayPointCut = FALSE;
    m_nWayPointCutRemaining = 0;
    vOrigin.m_fX = 0.0f;
    vOrigin.m_fY = 0.0f;
    vOrigin.m_fZ = 0.0f;
    m_vWayPointOrigin = vOrigin;
    vDirection.m_fX = 1.0f;
    vDirection.m_fY = 0.0f;
    vDirection.m_fZ = 0.0f;
    m_vWayPointDirection = vDirection;
}
// PC 0x0061A5D0 GOG 0x0061A5B0 Xbox 0x0016EB80
void CPathfindInformation::ResetPathPointSearchData()
{
    Vector vStart;
    Vector vEnd;
    vStart.m_fX = 0.0f;
    vStart.m_fY = 0.0f;
    vStart.m_fZ = 0.0f;
    m_vPathPointStart = vStart;
    vEnd.m_fX = 0.0f;
    vEnd.m_fY = 0.0f;
    vEnd.m_fZ = 0.0f;
    m_vPathPointEnd = vEnd;
    m_fPathPointSearchBound = 0;
    m_nPathPointDFSBestPathLength = 0;
    if (m_pPathPointDFSBestPath != NULL)
    {
        delete m_pPathPointDFSBestPath;
    }
    m_pPathPointDFSBestPath = NULL;
    m_fPathPointDFSBestScore = 700.0f;
    m_fPathPointDFSBestDistance = 3.402823466e+38f;
}
// PC 0x0061A690 GOG 0x0061A670 Xbox 0x0016FAE0
void CAvoidCreature::ComputeHexPoints(const Vector& vCenter,
                                     const Vector& vDirection, float fRadius)
{
    Reset();
    Vector vRadius = normalize(-vDirection);
    float fScale = fRadius / LINEFACTOR;
    vRadius *= fScale;
    Quaternion qRotation(Vector(0.0f, 0.0f, 1.0f), -1.0471976f);

    Vector vPoint;
    vPoint = vRadius + vCenter;
    m_vHexPoints[0] = vPoint;

    vRadius = qRotation * vRadius;
    vPoint = vRadius + vCenter;
    vPoint.m_fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
        g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(),
        vPoint, 1);
    m_vHexPoints[1] = vPoint;

    vRadius = qRotation * vRadius;
    vPoint = vRadius + vCenter;
    vPoint.m_fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
        g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(),
        vPoint, 1);
    m_vHexPoints[2] = vPoint;

    vRadius = qRotation * vRadius;
    vPoint = vRadius + vCenter;
    vPoint.m_fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
        g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(),
        vPoint, 1);
    m_vHexPoints[3] = vPoint;

    vRadius = qRotation * vRadius;
    vPoint = vRadius + vCenter;
    vPoint.m_fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
        g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(),
        vPoint, 1);
    m_vHexPoints[4] = vPoint;

    vRadius = qRotation * vRadius;
    vPoint = vRadius + vCenter;
    vPoint.m_fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
        g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(),
        vPoint, 1);
    m_vHexPoints[5] = vPoint;
}

// Dead code: not in the PC executable
void CAvoidCreature::Render()
{
}
// PC 0x0061B0B0 GOG 0x0061B090 Xbox 0x0016EC40
Vector* CAvoidCreature::FindPath_Left(int& nPoints)
{
    Vector aPoints[10];
    nPoints = 0;
    int nSide = m_nEntrySide;
    aPoints[nPoints] = m_vEntryPoint;
    nPoints = 1;
    aPoints[nPoints] = m_vHexPoints[nSide];
    nPoints = 2;
    if (nSide != (m_nExitSide + 1) % 6)
    {
        do
        {
            nSide = (nSide - 1) % 6;
            if (nSide < 0)
            {
                nSide = 5;
            }
            aPoints[nPoints] = m_vHexPoints[nSide];
            nPoints++;
        } while (nSide != (m_nExitSide + 1) % 6);
    }
    aPoints[nPoints] = m_vExitPoint;
    nPoints++;
    Vector* pPath = new Vector[nPoints];
    memcpy(pPath, aPoints, sizeof(Vector) * nPoints);
    return pPath;
}
// PC 0x0061B200 GOG 0x0061B1E0 Xbox 0x0016EE10
Vector* CAvoidCreature::FindPath_Right(int& nPoints)
{
    Vector aPoints[10];
    nPoints = 0;
    int nSide = (m_nEntrySide + 1) % 6;
    aPoints[nPoints] = m_vEntryPoint;
    nPoints = 1;
    aPoints[nPoints] = m_vHexPoints[nSide];
    nPoints = 2;
    while (nSide != m_nExitSide)
    {
        nSide = (nSide + 1) % 6;
        aPoints[nPoints] = m_vHexPoints[nSide];
        nPoints++;
    }
    aPoints[nPoints] = m_vExitPoint;
    nPoints++;
    Vector* pPath = new Vector[nPoints];
    memcpy(pPath, aPoints, sizeof(Vector) * nPoints);
    return pPath;
}
// PC 0x0061B330 GOG 0x0061B310 Xbox 0x0016EFC0
BOOL CAvoidCreature::SideClearOfObstructions(OBJECT_ID oidCreature,
                                             const Vector& vFrom,
                                             const Vector& vTo,
                                             OBJECT_ID& oidBlocker)
{
    oidBlocker = OBJECT_INVALID;
    CWalkHitInfo cHitInfo;
    CSWSCreature* pCreature =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidCreature);
    int nResult = -4;
    if (pCreature != NULL)
    {
        float fDistance = pCreature->GetPathfindInformation()->m_fPersonalSpace;
        float fWidth = pCreature->GetPathfindInformation()->m_fHeight;
        nResult = g_pAppManager->GetServerExoApp()->TestDirectLine(
            oidCreature,
            g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(),
            vFrom, vTo, fDistance, fWidth, 1, &cHitInfo);
    }
    if (bRenderHexTest)
    {
        Vector vStart = vFrom;
        Vector vEnd = vTo;
        vStart.m_fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
            g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(),
            vStart, 0) + 0.2f;
        vEnd.m_fZ = g_pAppManager->GetServerExoApp()->ComputeHeight(
            g_pAppManager->GetServerExoApp()->GetModule()->GetArea()->GetResRef(),
            vEnd, 0) + 0.2f;
    }
    switch (nResult)
    {
    case 1:
        return TRUE;
    case -3:
        oidBlocker = cHitInfo.m_oidBlocker;
        return FALSE;
    case -2:
    case -1:
    case 0:
        return FALSE;
    default:
        return FALSE;
    }
}

// PC 0x0061B540 GOG 0x0061B520 Xbox 0x0016F1B0
int CAvoidCreature::InsertPathSegmentBetween(int nFirstSegment,
                                             int nLastSegment,
                                             Vector* pNewPoints, int nNewPoints,
                                             CPathfindInformation* pInfo)
{
    float* pOldPoints = pInfo->m_pWayPoints;
    int nDst = 0;
    int nSkip;
    int nTotal;
    if (nFirstSegment == nLastSegment)
    {
        nTotal = pInfo->m_nWayPointCount + 2 * nNewPoints - 2;
        nSkip = 1;
    }
    else
    {
        nTotal = pInfo->m_nWayPointCount +
                 2 * (nNewPoints + nFirstSegment - nLastSegment);
        nSkip = 0;
    }

    float* pPoints = (float*)operator new(4 * nTotal);
    for (int i = 0; i < nFirstSegment; i++)
    {
        pPoints[nDst++] = pOldPoints[2 * i];
        pPoints[nDst++] = pOldPoints[2 * i + 1];
    }
    for (int j = 0; j < nNewPoints; j++)
    {
        pPoints[nDst++] = pNewPoints->m_fX;
        pPoints[nDst++] = pNewPoints->m_fY;
        pNewPoints++;
    }
    for (int k = nSkip + nLastSegment; k < pInfo->m_nWayPointCount / 2; k++)
    {
        pPoints[nDst++] = pOldPoints[2 * k];
        pPoints[nDst++] = pOldPoints[2 * k + 1];
    }
    pInfo->m_pWayPoints = NULL;
    pInfo->m_nWayPointCount = 0;
    delete pOldPoints;
    pInfo->m_pWayPoints = pPoints;
    pInfo->m_nWayPointCount = nTotal;
    return 1;
}
// PC 0x0061B660 GOG 0x0061B640 Xbox 0x0016F3B0
int CAvoidCreature::GetClosestPointTo(Vector& vPoint)
{
    float fBest = FLT_MAX;
    int nBest = -1;
    for (int i = 0; i < 6; i++)
    {
        Vector vDifference = m_vHexPoints[i] - vPoint;
        if (vDifference * vDifference < fBest)
        {
            nBest = i;
            fBest = vDifference * vDifference;
        }
    }
    return nBest;
}
// PC 0x0061B7F0 GOG 0x0061B7D0 Xbox 0x0016F560
BOOL CAvoidCreature::IsPointInHex(const Vector& vPoint)
{
    for (int i = 0; i < 6; i++)
    {
        const Vector& vStart = m_vHexPoints[i];
        const Vector& vEnd = m_vHexPoints[(i + 1) % 6];
        Vector vNormal = normalize(-cross(Vector(0.0f, 0.0f, 1.0f),
                                           vEnd - vStart));
        Vector vDirection = normalize(vPoint - vStart);
        if (vNormal * vDirection < 0.0f)
        {
            return FALSE;
        }
    }
    return TRUE;
}
// PC 0x0061B900 GOG 0x0061B8E0 Xbox 0x0016F6A0
CPathfindInformation::~CPathfindInformation()
{
    Shutdown();
}
// PC 0x0061C3B0 GOG 0x0061C390 Xbox 0x00170E30
int CAvoidCreature::PlotPathAroundCreature(CSWSCreature* pCreature,
                                           CSWSCreature* pAvoidCreature)
{
    nPlotPathAroundCreatureCount++;
    pCreature->GetPathfindInformation()->SetBlockingCreature(pAvoidCreature->GetId());
    pCreature->GetPathfindInformation()->m_vBlockingCreaturePosition = pAvoidCreature->m_vPosition;

    OBJECT_ID oidFirstBlocker = OBJECT_INVALID;
    OBJECT_ID oidSecondBlocker = OBJECT_INVALID;
    int nFirstPoints = 0;
    int nSecondPoints = 0;
    CExoString sFailureScript("k_def_pathfail01");

    for (int i = 0; i < pCreature->GetPathfindInformation()->m_nWayPointCount; i++)
    {
    }
    if (pAvoidCreature->GetReputation(pCreature->GetId(), FALSE) <= CSWSObject::MAX_HOSTILE_REPUTATION)
    {
        pCreature->GetPathfindInformation()->m_oidFoundEnemyCreature = pAvoidCreature->GetId();
        g_pVirtualMachine->RunScript(&sFailureScript, pCreature->GetId(),
                                    pCreature->GetId() != OBJECT_INVALID);
        if (pCreature->m_bCommandable)
        {
            return AVOIDCREATURE_FAILED;
        }
    }

    float fRadius;
    {
        CPathfindInformation* pCreaturePathInfo = pCreature->GetPathfindInformation();
        CPathfindInformation* pAvoidPathInfo = pAvoidCreature->GetPathfindInformation();
        fRadius = pCreaturePathInfo->GetCreaturePersonalSpace() +
                  pAvoidPathInfo->GetCreaturePersonalSpace() +
                  fPlotAroundCreatureAditionalSpace;
    }
    ComputeHexPoints(pAvoidCreature->m_vPosition, pCreature->m_vOrientation, fRadius);
    float* pWayPoints = pCreature->GetPathfindInformation()->m_pWayPoints;
    IsPointInHex(Vector(pWayPoints[0], pWayPoints[1], 0.0f));
    if (IsPointInHex(Vector(pWayPoints[pCreature->GetPathfindInformation()->GetWayPointCount() - 2],
                            pWayPoints[pCreature->GetPathfindInformation()->GetWayPointCount() - 1], 0.0f)))
    {
        return AVOIDCREATURE_ENDINHEX;
    }
    if (!FindEntryAndExit(pCreature->GetPathfindInformation()))
    {
        return AVOIDCREATURE_FAILED;
    }

    Vector* pFirstPath = FindPath(nFirstPoints);
    BOOL bFirstBlocked = !IsPathClear(pCreature->GetId(), pFirstPath, nFirstPoints, oidFirstBlocker);
    BOOL bLeft = m_bAvoidLeft;
    m_bAvoidLeft = !bLeft;
    Vector* pSecondPath = FindPath(nSecondPoints);
    BOOL bSecondBlocked = !IsPathClear(pCreature->GetId(), pSecondPath, nSecondPoints, oidSecondBlocker);
    int nFirstQuality = PATH_BLOCKED;
    int nSecondQuality = PATH_BLOCKED;
    if (!bFirstBlocked)
    {
        nFirstQuality = PATH_CLEAR;
    }
    if (bFirstBlocked && oidFirstBlocker != OBJECT_INVALID)
    {
        nFirstQuality = PATH_BLOCKED_BY_CREATURE;
    }
    if (bFirstBlocked && oidFirstBlocker == OBJECT_INVALID)
    {
        nFirstQuality = PATH_BLOCKED;
    }
    if (!bSecondBlocked)
    {
        nSecondQuality = PATH_CLEAR;
    }
    if (bSecondBlocked && oidSecondBlocker != OBJECT_INVALID)
    {
        nSecondQuality = PATH_BLOCKED_BY_CREATURE;
    }
    if (bSecondBlocked && oidSecondBlocker == OBJECT_INVALID)
    {
        nSecondQuality = PATH_BLOCKED;
    }

    int nBestPath = 0;
    if (nFirstQuality >= nSecondQuality)
    {
        if (nFirstQuality > PATH_BLOCKED)
        {
            nBestPath = 1;
        }
    }
    else if (nSecondQuality > PATH_BLOCKED)
    {
        nBestPath = 2;
    }
    BOOL bResult;
    if (nBestPath == 0)
    {
        pCreature->GetPathfindInformation()->m_oidFoundEnemyCreature = OBJECT_INVALID;
        g_pVirtualMachine->RunScript(&sFailureScript, pCreature->GetId(),
                                    pCreature->GetId() != OBJECT_INVALID);
        bResult = AVOIDCREATURE_FAILED;
    }
    else if (nBestPath == 1)
    {
        InsertPathSegmentBetween(GetEntrySegment(), GetExitSegment(), pFirstPath,
                                 nFirstPoints, pCreature->GetPathfindInformation());
        if (pCreature->GetPathfindInformation()->GetCurrentWayPoint() > m_nEntrySegment * 2)
        {
            int nSegment = m_nEntrySegment;
            if ((nSegment << 1) < 0)
            {
                nSegment = 0;
            }
            else
            {
                nSegment *= 2;
            }
            pCreature->GetPathfindInformation()->m_nCurrentWayPoint = nSegment;
        }
        if (oidFirstBlocker != OBJECT_INVALID)
        {
            CSWSCreature* pBlocker = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidFirstBlocker);
            if (pBlocker != NULL && pBlocker->GetReputation(pCreature->GetId(), FALSE) <= CSWSObject::MAX_HOSTILE_REPUTATION)
            {
                pCreature->GetPathfindInformation()->m_oidFoundEnemyCreature = oidFirstBlocker;
                g_pVirtualMachine->RunScript(&sFailureScript, pCreature->GetId(),
                                            pCreature->GetId() != OBJECT_INVALID);
            }
        }
        bResult = AVOIDCREATURE_SUCSESS;
    }
    else if (nBestPath == 2)
    {
        InsertPathSegmentBetween(GetEntrySegment(), GetExitSegment(), pSecondPath,
                                 nSecondPoints, pCreature->GetPathfindInformation());
        if (pCreature->GetPathfindInformation()->GetCurrentWayPoint() > m_nEntrySegment * 2)
        {
            int nSegment = m_nEntrySegment;
            if ((nSegment << 1) < 0)
            {
                nSegment = 0;
            }
            else
            {
                nSegment *= 2;
            }
            pCreature->GetPathfindInformation()->m_nCurrentWayPoint = nSegment;
        }
        if (oidSecondBlocker != OBJECT_INVALID)
        {
            CSWSCreature* pBlocker = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidSecondBlocker);
            if (pBlocker != NULL && pBlocker->GetReputation(pCreature->GetId(), FALSE) <= CSWSObject::MAX_HOSTILE_REPUTATION)
            {
                pCreature->GetPathfindInformation()->m_oidFoundEnemyCreature = oidSecondBlocker;
                g_pVirtualMachine->RunScript(&sFailureScript, pCreature->GetId(),
                                            pCreature->GetId() != OBJECT_INVALID);
            }
        }
        bResult = AVOIDCREATURE_SUCSESS;
    }
    for (int j = 0; j < pCreature->GetPathfindInformation()->m_nWayPointCount; j++)
    {
    }
    if (pFirstPath != NULL)
    {
        delete pFirstPath;
    }
    if (pSecondPath != NULL)
    {
        delete pSecondPath;
    }
    return bResult;
}

// Dead code: not in the PC executable
CPathfindInfoIntraTileSuccessors::CPathfindInfoIntraTileSuccessors()
{
    m_fStartX = 0.0f;
    m_fStartY = 0.0f;
    m_fEndX = 0.0f;
    m_fEndY = 0.0f;
    m_fDistance = 0.0f;
    m_nTriangle = 0;
}
// PC 0x0061C850 GOG 0x0061C830 Xbox 0x00171270
CPathfindInformation::CPathfindInformation()
{
    m_pGridDFSBestPath = NULL;
    m_oidIgnoreCreature = OBJECT_INVALID;
    Initialize();
    return;
}
// PC 0x0061C970 GOG 0x0061C950 Xbox 0x001713E0
void CPathfindInformation::ResetInterAreaPathSearchData()
{
    if (m_pAreaPath != NULL)
    {
        delete m_pAreaPath;
    }
    if (m_pAreaPathCost != NULL)
    {
        delete m_pAreaPathCost;
    }
    m_bAreaPathFound = FALSE;
    m_bAreaLegStarted = FALSE;
    m_nAreaPathLength = 0;
    m_pAreaPath = NULL;
    m_pAreaPathCost = NULL;
    ResetGridSearchData();
    ResetWayPointData();
    ResetInterTileSearchData();
    ResetPathPointSearchData();
}
// PC 0x0061C9E0 GOG 0x0061C9C0 Xbox 0x00171450
void CPathfindInformation::ResetInterAreaSearchData()
{
    if (m_pAreaList != NULL)
    {
        delete m_pAreaList;
    }
    m_bReversePoints = FALSE;
    m_bUnsmoothedPath = FALSE;
    m_bInterTileOnly = FALSE;
    m_bGenerateClosestPointPath = FALSE;
    m_nAreaListCount = 0;
    m_pAreaList = NULL;
    m_bFullComplete = TRUE;
    ResetInterAreaPathSearchData();
}
// PC 0x0061CA30 GOG 0x0061CA10 Xbox 0x001714A0
void CPathfindInformation::ResetAtEndOfPath()
{
    m_bUsePlotGridPath = FALSE;
    m_nField_40 = 0;
    m_fTempPointEndX = 0;
    m_fTempPointEndY = 0;
    m_fTempPointEndZ = 0;
    m_oidTempPointEndArea = 0;
    m_bNewPoints = FALSE;
    m_fNewPointEndX = 0;
    m_fNewPointEndY = 0;
    m_fNewPointEndZ = 0;
    m_fPointTolerance = 0;
    m_oidNewPointEndArea = 0;
    m_fNewPointStartX = 0;
    m_fNewPointStartY = 0;
    m_fNewPointStartZ = 0;
    m_oidNewPointStartArea = 0;
    ResetInterAreaSearchData();
}
// PC 0x0061B910 GOG 0x0061B8F0 Xbox 0x0016F6B0
void CPathfindInformation::Initialize()
{
    m_fPersonalSpace = 0.6f;
    m_fCreaturePersonalSpace = 0.6f;
    m_fCameraSpace = 0.6f;
    m_bClientMoving = FALSE;
    m_fHeight = 0.5f;
    m_bUnsmoothedPath = FALSE;
    m_bInterTileOnly = FALSE;
    m_bGenerateClosestPointPath = FALSE;
    m_bUsePlotGridPath = FALSE;
    m_oidSelf = OBJECT_INVALID;
    m_oidMovingTo = OBJECT_INVALID;
    m_nField_40 = 0;
    m_fTempPointEndX = 0.0f;
    m_fTempPointEndY = 0.0f;
    m_fTempPointEndZ = 0.0f;
    m_oidTempPointEndArea = 0;
    m_bNewPoints = FALSE;
    m_fNewPointEndX = 0.0f;
    m_fNewPointEndY = 0.0f;
    m_fNewPointEndZ = 0.0f;
    m_fPointTolerance = 0.0f;
    m_nStepTolerance = 0;
    m_oidNewPointEndArea = 0;
    m_fNewPointStartX = 0.0f;
    m_fNewPointStartY = 0.0f;
    m_fNewPointStartZ = 0.0f;
    m_oidNewPointStartArea = 0;
    m_bReversePoints = FALSE;
    m_bFullComplete = TRUE;
    m_nWayPointCount = 0;
    m_pWayPoints = NULL;
    m_nWayPointTempCount = 0;
    m_pWayPointsTemp = NULL;
    m_nCurrentWayPoint = 0;
    m_bAreaPathFound = FALSE;
    m_bAreaLegStarted = FALSE;
    m_nAreaPathLength = 0;
    m_pAreaPath = NULL;
    m_pAreaPathCost = NULL;
    m_nAreaListCount = 0;
    m_pAreaList = NULL;
    m_nField_C0 = 0;
    m_pTileOpen = NULL;
    m_pTileClosed = NULL;
    m_nField_CC = 0;
    m_pTileParent = NULL;
    m_pTileCost = NULL;
    m_nField_D8 = 0;
    m_nField_DC = 0;
    m_nField_E0 = 0;
    m_nFirstTileCount = 0;
    m_pcFirstTileFValueComputedAlternatives = NULL;
    m_pField_F4 = NULL;
    m_pFirstTileFValue = NULL;
    m_pFirstTileFValue2 = NULL;
    m_nMovementRate = 0;
    m_bWayPointCut = FALSE;
    m_nWayPointCutCount = 0;
    m_nWayPointCutRemaining = 0;
    m_vWayPointOrigin = Vector();
    m_vWayPointDirection = Vector(1.0f, 0.0f, 0.0f);
    m_fField_164 = 700.0f;
    m_nGridTransTableDepth = 0;
    m_pGridTransTable = NULL;
    m_vGridStart = Vector();
    m_vGridEnd = Vector();
    m_nGridDFSBestPathLength = 0;
    if (m_pGridDFSBestPath != NULL)
    {
        delete m_pGridDFSBestPath;
    }
    m_nStartPathPoint = -1;
    m_nEndPathPoint = -1;
    m_pGridDFSBestPath = NULL;
    m_nGridDFSBestDistance = 700;
    m_fPathPointDFSBestDistance = 100000.0f;
    m_oidIgnoreDoor = OBJECT_INVALID;
    m_pPathPointDFSPath = NULL;
    m_nPathPointDFSDepth = 0;
    m_pPathPointTransTable = NULL;
    m_fPathPointSearchBound = 0;
    m_nPathPointDFSBestPathLength = 0;
    m_pPathPointDFSBestPath = NULL;
    m_nPathPointState = 1;
    m_bUsePlotGridPath = FALSE;
    m_bWalkStraightLineOnly = FALSE;
    m_bField_1A0 = 0;
    m_bIgnoreCreatures = FALSE;
    m_pfSmoothIntermediatePoints = NULL;
    m_pfPathPointStartPoints = NULL;
    m_pfPathPointEndPoints = NULL;
    m_bForceLocationUpdate = FALSE;
    m_bStopAtUseRange = FALSE;
    m_nAvoidSide = 0;
    SetBlockingCreature(OBJECT_INVALID);
    m_oidFoundEnemyCreature = OBJECT_INVALID;
    m_nSmoothFirstCount = 0;
    m_pfSmoothFirstPoints = NULL;
    m_nSmoothSecondCount = 0;
    m_nSmoothFinalCount = 0;
    m_pfSmoothSecondPoints = NULL;
    m_pfSmoothFinalPoints = NULL;
    m_fTargetUseRange = 0.0f;
    m_oidUseTarget = OBJECT_INVALID;
    m_bTimeout = FALSE;
    m_nTimeoutDay = 0;
    m_nTimeoutTime = 0;
}

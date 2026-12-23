#ifndef __PATHFINDINFO_H__
#define __PATHFINDINFO_H__

class Vector;
#include "math3d.h"
#include "gameobjectarray.h"

class CSWSCreature;

class CPathfindInfoIntraTileSuccessors
{
public:
    CPathfindInfoIntraTileSuccessors();

    float m_fStartX;
    float m_fStartY;
    float m_fEndX;
    float m_fEndY;
    float m_fDistance;
    int m_nTriangle;
};

class CPathfindInformation
{
public:

    enum { GRID_SEARCH_DEPTH_ALLOWANCE = 36 };
    CPathfindInformation();
    ~CPathfindInformation();

    void Initialize();
    void Shutdown();
    void HandlePathfindError(int nError, char* szMessage);

    static const int PATH_POINT_STARTPOINTS;
    static const int PATH_POINT_GRIDSTART;
    static const int PATH_POINT_GRIDEND;
    static const int PATH_POINT_PATHFIND;
    static const int PATH_POINT_SMOOTH;
    static const int SMOOTHING_START;
    static const int SMOOTHING_STEP_1;
    static const int SMOOTHING_STEP_2;
    static const int SMOOTHING_STEP_3;
    static const int SMOOTHING_STEP_4;

    void DeleteFirstTileFValueAlternatives();
    void CreateFirstTileFValueAlternatives(int nCount);
    void GetFirstTileFValueAlternatives(int nTile, int* pnFValue, int* pnFValue2, CPathfindInfoIntraTileSuccessors** ppSuccessors);
    void SetFirstTileFValueAlternatives(int nTile, int nFValue, int nFValue2, CPathfindInfoIntraTileSuccessors* pSuccessors);
    void FlipStartEndPoints();
    void FlipTempEndPoints();
    void ComputeStepTolerance();

    void SetNewPointEndX(float fX) { m_fNewPointEndX = fX; }
    void SetNewPointEndY(float fY) { m_fNewPointEndY = fY; }
    void SetNewPointEndZ(float fZ) { m_fNewPointEndZ = fZ; }
    void SetNewPointStartX(float fX) { m_fNewPointStartX = fX; }
    void SetNewPointStartY(float fY) { m_fNewPointStartY = fY; }
    void SetNewPointStartZ(float fZ) { m_fNewPointStartZ = fZ; }
    void SetPathPointPath(unsigned long* pPath)  // PC 0x004FBEC0 GOG 0x004F3FA0 Xbox 0x0016E580
    {
        if (m_pPathPointDFSPath != NULL)
        {
            delete m_pPathPointDFSPath;
            m_pPathPointDFSPath = NULL;
        }
        m_pPathPointDFSPath = pPath;
    }
    void GetPathPointEndpoints(Vector& vStart, Vector& vEnd)  // PC 0x004FBF00 GOG 0x004F3FE0 Xbox 0x001AA210
    {
        vStart = m_vPathPointEndpointStart;
        vEnd = m_vPathPointEndpointEnd;
    }
    void SetPathPointEndpoints(const Vector& vStart, const Vector& vEnd)  // PC 0x004FBF40 GOG 0x004F4020 Xbox 0x001AA250
    {
        m_vPathPointEndpointStart = vStart;
        m_vPathPointEndpointEnd = vEnd;
    }
    void SetPathNodeStartPath(int nCount, float* pfPoints)  // PC 0x004FBF80 GOG 0x004F4060 Xbox 0x001AA290
    {
        m_nPathPointStartCount = nCount;
        if (m_pfPathPointStartPoints != NULL)
            delete m_pfPathPointStartPoints;
        m_pfPathPointStartPoints = pfPoints;
    }
    void SetPathNodeEndPath(int nCount, float* pfPoints)  // PC 0x004FBFC0 GOG 0x004F40A0 Xbox 0x001AA2D0
    {
        m_nPathPointEndCount = nCount;
        if (m_pfPathPointEndPoints != NULL)
            delete m_pfPathPointEndPoints;
        m_pfPathPointEndPoints = pfPoints;
    }
    // PC 0x004FC000 GOG 0x004F40E0 Xbox 0x0016E5C0
    void SetSmoothingFirstWayPoints(float* pfPoints)
    {
        if (m_pfSmoothFirstPoints == NULL && pfPoints != NULL)
        {
            m_pfSmoothFirstPoints = pfPoints;
        }
        else
        {
            if (m_pfSmoothFirstPoints != NULL && m_pfSmoothFirstPoints != pfPoints)
            {
                m_nSmoothFirstCount = 0;
                delete[] m_pfSmoothFirstPoints;
                m_pfSmoothFirstPoints = NULL;
            }
            m_pfSmoothFirstPoints = pfPoints;
        }
    }
    void SetSmoothingSecondWayPoints(float* pfPoints)  // PC 0x004FC050 GOG 0x004F4130 Xbox 0x0016E610
    {
        if (m_pfSmoothSecondPoints == NULL && pfPoints != NULL)
        {
            m_pfSmoothSecondPoints = pfPoints;
        }
        else
        {
            if (m_pfSmoothSecondPoints != NULL && m_pfSmoothSecondPoints != pfPoints)
            {
                m_nSmoothSecondCount = 0;
                delete[] m_pfSmoothSecondPoints;
                m_pfSmoothSecondPoints = NULL;
            }
            m_pfSmoothSecondPoints = pfPoints;
        }
    }
    void SetSmoothingThirdWayPoints(float* pfPoints)  // PC 0x004FC0A0 GOG 0x004F4180 Xbox 0x0016E660
    {
        if (m_pfSmoothFinalPoints == NULL && pfPoints != NULL)
        {
            m_pfSmoothFinalPoints = pfPoints;
        }
        else
        {
            if (m_pfSmoothFinalPoints != NULL && m_pfSmoothFinalPoints != pfPoints)
            {
                m_nSmoothFinalCount = 0;
                delete[] m_pfSmoothFinalPoints;
                m_pfSmoothFinalPoints = NULL;
            }
            m_pfSmoothFinalPoints = pfPoints;
        }
    }

    float GetStepScale() { return m_fPersonalSpace; }
    float GetHalfStep() { return m_fHeight; }

    float GetCreaturePersonalSpace() { return m_fCreaturePersonalSpace; }

    int GetAreaListCount() { return m_nAreaListCount; }
    OBJECT_ID* GetAreaList() { return m_pAreaList; }

    int GetWayPointCount() { return m_nWayPointCount; }
    int GetCurrentWayPoint() { return m_nCurrentWayPoint; }

    void ResetGridSearchData();
    void ResetWayPointData();
    void ResetPathPointSearchData();
    void ResetIntraTileSearchData();
    void ResetInterTileSearchData();
    void ResetInterAreaPathSearchData();
    void ResetInterAreaSearchData();
    void ResetAtEndOfPath();
    void SetBlockingCreature(OBJECT_ID oidCreature)  // PC 0x004F6030 GOG 0x00505820
    {
        m_oidBlockingCreature = oidCreature;
        if (oidCreature == OBJECT_INVALID)
        {
            m_vBlockingCreaturePosition = Vector();
        }
    }

    BOOL m_bClientMoving;
    float m_fPersonalSpace;
    float m_fCreaturePersonalSpace;

    float m_fTargetUseRange;
    float m_fCameraSpace;
    float m_fHeight;
    float m_fHitDistance;
    BOOL m_bUnsmoothedPath;
    BOOL m_bInterTileOnly;
    BOOL m_bGenerateClosestPointPath;
    int m_nMovementRate;
    OBJECT_ID m_oidSelf;
    OBJECT_ID m_oidMovingTo;
    OBJECT_ID m_oidIgnoreCreature;
    OBJECT_ID m_oidUseTarget;
    int m_nPlotAttempts;
    BOOL m_bTempPoints;
    float m_fTempPointEndX;
    float m_fTempPointEndY;
    float m_fTempPointEndZ;
    float m_fTempPointTolerance;
    OBJECT_ID m_oidTempPointEndArea;
    BOOL m_bNewPoints;
    float m_fNewPointEndX;
    float m_fNewPointEndY;
    float m_fNewPointEndZ;
    float m_fPointTolerance;
    int m_nStepTolerance;
    OBJECT_ID m_oidNewPointEndArea;
    float m_fNewPointStartX;
    float m_fNewPointStartY;
    float m_fNewPointStartZ;
    OBJECT_ID m_oidNewPointStartArea;
    BOOL m_bReversePoints;
    BOOL m_bFullComplete;
    int m_nWayPointCount;
    float* m_pWayPoints;
    int m_nWayPointTempCount;
    float* m_pWayPointsTemp;
    int m_nCurrentWayPoint;
    BOOL m_bAreaPathFound;
    BOOL m_bAreaLegStarted;
    int m_nAreaPathLength;
    int* m_pAreaPath;
    int* m_pAreaPathCost;
    int m_nAreaListCount;
    OBJECT_ID* m_pAreaList;

    OBJECT_ID m_oidIgnoreDoor;
    int m_nInterTileDeniedExits;
    int* m_pTileOpen;
    int* m_pTileClosed;
    int m_nTilesToBeExplored;
    int* m_pTileParent;
    int* m_pTileCost;
    BOOL m_bFirstTileSearching;
    float m_fFirstTileFValue;
    BOOL m_bFirstTileFValueInProgress;
    int m_nFirstTileCount;
    int* m_pFirstTileFValue;
    int* m_pFirstTileFValue2;
    CPathfindInfoIntraTileSuccessors** m_pcFirstTileFValueComputedAlternatives;
    int* m_pcFirstTileHashTable;
    BOOL m_bWayPointCut;
    int m_nWayPointCutState;
    char m_nWayPointCutCount;
    int m_nWayPointCutRemaining;
    Vector m_vWayPointOrigin;
    Vector m_vWayPointDirection;
    int m_nGridSideDistance;
    int m_nGridSearchTargetStepDistance;
    int m_nGridUpDistance;
    Vector m_vGridSearchZeroLocation;
    Vector m_vGridSearchStepX;
    Vector m_vGridSearchStepY;
    Vector m_vGridSearchStepZ;

    int* m_pnGridStepsArray;
    int m_nGridStepsTaken;
    float m_fField_164;
    int m_nGridTransTableDepth;
    int* m_pGridTransTable;
    Vector m_vGridStart;
    Vector m_vGridEnd;

    int m_nPathToClosestPointSize;
    int* m_pnPathToClosestPointArray;
    int m_nPathToClosestPointDistance;
    BOOL m_bUsePlotGridPath;
    BOOL m_bWalkStraightLineOnly;

    int m_nDirectLineResult;
    char m_nTileSearchedCount;
    int m_nStartPathPoint;
    int m_nEndPathPoint;
    unsigned long* m_pPathPointDFSPath;
    int m_nPathPointDFSDepth;
    void* m_pPathPointTransTable;
    Vector m_vPathPointStart;
    Vector m_vPathPointEnd;
    float m_fPathPointSearchBound;
    float m_fPathPointDFSBestDistance;
    unsigned long* m_pPathPointDFSBestPath;
    int m_nPathPointDFSBestPathLength;
    int m_nPathPointState;
    Vector m_vPathPointEndpointStart;
    Vector m_vPathPointEndpointEnd;
    int m_nPathPointStartCount;
    float* m_pfPathPointStartPoints;
    int m_nPathPointEndCount;
    float* m_pfPathPointEndPoints;
    float m_fPathPointDFSBestScore;
    BOOL m_bIgnoreCreatures;
    int m_nSmoothingStep;
    int m_nSmoothFirstCount;
    float* m_pfSmoothFirstPoints;
    int m_nSmoothSecondCount;
    int m_nSmoothFinalCount;
    float* m_pfSmoothSecondPoints;
    float* m_pfSmoothFinalPoints;
    int m_nSmoothCurrentNode;
    int m_nSmoothIntermediateCount;
    float* m_pfSmoothIntermediatePoints;
    BOOL m_bForceLocationUpdate;
    BOOL m_bStopAtUseRange;
    int m_nAvoidSide;
    // PC 0x00541EB0 GOG 0x00541FD0 Xbox 0x001CA960
    void SetTargetPosition(const Vector& vPosition) { m_vTargetPosition = vPosition; }
    Vector m_vTargetPosition;
    OBJECT_ID m_oidBlockingCreature;
    Vector m_vBlockingCreaturePosition;
    OBJECT_ID m_oidFoundEnemyCreature;

    int m_nBumpCount;
    BOOL m_bTimeout;
    int m_nTimeoutDay;
    int m_nTimeoutTime;
};

#define AVOID_CREATURE_POINT_TOLERANCE_SQUARED 0.001f

class CAvoidCreature
{
public:

    enum
    {
        PATH_BLOCKED = 0,
        PATH_BLOCKED_BY_CREATURE = 1,
        PATH_CLEAR = 2
    };
    CAvoidCreature();
    void Reset()  // PC 0x00541ED0 GOG 0x00541FF0 Xbox 0x0016E6B0
    {
        m_vHexPoints[0] = Vector();
        m_vHexPoints[1] = Vector();
        m_vHexPoints[2] = Vector();
        m_vHexPoints[3] = Vector();
        m_vHexPoints[4] = Vector();
        m_vHexPoints[5] = Vector();
        m_nEntrySegment = -1;
        m_nEntrySide = -1;
        m_vEntryPoint = Vector();
        m_nExitSegment = -1;
        m_nExitSide = -1;
        m_vExitPoint = Vector();
    }

    int GetEntrySegment() { return m_nEntrySegment; }
    int GetExitSegment() { return m_nExitSegment; }
    int InsertPathSegmentBetween(int nFirstSegment, int nLastSegment,
                                 Vector* pNewPoints, int nNewPoints,
                                 CPathfindInformation* pInfo);

    static const float LINEFACTOR;
    static const int AVOIDCREATURE_SUCSESS;
    static const int AVOIDCREATURE_FAILED;
    static const int AVOIDCREATURE_STARTINHEX;
    static const int AVOIDCREATURE_ENDINHEX;

    void ComputeHexPoints(const Vector& vCenter, const Vector& vDirection,
                         float fRadius);
    void Render();
    BOOL SideClearOfObstructions(OBJECT_ID oidCreature, const Vector& vFrom,
                                 const Vector& vTo, OBJECT_ID& oidBlocker);
    BOOL IsPathClear(OBJECT_ID oidCreature, Vector* pPoints, int nPoints,
                     OBJECT_ID& oidBlocker);
    int GetClosestPointTo(Vector& vPoint);
    BOOL IsPointInHex(const Vector& vPoint);
    BOOL FindEntryAndExit(CPathfindInformation* pInfo);
    Vector* FindPath_Left(int& nPoints);
    Vector* FindPath_Right(int& nPoints);
    Vector* FindPath(int& nPoints);
    int PlotPathAroundCreature(CSWSCreature* pCreature,
                               CSWSCreature* pAvoidCreature);

    BOOL m_bAvoidLeft;
    Vector m_vHexPoints[6];
    int m_nEntrySegment;
    int m_nEntrySide;
    Vector m_vEntryPoint;
    int m_nExitSegment;
    int m_nExitSide;
    Vector m_vExitPoint;
};

#endif

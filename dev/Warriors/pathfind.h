#ifndef _PATHFIND_H_
#define _PATHFIND_H_

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "cobjectid.h"

class CGameObject;

// The cost of a cell of the hex grid: 1 to PATH_COST_MAX can be walked
#define PATH_COST_OPEN              1
#define PATH_COST_MAX               252
#define PATH_COST_CREATURE          253
#define PATH_COST_BLOCKED           254
#define PATH_COST_INVALID           255

// What AddObjectToCosts adds for a creature and its six neighbours
#define PATH_COST_PLAYER_NEIGHBOUR  25
#define PATH_COST_CREATURE_CELL     25
#define PATH_COST_CREATURE_NEIGHBOUR 5

#define PATH_NODE_POOL_SIZE         8192

// The result of CPathEngine::FindPath
#define PATHFIND_SUCCESS            0
#define PATHFIND_FAILED             3
#define PATHFIND_TIMEOUT            4

// A cell outside the hex grid, and the sides of a cell
#define GRID_CELL_INVALID           0xFFFFFFFF
#define GRID_CELL_NEIGHBOURS        6

// A search without a time limit
#define PATHFIND_NO_TIME_LIMIT      0xFFFFFFFF
#define MICROSECONDS_PER_MILLISECOND 1000

///////////////////////////////////////////////////////////////////////////////
//  CGridPatch
//
//  A block of cell costs laid over the grid (a door or a placeable state).
///////////////////////////////////////////////////////////////////////////////

class CGridPatch
{
public:
    CGridPatch();
    CGridPatch(int nCells, int nWidth, int nFirstCell) { Init(nCells, nWidth, nFirstCell); }
    ~CGridPatch();

    BOOL Init(int nCells, int nWidth, int nFirstCell);
    int GetCostByPatchIndex(int);
    void SetCostByPatchIndex(int, unsigned char);

    int m_nCells;                           // +0
    int m_nWidth;                           // +4
    unsigned char* m_pCosts;                // +8
    int m_nFirstCell;                       // +12
};

///////////////////////////////////////////////////////////////////////////////
//  CGrid
//
//  The hex grid of an area: rows of cells, odd rows shifted by half a cell.
///////////////////////////////////////////////////////////////////////////////

class CGrid
{
public:
    CGrid();
    ~CGrid();

    BOOL Init(int nRows, int nColumns, float fCellSize, float fOriginX, float fOriginY, unsigned char* pCosts);
    unsigned short EstimateCost(unsigned long nFromCell, unsigned long nToCell);
    void DebugRender();
    static const int DISPLAY_GRID;
    Vector GetCenterOfCell(unsigned long nCell);
    Vector GetVertexOfCell(unsigned long nCell, int nVertex);
    BOOL CellContainsPoint(unsigned long nCell, float fX, float fY);
    unsigned long GetCellAtPoint(float fX, float fY, BOOL bClamp);
    unsigned long GetNeighbourOfCell(unsigned long nCell, int nDirection);
    BOOL IsNeighbour(unsigned long nCell, unsigned long nOtherCell);
    int ApplyGridPatch(CGridPatch* pPatch);

    BOOL IsBlocked(unsigned long nCell)
    {
        if (m_pBlocked)
            return (m_pBlocked[nCell >> 5] & (1 << (nCell & 31))) != 0;
        return FALSE;
    }
    int GetCost(unsigned long nCell);
    BOOL CheckSegmentEdgeIntercept(unsigned long, Vector&, Vector&);
    Vector GetVertexFromCenter(Vector, int);
    unsigned char GetCellCost(unsigned long nCell) { return m_pCosts[nCell]; }
    // PC 0x00475C50
    void SetAllBlocked(unsigned char nValue)
    {
        if (m_pBlocked)
        {
            memset(m_pBlocked, nValue, ((m_nCells + 31) >> 5) * sizeof(unsigned long));
        }
    }
    void SetBlocked(unsigned long nCell)
    {
        if (m_pBlocked)
        {
            m_pBlocked[nCell >> 5] |= 1 << (nCell & 31);
        }
    }
    void ClearBlocked(unsigned long nCell)
    {
        if (m_pBlocked)
        {
            m_pBlocked[nCell >> 5] &= ~(1 << (nCell & 31));
        }
    }

    float m_fWidth;                         // +0
    float m_fHeight;                        // +4
    int m_nRows;                            // +8
    int m_nColumns;                         // +12
    int m_nCells;                           // +16
    unsigned char* m_pCosts;                // +20
    unsigned long* m_pBlocked;              // +24, one bit per cell
    float m_fCellSize;                      // +28, centre to corner
    float m_fHalfCellSize;                  // +32
    float m_fHalfCellWidth;                 // +36, centre to side
    float m_fOriginX;                       // +40
    float m_fOriginY;                       // +44
};

///////////////////////////////////////////////////////////////////////////////
//  CPathNode
///////////////////////////////////////////////////////////////////////////////

class CPathNode
{
public:
    CPathNode();
    ~CPathNode() {}

    unsigned short m_nCost;                 // +0
    unsigned short m_nEstimate;             // +2
    CPathNode* m_pParent;                   // +4
    CPathNode* m_pNext;                     // +8
    unsigned long m_nCell;                  // +12
};

///////////////////////////////////////////////////////////////////////////////
//  CPathList
//
//  A list of nodes sorted by their cost and estimate.
///////////////////////////////////////////////////////////////////////////////

class CPathList
{
public:
    CPathList()
    {
        m_pHead = NULL;
        m_nNodes = 0;
    }

    void Reset()
    {
        m_nNodes = 0;
        m_pHead = NULL;
    }
    void AddNode(CPathNode* pNode, BOOL bAtHead);
    void RemoveNode(unsigned long nCell);
    CPathNode* PopNode();
    CPathNode* GetNode(unsigned long nCell);
    void ClearList();

    CPathNode* m_pHead;                     // +0
    int m_nNodes;                           // +4
};

///////////////////////////////////////////////////////////////////////////////
//  CPathNodePool
///////////////////////////////////////////////////////////////////////////////

class CPathNodePool
{
public:
    CPathNodePool(unsigned long nNodes);
    ~CPathNodePool()
    {
        delete[] m_pNodes;
        m_pFreeNodes = NULL;
    }

    CPathNode* RequestNode();
    void ReturnNode(CPathNode* pNode);
    unsigned long GetUsedNodes() { return m_nUsedNodes; }

    unsigned long m_nNodes;                 // +0
    CPathNode* m_pNodes;                    // +4
    CPathNode* m_pFreeNodes;                // +8
    unsigned long m_nUsedNodes;             // +12
};

///////////////////////////////////////////////////////////////////////////////
//  CPathInfo
//
//  The path a creature walks (76 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPathInfo
{
public:
    CPathInfo();
    ~CPathInfo();

    void SetNonSearchDestination(Vector& vDestination);
    // [INFERRED] names after CPathfindInformation::GetFullComplete: FindPath takes these fields as inline return values
    unsigned long GetEndCell() { return m_nEndCell; }
    BOOL GetPathFound() { return m_bPathFound; }
    BOOL GetSearching() { return m_bSearching; }

    CPathList* m_pOpenList;                 // +0
    CPathList* m_pClosedList;               // +4
    CPathList* m_pPath;                     // +8
    unsigned long m_nStartCell;             // +12
    unsigned long m_nEndCell;               // +16
    Vector m_vDestination;                  // +20
    CObjectId m_oidIgnore;                  // +32
    unsigned char m_bInitialised;           // +36
    BOOL m_bPathFound;                       // +40
    BOOL m_bSearching;                       // +44
    unsigned long m_nMaxNodes;              // +48
    unsigned long m_nTimeLimit;             // +52, in milliseconds
    float m_fArriveDistance;                // +56
    BOOL m_bKeepOrientation;                 // +60, does not turn to its path
    float m_fMoveSpeed;                     // +64, 0: by its animation
    float m_fArriveDistanceSquared;         // +68
    CGameObject* m_pCreature;               // +72
};

///////////////////////////////////////////////////////////////////////////////
//  CPathEngine
//
//  Finds the paths of the creatures over the grid of an area.
///////////////////////////////////////////////////////////////////////////////

class CPathCostChange
{
public:
    unsigned long m_nCell;                  // +0
    unsigned char m_nCost;                  // +4, the cost before the change
};

class CPathEngine
{
public:
    CPathEngine();
    ~CPathEngine();

    void ClearPathInfo(CPathInfo* pPathInfo);
    void ClearLists(CPathInfo* pPathInfo);
    BOOL InitPathInfo(unsigned long nStartCell, unsigned long nEndCell, Vector& vDestination, CObjectId oidIgnore, CPathInfo* pPathInfo, unsigned long nMaxNodes, unsigned long nTimeLimit);
    void ResetCreatureCosts();
    CGrid* GetGrid() { return m_pGrid; }
    unsigned char FindPath(CPathInfo* pPathInfo);
    void ComputeCreatureCosts(CPathInfo* pPathInfo);
    BOOL IsLineWalkable(const Vector& vStart, const Vector& vEnd, CPathInfo* pPathInfo, unsigned char nCost, unsigned long oidIgnore);
    void SmoothPath(CPathInfo* pPathInfo);
    BOOL IsWalkable(CPathNode* pFrom, CPathNode* pTo, CPathInfo* pPathInfo);
    void AddObjectToCosts(unsigned long nCell, unsigned char nCost, unsigned char nNeighbourCost);

    CPathNodePool* m_pNodePool;             // +0
    CGrid* m_pGrid;                         // +4
    CPathCostChange* m_pCostChanges;        // +8
    int m_nMaxCostChanges;                  // +12
    int m_nCostChanges;                     // +16
};

#endif

///////////////////////////////////////////////////////////////////////////////
//  pathfind.cpp
//
//  The hex grid of an area and the path finding of the creatures over it.
///////////////////////////////////////////////////////////////////////////////

#include <float.h>
#include "pathfind.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "carea.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "ctrigger.h"

extern const BOOL RenderHexGrid = FALSE;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00475C90
BOOL SameSide(const Vector& vPoint1, const Vector& vPoint2, const Vector& vLineStart, const Vector& vLineEnd)
{
    Vector vLine(vLineEnd.m_fX - vLineStart.m_fX, vLineEnd.m_fY - vLineStart.m_fY, 0.0f);
    Vector vToPoint1(vPoint1.m_fX - vLineStart.m_fX, vPoint1.m_fY - vLineStart.m_fY, 0.0f);
    Vector vToPoint2(vPoint2.m_fX - vLineStart.m_fX, vPoint2.m_fY - vLineStart.m_fY, 0.0f);
    Vector vCross1;
    vCross1 = cross(vLine, vToPoint1);
    Vector vCross2;
    vCross2 = cross(vLine, vToPoint2);
    return vCross1 * vCross2 >= 0.0f;
}

static BOOL PointInTriangle(const Vector& vPoint, const Vector& vA, const Vector& vB, const Vector& vC)
{
    BOOL bSideA = SameSide(vPoint, vA, vB, vC);
    BOOL bSideB = SameSide(vPoint, vB, vA, vC);
    BOOL bSideC = SameSide(vPoint, vC, vA, vB);
    return bSideA == bSideB && bSideB == bSideC;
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

// PC 0x00475D80
CGrid::CGrid()
{
    m_nRows = 0;
    m_nColumns = 0;
    m_fWidth = 0.0f;
    m_fHeight = 0.0f;
    m_nCells = 0;
    m_pCosts = NULL;
    m_pBlocked = NULL;
    m_fCellSize = 0.0f;
    m_fHalfCellSize = 0.0f;
    m_fHalfCellWidth = 0.0f;
}

// PC 0x00475DB0
BOOL CGrid::Init(int nRows, int nColumns, float fCellSize, float fOriginX, float fOriginY, unsigned char* pCosts)
{
    if (nRows <= 0 || nColumns <= 0)
    {
        return FALSE;
    }

    m_nCells = nRows * nColumns;
    m_pCosts = new unsigned char[m_nCells];
    BOOL bResult;
    if (m_pCosts != NULL)
    {
        m_nRows = nRows;
        m_nColumns = nColumns;
        m_pBlocked = new unsigned long[(m_nCells + 31) >> 5];
        memset(m_pBlocked, 0, ((m_nCells + 31) >> 5) * sizeof(unsigned long));

        float fCellWidth = fCellSize * 1.7320508f;
        m_fWidth = m_nColumns * fCellWidth + fCellWidth * 0.5f;
        m_fHeight = (m_nRows * 1.5f + 0.5f) * fCellSize;
        m_fCellSize = fCellSize;
        m_fHalfCellWidth = fCellWidth * 0.5f;
        m_fHalfCellSize = fCellSize * 0.5f;
        m_fOriginX = fOriginX;
        m_fOriginY = fOriginY;

        for (int nRow = 0; nRow < m_nRows; nRow++)
        {
            for (int nColumn = 0; nColumn < m_nColumns; nColumn++)
            {
                int nCell = nColumn + nRow * m_nColumns;
                if (pCosts[nCell] < PATH_COST_MAX)
                {
                    m_pCosts[nCell] = pCosts[nCell] + 1;
                }
                else
                {
                    m_pCosts[nCell] = pCosts[nCell];
                }
            }
        }
        bResult = TRUE;
    }
    else
    {
        m_nRows = 0;
        m_nColumns = 0;
        m_pBlocked = NULL;
        m_fWidth = 0.0f;
        m_fHeight = 0.0f;
        m_nCells = 0;
        m_fCellSize = 0.0f;
        m_fHalfCellSize = 0.0f;
        m_fHalfCellWidth = 0.0f;
        bResult = FALSE;
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CGrid::CGrid():  Could not allocate memory for cell list.");
    }
    return bResult;
}

// PC 0x00475F30
CGrid::~CGrid()
{
    delete[] m_pCosts;
    delete[] m_pBlocked;
}

// PC 0x00475F50
unsigned short CGrid::EstimateCost(unsigned long nFromCell, unsigned long nToCell)
{
    int nFromRow = nFromCell / m_nColumns;
    int nFromColumn = nFromCell % m_nColumns;
    int nToRow = nToCell / m_nColumns;
    int nToColumn = nToCell % m_nColumns;
    int nColumns = nFromColumn - nToColumn;
    if (nColumns < 0)
    {
        nColumns = -nColumns;
    }
    int nRows = nFromRow - nToRow;
    if (nRows < 0)
    {
        nRows = -nRows;
    }
    return nRows + nColumns;
}

void CGrid::DebugRender()
{
}

// PC 0x00475F80
Vector CGrid::GetCenterOfCell(unsigned long nCell)
{
    unsigned long nColumn = nCell % m_nColumns;
    unsigned long nRow = (unsigned long)((float)nCell / m_nColumns);
    float fX;
    if ((nRow & 1) == 0)
    {
        fX = m_fOriginX + nColumn * m_fHalfCellWidth * 2.0f;
    }
    else
    {
        fX = m_fOriginX + (nColumn * 2.0f + 1.0f) * m_fHalfCellWidth;
    }
    return Vector(fX, nRow * m_fCellSize * 1.5f + m_fOriginY, 0.0f);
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

// PC 0x00476040
Vector CGrid::GetVertexOfCell(unsigned long nCell, int nVertex)
{
    Vector vVertex;
    vVertex = GetCenterOfCell(nCell);
    switch (nVertex)
    {
    case 0:
        vVertex.m_fY += m_fCellSize;
        break;
    case 1:
        vVertex.m_fX += m_fHalfCellWidth;
        vVertex.m_fY += m_fHalfCellSize;
        break;
    case 2:
        vVertex.m_fX += m_fHalfCellWidth;
        vVertex.m_fY -= m_fHalfCellSize;
        break;
    case 3:
        vVertex.m_fY -= m_fCellSize;
        break;
    case 4:
        vVertex.m_fX -= m_fHalfCellWidth;
        vVertex.m_fY -= m_fHalfCellSize;
        break;
    case 5:
        vVertex.m_fX -= m_fHalfCellWidth;
        vVertex.m_fY += m_fHalfCellSize;
        break;
    default:
        EXOASSERTMSG(nVertex < 6, "Bad Vertex in GetVertexOfCell");
        break;
    }
    return vVertex;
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
// Dead code: not in the PC executable
Vector CGrid::GetVertexFromCenter(Vector vCenter, int nVertex)
{
    switch (nVertex)
    {
    case 0:
        vCenter.m_fY += m_fCellSize;
        break;
    case 1:
        vCenter.m_fX += m_fHalfCellWidth;
        vCenter.m_fY += m_fHalfCellSize;
        break;
    case 2:
        vCenter.m_fX += m_fHalfCellWidth;
        vCenter.m_fY -= m_fHalfCellSize;
        break;
    case 3:
        vCenter.m_fY -= m_fCellSize;
        break;
    case 4:
        vCenter.m_fX -= m_fHalfCellWidth;
        vCenter.m_fY -= m_fHalfCellSize;
        break;
    case 5:
        vCenter.m_fX -= m_fHalfCellWidth;
        vCenter.m_fY += m_fHalfCellSize;
        break;
    default:
        EXOASSERTMSG(nVertex < 6, "Bad Vertex in GetVertexFromCenter");
        break;
    }
    return vCenter;
}

// PC 0x00476160
BOOL CGrid::CellContainsPoint(unsigned long nCell, float fX, float fY)
{
    Vector vPoint;
    if (nCell == GRID_CELL_INVALID)
    {
        return FALSE;
    }

    Vector vCenter;
    vCenter = GetCenterOfCell(nCell);
    if ((fX - vCenter.m_fX) * (fX - vCenter.m_fX) + (fY - vCenter.m_fY) * (fY - vCenter.m_fY) > m_fCellSize)
    {
        return FALSE;
    }

    vPoint.m_fX = fX;
    vPoint.m_fY = fY;
    vPoint.m_fZ = 0.0f;
    for (int nVertex = 0; nVertex < 6; nVertex++)
    {
        int nNextVertex = nVertex + 1;
        if (nNextVertex == 6)
        {
            nNextVertex = 0;
        }
        if (PointInTriangle(vPoint, GetVertexOfCell(nCell, nVertex), GetVertexOfCell(nCell, nNextVertex), vCenter))
        {
            return TRUE;
        }
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CGrid::CheckSegmentEdgeIntercept(unsigned long nCell, Vector& vStart, Vector& vEnd)
{
    Vector vIntersection;
    for (int nVertex = 0; nVertex < 6; nVertex++)
    {
        int nNextVertex = nVertex + 1;
        if (nNextVertex > 5)
        {
            nNextVertex = 0;
        }
        if (IntersectLineSegments2d(vStart, vEnd, GetVertexOfCell(nCell, nVertex), GetVertexOfCell(nCell, nNextVertex), vIntersection, false, false, false, false))
        {
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x00476B60
unsigned long CGrid::GetCellAtPoint(float fX, float fY, BOOL bClamp)
{
    BOOL bOnRowEdge = FALSE;
    if (m_nCells == 0)
    {
        return GRID_CELL_INVALID;
    }

    if (bClamp)
    {
        fX = max(fX, m_fOriginX);



        fX = min(fX, m_fOriginX + m_fWidth);



        fY = max(fY, m_fOriginY);


        fY = min(fY, m_fHeight + m_fOriginY);



    }

    float fGridX = fX - m_fOriginX;
    float fGridY = (fY - m_fOriginY) / m_fCellSize - 0.5;
    int nRow;
    if (fGridY < 0.0f)
    {
        nRow = 0;
    }
    else
    {
        if ((int)(fGridY + fGridY) % 3)
        {
            nRow = 1 - (int)(fGridY * -2.0f) / 3;
        }
        else
        {
            nRow = (int)(fGridY + fGridY) / 3;
            bOnRowEdge = TRUE;
        }
    }
    float fColumnX = fGridX;
    if (nRow % 2)
    {
        fColumnX = fGridX - m_fHalfCellWidth;
    }
    int nColumn = (int)(fColumnX / (m_fHalfCellWidth + m_fHalfCellWidth));
    unsigned long nCell = nColumn + nRow * m_nColumns;
    if (bOnRowEdge)
    {
        if (!CellContainsPoint(nCell, fX, fY))
        {
            int nDirection;
            for (nDirection = 0; nDirection < GRID_CELL_NEIGHBOURS; nDirection++)
            {
                if (CellContainsPoint(GetNeighbourOfCell(nCell, nDirection), fX, fY) == TRUE)
                {
                    return GetNeighbourOfCell(nCell, nDirection);
                }
            }

            if (nColumn % 2 == 0)
            {
                nCell = GetNeighbourOfCell(nCell, 5);
                if (CellContainsPoint(nCell, fX, fY))
                {
                    return nCell;
                }
                for (nDirection = 0; nDirection < GRID_CELL_NEIGHBOURS; nDirection++)
                {
                    if (CellContainsPoint(GetNeighbourOfCell(nCell, nDirection), fX, fY) == TRUE)
                    {
                        return GetNeighbourOfCell(nCell, nDirection);
                    }
                }
            }
            else
            {
                nCell = GetNeighbourOfCell(nCell, 0);
                if (CellContainsPoint(nCell, fX, fY))
                {
                    return nCell;
                }
                for (nDirection = 0; nDirection < GRID_CELL_NEIGHBOURS; nDirection++)
                {
                    if (CellContainsPoint(GetNeighbourOfCell(nCell, nDirection), fX, fY) == TRUE)
                    {
                        return GetNeighbourOfCell(nCell, nDirection);
                    }
                }
            }
        }
        return nCell;
    }

    if (!CellContainsPoint(nCell, fX, fY)) {



    for (int nDirection = 0; nDirection < GRID_CELL_NEIGHBOURS; nDirection++)
    {
        if (CellContainsPoint(GetNeighbourOfCell(nCell, nDirection), fX, fY) == TRUE)
        {
            return GetNeighbourOfCell(nCell, nDirection);
        }
    }
    return nCell; } return nCell;
}

// PC 0x004762B0
unsigned long CGrid::GetNeighbourOfCell(unsigned long nCell, int nDirection)
{
    unsigned long nNeighbour = GRID_CELL_INVALID;
    if (nCell != GRID_CELL_INVALID)
    {
        int nRows = m_nRows;
        int nColumns = m_nColumns;
        int nRow = nCell / nColumns;
        int nColumn = nCell % nColumns;
        switch (nDirection)
        {
        case 0:
            if (nColumn != nColumns - 1)
            {
                if (nRow < nRows - 1)
                {
                    if (nRow % 2)
                    {
                        nNeighbour = nCell + nColumns + 1;
                    }
                    else
                    {
                        nNeighbour = nCell + nColumns;
                    }
                }
            }
            else if (nRow % 2 == 0 && nRow < nRows - 1)
            {
                nNeighbour = nCell + nColumns;
            }
            break;
        case 1:
            if (nColumn != nColumns - 1)
            {
                nNeighbour = nCell + 1;
            }
            break;
        case 2:
            if (nRow > 0)
            {
                if (nColumn != nColumns - 1)
                {
                    if (nRow % 2 == 0)
                    {
                        nNeighbour = nCell - nColumns;
                    }
                    else
                    {
                        nNeighbour = nCell - nColumns + 1;
                    }
                }
                else if (nRow % 2 == 0)
                {
                    nNeighbour = nCell - nColumns;
                }
            }
            break;
        case 3:
            if (nColumn > 0)
            {
                if (nRow > 0)
                {
                    if (nRow % 2)
                    {
                        nNeighbour = nCell - nColumns;
                    }
                    else
                    {
                        nNeighbour = nCell - nColumns - 1;
                    }
                }
            }
            else if (nRow % 2)
            {
                nNeighbour = nCell - nColumns;
            }
            break;
        case 4:
            if (nColumn > 0)
            {
                nNeighbour = nCell - 1;
            }
            break;
        case 5:
            if (nColumn > 0)
            {
                if (nRow < nRows - 1)
                {
                    if (nRow % 2 == 0)
                    {
                        nNeighbour = nCell + nColumns - 1;
                    }
                    else
                    {
                        nNeighbour = nCell + nColumns;
                    }
                }
            }
            else if (nRow % 2 && nRow < nRows - 1)
            {
                nNeighbour = nCell + nColumns;
            }
            break;
        }
    }
    return nNeighbour;
}

// PC 0x00476450
BOOL CGrid::IsNeighbour(unsigned long nCell, unsigned long nOtherCell)
{
    if (nCell == GRID_CELL_INVALID || nOtherCell == GRID_CELL_INVALID)
    {
        return FALSE;
    }
    for (int nDirection = 0; nDirection < GRID_CELL_NEIGHBOURS; nDirection++)
    {
        if (GetNeighbourOfCell(nCell, nDirection) == nOtherCell)
        {
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x00476F00
int CGrid::ApplyGridPatch(CGridPatch* pPatch)
{
    int nRow = 0;
    int nFirstCell = pPatch->m_nFirstCell;
    int nColumn = 0;
    for (int nPatchCell = 0; nPatchCell < pPatch->m_nCells; nPatchCell++)
    {
        unsigned char nCost = pPatch->GetCostByPatchIndex(nPatchCell);

        int nCell = nRow * m_nColumns + nColumn + nFirstCell;
        if (nCost != PATH_COST_BLOCKED || m_pCosts[nCell] != PATH_COST_CREATURE)
        {
            m_pCosts[nCell] = nCost;
        }

        nColumn++;
        if (nColumn >= pPatch->m_nWidth)
        {
            nColumn = 0;
            nRow++;
        }
    }
    return 0;
}

// No code of its own in the executable: every call is expanded
int CGridPatch::GetCostByPatchIndex(int nIndex)
{
    unsigned char nCost;
    if (m_pCosts)
    {
        nCost = m_pCosts[nIndex];
        if (nCost <= 0)
        {
            nCost = PATH_COST_OPEN;
        }
    }
    else
    {
        nCost = PATH_COST_INVALID;
    }
    return nCost;
}

// PC 0x004764B0
CGridPatch::CGridPatch()
{
    m_nCells = 0;
    m_nWidth = 0;
    m_nFirstCell = -1;
    m_pCosts = NULL;
}

// PC 0x0055A820
CGridPatch::~CGridPatch()
{
    if (m_pCosts)
    {
        delete[] m_pCosts;
    }
}

// PC 0x004764D0
BOOL CGridPatch::Init(int nCells, int nWidth, int nFirstCell)
{
    m_pCosts = new unsigned char[nCells];
    if (m_pCosts)
    {
        m_nCells = nCells;
        m_nWidth = nWidth;
        m_nFirstCell = nFirstCell;
        return TRUE;
    }
    return FALSE;
}

// Dead code: not in the PC executable
void CGridPatch::SetCostByPatchIndex(int nIndex, unsigned char nCost)
{
    if (m_pCosts)
    {
        m_pCosts[nIndex] = nCost;
    }
}

// PC 0x00476510
CPathNode::CPathNode()
{
    m_nCost = 0;
    m_nEstimate = 0;
    m_pParent = NULL;
    m_pNext = NULL;
    m_nCell = GRID_CELL_INVALID;
}

// No code of its own in the executable: the calls are expanded
CPathNode::~CPathNode()
{
}

// No code of its own in the executable: every call is expanded
CPathList::CPathList()
{
    m_pHead = NULL;
    m_nNodes = 0;
}

// Dead code: not in the PC executable
CPathList::~CPathList()
{
}

// PC 0x00476530
void CPathList::AddNode(CPathNode* pNode, BOOL bAtHead)
{
    m_nNodes++;
    unsigned short nCost;
    if (m_pHead && !bAtHead && (nCost = pNode->m_nCost + pNode->m_nEstimate) > m_pHead->m_nCost + m_pHead->m_nEstimate)
    {
        CPathNode* pPrevious = m_pHead;
        CPathNode* pNext;
        for (pNext = m_pHead->m_pNext; pNext != NULL; pNext = pNext->m_pNext)
        {
            if (nCost <= pNext->m_nCost + pNext->m_nEstimate)
            {
                break;
            }
            pPrevious = pNext;
        }
        pNode->m_pNext = pNext;
        pPrevious->m_pNext = pNode;
    }
    else
    {
        pNode->m_pNext = m_pHead;
        m_pHead = pNode;
    }
}

// PC 0x004765A0
void CPathList::RemoveNode(unsigned long nCell)
{
    if (m_pHead)
    {
        if (m_pHead->m_nCell != nCell)
        {
            CPathNode* pPrevious = m_pHead;
            for (CPathNode* pNode = m_pHead->m_pNext; pNode != NULL; pNode = pNode->m_pNext)
            {
                if (pNode->m_nCell == nCell)
                {
                    pPrevious->m_pNext = pNode->m_pNext;
                    m_nNodes--;
                    return;
                }
                pPrevious = pNode;
            }
        }
        else
        {
            m_pHead = m_pHead->m_pNext;
            m_nNodes--;
        }
    }
}

// No code of its own in the executable: every call is expanded
void CPathList::ClearList()
{
    m_nNodes = 0;
    m_pHead = NULL;
}

// PC 0x004765F0
CPathNode* CPathList::GetNode(unsigned long nCell)
{
    for (CPathNode* pNode = m_pHead; pNode != NULL; pNode = pNode->m_pNext)
    {
        if (pNode->m_nCell == nCell)
        {
            return pNode;
        }
    }
    return NULL;
}

// PC 0x00476620
CPathNode* CPathList::PopNode()
{
    CPathNode* pNode = m_pHead;
    if (pNode)
    {
        m_pHead = m_pHead->m_pNext;
        m_nNodes--;
    }
    return pNode;
}

// PC 0x00476630
CPathNodePool::CPathNodePool(unsigned long nNodes)
{
    m_pNodes = new CPathNode[nNodes];
    m_nNodes = nNodes;
    m_nUsedNodes = 0;
    m_pFreeNodes = m_pNodes;
    for (unsigned long nNode = 0; nNode < nNodes; nNode++)
    {
        CPathNode* pNode = &m_pNodes[nNode];
        pNode->m_pParent = NULL;
        pNode->m_nCell = GRID_CELL_INVALID;
        if (nNode < nNodes - 1)
        {
            pNode->m_pNext = &m_pNodes[nNode + 1];
        }
    }
}

// No code of its own in the executable: every call is expanded
CPathNodePool::~CPathNodePool()
{
    delete[] m_pNodes;
    m_pFreeNodes = NULL;
}

// PC 0x004766F0
CPathNode* CPathNodePool::RequestNode()
{
    CPathNode* pNode = NULL;
    if (m_pFreeNodes)
    {
        pNode = m_pFreeNodes;
        m_pFreeNodes = pNode->m_pNext;
        pNode->m_pNext = NULL;
        m_nUsedNodes++;
    }
    return pNode;
}

// PC 0x00476710
void CPathNodePool::ReturnNode(CPathNode* pNode)
{
    pNode->m_pParent = NULL;
    pNode->m_pNext = m_pFreeNodes;
    m_nUsedNodes--;
    m_pFreeNodes = pNode;
}

// PC 0x00476730
CPathInfo::CPathInfo()
{
    m_pOpenList = new CPathList();
    m_pClosedList = new CPathList();
    m_pPath = new CPathList();
    m_nStartCell = GRID_CELL_INVALID;
    m_nEndCell = GRID_CELL_INVALID;
    m_nMaxNodes = (unsigned long)-1;
    m_nTimeLimit = (unsigned long)-1;
    m_bInitialised = FALSE;
    m_bPathFound = FALSE;
    m_bKeepOrientation = FALSE;
    m_fMoveSpeed = 0.0f;
    m_pCreature = NULL;
    m_bSearching = TRUE;
    m_fArriveDistance = 0.5f;
    m_fArriveDistanceSquared = 0.025f;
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

// PC 0x00476F80
void CPathInfo::SetNonSearchDestination(Vector& vDestination)
{
    CGrid* pGrid = g_pAppBase->GetCampaign()->GetPathEngine()->GetGrid();
    if (pGrid->GetCellAtPoint(vDestination.m_fX, vDestination.m_fY, FALSE) != GRID_CELL_INVALID)
    {
        g_pAppBase->GetCampaign()->GetPathEngine()->ClearPathInfo(this);
        vDestination.m_fZ = g_pAppBase->GetCampaign()->GetActiveArea()->ComputeHeight(vDestination, FALSE, FALSE);
        m_vDestination = vDestination;
    }
    else
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "Trying to set an invalid NonSearch Destination.");
    }
}

// PC 0x00477040
CPathInfo::~CPathInfo()
{
    if (m_pOpenList)
    {
        delete m_pOpenList;
    }
    if (m_pClosedList)
    {
        delete m_pClosedList;
    }
    if (m_pPath)
    {
        delete m_pPath;
    }
}

// PC 0x004767D0
CPathEngine::CPathEngine()
{
    m_pNodePool = new CPathNodePool(PATH_NODE_POOL_SIZE);
    m_pCostChanges = NULL;
    m_nMaxCostChanges = 0;
    m_nCostChanges = 0;
    m_pGrid = NULL;
}

// PC 0x00477080
CPathEngine::~CPathEngine()
{
    delete[] m_pCostChanges;
    delete m_pNodePool;
}

// PC 0x00476840
void CPathEngine::ClearPathInfo(CPathInfo* pPathInfo)
{
    CPathList* pList = pPathInfo->m_pOpenList;
    while (pList->m_pHead)
    {
        m_pNodePool->ReturnNode(pList->PopNode());
    }
    pList = pPathInfo->m_pClosedList;
    while (pList->m_pHead)
    {
        m_pNodePool->ReturnNode(pList->PopNode());
    }
    pList = pPathInfo->m_pPath;
    while (pList->m_pHead)
    {
        m_pNodePool->ReturnNode(pList->PopNode());
    }
    pPathInfo->m_pPath->ClearList();
    pPathInfo->m_nMaxNodes = (unsigned long)-1;
    pPathInfo->m_nTimeLimit = (unsigned long)-1;
    pPathInfo->m_bInitialised = FALSE;
    pPathInfo->m_bPathFound = FALSE;
    pPathInfo->m_bSearching = TRUE;
}

//
// PC 0x00476900
void CPathEngine::ClearLists(CPathInfo* pPathInfo)
{
    CPathList* pList = pPathInfo->m_pOpenList;
    while (pList->m_pHead)
    {
        m_pNodePool->ReturnNode(pList->PopNode());
    }
    pList = pPathInfo->m_pClosedList;
    while (pList->m_pHead)
    {
        m_pNodePool->ReturnNode(pList->PopNode());
    }
}

//
// PC 0x004770D0
BOOL CPathEngine::InitPathInfo(unsigned long nStartCell, unsigned long nEndCell, Vector& vDestination, CObjectId oidIgnore, CPathInfo* pPathInfo, unsigned long nMaxNodes, unsigned long nTimeLimit)
{
    ResetCreatureCosts();
    ClearPathInfo(pPathInfo);
    pPathInfo->m_nStartCell = nStartCell;
    pPathInfo->m_nEndCell = nEndCell;
    pPathInfo->m_nMaxNodes = nMaxNodes;
    pPathInfo->m_nTimeLimit = nTimeLimit;
    pPathInfo->m_bPathFound = FALSE;
    pPathInfo->m_bSearching = TRUE;
    if (nStartCell == GRID_CELL_INVALID || nEndCell == GRID_CELL_INVALID)
    {
        return FALSE;
    }

    CPathNode* pNode = m_pNodePool->RequestNode();
    pNode->m_nCost = 0;
    pNode->m_nEstimate = m_pGrid->EstimateCost(nStartCell, nEndCell);
    pNode->m_nCell = nStartCell;
    pPathInfo->m_pOpenList->AddNode(pNode, FALSE);
    pPathInfo->m_bInitialised = TRUE;

    vDestination.m_fZ = g_pAppBase->GetCampaign()->GetActiveArea()->ComputeHeight(vDestination, FALSE, FALSE);
    pPathInfo->m_vDestination = vDestination;
    pPathInfo->m_oidIgnore = oidIgnore;

    CObjectStorageLists* pCreatures = &g_pAppBase->GetCampaign()->m_lCreatures;
    if (pCreatures)
    {
        int nCostChanges = 7 * (pCreatures->m_nStaticList + pCreatures->m_nDynamicList);
        if (nCostChanges > m_nMaxCostChanges)
        {
            delete[] m_pCostChanges;
            m_pCostChanges = new CPathCostChange[nCostChanges];
            m_nMaxCostChanges = nCostChanges;
        }
    }
    return TRUE;
}

// PC 0x00477B90
unsigned char CPathEngine::FindPath(CPathInfo* pPathInfo)
{
    CPathNode* pNode = NULL;
    BOOL bTimeLimit = FALSE;
    unsigned char nResult = PATHFIND_FAILED;
    CExoString sDebug;
    unsigned __int64 nStartTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
    unsigned __int64 nEndTime = nStartTime;
    if (pPathInfo->m_nTimeLimit != PATHFIND_NO_TIME_LIMIT)
    {
        nEndTime = nStartTime + pPathInfo->m_nTimeLimit * MICROSECONDS_PER_MILLISECOND;
        bTimeLimit = TRUE;
    }

    if (pPathInfo->m_pCreature->AsCCreature() && !pPathInfo->m_pCreature->AsCCreature()->CheckHexGrid())
    {
        pPathInfo->m_bPathFound = TRUE;
    }
    else
    {
        ComputeCreatureCosts(pPathInfo);
        unsigned short nEndCost = (unsigned char)m_pGrid->GetCost(pPathInfo->GetEndCell());
        if (nEndCost == PATH_COST_BLOCKED || nEndCost == PATH_COST_INVALID)
        {
            pPathInfo->m_bSearching = FALSE;
        }
        if (pPathInfo->GetSearching())
        {
            CObjectId oidIgnore;
            oidIgnore = pPathInfo->m_oidIgnore;
            Vector vDestination = pPathInfo->m_vDestination;
            if (IsLineWalkable(pPathInfo->m_pCreature->GetPosition(), vDestination, pPathInfo, 1, oidIgnore.GetId()))
            {
                pPathInfo->m_bPathFound = TRUE;
            }
        }
    }

    while (!pPathInfo->GetPathFound() && pPathInfo->GetSearching())
    {
        pNode = pPathInfo->m_pOpenList->PopNode();
        if (pNode)
        {
            if (pNode->m_nCell != pPathInfo->GetEndCell())
            {
                if ((unsigned char)m_pGrid->GetCost(pNode->m_nCell) == PATH_COST_CREATURE && pNode->m_nCell != pPathInfo->m_nStartCell)
                {
                    m_pNodePool->ReturnNode(pNode);
                    continue;
                }

                for (int nDirection = 0; nDirection < GRID_CELL_NEIGHBOURS; nDirection++)
                {
                    unsigned long nCell = m_pGrid->GetNeighbourOfCell(pNode->m_nCell, nDirection);
                    if (nCell == GRID_CELL_INVALID)
                    {
                        continue;
                    }
                    unsigned short nCost = (unsigned char)m_pGrid->GetCost(nCell);
                    if (nCost == PATH_COST_BLOCKED || nCost == PATH_COST_INVALID)
                    {
                        continue;
                    }

                    BOOL bOpen;
                    CPathNode* pNeighbour = pPathInfo->m_pOpenList->GetNode(nCell);
                    if (pNeighbour == NULL)
                    {
                        bOpen = FALSE;
                        pNeighbour = pPathInfo->m_pClosedList->GetNode(nCell);
                    }
                    else
                    {
                        bOpen = TRUE;
                    }
                    if (pNeighbour)
                    {
                        unsigned short nNewCost = pNode->m_nCost + nCost;
                        if (nNewCost < pNeighbour->m_nCost)
                        {
                            pNeighbour->m_nCost = nNewCost;
                            pNeighbour->m_pParent = pNode;
                            pNeighbour->m_nEstimate = m_pGrid->EstimateCost(nCell, pPathInfo->GetEndCell());
                            if (!bOpen)
                            {
                                pPathInfo->m_pClosedList->RemoveNode(nCell);
                                pPathInfo->m_pOpenList->AddNode(pNeighbour, FALSE);
                            }
                            else
                            {
                                pPathInfo->m_pOpenList->RemoveNode(nCell);
                                pPathInfo->m_pOpenList->AddNode(pNeighbour, FALSE);
                            }
                        }
                    }
                    else
                    {
                        pNeighbour = m_pNodePool->RequestNode();
                        if (pNeighbour == NULL)
                        {
                            pPathInfo->m_bSearching = FALSE;
                            break;
                        }
                        if (m_pNodePool->GetUsedNodes() == pPathInfo->m_nMaxNodes)
                        {
                            pPathInfo->m_bSearching = FALSE;
                        }
                        pNeighbour->m_nCell = nCell;
                        pNeighbour->m_pParent = pNode;
                        unsigned short nNewCost;
                        if (nCost != PATH_COST_CREATURE)
                        {
                            nNewCost = pNode->m_nCost + nCost;
                        }
                        else
                        {
                            nNewCost = pNode->m_nCost + 1;
                        }
                        pNeighbour->m_nCost = nNewCost;
                        pNeighbour->m_nEstimate = m_pGrid->EstimateCost(nCell, pPathInfo->GetEndCell());
                        pPathInfo->m_pOpenList->AddNode(pNeighbour, FALSE);
                    }
                }

                pPathInfo->m_pClosedList->AddNode(pNode, FALSE);
                if (!bTimeLimit)
                {
                    continue;
                }
                if (g_pExoBase->GetExoTimers()->GetHighResolutionTimer() < nEndTime)
                {
                    continue;
                }
                pPathInfo->m_bPathFound = TRUE;
                nResult = PATHFIND_TIMEOUT;
                break;
            }
            else
            {
                pPathInfo->m_bPathFound = TRUE;
                break;
            }
        }
        else
        {
            pPathInfo->m_bSearching = FALSE;
            break;
        }
    }

    if (pPathInfo->GetPathFound() == TRUE)
    {
        for (CPathNode* pPathNode = pNode; pPathNode != NULL; pPathNode = pPathNode->m_pParent)
        {
            pPathInfo->m_pOpenList->RemoveNode(pPathNode->m_nCell);
            pPathInfo->m_pClosedList->RemoveNode(pPathNode->m_nCell);
            pPathInfo->m_pPath->AddNode(pPathNode, TRUE);
        }
        if (pNode)
        {
            SmoothPath(pPathInfo);
        }
        ClearLists(pPathInfo);
        if (nResult != PATHFIND_TIMEOUT)
        {
            nResult = PATHFIND_SUCCESS;
        }
        return nResult;
    }

    ResetCreatureCosts();
    ClearPathInfo(pPathInfo);
    return PATHFIND_FAILED;
}

// PC 0x00477B00
void CPathEngine::SmoothPath(CPathInfo* pPathInfo)
{
    if (!pPathInfo->GetPathFound())
    {
        return;
    }

    CPathNode* pFirst = pPathInfo->m_pPath->m_pHead;
    CPathNode* pNode = pFirst->m_pNext;
    if (pNode == NULL)
    {
        return;
    }
    pPathInfo->m_pPath->m_pHead = pNode;
    m_pNodePool->ReturnNode(pFirst);

    CPathNode* pFrom = pNode;
    CPathNode* pVia = pNode->m_pNext;
    while (pVia && pVia->m_pNext)
    {
        if (IsWalkable(pFrom, pVia->m_pNext, pPathInfo))
        {
            pFrom->m_pNext = pVia->m_pNext;
            CPathNode* pNext = pVia->m_pNext;
            m_pNodePool->ReturnNode(pVia);
            pVia = pNext;
        }
        else
        {
            pFrom = pVia;
            pVia = pVia->m_pNext;
        }
    }
}

// PC 0x00477A00
BOOL CPathEngine::IsWalkable(CPathNode* pFrom, CPathNode* pTo, CPathInfo* pPathInfo)
{
    unsigned char nCost = m_pGrid->IsBlocked(pFrom->m_nCell) ? PATH_COST_BLOCKED : m_pGrid->m_pCosts[pFrom->m_nCell];
    unsigned char nToCost = m_pGrid->GetCost(pTo->m_nCell);
    if (nToCost != nCost)
    {
        return FALSE;
    }
    Vector vFrom;
    vFrom = m_pGrid->GetCenterOfCell(pFrom->m_nCell);
    Vector vTo;
    vTo = m_pGrid->GetCenterOfCell(pTo->m_nCell);
    return IsLineWalkable(vFrom, vTo, pPathInfo, nCost, (unsigned long)-1);
}

// PC 0x00477230
BOOL CPathEngine::IsLineWalkable(const Vector& vStart, const Vector& vEnd, CPathInfo* pPathInfo, unsigned char nCost, unsigned long oidIgnore)
{
    Vector vPosition = vStart;
    float fLength = magnitude(vEnd - vStart);
    float fFraction = m_pGrid->m_fCellSize / fLength;
    float fStep = 0.0f;
    Vector vStep;
    vStep.m_fX = fFraction * vEnd.m_fX + (1.0f - fFraction) * vStart.m_fX;
    vStep.m_fY = fFraction * vEnd.m_fY + (1.0f - fFraction) * vStart.m_fY;
    vStep.m_fX -= vStart.m_fX;
    vStep.m_fY -= vStart.m_fY;
    while (fStep * fFraction <= 1.0)
    {
        unsigned long nCell = m_pGrid->GetCellAtPoint(vPosition.m_fX, vPosition.m_fY, FALSE);
        if (nCell == GRID_CELL_INVALID)
        {
            return FALSE;
        }
        if (m_pGrid->IsBlocked(nCell))
        {
            return FALSE;
        }
        unsigned char nCellCost = m_pGrid->m_pCosts[nCell];
        if (nCellCost > PATH_COST_CREATURE || nCellCost != nCost) { return FALSE; }
        vPosition.m_fX += vStep.m_fX;
        vPosition.m_fY += vStep.m_fY;
        fStep = fStep + 1.0f;
    }
    return TRUE;
}

// PC 0x00476970
void CPathEngine::AddObjectToCosts(unsigned long nCell, unsigned char nCost, unsigned char nNeighbourCost)
{
    if (nCell == GRID_CELL_INVALID)
    {
        return;
    }

    m_pCostChanges[m_nCostChanges].m_nCell = nCell;
    m_pCostChanges[m_nCostChanges].m_nCost = m_pGrid->m_pCosts[nCell];
    unsigned char nOldCost = m_pCostChanges[m_nCostChanges].m_nCost;
    if (nOldCost < PATH_COST_CREATURE)
    {
        m_nCostChanges++;
        if (nCost == PATH_COST_CREATURE)
        {
            m_pGrid->m_pCosts[nCell] = PATH_COST_CREATURE;
        }
        else if (nOldCost >= PATH_COST_CREATURE - nCost)
        {
            m_pGrid->m_pCosts[nCell] = PATH_COST_MAX;
        }
        else
        {
            m_pGrid->m_pCosts[nCell] = nCost + nOldCost;
        }
    }

    for (int nDirection = 0; nDirection < GRID_CELL_NEIGHBOURS; nDirection++)
    {
        unsigned long nNeighbour = m_pGrid->GetNeighbourOfCell(nCell, nDirection);
        if (nNeighbour != GRID_CELL_INVALID)
        {
            m_pCostChanges[m_nCostChanges].m_nCell = nNeighbour;
            m_pCostChanges[m_nCostChanges].m_nCost = m_pGrid->m_pCosts[nNeighbour];
            nOldCost = m_pCostChanges[m_nCostChanges].m_nCost;
            if (nOldCost < PATH_COST_CREATURE)
            {
                m_nCostChanges++;
                if (nNeighbourCost == PATH_COST_CREATURE)
                {
                    m_pGrid->m_pCosts[nNeighbour] = PATH_COST_CREATURE;
                }
                if (nOldCost >= PATH_COST_CREATURE - nNeighbourCost)
                {
                    m_pGrid->m_pCosts[nNeighbour] = PATH_COST_MAX;
                }
                else
                {
                    m_pGrid->m_pCosts[nNeighbour] = nNeighbourCost + nOldCost;
                }
            }
        }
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004773A0
void CPathEngine::ComputeCreatureCosts(CPathInfo* pPathInfo)
{
    ResetCreatureCosts();
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer && !pPathInfo->m_pCreature->AsCPlayerCreature() && pPathInfo->m_oidIgnore != pPlayer->GetId())
    {
        if (pPlayer->GetCGameObject_AI()->GetCurrentActionId() != ACTION_MOVETOPOINT &&
            pPlayer->GetCGameObject_AI()->GetCurrentActionId() != ACTION_JUMPTOPOINT &&
            pPlayer->GetCGameObject_AI()->GetCurrentActionId() != ACTION_DRIVE)
        {
            unsigned long nCell = m_pGrid->GetCellAtPoint(pPlayer->m_cPositional.GetPosition().m_fX, pPlayer->m_cPositional.GetPosition().m_fY, FALSE);
            AddObjectToCosts(nCell, PATH_COST_CREATURE, PATH_COST_PLAYER_NEIGHBOUR);
        }
    }
    unsigned long nIterator = 0;
    CObjectStorageLists* pCreatures = &g_pAppBase->GetCampaign()->m_lCreatures;
    CGameObject* pObject = pCreatures->GetFirst(nIterator);
    if (pObject)
    {
        CCreature* pCreature = pObject->AsCCreature();
        while (pCreature)
        {
            EXOASSERTMSG(!pCreature->AsCPlayerCreature(), "Why is the player on the creature list?");
            if (pCreature != pPathInfo->m_pCreature && pCreature->GetId() != pPathInfo->m_oidIgnore &&
                pCreature->IsActive() && !pCreature->GetIsStunnedOrKnockedDown())
            {
                if (pCreature->GetCGameObject_AI()->GetCurrentActionId() != ACTION_MOVETOPOINT &&
                    pCreature->GetCGameObject_AI()->GetCurrentActionId() != ACTION_JUMPTOPOINT &&
                    !pCreature->GetBit(GAMEOBJECT_BIT_NO_COLLIDE))
                {
                    unsigned long nCell = m_pGrid->GetCellAtPoint(pCreature->m_cPositional.GetPosition().m_fX, pCreature->m_cPositional.GetPosition().m_fY, FALSE);
                    AddObjectToCosts(nCell, PATH_COST_CREATURE_CELL, PATH_COST_CREATURE_NEIGHBOUR);
                }
            }
            pObject = pCreatures->GetNext(nIterator);
            if (pObject == NULL)
            {
                break;
            }
            pCreature = pObject->AsCCreature();
        }
    }

    if (pPathInfo->m_pCreature->AsCCreature())
    {
        CCreature* pCreature = pPathInfo->m_pCreature->AsCCreature();
        BOOL bInCombatArea = FALSE;
        Vector vCenter;
        float fMinX = -FLT_MAX;
        float fMaxX = FLT_MAX;
        float fMinY = -FLT_MAX;
        float fMaxY = FLT_MAX;
        unsigned long nStartColumn = 1;
        unsigned long nEndColumn = 0;
        unsigned long nStartRow = 1;
        unsigned long nEndRow = 0;
        unsigned long nColumns = m_pGrid->m_nColumns;
        unsigned long nCell;
        int nArea;
        unsigned long nTrigger;

        for (nArea = 0; nArea < pCreature->GetTriggerList()->m_lTriggers.num; nArea++)
        {
            CTrigger* pArea = pCreature->GetTriggerList()->GetCombatArea(nArea, TRUE);
            if (pArea && pArea->GetCombatAreaInfo() && pCreature->GetCombatState() && !pArea->GetCombatAreaInfo()->m_bExitable)
            {
                if (!bInCombatArea)
                {
                    bInCombatArea = TRUE;
                    m_pGrid->SetAllBlocked(0xFF);
                }
                fMinX = max(fMinX, pArea->m_cGeometry.m_fMinX);



                fMinY = max(fMinY, pArea->m_cGeometry.m_fMinY);



                fMaxX = min(fMaxX, pArea->m_cGeometry.m_fMaxX);



                fMaxY = min(fMaxY, pArea->m_cGeometry.m_fMaxY);



            }
        }

        if (bInCombatArea)
        {
            nCell = m_pGrid->GetCellAtPoint(fMaxX + 0.1f, fMaxY, TRUE);
            if (nCell != GRID_CELL_INVALID)
            {
                nEndColumn = nCell % nColumns;
                nEndRow = nCell / nColumns;
            }
            nCell = m_pGrid->GetCellAtPoint(fMinX - 0.1f, fMinY, TRUE);
            if (nCell != GRID_CELL_INVALID)
            {
                nStartColumn = nCell % nColumns;
                nStartRow = nCell / nColumns;
            }

            for (unsigned long nRow = nStartRow; nRow <= nEndRow; nRow++)
            {
                for (unsigned long nColumn = nStartColumn; nColumn <= nEndColumn; nColumn++)
                {
                    vCenter = m_pGrid->GetCenterOfCell(nCell);
                    BOOL bInside = TRUE;
                    for (nArea = 0; nArea < pCreature->GetTriggerList()->m_lTriggers.num; nArea++)
                    {
                        CTrigger* pArea = pCreature->GetTriggerList()->GetCombatArea(nArea, TRUE);
                        if (pArea && pArea->GetCombatAreaInfo() && pCreature->GetCombatState() &&
                            !pArea->GetCombatAreaInfo()->m_bExitable && !pArea->InTrigger(vCenter))
                        {
                            bInside = FALSE;
                        }
                    }
                    if (bInside)
                    {
                        m_pGrid->ClearBlocked(nCell);
                    }
                    nCell++;
                }
                nCell += nColumns - (nEndColumn - nStartColumn) - 1;
            }
        }
        else
        {
            for (CTrigger* pTrigger = (CTrigger*)g_pAppBase->GetCampaign()->GetFirst(0, OBJECT_TYPE_TRIGGER, nTrigger); pTrigger;
                 pTrigger = (CTrigger*)g_pAppBase->GetCampaign()->GetNext(0, OBJECT_TYPE_TRIGGER, nTrigger))
            {
                if (pTrigger->IsActive() && pTrigger->GetCombatAreaInfo() && !pTrigger->GetCombatAreaInfo()->m_bEnterable)
                {
                    float fTop = pTrigger->m_cGeometry.m_fMaxY;
                    nCell = m_pGrid->GetCellAtPoint(pTrigger->m_cGeometry.m_fMaxX + 0.1f, fTop, FALSE);
                    if (nCell != GRID_CELL_INVALID)
                    {
                        nEndColumn = nCell % nColumns;
                        nEndRow = nCell / nColumns;
                    }
                    float fBottom = pTrigger->m_cGeometry.m_fMinY;
                    nCell = m_pGrid->GetCellAtPoint(pTrigger->m_cGeometry.m_fMinX - 0.1f, fBottom, FALSE);
                    if (nCell != GRID_CELL_INVALID)
                    {
                        nStartColumn = nCell % nColumns;
                        nStartRow = nCell / nColumns;
                    }

                    for (unsigned long nRow = nStartRow; nRow <= nEndRow; nRow++)
                    {
                        for (unsigned long nColumn = nStartColumn; nColumn <= nEndColumn; nColumn++)
                        {
                            if (pTrigger->InTrigger(m_pGrid->GetCenterOfCell(nCell)))
                            {
                                m_pGrid->SetBlocked(nCell);
                            }
                            nCell++;
                        }
                        nCell += nColumns - (nEndColumn - nStartColumn) - 1;
                    }
                }
            }
        }

        m_pGrid->ClearBlocked(pPathInfo->m_nStartCell);
    }
}

// PC 0x00476AA0
void CPathEngine::ResetCreatureCosts()
{
    m_pGrid->SetAllBlocked(0);
    for (int nChange = m_nCostChanges - 1; nChange >= 0; nChange--)
    {
        if (m_pCostChanges[nChange].m_nCell != GRID_CELL_INVALID)
        {
            m_pGrid->m_pCosts[m_pCostChanges[nChange].m_nCell] = m_pCostChanges[nChange].m_nCost;
        }
        m_pCostChanges[nChange].m_nCell = GRID_CELL_INVALID;
    }
    m_nCostChanges = 0;
}

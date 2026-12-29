#include <windows.h>
#include <limits.h>
#include <string.h>
#include <new>
#include "../Math3D/math3d.h"

// Entries of the vertex cache the strips are laid out for
#define STRIP_CACHE_SIZE 18

#define MAX_STRIP_TRIANGLES 1024
#define NO_NEIGHBOR -1
#define NO_CACHE_ENTRY 0xFFFF

// Neighbor count given to triangles without neighbors, so that they come last
#define ISOLATED_NEIGHBOR_COUNT 4

#define STRIP_CACHE_MISS_COST 10

// Flags of AurStripifyIndices
#define STRIPIFY_KEEP_WINDING 1
#define STRIPIFY_TRIANGLE_LIST 2

typedef unsigned short StripTriangle[3];

struct StripTriangleInfo
{
    int m_anNeighborTriangle[3];
    int m_anNeighborEdge[3];
};

// One strip of the mesh: the triangles it covers and its indices
struct StripInfo
{
    StripInfo(int nTriangles, int nIndices)
    {
        m_nTriangles = nTriangles;
        m_pTriangles = new int[nTriangles];
        m_nIndices = nIndices;
        m_pIndices = new unsigned short[nIndices];
    }
    ~StripInfo()
    {
        delete[] m_pTriangles;
        delete[] m_pIndices;
    }

    BOOL m_bStartCW;
    unsigned int m_nTriangles;
    int* m_pTriangles;
    unsigned int m_nIndices;
    unsigned short* m_pIndices;
    unsigned int m_nNeighborCount;
};

class StripList
{
public:
    StripList(int nStrips)
    {
        m_pStrips = new StripInfo*[nStrips];
        m_nCount = 0;
    }
    ~StripList();

    void DeleteStrip(unsigned int nStrip) { delete m_pStrips[nStrip]; }
    void Add(StripInfo* pStrip) { m_pStrips[m_nCount++] = pStrip; }
    void Remove(StripInfo** ppStrip);
    StripInfo** GetFirst() { return m_nCount ? m_pStrips : NULL; }

    StripInfo** m_pStrips;
    unsigned int m_nCount;
};

class StripVertexCache
{
public:
    StripVertexCache() { Reset(); }
    void Reset()
    {
        m_nNextEntry = 0;
        m_nHits = 0;
        memset(m_anEntries, -1, sizeof(m_anEntries));
    }
    int AddEntry(int nStrip, int nVertex);

    int m_nHits;
    unsigned short m_anEntries[STRIP_CACHE_SIZE];
    int m_anStrips[STRIP_CACHE_SIZE];
    int m_nNextEntry;
    bool m_abHit[STRIP_CACHE_SIZE];
};

class TriStripper
{
public:
    TriStripper(int nTriangles, const StripTriangle* pTriangles);
    ~TriStripper();

    int GetNeighborCount(int nTriangle);
    int CreateStrip(int nTriangle, int nVertex, int nMaxLength, int* pnSwaps, BOOL bLookAhead, BOOL bAllowSwaps,
                    BOOL bStartCW, int* pnStripTriangles);
    int GetStripIndices(BOOL bStartCW, int nStripTriangles, const int* pnStripTriangles, unsigned short* pIndices);
    void BuildStrips(StripList* pList, int nMaxLength, BOOL bLookAhead, BOOL bAllowSwaps, BOOL bKeepWinding);
    void InitTriangleInfo(int nTriangle, int nVertex);
    StripInfo** FindBestCachedPiece(StripList* pList, const StripVertexCache& cCache);
    int CreateManyStrips(StripList* pList, unsigned short** ppIndices);
    int CreateLongStrip(StripList* pList, unsigned short** ppIndices);

    int m_nTriangles;
    const StripTriangle* m_pTriangles;
    StripTriangleInfo* m_pTriangleInfo;
    int* m_pnUsed;
};

// PC 0x0064EC00
void StripList::Remove(StripInfo** ppStrip)
{
    for (unsigned int i = 0; i < m_nCount; i++)
    {
        if (&m_pStrips[i] == ppStrip)
        {
            DeleteStrip(i);
            m_nCount--;
            for (; i < m_nCount; i++)
            {
                m_pStrips[i] = m_pStrips[i + 1];
            }
            return;
        }
    }
}
// PC 0x0064EC70
StripList::~StripList()
{
    for (unsigned int i = 0; i < m_nCount; i++)
    {
        DeleteStrip(i);
    }
    delete[] m_pStrips;
}

// PC 0x0064E090
int TriStripper::GetNeighborCount(int nTriangle)
{
    int nCount = 0;
    for (int i = 0; i < 3; i++)
    {
        nCount += (m_pTriangleInfo[nTriangle].m_anNeighborTriangle[i] != NO_NEIGHBOR && !m_pnUsed[m_pTriangleInfo[nTriangle].m_anNeighborTriangle[i]]) ? 1 : 0;
    }
    return nCount;
}
// PC 0x0064E100
int TriStripper::CreateStrip(int nTriangle, int nVertex, int nMaxLength, int* pnSwaps, BOOL bLookAhead,
                             BOOL bAllowSwaps, BOOL bStartCW, int* pnStripTriangles)
{
    *pnSwaps = 0;
    if (m_pnUsed[nTriangle])
    {
        return FALSE;
    }

    m_pnUsed[nTriangle] = 1;
    int nSwaps = 0;
    int nCount = 1;
    pnStripTriangles[0] = nTriangle;
    BOOL bCW = !bStartCW;

    int nEdge = (bCW ? (nVertex + 2) : (nVertex + 1)) % 3;
    int nNextTriangle = m_pTriangleInfo[nTriangle].m_anNeighborTriangle[nEdge];
    int nNextVertex = m_pTriangleInfo[nTriangle].m_anNeighborEdge[nEdge];

    for (int nLength = 3; nLength < nMaxLength; nLength++)
    {
        if (nNextTriangle == NO_NEIGHBOR || m_pnUsed[nNextTriangle])
        {
            break;
        }

        nTriangle = nNextTriangle;
        nVertex = nNextVertex;
        bCW = !bCW;

        nEdge = (bCW ? (nVertex + 2) : (nVertex + 1)) % 3;
        nNextTriangle = m_pTriangleInfo[nTriangle].m_anNeighborTriangle[nEdge];
        nNextVertex = m_pTriangleInfo[nTriangle].m_anNeighborEdge[nEdge];

        bool bSwap = false;
        if (nNextTriangle == NO_NEIGHBOR || m_pnUsed[nNextTriangle])
        {
            bSwap = true;
        }
        else if (bLookAhead)
        {
            int nSwapEdge = (bCW ? (nVertex + 1) : (nVertex + 2)) % 3;
            int nSwapTriangle = m_pTriangleInfo[nTriangle].m_anNeighborTriangle[nSwapEdge];
            int nSwapVertex = m_pTriangleInfo[nTriangle].m_anNeighborEdge[nSwapEdge];
            if (nSwapTriangle != NO_NEIGHBOR && !m_pnUsed[nSwapTriangle])
            {
                if (GetNeighborCount(nSwapTriangle) < GetNeighborCount(nNextTriangle))
                {
                    bSwap = true;
                }
                else if (GetNeighborCount(nSwapTriangle) == GetNeighborCount(nNextTriangle))
                {
                    nSwapEdge = (bCW ? (nSwapVertex + 2) : (nSwapVertex + 1)) % 3;
                    nSwapTriangle = m_pTriangleInfo[nSwapTriangle].m_anNeighborTriangle[nSwapEdge];
                    nEdge = (bCW ? (nNextVertex + 1) : (nNextVertex + 2)) % 3;
                    int nAheadTriangle = m_pTriangleInfo[nNextTriangle].m_anNeighborTriangle[nEdge];
                    if (nAheadTriangle == NO_NEIGHBOR || m_pnUsed[nAheadTriangle])
                    {
                        bSwap = true;
                    }
                    else if (nSwapTriangle != NO_NEIGHBOR && !m_pnUsed[nSwapTriangle])
                    {
                        if (GetNeighborCount(nSwapTriangle) < GetNeighborCount(nAheadTriangle))
                        {
                            bSwap = true;
                        }
                    }
                }
            }
        }

        if (bSwap && bAllowSwaps)
        {
            nEdge = (bCW ? (nVertex + 1) : (nVertex + 2)) % 3;
            nNextTriangle = m_pTriangleInfo[nTriangle].m_anNeighborTriangle[nEdge];
            nNextVertex = m_pTriangleInfo[nTriangle].m_anNeighborEdge[nEdge];
            if (nNextTriangle != NO_NEIGHBOR && !m_pnUsed[nNextTriangle])
            {
                nLength++;
                nSwaps++;
                bCW = !bCW;
            }
        }

        pnStripTriangles[nCount++] = nTriangle;
        m_pnUsed[nTriangle] = 1;
    }

    for (int i = 0; i < nCount; i++)
    {
        m_pnUsed[pnStripTriangles[i]] = 0;
    }
    *pnSwaps = nSwaps;
    return nCount;
}
// PC 0x0064E3D0
int TriStripper::GetStripIndices(BOOL bStartCW, int nStripTriangles, const int* pnStripTriangles,
                                 unsigned short* pIndices)
{
    BOOL bCW = bStartCW;
    int nIndices = 0;
    int nVertex = -1;
    int i;
    for (i = 0; i < nStripTriangles; i++)
    {
        int nTriangle = pnStripTriangles[i];
        int nEdge;
        if (i < nStripTriangles - 1)
        {
            int nNextTriangle = pnStripTriangles[i + 1];
            for (nEdge = 0; nEdge < 3; nEdge++)
            {
                if (m_pTriangleInfo[nTriangle].m_anNeighborTriangle[nEdge] == nNextTriangle)
                {
                    break;
                }
            }
        }
        else
        {
            nEdge = (bCW ? (nVertex + 1) : (nVertex + 2)) % 3;
        }

        if (i == 0)
        {
            if (bCW)
            {
                pIndices[0] = m_pTriangles[nTriangle][(nEdge + 2) % 3];
                pIndices[1] = m_pTriangles[nTriangle][nEdge % 3];
                pIndices[2] = m_pTriangles[nTriangle][(nEdge + 1) % 3];
            }
            else
            {
                pIndices[0] = m_pTriangles[nTriangle][(nEdge + 2) % 3];
                pIndices[1] = m_pTriangles[nTriangle][(nEdge + 1) % 3];
                pIndices[2] = m_pTriangles[nTriangle][nEdge % 3];
            }
            nIndices = 3;
        }
        else if (nEdge == (bCW ? (nVertex + 1) : (nVertex + 2)) % 3)
        {
            pIndices[nIndices++] = m_pTriangles[nTriangle][(nVertex + 2) % 3];
        }
        else
        {
            if (bCW)
            {
                pIndices[nIndices++] = m_pTriangles[nTriangle][nVertex % 3];
                pIndices[nIndices++] = m_pTriangles[nTriangle][(nVertex + 2) % 3];
            }
            else
            {
                pIndices[nIndices++] = m_pTriangles[nTriangle][(nVertex + 1) % 3];
                pIndices[nIndices++] = m_pTriangles[nTriangle][(nVertex + 2) % 3];
            }
            bCW = !bCW;
        }

        nVertex = m_pTriangleInfo[nTriangle].m_anNeighborEdge[nEdge];
        bCW = !bCW;
    }
    return nIndices;
}

// PC 0x0064ECC0
StripInfo** FindBestCachedStrip(StripList* pList, const StripVertexCache& cCache)
{
    if (!pList->m_nCount)
    {
        return NULL;
    }

    StripInfo** ppBest = pList->m_pStrips;
    unsigned int nBestIndices = (*ppBest)->m_nIndices;
    BOOL bStartCW = (*ppBest)->m_bStartCW;
    BOOL bBestReversed = FALSE;
    int nBestHits = -1;
    BOOL bReversed;
    for (unsigned int i = 0; i < pList->m_nCount; i++)
    {
        StripInfo* pStrip = pList->m_pStrips[i];
        unsigned int nIndices = pStrip->m_nIndices;
        bReversed = FALSE;
        if (pStrip->m_bStartCW != bStartCW || (nBestIndices & 1) != (nIndices & 1))
        {
            continue;
        }

        StripVertexCache cForward = cCache;
        for (unsigned int j = 0; j < nIndices; j++)
        {
            cForward.AddEntry(2, pStrip->m_pIndices[j]);
        }
        if (!(nIndices & 1))
        {
            StripVertexCache cReversed = cCache;
            for (int k = pStrip->m_nIndices - 1; k >= 0; k--)
            {
                cReversed.AddEntry(2, pStrip->m_pIndices[k]);
            }
            if (cReversed.m_nHits > cForward.m_nHits)
            {
                cForward = cReversed;
                bReversed = TRUE;
            }
        }

        int nHits = cForward.m_nHits - cCache.m_nHits;
        if (nHits > nBestHits)
        {
            nBestHits = nHits;
            ppBest = &pList->m_pStrips[i];
            nBestIndices = nIndices;
            bBestReversed = bReversed;
        }
    }

    if (bBestReversed)
    {
        StripInfo* pStrip = *ppBest;
        for (int nFirst = 0, nLast = pStrip->m_nIndices - 1; nFirst < nLast; nFirst++, nLast--)
        {
            unsigned short nIndex = pStrip->m_pIndices[nFirst];
            pStrip->m_pIndices[nFirst] = pStrip->m_pIndices[nLast];
            pStrip->m_pIndices[nLast] = nIndex;
        }
    }
    if (ppBest != pList->GetFirst())
    {
        StripInfo* pStrip = *ppBest;
        *ppBest = *pList->GetFirst();
        *pList->GetFirst() = pStrip;
    }
    return pList->GetFirst();
}
// PC 0x0064EEF0
StripInfo** TriStripper::FindBestCachedPiece(StripList* pList, const StripVertexCache& cCache)
{
    if (!pList->m_nCount)
    {
        return NULL;
    }

    StripInfo** ppBest = pList->m_pStrips;
    BOOL bBestReversed = FALSE;
    int nBestHits = -1;
    unsigned int nBestNeighborCount = (*ppBest)->m_nNeighborCount;
    for (unsigned int i = 0; i < pList->m_nCount; i++)
    {
        StripInfo* pStrip = pList->m_pStrips[i];
        unsigned int nIndices = pStrip->m_nIndices;
        BOOL bReversed = FALSE;

        StripVertexCache cForward = cCache;
        for (unsigned int j = 0; j < nIndices; j++)
        {
            cForward.AddEntry(2, pStrip->m_pIndices[j]);
        }
        StripVertexCache cReversed = cCache;
        for (int k = pStrip->m_nIndices - 1; k >= 0; k--)
        {
            cReversed.AddEntry(2, pStrip->m_pIndices[k]);
        }
        if (cReversed.m_nHits > cForward.m_nHits)
        {
            cForward = cReversed;
            bReversed = TRUE;
        }

        int nHits = cForward.m_nHits - cCache.m_nHits;
        if (nHits > nBestHits)
        {
            nBestHits = nHits;
            ppBest = &pList->m_pStrips[i];
            bBestReversed = bReversed;
            nBestNeighborCount = pList->m_pStrips[i]->m_nNeighborCount;
        }
        else if (nHits == nBestHits && pList->m_pStrips[i]->m_nNeighborCount < nBestNeighborCount)
        {
            ppBest = &pList->m_pStrips[i];
            bBestReversed = bReversed;
            nBestNeighborCount = pList->m_pStrips[i]->m_nNeighborCount;
        }
    }

    if (bBestReversed)
    {
        StripInfo* pStrip = *ppBest;
        for (int nFirst = 0, nLast = pStrip->m_nIndices - 1; nFirst < nLast; nFirst++, nLast--)
        {
            unsigned short nIndex = pStrip->m_pIndices[nFirst];
            pStrip->m_pIndices[nFirst] = pStrip->m_pIndices[nLast];
            pStrip->m_pIndices[nLast] = nIndex;
        }
        if (pStrip->m_nIndices & 1)
        {
            pStrip->m_bStartCW = !pStrip->m_bStartCW;
        }
    }
    if (ppBest != pList->GetFirst())
    {
        StripInfo* pStrip = *ppBest;
        *ppBest = *pList->GetFirst();
        *pList->GetFirst() = pStrip;
    }
    return pList->GetFirst();
}
// PC 0x0064F120
int TriStripper::CreateManyStrips(StripList* pList, unsigned short** ppIndices)
{
    // Two indices join each strip to the next, and a third keeps the winding
    int nMaxIndices = pList->m_nCount * 3 + 2;
    unsigned int i;
    unsigned int j;
    for (j = 0; j < pList->m_nCount; j++)
    {
        nMaxIndices += pList->m_pStrips[j]->m_nIndices;
    }
    unsigned short* pIndices = new unsigned short[nMaxIndices];

    int nIndices = 0;
    StripVertexCache cCache;
    StripInfo** ppStrip = pList->GetFirst();
    StripInfo* pStrip = *ppStrip;
    for (i = 0; i < pStrip->m_nIndices; i++)
    {
        pIndices[i] = pStrip->m_pIndices[i];
        nIndices++;
        cCache.AddEntry(1, pStrip->m_pIndices[i]);
    }
    pList->Remove(ppStrip);

    while (pList->m_nCount)
    {
        ppStrip = FindBestCachedStrip(pList, cCache);
        pStrip = *ppStrip;

        unsigned short nLast = pIndices[nIndices - 1];
        unsigned short nFirst = pStrip->m_pIndices[0];
        if (nFirst != nLast)
        {
            pIndices[nIndices++] = nLast;
            pIndices[nIndices++] = nFirst;
        }
        if (pStrip->m_bStartCW != !(nIndices & 1))
        {
            pIndices[nIndices++] = nFirst;
        }
        for (i = 0; i < pStrip->m_nIndices; i++)
        {
            pIndices[nIndices++] = pStrip->m_pIndices[i];
            cCache.AddEntry(1, pStrip->m_pIndices[i]);
        }
        pList->Remove(ppStrip);
    }
    *ppIndices = pIndices;
    return nIndices;
}

// PC 0x0064F380
int TriStripper::CreateLongStrip(StripList* pList, unsigned short** ppIndices)
{
    // Cut the strips into pieces that fit into the vertex cache
    StripList* pPieces = new StripList(m_nTriangles);
    while (pList->m_nCount)
    {
        StripInfo** ppStrip = pList->GetFirst();
        StripInfo* pStrip = *ppStrip;
        int nStart = 0;
        int nTriangles = pStrip->m_nTriangles;
        do
        {
            unsigned short anIndices[STRIP_CACHE_SIZE * 4];
            int nPiece = nTriangles <= STRIP_CACHE_SIZE ? nTriangles : STRIP_CACHE_SIZE;
            unsigned int nIndex = pPieces->m_nCount++;
            int nIndices = GetStripIndices(pStrip->m_bStartCW, nPiece, &pStrip->m_pTriangles[nStart], anIndices);
            pPieces->m_pStrips[nIndex] = new StripInfo(nPiece, nIndices);
            pPieces->m_pStrips[nIndex]->m_bStartCW = pStrip->m_bStartCW;
            memcpy(pPieces->m_pStrips[nIndex]->m_pTriangles, &pStrip->m_pTriangles[nStart], nPiece * sizeof(int));
            memcpy(pPieces->m_pStrips[nIndex]->m_pIndices, anIndices, nIndices * sizeof(unsigned short));
            nStart += nPiece;
            nTriangles -= nPiece;
        } while (nTriangles > 0);
        pList->Remove(ppStrip);
    }

    unsigned int i;
    for (i = 0; i < pPieces->m_nCount; i++)
    {
        StripInfo* pStrip = pPieces->m_pStrips[i];
        int nNeighborCount = 0;
        for (unsigned int j = 0; j < pStrip->m_nTriangles; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                if (m_pTriangleInfo[pStrip->m_pTriangles[j]].m_anNeighborTriangle[k] != NO_NEIGHBOR)
                {
                    nNeighborCount++;
                }
            }
        }
        pStrip->m_nNeighborCount = nNeighborCount;
    }

    int nMaxIndices = pPieces->m_nCount * 3 + 2;
    for (i = 0; i < pPieces->m_nCount; i++)
    {
        nMaxIndices += pPieces->m_pStrips[i]->m_nIndices;
    }
    unsigned short* pIndices = new unsigned short[nMaxIndices];

    unsigned int nIndices = 0;
    StripVertexCache cCache;
    while (pPieces->m_nCount)
    {
        StripInfo** ppStrip = FindBestCachedPiece(pPieces, cCache);
        StripInfo* pStrip = *ppStrip;
        unsigned short nFirst = pStrip->m_pIndices[0];
        unsigned int nStart = 0;
        if (nIndices > 0)
        {
            unsigned short nLast = pIndices[nIndices - 1];
            if (nLast == pStrip->m_pIndices[1] && pIndices[nIndices - 2] == nFirst &&
                pStrip->m_bStartCW == !(nIndices & 1))
            {
                nStart = 2;
            }
            else if (nFirst != nLast)
            {
                pIndices[nIndices++] = nLast;
                pIndices[nIndices++] = nFirst;
            }
        }
        if (pStrip->m_bStartCW != !(nIndices & 1))
        {
            pIndices[nIndices++] = nFirst;
        }
        for (; nStart < pStrip->m_nIndices; nStart++, nIndices++)
        {
            pIndices[nIndices] = pStrip->m_pIndices[nStart];
            cCache.AddEntry(1, pStrip->m_pIndices[nStart]);
        }
        pPieces->Remove(ppStrip);
    }
    delete pPieces;
    *ppIndices = pIndices;
    return nIndices;
}

// PC 0x0064E5B0
void TriStripper::BuildStrips(StripList* pList, int nMaxLength, BOOL bLookAhead, BOOL bAllowSwaps, BOOL bKeepWinding)
{
    int anTriangles[MAX_STRIP_TRIANGLES + 1];
    unsigned short anIndices[MAX_STRIP_TRIANGLES + 2];

    memset(m_pnUsed, 0, sizeof(m_pnUsed[0]) * m_nTriangles);

    BOOL bStartCW = TRUE;
    for (;;)
    {
        int nBestTriangle = 0;
        int nBestVertex = 0;
        float fBestRatio = 2.0f;
        int nBestNeighborCount = INT_MAX;

        for (int nTriangle = 0; nTriangle < m_nTriangles; nTriangle++)
        {
            if (m_pnUsed[nTriangle])
            {
                continue;
            }

            int nNeighborCount = GetNeighborCount(nTriangle);
            if (!nNeighborCount)
            {
                nNeighborCount = ISOLATED_NEIGHBOR_COUNT;
            }
            if (nNeighborCount > nBestNeighborCount)
            {
                continue;
            }

            for (int nVertex = 0; nVertex < 3; nVertex++)
            {
                int nSwaps;
                int nCount = CreateStrip(nTriangle, nVertex, nMaxLength, &nSwaps, bLookAhead, bAllowSwaps, bStartCW,
                                         anTriangles);
                int nLength = nCount + nSwaps + 2;
                float fRatio = nLength == 3 ? 1.0f : (float)nSwaps / nLength;
                if (nNeighborCount < nBestNeighborCount ||
                    (nNeighborCount == nBestNeighborCount && fRatio < fBestRatio))
                {
                    fBestRatio = fRatio;
                    nBestNeighborCount = nNeighborCount;
                    nBestTriangle = nTriangle;
                    nBestVertex = nVertex;
                }
            }
        }

        if (nBestNeighborCount == INT_MAX)
        {
            break;
        }

        int nSwaps;
        int nStripTriangles = CreateStrip(nBestTriangle, nBestVertex, nMaxLength, &nSwaps, bLookAhead, bAllowSwaps,
                                          bStartCW, anTriangles);
        int i;
        for (i = 0; i < nStripTriangles; i++)
        {
            m_pnUsed[anTriangles[i]] = 1;
        }

        int nIndices = GetStripIndices(bStartCW, nStripTriangles, anTriangles, anIndices);
        StripInfo* pStrip = new StripInfo(nStripTriangles, nIndices);
        pStrip->m_bStartCW = bStartCW;
        for (i = 0; i < nStripTriangles; i++)
        {
            pStrip->m_pTriangles[i] = anTriangles[i];
        }
        for (i = 0; i < nIndices; i++)
        {
            pStrip->m_pIndices[i] = anIndices[i];
        }
        pList->Add(pStrip);

        if (bKeepWinding && (nIndices & 1))
        {
            bStartCW = !bStartCW;
        }
    }
}
// PC 0x0064E8D0
void TriStripper::InitTriangleInfo(int nTriangle, int nVertex)
{
    const StripTriangle* pTriangle = &m_pTriangles[nTriangle + 1];
    int nVertex1 = m_pTriangles[nTriangle][(nVertex + 1) % 3];
    int nVertex2 = m_pTriangles[nTriangle][nVertex];

    for (int i = nTriangle + 1; i < m_nTriangles; i++, pTriangle++)
    {
        if (m_pnUsed[i] == 7)
        {
            continue;
        }
        for (int j = 0; j < 3; j++)
        {
            if ((*pTriangle)[j] == nVertex1 && (*pTriangle)[(j + 1) % 3] == nVertex2)
            {
                m_pTriangleInfo[nTriangle].m_anNeighborTriangle[nVertex] = i;
                m_pTriangleInfo[nTriangle].m_anNeighborEdge[nVertex] = j;
                m_pnUsed[nTriangle] |= 1 << nVertex;

                m_pTriangleInfo[i].m_anNeighborTriangle[j] = nTriangle;
                m_pTriangleInfo[i].m_anNeighborEdge[j] = nVertex;
                m_pnUsed[i] |= 1 << j;
                return;
            }
        }
    }
}
// PC 0x0064E9F0
TriStripper::TriStripper(int nTriangles, const StripTriangle* pTriangles)
{
    m_nTriangles = nTriangles;
    m_pTriangles = pTriangles;
    m_pnUsed = new int[nTriangles];
    m_pTriangleInfo = new StripTriangleInfo[nTriangles];

    int i;
    for (i = 0; i < nTriangles; i++)
    {
        m_pTriangleInfo[i].m_anNeighborTriangle[0] = NO_NEIGHBOR;
        m_pTriangleInfo[i].m_anNeighborTriangle[1] = NO_NEIGHBOR;
        m_pTriangleInfo[i].m_anNeighborTriangle[2] = NO_NEIGHBOR;
    }

    // While the neighbors are collected the used flags hold the edges already matched
    memset(m_pnUsed, 0, sizeof(m_pnUsed[0]) * m_nTriangles);
    for (i = 0; i < nTriangles; i++)
    {
        for (int nVertex = 0; nVertex < 3; nVertex++)
        {
            if (!(m_pnUsed[i] & (1 << nVertex)))
            {
                InitTriangleInfo(i, nVertex);
            }
        }
    }
    memset(m_pnUsed, 0, sizeof(m_pnUsed[0]) * m_nTriangles);
}
// PC 0x0064EAC0
TriStripper::~TriStripper()
{
    delete[] m_pnUsed;
    m_pnUsed = NULL;
    delete[] m_pTriangleInfo;
    m_pTriangleInfo = NULL;
}
// PC 0x0064EAF0
int StripVertexCache::AddEntry(int nStrip, int nVertex)
{
    for (int i = 0; i < STRIP_CACHE_SIZE; i++)
    {
        if (nVertex == m_anEntries[i])
        {
            if (nStrip != m_anStrips[i])
            {
                m_nHits++;
                m_anStrips[i] = nStrip;
                m_abHit[i] = true;
            }
            return 0;
        }
    }

    int nResult = 1;
    if (m_anEntries[m_nNextEntry] != NO_CACHE_ENTRY && m_anStrips[m_nNextEntry] == nStrip && !m_abHit[m_nNextEntry])
    {
        nResult = 2;
    }
    m_anEntries[m_nNextEntry] = nVertex;
    m_anStrips[m_nNextEntry] = nStrip;
    m_abHit[m_nNextEntry] = false;
    m_nNextEntry = (m_nNextEntry + 1) % STRIP_CACHE_SIZE;
    return nResult;
}

// PC 0x0064F2E0
int GetStripCacheMisses(unsigned int nIndices, const unsigned short* pIndices)
{
    StripVertexCache cCache;
    int nMisses = 0;
    for (unsigned int i = 0; i < nIndices; i++)
    {
        nMisses += cCache.AddEntry(1, pIndices[i]) ? 1 : 0;
    }
    return nMisses;
}

// PC 0x0064EB90
int CreateTriangleListFromStrip(unsigned int nStripIndices, const unsigned short* pStripIndices,
                                unsigned short* pListIndices)
{
    unsigned int i;
    int nIndices = 0;
    unsigned short nVertex0;
    unsigned short nVertex1 = pStripIndices[0];
    unsigned short nVertex2 = pStripIndices[1];
    for (i = 2; i < nStripIndices; i++)
    {
        nVertex0 = nVertex1;
        nVertex1 = nVertex2;
        nVertex2 = pStripIndices[i];
        if (nVertex0 != nVertex1 && nVertex1 != nVertex2 && nVertex2 != nVertex0)
        {
            if (i & 1)
            {
                pListIndices[nIndices++] = nVertex1;
                pListIndices[nIndices++] = nVertex0;
                pListIndices[nIndices++] = nVertex2;
            }
            else
            {
                pListIndices[nIndices++] = nVertex0;
                pListIndices[nIndices++] = nVertex1;
                pListIndices[nIndices++] = nVertex2;
            }
        }
    }
    return nIndices;
}

// PC 0x0064F740
unsigned int AurStripifyIndices(int nFaces, const unsigned short* pIndices, unsigned int* pnStripIndices,
                                unsigned short** ppStripIndices, int nFlags)
{
    if (!nFaces || !pIndices)
    {
        return 0;
    }

    *ppStripIndices = NULL;
    TriStripper cStripper(nFaces, (const StripTriangle*)pIndices);

    unsigned int nBestCost = UINT_MAX;
    unsigned int nBestIndices = 0;

    struct StripPass
    {
        int m_nMaxLength;
        BOOL m_bLookAhead;
        BOOL m_bAllowSwaps;
    };
    StripPass aPasses[] =
    {
        { MAX_STRIP_TRIANGLES, TRUE, TRUE },
        { MAX_STRIP_TRIANGLES, FALSE, TRUE },
        { MAX_STRIP_TRIANGLES, FALSE, FALSE }
    };

    for (int i = 0; i < 3; i++)
    {
        StripList* pList = new StripList(nFaces);
        cStripper.BuildStrips(pList, aPasses[i].m_nMaxLength, aPasses[i].m_bLookAhead, aPasses[i].m_bAllowSwaps,
                              nFlags & STRIPIFY_KEEP_WINDING);

        unsigned short* pNewIndices;
        unsigned int nNewIndices;
        unsigned int nCost;
        if (nFlags & STRIPIFY_KEEP_WINDING)
        {
            nNewIndices = cStripper.CreateManyStrips(pList, &pNewIndices);
            nCost = nNewIndices;
        }
        else
        {
            nNewIndices = cStripper.CreateLongStrip(pList, &pNewIndices);
            int nMisses = GetStripCacheMisses(nNewIndices, pNewIndices);
            if (nFlags & STRIPIFY_TRIANGLE_LIST)
            {
                nCost = nMisses;
            }
            else
            {
                nCost = nMisses * STRIP_CACHE_MISS_COST + (nNewIndices - 2 - nFaces) * 2;
            }
        }

        if (nCost < nBestCost)
        {
            if (*ppStripIndices)
            {
                delete[] *ppStripIndices;
            }
            *ppStripIndices = pNewIndices;
            nBestCost = nCost;
            nBestIndices = nNewIndices;
        }
        else
        {
            delete[] pNewIndices;
        }
        delete pList;
    }

    if (nFlags & STRIPIFY_TRIANGLE_LIST)
    {
        unsigned short* pListIndices = new unsigned short[nFaces * 3];
        nBestIndices = CreateTriangleListFromStrip(nBestIndices, *ppStripIndices, pListIndices);
        delete[] *ppStripIndices;
        *ppStripIndices = pListIndices;
    }

    if (pnStripIndices)
    {
        *pnStripIndices = nBestIndices;
    }
    return nBestIndices;
}

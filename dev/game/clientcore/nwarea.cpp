#include <math.h>
#include <string.h>
#include "exobase.h"
#include "nwarea.h"

const int CSWArea::MAX_INTER_TILE_SUCCESSORS = 8;
const float CSWArea::TILE_SIZE = 10.0f;
const float CSWArea::MAX_TILE_EPSILON = 9.9999f;
const float CSWArea::MIN_TILE_EPSILON = 0.0001f;
const float CSWArea::EPSILON = 0.0001f;
const float CSWArea::SPLINE_COSINE_LIMIT = 0.9f;
// PC 0x005A1540 GOG 0x005A15B0 Xbox 0x000BE380
CSWArea::CSWArea()
{
    Vector vColor;
    m_vFogColor = vColor;
    m_nFlags = 0;
    m_nHeight = 0;
    m_nWidth = 0;
    m_nMoonAmbientColor = 0;
    m_nMoonDiffuseColor = 0;
    m_nMoonFogColor = 0;
    m_fMoonFogNear = 0;
    m_fMoonFogFar = 0;
    m_bMoonShadows = FALSE;
    m_nSunAmbientColor = 0;
    m_nSunDiffuseColor = 0;
    m_nSunFogColor = 0;
    m_fSunFogNear = 0;
    m_fSunFogFar = 0;
    m_bSunShadows = FALSE;
    m_bIsNight = FALSE;
    m_nChanceRain = 0;
    m_nChanceSnow = 0;
    m_nChanceLightning = 0;
    m_nWind = 0;
    m_nDynAmbientColor = 0;
    m_bNoRest = FALSE;
    m_pnStaticObjectsTriangleStart = NULL;
    m_pnStaticObjectsTriangleCount = NULL;
    m_pnStaticObjectsVertexStart = NULL;
    m_pnStaticObjectsVertexCount = NULL;
    m_poidStaticObjectsObjectIds = NULL;
    m_pnStaticObjectTriangles = NULL;
    m_pvStaticObjectVertices = NULL;
    m_pvStaticBoundingBoxes = NULL;
    m_poidStaticBBObjectIds = NULL;
    m_nCameraStyle = 0;
    m_bDayNightCycle = TRUE;
    m_nShadowOpacity = 50;
}
// PC 0x005A1630 GOG 0x005A16A0 Xbox 0x000BE490
CSWArea::~CSWArea()
{
    delete m_pnStaticObjectsTriangleStart;
    delete m_pnStaticObjectsTriangleCount;
    delete m_pnStaticObjectsVertexStart;
    delete m_pnStaticObjectsVertexCount;
    delete m_poidStaticObjectsObjectIds;
    delete m_pnStaticObjectTriangles;
    delete m_pvStaticObjectVertices;
    delete m_pvStaticBoundingBoxes;
    delete m_poidStaticBBObjectIds;
}

// Dead code: not in the PC executable
int CSWArea::AddStaticObject(OBJECT_ID nId, const Vector& vOrientation,
                             const Vector& vPosition, int nVertices,
                             Vector* pVertices, int nTriangles, int* pTriangles)
{
    if (m_nStaticObjects == m_nStaticObjectsFilled)
    {
        GrowStaticObjectArray();
    }
    int nVertexStart;
    int nTriangleStart;
    if (m_nStaticObjectsFilled == 0)
    {
        nVertexStart = 0;
        nTriangleStart = 0;
    }
    else
    {
        nVertexStart = m_nStaticObjectVertices;
        nTriangleStart = m_nStaticObjectTriangles;
    }
    if (nVertexStart + nVertices >= m_nStaticObjectVertexArraySize)
    {
        GrowStaticObjectVertices(nVertices);
    }
    if ((nTriangleStart + nTriangles) * 3 >= m_nStaticObjectTriangleArraySize)
    {
        GrowStaticObjectTriangles(nTriangles);
    }
    m_pnStaticObjectsVertexStart[m_nStaticObjectsFilled] = nVertexStart;
    m_pnStaticObjectsVertexCount[m_nStaticObjectsFilled] = nVertices;
    m_pnStaticObjectsTriangleStart[m_nStaticObjectsFilled] = nTriangleStart;
    m_pnStaticObjectsTriangleCount[m_nStaticObjectsFilled] = nTriangles;
    m_poidStaticObjectsObjectIds[m_nStaticObjectsFilled++] = nId;
    int i;
    for (i = 0; i < nVertices; i++)
    {
        Vector& vVertex = m_pvStaticObjectVertices[nVertexStart + i];
        vVertex.m_fX = vOrientation.m_fY * pVertices[i].m_fX + vOrientation.m_fX * pVertices[i].m_fY;
        vVertex.m_fY = vOrientation.m_fY * pVertices[i].m_fY - vOrientation.m_fX * pVertices[i].m_fX;
        vVertex.m_fZ = pVertices[i].m_fZ;
        vVertex += vPosition;
    }
    for (i = 0; i < nTriangles * 3; i++)
    {
        m_pnStaticObjectTriangles[nTriangleStart * 3 + i] = nVertexStart + pTriangles[i];
    }
    m_nStaticObjectTriangles += nTriangles;
    m_nStaticObjectVertices += nVertices;
    return m_nStaticObjectsFilled - 1;
}

// Dead code: not in the PC executable
void CSWArea::GrowStaticObjectArray()
{
    if (m_nStaticObjects == 0)
    {
        m_nStaticObjects = 16;
    }
    else
    {
        m_nStaticObjects *= 2;
    }
    int* pTriangleStarts = new int[m_nStaticObjects];
    int* pTriangleCounts = new int[m_nStaticObjects];
    int* pVertexStarts = new int[m_nStaticObjects];
    int* pVertexCounts = new int[m_nStaticObjects];
    OBJECT_ID* pIds = new OBJECT_ID[m_nStaticObjects];
    for (int i = 0; i < m_nStaticObjectsFilled; i++)
    {
        pTriangleStarts[i] = m_pnStaticObjectsTriangleStart[i];
        pTriangleCounts[i] = m_pnStaticObjectsTriangleCount[i];
        pVertexStarts[i] = m_pnStaticObjectsVertexStart[i];
        pVertexCounts[i] = m_pnStaticObjectsVertexCount[i];
        pIds[i] = m_poidStaticObjectsObjectIds[i];
    }
    delete[] m_pnStaticObjectsTriangleStart;
    delete[] m_pnStaticObjectsTriangleCount;
    delete[] m_pnStaticObjectsVertexStart;
    delete[] m_pnStaticObjectsVertexCount;
    delete[] m_poidStaticObjectsObjectIds;
    m_pnStaticObjectsTriangleStart = pTriangleStarts;
    m_pnStaticObjectsTriangleCount = pTriangleCounts;
    m_pnStaticObjectsVertexStart = pVertexStarts;
    m_pnStaticObjectsVertexCount = pVertexCounts;
    m_poidStaticObjectsObjectIds = pIds;
}

// Dead code: not in the PC executable
void CSWArea::GrowStaticObjectVertices(int nAdditional)
{
    int nNewAlloc = m_nStaticObjectVertexArraySize;
    if (nNewAlloc == 0)
    {
        nNewAlloc = 16;
    }
    while (nNewAlloc <= m_nStaticObjectVertices + nAdditional)
    {
        nNewAlloc *= 2;
    }
    Vector* pVertices = new Vector[nNewAlloc];
    for (int i = 0; i < m_nStaticObjectVertices; i++)
    {
        pVertices[i] = m_pvStaticObjectVertices[i];
    }
    delete[] m_pvStaticObjectVertices;
    m_nStaticObjectVertexArraySize = nNewAlloc;
    m_pvStaticObjectVertices = pVertices;
}

// Dead code: not in the PC executable
void CSWArea::GrowStaticObjectTriangles(int nAdditional)
{
    int nNewAlloc = m_nStaticObjectTriangleArraySize;
    if (nNewAlloc == 0)
    {
        nNewAlloc = 48;
    }
    while (nNewAlloc <= (m_nStaticObjectTriangles + nAdditional) * 3)
    {
        nNewAlloc *= 2;
    }
    int* pTriangles = new int[nNewAlloc];
    for (int i = 0; i < m_nStaticObjectTriangles * 3; i++)
    {
        pTriangles[i] = m_pnStaticObjectTriangles[i];
    }
    delete[] m_pnStaticObjectTriangles;
    m_nStaticObjectTriangleArraySize = nNewAlloc;
    m_pnStaticObjectTriangles = pTriangles;
}
// PC 0x005A1690 GOG 0x005A1700 Xbox 0x000BE4F0
int CSWArea::InitializeStaticObjects()
{
    m_nStaticObjectVertices = 0;
    m_pnStaticObjectTriangles = NULL;
    m_nStaticObjectTriangles = 0;
    m_pvStaticObjectVertices = NULL;
    m_nStaticObjects = 0;
    m_nStaticObjectsFilled = 0;
    m_pnStaticObjectsTriangleStart = NULL;
    m_pnStaticObjectsTriangleCount = NULL;
    m_pnStaticObjectsVertexStart = NULL;
    m_pnStaticObjectsVertexCount = NULL;
    m_poidStaticObjectsObjectIds = NULL;
    m_nStaticObjectVertexArraySize = 0;
    m_nStaticObjectTriangleArraySize = 0;
    m_nStaticBoundingBoxes = 0;
    m_nStaticBoundingBoxesFilled = 0;
    m_pvStaticBoundingBoxes = NULL;
    m_poidStaticBBObjectIds = NULL;
    return 0;
}
// PC 0x005A16D0 GOG 0x005A1740 Xbox 0x000BE530
BOOL CSWArea::IntersectLineSegments(float fX1, float fY1, float fX2, float fY2,
                                    float fX3, float fY3, float fX4, float fY4,
                                    float* pfX, float* pfY)
{

    double fLength1 = sqrt((fY2 - fY1) * (fY2 - fY1) + (fX2 - fX1) * (fX2 - fX1));
    float fLength2 = sqrt((fY4 - fY3) * (fY4 - fY3) + (fX4 - fX3) * (fX4 - fX3));
    float fDot = ((fY4 - fY3) * (fY2 - fY1) + (fX4 - fX3) * (fX2 - fX1));
    if (fDot / (float)fLength1 / fLength2 == 1.0)
    {
        return FALSE;
    }

    BOOL bHit = FALSE;
    if (fX1 == fX2)
    {
        float fSlope2 = (fY4 - fY3) / (fX4 - fX3);
        *pfX = fX1;
        *pfY = (fY3 - fX3 * fSlope2) + fSlope2 * fX1;
        if (fY4 >= fY3 && *pfY >= fY3 && *pfY <= fY4)
        {
            bHit = TRUE;
        }
        if (fY3 >= fY4 && *pfY >= fY4 && *pfY <= fY3)
        {
            bHit = TRUE;
        }
        if (bHit == TRUE)
        {
            if (fX4 >= fX3 && !(*pfX >= fX3 && *pfX <= fX4))
            {
                bHit = FALSE;
            }
            if (fX3 >= fX4 && !(*pfX >= fX4 && *pfX <= fX3))
            {
                bHit = FALSE;
            }
            if (bHit == TRUE)
            {
                if (fY2 >= fY1 && !(*pfY >= fY1 && *pfY <= fY2))
                {
                    bHit = FALSE;
                }
                if (fY1 >= fY2 && !(*pfY >= fY2 && *pfY <= fY1))
                {
                    bHit = FALSE;
                }
            }
        }
    }
    else if (fX3 == fX4)
    {
        float fSlope1 = (fY2 - fY1) / (fX2 - fX1);
        *pfX = fX3;
        *pfY = (fY1 - fX1 * fSlope1) + fSlope1 * fX3;
        if (fY2 >= fY1 && *pfY >= fY1 && *pfY <= fY2)
        {
            bHit = TRUE;
        }
        if (fY1 >= fY2 && *pfY >= fY2 && *pfY <= fY1)
        {
            bHit = TRUE;
        }
        if (bHit == TRUE)
        {
            if (fX2 >= fX1 && !(*pfX >= fX1 && *pfX <= fX2))
            {
                bHit = FALSE;
            }
            if (fX1 >= fX2 && !(*pfX >= fX2 && *pfX <= fX1))
            {
                bHit = FALSE;
            }
            if (bHit == TRUE)
            {
                if (fY4 >= fY3 && !(*pfY >= fY3 && *pfY <= fY4))
                {
                    bHit = FALSE;
                }
                if (fY3 >= fY4 && !(*pfY >= fY4 && *pfY <= fY3))
                {
                    bHit = FALSE;
                }
            }
        }
    }
    else
    {
        float fSlope1 = (fY2 - fY1) / (fX2 - fX1);
        float fSlope2 = (fY4 - fY3) / (fX4 - fX3);
        if (fSlope2 - fSlope1 == 0.0)
        {
            return FALSE;
        }
        float fIntercept2 = fY3 - fX3 * fSlope2;
        float fX = (fIntercept2 - (fY1 - fSlope1 * fX1)) / (fSlope1 - fSlope2);
        *pfX = fX;
        *pfY = fX * fSlope2 + fIntercept2;
        if (fX4 >= fX3 && *pfX >= fX3 && *pfX <= fX4)
        {
            bHit = TRUE;
        }
        if (fX3 >= fX4 && *pfX >= fX4 && *pfX <= fX3)
        {
            bHit = TRUE;
        }
        if (bHit == TRUE)
        {
            if (fX2 >= fX1 && !(*pfX >= fX1 && *pfX <= fX2))
            {
                bHit = FALSE;
            }
            if (fX1 >= fX2 && !(*pfX >= fX2 && *pfX <= fX1))
            {
                bHit = FALSE;
            }
        }
    }
    return bHit;
}

// Dead code: not in the PC executable
void CSWArea::RemoveStaticObject(int nIndex)
{
    if (nIndex == -1 || nIndex >= m_nStaticObjectsFilled)
    {
        return;
    }
    int nVertexStart = m_pnStaticObjectsVertexStart[nIndex];
    int nVertices = m_pnStaticObjectsVertexCount[nIndex];
    int nTriangleStart = m_pnStaticObjectsTriangleStart[nIndex];
    int nTriangles = m_pnStaticObjectsTriangleCount[nIndex];
    m_pnStaticObjectsVertexStart[nIndex] = 0;
    m_pnStaticObjectsVertexCount[nIndex] = 0;
    m_pnStaticObjectsTriangleStart[nIndex] = 0;
    m_pnStaticObjectsTriangleCount[nIndex] = 0;
    m_poidStaticObjectsObjectIds[nIndex] = AREA_INVALID_OBJECT_ID;
    int i;
    for (i = nVertexStart + nVertices; i < m_nStaticObjectVertices; i++)
    {
        m_pvStaticObjectVertices[i - nVertices] = m_pvStaticObjectVertices[i];
    }
    for (i = (nTriangleStart + nTriangles) * 3; i < m_nStaticObjectTriangles * 3; i++)
    {
        m_pnStaticObjectTriangles[i - nTriangles * 3] = m_pnStaticObjectTriangles[i] - nVertices;
    }
    m_nStaticObjectTriangles -= nTriangles;
    m_nStaticObjectVertices -= nVertices;
    for (i = nIndex + 1; i < m_nStaticObjectsFilled; i++)
    {
        m_pnStaticObjectsVertexStart[i] -= nVertices;
        m_pnStaticObjectsTriangleStart[i] -= nTriangles;
    }
}

// Dead code: not in the PC executable
BOOL CSWArea::GetIsNight()
{
    return m_bIsNight;
}
// PC 0x005A1B70 GOG 0x005A1BE0 Xbox 0x000BE8C0
BOOL CSWArea::SetFog(float fNear, float fFar, Vector vColor)
{
    m_vFogColor = vColor;
    m_fFogNear = fNear;
    m_fFogFar = fFar;
    return TRUE;
}
// PC 0x005A1BA0 GOG 0x005A1C10 Xbox 0x000BE900
BOOL CSWArea::SetIsNight(BOOL bIsNight)
{
    m_bIsNight = bIsNight;
    return TRUE;
}
// PC 0x005A1BC0 GOG 0x005A1C30 Xbox 0x000BE920
BOOL CSWArea::SetWind(unsigned char nWind)
{
    m_nWind = nWind;
    return TRUE;
}
// PC 0x005A1BE0 GOG 0x005A1C50 Xbox 0x000BE940
int CSWArea::AddStaticBoundingBox(OBJECT_ID nId, const Vector& vMin,
                                  const Vector& vMax)
{
    EXOXBOXASSERT(m_nStaticBoundingBoxesFilled <= m_nStaticBoundingBoxes);
    if (m_nStaticBoundingBoxesFilled == m_nStaticBoundingBoxes)
    {
        int nNewAlloc = m_nStaticBoundingBoxes * 2;
        if (nNewAlloc <= 8)
        {
            nNewAlloc = 8;
        }
        Vector* pBoxes = new Vector[nNewAlloc * 2];
        OBJECT_ID* pIds = new OBJECT_ID[nNewAlloc];
        if (m_pvStaticBoundingBoxes != NULL)
        {
            memcpy(pBoxes, m_pvStaticBoundingBoxes,
                   m_nStaticBoundingBoxesFilled * 2 * sizeof(Vector));
            delete m_pvStaticBoundingBoxes;
        }
        if (m_poidStaticBBObjectIds != NULL)
        {
            memcpy(pIds, m_poidStaticBBObjectIds,
                   m_nStaticBoundingBoxesFilled * sizeof(unsigned long));
            delete m_poidStaticBBObjectIds;
        }
        m_nStaticBoundingBoxes = nNewAlloc;
        m_pvStaticBoundingBoxes = pBoxes;
        m_poidStaticBBObjectIds = pIds;
    }
    m_pvStaticBoundingBoxes[m_nStaticBoundingBoxesFilled * 2] = vMin;
    m_pvStaticBoundingBoxes[m_nStaticBoundingBoxesFilled * 2 + 1] = vMax;
    m_poidStaticBBObjectIds[m_nStaticBoundingBoxesFilled] = nId;
    return ++m_nStaticBoundingBoxesFilled;
}
// PC 0x005A1D50 GOG 0x005A1DC0 Xbox 0x000BEA90
int CSWArea::RemoveStaticBoundingBox(OBJECT_ID nId)
{
    int i;
    int nIndex = -1;
    for (i = 0; i < m_nStaticBoundingBoxesFilled; i++)
    {
        if (m_poidStaticBBObjectIds[i] == nId)
        {
            nIndex = i;
            break;
        }
    }
    if (nIndex < 0 || nIndex >= m_nStaticBoundingBoxesFilled)
    {
        return 0;
    }
    m_nStaticBoundingBoxesFilled--;
    for (i = nIndex; i < m_nStaticBoundingBoxesFilled; i++)
    {
        m_poidStaticBBObjectIds[i] = m_poidStaticBBObjectIds[i + 1];
        m_pvStaticBoundingBoxes[i * 2] = m_pvStaticBoundingBoxes[i * 2 + 2];
        m_pvStaticBoundingBoxes[i * 2 + 1] = m_pvStaticBoundingBoxes[i * 2 + 3];
    }
    return 1;
}

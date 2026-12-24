#include "swsroom.h"

inline void CSWSRoom::DestroyWalkMesh()
{
    if (m_pWalkMesh != NULL)
    {
        delete m_pWalkMesh;
        m_pWalkMesh = NULL;
    }
}
// PC 0x0055B030 GOG 0x0055B150 Xbox 0x001F9010
CSWSRoom::CSWSRoom()
{
    m_pWalkMesh = new CSWRoomSurfaceMesh;
}
// PC 0x0055B0A0 GOG 0x0055B2C0 Xbox 0x001F9120
int CSWSRoom::LoadWalkMesh(int nType)
{
    if (m_bNoWalkMesh)
    {
        return 0;
    }
    m_pWalkMesh->m_cModelName = m_cResRef;
    return m_pWalkMesh->LoadMesh(nType);
}
// PC 0x0055B0E0 GOG 0x0055B300 Xbox 0x001F9160
BOOL CSWSRoom::CheckAABBWalkable(const Vector& vMin, const Vector& vMax,
                                 CSWRoomSurfaceMeshHitInfo& hitInfo)
{
    BOOL bResult = FALSE;
    CSWRoomSurfaceMesh* pMesh = m_pWalkMesh;
    if (pMesh->CheckAABBWalkable(vMin, vMax, hitInfo))
    {
        bResult = TRUE;
        hitInfo.m_vHitPosition =
            hitInfo.m_vHitPosition + m_vPosition + m_pWalkMesh->m_vWorldPosition;
    }
    return bResult;
}
// PC 0x0055B1A0 GOG 0x0055B3C0 Xbox 0x001F9240
BOOL CSWSRoom::CheckAABBAll(Vector vMin, Vector vMax,
                            CSWRoomSurfaceMeshHitInfo& hitInfo)
{
    BOOL bResult = FALSE;
    if (m_pWalkMesh->CheckAABBAll(vMin, vMax, hitInfo))
    {
        bResult = TRUE;
    }
    return bResult;
}
// PC 0x0055B200 GOG 0x0055B420
BOOL CSWSRoom::ClippedLineSegmentWalkable(const Vector& vStart,
                                          const Vector& vEnd,
                                          Vector& vClippedStart,
                                          Vector& vClippedEnd, float& fStartT,
                                          float& fEndT, int& nFace)
{
    return m_pWalkMesh->ClippedLineSegmentWalkable(
        vStart, vEnd, vClippedStart, vClippedEnd, fStartT, fEndT, nFace);
}
// PC 0x0055B210 GOG 0x0055B430 Xbox 0x001F92B0
BOOL CSWSRoom::NoNonWalkPolysOnRoom(const Vector& vStart, const Vector& vEnd,
                                    const float& fMinHeight, const float& fMaxHeight,
                                    const float& fRadius, CWalkHitInfo* pHitInfo)
{
    CSWCollisionMesh* pMesh = m_pWalkMesh;
    return pMesh->NoNonWalkPolys(vStart, vEnd, fMinHeight, fMaxHeight, fRadius, pHitInfo);
}
// PC 0x0055B240 GOG 0x0055B460 Xbox 0x001F92E0
void CSWSRoom::TransformToWorld()
{
    if (!m_bNoWalkMesh)
    {
        m_pWalkMesh->TransformToWorld(m_vPosition);
    }
}
// PC 0x0055B260 GOG 0x0055B1C0 Xbox 0x001F9050
int CSWSRoom::GetAdjacentRoom(int nEdge)
{
    return m_pWalkMesh->GetAdjacentRoom(nEdge);
}
// PC 0x0055B270 GOG 0x0055B480 Xbox 0x001F9300
int CSWSRoom::WeldRoom(CSWSRoom& other, float fTolerance)
{
    if (m_bNoWalkMesh || other.m_bNoWalkMesh)
    {
        return 0;
    }
    Vector vOtherPosition = other.m_vPosition;
    return m_pWalkMesh->WeldEdgeVertices(other.m_pWalkMesh, fTolerance,
                                         m_vPosition, vOtherPosition);
}
// PC 0x0055B2D0 GOG 0x0055B4E0 Xbox 0x001F9360
void CSWSRoom::ComputeMeshNormals()
{
    if (!m_bNoWalkMesh)
    {
        m_pWalkMesh->ComputeMeshNormals();
    }
}
// PC 0x0055B2E0 GOG 0x0055B4F0 Xbox 0x001F9370
int CSWSRoom::SetRoomAdjacency(CSWSRoom& other, int nEdge, int nOtherEdge)
{
    if (m_bNoWalkMesh || other.m_bNoWalkMesh)
    {
        return 0;
    }
    Vector vOtherPosition = other.m_vPosition;
    return m_pWalkMesh->SetRoomAdjacency(other.m_pWalkMesh, nEdge, nOtherEdge,
                                         m_vPosition, vOtherPosition);
}
// PC 0x0055B340 GOG 0x0055B550 Xbox 0x001F93D0
BOOL CSWSRoom::ClearLineOfSight(Vector vStart, Vector vEnd, Vector* pvHit,
                                unsigned long* pnFace)
{
    if (m_bNoWalkMesh)
    {
        return TRUE;
    }
    CSWRoomSurfaceMeshHitInfo hitInfo(SWROOMSURFACEMESH_ALL_MATERIALS_MASK);
    hitInfo.ClearAll(SWROOMSURFACEMESH_ALL_MATERIALS_MASK);
    BOOL bHit = m_pWalkMesh->CheckAABBLineOfSight(vStart, vEnd, hitInfo);
    if (bHit && pvHit != NULL)
    {
        *pvHit = hitInfo.m_vHitPosition;
    }
    return bHit == FALSE;
}
// PC 0x0055B3E0 GOG 0x0055B1D0 Xbox 0x001F9060
float CSWSRoom::ComputeHeight(Vector vPosition, BOOL bWalkable)
{
    float fHeight = 0.0f;
    if (m_pWalkMesh != NULL)
    {
        fHeight = m_pWalkMesh->ComputeHeight(vPosition, bWalkable);
    }
    return fHeight;
}
// PC 0x0055B420 GOG 0x0055B210 Xbox 0x001F90A0
float CSWSRoom::ComputeHeight(BOOL bWalkable, Vector vPosition)
{
    float fHeight = 0.0f;
    if (m_pWalkMesh != NULL)
    {
        fHeight = m_pWalkMesh->ComputeHeight(bWalkable, vPosition);
    }
    return fHeight;
}
// PC 0x0055B460 GOG 0x0055B5F0 Xbox 0x001F9470
Vector CSWSRoom::GetNormalOfPoint(int nFace)
{
    if (nFace >= 0)
    {
        Vector* pNormals = m_pWalkMesh->m_pFaceNormals;
        if (pNormals != NULL)
        {
            return pNormals[nFace];
        }
        return Vector(0.0f, 0.0f, 1.0f);
    }
    return Vector(0.0f, 0.0f, 1.0f);
}
// PC 0x0055B4B0 GOG 0x0055B250 Xbox 0x001F90E0
CSWSRoom::~CSWSRoom()
{
    if (m_pWalkMesh != NULL)
    {
        delete m_pWalkMesh;
    }
    m_pWalkMesh = NULL;
}

///////////////////////////////////////////////////////////////////////////////
//  ccollisionmesh.cpp
//
//  The walk meshes of rooms, doors and placeables: transforms between the
//  mesh and the world, the materials of the faces, and the tests a moving
//  sphere makes against them.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "crules.h"
#include "ccollisionmesh.h"
#include "reswok.h"
#include "exo2da.h"
#include "../Aurora/cdgeometry.h"
//

// PC 0x0042FBE0
CCollisionMesh::CCollisionMesh(RESTYPE nTextResType, RESTYPE nBinaryResType)
{
    m_nBinaryResType = nBinaryResType;
    m_nTextResType = nTextResType;
    m_bBinary = FALSE;
    m_nType = 0;
    m_pRes = NULL;
    m_nAdjacencyCount = 0;
    m_pFaceMaterials = NULL;
    m_pAurRoom = NULL;
    m_nLOSMaterialMask = 0xF;
    m_nWalkableMaterialMask = 0xF;
    m_nWalkCheckMaterialMask = 0xF;
    m_nAllMaterialsMask = 0xF;
    m_nDrivableMaterialMask = 0xF;
}

// PC 0x0042FC90
CCollisionMesh::~CCollisionMesh()
{
    if (m_bBinary)
    {
        m_pFaceMaterials = NULL;
        m_pRes->Release();
        if (!g_pExoResMan->ReleaseResObject(m_pRes))
        {
            delete m_pRes;
            m_pRes = NULL;
        }
    }
    else
    {
        delete[] m_pFaceMaterials;
        m_pFaceMaterials = NULL;
    }
}

void CCollisionMesh::ComputeMeshNormals()
{
}

// PC 0x0042FCF0
BOOL CCollisionMesh::GetMeshBoundingBoxLocal(Vector& vMin, Vector& vMax)
{
    if (m_pAurRoom)
    {
        vMin = m_pAurRoom->m_vMinimum;
        vMax = m_pAurRoom->m_vMaximum;
        return TRUE;
    }
    vMin = Vector(0.0f, 0.0f, 0.0f);
    vMax = Vector(0.0f, 0.0f, 0.0f);
    return FALSE;
}

// PC 0x0042FDA0
BOOL CCollisionMesh::GetMeshBoundingBox(Vector& vMin, Vector& vMax)
{
    if (GetMeshBoundingBoxLocal(vMin, vMax))
    {
        vMin = LocalToWorld(vMin);
        vMax = LocalToWorld(vMax);
        return TRUE;
    }
    return FALSE;
}

// PC 0x0042FE10
BOOL CCollisionMesh::GetMeshLocalCenter(Vector& vCenter)
{
    if (m_pAurRoom)
    {
        vCenter = (m_pAurRoom->m_vMinimum + m_pAurRoom->m_vMaximum) * 0.5f;
        return TRUE;
    }
    vCenter.m_fX = 0.0f;
    vCenter.m_fY = 0.0f;
    vCenter.m_fZ = 0.0f;
    return FALSE;
}

// PC 0x0042FE90
BOOL CCollisionMesh::GetMeshRadius(float& fRadius)
{
    if (m_pAurRoom)
    {
        Vector vSize = m_pAurRoom->m_vMaximum - m_pAurRoom->m_vMinimum;
        fRadius = (vSize * vSize) * 0.25f;
        __asm
        {
            rsqrtss xmm0, fRadius
            rcpss xmm0, xmm0
            movss fRadius, xmm0
        }
        return TRUE;
    }
    fRadius = 0.0f;
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CCollisionMesh::GetMeshOutline(Vector& vFirst, Vector& vSecond, Vector& vThird, Vector& vFourth)
{
    if (GetNumVertices() == 0)
    {
        return FALSE;
    }
    BOOL bFirst = FALSE;
    Vector vMin;
    Vector vMax;
    for (int i = 0; i < GetNumVertices(); i++)
    {
        Vector vVertex;
        GetVertexLocal(i, &vVertex);
        if (!bFirst)
        {
            vMax = vVertex;
            vMin = vVertex;
            bFirst = TRUE;
        }
        else
        {
            if (vVertex.m_fX > vMax.m_fX)
            {
                vMax.m_fX = vVertex.m_fX;
            }
            if (vVertex.m_fX < vMin.m_fX)
            {
                vMin.m_fX = vVertex.m_fX;
            }
            if (vVertex.m_fY > vMax.m_fY)
            {
                vMax.m_fY = vVertex.m_fY;
            }
            if (vVertex.m_fY < vMin.m_fY)
            {
                vMin.m_fY = vVertex.m_fY;
            }
            if (vVertex.m_fZ > vMax.m_fZ)
            {
                vMax.m_fZ = vVertex.m_fZ;
            }
            if (vVertex.m_fZ < vMin.m_fZ)
            {
                vMin.m_fZ = vVertex.m_fZ;
            }
        }
    }
    vFirst = vMin;
    vFirst.m_fY = vMax.m_fY;
    vFirst.m_fZ = vMin.m_fZ;
    vSecond = vMin;
    vSecond.m_fZ = vMin.m_fZ;
    vThird = vMax;
    vThird.m_fY = vMin.m_fY;
    vThird.m_fZ = vMin.m_fZ;
    vFourth = vMax;
    vFourth.m_fZ = vMin.m_fZ;
    vFirst = LocalToWorld(vFirst);
    vSecond = LocalToWorld(vSecond);
    vThird = LocalToWorld(vThird);
    vFourth = LocalToWorld(vFourth);
    return bFirst;
}

// PC 0x00431540
void CCollisionMesh::GetTriangleVertices(int nTriangle, int* pnFirst, int* pnSecond, int* pnThird)
{
    if (nTriangle < GetNumTriangles())
    {
        MaxFace* pFace = &GetWalkMeshNode()->m_lFaces[nTriangle];
        *pnFirst = pFace->m_anVertexIndices[0];
        *pnSecond = pFace->m_anVertexIndices[1];
        *pnThird = pFace->m_anVertexIndices[2];
    }
}

// PC 0x0042FF00
void CCollisionMesh::GetVertex(int nVertex, float* pfX, float* pfY, float* pfZ)
{
    Vector vVertex = LocalToWorld(*GetWalkMesh()->GetVertex(nVertex));
    *pfX = vVertex.m_fX;
    *pfY = vVertex.m_fY;
    *pfZ = vVertex.m_fZ;
}

// PC 0x0042FF60
void CCollisionMesh::GetVertex(int nVertex, Vector* pvVertex)
{
    *pvVertex = LocalToWorld(*GetWalkMesh()->GetVertex(nVertex));
}

// PC 0x0042FFB0
void CCollisionMesh::GetVertexLocal(int nVertex, Vector* pvVertex)
{
    *pvVertex = *GetWalkMesh()->GetVertex(nVertex);
}

int CCollisionMesh::LoadDefaultMesh()
{
    return 1;
}

// The folded twin of SaveBinaryMesh above
int CCollisionMesh::LoadMesh(int nType)
{
    return 1;
}

// PC 0x0042FFF0
int CCollisionMesh::LoadMeshBinary(CResWOK* pMesh)
{
    m_bBinary = TRUE;
    m_nType = pMesh->m_pWOKHeader ? pMesh->m_pWOKHeader->m_nType : 0;
    m_avUsePoints[0] = pMesh->GetRelativeUsePoint(0);
    m_avUsePoints[1] = pMesh->GetRelativeUsePoint(1);
    m_vPosition = pMesh->GetPosition();
    m_pFaceMaterials = pMesh->m_pWOKHeader ? (int*)(pMesh->m_pWOKData + pMesh->m_pWOKHeader->m_nMaterialOffset) : NULL;
    return 1;
}

// PC 0x004300F0
BOOL CCollisionMesh::LoadMeshText(unsigned char* pData, unsigned long nDataSize)
{
    m_bBinary = FALSE;
    return TRUE;
}

// PC 0x0041FE70
int CCollisionMesh::SaveBinaryMesh(const CExoString& sFileName)
{
    return 1;
}

// Dead code: not in the PC executable
BOOL CCollisionMesh::LoadMeshString(unsigned char** ppData, unsigned long* pnDataSize, unsigned char* pBuffer, unsigned long nBufferSize)
{
    unsigned long nIndex = -1;
    if (*pnDataSize == 0)
    {
        return FALSE;
    }
    do
    {
        nIndex++;
        pBuffer[nIndex] = *(*ppData)++;
        (*pnDataSize)--;
    }
    while (nIndex < nBufferSize - 1 && *pnDataSize > 0 && pBuffer[nIndex] != '\n');
    if (nIndex >= nBufferSize)
    {
        return FALSE;
    }
    pBuffer[nIndex] = '\0';
    return TRUE;
}

// PC 0x00430100
BOOL GetLowestRoot(float fA, float fB, float fC, float fMaxRoot, float* pfRoot)
{
    float fDeterminant = fB * fB - 4.0f * fA * fC;
    if (fDeterminant < 0.0f)
    {
        return FALSE;
    }

    float fInverse = 1.0f / (fA + fA);
    float fSqrtDeterminant = (float)sqrt(fDeterminant);
    float fRoot1 = (-fB - fSqrtDeterminant) * fInverse;
    float fRoot2 = (-fB + fSqrtDeterminant) * fInverse;
    if (fRoot1 > fRoot2)
    {
        float fTemp = fRoot1;
        fRoot1 = fRoot2;
        fRoot2 = fTemp;
    }

    if (fRoot2 < 0.0f || fRoot1 > fMaxRoot)
    {
        if (pfRoot)
        {
            *pfRoot = fRoot1;
        }
        return FALSE;
    }

    if (fRoot1 >= 0.0f)
    {
        if (pfRoot)
        {
            *pfRoot = fRoot1;
        }
        return TRUE;
    }

    if (fRoot2 < fMaxRoot)
    {
        if (pfRoot)
        {
            *pfRoot = fRoot2;
        }
        return TRUE;
    }
    return FALSE;
}

// PC 0x004315A0
float CCollisionMesh::DistTrianglePoint(Vector* pTriangle, const Vector& vNormal, const Vector& vPoint, Vector* pvClosest)
{
    float fDistance = (vPoint - pTriangle[0]) * vNormal;
    Vector vProjected = vPoint - vNormal * fDistance;
    if (PointInTriangle(pTriangle, vNormal, vProjected))
    {
        *pvClosest = vProjected;
        return (float)fabs(fDistance);
    }

    Vector vBest;
    float fBest = -1.0f;
    Vector vClosest;
    for (int nVertex = 0; nVertex < 3; nVertex++)
    {
        float fEdge = DistPointSeg(vProjected, pTriangle[nVertex], pTriangle[(nVertex + 1) % 3], &vClosest);
        if (fBest < 0.0f || fEdge < fBest)
        {
            fBest = fEdge;
            vBest = vClosest;
        }
    }
    *pvClosest = vBest;
    return (float)sqrt(fDistance * fDistance + fBest);
}

// Absolute value through the bits of the float
static float FastAbs(float fValue)
{
    unsigned long nValue = *(unsigned long*)&fValue & 0x7FFFFFFF;
    return *(float*)&nValue;
}

// PC 0x00431720
BOOL CCollisionMesh::MovingSphereTriangleIntersect(Vector* pTriangle, Vector& vNormal, Vector& vStart,
                                                   float fRadius, float fLength, Vector& vDirection,
                                                   float& fT, Vector* pvNormal, Vector* pvPoint)
{
    Vector vVelocity = vDirection * fLength;
    float fFoundT = 1.0f;
    float fRadiusSquared = fRadius * fRadius;
    float fSignedDistance = (vStart - pTriangle[0]) * vNormal;
    float fNormalDotVelocity = vVelocity * vNormal;
    float fT0;

    if (fNormalDotVelocity == 0.0f)
    {
        if (FastAbs(fSignedDistance) >= fRadius)
        {
            return FALSE;
        }
        fT0 = 0.0f;
    }
    else
    {
        float fInverse = 1.0f / fNormalDotVelocity;
        fT0 = (-fRadius - fSignedDistance) * fInverse;
        float fT1 = (fRadius - fSignedDistance) * fInverse;
        if (fT0 > fT1)
        {
            float fTemp = fT1;
            fT1 = fT0;
            fT0 = fTemp;
        }
        if (fT0 > 1.0f || fT1 < 0.0f)
        {
            return FALSE;
        }
        if (fT0 > 1.0f)
        {
            fT0 = 1.0f;
        }
        else if (fT0 < 0.0f)
        {
            fT0 = 0.0f;
        }
    }

    Vector vCollision(0.0f, 0.0f, 0.0f);
    BOOL bFound = FALSE;
    if (fT0 == 0.0f)
    {
        float fDistance = DistTrianglePoint(pTriangle, vNormal, vStart, &vCollision);
        if (fDistance <= fRadius)
        {
            fFoundT = fT0;
            bFound = TRUE;
        }
    }
    else
    {
        Vector vPlanePoint = vStart + vVelocity * fT0;
        vPlanePoint -= vNormal * fRadius;
        BOOL bInside = PointInTriangle(pTriangle, vNormal, vPlanePoint);
        if (bInside)
        {
            fFoundT = fT0;
            vCollision = vPlanePoint;
            bFound = TRUE;
        }
    }

    if (!bFound && fLength > 0.0f)
    {
        float fA = vVelocity * vVelocity;
        float fNewT;
        Vector vEdge;
        Vector vBaseCross;
        Vector vVelocityCross;
        Vector vBaseToStart;
        for (int nVertex = 0; nVertex < 3; nVertex++)
        {
            Vector vToStart;
            vToStart = vStart - pTriangle[nVertex];
            float fDistanceSquared = vToStart * vToStart;
            float fC = fDistanceSquared - fRadiusSquared;
            float fB = 2.0f * (vToStart * vVelocity);
            BOOL bRoot = GetLowestRoot(fA, fB, fC, fFoundT, &fNewT);
            if (bRoot)
            {
                fFoundT = fNewT;
                bFound = TRUE;
                vCollision = pTriangle[nVertex];
            }
        }

        for (int nEdge = 0; nEdge < 3; nEdge++)
        {
            int nNext = (nEdge == 2) ? 0 : nEdge + 1;
            Vector& vBase = pTriangle[nEdge];
            vEdge = pTriangle[nNext] - vBase;
            float fEdgeSquared = vEdge * vEdge;
            if (fEdgeSquared == 0.0f)
            {
                continue;
            }

            vBaseToStart = vStart - vBase;
            float fEdgeDotBaseToStart = vBaseToStart * vEdge;
            vVelocityCross = cross(vVelocity, vEdge);
            vBaseCross = cross(vBaseToStart, vEdge);
            fA = vVelocityCross * vVelocityCross;
            float fF;
            if (fA == 0.0f ||
                !GetLowestRoot(fA, 2.0f * (vVelocityCross * vBaseCross),
                               vBaseCross * vBaseCross - fEdgeSquared * fRadiusSquared,
                               fFoundT, &fNewT))
            {
                fF = fEdgeDotBaseToStart / fEdgeSquared;
                if (fF <= 1.0f && fF >= 0.0f)
                {

                    Vector vOffset = vBaseToStart - vEdge * fF;
                    float fDistanceSquared = vOffset * vOffset;
                    if (fDistanceSquared < fRadiusSquared)
                    {
                        vCollision = (vEdge * fF) + vBase;
                        // From the point on the edge to the sphere
                        vOffset = vStart - vCollision;
                        float fDot = vOffset * vDirection;
                        if (fDot <= 0.0f)
                        {
                            fFoundT = 0.0f;
                            bFound = TRUE;
                            break;
                        }
                    }
                }
            }
            else if (fNewT >= 0.0f && fNewT <= 1.0f)
            {
                vBaseToStart = vStart + vVelocity * fNewT - vBase;
                fF = (vBaseToStart * vEdge) / fEdgeSquared;
                if (fF <= 1.0f && fF >= 0.0f)
                {
                    fFoundT = fNewT;
                    bFound = TRUE;
                    vCollision = vBase + vEdge * fF;
                }
            }
        }
    }

    if (!bFound)
    {
        return FALSE;
    }
    fT = fFoundT * fLength;
    if (pvPoint)
    {
        *pvPoint = vCollision;
    }
    if (!pvNormal)
    {
        return TRUE;
    }
    *pvNormal = fastnormalize(vStart + vDirection * fT - vCollision);
    return TRUE;
}

// PC 0x004301F0
BOOL CCollisionMesh::TriangleInAxisCube(Vector* pTriangle, const Vector& vMin, const Vector& vMax)
{
    if (pTriangle[0].m_fZ > vMax.m_fZ && pTriangle[1].m_fZ > vMax.m_fZ && pTriangle[2].m_fZ > vMax.m_fZ)
    {
        return FALSE;
    }
    if (pTriangle[0].m_fZ < vMin.m_fZ && pTriangle[1].m_fZ < vMin.m_fZ && pTriangle[2].m_fZ < vMin.m_fZ)
    {
        return FALSE;
    }
    if (pTriangle[0].m_fX > vMax.m_fX && pTriangle[1].m_fX > vMax.m_fX && pTriangle[2].m_fX > vMax.m_fX)
    {
        return FALSE;
    }
    if (pTriangle[0].m_fX < vMin.m_fX && pTriangle[1].m_fX < vMin.m_fX && pTriangle[2].m_fX < vMin.m_fX)
    {
        return FALSE;
    }
    if (pTriangle[0].m_fY > vMax.m_fY && pTriangle[1].m_fY > vMax.m_fY && pTriangle[2].m_fY > vMax.m_fY)
    {
        return FALSE;
    }
    if (pTriangle[0].m_fY < vMin.m_fY && pTriangle[1].m_fY < vMin.m_fY && pTriangle[2].m_fY < vMin.m_fY)
    {
        return FALSE;
    }
    return TRUE;
}

// PC 0x00430300
BOOL CCollisionMesh::TriangleInAxisRect(Vector* pTriangle, const Vector& vMin, const Vector& vMax)
{
    if (pTriangle[0].m_fX > vMax.m_fX && pTriangle[1].m_fX > vMax.m_fX && pTriangle[2].m_fX > vMax.m_fX)
    {
        return FALSE;
    }
    if (pTriangle[0].m_fX < vMin.m_fX && pTriangle[1].m_fX < vMin.m_fX && pTriangle[2].m_fX < vMin.m_fX)
    {
        return FALSE;
    }
    if (pTriangle[0].m_fY > vMax.m_fY && pTriangle[1].m_fY > vMax.m_fY && pTriangle[2].m_fY > vMax.m_fY)
    {
        return FALSE;
    }
    if (pTriangle[0].m_fY < vMin.m_fY && pTriangle[1].m_fY < vMin.m_fY && pTriangle[2].m_fY < vMin.m_fY)
    {
        return FALSE;
    }
    return TRUE;
}

// PC 0x004303B0
BOOL CCollisionMesh::SameSide(const Vector& vFirst, const Vector& vSecond, const Vector& vA, const Vector& vB)
{
    Vector vCross1 = cross(vB - vA, vFirst - vA);
    Vector vCross2 = cross(vB - vA, vSecond - vA);
    return vCross1 * vCross2 >= 0.0f;
}

// PC 0x004304A0
BOOL PointOnSegment(const Vector& vStart, const Vector& vEnd, const Vector& vPoint)
{
    float fLength = magnitude(vEnd - vStart);
    if (fLength == 0.0f)
    {
        return equal(vPoint, vStart);
    }

    Vector vSegment = (vEnd - vStart) / fLength;
    float fT = ((vPoint - vStart) * vSegment) / fLength;
    if (fT < 0.0f)
    {
        return FALSE;
    }
    if (1.0f < fT)
    {
        return FALSE;
    }

    Vector vClosest = vSegment * fT * fLength + vStart;
    float fPoint = magnitude(vPoint);
    float fDistance = magnitude(vClosest - vPoint);
    if (fDistance < fPoint * 0.000001f)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00430640
BOOL PointInDegenerateTriangle(const Vector* pTriangle, Vector& vPoint)
{
    Vector vCenter = (pTriangle[0] + pTriangle[1] + pTriangle[2]) / 3.0f;
    float afDistance[3];
    for (int nVertex = 0; nVertex < 3; nVertex++)
    {
        afDistance[nVertex] = magnitudesqr(pTriangle[nVertex] - vCenter);
    }

    if (afDistance[0] < afDistance[1] && afDistance[0] < afDistance[2])
    {
        return PointOnSegment(pTriangle[1], pTriangle[2], vPoint);
    }
    if (afDistance[1] < afDistance[2])
    {
        return PointOnSegment(pTriangle[0], pTriangle[2], vPoint);
    }
    return PointOnSegment(pTriangle[0], pTriangle[1], vPoint);
}

// PC 0x00430760
BOOL CCollisionMesh::PointInTriangle(const Vector* pTriangle, const Vector& vNormal, Vector& vPoint)
{
    Vector vCross = cross(pTriangle[1] - pTriangle[0], pTriangle[2] - pTriangle[0]);
    if (magnitudesqr(vCross) < 1.0e-10f)
    {
        return PointInDegenerateTriangle(pTriangle, vPoint);
    }
    return SameSide(vPoint, pTriangle[0], pTriangle[1], pTriangle[2]) &&
           SameSide(vPoint, pTriangle[1], pTriangle[2], pTriangle[0]) &&
           SameSide(vPoint, pTriangle[2], pTriangle[0], pTriangle[1]);
}

// PC 0x00430850
BOOL CCollisionMesh::TriangleIsWalkable(int nTriangle)
{
    BOOL bWalkable = FALSE;
    if (nTriangle >= 0 && nTriangle < GetNumTriangles())
    {
        int nMaterial = GetTriangleMaterial(nTriangle) & 0xF;
        if (nMaterial & GetWalkableMaterialMask())
        {
            bWalkable = TRUE;
        }
    }
    return bWalkable;
}

// PC 0x00430890
BOOL CCollisionMesh::TriangleIsDrivable(int nTriangle)
{
    BOOL bDrivable = FALSE;
    if (nTriangle >= 0 && nTriangle < GetNumTriangles())
    {
        int nMaterial = GetTriangleMaterial(nTriangle) & 0xF;
        if (nMaterial & GetDrivableMaterialMask())
        {
            bDrivable = TRUE;
        }
    }
    return bDrivable;
}

// PC 0x00432090
float CCollisionMesh::GetWaterPlaneHeight(int nTriangle)
{
    float fHeight = -1.0f;
    if (nTriangle >= 0 && nTriangle < GetNumTriangles() && GetWalkMeshNode()->m_lPuddleFaces.m_nCount > 0)
    {
        fHeight = GetWalkMeshNode()->m_lPuddleFaces[nTriangle];
    }
    return fHeight;
}

// PC 0x00432110
float CCollisionMesh::GetTriangleDistance(int nTriangle)
{
    float fDistance = 0.0f;
    if (nTriangle >= 0 && nTriangle < GetNumTriangles())
    {
        fDistance = GetWalkMeshNode()->m_lFaces[nTriangle].m_fDistance;
    }
    return fDistance;
}

// PC 0x004308D0
int CCollisionMesh::GetTriangleMaterial(int nTriangle)
{
    if (nTriangle < 0 || nTriangle >= GetNumTriangles())
    {
        return -1;
    }
    return m_pFaceMaterials[nTriangle];
}

// PC 0x00432170
BOOL CCollisionMesh::NoNonWalkPolys(const Vector& vStart, const Vector& vEnd, const Vector& vMin,
                                    const Vector& vMax, float fRadius, CWalkHitInfo* pHitInfo)
{
    Vector vLocalStart = WorldToLocal(vStart);
    Vector vLocalEnd = WorldToLocal(vEnd);
    int nFirstFace = m_nAdjacencyCount;
    int nLastFace = GetNumTriangles();
    int nMask = -1;
    Vector vDirection = vLocalEnd - vLocalStart;
    int nHitFace = -1;
    Vector vHitPosition;
    int nIntersectionType = 0;
    Vector avTriangle[3];
    Vector vNormal;
    Vector vHitNormal;

    if (pHitInfo && pHitInfo->m_bIgnoreHeight)
    {
        vLocalEnd.m_fZ = vLocalStart.m_fZ;
        vDirection.m_fZ = 0.0f;
    }

    float fLength = fastmag(vDirection);
    if (fLength != 0.0f)
    {
        vDirection /= fLength;
    }

    BOOL bMatchMask = TRUE;
    int nLOSMask = GetLOSMaterialMask();
    int nWalkCheckMask = GetWalkCheckMaterialMask();
    if (pHitInfo)
    {
        switch (pHitInfo->m_nCheckType)
        {
        case CWalkHitInfo::CHECK_WALKABLE:
            nMask = GetWalkableMaterialMask();
            nFirstFace = 0;
            if (m_nAdjacencyCount == 0)
            {
                nLastFace = GetNumTriangles();
            }
            else
            {
                nLastFace = m_nAdjacencyCount;
            }
            break;
        case CWalkHitInfo::CHECK_NOT_WALKABLE:
            nMask = GetWalkableMaterialMask();
            nFirstFace = 0;
            nLastFace = GetNumTriangles();
            bMatchMask = FALSE;
            break;
        case CWalkHitInfo::CHECK_LINE_OF_SIGHT:
            nMask = GetLOSMaterialMask();
            nFirstFace = 0;
            nLastFace = GetNumTriangles();
            break;
        case CWalkHitInfo::CHECK_NOT_LINE_OF_SIGHT:
            nMask = GetLOSMaterialMask();
            nFirstFace = 0;
            nLastFace = GetNumTriangles();
            bMatchMask = FALSE;
            break;
        case CWalkHitInfo::CHECK_DRIVABLE:
            nMask = GetDrivableMaterialMask();
            nFirstFace = 0;
            if (m_nAdjacencyCount == 0)
            {
                nLastFace = GetNumTriangles();
            }
            else
            {
                nLastFace = m_nAdjacencyCount;
            }
            break;
        case CWalkHitInfo::CHECK_NOT_DRIVABLE:
            nMask = GetDrivableMaterialMask();
            nFirstFace = 0;
            nLastFace = GetNumTriangles();
            bMatchMask = FALSE;
            break;
        case CWalkHitInfo::CHECK_ALL_MATERIALS:
            nMask = m_nAllMaterialsMask;
            nFirstFace = 0;
            nLastFace = GetNumTriangles();
            break;
        default:
            return TRUE;
        }
    }

    nMask &= 0xF;
    float fClosest = fLength + fRadius + 0.01f;
    float fT = fClosest;
    if (nFirstFace < 0 || nFirstFace >= nLastFace)
    {
        return TRUE;
    }

    for (int nFace = nFirstFace; nFace < nLastFace; nFace++)
    {
        int nMaterial = GetTriangleMaterial(nFace) & 0xF;
        if (nMask != nLOSMask && !(nMaterial & nWalkCheckMask))
        {
            continue;
        }
        if (bMatchMask == TRUE)
        {
            if (!(nMaterial & nMask))
            {
                continue;
            }
        }
        else if (nMaterial & nMask)
        {
            continue;
        }

        int nVertex1, nVertex2, nVertex3;
        GetTriangleVertices(nFace, &nVertex1, &nVertex2, &nVertex3);
        GetVertexLocal(nVertex1, &avTriangle[0]);
        GetVertexLocal(nVertex2, &avTriangle[1]);
        GetVertexLocal(nVertex3, &avTriangle[2]);
        if (pHitInfo && pHitInfo->m_bIgnoreHeight)
        {
            avTriangle[0].m_fZ = avTriangle[1].m_fZ = avTriangle[2].m_fZ = vLocalStart.m_fZ;
            vNormal.m_fX = vNormal.m_fY = 0.0f;
            vNormal.m_fZ = 1.0f;
            if (!TriangleInAxisRect(avTriangle, vMin, vMax))
            {
                continue;
            }
        }
        else
        {
            if (!TriangleInAxisCube(avTriangle, vMin, vMax))
            {
                continue;
            }
            vNormal = GetTriangleNormal(nFace);
            if (vDirection * vNormal > 0.0f)
            {
                continue;
            }
        }

        Vector vContactNormal;
        Vector vContactPoint;
        if (MovingSphereTriangleIntersect(avTriangle, vNormal, vLocalStart, fRadius, fLength, vDirection,
                                          fT, &vContactNormal, &vContactPoint) &&
            fT >= 0.0f && fT < fClosest)
        {
            vHitPosition = vContactPoint;
            fClosest = fT;
            nHitFace = nFace;
            nIntersectionType = CWalkHitInfo::INTERSECTION_CORNER;
            vHitNormal = vContactNormal;
            if (fT == 0.0f)
            {
                break;
            }
        }
    }

    if (nIntersectionType == 0)
    {
        return TRUE;
    }

    if (pHitInfo)
    {
        vHitPosition = LocalToWorld(vHitPosition);
        vHitNormal = fastnormalize(vHitNormal);
        vHitNormal = NormalLocalToWorld(vHitNormal);
        pHitInfo->m_fHitDistance = fClosest;
        pHitInfo->m_nFace = nHitFace;
        pHitInfo->SetHitInfo(CWalkHitInfo::FAILURE_BLOCKED, vHitPosition, vHitNormal, vStart, vEnd,
                             CWalkHitInfo::INTERSECTION_LINE, NormalLocalToWorld(GetTriangleNormal(nHitFace)));
    }
    return FALSE;
}

// PC 0x00433000
BOOL CCollisionMesh::NoNonWalkPolysAABB(const Vector& vStart, const Vector& vEnd, float fRadius,
                                        CWalkHitInfo* pHitInfo)
{
    Vector vLocalStart = WorldToLocal(vStart);
    Vector vLocalEnd = WorldToLocal(vEnd);
    int nMask = -1;
    int nHitFace = -1;
    Vector vHitPosition;
    int nIntersectionType = 0;
    Vector vDirection = vLocalEnd - vLocalStart;
    Vector avTriangle[3];
    Vector vNormal;
    Vector vHitNormal;
    List<int> lstTriangles;
    BOOL bMatchMask = TRUE;

    if (pHitInfo && pHitInfo->m_bIgnoreHeight)
    {
        vDirection.m_fZ = 0.0f;
    }

    float fLength = fastmag(vDirection);
    if (fLength != 0.0f)
    {
        vDirection /= fLength;
    }

    int nLOSMask = GetLOSMaterialMask();
    int nWalkCheckMask = GetWalkCheckMaterialMask();
    if (pHitInfo)
    {
        switch (pHitInfo->m_nCheckType)
        {
        case CWalkHitInfo::CHECK_WALKABLE:
            nMask = GetWalkableMaterialMask();
            break;
        case CWalkHitInfo::CHECK_NOT_WALKABLE:
            nMask = GetWalkableMaterialMask();
            bMatchMask = FALSE;
            break;
        case CWalkHitInfo::CHECK_LINE_OF_SIGHT:
            nMask = GetLOSMaterialMask();
            break;
        case CWalkHitInfo::CHECK_NOT_LINE_OF_SIGHT:
            nMask = GetLOSMaterialMask();
            bMatchMask = FALSE;
            break;
        case CWalkHitInfo::CHECK_DRIVABLE:
            nMask = GetDrivableMaterialMask();
            break;
        case CWalkHitInfo::CHECK_NOT_DRIVABLE:
            nMask = GetDrivableMaterialMask();
            bMatchMask = FALSE;
            break;
        case CWalkHitInfo::CHECK_ALL_MATERIALS:
            nMask = m_nAllMaterialsMask;
            break;
        default:
            return TRUE;
        }
    }

    nMask &= 0xF;
    float fClosest = fLength + fRadius + 0.01f;
    float fT = fClosest;
    PartAABB* pWalkMesh = GetWalkMesh();
    if (pWalkMesh == NULL)
    {
        return TRUE;
    }
    pWalkMesh->GetTrianglesInCapsule(vLocalStart, vLocalEnd, fRadius, lstTriangles);

    int nFace;
    for (int nIndex = 0; nIndex < lstTriangles.m_nCount; nIndex++)
    {
        nFace = lstTriangles.m_pList[nIndex];
        int nMaterial = GetTriangleMaterial(nFace) & 0xF;
        if (nMask != nLOSMask && !(nMaterial & nWalkCheckMask))
        {
            continue;
        }
        if (bMatchMask == TRUE)
        {
            if (!(nMaterial & nMask))
            {
                continue;
            }
        }
        else if (nMaterial & nMask)
        {
            continue;
        }

        int nVertex1, nVertex2, nVertex3;
        GetTriangleVertices(nFace, &nVertex1, &nVertex2, &nVertex3);
        GetVertexLocal(nVertex1, &avTriangle[0]);
        GetVertexLocal(nVertex2, &avTriangle[1]);
        GetVertexLocal(nVertex3, &avTriangle[2]);
        if (pHitInfo && pHitInfo->m_bIgnoreHeight)
        {
            vLocalEnd.m_fZ = 0.0f;
            vLocalStart.m_fZ = 0.0f;
            avTriangle[0].m_fZ = avTriangle[1].m_fZ = avTriangle[2].m_fZ = 0.0f;
            vNormal.m_fX = vNormal.m_fY = 0.0f;
            vNormal.m_fZ = 1.0f;
        }
        else
        {
            vNormal = GetTriangleNormal(nFace);
            if (vDirection * vNormal > 0.0f)
            {
                continue;
            }
        }

        Vector vContactNormal;
        Vector vContactPoint;
        if (MovingSphereTriangleIntersect(avTriangle, vNormal, vLocalStart, fRadius, fLength, vDirection,
                                          fT, &vContactNormal, &vContactPoint) &&
            fT >= 0.0f && fT < fClosest)
        {
            vHitPosition = vContactPoint;
            fClosest = fT;
            nHitFace = nFace;
            nIntersectionType = CWalkHitInfo::INTERSECTION_CORNER;
            vHitNormal = vContactNormal;
            if (fT == 0.0f)
            {
                break;
            }
        }
    }

    if (nIntersectionType != 0)
    {
        if (pHitInfo)
        {
            vHitPosition = LocalToWorld(vHitPosition);
            vHitNormal = fastnormalize(vHitNormal);
            vHitNormal = NormalLocalToWorld(vHitNormal);
            pHitInfo->m_fHitDistance = fClosest;
            pHitInfo->m_nFace = nHitFace;
            pHitInfo->SetHitInfo(CWalkHitInfo::FAILURE_BLOCKED, vHitPosition, vHitNormal, vStart, vEnd,
                                 CWalkHitInfo::INTERSECTION_LINE, NormalLocalToWorld(GetTriangleNormal(nHitFace)));
        }
        return FALSE;
    }
    return TRUE;
}

// PC 0x004327F0
BOOL CCollisionMesh::NoNonWalkPolys(const Vector& vStart, const Vector& vEnd, float fMinHeight,
                                    float fMaxHeight, float fRadius, CWalkHitInfo* pHitInfo)
{
    Vector vLocalStart = WorldToLocal(vStart);
    Vector vLocalEnd = WorldToLocal(vEnd);
    float fBottom = ZWorldToZLocal(fMinHeight);
    float fTop = ZWorldToZLocal(fMaxHeight);
    Vector avCorner[4];
    Vector vMove = vLocalEnd - vLocalStart;
    Vector vDirection;
    if (pHitInfo && pHitInfo->m_bIgnoreHeight)
    {
        vMove.m_fZ = 0.0f;
    }
    vDirection = fastnormalize(vMove);
    Vector vUp(0.0f, 0.0f, 1.0f);
    Vector vSide = fastnormalize(cross(vUp, vDirection));

    Vector vForward = vDirection * (fRadius + 0.1f);
    Vector vOffset = vSide * (fRadius + 0.1f);
    avCorner[0] = vLocalStart + vOffset;
    avCorner[1] = vLocalEnd + vOffset + vForward;
    avCorner[2] = vLocalEnd - vOffset + vForward;
    avCorner[3] = vLocalStart - vOffset;

    Vector vMin;
    Vector vMax;
    vMax.m_fX = __max(avCorner[0].m_fX, __max(avCorner[1].m_fX, __max(avCorner[2].m_fX, avCorner[3].m_fX))) + fRadius;
    vMax.m_fY = __max(avCorner[0].m_fY, __max(avCorner[1].m_fY, __max(avCorner[2].m_fY, avCorner[3].m_fY))) + fRadius;
    vMax.m_fZ = fTop + 0.05f;
    vMin.m_fX = __min(avCorner[0].m_fX, __min(avCorner[1].m_fX, __min(avCorner[2].m_fX, avCorner[3].m_fX))) - fRadius;
    vMin.m_fY = __min(avCorner[0].m_fY, __min(avCorner[1].m_fY, __min(avCorner[2].m_fY, avCorner[3].m_fY))) - fRadius;
    vMin.m_fZ = fBottom - 0.05f;
    return NoNonWalkPolys(vStart, vEnd, vMin, vMax, fRadius, pHitInfo);
}

void CCollisionMesh::TransformToWorld(const Vector& vPosition)
{
}

void CCollisionMesh::SetWaterPlaneHeightCount(int nCount)
{
}

// PC 0x00430900
void CCollisionMesh::SetTriangleCount(int nCount)
{
    if (m_pFaceMaterials)
    {
        delete[] m_pFaceMaterials;
        m_pFaceMaterials = NULL;
    }
    m_pFaceMaterials = new int[nCount];
    memset(m_pFaceMaterials, 0, nCount * sizeof(int));
}

void CCollisionMesh::SetVertexCount(int nCount)
{
}

// PC 0x00430950
Vector CCollisionMesh::WorldToLocal(const Vector& vPosition)
{
    static Quaternion q;
    static Vector v;

    if (m_nType)
    {
        return vPosition;
    }

    PartAABB* pWalkMesh = GetWalkMesh();
    if (pWalkMesh)
    {
        v = vPosition;
        pWalkMesh->GetLocal(v, q);
        return v;
    }
    return -m_qOrientation * (vPosition - m_vWorldPosition) - m_vPosition;
}

// PC 0x00430BA0
float CCollisionMesh::ZWorldToZLocal(float fZ)
{
    if (m_nType)
    {
        return fZ;
    }

    PartAABB* pWalkMesh = GetWalkMesh();
    if (pWalkMesh)
    {
        return fZ - pWalkMesh->m_vPosition.m_fZ;
    }
    return fZ - m_vWorldPosition.m_fZ - m_vPosition.m_fZ;
}

// PC 0x00430BE0
Vector CCollisionMesh::LocalToWorld(const Vector& vPosition)
{
    if (m_nType)
    {
        return vPosition;
    }

    if (GetWalkMesh())
    {
        return GetWalkMesh()->m_qOrientation * vPosition + GetWalkMesh()->m_vPosition;
    }
    const Vector& vWorldPosition = m_vWorldPosition;
    return m_qOrientation * (vPosition + m_vPosition) + vWorldPosition;
}

// PC 0x00430E80
float CCollisionMesh::ZLocalToZWorld(float fZ)
{
    if (m_nType)
    {
        return fZ;
    }

    PartAABB* pWalkMesh = GetWalkMesh();
    if (pWalkMesh)
    {
        return fZ + pWalkMesh->m_vPosition.m_fZ;
    }
    return m_vWorldPosition.m_fZ + (fZ + m_vPosition.m_fZ);
}

// PC 0x00430EC0
Vector CCollisionMesh::NormalWorldToLocal(const Vector& vNormal)
{
    if (m_nType)
    {
        return vNormal;
    }

    PartAABB* pWalkMesh = GetWalkMesh();
    if (pWalkMesh)
    {
        return -pWalkMesh->m_qOrientation * vNormal;
    }
    return -m_qOrientation * vNormal;
}

// PC 0x00431130
Vector CCollisionMesh::NormalLocalToWorld(const Vector& vNormal)
{
    if (m_nType)
    {
        return vNormal;
    }

    PartAABB* pWalkMesh = GetWalkMesh();
    if (pWalkMesh)
    {
        return pWalkMesh->m_qOrientation * vNormal;
    }
    return m_qOrientation * vNormal;
}

// Dead code: not in the PC executable
void CCollisionMesh::RenderMesh(int nFlag, unsigned long nColor, unsigned long nMask)
{
    GetWalkableMaterialMask();
    for (int nFace = 0; nFace < GetNumTriangles(); nFace++)
    {
        int nFirst;
        int nSecond;
        int nThird;
        GetTriangleVertices(nFace, &nFirst, &nSecond, &nThird);
        if (nFirst != -1 && nSecond != -1 && nThird != -1)
        {
            Vector vFirst;
            Vector vSecond;
            Vector vThird;
            if (nFirst < GetNumVertices())
            {
                GetVertex(nFirst, &vFirst);
            }
            if (nSecond < GetNumVertices())
            {
                GetVertex(nSecond, &vSecond);
            }
            if (nThird < GetNumVertices())
            {
                GetVertex(nThird, &vThird);
            }
        }
    }
}

// Dead code: not in the PC executable
int CCollisionMesh::ConvertPlaceable(const CResRef& cPlaceable, const CExoString& sDirectory)
{
    return 0;
}

// Dead code: not in the PC executable
char* ConvertPlaceable(char* sArguments)
{
    CExoString sName;
    CExoString sDirectory(sArguments);
    int nSpace = sDirectory.Find(' ');
    sName = sDirectory.Left(nSpace);
    sDirectory = sDirectory.Right(sDirectory.GetLength() - nSpace - 1);
    if (CCollisionMesh::ConvertPlaceable(sName, sDirectory))
    {
        return "SUCCESS";
    }
    return "FAILURE";
}

// Dead code: not in the PC executable
BOOL CCollisionMesh::ConvertRooms(const CResRef& cLayout, const CExoString& sDirectory)
{
    return FALSE;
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

// PC 0x004313A0
CResRef CCollisionMesh::GetTriangleFootstepVisualEffect(int nTriangle)
{
    CResRef cFootstep;
    int nSurface = (unsigned int)GetTriangleMaterial(nTriangle) >> 4;
    C2DA* pSurfaceMaterials = g_pRules->Get2DArrays()->Get2DA(TWODA_SURFACEMAT);
    if (pSurfaceMaterials)
    {
        CExoString sFootstep;
        pSurfaceMaterials->GetCExoStringEntry(nSurface, "Footstep", &sFootstep);
        cFootstep = sFootstep;
    }
    return cFootstep;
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00432DB0
void CCollisionMesh::CreateNewMaterialIDs()
{
    C2DA* pSurfaceMaterials = g_pRules->Get2DArrays()->GetSurfaceMaterialTable();
    if (pSurfaceMaterials == NULL)
    {
        EXOWARNING(FALSE, "CCollisionMesh::CreateNewMaterialIDs(): No Surfacemat.2da");
        return;
    }

    for (int nFace = 0; nFace < GetNumTriangles(); nFace++)
    {
        int nSurface;
        PartAABB* pWalkMesh = GetWalkMesh();
        if (pWalkMesh && pWalkMesh->m_pMdlNode)
        {
            nSurface = GetWalkMeshNode()->m_lFaces.m_pList[nFace].m_nSurfaceType;
        }
        else
        {
            nSurface = GetTriangleMaterial(nFace);
        }
        int nWalk;
        int nDrivable;
        int nLineOfSight;
        int nWalkCheck;
        nWalk = nDrivable = nLineOfSight = nWalkCheck = 0;
        pSurfaceMaterials->GetINTEntry(nSurface, "WalkCheck", &nWalkCheck);
        nWalkCheck *= m_nWalkCheckMaterialMask;
        pSurfaceMaterials->GetINTEntry(nSurface, "LineOfSight", &nLineOfSight);
        nLineOfSight *= m_nLOSMaterialMask;
        pSurfaceMaterials->GetINTEntry(nSurface, "Walk", &nWalk);
        nWalk *= m_nWalkableMaterialMask;
        pSurfaceMaterials->GetINTEntry(nSurface, "Drivable", &nDrivable);
        nDrivable *= m_nDrivableMaterialMask;
        m_pFaceMaterials[nFace] = nSurface << 4;
        m_pFaceMaterials[nFace] |= nWalk | nDrivable | nLineOfSight | nWalkCheck;
    }
}

char* ConvertRooms(char* sArguments)
{
    CExoString sName;
    CExoString sDirectory(sArguments);
    int nSpace = sDirectory.Find(' ');
    sName = sDirectory.Left(nSpace);
    sDirectory = sDirectory.Right(sDirectory.GetLength() - nSpace - 1);
    if (CCollisionMesh::ConvertRooms(sName, sDirectory))
    {
        return "SUCCESS";
    }
    return "FAILURE";
}

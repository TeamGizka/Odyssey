///////////////////////////////////////////////////////////////////////////////
//  artplaceablemesh.cpp
//
//  The walk meshes of placeables: one state mesh for each state of the
//  placeable, read from its PWK.
///////////////////////////////////////////////////////////////////////////////

#include "artplaceablemesh.h"
#include "artplaceablemeshparser.h"
#include "reswok.h"

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00402D60
CArtPlaceableMesh::CArtPlaceableMesh()
{
    m_pMeshes = NULL;
    m_nMeshes = 0;
    m_nActiveMesh = -1;
}

// PC 0x00403E80
CArtPlaceableMesh::~CArtPlaceableMesh()
{
    if (m_pMeshes)
    {
        delete[] m_pMeshes;
    }
}

// PC 0x00403CB0
BOOL CArtPlaceableMesh::Init(int nMeshes)
{
    BOOL bResult = FALSE;
    if (nMeshes > 0)
    {
        if (m_pMeshes)
        {
            delete[] m_pMeshes;
        }
        m_pMeshes = new CStateMesh[nMeshes];
        if (m_pMeshes)
        {
            m_nMeshes = nMeshes;
            bResult = TRUE;
        }
    }
    return bResult;
}

// PC 0x00402D90
BOOL CArtPlaceableMesh::SetActiveMesh(int nMesh)
{
    if (nMesh < 0 || nMesh >= m_nMeshes)
    {
        return FALSE;
    }
    m_nActiveMesh = nMesh;
    return TRUE;
}

// PC 0x00402DB0
CStateMesh* CArtPlaceableMesh::GetActiveMesh()
{
    if (m_nActiveMesh < 0 || m_nActiveMesh >= m_nMeshes)
    {
        return NULL;
    }
    return &m_pMeshes[m_nActiveMesh];
}

// PC 0x00402DD0
int CArtPlaceableMesh::LoadMesh()
{
    CArtPlaceableMeshParser cParser;
    BOOL bLoaded = FALSE;
    if (!g_pExoResMan->Exists(m_cResRef, RESTYPE_PWK, (unsigned long*)NULL))
    {
        return 0;
    }
    {
        CResWOK* pRes = (CResWOK*)g_pExoResMan->GetResObject(m_cResRef, RESTYPE_PWK);
        if (pRes == NULL)
        {
            pRes = new CResWOK;
            g_pExoResMan->SetResObject(m_cResRef, RESTYPE_PWK, pRes);
        }
        if (pRes->Demand())
        {
            CResMDL* pMesh = (CResMDL*)g_pExoResMan->GetResObject(m_cResRef, RESTYPE_PWK);
            EXOASSERT(pMesh != NULL);
            if (pMesh->Demand())
            {
                bLoaded = cParser.LoadMeshText(this, (const char*)pMesh->GetMDLDataPtr(), pMesh->GetMDLSize());
                pMesh->Release();
            }
            if (!g_pExoResMan->ReleaseResObject(pMesh))
            {
                delete pMesh;
            }
            pRes->Release();
        }
        if (!g_pExoResMan->ReleaseResObject(pRes))
        {
            delete pRes;
        }
    }
    return bLoaded;
}

// PC 0x00402F30
BOOL CArtPlaceableMesh::NoNonWalkPolys(const Vector& vStart, const Vector& vEnd, const float& fMinHeight,
                                       const float& fMaxHeight, const float& fRadius, CWalkHitInfo* pHitInfo)
{
    if (m_nActiveMesh < 0 || m_nActiveMesh >= m_nMeshes)
    {
        return TRUE;
    }
    return m_pMeshes[m_nActiveMesh].NoNonWalkPolys(vStart, vEnd, fMinHeight, fMaxHeight, fRadius, pHitInfo);
}

// PC 0x00402F80
BOOL CArtPlaceableMesh::NoNonWalkPolys(const Vector& vStart, const Vector& vEnd, const Vector& vMin,
                                       const Vector& vMax, const float& fRadius, CWalkHitInfo* pHitInfo)
{
    if (m_nActiveMesh < 0 || m_nActiveMesh >= m_nMeshes)
    {
        return TRUE;
    }
    return m_pMeshes[m_nActiveMesh].NoNonWalkPolys(vStart, vEnd, vMin, vMax, fRadius, pHitInfo);
}

// PC 0x00402FB0
BOOL CArtPlaceableMesh::GetMeshBoundingBox(Vector& vMin, Vector& vMax)
{
    if (m_nActiveMesh >= 0 && m_nActiveMesh < m_nMeshes)
    {
        return m_pMeshes[m_nActiveMesh].GetMeshBoundingBox(vMin, vMax);
    }
    vMin.m_fX = vMin.m_fY = vMin.m_fZ = 0.0f;
    vMax.m_fX = vMax.m_fY = vMax.m_fZ = 0.0f;
    return FALSE;
}

// PC 0x00402FF0
BOOL CArtPlaceableMesh::GetMeshBoundingBoxLocal(Vector& vMin, Vector& vMax)
{
    if (m_nActiveMesh >= 0 && m_nActiveMesh < m_nMeshes)
    {
        return m_pMeshes[m_nActiveMesh].GetMeshBoundingBoxLocal(vMin, vMax);
    }
    vMin.m_fX = vMin.m_fY = vMin.m_fZ = 0.0f;
    vMax.m_fX = vMax.m_fY = vMax.m_fZ = 0.0f;
    return FALSE;
}

// PC 0x00403030
BOOL CArtPlaceableMesh::GetMeshLocalCenter(Vector& vCenter)
{
    if (m_nActiveMesh >= 0 && m_nActiveMesh < m_nMeshes)
    {
        return m_pMeshes[m_nActiveMesh].GetMeshLocalCenter(vCenter);
    }
    vCenter = Vector(0.0f, 0.0f, 0.0f);
    return FALSE;
}

// PC 0x00403090
BOOL CArtPlaceableMesh::GetMeshRadius(float& fRadius)
{
    if (m_nActiveMesh >= 0 && m_nActiveMesh < m_nMeshes)
    {
        return m_pMeshes[m_nActiveMesh].GetMeshRadius(fRadius);
    }
    fRadius = 0.0f;
    return FALSE;
}

// PC 0x004030C0
CStateMesh* CArtPlaceableMesh::GetMesh(int nMesh)
{
    if (nMesh < 0 || nMesh >= m_nMeshes)
    {
        return NULL;
    }
    return &m_pMeshes[nMesh];
}

// PC 0x004030F0
CStateMesh::CStateMesh()
    : CCollisionMesh(RESTYPE_PWK, RESTYPE_PWK)
{
    m_pWalkTos = NULL;
    m_nWalkTos = 0;
    m_nVertexCount = 0;
    m_pVertices = NULL;
    m_nFaceCount = 0;
    m_nAdjacencyCount = 0;
    m_pFaces = NULL;
    m_pFaceNormals = NULL;
    m_pFaceDistances = NULL;
    m_pWaterPlaneHeights = NULL;
    m_nWalkableMaterialMask = 1;
    m_nDrivableMaterialMask = 2;
    m_nLOSMaterialMask = 4;
    m_nWalkCheckMaterialMask = 8;
    m_nAllMaterialsMask = 0xF;
}

// PC 0x00403270
CStateMesh::~CStateMesh()
{
    delete[] m_pWalkTos;
    if (m_bBinary)
    {
        m_pVertices = NULL;
        m_pFaces = NULL;
        m_pFaceMaterials = NULL;
        m_pFaceDistances = NULL;
        m_pFaceNormals = NULL;
    }
    else
    {
        delete[] m_pVertices;
        m_pVertices = NULL;
        delete[] m_pFaces;
        m_pFaces = NULL;
        delete[] m_pFaceMaterials;
        m_pFaceMaterials = NULL;
        delete[] m_pFaceNormals;
        m_pFaceNormals = NULL;
        delete[] m_pFaceDistances;
        m_pFaceDistances = NULL;
        delete[] m_pWaterPlaneHeights;
    }
    m_pWaterPlaneHeights = NULL;
}

// PC 0x00403D80
BOOL CStateMesh::InitWalkTos(int nWalkTos)
{
    BOOL bResult = FALSE;
    if (nWalkTos > 0)
    {
        delete[] m_pWalkTos;
        m_pWalkTos = new CWalkToPoint[nWalkTos];
        if (m_pWalkTos)
        {
            m_nWalkTos = nWalkTos;
            bResult = TRUE;
        }
    }
    return bResult;
}

// PC 0x00403370
CWalkToPoint* CStateMesh::GetWalkTo(int nWalkTo)
{
    if (nWalkTo < 0 || nWalkTo >= m_nWalkTos)
    {
        return NULL;
    }
    return &m_pWalkTos[nWalkTo];
}

// PC 0x004033A0
const Vector& CWalkToPoint::GetWorldPosition(Vector vPosition, Quaternion qOrientation)
{
    static Vector rv;
    rv = vPosition + qOrientation * m_vPosition;
    return rv;
}

// Dead code: not in the PC executable
const Quaternion& CWalkToPoint::GetOrientation(Quaternion qOrientation)
{
    static Quaternion rq(Vector(0.0f, 0.0f, 1.0f), m_fOrientation);
    rq = rq * qOrientation;
    return rq;
}

// PC 0x00403530
void CStateMesh::GetVertex(int nVertex, float* pfX, float* pfY, float* pfZ)
{
    if (m_pVertices && nVertex < m_nVertexCount)
    {
        Vector vVertex = LocalToWorld(m_pVertices[nVertex]);
        *pfX = vVertex.m_fX;
        *pfY = vVertex.m_fY;
        *pfZ = vVertex.m_fZ;
    }
}

// PC 0x00403580
void CStateMesh::GetVertex(int nVertex, Vector* pvVertex)
{
    if (m_pVertices && nVertex < m_nVertexCount)
    {
        *pvVertex = LocalToWorld(m_pVertices[nVertex]);
    }
}

// PC 0x004035D0
void CStateMesh::GetVertexLocal(int nVertex, Vector* pvVertex)
{
    if (m_pVertices && nVertex < m_nVertexCount)
    {
        *pvVertex = m_pVertices[nVertex];
    }
}

// PC 0x00403610
void CStateMesh::GetTriangleVertices(int nTriangle, int* pnFirst, int* pnSecond, int* pnThird)
{
    if (nTriangle < GetNumTriangles())
    {
        int nVertexOffset = nTriangle * 3;

        *pnFirst = m_pFaces[nVertexOffset];
        *pnSecond = m_pFaces[nVertexOffset + 1];
        *pnThird = m_pFaces[nVertexOffset + 2];
    }
}

// PC 0x00403E20
float CStateMesh::GetWaterPlaneHeight(int nTriangle)
{
    float fHeight = -1.0f;
    if (nTriangle >= 0 && nTriangle < GetNumTriangles())
    {
        if (GetWalkMeshNode()->m_lPuddleFaces.GetSize() > 0)
        {
            fHeight = m_pWaterPlaneHeights[nTriangle];
        }
    }
    return fHeight;
}

// PC 0x00403660
float CStateMesh::GetTriangleDistance(int nTriangle)
{
    float fDistance = 0.0f;
    if (nTriangle >= 0 && nTriangle < GetNumTriangles())
    {
        fDistance = m_pFaceDistances[nTriangle];
    }
    return fDistance;
}

void CStateMesh::TransformToWorld(const Vector& vPosition)
{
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

// PC 0x004036A0
void CStateMesh::SetWaterPlaneHeightCount(int nCount)
{
    EXOASSERT(nCount == m_nFaceCount);
    if (!m_bBinary)
    {
        m_pWaterPlaneHeights = new float[nCount];
    }
}

// PC 0x004036F0
void CStateMesh::SetTriangleCount(int nCount)
{
    m_nFaceCount = nCount;
    if (!m_bBinary)
    {
        m_pFaces = new int[3 * nCount];
        m_pFaceDistances = new float[nCount];
        m_pFaceNormals = new Vector[nCount];
        m_pFaceMaterials = new int[nCount];
    }
}

// PC 0x004037A0
void CStateMesh::SetVertexCount(int nCount)
{
    m_nVertexCount = nCount;
    m_pVertices = new Vector[nCount];
}

// PC 0x00403800
void CStateMesh::ComputeMeshNormals()
{
    if (!m_bBinary)
    {
        for (int i = 0; i < m_nFaceCount; i++)
        {
            Vector vFirst = m_pVertices[m_pFaces[3 * i]];
            Vector vSecond = m_pVertices[m_pFaces[3 * i + 1]];
            Vector vThird = m_pVertices[m_pFaces[3 * i + 2]];
            Vector vNormal = NormalOf(vFirst, vSecond, vThird);
            m_pFaceNormals[i] = vNormal;
            m_pFaceDistances[i] = -(vNormal * vFirst);
        }
    }
}

// PC 0x00403910
BOOL CStateMesh::GetMeshBoundingBoxLocal(Vector& vMin, Vector& vMax)
{
    if (!m_vBoundingBoxMin.IsZero() && !m_vBoundingBoxMax.IsZero())
    {
        vMin = m_vBoundingBoxMin;
        vMax = m_vBoundingBoxMax;
        return TRUE;
    }

    BOOL bFound = FALSE;
    if (m_pVertices == NULL)
    {
        return FALSE;
    }
    for (int nVertex = 0; nVertex < m_nVertexCount; nVertex++)
    {
        Vector vVertex = m_pVertices[nVertex];
        if (!bFound)
        {
            vMax = vVertex;
            vMin = vVertex;
            bFound = TRUE;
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
    m_vBoundingBoxMax = vMax;
    m_vBoundingBoxMin = vMin;
    return bFound;
}

// PC 0x00403B00
BOOL CStateMesh::GetMeshLocalCenter(Vector& vCenter)
{
    Vector vMin;
    Vector vMax;
    BOOL bResult = GetMeshBoundingBoxLocal(vMin, vMax);
    if (bResult)
    {
        vCenter = (vMax + vMin) * 0.5f;
    }
    else
    {
        vCenter.m_fX = 0.0f;
        vCenter.m_fY = 0.0f;
        vCenter.m_fZ = 0.0f;
    }
    return bResult;
}

// PC 0x00403BC0
BOOL CStateMesh::GetMeshRadius(float& fRadius)
{
    Vector vMin;
    Vector vMax;
    Vector vSize;
    BOOL bResult = GetMeshBoundingBoxLocal(vMin, vMax);
    if (bResult)
    {
        vSize = vMax - vMin;
        fRadius = (vSize * vSize) * 0.25f;
        __asm
        {
            rsqrtss xmm0, fRadius
            rcpss xmm0, xmm0
            movss fRadius, xmm0
        }
    }
    else
    {
        fRadius = 0.0f;
    }
    return bResult;
}

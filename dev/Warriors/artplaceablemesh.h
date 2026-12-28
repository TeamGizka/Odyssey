#ifndef _ARTPLACEABLEMESH_H_
#define _ARTPLACEABLEMESH_H_

#include "ccollisionmesh.h"

///////////////////////////////////////////////////////////////////////////////
//  CWalkToPoint
//
//  A point a creature walks to before it uses a placeable, in the
//  placeable's space (16 bytes).
///////////////////////////////////////////////////////////////////////////////

class CWalkToPoint
{
public:
    const Vector& GetWorldPosition(Vector vPosition, Quaternion qOrientation);
    const Quaternion& GetOrientation(Quaternion qOrientation);

    Vector m_vPosition;                     // +0
    float m_fOrientation;                   // +12
};

///////////////////////////////////////////////////////////////////////////////
//  CStateMesh
//
//  The walk mesh of one state of a placeable, read from its PWK (196 bytes).
///////////////////////////////////////////////////////////////////////////////

class CStateMesh : public CCollisionMesh
{
public:
    // PC 0x004030F0
    CStateMesh() : CCollisionMesh(RESTYPE_PWK, RESTYPE_PWK)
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
    ~CStateMesh();

    virtual void ComputeMeshNormals();
    virtual int GetMeshLocalCenter(Vector& vCenter);
    virtual int GetMeshRadius(float& fRadius);
    virtual int GetMeshBoundingBoxLocal(Vector& vMin, Vector& vMax);
    // PC 0x00403210
    virtual int GetNumTriangles() { return m_nFaceCount; }
    virtual void GetTriangleVertices(int nTriangle, int* pnFirst, int* pnSecond, int* pnThird);
    virtual void GetVertex(int nVertex, float* pfX, float* pfY, float* pfZ);
    virtual void GetVertex(int nVertex, Vector* pvVertex);
    virtual void GetVertexLocal(int nVertex, Vector* pvVertex);
    void TransformToWorld(const Vector& vPosition);
    virtual float GetTriangleDistance(int nTriangle);
    virtual float GetWaterPlaneHeight(int nTriangle);
    // PC 0x00403220
    virtual Vector GetTriangleNormal(int nTriangle)
    {
        if (m_pFaceNormals == NULL)
        {
            return Vector(0.0f, 0.0f, 1.0f);
        }
        return m_pFaceNormals[nTriangle];
    }
    virtual void SetTriangleCount(int nCount);
    virtual void SetWaterPlaneHeightCount(int nCount);
    virtual void SetVertexCount(int nCount);

    CWalkToPoint* GetWalkTo(int nWalkTo);
    int InitWalkTos(int nWalkTos);

    int m_nVertexCount;                     // +160
    Vector* m_pVertices;                    // +164
    int m_nFaceCount;                       // +168
    int* m_pFaces;                          // +172
    Vector* m_pFaceNormals;                 // +176
    float* m_pFaceDistances;                // +180
    float* m_pWaterPlaneHeights;            // +184
    CWalkToPoint* m_pWalkTos;               // +188
    int m_nWalkTos;                         // +192
};

///////////////////////////////////////////////////////////////////////////////
//  CArtPlaceableMesh
//
//  The walk meshes of a placeable, one for each state, and the one the
//  placeable's state makes active (28 bytes).
///////////////////////////////////////////////////////////////////////////////

class CArtPlaceableMesh
{
public:
    CArtPlaceableMesh();
    ~CArtPlaceableMesh();

    int Init(int nMeshes);
    int SetActiveMesh(int nMesh);
    CStateMesh* GetActiveMesh();
    CStateMesh* GetMesh(int nMesh);
    int LoadMesh();
    int NoNonWalkPolys(const Vector& vStart, const Vector& vEnd, const float& fMinHeight,
                       const float& fMaxHeight, const float& fRadius, CWalkHitInfo* pHitInfo);
    int NoNonWalkPolys(const Vector& vStart, const Vector& vEnd, const Vector& vMin,
                       const Vector& vMax, const float& fRadius, CWalkHitInfo* pHitInfo);
    int GetMeshBoundingBox(Vector& vMin, Vector& vMax);
    int GetMeshBoundingBoxLocal(Vector& vMin, Vector& vMax);
    int GetMeshLocalCenter(Vector& vCenter);
    int GetMeshRadius(float& fRadius);

    // Inferred: CArea::NoPlaceablesOnLine holds both bodies expanded (the active mesh test, then
    // the copy through a reference of its own) and no build has a copy or a symbol of them.
    // The names follow the members they write; CSWRoomSurfaceMesh::SetOrientation is the
    // nearest attested relative.
    void SetWorldPosition(const Vector& vWorldPosition)
    {
        if (m_nActiveMesh >= 0 && m_nActiveMesh < m_nMeshes)
        {
            m_pMeshes[m_nActiveMesh].m_vWorldPosition = vWorldPosition;
        }
    }
    void SetOrientation(const Quaternion& qOrientation)
    {
        if (m_nActiveMesh >= 0 && m_nActiveMesh < m_nMeshes)
        {
            m_pMeshes[m_nActiveMesh].m_qOrientation = qOrientation;
        }
    }

    CStateMesh* m_pMeshes;                  // +0
    int m_nMeshes;                          // +4
    int m_nActiveMesh;                      // +8
    CResRef m_cResRef;                      // +12
};

#endif

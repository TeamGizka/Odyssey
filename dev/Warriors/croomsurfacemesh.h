#ifndef _CROOMSURFACEMESH_H_
#define _CROOMSURFACEMESH_H_

#include "ccollisionmesh.h"

// How the material requirements of a hit test combine
enum RequirementListCombinationType
{
    REQUIREMENT_LIST_ANY = 0,
    REQUIREMENT_LIST_ALL = 1
};

///////////////////////////////////////////////////////////////////////////////
//  CRoomSurfaceMeshHitInfo
//
//  The request and the result of a hit test against a room's walk mesh
//  (36 bytes).
///////////////////////////////////////////////////////////////////////////////

class CRoomSurfaceMeshHitInfo
{
public:
    CRoomSurfaceMeshHitInfo(unsigned long nMask = 0xFFFFFFFF, RequirementListCombinationType nCombination = REQUIREMENT_LIST_ALL);

    void ClearAll(unsigned long nMask = 0xFFFFFFFF, RequirementListCombinationType nCombination = REQUIREMENT_LIST_ALL);
    void ClearOutput();
    int GetMaterialMask() { return m_nMaterialMask; } // inferred: the mask is read ahead of each mask getter

    int m_nMaterialMask;                    // +0
    RequirementListCombinationType m_nCombination; // +4
    int m_nTraversalMask;                   // +8
    BOOL m_bHit;                             // +12
    int m_nHitFace;                         // +16
    Vector m_vHitPosition;                  // +20
    int m_nHitMaterialMask;                 // +32
};

///////////////////////////////////////////////////////////////////////////////
//  CRoomSurfaceMesh
//
//  The walk mesh of a room: the AABB part of its Aurora room (160 bytes).
///////////////////////////////////////////////////////////////////////////////

class CRoomSurfaceMesh : public CCollisionMesh
{
public:
    CRoomSurfaceMesh();
    ~CRoomSurfaceMesh();

    virtual int SaveBinaryMesh(const CExoString& sFileName);
    virtual void TransformToWorld(const Vector& vPosition);
    virtual int LoadMeshBinary(CResWOK* pMesh);
    virtual BOOL LoadMeshText(unsigned char* pData, unsigned long nDataSize);
    // PC 0x00469290
    virtual Vector GetBoundBoxMin()
    {
        PartAABB* pWalkMesh = GetWalkMesh();
        Vector vResult = pWalkMesh ? LocalToWorld(pWalkMesh->m_vMinimum) : Vector(0.0f, 0.0f, 0.0f);
        return vResult;
    }
    // PC 0x004692F0
    virtual Vector GetBoundBoxMax()
    {
        PartAABB* pWalkMesh = GetWalkMesh();
        Vector vResult = pWalkMesh ? LocalToWorld(pWalkMesh->m_vMaximum) : Vector(0.0f, 0.0f, 0.0f);
        return vResult;
    }

    BOOL CheckAABBAll(Vector vStart, Vector vEnd, CRoomSurfaceMeshHitInfo& hitInfo);
    BOOL CheckAABBWalkable(Vector vStart, Vector vEnd, CRoomSurfaceMeshHitInfo& hitInfo);
    void GetTriangleVertices(int nLevel, int nTriangle, int* pnFirst, int* pnSecond, int* pnThird);
    int GetSurfaceMaterial(Vector vPosition);
    int FindTriangle(const Vector& vPosition, BOOL bWalkable, BOOL bDrivable, Vector vDirection,
                     CCollisionMesh** ppMesh, RequirementListCombinationType nCombination);
    float ComputeHeight(Vector vPosition, BOOL bWalkable, BOOL bDrivable);
    void AddCrossing(const Vector& vStart, const Vector& vDirection, const Vector& vCrossing, int& nCrossings, int nFace);
    BOOL CheckAABBLineOfSight(Vector vStart, Vector vEnd, CRoomSurfaceMeshHitInfo& hitInfo);
    int CheckAABBNode(int nNode, const Vector& vMinimum, Vector& vMaximum, CRoomSurfaceMeshHitInfo& hitInfo);
    BOOL CheckAABBNodeSimple(int, const Vector&, Vector&, CRoomSurfaceMeshHitInfo&);
    BOOL ClippedLineSegmentWalkable(const Vector& vStart, const Vector& vEnd, Vector& vClippedStart, Vector& vClippedEnd, float& fMinHeight, float& fMaxHeight, int& nFace);
    BOOL ComputeClippedLineSegment(Vector vStart, Vector vEnd, Vector& vClippedStart, Vector& vClippedEnd, int& nFace);
    float ComputeHeight(int nFace, Vector vPosition);
    void ComputeRoomBorder();
    void ComputeTriangleAdjacency();
    int GetAdjacentEdge(int);
    int GetAdjacentRoom(int nEdge);
    BOOL GetEdgeVertex(int nEdge, Vector& vVertex);
    BOOL GetEdgeVertices(int nEdge, Vector& vFirst, Vector& vSecond);
    void GetTriangleAdjacency(int nLevel, int nTriangle, int* pnFirst, int* pnSecond, int* pnThird);
    int IsPointInPolygon(const Vector& vStart, const Vector& vEnd, int& nFace);
    BOOL SetEdgeVertex(int nEdge, Vector& vVertex);
    int SetRoomAdjacency(CRoomSurfaceMesh* pOther, int nRoom, int nOtherRoom, const Vector& vPosition, const Vector& vOtherPosition);
    void TransformAABBToWorld(int nNode, const Vector& vOffset);
    int WeldEdgeVertices(CRoomSurfaceMesh* pOther, float fTolerance, const Vector& vPosition, const Vector& vOtherPosition);
};

#endif

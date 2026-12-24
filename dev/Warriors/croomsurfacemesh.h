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
    CRoomSurfaceMeshHitInfo(unsigned int nMask, RequirementListCombinationType nCombination);

    void ClearAll(unsigned int nMask, RequirementListCombinationType nCombination);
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
    virtual int LoadMeshText(unsigned char* pData, unsigned int nDataSize);
    virtual Vector GetBoundBoxMin();
    virtual Vector GetBoundBoxMax();

    int CheckAABBAll(Vector vStart, Vector vEnd, CRoomSurfaceMeshHitInfo& hitInfo);
    int CheckAABBWalkable(Vector vStart, Vector vEnd, CRoomSurfaceMeshHitInfo& hitInfo);
    int GetSurfaceMaterial(Vector vPosition);
    int FindTriangle(const Vector& vPosition, BOOL bWalkable, BOOL bDrivable, Vector vDirection,
                     CCollisionMesh** ppMesh, RequirementListCombinationType nCombination);
    float ComputeHeight(Vector vPosition, BOOL bWalkable, BOOL bDrivable);
};

#endif

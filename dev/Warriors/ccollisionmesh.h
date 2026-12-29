#ifndef _CCOLLISIONMESH_H_
#define _CCOLLISIONMESH_H_

#include <float.h>
#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurmodel.h"
#include "../Aurora/aurscene.h"

class CResWOK;

///////////////////////////////////////////////////////////////////////////////
//  CWalkHitInfo
//
//  What a walk test hit: the face, the point and the blocking surface.
///////////////////////////////////////////////////////////////////////////////

class CWalkHitInfo
{
public:
    enum { FAILURE_BLOCKED = 1, FAILURE_INSIDE_TRIANGLE = 2 };
    enum { INTERSECTION_LINE = 1, INTERSECTION_CORNER = 2,
           INTERSECTION_TRIANGLE = 3 };

    // The materials a walk test is made against (m_nCheckType).
    enum
    {
        CHECK_WALKABLE = 0,
        CHECK_NOT_WALKABLE = 1,
        CHECK_LINE_OF_SIGHT = 2,
        CHECK_DRIVABLE = 3,
        CHECK_NOT_DRIVABLE = 4,
        CHECK_ALL_MATERIALS = 5,
        CHECK_NOT_LINE_OF_SIGHT = 7
    };
    // PC 0x0040F6E0
    CWalkHitInfo()
    {
        m_nFailureReason = 0;
        m_nIntersectionType = 0;
        m_nFace = -1;
        m_oidBlocker = 0xFFFFFFFF;
        m_bIgnoreHeight = 0;
        m_fHitDistance = FLT_MAX;
        m_nCheckType = -1;
        m_nReserved100 = 0;
        m_nReserved104 = 0;
    }
    // PC 0x0040ED70
    void Reset()
    {
        m_nFailureReason = 0;
        m_nIntersectionType = 0;
        m_nFace = -1;
        m_oidBlocker = 0xFFFFFFFF;
        m_bIgnoreHeight = 0;
        m_fHitDistance = FLT_MAX;
        m_nCheckType = -1;
        m_nReserved100 = 0;
        m_nReserved104 = 0;
    }
    // PC 0x0040ECE0
    void SetHitInfo(int nFailureReason, Vector vHitPosition, Vector vNormal,
                    Vector vVertex1, Vector vVertex2, int nIntersectionType,
                    Vector vDirection)
    {
        m_nFailureReason = nFailureReason;
        m_vHitPosition = vHitPosition;
        m_vNormal = vNormal;
        m_vVertex1 = vVertex1;
        m_vVertex2 = vVertex2;
        m_nIntersectionType = nIntersectionType;
        m_vDirection = vDirection;
    }

    int m_nFailureReason;                   // +0
    int m_nFace;                            // +4
    Vector m_vHitPosition;                  // +8
    Vector m_vReserved20;                   // +20, not named yet
    Vector m_vNormal;                       // +32
    Vector m_vVertex1;                      // +44
    Vector m_vVertex2;                      // +56
    Vector m_vDirection;                    // +68
    unsigned long m_oidBlocker;             // +80
    int m_nIntersectionType;                // +84
    BOOL m_bIgnoreHeight;                    // +88
    float m_fHitDistance;                   // +92
    int m_nCheckType;                       // +96
    int m_nReserved100;                     // +100, not named yet
    int m_nReserved104;                     // +104, not named yet
    void Clear()
    {
        m_nFailureReason = 0;
        m_nIntersectionType = 0;
        m_nFace = -1;
        m_oidBlocker = 0xFFFFFFFF;
        m_bIgnoreHeight = 0;
        m_fHitDistance = FLT_MAX;
        m_nCheckType = -1;
        m_nReserved100 = 0;
        m_nReserved104 = 0;
    }
};

///////////////////////////////////////////////////////////////////////////////
//  CCollisionMesh
//
//  The walk mesh of a room, a door or a placeable (160 bytes).  A room's mesh
//  is the AABB part of its Aurora room; the others are loaded from a WOK.
///////////////////////////////////////////////////////////////////////////////

class CCollisionMesh
{
public:
    CCollisionMesh(unsigned short nTextResType, unsigned short nBinaryResType);
    ~CCollisionMesh();

    // PC 0x00403180
    virtual void SetAurRoom(CAurRoom* pAurRoom) { m_pAurRoom = pAurRoom; }
    virtual void ComputeMeshNormals() {}
    virtual int GetMeshBoundingBox(Vector& vMin, Vector& vMax);
    virtual int GetMeshLocalCenter(Vector& vCenter);
    virtual int GetMeshRadius(float& fRadius);
    virtual int GetMeshBoundingBoxLocal(Vector& vMin, Vector& vMax);
    // PC 0x00403190
    virtual void InvalidateBoundingBox()
    {
        m_vBoundingBoxMax.m_fX = 0.0f;
        m_vBoundingBoxMax.m_fY = 0.0f;
        m_vBoundingBoxMax.m_fZ = 0.0f;
        m_vBoundingBoxMin.m_fX = 0.0f;
        m_vBoundingBoxMin.m_fY = 0.0f;
        m_vBoundingBoxMin.m_fZ = 0.0f;
    }
    virtual int GetNumTriangles();
    virtual void GetTriangleVertices(int nTriangle, int* pnFirst, int* pnSecond, int* pnThird);
    virtual void GetVertex(int nVertex, float* pfX, float* pfY, float* pfZ);
    virtual void GetVertex(int nVertex, Vector* pvVertex);
    virtual void GetVertexLocal(int nVertex, Vector* pvVertex);
    // PC 0x00403C90
    virtual int GetNumVertices()
    {
        if (m_pAurRoom && m_pAurRoom->m_pWalkMesh && m_pAurRoom->m_pWalkMesh->m_pNode)
        {
            return ((MdlNodeAABB*)m_pAurRoom->m_pWalkMesh->m_pNode)->m_lVertices.m_nCount;
        }
        return 0;
    }
    // PC 0x004F5440
    virtual int LoadDefaultMesh() { return 1; }
    virtual int SaveBinaryMesh(const CExoString& sFileName);
    virtual void TransformToWorld(const Vector& vPosition);
    // PC 0x004031B0
    virtual void GetResourceForBinaryWalkMesh(CResRef& cResRef) { cResRef = m_cModelName; }
    virtual void GetResourceForTextWalkMesh(CResRef& cResRef) { cResRef = m_cModelName; }
    // PC 0x00532170
    virtual int GetRoomBorderMaterialMask() { return GetWalkableMaterialMask(); }
    // PC 0x004031D0
    virtual int GetDrivableMaterialMask() { return m_nDrivableMaterialMask; }
    // PC 0x004031E0
    virtual int GetWalkCheckMaterialMask() { return m_nWalkCheckMaterialMask; }
    virtual int GetLOSMaterialMask() { return m_nLOSMaterialMask; }
    // PC 0x004031F0
    virtual int GetWalkableMaterialMask() { return m_nWalkableMaterialMask; }
    // PC 0x00403200
    virtual int GetAllMaterialsMask() { return m_nAllMaterialsMask; }
    virtual int GetTriangleMaterial(int nTriangle);
    virtual int TriangleIsWalkable(int nTriangle);
    virtual int TriangleIsDrivable(int nTriangle);
    virtual float GetTriangleDistance(int nTriangle);
    virtual float GetWaterPlaneHeight(int nTriangle);
    // PC 0x004314F0
    virtual Vector GetTriangleNormal(int nTriangle)
    {
        return GetWalkMeshNode()->m_lFaces[nTriangle].m_vNormal;
    }
    virtual Vector WorldToLocal(const Vector& vPosition);
    virtual Vector LocalToWorld(const Vector& vPosition);
    virtual Vector NormalWorldToLocal(const Vector& vNormal);
    virtual Vector NormalLocalToWorld(const Vector& vNormal);
    virtual float ZWorldToZLocal(float fZ);
    virtual float ZLocalToZWorld(float fZ);
    virtual void SetTriangleCount(int nCount);
    virtual int LoadMeshBinary(CResWOK* pMesh);
    virtual int LoadMeshText(unsigned char* pData, unsigned int nDataSize);
    virtual void SetWaterPlaneHeightCount(int nCount) {}
    virtual void SetVertexCount(int nCount) {}

    BOOL TriangleInAxisCube(Vector* pTriangle, const Vector& vMin, const Vector& vMax);
    BOOL TriangleInAxisRect(Vector* pTriangle, const Vector& vMin, const Vector& vMax);
    BOOL SameSide(const Vector& vFirst, const Vector& vSecond, const Vector& vA, const Vector& vB);
    int PointInTriangle(const Vector* pTriangle, const Vector& vNormal, Vector& vPoint);
    float DistTrianglePoint(Vector* pTriangle, const Vector& vNormal, const Vector& vPoint, Vector* pvClosest);
    int MovingSphereTriangleIntersect(Vector* pTriangle, Vector& vNormal, Vector& vStart,
                                             float fRadius, float fLength, Vector& vDirection,
                                             float& fT, Vector* pvNormal, Vector* pvPoint);

    int LoadMesh(int nType);
    CResRef GetTriangleFootstepVisualEffect(int nTriangle);
    int NoNonWalkPolys(const Vector& vStart, const Vector& vEnd, const Vector& vMin,
                       const Vector& vMax, float fRadius, CWalkHitInfo* pHitInfo);
    int NoNonWalkPolys(const Vector& vStart, const Vector& vEnd, float fMinHeight,
                       float fMaxHeight, float fRadius, CWalkHitInfo* pHitInfo);
    void CreateNewMaterialIDs();
    int NoNonWalkPolysAABB(const Vector& vStart, const Vector& vEnd, float fRadius,
                           CWalkHitInfo* pHitInfo);
    static int ConvertPlaceable(const CResRef& cPlaceable, const CExoString& sDirectory);
    static BOOL ConvertRooms(const CResRef& cLayout, const CExoString& sDirectory);
    BOOL GetMeshOutline(Vector& vFirst, Vector& vSecond, Vector& vThird, Vector& vFourth);
    BOOL LoadMeshString(unsigned char** ppData, unsigned long* pnDataSize, unsigned char* pBuffer, unsigned long nBufferSize);
    int RenderMesh(int nFlag, unsigned long nColor, unsigned long nMask);

    PartAABB* GetWalkMesh() { return m_pAurRoom ? m_pAurRoom->m_pWalkMesh : NULL; }
    MdlNodeAABB* GetWalkMeshNode()
    {
        return (m_pAurRoom && m_pAurRoom->m_pWalkMesh) ? (MdlNodeAABB*)m_pAurRoom->m_pWalkMesh->m_pNode : NULL;
    }

    int m_nType;                            // +4
    int m_nMeshType;                        // +8
    CResRef m_cModelName;                      // +12
    CRes* m_pRes;                           // +28
    Vector m_vWorldPosition;                // +32
    Vector m_vPosition;                     // +44
    Quaternion m_qOrientation;              // +56
    unsigned short m_nBinaryResType;        // +72
    unsigned short m_nTextResType;          // +74
    CAurRoom* m_pAurRoom;                   // +76
    Vector m_vBoundingBoxMin;               // +80
    Vector m_vBoundingBoxMax;               // +92
    BOOL m_bBinary;                          // +104
    int m_nAdjacencyCount;                  // +108
    int* m_pFaceMaterials;                  // +112
    Vector m_avUsePoints[2];                // +116
    int m_nLOSMaterialMask;                 // +140
    int m_nWalkableMaterialMask;            // +144
    int m_nWalkCheckMaterialMask;           // +148
    int m_nAllMaterialsMask;                // +152
    int m_nDrivableMaterialMask;            // +156
};

#endif

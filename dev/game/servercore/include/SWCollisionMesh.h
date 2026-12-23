#ifndef __SWCOLLISIONMESH_H__
#define __SWCOLLISIONMESH_H__

#include "math3d.h"
#include "gameobjectarray.h"

class CWalkHitInfo
{
public:

    enum { FAILURE_BLOCKED = 1, FAILURE_INSIDE_TRIANGLE = 2 };
    enum { INTERSECTION_LINE = 1, INTERSECTION_CORNER = 2,
           INTERSECTION_TRIANGLE = 3 };

    int m_nFailureReason;

    Vector m_vHitPosition;
    Vector m_vNormal;
    Vector m_vVertex1;
    Vector m_vVertex2;
    Vector m_vDirection;
    OBJECT_ID m_oidBlocker;
    int m_nIntersectionType;
    // PC 0x004B14B0  Xbox 0x0003AFE0
    CWalkHitInfo()
    {
        m_nFailureReason = 0;
        m_nIntersectionType = 0;
        m_oidBlocker = OBJECT_INVALID;
    }
    // PC 0x004BB570  Xbox 0x00168BA0
    void SetHitInfo(int nFailureReason, const Vector& vHitPosition,
                    const Vector& vNormal, const Vector& vVertex1,
                    const Vector& vVertex2, int nIntersectionType,
                    const Vector& vDirection)
    {
        m_nFailureReason = nFailureReason;
        m_vHitPosition = vHitPosition;
        m_vNormal = vNormal;
        m_vVertex1 = vVertex1;
        m_vVertex2 = vVertex2;
        m_nIntersectionType = nIntersectionType;
        m_vDirection = vDirection;
    }
};

class CResBWM;
class CResRef;
class Vector;
#include "exoresman.h"

class CRes;
class CWalkHitInfo;

class CSWCollisionMesh
{
public:

    enum RenderColor
    {
        RENDER_COLOR_RED = 0xFFFF0000,
        RENDER_COLOR_GREEN = 0xFF00FF00
    };

    CSWCollisionMesh(unsigned short nTextResType,
                     unsigned short nBinaryResType);
    ~CSWCollisionMesh();
    // PC 0x0063E7A0
    virtual int LoadDefaultMesh()
    {
        return 1;
    }

    virtual int SaveBinaryMesh(const CExoString& sFileName);
#ifndef _XBOX
    static int ConvertPlaceable(const CResRef& cPlaceable, const CExoString& sDirectory);
    static int ConvertDoor(const CResRef& cDoor, const CExoString& sDirectory);
    static BOOL ConvertRooms(const CResRef& cLayout, const CExoString& sDirectory);
#endif
    virtual void TransformToWorld(const Vector& vPosition);
    virtual void GetResourceForBinaryWalkMesh(CResRef& cResRef)  // PC 0x00582180  Xbox 0x00168C30
    {
        cResRef = m_cModelName;
    }
    virtual void GetResourceForTextWalkMesh(CResRef& cResRef)  // PC 0x00582180
    {
        cResRef = m_cModelName;
    }
    // PC 0x00406490
    virtual int GetWalkCheckMaterialMask()
    {
        return -1;
    }
    // PC 0x00406490
    virtual int GetLOSMaterialMask()
    {
        return -1;
    }
    // PC 0x00406490
    virtual int GetWalkableMaterialMask()
    {
        return -1;
    }
    // PC 0x00406490
    virtual int GetAllMaterialsMask()
    {
        return -1;
    }

    virtual int LoadMeshBinary(CResBWM* pMesh);
    virtual BOOL LoadMeshText(unsigned char* pData, unsigned long nDataSize);

    int LoadMesh(int nType);
    BOOL LoadMeshString(unsigned char** ppData, unsigned long* pnDataSize,
                        unsigned char* pBuffer, unsigned long nBufferSize);
    void SetTriangleCount(int nCount);
    void SetVertexCount(int nCount);
    Vector WorldToLocal(const Vector& vPosition);
    float ZWorldToZLocal(float fZ);
    Vector LocalToWorld(const Vector& vPosition);

    Vector GetUsePoint(int nUsePoint)
    {
        return LocalToWorld(m_avUsePoints[nUsePoint]);
    }
    Vector NormalLocalToWorld(const Vector& vPosition);
    void ComputeMeshNormals();
    BOOL GetMeshBoundingBox(Vector& vMin, Vector& vMax);
    BOOL GetMeshOutline(Vector& vFirst, Vector& vSecond, Vector& vThird,
                        Vector& vFourth);
    void GetTriangleVertices(int nTriangle, int* pnFirst, int* pnSecond,
                             int* pnThird);
    void GetVertex(int nVertex, float* pfX, float* pfY, float* pfZ);
    void GetVertex(int nVertex, Vector* pvVertex);
    void GetFaceVertex(int nIndex, int nCorner, Vector& vVertex);
    int RenderMesh(int nFlag, unsigned long nColor, unsigned long nMask);
    int NoNonWalkPolysOnRoom(const Vector& vStart, const Vector& vEnd, float fMinHeight,
                             float fMaxHeight, float fRadius, CWalkHitInfo* pHitInfo);
    BOOL NoNonWalkPolys(const Vector& vStart, const Vector& vEnd, float fMinHeight,
                        float fMaxHeight, float fRadius, CWalkHitInfo* pHitInfo);

    int m_nType;
    int m_nMeshType;
    CResRef m_cModelName;
    CRes* m_pRes;
    Vector m_vWorldPosition;
    Vector m_vPosition;
    Quaternion m_qOrientation;
    unsigned short m_nBinaryResType;
    unsigned short m_nTextResType;
    BOOL m_bBinary;
    int m_nVertexCount;
    Vector* m_pVertices;
    int m_nFaceCount;
    int m_nAdjacencyCount;
    int* m_pFaces;
    int* m_pFaceMaterials;
    Vector* m_pFaceNormals;
    float* m_pFaceDistances;
    Vector m_avUsePoints[2];
};

#include "math3d.h"

class CSWPlaceableSurfaceMesh : public CSWCollisionMesh
{
public:
    virtual BOOL LoadMeshText(unsigned char*, unsigned long);
    CSWPlaceableSurfaceMesh();
    ~CSWPlaceableSurfaceMesh();
    void SetUsePoint(int nIndex, const Vector& vPosition);
};

#endif

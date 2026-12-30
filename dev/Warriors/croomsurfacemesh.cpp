///////////////////////////////////////////////////////////////////////////////
//  croomsurfacemesh.cpp
//  The walk mesh of a room: hit tests against the AABB part of the Aurora
//  room, and the walk meshes of the placeables standing in it.
///////////////////////////////////////////////////////////////////////////////

#include "croomsurfacemesh.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "carea.h"
#include "artplaceable.h"
#include "cobjectid.h"

// PC 0x004693B0
CRoomSurfaceMeshHitInfo::CRoomSurfaceMeshHitInfo(unsigned long nMask, RequirementListCombinationType nCombination)
{
    ClearAll(nMask, nCombination);
}

// PC 0x004691F0
void CRoomSurfaceMeshHitInfo::ClearAll(unsigned long nMask, RequirementListCombinationType nCombination)
{
    m_nHitFace = -1;
    m_nMaterialMask = nMask & 0xF;
    m_nCombination = nCombination;
    m_nTraversalMask = 0;
    m_bHit = FALSE;
    m_nHitMaterialMask = 0;
    m_vHitPosition = Vector(0.0f, 0.0f, 0.0f);
}

void CRoomSurfaceMeshHitInfo::ClearOutput()
{
    m_bHit = FALSE;
    m_vHitPosition = Vector(0.0f, 0.0f, 0.0f);
    m_nHitMaterialMask = 0;
}

// PC 0x00469240
CRoomSurfaceMesh::CRoomSurfaceMesh()
    : CCollisionMesh(RESTYPE_MDL, RESTYPE_WOK)
{
    m_nWalkableMaterialMask = 1;
    m_nDrivableMaterialMask = 2;
    m_nLOSMaterialMask = 4;
    m_nWalkCheckMaterialMask = 8;
    m_nAllMaterialsMask = 0xF;
}

// PC 0x00469350
CRoomSurfaceMesh::~CRoomSurfaceMesh()
{
}

// PC 0x00469360
int CRoomSurfaceMesh::LoadMeshBinary(CResWOK* pMesh)
{
    return CCollisionMesh::LoadMeshBinary(pMesh) != 0;
}

// PC 0x00469380
int CRoomSurfaceMesh::SaveBinaryMesh(const CExoString& sFileName)
{
    CCollisionMesh::SaveBinaryMesh(sFileName);
    return 0;
}

// PC 0x00469390
BOOL CRoomSurfaceMesh::LoadMeshText(unsigned char* pData, unsigned long nDataSize)
{
    return TRUE;
}

void CRoomSurfaceMesh::ComputeTriangleAdjacency()
{
}

void CRoomSurfaceMesh::ComputeRoomBorder()
{
}

BOOL CRoomSurfaceMesh::CheckAABBLineOfSight(Vector vStart, Vector vEnd, CRoomSurfaceMeshHitInfo& hitInfo)
{
    return CheckAABBAll(vStart, vEnd, hitInfo);
}

// PC 0x00469780
BOOL CRoomSurfaceMesh::CheckAABBWalkable(Vector vStart, Vector vEnd, CRoomSurfaceMeshHitInfo& hitInfo)
{
    return CheckAABBAll(vStart, vEnd, hitInfo);
}

// PC 0x00469400
BOOL CRoomSurfaceMesh::CheckAABBAll(Vector vStart, Vector vEnd, CRoomSurfaceMeshHitInfo& hitInfo)
{
    CHitInfo cHitInfo(0, 0);
    cHitInfo.m_bIgnoreCutSceneObjects = TRUE;
    cHitInfo.m_bIgnoreCharacters = TRUE;
    cHitInfo.m_nType = CHitInfo::HIT_STATIC;

    if (hitInfo.GetMaterialMask() & GetWalkableMaterialMask())
    {
        cHitInfo.SetMaterialRequirement(AURORA_FACE_MATERIAL_HITCHECK, true);
    }
    if (hitInfo.GetMaterialMask() & GetDrivableMaterialMask())
    {
        cHitInfo.SetMaterialRequirement(AURORA_FACE_MATERIAL_WALKABLE, true);
    }
    if (hitInfo.GetMaterialMask() & GetLOSMaterialMask())
    {
        cHitInfo.SetMaterialRequirement(AURORA_FACE_MATERIAL_FOOTSTEPS, true);
    }

    if (m_pAurRoom)
    {
        PartAABB* pWalkMesh = m_pAurRoom->m_pWalkMesh;
        if (!pWalkMesh)
        {
            return FALSE;
        }
        vStart = WorldToLocal(vStart);
        vEnd = WorldToLocal(vEnd);
        Vector vHit(0.0f, 0.0f, 0.0f);
        if (pWalkMesh->HitCheckGeom(vStart, vEnd, &vHit, &cHitInfo, 1.0f) > 0)
        {
            hitInfo.m_bHit = TRUE;
            hitInfo.m_vHitPosition = LocalToWorld(vHit);
            hitInfo.m_nHitFace = cHitInfo.m_nOutputType;
            hitInfo.m_nHitMaterialMask = cHitInfo.m_nOutputMaterial;
            return TRUE;
        }

        vStart += Vector(0.00070710678f, 0.00070710678f, 0.0f);
        vEnd += Vector(0.00070710678f, 0.00070710678f, 0.0f);
        if (pWalkMesh->HitCheckGeom(vStart, vEnd, &vHit, &cHitInfo, 1.0f) > 0)
        {
            hitInfo.m_bHit = TRUE;
            hitInfo.m_vHitPosition = LocalToWorld(vHit);
            hitInfo.m_nHitFace = cHitInfo.m_nOutputType;
            hitInfo.m_nHitMaterialMask = cHitInfo.m_nOutputMaterial;
            return TRUE;
        }
    }
    return FALSE;
}

int CRoomSurfaceMesh::CheckAABBNode(int nNode, const Vector& vMinimum, Vector& vMaximum, CRoomSurfaceMeshHitInfo& hitInfo)
{
    return 0;
}

BOOL CRoomSurfaceMesh::CheckAABBNodeSimple(int nNode, const Vector& vMinimum, Vector& vMaximum, CRoomSurfaceMeshHitInfo& hitInfo)
{
    return FALSE;
}

BOOL CRoomSurfaceMesh::ClippedLineSegmentWalkable(const Vector& vStart, const Vector& vEnd, Vector& vClippedStart, Vector& vClippedEnd, float& fMinHeight, float& fMaxHeight, int& nFace)
{
    EXOWARNING(GetNumTriangles(), NULL);
    return FALSE;
}

BOOL CRoomSurfaceMesh::ComputeClippedLineSegment(Vector vStart, Vector vEnd, Vector& vClippedStart, Vector& vClippedEnd, int& nFace)
{
    return FALSE;
}

// PC 0x004697C0
int CRoomSurfaceMesh::FindTriangle(const Vector& vPosition, BOOL bWalkable, BOOL bDrivable, Vector vDirection,
                                   CCollisionMesh** ppMesh, RequirementListCombinationType nCombination)
{
    Vector vLocal = WorldToLocal(vPosition);
    Vector vTop(vLocal.m_fX, vLocal.m_fY, 1000.0f);
    Vector vBottom(vLocal.m_fX, vLocal.m_fY, -1000.0f);
    CRoomSurfaceMeshHitInfo hitInfo(0xFFFFFFFF, REQUIREMENT_LIST_ALL);
    if (bWalkable || bDrivable)
    {
        unsigned int nMask = 0;
        if (bWalkable)
        {
            nMask = m_nWalkableMaterialMask;
        }
        if (bDrivable)
        {
            nMask |= m_nDrivableMaterialMask;
        }
        hitInfo.m_nMaterialMask = nMask;
        hitInfo.m_nCombination = REQUIREMENT_LIST_ANY;
        CheckAABBWalkable(vTop, vBottom, hitInfo);
    }
    else
    {
        hitInfo.m_nMaterialMask = 0;
        CheckAABBAll(vTop, vBottom, hitInfo);
    }
    int nFace = hitInfo.m_nHitFace;
    if (nFace == -1)
    {
        Vector vNormal = normalize(vDirection);
        vNormal *= 0.001f;
        const Vector& vOffset = vNormal;
        vTop += vOffset;
        vBottom += vOffset;
        if (bWalkable || bDrivable)
        {
            CheckAABBWalkable(vTop, vBottom, hitInfo);
        }
        else
        {
            CheckAABBAll(vTop, vBottom, hitInfo);
        }
        nFace = hitInfo.m_nHitFace;
    }

    if (ppMesh && g_pAppBase->GetCampaign()->GetActiveArea())
    {
        Vector vMin;
        Vector vMax;
        static CWalkHitInfo s_cWalkHitInfo;
        unsigned long nIterator;
        bool bFound = false;

        *ppMesh = NULL;
        if (!bWalkable && !bDrivable)
        {
            s_cWalkHitInfo.m_nCheckType = CWalkHitInfo::CHECK_ALL_MATERIALS;
        }
        else if (bWalkable)
        {
            s_cWalkHitInfo.m_nCheckType = CWalkHitInfo::CHECK_WALKABLE;
        }
        else
        {
            s_cWalkHitInfo.m_nCheckType = CWalkHitInfo::CHECK_DRIVABLE;
        }

        for (CGameObject* pObject = g_pAppBase->GetCampaign()->GetActiveArea()->GetFirstObject(OBJECT_TYPE_PLACEABLE, nIterator);
             pObject && !bFound;
             pObject = g_pAppBase->GetCampaign()->GetActiveArea()->GetNextObject(OBJECT_TYPE_PLACEABLE, nIterator))
        {
            CArtPlaceable* pPlaceable = pObject->AsCArtPlaceable();
            if (pPlaceable->IsActive() && pPlaceable->GetSurfaceMesh() &&
                pPlaceable->GetSurfaceMesh()->GetMeshBoundingBox(vMin, vMax))
            {
                vMax.m_fZ += 1.0f;
                vMin.m_fZ -= 1.0f;
                if (vPosition.m_fX >= vMin.m_fX && vPosition.m_fX <= vMax.m_fX &&
                    vPosition.m_fY >= vMin.m_fY && vPosition.m_fY <= vMax.m_fY &&
                    vPosition.m_fZ >= vMin.m_fZ && vPosition.m_fZ <= vMax.m_fZ)
                {
                    s_cWalkHitInfo.m_nFace = -1;
                    vMin = pPlaceable->m_pPlaceableMesh->GetActiveMesh()->WorldToLocal(vMin);
                    vMax = pPlaceable->m_pPlaceableMesh->GetActiveMesh()->WorldToLocal(vMax);
                    float fRadius = 0.5f;
                    pPlaceable->GetSurfaceMesh()->NoNonWalkPolys(vTop, vBottom, vMin, vMax, fRadius, &s_cWalkHitInfo);
                    if (s_cWalkHitInfo.m_nFace != -1)
                    {
                        if (nFace != -1)
                        {
                            if (s_cWalkHitInfo.m_vHitPosition.m_fZ > hitInfo.m_vHitPosition.m_fZ &&
                                pPlaceable->m_pPlaceableMesh->GetActiveMesh()->TriangleIsWalkable(s_cWalkHitInfo.m_nFace))
                            {
                                *ppMesh = pPlaceable->GetSurfaceMesh()->GetActiveMesh();
                                nFace = s_cWalkHitInfo.m_nFace;
                                bFound = true;
                            }
                        }
                        else
                        {
                            nFace = s_cWalkHitInfo.m_nFace;
                            *ppMesh = pPlaceable->GetSurfaceMesh()->GetActiveMesh();
                            bFound = true;
                        }
                    }
                }
            }
        }
    }

    return nFace;
}

void CRoomSurfaceMesh::GetTriangleVertices(int nLevel, int nTriangle, int* pnFirst, int* pnSecond, int* pnThird)
{
    if (nTriangle < GetNumTriangles())
    {
        CCollisionMesh::GetTriangleVertices(nTriangle, pnFirst, pnSecond, pnThird);
    }
}

void CRoomSurfaceMesh::GetTriangleAdjacency(int nLevel, int nTriangle, int* pnFirst, int* pnSecond, int* pnThird)
{
}

// PC 0x00469690
int CRoomSurfaceMesh::GetSurfaceMaterial(Vector vPosition)
{
    Vector vLocal = WorldToLocal(vPosition);
    CRoomSurfaceMeshHitInfo hitInfo(0xFFFFFFFF, REQUIREMENT_LIST_ALL);
    Vector vStart(vLocal.m_fX, vLocal.m_fY, 1000.0f);
    Vector vEnd(vLocal.m_fX, vLocal.m_fY, -1000.0f);

    CheckAABBAll(vStart, vEnd, hitInfo);
    if (hitInfo.m_nHitFace == -1)
    {
        return 0;
    }

    return (unsigned int)GetTriangleMaterial(hitInfo.m_nHitFace) >> 4;
}

int CRoomSurfaceMesh::IsPointInPolygon(const Vector& vStart, const Vector& vEnd, int& nFace)
{
    return 0;
}

void CRoomSurfaceMesh::AddCrossing(const Vector& vStart, const Vector& vDirection, const Vector& vCrossing, int& nCrossings, int nFace)
{
}

// PC 0x004693A0
void CRoomSurfaceMesh::TransformToWorld(const Vector& vPosition)
{
    if (!m_bBinary)
    {
        CCollisionMesh::TransformToWorld(vPosition);
    }
}

void CRoomSurfaceMesh::TransformAABBToWorld(int nNode, const Vector& vOffset)
{
}

BOOL CRoomSurfaceMesh::GetEdgeVertex(int nEdge, Vector& vVertex)
{
    return FALSE;
}

BOOL CRoomSurfaceMesh::SetEdgeVertex(int nEdge, Vector& vVertex)
{
    return FALSE;
}

BOOL CRoomSurfaceMesh::GetEdgeVertices(int nEdge, Vector& vFirst, Vector& vSecond)
{
    return FALSE;
}

int CRoomSurfaceMesh::WeldEdgeVertices(CRoomSurfaceMesh* pOther, float fTolerance, const Vector& vPosition, const Vector& vOtherPosition)
{
    return 0;
}

int CRoomSurfaceMesh::SetRoomAdjacency(CRoomSurfaceMesh* pOther, int nRoom, int nOtherRoom, const Vector& vPosition, const Vector& vOtherPosition)
{
    return 0;
}

int CRoomSurfaceMesh::GetAdjacentRoom(int nEdge)
{
    return 0;
}

int CRoomSurfaceMesh::GetAdjacentEdge(int nEdge)
{
    return 0;
}

// PC 0x00469D00
float CRoomSurfaceMesh::ComputeHeight(Vector vPosition, BOOL bWalkable, BOOL bDrivable)
{
    int nSecond;
    CCollisionMesh* pMesh = NULL;
    int nFace = FindTriangle(vPosition, bWalkable, bDrivable, Vector(1.0f, 1.0f, 0.0f), &pMesh, REQUIREMENT_LIST_ANY);

    if (nFace == -1)
    {
        return -9.0f;
    }

    Vector vVertex(0.0f, 0.0f, 0.0f);
    if (pMesh)
    {
        Vector vNormal = pMesh->NormalLocalToWorld(pMesh->GetTriangleNormal(nFace));
        int nFirst;

        int nThird;
        pMesh->GetTriangleVertices(nFace, &nFirst, &nSecond, &nThird);
        pMesh->GetVertex(nFirst, &vVertex);
        return PlaneHeightAtPoint(vNormal, vVertex, vPosition);
    }
    else
    {
        Vector vPoint(vPosition.m_fX, vPosition.m_fY, -9.0f);
        return PlaneHeightAtPoint(GetTriangleNormal(nFace), GetTriangleDistance(nFace), vPoint);
    }
}

float CRoomSurfaceMesh::ComputeHeight(int nFace, Vector vPosition)
{
    Vector vPoint(vPosition.m_fX, vPosition.m_fY, -9.0f);
    return PlaneHeightAtPoint(GetTriangleNormal(nFace), GetTriangleDistance(nFace), vPoint);
}

#pragma optimize("s", on)

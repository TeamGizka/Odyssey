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

// PC 0x004691F0
void CRoomSurfaceMeshHitInfo::ClearAll(unsigned int nMask, RequirementListCombinationType nCombination)
{
    m_nHitFace = -1;
    m_nMaterialMask = nMask & 0xF;
    m_nCombination = nCombination;
    m_nTraversalMask = 0;
    m_bHit = 0;
    m_nHitMaterialMask = 0;
    m_vHitPosition = Vector(0.0f, 0.0f, 0.0f);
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

// PC 0x00469290
Vector CRoomSurfaceMesh::GetBoundBoxMin()
{
    PartAABB* pWalkMesh = GetWalkMesh();
    Vector vResult = pWalkMesh ? LocalToWorld(pWalkMesh->m_vMinimum) : Vector(0.0f, 0.0f, 0.0f);
    return vResult;
}

// PC 0x004692F0
Vector CRoomSurfaceMesh::GetBoundBoxMax()
{
    PartAABB* pWalkMesh = GetWalkMesh();
    Vector vResult = pWalkMesh ? LocalToWorld(pWalkMesh->m_vMaximum) : Vector(0.0f, 0.0f, 0.0f);
    return vResult;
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
int CRoomSurfaceMesh::LoadMeshText(unsigned char* pData, unsigned int nDataSize)
{
    return 1;
}

// PC 0x004693A0
void CRoomSurfaceMesh::TransformToWorld(const Vector& vPosition)
{
    if (!m_bBinary)
    {
        CCollisionMesh::TransformToWorld(vPosition);
    }
}

// PC 0x004693B0
CRoomSurfaceMeshHitInfo::CRoomSurfaceMeshHitInfo(unsigned int nMask, RequirementListCombinationType nCombination)
{
    ClearAll(nMask, nCombination);
}

// PC 0x00469400
int CRoomSurfaceMesh::CheckAABBAll(Vector vStart, Vector vEnd, CRoomSurfaceMeshHitInfo& hitInfo)
{
    CHitInfo cHitInfo(0, 0);
    cHitInfo.m_bIgnoreCutSceneObjects = 1;
    cHitInfo.m_bIgnoreCharacters = 1;
    cHitInfo.m_nType = CHitInfo::HIT_STATIC;

    if (GetWalkableMaterialMask() & hitInfo.m_nMaterialMask)
    {
        cHitInfo.SetMaterialRequirement(AURORA_FACE_MATERIAL_HITCHECK, true);
    }
    if (GetDrivableMaterialMask() & hitInfo.m_nMaterialMask)
    {
        cHitInfo.SetMaterialRequirement(AURORA_FACE_MATERIAL_WALKABLE, true);
    }
    if (GetLOSMaterialMask() & hitInfo.m_nMaterialMask)
    {
        cHitInfo.SetMaterialRequirement(AURORA_FACE_MATERIAL_FOOTSTEPS, true);
    }

    if (m_pAurRoom)
    {
        PartAABB* pWalkMesh = m_pAurRoom->m_pWalkMesh;
        if (pWalkMesh)
        {
            vStart = WorldToLocal(vStart);
            vEnd = WorldToLocal(vEnd);
            Vector vHit(0.0f, 0.0f, 0.0f);
            if (pWalkMesh->HitCheckGeom(vStart, vEnd, &vHit, &cHitInfo, 1.0f) > 0)
            {
                hitInfo.m_bHit = 1;
                hitInfo.m_vHitPosition = LocalToWorld(vHit);
                hitInfo.m_nHitFace = cHitInfo.m_nOutputType;
                hitInfo.m_nHitMaterialMask = cHitInfo.m_nOutputMaterial;
                return 1;
            }

            vStart = Vector(vStart.m_fX + 0.00070710678f, vStart.m_fY + 0.00070710678f, vStart.m_fZ);
            vEnd = Vector(vEnd.m_fX + 0.00070710678f, vEnd.m_fY + 0.00070710678f, vEnd.m_fZ);
            if (pWalkMesh->HitCheckGeom(vStart, vEnd, &vHit, &cHitInfo, 1.0f) > 0)
            {
                hitInfo.m_bHit = 1;
                hitInfo.m_vHitPosition = LocalToWorld(vHit);
                hitInfo.m_nHitFace = cHitInfo.m_nOutputType;
                hitInfo.m_nHitMaterialMask = cHitInfo.m_nOutputMaterial;
                return 1;
            }
        }
    }
    return 0;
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

// PC 0x00469780
int CRoomSurfaceMesh::CheckAABBWalkable(Vector vStart, Vector vEnd, CRoomSurfaceMeshHitInfo& hitInfo)
{
    return CheckAABBAll(vStart, vEnd, hitInfo);
}

// PC 0x004697C0
int CRoomSurfaceMesh::FindTriangle(const Vector& vPosition, int bWalkable, int bDrivable, Vector vDirection,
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
        CheckAABBAll(vTop, vBottom, hitInfo);
    }
    else
    {
        hitInfo.m_nMaterialMask = 0;
        CheckAABBAll(vTop, vBottom, hitInfo);
    }
    int nFace = hitInfo.m_nHitFace;
    if (nFace == -1)
    {
        Vector vOffset = normalize(vDirection);

        vOffset *= 0.001f;
        vTop += vOffset;
        vBottom += vOffset;
        if (bWalkable || bDrivable)
        {
            CheckAABBAll(vTop, vBottom, hitInfo);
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
            if (pPlaceable->IsActive() && pPlaceable->m_pPlaceableMesh &&
                pPlaceable->m_pPlaceableMesh->GetMeshBoundingBox(vMin, vMax))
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
                    pPlaceable->m_pPlaceableMesh->NoNonWalkPolys(vTop, vBottom, vMin, vMax, fRadius, &s_cWalkHitInfo);
                    if (s_cWalkHitInfo.m_nFace != -1)
                    {
                        if (nFace != -1)
                        {
                            if (s_cWalkHitInfo.m_vHitPosition.m_fZ > hitInfo.m_vHitPosition.m_fZ &&
                                pPlaceable->m_pPlaceableMesh->GetActiveMesh()->TriangleIsWalkable(s_cWalkHitInfo.m_nFace))
                            {
                                *ppMesh = pPlaceable->m_pPlaceableMesh->GetActiveMesh();
                                nFace = s_cWalkHitInfo.m_nFace;
                                bFound = true;
                            }
                        }
                        else
                        {
                            nFace = s_cWalkHitInfo.m_nFace;
                            *ppMesh = pPlaceable->m_pPlaceableMesh->GetActiveMesh();
                            bFound = true;
                        }
                    }
                }
            }
        }
    }

    return nFace;
}

// PC 0x00469D00
float CRoomSurfaceMesh::ComputeHeight(Vector vPosition, int bWalkable, int bDrivable)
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

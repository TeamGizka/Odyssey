///////////////////////////////////////////////////////////////////////////////
//  croom.cpp
//
//  A room of an area: spawning its Aurora room, its walk mesh and the render
//  settings the area applies when the player enters it.
///////////////////////////////////////////////////////////////////////////////

#include "croom.h"
#include "croomsurfacemesh.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "carea.h"
#include "crules.h"
#include "ampeffect.h"
#include "cameraparameters.h"
#include "fafinterp.h"
#include "cguidrawable.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/aurrenderdx.h"

// PC 0x004678D0
void CRoom::FakePreDestruct()
{
    m_pWalkMesh = NULL;
    m_pCameraParameters = NULL;
    m_cAmpFile = "";
    m_pEnvironmentModel = NULL;
}

// PC 0x00467910
CRoom** CRoom::GetListOfIntersectingRooms(Vector& vMin, Vector& vMax)
{
    static CRoom* pTempRoomList[MAX_INTERSECTING_ROOMS + 1];

    if (g_pAppBase->m_pCampaign == NULL || g_pAppBase->GetCampaign()->GetActiveArea() == NULL)
    {
        return NULL;
    }

    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    Vector vRoomMin;
    Vector vRoomMax;
    int nCount = 0;
    for (int nRoom = 0; nRoom < pArea->m_nRooms && nCount < MAX_INTERSECTING_ROOMS; nRoom++)
    {
        CRoom* pRoom = pArea->GetRoom(nRoom);
        if (pRoom != NULL)
        {
            CRoomSurfaceMesh* pMesh = pRoom->m_pWalkMesh;
            if (pMesh != NULL && pRoom->m_pWalkMeshRoom == pRoom->m_pAuroraRoom)
            {
                vRoomMax = pMesh->GetBoundBoxMax();
                vRoomMin = pRoom->m_pWalkMesh->GetBoundBoxMin();
                if (BoxIntersect(vMin, vMax, vRoomMin, vRoomMax))
                {
                    pTempRoomList[nCount++] = pRoom;
                }
            }
        }
    }
    pTempRoomList[nCount] = NULL;
    return pTempRoomList;
}

// PC 0x00467A80
int CRoom::IsBaseCamp(CExoString& sRoomName)
{
    if (g_pAppBase->m_pCampaign != NULL)
    {
        CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
        C2DA* pFollowerRooms = g_pRules->m_p2DArrays->Get2DA(TWODA_FOLLOWERROOMS);
        if (pFollowerRooms != NULL && pArea != NULL)
        {
            CExoString sArea;
            CExoString sRoom;
            int nRows = pFollowerRooms->GetNumRows();
            for (int nRow = 0; nRow < nRows; nRow++)
            {
                BOOL bArea = pFollowerRooms->GetCExoStringEntry(nRow, "Area", &sArea);
                if (bArea && sArea.CompareNoCase(pArea->m_sTag))
                {
                    BOOL bRoom = pFollowerRooms->GetCExoStringEntry(nRow, "Room", &sRoom);
                    if (bRoom && sRoom.CompareNoCase(sRoomName))
                    {
                        return nRow;
                    }
                }
            }
        }
    }
    return -1;
}

// PC 0x00467C30
void CRoom::PlayLoopingAnimations()
{
    if (m_pAuroraRoom != NULL && m_pAuroraRoom->m_nLoadState == CAurRoom::ROOM_LOADED)
    {
        m_pAuroraRoom->PlayAnimation("animloop1", 1.0f, 8, 0.0f, -1.0f);
        m_pAuroraRoom->PlayAnimation("animloop2", 1.0f, 8, 0.0f, -1.0f);
        m_pAuroraRoom->PlayAnimation("animloop3", 1.0f, 8, 0.0f, -1.0f);
    }
}

// PC 0x00467CA0
void CRoom::StopLoopingAnimations()
{
    if (m_pAuroraRoom != NULL)
    {
        m_pAuroraRoom->PlayAnimation("null", 1.0f, 0, 0.0f, -1.0f);
    }
}

// PC 0x00467CC0
int CRoom::LoadWalkMesh()
{
    m_pWalkMesh->m_cResRef = m_cResRef;
    return m_pWalkMesh->LoadMesh(0);
}

// PC 0x00467CF0
int CRoom::CheckAABBAll(Vector vStart, Vector vEnd, CRoomSurfaceMeshHitInfo& hitInfo)
{
    int bResult = 0;
    if (m_pWalkMeshRoom != m_pAuroraRoom && m_pWalkMesh->CheckAABBAll(vStart, vEnd, hitInfo))
    {
        bResult = 1;
    }
    return bResult;
}

// PC 0x00467D50
int CRoom::CheckAABBWalkable(Vector vStart, Vector vEnd, CRoomSurfaceMeshHitInfo& hitInfo,
                             int bWalkable, int bDrivable)
{
    int bResult = 0;
    if (m_pWalkMeshRoom != m_pAuroraRoom)
    {
        CRoomSurfaceMesh* pMesh = m_pWalkMesh;
        int nMask = 0;
        if (bWalkable)
        {
            nMask = pMesh->GetWalkableMaterialMask();
        }
        if (bDrivable)
        {
            nMask |= pMesh->GetDrivableMaterialMask();
        }
        hitInfo.m_nMaterialMask = nMask;
        hitInfo.m_nCombination = REQUIREMENT_LIST_ALL;
        if (pMesh->CheckAABBWalkable(vStart, vEnd, hitInfo))
        {
            bResult = 1;
        }
    }
    return bResult;
}

// PC 0x00467DE0
int CRoom::NoNonWalkPolysOnRoom(const Vector& vStart, const Vector& vEnd,
                                const float& fMinHeight, const float& fMaxHeight,
                                const float& fRadius, CWalkHitInfo* pHitInfo)
{
    return m_pWalkMesh->NoNonWalkPolysAABB(vStart, vEnd, fRadius, pHitInfo);
}

// PC 0x00467E10
void CRoom::TransformToWorld()
{
    m_pWalkMesh->TransformToWorld(m_vPosition);
}

// PC 0x00467E20
BOOL CRoom::IsLoaded()
{
    if (m_pAuroraRoom != NULL)
    {
        return m_pAuroraRoom->m_nLoadState == CAurRoom::ROOM_LOADED;
    }
    return FALSE;
}

// PC 0x00467E40
BOOL CRoom::IsLoading()
{
    if (m_pAuroraRoom != NULL)
    {
        return m_pAuroraRoom->m_nLoadState == CAurRoom::ROOM_LOADING;
    }
    return FALSE;
}

// PC 0x00467E60
BOOL CRoom::ClearLineOfSight(Vector vStart, Vector vEnd, Vector* pvHit)
{
    if (!IsLoaded())
    {
        return TRUE;
    }

    CRoomSurfaceMeshHitInfo hitInfo(0xFFFFFFFF, REQUIREMENT_LIST_ALL);
    hitInfo.ClearAll(0xFFFFFFFF, REQUIREMENT_LIST_ALL);
    hitInfo.m_nMaterialMask = m_pWalkMesh->GetLOSMaterialMask();
    int bHit = m_pWalkMesh->CheckAABBWalkable(vStart, vEnd, hitInfo);
    if (bHit && pvHit != NULL)
    {
        *pvHit = hitInfo.m_vHitPosition;
    }
    return bHit == 0;
}

// PC 0x00467F20
float CRoom::ComputeHeight(Vector vPosition, int bWalkable, int bDrivable)
{
    float fHeight = -9.0f;
    if (m_pWalkMesh != NULL)
    {
        fHeight = m_pWalkMesh->ComputeHeight(vPosition, bWalkable, bDrivable);
    }
    return fHeight;
}

// PC 0x00467F60
void CRoom::CalculateBoundingBox()
{
    if (m_pWalkMeshRoom != NULL && m_pWalkMeshRoom != m_pAuroraRoom)
    {
        CRoomSurfaceMesh* pMesh = m_pWalkMesh;
        int nVertices = pMesh->GetNumVertices();
        if (nVertices > 0)
        {
            Vector vVertex;
            Vector vMin;
            Vector vMax;
            pMesh->GetVertexLocal(0, &vMin);
            vMax = vMin;
            for (int nVertex = 1; nVertex < nVertices; nVertex++)
            {
                pMesh->GetVertexLocal(nVertex, &vVertex);
                vMin = VectorMin(vMin, vVertex);
                vMax = VectorMax(vMax, vVertex);
            }
            m_vBoundingBoxMin = pMesh->LocalToWorld(vMin);
            m_vBoundingBoxMax = pMesh->LocalToWorld(vMax);
        }
    }
}

// PC 0x00467800
void SetClearColor(float fRed, float fGreen, float fBlue, float fAlpha)
{
    D3DRender::cm_pfClearColor = D3DCOLOR_COLORVALUE(fRed, fGreen, fBlue, fAlpha);
}

// PC 0x00468250
CRoom::CRoom()
{
    m_pAuroraRoom = NULL;
    m_pCameraParameters = NULL;
    m_pWalkMesh = new CRoomSurfaceMesh;

    m_fFogNear = 100.0f;
    m_fFogFar = 500.0f;
    m_vFogColour.m_fX = 255.0f;
    m_vFogColour.m_fY = 255.0f;
    m_vFogColour.m_fZ = 255.0f;

    m_vWindDirection.m_fX = 1.0f;
    m_vWindDirection.m_fY = 0.0f;
    m_vWindDirection.m_fZ = 0.0f;

    m_bOcean = FALSE;
    m_fOceanTiling = 1.0f;
    m_fOceanHeight = 0.0f;
    m_fOceanClipFar = 0.0f;
    m_fOceanClipNear = 0.0f;
    m_fOceanFresnel = 0.0f;
    m_afOceanWaveDirX[0] = 0.0f;
    m_afOceanWaveDirX[1] = 0.0f;
    m_afOceanWaveDirX[2] = 0.0f;
    m_afOceanWaveDirX[3] = 0.0f;
    m_afOceanWaveDirY[0] = 0.0f;
    m_afOceanWaveDirY[1] = 0.0f;
    m_afOceanWaveDirY[2] = 0.0f;
    m_afOceanWaveDirY[3] = 0.0f;
    m_afOceanWaveFreq[0] = 0.0f;
    m_afOceanWaveFreq[1] = 0.0f;
    m_afOceanWaveFreq[2] = 0.0f;
    m_afOceanWaveFreq[3] = 0.0f;
    m_afOceanWaveHeight[0] = 0.0f;
    m_afOceanWaveHeight[1] = 0.0f;
    m_afOceanWaveHeight[2] = 0.0f;
    m_afOceanWaveHeight[3] = 0.0f;
    m_afOceanWaveOffset[0] = 0.0f;
    m_afOceanWaveOffset[1] = 0.0f;
    m_afOceanWaveOffset[2] = 0.0f;
    m_afOceanWaveOffset[3] = 0.0f;
    m_vOceanMinimum = Vector(-1000000.0f, -1000000.0f, -1000000.0f);
    m_vOceanMaximum = Vector(1000000.0f, 1000000.0f, 1000000.0f);

    delete m_pCameraParameters;
    m_pCameraParameters = NULL;

    m_fWindUpdate = 2.0f;
    m_fWindGustMax = 2.0f;
    m_fPixelFlareThresholdAlpha = 2.0f;
    m_vPixelFlareThreshold.m_fX = 0.92f;
    m_vPixelFlareThreshold.m_fZ = 0.85f;
    m_vPixelFlareThreshold.m_fY = 0.85f;
    m_fFadeTime = 0.0f;
    m_pEnvironmentModel = NULL;

    m_pWalkMeshRoom = NULL;
    m_vBoundingBoxMin.m_fX = 1000000.0f;
    m_vBoundingBoxMin.m_fY = 1000000.0f;
    m_vBoundingBoxMin.m_fZ = 1000000.0f;
    m_vBoundingBoxMax.m_fX = -1000000.0f;
    m_vBoundingBoxMax.m_fY = -1000000.0f;
    m_vBoundingBoxMax.m_fZ = -1000000.0f;
}

// PC 0x00468560
CRoom::~CRoom()
{
    delete m_pWalkMesh;
    delete m_pCameraParameters;
    CAmpEffect::Remove(m_cAmpFile);
    if (m_pEnvironmentModel != NULL)
    {
        delete m_pEnvironmentModel;
        m_pEnvironmentModel = NULL;
    }
}

// PC 0x004685D0
void CRoom::OnRoomLoadStateChange(CAurRoom* pAuroraRoom)
{
    if (pAuroraRoom != NULL)
    {
        if (pAuroraRoom->m_nLoadState == CAurRoom::ROOM_LOADED)
        {
            pAuroraRoom->PlayAnimation("animloop1", 1.0f, 8, 0.0f, -1.0f);
            pAuroraRoom->PlayAnimation("animloop2", 1.0f, 8, 0.0f, -1.0f);
            pAuroraRoom->PlayAnimation("animloop3", 1.0f, 8, 0.0f, -1.0f);
            CExoString sRoomName(pAuroraRoom->m_sName);
            int nBaseCamp = IsBaseCamp(sRoomName);
            if (nBaseCamp >= 0)
            {
                g_pAppBase->GetCampaign()->GetActiveArea()->HandleHenchmenRims(nBaseCamp, 2, pAuroraRoom);
            }
        }
        else if (pAuroraRoom->m_nLoadState == CAurRoom::ROOM_UNLOADED)
        {
            pAuroraRoom->PlayAnimation("null", 1.0f, 0, 0.0f, -1.0f);
        }
        else
        {
            CExoString sRoomName(pAuroraRoom->m_sName);
            int nBaseCamp = IsBaseCamp(sRoomName);
            if (nBaseCamp >= 0)
            {
                g_pAppBase->GetCampaign()->GetActiveArea()->HandleHenchmenRims(nBaseCamp, 2, pAuroraRoom);
            }
        }
    }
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
// PC 0x00468740
void CRoom::SpawnRoom(const CResRef& cResRef, const Vector& vPosition, CAurScene* pScene)
{
    char sRoomName[17];
    cResRef.CopyToString(sRoomName);
    m_pWalkMeshRoom = NULL;
    delete m_pCameraParameters;
    m_pCameraParameters = NULL;
    m_vPosition = vPosition;
    m_pAuroraRoom = pScene->SpawnRoom(sRoomName, vPosition, m_qOrientation);
    EXOASSERT(m_pAuroraRoom);
    m_pAuroraRoom->m_pLoadedCallback = (CAurRoom::LoadedCallback)&CRoom::OnRoomLoadStateChange;
}

// TODO 0x00468820 CRoom::SetRoomSettings

// PC 0x004691E0
void CRoom::CalculateBoundingData()
{
    CalculateBoundingBox();
}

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
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurbehavior.h"
#include "../Aurora/aurmodel.h"
#include "../Aurora/aurmaterial.h"
#include "../Aurora/aurwindmanager.h"
#include "cplayercreature.h"
#include "ccreatureappearance.h"
#include "cbehaviourcamera.h"


#define ATTACH_ENVIRONMENT_MODEL    3

CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);
bool AurSetGlobalWindGustMax(float fGustMax);

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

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
    SetFogColour(255.0f, 255.0f, 255.0f);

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

    SetCameraParameters(NULL);

    m_fWindUpdate = 2.0f;
    m_fWindGustMax = 2.0f;
    m_fFadeTime = 0.0f;
    m_pEnvironmentModel = NULL;
    m_pWalkMeshRoom = NULL;
    m_fPixelFlareThresholdAlpha = 2.0f;
    Vector& vPixelFlareThreshold = m_vPixelFlareThreshold;
    vPixelFlareThreshold.m_fX = 0.92f;
    vPixelFlareThreshold.m_fZ = 0.85f;
    vPixelFlareThreshold.m_fY = 0.85f;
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

// Dead code: not in the PC executable
void CRoom::ClearAmpSettings()
{
    CAmpEffect::Remove(m_cAmpFile);
}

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

    if (g_pAppBase->GetCampaign() == NULL || g_pAppBase->GetCampaign()->GetActiveArea() == NULL)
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
            CRoomSurfaceMesh* pMesh = pRoom->GetWalkMesh();
            if (pMesh != NULL && pRoom->m_pWalkMeshRoom == pRoom->GetAuroraRoom())
            {
                vRoomMax = pMesh->GetBoundBoxMax();
                vRoomMin = pRoom->GetWalkMesh()->GetBoundBoxMin();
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

// Dead code: not in the PC executable
void CRoom::LoadAmpFile(const CResRef& cResRef, int nSettings)
{
    CAmpEffect::Create(cResRef, 0.0f);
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

// PC 0x00467A80
int CRoom::IsBaseCamp(CExoString& sRoomName)
{
    if (g_pAppBase->GetCampaign() != NULL)
    {
        CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
        C2DA* pFollowerRooms = g_pRules->Get2DArrays()->Get2DA(TWODA_FOLLOWERROOMS);
        if (pFollowerRooms != NULL && pArea != NULL)
        {
            CExoString sArea;
            CExoString sRoom;
            int nRows = pFollowerRooms->GetNumRows();
            for (int nRow = 0; nRow < nRows; nRow++)
            {
                BOOL bArea = pFollowerRooms->GetCExoStringEntry(nRow, "Area", &sArea);
                if (bArea && sArea.CompareNoCase(pArea->GetTag()))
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

// PC 0x00468740
void CRoom::SpawnRoom(const CResRef& cResRef, const Vector& vPosition, CAurScene* pScene)
{
    char sRoomName[17];
    cResRef.CopyToString(sRoomName);
    m_pWalkMeshRoom = NULL;
    SetCameraParameters(NULL);

    m_vPosition = vPosition;
    m_pAuroraRoom = pScene->SpawnRoom(sRoomName, vPosition, m_qOrientation);
    EXOASSERT(m_pAuroraRoom);
    m_pAuroraRoom->m_pLoadedCallback = (CAurRoom::LoadedCallback)&CRoom::OnRoomLoadStateChange;
}

// PC 0x00467CC0
int CRoom::LoadWalkMesh()
{
    m_pWalkMesh->m_cModelName = m_cResRef;
    return m_pWalkMesh->LoadMesh(0);
}

// PC 0x00467CF0
BOOL CRoom::CheckAABBAll(Vector vStart, Vector vEnd, CRoomSurfaceMeshHitInfo& hitInfo)
{
    BOOL bResult = FALSE;
    if (m_pWalkMeshRoom != m_pAuroraRoom && m_pWalkMesh->CheckAABBAll(vStart, vEnd, hitInfo))
    {
        bResult = TRUE;
    }
    return bResult;
}

// PC 0x00467D50
BOOL CRoom::CheckAABBWalkable(Vector vStart, Vector vEnd, CRoomSurfaceMeshHitInfo& hitInfo,
                              BOOL bWalkable, BOOL bDrivable)
{
    BOOL bResult = FALSE;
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
            bResult = TRUE;
        }
    }
    return bResult;
}

BOOL CRoom::ClippedLineSegmentWalkable(const Vector& vStart, const Vector& vEnd, Vector& vClippedStart, Vector& vClippedEnd, float& fStartT, float& fEndT, int& nFace)
{
    return m_pWalkMesh->ClippedLineSegmentWalkable(vStart, vEnd, vClippedStart, vClippedEnd, fStartT, fEndT, nFace);
}

BOOL CRoom::ComputeClippedLineSegment(Vector vStart, Vector vEnd, Vector& vClippedStart, Vector& vClippedEnd, int& nFace)
{
    return m_pWalkMesh->ComputeClippedLineSegment(vStart, vEnd, vClippedStart, vClippedEnd, nFace);
}

// PC 0x00467DE0
BOOL CRoom::NoNonWalkPolysOnRoom(const Vector& vStart, const Vector& vEnd,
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

BOOL CRoom::IsUnloaded()
{
    if (m_pAuroraRoom != NULL)
    {
        return m_pAuroraRoom->m_nLoadState == CAurRoom::ROOM_UNLOADED;
    }
    return TRUE;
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

int CRoom::GetAdjacentRoom(int nEdge)
{
    return m_pWalkMesh->GetAdjacentRoom(nEdge);
}

int CRoom::WeldRoom(CRoom& other, float fTolerance)
{
    return m_pWalkMesh->WeldEdgeVertices(other.m_pWalkMesh, fTolerance, m_vPosition, other.m_vPosition);
}

void CRoom::ComputeMeshNormals()
{
    m_pWalkMesh->ComputeMeshNormals();
}

int CRoom::SetRoomAdjacency(CRoom& other, int nEdge, int nOtherEdge)
{
    return m_pWalkMesh->SetRoomAdjacency(other.m_pWalkMesh, nEdge, nOtherEdge, m_vPosition, other.m_vPosition);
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
    BOOL bHit = m_pWalkMesh->CheckAABBWalkable(vStart, vEnd, hitInfo);
    if (bHit && pvHit != NULL)
    {
        *pvHit = hitInfo.m_vHitPosition;
    }
    return !bHit;
}

// PC 0x00467F20
float CRoom::ComputeHeight(Vector vPosition, BOOL bWalkable, BOOL bDrivable)
{
    float fHeight = -9.0f;
    if (m_pWalkMesh != NULL)
    {
        fHeight = m_pWalkMesh->ComputeHeight(vPosition, bWalkable, bDrivable);
    }
    return fHeight;
}

void CRoom::PlayAnimation(unsigned short nAnimation)
{
    if (IsLoaded())
    {
        CExoString sAnimation;
        if (nAnimation < 10)
        {
            sAnimation.Format("scriptloop0%d", nAnimation);
        }
        else
        {
            sAnimation.Format("scriptloop%d", nAnimation);
        }
        m_pAuroraRoom->PlayAnimation(sAnimation.CStr(), 1.0f, 8, 0.0f, -1.0f);
    }
}

// PC 0x00468820
void CRoom::SetRoomSettings(IRoomSettingsReader* pReader, const CRoom* pPreviousRoom, BOOL bCamera, BOOL bFade) const
{
    Scene* pScene = (Scene*)pReader->RSRGetScene();
    BOOL bOceanOverride = FALSE;
    if (g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetActiveArea() && g_pAppBase->GetCampaign()->GetActiveArea()->m_bOceanOverride)
        bOceanOverride = TRUE;

    if (GetOcean())
    {
        if (!bOceanOverride)
        {
            char cTexture = 0;
            char cBumpMap = 0;
            char cEnvMap = 0;
            CBaseMaterial* pMaterial = new CBaseMaterial();
            pScene->m_bOceanEnabled = true;
            pScene->SetOceanFresnel(GetOceanFresnel());
            pScene->SetOceanPlaneHeight(GetOceanHeight());
            pScene->SetOceanClip(GetOceanClipNear(), GetOceanClipFar());
            pScene->SetOceanTiling(GetOceanTiling());
            pMaterial->SetTexture(0, &cTexture);
            char* sBumpMap = m_cOceanBumpMap.GetResRefStr();
            if (sBumpMap && !strstr(sBumpMap, "NULL"))
                pMaterial->SetBumpMap(sBumpMap);
            else
                pMaterial->SetBumpMap(&cBumpMap);
            char* sCubeMap = m_cOceanCubeMap.GetResRefStr();
            if (sCubeMap && !strstr(sCubeMap, "NULL"))
                pMaterial->SetEnvMap(sCubeMap);
            else
                pMaterial->SetEnvMap(&cEnvMap);
            pMaterial->m_vDecalMultiplier = m_vOceanDiffuse;
            pMaterial->m_vAmbient = m_vOceanAmbient;
            pScene->SetOceanWaveDirX(m_afOceanWaveDirX[0], m_afOceanWaveDirX[1], m_afOceanWaveDirX[2], m_afOceanWaveDirX[3]);
            pScene->SetOceanWaveDirY(m_afOceanWaveDirY[0], m_afOceanWaveDirY[1], m_afOceanWaveDirY[2], m_afOceanWaveDirY[3]);
            pScene->SetOceanWaveHeights(m_afOceanWaveHeight[0], m_afOceanWaveHeight[1], m_afOceanWaveHeight[2], m_afOceanWaveHeight[3]);
            pScene->SetOceanWaveFreqs(m_afOceanWaveFreq[0], m_afOceanWaveFreq[1], m_afOceanWaveFreq[2], m_afOceanWaveFreq[3]);
            pScene->SetOceanWaveOffsets(m_afOceanWaveOffset[0], m_afOceanWaveOffset[1], m_afOceanWaveOffset[2], m_afOceanWaveOffset[3]);
            pScene->SetOceanMaterial(pMaterial);
            pScene->SetOceanUVDir(m_fOceanUVDirY, m_fOceanUVDirX);
            pScene->m_fOceanUVSpeed = GetOceanUVSpeed();
            pScene->SetOceanBounds(m_vOceanMinimum, m_vOceanMaximum);
        }
    }
    else if (!bOceanOverride)
    {
        pScene->m_bOceanEnabled = false;
    }

    if (bCamera)
    {
        CCameraParameters* pParameters = m_pCameraParameters;
        CAurCamera* pCamera = pReader->RSRGetCamera();
        CPlayerCreature* pPlayer = pReader->RSRGetPlayerCreature();
        if (pParameters && pCamera && pPlayer && pPreviousRoom != this)
        {
            if (pParameters->m_pBezierTrack)
            {
                pPlayer->SetCameraBehavior(BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA, pParameters);
            }
            else if (pCamera->GetBehavior(-1) && pCamera->GetBehavior(-1)->GetType() != BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA
                     && pCamera->GetBehavior(-1)->GetType() != BEHAVIOUR_TYPE_ORBIT_CAMERA)
            {
                if (g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1)->GetType() != BEHAVIOUR_TYPE_CUTSCENE_CAMERA)
                {
                    CCameraKingdom* pExploreCamera = pPlayer->m_pCamTransitionManager->GetExploreCamera();
                    pExploreCamera->Activate(pParameters, pCamera->AsCAurObject(), pPlayer->GetAppearance()->GetCameraFollowPart(), FALSE);
                    if (pParameters->m_fViewAngle > 0.0f)
                    {
                        float fCurrentAngle = pCamera->GetViewAngle();
                        float fViewAngle = pParameters->m_fViewAngle;
                        g_pAppBase->m_cInterpManager.AddOrReplace(new CInterpNode<float, CAurCamera>(fCurrentAngle, fViewAngle, 1.0f, SetCAurCameraViewAngle, pCamera, NULL));
                    }
                }
            }
            else
            {
                pPlayer->SetCameraBehavior(BEHAVIOUR_TYPE_EXPLORE_CAMERA, pParameters);
            }
        }
    }

    Vector vPixelFlareThreshold = m_vPixelFlareThreshold;
    float fPixelFlareCutoff = m_fPixelFlareThresholdAlpha;
    if (pReader->RSRAllowFadingSettings() && GetFadeTime() > 0.0f && pPreviousRoom)
    {
        Vector vCurrentThreshold(0.0f, 0.0f, 0.0f);
        float fCurrentCutoff;
        D3DRender::GetPixelFlareThreshhold(&vCurrentThreshold.m_fX, &vCurrentThreshold.m_fY, &vCurrentThreshold.m_fZ, &fCurrentCutoff);
        CInterpNodeBase* pColorNode = new CInterpNode<Vector, CAurScene>(vCurrentThreshold, vPixelFlareThreshold, GetFadeTime(), FadePixelFlareColor, pScene, NULL);
        CInterpNodeBase* pCutoffNode = new CInterpNode<float, CAurScene>(fCurrentCutoff, fPixelFlareCutoff, GetFadeTime(), FadePixelFlareCutoff, pScene, NULL);
        g_pAppBase->m_cInterpManager.AddOrReplace(pColorNode);
        g_pAppBase->m_cInterpManager.AddOrReplace(pCutoffNode);
    }
    else
    {
        D3DRender::SetPixelFlareThreshhold(vPixelFlareThreshold.m_fX, vPixelFlareThreshold.m_fY, vPixelFlareThreshold.m_fZ, fPixelFlareCutoff);
    }

    if (m_bFog == TRUE)
    {
        Vector vFogColour = m_vFogColour;
        pScene->SetFog(TRUE);
        if (pReader->RSRAllowFadingSettings() && GetFadeTime() > 0.0f && pPreviousRoom)
        {
            float fCurrentNear;
            float fCurrentFar;
            pScene->GetFogRange(fCurrentNear, fCurrentFar);
            Vector vCurrentColour = pScene->GetFogColor();
            g_pAppBase->m_cInterpManager.AddOrReplace(new CInterpNode<float, CAurScene>(fCurrentNear, GetFogNear(), GetFadeTime(), FadeFogNear, pScene, NULL));
            g_pAppBase->m_cInterpManager.AddOrReplace(new CInterpNode<float, CAurScene>(fCurrentFar, GetFogFar(), GetFadeTime(), FadeFogFar, pScene, NULL));
            g_pAppBase->m_cInterpManager.AddOrReplace(new CInterpNode<Vector, CAurScene>(vCurrentColour, vFogColour, GetFadeTime(), FadeFogColor, pScene, NULL));
        }
        else
        {
            pScene->SetFogColor(vFogColour);
            pScene->SetFogRange(GetFogNear(), GetFogFar());
            SetClearColor(vFogColour.m_fX, vFogColour.m_fY, vFogColour.m_fZ, 1.0f);
        }
    }
    else
    {
        pScene->SetFog(FALSE);
    }

    if (m_cAmpFile.IsValid())
        CAmpEffect::Create(m_cAmpFile, 0.0f);
    if (pPreviousRoom)
        CAmpEffect::Remove((CResRef&)pPreviousRoom->m_cAmpFile);

    pScene->m_pWindManager->SetGlobalWind(m_vWindDirection);
    AurSetGlobalWindVariation(GetWindMaximumDeviation(), GetWindVariation());
    AurSetGlobalWindGustMax(m_fWindGustMax);
    AurSetGlobalWindUpdate(GetWindUpdate());

    // The environment model goes with the player from room to room
    if (m_cEnvironmentModel.IsValid() && !bFade)
    {
        if (pPreviousRoom && m_cEnvironmentModel == CResRef(pPreviousRoom->m_cEnvironmentModel))
        {
            CAurObject* pModel = pPreviousRoom->m_pEnvironmentModel;
            delete m_pEnvironmentModel;
            m_pEnvironmentModel = pModel;
            pPreviousRoom->m_pEnvironmentModel = NULL;
        }
        else
        {
            CExoString sModel;
            m_cEnvironmentModel.CopyToString(sModel);
            if (GetEnvironmentModel())
            {
                if (stricmp(((Gob*)GetEnvironmentModel())->m_pModel->m_sName, sModel.CStr()) != 0)
                {
                    CAurObject* pModel = NewCAurObject(sModel.CStr(), "", NULL, NULL, NULL);
                    delete m_pEnvironmentModel;
                    m_pEnvironmentModel = pModel;
                }
            }
            else
            {
                m_pEnvironmentModel = NewCAurObject(sModel.CStr(), "", NULL, NULL, NULL);
            }
            m_pEnvironmentModel->AttachToScene(pScene, ATTACH_ENVIRONMENT_MODEL);
            if (pPreviousRoom)
            {
                delete pPreviousRoom->m_pEnvironmentModel;
                pPreviousRoom->m_pEnvironmentModel = NULL;
            }
        }
    }
    else if (pPreviousRoom)
    {
        delete pPreviousRoom->m_pEnvironmentModel;
        pPreviousRoom->m_pEnvironmentModel = NULL;
    }
}

// PC 0x004691E0
void CRoom::CalculateBoundingData()
{
    CalculateBoundingBox();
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

void CRoom::CalculateRoomBorder()
{
}

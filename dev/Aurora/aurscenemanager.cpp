#include <stdio.h>
#include <string.h>
#include "aurscenemanager.h"
#include "aurmodel.h"
#include "auremitter.h"
#include "aurtrigger.h"
#include "aurgrass.h"
#include "aurcamera.h"
#include "aurlightmanager.h"
#include "aurmaterial.h"
#include "aurtexman.h"
#include "aurrenderdx.h"
#include "aurconsole.h"
#pragma inline_recursion(on)
#pragma inline_depth(10)

// Set when the loaded rooms must be worked out again on the next frame.
int nForceVGUpdate = 0;
CHitInfo* CurrentHitInfo = NULL;
extern const int enableselectors;
int hit_ground_zero = 0;
List<PartTriMesh*> g_backgroundbucket;
List<PartTriMesh*> g_meshbuckets[AUR_MAX_MESH_BUCKETS];
List<CAurTriangleBin*> g_binbucket;
List<PartEmitter*> g_emitterbucket;
List<PartLight*> g_lightbucket;
List<PartCloth*> g_clothbucket;
List<PartTrigger*> g_triggerbucket;
List<ISortedRenderable*> g_sortedrenderbuckets[AUR_NUM_SORTED_RENDER_BUCKETS];
List<Gob*> g_blurbucket;
List<CAurRoom*> RoomSceneManager::cm_lstRoomsEmpty;
int PartOutside(PartEmitter* pEmitter, List<Plane>& lstPlanes);
int PartOutside(PartCloth* pCloth, List<Plane>& lstPlanes);
int PartOutside(PartTrigger* pTrigger, List<Plane>& lstPlanes);
int PartOutside(PartTriMesh* pTriMesh, List<Plane>& lstPlanes);

#define LIGHT_PLANE_DISTANCE_MINIMUM -10000.0f
int BinOutside(CAurTriangleBin* pBin, List<Plane>& lstPlanes);
// The render bucket of the particles and emitters sorted with the other renderables.
#define AUR_SORTED_BUCKET_PARTICLES 3
extern const int renderaabb = 0;
// The grass of a triangle bin is given up past this part of the squared range.
const float GRASS_DESTROY_RANGE_SQUARED = 2.25f;
extern const float g_fTransparentLastMax = 0.7f;

// PC 0x00614A40
RoomSceneManager::RoomSceneManager()
{
    m_pScene = NULL;
    m_pLocalNode = NULL;
    m_nLocalNodeFrames = -1;
    m_plstRooms = &cm_lstRoomsEmpty;
    m_bNodeCullingEnabled = true;
}

// PC 0x00616650
RoomSceneManager::~RoomSceneManager()
{
    ClearAll();
    m_lstDynamicLights.SetSize(0);
    m_lstDynamicEmitters.SetSize(0);
    m_lstDynamicCloths.SetSize(0);
    m_lstLocalRooms.SetSize(0);
    m_lstVisibleRooms.SetSize(0);
    g_backgroundbucket.SetSize(0);
    for (int i = 0; i < AUR_MAX_MESH_BUCKETS; i++)
    {
        g_meshbuckets[i].SetSize(0);
    }
    g_binbucket.SetSize(0);
    g_emitterbucket.SetSize(0);
    g_lightbucket.SetSize(0);
    g_clothbucket.SetSize(0);
    for (int nBucket = 0; nBucket < AUR_NUM_SORTED_RENDER_BUCKETS; nBucket++)
    {
        g_sortedrenderbuckets[nBucket].SetSize(0);
    }
    g_blurbucket.SetSize(0);
}

// PC 0x00614B50
void RoomSceneManager::ClearAll()
{
    ClearBuckets(m_pScene);
    g_backgroundbucket.SetSize(0);
    g_binbucket.SetSize(0);
    g_emitterbucket.SetSize(0);
    g_lightbucket.SetSize(0);
    g_clothbucket.SetSize(0);
    g_triggerbucket.SetSize(0);
    g_blurbucket.SetSize(0);
    for (int i = 0; i < AUR_MAX_MESH_BUCKETS; i++)
    {
        g_meshbuckets[i].SetSize(0);
    }
    for (int nBucket = 0; nBucket < AUR_NUM_SORTED_RENDER_BUCKETS; nBucket++)
    {
        g_sortedrenderbuckets[nBucket].SetSize(0);
    }
    m_lstDynamicLights.SetSize(0);
    m_lstDynamicEmitters.SetSize(0);
    m_lstDynamicCloths.SetSize(0);
    m_lstLocalRooms.SetSize(0);
    m_lstVisibleRooms.SetSize(0);
    m_pLocalNode = NULL;
    if (m_pScene != NULL)
    {
        for (int i = 0; i < m_plstRooms->GetSize(); i++)
        {
            m_pScene->UnloadRoom((*m_plstRooms)[i]);
        }
    }
    m_plstRooms = &cm_lstRoomsEmpty;
    m_pScene = NULL;
    g_qbones.SetSize(0);
    g_tbones.SetSize(0);
}

// PC 0x00614140
void RoomSceneManager::SetScene(Scene* pScene)
{
    ClearAll();
    m_plstRooms = &pScene->m_lstRooms;
    m_pScene = pScene;
    m_lstLocalRooms.m_nCount = 0;
    m_lstVisibleRooms.m_nCount = 0;
    m_pLocalNode = NULL;
    for (int nList = 0; nList < Scene::NUM_OBJECT_LISTS; nList++)
    {
        for (int i = 0; i < pScene->m_alstObjects[nList].GetSize(); i++)
        {
            AddGob(pScene->m_alstObjects[nList][i]);
        }
    }
}

void RoomSceneManager::SetRooms(List<CAurRoom*>& lstRooms)
{
    m_plstRooms = &lstRooms;
    m_lstLocalRooms.m_nCount = 0;
    m_lstVisibleRooms.m_nCount = 0;
    m_pLocalNode = NULL;
}

// PC 0x00616AF0
void RoomSceneManager::AddGob(Gob* pGob)
{
    if (pGob->m_pRootPart != NULL)
    {
        AddSpecialDynamicPart(pGob->m_pRootPart);
    }
}

// PC 0x00616B10
void RoomSceneManager::RemoveGob(Gob* pGob)
{
    if (pGob->m_pRootPart != NULL)
    {
        RemoveSpecialDynamicPart(pGob->m_pRootPart);
    }
}

// PC 0x00614FE0
void RoomSceneManager::AddStaticPart(Part* pPart)
{
    PartTrigger* pTrigger = pPart->AsPartTrigger();
    for (int i = 0; i < m_plstRooms->m_nCount; i++)
    {
        CAurRoom* pRoom = (*m_plstRooms)[i];
        if (pTrigger != NULL)
        {
            const Vector& vMaximum = pTrigger->m_vMaximum;
            Vector vCenter;
            vCenter = (vMaximum + pTrigger->m_vMinimum) * 0.5f;
            if (vCenter.m_fX >= pRoom->m_vMinimum.m_fX && vCenter.m_fY >= pRoom->m_vMinimum.m_fY &&
                vCenter.m_fX <= pRoom->m_vMaximum.m_fX && vCenter.m_fY <= pRoom->m_vMaximum.m_fY)
            {
                pRoom->m_lstTriggers.Add(pTrigger);
            }
        }
    }
}

// PC 0x006150D0
void RoomSceneManager::RemoveStaticPart(Part* pPart)
{
    PartTrigger* pTrigger = pPart->AsPartTrigger();
    for (int i = 0; i < m_plstRooms->GetSize(); i++)
    {
        CAurRoom* pRoom = (*m_plstRooms)[i];
        if (pTrigger != NULL && pRoom->m_lstTriggers.Contains(pTrigger))
        {
            pRoom->m_lstTriggers.Remove(pTrigger);
        }
    }
}

// PC 0x00615170
void RoomSceneManager::AddSpecialDynamicPart(Part* pPart)
{
    PartEmitter* pEmitter = pPart->AsPartEmitter();
    PartLight* pLight = pPart->AsPartLight();
    PartCloth* pCloth = pPart->AsPartCloth();

    if (pEmitter != NULL)
    {
        m_lstDynamicEmitters.Add(pEmitter);
    }
    else if (pLight != NULL)
    {
        m_lstDynamicLights.Add(pLight);
    }
    else if (pCloth != NULL)
    {
        m_lstDynamicCloths.Add(pCloth);
    }
    for (int i = 0; i < pPart->m_lstChildren.GetSize(); i++)
    {
        AddSpecialDynamicPart(pPart->m_lstChildren[i]);
    }
}

// PC 0x00615550
void RoomSceneManager::RemoveSpecialDynamicPart(Part* pPart)
{
    PartEmitter* pEmitter = pPart->AsPartEmitter();
    PartLight* pLight = pPart->AsPartLight();
    PartCloth* pCloth = pPart->AsPartCloth();

    if (pEmitter != NULL)
    {
        m_lstDynamicEmitters.RemoveAny(pEmitter);
    }
    else if (pLight != NULL)
    {
        if (m_pScene != NULL)
        {
            m_pScene->m_pLightManager->RemoveLight(pLight, NULL);
        }
        m_lstDynamicLights.RemoveAny(pLight);
    }
    else if (pCloth != NULL)
    {
        m_lstDynamicCloths.RemoveAny(pCloth);
    }
    for (int i = 0; i < pPart->m_lstChildren.GetSize(); i++)
    {
        RemoveSpecialDynamicPart(pPart->m_lstChildren[i]);
    }
}

// Frames between two checks of the visible rooms still to load.
#define AUR_LOCAL_NODE_FRAMES 10
#define AUR_VISIBLE_ROOM_LOAD_FRAMES 5
// The state AurResourceImageFileState gives for an image file that is ready to read.
#define AUR_RESOURCE_IMAGE_FILE_READY 2

// PC 0x00613EF0
void AurForceLoadedRoomsUpdate()
{
    nForceVGUpdate = 1;
}

// PC 0x00616B30
void RoomSceneManager::SetupLocalNodes(SceneNode* pNode)
{
    CAurRoom* pRoom = (CAurRoom*)pNode;
    if (pRoom == NULL || m_pLocalNode == NULL || pRoom != m_pLocalNode || !m_bNodeCullingEnabled || nForceVGUpdate != 0)
    {
        int i;
        int j;
        CAurRoom* pAdjacentRoom;
        for (i = 0; i < m_plstRooms->GetSize(); i++)
        {
            (*m_plstRooms)[i]->m_bLocal = 0;
        }
        List<CAurRoom*> lstVisibleRooms;
        List<CAurRoom*> lstLocalRooms;
        nForceVGUpdate = 0;
        if (pRoom != NULL &&
            (pRoom->m_vMinimum.m_fX >= pRoom->m_vMaximum.m_fX || pRoom->m_vMinimum.m_fY >= pRoom->m_vMaximum.m_fY) &&
            (stricmp(pRoom->m_sName, "a300_08") == 0 || stricmp(pRoom->m_sName, "a412_27") == 0))
        {
            lstLocalRooms = *m_plstRooms;
        }
        else if (pRoom == NULL || !m_bNodeCullingEnabled)
        {
            lstLocalRooms = *m_plstRooms;
        }
        else
        {
            m_nLocalNodeFrames = AUR_LOCAL_NODE_FRAMES;
            for (i = 0; i < pRoom->m_lstVisibleRooms.GetSize(); i++)
            {
                lstLocalRooms.AddUnique(pRoom->m_lstVisibleRooms[i]);
            }
            lstLocalRooms.AddUnique(pRoom);
            for (i = 0; i < pRoom->m_lstWalkableRooms.GetSize(); i++)
            {
                pAdjacentRoom = pRoom->m_lstWalkableRooms[i];
                m_pScene->LoadRoom(pAdjacentRoom);
            }
            if (m_pScene->GetNeedRoomType(ROOM_ADJACENCY_WALKABLE_VISIBLE))
            {
                for (i = 0; i < pRoom->m_lstWalkableRooms.GetSize(); i++)
                {
                    CAurRoom* pWalkableRoom = pRoom->m_lstWalkableRooms[i];
                    for (j = 0; j < pWalkableRoom->m_lstVisibleRooms.GetSize(); j++)
                    {
                        pAdjacentRoom = pWalkableRoom->m_lstVisibleRooms[j];
                        if (!lstLocalRooms.Contains(pAdjacentRoom))
                        {
                            lstVisibleRooms.AddUnique(pAdjacentRoom);
                        }
                    }
                }
            }
        }
        if (m_pScene->m_bAllowRoomLoading)
        {
            for (i = 0; i < m_lstLocalRooms.GetSize(); i++)
            {
                CAurRoom* pOldRoom = m_lstLocalRooms[i];
                if (!lstLocalRooms.Contains(pOldRoom) && !lstVisibleRooms.Contains(pOldRoom) &&
                    pOldRoom->m_nLoadState != CAurRoom::ROOM_UNLOADED)
                {
                    m_pScene->UnloadRoom(m_lstLocalRooms[i]);
                }
            }
        }
        for (i = 0; i < m_lstVisibleRooms.GetSize(); i++)
        {
            CAurRoom* pOldRoom = m_lstVisibleRooms[i];
            if (!lstLocalRooms.Contains(pOldRoom) && !lstVisibleRooms.Contains(pOldRoom) &&
                pOldRoom->m_nLoadState != CAurRoom::ROOM_UNLOADED)
            {
                m_pScene->UnloadRoom(m_lstVisibleRooms[i]);
            }
        }
        for (i = 0; i < lstLocalRooms.GetSize(); i++)
        {
            CAurRoom* pLocalRoom = lstLocalRooms[i];
            if (pLocalRoom->m_nLoadState != CAurRoom::ROOM_LOADED)
            {
                m_pScene->LoadRoom(lstLocalRooms[i]);
            }
            pLocalRoom->m_bLocal = 1;
        }
        if (lstVisibleRooms.GetSize() > 0)
        {
            m_nLocalNodeFrames = 1;
        }
        m_lstLocalRooms = lstLocalRooms;
        m_lstVisibleRooms = lstVisibleRooms;
        m_pLocalNode = pNode;
        for (i = 0; i < m_plstRooms->GetSize(); i++)
        {
            CAurRoom* pOtherRoom = (*m_plstRooms)[i];
            if (!pOtherRoom->m_bLocal)
            {
                ProcessNonLocalBin(pOtherRoom->m_lstBins);
            }
        }
    }
    if (--m_nLocalNodeFrames == 0)
    {
        m_nLocalNodeFrames = AUR_VISIBLE_ROOM_LOAD_FRAMES;
        for (int i = 0; i < m_lstVisibleRooms.GetSize(); i++)
        {
            CAurRoom* pVisibleRoom = m_lstVisibleRooms[i];
            if (pVisibleRoom->m_nLoadState == CAurRoom::ROOM_LOADING)
            {
                char sFileName[64];
                sprintf(sFileName, "%s-a", pVisibleRoom->m_sName);
                if (AurResourceImageFileState(sFileName) != AUR_RESOURCE_IMAGE_FILE_READY)
                {
                    return;
                }
                m_pScene->LoadRoom(pVisibleRoom);
            }
            if (pVisibleRoom->m_nLoadState == CAurRoom::ROOM_UNLOADED)
            {
                m_pScene->LoadRoomAsynch(pVisibleRoom);
                return;
            }
        }
        m_nLocalNodeFrames = AUR_LOCAL_NODE_FRAMES;
    }
}

// PC 0x00613F00
void RoomSceneManager::SetupLocalParts(List<Plane>& lstPlanes)
{
    SetupLocalStaticParts(lstPlanes);
    SetupLocalDynamicParts(lstPlanes);
}

static void AurProcessActiveBins()
{
    for (int i = 0; i < g_binbucket.GetSize(); i++)
    {
        g_binbucket[i]->BuildGrassPolys();
    }
}

// PC 0x00617070
void RoomSceneManager::SetupLocalStaticParts(List<Plane>& lstPlanes)
{
    ClearBuckets(m_pScene);
    float fFarRadius = (float)fastsqrt(CAurTriangleBin::m_fFarRadiusSquared);
    for (int i = 0; i < m_lstLocalRooms.GetSize(); i++)
    {
        CAurRoom* pRoom = m_lstLocalRooms[i];
        int j;
        for (j = 0; j < pRoom->m_lstTriMeshes.GetSize(); j++)
        {
            ProcessLocalTriMesh(pRoom->m_lstTriMeshes[j], lstPlanes);
        }
        for (j = 0; j < pRoom->m_lstEmitters.GetSize(); j++)
        {
            ProcessLocalEmitter(pRoom->m_lstEmitters[j], lstPlanes);
        }
        for (j = 0; j < pRoom->m_lstLights.GetSize(); j++)
        {
            PartLight* pLight = pRoom->m_lstLights[j];
            g_lightbucket.Add(pLight);
        }
        for (j = 0; j < pRoom->m_lstCloths.GetSize(); j++)
        {
            ProcessGlobalCloth(pRoom->m_lstCloths[j], lstPlanes);
        }
        for (j = 0; j < pRoom->m_lstTriggers.GetSize(); j++)
        {
            ProcessLocalTrigger(pRoom->m_lstTriggers[j], lstPlanes);
        }
        if (CurrentCamera != NULL)
        {
            ProcessLocalBin(pRoom->m_lstBins, lstPlanes, CurrentCamera->m_vPosition, fFarRadius);
        }
    }
    AurProcessActiveBins();

    Quaternion qOrientation;
    int i;
    for (i = 0; i < m_lstDynamicLights.GetSize(); i++)
    {
        PartLight* pLight = m_lstDynamicLights[i];
        pLight->GetWorld(pLight->m_vWorldPosition, qOrientation);
    }
    for (i = 0; i < m_lstDynamicLights.GetSize(); i++)
    {
        PartLight* pLight = m_lstDynamicLights[i];
        if (m_pLocalNode == NULL || PartInLocalRoom(pLight))
        {
            g_lightbucket.Add(pLight);
        }
    }
}

// PC 0x006172A0
void RoomSceneManager::SetupLocalDynamicParts(List<Plane>& lstPlanes)
{
    if (m_pScene == NULL)
    {
        return;
    }

    int nList;
    int i;
    for (nList = 0; nList < Scene::NUM_OBJECT_LISTS; nList++)
    {
        for (i = 0; i < m_pScene->m_alstObjects[nList].GetSize(); i++)
        {
            m_pScene->m_alstObjects[nList][i]->DisableInConservativeViewVolume();
            m_pScene->m_alstObjects[nList][i]->DisableInViewVolume();
        }
    }
    for (nList = 0; nList < Scene::NUM_OBJECT_LISTS; nList++)
    {
        for (i = 0; i < m_pScene->m_alstObjects[nList].GetSize(); i++)
        {
            Gob* pGob = m_pScene->m_alstObjects[nList][i];
            pGob->CalculateDistance(CurrentCamera);
            pGob->CalculateLOD();
            if (pGob->m_pModel != NULL &&
                (m_pLocalNode == NULL || pGob->IsAlwaysRendering() ||
                 (char)pGob->m_pModel->m_Classification.m_bSkipVisibilityCheck || GobInLocalRoom(pGob)))
            {
                ProcessLocalGob(pGob, nList, lstPlanes, CurrentCamera->m_vPosition);
            }
        }
    }
    CurrentCamera->EnableInViewVolume();
    for (i = 0; i < m_lstDynamicEmitters.GetSize(); i++)
    {
        PartEmitter* pEmitter = m_lstDynamicEmitters[i];
        if (m_pLocalNode == NULL || PartInLocalRoom(pEmitter) ||
            (pEmitter->m_pAurObject != NULL && pEmitter->m_pAurObject->IsAlwaysRendering()))
        {
            ProcessLocalEmitter(pEmitter, lstPlanes);
        }
    }
    for (i = 0; i < m_lstDynamicCloths.GetSize(); i++)
    {
        ProcessGlobalCloth(m_lstDynamicCloths[i], lstPlanes);
    }
}

// PC 0x00615990
void RoomSceneManager::GetAllEmitters(List<PartEmitter*>& lstEmitters)
{
    lstEmitters.m_nCount = 0;
    for (int i = 0; i < m_plstRooms->GetSize(); i++)
    {
        CAurRoom* pRoom = (*m_plstRooms)[i];
        for (int j = 0; j < pRoom->m_lstEmitters.GetSize(); j++)
        {
            lstEmitters.Add(pRoom->m_lstEmitters[j]);
        }
    }
    for (int j = 0; j < m_lstDynamicEmitters.GetSize(); j++)
    {
        lstEmitters.Add(m_lstDynamicEmitters[j]);
    }
}

// PC 0x00615A70
void RoomSceneManager::GetAllLights(List<PartLight*>& lstLights)
{
    lstLights.m_nCount = 0;
    for (int i = 0; i < m_plstRooms->GetSize(); i++)
    {
        CAurRoom* pRoom = (*m_plstRooms)[i];
        for (int j = 0; j < pRoom->m_lstLights.GetSize(); j++)
        {
            lstLights.Add(pRoom->m_lstLights[j]);
        }
    }
    for (int j = 0; j < m_lstDynamicLights.GetSize(); j++)
    {
        lstLights.Add(m_lstDynamicLights[j]);
    }
}

// PC 0x00615B50
void RoomSceneManager::GetAllCloths(List<PartCloth*>& lstCloths)
{
    lstCloths.m_nCount = 0;
    for (int i = 0; i < m_plstRooms->GetSize(); i++)
    {
        CAurRoom* pRoom = (*m_plstRooms)[i];
        for (int j = 0; j < pRoom->m_lstCloths.GetSize(); j++)
        {
            lstCloths.Add(pRoom->m_lstCloths[j]);
        }
    }
    for (int j = 0; j < m_lstDynamicCloths.GetSize(); j++)
    {
        lstCloths.Add(m_lstDynamicCloths[j]);
    }
}

// PC 0x00615C30
int RoomSceneManager::StaticGeometryHitCheck(Vector& vStart, Vector& vEnd, SceneNode** ppNode, Vector* pHit, CHitInfo& hitInfo)
{
    Vector vHit;
    for (int i = 0; i < m_plstRooms->GetSize(); i++)
    {
        CAurRoom* pRoom = (*m_plstRooms)[i];
        if (BoxIntersect(vStart, vEnd, pRoom->m_vMinimum, pRoom->m_vMaximum) &&
            HitPartOnSceneNode(pRoom, vStart, vEnd, vHit, hitInfo))
        {
            hitInfo.m_nOutputFlags = CHitInfo::HIT_STATIC;
            hitInfo.m_vOutputPosition = vHit;
            if (pHit != NULL)
            {
                *pHit = vHit;
            }
            *ppNode = pRoom;
            return 1;
        }
    }
    return 0;
}

// PC 0x00613F20
void RoomSceneManager::ClearBuckets(Scene* pScene)
{
    g_backgroundbucket.m_nCount = 0;
    int nMaxTexID = pScene ? AurTextureGetMaxTexID() : AUR_MAX_MESH_BUCKETS - 1;
    for (int i = 0; i <= nMaxTexID; i++)
    {
        g_meshbuckets[i].m_nCount = 0;
    }
    g_binbucket.m_nCount = 0;
    g_emitterbucket.m_nCount = 0;
    g_lightbucket.m_nCount = 0;
    g_clothbucket.m_nCount = 0;
    for (int nBucket = 0; nBucket < AUR_NUM_SORTED_RENDER_BUCKETS; nBucket++)
    {
        g_sortedrenderbuckets[nBucket].m_nCount = 0;
    }
    g_blurbucket.m_nCount = 0;
    g_triggerbucket.m_nCount = 0;
}

// PC 0x00615D30
bool RoomSceneManager::PartInLocalRoom(Part* pPart)
{
    Gob* pGob = pPart->m_pAurObject;
    if (pGob == NULL)
    {
        return false;
    }
    if (pGob->IsAllRooms())
    {
        return RoomGobInLocalRoom(pGob);
    }
    for (int i = 0; i < m_lstLocalRooms.GetSize(); i++)
    {
        CAurRoom* pRoom = m_lstLocalRooms[i];
        if (pGob->m_vPosition.m_fX >= pRoom->m_vMinimum.m_fX && pGob->m_vPosition.m_fY >= pRoom->m_vMinimum.m_fY &&
            pGob->m_vPosition.m_fX <= pRoom->m_vMaximum.m_fX && pGob->m_vPosition.m_fY <= pRoom->m_vMaximum.m_fY)
        {
            return true;
        }
    }
    return false;
}

// PC 0x006141A0
bool RoomSceneManager::ClothInLocalRoom(PartCloth* pCloth)
{
    if (pCloth->m_pAurObject == NULL)
    {
        return false;
    }

    Vector vPosition;
    Quaternion qOrientation;
    pCloth->GetWorld(vPosition, qOrientation);
    for (int i = 0; i < m_lstLocalRooms.GetSize(); i++)
    {
        CAurRoom* pRoom = m_lstLocalRooms[i];
        if (vPosition.m_fX >= pRoom->m_vMinimum.m_fX && vPosition.m_fY >= pRoom->m_vMinimum.m_fY &&
            vPosition.m_fX <= pRoom->m_vMaximum.m_fX && vPosition.m_fY <= pRoom->m_vMaximum.m_fY)
        {
            return true;
        }
    }
    return false;
}

// PC 0x00614270
bool RoomSceneManager::RoomGobInLocalRoom(Gob* pGob)
{
    for (int i = 0; i < m_lstLocalRooms.GetSize(); i++)
    {
        CAurRoom* pRoom = m_lstLocalRooms[i];
        if (pRoom->m_lstNonShadowedGobs.Contains(pGob) || pRoom->m_lstShadowedGobs.Contains(pGob))
        {
            return true;
        }
    }
    return false;
}

// PC 0x00614310
bool RoomSceneManager::GobInLocalRoom(Gob* pGob)
{
    Vector vPosition;
    Model* pModel = pGob->m_pModel;

    if (pGob->IsAllRooms())
    {
        return RoomGobInLocalRoom(pGob);
    }
    if (pModel != NULL && ((char)pModel->m_Classification.m_bCharacter || (char)pModel->m_Classification.m_bHitFilterOverride ||
                        (char)pModel->m_Classification.m_bNoSceneAmbient))
    {
        vPosition = pGob->m_vPosition;
    }
    else
    {
        vPosition = pGob->m_vPosition +
                    pGob->m_qOrientation * ((pGob->m_vBoundingBoxMinimum + pGob->m_vBoundingBoxMaximum) / 2.0f);
    }

    for (int i = 0; i < m_lstLocalRooms.GetSize(); i++)
    {
        CAurRoom* pRoom = m_lstLocalRooms[i];
        if (vPosition.m_fX >= pRoom->m_vMinimum.m_fX && vPosition.m_fY >= pRoom->m_vMinimum.m_fY &&
            vPosition.m_fX <= pRoom->m_vMaximum.m_fX && vPosition.m_fY <= pRoom->m_vMaximum.m_fY)
        {
            return true;
        }
    }
    return false;
}

// PC 0x00615DC0
void RoomSceneManager::ProcessLocalTriMesh(PartTriMesh* pTriMesh, List<Plane>& lstPlanes)
{
    if (!PartOutside(pTriMesh, lstPlanes) || pTriMesh->AsPartAABB() != NULL)
    {
        MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)pTriMesh->m_pMdlNode;
        if (pNode->IsBackgroundGeometry())
        {
            g_backgroundbucket.Add(pTriMesh);
        }
        else
        {
            CBaseMaterial* pMaterial = pTriMesh->m_pLocalMaterial;
            if (pMaterial == NULL)
            {
                pMaterial = pNode->m_pNodeMaterial;
            }
            if (pMaterial != NULL)
            {
                int nBucket = pMaterial->GetTextureTID();
                g_meshbuckets[nBucket].Add(pTriMesh);
            }
            else
            {
                g_meshbuckets[0].Add(pTriMesh);
            }
        }
    }
}

// PC 0x00615EB0
void RoomSceneManager::ProcessLocalEmitter(PartEmitter* pEmitter, List<Plane>& lstPlanes)
{
    if (pEmitter->m_pAurObject == NULL || pEmitter->m_pAurObject->GetTotalAlpha() != 0.0f)
    {
        if (((Model*)pEmitter->m_pMdlNode->m_pModel)->m_Classification.m_bEmitterBounds ||
            (pEmitter->m_pAurObject != NULL && pEmitter->m_pAurObject->IsAlwaysRendering()) ||
            !PartOutside(pEmitter, lstPlanes))
        {
            MdlNodeEmitter* pNode = (MdlNodeEmitter*)pEmitter->m_pMdlNode;
            if (pNode->IsSortedAsParticle())
            {
                pEmitter->DoPreRendering(m_pScene, DeltaT);
                pEmitter->RenderFunc();
                pEmitter->DoPostRendering();
                Vector vCenter;
                float fRadius;
                for (int i = 0; i < pEmitter->m_lstRenderParticles.GetSize(); i++)
                {
                    RenderParticle* pParticle = &pEmitter->m_lstRenderParticles[i];
                    pParticle->m_bBoundsValid = false;
                    pParticle->ISRDoPreRendering(m_pScene, DeltaT);
                    pParticle->GetSphere(vCenter, fRadius);
                    if (!SphereOutside(vCenter, fRadius, lstPlanes))
                    {
                        g_sortedrenderbuckets[AUR_SORTED_BUCKET_PARTICLES].Add(pParticle);
                    }
                }
            }
            else if (pNode->IsSortedAsRenderable())
            {
                g_sortedrenderbuckets[AUR_SORTED_BUCKET_PARTICLES].Add(pEmitter);
            }
            else
            {
                g_emitterbucket.Add(pEmitter);
            }
        }
        else if (((MdlNodeEmitter*)pEmitter->m_pMdlNode)->IsAlwaysAnimating() || (char)((Model*)pEmitter->m_pMdlNode->m_pModel)->m_Classification.m_bSelector)
        {
            pEmitter->DoPreRendering(m_pScene, DeltaT);
        }
    }
}

void RoomSceneManager::ProcessLocalLight(PartLight* pLight, List<Plane>& lstPlanes)
{
    g_lightbucket.Add(pLight);
}

// PC 0x006160A0
void RoomSceneManager::ProcessGlobalCloth(PartCloth* pCloth, List<Plane>& lstPlanes)
{
    Vector vPosition;
    Quaternion qOrientation;

    if (((m_pLocalNode == NULL || ClothInLocalRoom(pCloth)) && !PartOutside(pCloth, lstPlanes)) ||
        pCloth->m_pAurObject->GetObjectFlags(Gob::GOB_FLAG_IN_VIEW_VOLUME))
    {
        if (!pCloth->m_bWorldSpace)
        {
            pCloth->Part::GetWorld(vPosition, qOrientation);
            pCloth->MoveToWorldSpace(vPosition, qOrientation);
        }
        pCloth->m_bWorldSpace = 1;
        if (!g_clothbucket.Contains(pCloth))
        {
            g_clothbucket.Add(pCloth);
        }
    }
    else
    {
        if (pCloth->m_bWorldSpace)
        {
            pCloth->Part::GetWorld(vPosition, qOrientation);
            pCloth->MoveToPartSpace(vPosition, qOrientation);
        }
        pCloth->m_bWorldSpace = 0;
    }
}

// PC 0x006161F0
void RoomSceneManager::ProcessLocalTrigger(PartTrigger* pTrigger, List<Plane>& lstPlanes)
{
    if (!PartOutside(pTrigger, lstPlanes))
    {
        if (!g_triggerbucket.Contains(pTrigger))
        {
            g_triggerbucket.Add(pTrigger);
        }
    }
}

// PC 0x00616270
void RoomSceneManager::ProcessLocalBin(List<CAurTriangleBin*>& lstBins, List<Plane>& lstPlanes, Vector& vPosition, float fRadius)
{
    for (int i = 0; i < lstBins.GetSize(); i++)
    {
        CAurTriangleBin* pBin = lstBins[i];
        Vector vDelta;
        vDelta = vPosition - pBin->m_vCenter;
        float fDistanceSquared = vDelta * vDelta;
        float fRange = fRadius + pBin->m_fRadius;
        if (fDistanceSquared > fRange * fRange)
        {
            if (fDistanceSquared > GRASS_DESTROY_RANGE_SQUARED * (fRange * fRange))
            {
                pBin->DestroyGrassPolys();
            }
        }
        else if (!BinOutside(pBin, lstPlanes))
        {
            float fBinRadius = pBin->m_fRadius;
            float fDistance = (float)fastsqrt(fDistanceSquared) - fBinRadius;
            fDistance = max(0.0f, fDistance);
            pBin->SetMinDistanceSquared(fDistance * fDistance);
            g_binbucket.Add(pBin);
        }
    }
}

// PC 0x006163E0
void RoomSceneManager::ProcessLocalGob(Gob* pGob, int nList, List<Plane>& lstPlanes, Vector& vPosition)
{
    bool bVisible = false;
    bool bFocus = false;
    if (pGob == &m_pScene->m_FocusGob)
    {
        bVisible = true;
        bFocus = true;
    }
    char bSkipVisibilityCheck = pGob->m_pModel->m_Classification.m_bSkipVisibilityCheck;
    if (bSkipVisibilityCheck || pGob->IsAlwaysRendering())
    {
        bVisible = true;
    }
    if (!bFocus)
    {
        int nInView = GobInViewVolume(pGob, lstPlanes);
        if (nInView == 1)
        {
            pGob->EnableInConservativeViewVolume();
        }
        else if (nInView == 2)
        {
            pGob->EnableInConservativeViewVolume();
            if (!pGob->GetObjectFlags(Gob::GOB_FLAG_IN_VIEW_VOLUME))
            {
                pGob->EnableInViewVolume();
            }
            bVisible = true;
        }
    }
    if (bVisible)
    {
        int nBucket = nList;
        if (nList == 1)
        {
            if (pGob->ISRIsTransparent())
            {
                char bTransparentLast = pGob->m_pModel->m_Classification.m_bTransparentLast;
                if (pGob->m_fModAlpha < g_fTransparentLastMax || bTransparentLast)
                {
                    nBucket = 4;
                }
                else
                {
                    nBucket = strnicmp(pGob->m_sName, "CrustEffect", 11) ? 3 : 4;
                }
            }
            else
            {
                nBucket = 2;
            }
        }
        if (enableselectors && pGob->IsSelector())
        {
            nBucket = 1;
        }
        if ((char)pGob->m_pModel->m_Classification.m_bRenderAsScenery)
        {
            nBucket = 0;
        }
        if ((char)pGob->m_pModel->m_Classification.m_bCharacter && D3DRender::cm_bDepthOfFieldEnabled)
        {
            nBucket = 4;
        }
        g_sortedrenderbuckets[nBucket].Add(pGob);
        pGob->OnAddedToRenderBucket();
    }
}

void RoomSceneManager::ProcessNonLocalBin(List<CAurTriangleBin*>& lstBins)
{
    for (int i = 0; i < lstBins.m_nCount; i++)
    {
        lstBins[i]->DestroyGrassPolys();
    }
}

SceneManager::SceneManager()
{
}

// PC 0x00613FA0
SceneManager::~SceneManager()
{
}

// PC 0x00616580
SceneManager* CreateSceneManager()
{
    return new RoomSceneManager;
}

// PC 0x006165E0
SceneNode::SceneNode()
{
    m_pWalkMesh = NULL;
}

// PC 0x006145A0
SceneNode::~SceneNode()
{
}

// PC 0x00614650
int HitPartOnSceneNode(SceneNode* pNode, Vector vStart, Vector vEnd, Vector& vHit, CHitInfo& hitInfo)
{
    hit_ground_zero = 0;
    if (pNode->m_pWalkMesh != NULL && pNode->m_pWalkMesh->HitCheck(vStart, vEnd, &vHit, &hitInfo, 1.0f) != NULL)
    {
        return 1;
    }
    if (hitInfo.m_bIgnoreCharacters)
    {
        return 0;
    }
    for (int i = 0; i < pNode->m_lstTriggers.GetSize(); i++)
    {
        PartTrigger* pTrigger = pNode->m_lstTriggers[i];
        if (BoxIntersect(vStart, vEnd, pTrigger->m_vMinimum, pTrigger->m_vMaximum) &&
            pTrigger->HitCheck(vStart, vEnd, &vHit, &hitInfo, 1.0f) != NULL)
        {
            return 1;
        }
    }
    return 0;
}

// PC 0x00613FB0
int PartOutside(PartTriMesh* pTriMesh, List<Plane>& lstPlanes)
{
    static int lastClipped = 0;
    Plane* pPlanes = lstPlanes.m_pList;
    int nPlanes = lstPlanes.m_nCount;

    if (lastClipped >= nPlanes)
    {
        lastClipped = 0;
    }
    int i;
    for (i = lastClipped; i < nPlanes; i++)
    {
        if (BoxAbovePlane(pTriMesh->m_vMinimum, pTriMesh->m_vMaximum, pPlanes[i]) > 0.0f)
        {
            lastClipped = i;
            return 1;
        }
    }
    for (i = 0; i < lastClipped; i++)
    {
        if (BoxAbovePlane(pTriMesh->m_vMinimum, pTriMesh->m_vMaximum, pPlanes[i]) > 0.0f)
        {
            lastClipped = i;
            return 1;
        }
    }
    return 0;
}

// PC 0x00614750
int SphereOutside(const Vector& vCenter, float fRadius, const List<Plane>& lstPlanes)
{
    for (int i = 0; i < lstPlanes.GetSize(); i++)
    {
        if (SphereAbovePlane(vCenter, fRadius, lstPlanes[i]) > 0.0f)
        {
            return 1;
        }
    }
    return 0;
}

// PC 0x006147B0
int PartOutside(PartEmitter* pEmitter, List<Plane>& lstPlanes)
{
    Vector vPosition;
    Quaternion qOrientation;

    pEmitter->GetWorld(vPosition, qOrientation);

    for (int i = 0; i < lstPlanes.GetSize(); i++)
    {
        if (SphereAbovePlane(vPosition, pEmitter->m_fRadius, lstPlanes[i]) > 0.0f)
        {
            return 1;
        }
    }

    return 0;
}

// PC 0x00614860
int PartOutside(PartCloth* pCloth, List<Plane>& lstPlanes)
{
    Vector vPosition;
    Quaternion qOrientation;

    pCloth->GetWorld(vPosition, qOrientation);

    for (int i = 0; i < lstPlanes.GetSize(); i++)
    {
        if (SphereAbovePlane(vPosition, pCloth->m_pMdlNode->AsMdlNodeTriMesh()->m_fSphereRadius, lstPlanes[i]) > 0.0f)
        {
            return 1;
        }
    }

    return 0;
}

// PC 0x00614910
int PartOutside(PartTrigger* pTrigger, List<Plane>& lstPlanes)
{
    static int lastClipped = 0;
    for (int i = 0; i < lstPlanes.GetSize(); i++)
    {
        int nPlane = (i + lastClipped) % lstPlanes.GetSize();
        if (BoxAbovePlane(pTrigger->m_vMinimum, pTrigger->m_vMaximum,
                          lstPlanes[nPlane]) > 0.0f)
        {
            lastClipped = i;
            return 1;
        }
    }
    return 0;
}

// PC 0x00614980
int BinOutside(CAurTriangleBin* pBin, List<Plane>& lstPlanes)
{
    for (int i = 0; i < lstPlanes.GetSize(); i++)
    {
        float fRadius = pBin->m_fRadius;
        if (SphereAbovePlane(pBin->m_vCenter, fRadius,
                             lstPlanes[i]) > 0.0f)
        {
            return 1;
        }
    }
    return 0;
}

// PC 0x00614070
int GobInViewVolume(Gob* pGob, List<Plane>& lstPlanes)
{
    if (pGob->GetObjectFlags(Gob::GOB_FLAG_IN_CONSERVATIVE_VIEW_VOLUME))
    {
        return (pGob->GetObjectFlags(Gob::GOB_FLAG_IN_VIEW_VOLUME) ? 1 : 0) + 1;
    }

    Vector vMinimum;
    Vector vMaximum;
    pGob->GetLooseBoundingBox(vMinimum, vMaximum);
    for (int i = 0; i < lstPlanes.m_nCount; i++)
    {
        if (BoxAbovePlane(vMinimum, vMaximum, lstPlanes.m_pList[i]) > 0.0f)
        {
            return 0;
        }
    }
    return 2;
}

int PartOutside(PartLight* pLight, List<Plane>& lstPlanes)
{
    float fMaximum = LIGHT_PLANE_DISTANCE_MINIMUM;
    for (int i = 0; i < lstPlanes.GetSize(); i++)
    {
        float fDistance = SphereAbovePlane(pLight->m_vWorldPosition, pLight->m_fRadius, lstPlanes[i]);
        if (fDistance > 0.0f)
        {
            return 1;
        }
        if (fDistance > fMaximum)
        {
            fMaximum = fDistance;
        }
    }
    pLight->m_fPlaneDistance = fMaximum + pLight->m_fRadius;
    return 0;
}

char* ForceVGUpdate(char* sArguments)
{
    nForceVGUpdate = 1;
    return "Forcing VG Update....";
}

char* VG_AddRoomToRoom(Scene* pScene, CAurRoom* pSourceRoom, CAurRoom* pRoom)
{
    if (!pSourceRoom->m_lstVisibleRooms.Contains(pRoom))
        pSourceRoom->m_lstVisibleRooms.Add(pRoom);
    return "Room Added to Visibility.";
}

char* AG_AddRoomToRoom(Scene* pScene, CAurRoom* pSourceRoom, CAurRoom* pRoom)
{
    if (!pSourceRoom->m_lstWalkableRooms.Contains(pRoom))
        pSourceRoom->m_lstWalkableRooms.Add(pRoom);
    return "Room Added to Adjacency.";
}

char* VG_RemoveRoomFromRoom(char* sArguments)
{
    char* sRoom = strtok(sArguments, " ");
    if (sRoom == NULL)
        return "Usage: VG_RemoveRoomFromRoom <room to remove> [source room (CurrentRoom default)]";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "Cannot Find the Scene.";
    char* sSourceRoom = strtok(NULL, " ");
    CAurRoom* pSourceRoom = sSourceRoom != NULL ? pScene->FindRoom(sSourceRoom) : pScene->m_pCurrentRoom;
    if (pSourceRoom == NULL)
        return "Cannot Find source room!";
    CAurRoom* pRoom = pScene->FindRoom(sRoom);
    if (pRoom == NULL)
        return "Cannot Find Room to remove!";
    if (pSourceRoom->m_lstVisibleRooms.Contains(pRoom))
    {
        pScene->UnloadRoom(pRoom);
        pSourceRoom->m_lstVisibleRooms.Remove(pRoom);
    }
    return "Room Removed from Visibility.";
}

char* VG_AddRoomToRoom(char* sArguments)
{
    char* sRoom = strtok(sArguments, " ");
    if (sRoom == NULL)
        return "Usage: VG_AddRoomToRoom <room to add> [source room (CurrentRoom default)]";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "Cannot Find the Scene.";
    char* sSourceRoom = strtok(NULL, " ");
    CAurRoom* pSourceRoom = sSourceRoom != NULL ? pScene->FindRoom(sSourceRoom) : pScene->m_pCurrentRoom;
    if (pSourceRoom == NULL)
        return "Cannot Find source room!";
    CAurRoom* pRoom = pScene->FindRoom(sRoom);
    if (pRoom == NULL)
        return "Cannot Find Room to Add!";
    return VG_AddRoomToRoom(pScene, pSourceRoom, pRoom);
}

char* AG_RemoveRoomFromRoom(char* sArguments)
{
    char* sRoom = strtok(sArguments, " ");
    if (sRoom == NULL)
        return "Usage: AG_RemoveRoomFromRoom <room to remove> [source room (CurrentRoom default)]";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "Cannot Find the Scene.";
    char* sSourceRoom = strtok(NULL, " ");
    CAurRoom* pSourceRoom = sSourceRoom != NULL ? pScene->FindRoom(sSourceRoom) : pScene->m_pCurrentRoom;
    if (pSourceRoom == NULL)
        return "Cannot Find source room!";
    CAurRoom* pRoom = pScene->FindRoom(sRoom);
    if (pRoom == NULL)
        return "Cannot Find Room to remove!";
    if (pSourceRoom->m_lstWalkableRooms.Contains(pRoom))
    {
        pScene->UnloadRoom(pRoom);
        pSourceRoom->m_lstWalkableRooms.Remove(pRoom);
    }
    return "Room Removed from Adjacency.";
}

char* AG_AddRoomToRoom(char* sArguments)
{
    char* sRoom = strtok(sArguments, " ");
    if (sRoom == NULL)
        return "Usage: AG_AddRoomToRoom <room to add> [source room (CurrentRoom default)]";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "Cannot Find the Scene.";
    char* sSourceRoom = strtok(NULL, " ");
    CAurRoom* pSourceRoom = sSourceRoom != NULL ? pScene->FindRoom(sSourceRoom) : pScene->m_pCurrentRoom;
    if (pSourceRoom == NULL)
        return "Cannot Find source room!";
    CAurRoom* pRoom = pScene->FindRoom(sRoom);
    if (pRoom == NULL)
        return "Cannot Find Room to Add!";
    return AG_AddRoomToRoom(pScene, pSourceRoom, pRoom);
}


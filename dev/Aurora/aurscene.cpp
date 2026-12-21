#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#include "aurscene.h"
#include "Lti/RenderSystem.h"
#include "aurmodel.h"
#include "aurconsole.h"
#include "aurparse.h"
#include "aurtexman.h"
#include "aurwindmanager.h"
#include "aurlightmanager.h"
#include "aurscenemanager.h"
#include "aurcamera.h"
#include "aurglext.h"
#include "aurgrass.h"
#include "aurshadowmanager.h"
#include "aurtexcontrol.h"
#include "aurtrigger.h"

char* firstword(char* sMessage);
int Parse(char* sValue, int& nValue);
CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);
Gob* FindGob(char* sName);

extern List<ISortedRenderable*> g_sortedrenderbuckets[Scene::NUM_RENDERABLE_BUCKETS];
extern float DeltaT;
extern int enableemitters;

void AurTextureRelease(CAurTexture* pTexture);
CAurTexture* AurTextureGet(const char* sName);
extern List<PartEmitter*> g_emitterbucket;
extern List<Gob*> gobs;
extern List<Gob*> g_blurbucket;
int numgobs;
int GobEmitterCompare(const void* pFirst, const void* pSecond);
extern int g_nRenderedTriangles;
extern int g_nRenderedParts;
extern int g_nRenderedVertices;

int Scene::geomFadeEnabled = 1;
float Scene::binsize;
static bool g_bRimLightFadeEnabled = true;
static int g_bLogBuckets = 0;

float g_fShadowLODFar;
float g_fGrassBinSize;
float g_fClothLODFar;
Scene* currentscene = 0;
float alphatest;
int g_b2PassOcean;
int g_FocusModelCount = 0;
int enableshadows = 1;
extern const int gpushadows = 1;
extern const int enablerender = 1;
bool g_bNeedDistortion;

#define AURORA_DEFAULT_RESOURCE_IMAGE_PATH "HD0:\\Data\\"


// PC 0x005E5290
static char* GetDefaultResourceImagePath()
{
    return AURORA_DEFAULT_RESOURCE_IMAGE_PATH;
}
Model* BinaryFindModel(char* sName);

static int NoResourceImageFile(char* sName)
{
    return 0;
}

static int NoAddResourceImageFile(char* sName, int nPriority)
{
    return 0;
}

static unsigned int NoResourceImageFileSize(char* sName)
{
    return 0;
}

extern "C"
{
char* (*AurGetResourceImagePath)() = GetDefaultResourceImagePath;
int (*AurAddResourceImageFile)(char*, int) = NoAddResourceImageFile;
int (*AurRemoveResourceImageFile)(char*) = NoResourceImageFile;
int (*AurGetResourceImageFileState)(char*) = NoResourceImageFile;
int (*AurResourceImageFileExists)(char*) = NoResourceImageFile;
unsigned int (*AurGetResourceImageFileSize)(char*) = NoResourceImageFileSize;
}
// PC 0x005E52A0
void Scene::EnableAnimations()
{
    m_bAnimating = true;
}
// PC 0x005E52B0
void Scene::DisableAnimations()
{
    m_bAnimating = false;
}
// PC 0x005E52C0
bool Scene::IsAnimating()
{
    return m_bAnimating;
}
// PC 0x005E52D0
void CHitInfo::ClearMaterialRequirements()
{
    m_nRequiredProperties = 0;
    m_nExcludedProperties = 0;
}
// PC 0x005E52E0
void CHitInfo::SetMaterialRequirement(AuroraFaceMaterialProperty nProperty, bool bRequired)
{
    if (bRequired)
    {
        m_anRequiredProperties[m_nRequiredProperties] = nProperty;
        m_nRequiredProperties++;
    }
    else
    {
        m_anExcludedProperties[m_nExcludedProperties] = nProperty;
        m_nExcludedProperties++;
    }
}
// PC 0x005E5310
bool CHitInfo::MatchesMaterialRequirements(int nMaterial)
{
    int i;

    for (i = 0; i < m_nRequiredProperties; i++)
    {
        if (!AurGetFaceMaterialFlag(nMaterial, m_anRequiredProperties[i]))
        {
            return false;
        }
    }
    for (i = 0; i < m_nExcludedProperties; i++)
    {
        if (AurGetFaceMaterialFlag(nMaterial, m_anExcludedProperties[i]))
        {
            return false;
        }
    }
    return true;
}
// PC 0x005E5380
int SortedRenderableCmp(const void* pA, const void* pB)
{
    ISortedRenderable* pRenderableA = *(ISortedRenderable**)pA;
    ISortedRenderable* pRenderableB = *(ISortedRenderable**)pB;
    bool bTransparentA = pRenderableA->ISRIsTransparent();
    bool bTransparentB = pRenderableB->ISRIsTransparent();

    if (bTransparentA && !bTransparentB)
    {
        return 1;
    }
    if (!bTransparentA && bTransparentB)
    {
        return -1;
    }
    if (bTransparentA)
    {
        if (pRenderableA->ISRGetDistance() > pRenderableB->ISRGetDistance())
        {
            return -1;
        }
        return 1;
    }
    if (pRenderableA->ISRGetDistance() > pRenderableB->ISRGetDistance())
    {
        return 1;
    }
    return -1;
}
// PC 0x005E5410
void AurSetRimLightFadeEnabled(bool bEnabled)
{
    g_bRimLightFadeEnabled = bEnabled;
}
//
// PC 0x005E5790
void Scene::DoRenderableBuckets(int nStage, List<int>& lstVisible)
{
    List<ISortedRenderable*>& lstBucket = g_sortedrenderbuckets[nStage];

    if (g_bLogBuckets)
    {
        RenderSystem::Log("Bucket[%i] has %i elements.\n", nStage, lstBucket.m_nCount);
    }
    for (int i = 0; i < lstBucket.m_nCount; i++)
    {
        lstBucket[i]->ISRRender(this);
    }
}
// PC 0x005E57E0
void CAurRenderOptions::SetShadowLODFar(float fDistance)
{
    g_fShadowLODFar = fDistance;
}
// PC 0x005E57F0
void CAurRenderOptions::Set2PassOcean(int bTwoPass)
{
    g_b2PassOcean = bTwoPass;
}
//
// PC 0x005E6690
void CAurRenderOptions::SetClothLODFar(float fDistance)
{
    g_fClothLODFar = fDistance;
}
//
// PC 0x005E69E0
SingleEmitterContainer::SingleEmitterContainer(PartEmitter* pEmitter)
{
    m_pEmitter = pEmitter;
    if (pEmitter->m_pAurObject == 0)
    {
        m_vPosition = pEmitter->m_vPosition;
    }
    else
    {
        Quaternion qOrientation;
        pEmitter->GetWorld(m_vPosition, qOrientation);
    }
}
// PC 0x005E6AA0
PartEmitter** SingleEmitterContainer::GetEmitterList()
{
    return &m_pEmitter;
}

static Vector s_vSortCameraPosition;
static Vector s_vSortCameraDirection;

// PC 0x005E6AE0
int ISortEmittersContainerCompare(const void* pA, const void* pB)
{
    ISortEmittersContainer* pContainerA = *(ISortEmittersContainer**)pA;
    ISortEmittersContainer* pContainerB = *(ISortEmittersContainer**)pB;
    Vector vOffsetA = pContainerA->GetPosition() - s_vSortCameraPosition;
    Vector vOffsetB = pContainerB->GetPosition() - s_vSortCameraPosition;
    float fDistanceA = vOffsetA * s_vSortCameraDirection;
    float fDistanceB = vOffsetB * s_vSortCameraDirection;

    if (fDistanceA > fDistanceB)
    {
        return -1;
    }
    if (fDistanceA < fDistanceB)
    {
        return 1;
    }
    return pContainerA->GetMemoryMarker() > pContainerB->GetMemoryMarker() ? -1 : 1;
}
// PC 0x005E6BE0
int SingleEmitterCompare(const void* pA, const void* pB)
{
    PartEmitter* pEmitterA = *(PartEmitter**)pA;
    PartEmitter* pEmitterB = *(PartEmitter**)pB;
    if (pEmitterA->m_nBlendMode != PartEmitter::BLEND_OTHER && pEmitterB->m_nBlendMode == PartEmitter::BLEND_OTHER)
    {
        return -1;
    }
    if (pEmitterA->m_nBlendMode == PartEmitter::BLEND_OTHER && pEmitterB->m_nBlendMode != PartEmitter::BLEND_OTHER)
    {
        return 1;
    }
    return pEmitterA < pEmitterB ? -1 : 1;
}
// PC 0x005E6C30
int GobEmitterCompare(const void* pA, const void* pB)
{
    PartEmitter* pEmitterA = *(PartEmitter**)pA;
    PartEmitter* pEmitterB = *(PartEmitter**)pB;
    MdlNodeEmitter* pNodeA = (MdlNodeEmitter*)pEmitterA->m_pNode;
    MdlNodeEmitter* pNodeB = (MdlNodeEmitter*)pEmitterB->m_pNode;
    if (pNodeA->m_nRenderOrder < pNodeB->m_nRenderOrder)
    {
        return -1;
    }
    if (pNodeA->m_nRenderOrder > pNodeB->m_nRenderOrder)
    {
        return 1;
    }
    if (pEmitterA->m_nBlendMode != PartEmitter::BLEND_OTHER && pEmitterB->m_nBlendMode == PartEmitter::BLEND_OTHER)
    {
        return -1;
    }
    if (pEmitterA->m_nBlendMode == PartEmitter::BLEND_OTHER && pEmitterB->m_nBlendMode != PartEmitter::BLEND_OTHER)
    {
        return 1;
    }
    return pEmitterA < pEmitterB ? -1 : 1;
}
// PC 0x005E6CA0
void SetShadowStencilBuffer()
{
    int nStencilBits = AurGetAvailableStencilBits();
    if (nStencilBits)
    {
        D3DRender::cm_dwClearStencil = (1 << (nStencilBits - 1)) - 1;
    }
    D3DRender::SetStencilMask(255);
    D3DRender::Clear(D3DCLEAR_STENCIL);
}
// PC 0x005E6D30
void Scene::RenderMotionBlur()
{
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_COLOR);
    Dx9State::SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    DoBlurBuckets();
    Dx9State::SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_COLOR);
}
// PC 0x005E6DC0
void Scene::RenderStaticGeometry()
{
    m_pLightManager->SetupVolumeAffectingLights(m_vSceneFocus, CurrentCamera->m_fFarClip);
    m_pLightManager->SortAndPrioritizeLights(m_vSceneFocus);
    m_pLightManager->FadeIlluminationLightsInOut(DeltaT, 3, 1, &m_pLightManager->m_StaticLightContainer);
    m_pLightManager->FadeIlluminationLightsInOut(DeltaT, 3, 0, &m_pLightManager->m_DynamicLightContainer);
    m_pLightManager->SetupRenderLights(&m_pLightManager->m_StaticLightContainer);
    DoMeshBuckets();
    DoBinBucket();
}
// PC 0x005E6E50
void Scene::DoFog()
{
    if (m_bFog)
    {
        D3DRender::Enable(Aurora::ENABLE_FOG);
        D3DRender::SetFogMode(m_nFogMode == Aurora::FOG_LINEAR ? Aurora::FOG_LINEAR :
                              m_nFogMode == Aurora::FOG_EXP ? Aurora::FOG_EXP : Aurora::FOG_EXP2);
        D3DRender::SetFogModev(Aurora::FOG_COLOR, m_vFogColor);
        D3DRender::SetFogModef(Aurora::FOG_START, m_fFogNear);
        D3DRender::SetFogModef(Aurora::FOG_END, m_fFogFar);
        D3DRender::SetFogModef(Aurora::FOG_DENSITY, m_fFogDensity);
    }
    else
    {
        D3DRender::Disable(Aurora::ENABLE_FOG);
    }
}
// PC 0x005E6F40
void Scene::Render()
{
    currentscene = this;
    D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_DEPTHBIAS, 0);
    if (m_nFrameCount == 0)
    {
        RunOneTimeInitializations();
    }
    AurTextureMakeCurrent();
    SetupFrameCounters();
    SetupRenderInvariants();
    RunSceneManagement(0);
    RunSceneManagement(1);
    RenderPreAnimation();
    RenderPostAnimation();
    UnSetupRenderInvariants();
    m_bRendered = true;
    currentscene = 0;
}
// PC 0x005E6FE0
void Scene::RenderPreAnimation()
{
    VertexProgram::EnableCache(true);
    RenderStaticGeometry();
    if (g_b2PassOcean)
    {
        Dx9State::SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
        RenderOceanPlane();
        Dx9State::SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    }
    VertexProgram::EnableCache(false);
    Homogenize(m_vAmbient, 1.0f);
}
// PC 0x005E70A0
void Scene::RenderPostAnimation()
{
    VertexProgram::EnableCache(true);
    DoPreRendering(&m_alstVisible[0]);
    DoRenderableBuckets(0, m_alstVisible[0]);
    VertexProgram::EnableCache(false);
    if (enableshadows)
    {
        RenderShadows();
    }
    VertexProgram::EnableCache(true);
    DoRenderableBuckets(1, m_alstVisible[1]);
    DoRenderableBuckets(2, m_alstVisible[2]);
    DoClothBucket();
    if (!g_b2PassOcean)
    {
        RenderOceanPlane();
    }
    DoRenderableBuckets(3, m_alstVisible[3]);
    VertexProgram::EnableCache(false);
    D3DRender::SetFilmNoiseTexture(m_pFilmNoiseTexture);
    D3DRender::SetShockDistortionTexture(m_pDistortionTexture);
    D3DRender::SetAccumulationMaskTexture(m_pAccumMaskTexture);
    D3DRender::BeginFrameBufferModifications();
    DoEmitterBucket();
    D3DRender::FrameBufferModifications(D3DRender::FRAMEBUFFER_DEPTH_OF_FIELD);
    D3DRender::EndFrameBufferModifications();
    VertexProgram::EnableCache(true);
    DoRenderableBuckets(4, m_alstVisible[4]);
    VertexProgram::EnableCache(false);
    if (g_b2PassOcean)
    {
        RenderOceanPlane();
    }
    RenderMotionBlur();
    DoDistortionBuckets();
    D3DRender::FrameBufferModifications(D3DRender::FRAMEBUFFER_CONVOLUTION | D3DRender::FRAMEBUFFER_SPEED_BLUR);
    D3DRender::Disable(Aurora::ENABLE_FOG);
    RenderLensFlares();
    unsigned long nFlags = D3DRender::FRAMEBUFFER_NOISE | D3DRender::FRAMEBUFFER_SATURATION | D3DRender::FRAMEBUFFER_FLASH;
    if (m_RenderOptions.GetBrightenEnabled())
    {
        nFlags |= D3DRender::FRAMEBUFFER_OVERBRIGHTEN;
    }
    if (g_bNeedDistortion)
    {
        nFlags |= D3DRender::FRAMEBUFFER_FORCE_DISTORTION;
        g_bNeedDistortion = false;
    }
    D3DRender::FrameBufferModifications(nFlags);
    D3DRender::EndFrameBufferModifications();
    IsAnimating();
}
// PC 0x005E7370
void Scene::RunSceneManagement(int nStage)
{
    if (nStage == 0)
    {
        m_pSceneManager->SetupLocalNodes(m_pCurrentRoom);
        AurTextureMakeCurrent();
        m_pSceneManager->SetupLocalStaticParts(CurrentCamera->m_lstViewVolume);
        m_pLightManager->SetSceneLocalLights(g_lightbucket);
        m_pLightManager->UpdateOncePerSceneLights(m_vSceneFocus, CurrentCamera->m_fFarClip, DeltaT);
    }
    else
    {
        m_pSceneManager->SetupLocalDynamicParts(CurrentCamera->m_lstViewVolume);
    }
}
// PC 0x005E7260
void Scene::RenderStage(int nStage)
{
    currentscene = this;
    if (m_nFrameCount == 0)
    {
        RunOneTimeInitializations();
    }
    switch (nStage)
    {
    case 0:
        SetupFrameCounters();
        break;
    case 1:
        AurTextureMakeCurrent();
        SetupRenderInvariants();
        RunSceneManagement(0);
        RenderPreAnimation();
        break;
    case 2:
        AurTextureMakeCurrent();
        RunSceneManagement(1);
        RenderPostAnimation();
        IsAnimating();
        UnSetupRenderInvariants();
        m_bRendered = true;
        break;
    }
    currentscene = 0;
}
// PC 0x005E7310
void Scene::FinishMultistageRender(int nStage)
{
    switch (nStage)
    {
    case 2:
        UnSetupRenderInvariants();
        break;
    }
}
// PC 0x005E7330
void Scene::SetupFrameCounters()
{
    m_nFrameCount++;
    m_nShadowGobCount = 0;
    m_nShadowCount = 0;
    m_pWindManager->updateTimer(DeltaT * m_fEnvironmentSpeed);
    g_bNeedDistortion = false;
}
//
// PC 0x005E7400
void Scene::SetupRenderInvariants()
{
    TextureController::externalspeed = m_fEnvironmentSpeed;
    m_FocusGob.SetPosition(m_vSceneFocus);
    AurTextureForceControllerUpdate();
    D3DRender::SetMipMapLODBias(0, m_fMipMapLODBias);
    D3DRender::Enable(Aurora::ENABLE_DEPTH_TEST);
    D3DRender::SetDepthFunc(Aurora::CMP_LEQUAL);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_NORMAL);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_VERTEX);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_COLOR);
    D3DRender::Enable(Aurora::ENABLE_ALPHA_TEST);
    D3DRender::SetAlphaFunc(Aurora::CMP_GREATER, alphatest);
    D3DRender::Enable(Aurora::ENABLE_LIGHTING);
    D3DRender::Enable(Aurora::ENABLE_CULL_FACE);

    Matrix mCamera = CurrentCamera->Gob::m_qOrientation.getmatrix();
    Vector vCamera = CurrentCamera->Gob::m_vPosition;
    D3DRender::SetVertexShaderConstant(92, mCamera.m_vFirst.m_fX, mCamera.m_vSecond.m_fX, mCamera.m_vThird.m_fX, vCamera.m_fX);
    D3DRender::SetVertexShaderConstant(91, mCamera.m_vFirst.m_fY, mCamera.m_vSecond.m_fY, mCamera.m_vThird.m_fY, vCamera.m_fY);
    D3DRender::SetVertexShaderConstant(90, mCamera.m_vFirst.m_fZ, mCamera.m_vSecond.m_fZ, mCamera.m_vThird.m_fZ, vCamera.m_fZ);
    D3DRender::SetVertexShaderConstant(89, 0.0f, 0.0f, 0.0f, 1.0f);

    VertexProgram::EnableCache(true);
    VertexProgram::EnableNullShader();
    DoFog();
    D3DRender::Enable(Aurora::ENABLE_BLEND);
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    D3DRender::Disable(Aurora::ENABLE_STENCIL_TEST);
    Homogenize(Vector(0.0f, 0.0f, 0.0f), 1.0f);
    D3DRender::SetDepthMask(TRUE);
}
// PC 0x005E77D0
void Scene::UnSetupRenderInvariants()
{
    TextureController::externalspeed = 1.0f;
    D3DRender::Disable(Aurora::ENABLE_STENCIL_TEST);
    D3DRender::Disable(Aurora::ENABLE_LIGHTING);
    D3DRender::Enable(Aurora::ENABLE_DEPTH_TEST);
    D3DRender::Disable(Aurora::ENABLE_FOG);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_NORMAL);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_VERTEX);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_COLOR);
    D3DRender::ResetTextureStages();
    D3DRender::SetActiveTexture(0);
    D3DRender::Enable(Aurora::ENABLE_TEXTURE_2D);
    D3DRender::SetMipMapLODBias(0, 0.0f);
    g_emitterbucket.m_nCount = 0;
    PartEmitter::ClearDeadPool();
}
// PC 0x005E7960
Vector Scene::GetWindVector(Vector vPosition, float fRadius)
{
    return m_pWindManager->GetGlobalWind(vPosition, fRadius);
}
// PC 0x005E7990
int Gob::AttachToScene(CAurScene* pScene, int nFlags)
{
    SetScene((Scene*)pScene, 1, nFlags);
    return 1;
}
// PC 0x005E79B0
float CAurRenderOptions::GetGrassBinSizeDefault()
{
    return 12.6f;
}
// PC 0x005E79C0
void CAurRenderOptions::SetGrassBinSize(float fSize)
{
    g_fGrassBinSize = fSize;
}
// PC 0x005E79D0
int Scene::EnableVisibilityGraph()
{
    m_pSceneManager->SetNodeCullingEnabled(true);
    return m_pCurrentRoom != 0;
}
// PC 0x005E79F0
void Scene::DisableVisibilityGraph()
{
    m_pSceneManager->SetNodeCullingEnabled(false);
}
// PC 0x005E7A00
int Scene::GetIgnoreVisibilityGraph()
{
    return !m_pSceneManager->GetNodeCullingEnabled();
}
// PC 0x005E7A20
int Scene::GetNumRooms()
{
    return m_lstRooms.m_nCount;
}
// PC 0x005E7A30
void Scene::SetCurrentRoom(CAurRoom* pRoom)
{
    m_pCurrentRoom = pRoom;
}
// PC 0x005E7A40
int Scene::SpawnRooms(char* sName)
{
    void* pLayout = AurResGet(sName, ".lyt", 0, true);
    int nRoomCount;
    int nTrackCount;
    char sObjectName[128];
    char* sLine;

    if (pLayout == 0)
    {
        return 0;
    }

    nRoomCount = 0;
    nTrackCount = 0;
    Vector vPosition;
    for (sLine = AurResGetNextLine(); sLine != 0; sLine = AurResGetNextLine())
    {
        while (*sLine == ' ' || *sLine == '\t')
        {
            sLine++;
        }

        if (nRoomCount > 0)
        {
            sscanf(sLine, "%s %f%f%f", sObjectName, &vPosition.m_fX,
                   &vPosition.m_fY, &vPosition.m_fZ);
            SpawnRoom(sObjectName, vPosition, Quaternion());
            nRoomCount--;
        }

        if (_stricmp("roomcount", firstword(sLine)) == 0)
        {
            Parse(sLine + 9, nRoomCount);
        }

        if (nTrackCount > 0)
        {
            CAurObject* pObject;

            sscanf(sLine, "%s %f%f%f", sObjectName, &vPosition.m_fX,
                   &vPosition.m_fY, &vPosition.m_fZ);
            pObject = NewCAurObject(sObjectName, sObjectName, 0, 0, 0);
            if (pObject != 0)
            {
                pObject->AttachToScene(this, 3);
                pObject->SetPosition(vPosition);
            }
            nTrackCount--;
        }

        if (_stricmp("trackcount", firstword(sLine)) == 0)
        {
            Parse(sLine + 10, nTrackCount);
        }
    }

    AurResFree(pLayout, 0);
    LoadVisibility(sName);
    return m_lstRooms.m_nCount;
}
//
// PC 0x005E7C40
void RegisterStaticMaterials(PartTriMesh* pTriMesh)
{
    CBaseMaterial* pMaterial = pTriMesh->m_pLocalMaterial ? pTriMesh->m_pLocalMaterial :
                               ((MdlNodeTriMesh*)pTriMesh->m_pNode)->m_pNodeMaterial;
    if (pMaterial)
    {
        if (pMaterial->m_pTexture0 && pMaterial->m_pTexture0->IsDynamic())
        {
            pMaterial->m_pTexture0->SetIsDynamic(false);
        }
        if (pMaterial->m_pTexture1 && pMaterial->m_pTexture1->IsDynamic())
        {
            pMaterial->m_pTexture1->SetIsDynamic(false);
        }
        if (pMaterial->m_pTexture2 && pMaterial->m_pTexture2->IsDynamic())
        {
            pMaterial->m_pTexture2->SetIsDynamic(false);
        }
        if (pMaterial->m_pTexture3 && pMaterial->m_pTexture3->IsDynamic())
        {
            pMaterial->m_pTexture3->SetIsDynamic(false);
        }
    }
    if (pTriMesh->m_pTexture1 && pTriMesh->m_pTexture1->IsDynamic())
    {
        pTriMesh->m_pTexture1->SetIsDynamic(false);
    }
}
// PC 0x005E7CF0
int CAurRoom::RoomGobCount()
{
    return m_lstShadowedGobs.m_nCount + m_lstNonShadowedGobs.m_nCount;
}
// PC 0x005E7D00
bool IsNonShadowedRoomGobName(char* sGobName, char* sModelName)
{
    int nLength = strlen(sModelName);

    if (strlen(sGobName) <= (unsigned int)nLength)
    {
        return false;
    }
    return tolower(sGobName[nLength]) == 'a';
}
// PC 0x005E7D50
bool IsShadowedRoomGobName(char* sGobName, char* sModelName)
{
    int nLength = strlen(sModelName);

    if (strlen(sGobName) <= (unsigned int)nLength)
    {
        return false;
    }
    return tolower(sGobName[nLength]) == 'b';
}
// PC 0x005E7DA0
bool Gob::IsNonShadowedRoomGob()
{
    return m_pModel->m_Classification.m_bAllRooms && IsNonShadowedRoomGobName(m_sName, m_pModel->m_sName);
}
// PC 0x005E7DD0
bool Gob::IsShadowedRoomGob()
{
    return m_pModel->m_Classification.m_bAllRooms && IsShadowedRoomGobName(m_sName, m_pModel->m_sName);
}
// PC 0x005E7E00
void Scene::LoadRoomAsynch(CAurRoom* pRoom)
{
    char sName[64];

    if (pRoom->m_nLoadState != CAurRoom::ROOM_UNLOADED || !m_bAllowRoomLoading)
    {
        return;
    }

    char* sRoomName = pRoom->m_sName;
    if (sRoomName != 0 && _stricmp(sRoomName, "NULL") != 0 &&
        pRoom->m_sName[strlen(pRoom->m_sName) - 1] != '_')
    {
        sprintf(sName, "%s-a", sRoomName);
        if (!AurAddResourceImageFile(sName, 1))
        {
            pRoom->m_nLoadState = CAurRoom::ROOM_UNLOADED;
            return;
        }
        pRoom->m_nLoadState = CAurRoom::ROOM_LOADING;
        if (pRoom->m_pLoadedCallback != 0)
        {
            (pRoom->*pRoom->m_pLoadedCallback)(pRoom);
        }
    }
}
// PC 0x005E7ED0
void Scene::SetNeedRoomType(RoomAdjacencyType nType, bool bNeed)
{
    unsigned int nMask = 1 << nType;

    if (bNeed)
    {
        m_nNeedRoomTypes |= nMask;
    }
    else
    {
        m_nNeedRoomTypes &= ~nMask;
    }
}
// PC 0x005E7F00
bool Scene::GetNeedRoomType(RoomAdjacencyType nType) const
{
    return (m_nNeedRoomTypes & (1 << nType)) != 0 ? true : false;
}
// PC 0x005E7F20
void Scene::SetObjectScale(CAurObject* pObject, float fScale)
{
    pObject->SetObjectScale(fScale, true);
}
// PC 0x005E7F40
unsigned char Scene::SetGeomFadeProperties(int nFade)
{
    if (nFade != ENABLE_FADE && nFade != DISABLE_FADE && nFade != ALWAYS_FADE)
    {
        return 0;
    }
    geomFadeEnabled = nFade;
    return 1;
}
// PC 0x005E7F70
float Scene::GetObjectScale(CAurObject* pObject)
{
    return ((Gob*)pObject)->m_fScale;
}
// PC 0x005E7F80
void RenderOptions::SetBrightenEnabled(bool bEnabled)
{
    m_bBrightenEnabled = bEnabled;
}
// PC 0x005E7F90
bool RenderOptions::GetBrightenEnabled()
{
    return m_bBrightenEnabled;
}
// PC 0x005E7FB0
void RenderOptions::SetFilmNoiseTexture(const char* sTexture)
{
    if (m_pScene->m_pFilmNoiseTexture != 0)
    {
        AurTextureRelease(m_pScene->m_pFilmNoiseTexture);
        m_pScene->m_pFilmNoiseTexture = 0;
    }
    m_pScene->m_pFilmNoiseTexture = AurTextureGet((char*)sTexture);
}
// PC 0x005E7FF0
const char* RenderOptions::GetFilmNoiseTexture() const
{
    return m_pScene->m_pFilmNoiseTexture->GetName();
}
//
// PC 0x005E8050
Scene* FindScene(char* sName)
{
    for (int i = 0; i < Scenes.m_nCount; i++)
    {
        if (_stricmp(sName, Scenes[i]->m_sName) == 0)
        {
            return Scenes[i];
        }
    }
    return 0;
}
// PC 0x005E80A0
CAurObject* Scene::GetObjectA(char* sName)
{
    for (int i = 0; i < NUM_OBJECT_LISTS; i++)
    {
        for (int j = 0; j < m_alstObjects[i].m_nCount; j++)
        {
            if (_stricmp(sName, m_alstObjects[i][j]->m_sName) == 0)
            {
                return m_alstObjects[i][j];
            }
        }
    }
    return 0;
}

static inline bool HitCheckAllowed(Gob* pGob, CHitInfo* pHitInfo)
{
    Model* pModel = pGob->m_pModel;

    if (pModel != 0 && (pModel->m_Classification.m_bEmitterBounds || pGob->GetObjectFlags(4) ||
                        pModel->m_Classification.m_bSceneHitDisabled || pModel->m_Classification.m_bSceneHitExcluded))
    {
        return false;
    }
    if (pHitInfo->m_bIgnoreCutSceneObjects && pModel != 0 && pModel->m_Classification.m_bCharacter)
    {
        return false;
    }
    return !pHitInfo->m_lstHits.Contains(pGob);
}

// PC 0x005E8110
CAurObject* Scene::HitCheckGob(Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pHitInfo)
{
    CAurObject* pHitObject = 0;

    for (int i = 0; i < NUM_OBJECT_LISTS; i++)
    {
        for (int j = 0; j < m_alstObjects[i].m_nCount; j++)
        {
            Gob* pGob = m_alstObjects[i][j];
            if (HitCheckAllowed(pGob, pHitInfo))
            {
                CAurObject* pObject = pGob->HitCheck(vStart, vEnd, &vEnd, pHitInfo);
                if (pObject != 0)
                {
                    pHitObject = pObject;
                }
            }
        }
    }
    if (pHitObject != 0 && pHit != 0)
    {
        *pHit = vEnd;
    }
    return pHitObject;
}
// PC 0x005E8260
CAurObject* Scene::HitCheckVisibleGob(Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pHitInfo)
{
    CAurObject* pHitObject = 0;

    for (int i = 0; i < NUM_RENDERABLE_BUCKETS; i++)
    {
        for (int j = 0; j < g_sortedrenderbuckets[i].m_nCount; j++)
        {
            if (m_alstVisible[i][j] != -2 && g_sortedrenderbuckets[i][j]->ISRIsGob())
            {
                Gob* pGob = (Gob*)g_sortedrenderbuckets[i][j];
                if (HitCheckAllowed(pGob, pHitInfo))
                {
                    CAurObject* pObject = pGob->HitCheck(vStart, vEnd, &vEnd, pHitInfo);
                    if (pObject != 0)
                    {
                        pHitObject = pObject;
                    }
                }
            }
        }
    }
    if (pHitObject != 0 && pHit != 0)
    {
        *pHit = vEnd;
    }
    return pHitObject;
}
//
// PC 0x005E83F0
void ProjectDynamicShadow(Gob* pGob, PartLight* pLight)
{
    CAurObject* pShadowObject = pGob->m_pShadowGraft ? pGob->m_pShadowGraft->m_pObject : 0;
    if (pShadowObject)
    {
        pShadowObject->SetObjectFlags(GOB_FLAG_GATHER_BONES);
        pGob->SetupShadowGraftBones();
    }
    else
    {
        pGob->SetObjectFlags(GOB_FLAG_GATHER_BONES);
    }
    pGob->PartVolumeProject(pGob->m_pRootPart, pLight->m_vWorldPosition, pLight->m_fRadius, Plane());
}
// PC 0x005E84A0
void Scene::DoMeshBuckets()
{
    int i;
    int j;
    for (i = 0; i < g_backgroundbucket.m_nCount; i++)
    {
        PartTriMesh* pTriMesh = g_backgroundbucket[i];
        MdlNodeTriMesh* pNode = pTriMesh->m_pNode->AsMdlNodeTriMesh();
        CBaseMaterial* pMaterial = pTriMesh->m_pLocalMaterial ? pTriMesh->m_pLocalMaterial : pNode->m_pNodeMaterial;
        if (pMaterial)
        {
            pMaterial->BindTexture0();
            pMaterial->SetBlendingMode();
        }
        pTriMesh->Mat();
        pTriMesh->Draw(false);
        pTriMesh->UnMat();
        if (pMaterial)
        {
            pMaterial->UnSetBlendingMode();
        }
    }
    List<int>* pOrdering = AurTextureGetOrdering();
    for (i = 0; i < pOrdering->m_nCount; i++)
    {
        int nTexture = (*pOrdering)[i];
        if (g_meshbuckets[nTexture].m_nCount != 0)
        {
            PartTriMesh* pFirst = g_meshbuckets[nTexture][0];
            MdlNodeTriMesh* pNode = pFirst->m_pNode->AsMdlNodeTriMesh();
            CBaseMaterial* pMaterial = pFirst->m_pLocalMaterial ? pFirst->m_pLocalMaterial : pNode->m_pNodeMaterial;
            if (pMaterial)
            {
                for (j = 0; j < g_meshbuckets[nTexture].m_nCount; j++)
                {
                    PartTriMesh* pTriMesh = g_meshbuckets[nTexture][j];
                    pTriMesh->Mat();
                    pTriMesh->Draw(false);
                    pTriMesh->UnMat();
                }
            }
        }
    }
    for (j = 0; j < g_meshbuckets[0].m_nCount; j++)
    {
        PartTriMesh* pTriMesh = g_meshbuckets[0][j];
        MdlNodeTriMesh* pNode = pTriMesh->m_pNode->AsMdlNodeTriMesh();
        CBaseMaterial* pMaterial = pTriMesh->m_pLocalMaterial ? pTriMesh->m_pLocalMaterial : pNode->m_pNodeMaterial;
        if (pMaterial && j == 0)
        {
            pMaterial->BindTexture0();
        }
        pTriMesh->Mat();
        pTriMesh->Draw(false);
        pTriMesh->UnMat();
    }
}
// PC 0x005E8620
void Scene::DoBinBucket()
{
    D3DRender::SetBlendFunc(Aurora::BLEND_ONE, Aurora::BLEND_ZERO);
    D3DRender::SetAlphaFunc(Aurora::CMP_GREATER, 0.4f);
    CAurTriangleBin::SetupGrassRender();
    for (int i = 0; i < g_binbucket.m_nCount; i++)
    {
        CAurTriangleBin* pBin = g_binbucket[i];
        if (AurGrassMaterialInUse(pBin->m_nGrassInfo))
        {
            pBin->RenderGrassPolys(CurrentCamera->Gob::m_vPosition, this);
        }
    }
    CAurTriangleBin::UnSetupGrassRender();
    D3DRender::SetAlphaFunc(Aurora::CMP_GREATER, alphatest);
}
// PC 0x005E86A0
void Scene::EnableDesignerCutScene(bool bEnable)
{
    for (int i = 0; i < NUM_OBJECT_LISTS; i++)
    {
        for (int j = 0; j < m_alstObjects[i].m_nCount; j++)
        {
            Gob* pGob = m_alstObjects[i][j];
            if (pGob->IsCharacter())
            {
                if (bEnable)
                {
                    pGob->SetObjectFlags(32);
                }
                else
                {
                    pGob->ClearObjectFlags(32);
                }
            }
        }
    }
}
// PC 0x005E8700
void Scene::DoPreRendering(List<int>* pVisible)
{
    int i;

    totalrenderedparticles = 0;
    totalanimatedparticles = 0;
    totaldeferedparticles = 0;

    for (i = 0; i < NUM_RENDERABLE_BUCKETS; i++)
    {
        for (int j = 0; j < g_sortedrenderbuckets[i].m_nCount; j++)
        {
            g_sortedrenderbuckets[i][j]->ISRDoPreRendering(this, DeltaT);
        }
    }

    for (i = 0; i < g_emitterbucket.m_nCount; i++)
    {
        g_emitterbucket[i]->DoPreRendering(this, DeltaT);
    }

    for (i = 0; i < NUM_RENDERABLE_BUCKETS; i++)
    {
        qsort(g_sortedrenderbuckets[i].m_pList, g_sortedrenderbuckets[i].m_nCount,
              sizeof(ISortedRenderable*), SortedRenderableCmp);
    }

    for (i = 0; i < NUM_RENDERABLE_BUCKETS; i++)
    {
        DoVisibilityTests(&g_sortedrenderbuckets[i], pVisible[i]);
    }
}
// PC 0x005E87E0
void Scene::DoBlurBuckets()
{
    numgobs = g_blurbucket.m_nCount;
    for (int i = 0; i < g_blurbucket.m_nCount; i++)
    {
        m_pLightManager->SetupRenderLights(g_blurbucket[i]->m_vPosition, g_blurbucket[i]->m_fReserved1E8, DeltaT, 3, 0, 0);
        g_blurbucket[i]->RenderBlur();
    }
}
// PC 0x005E8850
void Scene::DoPostRendering()
{
    int i;

    for (i = 0; i < NUM_RENDERABLE_BUCKETS; i++)
    {
        for (int j = 0; j < g_sortedrenderbuckets[i].m_nCount; j++)
        {
            g_sortedrenderbuckets[i][j]->ISRDoPostRendering();
        }
    }

    for (i = 0; i < g_emitterbucket.m_nCount; i++)
    {
        g_emitterbucket[i]->DoPostRendering();
    }
}
// PC 0x005E9950
void Scene::DoClothBucket()
{
    bool bAnimating = IsAnimating();
    for (int i = 0; i < g_clothbucket.m_nCount; i++)
    {
        if (bAnimating && !m_bRendered)
        {
            if (g_clothbucket[i]->m_pAurObject->m_fLODDistance < g_fClothLODFar)
            {
                g_clothbucket[i]->AnimateFromBucket(DeltaT);
            }
            else
            {
                Vector vPosition;
                Quaternion qOrientation;
                g_clothbucket[i]->Part::GetWorld(vPosition, qOrientation);
                g_clothbucket[i]->Move(vPosition, qOrientation);
            }
        }
        Gob* pGob = g_clothbucket[i]->m_pAurObject;
        if (pGob)
        {
            D3DXVECTOR4 vRimLightColor(pGob->m_vRimLightColor.m_fX, pGob->m_vRimLightColor.m_fY,
                                       pGob->m_vRimLightColor.m_fZ, 1.0f);
            D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(6, vRimLightColor, 1);
            D3DXVECTOR4 vRimLightPosition(pGob->m_vRimLightPosition.m_fX, pGob->m_vRimLightPosition.m_fY,
                                          pGob->m_vRimLightPosition.m_fZ, 1.0f);
            D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(7, vRimLightPosition, 1);
        }
        g_clothbucket[i]->DrawFromBucket(false);
    }
}
// PC 0x005E9AD0
void Scene::DoEmitterBucket()
{
    D3DRender::cm_dwClearStencil = 0;
    D3DRender::SetStencilMask(255);
    D3DRender::Clear(D3DCLEAR_STENCIL);
    if (enableemitters)
    {
        SortEmitters(g_emitterbucket);
        PartEmitter::StartEmitterLayer();
        for (int i = 0; i < g_emitterbucket.m_nCount; i++)
        {
            g_emitterbucket[i]->RenderFunc();
        }
        PartEmitter::StopEmitterLayer();
    }
}
// PC 0x005E9B90
void Scene::DoTriggerBucket()
{
    D3DRender::Disable(Aurora::ENABLE_BLEND);
    D3DRender::Disable(Aurora::ENABLE_TEXTURE_2D);
    D3DRender::Disable(Aurora::ENABLE_LIGHTING);
    for (int i = 0; i < g_triggerbucket.m_nCount; i++)
    {
        PartTrigger* pTrigger = g_triggerbucket[i];
        if (!pTrigger->m_bHighlighted)
        {
            pTrigger->Draw(false);
        }
    }
    D3DRender::Enable(Aurora::ENABLE_BLEND);
    D3DRender::Enable(Aurora::ENABLE_TEXTURE_2D);
    D3DRender::Enable(Aurora::ENABLE_LIGHTING);
}
// PC 0x005E9D80
void Scene::AnimateCameras(float fTimeStep)
{
    m_bRendered = false;
    currentscene = this;
    for (int i = m_lstCameras.m_nCount; i != 0;)
    {
        i--;
        if (i < m_lstCameras.m_nCount)
        {
            m_lstCameras[i]->Animate(fTimeStep);
        }
    }
    currentscene = 0;
}
// PC 0x005E9DD0
void Scene::Animate(float fTimeStep, bool bCameras)
{
    m_lstAnimatedMeshes.m_nCount = 0;
    if (bCameras)
    {
        AnimateCameras(fTimeStep);
    }
    currentscene = this;
    for (int i = 0; i < NUM_OBJECT_LISTS; i++)
    {
        for (int j = m_alstObjects[i].m_nCount; j != 0;)
        {
            j--;
            if (j < m_alstObjects[i].m_nCount)
            {
                m_alstObjects[i][j]->Animate(fTimeStep);
            }
        }
    }
    currentscene = 0;
}
//
// PC 0x005EAA60
MdlNode* findnode(MdlNode* pNode, char* sName)
{
    if (_stricmp(pNode->TranslateNodeName(), sName) == 0)
    {
        return pNode;
    }

    MdlNode* pFound = 0;
    for (int i = 0; i < pNode->m_lChildren.m_nCount; i++)
    {
        pFound = findnode(pNode->m_lChildren.m_pList[i], sName);
        if (pFound)
        {
            break;
        }
    }
    return pFound;
}
// PC 0x005EADD0
CAurRoom::CAurRoom(char* sName)
{
    strcpy(m_sName, sName);
    m_nLoadState = ROOM_UNLOADED;
    m_pLoadedCallback = 0;
    m_bReservedF2 = 0;
    m_bLocal = 0;
}
// PC 0x005EAE80
CAurRoom::~CAurRoom()
{
    int i;

    for (i = 0; i < m_lstShadowedGobs.m_nCount; i++)
    {
        delete m_lstShadowedGobs[i];
    }
    for (i = 0; i < m_lstNonShadowedGobs.m_nCount; i++)
    {
        delete m_lstNonShadowedGobs[i];
    }
    for (i = 0; i < m_lstAnimatedObjects.m_nCount; i++)
    {
        delete m_lstAnimatedObjects[i];
    }
}
// PC 0x005EAF90
CAurRoom* Scene::FindRoom(char* sName)
{
    for (int i = 0; i < m_lstRooms.m_nCount; i++)
    {
        if (_stricmp(sName, m_lstRooms[i]->m_sName) == 0)
        {
            return m_lstRooms[i];
        }
    }
    return 0;
}
//
// PC 0x005EAFF0
int Scene::SaveVisibility(char* sPath, char* sName)
{
    char sFileName[256];

    if (sPath == 0 || *sPath == 0)
    {
        sPath = ".";
    }

    sprintf(sFileName, "%s/%s.VIS", sPath, sName);
    FILE* pFile = fopen(sFileName, "w");
    if (pFile == 0)
    {
        return pFile != 0;
    }

    for (int i = 0; i < m_lstRooms.m_nCount; i++)
    {
        fprintf(pFile, "%s %d\n", m_lstRooms[i]->m_sName,
                m_lstRooms[i]->m_lstVisibleRooms.m_nCount);
        for (int j = 0; j < m_lstRooms[i]->m_lstVisibleRooms.m_nCount; j++)
        {
            fprintf(pFile, "  %s\n",
                    m_lstRooms[i]->m_lstVisibleRooms[j]->m_sName);
        }
    }

    fclose(pFile);
    return 1;
}
// PC 0x005EB100
CAurRoom* Scene::GetRoom(int nRoom)
{
    if (nRoom < 0 || nRoom >= m_lstRooms.m_nCount)
    {
        return 0;
    }
    return m_lstRooms[nRoom];
}
// PC 0x005EB130
void Scene::SetCurrentRoom(int nRoom)
{
    if (nRoom < 0 || nRoom >= m_lstRooms.m_nCount)
    {
        m_pCurrentRoom = 0;
    }
    else
    {
        m_pCurrentRoom = m_lstRooms[nRoom];
    }
}
// PC 0x005EB160
Gob* CAurRoom::GetRoomGob(int nIndex)
{
    if (nIndex < m_lstNonShadowedGobs.m_nCount)
    {
        return m_lstNonShadowedGobs[nIndex];
    }
    return m_lstShadowedGobs[nIndex - m_lstNonShadowedGobs.m_nCount];
}
// PC 0x005EB190
bool AurSetGlobalWind(Vector vWind)
{
    Scene* pScene = FindScene("mainscene");

    if (pScene == 0)
    {
        pScene = FindScene("scene");
    }
    if (pScene != 0)
    {
        Vector vGlobalWind = vWind;

        pScene->m_pWindManager->SetGlobalWind(vGlobalWind);
        return true;
    }
    return false;
}
// PC 0x005EB1F0
Vector AurGetGlobalWind()
{
    Scene* pScene = currentscene;

    if (pScene == 0)
    {
        pScene = FindScene("mainscene");
    }
    if (pScene == 0)
    {
        pScene = FindScene("scene");
    }
    if (pScene != 0)
    {
        return pScene->m_pWindManager->GetBaseWind();
    }
    return Vector(-1.0f, -1.0f, -1.0f);
}
// PC 0x005EB260
bool AurSetGlobalWindVariation(float fMaximumDeviation, float fVariation)
{
    Scene* pScene = FindScene("mainscene");

    if (pScene == 0)
    {
        pScene = FindScene("scene");
    }
    if (pScene != 0)
    {
        pScene->m_pWindManager->SetMaximumDeviation(fMaximumDeviation * 0.017453292f, fVariation * 0.017453292f);
        return true;
    }
    return false;
}
// PC 0x005EB2C0
Vector AurGetGlobalWindVariation()
{
    Scene* pScene = currentscene;

    if (pScene == 0)
    {
        pScene = FindScene("mainscene");
    }
    if (pScene == 0)
    {
        pScene = FindScene("scene");
    }
    if (pScene != 0)
    {
        return Vector(pScene->m_pWindManager->m_fMaximumDeviation,
                      pScene->m_pWindManager->m_fMaximumDeviationVariation, 0.0f);
    }
    return Vector(-1.0f, -1.0f, -1.0f);
}
// PC 0x005EB320
bool AurSetGlobalWindNoiseInterval(float fInterval)
{
    Scene* pScene = currentscene;

    if (pScene == 0)
    {
        pScene = FindScene("mainscene");
    }
    if (pScene == 0)
    {
        pScene = FindScene("scene");
    }
    if (pScene)
    {
        pScene->m_pWindManager->m_fNoiseInterval = fInterval;
        return true;
    }
    return false;
}
// PC 0x005EB370
bool AurSetGlobalWindGustMax(float fGustMax)
{
    Scene* pScene = currentscene;

    if (pScene == 0)
    {
        pScene = FindScene("mainscene");
    }
    if (pScene == 0)
    {
        pScene = FindScene("scene");
    }
    if (pScene)
    {
        pScene->m_pWindManager->SetGustInterval(fGustMax);
        return true;
    }
    return false;
}
// PC 0x005EB3C0
void Scene::SetSceneSpeed(float fSpeed, int nChannel, bool bImmediate)
{
    int i;

    if (nChannel & 2)
    {
        SetEnvironmentSpeed(fSpeed);
    }
    if (nChannel & 1)
    {
        m_fSceneSpeed = fSpeed;
        if (bImmediate)
        {
            for (i = 0; i < gobs.m_nCount; i++)
            {
                Gob* pGob = gobs[i];
                if (pGob->m_pScene == this || pGob->m_pScene == 0)
                {
                    pGob->SetBaseAnimationSpeed(fSpeed, false);
                }
            }
        }
        else
        {
            for (i = 0; i < NUM_OBJECT_LISTS; i++)
            {
                for (int j = 0; j < m_alstObjects[i].m_nCount; j++)
                {
                    m_alstObjects[i][j]->SetBaseAnimationSpeed(fSpeed, false);
                }
            }
        }
    }
}
//
// PC 0x005EB470
void Scene::MultiplySceneSpeed(float fMultiplier, int nChannels, bool bAllGobs)
{
    if (nChannels & SCENE_SPEED_ENVIRONMENT)
    {
        SetEnvironmentSpeed(GetEnvironmentSpeed() * fMultiplier);
    }

    if (nChannels & SCENE_SPEED_OBJECTS)
    {
        m_fSceneSpeed *= fMultiplier;

        if (bAllGobs)
        {
            for (int i = 0; i < gobs.m_nCount; i++)
            {
                Gob* pGob = gobs[i];
                if (pGob->m_pScene == this || pGob->m_pScene == 0)
                {
                    pGob->SetBaseAnimationSpeed(pGob->GetBaseAnimationSpeed() * fMultiplier, false);
                }
            }
        }
        else
        {
            for (int nList = 0; nList < NUM_OBJECT_LISTS; nList++)
            {
                for (int i = 0; i < m_alstObjects[nList].m_nCount; i++)
                {
                    Gob* pGob = m_alstObjects[nList][i];
                    pGob->SetBaseAnimationSpeed(pGob->GetBaseAnimationSpeed() * fMultiplier, false);
                }
            }
        }
    }
}
// PC 0x005EB580
int CAurRoom::PlayAnimation(char* sAnimation, float fSpeed, int nFlags, float fBlend, float fStart)
{
    bool bPlayed = true;
    int i;

    for (i = 0; i < m_lstNonShadowedGobs.m_nCount; i++)
    {
        int nResult = m_lstNonShadowedGobs[i]->PlayAnimation(sAnimation, fSpeed, nFlags, fBlend, fStart, 0);
        bPlayed = bPlayed && nResult != 0;
    }
    for (i = 0; i < m_lstShadowedGobs.m_nCount; i++)
    {
        int nResult = m_lstShadowedGobs[i]->PlayAnimation(sAnimation, fSpeed, nFlags, fBlend, fStart, 0);
        bPlayed = bPlayed && nResult != 0;
    }
    return bPlayed ? 1 : 0;
}
//
// PC 0x005EB640
CAurObject* Scene::GetClosestVisibleObjectToObject(CAurObject* pObject)
{
    Gob* pClosest = 0;
    float fClosest = -1.0f;
    bool bFirst = true;
    Vector vPosition = pObject->GetPosition();
    for (int i = 0; i < NUM_OBJECT_LISTS; i++)
    {
        for (int j = 0; j < m_alstObjects[i].m_nCount; j++)
        {
            Gob* pGob = m_alstObjects[i][j];
            if (pGob->m_pModel != 0 && pGob->AsCamera() == 0 && pGob != &m_FocusGob)
            {
                if (!pGob->IsAllRooms() && !(char)pGob->m_pModel->m_Classification.m_bNoSceneAmbient)
                {
                    Vector vDelta;
                    vDelta = pGob->m_vPosition - vPosition;
                    float fDistance = vDelta.m_fX * vDelta.m_fX + vDelta.m_fY * vDelta.m_fY + vDelta.m_fZ * vDelta.m_fZ;
                    if (bFirst || fDistance < fClosest)
                    {
                        fClosest = fDistance;
                        bFirst = false;
                        pClosest = pGob;
                    }
                }
            }
        }
    }
    return pClosest;
}
// PC 0x005EB7F0
void Scene::ChildAdd(Gob* pGob, int nList, int nFlags)
{
    if (pGob->m_pModel != 0)
    {
        m_pSceneManager->AddGob(pGob);
    }

    m_alstObjects[nList].Add(pGob);

    if (pGob->AsCamera() != 0)
    {
        m_lstCameras.Add(pGob);
    }
    else if (nFlags & 1)
    {
        pGob->SetBaseAnimationSpeed(m_fSceneSpeed, true);
    }
}
// PC 0x005EB8B0
void Scene::ChildRemove(Gob* pGob)
{
    if (pGob->m_pModel != 0)
    {
        m_pSceneManager->RemoveGob(pGob);
    }

    for (int nList = 0; nList < NUM_OBJECT_LISTS; nList++)
    {
        int nIndex = m_alstObjects[nList].IndexOf(pGob);
        if (nIndex != -1)
        {
            m_alstObjects[nList].DelIndex(nIndex);
            break;
        }
    }

    if (pGob->AsCamera() != 0)
    {
        m_lstCameras.Remove(pGob);
    }
}
// PC 0x005EB980
void Scene::DoVisibilityTests(List<ISortedRenderable*>* pRenderables, List<int>& lstVisible)
{
    if (pRenderables != 0)
    {
        lstVisible.SetSize(pRenderables->m_nCount);
        for (int i = 0; i < pRenderables->m_nCount; i++)
        {
            lstVisible[i] = -1;
        }
    }
}
//
// PC 0x005EBDA0
CAurRenderOptions* Scene::GetRenderOptions()
{
    return &m_RenderOptions;
}
// PC 0x005EBDE0
unsigned int MultipleSingleEmitterContainer::GetMemoryMarker()
{
    unsigned int nMarker = 0;

    for (int i = 0; i < m_lstEmitters.m_nCount; i++)
    {
        if ((unsigned int)m_lstEmitters[i] > nMarker)
        {
            nMarker = (unsigned int)m_lstEmitters[i];
        }
    }
    return nMarker;
}
// PC 0x005EBE90
void GobEmitterContainer::AddEmitter(PartEmitter* pEmitter)
{
    m_lstEmitters.Add(pEmitter);
}
// PC 0x005EBED0
const Vector& GobEmitterContainer::GetPosition() const
{
    if (!m_bPositionValid)
    {
        Vector vMinimum;
        Vector vMaximum;

        m_pGob->GetLooseBoundingBox(vMinimum, vMaximum);
        ((GobEmitterContainer*)this)->m_vPosition = (vMinimum + vMaximum) / 2.0f;
        ((GobEmitterContainer*)this)->m_bPositionValid = true;
    }
    return m_vPosition;
}
// PC 0x005EBF80
void GobEmitterContainer::SortInternal()
{
    qsort(m_lstEmitters.m_pList, m_lstEmitters.m_nCount, sizeof(PartEmitter*), GobEmitterCompare);
}
// PC 0x005ECEB0
void Scene::UpdateEmitters()
{
    List<PartEmitter*> lstEmitters;
    m_pSceneManager->GetAllEmitters(lstEmitters);
    for (int i = 0; i < lstEmitters.m_nCount; i++)
    {
        PartEmitter* pEmitter = lstEmitters[i];
        for (int j = 0; j < 100; j++)
        {
            pEmitter->AnimateParticles(0.1f);
        }
    }
}
// PC 0x005ECF60
void Scene::RunOneTimeInitializations()
{
    UpdateEmitters();
}
// PC 0x005ED8C0
void Scene::ClearWalkability()
{
    for (int i = 0; i < m_lstRooms.m_nCount; i++)
    {
        m_lstRooms[i]->m_lstWalkableRooms.allocate(0);
    }
}
// PC 0x005ED950
void Scene::ClearVisibility()
{
    for (int i = 0; i < m_lstRooms.m_nCount; i++)
    {
        m_lstRooms[i]->m_lstVisibleRooms.allocate(0);
    }
}
// PC 0x005EDBC0
static void DeleteRoomParts(Scene* pScene, CAurRoom* pRoom)
{
    int i;
    for (i = 0; i < pRoom->m_lstTriMeshes.m_nCount; i++)
    {
        if (pRoom->m_lstTriMeshes[i]->m_pAurObject == 0)
        {
            delete pRoom->m_lstTriMeshes[i];
        }
    }
    for (i = 0; i < pRoom->m_lstLights.m_nCount; i++)
    {
        if (pRoom->m_lstLights[i]->m_pAurObject == 0)
        {
            pScene->m_pLightManager->RemoveLight(pRoom->m_lstLights[i], 0);
            delete pRoom->m_lstLights[i];
        }
    }
    for (i = 0; i < pRoom->m_lstEmitters.m_nCount; i++)
    {
        if (pRoom->m_lstEmitters[i]->m_pAurObject == 0)
        {
            delete pRoom->m_lstEmitters[i];
        }
    }
    for (i = 0; i < pRoom->m_lstCloths.m_nCount; i++)
    {
        if (pRoom->m_lstEmitters[i]->m_pAurObject == 0)
        {
            delete pRoom->m_lstCloths[i];
        }
    }
    for (i = 0; i < pRoom->m_lstBins.m_nCount; i++)
    {
        delete pRoom->m_lstBins[i];
    }
    delete pRoom->m_pWalkMesh;
    pRoom->m_lstTriMeshes.m_nCount = 0;
    pRoom->m_lstEmitters.m_nCount = 0;
    pRoom->m_lstLights.m_nCount = 0;
    pRoom->m_lstCloths.m_nCount = 0;
    pRoom->m_lstBins.m_nCount = 0;
    pRoom->m_pWalkMesh = 0;

    for (i = 0; i < pRoom->m_lstNonShadowedGobs.m_nCount; i++)
    {
        delete pRoom->m_lstNonShadowedGobs[i];
    }
    for (i = 0; i < pRoom->m_lstShadowedGobs.m_nCount; i++)
    {
        delete pRoom->m_lstShadowedGobs[i];
    }
    pRoom->m_lstNonShadowedGobs.allocate(0);
    pRoom->m_lstShadowedGobs.allocate(0);
    for (i = 0; i < pRoom->m_lstAnimatedObjects.m_nCount; i++)
    {
        delete pRoom->m_lstAnimatedObjects[i];
    }
    pRoom->m_lstAnimatedObjects.allocate(0);
}
// PC 0x005EDE00
CAurRoom* Scene::SpawnRoom(char* sName, const Vector& vPosition,
                           const Quaternion& qOrientation)
{
    CAurRoom* pRoom = new CAurRoom(sName);
    pRoom->m_vPosition = vPosition;
    pRoom->m_qOrientation = qOrientation;
    m_lstRooms.Add(pRoom);
    return pRoom;
}
// PC 0x005EF110
void Scene::SetFog(int bFog)
{
    m_bFog = bFog;
}
// PC 0x005EF120
Vector Scene::GetFogColor()
{
    return m_vFogColor;
}
// PC 0x005EF150
void Scene::SetFogColor(const Vector& vColor)
{
    m_vFogColor = vColor;
}
// PC 0x005EF170
void Scene::GetFogRange(float& fNear, float& fFar)
{
    fNear = m_fFogNear;
    fFar = m_fFogFar;
}
// PC 0x005EF190
void Scene::SetFogRange(float fNear, float fFar)
{
    m_fFogNear = fNear;
    m_fFogFar = fFar;
}
// PC 0x005EF1B0
void Scene::SetSceneFocus(Vector vFocus)
{
    m_vSceneFocus = vFocus;
}
// PC 0x005EF1D0
bool Scene::IsGeomFadeEnabled()
{
    return geomFadeEnabled == ENABLE_FADE ? true : false;
}
// PC 0x005EF1E0
int Scene::GetObjectCount()
{
    return m_alstObjects[0].m_nCount + m_alstObjects[1].m_nCount;
}
// PC 0x005EF1F0
void Scene::AddObject(CAurObject* pObject)
{
    ChildAdd((Gob*)pObject, 1, 3);
}
// PC 0x005EF210
void Scene::AllowRoomLoading(bool bAllow)
{
    m_bAllowRoomLoading = bAllow;
}
// PC 0x005EF220
void Scene::GetOceanWaveHeights(float& f0, float& f1, float& f2, float& f3)
{
    f0 = m_afOceanWaveHeights[0];
    f1 = m_afOceanWaveHeights[1];
    f2 = m_afOceanWaveHeights[2];
    f3 = m_afOceanWaveHeights[3];
}
// PC 0x005EF260
void Scene::GetOceanWaveOffsets(float& f0, float& f1, float& f2, float& f3)
{
    f0 = m_afOceanWaveOffsets[0];
    f1 = m_afOceanWaveOffsets[1];
    f2 = m_afOceanWaveOffsets[2];
    f3 = m_afOceanWaveOffsets[3];
}
// PC 0x005EF2A0
void Scene::GetOceanWaveFreqs(float& f0, float& f1, float& f2, float& f3)
{
    f0 = m_afOceanWaveFreqs[0];
    f1 = m_afOceanWaveFreqs[1];
    f2 = m_afOceanWaveFreqs[2];
    f3 = m_afOceanWaveFreqs[3];
}
// PC 0x005EF2E0
void Scene::GetOceanWaveDirX(float& f0, float& f1, float& f2, float& f3)
{
    f0 = m_afOceanWaveDirX[0];
    f1 = m_afOceanWaveDirX[1];
    f2 = m_afOceanWaveDirX[2];
    f3 = m_afOceanWaveDirX[3];
}
// PC 0x005EF320
void Scene::GetOceanWaveDirY(float& f0, float& f1, float& f2, float& f3)
{
    f0 = m_afOceanWaveDirY[0];
    f1 = m_afOceanWaveDirY[1];
    f2 = m_afOceanWaveDirY[2];
    f3 = m_afOceanWaveDirY[3];
}
// PC 0x005EF360
void Scene::GetOceanClip(float& fNear, float& fFar)
{
    fNear = m_fOceanClipNear;
    fFar = m_fOceanClipFar;
}
// PC 0x005EF380
float Scene::GetOceanPlaneHeight()
{
    return m_fOceanPlaneHeight;
}
// PC 0x005EF390
float Scene::GetOceanFresnel()
{
    return m_fOceanFresnel;
}
// PC 0x005EF3A0
float Scene::GetOceanTiling()
{
    return m_fOceanTiling;
}
// PC 0x005EF3B0
void Scene::GetOceanBounds(Vector* pMinimum, Vector* pMaximum)
{
    if (pMinimum != 0)
    {
        *pMinimum = m_vOceanMinimum;
    }
    if (pMaximum != 0)
    {
        *pMaximum = m_vOceanMaximum;
    }
}
// PC 0x005EF400
void Scene::SetOceanWaveHeights(float f0, float f1, float f2, float f3)
{
    m_afOceanWaveHeights[0] = f0;
    m_afOceanWaveHeights[1] = f1;
    m_afOceanWaveHeights[2] = f2;
    m_afOceanWaveHeights[3] = f3;
}
// PC 0x005EF430
void Scene::SetOceanWaveOffsets(float f0, float f1, float f2, float f3)
{
    m_afOceanWaveOffsets[0] = f0;
    m_afOceanWaveOffsets[1] = f1;
    m_afOceanWaveOffsets[2] = f2;
    m_afOceanWaveOffsets[3] = f3;
}
// PC 0x005EF460
void Scene::SetOceanWaveFreqs(float f0, float f1, float f2, float f3)
{
    m_afOceanWaveFreqs[0] = f0;
    m_afOceanWaveFreqs[1] = f1;
    m_afOceanWaveFreqs[2] = f2;
    m_afOceanWaveFreqs[3] = f3;
}
// PC 0x005EF490
void Scene::SetOceanWaveDirX(float f0, float f1, float f2, float f3)
{
    m_afOceanWaveDirX[0] = f0;
    m_afOceanWaveDirX[1] = f1;
    m_afOceanWaveDirX[2] = f2;
    m_afOceanWaveDirX[3] = f3;
}
// PC 0x005EF4C0
void Scene::SetOceanWaveDirY(float f0, float f1, float f2, float f3)
{
    m_afOceanWaveDirY[0] = f0;
    m_afOceanWaveDirY[1] = f1;
    m_afOceanWaveDirY[2] = f2;
    m_afOceanWaveDirY[3] = f3;
}
// PC 0x005EF4F0
void Scene::SetOceanClip(float fNear, float fFar)
{
    m_fOceanClipNear = fNear;
    m_fOceanClipFar = fFar;
}
// PC 0x005EF510
void Scene::SetOceanPlaneHeight(float fHeight)
{
    m_fOceanPlaneHeight = fHeight;
}
// PC 0x005EF520
void Scene::SetOceanFresnel(float fFresnel)
{
    m_fOceanFresnel = fFresnel;
}
// PC 0x005EF530
void Scene::SetOceanTiling(float fTiling)
{
    m_fOceanTiling = fTiling;
}
// PC 0x005EF540
void Scene::SetOceanBounds(const Vector& vMinimum, const Vector& vMaximum)
{
    m_vOceanMinimum = vMinimum;
    m_vOceanMaximum = vMaximum;
}
// PC 0x005EF580
float Scene::GetSceneSpeed()
{
    return m_fSceneSpeed;
}
// PC 0x005EF590
void Scene::SetEnvironmentSpeed(float fSpeed)
{
    m_fEnvironmentSpeed = fSpeed;
}
// PC 0x005EF5A0
float Scene::GetEnvironmentSpeed()
{
    return m_fEnvironmentSpeed;
}
// PC 0x005EF5B0
void Scene::SetOceanMaterial(CBaseMaterial* pMaterial)
{
    if (m_pOceanMaterial != 0)
    {
        delete m_pOceanMaterial;
    }
    m_pOceanMaterial = pMaterial;
}
// PC 0x005EF5F0
CAurScene* NewCAurScene(char* sName)
{
    return new Scene(sName);
}
// PC 0x005EF650
void Scene::UnloadRoom(CAurRoom* pRoom)
{
    if (pRoom->m_nLoadState == CAurRoom::ROOM_UNLOADED || pRoom->m_bReservedF2)
    {
        return;
    }

    pRoom->m_nLoadState = CAurRoom::ROOM_UNLOADED;
    if (pRoom->m_pLoadedCallback != 0)
    {
        (pRoom->*pRoom->m_pLoadedCallback)(pRoom);
    }
    DeleteRoomParts(this, pRoom);

    Model* pModel = BinaryFindModel(pRoom->m_sName);
    if (pModel == 0 || pModel->DelRef(0) == 0)
    {
        char sName[64];
        sprintf(sName, "%s-a", pRoom->m_sName);
        AurRemoveResourceImageFile(sName);
    }
}
//
// PC 0x005EFB10
void CHitInfo::ClearOutput()
{
    Vector vZero;

    m_nOutputFlags = 0;
    m_pOutputObject = 0;
    m_vOutputNormal = vZero;
    m_vOutputPosition = vZero;
    m_vOutputVector = vZero;
    m_nOutputMaterial = 0;
    m_sOutputPartName = 0;
    m_pOutputHitData = 0;
    m_pOutputRoom = 0;
    m_nOutputType = -1;
}
// PC 0x005EFBB0
void CHitInfo::Reset(int nType, int nFlags)
{
    m_nType = nType;
    m_nFlags = nFlags;
    m_lstHits.m_nCount = 0;
    m_nResult = 0;
    m_bIgnoreCutSceneObjects = 0;
    m_bIgnoreCharacters = 0;
    m_bIgnoreFaded = 1;
    m_bUseIgnoreHitCheck = 0;
    m_bSkipStatic = 0;
    m_bVisibleObjectsOnly = 0;
    m_bReservedA7 = 1;
    m_bHitEmitterBounds = 1;
    m_bReservedA8 = 0;
    m_bReservedA9 = 0;
    ClearOutput();
    ClearMaterialRequirements();
}
// PC 0x005EFC20
int Scene::HitCheck(Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pHitInfo)
{
    CAurObject* pObject = 0;

    if (pHitInfo == 0)
    {
        pHitInfo = &DefaultHitInfo;
        pHitInfo->Reset(0, 0);
    }

    if (!pHitInfo->m_bSkipStatic)
    {
        SceneNode* pNode;
        Vector vHit;

        if (m_pSceneManager->StaticGeometryHitCheck(vStart, vEnd, &pNode, &vHit, *pHitInfo))
        {
            pHitInfo->m_vOutputPosition = vHit;
            pHitInfo->m_nOutputFlags = CHitInfo::HIT_STATIC;
            if (pHit != 0)
            {
                *pHit = vHit;
            }
            pHitInfo->m_pOutputRoom = (CAurRoom*)pNode;
        }
    }

    if (pHitInfo->m_nType == 0)
    {
        if (pHitInfo->m_bVisibleObjectsOnly)
        {
            pObject = HitCheckVisibleGob(vStart, vEnd, &vEnd, pHitInfo);
        }
        else
        {
            pObject = HitCheckGob(vStart, vEnd, &vEnd, pHitInfo);
        }
        if (pObject != 0)
        {
            pHitInfo->m_vOutputPosition = vEnd;
            pHitInfo->m_nOutputFlags = CHitInfo::HIT_GOB;
            if (pHit != 0)
            {
                *pHit = vEnd;
            }
        }
    }

    pHitInfo->m_pOutputObject = pObject;
    return pHitInfo->m_nOutputFlags;
}
//
// PC 0x005F0E00
int Scene::LoadVisibility(char* sName)
{
    bool bAdjacent = false;
    int nVisibleRooms;
    char sRoomName[64];
    char sVisibleRoomName[64];

    ClearVisibility();
    ClearWalkability();

    void* pVisibility = AurResGet(sName, ".vis", 0, true);
    if (pVisibility == 0)
    {
        return 0;
    }

    for (char* sLine = AurResGetNextLine(); sLine != 0; sLine = AurResGetNextLine())
    {
        sRoomName[0] = 0;
        nVisibleRooms = 0;
        sscanf(sLine, "%s%d", sRoomName, &nVisibleRooms);
        if (_stricmp(sRoomName, "[adjacent]") == 0)
        {
            bAdjacent = true;
        }

        CAurRoom* pRoom = FindRoom(sRoomName);
        if (pRoom != 0 && nVisibleRooms != 0)
        {
            for (int i = 0; i < nVisibleRooms; i++)
            {
                sVisibleRoomName[0] = 0;
                sLine = AurResGetNextLine();
                sscanf(sLine, "%s", sVisibleRoomName);
                CAurRoom* pVisibleRoom = FindRoom(sVisibleRoomName);
                if (pVisibleRoom != 0)
                {
                    TightList<CAurRoom*>& lstRooms = bAdjacent ? pRoom->m_lstWalkableRooms
                                                               : pRoom->m_lstVisibleRooms;
                    lstRooms.AddUnique(pVisibleRoom);
                }
            }
        }
    }

    AurResFree(pVisibility, 0);
    return 1;
}
// PC 0x005F1110
CHitInfo::CHitInfo(int nType, int nFlags)
{
    Reset(nType, nFlags);
}

List<Scene*> Scenes;
CHitInfo DefaultHitInfo(0, 0);
// PC 0x005F1E10
void InitGrassBins(Vector vMin, Vector vMax,
                   List<List<List<CAurTriangleBin*> > >& lstBins)
{
    lstBins.m_nCount = 0;
    int nBinsX;
    int nBinsY;
    roundToInt(nBinsX, (float)ceil((vMax.m_fX - vMin.m_fX) / Scene::binsize));
    roundToInt(nBinsY, (float)ceil((vMax.m_fY - vMin.m_fY) / Scene::binsize));
    if (nBinsX >= 0 && nBinsY >= 0)
    {
        lstBins.SetSize(nBinsX);
        for (int x = 0; x < nBinsX; x++)
        {
            lstBins[x].SetSize(nBinsY);
        }
    }
}

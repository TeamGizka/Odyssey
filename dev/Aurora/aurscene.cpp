#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "aurora.h"
#include "aurwindmanager.h"
#include "aurscene.h"
#include "Lti/RenderSystem.h"
#include "aurmodel.h"
#include "aurrenderdx.h"
#include "aurdxpool.h"
#include "aurconsole.h"
#include "aurparse.h"
#include "aurtexman.h"
#include "aurlightmanager.h"
#include "aurscenemanager.h"
#include "aurcamera.h"
#include "aurglext.h"
#include "aurgrass.h"
#include "aurshadowmanager.h"
#include "aurtexcontrol.h"
#include "aurtrigger.h"
#include "auremitter.h"
#include "aurmaterial.h"
#include "Lti\Dx9_State.h"
#include "Lti/SettingsSerializer.h"
#include "partcollision.h"
#pragma inline_recursion(on)
#pragma inline_depth(10)
char* firstword(char* sLine);
int Parse(char* sText, int& nValue);
CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

bool AurSetGlobalWindGustMax(float fGustMax);
int enableemitters = 1;
extern List<Gob*> gobs;
int GobEmitterCompare(const void* pFirst, const void* pSecond);
int SingleEmitterCompare(const void* pA, const void* pB);
extern int g_nRenderedTriangles;
extern int g_nRenderedParts;
extern int g_nRenderedVertices;
extern char* g_sConsoleBuffer;
extern bool g_LogRenderPaths;
const int hitcheckflare = 1;
Scene* currentscene = NULL;
int g_bInScreenshotMode = 0;
Quaternion Scene::m_qLastCameraOrientation(1.0f, 0.0f, 0.0f, 0.0f);
bool g_bNeedDistortion = false;
bool g_SaveShadowStencil = false;
int g_FocusModelCount = 0;
int numgobs = 0;
int rendertransparentcharacters = 0;
bool g_bShadowBlurThisFrame = false;
int g_nEmittersOldSort = 0;
int partcheckplanes = 0;
int passes = 0;
int g_nModelsRead = 0;
int g_nImagesDownSampled = 0;
int g_nImagesDecoded = 0;
int skippauseplaneforscreenshot = 0;
PartTrigger* parttrigger = NULL;
float fShadowRadiusHack;
extern float alphatest;
Vector Scene::m_vLastCameraPosition(0.0f, 0.0f, 0.0f);
List<Scene*> Scenes;
CHitInfo DefaultHitInfo(0, 0);
float shadowlodfar = CAurRenderOptions::GetShadowLODFarDefault();
int use2passocean = CAurRenderOptions::Get2PassOceanDefault();
float clothlodfar = CAurRenderOptions::GetClothLODFarDefault();
float Scene::binsize = CAurRenderOptions::GetGrassBinSizeDefault();
int enableshadows = 1;
extern const int gpushadows = 1;
extern const int shadowforceonetype = -1;
const int Scene::FADING_OFF = 1;
const int Scene::FADING_ON = 2;
const int CAurScene::ENABLE_FADE = 1;
const int CAurScene::DISABLE_FADE = 2;
const int CAurScene::ALWAYS_FADE = 4;
const float GRASS_ALPHA_REFERENCE = 0.4f;
extern const int enablerender = 1;
const float LENS_FLARE_SIZE = 0.1f;
const float LENS_FLARE_FADE_SPEED = 3.0f;
const float LENS_FLARE_MINIMUM_FACING = 0.7f;
extern const int enablerenderdynamic = 1;
// A part that is turned less than seven degrees keeps the box of its vertices
const float BOX_ROTATION_THRESHOLD = 0.12217305f;
extern const int allowunloadanyroom = 0;


void PostProcessGob(Gob* pGob);


extern int enable_crusteffects;

// The part of an object's height at which its rim light is looked up, and the flag of an object that has one
#define RIM_LIGHT_HEIGHT_RATIO          0.9f
#define OBJECT_RIM_LIGHT_SET            0x20000000

// The fan that darkens the ground under the stencil shadows of one light
#define STENCIL_SHADOW_VERTICES         11
#define STENCIL_SHADOW_ANGLE_STEP       0.69813168f
#define STENCIL_SHADOW_MAXIMUM_RADIUS   45.0f

// The bounds of a room without a walk mesh
#define ROOM_EMPTY_BOUND                100000.0f
#define STENCIL_SHADOW_OPACITY          0.65f
#define EMITTER_WARMUP_STEPS        100

#define AURORA_DEFAULT_RESOURCE_IMAGE_PATH "HD0:\\Data\\"

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x005E5290
static char* RIM_DIRECTORY_DEFAULT()
{
    return AURORA_DEFAULT_RESOURCE_IMAGE_PATH;
}

//
//
//
//
//
//
//
static int INT_NOP_CHAR(char* sName)
{
    return 0;
}

static int INT_NOP_CHAR_INT(char* sName, int nPriority)
{
    return 0;
}

static unsigned int NoResourceImageFileSize(char* sName)
{
    return 0;
}

Model* BinaryFindModel(char* sName);

extern "C"
{
char* (*AurGetRIMDirectory)() = RIM_DIRECTORY_DEFAULT;
int (*AurAddResourceImageFile)(char*, int) = INT_NOP_CHAR_INT;
int (*AurRemoveResourceImageFile)(char*) = INT_NOP_CHAR;
int (*AurResourceImageFileState)(char*) = INT_NOP_CHAR;
int (*AurResourceImageFileExists)(char*) = INT_NOP_CHAR;
unsigned int (*AurGetResourceImageFileSize)(char*) = NoResourceImageFileSize;
}
int Scene::geomFadeEnabled = 1;
bool g_bRimLightFadeEnabled = true;

// Dead code: not in the PC executable
char* setbackgroundcolor(char* sArguments)
{
    float fRed;
    float fGreen;
    float fBlue;
    float fAlpha = 1.0f;

    if (sscanf(sArguments, "%f%f%f%f", &fRed, &fGreen, &fBlue, &fAlpha) < 3)
    {
        return "FAILED:  Must provide Red Green Blue values.  Alpha is optional.\n";
    }
    D3DRender::cm_pfClearColor = D3DCOLOR_COLORVALUE(fRed, fGreen, fBlue, fAlpha);
    return "Success!!\n";
}

// Dead code: not in the PC executable
char* getbackgroundcolor(char* sArguments)
{
    static char sResult[64];
    float fRed = ((D3DRender::cm_pfClearColor >> 16) & 0xff) / 255.0f;
    float fGreen = ((D3DRender::cm_pfClearColor >> 8) & 0xff) / 255.0f;
    float fBlue = (D3DRender::cm_pfClearColor & 0xff) / 255.0f;
    float fAlpha = ((D3DRender::cm_pfClearColor >> 24) & 0xff) / 255.0f;

    sprintf(sResult, "%.3f %.3f %.3f %.3f\n", fRed, fGreen, fBlue, fAlpha);
    return sResult;
}

// PC 0x005EEAC0
Scene::Scene(char* sName)
    : m_FocusGob("c_FocusGob")
{
    char sFocusModelName[32];
    char Buffer[64];

    m_RenderOptions.SetScene(this);
    m_sName[0] = 0;
    if (sName)
    {
        sprintf(Buffer, "%s", sName);
        int i = 0;
        while (FindScene(Buffer) || FindGob(Buffer))
        {
            sprintf(Buffer, "%s%d", sName, ++i);
        }
        strcpy(m_sName, Buffer);
    }
    m_fEnvironmentSpeed = 1.0f;
    m_fSceneSpeed = 1.0f;

    sprintf(sFocusModelName, "c_FocusGobDummyModel%d", g_FocusModelCount);
    g_FocusModelCount++;
    m_FocusGob.m_pModel = new Model(sFocusModelName);
    m_FocusGob.m_pModel->AddRef(&m_FocusGob);

    m_vAmbient = Vector(0.0f, 0.0f, 0.0f);
    m_bFog = FALSE;
    m_nFogMode = Aurora::FOG_LINEAR;
    m_vFogColor = Vector(1.0f, 1.0f, 1.0f);
    m_fFogNear = 5.0f;
    m_fFogFar = 40.0f;
    m_fFogDensity = 0.1f;
    m_nFrameCount = 0;

    m_pSceneManager = CreateSceneManager();
    m_pSceneManager->SetScene(this);
    m_pLightManager = new LightManager;
    m_pWindManager = new WindManager;
    m_pNormalizationCubeMap = AurTextureGetNormalizationCubeMap();
    m_pRimLightMap = AurTextureGet("GG_RimLightMap");

    m_bAllowRoomLoading = true;
    m_fHighlightTime = 0.0f;
    m_bRendered = false;
    Scenes.Add(this);

    m_bAnimating = true;
    m_bBinsPopulated = false;
    m_pBlendTexture = NULL;
    m_fLODScale = 1.0f;
    m_FocusGob.SetScene(this, 1, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    m_pCurrentRoom = NULL;

    m_pFilmNoiseTexture = AurTextureGet("GG_FilmNoiseTex");
    m_pDistortionTexture = AurTextureGet("GG_DistortionTex");
    m_pAccumMaskTexture = AurTextureGet("GG_AccumMask");

    m_pOceanMaterial = NULL;
    m_bOceanEnabled = false;
    m_fOceanTiling = 0.25f;
    m_afOceanWaveHeights[0] = 0.0f;
    m_afOceanWaveHeights[1] = 0.0f;
    m_afOceanWaveHeights[2] = 0.0f;
    m_afOceanWaveHeights[3] = 0.0f;
    m_afOceanWaveOffsets[0] = 0.0f;
    m_afOceanWaveOffsets[1] = 0.2f;
    m_afOceanWaveOffsets[2] = 0.0f;
    m_afOceanWaveOffsets[3] = 0.0f;
    m_afOceanWaveFreqs[0] = 0.2f;
    m_afOceanWaveFreqs[1] = 0.15f;
    m_afOceanWaveFreqs[2] = 0.4f;
    m_afOceanWaveFreqs[3] = 0.4f;
    m_afOceanWaveDirX[0] = 0.25f;
    m_afOceanWaveDirX[1] = 0.4f;
    m_afOceanWaveDirX[2] = -0.7f;
    m_afOceanWaveDirX[3] = -0.8f;
    m_afOceanWaveDirY[0] = 0.1f;
    m_afOceanWaveDirY[1] = -0.25f;
    m_afOceanWaveDirY[2] = -0.7f;
    m_afOceanWaveDirY[3] = 0.1f;
    m_fOceanClipNear = 20.0f;
    m_fOceanClipFar = 40.0f;
    m_fOceanPlaneHeight = 0.0f;
    m_fOceanFresnel = 1.0f;
    m_fOceanUVDirX = 0.8f;
    m_fOceanUVDirY = 0.7f;
    m_fOceanUVSpeed = 0.3f;
    m_vOceanMinimum = Vector(-1000000.0f, -1000000.0f, -1000000.0f);
    m_vOceanMaximum = Vector(1000000.0f, 1000000.0f, 1000000.0f);
    m_nOceanGridWidth = 130;
    m_nOceanGridHeight = 40;
    m_nOceanVertexPool = 0;
    m_nOceanVertexCount = 0;
    m_bOceanVertsValid = true;

    m_nShadowCount = 0;
    m_nShadowGobCount = 0;
    m_fMipMapLODBias = 0.0f;
    m_nNeedRoomTypes = 15;
    enableemitters = SettingsSerializer::GetSetting("Debug", "EnableEmitters", 1, false, false) != 0;
    enableshadows = SettingsSerializer::GetSetting("Debug", "EnableShadows", 1, false, false) != 0;
    enable_crusteffects = SettingsSerializer::GetSetting("Debug", "EnableCrustEffects", 1, false, false) != 0;
}

int enableshadowblur = 1;
// Emitters nearer to each other than this are sorted as one
#define EMITTER_SAME_POSITION_TOLERANCE 0.1f
#define TRIGGER_STENCIL_WRITE_MASK 255
#define TRIGGER_STENCIL_MASK 15
// The ocean lies a little below the unit circle that it is made from
#define OCEAN_VERTEX_DROP 0.001f
#define SHADOW_LIGHT_MINIMUM_HEIGHT 1.75f
// One corner of the blurred shadow: the four texture stages sample around the point (fU, fV)
#define SHADOW_BLUR_VERTEX(fU, fV, fPositionX, fPositionY) \
    D3DRender::SetVertexData2f(Aurora::STREAM_TEXCOORD, (fU) - fOffset, (fV) - fOffset); \
    D3DRender::SetVertexData2f(Aurora::STREAM_TEXCOORD1, (fU) + fOffset, (fV) - fOffset); \
    D3DRender::SetVertexData2f(Aurora::STREAM_TEXCOORD2, (fU) - fOffset, (fV) + fOffset); \
    D3DRender::SetVertexData2f(Aurora::STREAM_TEXCOORD3, (fU) + fOffset, (fV) + fOffset); \
    D3DRender::SetVertexData4f(Aurora::STREAM_POSITION, fPositionX, fPositionY, 0.0f, 1.0f)

// PC 0x005EF710
Scene::~Scene()
{
    for (int i = 0; i < NUM_OBJECT_LISTS; i++)
    {
        while (m_alstObjects[i].m_nCount > 0)
        {
            m_alstObjects[i][m_alstObjects[i].m_nCount - 1]->SetScene(0, 1, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
        }
    }
    m_FocusGob.SetScene(0, 1, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    Scenes.Remove(this);

    delete m_pSceneManager;
    m_pSceneManager = 0;
    delete m_pLightManager;
    m_pLightManager = 0;
    while (m_lstRooms.m_nCount > 0)
    {
        if (m_lstRooms[m_lstRooms.m_nCount - 1]->m_bAlwaysLoaded)
        {
            m_lstRooms[m_lstRooms.m_nCount - 1]->m_bAlwaysLoaded = 0;
            UnloadRoom(m_lstRooms[m_lstRooms.m_nCount - 1]);
        }
        delete m_lstRooms[m_lstRooms.m_nCount - 1];
        m_lstRooms.m_nCount--;
    }
    delete m_pWindManager;
    m_pWindManager = 0;
    delete m_pOceanMaterial;
    m_pOceanMaterial = 0;

    if (m_pNormalizationCubeMap)
    {
        AurTextureRelease(m_pNormalizationCubeMap);
        m_pNormalizationCubeMap = 0;
    }
    if (m_pFilmNoiseTexture)
    {
        AurTextureRelease(m_pFilmNoiseTexture);
        m_pFilmNoiseTexture = 0;
    }
    if (m_pDistortionTexture)
    {
        AurTextureRelease(m_pDistortionTexture);
        m_pDistortionTexture = 0;
    }
    if (m_pRimLightMap)
    {
        AurTextureRelease(m_pRimLightMap);
        m_pRimLightMap = 0;
    }
    if (m_pAccumMaskTexture)
    {
        AurTextureRelease(m_pAccumMaskTexture);
        m_pAccumMaskTexture = 0;
    }
    if (m_nOceanVertexPool)
    {
        D3DRender::DeletePool(m_nOceanVertexPool);
        m_nOceanVertexPool = 0;
    }
    for (int j = 0; j < NUM_RENDERABLE_BUCKETS; j++)
    {
        m_alstVisible[j].SetSize(0);
    }
    CleanGobs();
    PartEmitter::CleanDeadParticles();
    m_lstRooms.SetSize(0);
    if (Scenes.m_nCount == 0)
    {
        Scenes.SetSize(0);
    }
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

// PC 0x005E8050
Scene* FindScene(char* sName)
{
    for (int i = 0; i < Scenes.GetSize(); i++)
    {
        if (stricmp(sName, Scenes[i]->m_sName) == 0)
        {
            return Scenes[i];
        }
    }
    return NULL;
}
// PC 0x005E80A0
CAurObject* Scene::GetObjectA(char* sName)
{
    for (int i = 0; i < NUM_OBJECT_LISTS; i++)
    {
        for (int j = 0; j < m_alstObjects[i].GetSize(); j++)
        {
            if (stricmp(sName, m_alstObjects[i][j]->m_sName) == 0)
            {
                return m_alstObjects[i][j];
            }
        }
    }
    return NULL;
}
// PC 0x005E8110
CAurObject* Scene::HitCheckGob(Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pHitInfo)
{
    CAurObject* pHitObject = 0;
    for (int i = 0; i < NUM_OBJECT_LISTS; i++)
    {
        for (int j = 0; j < m_alstObjects[i].GetSize(); j++)
        {
            Gob* pGob = m_alstObjects[i][j];
            if (pGob->m_pModel &&
                (pGob->m_pModel->m_Classification.m_bEmitterBounds || pGob->GetObjectFlags(Gob::GOB_FLAG_DISTORTION) ||
                 (char)pGob->m_pModel->m_Classification.m_bSceneHitDisabled || pGob->IsSceneHitExcluded()))
            {
                continue;
            }
            if (pHitInfo->m_bIgnoreCutSceneObjects && pGob->m_pModel &&
                (char)pGob->m_pModel->m_Classification.m_bCharacter)
            {
                continue;
            }
            int nFound = 0;
            for (int k = 0; k < pHitInfo->m_lIgnoreObjects.GetSize(); k++)
            {
                if (pHitInfo->m_lIgnoreObjects[k] == pGob)
                {
                    nFound++;
                }
            }
            if (!nFound)
            {
                CAurObject* pObject = pGob->HitCheck(vStart, vEnd, &vEnd, pHitInfo);
                if (pObject != NULL)
                {
                    pHitObject = pObject;
                }
            }
        }
    }
    if (pHitObject != NULL && pHit != NULL)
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
        for (int j = 0; j < g_sortedrenderbuckets[i].GetSize(); j++)
        {
            if (m_alstVisible[i].m_pList[j] == -2 || !g_sortedrenderbuckets[i].m_pList[j]->ISRIsGob())
            {
                continue;
            }
            Gob* pGob = (Gob*)g_sortedrenderbuckets[i].m_pList[j];
            if (pGob->m_pModel &&
                (pGob->m_pModel->m_Classification.m_bEmitterBounds || pGob->GetObjectFlags(Gob::GOB_FLAG_DISTORTION) ||
                 (char)pGob->m_pModel->m_Classification.m_bSceneHitDisabled || pGob->IsSceneHitExcluded()))
            {
                continue;
            }
            if (pHitInfo->m_bIgnoreCutSceneObjects && pGob->m_pModel &&
                (char)pGob->m_pModel->m_Classification.m_bCharacter)
            {
                continue;
            }
            int nFound = 0;
            for (int k = 0; k < pHitInfo->m_lIgnoreObjects.GetSize(); k++)
            {
                if (pHitInfo->m_lIgnoreObjects[k] == pGob)
                {
                    nFound++;
                }
            }
            if (!nFound)
            {
                CAurObject* pObject = pGob->HitCheck(vStart, vEnd, &vEnd, pHitInfo);
                if (pObject != NULL)
                {
                    pHitObject = pObject;
                }
            }
        }
    }
    if (pHitObject != NULL && pHit != NULL)
    {
        *pHit = vEnd;
    }
    return pHitObject;
}

static float Maximum(float fFirst, float fSecond)
{
    return fFirst > fSecond ? fFirst : fSecond;
}

// PC 0x005F1110
CHitInfo::CHitInfo(int nType, int nFlags)
{
    Reset(nType, nFlags);
}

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
    m_sOutputPartName = NULL;
    m_pOutputHitData = NULL;
    m_pOutputRoom = NULL;
    m_nOutputType = -1;
}
// PC 0x005EFBB0
void CHitInfo::Reset(int nType, int nFlags)
{
    m_nType = nType;
    m_nFlags = nFlags;
    m_lIgnoreObjects.m_nCount = 0;
    m_nResult = 0;
    m_bIgnoreCutSceneObjects = 0;
    m_bIgnoreCharacters = 0;
    m_bIgnoreFaded = 1;
    m_bUseIgnoreHitCheck = 0;
    m_bSkipStatic = 0;
    m_bVisibleObjectsOnly = 0;
    m_bHitGeometry = 1;
    m_bHitEmitterBounds = 1;
    m_bHitLights = 0;
    m_bHitCollisions = 0;
    ClearOutput();
    ClearMaterialRequirements();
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

// Dead code: not in the PC executable
bool CHitInfo::GetMaterialRequirement(AuroraFaceMaterialProperty nProperty, bool bRequired)
{
    int i;

    if (bRequired)
    {
        for (i = 0; i < m_nRequiredProperties; i++)
        {
            if (m_anRequiredProperties[i] == nProperty)
            {
                return true;
            }
        }
    }
    else
    {
        for (i = 0; i < m_nExcludedProperties; i++)
        {
            if (m_anExcludedProperties[i] == nProperty)
            {
                return true;
            }
        }
    }
    return false;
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

// PC 0x005EFC20
int Scene::HitCheck(Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pHitInfo)
{

    if (pHitInfo == NULL)
    {
        pHitInfo = &DefaultHitInfo;
        pHitInfo->Reset(0, 0);
    }

    CAurObject* pObject = 0;
    if (!pHitInfo->m_bSkipStatic)
    {
        SceneNode* pNode;
        Vector vHit;

        if (m_pSceneManager->StaticGeometryHitCheck(vStart, vEnd, &pNode, &vHit, *pHitInfo))
        {
            pHitInfo->m_nOutputFlags = CHitInfo::HIT_STATIC;
            pHitInfo->m_vOutputPosition = vHit;
            if (pHit != NULL)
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
        if (pObject != NULL)
        {
            pHitInfo->m_nOutputFlags = CHitInfo::HIT_GOB;
            pHitInfo->m_vOutputPosition = vEnd;
            if (pHit != NULL)
            {
                *pHit = vEnd;
            }
        }
    }

    pHitInfo->m_pOutputObject = pObject;
    return pHitInfo->m_nOutputFlags;
}

// PC 0x005EB7F0
void Scene::ChildAdd(Gob* pGob, int nList, int nFlags)
{
    if (pGob->m_pModel != NULL)
    {
        m_pSceneManager->AddGob(pGob);
    }
    m_alstObjects[nList].Add(pGob);
    if (pGob->AsCamera() != NULL)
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
    if (pGob->m_pModel != NULL)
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
    if (pGob->AsCamera() != NULL)
    {
        m_lstCameras.Remove(pGob);
    }
}

// PC 0x005E83F0
void ProjectDynamicShadow(Gob* pGob, PartLight* pLight)
{
    CAurObject* pShadowObject = pGob->m_pShadowGraft ? pGob->m_pShadowGraft->m_pObject : NULL;
    if (pShadowObject)
    {
        pShadowObject->SetObjectFlags(GOB_FLAG_GATHER_BONES);
        pGob->SetupShadowGraftBones();
    }
    else
    {
        pGob->SetObjectFlags(GOB_FLAG_GATHER_BONES);
    }
    // LINEAGE: K1 and K2 have this arm under !systemmemoryshadows. The switch is gpushadows here:
    // Gob::PartVolumeProject tests it at the same two places. DEBT: compiled out, no Jade build shows it.
    if (!gpushadows)
    {
        Plane* pPlane;
        if (pLight->m_fRadius > AUR_PRIMARY_SHADOW_RADIUS)
        {
            pPlane = new Plane(Vector(0.0f, 0.0f, -1.0f), -0.1f);
        }
        else
        {
            Plane& planeFar = CurrentCamera->m_lstViewVolume[Camera::VIEW_PLANE_FAR];
            pPlane = new Plane(planeFar.m_vNormal, planeFar.m_fDistance + 0.05f);
        }
        pGob->PartVolumeProject(pGob->m_pRootPart, pLight->m_vWorldPosition, pLight->m_fRadius, *pPlane);
        delete pPlane;
    }
    else
    {
        pGob->PartVolumeProject(pGob->m_pRootPart, pLight->m_vWorldPosition, pLight->m_fRadius, Plane());
    }
}
// PC 0x005E84A0
void Scene::DoMeshBuckets()
{
    int i;
    int j;
    for (i = 0; i < g_backgroundbucket.GetSize(); i++)
    {
        PartTriMesh* pTriMesh = g_backgroundbucket[i];
        MdlNodeTriMesh* pNode = pTriMesh->m_pMdlNode->AsMdlNodeTriMesh();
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
        unsigned int nTexture = (*pOrdering)[i];
        if (g_meshbuckets[nTexture].GetSize() != 0)
        {
            PartTriMesh* pFirst = g_meshbuckets[nTexture][0];
            MdlNodeTriMesh* pNode = pFirst->m_pMdlNode->AsMdlNodeTriMesh();
            CBaseMaterial* pMaterial = pFirst->m_pLocalMaterial ? pFirst->m_pLocalMaterial : pNode->m_pNodeMaterial;
            if (pMaterial)
            {
                for (j = 0; j < g_meshbuckets[nTexture].GetSize(); j++)
                {
                    PartTriMesh* pTriMesh = g_meshbuckets[nTexture][j];
                    pTriMesh->Mat();
                    pTriMesh->Draw(false);
                    pTriMesh->UnMat();
                }
            }
        }
    }
    for (j = 0; j < g_meshbuckets[0].GetSize(); j++)
    {
        PartTriMesh* pTriMesh = g_meshbuckets[0][j];
        MdlNodeTriMesh* pNode = pTriMesh->m_pMdlNode->AsMdlNodeTriMesh();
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
    D3DRender::SetAlphaFunc(Aurora::CMP_GREATER, GRASS_ALPHA_REFERENCE);
    CAurTriangleBin::SetupGrassRender();
    for (int i = 0; i < g_binbucket.GetSize(); i++)
    {
        CAurTriangleBin* pBin = g_binbucket[i];
        int nGrassInfo = pBin->m_nGrassInfo;
        if (AurGrassMaterialInUse(nGrassInfo))
        {
            pBin->RenderGrassPolys(CurrentCamera->Gob::m_vPosition, this);
        }
    }
    CAurTriangleBin::UnSetupGrassRender();
    D3DRender::SetAlphaFunc(Aurora::CMP_GREATER, alphatest);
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

// Dead code: not in the PC executable
char* enabletransparentcharacters(char* sArguments)
{
    float fAlpha = 0.5f;
    sscanf(sArguments, "%f", &fAlpha);
    for (int i = 0; i < gobs.m_nCount; i++)
    {
        Gob* pGob = gobs[i];
        if (pGob->m_pModel && pGob->m_pModel->m_Classification.m_bCharacter)
        {
            pGob->SetColorShifting(Vector(1.0f, 1.0f, 1.0f), fAlpha, 1);
        }
    }
    rendertransparentcharacters = 1;
    return "Done.";
}

// Dead code: not in the PC executable
char* disabletransparentcharacters(char* sArguments)
{
    for (int i = 0; i < gobs.m_nCount; i++)
    {
        Gob* pGob = gobs[i];
        if (pGob->m_pModel && pGob->m_pModel->m_Classification.m_bCharacter)
        {
            pGob->SetColorShifting(Vector(1.0f, 1.0f, 1.0f), 1.0f, 1);
        }
    }
    rendertransparentcharacters = 0;
    return "Done.";
}

// Dead code: not in the PC executable
char* disableanimations(char* sArguments)
{
    Scene* pScene = FindScene("scene");
    if (pScene == NULL)
    {
        pScene = FindScene("mainscene");
        if (pScene == NULL)
        {
            return "Failed: couldn't find the main scene.";
        }
    }
    pScene->DisableAnimations();
    return "Success.";
}

// Dead code: not in the PC executable
char* mipmaplodbias(char* sArguments)
{
    float fBias;

    Scene* pScene = currentscene;
    if (pScene == NULL)
    {
        pScene = FindScene("scene");
        if (pScene == NULL)
        {
            pScene = FindScene("mainscene");
            if (pScene == NULL)
            {
                return "Hmmm, the scene doesn't seem to exist.";
            }
        }
    }
    if (sscanf(sArguments, "%f", &fBias) == 1)
    {
        pScene->m_fMipMapLODBias = fBias;
    }
    sprintf(g_sConsoleBuffer, "%f", pScene->m_fMipMapLODBias);
    return g_sConsoleBuffer;
}

// Dead code: not in the PC executable
char* enableanimations(char* sArguments)
{
    Scene* pScene = FindScene("scene");
    if (pScene == NULL)
    {
        pScene = FindScene("mainscene");
        if (pScene == NULL)
        {
            return "Failed: couldn't find the main scene.";
        }
    }
    pScene->EnableAnimations();
    return "Success.";
}

// Dead code: not in the PC executable
char* enableforceanimatins(char* sArguments)
{
    Gob* pGob = FindGob(sArguments);
    if (pGob == NULL)
    {
        return "Cannot find gob.";
    }
    pGob->SetForceAnimate(true);
    return "Success.";
}

// Dead code: not in the PC executable
char* disableforceanimatins(char* sArguments)
{
    Gob* pGob = FindGob(sArguments);
    if (pGob == NULL)
    {
        return "Cannot find gob.";
    }
    pGob->SetForceAnimate(false);
    return "Success.";
}

void Scene::DoDistortionBuckets()
{
}

// PC 0x005E86A0
void Scene::EnableDesignerCutScene(bool bEnable)
{
    for (int i = 0; i < NUM_OBJECT_LISTS; i++)
    {
        for (int j = 0; j < m_alstObjects[i].GetSize(); j++)
        {
            Gob* pGob = m_alstObjects[i][j];
            if (pGob->IsCharacter())
            {
                if (bEnable)
                {
                    pGob->SetObjectFlags(Gob::GOB_FLAG_CUTSCENE_ACTOR);
                }
                else
                {
                    pGob->ClearObjectFlags(Gob::GOB_FLAG_CUTSCENE_ACTOR);
                }
            }
        }
    }
}

// PC 0x005EB980
void Scene::DoVisibilityTests(List<ISortedRenderable*>* pRenderables, List<int>& lstVisible)
{
    if (pRenderables != NULL)
    {
        lstVisible.SetSize(pRenderables->m_nCount);
        for (int i = 0; i < pRenderables->m_nCount; i++)
        {
            lstVisible[i] = -1;
        }
    }
}

// PC 0x005E5410
void AurSetRimLightFadeEnabled(bool bEnabled)
{
    g_bRimLightFadeEnabled = bEnabled;
}

// Dead code: not in the PC executable
bool AurGetRimLightFadeEnabled()
{
    return g_bRimLightFadeEnabled;
}

#define PCI_VENDOR_ATI 0x1002
#define SHADOW_FADE_MAXIMUM_RADIUS 45.0f
#define SHADOW_OPACITY_SCALE 0.65f
#define EXTEND_BOX(vMinimum, vMaximum, vPoint) \
    if (vMinimum.m_fX < vPoint.m_fX) \
    { \
        if (!(vPoint.m_fX < vMaximum.m_fX)) \
            vMaximum.m_fX = vPoint.m_fX; \
    } \
    else \
        vMinimum.m_fX = vPoint.m_fX; \
    if (vMinimum.m_fY < vPoint.m_fY) \
    { \
        if (!(vPoint.m_fY < vMaximum.m_fY)) \
            vMaximum.m_fY = vPoint.m_fY; \
    } \
    else \
        vMinimum.m_fY = vPoint.m_fY; \
    if (vMinimum.m_fZ < vPoint.m_fZ) \
    { \
        if (!(vPoint.m_fZ < vMaximum.m_fZ)) \
            vMaximum.m_fZ = vPoint.m_fZ; \
    } \
    else \
        vMinimum.m_fZ = vPoint.m_fZ;

// PC 0x005E5420
void Gob::SetupRimLighting(LightManager* pLightManager)
{
    if (enablerimlighting)
    {
        Vector vMinimum(0.0f, 0.0f, 0.0f);
        Vector vMaximum(0.0f, 0.0f, 0.0f);
        GetLooseBoundingBox(vMinimum, vMaximum);

        // The light that reaches the upper body of the object.
        float fHeight = (vMaximum.m_fZ - vMinimum.m_fZ) * RIM_LIGHT_HEIGHT_RATIO;
        Vector vPosition(m_vPosition.m_fX, m_vPosition.m_fY, m_vPosition.m_fZ + fHeight);
        Vector vRimLightColor;
        Vector vRimLightPosition;
        PartLight* pLight = pLightManager->DetermineRimLightForThisPosition(vPosition);
        if (pLight != NULL)
        {
            const Vector& vLightPosition = pLight->m_vWorldPosition;
            Vector vOffset = vPosition - vLightPosition;
            float fIntensity = (vOffset * vOffset) / (pLight->m_fRadius * pLight->m_fRadius);
            if (1.0f < fIntensity)
            {
                fIntensity = 1.0f;
            }
            fIntensity = 1.0f - fIntensity;
            vRimLightColor = fIntensity * pLight->m_vRimLightColor;
            vRimLightPosition = vLightPosition;
            if (!GetObjectFlags(OBJECT_RIM_LIGHT_SET))
            {
                SetObjectFlags(OBJECT_RIM_LIGHT_SET);
                m_vRimLightColor = vRimLightColor;
                m_vRimLightPosition = vRimLightPosition;
            }
        }
        else
        {
            vRimLightColor = Vector(0.0f, 0.0f, 0.0f);
            vRimLightPosition = m_vRimLightPosition;
        }

        if (g_bRimLightFadeEnabled)
        {
            float fFade = __min(1.0f, DeltaT);
            m_vRimLightColor = (1.0f - fFade) * m_vRimLightColor + fFade * vRimLightColor;
            m_vRimLightPosition = (1.0f - fFade) * m_vRimLightPosition + fFade * vRimLightPosition;
        }
        else
        {
            m_vRimLightColor = vRimLightColor;
            m_vRimLightPosition = vRimLightPosition;
        }
    }
    else
    {
        m_vRimLightColor = Vector(0.0f, 0.0f, 0.0f);
    }
}

// Dead code: not in the PC executable
void UpdateVisibilityResult(int* pnResult)
{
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
        for (int j = 0; j < g_sortedrenderbuckets[i].GetSize(); j++)
        {
            g_sortedrenderbuckets[i][j]->ISRDoPreRendering(this, DeltaT);
        }
    }
    for (i = 0; i < g_emitterbucket.GetSize(); i++)
    {
        g_emitterbucket[i]->DoPreRendering(this, DeltaT);
    }
    for (i = 0; i < NUM_RENDERABLE_BUCKETS; i++)
    {
        qsort(g_sortedrenderbuckets[i].m_pList, g_sortedrenderbuckets[i].GetSize(),
              sizeof(ISortedRenderable*), SortedRenderableCmp);
    }
    for (i = 0; i < NUM_RENDERABLE_BUCKETS; i++)
    {
        DoVisibilityTests(&g_sortedrenderbuckets[i], pVisible[i]);
    }
}

// PC 0x005E5790
void Scene::DoRenderableBuckets(int nStage, List<int>& lstVisible)
{
    List<ISortedRenderable*>& lstBucket = g_sortedrenderbuckets[nStage];

    if (g_LogRenderPaths)
    {
        RenderSystem::Log("Bucket[%i] has %i elements.\n", nStage, lstBucket.m_nCount);
    }
    for (int i = 0; i < lstBucket.m_nCount; i++)
    {
        lstBucket.m_pList[i]->ISRRender(this);
    }
}

// PC 0x005E87E0
void Scene::DoBlurBuckets()
{
    numgobs = g_blurbucket.GetSize();
    for (int i = 0; i < g_blurbucket.GetSize(); i++)
    {
        m_pLightManager->SetupRenderLights(g_blurbucket[i]->m_vPosition, g_blurbucket[i]->m_fMinimumBoundingSphereRadius, DeltaT, 3, 0, NULL);
        g_blurbucket[i]->RenderBlur();
    }
}
// PC 0x005E8850
void Scene::DoPostRendering()
{
    int i;
    for (i = 0; i < NUM_RENDERABLE_BUCKETS; i++)
    {
        for (int j = 0; j < g_sortedrenderbuckets[i].GetSize(); j++)
        {
            g_sortedrenderbuckets[i][j]->ISRDoPostRendering();
        }
    }
    for (i = 0; i < g_emitterbucket.GetSize(); i++)
    {
        g_emitterbucket[i]->DoPostRendering();
    }
}

float CAurRenderOptions::GetShadowLODFarDefault()
{
    return 24.0f;
}

// Dead code: not in the PC executable
float CAurRenderOptions::GetShadowLODFar()
{
    return shadowlodfar;
}
// PC 0x005E57E0
void CAurRenderOptions::SetShadowLODFar(float fDistance)
{
    shadowlodfar = fDistance;
}
int CAurRenderOptions::Get2PassOceanDefault()
{
    return FALSE;
}

// Dead code: not in the PC executable
int CAurRenderOptions::Get2PassOcean()
{
    return use2passocean;
}
// PC 0x005E57F0
void CAurRenderOptions::Set2PassOcean(int bTwoPass)
{
    use2passocean = bTwoPass;
}

// PC 0x005EB9C0
void Scene::GetShadowGobsForThisLight(PartLight& light, List<Gob*>& lstCasters, List<Gob*>& lstReceivers)
{
    float fRadius = light.m_fRadius;
    if (light.m_fShadowRadius > 0.0f)
    {
        fRadius = light.m_fShadowRadius;
    }
    Vector vMinimum(0.0f, 0.0f, 0.0f);
    Vector vMaximum(0.0f, 0.0f, 0.0f);
    Vector vOffset(0.0f, 0.0f, 0.0f);
    for (int nList = 0; nList < NUM_OBJECT_LISTS; nList++)
    {
        int nGob = m_alstObjects[nList].GetSize();
        while (nGob)
        {
            Gob* pGob = m_alstObjects[nList][--nGob];
            if (pGob->m_nShadowMode == Gob::GOB_SHADOWS_OFF || !pGob->GetObjectFlags(Gob::GOB_FLAG_TEST_VISIBILITY) ||
                !(unsigned char)pGob->m_pModel->m_Classification.m_bCharacter || pGob->GetModAlpha() <= 0.000001f)
            {
                continue;
            }
            if (!pGob->IsInCutscene() && (pGob->m_fLODDistance > shadowlodfar || pGob->m_fLODAlpha <= 0.000001f))
            {
                continue;
            }
            vOffset = pGob->m_vPosition - light.m_vWorldPosition;
            if (magnitudesqr(vOffset) >= fRadius * fRadius)
            {
                continue;
            }
            if (CurrentCamera != NULL)
            {
                Vector vCameraOffset = CurrentCamera->GetPosition() - pGob->m_vPosition;
                if (magnitudesqr(vCameraOffset) >= m_fFogFar * m_fFogFar)
                {
                    continue;
                }
                // Stretch the box along the shadow and leave the object out when the camera cannot see it.
                pGob->GetLooseBoundingBox(vMinimum, vMaximum);
                float fTop = vMaximum.m_fZ - light.m_vWorldPosition.m_fZ;
                float fBottom = vMinimum.m_fZ - light.m_vWorldPosition.m_fZ;
                fTop = __min(fTop, -1.0f);
                fBottom = __min(fBottom, fTop);
                float fScale = fBottom / fTop;
                if (light.m_vWorldPosition.m_fX > vMinimum.m_fX)
                {
                    vMinimum.m_fX = (vMinimum.m_fX - light.m_vWorldPosition.m_fX) * fScale + light.m_vWorldPosition.m_fX;
                }
                if (light.m_vWorldPosition.m_fX < vMaximum.m_fX)
                {
                    vMaximum.m_fX = (vMaximum.m_fX - light.m_vWorldPosition.m_fX) * fScale + light.m_vWorldPosition.m_fX;
                }
                if (light.m_vWorldPosition.m_fY > vMinimum.m_fY)
                {
                    vMinimum.m_fY = (vMinimum.m_fY - light.m_vWorldPosition.m_fY) * fScale + light.m_vWorldPosition.m_fY;
                }
                if (light.m_vWorldPosition.m_fY < vMaximum.m_fY)
                {
                    vMaximum.m_fY = (vMaximum.m_fY - light.m_vWorldPosition.m_fY) * fScale + light.m_vWorldPosition.m_fY;
                }
                bool bOutside = false;
                for (int i = 0; i < CurrentCamera->m_lstViewVolume.GetSize(); i++)
                {
                    if (BoxAbovePlane(vMinimum, vMaximum, CurrentCamera->m_lstViewVolume[i]) > 0.0f)
                    {
                        bOutside = true;
                        break;
                    }
                }
                if (bOutside)
                {
                    continue;
                }
            }
            if (pGob->m_nShadowMode == Gob::GOB_SHADOWS_FULL)
            {
                lstCasters.Add(pGob);
            }
            else
            {
                lstReceivers.Add(pGob);
            }
        }
    }
}

//
// PC 0x005E88B0
void Scene::ProjectAndDrawPerGobShadows(PartLight& light, float fOpacity, int nStencil, List<Gob*>& lstCasters)
{
    bool bFade = true;
    float fRadius = light.m_fRadius;
    if (light.m_fShadowRadius > 0.0f)
        fRadius = light.m_fShadowRadius;
    if (fRadius == 0.0f)
        return;
    if (fRadius > SHADOW_FADE_MAXIMUM_RADIUS)
        bFade = false;
    else
    {
        float fHeight = light.m_vWorldPosition.m_fZ - m_vSceneFocus.m_fZ;
        float fRadiusSquared = fRadius * fRadius - fHeight * fHeight;
        if (fRadiusSquared < 0.0f)
            fRadiusSquared = 0.0f;
        fRadius = sqrtf(fRadiusSquared);
    }
    static unsigned long nVertexToken = D3DRender::RequestPool(Aurora::POOL_VERTEX, 16 * sizeof(RenderVertexVC), AurDirectX::RequestPoolManager::POOL_DYNAMIC, POOL_FORMAT_VC, &nVertexToken);
    float fAlpha = fOpacity * SHADOW_OPACITY_SCALE;
    float fFadePerMeter = bFade ? fAlpha / fRadius : 0.0f;
    for (int i = 0; i < lstCasters.GetSize(); i++)
    {
        Gob* pGob = lstCasters[i];
        D3DRender::Clear(CLEAR_STENCIL);
        D3DRender::Enable(Aurora::ENABLE_DEPTH_TEST);
        D3DRender::SetColorMask(FALSE, FALSE, FALSE, FALSE);
        D3DRender::SetStencilFunc(Aurora::CMP_ALWAYS, SHADOW_STENCIL_MASK, SHADOW_STENCIL_MASK);
        D3DRender::SetStencilMask(STENCIL_WRITE_MASK);
        D3DRender::EnablePixelShaders(PIXEL_SHADER_PASS_V0, true, NULL, NULL, NULL, NULL);
        float fShadowRadius = light.m_fRadius;
        if (light.m_fShadowRadius > 0.0f)
            fShadowRadius = light.m_fShadowRadius;
        D3DRender::SetVertexShaderConstant(13, 1.0f, 0.0f, 0.5f, fShadowRadius);
        Vector vLight = -CurrentCamera->m_qOrientation * (light.m_vWorldPosition - CurrentCamera->m_vPosition);
        D3DRender::SetVertexShaderConstant(14, vLight.m_fX, vLight.m_fY, vLight.m_fZ, 1.0f);
        VertexProgram* pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SHADOW_VOLUME];
        pProgram->Enable();
        D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
        D3DRender::SetVertexShaderConstant(17, 0.0f, 0.0f, 1.0f / 255.0f, 0.0f);
        D3DRender::SetVertexShaderConstant(16, 0.0f, 0.0f, 1.0f, 0.0f);
        D3DRender::Disable(Aurora::ENABLE_CULL_FACE);
        D3DRender::SetColorMask(FALSE, FALSE, FALSE, FALSE);
        D3DRender::Disable(Aurora::ENABLE_STENCIL_TEST);
        ProjectDynamicShadow(pGob, &light);
        D3DRender::Disable(Aurora::ENABLE_DEPTH_TEST);
        D3DRender::SetColorMask(TRUE, TRUE, TRUE, TRUE);
        int nReference = (1 << (nStencil - 1)) - 1;
        D3DRender::SetStencilFunc(Aurora::CMP_LESS, nReference, 0xFFFFFFFF);
        D3DRender::SetStencilMask(0);
        D3DRender::Disable(Aurora::ENABLE_CULL_FACE);
        Vector vMinimum(0.0f, 0.0f, 0.0f);
        Vector vMaximum(0.0f, 0.0f, 0.0f);
        pGob->GetLooseBoundingBox(vMinimum, vMaximum);
        Vector vSize;
        vSize = vMaximum - vMinimum;
        float fGobHeight = pGob->m_vBoundingBoxMaximum.m_fZ - pGob->m_vBoundingBoxMinimum.m_fZ;
        Vector vPosition = pGob->m_vPosition;
        float fWidth = sqrtf((double)(vSize.m_fX * vSize.m_fX + vSize.m_fY * vSize.m_fY));
        float fX = vPosition.m_fX - light.m_vWorldPosition.m_fX;
        float fY = vPosition.m_fY - light.m_vWorldPosition.m_fY;
        float fLightHeight = -(vPosition.m_fZ - light.m_vWorldPosition.m_fZ);
        float fDistanceSquared = fX * fX + fY * fY;
        float fDistance = sqrtf(fDistanceSquared);
        float fInverse = 1.0f / fDistance;
        Vector vDirection(fInverse * fX, fInverse * fY, 0.0f);
        Vector vAcross(vDirection.m_fY, -vDirection.m_fX, 0.0f);
        vAcross *= fWidth;
        float fLength = fDistance * fGobHeight / (fLightHeight - fGobHeight);
        float fFadeEnd = fLength * light.m_fShadowFadeEnd;
        float fFadeStart = fLength * light.m_fShadowFadeStart;
        float fGap = fDistance - fWidth;
        if (0.0f > fGap)
            fGap = 0.0f;
        // The quads are the dark core of the shadow and its soft edges.
        RenderVertexVC* pVertices = (RenderVertexVC*)D3DRender::LockPool(nVertexToken, 0, 0, D3DLOCK_DISCARD);
        float fHalfWidth = fWidth * 0.5f;
        float fRed = light.m_vShadowColor.m_fX;
        float fGreen = light.m_vShadowColor.m_fY;
        float fBlue = light.m_vShadowColor.m_fZ;
        *(Vector*)pVertices[0].position = vPosition - vDirection * fHalfWidth + vAcross * 0.75f;
        DWORD nEdgeColor = (int)(fBlue * 255.0f) |
                           (((int)(fGreen * 255.0f) |
                             ((int)(fRed * 255.0f) << 8)) << 8);
        pVertices[0].color = nEdgeColor;
        *(Vector*)pVertices[1].position = *(Vector*)pVertices[0].position + vDirection * (fFadeStart + fHalfWidth);
        pVertices[1].color = nEdgeColor;
        *(Vector*)pVertices[2].position = *(Vector*)pVertices[0].position - vAcross * 0.25f;
        float fCoreAlpha = fAlpha - (fGap - fHalfWidth) * fFadePerMeter;
        DWORD nCoreColor = (int)(fBlue * 255.0f) | (((int)(fGreen * 255.0f) |
                           (((int)(fRed * 255.0f) | ((int)(fCoreAlpha * 255.0f) << 8)) << 8)) << 8);
        pVertices[2].color = nCoreColor;
        *(Vector*)pVertices[3].position = *(Vector*)pVertices[1].position - vAcross * 0.25f;
        pVertices[3].color = nCoreColor;
        *(Vector*)pVertices[4].position = *(Vector*)pVertices[2].position - vAcross;
        pVertices[4].color = nCoreColor;
        *(Vector*)pVertices[5].position = *(Vector*)pVertices[3].position - vAcross;
        pVertices[5].color = nCoreColor;
        *(Vector*)pVertices[6].position = *(Vector*)pVertices[4].position - vAcross * 0.25f;
        pVertices[6].color = nEdgeColor;
        *(Vector*)pVertices[7].position = *(Vector*)pVertices[5].position - vAcross * 0.25f;
        pVertices[7].color = nEdgeColor;
        *(Vector*)pVertices[8].position = *(Vector*)pVertices[7].position;
        pVertices[8].color = nEdgeColor;
        *(Vector*)pVertices[9].position = vPosition + vDirection * fFadeEnd - vAcross * 0.75f;
        pVertices[9].color = nEdgeColor;
        *(Vector*)pVertices[10].position = *(Vector*)pVertices[5].position;
        pVertices[10].color = nCoreColor;
        *(Vector*)pVertices[11].position = *(Vector*)pVertices[9].position + vAcross * 0.25f;
        pVertices[11].color = nEdgeColor;
        *(Vector*)pVertices[12].position = *(Vector*)pVertices[3].position;
        pVertices[12].color = nCoreColor;
        *(Vector*)pVertices[13].position = *(Vector*)pVertices[11].position + vAcross;
        pVertices[13].color = nEdgeColor;
        *(Vector*)pVertices[14].position = *(Vector*)pVertices[1].position;
        pVertices[14].color = nEdgeColor;
        *(Vector*)pVertices[15].position = *(Vector*)pVertices[13].position + vAcross * 0.25f;
        pVertices[15].color = nEdgeColor;
        D3DRender::UnlockPool(nVertexToken);
        D3DRender::RenderObjectsVC((Aurora::AuroraPrimitiveTypes)Aurora::PRIMITIVE_TRIANGLE_STRIP, nVertexToken, 16);
        D3DRender::Enable(Aurora::ENABLE_CULL_FACE);
    }
}

//
// PC 0x005E5800
void Scene::RenderFullScreenShadows(PartLight* pLight, float fLeft, float fBottom, float fRight, float fTop, int nStencil)
{
    if (g_SaveShadowStencil)
    {
        RenderSystem::SaveStencilBuffer();
        g_SaveShadowStencil = false;
    }
    IDirect3DDevice9* pDevice = D3DRender::cm_lpd3dDevice;
    IDirect3DSurface9* pBackBuffer;
    IDirect3DSurface9* pDepthBuffer;
    IDirect3DSurface9* pTextureSurface;
    IDirect3DSurface9* pSavedDepthBuffer = NULL;
    D3DVIEWPORT9 viewport;
    HRESULT hResult;
    if (g_bShadowBlurThisFrame)
    {
        pDevice->GetViewport(&viewport);
        pDevice->GetRenderTarget(0, &pBackBuffer);
        pDevice->GetDepthStencilSurface(&pDepthBuffer);
        D3DRender::cm_FrameBufTargetTexture->GetSurfaceLevel(0, &pTextureSurface);
        if (RenderSystem::pCurDev->m_cIdentifier.VendorId != PCI_VENDOR_ATI)
        {
            IDirect3DSurface9* pTextureDepthBuffer = D3DRender::cm_TextureDepthBuffer;
            pTextureDepthBuffer->AddRef();
            D3DRender::EndScene(FALSE);
            hResult = pDevice->StretchRect(pDepthBuffer, NULL, pTextureDepthBuffer, NULL, D3DTEXF_NONE);
            RenderSystem::LogError(hResult, __FILE__, __LINE__);
            D3DRender::BeginScene();
            IDirect3DSurface9* pOldDepthBuffer = pDepthBuffer;
            pDepthBuffer = pTextureDepthBuffer;
            pSavedDepthBuffer = pOldDepthBuffer;
        }
    }

    D3DRender::Enable(Aurora::ENABLE_STENCIL_TEST);
    D3DRender::SetStencilFunc(Aurora::CMP_LEQUAL, 1 << (nStencil - 1), 0xFFFFFFFF);
    D3DRender::SetStencilOp(Aurora::STENCIL_KEEP, Aurora::STENCIL_KEEP, Aurora::STENCIL_KEEP);
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    D3DRender::SetStencilMask(0);
    D3DRender::Disable(Aurora::ENABLE_DEPTH_TEST);
    D3DRender::Enable(Aurora::ENABLE_ALPHA_TEST);
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_PERSPECTIVE);
    D3DRender::PushCurrentMatrix();
    D3DRender::SetOrthoTransform(0.0, fRight, 0.0, fTop, -1.0, 1.0);
    D3DRender::SetTransform((Aurora::AuroraTransStates)Aurora::TRANSFORM_PERSPECTIVE);
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_PROJECTION);
    D3DRender::PushCurrentMatrix();
    D3DRender::LoadMatrixIdentity();
    D3DRender::SetTransform((Aurora::AuroraTransStates)Aurora::TRANSFORM_PROJECTION);
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    D3DRender::PushCurrentMatrix();
    D3DRender::LoadMatrixIdentity();
    D3DRender::SetTransform((Aurora::AuroraTransStates)Aurora::TRANSFORM_MODELVIEW);

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
    static unsigned long nVertexToken = D3DRender::RequestPool(Aurora::POOL_VERTEX, 4 * sizeof(RenderVertexVC), AurDirectX::RequestPoolManager::POOL_DYNAMIC | AurDirectX::RequestPoolManager::POOL_COLOR, POOL_FORMAT_VC, &nVertexToken);
    RenderVertexVC* pVertices = (RenderVertexVC*)D3DRender::LockPool(nVertexToken, 0, 0, D3DLOCK_DISCARD);
    float fRed = pLight->m_vShadowColor.m_fX;
    float fGreen = pLight->m_vShadowColor.m_fY;
    float fBlue = pLight->m_vShadowColor.m_fZ;
    DWORD nColor = (int)(m_FocusGob.m_pLightContainer->m_fShadowAlpha * 255.0f);
    nColor = (nColor << 8) | (int)(fRed * 255.0f);
    nColor = (nColor << 8) | (int)(fGreen * 255.0f);
    nColor = (nColor << 8) | (int)(fBlue * 255.0f);
    if (g_bShadowBlurThisFrame)
    {
        // The shadow goes to the frame buffer texture first and is blurred from there.
        hResult = pDevice->SetRenderTarget(0, pTextureSurface);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
        hResult = pDevice->SetDepthStencilSurface(pDepthBuffer);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
        hResult = pDevice->SetViewport(&viewport);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
        D3DRender::OnViewportChanged();
        hResult = pDevice->Clear(0, NULL, D3DCLEAR_TARGET, 0, 0.0f, 0);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
    }
    fLeft = -fLeft;
    fBottom = -fBottom;
    pVertices[0].position[0] = -fLeft;
    pVertices[0].position[1] = -fBottom;
    //
    //
    pVertices[0].position[2] = 0.0f;
    pVertices[0].color = nColor;
    pVertices[1].position[0] = fRight;
    pVertices[1].position[1] = -fBottom;
    pVertices[1].position[2] = 0.0f;
    pVertices[1].color = nColor;
    pVertices[2].position[0] = -fLeft;
    pVertices[2].position[1] = fTop;
    pVertices[2].position[2] = 0.0f;
    pVertices[2].color = nColor;
    pVertices[3].position[0] = fRight;
    pVertices[3].position[1] = fTop;
    pVertices[3].position[2] = 0.0f;
    pVertices[3].color = nColor;
    D3DRender::UnlockPool(nVertexToken);
    D3DRender::RenderObjectsVC((Aurora::AuroraPrimitiveTypes)Aurora::PRIMITIVE_TRIANGLE_STRIP, nVertexToken, 4);
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
    if (g_bShadowBlurThisFrame)
    {
        pDevice->SetRenderState(D3DRS_COLORWRITEENABLE, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN |
                                                        D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA);
        hResult = pDevice->SetRenderTarget(0, pBackBuffer);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);

        if (pSavedDepthBuffer)
        {
            hResult = pDevice->SetDepthStencilSurface(pSavedDepthBuffer);
            RenderSystem::LogError(hResult, __FILE__, __LINE__);
        }
        pDevice->SetViewport(&viewport);
        D3DRender::OnViewportChanged();
        pDevice->SetTexture(0, D3DRender::cm_FrameBufTargetTexture);
        pDevice->SetTexture(1, D3DRender::cm_FrameBufTargetTexture);
        pDevice->SetTexture(2, D3DRender::cm_FrameBufTargetTexture);
        pDevice->SetTexture(3, D3DRender::cm_FrameBufTargetTexture);
        D3DRender::EnableStandardVertexShader(POOL_FORMAT_VT4);
        D3DRender::cm_VertexProgramManager.SetFFDiffuseColor(1.0f, 1.0f, 1.0f, 1.0f);
        D3DRender::SetUpMatrixConstantsForShaders();
        D3DRender::EnablePixelShaders(PIXEL_SHADER_FULL_SCREEN_SHADOW, true, NULL, NULL, NULL, NULL);
        D3DRender::Disable(Aurora::ENABLE_STENCIL_TEST);
        float afWeights[4] = {0.35f, 0.35f, 0.35f, 0.35f};
        D3DRender::SetPixelShaderConstant(0, afWeights, 1);
        float afColor[4] = {fRed, fGreen, fBlue, 1.0f};
        D3DRender::SetPixelShaderConstant(1, afColor, 1);
        D3DRender::BeginImmediatePrimitive((Aurora::AuroraPrimitiveTypes)Aurora::PRIMITIVE_TRIANGLES);
        float fTexel = 1.0f / (float)viewport.Width;
        float fOffset = fTexel + fTexel;
        float fU0 = (1.0f - fLeft) * 0.5f;
        float fV0 = (1.0f - fBottom) * 0.5f;
        float fU1 = (fRight + 1.0f) * 0.5f;
        float fV1 = (fTop + 1.0f) * 0.5f;
        float fX = ((fRight + 1.0f) * ((float)g_nScreenWidth * 0.5f)) * fTexel;
        SHADOW_BLUR_VERTEX(0.0f, fV0 + fV1, -fLeft, -fBottom);
        SHADOW_BLUR_VERTEX(fU0 + fU1, fV0 + fV1, fX, -fBottom);
        SHADOW_BLUR_VERTEX(0.0f, fV0, -fLeft, fTop);
        SHADOW_BLUR_VERTEX(0.0f, fV0, -fLeft, fTop);
        SHADOW_BLUR_VERTEX(fU0 + fU1, fV0 + fV1, fX, -fBottom);
        SHADOW_BLUR_VERTEX(fU0 + fU1, fV0, fX, fTop);
        D3DRender::EndImmediatePrimitive(0xFFFFFFFF);
        D3DRender::EnablePixelShaders(PIXEL_SHADER_FULL_SCREEN_SHADOW, false, NULL, NULL, NULL, NULL);
        pDevice->SetTexture(0, NULL);
        pDevice->SetTexture(1, NULL);
        pDevice->SetTexture(2, NULL);
        pDevice->SetTexture(3, NULL);
        pBackBuffer->Release();
        pTextureSurface->Release();
        pDepthBuffer->Release();
        if (pSavedDepthBuffer)
            pSavedDepthBuffer->Release();
    }
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_PERSPECTIVE);
    D3DRender::PopCurrentMatrix();
    D3DRender::SetTransform((Aurora::AuroraTransStates)Aurora::TRANSFORM_PERSPECTIVE);
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_PROJECTION);
    D3DRender::PopCurrentMatrix();
    D3DRender::SetTransform((Aurora::AuroraTransStates)Aurora::TRANSFORM_PROJECTION);
    D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    D3DRender::PopCurrentMatrix();
    D3DRender::SetTransform((Aurora::AuroraTransStates)Aurora::TRANSFORM_MODELVIEW);
    D3DRender::Enable(Aurora::ENABLE_DEPTH_TEST);
    D3DRender::Disable(Aurora::ENABLE_ALPHA_TEST);
    D3DRender::Enable(Aurora::ENABLE_STENCIL_TEST);
}

// PC 0x005E63A0
void Scene::RenderStencilShadowsForThisLight(PartLight& light, float fOpacity, int nStencil)
{
    float fRadius = light.m_fRadius;
    if (light.m_fShadowRadius > 0.0f)
    {
        fRadius = light.m_fShadowRadius;
    }
    if (fRadius == 0.0f)
    {
        return;
    }

    static unsigned long nVertexToken = D3DRender::RequestPool(Aurora::POOL_VERTEX, STENCIL_SHADOW_VERTICES * sizeof(RenderVertexVC), AurDirectX::RequestPoolManager::POOL_DYNAMIC | AurDirectX::RequestPoolManager::POOL_COLOR, POOL_FORMAT_VC, &nVertexToken);
    RenderVertexVC* pVertices = (RenderVertexVC*)D3DRender::LockPool(nVertexToken, 0, 0, D3DLOCK_DISCARD);
    if (fRadius > STENCIL_SHADOW_MAXIMUM_RADIUS)
    {
        pVertices[0].position[0] = m_vSceneFocus.m_fX;
        pVertices[0].position[1] = m_vSceneFocus.m_fY;
        pVertices[0].position[2] = m_vSceneFocus.m_fZ;
        fRadius = STENCIL_SHADOW_MAXIMUM_RADIUS;
    }
    else
    {
        float fHeight = (float)fabs(light.m_vWorldPosition.m_fZ - m_vSceneFocus.m_fZ);
        float fRadiusSquared = fRadius * fRadius - fHeight * fHeight;
        if (fRadiusSquared < 0.0f)
        {
            fRadiusSquared = 0.0f;
        }
        pVertices[0].position[0] = light.m_vWorldPosition.m_fX;
        pVertices[0].position[1] = light.m_vWorldPosition.m_fY;
        pVertices[0].position[2] = m_vSceneFocus.m_fZ;
        fRadius = (float)sqrt(fRadiusSquared);
    }

    D3DRender::SetStencilFunc(Aurora::CMP_LEQUAL, 1 << (nStencil - 1), 0xFFFFFFFF);
    D3DRender::SetStencilOp(Aurora::STENCIL_KEEP, Aurora::STENCIL_KEEP, Aurora::STENCIL_KEEP);
    D3DRender::Disable(Aurora::ENABLE_DEPTH_TEST);
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);

    float fRed = light.m_vShadowColor.m_fX;
    float fGreen = light.m_vShadowColor.m_fY;
    float fBlue = light.m_vShadowColor.m_fZ;
    int nAlpha = (int)((fOpacity * STENCIL_SHADOW_OPACITY) * 255.0f);
    pVertices[0].color = (((((nAlpha << 8) | (int)(fRed * 255.0f)) << 8) | (int)(fGreen * 255.0f)) << 8) | (int)(fBlue * 255.0f);
    DWORD nEdgeColor = ((((int)(fRed * 255.0f) << 8) | (int)(fGreen * 255.0f)) << 8) | (int)(fBlue * 255.0f);
    for (int i = 0; i < STENCIL_SHADOW_VERTICES - 1; i++)
    {
        float fAngle = i * STENCIL_SHADOW_ANGLE_STEP;
        pVertices[i + 1].position[0] = (float)cos(fAngle) * fRadius + pVertices[0].position[0];
        pVertices[i + 1].position[1] = (float)sin(fAngle) * fRadius + pVertices[0].position[1];
        pVertices[i + 1].position[2] = m_vSceneFocus.m_fZ;
        pVertices[i + 1].color = nEdgeColor;
    }
    D3DRender::RenderObjectsVC(Aurora::PRIMITIVE_TRIANGLE_FAN, nVertexToken, STENCIL_SHADOW_VERTICES);
    D3DRender::UnlockPool(nVertexToken);
    D3DRender::Enable(Aurora::ENABLE_DEPTH_TEST);
}

float CAurRenderOptions::GetClothLODFarDefault()
{
    return 24.0f;
}

float CAurRenderOptions::GetClothLODFar()
{
    return clothlodfar;
}
// PC 0x005E6690
void CAurRenderOptions::SetClothLODFar(float fDistance)
{
    clothlodfar = fDistance;
}

// PC 0x005E9950
void Scene::DoClothBucket()
{
    bool bAnimating = IsAnimating();
    for (int i = 0; i < g_clothbucket.GetSize(); i++)
    {
        if (bAnimating && !m_bRendered)
        {
            if (g_clothbucket[i]->m_pAurObject->m_fLODDistance < clothlodfar)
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
            D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(PARAM_RIMLIGHT_COLOR, vRimLightColor, 1);
            D3DXVECTOR4 vRimLightPosition(pGob->m_vRimLightPosition.m_fX, pGob->m_vRimLightPosition.m_fY,
                                          pGob->m_vRimLightPosition.m_fZ, 1.0f);
            D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(PARAM_RIMLIGHT_POSITION, vRimLightPosition, 1);
        }
        g_clothbucket[i]->DrawFromBucket(false);
    }
}
// PC 0x005E9AD0
void Scene::DoEmitterBucket()
{
    D3DRender::ClearStencilValue(0);
    D3DRender::SetStencilMask(STENCIL_WRITE_MASK);
    D3DRender::Clear(CLEAR_STENCIL);
    if (enableemitters)
    {
        SortEmitters(g_emitterbucket);
        PartEmitter::StartEmitterLayer();
        for (int i = 0; i < g_emitterbucket.GetSize(); i++)
        {
            g_emitterbucket[i]->RenderFunc();
        }
        PartEmitter::StopEmitterLayer();
    }
}

// PC 0x005E66A0
int EmitterOrderCmp(const void* pFirst, const void* pSecond)
{
    PartEmitter* pEmitter1 = *(PartEmitter**)pFirst;
    PartEmitter* pEmitter2 = *(PartEmitter**)pSecond;
    float fDistance1;
    float fDistance2;
    bool bSameObject = pEmitter1->m_pAurObject && pEmitter1->m_pAurObject == pEmitter2->m_pAurObject;
    if (!bSameObject)
    {
        Vector vPosition1;
        if (pEmitter1->m_pAurObject)
            vPosition1 = pEmitter1->m_pAurObject->m_vPosition;
        else
            vPosition1 = pEmitter1->m_vPosition;
        Vector vPosition2;
        if (pEmitter2->m_pAurObject)
            vPosition2 = pEmitter2->m_pAurObject->m_vPosition;
        else
            vPosition2 = pEmitter2->m_vPosition;
        vPosition1.m_fX -= CurrentCamera->m_vPosition.m_fX;
        vPosition1.m_fY -= CurrentCamera->m_vPosition.m_fY;
        vPosition1.m_fZ -= CurrentCamera->m_vPosition.m_fZ;
        vPosition2.m_fX -= CurrentCamera->m_vPosition.m_fX;
        vPosition2.m_fY -= CurrentCamera->m_vPosition.m_fY;
        vPosition2.m_fZ -= CurrentCamera->m_vPosition.m_fZ;
        Vector vForward = -CurrentCamera->m_qOrientation.zdir();
        fDistance1 = fabsf(vForward * vPosition1);
        fDistance2 = fabsf(vForward * vPosition2);
        int nDistance1 = (int)(fDistance1 * 0.5f);
        int nDistance2 = (int)(fDistance2 * 0.5f);
        if (nDistance1 != nDistance2)
        {
            return nDistance1 > nDistance2 ? -1 : 1;
        }
    }
    if (pEmitter1->m_pAurObject && !pEmitter2->m_pAurObject)
    {
        return 1;
    }
    if (!pEmitter1->m_pAurObject && pEmitter2->m_pAurObject)
    {
        return -1;
    }
    if (pEmitter1->m_pAurObject)
    {
        if (!bSameObject)
        {
            if (fDistance1 > fDistance2)
            {
                return -1;
            }
            if (fDistance1 < fDistance2)
            {
                return 1;
            }
            return pEmitter1->m_pAurObject > pEmitter2->m_pAurObject ? -1 : 1;
        }
        MdlNodeEmitter* pNode1 = pEmitter1->m_pMdlNode->AsMdlNodeEmitter();
        MdlNodeEmitter* pNode2 = pEmitter2->m_pMdlNode->AsMdlNodeEmitter();
        if (pNode1->m_nRenderOrder < pNode2->m_nRenderOrder)
        {
            return -1;
        }
        if (pNode1->m_nRenderOrder > pNode2->m_nRenderOrder)
        {
            return 1;
        }
        if (pEmitter1->m_nBlendMode != PartEmitter::BLEND_OTHER && pEmitter2->m_nBlendMode == PartEmitter::BLEND_OTHER)
        {
            return -1;
        }
        if (pEmitter1->m_nBlendMode == PartEmitter::BLEND_OTHER && pEmitter2->m_nBlendMode != PartEmitter::BLEND_OTHER)
        {
            return 1;
        }
        return pEmitter1 > pEmitter2 ? -1 : 1;
    }
    else
    {
        if (pEmitter1->m_nBlendMode != PartEmitter::BLEND_OTHER && pEmitter2->m_nBlendMode == PartEmitter::BLEND_OTHER)
        {
            return -1;
        }
        if (pEmitter1->m_nBlendMode == PartEmitter::BLEND_OTHER && pEmitter2->m_nBlendMode != PartEmitter::BLEND_OTHER)
        {
            return 1;
        }
        float fDifference = fDistance1 - fDistance2;
        if (fabs(fDifference) >= 0.01f)
        {
            if (fDifference > 0.0f)
            {
                return -1;
            }
            return 1;
        }
        return pEmitter1 > pEmitter2 ? -1 : 1;
    }
}

extern const int wireframe;
#define OCEAN_VIEW_WIDTH_SCALE 2.0503042f

class ISortEmittersContainer
{
public:
    // PC 0x005E6AD0
    virtual ~ISortEmittersContainer() {}
    virtual const Vector& GetPosition() const = 0;
    virtual PartEmitter** GetEmitterList() = 0;
    virtual int GetNumEmitters() const = 0;
    virtual void SortInternal() = 0;
    virtual unsigned int GetMemoryMarker() = 0;

    static Vector cm_vCameraPosition;
    static Vector cm_vCameraLook;
};

//
class MultipleSingleEmitterContainer : public ISortEmittersContainer
{
public:
    MultipleSingleEmitterContainer(const Vector& vPosition) : m_vPosition(vPosition) {}
    virtual ~MultipleSingleEmitterContainer() {}
    virtual const Vector& GetPosition() const { return m_vPosition; }
    virtual PartEmitter** GetEmitterList() { return m_lstEmitters.m_pList; }
    virtual int GetNumEmitters() const { return m_lstEmitters.m_nCount; }
    // PC 0x005EBDC0
    virtual void SortInternal()
    {
        qsort(m_lstEmitters.m_pList, m_lstEmitters.m_nCount, sizeof(PartEmitter*), SingleEmitterCompare);
    }
    // PC 0x005EBDE0
    virtual unsigned int GetMemoryMarker()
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
    virtual void AddEmitter(PartEmitter* pEmitter) { m_lstEmitters.Add(pEmitter); }

    List<PartEmitter*> m_lstEmitters;
    Vector m_vPosition;
};

class GobEmitterContainer : public ISortEmittersContainer
{
public:
    GobEmitterContainer(Gob* pGob) : m_pGob(pGob) { m_bPositionValid = false; }
    virtual ~GobEmitterContainer() {}
    // PC 0x005EBED0
    virtual const Vector& GetPosition() const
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
    virtual PartEmitter** GetEmitterList() { return m_lstEmitters.m_pList; }
    virtual int GetNumEmitters() const { return m_lstEmitters.m_nCount; }
    // PC 0x005EBF80
    virtual void SortInternal()
    {
        qsort(m_lstEmitters.m_pList, m_lstEmitters.m_nCount, sizeof(PartEmitter*), GobEmitterCompare);
    }
    virtual unsigned int GetMemoryMarker() { return (unsigned int)m_pGob; }
    // PC 0x005EBE90
    virtual void AddEmitter(PartEmitter* pEmitter)
    {
        m_lstEmitters.Add(pEmitter);
    }
    virtual Gob* GetGob() { return m_pGob; }

    List<PartEmitter*> m_lstEmitters;
    Gob* m_pGob;
    Vector m_vPosition;
    bool m_bPositionValid;
};

class SingleEmitterContainer : public ISortEmittersContainer
{
public:
    // PC 0x005E69E0
    SingleEmitterContainer(PartEmitter* pEmitter)
    {
        m_pEmitter = pEmitter;
        if (pEmitter->m_pAurObject == NULL)
        {
            m_vPosition = pEmitter->m_vPosition;
        }
        else
        {
            Quaternion qOrientation;
            pEmitter->GetWorld(m_vPosition, qOrientation);
        }
    }
    virtual ~SingleEmitterContainer() {}
    // PC 0x005E6A90
    virtual const Vector& GetPosition() const { return m_vPosition; }
    // PC 0x005E6AA0
    virtual PartEmitter** GetEmitterList()
    {
        return &m_pEmitter;
    }
    virtual int GetNumEmitters() const { return 1; }
    virtual void SortInternal() {}
    virtual unsigned int GetMemoryMarker() { return (unsigned int)m_pEmitter; }

    PartEmitter* m_pEmitter;
    Vector m_vPosition;
};

Vector ISortEmittersContainer::cm_vCameraPosition(0.0f, 0.0f, 0.0f);
Vector ISortEmittersContainer::cm_vCameraLook(1.0f, 0.0f, 0.0f);

// PC 0x005E6AE0
int ISortEmittersContainerCompare(const void* pA, const void* pB)
{
    ISortEmittersContainer* pContainerA = *(ISortEmittersContainer**)pA;
    ISortEmittersContainer* pContainerB = *(ISortEmittersContainer**)pB;
    Vector vOffsetA = pContainerA->GetPosition() - ISortEmittersContainer::cm_vCameraPosition;
    Vector vOffsetB = pContainerB->GetPosition() - ISortEmittersContainer::cm_vCameraPosition;
    float fDistanceA = vOffsetA * ISortEmittersContainer::cm_vCameraLook;
    float fDistanceB = vOffsetB * ISortEmittersContainer::cm_vCameraLook;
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

bool IsGobEmitter(PartEmitter* pEmitter)
{
    return pEmitter->m_pAurObject != NULL;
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
int GobEmitterCompare(const void* pFirst, const void* pSecond)
{
    PartEmitter* pEmitterA = *(PartEmitter**)pFirst;
    PartEmitter* pEmitterB = *(PartEmitter**)pSecond;
    MdlNodeEmitter* pNodeA = (MdlNodeEmitter*)pEmitterA->m_pMdlNode;
    MdlNodeEmitter* pNodeB = (MdlNodeEmitter*)pEmitterB->m_pMdlNode;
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

// PC 0x005EC020
void Scene::SortEmitters(List<PartEmitter*>& lstEmitters)
{
    if (g_nEmittersOldSort)
    {
        qsort(lstEmitters.m_pList, lstEmitters.m_nCount, sizeof(PartEmitter*), EmitterOrderCmp);
        return;
    }
    ISortEmittersContainer::cm_vCameraPosition = CurrentCamera->m_vPosition;
    ISortEmittersContainer::cm_vCameraLook = CurrentCamera->GetLookDir();
    // The emitters of one object stay together, the others are gathered by position.
    List<GobEmitterContainer*> lstGobEmitters;
    List<SingleEmitterContainer*> lstSingleEmitters;
    int i;
    for (i = 0; i < lstEmitters.m_nCount; i++)
    {
        PartEmitter* pEmitter = lstEmitters[i];
        if (pEmitter->m_pAurObject)
        {
            int j;
            for (j = 0; j < lstGobEmitters.m_nCount; j++)
            {
                if (lstGobEmitters[j]->GetGob() == pEmitter->m_pAurObject)
                    break;
            }
            if (j == lstGobEmitters.m_nCount)
                lstGobEmitters.Add(new GobEmitterContainer(pEmitter->m_pAurObject));
            GobEmitterContainer* pContainer = lstGobEmitters[j];
            if (pContainer)
                pContainer->AddEmitter(pEmitter);
        }
        else
        {
            lstSingleEmitters.Add(new SingleEmitterContainer(pEmitter));
        }
    }
    List<Vector> lstPositions;
    lstPositions.SetSize(lstSingleEmitters.m_nCount);
    for (i = 0; i < lstSingleEmitters.m_nCount; i++)
        lstPositions[i] = lstSingleEmitters[i]->GetPosition();
    List<Vector> lstUniquePositions;
    List<int> lstMap;
    RemoveDuplicatePoints(lstPositions, EMITTER_SAME_POSITION_TOLERANCE, lstUniquePositions, lstMap);
    List<MultipleSingleEmitterContainer*> lstMultipleEmitters;
    for (i = 0; i < lstMap.m_nCount; i++)
        lstMultipleEmitters.Add(new MultipleSingleEmitterContainer(lstUniquePositions[lstMap[i]]));
    for (i = 0; i < lstSingleEmitters.m_nCount; i++)
    {
        lstMultipleEmitters[lstMap[i]]->AddEmitter(*lstSingleEmitters[i]->GetEmitterList());
        delete lstSingleEmitters[i];
    }
    List<ISortEmittersContainer*> lstContainers;
    lstContainers.SetSize(lstMultipleEmitters.m_nCount + lstGobEmitters.m_nCount);
    lstContainers.m_nCount = 0;
    for (i = 0; i < lstMultipleEmitters.m_nCount; i++)
        lstContainers.Add(lstMultipleEmitters[i]);
    for (i = 0; i < lstGobEmitters.m_nCount; i++)
        lstContainers.Add(lstGobEmitters[i]);
    if (lstContainers.m_nCount > 0)
        qsort(lstContainers.m_pList, lstContainers.m_nCount, sizeof(ISortEmittersContainer*), ISortEmittersContainerCompare);
    for (i = 0; i < lstContainers.m_nCount; i++)
        lstContainers[i]->SortInternal();
    int nEmitter = 0;
    for (i = 0; i < lstContainers.m_nCount; i++)
    {
        PartEmitter** ppEmitters = lstContainers[i]->GetEmitterList();
        int nEmitters = lstContainers[i]->GetNumEmitters();
        for (int j = 0; j < nEmitters; j++)
            lstEmitters[nEmitter++] = ppEmitters[j];
    }
    for (i = 0; i < lstContainers.m_nCount; i++)
    {
        if (lstContainers[i] != (ISortEmittersContainer*)0xDDDDDDDD)
            delete lstContainers[i];
    }
}

// PC 0x005E6CA0
void SetShadowStencilBuffer()
{
    int nStencilBits = AurGetAvailableStencilBits();
    if (nStencilBits)
    {
        D3DRender::ClearStencilValue((1 << (nStencilBits - 1)) - 1);
    }
    D3DRender::SetStencilMask(STENCIL_WRITE_MASK);
    D3DRender::Clear(CLEAR_STENCIL);
}

static float Minimum(float fFirst, float fSecond)
{
    return fFirst < fSecond ? fFirst : fSecond;
}

// PC 0x005EC620
void Scene::DoHighlightTriggers(bool bAdditive)
{
    List<PartTrigger*> lstTriggers;
    int nStencilBits = AurGetAvailableStencilBits();
    if (nStencilBits == 0)
        return;
    m_fHighlightTime += DeltaT * 6.2831855f;
    D3DRender::Disable(Aurora::ENABLE_TEXTURE_2D);
    D3DRender::Disable(Aurora::ENABLE_LIGHTING);
    D3DRender::Disable(Aurora::ENABLE_ALPHA_TEST);
    int i = 0;
    while (i < g_triggerbucket.GetSize())
    {
        PartTrigger* pTrigger = g_triggerbucket[i];
        PartTrigger*& pBucketTrigger = g_triggerbucket[i];
        if (pTrigger->m_bHighlighted && bAdditive == pBucketTrigger->m_bHighlightReverse)
        {
            lstTriggers.Add(pBucketTrigger);
            i++;
        }
        else
            i++;
    }
    i = 0;
    while (i < lstTriggers.GetSize())
    {
        SetShadowStencilBuffer();
        D3DRender::Disable(Aurora::ENABLE_BLEND);
        D3DRender::SetStencilMask(TRIGGER_STENCIL_WRITE_MASK);
        D3DRender::Enable(Aurora::ENABLE_STENCIL_TEST);
        D3DRender::SetDepthMask(FALSE);
        D3DRender::SetColorMask(FALSE, FALSE, FALSE, FALSE);
        D3DRender::SetStencilFunc(Aurora::CMP_ALWAYS, TRIGGER_STENCIL_MASK, TRIGGER_STENCIL_MASK);
        D3DRender::SetStencilOp(Aurora::STENCIL_KEEP, Aurora::STENCIL_INCREMENT, Aurora::STENCIL_KEEP);
        Dx9State::SetRenderState(D3DRS_CULLMODE, cullTranslationTable[0]);
        lstTriggers[i]->DrawVolume();
        D3DRender::SetStencilOp(Aurora::STENCIL_KEEP, Aurora::STENCIL_DECREMENT, Aurora::STENCIL_KEEP);
        Dx9State::SetRenderState(D3DRS_CULLMODE, cullTranslationTable[1]);
        lstTriggers[i]->DrawVolume();
        Dx9State::SetRenderState(D3DRS_CULLMODE, cullTranslationTable[1]);
        D3DRender::SetColorMask(TRUE, TRUE, TRUE, TRUE);
        {
            // The whole view is filled where the stencil says that the volume is.
            List<Vector> lstVertices;
            lstVertices.Add(normalize(cross(CurrentCamera->m_lstViewVolume[Camera::VIEW_PLANE_BOTTOM].m_vNormal,
                                            CurrentCamera->m_lstViewVolume[Camera::VIEW_PLANE_LEFT].m_vNormal)));
            lstVertices.Add(normalize(cross(CurrentCamera->m_lstViewVolume[Camera::VIEW_PLANE_RIGHT].m_vNormal,
                                            CurrentCamera->m_lstViewVolume[Camera::VIEW_PLANE_BOTTOM].m_vNormal)));
            lstVertices.Add(normalize(cross(CurrentCamera->m_lstViewVolume[Camera::VIEW_PLANE_TOP].m_vNormal,
                                            CurrentCamera->m_lstViewVolume[Camera::VIEW_PLANE_RIGHT].m_vNormal)));
            lstVertices.Add(normalize(cross(CurrentCamera->m_lstViewVolume[Camera::VIEW_PLANE_LEFT].m_vNormal,
                                            CurrentCamera->m_lstViewVolume[Camera::VIEW_PLANE_TOP].m_vNormal)));
            D3DRender::PushCurrentMatrix();
            float fZ = CurrentCamera->m_vPosition.m_fZ;
            float fY = CurrentCamera->m_vPosition.m_fY;
            float fX = CurrentCamera->m_vPosition.m_fX;
            D3DRender::Translate(fX, fY, fZ);
            D3DRender::Enable(Aurora::ENABLE_BLEND);
            D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
            D3DRender::SetStencilFunc(Aurora::CMP_LEQUAL, 1 << (nStencilBits - 1), 0xFFFFFFFF);
            D3DRender::SetStencilOp(Aurora::STENCIL_KEEP, Aurora::STENCIL_KEEP, Aurora::STENCIL_KEEP);
            PartTrigger* pTrigger = lstTriggers[i];
            if (pTrigger->m_bHighlightColor)
            {
                float fAlpha = (sinf(pTrigger->m_fHighlightBlend * m_fHighlightTime) + 1.0f) * pTrigger->m_fHighlightAlpha * 0.5f;
                float fBlue = pTrigger->m_fHighlightColorBlue;
                float fGreen = pTrigger->m_fHighlightColorGreen;
                float fRed = pTrigger->m_fHighlightColorRed;
                D3DRender::SetColor4f(fRed, fGreen, fBlue, fAlpha);
            }
            else
            {
                D3DRender::SetColorv(&pTrigger->m_fHighlightColorRed);
            }
            D3DRender::DrawFromVerts(Aurora::PRIMITIVE_QUADS, lstVertices);
            D3DRender::PopCurrentMatrix();
            D3DRender::Disable(Aurora::ENABLE_STENCIL_TEST);
            D3DRender::SetDepthMask(TRUE);
        }
        i++;
    }
    D3DRender::Enable(Aurora::ENABLE_ALPHA_TEST);
    D3DRender::Enable(Aurora::ENABLE_TEXTURE_2D);
    D3DRender::Enable(Aurora::ENABLE_LIGHTING);
}

// PC 0x005E9B90
void Scene::DoTriggerBucket()
{
    D3DRender::Disable(Aurora::ENABLE_BLEND);
    D3DRender::Disable(Aurora::ENABLE_TEXTURE_2D);
    D3DRender::Disable(Aurora::ENABLE_LIGHTING);
    for (int i = 0; i < g_triggerbucket.GetSize(); i++)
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

// PC 0x005E6D30
void Scene::RenderMotionBlur()
{
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_COLOR);
    D3DRender::SetDepthMask(FALSE);
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    DoBlurBuckets();
    D3DRender::SetDepthMask(TRUE);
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

Scene* GetHighestPriorityScene()
{
    Scene* pScene = FindScene("scene");
    if (pScene == NULL)
        pScene = FindScene("mainscene");
    if (pScene == NULL && Scenes.GetSize() > 0)
        pScene = Scenes[0];
    return pScene;
}

int GetNumScenes()
{
    return Scenes.m_nCount;
}

Scene* GetScene(int nScene)
{
    return Scenes[nScene];
}

char* fogcolor(char* sArguments)
{
    float fRed;
    float fGreen;
    float fBlue;

    if (sscanf(sArguments, "%f%f%f", &fRed, &fGreen, &fBlue) >= 3)
    {
        for (int i = 0; i < Scenes.m_nCount; i++)
        {
            Scenes[i]->m_vFogColor.m_fX = fRed;
            Scenes[i]->m_vFogColor.m_fY = fGreen;
            Scenes[i]->m_vFogColor.m_fZ = fBlue;
        }
    }
    Scene* pScene = GetHighestPriorityScene();
    if (pScene == NULL)
    {
        return "No current scene.";
    }
    sprintf(g_sConsoleBuffer, "%f %f %f", pScene->m_vFogColor.m_fX, pScene->m_vFogColor.m_fY, pScene->m_vFogColor.m_fZ);
    return g_sConsoleBuffer;
}

char* fognear(char* sArguments)
{
    float fNear;

    if (sscanf(sArguments, "%f", &fNear) > 0)
    {
        for (int i = 0; i < Scenes.m_nCount; i++)
        {
            Scenes[i]->m_fFogNear = fNear;
        }
    }
    Scene* pScene = GetHighestPriorityScene();
    if (pScene == NULL)
    {
        return "No current scene.";
    }
    sprintf(g_sConsoleBuffer, "%f", pScene->m_fFogNear);
    return g_sConsoleBuffer;
}

char* fogfar(char* sArguments)
{
    float fFar;

    if (sscanf(sArguments, "%f", &fFar) > 0)
    {
        for (int i = 0; i < Scenes.m_nCount; i++)
        {
            Scenes[i]->m_fFogFar = fFar;
        }
    }
    Scene* pScene = GetHighestPriorityScene();
    if (pScene == NULL)
    {
        return "No current scene.";
    }
    sprintf(g_sConsoleBuffer, "%f", pScene->m_fFogFar);
    return g_sConsoleBuffer;
}

char* fogenabled(char* sArguments)
{
    int bEnabled;

    if (sscanf(sArguments, "%d", &bEnabled) > 0)
    {
        for (int i = 0; i < Scenes.m_nCount; i++)
        {
            Scenes[i]->m_bFog = bEnabled;
        }
    }
    Scene* pScene = GetHighestPriorityScene();
    if (pScene == NULL)
    {
        return "No current scene.";
    }
    sprintf(g_sConsoleBuffer, "%d", pScene->m_bFog);
    return g_sConsoleBuffer;
}

void Scene::SetOceanTesselation(int nHeight, int nWidth)
{
    m_nOceanGridHeight = nHeight;
    m_nOceanGridWidth = nWidth;
    if (m_nOceanVertexPool)
    {
        D3DRender::DeletePool(m_nOceanVertexPool);
        m_nOceanVertexPool = 0;
    }
    m_bOceanVertsValid = true;
}

// PC 0x005EFDA0
void Scene::SetupOceanVerts()
{
    int nColumns = m_nOceanGridHeight;
    int nRows = m_nOceanGridWidth;
    float fAspect = (float)g_nScreenWidth / (float)g_nScreenHeight;
    List<Vector> lstProfile;
    List<Vector> lstStrip;
    List<List<Vector> > lstColumns;
    lstColumns.SetSize(nColumns + 1);
    int i;
    int j;

    // A quarter of a circle from the horizon down to the camera, repeated across the screen.
    for (i = 0; i < nRows + 1; i++)
    {
        float fAngle = (float)i / (float)nRows * 1.5707964f;
        Matrix mRotation = Matrix(Vector(1.0f, 0.0f, 0.0f), Vector(0.0f, cosf(fAngle), -sinf(fAngle)),
                              Vector(0.0f, sinf(fAngle), cosf(fAngle)));
        lstProfile.Add(mRotation * Vector(0.0f, 1.0f, 0.0f));
    }
    for (j = 0; j <= nColumns; j++)
    {
        for (i = 0; i < lstProfile.GetSize(); i++)
        {
            lstColumns[j].Add(Vector(((float)j / (float)nColumns - 0.5f) * fAspect, 0.0f, 0.0f) + lstProfile[i]);
        }
    }

    // One strip that runs to and fro over the rows.
    bool bForward = true;
    for (i = lstProfile.GetSize() - 1; i > 0; i--)
    {
        if (bForward)
        {
            for (j = 0; j <= nColumns; j++)
            {
                Vector& vFar = lstColumns[j][i];
                lstStrip.Add(vFar + Vector(0.0f, 0.0f, -OCEAN_VERTEX_DROP));
                Vector& vNear = lstColumns[j][i - 1];
                lstStrip.Add(vNear + Vector(0.0f, 0.0f, -OCEAN_VERTEX_DROP));
            }
            Vector& vLast = lstColumns[nColumns - 1][i - 1];
            lstStrip.Add(vLast + Vector(0.0f, 0.0f, -OCEAN_VERTEX_DROP));
        }
        else
        {
            for (j = nColumns; j >= 0; j--)
            {
                Vector& vFar = lstColumns[j][i];
                lstStrip.Add(vFar + Vector(0.0f, 0.0f, -OCEAN_VERTEX_DROP));
                Vector& vNear = lstColumns[j][i - 1];
                lstStrip.Add(vNear + Vector(0.0f, 0.0f, -OCEAN_VERTEX_DROP));
            }
            Vector& vLast = lstColumns[0][i - 1];
            lstStrip.Add(vLast + Vector(0.0f, 0.0f, -OCEAN_VERTEX_DROP));
        }
        bForward = !bForward;
    }

    m_nOceanVertexCount = lstStrip.GetSize();
    int nSize = lstStrip.GetSize() * sizeof(Vector);
    m_nOceanVertexPool = D3DRender::RequestPool(Aurora::POOL_VERTEX, nSize, AurDirectX::RequestPoolManager::POOL_DYNAMIC | AurDirectX::RequestPoolManager::POOL_COLOR, POOL_FORMAT_POSITION, (unsigned long*)&m_nOceanVertexPool);
    static Vector* pvOceanRenderVerts;
    pvOceanRenderVerts = (Vector*)D3DRender::LockPool(m_nOceanVertexPool, 0, 0, D3DLOCK_DISCARD);
    for (i = 0; i < lstStrip.GetSize(); i++)
    {
        Vector& vVertex = lstStrip[i];
        pvOceanRenderVerts[i].m_fX = vVertex.m_fX;
        pvOceanRenderVerts[i].m_fY = vVertex.m_fY;
        pvOceanRenderVerts[i].m_fZ = vVertex.m_fZ;
    }
    int nPool = m_nOceanVertexPool;
    D3DRender::UnlockPool(nPool);
    if (m_pOceanMaterial == NULL)
    {
        m_pOceanMaterial = new CBaseMaterial;
        m_pOceanMaterial->SetTexture(0, "GG_OceanTex");
        m_pOceanMaterial->SetBumpMap("GG_OceanBump");
        m_pOceanMaterial->SetEnvMap("GG_OceanEnv");
        AurTextureMakeCurrent();
    }
    m_bOceanVertsValid = false;
}

char* oceanbounds(char* sArguments)
{
    Vector vMinimum(0.0f, 0.0f, 0.0f);
    Vector vMaximum(0.0f, 0.0f, 0.0f);
    if (sscanf(sArguments, "%f %f %f %f", &vMinimum.m_fX, &vMinimum.m_fY, &vMaximum.m_fX, &vMaximum.m_fY) == 4)
    {
        for (int i = 0; i < Scenes.GetSize(); i++)
            Scenes[i]->SetOceanBounds(vMinimum, vMaximum);
    }
    Scene* pScene = GetHighestPriorityScene();
    if (pScene == NULL)
        return "no scene";
    pScene->GetOceanBounds(&vMinimum, &vMaximum);
    sprintf(g_sConsoleBuffer, "%f, %f, %f, %f", vMinimum.m_fX, vMinimum.m_fY, vMaximum.m_fX, vMaximum.m_fY);
    return g_sConsoleBuffer;
}

// PC 0x005F0540
void Scene::RenderOceanPlane()
{
    if (!m_bOceanEnabled)
        return;
    // The angles between the horizon and the upper and the lower edge of the view.
    float fPitch = Pitch(CurrentCamera->m_qOrientation);
    Vector vLookDir = CurrentCamera->GetLookDir();
    float fAngle;
    if (vLookDir.m_fZ < 0.0f)
        fAngle = (fPitch - 90.0f) * 0.017453292f;
    else
        fAngle = (90.0f - fPitch) * 0.017453292f;
    if (CurrentCamera->m_vPosition.m_fZ < m_fOceanPlaneHeight)
        fAngle = -fAngle;
    float fHalfView = CurrentCamera->m_fViewAngle * 0.0087266462f;
    float fUpper = fHalfView + fAngle;
    if (fUpper < -1.5707964f)
        return;
    float fLower = fAngle - fHalfView;
    if (fLower > 0.0f)
        return;
    if (m_bOceanVertsValid)
        SetupOceanVerts();
    if (wireframe)
        D3DRender::SetPolygonRenderMode(0, Aurora::FILL_LINE);
    else
        D3DRender::SetPolygonRenderMode(0, Aurora::FILL_SOLID);
    D3DRender::Disable(Aurora::ENABLE_LIGHTING);
    D3DRender::SetBlendFunc(Aurora::BLEND_ONE_MINUS_SRC_ALPHA, Aurora::BLEND_SRC_ALPHA);
    D3DRender::Disable(Aurora::ENABLE_TEXTURE_2D);
    D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
    D3DRender::Disable(Aurora::ENABLE_ALPHA_TEST);
    if (!use2passocean)
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_OCEAN_PLANE]->Enable();
    else
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_OCEAN_PLANE_2PASS]->Enable();
    float fSide = 1.0f;
    if (CurrentCamera->m_vPosition.m_fZ < m_fOceanPlaneHeight)
    {
        fSide = -1.0f;
        D3DRender::SetFrontFace(1);
    }
    else
    {
        D3DRender::SetFrontFace(0);
    }
    float fHeading = atan2f(-vLookDir.m_fX, vLookDir.m_fY);
    Matrix heading(Vector(cosf(fHeading), sinf(fHeading), 0.0f), Vector(-sinf(fHeading), cosf(fHeading), 0.0f), Vector(0.0f, 0.0f, 1.0f));
    static float fTimeElapsed = 0.0f;
    fTimeElapsed += DeltaT * m_fEnvironmentSpeed;
    D3DRender::SetVertexShaderConstant(20, CurrentCamera->m_vPosition.m_fX, CurrentCamera->m_vPosition.m_fY, CurrentCamera->m_vPosition.m_fZ, 1.0f);
    D3DRender::SetVertexShaderConstant(22, 0.0f, 0.0f, 1.0f, -m_fOceanPlaneHeight);
    D3DRender::SetVertexShaderConstant(15, 1.0f, 1.0f, 0.0f, m_fOceanTiling);
    D3DRender::SetVertexShaderConstant(PARAM_MATERIAL_ILLUMINATION, 0.0f, 0.0f, 0.0f, 1.0f);
    D3DRender::SetVertexShaderConstant(PARAM_MATERIAL_DIFFUSE, 1.0f, 1.0f, 1.0f, 1.0f);
    D3DRender::SetVertexShaderConstant(PARAM_MATERIAL_AMBIENT, 1.0f, 1.0f, 1.0f, 1.0f);
    D3DRender::SetVertexShaderConstant(25, 0.0f, 0.5f, 1.0f, 2.0f);
    D3DRender::SetVertexShaderConstant(26, 4.0f, 1.5707964f, 3.1415927f, 6.2831855f);
    // The terms of the series for the sine and the cosine.
    D3DRender::SetVertexShaderConstant(27, 1.0f, -0.16161616f, 0.0083333f, -0.00019841f);
    D3DRender::SetVertexShaderConstant(28, -0.5f, 0.041666664f, -0.0013888889f, 2.4801588e-05f);
    float fScale = 1.0f / (m_fOceanClipFar - m_fOceanClipNear);
    D3DRender::SetVertexShaderConstant(29, 1.02f, 0.3f, fScale * -1.0f, fScale * m_fOceanClipFar);
    D3DRender::SetVertexShaderConstant(30, m_afOceanWaveHeights[0], m_afOceanWaveHeights[1], m_afOceanWaveHeights[2], m_afOceanWaveHeights[3]);
    D3DRender::SetVertexShaderConstant(31, m_afOceanWaveOffsets[0], m_afOceanWaveOffsets[1], m_afOceanWaveOffsets[2], m_afOceanWaveOffsets[3]);
    D3DRender::SetVertexShaderConstant(32, m_afOceanWaveFreqs[0], m_afOceanWaveFreqs[1], m_afOceanWaveFreqs[2], m_afOceanWaveFreqs[3]);
    D3DRender::SetVertexShaderConstant(33, m_afOceanWaveDirX[0], m_afOceanWaveDirX[1], m_afOceanWaveDirX[2], m_afOceanWaveDirX[3]);
    D3DRender::SetVertexShaderConstant(34, m_afOceanWaveDirY[0], m_afOceanWaveDirY[1], m_afOceanWaveDirY[2], m_afOceanWaveDirY[3]);
    D3DRender::SetVertexShaderConstant(35, fTimeElapsed, fSide, m_fOceanUVSpeed, m_fOceanFresnel);
    D3DRender::SetVertexShaderConstant(36, heading.m_vFirst.m_fX, heading.m_vSecond.m_fX, heading.m_vThird.m_fX, 1.0f);
    D3DRender::SetVertexShaderConstant(37, heading.m_vFirst.m_fY, heading.m_vSecond.m_fY, heading.m_vThird.m_fY, 1.0f);
    D3DRender::SetVertexShaderConstant(38, heading.m_vFirst.m_fZ, heading.m_vSecond.m_fZ, heading.m_vThird.m_fZ, 1.0f);
    float fHalfWidth = CurrentCamera->m_fViewAngle * 0.5f;
    float fWidth = (float)tan(fHalfWidth * 0.017453292f) * OCEAN_VIEW_WIDTH_SCALE;
    D3DRender::SetVertexShaderConstant(39, m_fOceanUVDirX, m_fOceanUVDirY, 1.0f, fWidth);
    D3DRender::SetVertexShaderConstant(40, m_vOceanMinimum.m_fX, m_vOceanMinimum.m_fY, m_vOceanMaximum.m_fX, m_vOceanMaximum.m_fY);
    D3DRender::SetMipMapLODBias(0, 0.0f);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPY_SHINY_ENABLE, true, m_pOceanMaterial->m_pBumpMap, NULL, NULL, m_pOceanMaterial->m_pEnvMap);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPY_SHINY_OCEAN, true, NULL, NULL, NULL, NULL);
    // Only the rows between the two angles are drawn; every second vertex starts a row.
    int nLast;
    if (fUpper > 0.0f)
        nLast = m_nOceanGridWidth;
    else
        nLast = m_nOceanGridWidth - (int)(((float)m_nOceanGridWidth * fUpper * -0.63661975f) + 0.5f);
    int nFirst;
    if (fLower < -1.5707964f)
        nFirst = 0;
    else
        nFirst = m_nOceanGridWidth - (int)(((float)m_nOceanGridWidth * fLower * -0.63661975f) + 0.5f);
    int nRowVertices = 2 * m_nOceanGridHeight + 3;
    int nCount = nRowVertices * (nLast - nFirst);
    int nStart = nFirst * nRowVertices;
    if (nCount > 0)
    {
        if (nStart % 2 != 0)
        {
            nStart--;
            nCount++;
        }
        D3DRender::RenderObjectsV(Aurora::PRIMITIVE_TRIANGLE_STRIP, m_nOceanVertexPool, nCount, nStart);
    }
    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPY_SHINY_OCEAN, false, NULL, NULL, NULL, NULL);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPY_SHINY_ENABLE, false, NULL, NULL, NULL, NULL);
    D3DRender::SetFrontFace(1);
    D3DRender::Enable(Aurora::ENABLE_CULL_FACE);
    D3DRender::Enable(Aurora::ENABLE_LIGHTING);
    D3DRender::Enable(Aurora::ENABLE_TEXTURE_2D);
    D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
    D3DRender::Enable(Aurora::ENABLE_ALPHA_TEST);
    D3DRender::SetMipMapLODBias(0, currentscene->m_fMipMapLODBias);
}

// PC 0x005F1190
void Scene::RenderLensFlares()
{
    static unsigned long renderListToken = D3DRender::RequestPool(Aurora::POOL_VERTEX, 4 * sizeof(RenderVertexVTC), AurDirectX::RequestPoolManager::POOL_DYNAMIC | AurDirectX::RequestPoolManager::POOL_COLOR, POOL_FORMAT_VTC, &renderListToken);
    List<PartLight*> lights(m_pLightManager->m_lstLensFlareLights);
    Vector vImpact(0.0f, 0.0f, 0.0f);
    bool bRenderStateSet = false;
    int bFogEnabled = false;
    for (int i = 0; i < lights.m_nCount; i++)
    {
        PartLight* pLight = lights[i];
        MdlNodeLight* pNode = (MdlNodeLight*)pLight->m_pMdlNode;
        if (pNode->m_lstTextures.m_nCount == 0)
            continue;
        Vector vToLight = pLight->m_vWorldPosition - CurrentCamera->m_vPosition;
        float fLightDistance = magnitude(vToLight);
        if (fLightDistance > ((MdlNodeLight*)pLight->m_pMdlNode)->m_fFlareRadius)
            continue;
        if ((vToLight / fLightDistance) * CurrentCamera->GetLookDir() < LENS_FLARE_MINIMUM_FACING)
            continue;
        if (hitcheckflare && pNode->m_bFlareHitCheck == TRUE)
        {
            CHitInfo hitInfo(0, 0);
            hitInfo.m_nResult = 1;
            hitInfo.m_nFlags = 0;
            hitInfo.m_bHitGeometry = false;
            hitInfo.m_bIgnoreCutSceneObjects = false;
            hitInfo.m_bHitCollisions = true;
            hitInfo.m_bVisibleObjectsOnly = true;
            hitInfo.SetMaterialRequirement(AURORA_FACE_MATERIAL_GRASS, true);
            int nHit = HitCheck(CurrentCamera->m_vPosition, pLight->m_vWorldPosition, &vImpact, &hitInfo);
            if (nHit)
            {
                if (g_bRimLightFadeEnabled)
                    pLight->m_fFlareFade = Maximum(pLight->m_fFlareFade - DeltaT * LENS_FLARE_FADE_SPEED, 0.0f);
                else
                    pLight->m_fFlareFade = 0.0f;
                if (pLight->m_fFlareFade == 0.0f)
                    continue;
            }
            else
            {
                if (g_bRimLightFadeEnabled)
                    pLight->m_fFlareFade = Minimum(pLight->m_fFlareFade + DeltaT * LENS_FLARE_FADE_SPEED, 1.0f);
                else
                    pLight->m_fFlareFade = 1.0f;
            }
        }
        if (!bRenderStateSet)
        {
            // Only a scene with a flare in view pays for the change of the state.
            D3DRender::Disable(Aurora::ENABLE_LIGHTING);
            D3DRender::Disable(Aurora::ENABLE_DEPTH_TEST);
            D3DRender::SetBlendFunc(Aurora::BLEND_ONE, Aurora::BLEND_ONE);
            if (m_bFog)
            {
                bFogEnabled = D3DRender::IsEnabled(Aurora::ENABLE_FOG);
                D3DRender::Disable(Aurora::ENABLE_FOG);
            }
            D3DRender::SetMatrixMode(Aurora::TRANSFORM_PROJECTION);
            D3DRender::PushCurrentMatrix();
            D3DRender::LoadMatrixIdentity();
            D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
            D3DRender::PushCurrentMatrix();
            D3DRender::LoadMatrixIdentity();
            D3DRender::Translate(0.0f, 0.0f, -2.0f);
            D3DRender::EnablePixelShaders(PIXEL_SHADER_NONE, true, NULL, NULL, NULL, NULL);
            bRenderStateSet = true;
        }
        Vector vDirection = -CurrentCamera->m_qOrientation * (pLight->m_vWorldPosition - CurrentCamera->m_vPosition);
        float fDistance = magnitude(vDirection);
        vDirection = vDirection / fDistance;
        float fFacing = Maximum(vDirection * Vector(0.0f, 0.0f, -1.0f), 0.0f);
        fFacing *= fFacing;
        vDirection = planelineintersection(Vector(0.0f, 0.0f, -1.0f), 2.0f, Vector(), vDirection);
        vDirection = -vDirection;
        for (int j = 0; j < pNode->m_lstTextures.GetSize(); j++)
        {
            bCareAboutLum = false;
            pNode->m_lstTextures[j]->Bind();
            bCareAboutLum = true;
            Vector vPosition;
            vPosition = pNode->m_lstFlarePositions[j] * vDirection;
            Vector vColor;
            vColor = (pNode->m_lstFlareColorShifts[j] + pLight->m_vColor) * pLight->m_fFlareFade * fFacing *
                            (pNode->m_fFlareRadius - fDistance) / pNode->m_fFlareRadius;
            if (vColor.m_fX < 0.0f)
                vColor.m_fX = 0.0f;
            else if (vColor.m_fX > 1.0f)
                vColor.m_fX = 1.0f;
            if (vColor.m_fY < 0.0f)
                vColor.m_fY = 0.0f;
            else if (vColor.m_fY > 1.0f)
                vColor.m_fY = 1.0f;
            if (vColor.m_fZ < 0.0f)
                vColor.m_fZ = 0.0f;
            else if (vColor.m_fZ > 1.0f)
                vColor.m_fZ = 1.0f;
            float fSize = pNode->m_lstFlareSizes[j] / pNode->m_fFlareRadius * (pNode->m_fFlareRadius - fDistance) *
                          LENS_FLARE_SIZE;
            D3DRender::PushCurrentMatrix();
            D3DRender::Translate(vPosition.m_fX, vPosition.m_fY, 0.0f);
            RenderVertexVTC* pVertices = (RenderVertexVTC*)D3DRender::LockPool(renderListToken, 0, 0, D3DLOCK_DISCARD);
            int nRed, nGreen, nBlue;
            roundToInt(nRed, vColor.m_fX * 255.0f);
            roundToInt(nGreen, vColor.m_fY * 255.0f);
            roundToInt(nBlue, vColor.m_fZ * 255.0f);
            unsigned long nColor = nBlue | ((nGreen | ((nRed | (0xFFFFFF << 8)) << 8)) << 8);
            for (int k = 0; k < 4; k++)
            {
                pVertices[k].color = nColor;
                pVertices[k].u = (k == 0 || k == 3) ? 0.0f : 1.0f;
                pVertices[k].v = k < 2 ? 0.0f : 1.0f;
                pVertices[k].position[0] = (k == 0 || k == 3) ? -fSize : fSize;
                pVertices[k].position[1] = k < 2 ? -fSize : fSize;
                pVertices[k].position[2] = 0.0f;
            }
            D3DRender::UnlockPool(renderListToken);
            D3DRender::RenderObjectsVTCQuad(renderListToken, 4);
            D3DRender::PopCurrentMatrix();
        }
    }
    if (bRenderStateSet)
    {
        D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
        D3DRender::Enable(Aurora::ENABLE_DEPTH_TEST);
        D3DRender::Enable(Aurora::ENABLE_LIGHTING);
        if (m_bFog && bFogEnabled)
            D3DRender::Enable(Aurora::ENABLE_FOG);
        D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
        D3DRender::PopCurrentMatrix();
        D3DRender::SetMatrixMode(Aurora::TRANSFORM_PROJECTION);
        D3DRender::PopCurrentMatrix();
        D3DRender::EnablePixelShaders(PIXEL_SHADER_NONE, false, NULL, NULL, NULL, NULL);
    }
}

#define GOB_FLAG_RENDER_PERSONAL_SPACE 0x04000000
#define AUR_PERSONAL_SPACE_ORIGIN_RADIUS 0.001f

void RenderPersonalSpace(Scene* pScene)
{
    D3DRender::Disable(Aurora::ENABLE_DEPTH_TEST);
    for (int i = 0; i < Scene::NUM_OBJECT_LISTS; i++)
    {
        for (int j = 0; j < pScene->m_alstObjects[i].GetSize(); j++)
        {
            Gob* pGob = pScene->m_alstObjects[i][j];
            if (pGob->GetObjectFlags(GOB_FLAG_RENDER_PERSONAL_SPACE) && pGob->m_fPersonalSpaceRadius > 0.0f)
            {
                pGob->DoStringEvent("GetPersonalRadius", &pGob->m_fPersonalSpaceRadius);
                Vector vPosition = pGob->m_vPosition;
                Vector vColor(1.0f, 0.6f, 1.0f);
                D3DRender::DrawSphereBound(AUR_PERSONAL_SPACE_ORIGIN_RADIUS, vPosition, vColor, 1.0f, false);
                D3DRender::DrawSphereBound(pGob->m_fPersonalSpaceRadius, vPosition, vColor, 1.0f, false);
            }
        }
    }
    D3DRender::Enable(Aurora::ENABLE_DEPTH_TEST);
}

void RenderDrawableSquares()
{
    D3DRender::RenderDrawableSquares();
}

void RenderPaths(Scene* pScene)
{
}

void Scene::RenderRoomBBoxes()
{
}

// PC 0x005ECEB0
void Scene::UpdateEmitters()
{
    List<PartEmitter*> lstEmitters;
    m_pSceneManager->GetAllEmitters(lstEmitters);
    for (int i = 0; i < lstEmitters.GetSize(); i++)
    {
        PartEmitter* pEmitter = lstEmitters[i];
        for (int j = 0; j < EMITTER_WARMUP_STEPS; j++)
        {
            pEmitter->AnimateParticles(0.1f);
        }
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
    currentscene = NULL;
}
// PC 0x005E6FE0
void Scene::RenderPreAnimation()
{
    VertexProgram::EnableCache(true);
    RenderStaticGeometry();
    if (use2passocean)
    {
        D3DRender::SetDepthMask(FALSE);
        RenderOceanPlane();
        D3DRender::SetDepthMask(TRUE);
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
    if (!use2passocean)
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
    if (use2passocean)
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
    currentscene = NULL;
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

// PC 0x005ECF60
void Scene::RunOneTimeInitializations()
{
    UpdateEmitters();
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

char* enablesaturation(char* sArguments)
{
    AurEnableSaturation();
    return "SUCCESS";
}

char* disablesaturation(char* sArguments)
{
    AurDisableSaturation();
    return "SUCCESS";
}

// PC 0x005ECF70
void Scene::RenderShadows()
{
    g_bShadowBlurThisFrame = enableshadowblur && D3DRender::GetFrameBufferTexturesLoaded();
    int nStencilBits = AurGetAvailableStencilBits();
    if (nStencilBits == 0)
        return;
    int nStencil = (1 << (nStencilBits - 1)) - 1;
    D3DRender::Disable(Aurora::ENABLE_TEXTURE_2D);
    D3DRender::Disable(Aurora::ENABLE_ALPHA_TEST);
    D3DRender::Disable(Aurora::ENABLE_LIGHTING);
    D3DRender::Enable(Aurora::ENABLE_STENCIL_TEST);
    D3DRender::SetDepthMask(FALSE);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_NORMAL);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    D3DRender::ClearStencilValue(nStencil);
    PartLight* pLight = m_FocusGob.m_pLightContainer->m_pShadowLight;
    if (pLight && pLight->m_vWorldPosition.m_fZ > m_vSceneFocus.m_fZ + SHADOW_LIGHT_MINIMUM_HEIGHT)
    {
        List<Gob*> lstCasters;
        List<Gob*> lstReceivers;
        GetShadowGobsForThisLight(*pLight, lstCasters, lstReceivers);
        if (lstCasters.m_nCount)
        {
            D3DRender::Enable(Aurora::ENABLE_DEPTH_TEST);
            D3DRender::SetColorMask(FALSE, FALSE, FALSE, FALSE);
            D3DVIEWPORT9 viewport;
            D3DRender::cm_lpd3dDevice->GetViewport(&viewport);
            D3DRender::EnablePixelShaders(PIXEL_SHADER_PASS_V0, true, NULL, NULL, NULL, NULL);
            D3DRender::SetStencilMask(0xFFFFFFFF);
            D3DRender::Clear(CLEAR_STENCIL);
            float fShadowRadius;
            if (pLight->m_fShadowRadius > 0.0f)
                fShadowRadius = pLight->m_fShadowRadius;
            else
                fShadowRadius = pLight->m_fRadius;
            fShadowRadiusHack = fShadowRadius;
            D3DRender::SetVertexShaderConstant(13, 1.0f, 0.0f, 0.0f, fShadowRadiusHack);
            if (gpushadows)
            {
                Vector vLight = -CurrentCamera->m_qOrientation * (pLight->m_vWorldPosition - CurrentCamera->m_vPosition);
                D3DRender::SetVertexShaderConstant(14, vLight.m_fX, vLight.m_fY, vLight.m_fZ, 1.0f);
            }
            D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
            for (int i = 0; i < lstCasters.m_nCount; i++)
                ProjectDynamicShadow(lstCasters[i], pLight);
            D3DRender::EnablePixelShaders(PIXEL_SHADER_PASS_V0, false, NULL, NULL, NULL, NULL);
            D3DRender::Enable(Aurora::ENABLE_STENCIL_TEST);
            D3DRender::Enable(Aurora::ENABLE_CULL_FACE);
            D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
            D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
            D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_DEPTHBIAS, 0);
            D3DRender::SetColorMask(TRUE, TRUE, TRUE, TRUE);
            D3DRender::SetStencilMask(0);
            float fScaleX = 1.0f / ((float)g_nScreenWidth * 0.5f);
            float fScaleY = 1.0f / ((float)g_nScreenHeight * 0.5f);
            RenderFullScreenShadows(pLight, (float)viewport.X * fScaleX - 1.0f, (float)viewport.Y * fScaleY - 1.0f,
                                    (float)viewport.Width * fScaleX - 1.0f, (float)viewport.Height * fScaleY - 1.0f, nStencilBits);
        }
    }
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_NORMAL);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
    D3DRender::SetDepthMask(TRUE);
    D3DRender::Enable(Aurora::ENABLE_TEXTURE_2D);
    D3DRender::Enable(Aurora::ENABLE_ALPHA_TEST);
    D3DRender::Enable(Aurora::ENABLE_LIGHTING);
    D3DRender::Disable(Aurora::ENABLE_STENCIL_TEST);
    D3DRender::Enable(Aurora::ENABLE_DEPTH_TEST);
    D3DRender::ClearStencilValue(0);
    D3DRender::Clear(CLEAR_STENCIL);
    D3DRender::SetStencilMask(STENCIL_WRITE_MASK);
    D3DRender::SetStencilFunc(Aurora::CMP_ALWAYS, 0, SHADOW_STENCIL_MASK);
    D3DRender::SetStencilOp(Aurora::STENCIL_ZERO, Aurora::STENCIL_ZERO, Aurora::STENCIL_ZERO);
}

void CheckForDeletedModels()
{
}

// PC 0x005E9D80
void Scene::AnimateCameras(float fTimeStep)
{
    m_bRendered = false;
    currentscene = this;
    for (int i = m_lstCameras.GetSize(); i != 0;)
    {
        i--;
        if (i < m_lstCameras.GetSize())
        {
            m_lstCameras[i]->Animate(fTimeStep);
        }
    }
    currentscene = NULL;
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
        for (int j = m_alstObjects[i].GetSize(); j != 0;)
        {
            j--;
            if (j < m_alstObjects[i].GetSize())
            {
                m_alstObjects[i][j]->Animate(fTimeStep);
            }
        }
    }
    currentscene = NULL;
}

// PC 0x005E7960
Vector Scene::GetWindVector(Vector vPosition, float fRadius)
{
    return m_pWindManager->GetGlobalWind(vPosition, fRadius);
}

// PC 0x005EF5F0
CAurScene* NewCAurScene(char* sName)
{
    return new Scene(sName);
}

// PC 0x005E7990
int Gob::AttachToScene(CAurScene* pScene, int nFlags)
{
    SetScene((Scene*)pScene, 1, nFlags);
    return 1;
}

void SetShadows(Part* pPart, int bShadow)
{
    PartLight* pLight = pPart->AsPartLight();
    if (pLight != NULL)
        pLight->m_bShadow = bShadow;
    for (int i = 0; i < pPart->m_lstChildren.GetSize(); i++)
        SetShadows(pPart->m_lstChildren[i], bShadow);
}

char* SetShadowing(char* sArguments, int bShadow)
{
    Gob* pGob = FindGob(sArguments);
    if (pGob == NULL)
        return "no gob by that name";
    if (!pGob->m_bHasLights)
        return "no dynamic lights on that gob - nothing done";
    SetShadows(pGob->m_pRootPart, bShadow);
    return "success";
}

Vector CubePoint(Vector& vMinimum, Vector& vMaximum, int nCorner)
{
    return Vector(nCorner % 2 ? vMaximum.m_fX : vMinimum.m_fX,
                  (nCorner / 2) % 2 ? vMaximum.m_fY : vMinimum.m_fY,
                  nCorner / 4 ? vMaximum.m_fZ : vMinimum.m_fZ);
}

// PC 0x005E79B0
float CAurRenderOptions::GetGrassBinSizeDefault()
{
    return 12.6f;
}

float CAurRenderOptions::GetGrassBinSize()
{
    return Scene::binsize;
}
// PC 0x005E79C0
void CAurRenderOptions::SetGrassBinSize(float fSize)
{
    Scene::binsize = fSize;
}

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
// INFERRED: name. The bounds of a room are emptied at two places of LoadRoomParts.
static void ResetRoomBounds(CAurRoom* pRoom)
{
    pRoom->m_vMaximum = Vector(-ROOM_EMPTY_BOUND, -ROOM_EMPTY_BOUND, -ROOM_EMPTY_BOUND);
    pRoom->m_vMinimum = Vector(ROOM_EMPTY_BOUND, ROOM_EMPTY_BOUND, ROOM_EMPTY_BOUND);
}

Vector Round(const Vector& vValue, float fRoundTo)
{
    return Vector(Round(vValue.m_fX, fRoundTo), Round(vValue.m_fY, fRoundTo), Round(vValue.m_fZ, fRoundTo));
}

// PC 0x005E9E40
void ComputePartBBox(PartTriMesh* pTriMesh)
{
    MdlNodeTriMesh* pNode;
    Vector vMax(-100000.0f, -100000.0f, -100000.0f);
    Vector vMin(100000.0f, 100000.0f, 100000.0f);
    Vector vVertex(0.0f, 0.0f, 0.0f);
    Vector vTransformed(0.0f, 0.0f, 0.0f);
    int i;
    PartAABB* pPartAABB = pTriMesh->AsPartAABB();
    pNode = (MdlNodeTriMesh*)pTriMesh->m_pMdlNode;
    if (!pPartAABB)
    {
        int nVertexPool = pNode->m_pModel->AsModel()->m_pnVertexPools[pNode->m_pVertexData->m_anPoolIndex[0]];
        unsigned char* pVertices = (unsigned char*)D3DRender::LockPool(nVertexPool, 0, 0, D3DLOCK_READONLY);
        unsigned long nOffset = pNode->m_pVertexData->m_anOffset[0];
        unsigned int nStride = pNode->m_pVertexData->m_anStride[0];
        // NOTE: DEBT inferred locals: the offset is read in place at every use, the counts and lengths fit the order of the products.
        const int& nPositionOffset = pNode->m_nPositionOffset;
        int nVertexCount = pNode->m_nVertexCount;
        if (nVertexCount > 0)
        {
            Quaternion& qOrientation = pTriMesh->m_qOrientation;
            float fW = qOrientation.m_fW;
            Vector vAxis;
            vAxis.m_fZ = qOrientation.m_fZ;
            vAxis.m_fY = qOrientation.m_fY;
            vAxis.m_fX = qOrientation.m_fX;
            float fLengthSquared = vAxis * vAxis;
            float fLength = (float)sqrt(fLengthSquared);
            float fAngle = 2.0f * (float)atan2(fLength, fW);
            if (fAngle < BOX_ROTATION_THRESHOLD)
            {
                // A part that is hardly turned gets the turned box of its vertices.
                float* pFirst = (float*)(pVertices + nOffset + nPositionOffset);
                vTransformed.m_fX = pFirst[0];
                vTransformed.m_fY = pFirst[1];
                vTransformed.m_fZ = pFirst[2];
                vMin = vTransformed;
                vMax = vTransformed;
                for (i = 1; i < pNode->m_nVertexCount; i++)
                {
                    unsigned long nVertexOffset = nOffset + i * nStride;
                    float* pVertex = (float*)(pVertices + nVertexOffset + nPositionOffset);
                    vTransformed.m_fX = pVertex[0];
                    vTransformed.m_fY = pVertex[1];
                    vTransformed.m_fZ = pVertex[2];
                    EXTEND_BOX(vMin, vMax, vTransformed);
                }
                Vector vNewMinimum(0.0f, 0.0f, 0.0f);
                Vector vNewMaximum(0.0f, 0.0f, 0.0f);
                GetRotatedAABB(pTriMesh->m_qOrientation.getmatrix(), vMin, vMax, vNewMinimum, vNewMaximum);
                vMin = vNewMinimum + pTriMesh->m_vPosition;
                vMax = vNewMaximum + pTriMesh->m_vPosition;
                vMin = Vector(Round(vMin.m_fX, 0.001f), Round(vMin.m_fY, 0.001f), Round(vMin.m_fZ, 0.001f));
                vMax = Vector(Round(vMax.m_fX, 0.001f), Round(vMax.m_fY, 0.001f), Round(vMax.m_fZ, 0.001f));
            }
            else
            {
                float* pFirst = (float*)(pVertices + nOffset + nPositionOffset);
                float fX = pFirst[0];
                float fY = pFirst[1];
                float fZ = pFirst[2];
                vVertex.m_fX = fX;
                vVertex.m_fY = fY;
                vVertex.m_fZ = fZ;
                vTransformed = pTriMesh->m_qOrientation * vVertex;
                vMin = vTransformed;
                vMax = vTransformed;
                for (i = 1; i < pNode->m_nVertexCount; i++)
                {
                    unsigned long nVertexOffset = nOffset + i * nStride;
                    float* pVertex = (float*)(pVertices + nVertexOffset + nPositionOffset);
                    float fX = pVertex[0];
                    float fY = pVertex[1];
                    float fZ = pVertex[2];
                    vVertex.m_fX = fX;
                    vVertex.m_fY = fY;
                    vVertex.m_fZ = fZ;
                    vTransformed = pTriMesh->m_qOrientation * vVertex;
                    EXTEND_BOX(vMin, vMax, vTransformed);
                }
                vMin += pTriMesh->m_vPosition;
                vMax += pTriMesh->m_vPosition;
                vMin = Vector(Round(vMin.m_fX, 0.001f), Round(vMin.m_fY, 0.001f), Round(vMin.m_fZ, 0.001f));
                vMax = Vector(Round(vMax.m_fX, 0.001f), Round(vMax.m_fY, 0.001f), Round(vMax.m_fZ, 0.001f));
            }
        }
        nVertexPool = pNode->m_pModel->AsModel()->m_pnVertexPools[pNode->m_pVertexData->m_anPoolIndex[0]];
        D3DRender::UnlockPool(nVertexPool);
    }
    else
    {
        List<Vector>& lstVertices = ((MdlNodeAABB*)pNode)->m_lVertices;
        if (lstVertices.m_nCount > 0)
        {
            vTransformed = pTriMesh->m_qOrientation * lstVertices[0];
            vMin = vTransformed;
            vMax = vTransformed;
            for (i = 1; i < lstVertices.m_nCount; i++)
            {
                vTransformed = pTriMesh->m_qOrientation * lstVertices[i];
                EXTEND_BOX(vMin, vMax, vTransformed);
            }
            vMin += pTriMesh->m_vPosition;
            vMax += pTriMesh->m_vPosition;
            vMin = Vector(Round(vMin.m_fX, 0.001f), Round(vMin.m_fY, 0.001f), Round(vMin.m_fZ, 0.001f));
            vMax = Vector(Round(vMax.m_fX, 0.001f), Round(vMax.m_fY, 0.001f), Round(vMax.m_fZ, 0.001f));
        }
    }
    pTriMesh->m_vMinimum = vMin;
    pTriMesh->m_vMaximum = vMax;
}
// PC 0x005EAA60
MdlNode* findnode(MdlNode* pNode, char* sName)
{
    if (stricmp(pNode->TranslateNodeName(), sName) == 0)
    {
        return pNode;
    }
    MdlNode* pFound = 0;
    int i = 0;
    while (i < pNode->m_lChildren.m_nCount)
    {
        pFound = findnode(pNode->m_lChildren[i], sName);
        if (pFound)
        {
            break;
        }
        i++;
    }
    return pFound;
}
CAurRoom::CAurRoom()
{
    m_sName[0] = 0;
    m_nLoadState = ROOM_UNLOADED;
    m_pLoadedCallback = 0;
    m_bAlwaysLoaded = 0;
    m_bLocal = 0;
}
// PC 0x005EADD0
CAurRoom::CAurRoom(char* sName)
{
    strcpy(m_sName, sName);
    m_nLoadState = ROOM_UNLOADED;
    m_pLoadedCallback = 0;
    m_bAlwaysLoaded = 0;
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
    for (int i = 0; i < m_lstRooms.GetSize(); i++)
    {
        if (stricmp(sName, m_lstRooms[i]->m_sName) == 0)
        {
            return m_lstRooms[i];
        }
    }
    return NULL;
}

// PC 0x005E79D0
int Scene::EnableVisibilityGraph()
{
    m_pSceneManager->SetNodeCullingEnabled(true);
    return m_pCurrentRoom != NULL;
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

char* usevisibilitygraph(char* sArguments)
{
    int bEnable;
    if (sscanf(sArguments, "%d", &bEnable) == 1)
    {
        for (int i = 0; i < Scenes.GetSize(); i++)
        {
            if (bEnable)
                Scenes[i]->EnableVisibilityGraph();
            else
                Scenes[i]->DisableVisibilityGraph();
        }
    }
    Scene* pScene = GetHighestPriorityScene();
    if (pScene == NULL)
        return "No current scene.";
    BOOL bEnabled = !pScene->GetIgnoreVisibilityGraph();
    sprintf(g_sConsoleBuffer, "%d", bEnabled);
    return g_sConsoleBuffer;
}

// PC 0x005ED8C0
void Scene::ClearWalkability()
{
    for (int i = 0; i < m_lstRooms.GetSize(); i++)
    {
        m_lstRooms[i]->m_lstWalkableRooms.Clear();
    }
}
// PC 0x005ED950
void Scene::ClearVisibility()
{
    for (int i = 0; i < m_lstRooms.GetSize(); i++)
    {
        m_lstRooms[i]->m_lstVisibleRooms.Clear();
    }
}

// PC 0x005F0E00
int Scene::LoadVisibility(char* sName)
{
    bool bAdjacent = false;
    int nVisibleRooms;
    char sRoomName[64];
    char sVisibleRoomName[64];
    ClearVisibility();
    ClearWalkability();
    void* pVisibility = AurResGet(sName, ".vis", NULL, true);
    if (pVisibility == NULL)
    {
        return 0;
    }
    for (char* sLine = AurResGetNextLine(); sLine != NULL; sLine = AurResGetNextLine())
    {
        sRoomName[0] = 0;
        nVisibleRooms = 0;
        sscanf(sLine, "%s%d", sRoomName, &nVisibleRooms);
        if (stricmp(sRoomName, "[adjacent]") == 0)
        {
            bAdjacent = true;
        }
        CAurRoom* pRoom = FindRoom(sRoomName);
        if (pRoom != NULL && nVisibleRooms != 0)
        {
            for (int i = 0; i < nVisibleRooms; i++)
            {
                sVisibleRoomName[0] = 0;
                sLine = AurResGetNextLine();
                sscanf(sLine, "%s", sVisibleRoomName);
                CAurRoom* pVisibleRoom = FindRoom(sVisibleRoomName);
                if (pVisibleRoom != NULL)
                {
                    if (bAdjacent)
                    {
                        SetWalkability(pRoom, pVisibleRoom, TRUE);
                    }
                    else
                    {
                        SetVisibility(pRoom, pVisibleRoom, TRUE);
                    }
                }
            }
        }
    }
    AurResFree(pVisibility, 0);
    return 1;
}

void Scene::SetWalkability(CAurRoom* pRoom, CAurRoom* pWalkableRoom, BOOL bWalkable)
{
    if (bWalkable)
    {
        if (!pRoom->m_lstWalkableRooms.Contains(pWalkableRoom))
        {
            pRoom->m_lstWalkableRooms.Add(pWalkableRoom);
        }
    }
    else
    {
        pRoom->m_lstWalkableRooms.Remove(pWalkableRoom);
    }
}

void Scene::SetVisibility(CAurRoom* pRoom, CAurRoom* pVisibleRoom, BOOL bVisible)
{
    if (bVisible)
    {
        if (!pRoom->m_lstVisibleRooms.Contains(pVisibleRoom))
        {
            pRoom->m_lstVisibleRooms.Add(pVisibleRoom);
        }
    }
    else
    {
        pRoom->m_lstVisibleRooms.Remove(pVisibleRoom);
    }
}

// PC 0x005EAFF0
int Scene::SaveVisibility(char* sPath, char* sName)
{
    char sFileName[256];
    if (sPath == NULL || *sPath == 0)
    {
        sPath = ".";
    }
    sprintf(sFileName, "%s/%s.VIS", sPath, sName);
    FILE* pFile = fopen(sFileName, "w");
    if (pFile == NULL)
    {
        return pFile != NULL;
    }
    for (int i = 0; i < m_lstRooms.GetSize(); i++)
    {
        fprintf(pFile, "%s %d\n", m_lstRooms[i]->m_sName,
                m_lstRooms[i]->m_lstVisibleRooms.GetSize());
        for (int j = 0; j < m_lstRooms[i]->m_lstVisibleRooms.GetSize(); j++)
        {
            fprintf(pFile, "  %s\n", m_lstRooms[i]->m_lstVisibleRooms[j]->m_sName);
        }
    }
    fclose(pFile);
    return 1;
}

int Scene::QueryVisibility(CAurRoom* pRoom, CAurRoom* pVisibleRoom)
{
    return pRoom->m_lstVisibleRooms.Contains(pVisibleRoom);
}
// PC 0x005EB100
CAurRoom* Scene::GetRoom(int nRoom)
{
    if (nRoom < 0 || nRoom >= m_lstRooms.GetSize())
    {
        return NULL;
    }
    return m_lstRooms[nRoom];
}

// PC 0x005E7A20
int Scene::GetNumRooms()
{
    return m_lstRooms.m_nCount;
}

char* setcurrentroom(char* sArguments)
{
    int nRoom;
    sscanf(sArguments, "%d", &nRoom);
    if (nRoom >= Scenes[0]->GetNumRooms())
        return "eh? That room doesn't exist.";
    Scene* pScene = Scenes[0];
    pScene->SetCurrentRoom(pScene->GetRoom(nRoom));
    return "Done.";
}

// PC 0x005E7A30
void Scene::SetCurrentRoom(CAurRoom* pRoom)
{
    m_pCurrentRoom = pRoom;
}

// PC 0x005EB130
void Scene::SetCurrentRoom(int nRoom)
{
    if (nRoom < 0 || nRoom >= m_lstRooms.GetSize())
    {
        m_pCurrentRoom = NULL;
    }
    else
    {
        m_pCurrentRoom = m_lstRooms[nRoom];
    }
}

char* visibilityload(char* sArguments)
{
    char sName[16];
    sscanf(sArguments, "%s", sName);
    if (Scenes[0]->LoadVisibility(sName))
        return "ok";
    return "nope";
}

char* visibilitysave(char* sArguments)
{
    char sName[16];
    sscanf(sArguments, "%s", sName);
    if (Scenes[0]->SaveVisibility("", sName))
        return "ok";
    return "nope";
}

char* visibilityset(char* sArguments)
{
    int bVisible = 1;
    char sRoom[64];
    char sVisibleRoom[64];
    sVisibleRoom[0] = 0;
    sRoom[0] = 0;
    sscanf(sArguments, "%s %s %d", sRoom, sVisibleRoom, &bVisible);
    CAurRoom* pRoom = Scenes[0]->FindRoom(sRoom);
    CAurRoom* pVisibleRoom = Scenes[0]->FindRoom(sVisibleRoom);
    if (!pRoom || !pVisibleRoom)
        return " unable to find room by that name";
    Scenes[0]->SetVisibility(pRoom, pVisibleRoom, bVisible);
    if (bVisible)
        return "ok set visibility";
    return "ok, cleared visibility";
}

// PC 0x005E7A40
int Scene::SpawnRooms(char* sName)
{
    void* pLayout = AurResGet(sName, ".lyt", NULL, true);
    int nRoomCount;
    int nTrackCount;
    char sObjectName[128];
    char* sLine;
    if (pLayout == NULL)
    {
        return 0;
    }
    nRoomCount = 0;
    nTrackCount = 0;
    Vector vPosition;
    for (sLine = AurResGetNextLine(); sLine != NULL; sLine = AurResGetNextLine())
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
        if (stricmp("roomcount", firstword(sLine)) == 0)
        {
            Parse(sLine + 9, nRoomCount);
        }
        if (nTrackCount > 0)
        {
            CAurObject* pObject;
            sscanf(sLine, "%s %f%f%f", sObjectName, &vPosition.m_fX,
                   &vPosition.m_fY, &vPosition.m_fZ);
            pObject = NewCAurObject(sObjectName, sObjectName, NULL, NULL, NULL);
            if (pObject != NULL)
            {
                pObject->AttachToScene(this, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
                pObject->SetPosition(vPosition);
            }
            nTrackCount--;
        }
        if (stricmp("trackcount", firstword(sLine)) == 0)
        {
            Parse(sLine + 10, nTrackCount);
        }
    }
    AurResFree(pLayout, 0);
    LoadVisibility(sName);
    return m_lstRooms.m_nCount;
}
// PC 0x005E7C40
void RegisterStaticMaterials(PartTriMesh* pTriMesh)
{
    CBaseMaterial* pMaterial = pTriMesh->m_pLocalMaterial ? pTriMesh->m_pLocalMaterial :
                               ((MdlNodeTriMesh*)pTriMesh->m_pMdlNode)->m_pNodeMaterial;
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

void RegisterStaticMaterials(CAurRoom* pRoom)
{
    int i;
    for (i = 0; i < pRoom->m_lstTriMeshes.m_nCount; i++)
    {
        RegisterStaticMaterials(pRoom->m_lstTriMeshes[i]);
    }
}

// PC 0x005E7CF0
int CAurRoom::RoomGobCount()
{
    return m_lstShadowedGobs.m_nCount + m_lstNonShadowedGobs.m_nCount;
}

// PC 0x005EB160
Gob* CAurRoom::GetRoomGob(int nIndex)
{
    if (nIndex < m_lstNonShadowedGobs.GetSize())
    {
        return m_lstNonShadowedGobs[nIndex];
    }
    return m_lstShadowedGobs[nIndex - m_lstNonShadowedGobs.GetSize()];
}

// PC 0x005ED9E0
void FindRoomGobNodes(MdlNode* pNode, char* sModelName, List<MdlNode*>& lstNonShadowed, List<MdlNode*>& lstShadowed)
{
    const char* sNonShadowed = "a";
    const char* sShadowed = "b";
    int nNonShadowedLength = strlen(sNonShadowed);
    int nShadowedLength = strlen(sShadowed);
    int nLength = strlen(sModelName);
    for (int i = 0; i < pNode->m_lChildren.GetSize(); i++)
    {
        char* sName = pNode->m_lChildren[i]->TranslateNodeName();
        if (strncmp(sModelName, sName, nLength) != 0)
        {
            continue;
        }
        if (strncmp(sName + nLength, sNonShadowed, nNonShadowedLength) == 0)
        {
            char cNext = sName[nLength + nNonShadowedLength];
            if (cNext == 0 || (cNext >= '0' && cNext <= '9'))
            {
                lstNonShadowed.Add(pNode->m_lChildren[i]);
            }
        }
        else if (strncmp(sName + nLength, sShadowed, nShadowedLength) == 0)
        {
            char cNext = sName[nLength + nShadowedLength];
            if (cNext == 0 || (cNext >= '0' && cNext <= '9'))
            {
                lstShadowed.Add(pNode->m_lChildren[i]);
            }
        }
    }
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
    if (sRoomName != NULL && stricmp(sRoomName, "NULL") != 0 &&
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

// INFERRED: name and file scope. Every parameter is loaded at the entry, which only a static function does;
// the ancestor's CollapsePartTree and the part loop of its SpawnRoom are the two halves of this body.
// PC 0x005F1EE0
static void LoadRoomParts(CAurRoom* pRoom, Model* pModel, Part* pRootPart, Scene* pScene,
                          TightList<Gob*>& lstNonShadowedGobs, List<MdlNode*>& lstNonShadowedNodes,
                          TightList<Gob*>& lstShadowedGobs, List<MdlNode*>& lstShadowedNodes)
{
    bool bHasWalkMesh = false;
    int i;
    Vector vMinimum(1000000.0f, 1000000.0f, 1000000.0f);
    Vector vMaximum(-1000000.0f, -1000000.0f, -1000000.0f);
    List<Part*> lstParts;
    lstParts.Add(pRootPart);
    pRootPart->m_vPosition = pRoom->m_vPosition + pRoom->m_qOrientation * pRootPart->m_vPosition;
    Quaternion qRootOrientation = pRoom->m_qOrientation * pRootPart->m_qOrientation;
    pRootPart->m_qOrientation = qRootOrientation;

    // The tree is taken apart: every part becomes a part of the room, or the root of one of its objects.
    for (i = 0; i < lstParts.m_nCount; i++)
    {
        Part* pPart = lstParts.m_pList[i];
        for (int j = 0; j < pPart->m_lstChildren.m_nCount; j++)
        {
            Part* pChild = pPart->m_lstChildren.m_pList[j];
            Gob* pGob = 0;
            for (int k = 0; k < lstNonShadowedNodes.m_nCount; k++)
            {
                if (pChild->m_pMdlNode == lstNonShadowedNodes.m_pList[k])
                {
                    pGob = lstNonShadowedGobs.m_pList[k];
                    break;
                }
            }
            for (int k = 0; k < lstShadowedNodes.m_nCount; k++)
            {
                if (pChild->m_pMdlNode == lstShadowedNodes.m_pList[k])
                {
                    pGob = lstShadowedGobs.m_pList[k];
                    break;
                }
            }
            if (pGob)
            {
                pGob->m_pRootPart = pChild;
                pChild->m_pParent = NULL;
                List<Part*> lstGobParts;
                MakeInlinePartList(pChild, lstGobParts);
                for (int k = 0; k < lstGobParts.m_nCount; k++)
                {
                    lstGobParts.m_pList[k]->m_pAurObject = pGob;
                }
            }
            else
            {
                Vector vChildPosition = pPart->m_vPosition + pPart->m_qOrientation * pChild->m_vPosition;
                pChild->m_vPosition = vChildPosition;
                pChild->m_qOrientation = pPart->m_qOrientation * pChild->m_qOrientation;
                lstParts.Add(pChild);
            }
        }
        pPart->m_lstChildren.Clear();
        pPart->m_pParent = NULL;
        pPart->OnStaticPartCreated();
        PartReference* pReference = pPart->AsPartReference();
        BOOL bReference = pReference && pScene;
        if (bReference)
        {
            Gob* pReferenceGob = MdlNodeReference::CreateReferenceObject(pReference->m_pMdlNode);
            if (pReferenceGob)
            {
                Vector vPosition = pPart->m_vPosition;
                pReferenceGob->SetPosition(vPosition);
                Quaternion qOrientation = pPart->m_qOrientation;
                pReferenceGob->SetOrientation(qOrientation);
                pReferenceGob->SetScene(pScene, 1, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
                pRoom->m_lstAnimatedObjects.Add(pReferenceGob);
            }
        }
    }

    BOOL bRoomGobs = lstNonShadowedGobs.m_nCount || lstShadowedGobs.m_nCount;
    if (bRoomGobs)
    {
        lstParts.Remove(pRootPart);
        bool bRootPartUsed = false;
        for (i = 0; i < lstNonShadowedGobs.m_nCount + lstShadowedGobs.m_nCount; i++)
        {
            Gob* pGob = i < lstNonShadowedGobs.m_nCount ? lstNonShadowedGobs.m_pList[i] :
                                                          lstShadowedGobs.m_pList[i - lstNonShadowedGobs.m_nCount];
            Part* pGobRoot;
            if (!bRootPartUsed)
            {
                pGobRoot = pRootPart;
                bRootPartUsed = true;
            }
            else
            {
                pGobRoot = pModel->m_pRootNode->CreateInstanceDispatch();
            }
            pGobRoot->m_lstChildren.SetSize(1);
            pGobRoot->m_lstChildren.m_pList[0] = pGob->m_pRootPart;
            pGobRoot->m_pAurObject = pGob;
            pGob->m_pRootPart->m_pParent = pGobRoot;
            pGob->m_pRootPart = pGobRoot;
            pGob->m_vPosition = pRoom->m_vPosition;
            pGob->m_qOrientation = pRoom->m_qOrientation;
            pGob->m_pRootPart->m_vPosition = pModel->m_pRootNode->m_vPosition;
            pGob->m_pRootPart->m_qOrientation = pModel->m_pRootNode->m_qOrientation;
        }
    }

    ResetRoomBounds(pRoom);
    Quaternion qWorld;
    PartAABB* pWalkMesh = 0;
    for (int nPart = 0; nPart < lstParts.m_nCount; nPart++)
    {
        PartTriMesh* pTriMesh = lstParts.m_pList[nPart]->AsPartTriMesh();
        PartEmitter* pEmitter = lstParts.m_pList[nPart]->AsPartEmitter();
        PartLight* pLight = lstParts.m_pList[nPart]->AsPartLight();
        PartCloth* pCloth = lstParts.m_pList[nPart]->AsPartCloth();
        PartAABB* pAABB = lstParts.m_pList[nPart]->AsPartAABB();
        if (pTriMesh)
        {
            ComputePartBBox(pTriMesh);
            if (!pAABB)
            {
                pRoom->m_lstTriMeshes.Add(pTriMesh);
            }
            else
            {
                pRoom->m_pWalkMesh = pAABB;
                pWalkMesh = pAABB;
                vMaximum = VectorMax(vMaximum, pAABB->m_vMaximum);
                vMinimum = VectorMin(vMinimum, pAABB->m_vMinimum);
                pRoom->m_vMaximum = VectorMax(pRoom->m_vMaximum, pAABB->m_vMaximum);
                pRoom->m_vMinimum = VectorMin(pRoom->m_vMinimum, pAABB->m_vMinimum);
                bHasWalkMesh = true;
            }
        }
        else if (pLight)
        {
            pRoom->m_lstLights.Add(pLight);
            pLight->GetWorld(pLight->m_vWorldPosition, qWorld);
        }
        else if (pEmitter)
        {
            pRoom->m_lstEmitters.Add(pEmitter);
        }
        else if (pCloth)
        {
            pRoom->m_lstCloths.Add(pCloth);
        }
        else
        {
            delete lstParts.m_pList[nPart];
        }
    }
    if (!bHasWalkMesh)
    {
        ResetRoomBounds(pRoom);
    }

    if (pWalkMesh)
    {
        List<List<List<CAurTriangleBin*> > > lstBins;
        InitGrassBins(vMinimum, vMaximum, lstBins);
        pScene->AddFacesToBins(pWalkMesh, vMinimum, lstBins);
        for (i = 0; i < lstBins.m_nCount; i++)
        {
            for (int j = 0; j < lstBins.m_pList[i].m_nCount; j++)
            {
                for (int k = 0; k < lstBins.m_pList[i].m_pList[j].m_nCount; k++)
                {
                    lstBins.m_pList[i].m_pList[j].m_pList[k]->FinishGeometry();
                    pRoom->m_lstBins.Add(lstBins.m_pList[i].m_pList[j].m_pList[k]);
                }
            }
        }
    }
}

static void DeleteRoomParts(Scene* pScene, CAurRoom* pRoom);

// PC 0x005EF650
void Scene::UnloadRoom(CAurRoom* pRoom)
{
    if (pRoom->m_nLoadState == CAurRoom::ROOM_UNLOADED || pRoom->m_bAlwaysLoaded)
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
    if (pModel == NULL || pModel->DelRef((Model*)0) == 0)
    {
        char sName[64];
        sprintf(sName, "%s-a", pRoom->m_sName);
        AurRemoveResourceImageFile(sName);
    }
}

// PC 0x005EDBC0
static void DeleteRoomParts(Scene* pScene, CAurRoom* pRoom)
{
    int i;
    for (i = 0; i < pRoom->m_lstTriMeshes.GetSize(); i++)
    {
        if (pRoom->m_lstTriMeshes[i]->m_pAurObject == NULL)
        {
            delete pRoom->m_lstTriMeshes[i];
        }
    }
    for (i = 0; i < pRoom->m_lstLights.GetSize(); i++)
    {
        if (pRoom->m_lstLights[i]->m_pAurObject == NULL)
        {
            pScene->m_pLightManager->RemoveLight(pRoom->m_lstLights[i], NULL);
            delete pRoom->m_lstLights[i];
        }
    }
    for (i = 0; i < pRoom->m_lstEmitters.GetSize(); i++)
    {
        if (pRoom->m_lstEmitters[i]->m_pAurObject == NULL)
        {
            delete pRoom->m_lstEmitters[i];
        }
    }
    for (i = 0; i < pRoom->m_lstCloths.GetSize(); i++)
    {
        if (pRoom->m_lstEmitters[i]->m_pAurObject == NULL)
        {
            delete pRoom->m_lstCloths[i];
        }
    }
    for (i = 0; i < pRoom->m_lstBins.GetSize(); i++)
    {
        delete pRoom->m_lstBins[i];
    }
    delete pRoom->m_pWalkMesh;
    pRoom->m_lstTriMeshes.m_nCount = 0;
    pRoom->m_lstEmitters.m_nCount = 0;
    pRoom->m_lstLights.m_nCount = 0;
    pRoom->m_lstCloths.m_nCount = 0;
    pRoom->m_lstBins.m_nCount = 0;
    pRoom->m_pWalkMesh = NULL;
    for (i = 0; i < pRoom->m_lstNonShadowedGobs.GetSize(); i++)
    {
        delete pRoom->m_lstNonShadowedGobs[i];
    }
    for (i = 0; i < pRoom->m_lstShadowedGobs.GetSize(); i++)
    {
        delete pRoom->m_lstShadowedGobs[i];
    }
    pRoom->m_lstNonShadowedGobs.Clear();
    pRoom->m_lstShadowedGobs.Clear();
    for (i = 0; i < pRoom->m_lstAnimatedObjects.GetSize(); i++)
    {
        delete pRoom->m_lstAnimatedObjects[i];
    }
    pRoom->m_lstAnimatedObjects.Clear();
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

// PC 0x005EDED0
void Scene::AddFacesToBins(PartAABB* pAABB, const Vector& vMinimum, List<List<List<CAurTriangleBin*> > >& lstBins)
{
    MdlNodeAABB* pNode = pAABB->m_pMdlNode->AsMdlNodeAABB();
    Vector vPosition;
    Quaternion qOrientation;
    pAABB->GetWorld(vPosition, qOrientation);
    Vector vFirst;
    Vector vSecond;
    Vector vThird;
    for (int i = 0; i < pNode->m_lFaces.m_nCount; i++)
    {
        MaxFace& face = pNode->m_lFaces[i];
        bool bGrassInUse = AurGrassMaterialInUse(face.m_nSurfaceType);
        if (!bGrassInUse)
            continue;
        vFirst = pNode->m_lVertices[face.m_anVertexIndices[0]];
        vFirst = qOrientation * vFirst + vPosition;
        vSecond = pNode->m_lVertices[face.m_anVertexIndices[1]];
        vSecond = qOrientation * vSecond + vPosition;
        vThird = pNode->m_lVertices[face.m_anVertexIndices[2]];
        vThird = qOrientation * vThird + vPosition;
        int nX;
        int nY;
        roundToInt(nX, (float)floor((vFirst.m_fX - vMinimum.m_fX) / binsize));
        roundToInt(nY, (float)floor((vFirst.m_fY - vMinimum.m_fY) / binsize));
        nX = __max(0, __min(nX, lstBins.m_nCount - 1));
        nY = __max(0, __min(nY, lstBins[nX].m_nCount - 1));
        List<CAurTriangleBin*>& lstBin = lstBins[nX][nY];
        CAurTriangleBin* pBin = NULL;
        for (int nBin = 0; nBin < lstBin.m_nCount; nBin++)
        {
            if (lstBin[nBin]->m_nGrassInfo == face.m_nSurfaceType)
            {
                pBin = lstBin[nBin];
                break;
            }
        }
        if (pBin == NULL)
        {
            pBin = new CAurTriangleBin(pAABB);
            lstBin.Add(pBin);
        }
        pBin->AddTriangle(face, vFirst, vSecond, vThird);
        m_bBinsPopulated = true;
    }
}

void CAurScene::SetAmbient(Vector vAmbient)
{
    static_cast<Scene*>(this)->m_vAmbient = vAmbient;
}

char* enableshadowing(char* sArguments)
{
    return SetShadowing(sArguments, TRUE);
}

char* disableshadowing(char* sArguments)
{
    return SetShadowing(sArguments, FALSE);
}

char* spawnrooms(char* sArguments)
{
    char sName[128];
    if (sscanf(sArguments, "%s", sName) != 1)
        return "USAGE: spawnrooms <layout filename>";
    if (!Scenes[0]->SpawnRooms(sName))
        return "Could not open layout file...";
    return "Success, attempted to spawn the rooms";
}

char* spawnroom(char* sArguments)
{
    char sName[128];
    float fX;
    float fY;
    float fZ;
    int nRead = sscanf(sArguments, "%s %f %f %f", sName, &fX, &fY, &fZ);
    if (nRead <= 0)
        return "USAGE: spawnroom <room filename> pos.x pos.y pos.z";
    Vector vPosition(0.0f, 0.0f, 0.0f);
    if (nRead >= 4)
    {
        vPosition.m_fX = fX;
        vPosition.m_fY = fY;
        vPosition.m_fZ = fZ;
    }
    CAurRoom* pRoom = Scenes[0]->SpawnRoom(sName, vPosition, Quaternion(1.0f, 0.0f, 0.0f, 0.0f));
    if (pRoom == NULL)
        return "Could not spawn room.";
    if (!Scenes[0]->LoadRoom(pRoom))
        return "Could not load room.";
    return "Success.";
}

char* addtrigger(char* sArguments)
{
    if (parttrigger)
        return "Test trigger already exists";
    Scene* pScene = Scenes[0];
    int bHitCheck = 1;
    if (sscanf(sArguments, "%d", &bHitCheck) > 1)
        return "Usage: addtrigger [geometry is 3d]";
    List<Vector> lstVertices;
    float afColor[4] = { 0.0f, 1.0f, 0.0f, 0.25f };
    lstVertices.Add(Vector(9.5f, 11.0f, 1.0f));
    lstVertices.Add(Vector(5.0f, 11.0f, 1.0f));
    lstVertices.Add(Vector(8.0f, 14.0f, 1.0f));
    lstVertices.Add(Vector(0.0f, 10.0f, 1.0f));
    lstVertices.Add(Vector(8.0f, 6.0f, 1.0f));
    lstVertices.Add(Vector(8.2f, 6.2f, 1.0f));
    lstVertices.Add(Vector(4.9f, 9.0f, 1.0f));
    lstVertices.Add(Vector(9.5f, 9.0f, 1.0f));
    parttrigger = AurPartTriggerCreate(pScene, lstVertices.m_pList, lstVertices.m_nCount, bHitCheck, afColor, NULL);
    lstVertices.m_nCount = 0;
    lstVertices.Add(Vector(0.0f, 0.0f, 1.0f));
    lstVertices.Add(Vector(1.0f, 0.0f, 4.0f));
    lstVertices.Add(Vector(6.0f, 7.0f, 5.0f));
    lstVertices.Add(Vector(0.0f, 1.0f, 10.0f));
    parttrigger = AurPartTriggerCreate(pScene, lstVertices.m_pList, lstVertices.m_nCount, bHitCheck, afColor, NULL);
    return "OK, added the trigger to the scene";
}

char* highlighttrigger(char* sArguments)
{
    if (!parttrigger)
        return "Trigger does not exist";
    int bAffectDynamic = 0;
    float fHeight = 10.0f;
    int bHighlight;
    int nRead = sscanf(sArguments, "%d %f %d", &bHighlight, &fHeight, &bAffectDynamic);
    if (nRead != 1 && nRead != 2 && nRead != 3)
        return "Usage: highlighttrigger [0-1] [height] [affect dynamic]";
    AurPartTriggerSetHighlight(parttrigger, bHighlight != 0, fHeight, bAffectDynamic != 0);
    return "Success.";
}

char* highlightparams(char* sArguments)
{
    if (!parttrigger)
        return "Trigger does not exist";
    float fFrequency;
    int bPulse;
    float fAlpha;
    Vector vColor(0.0f, 0.0f, 0.0f);
    if (sscanf(sArguments, "%f%f%f %f %d %f", &vColor.m_fX, &vColor.m_fY, &vColor.m_fZ, &fAlpha, &bPulse,
               &fFrequency) != 6)
        return "Usage: highlightparams color alpha pulse frequency";
    AurPartTriggerSetHighlightParams(parttrigger, vColor, fAlpha, bPulse != 0, fFrequency, false);
    return "Success.";
}

char* modifytrigger(char* sArguments)
{
    if (!parttrigger)
        return "Trigger does not exist";
    float pfColor[4];
    if (sscanf(sArguments, "%f %f %f %f", &pfColor[0], &pfColor[1], &pfColor[2], &pfColor[3]) != 4)
        return "Usage: modifytrigger r g b a";
    AurPartTriggerSetColor(parttrigger, pfColor);
    return "OK, set the trigger's color";
}

char* deletetrigger(char* sArguments)
{
    if (!parttrigger)
        return "Trigger does not exist";
    AurPartTriggerDelete(Scenes[0], parttrigger);
    parttrigger = NULL;
    return "OK, deleted the trigger from the scene";
}

char* hittrigger(char* sArguments)
{
    static char sResult[128];
    Scene* pScene = Scenes[0];
    CHitInfo* pHitInfo = new CHitInfo(0, 0);
    pHitInfo->SetMaterialRequirement(AURORA_FACE_MATERIAL_CAMERA, true);
    Vector vStart(0.5f, 0.5f, 60.0f);
    Vector vHit(0.5f, 0.5f, -10.0f);
    if (pScene->HitCheck(vStart, vHit, &vHit, pHitInfo) && pHitInfo->MatchesMaterialRequirements(pHitInfo->m_nOutputMaterial))
    {
        sprintf(sResult, "OK, hit the trigger at (%.2f, %.2f, %.2f)", vHit.m_fX, vHit.m_fY, vHit.m_fZ);
        return sResult;
    }
    return "No hit on a trigger!";
}

char* disableocean(char* sArguments)
{
    return "Deprecated.  Use enableocean 0";
}

char* enableocean(char* sArguments)
{
    int bEnable = 0;
    if (sArguments != NULL && sscanf(sArguments, "%d", &bEnable) == 1)
    {
        for (int i = 0; i < Scenes.GetSize(); i++)
            Scenes[i]->m_bOceanEnabled = bEnable != 0;
    }
    Scene* pScene = GetHighestPriorityScene();
    if (pScene == NULL)
        return "No current scene.";
    sprintf(g_sConsoleBuffer, "%d", pScene->m_bOceanEnabled);
    return g_sConsoleBuffer;
}

char* setoceanplaneheight(char* sArguments)
{
    float fHeight;
    if (sscanf(sArguments, "%f", &fHeight) != 1)
        return "eh? Need 1 float as input....";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "eh? Couldn't find scene...";
    pScene->SetOceanPlaneHeight(fHeight);
    return "Done.";
}

char* oceanplaneheight(char* sArguments)
{
    float fHeight;
    if (sscanf(sArguments, "%f", &fHeight) == 1)
    {
        for (int i = 0; i < Scenes.GetSize(); i++)
            Scenes[i]->SetOceanPlaneHeight(fHeight);
    }
    Scene* pScene = GetHighestPriorityScene();
    if (pScene == NULL)
        return "no scene";
    sprintf(g_sConsoleBuffer, "%f", pScene->GetOceanPlaneHeight());
    return g_sConsoleBuffer;
}

char* setoceanfresnel(char* sArguments)
{
    float fFresnel;
    if (sscanf(sArguments, "%f", &fFresnel) != 1)
        return "eh? Need 1 float as input....";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "eh? Couldn't find scene...";
    pScene->SetOceanFresnel(fFresnel);
    return "Done.";
}

char* setoceantiling(char* sArguments)
{
    float fTiling;
    if (sscanf(sArguments, "%f", &fTiling) != 1)
        return "eh? Need 1 float as input....";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "eh? Couldn't find scene...";
    pScene->SetOceanTiling(fTiling);
    return "Done.";
}

char* setoceanres(char* sArguments)
{
    int nHeight;
    int nWidth;
    if (sscanf(sArguments, "%d %d", &nHeight, &nWidth) != 2)
        return "eh? Need 2 ints as input....";
    Scene* pScene = currentscene;
    if (pScene == NULL)
        pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "eh? Couldn't find scene...";
    pScene->SetOceanTesselation(nHeight, nWidth);
    return "Done.";
}

char* setoceanmaterial(char* sArguments)
{
    char sBumpMap[64];
    char sEnvMap[64];
    sBumpMap[0] = 0;
    sEnvMap[0] = 0;
    if (sscanf(sArguments, "%s %s", sBumpMap, sEnvMap) != 2)
        return "Usage: setoceanmaterial [bumpmapname] [cubemapname]";
    Scene* pScene = currentscene;
    if (pScene == NULL)
        pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "eh? Couldn't find scene...";
    CBaseMaterial* pMaterial = new CBaseMaterial;
    pMaterial->SetBumpMap(sBumpMap);
    pMaterial->SetEnvMap(sEnvMap);
    pScene->SetOceanMaterial(pMaterial);
    return "Done.";
}

char* setoceanwaveclip(char* sArguments)
{
    float fNear;
    float fFar;
    if (sscanf(sArguments, "%f %f", &fNear, &fFar) != 2)
        return "eh? Need 2 floats as input....";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "eh? Couldn't find scene...";
    pScene->SetOceanClip(fNear, fFar);
    return "Done.";
}

char* setoceanwaveheights(char* sArguments)
{
    float f0;
    float f1;
    float f2;
    float f3;
    if (sscanf(sArguments, "%f %f %f %f", &f0, &f1, &f2, &f3) != 4)
        return "eh? Need 4 floats as input....";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "eh? Couldn't find scene...";
    pScene->SetOceanWaveHeights(f0, f1, f2, f3);
    return "Done.";
}

char* setoceanwaveoffsets(char* sArguments)
{
    float f0;
    float f1;
    float f2;
    float f3;
    if (sscanf(sArguments, "%f %f %f %f", &f0, &f1, &f2, &f3) != 4)
        return "eh? Need 4 floats as input....";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "eh? Couldn't find scene...";
    pScene->SetOceanWaveOffsets(f0, f1, f2, f3);
    return "Done.";
}

char* setoceanwavefreqs(char* sArguments)
{
    float f0;
    float f1;
    float f2;
    float f3;
    if (sscanf(sArguments, "%f %f %f %f", &f0, &f1, &f2, &f3) != 4)
        return "eh? Need 4 floats as input....";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "eh? Couldn't find scene...";
    pScene->SetOceanWaveFreqs(f0, f1, f2, f3);
    return "Done.";
}

char* setoceanwavedirx(char* sArguments)
{
    float f0;
    float f1;
    float f2;
    float f3;
    if (sscanf(sArguments, "%f %f %f %f", &f0, &f1, &f2, &f3) != 4)
        return "eh? Need 4 floats as input....";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "eh? Couldn't find scene...";
    pScene->SetOceanWaveDirX(f0, f1, f2, f3);
    return "Done.";
}

char* setoceanwavediry(char* sArguments)
{
    float f0;
    float f1;
    float f2;
    float f3;
    if (sscanf(sArguments, "%f %f %f %f", &f0, &f1, &f2, &f3) != 4)
        return "eh? Need 4 floats as input....";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "eh? Couldn't find scene...";
    pScene->SetOceanWaveDirY(f0, f1, f2, f3);
    return "Done.";
}

char* setoceanuvdir(char* sArguments)
{
    float fDirX;
    float fDirY;
    if (sscanf(sArguments, "%f %f", &fDirX, &fDirY) != 2)
        return "eh? Need 2 floats as input....";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "eh? Couldn't find scene...";
    pScene->SetOceanUVDir(fDirX, fDirY);
    return "Done.";
}

char* setoceanuvspeed(char* sArguments)
{
    float fSpeed;
    if (sscanf(sArguments, "%f", &fSpeed) != 1)
        return "eh? Need 1 float as input....";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "eh? Couldn't find scene...";
    pScene->m_fOceanUVSpeed = fSpeed;
    return "Done.";
}

char* setglobalwind(char* sArguments)
{
    float fX;
    float fY;
    float fZ;
    if (sscanf(sArguments, "%f %f %f", &fX, &fY, &fZ) != 3)
        return "eh? Need 3 floats as input....";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "eh? Couldn't find scene...";
    Vector vGlobalWind(fX, fY, fZ);
    pScene->m_pWindManager->SetGlobalWind(vGlobalWind);
    return "Done.";
}

char* setwindupdate(char* sArguments)
{
    float fInterval;
    if (sscanf(sArguments, "%f", &fInterval) != 1)
        return "eh? Need 1 float as input....";
    if (AurSetGlobalWindUpdate(fInterval))
        return "Success!";
    return "Couldn't find scene";
}

char* setglobalwindvariation(char* sArguments)
{
    float fMaximumDeviation = 0.0f;
    float fVariation = 0.0f;
    int nRead = sscanf(sArguments, "%f %f", &fMaximumDeviation, &fVariation);
    if (nRead != 1 && nRead != 2)
        return "eh? Need 1 or 2 floats as input...";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "eh? Couldn't find scene...";
    pScene->m_pWindManager->SetMaximumDeviation(fMaximumDeviation * 0.017453292f, fVariation * 0.017453292f);
    return "Done.";
}

char* setwindmaxgust(char* sArguments)
{
    float fGustMax;
    if (sscanf(sArguments, "%f", &fGustMax) != 1)
        return "eh? Need 1 float as input....";
    if (AurSetGlobalWindGustMax(fGustMax))
        return "Success!";
    return "Couldn't find scene";
}

// PC 0x005EB190
bool AurSetGlobalWind(Vector vWind)
{
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
    {
        pScene = FindScene("scene");
    }
    if (pScene != NULL)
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
    if (pScene == NULL)
    {
        pScene = FindScene("mainscene");
    }
    if (pScene == NULL)
    {
        pScene = FindScene("scene");
    }
    if (pScene != NULL)
    {
        return pScene->m_pWindManager->GetBaseWind();
    }
    return Vector(-1.0f, -1.0f, -1.0f);
}
// PC 0x005EB260
bool AurSetGlobalWindVariation(float fMaximumDeviation, float fVariation)
{
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
    {
        pScene = FindScene("scene");
    }
    if (pScene != NULL)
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
    if (pScene == NULL)
    {
        pScene = FindScene("mainscene");
    }
    if (pScene == NULL)
    {
        pScene = FindScene("scene");
    }
    if (pScene != NULL)
    {
        return Vector(pScene->m_pWindManager->m_fMaximumDeviation,
                      pScene->m_pWindManager->m_fMaximumDeviationVariation, 0.0f);
    }
    return Vector(-1.0f, -1.0f, -1.0f);
}

float AurGetGlobalWindUpdate()
{
    Scene* pScene = currentscene;
    if (pScene == NULL)
        pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene != NULL)
        return pScene->m_pWindManager->m_fNoiseInterval;
    return -1.0f;
}

float AurGetGlobalWindGustMax()
{
    Scene* pScene = currentscene;
    if (pScene == NULL)
        pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene != NULL)
        return pScene->m_pWindManager->m_fGustInterval;
    return -1.0f;
}

char* setpointwind(char* sArguments)
{
    float fRadius;
    float fDuration;
    float fIntensity;
    Vector vPosition(0.0f, 0.0f, 0.0f);
    int nRead = sscanf(sArguments, "%f %f %f %f %f %f", &vPosition.m_fX, &vPosition.m_fY, &vPosition.m_fZ,
                       &fRadius, &fDuration, &fIntensity);
    if (nRead != 5 && nRead != 6)
        return "Usage: setpointwind position radius duration intensity";
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "eh? Couldn't find scene...";
    pScene->m_pWindManager->AddPointSourceWind(vPosition, fRadius, fDuration, fIntensity);
    return "Done.";
}

char* getgobpos(char* sArguments)
{
    Gob* pGob = FindGob(sArguments);
    if (pGob == NULL)
        return "NULL";
    char* sResult = new char[64];
    sprintf(sResult, "x %f y %f z %f", pGob->m_vPosition.m_fX, pGob->m_vPosition.m_fY, pGob->m_vPosition.m_fZ);
    return sResult;
}

// PC 0x005E7F20
bool Scene::SetObjectScale(CAurObject* pObject, float fScale)
{
    return pObject->SetObjectScale(fScale, true);
}
// PC 0x005E7F40
unsigned char Scene::SetGeomFadeProperties(int nProperties)
{
    if (nProperties != ENABLE_FADE && nProperties != DISABLE_FADE && nProperties != ALWAYS_FADE)
    {
        return 0;
    }
    geomFadeEnabled = nProperties;
    return 1;
}

// PC 0x005EB320
bool AurSetGlobalWindUpdate(float fInterval)
{
    Scene* pScene = currentscene;
    if (pScene == NULL)
    {
        pScene = FindScene("mainscene");
    }
    if (pScene == NULL)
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
    if (pScene == NULL)
    {
        pScene = FindScene("mainscene");
    }
    if (pScene == NULL)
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
            for (i = 0; i < gobs.GetSize(); i++)
            {
                Gob* pGob = gobs[i];
                if (pGob->m_pScene == this || pGob->m_pScene == NULL)
                {
                    pGob->SetBaseAnimationSpeed(fSpeed, false);
                }
            }
        }
        else
        {
            for (i = 0; i < NUM_OBJECT_LISTS; i++)
            {
                for (int j = 0; j < m_alstObjects[i].GetSize(); j++)
                {
                    m_alstObjects[i][j]->SetBaseAnimationSpeed(fSpeed, false);
                }
            }
        }
    }
}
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
            for (int i = 0; i < gobs.GetSize(); i++)
            {
                Gob* pGob = gobs[i];
                if (pGob->m_pScene == this || pGob->m_pScene == NULL)
                {
                    pGob->SetBaseAnimationSpeed(pGob->GetBaseAnimationSpeed() * fMultiplier, false);
                }
            }
        }
        else
        {
            for (int nList = 0; nList < NUM_OBJECT_LISTS; nList++)
            {
                for (int i = 0; i < m_alstObjects[nList].GetSize(); i++)
                {
                    m_alstObjects[nList][i]->SetBaseAnimationSpeed(m_alstObjects[nList][i]->GetBaseAnimationSpeed() * fMultiplier, false);
                }
            }
        }
    }
}

char* setscenespeed(char* sArguments)
{
    float fSpeed;
    if (sscanf(sArguments, "%f", &fSpeed) == 1)
    {
        for (int i = 0; i < Scenes.GetSize(); i++)
            Scenes[i]->SetSceneSpeed(fSpeed, Scene::SCENE_SPEED_OBJECTS | Scene::SCENE_SPEED_ENVIRONMENT, true);
    }
    Scene* pScene = GetHighestPriorityScene();
    if (pScene == NULL)
        return "no scene";
    fSpeed = pScene->GetSceneSpeed();
    sprintf(g_sConsoleBuffer, "%f", fSpeed);
    return g_sConsoleBuffer;
}

char* setgobspeed(char* sArguments)
{
    char sGob[64];
    float fSpeed;
    if (sscanf(sArguments, "%s%f", sGob, &fSpeed) < 2)
        return "incorrect parameters  usage: setgobspeed GobName Speed\n";
    Gob* pGob = FindGob(sGob);
    if (pGob == NULL)
        return "could not find gob";
    pGob->SetAnimationSpeed(fSpeed);
    return "Success";
}

char* setscale(char* sArguments)
{
    char* sGob = GetToken(&sArguments);
    if (sGob == NULL)
        return "usage: setscale <objectname> <scale>";
    Gob* pGob = FindGob(sGob);
    if (pGob == NULL)
        return "Could not find object";
    float fScale = (float)atof(GetToken(&sArguments));
    if (pGob->m_pScene != NULL && !pGob->m_pScene->SetObjectScale(pGob, fScale))
        return "NULL";
    return "SUCCESS";
}

// PC 0x005E7F70
float Scene::GetObjectScale(CAurObject* pObject)
{
    return ((Gob*)pObject)->m_fScale;
}

char* setgeomfade(char* sArguments)
{
    int nProperties = atoi(GetToken(&sArguments));
    Scene* pScene = FindScene("mainscene");
    if (pScene == NULL)
        pScene = FindScene("scene");
    if (pScene == NULL)
        return "NULL";
    if (!pScene->SetGeomFadeProperties(nProperties))
        return "NULL";
    return "SUCCESS";
}

RenderOptions::RenderOptions()
{
    m_pScene = NULL;
    m_bBrightenEnabled = false;
}

// PC 0x005E7FA0
RenderOptions::~RenderOptions()
{
}

Scene* RenderOptions::GetScene()
{
    return m_pScene;
}

// PC 0x005E7FB0
void RenderOptions::SetFilmNoiseTexture(const char* sTexture)
{
    if (m_pScene->m_pFilmNoiseTexture != NULL)
    {
        AurTextureRelease(m_pScene->m_pFilmNoiseTexture);
        m_pScene->m_pFilmNoiseTexture = NULL;
    }
    m_pScene->m_pFilmNoiseTexture = AurTextureGet((char*)sTexture);
}
// PC 0x005E7FF0
const char* RenderOptions::GetFilmNoiseTexture() const
{
    return m_pScene->m_pFilmNoiseTexture->GetName();
}

// PC 0x005EB580
int CAurRoom::PlayAnimation(char* sAnimation, float fSpeed, int nFlags, float fBlend, float fStart)
{
    bool bPlayed = true;
    int i;
    for (i = 0; i < m_lstNonShadowedGobs.GetSize(); i++)
    {
        int nResult = m_lstNonShadowedGobs[i]->PlayAnimation(sAnimation, fSpeed, nFlags, fBlend, fStart, NULL);
        bPlayed = bPlayed && nResult != 0;
    }
    for (i = 0; i < m_lstShadowedGobs.GetSize(); i++)
    {
        int nResult = m_lstShadowedGobs[i]->PlayAnimation(sAnimation, fSpeed, nFlags, fBlend, fStart, NULL);
        bPlayed = bPlayed && nResult != 0;
    }
    return bPlayed ? 1 : 0;
}
// PC 0x005EB640
CAurObject* Scene::GetClosestVisibleObjectToObject(CAurObject* pObject)
{
    Gob* pClosest = 0;
    float fClosest = -1.0f;
    bool bFirst = true;
    Vector vPosition = pObject->GetPosition();
    for (int i = 0; i < NUM_OBJECT_LISTS; i++)
    {
        for (int j = 0; j < m_alstObjects[i].GetSize(); j++)
        {
            Gob* pGob = m_alstObjects[i][j];
            if (pGob->m_pModel != NULL && pGob->AsCamera() == NULL && pGob != &m_FocusGob)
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

// PC 0x005F2D30
CAurRoom* Scene::LoadRoom(CAurRoom* pRoom)
{
    if (pRoom->m_nLoadState == CAurRoom::ROOM_LOADED || !m_bAllowRoomLoading)
    {
        return pRoom;
    }

    AurTextureSetModeStatic();
    int nLength = strlen(pRoom->m_sName);
    char sPrefix[3];
    sPrefix[0] = tolower(pRoom->m_sName[0]);
    sPrefix[1] = tolower(pRoom->m_sName[1]);
    sPrefix[2] = tolower(pRoom->m_sName[2]);
    if (pRoom->m_sName[nLength - 1] != '_' && !(sPrefix[0] == 'a' && sPrefix[1] == 'e' && sPrefix[2] == 'g') &&
        !(sPrefix[0] == 'a' && sPrefix[1] == 'u' && sPrefix[2] == 'i'))
    {
        char sName[64];
        sprintf(sName, "%s-a", pRoom->m_sName);
        AurAddResourceImageFile(sName, 0);
    }

    Model* pModel = FindModel(pRoom->m_sName);
    if (pModel == NULL)
    {
        return NULL;
    }
    pModel->m_Classification.m_bAllRooms = 1;
    pModel->AddRef((Model*)0);

    List<MdlNode*> lstNonShadowed;
    List<MdlNode*> lstShadowed;
    FindRoomGobNodes(pModel->m_pRootNode, pModel->m_sName, lstNonShadowed, lstShadowed);
    Part* pRootPart = CreateInstanceTree(pModel->m_pRootNode);
    pRoom->m_lstNonShadowedGobs.SetSize(lstNonShadowed.m_nCount);
    pRoom->m_lstShadowedGobs.SetSize(lstShadowed.m_nCount);
    int i;
    for (i = 0; i < lstNonShadowed.m_nCount; i++)
    {
        Gob* pGob = new Gob(lstNonShadowed[i]->TranslateNodeName());
        pRoom->m_lstNonShadowedGobs[i] = pGob;
        pGob->m_pModel = pModel;
        pModel->AddRef(pGob);
    }
    for (i = 0; i < lstShadowed.m_nCount; i++)
    {
        Gob* pGob = new Gob(lstShadowed[i]->TranslateNodeName());
        pRoom->m_lstShadowedGobs[i] = pGob;
        pGob->m_pModel = pModel;
        pModel->AddRef(pGob);
    }
    LoadRoomParts(pRoom, pModel, pRootPart, this, pRoom->m_lstNonShadowedGobs, lstNonShadowed, pRoom->m_lstShadowedGobs,
             lstShadowed);
    for (i = 0; i < lstNonShadowed.m_nCount; i++)
    {
        Gob* pGob = pRoom->m_lstNonShadowedGobs[i];
        PostProcessGob(pGob);
        pGob->SetScene(this, 1, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    }
    for (i = 0; i < lstShadowed.m_nCount; i++)
    {
        Gob* pGob = pRoom->m_lstShadowedGobs[i];
        PostProcessGob(pGob);
        pGob->SetScene(this, 0, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    }
    RegisterStaticMaterials(pRoom);
    AurTextureSetModeDynamic();
    pRoom->m_nLoadState = CAurRoom::ROOM_LOADED;
    if (pRoom->m_pLoadedCallback != 0)
    {
        (pRoom->*pRoom->m_pLoadedCallback)(pRoom);
    }
    return pRoom;
}

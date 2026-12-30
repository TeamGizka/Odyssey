#include "../Math3D/ssevector.h"
#include "aurora.h"
#include "aurtexman.h"
#include "aurdraw.h"
#include "aurmodel.h"

#include "aurscene.h"
#include "aurmaterial.h"
#include "aurcamera.h"
#include "aurglext.h"
#include "aurvertexprog.h"
#include "aurlightmanager.h"
#include "aurrenderdx.h"
#include "aurdxpool.h"
#include "partcollision.h"
#include "aurtexcontrol.h"
#include "aurshadowmanager.h"
#include "aurskin.h"

#include <string.h>
#include <math.h>

#pragma inline_recursion(on)
const int enableenvmap = 1;
extern const int enablerender;
extern const int renderaabb;
extern const float g_fTransparentLastMax;
extern const int renderskin;
extern const int gpushadows;
extern const int wireframe;
const int enablerenderenv = 1;
extern const int usearbvertexprograms = 0;
extern const int enablelightmap = 1;
extern const int enablelighting = 1;
extern const int forcedoublesided = 0;
extern const int enabledoublesided = 1;
extern const int cachelastrenderpath = 0;
const int usedrawelements = 1;
static void ImmTexCoord2f(float fU, float fV);
static void ImmVertex3f(float fX, float fY, float fZ);

bool TreeHasGeometry(Part* pPart);
char TreeSetGeometryFlags(Part* pPart);
extern List<Gob*> gobs;
extern char* g_sConsoleBuffer;
const int weapontrailrender = 1;
int counttrans = 0;
int countgobs = 0;
int countfaces = 0;
int countparts = 0;
bool g_LogRenderPaths = false;
int g_OmitRenderPath = 0;
int minigamefix = 0;
int g_nRenderDanglyBones = 0;
int rendermaxdepth = 999999;
unsigned long g_CurVertToken[4] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF };
static float walkmeshcolors[18][4] =
{
    { 0.8f, 0.8f, 0.8f, 1.0f },
    { 0.580392f, 0.486275f, 0.313726f, 1.0f },
    { 0.8f, 0.8f, 0.0f, 1.0f },
    { 0.243137f, 0.588235f, 0.12549f, 1.0f },
    { 0.4f, 0.4f, 0.4f, 1.0f },
    { 0.596078f, 0.34902f, 0.184314f, 1.0f },
    { 0.0f, 0.745098f, 0.694118f, 1.0f },
    { 0.8f, 0.0f, 0.0f, 1.0f },
    { 0.996078f, 0.8f, 0.745098f, 1.0f },
    { 0.509804f, 0.0f, 0.501961f, 1.0f },
    { 0.623529f, 0.72549f, 0.72549f, 1.0f },
    { 0.501961f, 0.996078f, 0.8f, 1.0f },
    { 0.537255f, 0.615686f, 0.0f, 1.0f },
    { 0.286275f, 0.113725f, 0.0f, 1.0f },
    { 0.278431f, 0.356863f, 0.137255f, 1.0f },
    { 0.8f, 0.388235f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0941177f, 0.8f, 1.0f },
};
static float walkmeshcolors_nolensflare[46][4] =
{
    { 0.8f, 0.8f, 0.8f, 1.0f },
    { 0.580392f, 0.486275f, 0.313726f, 1.0f },
    { 0.8f, 0.8f, 0.0f, 0.0f },
    { 0.243137f, 0.588235f, 0.12549f, 1.0f },
    { 0.4f, 0.4f, 0.4f, 1.0f },
    { 0.596078f, 0.34902f, 0.184314f, 1.0f },
    { 0.0f, 0.745098f, 0.694118f, 1.0f },
    { 0.8f, 0.0f, 0.0f, 1.0f },
    { 0.996078f, 0.8f, 0.745098f, 1.0f },
    { 0.509804f, 0.0f, 0.501961f, 1.0f },
    { 0.623529f, 0.72549f, 0.72549f, 1.0f },
    { 0.501961f, 0.996078f, 0.8f, 1.0f },
    { 0.537255f, 0.615686f, 0.0f, 1.0f },
    { 0.286275f, 0.113725f, 0.0f, 1.0f },
    { 0.278431f, 0.356863f, 0.137255f, 1.0f },
    { 0.8f, 0.388235f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0941177f, 0.8f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
};
static float walkmeshcolor_default[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
static float walkmeshcolor_both[4] = { 0.0f, 0.8f, 0.8f, 1.0f };
static float walkmeshcolor_hitcheck[4] = { 0.0f, 0.0f, 0.8f, 1.0f };
static float walkmeshcolor_walkable[4] = { 0.0f, 0.8f, 0.0f, 1.0f };
static float walkmeshcolor_neither[4] = { 0.8f, 0.0f, 0.0f, 1.0f };
static char* aabbcolornames[] = { "normal", "passable", "nolensflare" };
// Index of the name; the colors are made again when it changes
static int aabbcolormode = 1;
int rendervolumesassolids = 1;
static float testpath[12] = { 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 2.0f, 0.0f, 2.0f, 0.0f, 0.0f };
Vector g_vOne(1.0f, 1.0f, 1.0f);
static const Vector projectioncolor(1.0f, 1.0f, 1.0f);
static const float projectionalpha = 0.2f;
extern const int enableplaceholders = 0;
const float BOUNDING_BOX_MINIMUM_TOP = 0.1f;    // a flat box is drawn this high
const float MOTION_TRAIL_FRAME_DISTANCE = 0.25f;    // of the ghosts; then the alpha of the last and the first
const float MOTION_TRAIL_MINIMUM_ALPHA = 0.01f;
const float MOTION_TRAIL_MAXIMUM_ALPHA = 0.4f;
Vector g_vZero;
extern float fShadowRadiusHack;
extern int g_nFaceMaterialsNum;
float alphatest;
// Depth offsets of the front and back passes of a skin shadow volume.
#define SKIN_SHADOW_FRONT_OFFSET 0.002f
#define SKIN_SHADOW_BACK_OFFSET 0.004f

#define WEAPON_TRAIL_POOL_FORMAT POOL_FORMAT_VT
#define WEAPON_TRAIL_PIXEL_SHADER PIXEL_SHADER_NONE

// PC 0x005F57C0
void D3DRender::SetPixelShaderAmbientColor(Vector& vColor, float fAlpha)
{
    float fW = fAlpha;
    cm_lpd3dDevice->SetPixelShaderConstantF(0, Homogenize(vColor, fW), 1);
}

// PC 0x005F5800
int countreset()
{
    countbinds = 0;
    countgobs = 0;
    countfaces = 0;
    countparts = 0;
    counttrans = 0;
    return 0;
}

void DrawFrame(const Vector& vMinimum, const Vector& vMaximum, const Vector& vColor)
{
    D3DRender::DrawAxisAlignedFrame(vMinimum, vMaximum, vColor);
}

// PC 0x005F5820
void PartTriMesh::TransformTextureMatrix()
{
    D3DRender::TransformTextureMatrix(m_fTextureAngle);
}
// PC 0x005F5880
void PartTriMesh::RestoreTextureMatrix()
{
    D3DRender::RestoreTextureMatrix(m_fTextureAngle);
}
// PC 0x005F58B0
void PartTriMesh::RotateTexture(float fAngle)
{
    m_fTextureAngle = fAngle;
}

// PC 0x005F58C0
void DoEnvMapTransform(CAurTexture* pTexture, unsigned int nStage)
{
    float m[16];

    if (AurCubeMapAvailable() != 0 && pTexture->IsCubeMap())
    {
        D3DRender::SetActiveTexture(nStage);
        D3DRender::SetMatrixMode(Aurora::TRANSFORM_TEXTURE);
        D3DRender::PushCurrentMatrix();
        if (CurrentCamera != NULL)
        {
            MakeMatrix4x4(m, g_vZero, CurrentCamera->m_qOrientation);
        }
        else
        {
            Quaternion qOrientation;
            MakeMatrix4x4(m, g_vZero, qOrientation);
        }
        D3DRender::MultMatrix(m);
        D3DRender::SetTransform(Aurora::TRANSFORM_TEXTURE);
        D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
        D3DRender::SetActiveTexture(0);
    }
}

static void ImmTexCoord2f(float fU, float fV)
{
    D3DRender::SetVertexData2f(Aurora::STREAM_TEXCOORD, fU, fV);
}

// PC 0x005F5980
void UndoEnvMapTransform(CAurTexture* pTexture, unsigned long nStage)
{
    if (AurCubeMapAvailable() != 0 && pTexture->IsCubeMap())
    {
        D3DRender::SetActiveTexture(nStage);
        D3DRender::SetMatrixMode(Aurora::TRANSFORM_TEXTURE);
        D3DRender::PopCurrentMatrix();
        D3DRender::SetTransform(Aurora::TRANSFORM_TEXTURE);
        D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
        D3DRender::SetActiveTexture(0);
    }
}

static void ImmVertex3f(float fX, float fY, float fZ)
{
    D3DRender::SetVertexData4f(Aurora::STREAM_POSITION, fX, fY, fZ, 1.0f);
}

// PC 0x005F59D0
void PartTriMesh::PushPrimitives()
{
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)m_pMdlNode;
    SetupVertexArrays();
    if (pNode->m_nIndexPool == D3DRender::INVALID_POOL)
    {
        RenderSystem::Log("INVALID -1 INDEX TOKEN IN PushPrimitives!\n");
    }
    else
    {
        D3DRender::DrawElements((Aurora::AuroraPrimitiveTypes)pNode->m_nPrimitiveType, pNode->m_nIndexCount, 0,
                                pNode->m_nIndexPool);
    }
    countfaces += pNode->m_nIndexCount / 3;
    UnSetupVertexArrays();
}
// PC 0x005F5A40
void PartCloth::PushPrimitives()
{
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)m_pMdlNode;
    unsigned int nStride = pNode->m_pVertexData->m_anStride[0];
    int nOffset = m_nVertexOffset;
    int nSize = pNode->m_nVertexCount * nStride;
    unsigned long nPool = m_nVertexPool;
    unsigned char* pVertices = (unsigned char*)D3DRender::LockPool(nPool, nOffset, nSize, D3DLOCK_NOOVERWRITE);
    for (int i = 0; i < pNode->m_nVertexCount; ++i)
    {
        Vector* pPosition = &m_pPositions[i];
        Vector* pNormal = &m_pNormals[i];
        Vector* pVertexPosition = (Vector*)(pVertices + pNode->m_nPositionOffset + i * nStride);
        *pVertexPosition = *pPosition;
        Vector* pVertexNormal = (Vector*)(pVertices + pNode->m_nNormalOffset + i * nStride);
        *pVertexNormal = *pNormal;
    }
    D3DRender::UnlockPool(m_nVertexPool);
    SetupVertexArrays();
    D3DRender::DrawElements((Aurora::AuroraPrimitiveTypes)pNode->m_nPrimitiveType, pNode->m_nIndexCount, 0,
                            pNode->m_nIndexPool);
    countfaces += pNode->m_nIndexCount / 3;
    UnSetupVertexArrays();
}
// PC 0x005F5B80
void PartCloth::SetupVertexArrays()
{
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)m_pMdlNode;
    Model* pModel = pNode->m_pModel->AsModel();
    D3DRender::SetInterleavedBuffer(pNode->m_pVertexData->m_anStride[0], 0, m_nVertexPool, pNode->m_nVertexCount,
                                    pNode, m_nVertexOffset, 0);
    for (unsigned long nStream = 0; nStream < 4; ++nStream)
    {
        if (nStream != 0)
        {
            D3DRender::SetInterleavedBuffer(pNode->m_pVertexData->m_anStride[nStream], 0,
                                            pModel->m_pnVertexPools[nStream * 3 + pNode->m_pVertexData->m_anPoolIndex[nStream]],
                                            pNode->m_nVertexCount, pNode, pNode->m_pVertexData->m_anOffset[nStream], nStream);
        }
    }
}

void PartCloth::UnSetupVertexArrays()
{
}
// PC 0x005F5C20
void RenderBase(PartTriMesh* pPart)
{
    if (enablerender != 0)
    {
        if (enablelighting == 0)
        {
            D3DRender::Disable(Aurora::ENABLE_LIGHTING);
            D3DRender::DisableClientState(Aurora::CLIENT_STATE_COLOR);
            D3DRender::SetColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        }
        ++countparts;
        MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)pPart->m_pMdlNode;
        if (pNode->m_nTextureCount < 1)
        {
            D3DRender::DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
        }
        if (usedrawelements != 0)
        {
            pPart->PushPrimitives();
        }
        else
        {
            Vector* pVertices = (Vector*)pNode->m_pVertexData;
            float* pTexCoords = (float*)(pVertices + pNode->m_nVertexCount * 2);
            unsigned short* pIndices = (unsigned short*)pNode->m_nIndexPool;
            D3DRender::BeginImmediatePrimitive((Aurora::AuroraPrimitiveTypes)pNode->m_nPrimitiveType);
            for (int i = 0; i < pNode->m_nIndexCount; ++i)
            {
                int nVertex = pIndices[i];
                ImmTexCoord2f(pTexCoords[nVertex * 2], pTexCoords[nVertex * 2 + 1]);
                ImmVertex3f(pVertices[nVertex].m_fX, pVertices[nVertex].m_fY, pVertices[nVertex].m_fZ);
            }
            D3DRender::EndImmediatePrimitive(0);
        }
        if (pNode->m_nTextureCount < 1)
        {
            D3DRender::EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
        }
        if (enablelighting == 0)
        {
            D3DRender::Enable(Aurora::ENABLE_LIGHTING);
            D3DRender::EnableClientState(Aurora::CLIENT_STATE_COLOR);
        }
    }
}
// PC 0x005F5C80
void RenderLightMapped(PartTriMesh* pPart)
{
    if (currentscene == NULL)
    {
        RenderBase(pPart);
        return;
    }
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)pPart->m_pMdlNode;
    CBaseMaterial* pMaterial;
    if (pPart->m_pLocalMaterial != NULL)
    {
        pMaterial = pPart->m_pLocalMaterial;
    }
    else
    {
        pMaterial = pNode->m_pNodeMaterial;
    }
    CAurTexture* pTexture;
    if (pMaterial != NULL)
    {
        pTexture = pMaterial->m_pTexture0;
    }
    else
    {
        pTexture = AurTextureGetNULL();
    }
    PartSkin* pSkin = pPart->AsPartSkin();
    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        fAlpha *= ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
    }
    if (pSkin == NULL || RenderSystem::r_settings.m_bSoftwareSkinning)
    {
        D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
        if (!(pNode->m_nVertexFormat & VERTEX_FORMAT_COLOR))
        {
            if (stricmp(pTexture->GetName(), "L12_misc01") == 0 && pMaterial->m_vDecalMultiplier.m_fX == 0.5f)
            {
                Dx9State::SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
            }
            D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_LIGHTMAPPED]->Enable();
        }
        else
        {
            D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_LIGHTMAPPED_COLOR]->Enable();
        }
        currentscene->m_nShadowGobCount = 1;
    }
    else
    {
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_LIGHTMAPPED]->Enable();
        D3DRender::SetVertexShaderConstant(17, 0.0f, 0.0f, 0.0f, fAlpha);
        currentscene->m_nShadowGobCount = 2;
    }
    D3DRender::SetVertexShaderConstant(14, pPart->m_fTextureWCoord, 0.0f, 0.0f, 0.0f);
    currentscene->m_nShadowCount = 8;

    int nShader;
    CAurTexture* pLightMap;
    if (pTexture->IsNull())
    {
        if (pNode->m_nVertexFormat & VERTEX_FORMAT_COLOR)
        {
            nShader = PIXEL_SHADER_COLOR_ONLY;
            pLightMap = NULL;
        }
        else
        {
            nShader = PIXEL_SHADER_LIGHTMAP_ONLY;
            pLightMap = pPart->m_pTexture1;
            if (pLightMap == NULL)
            {
                pLightMap = AurTextureGetNULL();
            }
            D3DRender::SetActiveTexture(1);
            D3DRender::EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
            D3DRender::SetActiveTexture(0);
        }
    }
    else
    {
        if (pNode->m_nVertexFormat & VERTEX_FORMAT_COLOR)
        {
            nShader = PIXEL_SHADER_DECAL_COLOR;
            pLightMap = NULL;
        }
        else
        {
            nShader = PIXEL_SHADER_LIGHTMAP;
            pLightMap = pPart->m_pTexture1;
            if (pLightMap == NULL)
            {
                pLightMap = AurTextureGetNULL();
            }
            D3DRender::SetActiveTexture(1);
            D3DRender::EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
            D3DRender::SetActiveTexture(0);
        }
    }
    D3DRender::EnablePixelShaders(nShader, true, pTexture, pLightMap, NULL, NULL);

    float afConstants[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    if (pMaterial != NULL)
    {
        afConstants[0] = pMaterial->m_vDecalMultiplier.m_fX;
        afConstants[1] = pMaterial->m_vDecalMultiplier.m_fY;
        afConstants[2] = pMaterial->m_vDecalMultiplier.m_fZ;
        afConstants[3] = (float)pMaterial->m_nOpacity1;
    }
    else
    {
        afConstants[0] = 0.5f;
        afConstants[1] = 0.5f;
        afConstants[2] = 0.5f;
        afConstants[3] = 0.0f;
    }
    afConstants[7] = fAlpha;
    D3DRender::SetPixelShaderConstant(0, afConstants, 2);

    RenderBase(pPart);

    D3DRender::EnablePixelShaders(nShader, false, NULL, NULL, NULL, NULL);
    D3DRender::SetActiveTexture(1);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
    D3DRender::SetActiveTexture(0);
    D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
}
// PC 0x005F5FC0
void RenderFabric(PartTriMesh* pPart)
{
    if (currentscene == NULL)
    {
        RenderBase(pPart);
        return;
    }

    PartSkin* pSkin = pPart->AsPartSkin();
    PartCloth* pCloth = pPart->AsPartCloth();
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)pPart->m_pMdlNode;
    CBaseMaterial* pMaterial = pPart->m_pLocalMaterial != NULL ? pPart->m_pLocalMaterial : pNode->m_pNodeMaterial;
    if (pMaterial == NULL || pMaterial->m_pTexture0->IsNull() || pMaterial->m_pTexture1->IsNull() || pMaterial->m_pTexture2->IsNull())
    {
        RenderBase(pPart);
        return;
    }
    if (pSkin != NULL && !RenderSystem::r_settings.m_bSoftwareSkinning)
    {
        if (!(pNode->m_nVertexFormat & VERTEX_FORMAT_TANGENT_BASIS))
        {
            D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_FABRIC]->Enable();
        }
        else
        {
            D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_FABRIC_TANGENT]->Enable();
        }
        currentscene->m_nShadowGobCount = 2;
    }
    else
    {
        D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
        if (pCloth != NULL)
        {
            if (!(pNode->m_nVertexFormat & VERTEX_FORMAT_TANGENT_BASIS))
            {
                D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FABRIC_CLOTH]->Enable();
            }
            else
            {
                D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FABRIC_CLOTH_TANGENT]->Enable();
            }
        }
        else
        {
            if (!(pNode->m_nVertexFormat & VERTEX_FORMAT_TANGENT_BASIS))
            {
                if (pNode->m_pVertexData->m_anStride[2] != 8)
                {
                    return;
                }
                D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FABRIC]->Enable();
            }
            else
            {
                D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FABRIC_TANGENT]->Enable();
            }
        }
        currentscene->m_nShadowGobCount = 1;
    }

    D3DRender::SetVertexShaderConstant(17, 0.0f, 2.0f, 0.5f, 1.0f);
    currentscene->m_nShadowCount = 14;
    bCareAboutLum = false;
    D3DRender::EnablePixelShaders(PIXEL_SHADER_FABRIC, true, pMaterial->m_pTexture0, pMaterial->m_pTexture1, pMaterial->m_pTexture2,
                                  currentscene->m_pRimLightMap);
    bCareAboutLum = true;

    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        fAlpha *= ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
    }
    float afConstant[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    afConstant[0] = (pMaterial->m_vDecalMultiplier.m_fX - 0.5f) * 2.0f;
    afConstant[1] = (pMaterial->m_vDecalMultiplier.m_fY - 0.5f) * 2.0f;
    afConstant[2] = (pMaterial->m_vDecalMultiplier.m_fZ - 0.5f) * 2.0f;
    afConstant[3] = fAlpha;
    D3DRender::SetPixelShaderConstant(1, afConstant, 1);
    if (pPart->m_pAurObject == NULL)
    {
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_COLOR, 0.0f, 0.0f, 0.0f, 0.0f);
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_POSITION, 0.0f, 0.0f, 0.0f, 0.0f);
    }

    RenderBase(pPart);

    D3DRender::EnablePixelShaders(PIXEL_SHADER_FABRIC, false, NULL, NULL, NULL, NULL);
    D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
}

// PC 0x005FB7D0
void RenderFabricLightMapped(PartTriMesh* pPart)
{
    if (currentscene == NULL || currentscene->m_pLightManager == NULL)
    {
        RenderBase(pPart);
    }
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)pPart->m_pMdlNode;
    CBaseMaterial* pMaterial = pPart->m_pLocalMaterial;
    if (pMaterial == NULL)
    {
        pMaterial = pNode->m_pNodeMaterial;
    }
    D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
    VertexProgram* pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FABRIC_LIGHTMAPPED];
    if (pNode->m_nVertexFormat & VERTEX_FORMAT_COLOR)
    {
        pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FABRIC_LIGHTMAPPED_COLOR];
    }
    pProgram->Enable();
    currentscene->m_nShadowGobCount = 1;

    D3DRender::SetVertexShaderConstant(14, pPart->m_fTextureWCoord, 0.0f, 0.0f, 0.0f);
    D3DRender::SetVertexShaderConstant(17, 0.0f, 2.0f, 0.5f, 1.0f);
    currentscene->m_nShadowCount = 15;

    SafePointer<PartLight>* pLights = currentscene->m_pLightManager->m_DynamicLightContainer.m_pRenderLights;
    int nLights = currentscene->m_pLightManager->m_DynamicLightContainer.m_nRenderLights;
    PartLight* pFirstLight = 0;
    if (nLights > 0)
    {
        pFirstLight = pLights[0];
    }
    PartLight* pLight = 0;
    for (int nLight = 0; nLight < nLights; nLight++)
    {
        if (pLights[nLight]->m_nAffectType & 1)
        {
            pLight = pLights[nLight];
            break;
        }
    }
    if (pLight != NULL)
    {
        D3DRender::SetVertexShaderConstant(18, pLight->m_vWorldPosition.m_fX, pLight->m_vWorldPosition.m_fY, pLight->m_vWorldPosition.m_fZ, 0.0f);
        D3DRender::SetVertexShaderConstant(19, 1.0f, 0.0f, 0.0f, 0.0f);
    }
    else if (pFirstLight != NULL)
    {
        D3DRender::SetVertexShaderConstant(18, pFirstLight->m_vWorldPosition.m_fX, pFirstLight->m_vWorldPosition.m_fY, pFirstLight->m_vWorldPosition.m_fZ, 0.0f);
        D3DRender::SetVertexShaderConstant(19, 1.0f, 1.0f, 0.0f, 0.0f);
    }
    else
    {
        D3DRender::SetVertexShaderConstant(19, 0.0f, 0.0f, 0.0f, 0.0f);
    }

    int nShader;
    if (!(pNode->m_nVertexFormat & VERTEX_FORMAT_COLOR))
    {
        D3DRender::SetActiveTexture(3);
        D3DRender::EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
        nShader = PIXEL_SHADER_FABRIC_LIGHT;
        D3DRender::EnablePixelShaders(nShader, true, pMaterial->m_pTexture0, pMaterial->m_pTexture1,
                                      pMaterial->m_pTexture2, pPart->m_pTexture1);
    }
    else
    {
        nShader = PIXEL_SHADER_FABRIC_COLOR;
        D3DRender::EnablePixelShaders(nShader, true, pMaterial->m_pTexture0, pMaterial->m_pTexture1,
                                      pMaterial->m_pTexture2, NULL);
    }

    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        fAlpha *= pPart->m_pAurObject->GetTotalAlpha();
    }
    float afColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    afColor[0] = (pMaterial->m_vDecalMultiplier.m_fX - 0.5f) * 2.0f;
    afColor[1] = (pMaterial->m_vDecalMultiplier.m_fY - 0.5f) * 2.0f;
    afColor[2] = (pMaterial->m_vDecalMultiplier.m_fZ - 0.5f) * 2.0f;
    afColor[3] = fAlpha;
    D3DRender::SetPixelShaderConstant(1, afColor, 1);

    RenderBase(pPart);
    D3DRender::EnablePixelShaders(nShader, false, NULL, NULL, NULL, NULL);
    D3DRender::SetActiveTexture(3);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
    D3DRender::SetActiveTexture(0);
    D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
}

// PC 0x005F62B0
void RenderFresnelLightMapped(PartTriMesh* pPart)
{
    CBaseMaterial* pMaterial = pPart->m_pLocalMaterial;
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)pPart->m_pMdlNode;
    if (pMaterial == NULL)
    {
        pMaterial = pNode->m_pNodeMaterial;
    }
    CAurTexture* pTexture1 = pPart->m_pTexture1;

    D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
    VertexProgram* pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FRESNEL_LIGHTMAPPED];
    if (pNode->m_nVertexFormat & VERTEX_FORMAT_COLOR)
    {
        pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FRESNEL_LIGHTMAPPED_COLOR];
    }
    pProgram->Enable();
    currentscene->m_nShadowGobCount = 1;

    D3DRender::SetVertexShaderConstant(14, pPart->m_fTextureWCoord, 0.0f, 0.0f, 0.0f);
    D3DRender::SetVertexShaderConstant(17, 0.0f, 2.0f, 0.0f, 1.0f);
    currentscene->m_nShadowCount = 16;

    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        fAlpha *= ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
    }
    float afConstants[8];
    afConstants[0] = afConstants[1] = afConstants[2] = pMaterial->m_fFalloff;
    afConstants[3] = 1.0f - pMaterial->m_fCubeMultiplier;
    afConstants[4] = (pMaterial->m_vDecalMultiplier.m_fX - 0.5f) * 2.0f;
    afConstants[5] = (pMaterial->m_vDecalMultiplier.m_fY - 0.5f) * 2.0f;
    afConstants[6] = (pMaterial->m_vDecalMultiplier.m_fZ - 0.5f) * 2.0f;
    afConstants[7] = fAlpha;
    bCareAboutLum = false;
    int nShader;
    if (!(pNode->m_nVertexFormat & VERTEX_FORMAT_COLOR))
    {
        nShader = PIXEL_SHADER_FRESNEL_LIGHT;
        D3DRender::EnablePixelShaders(nShader, true, pMaterial->m_pTexture0, pMaterial->m_pTexture1,
                                      pMaterial->m_pEnvMap, pTexture1);
    }
    else
    {
        nShader = PIXEL_SHADER_FRESNEL_COLOR;
        D3DRender::EnablePixelShaders(nShader, true, pMaterial->m_pTexture0, pMaterial->m_pTexture1,
                                      pMaterial->m_pEnvMap, NULL);
    }
    D3DRender::SetPixelShaderConstant(0, afConstants, 2);
    bCareAboutLum = true;

    RenderBase(pPart);

    D3DRender::EnablePixelShaders(nShader, false, NULL, NULL, NULL, NULL);
    D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
}

static void PushMatrix();

static void PopMatrix();

static void PopMatrix()
{
    D3DRender::PopCurrentMatrix();
}

// PC 0x005F6510
void RenderGlazeEnv(PartTriMesh* pPart, bool bLightMapped)
{
    PartSkin* pSkin = pPart->AsPartSkin();
    CBaseMaterial* pMaterial = pPart->m_pLocalMaterial;
    if (pMaterial == NULL)
    {
        pMaterial = ((MdlNodeTriMesh*)pPart->m_pMdlNode)->m_pNodeMaterial;
    }

    int nRimLighting = enablerimlighting;
    enablerimlighting = 0;
    float afConstant[4];
    if (pSkin == NULL || RenderSystem::r_settings.m_bSoftwareSkinning)
    {
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_GLAZE_ENV]->Enable();
        currentscene->m_nShadowGobCount = 1;
        D3DRender::SetVertexShaderConstant(16, 0.0f, 2.0f, 3.0f, 1.0f);
    }
    else
    {
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_GLAZE_ENV]->Enable();
        currentscene->m_nShadowGobCount = 2;
    }
    D3DRender::SetVertexShaderConstant(14, pMaterial->m_fBumpCoordMultiplier, 1.0f, 1.0f, pMaterial->m_fFalloff);
    currentscene->m_nShadowCount = 12;
    enablerimlighting = nRimLighting;

    D3DRender::SetMipMapLODBias(0, 0.0f);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_BONE_INDEX);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_LIGHT_VECTOR);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_TANGENT_BASIS0);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPY_SHINY_ENABLE, true, pMaterial->m_pBumpMap, NULL, NULL, pMaterial->m_pEnvMap);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPY_SHINY, true, NULL, NULL, NULL, NULL);

    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        fAlpha *= ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
    }
    float afColor[4];
    afColor[3] = fAlpha;
    afColor[0] = 1.0f;
    afColor[1] = 1.0f;
    afColor[2] = 1.0f;
    D3DRender::SetPixelShaderConstant(0, afColor, 1);

    RenderBase(pPart);

    D3DRender::ResetTextureStages();
    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPY_SHINY, false, NULL, NULL, NULL, NULL);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPY_SHINY_ENABLE, false, NULL, NULL, NULL, NULL);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_BONE_INDEX);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_LIGHT_VECTOR);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_TANGENT_BASIS0);
    D3DRender::SetMipMapLODBias(0, currentscene->m_fMipMapLODBias);
}
// PC 0x005F6700
void RenderGlaze(PartTriMesh* pPart, bool bLightMapped)
{
    static float fConst0[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    static float fConst1[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

    PartSkin* pSkin = pPart->AsPartSkin();
    CBaseMaterial* pMaterial = pPart->m_pLocalMaterial;
    if (pMaterial == NULL)
    {
        pMaterial = ((MdlNodeTriMesh*)pPart->m_pMdlNode)->m_pNodeMaterial;
    }

    VertexProgram* pProgram;
    if (pSkin == NULL || (pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_GLAZE],
                          RenderSystem::r_settings.m_bSoftwareSkinning))
    {
        pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_GLAZE];
    }
    pProgram->Enable();

    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        fAlpha *= ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
    }
    fConst0[3] = fAlpha;
    fConst1[0] = (pMaterial->m_vDecalMultiplier.m_fX - 0.5f) * 2.0f;
    fConst1[1] = (pMaterial->m_vDecalMultiplier.m_fY - 0.5f) * 2.0f;
    fConst1[2] = (pMaterial->m_vDecalMultiplier.m_fZ - 0.5f) * 2.0f;
    fConst1[3] = 1.0f - pMaterial->m_fCubeMultiplier;
    bCareAboutLum = false;
    if (pPart->m_pAurObject == NULL)
    {
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_COLOR, 0.0f, 0.0f, 0.0f, 0.0f);
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_POSITION, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    if (g_LogRenderPaths)
    {
        D3DRender::SaveTextureToFile(pMaterial->m_pTexture0);
        D3DRender::SaveTextureToFile(currentscene->m_pRimLightMap);
    }
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_GLAZE_ENABLE, true, pMaterial->m_pTexture0, NULL, NULL, currentscene->m_pRimLightMap);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_GLAZE_DECAL_RIMLIGHT, true, pMaterial->m_pTexture0, NULL, NULL, currentscene->m_pRimLightMap);
    D3DRender::SetPixelShaderConstant(0, fConst0, 1);
    D3DRender::SetPixelShaderConstant(1, fConst1, 1);

    RenderBase(pPart);

    D3DRender::EnablePixelShaders(PIXEL_SHADER_GLAZE_DECAL_RIMLIGHT, false, NULL, NULL, NULL, NULL);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_GLAZE_ENABLE, false, NULL, NULL, NULL, NULL);
    bCareAboutLum = true;
}

void RenderGlazeFog(PartTriMesh* pPart)
{
}

// PC 0x005F6900
void RenderGlazeLightMappedEnvPass(PartTriMesh* pPart, bool bLightMapped)
{
    static float fConst0[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)pPart->m_pMdlNode;
    CBaseMaterial* pMaterial = pPart->m_pLocalMaterial;
    if (pMaterial == NULL)
    {
        pMaterial = pNode->m_pNodeMaterial;
    }

    float afConstant[4];
    if (pPart->AsPartSkin() == NULL || RenderSystem::r_settings.m_bSoftwareSkinning)
    {
        D3DRender::SetVertexShaderConstant(17, currentscene->m_fFogNear, currentscene->m_fFogFar, currentscene->m_bFog ? 1.0f : 0.0f, 0.5f);
        VertexProgram* pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_GLAZE_LIGHTMAPPED_ENV];
        if (pNode->m_nVertexFormat & VERTEX_FORMAT_COLOR)
        {
            pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_GLAZE_LIGHTMAPPED_ENV_COLOR];
        }
        pProgram->Enable();
        if (currentscene->m_nShadowCount != 13)
        {
            D3DRender::SetVertexShaderConstant(16, 0.0f, 2.0f, 3.0f, 1.0f);
        }
        currentscene->m_nShadowGobCount = 1;
    }
    else
    {
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_GLAZE_LIGHTMAPPED_ENV]->Enable();
        currentscene->m_nShadowGobCount = 2;
    }
    D3DRender::SetVertexShaderConstant(14, pMaterial->m_fBumpCoordMultiplier, 0.0f, 0.0f, 0.0f);
    currentscene->m_nShadowCount = 13;

    D3DRender::EnableClientState(Aurora::CLIENT_STATE_BONE_INDEX);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_LIGHT_VECTOR);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_TANGENT_BASIS0);
    D3DRender::SetBlendFunc(Aurora::BLEND_ONE, Aurora::BLEND_ZERO);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPY_SHINY_ENABLE, true, pMaterial->m_pBumpMap, NULL, NULL, pMaterial->m_pEnvMap);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPY_SHINY_UNLIT, true, NULL, NULL, NULL, NULL);

    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        fAlpha *= ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
    }
    fConst0[3] = fAlpha;
    D3DRender::SetPixelShaderConstant(0, fConst0, 1);

    RenderBase(pPart);

    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPY_SHINY_UNLIT, false, NULL, NULL, NULL, NULL);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPY_SHINY_ENABLE, false, NULL, NULL, NULL, NULL);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_BONE_INDEX);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_LIGHT_VECTOR);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_TANGENT_BASIS0);
}

static void PushMatrix()
{
    D3DRender::PushCurrentMatrix();
}

// PC 0x005F6B20
void RenderGlazeLightMapped(PartTriMesh* pPart, bool bLightMapped)
{
    static float fConst0[4];
    static float fConst1[4];

    CBaseMaterial* pMaterial = pPart->m_pLocalMaterial;
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)pPart->m_pMdlNode;
    if (pMaterial == NULL)
    {
        pMaterial = pNode->m_pNodeMaterial;
    }

    VertexProgram* pProgram;
    if (pPart->AsPartSkin() == NULL || RenderSystem::r_settings.m_bSoftwareSkinning)
    {
        pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_GLAZE_LIGHTMAPPED];
        if (pNode->m_nVertexFormat & VERTEX_FORMAT_COLOR)
        {
            pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_GLAZE_LIGHTMAPPED_COLOR];
        }
    }
    else
    {
        pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_GLAZE_LIGHTMAPPED];
    }
    pProgram->Enable();

    D3DRender::SetVertexShaderConstant(16, 0.0f, 2.0f, 3.0f, 1.0f);
    D3DRender::SetVertexShaderConstant(13, 0.0f, 0.0f, 0.0f, currentscene->m_pLightManager->m_fFadeRate);
    D3DRender::SetVertexShaderConstant(14, 0.0f, 0.0f, pPart->m_fTextureWCoord, pMaterial->m_fBumpCoordMultiplier);

    D3DRender::EnableClientState(Aurora::CLIENT_STATE_BONE_INDEX);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_LIGHT_VECTOR);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_TANGENT_BASIS0);

    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        fAlpha *= ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
    }
    fConst0[0] = (pMaterial->m_vDecalMultiplier.m_fX - 0.5f) * 2.0f;
    fConst0[1] = (pMaterial->m_vDecalMultiplier.m_fY - 0.5f) * 2.0f;
    fConst0[2] = (pMaterial->m_vDecalMultiplier.m_fZ - 0.5f) * 2.0f;
    fConst0[3] = fAlpha;
    fConst1[2] = pMaterial->m_fFalloff;
    fConst1[1] = fConst1[2];
    fConst1[0] = fConst1[2];
    fConst1[3] = 1.0f - pMaterial->m_fCubeMultiplier;
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    int nShader;
    if (pNode->m_nVertexFormat & VERTEX_FORMAT_COLOR)
    {
        nShader = PIXEL_SHADER_GLAZE_COLOR_DECAL;
        D3DRender::EnablePixelShaders(nShader, true, pMaterial->m_pTexture0, NULL, pMaterial->m_pBumpMap,
                                      currentscene->m_pNormalizationCubeMap);
    }
    else
    {
        nShader = PIXEL_SHADER_GLAZE_LIGHTMAP_DECAL;
        D3DRender::EnablePixelShaders(nShader, true, pMaterial->m_pTexture0, pPart->m_pTexture1,
                                      pMaterial->m_pBumpMap, currentscene->m_pNormalizationCubeMap);
    }
    D3DRender::SetPixelShaderConstant(0, fConst0, 1);
    D3DRender::SetPixelShaderConstant(1, fConst1, 1);
    D3DRender::SetInverseModelviewMatrix(4);

    RenderBase(pPart);

    D3DRender::ResetTextureStages();
    D3DRender::EnablePixelShaders(nShader, false, NULL, NULL, NULL, NULL);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_BONE_INDEX);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_LIGHT_VECTOR);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_TANGENT_BASIS0);
}

static void ImmNormal3f(float fX, float fY, float fZ)
{
    D3DRender::SetVertexData4f(Aurora::STREAM_NORMAL, fX, fY, fZ, 1.0f);
}

// PC 0x005F6D80
void RenderBumpedDecal(PartTriMesh* pPart)
{
    if (g_LogRenderPaths)
    {
        RenderSystem::Log("  RenderBumpedDecal()\n");
    }
    if (currentscene == NULL || currentscene->m_pLightManager == NULL)
    {
        return;
    }

    if (pPart->m_pAurObject != NULL)
    {
        ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
    }
    CBaseMaterial* pMaterial = pPart->m_pLocalMaterial;
    if (pMaterial == NULL)
    {
        pMaterial = ((MdlNodeTriMesh*)pPart->m_pMdlNode)->m_pNodeMaterial;
    }
    PartSkin* pSkin = pPart->AsPartSkin();
    CAurTexture* pTexture = pMaterial->m_pTexture0;
    CAurTexture* pBumpMap = pMaterial->m_pBumpMap;
    Gob* pGob = (Gob*)pPart->m_pAurObject;
    CAurTexture* pRimLightMap = currentscene->m_pRimLightMap;

    Vector vRimLight;
    if (pGob != NULL && enablerimlighting != 0)
    {
        vRimLight = pGob->m_vRimLightPosition;
        Vector vCameraSpace = -CurrentCamera->m_qOrientation * (vRimLight - CurrentCamera->m_vPosition);
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_POSITION, vCameraSpace.m_fX, vCameraSpace.m_fY, vCameraSpace.m_fZ, 1.0f);
    }

    float afConstant[4];
    if (pSkin == NULL || RenderSystem::r_settings.m_bSoftwareSkinning)
    {
        D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_BUMPED_DECAL]->Enable();
        currentscene->m_pLightManager->SetupVertexProgramLightShaderConstants(3, false, true);
        D3DRender::SetVertexShaderConstant(14, pMaterial->m_fBumpCoordMultiplier, 1.0f, 1.0f, pMaterial->m_fFalloff);
        D3DRender::SetVertexShaderConstant(16, 0.0f, 2.0f, 3.0f, 1.0f);
        D3DRender::SetVertexShaderConstant(17, 0.5f, 0.5f, 0.5f, 0.5f);
        currentscene->m_nShadowGobCount = 1;
    }
    else
    {
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_BUMPED_DECAL]->Enable();
        currentscene->m_pLightManager->SetupVertexProgramLightShaderConstants(3, false, true);
        D3DRender::SetVertexShaderConstant(14, pMaterial->m_fBumpCoordMultiplier, 1.0f, 1.0f, pMaterial->m_fFalloff);
        D3DRender::SetVertexShaderConstant(17, 0.5f, 0.5f, 0.5f, 0.5f);
        currentscene->m_nShadowGobCount = 2;
    }
    currentscene->m_nShadowCount = 19;
    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPED_DECAL_ONLY, true, pTexture, pBumpMap, NULL, pRimLightMap);

    D3DXMATRIX* pMatrix = D3DRender::GetCurrentMatrix();
    Vector vPosition(pMatrix->_41, pMatrix->_42, pMatrix->_43);
    Vector vAmbient;
    Vector avDiffuse[3];
    vAmbient = currentscene->m_pLightManager->GetAmbientLightAtPosition(vPosition, 3);
    vAmbient += currentscene->m_vAmbient;
    vAmbient = cmul(vAmbient, pMaterial->m_vAmbient);
    vAmbient += pPart->m_vSelfIllumColor;
    currentscene->m_pLightManager->GetDiffuseLightColors(3, avDiffuse);
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    if (pPart->m_pAurObject == NULL)
    {
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_COLOR, 0.0f, 0.0f, 0.0f, 0.0f);
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_POSITION, 0.0f, 0.0f, 0.0f, 0.0f);
    }

    RenderBase(pPart);

    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPED_DECAL_ONLY, false, NULL, NULL, NULL, NULL);
    if (pPart->m_pAurObject != NULL && enablerimlighting != 0)
    {
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_POSITION, vRimLight.m_fX, vRimLight.m_fY, vRimLight.m_fZ, 1.0f);
    }
    D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
}
// PC 0x005F7330
void RenderBumpedIrradiance(PartTriMesh* pPart)
{
    if (g_LogRenderPaths)
    {
        RenderSystem::Log("  RenderBumpedIrradiance()\n");
    }
    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        float fObjectAlpha = ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
        fAlpha *= fObjectAlpha;
    }
    if (fAlpha < g_fTransparentLastMax)
    {
        RenderBumpedDecal(pPart);
        return;
    }
    if (currentscene == NULL || currentscene->m_pLightManager == NULL)
    {
        return;
    }

    CBaseMaterial* pMaterial = pPart->m_pLocalMaterial;
    if (pMaterial == NULL)
    {
        pMaterial = ((MdlNodeTriMesh*)pPart->m_pMdlNode)->m_pNodeMaterial;
    }
    PartSkin* pSkin = pPart->AsPartSkin();
    CAurTexture* pTexture = pMaterial->m_pTexture0;
    CAurTexture* pBumpMap = pMaterial->m_pBumpMap;
    CAurTexture* pEnvMap = pMaterial->m_pEnvMap;
    CAurTexture* pRimLightMap = currentscene->m_pRimLightMap;
    Gob* pGob = (Gob*)pPart->m_pAurObject;

    Vector vRimLight;
    Vector vRimLightColor;
    if (pGob != NULL && enablerimlighting != 0)
    {
        vRimLight = pGob->m_vRimLightPosition;
        Vector vCameraSpace;
        vCameraSpace = -CurrentCamera->m_qOrientation * (vRimLight - CurrentCamera->m_vPosition);
        vRimLightColor = ((Gob*)pPart->m_pAurObject)->m_vRimLightColor;
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_POSITION, vCameraSpace.m_fX, vCameraSpace.m_fY, vCameraSpace.m_fZ, 1.0f);
    }

    if (pSkin == NULL || RenderSystem::r_settings.m_bSoftwareSkinning)
    {
        D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_BUMPED_IRRADIANCE]->Enable();
        D3DRender::SetVertexShaderConstant(14, pMaterial->m_fBumpCoordMultiplier, 1.0f, 1.0f, pMaterial->m_fFalloff);
        D3DRender::SetVertexShaderConstant(16, 0.0f, 2.0f, 3.0f, 1.0f);
        D3DRender::SetVertexShaderConstant(17, 0.5f, 0.5f, 0.5f, 0.5f);
        currentscene->m_nShadowGobCount = 1;
    }
    else
    {
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_BUMPED_IRRADIANCE]->Enable();
        D3DRender::SetVertexShaderConstant(14, pMaterial->m_fBumpCoordMultiplier, 1.0f, 1.0f, pMaterial->m_fFalloff);
        D3DRender::SetVertexShaderConstant(17, 0.5f, 0.5f, 0.5f, 0.5f);
        currentscene->m_nShadowGobCount = 2;
    }
    currentscene->m_nShadowCount = 19;

    float afEnvironment[4] = { 0.0f, 0.0f, 1.0f, pMaterial->m_fCubeMultiplier };
    D3DRender::SetBlendFunc(Aurora::BLEND_ONE, Aurora::BLEND_ZERO);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPED_IRRADIANCE, true, pBumpMap, NULL, NULL, pEnvMap);
    D3DRender::SetPixelShaderConstant(0, afEnvironment, 1);
    if (pPart->m_pAurObject == NULL)
    {
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_COLOR, 0.0f, 0.0f, 0.0f, 0.0f);
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_POSITION, 0.0f, 0.0f, 0.0f, 0.0f);
    }

    RenderBase(pPart);

    if (pSkin == NULL || RenderSystem::r_settings.m_bSoftwareSkinning)
    {
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_BUMPED_DECAL]->Enable();
        currentscene->m_pLightManager->SetupVertexProgramLightShaderConstants(3, false, true);
    }
    else
    {
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_BUMPED_DECAL]->Enable();
        currentscene->m_pLightManager->SetupVertexProgramLightShaderConstants(3, false, true);
    }
    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPED_DECAL, true, pTexture, pBumpMap, NULL, pRimLightMap);

    D3DXMATRIX* pMatrix = D3DRender::GetCurrentMatrix();
    Vector vPosition(pMatrix->_41, pMatrix->_42, pMatrix->_43);
    Vector vAmbient;
    Vector avDiffuse[3];
    vAmbient = currentscene->m_pLightManager->GetAmbientLightAtPosition(vPosition, 3);
    vAmbient += currentscene->m_vAmbient;
    vAmbient = cmul(vAmbient, pMaterial->m_vAmbient);
    vAmbient += pPart->m_vSelfIllumColor;
    currentscene->m_pLightManager->GetDiffuseLightColors(3, avDiffuse);
    D3DRender::SetPixelShaderConstant(0, Homogenize(avDiffuse[0], 1.0f), 1);
    D3DRender::SetPixelShaderConstant(1, Homogenize(avDiffuse[1], 1.0f), 1);
    D3DRender::SetPixelShaderConstant(2, Homogenize(avDiffuse[2], 1.0f), 1);
    D3DRender::SetPixelShaderConstant(3, Homogenize(vAmbient, 1.0f), 1);
    D3DRender::SetPixelShaderConstant(4, Homogenize(vRimLightColor, 1.0f), 1);

    D3DRender::SetBlendFunc(Aurora::BLEND_ONE, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    D3DRender::Disable(Aurora::ENABLE_ALPHA_TEST);
    D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_DEPTHBIAS, nDepthBias);
    D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, nScaledDepthBias);

    RenderBase(pPart);

    D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_DEPTHBIAS, 0);
    D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, 0);
    D3DRender::Enable(Aurora::ENABLE_ALPHA_TEST);
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_BUMPED_DECAL, false, NULL, NULL, NULL, NULL);
    if (pPart->m_pAurObject != NULL && enablerimlighting != 0)
    {
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_POSITION, vRimLight.m_fX, vRimLight.m_fY, vRimLight.m_fZ, 1.0f);
    }
    D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
}
// PC 0x005F7B40
void RenderFlatRimLight(PartTriMesh* pPart)
{
    if (g_LogRenderPaths)
    {
        RenderSystem::Log("  RenderFlatRimLight()\n");
    }
    PartSkin* pSkin = pPart->AsPartSkin();
    CBaseMaterial* pMaterial;
    if (pPart->m_pLocalMaterial != NULL)
    {
        pMaterial = pPart->m_pLocalMaterial;
    }
    else
    {
        pMaterial = ((MdlNodeTriMesh*)pPart->m_pMdlNode)->m_pNodeMaterial;
    }
    float afConstant[4];
    if (pSkin == NULL || RenderSystem::r_settings.m_bSoftwareSkinning)
    {
        D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
        D3DRender::SetVertexShaderConstant(17, currentscene->m_fFogNear, currentscene->m_fFogFar, currentscene->m_bFog ? 1.0f : 0.0f, 0.5f);
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FLAT_RIM_LIGHT]->Enable();
        D3DRender::SetVertexShaderConstant(16, 0.0f, 2.0f, 3.0f, 1.0f);
        currentscene->m_nShadowGobCount = 1;
    }
    else
    {
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_FLAT_RIM_LIGHT]->Enable();
        D3DRender::SetVertexShaderConstant(17, 0.0f, 0.0f, 0.0f, 1.0f);
        currentscene->m_nShadowGobCount = 2;
    }
    currentscene->m_nShadowCount = 17;

    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        fAlpha *= ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
    }
    float afConstants[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    afConstants[0] = (pMaterial->m_vDecalMultiplier.m_fX - 0.5f) * 2.0f;
    afConstants[1] = (pMaterial->m_vDecalMultiplier.m_fY - 0.5f) * 2.0f;
    afConstants[2] = (pMaterial->m_vDecalMultiplier.m_fZ - 0.5f) * 2.0f;
    afConstants[3] = (float)pMaterial->m_nOpacity1;
    afConstants[7] = fAlpha;
    if (pPart->m_pAurObject == NULL)
    {
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_COLOR, 0.0f, 0.0f, 0.0f, 0.0f);
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_POSITION, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    D3DRender::EnablePixelShaders(PIXEL_SHADER_DECAL_RIMLIGHT, true, pMaterial->m_pTexture0, NULL, NULL, currentscene->m_pRimLightMap);
    D3DRender::SetPixelShaderConstant(0, afConstants, 2);

    RenderBase(pPart);

    D3DRender::EnablePixelShaders(PIXEL_SHADER_DECAL_RIMLIGHT, false, NULL, NULL, NULL, NULL);
    D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
}
// PC 0x005F7E90
void RenderFlatRimLightTintMask(PartTriMesh* pPart)
{
    if (g_LogRenderPaths)
    {
        RenderSystem::Log("  RenderFlatRimLightTintMask()\n");
    }
    PartSkin* pSkin = pPart->AsPartSkin();
    CBaseMaterial* pMaterial;
    if (pPart->m_pLocalMaterial != NULL)
    {
        pMaterial = pPart->m_pLocalMaterial;
    }
    else
    {
        pMaterial = ((MdlNodeTriMesh*)pPart->m_pMdlNode)->m_pNodeMaterial;
    }

    float afConstant[4];
    if (pSkin == NULL || RenderSystem::r_settings.m_bSoftwareSkinning)
    {
        D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
        D3DRender::SetVertexShaderConstant(17, currentscene->m_fFogNear, currentscene->m_fFogFar, currentscene->m_bFog ? 1.0f : 0.0f, 0.5f);
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FLAT_RIM_LIGHT]->Enable();
        D3DRender::SetVertexShaderConstant(16, 0.0f, 2.0f, 3.0f, 1.0f);
        currentscene->m_nShadowGobCount = 1;
    }
    else
    {
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_FLAT_RIM_LIGHT]->Enable();
        D3DRender::SetVertexShaderConstant(17, 0.0f, 0.0f, 0.0f, 1.0f);
        currentscene->m_nShadowGobCount = 2;
    }
    currentscene->m_nShadowCount = 18;

    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        fAlpha *= ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
    }
    float afConstants[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f, 0.5f };
    afConstants[0] = pMaterial->m_vDecalMultiplier.m_fX;
    afConstants[1] = pMaterial->m_vDecalMultiplier.m_fY;
    afConstants[2] = pMaterial->m_vDecalMultiplier.m_fZ;
    afConstants[3] = fAlpha;
    if (pPart->m_pAurObject == NULL)
    {
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_COLOR, 0.0f, 0.0f, 0.0f, 0.0f);
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_POSITION, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    bCareAboutLum = false;
    D3DRender::EnablePixelShaders(PIXEL_SHADER_DECAL_RIMLIGHT_TINT_MASK, true, pMaterial->m_pTexture0, NULL, NULL, currentscene->m_pRimLightMap);
    D3DRender::SetPixelShaderConstant(0, afConstants, 2);

    RenderBase(pPart);

    D3DRender::EnablePixelShaders(PIXEL_SHADER_DECAL_RIMLIGHT_TINT_MASK, false, NULL, NULL, NULL, NULL);
    D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
    bCareAboutLum = true;
}
// PC 0x005F81E0
void RenderIrradianceSphereMapped(PartTriMesh* pPart, bool bLightMapped)
{
    static float fConst0[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    static float fConst1[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

    bool bNoRimLight = false;
    PartSkin* pSkin = pPart->AsPartSkin();
    CBaseMaterial* pMaterial = pPart->m_pLocalMaterial;
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)pPart->m_pMdlNode;
    if (pMaterial == NULL)
    {
        pMaterial = pNode->m_pNodeMaterial;
    }

    float afConstant[4];
    if (pSkin == NULL || RenderSystem::r_settings.m_bSoftwareSkinning)
    {
        D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
        VertexProgram* pProgram;
        if (pNode->m_pVertexData->m_anPoolIndex[2] == -1)
        {
            pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_IRRADIANCE_NO_TEXCOORD];
        }
        else
        {
            pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_IRRADIANCE];
            if (pNode->m_nVertexFormat & VERTEX_FORMAT_TANGENT_BASIS)
            {
                pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_IRRADIANCE_TANGENT];
            }
        }
        pProgram->Enable();
        D3DRender::SetVertexShaderConstant(16, 0.0f, 2.0f, 3.0f, 1.0f);
        D3DRender::SetVertexShaderConstant(17, 0.0f, 0.0f, 0.0f, 0.5f);
        currentscene->m_nShadowGobCount = 1;
    }
    else
    {
        VertexProgram* pProgram;
        if ((pNode->m_nVertexFormat & VERTEX_FORMAT_TANGENT_BASIS) == 0)
        {
            pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_IRRADIANCE];
        }
        else
        {
            if (stricmp(pMaterial->m_pTexture0->GetName(), "N_Hui01") == 0)
            {
                bNoRimLight = true;
            }
            pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_IRRADIANCE_TANGENT];
        }
        pProgram->Enable();
        currentscene->m_nShadowGobCount = 2;
    }
    currentscene->m_nShadowCount = 10;

    if (AurTextureEnvMapDisabled())
    {
        Aurora::AuroraTextureFormats nFormat = pMaterial->m_pTexture0->GetCompressionFormat();
        if (nFormat != Aurora::TEXTURE_FORMAT_DXT1 && nFormat != Aurora::TEXTURE_FORMAT_DXT5)
        {
            RenderBase(pPart);
            return;
        }
    }

    bCareAboutLum = false;
    if ((pNode->m_nVertexFormat & VERTEX_FORMAT_TANGENT_BASIS) == 0)
    {
        D3DRender::EnablePixelShaders(PIXEL_SHADER_IRRADIANCE_SPHEREMAP, true, pMaterial->m_pTexture0, pMaterial->m_pEnvMap, pMaterial->m_pTexture2,
                                      currentscene->m_pRimLightMap);
    }
    else
    {
        D3DRender::EnablePixelShaders(PIXEL_SHADER_IRRADIANCE_VERTEX_ALPHA, true, pMaterial->m_pTexture0, pMaterial->m_pEnvMap, pMaterial->m_pTexture2,
                                      currentscene->m_pRimLightMap);
    }

    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        fAlpha *= ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
    }
    fConst0[3] = fAlpha;
    fConst1[0] = (pMaterial->m_vDecalMultiplier.m_fX - 0.5f) * 2.0f;
    fConst1[1] = (pMaterial->m_vDecalMultiplier.m_fY - 0.5f) * 2.0f;
    fConst1[2] = (pMaterial->m_vDecalMultiplier.m_fZ - 0.5f) * 2.0f;
    fConst1[3] = pMaterial->m_fCubeMultiplier;
    if (pPart->m_pAurObject == NULL || bNoRimLight)
    {
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_COLOR, 0.0f, 0.0f, 0.0f, 0.0f);
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_POSITION, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    D3DRender::SetPixelShaderConstant(0, fConst0, 1);
    D3DRender::SetPixelShaderConstant(1, fConst1, 1);
    DoEnvMapTransform(pMaterial->m_pEnvMap, 1);

    RenderBase(pPart);

    D3DRender::EnablePixelShaders(PIXEL_SHADER_IRRADIANCE_SPHEREMAP, false, NULL, NULL, NULL, NULL);
    UndoEnvMapTransform(pMaterial->m_pEnvMap, 1);
    D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
    bCareAboutLum = true;
}
// PC 0x005F85D0
void RenderIrradianceSphereMappedLight(PartTriMesh* pPart, bool bLightMapped)
{
    static float fConst[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    static float fConst1[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

    CBaseMaterial* pMaterial = pPart->m_pLocalMaterial;
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)pPart->m_pMdlNode;
    if (pMaterial == NULL)
    {
        pMaterial = pNode->m_pNodeMaterial;
    }

    float afConstant[4];
    if (pPart->AsPartSkin() == NULL || RenderSystem::r_settings.m_bSoftwareSkinning)
    {
        D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
        VertexProgram* pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_IRRADIANCE_LIGHT];
        if (pNode->m_nVertexFormat & VERTEX_FORMAT_COLOR)
        {
            pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_IRRADIANCE_LIGHT_COLOR];
        }
        pProgram->Enable();
        D3DRender::SetVertexShaderConstant(16, 0.0f, 2.0f, 3.0f, 1.0f);
        D3DRender::SetVertexShaderConstant(17, 0.0f, 0.0f, 0.0f, 0.5f);
        currentscene->m_nShadowGobCount = 1;
    }
    else
    {
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_IRRADIANCE_LIGHT]->Enable();
        currentscene->m_nShadowGobCount = 2;
    }
    D3DRender::SetVertexShaderConstant(14, 0.0f, 2.0f, pPart->m_fTextureWCoord, 1.0f);
    currentscene->m_nShadowCount = 11;

    if (AurTextureEnvMapDisabled())
    {
        Aurora::AuroraTextureFormats nFormat = pMaterial->m_pTexture0->GetCompressionFormat();
        if (nFormat != Aurora::TEXTURE_FORMAT_DXT1 && nFormat != Aurora::TEXTURE_FORMAT_DXT5)
        {
            RenderBase(pPart);
            return;
        }
    }

    bCareAboutLum = false;
    int nShader;
    if (pNode->m_nVertexFormat & VERTEX_FORMAT_COLOR)
    {
        nShader = PIXEL_SHADER_IRRADIANCE_SPHEREMAP_COLOR;
        D3DRender::EnablePixelShaders(nShader, true, pMaterial->m_pTexture0, NULL, pMaterial->m_pTexture2,
                                      pMaterial->m_pEnvMap);
    }
    else
    {
        D3DRender::SetActiveTexture(1);
        D3DRender::EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
        D3DRender::SetActiveTexture(0);
        nShader = PIXEL_SHADER_IRRADIANCE_SPHEREMAP_LIGHT;
        D3DRender::EnablePixelShaders(nShader, true, pMaterial->m_pTexture0, pPart->m_pTexture1,
                                      pMaterial->m_pTexture2, pMaterial->m_pEnvMap);
    }

    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        fAlpha *= ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
    }
    fConst[3] = fAlpha;
    fConst1[0] = (pMaterial->m_vDecalMultiplier.m_fX - 0.5f) * 2.0f;
    fConst1[1] = (pMaterial->m_vDecalMultiplier.m_fY - 0.5f) * 2.0f;
    fConst1[2] = (pMaterial->m_vDecalMultiplier.m_fZ - 0.5f) * 2.0f;
    fConst1[3] = pMaterial->m_fCubeMultiplier;
    D3DRender::SetPixelShaderConstant(0, fConst, 1);
    D3DRender::SetPixelShaderConstant(1, fConst1, 1);
    DoEnvMapTransform(pMaterial->m_pEnvMap, 3);

    RenderBase(pPart);

    D3DRender::EnablePixelShaders(nShader, false, NULL, NULL, NULL, NULL);
    UndoEnvMapTransform(pMaterial->m_pEnvMap, 3);
    if ((pNode->m_nVertexFormat & VERTEX_FORMAT_COLOR) == 0)
    {
        D3DRender::SetActiveTexture(1);
        D3DRender::DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
        D3DRender::SetActiveTexture(0);
    }
    D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
    bCareAboutLum = true;
}
// PC 0x005F8960
void RenderEnvironmentMapped(PartTriMesh* pPart, bool bFog)
{
    if (g_LogRenderPaths)
    {
        RenderSystem::Log("  RenderEnvironmentMapped()\n");
    }
    if (enablerenderenv == 0 || enablerender == 0)
    {
        return;
    }
    currentscene->m_nShadowCount = 0;
    currentscene->m_nShadowGobCount = 0;
    Gob* pGob = (Gob*)pPart->m_pAurObject;
    CBaseMaterial* pMaterial;
    if (pPart->m_pLocalMaterial != NULL)
    {
        pMaterial = pPart->m_pLocalMaterial;
    }
    else
    {
        pMaterial = ((MdlNodeTriMesh*)pPart->m_pMdlNode)->m_pNodeMaterial;
    }

    if (enableenvmap == 0 || AurTextureEnvMapDisabled())
    {
        Aurora::AuroraTextureFormats nFormat = pMaterial->m_pTexture0->GetCompressionFormat();
        if (nFormat != Aurora::TEXTURE_FORMAT_DXT1 && nFormat != Aurora::TEXTURE_FORMAT_DXT5)
        {
            RenderBase(pPart);
            return;
        }
    }

    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        fAlpha *= ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
    }
    if (pPart->m_pAurObject == NULL)
    {
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_COLOR, 0.0f, 0.0f, 0.0f, 0.0f);
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_POSITION, 0.0f, 0.0f, 0.0f, 0.0f);
    }

    CAurTexture* pEnvMap = 0;
    if (pGob != NULL)
    {
        pEnvMap = pGob->m_pEnvironmentMap;
    }
    if (pEnvMap == NULL)
    {
        pEnvMap = pMaterial->m_pEnvMap;
    }

    if (AurOnePassEnvMapAvailable())
    {
        D3DRender::Disable(Aurora::ENABLE_ALPHA_TEST);
        int nShader;
        if (bFog)
        {
            nShader = PIXEL_SHADER_ENV_FOG;
            D3DRender::EnablePixelShaders(nShader, true, pMaterial->m_pTexture0, pEnvMap, NULL, NULL);
        }
        else
        {
            nShader = PIXEL_SHADER_ENV;
            D3DRender::EnablePixelShaders(nShader, true, pMaterial->m_pTexture0, pEnvMap, NULL, NULL);
        }
        DoEnvMapTransform(pEnvMap, 1);
        Vector vColor(1.0f, 1.0f, 1.0f);
        D3DRender::SetPixelShaderAmbientColor(vColor, fAlpha);
        RenderBase(pPart);
        D3DRender::EnablePixelShaders(nShader, false, NULL, NULL, NULL, NULL);
        UndoEnvMapTransform(pEnvMap, 1);
        D3DRender::SetActiveTexture(1);
        if (AurCubeMapAvailable())
        {
            D3DRender::Disable(Aurora::ENABLE_TEXTURE_CUBE_MAP);
        }
        D3DRender::SetActiveTexture(0);
        D3DRender::Enable(Aurora::ENABLE_ALPHA_TEST);
        return;
    }

    D3DRender::Disable(Aurora::ENABLE_ALPHA_TEST);
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    DoEnvMapTransform(pEnvMap, 0);
    pEnvMap->Bind();
    if (pEnvMap->IsCubeMap())
    {
        D3DRender::SetTextureCoordGenerationState(Aurora::TEXCOORD_MAPPING_REFLECTION);
        D3DRender::Enable(Aurora::ENABLE_TEXTURE_GEN_S);
        D3DRender::Enable(Aurora::ENABLE_TEXTURE_GEN_T);
        D3DRender::Enable(Aurora::ENABLE_TEXTURE_GEN_R);
    }
    else
    {
        D3DRender::SetTextureCoordGenerationState(Aurora::TEXCOORD_MAPPING_SPHERE);
        D3DRender::Enable(Aurora::ENABLE_TEXTURE_GEN_S);
        D3DRender::Enable(Aurora::ENABLE_TEXTURE_GEN_T);
    }
    RenderBase(pPart);
    UndoEnvMapTransform(pEnvMap, 0);
    D3DRender::Disable(Aurora::ENABLE_TEXTURE_GEN_S);
    D3DRender::Disable(Aurora::ENABLE_TEXTURE_GEN_T);
    D3DRender::Disable(Aurora::ENABLE_TEXTURE_GEN_R);
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    pMaterial->BindTexture0();
    RenderBase(pPart);
    if (AurCubeMapAvailable())
    {
        D3DRender::BindTexture(Aurora::ENABLE_TEXTURE_CUBE_MAP, 0);
    }
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    D3DRender::Enable(Aurora::ENABLE_ALPHA_TEST);
    D3DRender::SetActiveTexture(1);
    D3DRender::Disable(Aurora::ENABLE_TEXTURE_GEN_S);
    D3DRender::Disable(Aurora::ENABLE_TEXTURE_GEN_T);
    D3DRender::Disable(Aurora::ENABLE_TEXTURE_GEN_R);
    if (AurCubeMapAvailable())
    {
        D3DRender::Disable(Aurora::ENABLE_TEXTURE_CUBE_MAP);
    }
    D3DRender::SetActiveTexture(0);
}

// PC 0x005F8F60
void RenderFlatNonTextured(PartTriMesh* pPart)
{
    if (g_LogRenderPaths)
    {
        RenderSystem::Log("  RenderFlatNonTextured()\n");
    }
    if (enablerender == 0)
    {
        return;
    }
    currentscene->m_nShadowCount = 0;
    currentscene->m_nShadowGobCount = 0;
    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        fAlpha *= ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
    }
    if (pPart->AsPartSkin() == NULL || RenderSystem::r_settings.m_bSoftwareSkinning)
    {
        VertexProgram* pProgram =
            D3DRender::cm_VertexProgramManager.GetFixedFunctionShader((MdlNodeTriMesh*)pPart->m_pMdlNode);
        if (pProgram == NULL)
        {
            return;
        }
        D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
        pProgram->Enable();
        D3DRender::cm_VertexProgramManager.SetFFDiffuseColor(1.0f, 1.0f, 1.0f, fAlpha);
    }
    else
    {
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_FLAT_NON_TEXTURED]->Enable();
        D3DRender::SetVertexShaderConstant(17, 0.0f, 0.0f, 0.0f, fAlpha);
    }
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
    D3DRender::Disable(Aurora::ENABLE_TEXTURE_2D);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_NONE, true, NULL, NULL, NULL, NULL);
    RenderBase(pPart);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_NONE, false, NULL, NULL, NULL, NULL);
    D3DRender::Enable(Aurora::ENABLE_TEXTURE_2D);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
    D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
}
// PC 0x005F91B0
void RenderOverlayLightMapped(PartTriMesh* pPart)
{
    if (enablerender == 0)
    {
        return;
    }
    if (currentscene == NULL)
    {
        RenderBase(pPart);
        return;
    }
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)pPart->m_pMdlNode;
    D3DRender::SetMipMapLODBias(3, currentscene->m_fMipMapLODBias);
    CBaseMaterial* pMaterial = pPart->m_pLocalMaterial;
    if (pMaterial == NULL)
    {
        pMaterial = pNode->m_pNodeMaterial;
    }
    float fWidth = (float)pMaterial->m_pTexture0->GetWidth();
    float fHeight = (float)pMaterial->m_pTexture0->GetHeight();
    float fOverlayWidth = (float)pMaterial->m_pTexture3->GetWidth();
    float fOverlayHeight = (float)pMaterial->m_pTexture3->GetHeight();

    D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
    if ((pNode->m_nVertexFormat & VERTEX_FORMAT_COLOR) == 0)
    {
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_OVERLAY_LIGHTMAPPED]->Enable();
        D3DRender::SetActiveTexture(1);
        D3DRender::EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
    }
    else
    {
        VertexProgram* pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_OVERLAY_COLOR];
        if (pNode->m_nVertexFormat & VERTEX_FORMAT_TEXCOORD2)
        {
            pProgram = D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_OVERLAY_COLOR_TEXCOORD2];
        }
        pProgram->Enable();
    }

    float afConstant[4];
    D3DRender::SetVertexShaderConstant(14, 0.0f, 0.0f, pPart->m_fTextureWCoord, 0.0f);
    D3DRender::SetVertexShaderConstant(16, pMaterial->m_fTerrainCoordMultiplier / fOverlayWidth * fWidth, pMaterial->m_fTerrainCoordMultiplier / fOverlayHeight * fHeight, 0.0f, 0.0f);
    D3DRender::SetVertexShaderConstant(15, 1.0f, 1.0f, 1.0f, 0.0f);
    currentscene->m_nShadowCount = 9;
    currentscene->m_nShadowGobCount = 1;
    D3DRender::SetActiveTexture(2);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);

    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        fAlpha *= ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
    }
    float afConstants[12] = { 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    bCareAboutLum = false;
    afConstants[2] = (float)pMaterial->m_nOpacity1;
    afConstants[3] = (float)pMaterial->m_nOpacity2;
    afConstants[4] = (pMaterial->m_vDecalMultiplier.m_fX - 0.5f) * 2.0f;
    afConstants[5] = (pMaterial->m_vDecalMultiplier.m_fY - 0.5f) * 2.0f;
    afConstants[6] = (pMaterial->m_vDecalMultiplier.m_fZ - 0.5f) * 2.0f;
    afConstants[10] = 1.0f - afConstants[2];
    afConstants[11] = 1.0f - afConstants[3];
    afConstants[7] = fAlpha;

    int nShader;
    if (pNode->m_nVertexFormat & VERTEX_FORMAT_COLOR)
    {
        nShader = PIXEL_SHADER_OVERLAY_COLOR;
        D3DRender::EnablePixelShaders(nShader, true, pMaterial->m_pTexture0, NULL, pMaterial->m_pTexture2,
                                      pMaterial->m_pTexture3);
        if (g_LogRenderPaths)
        {
            D3DRender::SaveTextureToFile(pMaterial->m_pTexture0);
            D3DRender::SaveTextureToFile(pMaterial->m_pTexture2);
            D3DRender::SaveTextureToFile(pMaterial->m_pTexture3);
        }
    }
    else
    {
        nShader = PIXEL_SHADER_OVERLAY_LM;
        D3DRender::EnablePixelShaders(nShader, true, pMaterial->m_pTexture0, pPart->m_pTexture1,
                                      pMaterial->m_pTexture2, pMaterial->m_pTexture3);
        if (g_LogRenderPaths)
        {
            D3DRender::SaveTextureToFile(pMaterial->m_pTexture0);
            D3DRender::SaveTextureToFile(pPart->m_pTexture1);
            D3DRender::SaveTextureToFile(pMaterial->m_pTexture2);
            D3DRender::SaveTextureToFile(pMaterial->m_pTexture3);
        }
    }
    D3DRender::SetPixelShaderConstant(0, afConstants, 3);

    RenderBase(pPart);

    D3DRender::EnablePixelShaders(nShader, false, NULL, NULL, NULL, NULL);
    D3DRender::SetActiveTexture(2);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
    D3DRender::SetActiveTexture(1);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
    D3DRender::SetActiveTexture(0);
    D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
    D3DRender::SetMipMapLODBias(3, 0.0f);
    bCareAboutLum = true;
}
// PC 0x005F95F0
void RenderFlatDecal(PartTriMesh* pPart)
{
    if (enablerender == 0)
    {
        return;
    }
    if (currentscene == NULL)
    {
        RenderBase(pPart);
        return;
    }
    CBaseMaterial* pMaterial = pPart->m_pLocalMaterial ? pPart->m_pLocalMaterial : ((MdlNodeTriMesh*)pPart->m_pMdlNode)->m_pNodeMaterial;
    float fAlpha = pPart->m_fAlpha;
    if (pPart->m_pAurObject != NULL)
    {
        fAlpha *= ((Gob*)pPart->m_pAurObject)->GetTotalAlpha();
    }
    if (pPart->AsPartSkin() == NULL || RenderSystem::r_settings.m_bSoftwareSkinning)
    {
        D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FLAT_DECAL]->Enable();
        currentscene->m_nShadowGobCount = 1;
    }
    else
    {
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_FLAT_DECAL]->Enable();
        D3DRender::SetVertexShaderConstant(17, 0.0f, 0.0f, 0.0f, fAlpha);
        currentscene->m_nShadowGobCount = 2;
    }
    float afConstant[4];
    D3DRender::SetVertexShaderConstant(16, 0.0f, 2.0f, 3.0f, 1.0f);
    D3DRender::SetVertexShaderConstant(14, pPart->m_fTextureWCoord, 0.0f, 0.0f, 0.0f);
    currentscene->m_nShadowCount = 1;
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_NORMAL);

    float afConstants[8];
    afConstants[0] = pMaterial->m_vDecalMultiplier.m_fX;
    afConstants[1] = pMaterial->m_vDecalMultiplier.m_fY;
    afConstants[2] = pMaterial->m_vDecalMultiplier.m_fZ;
    afConstants[3] = (float)pMaterial->m_nOpacity1;
    afConstants[4] = afConstants[5] = afConstants[6] = 0.0f;
    afConstants[7] = fAlpha;
    D3DRender::Disable(Aurora::ENABLE_LIGHTING);
    bCareAboutLum = false;
    D3DRender::EnablePixelShaders(PIXEL_SHADER_TINTED_DECAL, true, pMaterial->m_pTexture0, NULL, NULL, NULL);
    D3DRender::SetPixelShaderConstant(0, afConstants, 2);
    bCareAboutLum = true;

    RenderBase(pPart);

    D3DRender::Enable(Aurora::ENABLE_LIGHTING);
    D3DRender::ResetTextureStages();
    D3DRender::EnablePixelShaders(PIXEL_SHADER_TINTED_DECAL, false, NULL, NULL, NULL, NULL);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_NORMAL);
    D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
}
// PC 0x005F98F0
void PartTriMesh::DrawNormals()
{
    MdlNodeTriMesh* pNode = m_pMdlNode->AsMdlNodeTriMesh();
    unsigned long nPool;
    int nSize = 32 * pNode->m_nVertexCount;
    nPool = D3DRender::RequestPool(Aurora::POOL_VERTEX, nSize, AurDirectX::RequestPoolManager::POOL_DYNAMIC | AurDirectX::RequestPoolManager::POOL_COLOR, POOL_FORMAT_VC, &nPool);
    RenderVertexVC* pVertices = (RenderVertexVC*)D3DRender::LockPool(nPool, 0, 0, D3DLOCK_DISCARD);
    Model* pModel = m_pMdlNode->m_pModel->AsModel();
    unsigned char* pData = (unsigned char*)D3DRender::LockPool(pModel->GetVertexPool(), 0, 0, D3DLOCK_READONLY);
    for (int nVertex = 0; nVertex < pNode->m_nVertexCount; nVertex++)
    {
        Vector vPosition =
            *(Vector*)(pData + pNode->m_nPositionOffset + nVertex * pNode->m_nVertexStride + pNode->m_nVertexOffset);
        Vector vNormal =
            *(Vector*)(pData + pNode->m_nNormalOffset + nVertex * pNode->m_nVertexStride + pNode->m_nVertexOffset);
        Vector vEnd(vNormal.m_fX + vPosition.m_fX, vPosition.m_fY + vNormal.m_fY, vPosition.m_fZ + vNormal.m_fZ);
        RenderVertexVC* pLine = &pVertices[nVertex * 2];
        pLine[0].color = 0xFFFF0000;
        pLine[1].color = 0xFFFFFFFF;
        *(Vector*)pLine[0].position = vPosition;
        *(Vector*)pLine[1].position = vEnd;
    }
    unsigned long nVertexPool = m_pMdlNode->m_pModel->AsModel()->m_nVertexPool;
    D3DRender::UnlockPool(nVertexPool);
    D3DRender::UnlockPool(nPool);
    D3DRender::RenderObjectsVC(Aurora::PRIMITIVE_LINES, nPool, 2 * pNode->m_nVertexCount);
    D3DRender::DeletePool(nPool);
}

char* renderdanglybones(char* sArguments)
{
    int nRender;

    if (sscanf(sArguments, "%d", &nRender) == 1)
    {
        if (nRender)
        {
            nRender = 1;
        }
        g_nRenderDanglyBones = nRender;

        Scene* pScene = currentscene;
        if (pScene == NULL)
        {
            pScene = FindScene("scene");
            if (pScene == NULL)
            {
                pScene = FindScene("mainscene");
            }
        }

        for (int i = 0; i < gobs.m_nCount; i++)
        {
            Gob* pGob = gobs[i];
            if (pGob->m_pRootPart)
            {
                if (TreeHasGeometry(pGob->m_pRootPart))
                {
                    pGob->SetObjectFlags(Gob::GOB_FLAG_TEST_VISIBILITY);
                }
                else
                {
                    pGob->ClearObjectFlags(Gob::GOB_FLAG_TEST_VISIBILITY);
                }
                TreeSetGeometryFlags(pGob->m_pRootPart);
            }
        }
    }
    sprintf(g_sConsoleBuffer, "%d", g_nRenderDanglyBones);
    return g_sConsoleBuffer;
}

// PC 0x005F9A90
void PartDanglyBone::Draw(bool bRenderChildren)
{
    if (g_nRenderDanglyBones != 0)
    {
        MdlNodeDanglyBone* pNode = (MdlNodeDanglyBone*)m_pMdlNode;
        Vector vSphereColor(0.0f, 1.0f, 1.0f);
        Vector vCylinderColor(1.0f, 1.0f, 0.0f);
        Vector vPosition(0.0f, 0.0f, 0.0f);
        Quaternion qOrientation;
        GetWorld(vPosition, qOrientation);
        Vector vEnd = m_vBoneDirection * pNode->m_fLength + vPosition;
        float fRadius = pNode->m_fRadius * 0.5f;
        if (!(fRadius < 0.03f))
        {
            fRadius = 0.03f;
        }
        D3DRender::DrawCylinder(fRadius, vPosition, vEnd, vCylinderColor, Aurora::FILL_SOLID);
        D3DRender::DrawSphere(pNode->m_fRadius, vEnd, vSphereColor, Aurora::FILL_SOLID);
    }
}

// PC 0x005FBBB0
void PartTriMesh::Draw(bool bRenderChildren)
{
    if (m_pAurObject == NULL)
    {
        if (!IsRenderable())
        {
            return;
        }
        D3DRender::PushCurrentMatrix();
        TransformModelviewMatrix();
    }
    MdlNodeTriMesh* pNode = m_pMdlNode->AsMdlNodeTriMesh();
    CBaseMaterial* pMaterial = m_pLocalMaterial ? m_pLocalMaterial : pNode->m_pNodeMaterial;
    pNode->HasTangentBases();
    TransformTextureMatrix();
    if (pMaterial != NULL && pMaterial->m_bDoublesided)
    {
        D3DRender::Disable(Aurora::ENABLE_CULL_FACE);
    }
    if (!bRenderChildren)
    {
        int nRenderPath = RENDER_FLAT;
        if (pMaterial != NULL)
        {
            nRenderPath = pMaterial->m_nRenderPathID;
        }
        if (nRenderPath == g_OmitRenderPath)
        {
            return;
        }
        switch (nRenderPath)
        {
        case RENDER_FRESNEL_LIGHTMAPPED:
        {
            int nRimLighting = enablerimlighting;
            enablerimlighting = 0;
            RenderFresnelLightMapped(this);
            enablerimlighting = nRimLighting;
            break;
        }
        case RENDER_LIGHTMAPPED:
        {
            int nRimLighting = enablerimlighting;
            enablerimlighting = 0;
            RenderLightMapped(this);
            enablerimlighting = nRimLighting;
            break;
        }
        case RENDER_FABRIC:
            RenderFabric(this);
            break;
        case RENDER_FABRIC_LIGHTMAPPED:
        {
            int nRimLighting = enablerimlighting;
            enablerimlighting = 0;
            RenderFabricLightMapped(this);
            enablerimlighting = nRimLighting;
            break;
        }
        case RENDER_ENVIRONMENTMAPPED:
            RenderEnvironmentMapped(this, false);
            break;
        case RENDER_IRRADIANCE_SPHEREMAPPED:
            RenderIrradianceSphereMapped(this, false);
            break;
        case RENDER_IRRADIANCE_SPHEREMAPPED_LIGHT:
        {
            int nRimLighting = enablerimlighting;
            enablerimlighting = 0;
            RenderIrradianceSphereMappedLight(this, false);
            enablerimlighting = nRimLighting;
            break;
        }
        case RENDER_OVERLAY_LIGHTMAPPED:
        {
            int nRimLighting = enablerimlighting;
            enablerimlighting = 0;
            RenderOverlayLightMapped(this);
            enablerimlighting = nRimLighting;
            break;
        }
        case RENDER_GLAZE:
            D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
            D3DRender::Disable(Aurora::ENABLE_ALPHA_TEST);
            RenderGlazeEnv(this, false);
            D3DRender::SetDepthMask(FALSE);
            D3DRender::SetStencilMask(0);
            D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_DEPTHBIAS, nDepthBias);
            D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, nScaledDepthBias);
            RenderGlaze(this, false);
            D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_DEPTHBIAS, 0);
            D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, 0);
            D3DRender::SetDepthMask(TRUE);
            D3DRender::SetStencilMask(STENCIL_WRITE_MASK);
            D3DRender::Enable(Aurora::ENABLE_ALPHA_TEST);
            D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
            break;
        case RENDER_GLAZE_LIGHTMAPPED:
        {
            D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);
            D3DRender::Disable(Aurora::ENABLE_ALPHA_TEST);
            int nRimLighting = enablerimlighting;
            enablerimlighting = 0;
            RenderGlazeLightMappedEnvPass(this, false);
            D3DRender::SetDepthMask(FALSE);
            D3DRender::SetStencilMask(0);
            D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_DEPTHBIAS, nDepthBias);
            D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, nScaledDepthBias);
            RenderGlazeLightMapped(this, false);
            D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_DEPTHBIAS, 0);
            D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, 0);
            D3DRender::SetDepthMask(TRUE);
            D3DRender::SetStencilMask(STENCIL_WRITE_MASK);
            D3DRender::Enable(Aurora::ENABLE_ALPHA_TEST);
            D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
            enablerimlighting = nRimLighting;
            break;
        }
        case RENDER_BUMPED_IRRADIANCE:
            RenderBumpedIrradiance(this);
            break;
        case RENDER_FLAT_RIMLIGHT_TINT_MASK:
            RenderFlatRimLightTintMask(this);
            break;
        case RENDER_FLAT_RIMLIGHT:
            RenderFlatRimLight(this);
            break;
        case RENDER_FLAT:
            if (pMaterial == NULL)
            {
                if (m_pTexture1 == NULL)
                {
                    RenderFlatNonTextured(this);
                }
                else
                {
                    currentscene->m_nShadowCount = 0;
                    currentscene->m_nShadowGobCount = 0;
                }
            }
            else
            {
                RenderFlatDecal(this);
            }
            break;
        }
    }
    if (pMaterial != NULL && pMaterial->m_bDoublesided)
    {
        D3DRender::Enable(Aurora::ENABLE_CULL_FACE);
    }
    RestoreTextureMatrix();
    if (m_pAurObject == NULL)
    {
        D3DRender::PopCurrentMatrix();
    }
}

// PC 0x005F9BC0
void SetBeaming()
{
    D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE);
    D3DRender::SetColorMask(TRUE, TRUE, TRUE, TRUE);
    D3DRender::Disable(Aurora::ENABLE_LIGHTING);
    D3DRender::SetColorv(Homogenize(projectioncolor, projectionalpha));
    Dx9State::SetRenderState(D3DRS_STENCILWRITEMASK, 0);
}
// PC 0x005F9C90
int PartTriMesh::WithinRange(Vector vPosition, float fRange)
{
    return magnitude(m_vPosition - vPosition) < fRange + 2.0f;
}

void Part::Draw(bool bRenderChildren)
{
}

#define AABB_COLOR_NORMAL 0
#define AABB_COLOR_PASSABLE 1
#define AABB_COLOR_NOLENSFLARE 2
#define MIN_WALKMESH_COLORS 64

static bool walkmeshcolorsinitialized = false;
static unsigned long walkmeshcolorpool = 0;
static unsigned long walkmeshinversecolorpool = 0;

// Makes the colors of the face materials for the drawing of a walkmesh, and the ones of its edges
void InitWalkmeshcolors()
{
    if (walkmeshcolorsinitialized)
    {
        return;
    }
    walkmeshcolorsinitialized = true;

    int nCount = g_nFaceMaterialsNum < MIN_WALKMESH_COLORS ? MIN_WALKMESH_COLORS : g_nFaceMaterialsNum;
    float (*pColors)[4] = new float[nCount * 2][4];
    float (*pInverse)[4] = pColors + nCount;
    int i;
    if (aabbcolormode == AABB_COLOR_PASSABLE)
    {
        for (i = 0; i < nCount; i++)
        {
            float* pColor = walkmeshcolor_neither;
            if (AurGetFaceMaterialFlag(i, AURORA_FACE_MATERIAL_HITCHECK) &&
                AurGetFaceMaterialFlag(i, AURORA_FACE_MATERIAL_WALKABLE))
            {
                pColor = walkmeshcolor_both;
            }
            else if (AurGetFaceMaterialFlag(i, AURORA_FACE_MATERIAL_HITCHECK))
            {
                pColor = walkmeshcolor_hitcheck;
            }
            else if (AurGetFaceMaterialFlag(i, AURORA_FACE_MATERIAL_WALKABLE))
            {
                pColor = walkmeshcolor_walkable;
            }
            memcpy(pColors[i], pColor, sizeof(pColors[i]));
        }
        for (i = 0; i < nCount; i++)
        {
            pInverse[i][0] = pColors[i][0] * 0.5f;
            pInverse[i][1] = pColors[i][1] * 0.5f;
            pInverse[i][2] = pColors[i][2] * 0.5f;
            pInverse[i][3] = pColors[i][3];
        }
    }
    else
    {
        if (aabbcolormode == AABB_COLOR_NOLENSFLARE)
        {
            memcpy(pColors, walkmeshcolors_nolensflare, sizeof(walkmeshcolors_nolensflare));
            i = sizeof(walkmeshcolors_nolensflare) / sizeof(walkmeshcolors_nolensflare[0]);
        }
        else
        {
            memcpy(pColors, walkmeshcolors, sizeof(walkmeshcolors));
            i = sizeof(walkmeshcolors) / sizeof(walkmeshcolors[0]);
        }
        for (; i < nCount; i++)
        {
            memcpy(pColors[i], walkmeshcolor_default, sizeof(pColors[i]));
        }
        for (i = 0; i < nCount; i++)
        {
            pInverse[i][0] = 1.0f - pColors[i][0];
            pInverse[i][1] = 1.0f - pColors[i][1];
            pInverse[i][2] = 1.0f - pColors[i][2];
            pInverse[i][3] = pColors[i][3];
        }
    }

    if (walkmeshcolorpool == 0)
    {
        D3DRender::RequestPool(Aurora::POOL_VERTEX, nCount * sizeof(unsigned long), 0, 0, &walkmeshcolorpool);
    }
    if (walkmeshinversecolorpool == 0)
    {
        D3DRender::RequestPool(Aurora::POOL_VERTEX, nCount * sizeof(unsigned long), 0, 0, &walkmeshinversecolorpool);
    }

    unsigned long* pData;
    int nRed;
    int nGreen;
    int nBlue;
    int nAlpha;
    pData = (unsigned long*)D3DRender::LockPool(walkmeshcolorpool, 0, 0, D3DLOCK_DISCARD);
    for (i = 0; i < nCount; i++)
    {
        roundToInt(nRed, pColors[i][0] * 255.0f);
        roundToInt(nGreen, pColors[i][1] * 255.0f);
        roundToInt(nBlue, pColors[i][2] * 255.0f);
        roundToInt(nAlpha, pColors[i][3] * 255.0f);
        pData[i] = D3DCOLOR_ARGB(nAlpha, nRed, nGreen, nBlue);
    }
    D3DRender::UnlockPool(walkmeshcolorpool);

    pData = (unsigned long*)D3DRender::LockPool(walkmeshinversecolorpool, 0, 0, D3DLOCK_DISCARD);
    for (i = 0; i < nCount; i++)
    {
        roundToInt(nRed, pInverse[i][0] * 255.0f);
        roundToInt(nGreen, pInverse[i][1] * 255.0f);
        roundToInt(nBlue, pInverse[i][2] * 255.0f);
        roundToInt(nAlpha, pInverse[i][3] * 255.0f);
        pData[i] = D3DCOLOR_ARGB(nAlpha, nRed, nGreen, nBlue);
    }
    D3DRender::UnlockPool(walkmeshinversecolorpool);
    delete[] pColors;
}

// Console command: the colors a walkmesh is drawn with
char* aabbcolor(char* sParameters)
{
    if (sParameters)
    {
        for (int i = 0; i < sizeof(aabbcolornames) / sizeof(aabbcolornames[0]); i++)
        {
            if (stricmp(sParameters, aabbcolornames[i]) == 0)
            {
                aabbcolormode = i;
                walkmeshcolorsinitialized = false;
                break;
            }
        }
    }
    return aabbcolornames[aabbcolormode];
}

void PartAABB::Draw(bool bRenderChildren)
{
}

// PC 0x005FCEF0
void PartWeaponTrail::Draw(bool bRenderChildren)
{
    if (weapontrailrender != 0)
    {
        MdlNodeWeaponTrail* pNode = m_pMdlNode->AsMdlNodeWeaponTrail();
        CBaseMaterial* pMaterial;
        if (m_pLocalMaterial)
        {
            pMaterial = m_pLocalMaterial;
        }
        else
        {
            pMaterial = pNode->m_pNodeMaterial;
        }
        if (pMaterial == NULL)
        {
            return;
        }

        Vector vPosition;
        Quaternion qOrientation;
        Vector vVertex;
        Vector vWorld;
        Quaternion qWorld;
        Vector* pVertices = pNode->m_pVertexPositions;
        float* pTexCoords = pNode->m_pTextureCoordinates;
        Vector* pNormals = pNode->m_pVertexNormals;
        bool bSplines = pNode->IsSplines();
        GetWorld(vWorld, qWorld);

        D3DRender::Disable(Aurora::ENABLE_CULL_FACE);
        bool bAdditive = pNode->IsAdditiveBlend();
        if (bAdditive)
        {
            D3DRender::SetBlendFunc(Aurora::BLEND_ONE, Aurora::BLEND_ONE);
            D3DRender::SetDepthMask(FALSE);
            D3DRender::SetStencilMask(0);
        }
        D3DRender::SetDepthMask(FALSE);
        D3DRender::Disable(Aurora::ENABLE_LIGHTING);
        float fRed = 1.0f;
        float fGreen = 1.0f;
        float fBlue = 1.0f;
        float fAlpha = 1.0f;
        D3DRender::SetColor4f(fRed, fGreen, fBlue, fAlpha);
        int nFormat = WEAPON_TRAIL_POOL_FORMAT;
        D3DRender::EnableStandardVertexShader(nFormat);
        int nShader = WEAPON_TRAIL_PIXEL_SHADER;
        CAurTexture* pTexture0 = pMaterial->m_pTexture0;
        D3DRender::EnablePixelShaders(nShader, true, pTexture0, NULL, NULL, NULL);
        if (m_nSegments < 2)
        {
            D3DRender::BeginImmediatePrimitive(Aurora::PRIMITIVE_QUAD_STRIP);
            for (int i = 0; i < 2; ++i)
            {
                ImmTexCoord2f(pTexCoords[i * 2], pTexCoords[i * 2 + 1]);
                ImmNormal3f(pNormals[i].m_fX, pNormals[i].m_fY, pNormals[i].m_fZ);
                ImmVertex3f(pVertices[i].m_fX, pVertices[i].m_fY, pVertices[i].m_fZ);
                ImmTexCoord2f(pTexCoords[i * 2 + 4], pTexCoords[i * 2 + 5]);
                ImmNormal3f(pNormals[i + 2].m_fX, pNormals[i + 2].m_fY, pNormals[i + 2].m_fZ);
                ImmVertex3f(pVertices[i + 2].m_fX, pVertices[i + 2].m_fY, pVertices[i + 2].m_fZ);
            }
            D3DRender::EndImmediatePrimitive(0xFFFFFFFF);

            // The other half of the blade is the first one mirrored at the edge.
            D3DRender::BeginImmediatePrimitive(Aurora::PRIMITIVE_QUAD_STRIP);
            for (int i = 0; i < 2; ++i)
            {
                Vector vMirrored;
                vMirrored.m_fX = pVertices[i].m_fX * 2.0f - pVertices[i + 2].m_fX;
                vMirrored.m_fY = pVertices[i].m_fY * 2.0f - pVertices[i + 2].m_fY;
                vMirrored.m_fZ = pVertices[i].m_fZ * 2.0f - pVertices[i + 2].m_fZ;
                ImmTexCoord2f(pTexCoords[i * 2 + 4], pTexCoords[i * 2 + 5]);
                ImmNormal3f(pNormals[i + 2].m_fX, pNormals[i + 2].m_fY, pNormals[i + 2].m_fZ);
                ImmVertex3f(vMirrored.m_fX, vMirrored.m_fY, vMirrored.m_fZ);
                ImmTexCoord2f(pTexCoords[i * 2], pTexCoords[i * 2 + 1]);
                ImmNormal3f(pNormals[i].m_fX, pNormals[i].m_fY, pNormals[i].m_fZ);
                ImmVertex3f(pVertices[i].m_fX, pVertices[i].m_fY, pVertices[i].m_fZ);
            }
            D3DRender::EndImmediatePrimitive(0xFFFFFFFF);

            D3DRender::EnablePixelShaders(WEAPON_TRAIL_PIXEL_SHADER, false, NULL, NULL, NULL, NULL);
            D3DRender::Enable(Aurora::ENABLE_CULL_FACE);
            D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
            D3DRender::Enable(Aurora::ENABLE_LIGHTING);
            D3DRender::SetDepthMask(TRUE);
            D3DRender::SetStencilMask(STENCIL_WRITE_MASK);
            return;
        }

        short nHalf = 2;
        Vector avPrevious[2];
        short nNewest = m_nNextSegment - 1;
        Vector vAxis;
        if (nNewest < 0)
        {
            nNewest += SEGMENT_CAPACITY;
        }
        int nSegments = m_nSegments;
        int nPrevious = nNewest - 1;
        if (nPrevious < 0)
        {
            nPrevious += SEGMENT_CAPACITY;
        }

        // The trail leaves the blade on the side it came from.
        Vector vEdge = m_aqSegmentOrientation[nNewest] * (pVertices[2] - pVertices[0]);
        Vector vMovement = m_avSegmentPosition[nPrevious] - m_avSegmentPosition[nNewest];
        Vector avEdge[2];
        bool bForward;
        float fDirection = vMovement * vEdge;
        if (fDirection >= 0.0f)
        {
            bForward = true;
            for (int i = 0; i < nHalf; ++i)
            {
                avEdge[i].m_fX = pVertices[i + 2].m_fX;
                avEdge[i].m_fY = pVertices[i + 2].m_fY;
                avEdge[i].m_fZ = pVertices[i + 2].m_fZ;
            }
        }
        else
        {
            bForward = false;
            for (int i = 0; i < nHalf; ++i)
            {
                avEdge[i].m_fX = pVertices[i].m_fX * 2.0f - pVertices[i + 2].m_fX;
                avEdge[i].m_fY = pVertices[i].m_fY * 2.0f - pVertices[i + 2].m_fY;
                avEdge[i].m_fZ = pVertices[i].m_fZ * 2.0f - pVertices[i + 2].m_fZ;
            }
        }

        D3DRender::BeginImmediatePrimitive(Aurora::PRIMITIVE_QUAD_STRIP);
        for (int i = 0; i < nHalf; ++i)
        {
            ImmTexCoord2f(pTexCoords[i * 2], pTexCoords[i * 2 + 1]);
            ImmNormal3f(pNormals[i].m_fX, pNormals[i].m_fY, pNormals[i].m_fZ);
            ImmVertex3f(pVertices[i].m_fX, pVertices[i].m_fY, pVertices[i].m_fZ);
            ImmTexCoord2f(pTexCoords[i * 2 + 4], pTexCoords[i * 2 + 5]);
            ImmNormal3f(pNormals[i + 2].m_fX, pNormals[i + 2].m_fY, pNormals[i + 2].m_fZ);
            ImmVertex3f(pVertices[i + 2].m_fX, pVertices[i + 2].m_fY, pVertices[i + 2].m_fZ);
        }
        D3DRender::EndImmediatePrimitive(0xFFFFFFFF);

        D3DRender::BeginImmediatePrimitive(Aurora::PRIMITIVE_QUAD_STRIP);
        for (int i = 0; i < nHalf; ++i)
        {
            Vector vMirrored;
            vMirrored.m_fX = pVertices[i].m_fX * 2.0f - pVertices[i + 2].m_fX;
            vMirrored.m_fY = pVertices[i].m_fY * 2.0f - pVertices[i + 2].m_fY;
            vMirrored.m_fZ = pVertices[i].m_fZ * 2.0f - pVertices[i + 2].m_fZ;
            ImmTexCoord2f(pTexCoords[i * 2 + 4], pTexCoords[i * 2 + 5]);
            ImmNormal3f(pNormals[i + 2].m_fX, pNormals[i + 2].m_fY, pNormals[i + 2].m_fZ);
            ImmVertex3f(vMirrored.m_fX, vMirrored.m_fY, vMirrored.m_fZ);
            ImmTexCoord2f(pTexCoords[i * 2], pTexCoords[i * 2 + 1]);
            ImmNormal3f(pNormals[i].m_fX, pNormals[i].m_fY, pNormals[i].m_fZ);
            ImmVertex3f(pVertices[i].m_fX, pVertices[i].m_fY, pVertices[i].m_fZ);
        }
        D3DRender::EndImmediatePrimitive(0xFFFFFFFF);

        short nFirst = m_nFirstSegment;
        float fOldestAge = m_afSegmentAge[nFirst];
        vAxis = pVertices[1] - pVertices[0];
        vAxis /= magnitude(vAxis);

        List<Vector> lstA;
        List<Vector> lstB;
        List<Vector> lstC;
        List<Vector> lstD;
        if (bSplines)
        {
            List<Vector> lstPositions;
            List<float> lstAges;
            lstPositions.SetSize(nSegments);
            lstAges.SetSize(nSegments);
            int nPoint = nNewest;
            for (int i = 0; i < lstPositions.GetSize(); ++i)
            {
                lstPositions[i] = m_avSegmentPosition[nPoint];
                lstAges[i] = m_afSegmentAge[nPoint];
                if (--nPoint < 0)
                {
                    nPoint += SEGMENT_CAPACITY;
                }
            }
            Vector vStartTangent;
            Vector vEndTangent;
            Vector* pPositions = lstPositions.m_pList;
            float* pAges = lstAges.m_pList;
            BuildCubicSpline(lstPositions.GetSize(), pPositions, pAges, true, vStartTangent, true, vEndTangent, lstA, lstB, lstC, lstD);
        }

        Vector vStart = m_avSegmentPosition[nNewest];
        Quaternion qStart;
        qStart = m_aqSegmentOrientation[nNewest];
        float fStartAge = m_afSegmentAge[nNewest];
        short nSegment = nPrevious;
        float fAge = m_afSegmentAge[nNewest];
        float afTexCoords[2][2];
        for (int i = 0; i < nHalf; ++i)
        {
            afTexCoords[i][0] = (pTexCoords[i * 2 + 4] - pTexCoords[i * 2]) * fAge + pTexCoords[i * 2];
            afTexCoords[i][1] = (pTexCoords[i * 2 + 5] - pTexCoords[i * 2 + 1]) * fAge + pTexCoords[i * 2 + 1];
        }

        int nVertex;
        float fAgeScale = 1.0f / fOldestAge;
        for (nVertex = 0; nVertex < nHalf; ++nVertex)
        {
            vVertex = pVertices[nVertex];
            float fFraction = fAgeScale * fAge;
            vVertex = vVertex + vAxis * (vAxis * vVertex) * fFraction * (pNode->m_fTaper - 1.0f);
            avPrevious[nVertex] = -qWorld * (m_aqSegmentOrientation[nNewest] * vVertex + m_avSegmentPosition[nNewest] - vWorld);
        }

        int nSpans = nSegments - 1;
        for (int nIndex = 0; nIndex < nSpans; ++nIndex)
        {
            float fBlendStep = pNode->m_fSegmentInterval / (m_afSegmentAge[nSegment] - fStartAge);
            float fBlend = (fAge - fStartAge) / (m_afSegmentAge[nSegment] - fStartAge);
            while (fBlend < 1.0f)
            {
                float afPreviousTexCoords[2][2];
                afPreviousTexCoords[0][0] = afTexCoords[0][0];
                afPreviousTexCoords[0][1] = afTexCoords[0][1];
                afPreviousTexCoords[1][0] = afTexCoords[1][0];
                afPreviousTexCoords[1][1] = afTexCoords[1][1];

                if (bSplines)
                {
                    float fAgeSquared = fAge * fAge;
                    vPosition = lstA[nIndex] + lstB[nIndex] * fAge + lstC[nIndex] * fAgeSquared +
                                lstD[nIndex] * (fAge * fAgeSquared);
                }
                else
                {
                    const Vector& vSegment = m_avSegmentPosition[nSegment];
                    vPosition = Interpolate(vStart, vSegment, fBlend);
                }
                qOrientation = slerp(qStart, m_aqSegmentOrientation[nSegment], fBlend);

                float fFraction = fAgeScale * fAge;
                for (nVertex = 0; nVertex < nHalf; ++nVertex)
                {
                    afTexCoords[nVertex][0] = (pTexCoords[nVertex * 2 + 4] - pTexCoords[nVertex * 2]) * fFraction + pTexCoords[nVertex * 2];
                    afTexCoords[nVertex][1] =
                        (pTexCoords[nVertex * 2 + 5] - pTexCoords[nVertex * 2 + 1]) * fFraction + pTexCoords[nVertex * 2 + 1];
                }

                D3DRender::BeginImmediatePrimitive(Aurora::PRIMITIVE_QUAD_STRIP);
                for (nVertex = 0; nVertex < nHalf; ++nVertex)
                {
                    Vector vVertex;
                    if (bForward)
                    {
                        ImmTexCoord2f(afPreviousTexCoords[nVertex][0], afPreviousTexCoords[nVertex][1]);
                        ImmVertex3f(avPrevious[nVertex].m_fX, avPrevious[nVertex].m_fY, avPrevious[nVertex].m_fZ);
                        ImmTexCoord2f(afTexCoords[nVertex][0], afTexCoords[nVertex][1]);
                        vVertex = avEdge[nVertex];
                        vVertex = vVertex + vAxis * (vAxis * vVertex) * fFraction * (pNode->m_fTaper - 1.0f);
                        vVertex = -qWorld * (qOrientation * vVertex + vPosition - vWorld);
                        ImmVertex3f(vVertex.m_fX, vVertex.m_fY, vVertex.m_fZ);
                    }
                    else
                    {
                        ImmTexCoord2f(afTexCoords[nVertex][0], afTexCoords[nVertex][1]);
                        vVertex = avEdge[nVertex];
                        vVertex = vVertex + vAxis * (vAxis * vVertex) * fFraction * (pNode->m_fTaper - 1.0f);
                        vVertex = -qWorld * (qOrientation * vVertex + vPosition - vWorld);
                        ImmVertex3f(vVertex.m_fX, vVertex.m_fY, vVertex.m_fZ);
                        ImmTexCoord2f(afPreviousTexCoords[nVertex][0], afPreviousTexCoords[nVertex][1]);
                        ImmVertex3f(avPrevious[nVertex].m_fX, avPrevious[nVertex].m_fY, avPrevious[nVertex].m_fZ);
                    }
                    avPrevious[nVertex] = vVertex;
                }
                D3DRender::EndImmediatePrimitive(0xFFFFFFFF);

                fAge += pNode->m_fSegmentInterval;
                if (fAge > pNode->m_fSegmentLife)
                {
                    break;
                }
                fBlend += fBlendStep;
            }
            fStartAge = m_afSegmentAge[nSegment];
            vStart = m_avSegmentPosition[nSegment];
            qStart = m_aqSegmentOrientation[nSegment];
            if (--nSegment < 0)
            {
                nSegment += SEGMENT_CAPACITY;
            }
        }

        D3DRender::EnablePixelShaders(WEAPON_TRAIL_PIXEL_SHADER, false, NULL, NULL, NULL, NULL);
        Dx9State::SetRenderState(D3DRS_FILLMODE, fillTranslationTable[Aurora::FILL_SOLID]);
        D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
        D3DRender::Enable(Aurora::ENABLE_LIGHTING);
        D3DRender::Enable(Aurora::ENABLE_CULL_FACE);
        D3DRender::SetDepthMask(TRUE);
        D3DRender::SetStencilMask(STENCIL_WRITE_MASK);
    }
}

void PartCloth::Draw(bool bRenderChildren)
{
}

// PC 0x005FC260
void PartCloth::DrawFromBucket(bool bRenderChildren)
{
    if (m_pAurObject != NULL && m_pAurObject->GetObjectFlags(Gob::GOB_FLAG_IN_VIEW_VOLUME))
    {
        LightManager* pLightManager = currentscene->m_pLightManager;
        if (m_pAurObject == NULL)
        {
            pLightManager->SetupRenderLights(m_pAurObject->m_vPosition, m_pAurObject->m_fMinimumBoundingSphereRadius, DeltaT, 3, 2,
                                             m_pAurObject->m_pLightContainer);
        }
        else
        {
            pLightManager->SetupRenderLights(m_pAurObject->m_pLightContainer);
        }
        Dx9State::SetRenderState(D3DRS_FILLMODE, fillTranslationTable[wireframe ? Aurora::FILL_LINE : Aurora::FILL_SOLID]);
        CBaseMaterial* pMaterial = m_pLocalMaterial;
        if ((pMaterial != NULL || (pMaterial = ((MdlNodeTriMesh*)m_pMdlNode)->m_pNodeMaterial) != 0) &&
            pMaterial->m_nRenderPathID != RENDER_FABRIC)
        {
            m_pAurObject->m_pScene->m_pLightManager->m_fFadeRate = -1.0f;
            D3DRender::SetFrontFace(0);
            PartTriMesh::Mat();
            PartTriMesh::Draw(bRenderChildren);
            m_pAurObject->m_pScene->m_pLightManager->m_fFadeRate = 1.0f;
            D3DRender::SetFrontFace(1);
            PartTriMesh::Draw(bRenderChildren);
            PartTriMesh::UnMat();
        }
        else
        {
            PartTriMesh::Mat();
            D3DRender::Disable(Aurora::ENABLE_CULL_FACE);
            PartTriMesh::Draw(bRenderChildren);
            PartTriMesh::UnMat();
            D3DRender::Enable(Aurora::ENABLE_CULL_FACE);
        }
    }
}

char* setenvironmentmap(char* sArguments)
{
    static char sResult[256];
    char sName[64];
    char sTexture[64];

    sTexture[0] = 0;
    sName[0] = 0;
    sscanf(sArguments, "%s %s", sName, sTexture);
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        sprintf(sResult, "couldn't find object %s", sName);
        return sResult;
    }
    if (stricmp("NULL", sTexture) == 0 || stricmp("0", sTexture) == 0)
    {
        pGob->SetEnvironmentMap(NULL);
        sprintf(sResult, "Setting object %s environmentmap to 0", sName);
        return sResult;
    }
    if (!pGob->SetEnvironmentMap(sTexture))
    {
        return "Bad texture!  Environment map not changed.";
    }
    sprintf(sResult, "bitmap %s  %s", sArguments, pGob->m_pEnvironmentMap ? "found" : "not found");
    return sResult;
}

char* turnoffshadows(char* sArguments)
{
    static char sResult[256];
    char sName[64];

    sName[0] = 0;
    if (sscanf(sArguments, "%s", sName) != 1)
    {
        return "Usage: turnoffshadowing <gobname>";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        sprintf(sResult, "couldn't find object %s", sName);
        return sResult;
    }
    pGob->TurnOffShadows();
    return "Success, shadowing turned off for specified gob.";
}

char* turnonshadows(char* sArguments)
{
    static char sResult[256];
    char sName[64];
    int nShadowType = 0;

    sName[0] = 0;
    if (sscanf(sArguments, "%s%d", sName, &nShadowType) != 2)
    {
        return "Usage: turnonshadowing <gobname> <Shadow Type>";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        sprintf(sResult, "couldn't find object %s", sName);
        return sResult;
    }
    if (nShadowType == 1)
    {
        pGob->TurnOnFullShadows();
    }
    else
    {
        pGob->TurnOnHalfShadows();
    }
    return "Success, shadowing turned on for specified gob.";
}

void Part::Mat()
{
}

void Part::UnMat()
{
}

void PartLight::Draw(bool bRenderChildren)
{
}

// PC 0x005F9CF0
void PartLight::Mat()
{
    D3DRender::SetColor4f(m_vColor.m_fX, m_vColor.m_fY, m_vColor.m_fZ, 1.0f);
}
// PC 0x005F9D10
void DynamicPartCalculateMaterial(Gob* pGob, Vector& vIllumination, float& fAlpha)
{
    if (pGob != NULL)
    {
        if (pGob->m_bIllumination)
        {
            vIllumination = pGob->m_vIllumination + vIllumination;
        }
        if (pGob->m_bColorShifting)
        {
            vIllumination = vIllumination + pGob->m_vColor;
            fAlpha = pGob->m_fAlpha * fAlpha;
        }
    }
}
// PC 0x005F9DC0
void PartTriMesh::Mat()
{
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)m_pMdlNode;
    Vector vDiffuse(1.0f, 1.0f, 1.0f);
    Vector vAmbient(1.0f, 1.0f, 1.0f);
    float fAlpha = m_fAlpha;
    if (m_pAurObject != NULL)
    {
        fAlpha *= m_pAurObject->GetTotalAlpha();
    }
    Vector vIllumination = m_vSelfIllumColor;
    bool bSceneAmbient = false;
    if (m_pAurObject != NULL &&
        (m_pAurObject->IsNonShadowedRoomGob() ||
         (!(char)m_pAurObject->m_pModel->m_Classification.m_bNoSceneAmbient && !m_pAurObject->IsShadowedRoomGob())))
    {
        bSceneAmbient = true;
    }
    CBaseMaterial* pMaterial = m_pLocalMaterial;
    if (pMaterial == NULL)
    {
        pMaterial = pNode->m_pNodeMaterial;
    }
    if (!m_bFog)
    {
        D3DRender::Disable(Aurora::ENABLE_FOG);
    }
    if (pMaterial != NULL)
    {
        pMaterial->SetBlendingMode();
        vAmbient = pMaterial->m_vAmbient;
        vIllumination = m_vSelfIllumColor;
        if (m_pAurObject != NULL)
        {
            DynamicPartCalculateMaterial(m_pAurObject, vIllumination, fAlpha);
        }
    }
    else
    {
        D3DRender::SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    }

    if (AurVertexProgramsAvailable())
    {
        Vector vColor = vIllumination;
        if (currentscene != NULL && bSceneAmbient)
        {
            vColor += cmul(currentscene->m_vAmbient, vAmbient);
        }
        float afConstant[4];
        D3DRender::SetVertexShaderConstant(PARAM_MATERIAL_ILLUMINATION, vColor.m_fX, vColor.m_fY, vColor.m_fZ, fAlpha);
        D3DRender::SetVertexShaderConstant(PARAM_MATERIAL_DIFFUSE, vDiffuse.m_fX, vDiffuse.m_fY, vDiffuse.m_fZ, fAlpha);
        D3DRender::SetVertexShaderConstant(PARAM_MATERIAL_AMBIENT, vAmbient.m_fX, vAmbient.m_fY, vAmbient.m_fZ, fAlpha);
    }
    else
    {
        Homogenize(vAmbient, fAlpha);
        Homogenize(vDiffuse, fAlpha);
        Homogenize(vIllumination, fAlpha);
    }
}
// PC 0x005FA080
void PartTriMesh::UnMat()
{
    if (currentscene != NULL && currentscene->m_bFog)
    {
        D3DRender::Enable(Aurora::ENABLE_FOG);
    }
    CBaseMaterial* pMaterial = m_pLocalMaterial ? m_pLocalMaterial : ((MdlNodeTriMesh*)m_pMdlNode)->m_pNodeMaterial;
    if (pMaterial != NULL)
    {
        pMaterial->UnSetBlendingMode();
    }
}
// The materials of a part; nothing that reads one is left in any build.
class CAurMaterialContainer
{
public:
    CAurMaterialContainer();

    CBaseMaterial* m_apMaterials[10];       // +0
    bool m_bLoaded;                     // +40
};

CAurMaterialContainer::CAurMaterialContainer()
{
    for (int i = 0; i < 10; i++)
    {
        m_apMaterials[i] = NULL;
    }
    m_bLoaded = false;
}

// PC 0x005FA100
void Part::TransformModelviewMatrix()
{
    if (AsPartGob() == NULL)
    {
        D3DRender::Transform(m_vPosition, m_qOrientation);
    }
    if (m_fScale != 1.0f)
    {
        D3DRender::Scale(m_fScale, m_fScale, m_fScale);
    }
}

// PC 0x005FA140
void Gob::PartDraw(Part* pPart, bool bRenderLast, bool bPartGob)
{
    if (pPart->m_bIncludeChildBounds && (!pPart->m_pMdlNode->IsMdlNodeCollision() || rendercollisionvolumes != 0))
    {
        PushMatrix();
        pPart->TransformModelviewMatrix();
        if (pPart->IsRenderable())
        {
            pPart->Mat();
            pPart->Draw(bRenderLast);
            pPart->UnMat();
        }
        if (rendermaxdepth != 0)
        {
            --rendermaxdepth;
            for (int nChild = 0; nChild < pPart->m_lstChildren.m_nCount; nChild++)
            {
                PartDraw(pPart->m_lstChildren.m_pList[nChild], bRenderLast, false);
            }
            ++rendermaxdepth;
        }
        PopMatrix();
    }
}

// PC 0x005FA350
void PartTriMesh::Project(const Vector& vPoint, float fDistance, const Plane& cPlane, CAurShadowData* pShadowData)
{
    if (m_pMdlNode->AsMdlNodeWeaponTrail() == NULL)
    {
        MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)m_pMdlNode;
        static Vector vp2v0(0.0f, 0.0f, 0.0f);
        static Vector vp2v1(0.0f, 0.0f, 0.0f);
        static Vector invVp(0.0f, 0.0f, 0.0f);
        static Vector cap(0.0f, 0.0f, 0.0f);
        static Vector sink(0.0f, 0.0f, 0.0f);
        if ((pNode->m_nShadow != 0 || pNode->IsBeaming()) && gpushadows != 0)
        {
            D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SHADOW_VOLUME]->Enable();
            D3DRender::SetUpMatrixConstantsForShaders();
            D3DRender::SetInverseModelviewMatrix(4);
            Dx9State::SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
            D3DRender::SetStencilFunc(Aurora::CMP_ALWAYS, 127, 0xFFFFFFFF);
            D3DRender::SetStencilOp(Aurora::STENCIL_KEEP, Aurora::STENCIL_KEEP, Aurora::STENCIL_INCREMENT);
            RenderBase(this);
            Dx9State::SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
            D3DRender::SetStencilOp(Aurora::STENCIL_KEEP, Aurora::STENCIL_KEEP, Aurora::STENCIL_DECREMENT);
            RenderBase(this);
        }
    }
}
// INFERRED: two debug helpers that compile out, in the form the K2 tree has beside RenderSkinnedVP. They are called
// ahead of the bone matrix and ahead of the bone loop. DEBT: no Jade build shows them; the names are K2's, and the
// counts of their locals are the ones that give the function below the image's order of terms.
static inline void SkinDebugSetup()
{
    int nDebug1 = 0;
    int nDebug2 = 0;
    int nDebug3 = 0;
    int nDebug4 = 0;
}
static inline void SkinDebugBone()
{
    int nDebug1 = 0;
    int nDebug2 = 0;
    int nDebug3 = 0;
    int nDebug4 = 0;
    int nDebug5 = 0;
    int nDebug6 = 0;
    int nDebug7 = 0;
    int nDebug8 = 0;
    int nDebug9 = 0;
    int nDebug10 = 0;
}
// PC 0x005FA4B0
void PartSkin::Project(const Vector& vPoint, float fDistance, const Plane& cPlane, CAurShadowData* pShadowData)
{
    bool bSoftwareSkinning = RenderSystem::r_settings.m_bSoftwareSkinning;
    const BOOL& bSoftware = RenderSystem::r_settings.m_bSoftwareSkinning;
    if (!bSoftware)
    {
        PartSkin* pSkin = 0;
        if (m_pAurObject != NULL && m_pAurObject->m_pShadowGraft != NULL)
        {
            CShadowGraft* pGraft = m_pAurObject->m_pShadowGraft;
            Part* pShadowPart = pGraft->GetShadowPart(m_pMdlNode->m_nNodeID);
            if (pShadowPart != NULL)
            {
                pSkin = pShadowPart->AsPartSkin();
            }
        }
        else
        {
            pSkin = this;
        }
        MdlNodeSkin* pNode = (MdlNodeSkin*)pSkin->m_pMdlNode;

        Part* pRoot = pSkin;
        if (m_pAurObject->GetObjectFlags(GOB_FLAG_GATHER_BONES))
        {
            while (pRoot->m_pParent != NULL)
            {
                pRoot = pRoot->m_pParent;
            }
            g_qbones.m_nCount = 0;
            g_tbones.m_nCount = 0;
            GatherBones(pRoot, g_tbones, g_qbones, Vector(), Quaternion());
            m_pAurObject->ClearObjectFlags(GOB_FLAG_GATHER_BONES);
        }

        SkinDebugSetup();
        Matrix mBone;
        pRoot = pSkin;
        const Vector& vPart = pRoot->m_vPosition;
        Vector vTranslation = -pRoot->m_qOrientation * -vPart;
        Quaternion qRotation = -pRoot->m_qOrientation;
        while (pRoot->m_pParent != NULL)
        {
            pRoot = pRoot->m_pParent;
            const Vector& vLocal = -pRoot->m_qOrientation * -pRoot->m_vPosition;
            vTranslation = vTranslation + qRotation * vLocal;
            qRotation = qRotation * -pRoot->m_qOrientation;
        }
        SkinDebugBone();
        int i;
        for (i = 0; i < pNode->m_nBoneMap; i++)
        {
            int nBone = pNode->m_pnBoneMap[i];
            if (nBone != UNMAPPED_BONE)
            {
                const Vector& vOffset = g_qbones.m_pList[i] * pNode->m_lstTBoneRefInv.m_pList[i];
                Vector vBone = vTranslation + qRotation * (g_tbones.m_pList[i] + vOffset);
                mBone = (qRotation * (g_qbones.m_pList[i] * pNode->m_lstQBoneRefInv.m_pList[i])).getmatrix();
                nBone = VertexProgram::GetStartingConstantForBone(nBone);
                _mm_store_ps((float*)&g_vbones[nBone++].m_vRow, SSEVector4(mBone.m_vFirst.m_fX, mBone.m_vSecond.m_fX, mBone.m_vThird.m_fX, vBone.m_fX));
                _mm_store_ps((float*)&g_vbones[nBone++].m_vRow, SSEVector4(mBone.m_vFirst.m_fY, mBone.m_vSecond.m_fY, mBone.m_vThird.m_fY, vBone.m_fY));
                _mm_store_ps((float*)&g_vbones[nBone].m_vRow, SSEVector4(mBone.m_vFirst.m_fZ, mBone.m_vSecond.m_fZ, mBone.m_vThird.m_fZ, vBone.m_fZ));
            }
        }
        D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(SKIN_BONE_FIRST_REGISTER, (float*)g_vbones,
                                                            SKIN_BONE_FIRST_COUNT);
        D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(SKIN_BONE_SECOND_REGISTER,
                                                            (float*)&g_vbones[SKIN_BONE_FIRST_COUNT],
                                                            SKIN_BONE_CONSTANT_COUNT - SKIN_BONE_FIRST_COUNT);
        D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_SKIN_SHADOW]->Enable();
        D3DRender::SetUpMatrixConstantsForShaders();
        D3DRender::SetInverseModelviewMatrix(4);
        D3DRender::SetVertexShaderConstant(13, 1.0f, 0.0f, SKIN_SHADOW_FRONT_OFFSET, fShadowRadiusHack);
        Dx9State::SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
        D3DRender::SetStencilFunc(Aurora::CMP_ALWAYS, 127, 0xFFFFFFFF);
        D3DRender::SetStencilOp(Aurora::STENCIL_KEEP, Aurora::STENCIL_KEEP, Aurora::STENCIL_INCREMENT);
        RenderBase(pSkin);
        D3DRender::SetVertexShaderConstant(13, 1.0f, 0.0f, SKIN_SHADOW_BACK_OFFSET, fShadowRadiusHack);
        Dx9State::SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
        D3DRender::SetStencilOp(Aurora::STENCIL_KEEP, Aurora::STENCIL_KEEP, Aurora::STENCIL_DECREMENT);
        RenderBase(pSkin);
        RenderSystem::r_settings.m_bSoftwareSkinning = bSoftwareSkinning;
    }
}

// PC 0x005FC440
void Gob::PartVolumeProject(Part* pPart, Vector vPoint, float fDistance, Plane cPlane)
{
    MdlNodeTriMesh* pTriMesh = 0;
    Part* pShadowPart;
    if (m_pShadowGraft != NULL)
    {
        pShadowPart = m_pShadowGraft->GetShadowPart(pPart->m_pMdlNode->m_nNodeID);
    }
    else
    {
        pShadowPart = pPart;
    }
    if (pShadowPart == NULL ||
        (pShadowPart->m_bIncludeChildBounds &&
         (!pShadowPart->m_pMdlNode->IsMdlNodeTriMesh() ||
          (pTriMesh = (MdlNodeTriMesh*)pShadowPart->m_pMdlNode)->m_nShadow != 1 || m_nShadowMode != GOB_SHADOWS_HALF)))
    {
        D3DRender::PushCurrentMatrix();
        if (pPart == m_pRootPart)
        {
            D3DRender::Transform(m_vPosition, m_qOrientation);
            if (!gpushadows)
            {
                vPoint = -m_qOrientation * (vPoint - m_vPosition);
                cPlane.Transform(m_vPosition, m_qOrientation);
            }
            if (m_fShadowScale * m_fScale != 1.0f)
            {
                D3DRender::Scale(m_fShadowScale * m_fScale, m_fShadowScale * m_fScale, m_fShadowScale * m_fScale);
            }
        }
        Plane cPartPlane;
        if (!gpushadows)
        {
            vPoint = -pPart->m_qOrientation * (vPoint - pPart->m_vPosition);
            cPartPlane = Plane(cPlane.m_vNormal, cPlane.m_fDistance);
            cPartPlane.Transform(pPart->m_vPosition, pPart->m_qOrientation);
        }
        if (!pPart->m_pMdlNode->IsMdlNodeGob())
        {
            D3DRender::Transform(pPart->m_vPosition, pPart->m_qOrientation);
        }
        ++counttrans;
        if (pPart->m_fScale != 1.0f)
        {
            D3DRender::Scale(pPart->m_fScale, pPart->m_fScale, pPart->m_fScale);
        }
        if (!vPoint.IsZero())
        {
            BOOL bBeaming = FALSE;
            if (pPart->AsPartTriMesh() != NULL)
            {
                bBeaming = ((MdlNodeTriMesh*)pPart->m_pMdlNode)->IsBeaming();
            }
            if (bBeaming)
            {
                SetBeaming();
            }
            if (pTriMesh != NULL && pTriMesh->m_nShadow != 0 &&
                (pTriMesh->m_nShadow == 3 || pTriMesh->m_nShadow == m_nShadowMode))
            {
                pShadowPart->Project(vPoint, fDistance, cPartPlane, NULL);
            }
        }
        for (int nChild = 0; nChild < pPart->m_lstChildren.m_nCount; nChild++)
        {
            PartVolumeProject(pPart->m_lstChildren[nChild], vPoint, fDistance, cPartPlane);
        }
        D3DRender::Enable(Aurora::ENABLE_LIGHTING);
        D3DRender::PopCurrentMatrix();
    }
}

// PC 0x005FB1B0
void Gob::RenderBlur()
{
    D3DRender::PushCurrentMatrix();
    D3DRender::Transform(m_vPosition, m_qOrientation);
    if (m_fScale != 1.0f)
    {
        D3DRender::Scale(m_fScale, m_fScale, m_fScale);
    }
    PartDraw(m_pRootPart, true, m_pRootPart->AsPartGob() != NULL);
    m_vPreviousPosition = m_vPosition;
    m_qPreviousOrientation = m_qOrientation;
    D3DRender::PopCurrentMatrix();
}

void RenderBoundingBox(const Vector& vMinimum, const Vector& vMaximum, const Vector& vColor)
{
    D3DRender::Disable(Aurora::ENABLE_CULL_FACE);
    Vector vUpper = vMaximum;
    if (vUpper.m_fZ <= BOUNDING_BOX_MINIMUM_TOP)
    {
        vUpper.m_fZ = BOUNDING_BOX_MINIMUM_TOP;
    }
    D3DRender::DrawAxisAlignedFrame(vMinimum, vUpper, vColor);
    D3DRender::Enable(Aurora::ENABLE_CULL_FACE);
}

bool Part::IsRenderable()
{
    return false;
}

// PC 0x005FB250
bool PartTriMesh::IsRenderable()
{
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)m_pMdlNode;
    if (m_fAlpha <= 0.001f)
    {
        return false;
    }
    if (!pNode->IsMarkedRenderable())
    {
        return false;
    }
    if (pNode->m_nVertexCount == 0)
    {
        return false;
    }
    return true;
}
// PC 0x005FB280
bool PartCollision::IsRenderable()
{
    return rendercollisionvolumes != 0;
}
// PC 0x005FB290
bool PartAABB::IsRenderable()
{
    return renderaabb != 0 && m_pMdlNode->AsMdlNodeAABB()->m_lVertices.m_nCount != 0 && m_fAlpha > 0.001f;
}

bool PartLight::IsRenderable()
{
    return false;
}
// PC 0x005FB2D0
bool PartSkin::IsRenderable()
{
    return renderskin && PartTriMesh::IsRenderable();
}
// PC 0x005FB310
bool PartDanglyBone::IsRenderable()
{
    return g_nRenderDanglyBones != 0;
}
// PC 0x005FB320
void Gob::Render()
{
    if (m_nMotionTrailFrame >= 0 && RenderSystem::r_settings.m_bMotionTrails)
    {
        Vector vDirection = m_vPreviousPosition - m_vPosition;
        if (magnitudesqr(vDirection) > 0.0625f)
        {
            vDirection.FastNormalize();
            int nFrame = 0;
            do
            {
                m_vMotionTrailPosition[nFrame] = vDirection * ((float)nFrame * MOTION_TRAIL_FRAME_DISTANCE) + m_vPosition;
                m_qMotionTrailOrientation[nFrame] = m_qOrientation;
                nFrame++;
            } while (nFrame < 4);
            m_nMotionTrailFrame = 3;
        }
        else
        {
            m_nMotionTrailFrame = 0;
        }
    }

    if (m_pRootPart != NULL && GetObjectFlags(Gob::GOB_FLAG_TEST_VISIBILITY) && GetTotalAlpha() != 0.0f)
    {
        ++countgobs;
        SetObjectFlags(GOB_FLAG_GATHER_BONES);
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_COLOR, m_vRimLightColor.m_fX, m_vRimLightColor.m_fY, m_vRimLightColor.m_fZ, 1.0f);
        D3DRender::SetVertexShaderConstant(PARAM_RIMLIGHT_POSITION, m_vRimLightPosition.m_fX, m_vRimLightPosition.m_fY,
                                           m_vRimLightPosition.m_fZ, 1.0f);
        float fExternalSpeed = TextureController::externalspeed;
        TextureController::externalspeed = m_fAnimationSpeed;
        if (m_nMotionTrailFrame >= 0 && m_nMotionTrailFrame > 0)
        {
            float fModAlpha = m_fModAlpha;
            D3DRender::SetDepthMask(FALSE);
            for (int nFrame = m_nMotionTrailFrame; nFrame >= 0; nFrame--)
            {
                SetModAlpha(((float)(4 - nFrame) * ((MOTION_TRAIL_MAXIMUM_ALPHA - MOTION_TRAIL_MINIMUM_ALPHA) / 3.0f) + MOTION_TRAIL_MINIMUM_ALPHA) * fModAlpha);
                D3DRender::PushCurrentMatrix();
                D3DRender::Transform(m_vMotionTrailPosition[nFrame], m_qMotionTrailOrientation[nFrame]);
                if (m_fScale != 1.0f)
                {
                    D3DRender::Scale(m_fScale, m_fScale, m_fScale);
                }
                PartDraw(m_pRootPart, false, m_pRootPart->AsPartGob() != NULL);
                D3DRender::PopCurrentMatrix();
            }
            SetModAlpha(fModAlpha);
            D3DRender::SetDepthMask(TRUE);
        }
        D3DRender::PushCurrentMatrix();
        D3DRender::Transform(m_vPosition, m_qOrientation);
        if (m_fScale != 1.0f)
        {
            D3DRender::Scale(m_fScale, m_fScale, m_fScale);
        }
        PartDraw(m_pRootPart, false, m_pRootPart->AsPartGob() != NULL);
        TextureController::externalspeed = fExternalSpeed;
        m_vPreviousPosition = m_vPosition;
        m_qPreviousOrientation = m_qOrientation;
        D3DRender::PopCurrentMatrix();
    }
    else
    {
        m_vPreviousPosition = m_vPosition;
        m_qPreviousOrientation = m_qOrientation;
    }
}
// PC 0x005FB720
void PartTriMesh::SetupVertexArrays()
{
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)m_pMdlNode;
    unsigned long* pnPools = pNode->m_pModel->AsModel()->m_pnVertexPools;
    for (int nStream = 0; nStream < 4; nStream++)
    {
        int nPool = pNode->m_pVertexData->m_anPoolIndex[nStream];
        if (nPool != 2)
        {
            g_CurVertToken[nStream] = pnPools[nStream * 3 + nPool];
            D3DRender::SetInterleavedBuffer(pNode->m_pVertexData->m_anStride[nStream], pNode->m_nVertexFormat,
                                            g_CurVertToken[nStream], pNode->m_nVertexCount, pNode,
                                            pNode->m_pVertexData->m_anOffset[nStream], nStream);
        }
    }
}

void PartTriMesh::UnSetupVertexArrays()
{
}

char* setpersonalradius(char* sArguments)
{
    char sName[64];
    float fRadius = 0.0f;

    sscanf(sArguments, "%s %f", sName, &fRadius);
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "no object by that name";
    }
    pGob->m_fPersonalSpaceRadius = fRadius;
    return "done";
}

char* setcreatureradius(char* sArguments)
{
    char sName[64];
    float fRadius = 0.0f;

    sscanf(sArguments, "%s %f", sName, &fRadius);
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "no object by that name";
    }
    pGob->m_fCreatureRadius = fRadius;
    return "done";
}

char* setpath(char* sArguments)
{
    char sName[64];

    sscanf(sArguments, "%s", sName);
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "no object by that name";
    }
    pGob->m_PathInfo.m_nCoordinates = 12;
    pGob->m_PathInfo.m_pfCoordinates = testpath;
    return "done";
}

static void SetPartAlpha(Part* pPart, float fAlpha)
{
    if (pPart->AsPartTriMesh())
    {
        pPart->AsPartTriMesh()->m_fAlpha = fAlpha;
    }
    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
    {
        SetPartAlpha(pPart->m_lstChildren[i], fAlpha);
    }
}

char* setalpha(char* sArguments)
{
    char sName[64];
    float fAlpha = 1.0f;

    sscanf(sArguments, "%s %f", sName, &fAlpha);
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "no object by that name";
    }
    SetPartAlpha(pGob->m_pRootPart, fAlpha);
    return "done";
}

char* setseparatespecular(char* sArguments)
{
    return "Success";
}

void setalpha(CAurObject* pObject, float fAlpha)
{
    SetPartAlpha(((Gob*)pObject)->m_pRootPart, fAlpha);
}

char* modalpha(char* sArguments)
{
    char sName[128];
    float fAlpha;

    if (sArguments == NULL || *sArguments == 0)
    {
        return "modalpha <gobname> <alpha>";
    }
    int nArguments = sscanf(sArguments, "%s %f", sName, &fAlpha);
    if (nArguments == 0)
    {
        return "modalpha <gobname> <alpha>";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "could not find gob";
    }
    if (nArguments == 2)
    {
        pGob->SetModAlpha(fAlpha);
    }
    sprintf(g_sConsoleBuffer, "%f", pGob->GetModAlpha());
    return g_sConsoleBuffer;
}

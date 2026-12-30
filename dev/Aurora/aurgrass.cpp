#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "aurora.h"
#include "aurrenderdx.h"
#include "aurdxpool.h"
#include "aurtexman.h"
#include "aurwindmanager.h"
#include "aurscene.h"
#include "aurmodel.h"
#include "aurvertexprog.h"
#include "auremitter.h"
#include "aurgrass.h"
#include "Lti\Dx9_State.h"

// Corners of one grass quad, before it is turned and scaled.
#define AUR_GRASS_QUAD_HALF_WIDTH 0.5f
// The texture holds the four grass kinds as a 2 x 2 grid.
#define AUR_GRASS_TEXTURE_CELL 0.5f
// A third texture coordinate that the four-component vertex format leaves unused.
#define AUR_GRASS_UNUSED_COORDINATE 1.7014118e38f

float CAurTriangleBin::m_fNearRadiusSquared = 225.0f;
float CAurTriangleBin::m_fFarRadiusSquared = 900.0f;

extern const int enablelightmap;
extern List<CAurTriangleBin*> g_binbucket;
extern char returnvalue[1024];
extern char* g_sConsoleBuffer;

const int enablegrasswind = 1;
// INFERRED: the executable keeps an unread 1.0 of this file. DEBT: the name, and which 1.0 it is.
const float GRASS_CLUMP_RADIUS = 1.0f;

List<CAurGrassInfo> g_GrassInfo;

// PC 0x00611630
bool AurGrassMaterialInUse(int nMaterial)
{
    if (nMaterial > g_GrassInfo.m_nCount - 1)
    {
        return false;
    }
    return g_GrassInfo[nMaterial].m_bInUse;
}

// A random value from 0 up to 1
static float RandomUnit()
{
    return (float)(rand() / 32768.0f);
}

// A random value from 0 up to fMax
static float RandomFloat(float fMax)
{
    return (float)(RandomUnit() * fMax);
}

// PC 0x00611140
void AurGrassClearInfo()
{
    g_GrassInfo.m_nCount = 0;
}

// PC 0x00613080
void AurGrassCleanInfo()
{
    g_GrassInfo.SetSize(0);
}

// PC 0x006130A0
void AurGrassAddInfo(int nMaterial, const CAurGrassInfo& info)
{
    while (nMaterial >= g_GrassInfo.m_nCount)
    {
        g_GrassInfo.Add(CAurGrassInfo());
    }
    CAurGrassInfo& grass = g_GrassInfo[nMaterial];
    grass.m_fDensity = info.m_fDensity;
    grass.m_fQuadSize = info.m_fQuadSize;
    grass.m_vAmbient = info.m_vAmbient;
    grass.m_vDiffuse = info.m_vDiffuse;
    grass.m_fNearRadiusSquared = info.m_fNearRadiusSquared;
    grass.m_fFarRadiusSquared = info.m_fFarRadiusSquared;
    grass.m_fSizeVariation = info.m_fSizeVariation;
    CAurTriangleBin::m_fFarRadiusSquared = max(CAurTriangleBin::m_fFarRadiusSquared, grass.m_fFarRadiusSquared);
    float fTotal = 0.0f;
    int i;
    for (i = 0; i < CAurGrassInfo::NUM_GRASS_PROBABILITIES; i++)
    {
        fTotal += info.m_afProbability[i];
        grass.m_afProbability[i] = info.m_afProbability[i];
    }
    if (fTotal != 1.0f)
    {
        float fScale = 1.0f / fTotal;
        for (i = 0; i < CAurGrassInfo::NUM_GRASS_PROBABILITIES; i++)
        {
            grass.m_afProbability[i] = fScale * grass.m_afProbability[i];
        }
    }
    safestrcpy(g_GrassInfo[nMaterial].m_szTextureName, info.m_szTextureName, sizeof(grass.m_szTextureName));
    g_GrassInfo[nMaterial].m_bInUse = true;
}

// PC 0x00611150
CAurGrassInfo::CAurGrassInfo()
{
    m_szTextureName[0] = 0;
    m_fDensity = 0.0f;
    m_fQuadSize = 0.0f;
    m_fNearRadiusSquared = CAurTriangleBin::m_fNearRadiusSquared;
    m_fFarRadiusSquared = CAurTriangleBin::m_fFarRadiusSquared;
    m_bInUse = false;
    m_fSizeVariation = 0.2f;
    for (int i = 0; i < NUM_GRASS_PROBABILITIES; i++)
    {
        m_afProbability[i] = 0.25f;
    }
    m_fClumpDensity = 0.5f;
    m_nClumpSize = 4;
    m_fClumpRadius = GRASS_CLUMP_RADIUS;
}

// PC 0x006132C0
CAurTriangleBin::CAurTriangleBin(PartAABB* pAABB)
{
    m_nTriangles = 0;
    m_nFlags = 0;
    m_pTexture = NULL;
    m_nGrassInfo = -1;
    m_pAABB = pAABB;
    m_nVertexPool = (unsigned long)-1;
    m_nTexturePool = (unsigned long)-1;
    m_pVertices = NULL;
    if (pAABB != NULL)
    {
        if (((MdlNodeTriMesh*)pAABB->m_pMdlNode)->IsLightMapped() && enablelightmap)
        {
            m_nFlags |= MULTI_TEXTURE;
        }
    }
}

CAurTriangleBin::CAurTriangleBin(PartAABB* pAABB, const Vector& vMinimum, const Vector& vMaximum)
{
    m_nTriangles = 0;
    m_nFlags = 0;
    m_pTexture = NULL;
    m_vBoundingBoxMinimum = vMinimum;
    m_vBoundingBoxMaximum = vMaximum;
    m_nGrassInfo = -1;
    m_pAABB = pAABB;
    m_nVertexPool = (unsigned long)-1;
    m_nTexturePool = (unsigned long)-1;
    m_pVertices = NULL;
    if (pAABB != NULL)
    {
        if (((MdlNodeTriMesh*)pAABB->m_pMdlNode)->IsLightMapped() && enablelightmap)
        {
            m_nFlags |= MULTI_TEXTURE;
        }
    }
}

// PC 0x00613380
CAurTriangleBin::~CAurTriangleBin()
{
    DestroyGrassPolys();
    if (m_pTexture != 0)
    {
        AurTextureRelease(m_pTexture);
        m_pTexture = 0;
    }
}

// PC 0x00613430
void CAurTriangleBin::AddTriangle(const MaxFace& face, const Vector& vFirst, const Vector& vSecond,
                                  const Vector& vThird)
{
    if (m_nGrassInfo == -1)
    {
        m_nGrassInfo = face.m_nSurfaceType;
        m_pTexture = AurTextureGet(g_GrassInfo[m_nGrassInfo].m_szTextureName);
    }
    float fArea = fastmag(cross(vSecond - vFirst, vThird - vSecond)) * 0.5f;
    int nBlades;
    roundToInt(nBlades, fArea * g_GrassInfo[face.m_nSurfaceType].m_fDensity);
    if (nBlades > 0)
    {
        static float triangleCoords[9];
        triangleCoords[0] = vFirst.m_fX;
        triangleCoords[1] = vFirst.m_fY;
        triangleCoords[2] = vFirst.m_fZ;
        triangleCoords[3] = vSecond.m_fX;
        triangleCoords[4] = vSecond.m_fY;
        triangleCoords[5] = vSecond.m_fZ;
        triangleCoords[6] = vThird.m_fX;
        triangleCoords[7] = vThird.m_fY;
        triangleCoords[8] = vThird.m_fZ;
        m_lstTriangles.Add(CAurTriangleListElem(triangleCoords, &face, nBlades));
        m_nTriangles += nBlades;
        if (!(m_nFlags & HAS_BOUNDING_BOX))
        {
            m_vBoundingBoxMinimum = vFirst;
            m_vBoundingBoxMaximum = vFirst;
            m_nFlags |= HAS_BOUNDING_BOX;
        }
        else
        {
            m_vBoundingBoxMinimum = VectorMin(m_vBoundingBoxMinimum, vFirst);
            m_vBoundingBoxMaximum = VectorMax(m_vBoundingBoxMaximum, vFirst);
        }
        m_vBoundingBoxMinimum = VectorMin(m_vBoundingBoxMinimum, vSecond);
        m_vBoundingBoxMaximum = VectorMax(m_vBoundingBoxMaximum, vSecond);
        m_vBoundingBoxMinimum = VectorMin(m_vBoundingBoxMinimum, vThird);
        m_vBoundingBoxMaximum = VectorMax(m_vBoundingBoxMaximum, vThird);
        m_vCenter = (m_vBoundingBoxMinimum + m_vBoundingBoxMaximum) * 0.5f;
    }
}

// PC 0x006111C0
void CAurTriangleBin::FinishGeometry()
{
    m_vCenter = (m_vBoundingBoxMinimum + m_vBoundingBoxMaximum) / 2.0f;
    m_fRadius = magnitude(m_vBoundingBoxMinimum - m_vBoundingBoxMaximum) * 0.5f;
}

// PC 0x00611250
void CAurTriangleBin::DestroyGrassPolys()
{
    if (m_nFlags & GRASS_POLYS_BUILT)
    {
        delete[] m_pVertices;
        m_pVertices = NULL;
        D3DRender::DeletePool(GetVertexPool());
        m_nVertexPool = (unsigned long)-1;
        D3DRender::DeletePool(GetTexturePool());
        m_nTexturePool = (unsigned long)-1;
        m_nFlags &= ~GRASS_POLYS_BUILT;
    }
}

// PC 0x00613730
void CAurTriangleBin::BuildGrassPolys()
{
    if (!(m_nFlags & GRASS_POLYS_BUILT) && m_nTriangles != 0)
    {
        bool bFourComponents = false;
        bool bMultiTexture = false;
        if (m_nFlags & MULTI_TEXTURE)
        {
            bMultiTexture = true;
        }
        else if (m_nFlags & FOUR_COMPONENTS)
        {
            bFourComponents = true;
        }
        m_nVertexSize = sizeof(Vector) + 2 * sizeof(float);
        if (bMultiTexture)
        {
            m_nVertexSize = sizeof(Vector) + 4 * sizeof(float);
        }
        else if (bFourComponents)
        {
            m_nVertexSize = sizeof(Vector) + 3 * sizeof(float);
        }
        CreateArrays();
    }
}

// PC 0x00611660
void CAurTriangleBin::CreateArrays()
{
    int nVertices = m_nTriangles * 3 * 2;
    int nTextureStride = m_nVertexSize - sizeof(Vector);
    int nTextureSize = nVertices * nTextureStride;
    D3DRender::RequestPool(Aurora::POOL_VERTEX, nVertices * sizeof(Vector), AurDirectX::RequestPoolManager::POOL_DYNAMIC | AurDirectX::RequestPoolManager::POOL_COLOR, 0,
                           &m_nVertexPool);
    D3DRender::RequestPool(Aurora::POOL_VERTEX, nTextureSize, AurDirectX::RequestPoolManager::POOL_DYNAMIC | AurDirectX::RequestPoolManager::POOL_COLOR, 0,
                           &m_nTexturePool);
    m_pVertices = new Vector[nVertices];
    if ((nVertices * sizeof(Vector) != 0 && m_nVertexPool == (unsigned long)-1) ||
        (nTextureSize != 0 && m_nTexturePool == (unsigned long)-1) || m_pVertices == NULL)
    {
        delete[] m_pVertices;
        m_pVertices = NULL;
        D3DRender::DeletePool(GetVertexPool());
        m_nVertexPool = (unsigned long)-1;
        D3DRender::DeletePool(GetTexturePool());
        m_nTexturePool = (unsigned long)-1;
        return;
    }

    int nTriangles = m_lstTriangles.m_nCount;
    unsigned char* pTexture = (unsigned char*)D3DRender::LockPool(GetTexturePool(), 0, 0, D3DLOCK_DISCARD);
    Vector vBarycentric;
    Vector vPosition;
    Vector vClumpCenter;
    Vector avTriangle[3];
    Vector vNormal;
    Vector vTangent;
    Vector vLightMap;
    Vector vBitangent;
    MdlNodeAABB* pNode = (MdlNodeAABB*)m_pAABB->m_pMdlNode;
    Vector vCorner0(-AUR_GRASS_QUAD_HALF_WIDTH, 0.0f, 0.0f);
    Vector vCorner1(AUR_GRASS_QUAD_HALF_WIDTH, 0.0f, 0.0f);
    Vector vCorner2(AUR_GRASS_QUAD_HALF_WIDTH, 0.0f, 1.0f);
    Vector vCorner3(-AUR_GRASS_QUAD_HALF_WIDTH, 0.0f, 1.0f);
    Quaternion qOrientation;
    int nVertex = 0;
    for (int nTriangle = 0; nTriangle < nTriangles; nTriangle++)
    {
        int nBlades = m_lstTriangles[nTriangle].m_nBlades;
        if (nBlades == 0)
        {
            continue;
        }
        int nMaterial = m_lstTriangles[nTriangle].m_pFace->m_nSurfaceType;
        if (nMaterial >= g_GrassInfo.m_nCount)
        {
            static bool bWarningShownOnce = false;
            if (!bWarningShownOnce)
            {
                char sBuffer[256];
                sprintf(sBuffer,
                        "A walkmesh face is using grass material %d, but the maximum known material is %d.  Aborting render of the grass.",
                        nMaterial, g_GrassInfo.m_nCount - 1);
                bWarningShownOnce = true;
            }
            continue;
        }
        CAurGrassInfo& info = g_GrassInfo[nMaterial];
        bool bClumped = info.m_fDensity < info.m_fClumpDensity;

        int nClumpSize = info.m_nClumpSize;
        float fClumpRadius = info.m_fClumpRadius;
        avTriangle[0].m_fX = m_lstTriangles[nTriangle].m_afVertices[0];
        avTriangle[0].m_fY = m_lstTriangles[nTriangle].m_afVertices[1];
        avTriangle[0].m_fZ = m_lstTriangles[nTriangle].m_afVertices[2];
        avTriangle[1].m_fX = m_lstTriangles[nTriangle].m_afVertices[3];
        avTriangle[1].m_fY = m_lstTriangles[nTriangle].m_afVertices[4];
        avTriangle[1].m_fZ = m_lstTriangles[nTriangle].m_afVertices[5];
        avTriangle[2].m_fX = m_lstTriangles[nTriangle].m_afVertices[6];
        avTriangle[2].m_fY = m_lstTriangles[nTriangle].m_afVertices[7];
        avTriangle[2].m_fZ = m_lstTriangles[nTriangle].m_afVertices[8];
        if (bClumped)
        {
            vNormal = cross(avTriangle[1] - avTriangle[0], avTriangle[2] - avTriangle[0]);
            vNormal.Normalize();
            vTangent = Orth(vNormal);
            vBitangent = cross(vNormal, vTangent);
        }
        int nSeed;
        roundToInt(nSeed, avTriangle[0].m_fX + avTriangle[1].m_fY + avTriangle[2].m_fZ);
        srand(nSeed);
        float fQuadSize = g_GrassInfo[m_nGrassInfo].m_fQuadSize;
        const MaxFace* pFace = m_lstTriangles[nTriangle].m_pFace;
        bool bNewClump = true;
        for (int nBlade = 0; nBlade < nBlades; nBlade++)
        {
            if (bClumped)
            {
                bNewClump = nBlade % nClumpSize == 0 && (nBlade + nClumpSize / 2 <= nBlades || nBlade == 0);
            }
            if (bNewClump)
            {
                vBarycentric = Vector(RandomFloat(1.0f), RandomFloat(1.0f), RandomFloat(1.0f) + 0.000001f);
                vBarycentric /= vBarycentric.m_fX + vBarycentric.m_fY + vBarycentric.m_fZ;
                vPosition = avTriangle[0] * vBarycentric.m_fX + avTriangle[1] * vBarycentric.m_fY +
                            avTriangle[2] * vBarycentric.m_fZ;
                vClumpCenter = vPosition;
            }
            else
            {
                float fAngle = RandomFloat(2.0f * PI);
                float fCos = (float)cos(fAngle);
                float fSin = (float)sin(fAngle);
                vPosition = (vTangent * fCos + vBitangent * fSin) * fClumpRadius + vClumpCenter;
                vPosition = PutPointInsideTriangle(vPosition, avTriangle, vNormal);
                vBarycentric = GetBarycentrics(vPosition, avTriangle, vNormal, true);
            }
            qOrientation = Quaternion(zaxis, RandomFloat(1.0f) * 2.0f * PI);
            if (GetFlags() & MULTI_TEXTURE)
            {
                RenderVertexT* pLightMap = (RenderVertexT*)pNode->m_lTextureCoordinates.m_pList;
                Vector vLight0(pLightMap[pFace->m_anVertexIndices[0]].u, pLightMap[pFace->m_anVertexIndices[0]].v, 0.0f);
                Vector vLight1(pLightMap[pFace->m_anVertexIndices[1]].u, pLightMap[pFace->m_anVertexIndices[1]].v, 0.0f);
                Vector vLight2(pLightMap[pFace->m_anVertexIndices[2]].u, pLightMap[pFace->m_anVertexIndices[2]].v, 0.0f);
                vLightMap = vLight0 * vBarycentric.m_fX + vLight1 * vBarycentric.m_fY + vLight2 * vBarycentric.m_fZ;
            }
            float fRandom = rand();
            fRandom = (float)(fRandom / 32768.0f);
            int nKind = 0;
            for (int nProbability = 0; nProbability < CAurGrassInfo::NUM_GRASS_PROBABILITIES; nProbability++)
            {
                if (fRandom < g_GrassInfo[m_nGrassInfo].m_afProbability[nProbability])
                {
                    nKind = nProbability;
                    break;
                }
                fRandom -= g_GrassInfo[m_nGrassInfo].m_afProbability[nProbability];
            }
            float fU = nKind % 2 == 1 ? AUR_GRASS_TEXTURE_CELL : 0.0f;
            float fV = nKind / 2 % 2 == 1 ? AUR_GRASS_TEXTURE_CELL : 0.0f;
            CAurGrassInfo& grass = g_GrassInfo[m_nGrassInfo];
            float fVariation = rand() * (1.0f / 32767.0f) - 0.5f;
            float fSize = ((fVariation + fVariation) * grass.m_fSizeVariation + 1.0f) * fQuadSize;

            m_pVertices[nVertex] = qOrientation * vCorner0 * fSize + vPosition;
            float* pCoordinates = (float*)(pTexture + nTextureStride * nVertex);
            pCoordinates[0] = fU;
            pCoordinates[1] = fV;
            if (GetFlags() & MULTI_TEXTURE)
            {
                pCoordinates[2] = vLightMap.m_fX;
                pCoordinates[3] = vLightMap.m_fY;
            }
            else if (GetFlags() & FOUR_COMPONENTS)
            {
                pCoordinates[2] = AUR_GRASS_UNUSED_COORDINATE;
            }
            nVertex++;

            m_pVertices[nVertex] = qOrientation * vCorner1 * fSize + vPosition;
            pCoordinates = (float*)(pTexture + nTextureStride * nVertex);
            pCoordinates[0] = fU + AUR_GRASS_TEXTURE_CELL;
            pCoordinates[1] = fV;
            if (GetFlags() & MULTI_TEXTURE)
            {
                pCoordinates[2] = vLightMap.m_fX;
                pCoordinates[3] = vLightMap.m_fY;
            }
            else if (GetFlags() & FOUR_COMPONENTS)
            {
                pCoordinates[2] = AUR_GRASS_UNUSED_COORDINATE;
            }
            nVertex++;

            m_pVertices[nVertex] = qOrientation * vCorner2 * fSize + vPosition;
            pCoordinates = (float*)(pTexture + nTextureStride * nVertex);
            pCoordinates[0] = fU + AUR_GRASS_TEXTURE_CELL;
            pCoordinates[1] = fV + AUR_GRASS_TEXTURE_CELL;
            if (GetFlags() & MULTI_TEXTURE)
            {
                pCoordinates[2] = vLightMap.m_fX;
                pCoordinates[3] = vLightMap.m_fY;
            }
            else if (GetFlags() & FOUR_COMPONENTS)
            {
                pCoordinates[2] = AUR_GRASS_UNUSED_COORDINATE;
            }
            nVertex++;

            m_pVertices[nVertex] = m_pVertices[nVertex - 3];
            pCoordinates = (float*)(pTexture + nTextureStride * nVertex);
            pCoordinates[0] = fU;
            pCoordinates[1] = fV;
            if (GetFlags() & MULTI_TEXTURE)
            {
                pCoordinates[2] = vLightMap.m_fX;
                pCoordinates[3] = vLightMap.m_fY;
            }
            else if (GetFlags() & FOUR_COMPONENTS)
            {
                pCoordinates[2] = AUR_GRASS_UNUSED_COORDINATE;
            }
            nVertex++;

            m_pVertices[nVertex] = m_pVertices[nVertex - 2];
            pCoordinates = (float*)(pTexture + nTextureStride * nVertex);
            pCoordinates[0] = fU + AUR_GRASS_TEXTURE_CELL;
            pCoordinates[1] = fV + AUR_GRASS_TEXTURE_CELL;
            if (GetFlags() & MULTI_TEXTURE)
            {
                pCoordinates[2] = vLightMap.m_fX;
                pCoordinates[3] = vLightMap.m_fY;
            }
            else if (GetFlags() & FOUR_COMPONENTS)
            {
                pCoordinates[2] = AUR_GRASS_UNUSED_COORDINATE;
            }
            nVertex++;

            m_pVertices[nVertex] = qOrientation * vCorner3 * fSize + vPosition;
            pCoordinates = (float*)(pTexture + nTextureStride * nVertex);
            pCoordinates[0] = fU;
            pCoordinates[1] = fV + AUR_GRASS_TEXTURE_CELL;
            if (GetFlags() & MULTI_TEXTURE)
            {
                pCoordinates[2] = vLightMap.m_fX;
                pCoordinates[3] = vLightMap.m_fY;
            }
            else if (GetFlags() & FOUR_COMPONENTS)
            {
                pCoordinates[2] = AUR_GRASS_UNUSED_COORDINATE;
            }
            nVertex++;
        }
    }
    D3DRender::UnlockPool(GetTexturePool());
    m_nFlags |= GRASS_POLYS_BUILT;
    void* pVertices = D3DRender::LockPool(GetVertexPool(), 0, 0, D3DLOCK_DISCARD);
    memcpy(pVertices, m_pVertices, m_nTriangles * 6 * sizeof(Vector));
    D3DRender::UnlockPool(GetVertexPool());
}

// PC 0x006112A0
void CAurTriangleBin::SetupGrassRender()
{
    D3DRender::SetActiveTexture(1);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
    D3DRender::SetActiveTexture(0);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_GRASS, true, NULL, NULL, NULL, NULL);
    float afColor[4];
    afColor[0] = 0.5f;
    afColor[1] = 0.5f;
    afColor[2] = 0.5f;
    afColor[3] = 1.0f;
    D3DRender::cm_lpd3dDevice->SetPixelShaderConstantF(0, afColor, 1);
    D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_LIGHTMAP_GRASS]->Enable();
    D3DRender::SetUpMatrixConstantsForShaders();
    D3DRender::Disable(Aurora::ENABLE_CULL_FACE);
}

// PC 0x00611370
void CAurTriangleBin::UnSetupGrassRender()
{
    D3DRender::SetActiveTexture(1);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
    AurTextureGetNULL()->Bind();
    D3DRender::SetActiveTexture(0);
    D3DRender::EnablePixelShaders(PIXEL_SHADER_GRASS, false, NULL, NULL, NULL, NULL);
    D3DRender::Enable(Aurora::ENABLE_CULL_FACE);
}

// PC 0x00613780
void CAurTriangleBin::RenderGrassPolys(const Vector& vPosition, Scene* pScene)
{
    if ((m_nFlags & GRASS_POLYS_BUILT) && m_nTriangles != 0)
    {
        CAurGrassInfo& grass = g_GrassInfo[m_nGrassInfo];
        float fNear = grass.m_fNearRadiusSquared;
        float fFar = grass.m_fFarRadiusSquared;
        float fAlpha;
        if (m_fMinDistanceSquared < fNear)
        {
            fAlpha = 1.0f;
        }
        else if (m_fMinDistanceSquared < fFar)
        {
            fAlpha = 1.0f - (m_fMinDistanceSquared - fNear) / (fFar - fNear);
            if (fAlpha <= 0.0f)
            {
                return;
            }
        }
        else
        {
            return;
        }
        if (m_fMinDistanceSquared < m_fNearRadiusSquared)
        {
            UpdateGrassForWind(pScene);
        }
        if (m_nFlags & MULTI_TEXTURE)
        {
            if (m_pAABB->m_pTexture1 != NULL && !m_pAABB->m_pTexture1->IsInvalid())
            {
                int nTextureStride = m_nVertexSize - sizeof(Vector);
                D3DRender::SetVertexShaderConstant(PARAM_MATERIAL_DIFFUSE, 0.0f, 0.0f, 0.0f, fAlpha);
                float afConstant[4];
                afConstant[0] = 0.0f;
                afConstant[1] = 0.0f;
                afConstant[2] = 0.0f;
                afConstant[3] = fAlpha;
                D3DRender::SetPixelShaderConstant(1, afConstant, 1);
                D3DRender::SetActiveTexture(1);
                m_pAABB->m_pTexture1->Bind();
                D3DRender::SetActiveTexture(0);
                m_pTexture->Bind();
                D3DRender::DrawLightmappedGrass(m_nVertexPool, m_nTexturePool, nTextureStride, m_nTriangles);
                countfaces += m_nTriangles;
            }
        }
    }
}

// PC 0x00612B00
void CAurTriangleBin::UpdateGrassForWind(Scene* pScene)
{
    WindManager* pWindManager = pScene->m_pWindManager;
    if ((m_nFlags & GRASS_POLYS_BUILT) && enablegrasswind && currentscene->IsAnimating())
    {
        float fTimeStep = DeltaT < AUR_GRASS_WIND_MAX_TIMESTEP ? DeltaT : AUR_GRASS_WIND_MAX_TIMESTEP;
        fTimeStep = pScene->GetEnvironmentSpeed() * fTimeStep;
        static Vector vSpringDist(0.0f, 0.0f, 0.0f);
        static Vector vForceDirection(0.0f, 0.0f, 0.0f);
        static Vector vGlobalWind(0.0f, 0.0f, 0.0f);
        static Vector vWind(0.0f, 0.0f, 0.0f);
        static Vector vPoint(0.0f, 0.0f, 0.0f);
        static Vector vMiddle(0.0f, 0.0f, 0.0f);
        vGlobalWind = pWindManager->m_vGlobalWind;
        vGlobalWind.m_fZ = 0.0f;
        float fGlobalWind = magnitude(vGlobalWind);
        float fStiffness = g_GrassInfo[m_nGrassInfo].m_fQuadSize;
        float fWindScale = 1.0f;
        if (fGlobalWind > AUR_GRASS_MAX_WIND_MAGNITUDE)
        {
            fWindScale = AUR_GRASS_MAX_WIND_MAGNITUDE / fGlobalWind;
        }
        for (int i = 0; i < m_nTriangles; i++)
        {
            int nVertex = i * 6;
            float fBottomX = m_pVertices[nVertex + 0].m_fX;
            float fBottomY = m_pVertices[nVertex + 0].m_fY;
            vMiddle.m_fZ = m_pVertices[nVertex + 0].m_fZ;
            float fRightX = m_pVertices[nVertex + 1].m_fX;
            float fRightY = m_pVertices[nVertex + 1].m_fY;
            vMiddle.m_fX = (fRightX + fBottomX) * 0.5f;
            vMiddle.m_fY = (fRightY + fBottomY) * 0.5f;
            vWind = pWindManager->GetGlobalWindNoPoint(vMiddle, 1.0f, true);
            vWind *= fWindScale;
            vPoint = pWindManager->GetGlobalPointWind(vMiddle, fTimeStep);
            float fTopX = m_pVertices[nVertex + 5].m_fX;
            float fTopY = m_pVertices[nVertex + 5].m_fY;
            float fHeightSquared = magnitudesqr((m_pVertices[nVertex + 2] + m_pVertices[nVertex + 5]) / 2.0f - vMiddle);
            if (fHeightSquared < 1.0f)
            {
                vWind *= fHeightSquared;
            }
            vSpringDist.m_fX = fBottomX - fTopX;
            vSpringDist.m_fY = fBottomY - fTopY;
            vSpringDist.m_fZ = 0.0f;
            vForceDirection = vSpringDist;
            vForceDirection += vWind;
            vForceDirection += vPoint;
            if (vForceDirection.m_fX != 0.0f || vForceDirection.m_fY != 0.0f || vForceDirection.m_fZ != 0.0f)
            {
                fTopX += vForceDirection.m_fX * fStiffness * fTimeStep;
                fTopY += vForceDirection.m_fY * fStiffness * fTimeStep;
                m_pVertices[nVertex + 5].m_fX = fTopX;
                m_pVertices[nVertex + 5].m_fY = fTopY;
                m_pVertices[nVertex + 2].m_fX = fTopX - fBottomX + fRightX;
                m_pVertices[nVertex + 2].m_fY = fTopY - fBottomY + fRightY;
                m_pVertices[nVertex + 4].m_fX = m_pVertices[nVertex + 2].m_fX;
                m_pVertices[nVertex + 4].m_fY = m_pVertices[nVertex + 2].m_fY;
            }
        }
        void* pVertices = D3DRender::LockPool(GetVertexPool(), 0, 0, D3DLOCK_DISCARD);
        memcpy(pVertices, m_pVertices, m_nTriangles * 6 * sizeof(Vector));
        D3DRender::UnlockPool(m_nVertexPool);
    }
}

// PC 0x00611410
void CAurTriangleBin::SetMinDistanceSquared(float fDistanceSquared)
{
    m_fMinDistanceSquared = fDistanceSquared;
}

char* grassnear(char* sArguments)
{
    float fDistance;

    if (sscanf(sArguments, "%f", &fDistance) > 0)
    {
        CAurTriangleBin::m_fNearRadiusSquared = fDistance * fDistance;
    }
    sprintf(g_sConsoleBuffer, "%f", sqrt(CAurTriangleBin::m_fNearRadiusSquared));
    return g_sConsoleBuffer;
}

char* grassfar(char* sArguments)
{
    float fDistance;

    if (sscanf(sArguments, "%f", &fDistance) > 0)
    {
        CAurTriangleBin::m_fFarRadiusSquared = fDistance * fDistance;
    }
    sprintf(g_sConsoleBuffer, "%f", sqrt(CAurTriangleBin::m_fFarRadiusSquared));
    return g_sConsoleBuffer;
}

char* grassambient(char* sArguments)
{
    float fRed;
    float fGreen;
    float fBlue;
    int i;

    if (sscanf(sArguments, "%f%f%f", &fRed, &fGreen, &fBlue) >= 3)
    {
        for (i = 0; i < g_GrassInfo.m_nCount; i++)
        {
            g_GrassInfo[i].m_vAmbient = Vector(fRed, fGreen, fBlue);
        }
    }
    safestrcpy(g_sConsoleBuffer, "No grass in use.", sizeof(returnvalue));
    for (i = 0; i < g_GrassInfo.m_nCount; i++)
    {
        if (g_GrassInfo[i].m_bInUse)
        {
            sprintf(g_sConsoleBuffer, "%f %f %f", g_GrassInfo[i].m_vAmbient.m_fX,
                    g_GrassInfo[i].m_vAmbient.m_fY, g_GrassInfo[i].m_vAmbient.m_fZ);
            break;
        }
    }
    return g_sConsoleBuffer;
}

char* grassdiffuse(char* sArguments)
{
    float fRed;
    float fGreen;
    float fBlue;
    int i;

    if (sscanf(sArguments, "%f%f%f", &fRed, &fGreen, &fBlue) >= 3)
    {
        for (i = 0; i < g_GrassInfo.m_nCount; i++)
        {
            g_GrassInfo[i].m_vDiffuse = Vector(fRed, fGreen, fBlue);
        }
    }
    safestrcpy(g_sConsoleBuffer, "No grass in use.", sizeof(returnvalue));
    for (i = 0; i < g_GrassInfo.m_nCount; i++)
    {
        if (g_GrassInfo[i].m_bInUse)
        {
            sprintf(g_sConsoleBuffer, "%f %f %f", g_GrassInfo[i].m_vDiffuse.m_fX,
                    g_GrassInfo[i].m_vDiffuse.m_fY, g_GrassInfo[i].m_vDiffuse.m_fZ);
            break;
        }
    }
    return g_sConsoleBuffer;
}

char* grassquadsize(char* sArguments)
{
    float fQuadSize;
    int i;

    if (sscanf(sArguments, "%f", &fQuadSize) > 0)
    {
        for (i = 0; i < g_GrassInfo.m_nCount; i++)
        {
            g_GrassInfo[i].m_fQuadSize = fQuadSize;
        }
        for (i = 0; i < g_binbucket.m_nCount; i++)
        {
            g_binbucket[i]->DestroyGrassPolys();
            g_binbucket[i]->BuildGrassPolys();
        }
    }
    safestrcpy(g_sConsoleBuffer, "No grass in use.", sizeof(returnvalue));
    for (i = 0; i < g_GrassInfo.m_nCount; i++)
    {
        if (g_GrassInfo[i].m_bInUse)
        {
            sprintf(g_sConsoleBuffer, "%f", g_GrassInfo[i].m_fQuadSize);
            break;
        }
    }
    return g_sConsoleBuffer;
}

char* grassprobability(char* sArguments)
{
    float fUpperLeft;
    float fUpperRight;
    float fLowerLeft;
    float fLowerRight;
    int i;

    if (sscanf(sArguments, "%f %f %f %f", &fUpperLeft, &fUpperRight, &fLowerLeft, &fLowerRight) >= 4)
    {
        fUpperLeft = max(fUpperLeft, 0.0f);
        fUpperRight = max(fUpperRight, 0.0f);
        fLowerLeft = max(fLowerLeft, 0.0f);
        fLowerRight = max(fLowerRight, 0.0f);
        for (i = 0; i < g_GrassInfo.m_nCount; i++)
        {
            g_GrassInfo[i].m_afProbability[0] = fUpperLeft;
            g_GrassInfo[i].m_afProbability[1] = fUpperRight;
            g_GrassInfo[i].m_afProbability[2] = fLowerLeft;
            g_GrassInfo[i].m_afProbability[3] = fLowerRight;
        }
        for (i = 0; i < g_binbucket.m_nCount; i++)
        {
            g_binbucket[i]->DestroyGrassPolys();
            g_binbucket[i]->BuildGrassPolys();
        }
    }
    safestrcpy(g_sConsoleBuffer, "No grass in use.", sizeof(returnvalue));
    for (i = 0; i < g_GrassInfo.m_nCount; i++)
    {
        if (g_GrassInfo[i].m_bInUse)
        {
            sprintf(g_sConsoleBuffer, "%f %f %f %f", g_GrassInfo[i].m_afProbability[0],
                    g_GrassInfo[i].m_afProbability[1], g_GrassInfo[i].m_afProbability[2],
                    g_GrassInfo[i].m_afProbability[3]);
            break;
        }
    }
    return g_sConsoleBuffer;
}

// PC 0x00611420
CAurTriangleListElem::CAurTriangleListElem()
{
    m_pFace = NULL;
    m_nBlades = 0;
}

CAurTriangleListElem::CAurTriangleListElem(const float* pfVertices, const MaxFace* pFace, int nBlades)
{
    memcpy(m_afVertices, pfVertices, sizeof(m_afVertices));
    m_pFace = pFace;
    m_nBlades = nBlades;
}

// PC 0x00611430
CAurTriangleListElem::~CAurTriangleListElem()
{
    m_pFace = 0;
    m_nBlades = 0;
}

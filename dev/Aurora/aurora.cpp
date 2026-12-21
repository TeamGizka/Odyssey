#include <windows.h>
#include <stdio.h>
#include <new>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "aurora.h"
#include "aurinternal.h"
#include "aurmodel.h"
#include "aurrenderdx.h"
#include "aurtexman.h"
class CAurTexture;
void AurTextureRelease(CAurTexture* pTexture);
void AurTextureAddRef(CAurTexture* pTexture);
void AurTextureMakeCurrent();
void AurTextureUpdateCurrentFrame();
bool PostProcessedNormalsEqual(const Vector& vFirst, const Vector& vSecond);
bool PostProcessedVertexAlphasEqual(const float& fFirst, const float& fSecond);

float memoryfree = 0.0f;
float CAurRenderOptions::m_fAccumulationRatio = 0.75f;

bool* g_rgbFaceMaterialsTable = 0;
static int s_nFaceMaterials = 0;
int g_nDefaultFaceMaterial = 0x40000000;
bool g_bGobLODEnabled = true;

enum { AUR_DELAY_FREE_FRAMES = 2 };
static int s_nDelayFreeFrame;
static List<CAurTexture*> s_lstDelayFreedTextures[AUR_DELAY_FREE_FRAMES];

// PC 0x005D4A50
CAurInternal* NewCAurora()
{
    return CAurInternal::NewCAuroraInstance();
}
// PC 0x005D4A60
void AurMakeCurrent()
{
    MEMORYSTATUS cStatus;
    GlobalMemoryStatus(&cStatus);
    memoryfree = cStatus.dwAvailPhys / 1024.0f;
    AurTextureMakeCurrent();
}
// PC 0x005D4AA0
CAurPathInfo::CAurPathInfo()
{
    m_pfCoordinates = 0;
    m_nCoordinates = 0;
}
// PC 0x005D4AC0
void AurInitExtensions()
{
    D3DRender::InitExtensions();
}
// PC 0x005D4AD0
const char* AurGetVersionStringOfAurIOVersion(int nVersion)
{
    const char* sVersion;
    switch (nVersion)
    {
    case 3:
        sVersion = "JE0027";
        break;
    case 4:
        sVersion = "JE0028";
        break;
    case 5:
        sVersion = "JE0029";
        break;
    case 6:
        sVersion = "JE0030";
        break;
    case 7:
        sVersion = "JE0031";
        break;
    default:
        sVersion = "INVALID";
        break;
    }
    return sVersion;
}
// PC 0x005D4B20
void AurEnableSpeedBlur()
{
    D3DRender::EnableSpeedBlur();
}
// PC 0x005D4B30
void AurDisableSpeedBlur()
{
    D3DRender::m_bSpeedBlurEnabled = false;
}
// PC 0x005D4B40
void AurEnableSaturation()
{
    D3DRender::m_bSaturationEnabled = true;
}
// PC 0x005D4B50
void AurDisableSaturation()
{
    D3DRender::m_bSaturationEnabled = false;
}
// PC 0x005D4B60
void AurEnableScanNoise()
{
    D3DRender::m_bScanNoiseEnabled = true;
}
// PC 0x005D4B70
void AurDisableScanNoise()
{
    D3DRender::m_bScanNoiseEnabled = false;
}
// PC 0x005D4B80
void AurSetSaturationParams(const Vector& vColor, float fSaturation)
{
    D3DRender::SetSaturationParams(vColor, fSaturation);
}
// PC 0x005D4B90
void AurGetSaturationParams(Vector* pColor, float* pfSaturation)
{
    D3DRender::GetSaturationParams(pColor, pfSaturation);
}
// PC 0x005D4BA0
void AurSetSaturationParams(const Vector& vColor, float fSaturation,
                            const Vector& vSecondColor, float fSecondSaturation)
{
    D3DRender::SetSaturationParams(vColor, fSaturation, vSecondColor, fSecondSaturation);
}
// PC 0x005D4BB0
void AurEnableDepthOfField(bool bEnable)
{
    D3DRender::m_bDepthOfFieldEnabled = bEnable;
}
// PC 0x005D4BC0
bool AurIsDepthOfFieldEnabled()
{
    return D3DRender::m_bDepthOfFieldEnabled;
}
// PC 0x005D4BD0
void AurSetDepthOfField(float fNear, float fFar)
{
    D3DRender::SetDepthOfField(fNear, fFar);
}
// PC 0x005D4BE0
void AurSetDepthOfFieldFuzzyness(int nFuzzyness)
{
    D3DRender::SetDepthOfFieldFuzzyness(nFuzzyness);
}
// PC 0x005D4BF0
void CAurRenderOptions::SetAccumulationRatio(float fRatio)
{
    m_fAccumulationRatio = fRatio;
}
// PC 0x005D4C00
float CAurRenderOptions::GetAccumulationRatio()
{
    return m_fAccumulationRatio;
}
// PC 0x005D4C10
void CAurRenderOptions::SetPixelFlareThreshhold(float fRed, float fGreen, float fBlue, float fAlpha)
{
    D3DRender::SetPixelFlareThreshhold(fRed, fGreen, fBlue, fAlpha);
}
// PC 0x005D4C20
void CAurRenderOptions::GetPixelFlareThreshhold(float* pfRed, float* pfGreen, float* pfBlue, float* pfAlpha)
{
    D3DRender::GetPixelFlareThreshhold(pfRed, pfGreen, pfBlue, pfAlpha);
}
// PC 0x005D4C30
VertexData::VertexData(const Vector& vPosition, const Vector& vNormal, const Vector* pTexture0,
                       const Vector* pTexture1, const Vector* pTexture2, const Vector* pTexture3,
                       const Vector* pColor, const float* pfAlpha)
{
    m_nTextureFlags = 0;
    m_vColor = Vector(1.0f, 1.0f, 1.0f);
    m_vPosition = vPosition;
    m_vNormal = vNormal;
    if (pTexture0 != 0)
    {
        m_vTexture0 = *pTexture0;
        m_nTextureFlags = 1;
    }
    if (pTexture1 != 0)
    {
        m_vTexture1 = *pTexture1;
        m_nTextureFlags |= 2;
    }
    if (pTexture2 != 0)
    {
        m_vTexture2 = *pTexture2;
        m_nTextureFlags |= 4;
    }
    if (pTexture3 != 0)
    {
        m_vTexture3 = *pTexture3;
        m_nTextureFlags |= 8;
    }
    if (pColor != 0)
    {
        m_vColor = *pColor;
    }
    if (pfAlpha != 0)
    {
        m_fAlpha = *pfAlpha;
    }
    else
    {
        m_fAlpha = 0.0f;
    }
}
// PC 0x005D4D80
bool VertexData::operator==(const VertexData& other)
{
    if (PostProcessedNormalsEqual(other.m_vPosition, m_vPosition) &&
           PostProcessedNormalsEqual(other.m_vTexture0, m_vTexture0) &&
           PostProcessedNormalsEqual(other.m_vTexture1, m_vTexture1) &&
           PostProcessedNormalsEqual(other.m_vTexture2, m_vTexture2) &&
           PostProcessedNormalsEqual(other.m_vTexture3, m_vTexture3) &&
           PostProcessedNormalsEqual(other.m_vNormal, m_vNormal) &&
           PostProcessedNormalsEqual(other.m_vColor, m_vColor) &&
           PostProcessedVertexAlphasEqual(other.m_fAlpha, m_fAlpha))
    {
        return true;
    }
    return false;
}
// PC 0x005D4E40
void AurSetGamma(float fGamma)
{
    D3DRender::SetGamma(fGamma);
}
// PC 0x005D4E50
float AurGetGamma()
{
    return D3DRender::GetGamma();
}
// PC 0x005D4E60
void AurSetFaceMaterials(int nCount, int nDefault, bool* pbWalkable, bool* pbHitCheck,
                         bool* pbCamera, bool* pbGrass, bool* pbFootsteps)
{
    delete[] g_rgbFaceMaterialsTable;
    g_rgbFaceMaterialsTable = new bool[nCount * AURORA_FACE_MATERIAL_PROPERTIES];
    s_nFaceMaterials = nCount;
    for (int i = 0; i < nCount; i++)
    {
        bool bWalkable = pbWalkable ? pbWalkable[i] : true;
        bool bHitCheck = pbHitCheck ? pbHitCheck[i] : true;
        bool bCamera = pbCamera ? pbCamera[i] : true;
        bool bGrass = pbGrass ? pbGrass[i] : false;
        bool bFootsteps = pbFootsteps ? pbFootsteps[i] : false;
        g_rgbFaceMaterialsTable[i * AURORA_FACE_MATERIAL_PROPERTIES + AURORA_FACE_MATERIAL_WALKABLE] = bWalkable;
        g_rgbFaceMaterialsTable[i * AURORA_FACE_MATERIAL_PROPERTIES + AURORA_FACE_MATERIAL_HITCHECK] = bHitCheck;
        g_rgbFaceMaterialsTable[i * AURORA_FACE_MATERIAL_PROPERTIES + AURORA_FACE_MATERIAL_CAMERA] = bCamera;
        g_rgbFaceMaterialsTable[i * AURORA_FACE_MATERIAL_PROPERTIES + AURORA_FACE_MATERIAL_GRASS] = bGrass;
        g_rgbFaceMaterialsTable[i * AURORA_FACE_MATERIAL_PROPERTIES + AURORA_FACE_MATERIAL_FOOTSTEPS] = bFootsteps;
    }
    g_nDefaultFaceMaterial = nDefault;
}
// PC 0x005D4FB0
bool AurGetFaceMaterialFlag(int nMaterial, AuroraFaceMaterialProperty nProperty)
{
    if (g_rgbFaceMaterialsTable != 0 && nMaterial >= 0 && s_nFaceMaterials > nMaterial)
    {
        return g_rgbFaceMaterialsTable[nMaterial * AURORA_FACE_MATERIAL_PROPERTIES + nProperty];
    }
    return false;
}
// PC 0x005D4FE0
void AurSetGobLODEnabled(bool bEnabled)
{
    g_bGobLODEnabled = bEnabled;
}
// PC 0x005D4FF0
bool AurGetGobLODEnabled()
{
    return g_bGobLODEnabled;
}
// PC 0x005D5000
void safestrcpy(char* sDest, const char* sSource, int nSize)
{
    if (nSize > 0)
    {
        strncpy(sDest, sSource, nSize);
        sDest[nSize - 1] = 0;
    }
}
// PC 0x005D5030
void safesprintf(char* sDest, int nSize, const char* sFormat, ...)
{
    va_list args;
    va_start(args, sFormat);
    if (nSize > 0)
    {
        _vsnprintf(sDest, nSize, sFormat, args);
        sDest[nSize - 1] = 0;
    }
}
// PC 0x005D5060
void AurDumpDelayFreedTexture(char* sName)
{
    for (int nFrame = 0; nFrame < AUR_DELAY_FREE_FRAMES; nFrame++)
    {
        for (int i = s_lstDelayFreedTextures[nFrame].m_nCount - 1; i >= 0; i--)
        {
            if (_stricmp(sName, s_lstDelayFreedTextures[nFrame][i]->GetName()) == 0)
            {
                AurTextureRelease(s_lstDelayFreedTextures[nFrame][i]);
                s_lstDelayFreedTextures[nFrame].DelIndex(i);
            }
        }
    }
}
// PC 0x005D50D0
void AurAddTextureToDelayFree(CAurTexture* pTexture)
{
    AurTextureAddRef(pTexture);
    s_lstDelayFreedTextures[s_nDelayFreeFrame].Add(pTexture);
}
// PC 0x005D5120
void AurUpdateDelayFreedTextures()
{
    int nFrame = 1 - s_nDelayFreeFrame;
    int nCount = s_lstDelayFreedTextures[nFrame].m_nCount;
    for (int i = 0; i < nCount; i++)
    {
        AurTextureRelease(s_lstDelayFreedTextures[nFrame][i]);
    }
    s_lstDelayFreedTextures[nFrame].SetSize(0);
    s_nDelayFreeFrame = nFrame;
}
// PC 0x005D51D0
void AurDumpAllDelayFreedTextures()
{
    for (int nFrame = 0; nFrame < AUR_DELAY_FREE_FRAMES; nFrame++)
    {
        List<CAurTexture*>& lstTextures = s_lstDelayFreedTextures[nFrame];
        int nCount = lstTextures.m_nCount;
        for (int i = 0; i < nCount; i++)
        {
            AurTextureRelease(lstTextures[i]);
        }
        lstTextures.SetSize(0);
    }
}
// PC 0x005D5250
void AurIncrementGlobalFrameCounter()
{
    AurTextureUpdateCurrentFrame();
    AurUpdateDelayFreedTextures();
}

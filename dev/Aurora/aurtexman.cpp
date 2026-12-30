#include "aurora.h"
#include "aurtexcontrol.h"
#include "aurtexman.h"
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <windows.h>
#include "aurimage.h"
#include "aurparse.h"
#include "aurrenderdx.h"
#include "aurcamera.h"
#include "aurscene.h"
#include "aurinternal.h"
char* firstword(char* sMessage);
int Parse(char* sText, int& nValue);
int Parse(char* sValue, float& fValue);
void Parse(char* sValue, char* sDest);
void Parse(char* sText, short& nValue);
int Parse(char* sValue, bool& bValue);
int Parse(char* sText, Vector& vValue);
int AurCubeMapAvailable();
void* AurResGet(char* sName, char* sType, int* pnSize, bool bCopy);
void AurResFree(void* pRes, int nSize);
unsigned char* AurResGetDataBytes(unsigned long nSize, void* pRes);
void AurResFreeDataBytes(void* pRes, unsigned char* pData);
void AurUpdateDelayFreedTextures();
void AurFreeFont();
void AurInitFont();

#define TEXTURE_HASH_PRIME 65101

//
//
//
//
//

//
//
//
//
//
//

//
//
//
//
//
//

//
//
//
//
//
#define TEXTURE_DXT_ALIGNMENT 128
#define BUMP_TYPE_NONE              0
#define BUMP_TYPE_BUMPMAP           1
#define BUMP_TYPE_NORMALMAP         2

extern int initialized;
extern int skippauseplaneforscreenshot;
extern int visualizepass6;
extern int enableshadowblur;

void SetClearColor(float fRed, float fGreen, float fBlue, float fAlpha);
float g_fDynamicMemoryRatio = 0.5f;
int maxtexmem = 16 * 1024 * 1024;
float memcheckratio = 0.8f;
float maxtimeformemoryoverflow = 50.0f;
bool g_bModeIsDynamic = true;
CAurTextureBasic* CAurTextureBasic::cm_pNullTexture = NULL;
bool CAurTextureBasic::m_bLowEndEnvMapEnabled = false;
bool g_bIsSuspended = false;
int usedtexturememory = 0;
int useddynamictexturememory = 0;
int usedstatictexturememory = 0;
int usedlightmapmemory = 0;
int usedcomptexmemory = 0;
int usedcubemapmemory = 0;
int usedbumpmapmemory = 0;

static unsigned char* NoProcessedRaster(char* sName, int* pnWidth, int* pnHeight, char* pnEncoding, int* pnCompressedSize,
                                        int* pnDataSize, int* pnTXISize, int* pnTextureType, float* pfAlphaBlending,
                                        float* pfBumpMapScale, char* pnMipMapCount)
{
    return NULL;
}

static int NoProcessedRasterHeader(char* sName, int* pnWidth, int* pnHeight, char* pnEncoding, int* pnDataSize,
                                   int* pnTextureType, float* pfAlphaBlending, float* pfBumpMapScale, char* pnMipMapCount)
{
    return 0;
}

// The readers of a texture, set by the game
extern "C"
{
unsigned char* (*AurGetRaster)(char*, int*, int*, int*) = ImageRead;
int (*AurGetRasterHeader)(char*, int*, int*, int*) = ImageReadHeader;
unsigned char* (*AurGetProcessedRaster)(char*, int*, int*, char*, int*, int*, int*, int*, float*, float*, char*) = NoProcessedRaster;
int (*AurGetProcessedRasterHeader)(char*, int*, int*, char*, int*, int*, float*, float*, char*) = NoProcessedRasterHeader;
}

int texcurrentframe = 0;
extern "C" void (*AurReleaseRaster)(void*, int, int, bool, bool, bool) = 0;
int countbinds = 0;
int countbasictextures = 0;
BOOL disablemipmapsonincomingtextures = FALSE;
int texturecount = 0;
int g_DeleteBasicTextures = 0;
int currentoverflow = 0;
bool bCareAboutLum = true;
TEXTUREMEMORYSTATS g_staticTMS;
TEXTUREMEMORYSTATS g_dynamicTMS;

static void SwapTextures(CAurTextureBasic*& pFirst, CAurTextureBasic*& pSecond)
{
    CAurTextureBasic* pTemp = pFirst;
    pFirst = pSecond;
    pSecond = pTemp;
}

// INFERRED: from the K2 library's text and the Android library (0x32d1f0)
void AurTextureSetDynamicMemoryRatio(float fRatio)
{
    g_fDynamicMemoryRatio = fRatio;
}

void AurDebugPrintTextures()
{
    char sLine[128];
    OutputDebugStringA("\n*** New Texture List ***");
    OutputDebugStringA("\n--- Ordered Textures ---");
    for (int i = 0; i < CAurTextureBasic::m_OrderedTextureList.GetSize(); i++)
    {
        sprintf(sLine, "\nIndex:%d  Name:%s", i, CAurTextureBasic::m_OrderedTextureList[i]->GetName());
        OutputDebugStringA(sLine);
    }
    OutputDebugStringA("\n*** End of Texture List ***");
}

int texturecmp(const void* pFirst, const void* pSecond)
{
    if ((*(CAurTextureBasic**)pSecond)->m_fAlphaMean > (*(CAurTextureBasic**)pFirst)->m_fAlphaMean)
        return 1;
    return -1;
}

void SwapTex(void* pFirst, void* pSecond)
{
    CAurTextureBasic* pTemp = *(CAurTextureBasic**)pFirst;
    *(CAurTextureBasic**)pFirst = *(CAurTextureBasic**)pSecond;
    *(CAurTextureBasic**)pSecond = pTemp;
}

void InsertionSort(void* pBase, unsigned int nCount, unsigned int nSize, int (*pfnCompare)(const void*, const void*))
{
    char* pLast = (char*)pBase;
    for (int i = 1; i < (int)nCount; i++, pLast += nSize)
    {
        char* pItem = pLast;
        for (int j = i; j > 0; j--)
        {
            if (pfnCompare(pItem + nSize, pItem) >= 0)
                break;
            SwapTex(pItem + nSize, pItem);
            pItem -= nSize;
        }
    }
}

// PC 0x00598D90
void InsertionSortTexture(CAurTextureBasic** ppTextures, int nCount)
{
    for (int i = 1; i < nCount; i++)
    {
        CAurTextureBasic* pTexture = ppTextures[i];
        int j = i - 1;
        while (pTexture->m_fAlphaMean > ppTextures[j]->m_fAlphaMean)
        {
            SwapTextures(ppTextures[j + 1], ppTextures[j]);
            if (--j < 0)
            {
                break;
            }
        }
    }
}
// PC 0x00598E00
unsigned char* AurGetImageWrapper(char* sFileName, int* pnWidth, int* pnHeight, int* pnBPP,
                       int* pnCompressedSize, int* pnDataSize, int* pnTxiSize, int* pnMipMaps,
                       Aurora::AuroraTextureFormats* pFormat, float* pfAlphaMean, float* pfByteMean,
                       bool* pbProcessed, short* pnNumMipMaps, BOOL bAllowCompression)
{
    char nNumMipMaps;
    char nBPP;
    unsigned char* pImage;
    *pnCompressedSize = 0;
    *pnDataSize = 0;
    pImage = AurGetProcessedRaster(sFileName, pnWidth, pnHeight, &nBPP, pnCompressedSize,
                                    pnDataSize, pnTxiSize, pnMipMaps, pfAlphaMean, pfByteMean, &nNumMipMaps);
    if (pImage != NULL)
    {
        *pnBPP = nBPP;
        *pnNumMipMaps = nNumMipMaps;
        *pbProcessed = true;
        if (*pnCompressedSize != 0)
        {
            switch (*pnBPP)
            {
            case 3:
                *pFormat = Aurora::TEXTURE_FORMAT_DXT1;
                break;
            case 4:
                *pFormat = Aurora::TEXTURE_FORMAT_DXT5;
                break;
            }
        }
        else
        {
            switch (*pnBPP)
            {
            case 1:
                *pFormat = Aurora::TEXTURE_FORMAT_LUMINANCE;
                break;
            case 3:
                *pFormat = Aurora::TEXTURE_FORMAT_RGB;
                break;
            case 4:
                *pFormat = Aurora::TEXTURE_FORMAT_RGBA;
                break;
            }
        }
        return pImage;
    }
    pImage = AurGetRaster(sFileName, pnWidth, pnHeight, pnBPP);
    if (pImage != NULL)
    {
        switch (*pnBPP)
        {
        case 1:
            *pFormat = Aurora::TEXTURE_FORMAT_LUMINANCE;
            break;
        case 3:
            *pFormat = Aurora::TEXTURE_FORMAT_RGB;
            break;
        case 4:
            *pFormat = Aurora::TEXTURE_FORMAT_RGBA;
            break;
        }
        *pnDataSize = *pnBPP * *pnHeight * *pnWidth;
    }
    return pImage;
}

int AurGetImageHeaderWrapper(char* sFileName, int* pnWidth, int* pnHeight, int* pnBPP, int* pnCompressedSize,
                             Aurora::AuroraTextureFormats* pFormat, float* pfAlphaMean, float* pfByteMean,
                             BOOL bAllowCompression)
{
    char nNumMipMaps;
    char nBPP;
    int nTxiSize;
    *pnCompressedSize = 0;
    int nResult = AurGetProcessedRasterHeader(sFileName, pnWidth, pnHeight, &nBPP, pnCompressedSize,
                                              &nTxiSize, pfAlphaMean, pfByteMean, &nNumMipMaps);
    *pnBPP = nBPP;
    if (nResult == 0)
        nResult = AurGetRasterHeader(sFileName, pnWidth, pnHeight, pnBPP);
    return nResult;
}

// PC 0x00598F70
void AurTextureBindTID(unsigned int nTextureID, bool bCubeMap)
{
    if (bCubeMap && AurCubeMapAvailable())
    {
        D3DRender::Enable(Aurora::ENABLE_TEXTURE_CUBE_MAP);
        D3DRender::BindTexture(Aurora::ENABLE_TEXTURE_CUBE_MAP, nTextureID);
        countbinds++;
    }
    else
    {
        D3DRender::Disable(Aurora::ENABLE_TEXTURE_CUBE_MAP);
        D3DRender::BindTexture(Aurora::ENABLE_TEXTURE_2D, nTextureID);
        countbinds++;
    }
}

// PC 0x0059A3B0
inline void D3DRender::DeleteTextures(unsigned int nCount, const unsigned int* pTextures)
{
    for (unsigned int i = 0; i < nCount; i++)
    {
        IDirect3DBaseTexture9* pTexture = cm_listTextureList[pTextures[i]];
        cm_listTextureList[pTextures[i]] = NULL;
        if (pTexture != NULL)
        {
            for (int nStage = 0; nStage < 4; nStage++)
            {
                IDirect3DBaseTexture9* pBound = 0;
                cm_lpd3dDevice->GetTexture(nStage, &pBound);
                if (pBound != NULL)
                {
                    if (pBound == pTexture)
                    {
                        cm_lpd3dDevice->SetTexture(nStage, NULL);
                        cm_nD3DCurrentTID[nStage] = 0;
                    }
                    pBound->Release();
                }
            }
            pTexture->Release();
        }
        if (cm_listTextureInfo[pTextures[i]] != NULL)
        {
            delete cm_listTextureInfo[pTextures[i]];
            cm_listTextureInfo[pTextures[i]] = NULL;
        }
    }
}

// PC 0x0059AD80
inline void D3DRender::GenTextures(unsigned int nCount, unsigned int* pTextures)
{
    for (unsigned int i = 0; i < nCount; i++)
    {
        int nTexture;
        for (nTexture = 1; nTexture < cm_listTextureInfo.GetSize(); nTexture++)
        {
            if (cm_listTextureInfo[nTexture] == NULL)
            {
                pTextures[i] = nTexture;
                cm_listTextureInfo[nTexture] = new TextureInfo;
                break;
            }
        }
        if (nTexture == cm_listTextureInfo.GetSize())
        {
            cm_listTextureInfo.Add(new TextureInfo);
            cm_listTextureList.Add(NULL);
            pTextures[i] = nTexture;
        }
    }
}

int maxtexid;

List<CAurTextureBasic*> CAurTextureBasic::m_OrderedTextureList;
List<CAurTextureBasic*> CAurTextureBasic::m_StaticTextureList;
List<CAurTextureBasic*> CAurTextureBasic::m_DynamicTextureList;
Vector CAurTextureBasic::m_vLowEndEnvMapColor;

List<CAurTextureBasic*> RefreshTextures;

// PC 0x0059AF00
void CAurTextureBasic::SetIsEnvironmentMapped(bool bMapped)
{
    if (!IsNull())
    {
        m_bEnvMapped = bMapped;
        if (bMapped)
        {
            RefreshTextures.AddUnique(this);
        }
    }
}

// PC 0x00599040
void CAurTextureBasic::SetAlphaMean(float fMean)
{
    if (!IsNull())
    {
        m_fAlphaMean = fMean;
    }
}

float CAurTextureBasic::GetAlphaMean() const
{
    return m_fAlphaMean;
}
// PC 0x00599060
void CAurTextureBasic::SetByteMean(float fMean)
{
    if (!IsNull())
    {
        m_fByteMean = fMean;
    }
}
// PC 0x00599080
float CAurTextureBasic::GetByteMean() const
{
    return m_fByteMean;
}
// PC 0x00599090
void CAurTextureBasic::SetBumpyShinyStyle(int nStyle)
{
    if (!IsNull())
    {
        m_nBumpyShinyStyle = nStyle;
    }
}

int CAurTextureBasic::GetBumpyShinyStyle() const
{
    return m_nBumpyShinyStyle;
}
// PC 0x005990B0
bool CAurTextureBasic::IsBumpMap() const
{
    return m_nBumpType == BUMP_TYPE_BUMPMAP;
}
// PC 0x005990C0
bool CAurTextureBasic::IsCubeMap() const
{
    return m_bCubeMap;
}
// PC 0x005990D0
bool CAurTextureBasic::IsDiffuseBumpMap() const
{
    return IsBumpMap() && m_bDiffuseBumpMap;
}
// PC 0x005990F0
bool CAurTextureBasic::IsEnvironmentMapped() const
{
    return m_bEnvMapped;
}
// PC 0x00599100
unsigned char CAurTextureBasic::IsFullyLoaded() const
{
    return m_bFullyLoaded;
}
// PC 0x00599110
unsigned char CAurTextureBasic::IsInvalid() const
{
    if (IsNull())
    {
        return 0;
    }
    return m_bInvalid;
}
// PC 0x00599130
bool CAurTextureBasic::IsNormalMap() const
{
    return m_nBumpType == BUMP_TYPE_NORMALMAP;
}
// PC 0x00599140
bool CAurTextureBasic::IsNull() const
{
    return this == cm_pNullTexture;
}
// PC 0x00599150
bool CAurTextureBasic::IsProcessed() const
{
    return m_bProcessed;
}
// PC 0x00599160
bool CAurTextureBasic::IsSpecularBumpMap() const
{
    return IsBumpMap() && m_bSpecularBumpMap;
}
// PC 0x00599180
bool CAurTextureBasic::IsAlphaMap() const
{
    return m_nTextureFormat == Aurora::TEXTURE_FORMAT_LUMINANCE ? true : false;
}
// PC 0x00599190
TXILoadedState CAurTextureBasic::IsTxiLoaded() const
{
    return m_nTxiLoaded;
}
// PC 0x005991A0
void CAurTextureBasic::SetTxiLoaded(TXILoadedState nState)
{
    if (!IsNull())
    {
        m_nTxiLoaded = nState;
    }
}

char* CAurTextureBasic::GetTxiData()
{
    return m_pTxiData;
}
// PC 0x005991C0
void CAurTextureBasic::SetTxiData(unsigned char* pData, int nSize)
{
    if (!IsNull() && pData != NULL && nSize > 0)
    {
        if (m_pTxiData != NULL)
        {
            delete[] m_pTxiData;
            m_pTxiData = NULL;
        }
        m_pTxiData = new char[nSize + 1];
        memcpy(m_pTxiData, pData, nSize);
        m_pTxiData[nSize] = 0;
        m_nTxiSize = nSize;
    }
}
// PC 0x00599230
int CAurTextureBasic::GetTxiSize() const
{
    return m_nTxiSize;
}
// PC 0x00599240
Vector CAurTextureBasic::GetSpecularColor() const
{
    return m_vSpecularColor;
}
// PC 0x00599260
float CAurTextureBasic::GetBumpIntensity() const
{
    return m_fBumpIntensity;
}
// PC 0x00599270
float CAurTextureBasic::GetSpecularBumpIntensity() const
{
    if (IsSpecularBumpMap())
    {
        return m_fSpecularBumpIntensity;
    }
    return 0.0f;
}
// PC 0x00599290
float CAurTextureBasic::GetDiffuseBumpIntensity() const
{
    if (IsDiffuseBumpMap())
    {
        return m_fDiffuseBumpIntensity;
    }
    return 0.0f;
}

CAurFontInfo* CAurTextureBasic::GetFontInfo()
{
    return m_pFontInfo;
}

char* CAurTextureBasic::GetName() const
{
    return (char*)m_sName;
}
// PC 0x005992B0
int CAurTextureBasic::GetFileRange() const
{
    return m_nFileRange;
}
// PC 0x005992C0
int CAurTextureBasic::GetWidth() const
{
    return m_nWidth;
}
// PC 0x005992D0
int CAurTextureBasic::GetHeight() const
{
    return m_nHeight;
}
// PC 0x005992E0
int CAurTextureBasic::GetBPP() const
{
    return m_nBPP;
}
// PC 0x005992F0
int CAurTextureBasic::GetNumMipMaps() const
{
    return m_nNumMipMaps;
}
// PC 0x00599300
int CAurTextureBasic::GetNumX() const
{
    return m_nNumX;
}
// PC 0x00599310
int CAurTextureBasic::GetNumY() const
{
    return m_nNumY;
}
// PC 0x00599320
unsigned char CAurTextureBasic::GetMipMap() const
{
    return m_bMipMap;
}
// PC 0x00599330
int CAurTextureBasic::GetFilter() const
{
    return m_nFilter;
}
// PC 0x00599340
unsigned char CAurTextureBasic::GetMapTexelsToPixels() const
{
    return m_bMapTexelsToPixels;
}
// PC 0x00599350
int CAurTextureBasic::GetClamp() const
{
    return m_nClamp;
}
// PC 0x00599360
float CAurTextureBasic::GetBumpMapScaling() const
{
    return m_fBumpMapScaling;
}
// PC 0x00599370
float CAurTextureBasic::GetEnvMapAlpha() const
{
    return m_fEnvMapAlpha;
}
// PC 0x00599380
int CAurTextureBasic::GetCompressedSize() const
{
    if (m_bCompressed)
    {
        return m_nCompressedSize;
    }
    return 0;
}
// PC 0x00599390
Aurora::AuroraTextureFormats CAurTextureBasic::GetCompressionFormat() const
{
    if (m_bCompressed)
    {
        return m_nTextureFormat;
    }
    return Aurora::TEXTURE_FORMAT_DXT1;
}

// PC 0x005993A0
int CAurTextureBasic::GetTextureFormat()
{
    if (!m_bCompressed && m_nTextureFormat == Aurora::TEXTURE_FORMAT_DXT1)
    {
        Aurora::AuroraTextureFormats nFormat;
        if (m_nBPP == 4)
            nFormat = Aurora::TEXTURE_FORMAT_RGBA;
        else if (m_nBPP == 3)
            nFormat = Aurora::TEXTURE_FORMAT_RGB;
        else
            nFormat = m_nBPP == 2 ? Aurora::TEXTURE_FORMAT_LUMINANCE_ALPHA : Aurora::TEXTURE_FORMAT_LUMINANCE;
        m_nTextureFormat = nFormat;
    }
    return m_nTextureFormat;
}

// PC 0x005993E0
void CAurTextureBasic::SetTextureFormat(Aurora::AuroraTextureFormats nFormat)
{
    if (!IsNull() && !m_bCompressed)
    {
        m_nTextureFormat = nFormat;
    }
}
// PC 0x00599400
int CAurTextureBasic::GetTIDIndex() const
{
    for (int i = 0; i < m_nNumX * m_nNumY; i++)
    {
        if (m_pTextureIDs[i] == m_nTextureID)
        {
            return i;
        }
    }
    return 0;
}
// PC 0x00599440
void CAurTextureBasic::SetTIDIndex(int nIndex)
{
    if (!IsNull())
    {
        m_nTextureID = m_pTextureIDs[nIndex];
    }
}
// PC 0x00599460
void CAurTextureBasic::Bind()
{
    if (IsNull())
    {
        AurTextureBindTID(0, false);
    }
    else if (m_nTextureID == 0 || m_nTextureID != D3DRender::GetCurrentTID())
    {
        AurTextureBindTID(m_nTextureID, m_bCubeMap);
        if (m_pController != NULL)
        {
            m_pController->Control();
        }
        m_bControllerDirty = true;
    }
}
// PC 0x00599500
short AurTextureCalculateHashID(const char* sName)
{
    int nLength = strlen(sName);
    int nHash;
    int i;

    if (nLength == 0)
    {
        return 0;
    }
    nHash = 1;
    for (i = 0; i < nLength; i++)
    {
        nHash = nHash * tolower(sName[i]) % TEXTURE_HASH_PRIME;
    }
    return (short)nHash;
}

BOOL TexturesMatch(const char* sFirst, const char* sSecond)
{
    return stricmp(sFirst, sSecond) == 0;
}

// PC 0x0059A480
CAurTextureBasic* BinaryFindTexture(const char* sName)
{
    int nLow = 0;
    int nHigh = CAurTextureBasic::m_OrderedTextureList.GetSize() - 1;
    int nHash = (unsigned short)AurTextureCalculateHashID(sName);
    int nMiddle;
    int i;

    while (nHigh >= nLow)
    {
        nMiddle = (nLow + nHigh) / 2;
        int nOrder = CAurTextureBasic::m_OrderedTextureList[nMiddle]->m_nHashID;
        if (nHash == nOrder)
        {
            for (i = nMiddle; i >= nLow; i--)
            {
                CAurTextureBasic* pTexture = CAurTextureBasic::m_OrderedTextureList[i];
                if (pTexture->m_nHashID != nHash)
                {
                    break;
                }
                if (stricmp(sName, pTexture->m_sName) == 0)
                {
                    return pTexture;
                }
            }
            i = nMiddle + 1;
            if (i <= nHigh)
            {
                do
                {
                    CAurTextureBasic* pTexture = CAurTextureBasic::m_OrderedTextureList[i];
                    if (pTexture->m_nHashID != nHash)
                    {
                        break;
                    }
                    if (stricmp(sName, pTexture->m_sName) == 0)
                    {
                        return pTexture;
                    }
                    i++;
                } while (i <= nHigh);
            }
            return NULL;
        }
        if (nHash < nOrder)
        {
            nHigh = nMiddle - 1;
        }
        else
        {
            nLow = nMiddle + 1;
        }
    }
    return NULL;
}

// PC 0x0059B790
void InsertTexture(CAurTextureBasic* pTexture)
{
    int nLow = 0;
    int nHigh = CAurTextureBasic::m_OrderedTextureList.GetSize() - 1;
    int nHash = pTexture->m_nHashID;

    while (nHigh >= nLow)
    {
        int nMiddle = (nLow + nHigh) / 2;
        int nOrder = CAurTextureBasic::m_OrderedTextureList[nMiddle]->m_nHashID;
        if (nHash == nOrder)
        {
            nLow = nMiddle;
            while (nLow <= nHigh && CAurTextureBasic::m_OrderedTextureList[nLow]->m_nHashID == nHash)
            {
                nLow++;
            }
            break;
        }
        if (nHash < nOrder)
        {
            nHigh = nMiddle - 1;
        }
        else
        {
            nLow = nMiddle + 1;
        }
    }
    CAurTextureBasic::m_OrderedTextureList.Insert(pTexture, nLow);
}

// PC 0x0059BE30
CAurTextureBasic::CAurTextureBasic(const char* sName, bool bNullTexture)
{
    m_nRefCount = 0;
    m_nBumpyShinyStyle = 0;
    strncpy(m_sName, sName, 32);
    m_fGamma = 1.0f;
    m_fBumpMapScaling = 1.0f;
    m_fBumpIntensity = 1.0f;
    m_fEnvMapAlpha = 1.0f;
    m_fDiffuseBumpIntensity = 1.0f;
    m_fSpecularBumpIntensity = 1.0f;
    m_nWidth = 2;
    m_nHeight = 2;
    m_nDefaultWidth = 2;
    m_sName[31] = 0;
    m_fAlphaMean = -1.0f;
    m_nDefaultHeight = 2;
    m_fByteMean = -1.0f;
    m_nDownsampleMax = 15;
    m_nDownsampleMin = 0;
    m_nLevel = 0;
    m_nUploadedLevels = 0;
    m_nBPP = 0;
    m_nTextureID = 0;
    m_nClamp = 0;
    m_nNumX = 1;
    m_nNumY = 1;
    m_nFileRange = 0;
    m_nNumMipMaps = 0;
    m_bCompressed = false;
    m_nCompressedSize = 0;
    m_nTxiSize = 0;
    m_nTextureFormat = Aurora::TEXTURE_FORMAT_RGBA;
    m_bDynamic = g_bModeIsDynamic;
    m_bIs3DTexture = false;
    m_bTemporary = false;
    m_bCubeMap = false;
    m_bDiffuseBumpMap = true;
    m_bSpecularBumpMap = true;
    m_bEnvMapped = false;
    m_bMipMap = true;
    m_nFilter = 1;
    m_bMapTexelsToPixels = false;
    m_bIsCompressed = false;
    m_bInvalid = 0;
    m_bFullyLoaded = 0;
    m_bSpecial = 0;
    m_bRasterAllocated = 0;
    m_nBumpType = BUMP_TYPE_NONE;
    m_bProcessed = false;
    m_nTxiLoaded = TXI_NOT_LOADED;
    m_bControllerDirty = 1;
    m_bCanDownSample = 1;
    m_vSpecularColor = Vector(1.0f, 1.0f, 1.0f);
    m_pFontInfo = new CAurFontInfo;
    m_pImage = NULL;
    m_pController = NULL;
    m_pTextureIDs = NULL;
    m_pTxiData = NULL;
    m_nHashID = 0;
    m_nMemorySize = -1;
    m_bMemoryDirty = 1;
    if (!bNullTexture)
    {
        m_nHashID = AurTextureCalculateHashID(m_sName);
        AddToOrderedLists();
        countbasictextures++;
    }
}

// INFERRED: from the K2 library's text and the Android library (0x32ea90)
void CAurTextureBasic::CalculateHashID()
{
    m_nHashID = AurTextureCalculateHashID(m_sName);
}

// PC 0x0059B820
CAurTextureBasic::~CAurTextureBasic()
{
    if (m_pFontInfo != NULL)
    {
        delete m_pFontInfo;
    }
    if (m_pController != NULL)
    {
        delete m_pController;
    }
    if (m_pTextureIDs != NULL)
    {
        D3DRender::DeleteTextures(m_nNumX * m_nNumY, m_pTextureIDs);
        delete[] m_pTextureIDs;
        m_pTextureIDs = NULL;
        m_nTextureID = 0;
    }
    if (m_pTxiData != NULL)
    {
        delete[] m_pTxiData;
        m_pTxiData = NULL;
    }
    FreeImage();
    if (this != cm_pNullTexture)
    {
        countbasictextures--;
        RemoveFromOrderedLists();
        if (RefreshTextures.Contains(this))
        {
            RefreshTextures.Remove(this);
        }
    }
}
// PC 0x0059B930
void CAurTextureBasic::AddToOrderedLists()
{
    InsertTexture(this);
    if (m_bDynamic)
    {
        m_DynamicTextureList.Add(this);
    }
    else
    {
        m_StaticTextureList.Add(this);
    }
}

// PC 0x0059AF40
CAurFontInfo::CAurFontInfo()
{
    m_nNumChars = 0;
    m_fHeight = 0.0f;
    m_fBaselineHeight = 0.0f;
    m_fTextureWidth = 0.0f;
    m_fSpacingR = 0.0f;
    m_fSpacingB = 0.0f;
}

// PC 0x0059AFB0
void CAurTextureBasic::RemoveFromOrderedLists()
{
    if (m_OrderedTextureList.Contains(this))
    {
        m_OrderedTextureList.Remove(this);
    }
    if (m_bDynamic)
    {
        m_DynamicTextureList.Remove(this);
    }
    else
    {
        m_StaticTextureList.Remove(this);
    }
}

// PC 0x0059B9C0
void CAurTextureBasic::SetIsDynamic(bool bDynamic)
{
    if (!IsNull())
    {
        RemoveFromOrderedLists();
        m_bDynamic = bDynamic;
        AddToOrderedLists();
    }
}

// PC 0x00599560
bool CAurTextureBasic::IsDynamic() const
{
    return m_bDynamic;
}

// PC 0x0059A5A0
void CAurTextureBasic::Reset()
{
    FreeImage();
    m_nCompressedSize = 0;
    m_bCompressed = false;
    m_nTxiSize = 0;
    m_nNumMipMaps = 0;
    m_nUploadedLevels = 0;
    m_nLevel = m_nDownsampleMin;
    m_bMemoryDirty = 1;
    m_bFullyLoaded = 0;
    m_bProcessed = false;
    m_nTxiLoaded = TXI_NOT_LOADED;
    if (m_pTxiData != NULL)
    {
        delete[] m_pTxiData;
        m_pTxiData = NULL;
    }
    if (m_pTextureIDs != NULL)
    {
        D3DRender::DeleteTextures(m_nNumX * m_nNumY, m_pTextureIDs);
        delete[] m_pTextureIDs;
        m_pTextureIDs = NULL;
        m_nTextureID = 0;
    }
}

void AurTextureFreeImage(unsigned char* pImage, int nSize, int nTxiSize, bool bProcessed, bool bCompressed, bool bLuminance, bool* pbAllocated)
{
    if (*pbAllocated)
    {
        AurReleaseRaster(pImage, nSize, nTxiSize, bProcessed, bCompressed, bLuminance);
        *pbAllocated = false;
    }
    else
    {
        delete[] pImage;
    }
}

// INFERRED: from the K2 library's text and the Android library (0x32d790)
TextureController* AurTextureGetController(CAurTexture* pTexture)
{
    return ((CAurTextureBasic*)pTexture)->GetController();
}

// PC 0x0059C070
void CAurTextureBasic::ParseField(char* sField)
{
    char sProcedureType[64];
    sProcedureType[0] = 0;
    if (stricmp("proceduretype", firstword(sField)) == 0)
    {
        Parse(sField + 13, sProcedureType);
    }
    if (strlen(sProcedureType) != 0)
    {
        if (m_pController != NULL)
        {
            delete m_pController;
            m_pController = NULL;
        }
        if (strcmp(sProcedureType, "water") == 0)
        {
            m_pController = new WaterTextureController(this);
        }
        if (strcmp(sProcedureType, "life") == 0)
        {
            m_pController = new LifeTextureController(this);
        }
        if (strcmp(sProcedureType, "perlin") == 0)
        {
            m_pController = new PerlinTextureController(this);
        }
        if (strcmp(sProcedureType, "arturo") == 0)
        {
            m_pController = new ArturoTextureController(this);
        }
        if (strcmp(sProcedureType, "wave") == 0)
        {
            m_pController = new WaveTextureController(this);
        }
        if (strcmp(sProcedureType, "cycle") == 0)
        {
            m_pController = new CycleTIDTextureController(this);
        }
        if (strcmp(sProcedureType, "random") == 0)
        {
            m_bCanDownSample = 0;
            m_pController = new RandomTextureController(this);
        }
        if (strcmp(sProcedureType, "ringtexdistort") == 0)
        {
            m_bCanDownSample = 0;
            m_pController = new RingDistortTextureController(this);
        }
    }
    short& nNumMipMaps = m_nNumMipMaps;
    if (stricmp("m_bIsCompressed", firstword(sField)) == 0)
    {
        Parse(sField + 15, m_bIsCompressed);
    }
    if (stricmp("filerange", firstword(sField)) == 0)
    {
        Parse(sField + 9, m_nFileRange);
    }
    if (stricmp("defaultwidth", firstword(sField)) == 0)
    {
        Parse(sField + 12, m_nDefaultWidth);
    }
    if (stricmp("defaultheight", firstword(sField)) == 0)
    {
        Parse(sField + 13, m_nDefaultHeight);
    }
    if (stricmp("downsamplemax", firstword(sField)) == 0)
    {
        Parse(sField + 13, m_nDownsampleMax);
    }
    if (stricmp("downsamplemin", firstword(sField)) == 0)
    {
        Parse(sField + 13, m_nDownsampleMin);
    }
    if (stricmp("mipmap", firstword(sField)) == 0)
    {
        Parse(sField + 6, m_bMipMap);
    }
    if (stricmp("mipmaplevels", firstword(sField)) == 0)
    {
        Parse(sField + 12, nNumMipMaps);
    }
    if (stricmp("filter", firstword(sField)) == 0)
    {
        Parse(sField + 6, m_nFilter);
    }
    if (stricmp("maptexelstopixels", firstword(sField)) == 0)
    {
        Parse(sField + 17, m_bMapTexelsToPixels);
    }
    if (stricmp("gamma", firstword(sField)) == 0)
    {
        Parse(sField + 5, m_fGamma);
    }
    if (stricmp("isbumpmap", firstword(sField)) == 0)
    {
        Parse(sField + 9, m_nBumpType);
    }
    if (stricmp("clamp", firstword(sField)) == 0)
    {
        Parse(sField + 5, m_nClamp);
    }
    if (stricmp("alphamean", firstword(sField)) == 0)
    {
        Parse(sField + 9, m_fAlphaMean);
    }
    if (stricmp("m_fByteMean", firstword(sField)) == 0)
    {
        Parse(sField + 11, m_fByteMean);
    }
    if (stricmp("isdiffusebumpmap", firstword(sField)) == 0)
    {
        Parse(sField + 16, m_bDiffuseBumpMap);
    }
    if (stricmp("isspecularbumpmap", firstword(sField)) == 0)
    {
        Parse(sField + 17, m_bSpecularBumpMap);
    }
    if (stricmp("bumpmapscaling", firstword(sField)) == 0)
    {
        Parse(sField + 14, m_fBumpMapScaling);
    }
    if (stricmp("specularcolor", firstword(sField)) == 0)
    {
        Parse(sField + 13, m_vSpecularColor);
    }
    if (stricmp("numx", firstword(sField)) == 0)
    {
        Parse(sField + 4, m_nNumX);
    }
    if (stricmp("numy", firstword(sField)) == 0)
    {
        Parse(sField + 4, m_nNumY);
    }
    if (stricmp("cube", firstword(sField)) == 0)
    {
        Parse(sField + 4, m_bCubeMap);
    }
    if (stricmp("bumpintensity", firstword(sField)) == 0)
    {
        Parse(sField + 13, m_fBumpIntensity);
    }
    if (stricmp("temporary", firstword(sField)) == 0)
    {
        Parse(sField + 9, m_bTemporary);
    }
    if (stricmp("isenvironmentmapped", firstword(sField)) == 0)
    {
        Parse(sField + 19, m_bEnvMapped);
    }
    if (stricmp("envmapalpha", firstword(sField)) == 0)
    {
        Parse(sField + 11, m_fEnvMapAlpha);
    }
    if (stricmp("diffusebumpintensity", firstword(sField)) == 0)
    {
        Parse(sField + 20, m_fDiffuseBumpIntensity);
    }
    if (stricmp("specularbumpintensity", firstword(sField)) == 0)
    {
        Parse(sField + 21, m_fSpecularBumpIntensity);
    }
    if (stricmp("m_bIs3DTexture", firstword(sField)) == 0)
    {
        Parse(sField + 14, m_bIs3DTexture);
    }
    m_pFontInfo->ParseField(sField);
    if (m_pController != NULL)
    {
        m_pController->ParseField(sField);
    }
    if (m_nDownsampleMin > 0)
    {
        m_nLevel = m_nDownsampleMin;
    }
}

// PC 0x0059C870
void CAurTextureBasic::Init(char* sName)
{
    int nResourceSize = 0;
    char sLine[256];

    if (!IsTxiLoaded())
    {
        if (m_pFontInfo == NULL)
        {
            m_pFontInfo = new CAurFontInfo;
        }
        void* pRes = AurResGet(sName, ".txi", &nResourceSize, true);
        if (pRes == NULL)
        {
            if (m_pFontInfo != NULL)
            {
                delete m_pFontInfo;
            }
            m_pFontInfo = NULL;
            SetTxiLoaded(TXI_MISSING);
            sprintf(sLine, "**** TEXTURE MISSING TEXTURE: %s ****\n", sName);
            OutputDebugString(sLine);
        }
        else
        {
            int nSize = nResourceSize < 0 ? -1 - nResourceSize : nResourceSize;
            if (nSize > 0)
            {
                unsigned char* pBytes = AurResGetDataBytes(nSize, pRes);
                if (pBytes != NULL)
                {
                    SetTxiData(pBytes, nSize);
                    char* pData = GetTxiData();
                    while (*pData != 0)
                    {
                        char sLine[256];
                        unsigned int i = 0;
                        while (*pData != '\r' && *pData != '\n' && *pData != 0 && i < 255)
                        {
                            sLine[i++] = *pData++;
                        }
                        sLine[i] = 0;
                        while (*pData == '\r' || *pData == '\n')
                        {
                            pData++;
                        }
                        char* pLine = sLine;
                        while (*pLine == ' ' || *pLine == '\t')
                        {
                            pLine++;
                        }
                        ParseField(pLine);
                    }
                    AurResFreeDataBytes(pRes, pBytes);
                }
            }
            AurResFree(pRes, nResourceSize);
            if (m_pFontInfo != NULL && m_pFontInfo->m_lstUpperLeft.GetSize() == 0)
            {
                delete m_pFontInfo;
                m_pFontInfo = NULL;
            }
            SetTxiLoaded(TXI_LOADED);
        }
    }
    else
    {
        char* pData = GetTxiData();
        if (GetTxiSize() > 0)
        {
            while (*pData != 0)
            {
                unsigned int i = 0;
                while (*pData != '\r' && *pData != '\n' && *pData != 0 && i < 255)
                {
                    sLine[i++] = *pData++;
                }
                sLine[i] = 0;
                while (*pData == '\r' || *pData == '\n')
                {
                    pData++;
                }
                char* pLine = sLine;
                while (*pLine == ' ' || *pLine == '\t')
                {
                    pLine++;
                }
                ParseField(pLine);
            }
        }
    }
    if (disablemipmapsonincomingtextures)
    {
        m_bMipMap = false;
    }
}

// PC 0x0059B9F0
void CAurFontInfo::ParseField(char* sField)
{
    if (stricmp("numchars", firstword(sField)) == 0)
    {
        Parse(sField + 8, m_nNumChars);
    }
    if (stricmp("fontheight", firstword(sField)) == 0)
    {
        Parse(sField + 10, m_fHeight);
    }
    if (stricmp("baselineheight", firstword(sField)) == 0)
    {
        Parse(sField + 14, m_fBaselineHeight);
    }
    if (stricmp("texturewidth", firstword(sField)) == 0)
    {
        Parse(sField + 12, m_fTextureWidth);
    }
    if (stricmp("spacingR", firstword(sField)) == 0)
    {
        Parse(sField + 8, m_fSpacingR);
    }
    if (stricmp("spacingB", firstword(sField)) == 0)
    {
        Parse(sField + 8, m_fSpacingB);
    }
    if (stricmp("upperleftcoords", firstword(sField)) == 0)
    {
        Parse(sField + 15, m_lstUpperLeft);
    }
    if (stricmp("lowerrightcoords", firstword(sField)) == 0)
    {
        Parse(sField + 16, m_lstLowerRight);
    }
}

// PC 0x00599570
void CAurTextureBasic::FreeImage()
{
    if (m_pImage != NULL)
    {
        char& bRasterAllocated = m_bRasterAllocated;
        m_nTxiLoaded = TXI_NOT_LOADED;
        if (bRasterAllocated)
        {
            AurReleaseRaster(m_pImage, m_nCompressedSize, m_nTxiSize, m_bProcessed, m_bCompressed, m_nBPP == 2);
            bRasterAllocated = 0;
        }
        else
        {
            delete[] m_pImage;
        }
        m_pImage = NULL;
    }
}

// PC 0x0059A640
unsigned char* CAurTextureBasic::LoadImageA()
{
    FreeImage();
    if (m_nFileRange != 0 && !m_bIsCompressed)
    {
        unsigned char** ppImages = new unsigned char*[m_nFileRange];
        m_nHeight = 0;
        int nTotalTxiSize = 0;
        int nImageSize = 0;
        for (int i = 0; i < m_nFileRange; i++)
        {
            char sBuffer[128];
            int nWidth = 0;
            int nHeight = 0;
            int nBPP = 0;
            int nFileRange = 0;
            int nCompressedSize = 0;
            int nDataSize = 0;
            int nTxiSize = 0;
            Aurora::AuroraTextureFormats nTextureFormat = Aurora::TEXTURE_FORMAT_RGBA;
            float fAlphaMean = -1.0f;
            float fByteMean = -1.0f;
            bool bProcessed = false;
            short nNumMipMaps = m_nNumMipMaps;
            ppImages[i] = NULL;
            sprintf(sBuffer, "%s%d", m_sName, i);
            ppImages[i] = AurGetImageWrapper(sBuffer, &nWidth, &nHeight, &nBPP, &nCompressedSize, &nDataSize, &nTxiSize, &nFileRange,
                                             &nTextureFormat, &fAlphaMean, &fByteMean, &bProcessed, &nNumMipMaps, FALSE);
            if (ppImages[i] == NULL)
            {
                sprintf(sBuffer, "%s0%d", m_sName, i);
                ppImages[i] = AurGetImageWrapper(sBuffer, &nWidth, &nHeight, &nBPP, &nCompressedSize, &nDataSize, &nTxiSize, &nFileRange,
                                                 &nTextureFormat, &fAlphaMean, &fByteMean, &bProcessed, &nNumMipMaps, FALSE);
            }
            if (i == 0)
            {
                m_nWidth = nWidth;
                m_nHeight = nHeight;
                m_nBPP = nBPP;
                m_nTextureFormat = nTextureFormat;
                if (nDataSize == 0)
                {
                    nDataSize = nWidth * nHeight * nBPP;
                }
                nImageSize = nDataSize;
                nTotalTxiSize = nTxiSize;
                if (fAlphaMean >= 0.0f)
                {
                    m_fAlphaMean = fAlphaMean;
                }
                if (fByteMean >= 0.0f)
                {
                    m_fByteMean = fByteMean;
                }
                m_bProcessed = bProcessed;
                m_nNumMipMaps = nNumMipMaps;
            }
        }
        unsigned char* pDest = new unsigned char[nImageSize * m_nFileRange];
        m_pImage = pDest;
        for (int j = 0; j < m_nFileRange; j++)
        {
            memcpy(pDest, ppImages[j], nImageSize);
            pDest += nImageSize;
            bool bAllocated = true;
            if (AurReleaseRaster == NULL)
            {
                bAllocated = false;
            }
            AurTextureFreeImage(ppImages[j], nImageSize, nTotalTxiSize, m_bProcessed, m_bCompressed, m_nBPP == 2, &bAllocated);
        }
        if (!IsCubeMap())
        {
            m_nNumY = m_nFileRange;
        }
        m_nWidth /= m_nNumX;
        m_nHeight /= m_nNumY;
        m_bRasterAllocated = 0;
        delete[] ppImages;
        m_nHeight *= m_nFileRange;
        m_nCompressedSize = m_nWidth * m_nHeight * m_nBPP;
    }
    else
    {
        int nFileRange = 0;
        int nCompressedSize;
        int nDataSize;
        m_pImage = AurGetImageWrapper(m_sName, &m_nWidth, &m_nHeight, &m_nBPP, &nCompressedSize, &nDataSize, &m_nTxiSize, &nFileRange,
                                      &m_nTextureFormat, &m_fAlphaMean, &m_fByteMean, &m_bProcessed, &m_nNumMipMaps, TRUE);
        m_nFileRange = nFileRange;
        if (nCompressedSize != 0)
        {
            m_bCompressed = true;
            m_nCompressedSize = nCompressedSize;
        }
        else
        {
            m_bCompressed = false;
            m_nCompressedSize = nDataSize;
        }
        if (m_nNumX > 1 || m_nNumY > 1)
        {
            m_nWidth /= m_nNumX;
            m_nHeight /= m_nNumY;
        }
        if (AurReleaseRaster != NULL && m_pImage != NULL)
        {
            m_bRasterAllocated = 1;
        }
        else
        {
            m_bRasterAllocated = 0;
        }
    }
    if (!VerifyTextureParameters())
    {
        FreeImage();
    }
    return m_pImage;
}

// PC 0x005995E0
bool CAurTextureBasic::VerifyTextureParameters()
{
    if (m_nBumpType != BUMP_TYPE_NONE && m_nBPP == 1)
    {
        if (m_nBumpType != BUMP_TYPE_BUMPMAP)
        {
            char sName[64];
            char sMessage[256];

            strncpy(sName, GetName(), 64);
            sName[63] = 0;
            sprintf(sMessage, "Texture %s is an 8bit texture but is marked as a 32 bit normal map.", sName);
        }
        m_nBumpType = BUMP_TYPE_BUMPMAP;
    }
    return true;
}

// INFERRED: from the K2 library's text and the Android library (0x330990, 0x3309a0)
void CAurTextureBasic::DownSample()
{
}

void CAurTextureBasic::GetMemoryUsage(TEXTUREMEMORYSTATS* pStats)
{
    if (!m_bMemoryDirty)
    {
        memset(pStats, 0, sizeof(TEXTUREMEMORYSTATS));
        pStats->m_nTotal = m_nMemorySize;
    }
    else
    {
        if (!m_bFullyLoaded || IsNull())
        {
            memset(pStats, 0, sizeof(TEXTUREMEMORYSTATS));
            return;
        }
        int nShift = m_nLevel - m_nUploadedLevels;
        if (m_bCompressed)
        {
            m_nMemorySize = ImageGetS3TCSize(m_nWidth >> nShift, m_nHeight >> nShift, m_nBPP);
        }
        else
        {
            int nWidth = max(2, m_nWidth >> nShift);
            int nHeight = max(2, m_nHeight >> nShift);
            int nBPP = m_nBPP;
            if (CAurInternal::m_nColorDepth == 16 && nBPP > 2)
            {
                nBPP = 2;
            }
            else if (nBPP == 3)
            {
                nBPP = 4;
            }
            m_nMemorySize = nWidth * nHeight * nBPP;
            if (m_bMipMap)
            {
                m_nMemorySize = (4 * m_nMemorySize) / 3;
            }
        }
        m_bMemoryDirty = false;
        memset(pStats, 0, sizeof(TEXTUREMEMORYSTATS));
        pStats->m_nTotal = m_nMemorySize;
    }
    if (strstr(m_sName, "_a01") != NULL || strstr(m_sName, "_a00") != NULL || strstr(m_sName, "_l00") != NULL)
    {
        pStats->m_nInterface = m_nMemorySize;
    }
    else if (m_bCubeMap)
    {
        pStats->m_nCubeMap = m_nMemorySize;
    }
    else if (IsBumpMap() || IsNormalMap())
    {
        pStats->m_nBumpMap = m_nMemorySize;
    }
    else if (m_bCompressed)
    {
        pStats->m_nStatic = m_nMemorySize;
    }
}

// PC 0x0059BB40
void CAurTextureBasic::BuildAndStoreTexture()
{
    if (!m_bFullyLoaded)
    {
        m_bFullyLoaded = 1;
        if (m_bSpecial)
        {
            if (strcmp(GetName(), "NormCubeMap") == 0)
            {
                m_bCanDownSample = 0;
                AsNormalizeVectorCubeMap();
            }
            else if (strcmp(GetName(), "ShadowMap") == 0)
            {
                m_bCanDownSample = 0;
            }
        }
        else
        {
            ConstructImage();
            if (m_pImage != NULL)
            {
                glImage(false, NULL);
                if (m_fAlphaMean == -1.0f)
                {
                    if (m_bCompressed)
                    {
                        m_fAlphaMean = 1.0f;
                    }
                    else
                    {
                        m_fAlphaMean = ImageGetAlphaMean(m_pImage, m_nWidth, m_nHeight, m_nBPP);
                    }
                }
            }
            if (!m_bCompressed && m_pController != NULL)
            {
                m_pController->Init();
            }
            FreeImage();
        }
    }
}

// PC 0x0059AA80
void CAurTextureBasic::ConstructImage()
{
    ImageGammaCorrect(m_nWidth, m_nHeight, m_nBPP, m_pImage, m_fGamma);
    if (m_bCanDownSample)
    {
        LoadImageA();
    }
    if (m_pImage == NULL)
    {
        if (m_nBumpType != BUMP_TYPE_NONE)
        {
            m_nBPP = 1;
        }
        m_nWidth = m_nWidth < 2 ? 2 : m_nWidth;
        m_nHeight = m_nHeight < 2 ? 2 : m_nHeight;
    }

    bool bDefaultImage = false;
    if (m_pImage == NULL)
    {
        bDefaultImage = true;
        if (m_pController != NULL)
        {
            m_nWidth = m_nDefaultWidth;
            m_nHeight = m_nDefaultHeight;
            m_nBPP = 4;
            m_pImage = new unsigned char[4 * m_nWidth * m_nHeight];
            memset(m_pImage, 0x7F, m_nBPP * m_nHeight * m_nWidth);
        }
        else
        {
            m_bInvalid = 1;
        }
    }
    if (m_pImage != NULL && bDefaultImage)
    {
        m_fByteMean = ImageGetByteMean(m_pImage, m_nWidth, m_nHeight, m_nBPP, m_nWidth);
    }
    if (m_bEnvMapped && m_bLowEndEnvMapEnabled)
    {
        ImageFillAlpha(m_pImage, m_nWidth, m_nHeight, m_nBPP, m_vLowEndEnvMapColor);
    }
}

// INFERRED: from the K2 library's text and the Android library (0x331060)
void CAurTextureBasic::CheckAttributes()
{
    if (m_pImage == NULL)
    {
        if (m_nBumpType != BUMP_TYPE_NONE)
        {
            m_nBPP = 1;
        }
        m_nWidth = max(2, m_nWidth);
        m_nHeight = max(2, m_nHeight);
    }
}

unsigned char* ImageQuarterRotated(unsigned char* pImage, int nWidth, int nHeight, int nBPP, int nRotation)
{
    nRotation %= 4;
    if (nRotation < 0)
    {
        nRotation += 4;
    }
    unsigned char* pDest = new unsigned char[nWidth * nHeight * nBPP];
    for (int y = 0; y < nHeight; y++)
    {
        for (int x = 0; x < nWidth; x++)
        {
            int anY[4];
            int anX[4];
            anX[0] = x;
            anY[0] = y;
            anX[1] = nHeight - 1 - y;
            anY[1] = x;
            anX[2] = nWidth - 1 - x;
            anY[2] = nHeight - 1 - y;
            anX[3] = y;
            anY[3] = nWidth - 1 - x;
            memcpy(pDest + (anY[nRotation] * nWidth + anX[nRotation]) * nBPP, pImage + (y * nWidth + x) * nBPP, nBPP);
        }
    }
    return pDest;
}

// PC 0x0059B030
int CAurTextureBasic::glImage(bool bMipMaps, unsigned char* pImage)
{
    unsigned char* pPrevImage = NULL;
    if (pImage != NULL)
    {
        pPrevImage = m_pImage;
        m_pImage = pImage;
    }
    if (m_pImage == NULL)
    {
        m_nTextureID = 0;
        return 0;
    }
    if (m_nTextureID == 0 || m_pTextureIDs == NULL)
    {
        if (m_pTextureIDs != NULL)
        {
            delete[] m_pTextureIDs;
        }
        m_pTextureIDs = new unsigned int[m_nNumX * m_nNumY];
        D3DRender::GenTextures(m_nNumX * m_nNumY, m_pTextureIDs);
        m_nTextureID = m_pTextureIDs[0];
    }
    if (m_bCubeMap)
    {
        AurTextureBindTID(m_pTextureIDs[0], m_bCubeMap);
        if (IsProcessed())
        {
            D3DRender::CreateProcessedCubeTexture(this, bMipMaps, 0);
        }
        else
        {
            D3DRender::CreateCubeTexture(this, bMipMaps, 0);
        }
    }
    else if (m_bIs3DTexture)
    {
        AurTextureBindTID(m_pTextureIDs[0], false);
        if (IsProcessed())
        {
            D3DRender::CreateProcessed3DTexture(this, bMipMaps, 0);
        }
        else
        {
            D3DRender::Create3DTexture(this, bMipMaps, 0);
        }
    }
    else
    {
        for (int i = 0; i < m_nNumX * m_nNumY; i++)
        {
            AurTextureBindTID(m_pTextureIDs[i], m_bCubeMap);
            if (IsProcessed())
            {
                D3DRender::CreateProcessedTexture(this, bMipMaps, i, false);
            }
            else
            {
                bool bDynamic = false;
                if (m_pController != NULL)
                {
                    bDynamic = m_pController->IsLinear();
                }
                D3DRender::CreateTexture(this, bMipMaps, i, bDynamic);
            }
        }
    }
    if (m_bCubeMap && AurCubeMapAvailable())
    {
        D3DRender::Disable(Aurora::ENABLE_TEXTURE_CUBE_MAP);
    }
    if (bMipMaps)
    {
        m_pImage = pPrevImage;
    }
    return m_nTextureID;
}

// INFERRED: from the K2 library's text and the Android library (0x331520, 0x331570)
int CAurTextureBasic::CanDownSampleFurther()
{
    int nShift = m_nLevel - m_nUploadedLevels;
    if (m_nLevel < m_nDownsampleMax && (m_nWidth >> nShift) > 2 && (m_nHeight >> nShift) > 2)
    {
        return 1;
    }
    return 0;
}

void CAurTextureBasic::SetNewDownSampleLevel(int nLevels)
{
    if (!IsNull())
    {
        m_nLevel = min(m_nLevel + nLevels, m_nDownsampleMax);
        if (m_nLevel != m_nUploadedLevels)
        {
            m_bMemoryDirty = true;
            RefreshTextures.AddUnique(this);
        }
    }
}

CAurTexture* AurTextureFind(const char* sName)
{
    return BinaryFindTexture(sName);
}

// PC 0x00599660
unsigned int AurTextureGetTID(CAurTexture* pTexture)
{
    if (pTexture != NULL && !pTexture->IsNull())
    {
        return ((CAurTextureBasic*)pTexture)->m_nTextureID;
    }
    return 0;
}

// PC 0x0059B240
void CAurTextureBasic::AsNormalizeVectorCubeMap()
{
    m_nLevel = 0;
    m_nDownsampleMax = 0;
    m_nDownsampleMin = 0;
    m_bSpecial = 1;
    m_nBPP = 3;
    m_bMipMap = true;
    m_nFilter = 1;
    m_bCubeMap = true;
    m_nWidth = 64;
    m_nHeight = 384;
    if (m_pTextureIDs == NULL)
    {
        m_pTextureIDs = new unsigned int[1];
    }
    D3DRender::GenTextures(1, &m_nTextureID);
    m_pTextureIDs[0] = m_nTextureID;
    D3DRender::Enable(Aurora::ENABLE_NORMALIZE);
    D3DRender::SetActiveTexture(1);
    D3DRender::BindTexture(Aurora::ENABLE_TEXTURE_CUBE_MAP, m_nTextureID);
    D3DRender::MakeNormalizationCubeMap(64);
    D3DRender::Disable(Aurora::ENABLE_TEXTURE_CUBE_MAP);
    D3DRender::Disable(Aurora::ENABLE_NORMALIZE);
    D3DRender::SetActiveTexture(0);
}

// INFERRED: from the K2 library's text and the Android library (0x330ee0)
void CAurTextureBasic::AsShadowMap()
{
}

// PC 0x0059CB10
void AurTextureRefreshAll()
{
    if (initialized)
    {
        AurFreeFont();
        AurInitFont();
    }
    AurTextureSetMem(maxtexmem);
}

// PC 0x0059CCE0
CAurTexture* AurTextureGetNormalizationCubeMap()
{
    if (!AurCubeMapAvailable())
    {
        return NULL;
    }
    return AurTextureGetImpl("NormCubeMap", true);
}

CAurTexture* AurTextureGetShadowMap()
{
    return AurTextureGetImpl("ShadowMap", true);
}

// PC 0x0059CB30
CAurTexture* AurTextureGetNULL()
{
    if (CAurTextureBasic::cm_pNullTexture == NULL)
    {
        CAurTextureBasic::cm_pNullTexture = new CAurTextureBasic("", true);
        CAurTextureBasic::cm_pNullTexture->m_nRefCount++;
    }
    return CAurTextureBasic::cm_pNullTexture;
}

// PC 0x00599680
void AurTextureAddRef(CAurTexture* pTexture)
{
    pTexture->m_nRefCount++;
}
// PC 0x00599690
void AurTextureRelease(CAurTexture* pTexture)
{
    if (pTexture != NULL)
    {
        pTexture->m_nRefCount--;
        if (pTexture->m_nRefCount <= 0)
        {
            delete pTexture;
        }
    }
}

List<int> TextureIndices;

// PC 0x0059BC20
void AurTextureBuildAndStoreAll()
{
    int nCount = RefreshTextures.GetSize();

    if (nCount != 0)
    {
        while (nCount != 0)
        {
            nCount--;
            RefreshTextures[nCount]->BuildAndStoreTexture();
            RefreshTextures.m_nCount = nCount;
        }
        InsertionSortTexture(CAurTextureBasic::m_StaticTextureList.m_pList,
                             CAurTextureBasic::m_StaticTextureList.GetSize());
        texturecount = CAurTextureBasic::m_OrderedTextureList.GetSize();
        TextureIndices.m_nCount = 0;
        maxtexid = 0;
        for (int i = 0; i < CAurTextureBasic::m_StaticTextureList.GetSize(); i++)
        {
            CAurTextureBasic* pTexture = CAurTextureBasic::m_StaticTextureList[i];
            if (!pTexture->m_bInvalid)
            {
                for (int j = 0; j < pTexture->m_nNumX * pTexture->m_nNumY; j++)
                {
                    TextureIndices.Add(pTexture->m_pTextureIDs[j]);
                    if (pTexture->m_pTextureIDs[j] > (unsigned int)maxtexid)
                    {
                        maxtexid = pTexture->m_pTextureIDs[j];
                    }
                }
            }
        }
    }
}
// PC 0x0059BD40
int AurTextureSetMem(int nMemory)
{
    int i;

    RefreshTextures = CAurTextureBasic::m_OrderedTextureList;
    for (i = 0; i < RefreshTextures.GetSize(); i++)
    {
        RefreshTextures[i]->Reset();
    }
    RefreshTextures = CAurTextureBasic::m_OrderedTextureList;
    AurTextureBuildAndStoreAll();
    return 1;
}

// PC 0x0059CD00
CAurTexture* AurTextureGet(const char* sName)
{
    return AurTextureGetImpl(sName, false);
}

// PC 0x0059CBA0
CAurTexture* AurTextureGetImpl(const char* sName, bool bSpecial)
{
    CAurTextureBasic* pTexture = BinaryFindTexture(sName);

    if (pTexture != NULL)
    {
        pTexture->m_nRefCount++;
        return pTexture;
    }
    pTexture = new CAurTextureBasic(sName, false);
    pTexture->m_bSpecial = bSpecial;
    pTexture->Init(pTexture->m_sName);
    RefreshTextures.Add(pTexture);
    pTexture->m_nRefCount++;
    return pTexture;
}

// PC 0x0059CC80
int AurTextureSetAttributes(CAurTexture* pTexture, char* sField)
{
    if (pTexture == NULL)
    {
        return 0;
    }
    CAurTextureBasic* pBasic = (CAurTextureBasic*)pTexture;
    pBasic->Init(sField);
    RefreshTextures.AddUnique(pBasic);
    return 1;
}
// PC 0x0059CCB0
int AurTextureMessage(CAurTexture* pTexture, char* sField)
{
    if (pTexture == NULL)
    {
        return 0;
    }
    CAurTextureBasic* pBasic = (CAurTextureBasic*)pTexture;
    pBasic->ParseField(sField);
    RefreshTextures.AddUnique(pBasic);
    return 1;
}

int AurTextureSetDim(int nWidth, int nHeight)
{
    return 0;
}

// PC 0x005996B0
List<int>* AurTextureGetOrdering()
{
    return &TextureIndices;
}
// PC 0x005996C0
int AurTextureGetMaxTexID()
{
    return maxtexid;
}

// INFERRED: from the K2 library's text and the Android library (0x332140)
void AurTextureCalculateNewTexMem(List<CAurTextureBasic*>& lstTextures, TEXTUREMEMORYSTATS* pStats)
{
    pStats->m_nInterface = 0;
    pStats->m_nTotal = 0;
    pStats->m_nCubeMap = 0;
    pStats->m_nStatic = 0;
    pStats->m_nBumpMap = 0;
    for (int i = 0; i < lstTextures.m_nCount; i++)
    {
        CAurTextureBasic* pTexture = lstTextures[i];
        pTexture->BuildAndStoreTexture();
        if (!pTexture->m_bTemporary)
        {
            TEXTUREMEMORYSTATS stats;
            pTexture->GetMemoryUsage(&stats);
            pStats->m_nBumpMap += stats.m_nBumpMap;
            pStats->m_nStatic += stats.m_nStatic;
            pStats->m_nCubeMap += stats.m_nCubeMap;
            pStats->m_nInterface += stats.m_nInterface;
            pStats->m_nTotal += stats.m_nTotal;
        }
    }
}

void AurTextureClearAll()
{
}

int AurTextureFree(CAurTextureBasic* pTexture)
{
    for (int i = 0; i < CAurTextureBasic::m_OrderedTextureList.GetSize(); i++)
    {
        if (CAurTextureBasic::m_OrderedTextureList[i] == NULL)
            return 1;
    }
    return 0;
}

// PC 0x0059B390
void AurTextureFreeAll()
{
    if (g_DeleteBasicTextures)
    {
        AurUpdateDelayFreedTextures();
        AurUpdateDelayFreedTextures();
        while (CAurTextureBasic::m_OrderedTextureList.GetSize() > 0)
        {
            delete CAurTextureBasic::m_OrderedTextureList[0];
        }
        if (CAurTextureBasic::cm_pNullTexture != NULL)
        {
            delete CAurTextureBasic::cm_pNullTexture;
            CAurTextureBasic::cm_pNullTexture = NULL;
        }
        CAurTextureBasic::m_OrderedTextureList.SetSize(0);
        CAurTextureBasic::m_StaticTextureList.SetSize(0);
        CAurTextureBasic::m_DynamicTextureList.SetSize(0);
        TextureIndices.SetSize(0);
        RefreshTextures.SetSize(0);
    }
    else
    {
        for (int i = 0; i < CAurTextureBasic::m_OrderedTextureList.GetSize(); i++)
        {
            CAurTextureBasic* pTexture = CAurTextureBasic::m_OrderedTextureList[i];
            if (pTexture->m_pTextureIDs != NULL)
            {
                D3DRender::DeleteTextures(pTexture->m_nNumX * pTexture->m_nNumY, pTexture->m_pTextureIDs);
                delete[] pTexture->m_pTextureIDs;
                pTexture->m_pTextureIDs = NULL;
            }
            pTexture->m_nTextureID = 0;
        }
    }
}

int AurTextureGetAvailableTextureMemory()
{
    AurTextureFreeAll();
    int nMemory = D3DRender::GetAvailableTextureMemory();
    RefreshTextures = CAurTextureBasic::m_OrderedTextureList;
    AurTextureBuildAndStoreAll();
    return nMemory;
}

// INFERRED: from the K2 library's text and the Android library (0x332500, 0x332530)
void AurTextureMemCheck(List<CAurTextureBasic*>& lstTextures, int nBudget, TEXTUREMEMORYSTATS* pStats, float fRatio)
{
    AurTextureCalculateNewTexMem(lstTextures, pStats);
}

int AurTextureGetMem()
{
    return maxtexmem;
}

// PC 0x0059BE10
void AurTextureMakeCurrent()
{
    if (!g_bIsSuspended && RefreshTextures.GetSize() != 0)
    {
        AurTextureBuildAndStoreAll();
    }
}

// PC 0x005996D0
void AurTextureUpdateCurrentFrame()
{
    texcurrentframe++;
}

// PC 0x0059ABB0
void AurTextureForceControllerUpdate()
{
    for (int i = 0; i < CAurTextureBasic::m_OrderedTextureList.GetSize(); i++)
    {
        CAurTextureBasic* pTexture = CAurTextureBasic::m_OrderedTextureList[i];
        if (pTexture->m_bControllerDirty && pTexture->GetController() != NULL)
        {
            pTexture->Bind();
            pTexture->m_bControllerDirty = 0;
        }
    }
}

int AuroraQueryTextureMemoryInUse()
{
    int nMemory = 0;
    for (int i = 0; i < CAurTextureBasic::m_DynamicTextureList.GetSize(); i++)
    {
        CAurTextureBasic* pTexture = CAurTextureBasic::m_DynamicTextureList[i];
        int nWidth = pTexture->m_nWidth << pTexture->m_nUploadedLevels;
        int nHeight = pTexture->m_nHeight << pTexture->m_nUploadedLevels;
        int nBPP = pTexture->m_nBPP;
        int nNumMipMaps = 1;
        if (pTexture->m_bMipMap)
            nNumMipMaps = pTexture->m_nNumMipMaps;
        if (pTexture->m_bCompressed)
        {
            nMemory += AurTextureSizeofDXTXImage(nWidth, nHeight, nBPP == 4 ? 16 : 8, nNumMipMaps, false);
        }
        else
        {
            if (nBPP == 3)
                nBPP = 4;
            for (int j = 0; (nNumMipMaps == 0 || j < nNumMipMaps) && (nHeight > 0 || nWidth > 0); j++)
            {
                if (nWidth <= 0)
                    nWidth = 1;
                if (nHeight <= 0)
                    nHeight = 1;
                nMemory += nBPP * nHeight * nWidth;
                nWidth >>= 1;
                nHeight >>= 1;
            }
        }
    }
    return nMemory;
}

// PC 0x005996E0
Normal* convertHeightFieldToNormalMap(unsigned char* pHeightField,
                                             int nWidth, int nHeight,
                                             int nRowWidth, int nRowCount,
                                             float fScale)
{
    Normal* pNormalMap = new Normal[nWidth * nHeight];
    for (int y = 0; y < nHeight; y++)
    {
        for (int x = 0; x < nWidth; x++)
        {
            float fHeight = pHeightField[y * nRowWidth + x] * (1.0f / 255.0f);
            float fDX =
                (fHeight - pHeightField[y * nRowWidth + (x + 1) % nRowWidth] *
                               (1.0f / 255.0f)) *
                fScale;
            float fDY =
                (fHeight - pHeightField[((y + 1) % nRowCount) * nRowWidth + x] *
                               (1.0f / 255.0f)) *
                fScale;
            float fInvLength = 1.0f / (float)sqrt(fDY * fDY + fDX * fDX + 1.0f);
            Normal* pPixel = &pNormalMap[y * nWidth + x];
            float fNormalY = fInvLength * fDY;
            float fNormalX = -(fInvLength * fDX);
            pPixel->nx = (unsigned char)(fNormalY * 127.0f + 128.0f);
            pPixel->ny = (unsigned char)(fNormalX * 127.0f + 128.0f);
            pPixel->nz = (unsigned char)(fInvLength * 127.0f + 128.0f);
            pPixel->mag = 255;
        }
    }
    return pNormalMap;
}
// PC 0x00599850
Normal* downSampleNormalMap(Normal* pNormalMap, int nWidth, int nHeight,
                           int nDestWidth, int nDestHeight)
{
    const float fDecodeComponent = 1.0 / 127.0;
    const float fDecodeMagnitude = 1.0 / 255.0;
    Normal* pDest;
    float fNX, fNY, fNZ, fLength, fInverseLength;
    float fM00, fM01, fM10, fM11;
    int y, x, nDestY, nDestX;

    pDest = new Normal[nDestWidth * nDestHeight];
    for (y = 0; y < nHeight; y += 2)
    {
        for (x = 0; x < nWidth; x += 2)
        {
            fM00 = fDecodeMagnitude * pNormalMap[y * nWidth + x].mag;
            fM01 = fDecodeMagnitude * pNormalMap[y * nWidth + (x + 1) % nWidth].mag;
            fM10 = fDecodeMagnitude * pNormalMap[((y + 1) % nHeight) * nWidth + x].mag;
            fM11 = fDecodeMagnitude * pNormalMap[((y + 1) % nHeight) * nWidth + (x + 1) % nWidth].mag;

            fNX = fM00 * (fDecodeComponent * pNormalMap[y * nWidth + x].nx - 1.0f);
            fNX += fM01 * (fDecodeComponent * pNormalMap[y * nWidth + (x + 1) % nWidth].nx - 1.0f);
            fNX += fM10 * (fDecodeComponent * pNormalMap[((y + 1) % nHeight) * nWidth + x].nx - 1.0f);
            fNX += fM11 * (fDecodeComponent * pNormalMap[((y + 1) % nHeight) * nWidth + (x + 1) % nWidth].nx - 1.0f);
            fNY = fM00 * (fDecodeComponent * pNormalMap[y * nWidth + x].ny - 1.0f);
            fNY += fM01 * (fDecodeComponent * pNormalMap[y * nWidth + (x + 1) % nWidth].ny - 1.0f);
            fNY += fM10 * (fDecodeComponent * pNormalMap[((y + 1) % nHeight) * nWidth + x].ny - 1.0f);
            fNY += fM11 * (fDecodeComponent * pNormalMap[((y + 1) % nHeight) * nWidth + (x + 1) % nWidth].ny - 1.0f);
            fNZ = fM00 * (fDecodeComponent * pNormalMap[y * nWidth + x].nz - 1.0f);
            fNZ += fM01 * (fDecodeComponent * pNormalMap[y * nWidth + (x + 1) % nWidth].nz - 1.0f);
            fNZ += fM10 * (fDecodeComponent * pNormalMap[((y + 1) % nHeight) * nWidth + x].nz - 1.0f);
            fNZ += fM11 * (fDecodeComponent * pNormalMap[((y + 1) % nHeight) * nWidth + (x + 1) % nWidth].nz - 1.0f);

            if (nDestWidth == 1 || nDestHeight == 1)
            {
                fNX = 0.0;
                fNY = 0.0;
                fNZ = 1.0;
            }
            else if (nDestWidth <= 2 && nDestHeight <= 2)
            {
                fNX = 0.0;
                fNY = 0.0;
                fNZ = 1.0;
            }
            else if (nDestWidth <= 4 && nDestHeight <= 4)
            {
                fNX *= 0.5f;
                fNY *= 0.5f;
            }
            fLength = (float)sqrt(fNX * fNX + fNY * fNY + fNZ * fNZ);
            if (fLength == 0.0)
            {
                fNX = 0.0;
                fNY = 0.0;
                fNZ = 1.0;
            }
            else
            {
                fInverseLength = 1.0f / fLength;
                fNX *= fInverseLength;
                fNY *= fInverseLength;
                fNZ *= fInverseLength;
            }
            nDestY = y >> 1;
            nDestX = x >> 1;
            pDest[nDestY * nDestWidth + nDestX].nx = (unsigned char)(128 + 127 * fNX);
            pDest[nDestY * nDestWidth + nDestX].ny = (unsigned char)(128 + 127 * fNY);
            pDest[nDestY * nDestWidth + nDestX].nz = (unsigned char)(128 + 127 * fNZ);
            fLength *= 0.25f;
            if (fLength > 1.0)
                pDest[nDestY * nDestWidth + nDestX].mag = 255;
            else
                pDest[nDestY * nDestWidth + nDestX].mag = (unsigned char)(255 * fLength);
        }
    }
    delete[] pNormalMap;
    return pDest;
}

int BuildTextureNormalMap(unsigned char* pHeightField, float fScale, int& nWidth, int& nHeight, int nBPP, int bUpdate,
                          bool bNormalMap)
{
    int bBadWidth = 0;
    int nOrigWidth = -1;
    if (nWidth & (nWidth - 1))
    {
        if ((nWidth - 1) & (nWidth - 2))
        {
            bBadWidth = 1;
        }
        else
        {
            nOrigWidth = nWidth;
            nWidth--;
        }
    }
    else
    {
        nOrigWidth = nWidth;
    }
    int nOrigHeight = nHeight;
    if (nHeight & (nHeight - 1))
    {
        if ((nHeight - 1) & (nHeight - 2))
        {
            return 0;
        }
        nHeight--;
    }
    if (bBadWidth)
    {
        return 0;
    }
    D3DRender::ConvertHeightFieldAndLoadNormalMapTexture(pHeightField, nWidth, nHeight, nOrigWidth, nOrigHeight,
                                                         fScale, bUpdate, bNormalMap);
    return 1;
}

// PC 0x00599C60
void AurSaveGameSnapshot(char* sFileName, int nSize, bool bSquare)
{
    static int k;
    char sBuffer[260];
    char sTxiName[260];
    char sJpgName[260];
    if (sFileName == NULL || strcmp(sFileName, "NULL") == 0)
    {
        sprintf(sBuffer, "snap%d.tga", ++k);
    }
    else
    {
        strncpy(sBuffer, sFileName, 256);
        sBuffer[256] = 0;
    }
    int nLen = strlen(sBuffer);
    if (nLen > 3 && stricmp(sBuffer + nLen - 4, ".tga") == 0)
    {
        nLen -= 4;
        strcpy(sTxiName + nLen, ".txi");
        strcpy(sJpgName + nLen, ".jpg");
    }
    else
    {
        strcpy(sTxiName + nLen, ".txi");
        strcpy(sBuffer + nLen, ".tga");
        strcpy(sJpgName + nLen, ".jpg");
    }

    int viewport[4];
    D3DRender::GetViewPort(viewport);
    int nWidth = viewport[2];
    int nHeight = viewport[3];
    if (nWidth % 4 != 0)
    {
        nWidth = nWidth - nWidth % 4 + 4;
    }
    int nOutWidth = -1;
    int nOutHeight = -1;
    if (nWidth > nHeight)
    {
        if (bSquare)
        {
            nOutWidth = nSize;
            nOutHeight = nSize;
        }
        else
        {
            nOutWidth = nSize;
            nOutHeight = (int)((float)nHeight * (float)nSize / (float)nWidth);
        }
    }

    Camera* pCamera = (Camera*)FindGob("camera");
    D3DRender::Clear(CLEAR_COLOR | CLEAR_DEPTH_STENCIL);

    IDirect3DSurface9* pBackBuffer;
    IDirect3DSurface9* pDepthStencil;
    IDirect3DTexture9* pTexture;
    IDirect3DSurface9* pTarget;
    IDirect3DSurface9* pTargetDepth;
    IDirect3DSurface9* pImage;
    D3DSURFACE_DESC depthDesc;
    D3DRender::cm_lpd3dDevice->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &pBackBuffer);
    D3DRender::cm_lpd3dDevice->GetDepthStencilSurface(&pDepthStencil);
    pDepthStencil->GetDesc(&depthDesc);
    D3DRender::cm_lpd3dDevice->CreateTexture(nOutWidth, nOutHeight, 0, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &pTexture, NULL);
    pTexture->GetSurfaceLevel(0, &pTarget);
    D3DRender::cm_lpd3dDevice->CreateDepthStencilSurface(nOutWidth, nOutHeight, depthDesc.Format, D3DMULTISAMPLE_NONE, 0, FALSE, &pTargetDepth, NULL);
    D3DRender::cm_lpd3dDevice->CreateOffscreenPlainSurface(nOutWidth, nOutHeight, D3DFMT_A8R8G8B8, D3DPOOL_SYSTEMMEM, &pImage, NULL);
    D3DRender::cm_lpd3dDevice->Clear(0, NULL, D3DCLEAR_TARGET, 0, 0.0f, 0);
    D3DRender::cm_lpd3dDevice->SetRenderTarget(0, pTarget);
    D3DRender::cm_lpd3dDevice->SetDepthStencilSurface(pTargetDepth);
    D3DRender::OnViewportChanged();

    Scene* pScene = currentscene;
    if (pScene == NULL)
    {
        pScene = FindScene("mainscene");
        if (pScene == NULL)
        {
            pScene = FindScene("scene");
        }
    }
    SetClearColor(pScene->m_vFogColor.m_fX, pScene->m_vFogColor.m_fY, pScene->m_vFogColor.m_fZ, 1.0f);
    D3DRender::Clear(CLEAR_COLOR | CLEAR_DEPTH_STENCIL);
    D3DRender::LoadMatrixIdentity();
    skippauseplaneforscreenshot = 1;
    visualizepass6 = 0;
    int nShadowBlur = enableshadowblur;
    enableshadowblur = 0;
    int nFrameBuffer = doframebuffer;
    doframebuffer = 0;
    D3DRender::BeginScene();
    pCamera->RenderScene();
    D3DRender::EndScene(FALSE);
    skippauseplaneforscreenshot = 0;
    visualizepass6 = 1;
    enableshadowblur = nShadowBlur;
    doframebuffer = nFrameBuffer;

    D3DXLoadSurfaceFromSurface(pImage, NULL, NULL, pTarget, NULL, NULL, D3DX_DEFAULT, 0);
    D3DLOCKED_RECT lockedRect;
    pImage->LockRect(&lockedRect, NULL, D3DLOCK_READONLY);
    unsigned char* pPixels = (unsigned char*)lockedRect.pBits;
    for (int i = 0; i < nOutWidth * nOutHeight; i++)
    {
        pPixels[4 * i + 3] = 255;
    }
    ImageFlipRB(pPixels, nOutWidth, nOutHeight, 4);
    ImageWriteTGA(sBuffer, nOutWidth, nOutHeight, 4, pPixels);
    pImage->UnlockRect();
    pImage->Release();
    pTarget->Release();
    pTargetDepth->Release();
    D3DRender::cm_lpd3dDevice->SetRenderTarget(0, pBackBuffer);
    D3DRender::cm_lpd3dDevice->SetDepthStencilSurface(pDepthStencil);
    D3DRender::OnViewportChanged();
    pBackBuffer->Release();
    pDepthStencil->Release();
    pTexture->Release();
}

void AurSnapshot(char* sFileName)
{
    static int k;
    char sBuffer[64];
    if (sFileName == NULL || strcmp(sFileName, "NULL") == 0)
    {
        sprintf(sBuffer, "snap%d.tga", ++k);
    }
    else
    {
        strcpy(sBuffer, sFileName);
        int nLen = strlen(sBuffer);
        if (nLen <= 3 || stricmp(sBuffer + nLen - 4, ".tga") != 0)
        {
            strcat(sBuffer, ".tga");
        }
    }
    int viewport[4];
    D3DRender::GetViewPort(viewport);
    int nWidth = viewport[2];
    int nHeight = viewport[3];
    if (nWidth % 4 != 0)
    {
        nWidth = nWidth - nWidth % 4 + 4;
    }
    D3DRender::ReadPixelsFromBuffer(0, 0, nWidth, nHeight, Aurora::TEXTURE_FORMAT_RGBA, NULL);
    int nSize = nWidth * nHeight * 4;
    unsigned char* pPixels = new unsigned char[nSize];
    memset(pPixels, 0, nSize);
    D3DRender::ReadPixelsFromBuffer(0, 0, nWidth, nHeight, Aurora::TEXTURE_FORMAT_RGBA, pPixels);
    ImageWriteTGA(sBuffer, nWidth, nHeight, 4, pPixels);
    delete[] pPixels;
}

char* snapshot(char* sArguments)
{
    char sName[64];
    if (sscanf(sArguments, "%s", sName) == 1)
        AurSnapshot(sName);
    else
        AurSnapshot(NULL);
    return "Attempted to save file";
}

// INFERRED: from the K2 library's text and the Android library (0x333b10, 0x333d80, 0x333da0)
char* savegamesnapshot(char* sArguments)
{
    char sName[64];
    int nSize = 0;
    if (sscanf(sArguments, "%s %d", sName, &nSize) != 2)
    {
        return "Usage: savegamesnapshot imagename dimension";
    }
    AurSaveGameSnapshot(sName, nSize, true);
    return "Attempted to save save game file";
}

char* settexturemem(char* sArguments)
{
    int nMemory;
    AurTextureSetMem(nMemory);
    return "Success";
}

char* texmessage(char* sArguments)
{
    char sName[64];
    int nRead = 0;
    sName[0] = 0;
    sscanf(sArguments, "%s%n", sName, &nRead);
    CAurTexture* pTexture = AurTextureFind(sName);
    if (pTexture == NULL)
        return "no texture by that name";
    AurTextureMessage(pTexture, skipspace(sArguments + nRead));
    return "OK";
}

void AurTextureSuspendUpdates()
{
    g_bIsSuspended = true;
}

void AurTextureResumeUpdates()
{
    g_bIsSuspended = false;
}
// PC 0x0059A0F0
void AurTextureSetModeStatic()
{
    g_bModeIsDynamic = false;
}
// PC 0x0059A100
void AurTextureSetModeDynamic()
{
    g_bModeIsDynamic = true;
}

// INFERRED: from the K2 library's text and the Android library (0x333e00, 0x333ee0)
void AurTextureEnableLowEndEnvMapping(Vector vColor)
{
    CAurTextureBasic::m_vLowEndEnvMapColor = vColor;
    CAurTextureBasic::m_bLowEndEnvMapEnabled = true;
    int i;
    for (i = 0; i < CAurTextureBasic::m_StaticTextureList.m_nCount; i++)
    {
        if (CAurTextureBasic::m_StaticTextureList[i]->m_bEnvMapped)
        {
            CAurTextureBasic::m_StaticTextureList[i]->Reset();
            RefreshTextures.Add(CAurTextureBasic::m_StaticTextureList[i]);
        }
    }
    for (i = 0; i < CAurTextureBasic::m_DynamicTextureList.m_nCount; i++)
    {
        if (CAurTextureBasic::m_DynamicTextureList[i]->m_bEnvMapped)
        {
            CAurTextureBasic::m_DynamicTextureList[i]->Reset();
            RefreshTextures.Add(CAurTextureBasic::m_DynamicTextureList[i]);
        }
    }
}

void AurTextureDisableLowEndEnvMapping()
{
    CAurTextureBasic::m_bLowEndEnvMapEnabled = false;
    int i;
    for (i = 0; i < CAurTextureBasic::m_StaticTextureList.m_nCount; i++)
    {
        if (CAurTextureBasic::m_StaticTextureList[i]->m_bEnvMapped)
        {
            CAurTextureBasic::m_StaticTextureList[i]->Reset();
            RefreshTextures.Add(CAurTextureBasic::m_StaticTextureList[i]);
        }
    }
    for (i = 0; i < CAurTextureBasic::m_DynamicTextureList.m_nCount; i++)
    {
        if (CAurTextureBasic::m_DynamicTextureList[i]->m_bEnvMapped)
        {
            CAurTextureBasic::m_DynamicTextureList[i]->Reset();
            RefreshTextures.Add(CAurTextureBasic::m_DynamicTextureList[i]);
        }
    }
}
// PC 0x0059A110
bool AurTextureEnvMapDisabled()
{
    return CAurTextureBasic::m_bLowEndEnvMapEnabled;
}

// INFERRED: from the K2 library's text and the Android library (0x333fd0..0x3344f7)
char* enablelowendenvmapping(char* sArguments)
{
    Vector vColor;

    if (sscanf(sArguments, "%f %f %f", &vColor.m_fX, &vColor.m_fY, &vColor.m_fZ) != 3)
    {
        return "Usage: enablelowendenvmapping red green blue";
    }
    AurTextureEnableLowEndEnvMapping(vColor);
    return "Success.";
}

char* disablelowendenvmapping(char* sArguments)
{
    AurTextureDisableLowEndEnvMapping();
    return "Success.";
}

int sorttexturelist(const void* pFirstName, const void* pSecondName)
{
    return strcmp((const char*)pFirstName, (const char*)pSecondName);
}

char* listalltextures(char* sArguments)
{
    char sLines[1000][50];
    char sSpaces[33];
    TEXTUREMEMORYSTATS stats;
    int nCount = 0;
    int nTotal = 0;
    int i, j;

    strcpy(sSpaces, "                                ");
    FILE* pFile = fopen("texturelist.txt", "wa");
    if (pFile == NULL)
    {
        return "Failure.";
    }
    for (i = 0; i < CAurTextureBasic::m_OrderedTextureList.m_nCount; i++)
    {
        CAurTextureBasic* pTexture = CAurTextureBasic::m_OrderedTextureList[i];
        if (strstr(pTexture->m_sName, "_a01") == NULL && strstr(pTexture->m_sName, "_a00") == NULL &&
            strstr(pTexture->m_sName, "_l00") == NULL)
        {
            pTexture->GetMemoryUsage(&stats);
            if (pTexture->GetCompressedSize() != 0)
            {
                sprintf(sLines[nCount], "%s.dds - %d\n", pTexture->m_sName, stats.m_nTotal);
            }
            else
            {
                sprintf(sLines[nCount], "%s.tga - %d\n", pTexture->m_sName, stats.m_nTotal);
            }
            nCount++;
            nTotal += stats.m_nTotal;
        }
    }
    qsort(sLines, nCount, 50, sorttexturelist);
    for (i = 0; i < nCount; i++)
    {
        for (j = 0; j < strlen(sLines[i]); j++)
        {
            if (sLines[i][j] == '.' && (sLines[i][j + 1] == 'd' || sLines[i][j + 1] == 't'))
            {
                break;
            }
        }
        fwrite(sSpaces, 1, 32 - j, pFile);
        fwrite(sLines[i], 1, strlen(sLines[i]), pFile);
    }
    sprintf(sLines[0], "\n\n                                %d - %d\n", nCount, nTotal);
    fwrite(sLines[0], 1, strlen(sLines[0]), pFile);
    fclose(pFile);
    return "Success.";
}

int AurMVRefreshSingleTexture(const char* sName)
{
    char sTexture[255];
    sprintf(sTexture, sName);
    CAurTextureBasic* pTexture = BinaryFindTexture(sTexture);
    if (pTexture == NULL)
        return 0;
    pTexture->Reset();
    pTexture->BuildAndStoreTexture();
    return 1;
}

int AurTextureSizeofMipLevel(int nWidth, int nHeight, int nBlockSize)
{
    return nBlockSize * ((nHeight + 3) / 4) * ((nWidth + 3) / 4);
}
// PC 0x0059A120
int AurTextureSizeofDXTXImage(int nWidth, int nHeight, int nBlockSize, int nMipMaps, bool bAlign)
{
    int nSize = nBlockSize * ((nHeight + 3) / 4) * ((nWidth + 3) / 4);
    int i;

    for (i = 1; (nMipMaps == 0 || i < nMipMaps) && (nWidth > 1 || nHeight > 1); i++)
    {
        if (nWidth > 1)
        {
            nWidth >>= 1;
        }
        if (nHeight > 1)
        {
            nHeight >>= 1;
        }
        nSize += nBlockSize * ((nHeight + 3) / 4) * ((nWidth + 3) / 4);
    }
    if (bAlign)
    {
        nSize += (TEXTURE_DXT_ALIGNMENT - nSize % TEXTURE_DXT_ALIGNMENT) % TEXTURE_DXT_ALIGNMENT;
    }
    return nSize;
}

// PC 0x0059AC00
void AurTextureSetFrame(char* sName, int nFrame, int nMode)
{
    CAurTextureBasic* pTexture = BinaryFindTexture(sName);

    if (pTexture != NULL)
    {
        int nFrames = pTexture->GetNumX() * pTexture->GetNumY();

        switch (nMode)
        {
        case 0:
            nFrame = nFrame % nFrames;
            break;
        case 1:
            if (nFrame < 0)
            {
                nFrame = 0;
            }
            else if (nFrame > nFrames - 1)
            {
                nFrame = nFrames - 1;
            }
            break;
        }
        pTexture->SetTIDIndex(nFrame);
    }
}

// INFERRED: from the K2 library's text and the Android library (0x334580, 0x3345c0)
int AurTextureGetFrame(char* sName)
{
    CAurTextureBasic* pTexture = BinaryFindTexture(sName);
    if (pTexture != NULL)
    {
        return pTexture->GetTIDIndex();
    }
    return -1;
}

int AurTextureGetNumFrames(char* sName)
{
    CAurTextureBasic* pTexture = BinaryFindTexture(sName);
    if (pTexture != NULL)
    {
        return pTexture->GetNumX() * pTexture->GetNumY();
    }
    return -1;
}

// PC 0x0059AC80
void D3DRender::SaveTextureToFile(CAurTexture* pTexture)
{
    if (pTexture != NULL && pTexture->AsCAurTextureBasic() != NULL)
    {
        IDirect3DBaseTexture9* pD3DTexture = cm_listTextureList[pTexture->AsCAurTextureBasic()->m_nTextureID];
        char* sName = pTexture->GetName();
        if (pD3DTexture != NULL)
        {
            char sFileName[256];
            sprintf(sFileName, "TexSave\\%s.dds", sName);
            D3DXSaveTextureToFile(sFileName, D3DXIFF_DDS, pD3DTexture, NULL);
        }
        else
        {
            RenderSystem::Log("SaveTextureToFile(): No device texture for %s!\n", sName);
        }
    }
}

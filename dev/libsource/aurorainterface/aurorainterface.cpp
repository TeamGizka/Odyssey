#include "aurora.h"

#include "exobase.h"
#include "exoresman.h"
#include "aurfonttexture.h"

#if defined(_WIN32) && !defined(_XBOX)
#include <windows.h>
#else
#include "platform.h"
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VIDEO_MAX_REFRESH_RATE 85.0f
#define AURORAINTERFACE_DEBUG 0

namespace RenderInterface
{
inline bool IsResident(char* szName);
}

extern int AurTextureSetDim(int, int);

static int g_nMaxTexMem = 16 * 1024 * 1024;
class Model;
Model* BinaryFindModel(char*);

CExoLinkedList<CAuroraModel> CAuroraInterface::m_lstRequestedModel;
CExoString CAuroraInterface::m_pCurrentTexturePack[4];
// PC 0x0077FEB0 GOG 0x0077FC80 Xbox 0x0032E020
unsigned char* CAuroraInterface::GetLayeredRaster(char* szName, int* pnWidth,
                                       int* pnHeight, int* pnReserved)
{
    CAuroraLayeredTexture* pTexture;
    int nWidth;
    int nHeight;
    int nReserved;
    {
        CExoString sName(szName);
        pTexture = GetLayeredTexture(sName);
    }
    if (pTexture == NULL)
    {
        return NULL;
    }
    pTexture->GetTextureAttrib((unsigned long*)&nWidth,
                               (unsigned long*)&nHeight,
                               (unsigned long*)&nReserved);
    *pnWidth = nWidth;
    *pnHeight = nHeight;
    *pnReserved = nReserved;
    return pTexture->GetTextureDataPtr();
}
// PC 0x0077FF60 GOG 0x0077FD30 Xbox 0x0032E0A0
unsigned char* CAuroraInterface::GetRaster(char* szName, int* pnWidth, int* pnHeight,
                                int* pnFormat)
{
    CAuroraTexture* pTexture;
    unsigned int nBpp;
    unsigned char nBitsPerPixel;
    int nWidth;
    int nHeight;
    {
        CExoString sName(szName);
        pTexture = GetTexture(sName);
    }
    if (pTexture == NULL)
    {
        return NULL;
    }
    pTexture->GetTextureAttrib((unsigned long*)&nWidth,
                               (unsigned long*)&nHeight, &nBitsPerPixel);
    *pnWidth = nWidth;
    nBpp = nBitsPerPixel;
    *pnHeight = nHeight;
    *pnFormat = nBpp >> 3;
    return pTexture->GetTextureDataPtr();
}
// PC 0x00780020 GOG 0x0077FDF0 Xbox 0x0032E120
void CAuroraInterface::ReleaseLayeredRaster(void* pRaster, int nWidth,
                                            int nHeight)
{
    unsigned short* pPixels;

    pPixels = (unsigned short*)pRaster;
    ReleaseLayeredTextureInternal(
        ((SPLTLayeredTrailer*)(pPixels + nHeight * nWidth + 2))->pOwner);
}
// PC 0x00780040 GOG 0x0077FE10 Xbox 0x0032E140
void CAuroraInterface::ReleaseRaster(void* pRaster, int nWidth, int nHeight,
                                    int nBytesPerPixel, int nSize,
                                    int nDataSize, int nTXISize,
                                    bool bProcessed)
{
    if (bProcessed)
    {
        SProcessedTextureDataTrailer* pTrailer;

        if (nSize != 0)
        {
            pTrailer = (SProcessedTextureDataTrailer*)((unsigned char*)pRaster +
                                                       nSize + nTXISize +
                                                       sizeof(unsigned long));
        }
        else
        {
            pTrailer = (SProcessedTextureDataTrailer*)((unsigned char*)pRaster +
                                                       nDataSize + nTXISize +
                                                       sizeof(unsigned long));
        }
#ifdef _XBOX
        if (pTrailer->nType == 3006)
#else
        if (pTrailer->nType == RESTYPE_TPC)
#endif
        {
            ReleaseProcessedTextureInternal(pTrailer->pOwner);
            return;
        }
    }
    else if (nSize != 0)
    {
        SCompressedTextureDataTrailer* pTrailer;

        pTrailer = (SCompressedTextureDataTrailer*)((unsigned char*)pRaster -
                                                    26);
        if (pTrailer->nType == RESTYPE_DDS)
        {
            ReleaseCompressedTextureInternal(pTrailer->pOwner);
            return;
        }
    }
    else if (nBytesPerPixel == 2)
    {
        S16BitTextureDataTrailer* pTrailer;

        pTrailer = (S16BitTextureDataTrailer*)((unsigned char*)pRaster -
                                               22);
        if (pTrailer->nType == RESTYPE_4PC)
        {
            Release16BitTextureInternal(pTrailer->pOwner);
            return;
        }
    }
    else
    {

        STGATextureTrailer* pTrailer = (STGATextureTrailer*)((unsigned char*)pRaster +
                                         nBytesPerPixel * nHeight * nWidth +
                                         sizeof(unsigned long));
        if (pTrailer->nType == RESTYPE_TGA)
        {
            ReleaseTextureInternal(pTrailer->pOwner);
        }
    }
}
// PC 0x007800F0 GOG 0x0077FEC0 Xbox 0x0032E1F0
void* CAuroraInterface::GetResource(char* szName, char* szExtension, int* pnSize)
{
    char* szActualExtension;
    CExoString sName;
    char szBuffer[256];
    CAuroraModel* pModel;
    CAuroraModelX* pModelX;
    CAuroraVisibility* pVisibility;
    CAuroraProcessedTexture* pProcessedTexture;

    if (szExtension == NULL || pnSize == NULL)
    {
        return NULL;
    }
    szActualExtension = szExtension;
    if (*szExtension == '.')
    {
        szActualExtension++;
    }
    sprintf(szBuffer, "%s", szActualExtension);
    strupr(szBuffer);
    sName = szName;
    sName = sName.LowerCase();
    if (strcmp(szBuffer, "MDL") == 0)
    {
        pModel = GetModelInternal(sName, 0, NULL, NULL);
        if (pModel != NULL)
        {
            *pnSize = pModel->GetModelDataSize();
            return pModel->GetModelDataPtr();
        }
    }
    else if (strcmp(szBuffer, "MDX") == 0)
    {
        pModelX = GetModelX(sName);
        if (pModelX != NULL)
        {
            *pnSize = pModelX->GetModelDataSize();
            return pModelX->GetModelDataPtr();
        }
    }
    else if (strcmp(szBuffer, "TXI") == 0)
    {
        CAuroraTXI* pTXI = GetTXI(sName);
        if (pTXI == NULL)
        {
            pProcessedTexture = GetProcessedTexture(sName);
            if (pProcessedTexture != NULL)
            {
                *pnSize = -1 - pProcessedTexture->GetProcessedTextureTXISize();
                return pProcessedTexture->GetProcessedTextureTXIPtr();
            }
        }
        else
        {
            *pnSize = pTXI->GetTXIDataSize();
            return pTXI->GetTXIDataPtr();
        }
    }
    else if (strcmp(szBuffer, "TGA") == 0)
    {
        CAuroraTexture* pTexture = GetTexture(sName);
        if (pTexture != NULL)
        {
            *pnSize = pTexture->GetTextureDataSize();
            return pTexture->GetTextureDataPtr();
        }
    }
#ifdef _XBOX
    else if (strcmp(szBuffer, "TXB") == 0)
#else
    else if (strcmp(szBuffer, "TPC") == 0)
#endif
    {
        pProcessedTexture = GetProcessedTexture(sName);
        if (pProcessedTexture != NULL)
        {
            *pnSize = pProcessedTexture->GetProcessedTextureDataSize();
            return pProcessedTexture->GetProcessedTextureDataPtr();
        }
    }
    else if (strcmp(szBuffer, "VIS") == 0)
    {
        pVisibility = GetVisibility(sName);
        if (pVisibility != NULL)
        {
            *pnSize = pVisibility->GetVisibilityDataSize();
            return pVisibility->GetVisibilityDataPtr();
        }
    }
    return NULL;
}
// PC 0x007803A0 GOG 0x00780170 Xbox 0x0032E4A0
void CAuroraInterface::ReleaseResource(void* pResource, int nSize)
{
    int nTextureType;

    unsigned char* pData = (unsigned char*)pResource;
    if (nSize >= 0)
    {
        pData -= 6;
        unsigned short nType = *(unsigned short*)pData;
        pData += sizeof(unsigned short);
        switch (nType)
        {
        case RESTYPE_MDL:
            ReleaseModelInternal(*(CAuroraModel**)pData);
            break;
        case RESTYPE_TXI:
            ReleaseTXIInternal(*(CAuroraTXI**)pData);
            break;
        case RESTYPE_VIS:
            ReleaseVisibilityInternal(*(CAuroraVisibility**)pData);
            break;
        case RESTYPE_MDX:
            ReleaseModelXInternal(*(CAuroraModelX**)pData);
            break;
        }
    }
    else
    {
        pData -= nSize;
        pData += 3;
        nTextureType = *(unsigned short*)pData;
        pData += sizeof(unsigned short);
#ifdef _XBOX
        if (nTextureType >= 3006 && nTextureType <= 3007)
#else
        if (nTextureType >= 3006 && nTextureType <= RESTYPE_TPC)
#endif
        {
            ReleaseProcessedTextureInternal(*(CAuroraProcessedTexture**)pData);
        }
    }
}
// PC 0x00780430 GOG 0x00780200 Xbox 0x0032E530
int CAuroraInterface::ReadRasterHeader(char* szName, int* pnWidth,
                                       int* pnHeight, int* pnFormat)
{
    if (strlen(szName) > 16)
    {
        return 0;
    }
    CAuroraTexture texture(szName, FALSE);
    return texture.ReadTextureHeader(pnWidth, pnHeight, pnFormat);
}
// PC 0x007804E0 GOG 0x007802B0 Xbox 0x0032E5A0
int CAuroraInterface::ReadProcessedRasterHeader(char* szName, int* pnWidth,
                                                int* pnHeight, char* pnFormat,
                                                int* pnSize, int* pnTXISize,
                                                float* pfAlpha, char* pnMips)
{
    if (strlen(szName) > 16)
    {
        return 0;
    }
    CAuroraProcessedTexture texture(szName, FALSE);
    return texture.ReadProcessedTextureHeader(
        pnWidth, pnHeight, pnFormat, pnSize, pnTXISize, pfAlpha, pnMips);
}
// PC 0x007805A0 GOG 0x00780370 Xbox 0x0032E620
int CAuroraInterface::ReadCompressedRasterHeader(char* szName, int* pnWidth,
                                                 int* pnHeight, int* pnFormat,
                                                 int* pnSize, float* pfAlpha)
{
    if (strlen(szName) > 16)
    {
        return 0;
    }
    CAuroraCompressedTexture texture(szName, FALSE);
    return texture.ReadTextureHeader(pnWidth, pnHeight, pnFormat, pnSize,
                                     pfAlpha);
}
// PC 0x00780650 GOG 0x00780420 Xbox 0x0032E690
int CAuroraInterface::Get16BitRasterHeader(char* szName, int* pnWidth,
                                           int* pnHeight, float* pfAlpha,
                                           int* pnFormat)
{
    if (strlen(szName) > 16)
    {
        return 0;
    }
    CAurora16BitTexture texture(szName, FALSE);
    return texture.ReadTextureHeader(pnWidth, pnHeight, pfAlpha, pnFormat);
}
// PC 0x00780700 GOG 0x007804D0
int CAuroraInterface::LoadTexturePack(unsigned char nPack,
                                      const CExoString& sName)
{
    if (nPack >= 4)
    {
        return 0;
    }
    if (sName.GetLength() == 0)
    {
        return 0;
    }
    if (!g_pExoResMan->AddEncapsulatedResourceFile(sName, 2))
    {
        return 0;
    }
    m_pCurrentTexturePack[nPack] = sName;
    return 1;
}
// PC 0x00780760 GOG 0x00780530
int CAuroraInterface::UnloadTexturePack(unsigned char nPack)
{
    CExoString sName;

    if (nPack >= 4)
    {
        return 0;
    }
    sName = m_pCurrentTexturePack[nPack];
    if (sName.GetLength() != 0)
    {
        if (!g_pExoResMan->RemoveEncapsulatedResourceFile(sName))
        {
            return 0;
        }
        m_pCurrentTexturePack[nPack] = "";
    }
    return 1;
}
// PC 0x00780850 GOG 0x00780620
CExoString CAuroraInterface::GetCurrentTexturePack(unsigned char nPack)
{
    if (nPack >= 4)
    {
        return NULL;
    }
    return m_pCurrentTexturePack[nPack];
}

#ifndef _XBOX
int CAuroraInterface::GetNearestVideoMode(unsigned long nWidth,  // PC 0x00780890 GOG 0x00780660
                                          unsigned long nHeight,
                                          unsigned char nBitsPerPixel,
                                          unsigned long nRefreshRate)
{
    DWORD nMode;
    int nBestMode;
    DEVMODEA mode;
    DEVMODEA bestMode;

    memset(&bestMode, 0, sizeof(bestMode));
    memset(&mode, 0, sizeof(mode));
    nMode = 0;
    mode.dmSize = sizeof(mode);
    nBestMode = -1;
    while (EnumDisplaySettingsA(NULL, nMode, &mode))
    {
        if (mode.dmPelsWidth >= VIDEO_MIN_WIDTH &&
            mode.dmPelsHeight >= VIDEO_MIN_HEIGHT &&
            mode.dmBitsPerPel >= VIDEO_MIN_BITS_PER_PIXEL &&
            (mode.dmDisplayFrequency >= VIDEO_MIN_REFRESH_RATE ||
             mode.dmDisplayFrequency == VIDEO_REFRESH_DEFAULT ||
             mode.dmDisplayFrequency == VIDEO_REFRESH_DEFAULT_ALTERNATE) &&
            mode.dmDisplayFrequency <= VIDEO_MAX_REFRESH_RATE)
        {
            int nBitDifference = abs(mode.dmBitsPerPel - nBitsPerPixel);
            int nBestBitDifference = abs(bestMode.dmBitsPerPel - nBitsPerPixel);
            if (nBitDifference < nBestBitDifference)
            {
                memcpy(&bestMode, &mode, sizeof(mode));
                nBestMode = nMode;
            }
            else if (nBitDifference == nBestBitDifference)
            {
                int nWidthDifference = abs(mode.dmPelsWidth - nWidth);
                int nBestWidthDifference = abs(bestMode.dmPelsWidth - nWidth);
                if (nWidthDifference < nBestWidthDifference)
                {
                    memcpy(&bestMode, &mode, sizeof(mode));
                    nBestMode = nMode;
                }
                else if (nWidthDifference == nBestWidthDifference)
                {
                    int nHeightDifference = abs(mode.dmPelsHeight - nHeight);
                    int nBestHeightDifference =
                        abs(bestMode.dmPelsHeight - nHeight);
                    if (nHeightDifference < nBestHeightDifference)
                    {
                        memcpy(&bestMode, &mode, sizeof(mode));
                        nBestMode = nMode;
                    }
                    else if (nHeightDifference == nBestHeightDifference)
                    {
                        int nRefreshDifference =
                            abs(mode.dmDisplayFrequency - nRefreshRate);
                        int nBestRefreshDifference =
                            abs(bestMode.dmDisplayFrequency - nRefreshRate);
                        if (nRefreshDifference < nBestRefreshDifference)
                        {
                            memcpy(&bestMode, &mode, sizeof(mode));
                            nBestMode = nMode;
                        }
                    }
                }
            }
        }
        memset(&mode, 0, sizeof(mode));
        nMode++;
        mode.dmSize = sizeof(mode);
    }
    return nBestMode;
}
#endif

#ifndef _XBOX
int CAuroraInterface::GetExactVideoMode(unsigned long nWidth,  // PC 0x00780A30 GOG 0x00780800
                                        unsigned long nHeight,
                                        unsigned char nBitsPerPixel,
                                        unsigned long nRefreshRate)
{
    DEVMODEA mode;

    memset(&mode, 0, sizeof(mode));
    DWORD nMode = 0;
    mode.dmSize = sizeof(mode);
    if (EnumDisplaySettingsA(NULL, 0, &mode))
    {
        while (mode.dmPelsWidth != nWidth || mode.dmPelsHeight != nHeight ||
               mode.dmBitsPerPel != nBitsPerPixel ||
               (mode.dmDisplayFrequency != nRefreshRate &&
                mode.dmDisplayFrequency != VIDEO_REFRESH_DEFAULT &&
                mode.dmDisplayFrequency != VIDEO_REFRESH_DEFAULT_ALTERNATE) ||
               !(mode.dmDisplayFrequency <= VIDEO_MAX_REFRESH_RATE))
        {
            memset(&mode, 0, sizeof(mode));
            nMode++;
            mode.dmSize = sizeof(mode);
            if (!EnumDisplaySettingsA(NULL, nMode, &mode))
            {
                return -1;
            }
        }
        return nMode;
    }
    return -1;
}
#else

int CAuroraInterface::GetExactVideoMode(unsigned long nWidth,  // Xbox 0x000A7970
                                        unsigned long nHeight,
                                        unsigned char nBitsPerPixel,
                                        unsigned long nRefreshRate)
{
    return 1;
}
#endif
// PC 0x00780B70 GOG 0x00780940 Xbox 0x0032E700
CAuroraInterface::~CAuroraInterface()
{
    CAuroraModel* pModel;

    while (m_lstRequestedModel.GetHeadPos() != NULL)
    {
        pModel = m_lstRequestedModel.RemoveHead();
        if (pModel != NULL)
        {
            pModel->Unload();
            delete pModel;
        }
    }
    AurClearPalette();
}

// Dead code: not in the PC executable
int CAuroraInterface::GetHighestPriorityTextureFormat(
    CResRef resRef, BOOL bDDS, int b4PC, BOOL bTGA, BOOL bTPC)
{
    unsigned long nDDS = CExoResMan::TABLE_NONE;
    unsigned long n4PC = CExoResMan::TABLE_NONE;
    unsigned long nTGA = CExoResMan::TABLE_NONE;
    unsigned long nTPC = CExoResMan::TABLE_NONE;

    if (bTPC && !g_pExoResMan->Exists(resRef, RESTYPE_TPC, &nTPC))
    {
        nTPC = CExoResMan::TABLE_NONE;
    }
    if (bDDS && !g_pExoResMan->Exists(resRef, RESTYPE_DDS, &nDDS))
    {
        nDDS = CExoResMan::TABLE_NONE;
    }
    if (b4PC && !g_pExoResMan->Exists(resRef, RESTYPE_4PC, &n4PC))
    {
        n4PC = CExoResMan::TABLE_NONE;
    }
    if (bTGA && !g_pExoResMan->Exists(resRef, RESTYPE_TGA, &nTGA))
    {
        nTGA = CExoResMan::TABLE_NONE;
    }
    if (bTPC && nTPC == CExoResMan::TABLE_DIRECTORY)
    {
        return RESTYPE_TPC;
    }
    if (bDDS && nDDS == CExoResMan::TABLE_DIRECTORY)
    {
        return RESTYPE_DDS;
    }
    if (b4PC && n4PC == CExoResMan::TABLE_DIRECTORY)
    {
        return RESTYPE_4PC;
    }
    if (bTGA && nTGA == CExoResMan::TABLE_DIRECTORY)
    {
        return RESTYPE_TGA;
    }
    if (bTPC && nTPC == CExoResMan::TABLE_RESOURCE_IMAGE)
    {
        return RESTYPE_TPC;
    }
    if (bDDS && nDDS == CExoResMan::TABLE_RESOURCE_IMAGE)
    {
        return RESTYPE_DDS;
    }
    if (b4PC && n4PC == CExoResMan::TABLE_RESOURCE_IMAGE)
    {
        return RESTYPE_4PC;
    }
    if (bTGA && nTGA == CExoResMan::TABLE_RESOURCE_IMAGE)
    {
        return RESTYPE_TGA;
    }
    if (bTPC && nTPC == CExoResMan::TABLE_ENCAPSULATED)
    {
        return RESTYPE_TPC;
    }
    if (bDDS && nDDS == CExoResMan::TABLE_ENCAPSULATED)
    {
        return RESTYPE_DDS;
    }
    if (b4PC && n4PC == CExoResMan::TABLE_ENCAPSULATED)
    {
        return RESTYPE_4PC;
    }
    if (bTGA && nTGA == CExoResMan::TABLE_ENCAPSULATED)
    {
        return RESTYPE_TGA;
    }
    if (bTPC && nTPC == CExoResMan::TABLE_KEY)
    {
        return RESTYPE_TPC;
    }
    if (bDDS && nDDS == CExoResMan::TABLE_KEY)
    {
        return RESTYPE_DDS;
    }
    if (b4PC && n4PC == CExoResMan::TABLE_KEY)
    {
        return RESTYPE_4PC;
    }
    if (bTGA && nTGA == CExoResMan::TABLE_KEY)
    {
        return RESTYPE_TGA;
    }
    return 0;
}

// Dead code: not in the PC executable
unsigned char* CAuroraInterface::GetFontRaster(char* sFileName, void** ppFontData, int* pWidth,
                                               int* pHeight, int* pBPP)
{
    CAuroraFontTexture* pTexture = GetFontTextureInternal(sFileName);
    if (pTexture == NULL)
    {
        return NULL;
    }
    unsigned long nWidth;
    unsigned long nHeight;
    unsigned char nBitsPerPixel;
    *ppFontData = pTexture->GetFontDataPtr();
    pTexture->GetFontTextureAttrib(&nWidth, &nHeight, &nBitsPerPixel);
    *pWidth = nWidth;
    *pHeight = nHeight;
    *pBPP = nBitsPerPixel >> 3;
    return pTexture->GetFontTextureDataPtr();
}

// Dead code: not in the PC executable
void CAuroraInterface::ReleaseFontRaster(void* pRaster)
{
    unsigned long nGlyphs = *(unsigned long*)pRaster;
    SFontTextureDataTrailer* pTrailer =
        (SFontTextureDataTrailer*)((unsigned char*)pRaster + FNT_FONT_INFO_OFFSET +
                                   FNT_GLYPH_SIZE * nGlyphs);
    if (pTrailer->nType == RESTYPE_FNT)
    {
        ReleaseFontTextureInternal(pTrailer->pOwner);
    }
}

// PC 0x00780BB0 GOG 0x00780980 Xbox 0x0032E740
unsigned char* CAuroraInterface::GetCompressedRaster(char* szName, int* pnWidth,
                                          int* pnHeight, int* pnBpp,
                                          int* pnSize, float* pfAlpha)
{
    if (AURORAINTERFACE_DEBUG)
    {
        EXOLOG("CAuroraInterface::GetCompressedRaster() resident %d\n", RenderInterface::IsResident(szName));
    }
    CAuroraCompressedTexture* pTexture;
    unsigned char nBitsPerPixel;
    int nWidth;
    int nHeight;
    int nDataSize;
    float fAlpha;
    if (GetHighestPriorityTextureFormat(szName, TRUE, 1, TRUE, FALSE) !=
        RESTYPE_DDS)
    {
        return NULL;
    }
    {
        CExoString sName(szName);
        pTexture = GetCompressedTexture(sName);
    }
    if (pTexture == NULL)
    {
        return NULL;
    }
    pTexture->GetCompressedTextureAttrib(
        (unsigned long*)&nWidth, (unsigned long*)&nHeight, &nBitsPerPixel,
        (unsigned long*)&nDataSize, &fAlpha);
    *pnWidth = nWidth;
    *pnHeight = nHeight;
    *pnBpp = nBitsPerPixel;
    *pnSize = nDataSize;
    *pfAlpha = fAlpha;
    return pTexture->GetCompressedTextureDataPtr();
}
// PC 0x00780D40 GOG 0x00780B10 Xbox 0x0032E8A0
unsigned char* CAuroraInterface::GetProcessedRaster(char* szName, int* pnWidth,
                                         int* pnHeight, char* pnBpp,
                                         int* pnSize, int* pnTXISize,
                                         int* pnMips, float* pfAlpha,
                                         char* pnFormat)
{
    if (AURORAINTERFACE_DEBUG)
    {
        EXOLOG("CAuroraInterface::GetProcessedRaster() resident %d\n", RenderInterface::IsResident(szName));
    }
    CAuroraProcessedTexture* pTexture;
    if (GetHighestPriorityTextureFormat(szName, TRUE, 1, TRUE, TRUE) !=
        RESTYPE_TPC)
    {
        return NULL;
    }
    {
        CExoString sName(szName);
        pTexture = GetProcessedTexture(sName);
    }
    if (pTexture == NULL)
    {
        return NULL;
    }
    pTexture->GetProcessedTextureAttrib(pnWidth, pnHeight, pnBpp, pnSize,
                                        pnTXISize, pnMips, pfAlpha, pnFormat);
    return pTexture->GetProcessedTextureDataPtr();
}
// PC 0x007811F0 GOG 0x00780FC0 Xbox 0x0032EBD0
CAuroraInterface::CAuroraInterface()
{
    AurGetResource = GetResource;
    AurReleaseResource = ReleaseResource;
    AurGetRaster = GetRaster;
    AurGetRasterHeader = ReadRasterHeader;
    AurReleaseRaster = ReleaseRaster;
    AurGetLayeredRaster = GetLayeredRaster;
    AurReleaseLayeredRaster = ReleaseLayeredRaster;
    AurGetS3TCImage = GetCompressedRaster;
    AurGetS3TCHeader = ReadCompressedRasterHeader;
    AurGet16BitRaster = Get16BitRaster;
    AurGet16BitRasterHeader = Get16BitRasterHeader;
    AurGetProcessedRaster = GetProcessedRaster;
    AurGetProcessedRasterHeader = ReadProcessedRasterHeader;
    AurTextureSetDim(0, 0);
    AurTextureSetMem(g_nMaxTexMem);
}
// PC 0x00780EE0 GOG 0x00780CB0 Xbox 0x0032EA10
unsigned char* CAuroraInterface::Get16BitRaster(char* szName, int* pnWidth, int* pnHeight,
                                     float* pfAlpha, int* pnFormat)
{
    if (AURORAINTERFACE_DEBUG)
    {
        EXOLOG("CAuroraInterface::Get16BitRaster() resident %d\n", RenderInterface::IsResident(szName));
    }
    CAurora16BitTexture* pTexture;
    int nWidth;
    int nHeight;
    float fAlpha;
    int nTextureFormat;
    if (GetHighestPriorityTextureFormat(szName, FALSE, 1, TRUE, FALSE) !=
        RESTYPE_4PC)
    {
        return NULL;
    }
    {
        CExoString sName(szName);
        pTexture = Get16BitTexture(sName);
    }
    if (pTexture == NULL)
    {
        return NULL;
    }
    pTexture->GetTextureAttrib((unsigned long*)&nWidth,
                               (unsigned long*)&nHeight, &fAlpha,
                               &nTextureFormat);
    *pnWidth = nWidth;
    *pnHeight = nHeight;
    *pfAlpha = fAlpha;
    *pnFormat = nTextureFormat;
    return pTexture->GetTextureDataPtr();
}
// PC 0x00781030 GOG 0x00780E00
int CAuroraInterface::SetTexturePack(unsigned char nPack,
                                     const CExoString& sName)
{
    if (AURORAINTERFACE_DEBUG)
    {
        EXOLOG("CAuroraInterface::SetTexturePack() resident %d\n", RenderInterface::IsResident(sName.CStr()));
    }
    BOOL bSameTexturePack;

    if (nPack >= 4)
    {
        return 0;
    }
    bSameTexturePack = sName == GetCurrentTexturePack(nPack);
    if (bSameTexturePack)
    {
        return 1;
    }
    if (UnloadTexturePack(nPack) == 0)
    {
        return 0;
    }
    return LoadTexturePack(nPack, sName);
}
// PC 0x00781100 GOG 0x00780ED0 Xbox 0x0032EB20
void CAuroraInterface::RequestModel(char* szName)
{
    BOOL bNew;
    CExoLinkedListNode* pPosition;
    CAuroraModel* pModel;

    bNew = FALSE;
    {
        CExoString sName(szName);
        pModel = GetModelInternal(sName, 1, &bNew, &pPosition);
    }
    if (pModel != NULL)
    {
        if (bNew)
        {
            if (pPosition != NULL)
            {
                m_lstRequestedModel.AddBefore(pModel, pPosition);
            }
            else
            {
                m_lstRequestedModel.AddTail(pModel);
            }
        }
    }
}

#ifndef _XBOX
// Dead code: not in the PC executable
int CAuroraInterface::GetVideoModes(CExoArrayList<CExoString>& lstNames,
                                    CExoArrayList<unsigned long>& lstModes,
                                    unsigned char nBitsPerPixel)
{
    CExoString sMode;
    DEVMODEA mode;
    int nModes = 0;
    DWORD nMode = 0;

    memset(&mode, 0, sizeof(mode));
    mode.dmSize = sizeof(mode);
    while (EnumDisplaySettingsA(NULL, nMode, &mode))
    {
        if (mode.dmPelsWidth >= VIDEO_MIN_WIDTH &&
            mode.dmPelsHeight >= VIDEO_MIN_HEIGHT &&
            (mode.dmDisplayFrequency >= VIDEO_MIN_REFRESH_RATE ||
             mode.dmDisplayFrequency == VIDEO_REFRESH_DEFAULT ||
             mode.dmDisplayFrequency == VIDEO_REFRESH_DEFAULT_ALTERNATE) &&
            (nBitsPerPixel != 0 ? mode.dmBitsPerPel == nBitsPerPixel
                                : mode.dmBitsPerPel >= VIDEO_MIN_BITS_PER_PIXEL))
        {
            if (mode.dmDisplayFrequency != VIDEO_REFRESH_DEFAULT)
            {
                sMode.Format("%ix%i %ihz", mode.dmPelsWidth, mode.dmPelsHeight,
                             mode.dmDisplayFrequency);
            }
            else
            {
                sMode.Format("%ix%i", mode.dmPelsWidth, mode.dmPelsHeight);
            }
            lstNames.Add(sMode);
            lstModes.Add(nMode);
            nModes++;
        }
        memset(&mode, 0, sizeof(mode));
        mode.dmSize = sizeof(mode);
        nMode++;
    }
    return nModes;
}
#endif

// PC 0x007811B0 GOG 0x00780F80 Xbox 0x0032EB90
int CAuroraInterface::IsResident(char* szName)
{
    return RenderInterface::IsResident(szName);
}

namespace RenderInterface
{
inline bool IsResident(char* szName)
{
    return szName != NULL && stricmp(szName, "NULL") != 0
               ? (unsigned char)(BinaryFindModel(szName) != NULL)
               : (unsigned char)false;
}
}

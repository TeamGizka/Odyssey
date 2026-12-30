#include "aurorainterface.h"
#include <stdio.h>

#define PACKED_TEXTURE_TAG          0x204B4150  // 'PAK '

// PC 0x00640F00
template CResHelper<CResTGA, RESTYPE_TGA>::~CResHelper<CResTGA, RESTYPE_TGA>();

// PC 0x00640F50
template void CResHelper<CResTGA, RESTYPE_TGA>::SetResRef(const CResRef& cResRef, BOOL bRequest);

// PC 0x00641100
CAuroraTexture::CAuroraTexture(CResRef cResRef, BOOL bAutoRequest)
{
    m_bLoaded = FALSE;
    SetResRef(cResRef, bAutoRequest);
}

// PC 0x00641180
CAuroraTexture::~CAuroraTexture()
{
    UnloadTexture();
}

// PC 0x00640D50
BOOL CAuroraTexture::GetTextureAttrib(unsigned long* pnWidth, unsigned long* pnHeight, unsigned char* pnDepth)
{
    if (!m_bLoaded)
    {
        return FALSE;
    }
    return m_pRes->GetTGAAttrib(pnWidth, pnHeight, pnDepth);
}

BOOL CAuroraTexture::CopyTextureData(unsigned char* pData)
{
    if (!m_bLoaded)
    {
        return FALSE;
    }
    return m_pRes->CopyTGAData(pData);
}

// PC 0x00640D70
unsigned char* CAuroraTexture::GetTextureDataPtr()
{
    if (!m_bLoaded)
    {
        return NULL;
    }
    return m_pRes->GetTGADataPtr();
}

// PC 0x00640D90
unsigned long CAuroraTexture::GetTextureDataSize()
{
    if (!m_bLoaded)
    {
        return 0;
    }
    return m_pRes->GetTGASize();
}

// PC 0x00640DB0
BOOL CAuroraTexture::LoadTexture()
{
    unsigned long nWidth;
    unsigned long nHeight;
    unsigned char nDepth;

    if (!m_pRes->Demand())
    {
        return FALSE;
    }
    m_pRes->GetTGAAttrib(&nWidth, &nHeight, &nDepth);
    if (nDepth != 8 && nDepth != 24 && nDepth != 32)
    {
        m_pRes->Release();
        return FALSE;
    }
    unsigned char* pData = m_pRes->GetTGADataPtr();
    int nBytesPerPixel = nDepth >> 3;
    unsigned int nDataSize = nBytesPerPixel * nWidth * nHeight;
    if (pData == NULL || m_pRes->GetTGASize() < nDataSize)
    {
        m_pRes->Release();
        return FALSE;
    }
    SResourceHelperInfo* pTrailer = (SResourceHelperInfo*)(pData + nBytesPerPixel * nWidth * nHeight + 4);
    pTrailer->pOwner = this;
    pTrailer->nType = RESTYPE_TGA;
    m_bLoaded = TRUE;
    return TRUE;
}

void CAuroraTexture::PackAndSave(char* sFileName)
{
    if (m_pRes->Demand())
    {
        unsigned long nWidth;
        unsigned long nHeight;
        unsigned char nDepth;

        m_pRes->GetTGAAttrib(&nWidth, &nHeight, &nDepth);
        unsigned int nLayers = nHeight / nWidth;
        if (nDepth == 8)
        {
            unsigned char* pTGAData = new unsigned char[m_pRes->GetTGASize()];
            m_pRes->CopyTGAData(pTGAData);
            unsigned int nPackedSize = 2 * nWidth * nWidth;
            unsigned char* pPacked = new unsigned char[nPackedSize];
            unsigned int nSource = 0;
            unsigned int nIndex = 0;
            unsigned int nRow;
            unsigned int nColumn;

            for (nRow = 0; nRow < nWidth; nRow++)
            {
                for (nColumn = 0; nColumn < nWidth; nColumn++)
                {
                    pPacked[nIndex++] = 0xFF;
                    pPacked[nIndex++] = 0;
                }
            }
            for (unsigned int nLayer = 0; nLayer < nLayers; nLayer++)
            {
                nIndex = 0;
                for (nRow = 0; nRow < nWidth; nRow++)
                {
                    for (nColumn = 0; nColumn < nWidth; nColumn++)
                    {
                        unsigned char nValue = pTGAData[nSource++];
                        if (nValue != 0xFF)
                        {
                            pPacked[nIndex] = nValue;
                            pPacked[nIndex + 1] = nLayer;
                        }
                        nIndex += 2;
                    }
                }
            }
            TGAHeader* pHeader = m_pRes->GetTGAHeaderPtr();
            FILE* pFile = fopen(sFileName, "wb");
            nHeight = PACKED_TEXTURE_TAG;
            fwrite(&nHeight, 4, 1, pFile);
            nHeight = 1;
            fwrite(&nHeight, 4, 1, pFile);
            nHeight = pHeader->nHeight / pHeader->nWidth;
            fwrite(&nHeight, 4, 1, pFile);
            nHeight = 0;
            fwrite(&nHeight, 4, 1, pFile);
            fwrite(&nWidth, 4, 1, pFile);
            fwrite(&nWidth, 4, 1, pFile);
            fwrite(pPacked, nPackedSize, 1, pFile);
            fclose(pFile);
            delete[] pTGAData;
            delete[] pPacked;
            m_pRes->Release();
        }
    }
}

// PC 0x00640E70
void CAuroraTexture::UnloadTexture()
{
    if (m_bLoaded)
    {
        m_bLoaded = FALSE;
        m_pRes->Release();
    }
}

// PC 0x00640E90
BOOL CAuroraTexture::ReadTextureHeader(int* pnWidth, int* pnHeight, int* pnBytesPerPixel)
{
    char pHeaderData[sizeof(TGAHeader)];

    if (m_pRes == NULL)
    {
        return FALSE;
    }
    if (!m_pRes->ReadRaw(sizeof(TGAHeader), pHeaderData))
    {
        return FALSE;
    }
    TGAHeader* pHeader = (TGAHeader*)pHeaderData;
    *pnWidth = pHeader->nWidth;
    *pnHeight = pHeader->nHeight;
    *pnBytesPerPixel = pHeader->nBitsPerPixel >> 3;
    return TRUE;
}

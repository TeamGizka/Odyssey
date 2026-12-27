#include "aurorainterface.h"

// PC 0x00640D50
BOOL CAuroraTexture::GetTextureAttrib(unsigned int* pnWidth, unsigned int* pnHeight, unsigned char* pnDepth)
{
    if (!m_bLoaded)
    {
        return FALSE;
    }
    return m_pRes->GetTGAAttrib(pnWidth, pnHeight, pnDepth);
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
unsigned int CAuroraTexture::GetTextureDataSize()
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
    unsigned int nWidth;
    unsigned int nHeight;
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
    if (m_pRes->ReadRaw(sizeof(TGAHeader), pHeaderData) == 0)
    {
        return FALSE;
    }
    TGAHeader* pHeader = (TGAHeader*)pHeaderData;
    *pnWidth = pHeader->nWidth;
    *pnHeight = pHeader->nHeight;
    *pnBytesPerPixel = pHeader->nBitsPerPixel >> 3;
    return TRUE;
}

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

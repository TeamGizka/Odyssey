#include "aurorainterface.h"
#include "../Math3D/math3d.h"

#define TEXTURE_FACE_ALIGNMENT      128

int AurTextureSizeofMipLevel(int nWidth, int nHeight, int nBlockSize);

// PC 0x006415B0
template void CResHelper<CResTXB, RESTYPE_TXB>::SetResRef(const CResRef& cResRef, BOOL bRequest);

// PC 0x00641770
CAuroraProcessedTexture::CAuroraProcessedTexture(CResRef cResRef, BOOL bAutoRequest)
{
    SetResRef(cResRef, bAutoRequest);
}

// PC 0x00641560
CAuroraProcessedTexture::~CAuroraProcessedTexture()
{
}

// PC 0x00641240
BOOL CAuroraProcessedTexture::GetProcessedTextureAttrib(int* pnWidth, int* pnHeight, char* pnEncoding,
                                                        int* pnCompressedSize, int* pnDataSize, int* pnTXISize,
                                                        int* pnTextureType, float* pfAlphaBlending,
                                                        float* pfBumpMapScale, char* pnMipMapCount)
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->GetTXBAttrib(pnWidth, pnHeight, pnEncoding, pnCompressedSize, pnDataSize, pnTXISize,
                                    pnTextureType, pfAlphaBlending, pfBumpMapScale, pnMipMapCount);
    }
    return FALSE;
}

// PC 0x006412A0
unsigned char* CAuroraProcessedTexture::GetProcessedTextureDataPtr()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->GetTXBDataPtr();
    }
    return NULL;
}

// PC 0x006412D0
int CAuroraProcessedTexture::GetProcessedTextureDataSize()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->GetTXBSize();
    }
    return 0;
}

// PC 0x00641300
unsigned char* CAuroraProcessedTexture::GetProcessedTextureTXIPtr()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->GetTXBTXIPtr();
    }
    return NULL;
}

// PC 0x00641330
int CAuroraProcessedTexture::GetProcessedTextureTXISize()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->GetTXBTXISize();
    }
    return 0;
}

// PC 0x00641360
BOOL CAuroraProcessedTexture::LoadTexture()
{
    int nWidth;
    int nHeight;
    char nEncoding;
    int nCompressedSize;
    int nDataSize;
    int nTXISize;
    int nTextureType = 0;
    float fAlphaBlending;
    float fBumpMapScale;
    char nMipMapCount;
    int nSize = 0;

    if (!m_pRes->Demand())
    {
        return FALSE;
    }
    m_pRes->GetTXBAttrib(&nWidth, &nHeight, &nEncoding, &nCompressedSize, &nDataSize, &nTXISize, &nTextureType,
                         &fAlphaBlending, &fBumpMapScale, &nMipMapCount);
    if (nEncoding != CResTPC::TPC_ENCODING_SINGLE_CHANNEL && nEncoding != CResTPC::TPC_ENCODING_RGB && nEncoding != CResTPC::TPC_ENCODING_RGBA)
    {
        m_pRes->Release();
        return FALSE;
    }
    unsigned char* pData = m_pRes->GetTXBDataPtr();
    if (pData == NULL)
    {
        m_pRes->Release();
        return FALSE;
    }
    if (nCompressedSize != 0)
    {
        nSize = nCompressedSize;
    }
    else
    {
        nSize = nDataSize;
    }
    SResourceHelperInfo* pTrailer = (SResourceHelperInfo*)(pData + m_pRes->GetTXBTXISize() + nSize + 4);
    pTrailer->pOwner = this;
    pTrailer->nType = RESTYPE_TXB;
    return TRUE;
}

// PC 0x00641430
void CAuroraProcessedTexture::UnloadTexture()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        m_pRes->Release();
    }
}

// PC 0x00641450
BOOL CAuroraProcessedTexture::ReadProcessedTextureHeader(int* pnWidth, int* pnHeight, char* pnEncoding,
                                                         int* pnCompressedSize, int* pnDataSize,
                                                         float* pfAlphaBlending, float* pfBumpMapScale,
                                                         char* pnMipMapCount)
{
    char pHeaderData[sizeof(TXBHeader)];

    if (m_pRes == NULL)
    {
        return FALSE;
    }
    if (!m_pRes->ReadRaw(sizeof(TXBHeader), pHeaderData))
    {
        return FALSE;
    }
    TXBHeader* pHeader = (TXBHeader*)pHeaderData;
    *pnWidth = pHeader->m_nWidth;
    *pnHeight = pHeader->m_nHeight;
    *pfAlphaBlending = pHeader->m_fAlphaBlending;
    *pfBumpMapScale = pHeader->m_fBumpMapScale;
    *pnMipMapCount = pHeader->m_nMipMapCount;
    if (pHeader->m_bEncodingGray)
    {
        *pnEncoding = CResTPC::TPC_ENCODING_SINGLE_CHANNEL;
    }
    else if (pHeader->m_bEncodingRGB)
    {
        *pnEncoding = CResTPC::TPC_ENCODING_RGB;
    }
    else if (pHeader->m_bEncodingRGBA)
    {
        *pnEncoding = CResTPC::TPC_ENCODING_RGBA;
    }
    if (!pHeader->m_bCompressed)
    {
        *pnDataSize = pHeader->m_nDataSize;
        *pnCompressedSize = 0;
    }
    else
    {
        *pnDataSize = 0;
        *pnCompressedSize = pHeader->m_nDataSize;
    }
    return TRUE;
}

unsigned char* CAuroraProcessedTexture::GetPtrToResHelperInfo()
{
    if (m_pRes == NULL || m_pRes->GetDemands() < 1)
    {
        return NULL;
    }
    unsigned char* pData = GetProcessedTextureDataPtr();
    return GetTextureSize() + GetProcessedTextureTXISize() + pData + 4;
}

int CAuroraProcessedTexture::GetTextureSize()
{
    int nWidth;
    int nHeight;
    char nEncoding;
    int nCompressedSize;
    int nDataSize;
    int nTXISize;
    int nTextureType;
    float fAlphaBlending;
    float fBumpMapScale;
    char nMipMapCount;
    int nFaces = 1;
    int nSize;

    GetProcessedTextureAttrib(&nWidth, &nHeight, &nEncoding, &nCompressedSize, &nDataSize, &nTXISize, &nTextureType,
                              &fAlphaBlending, &fBumpMapScale, &nMipMapCount);
    if (nCompressedSize == 0)
    {
        return nDataSize;
    }
    int nBlockSize = nEncoding == CResTPC::TPC_ENCODING_RGBA ? CResTPC::TPC_COMPRESSED_RGBA_BLOCK_SIZE : CResTPC::TPC_COMPRESSED_RGB_BLOCK_SIZE;
    nSize = nCompressedSize;
    int nMipWidth = nWidth;
    int nMipHeight = nHeight;
    if (nMipHeight / nMipWidth == CResTPC::TPC_CUBE_FACE_COUNT)
    {
        nFaces = CResTPC::TPC_CUBE_FACE_COUNT;
        nMipHeight /= CResTPC::TPC_CUBE_FACE_COUNT;
    }
    for (int nMipMap = 0; nMipMap < nMipMapCount - 1; nMipMap++)
    {
        nMipWidth >>= 1;
        nMipHeight >>= 1;
        nSize += AurTextureSizeofMipLevel(nMipWidth, nMipHeight, nBlockSize);
    }
    if (nFaces == CResTPC::TPC_CUBE_FACE_COUNT)
    {
        nSize += (TEXTURE_FACE_ALIGNMENT - nSize % TEXTURE_FACE_ALIGNMENT) % TEXTURE_FACE_ALIGNMENT;
        nSize *= CResTPC::TPC_CUBE_FACE_COUNT;
    }
    return nSize;
}

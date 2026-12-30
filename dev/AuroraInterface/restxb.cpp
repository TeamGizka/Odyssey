#include "exoresman.h"

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0064F980
CResTXB::CResTXB()
{
    m_bCompressed = FALSE;
    m_bServiced = FALSE;
    m_nUncompressedSize = 0;
    m_nCompressedSize = 0;
    m_nTXISize = 0;
    m_pData = NULL;
    m_pHeader = NULL;
    m_pTXI = NULL;
    m_bAllocSuffix = TRUE;
}
// PC 0x0064F9C0
CResTXB::~CResTXB()
{
}
// PC 0x0064F9D0
BOOL CResTXB::GetTXBAttrib(int* pnWidth, int* pnHeight, char* pnFormat,
                           int* pnCompressedSize, int* pnUncompressedSize,
                           int* pnRemainingSize, int* pnTextureType,
                           float* pfAlphaBlending, float* pfBumpMapScale,
                           char* pnMipMapCount)
{
    if (m_pHeader == NULL)
    {
        return FALSE;
    }

    *pnWidth = m_pHeader->m_nWidth;
    *pnHeight = m_pHeader->m_nHeight;
    *pfAlphaBlending = m_pHeader->m_fAlphaBlending;
    *pfBumpMapScale = m_pHeader->m_fBumpMapScale;
    *pnMipMapCount = m_pHeader->m_nMipMapCount;
    *pnCompressedSize = m_nCompressedSize;
    *pnUncompressedSize = m_nUncompressedSize;
    *pnRemainingSize = m_nTXISize;
    *pnTextureType = m_pHeader->m_nTextureType;
    if (m_pHeader->m_bEncodingGray)
    {
        *pnFormat = CResTPC::TPC_ENCODING_SINGLE_CHANNEL;
        return TRUE;
    }
    else
    {
        if (m_pHeader->m_bEncodingRGB)
        {
            *pnFormat = CResTPC::TPC_ENCODING_RGB;
            return TRUE;
        }
        else
        {
            if (m_pHeader->m_bEncodingRGBA)
            {
                *pnFormat = CResTPC::TPC_ENCODING_RGBA;
            }
            return TRUE;
        }
    }
}
// PC 0x0064FA90
unsigned char* CResTXB::GetTXBDataPtr()
{
    return m_pData;
}

unsigned char* CResTXB::GetTXBTXIPtr()
{
    return m_pTXI;
}

// PC 0x0064FAA0
int CResTXB::GetTXBSize()
{
    if (m_bCompressed != FALSE)
    {
        return m_nCompressedSize;
    }
    else
    {
        return m_nUncompressedSize;
    }
}

int CResTXB::GetTXBTXISize()
{
    return m_nTXISize;
}
// Dead code: not in the PC executable
BOOL CResTXB::IsCompressed()
{
    return m_bCompressed;
}
// Dead code: not in the PC executable
BOOL CResTXB::IsLoaded()
{
    return m_bServiced;
}

// PC 0x0064FAB0
BOOL CResTXB::OnResourceFreed()
{
    m_bCompressed = FALSE;
    m_bServiced = FALSE;
    m_nUncompressedSize = 0;
    m_nCompressedSize = 0;
    m_nTXISize = 0;
    m_pData = NULL;
    m_pHeader = NULL;
    m_pTXI = NULL;
    return TRUE;
}

// PC 0x0064FAD0
BOOL CResTXB::OnResourceServiced()
{
    TXBHeader* pTXB;

    pTXB = (TXBHeader*)m_pResource;
    if (pTXB == NULL)
    {
        return FALSE;
    }
    if (m_bServiced != FALSE)
    {
        return TRUE;
    }
    if (m_pHeader != NULL)
    {
        return FALSE;
    }
    if (m_pData != NULL)
    {
        return FALSE;
    }

    m_pHeader = pTXB;
    EXOWARNING(pTXB->m_nDataSize > 0, "Bad binary texture format!");
    m_pData = (unsigned char*)m_pResource + sizeof(TXBHeader);
    if (m_pHeader->m_bCompressed == FALSE)
    {
        m_nUncompressedSize = m_pHeader->m_nDataSize;
        m_nCompressedSize = 0;
    }
    else
    {
        m_bCompressed = TRUE;
        m_nUncompressedSize = 0;
        m_nCompressedSize = m_pHeader->m_nDataSize;
    }
    m_pTXI = m_pData + m_pHeader->m_nDataSize;
    m_nTXISize = m_nSize - m_pHeader->m_nDataSize - sizeof(TXBHeader);
    m_bServiced = TRUE;
    return TRUE;
}
TXBHeader* CResTXB::GetTXBHeaderPtr()
{
    return m_pHeader;
}

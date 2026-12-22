#include "exoresman.h"
// PC 0x00786740 GOG 0x00786510 Xbox 0x0033A2F0
CResTPC::CResTPC()
{
    m_bCompressed = FALSE;
    m_bServiced = FALSE;
    m_nUncompressedSize = 0;
    m_nCompressedSize = 0;
    m_nRemainingSize = 0;
    m_pData = 0;
    m_pHeader = 0;
    m_pEnd = 0;
    m_bAllocSuffix = TRUE;
}
// PC 0x00786780 GOG 0x00786550
CResTPC::~CResTPC()
{
}
// PC 0x00786790 GOG 0x00786560 Xbox 0x0033A330
int CResTPC::GetTPCAttrib(int* pnWidth, int* pnHeight, char* pnFormat,
                           int* pnCompressedSize, int* pnUncompressedSize,
                           int* pnRemainingSize, float* pfAlphaBlending,
                           char* pnMipMapCount)
{
    int nResult = (int)m_pHeader;
    if (nResult == 0)
    {
        return nResult;
    }
    else
    {
        *pnWidth = m_pHeader->m_nWidth;
        *pnHeight = m_pHeader->m_nHeight;
        *pfAlphaBlending = m_pHeader->m_fAlphaBlending;
        *pnMipMapCount = m_pHeader->m_nMipMapCount;
        *pnCompressedSize = m_nCompressedSize;
        *pnUncompressedSize = m_nUncompressedSize;
        *pnRemainingSize = m_nRemainingSize;
        if (m_pHeader->m_bEncodingGray)
        {
            *pnFormat = 1;
            return 1;
        }
        else
        {
            if (m_pHeader->m_bEncodingRGB)
            {
                *pnFormat = 3;
                return 1;
            }
            else
            {
                if (m_pHeader->m_bEncodingRGBA)
                {
                    *pnFormat = 4;
                }
                return 1;
            }
        }
    }
}
// PC 0x00786830 GOG 0x00786600 Xbox 0x0033A3D0
unsigned char* CResTPC::GetTPCDataPtr()
{
    return m_pData;
}

// Dead code: not in the PC executable
TPCHeader* CResTPC::GetTPCHeaderPtr()
{
    return m_pHeader;
}
// PC 0x00786840 GOG 0x00786610 Xbox 0x0033A3E0
unsigned char* CResTPC::GetTPCTXIPtr()
{
    return m_pEnd;
}
// PC 0x00786850 GOG 0x00786620 Xbox 0x0033A3F0
int CResTPC::GetTPCSize()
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
// PC 0x00786860 GOG 0x00786630 Xbox 0x0033A710
int CResTPC::GetTPCTXISize()
{
    return m_nRemainingSize;
}

// Dead code: not in the PC executable
BOOL CResTPC::IsCompressed()
{
    return m_bCompressed;
}

// Dead code: not in the PC executable
BOOL CResTPC::IsLoaded()
{
    return m_bServiced;
}
// PC 0x00786870 GOG 0x00786640 Xbox 0x0033A400
BOOL CResTPC::OnResourceFreed()
{
    m_bCompressed = FALSE;
    m_bServiced = FALSE;
    m_nUncompressedSize = 0;
    m_nCompressedSize = 0;
    m_nRemainingSize = 0;
    m_pData = 0;
    m_pHeader = 0;
    m_pEnd = 0;
    return TRUE;
}
// PC 0x00786890 GOG 0x00786660 Xbox 0x0033A420
BOOL CResTPC::OnResourceServiced()
{
    TPCHeader* pTPC;
    int nFormat;
    int nBlockSize;
    int nDepth;
    int nWidth;
    int nHeight;
    int nDataSize;
    int nMipMap;

    pTPC = (TPCHeader*)m_pResource;
    nDepth = 1;

    if (pTPC == 0)
    {
        return FALSE;
    }
    if (m_bServiced != FALSE)
    {
        return TRUE;
    }
    if (m_pHeader != 0)
    {
        return FALSE;
    }
    if (m_pData != 0)
    {
        return FALSE;
    }

    m_pHeader = pTPC;
    m_pData = (unsigned char*)pTPC + sizeof(TPCHeader);

    if (pTPC->m_bEncodingGray)
    {
        nFormat = 1;
    }
    else if (pTPC->m_bEncodingRGB)
    {
        nFormat = 3;
    }
    else if (pTPC->m_bEncodingRGBA)
    {
        nFormat = 4;
    }

    if (pTPC->m_nDataSize == 0)
    {
#ifdef _XBOX
        nWidth = pTPC->m_nWidth;
        nHeight = pTPC->m_nHeight;
        if (nHeight / nWidth == 6)
        {
            nDepth = 6;
            nHeight /= 6;
        }
#else
        nWidth = pTPC->m_nWidth;
        nHeight = pTPC->m_nHeight;
#endif
        m_nUncompressedSize = 0;
        m_nCompressedSize = 0;
        for (nMipMap = 0; nMipMap < m_pHeader->m_nMipMapCount; nMipMap++)
        {
            m_nUncompressedSize += nHeight * nWidth * nFormat;
            nWidth >>= 1;
            nHeight >>= 1;
        }
#ifdef _XBOX
        if (nDepth == 6)
        {
            m_nUncompressedSize = (m_nUncompressedSize - (m_nUncompressedSize & 127) + 128) * 6;
        }
#endif
        nDataSize = m_nUncompressedSize;
        m_pEnd = m_pData + nDataSize;
        m_nRemainingSize = m_nSize - nDataSize - sizeof(TPCHeader);
    }
    else
    {
        m_bCompressed = TRUE;
        m_nUncompressedSize = 0;
        m_nCompressedSize = pTPC->m_nDataSize;
        if (nFormat == 3)
        {
            nBlockSize = 8;
        }
        else if (nFormat == 4)
        {
            nBlockSize = 16;
        }
        nHeight = pTPC->m_nHeight;
        nWidth = pTPC->m_nWidth;
        if (nHeight / nWidth == 6)
        {
            nDepth = 6;
            nHeight /= 6;
        }
#ifdef _XBOX
        nDataSize = pTPC->m_nDataSize;
        for (nMipMap = 0; nMipMap < m_pHeader->m_nMipMapCount - 1; nMipMap++)
        {
            nHeight >>= 1;
            nWidth >>= 1;
            nDataSize += ((nHeight + 3) / 4) * ((nWidth + 3) / 4) * nBlockSize;
        }
        if (nDepth == 6)
        {
            nDataSize = (nDataSize - nDataSize % 128 + 128) * 6;
        }
#else
        nDataSize = pTPC->m_nDataSize * nDepth;
        for (nMipMap = 0; nMipMap < m_pHeader->m_nMipMapCount - 1; nMipMap++)
        {
            nHeight >>= 1;
            nWidth >>= 1;
            nDataSize += ((nHeight + 3) / 4) * ((nWidth + 3) / 4) * nBlockSize * nDepth;
        }
#endif
        m_pEnd = m_pData + nDataSize;
        m_nRemainingSize = m_nSize - nDataSize - sizeof(TPCHeader);
    }

    m_bServiced = TRUE;
    return TRUE;
}

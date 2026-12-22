#include "exoresman.h"
// PC 0x00712EA0  Xbox 0x00303A80
CResTPC::CResTPC()
{
    m_bCompressed = FALSE;
    m_bLoaded = FALSE;
    m_nUncompressedSize = 0;
    m_nCompressedSize = 0;
    m_nTXISize = 0;
    m_pData = NULL;
    m_pHeader = NULL;
    m_pTXI = NULL;
    m_bAllocSuffix = TRUE;
}
// PC 0x00712EE0  Xbox 0x00303AC0
CResTPC::~CResTPC()
{
}
// PC 0x00712EF0  Xbox 0x00303AD0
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
        *pnRemainingSize = m_nTXISize;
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
// PC 0x00712F90
unsigned char* CResTPC::GetTPCDataPtr()
{
    return m_pData;
}
// Dead code: not in the PC executable
TPCHeader* CResTPC::GetTPCHeaderPtr()
{
    return m_pHeader;
}
// PC 0x00712FA0
unsigned char* CResTPC::GetTPCTXIPtr()
{
    return m_pTXI;
}
// PC 0x00712FB0  Xbox 0x00303B70
int CResTPC::GetTPCSize()
{
    if (m_bCompressed)
    {
        return m_nCompressedSize;
    }
    else
    {
        return m_nUncompressedSize;
    }
}
// PC 0x00712FC0
int CResTPC::GetTPCTXISize()
{
    return m_nTXISize;
}
// Dead code: not in the PC executable
BOOL CResTPC::IsCompressed()
{
    return m_bCompressed;
}
// Dead code: not in the PC executable
BOOL CResTPC::IsLoaded()
{
    return m_bLoaded;
}
// PC 0x00712FD0  Xbox 0x00303B80
BOOL CResTPC::OnResourceFreed()
{
    m_bCompressed = FALSE;
    m_bLoaded = FALSE;
    m_nUncompressedSize = 0;
    m_nCompressedSize = 0;
    m_nTXISize = 0;
    m_pData = NULL;
    m_pHeader = NULL;
    m_pTXI = NULL;
    return TRUE;
}
// PC 0x00712FF0  Xbox 0x00303BA0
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

    if (pTPC == NULL)
    {
        return FALSE;
    }
    if (m_bLoaded)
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
        nHeight = pTPC->m_nHeight;
        nWidth = pTPC->m_nWidth;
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
        m_pTXI = m_pData + nDataSize;
        m_nTXISize = m_nSize - nDataSize - sizeof(TPCHeader);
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
        m_pTXI = m_pData + nDataSize;
        m_nTXISize = m_nSize - nDataSize - sizeof(TPCHeader);
    }

    m_bLoaded = TRUE;
    return TRUE;
}

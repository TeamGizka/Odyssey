#include "resfnt.h"

// Dead code: not in the PC executable
CResFNT::CResFNT()
{
    m_bAllocSuffix = TRUE;
    m_bDataOwned = FALSE;
    m_bColorMapped = FALSE;
    m_bRLE = FALSE;
    m_bServiced = FALSE;
    m_nAllocSize = 0;
    m_nDataSize = 0;
    m_nRLESize = 0;
    m_pColorMap = NULL;
    m_pTGAData = NULL;
    m_pHeader = NULL;
    m_pFNTData = NULL;
    m_pFNTHeader = NULL;
}

// Dead code: not in the PC executable
CResFNT::~CResFNT()
{
}

// Dead code: not in the PC executable
BOOL CResFNT::CopyFNTData(unsigned char* pFNTData)
{
    if (!m_bServiced)
    {
        return FALSE;
    }
    memcpy(pFNTData, m_pFNTData, m_nAllocSize);
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CResFNT::CopyTGAData(unsigned char* pTGAData)
{
    if (!m_bServiced)
    {
        return FALSE;
    }
    memcpy(pTGAData, m_pTGAData, m_nAllocSize);
    return TRUE;
}

// Dead code: not in the PC executable
unsigned long* CResFNT::GetFNTDataPtr()
{
    return m_pFNTData;
}

// Dead code: not in the PC executable
BOOL CResFNT::GetTGAAttrib(unsigned long* pnWidth, unsigned long* pnHeight, unsigned char* pnDepth)
{
    if (m_pFNTHeader == NULL)
    {
        return FALSE;
    }

    *pnWidth = m_pHeader->nWidth;
    *pnHeight = m_pHeader->nHeight;
    *pnDepth = m_pHeader->nBitsPerPixel;
    return TRUE;
}

// Dead code: not in the PC executable
unsigned char* CResFNT::GetTGAColorMapPtr()
{
    return m_pColorMap;
}

// Dead code: not in the PC executable
unsigned char* CResFNT::GetTGADataPtr()
{
    return m_pTGAData;
}

// Dead code: not in the PC executable
unsigned char* CResFNT::GetFNTHeaderPtr()
{
    return m_pFNTHeader;
}

// Dead code: not in the PC executable
ExoTGAHeader_st* CResFNT::GetTGAHeaderPtr()
{
    return m_pHeader;
}

// Dead code: not in the PC executable
unsigned long CResFNT::GetFNTSize()
{
    return m_nAllocSize;
}

// Dead code: not in the PC executable
unsigned long CResFNT::GetTGASize()
{
    return m_nDataSize;
}

// Dead code: not in the PC executable
BOOL CResFNT::IsColorMapped()
{
    return m_bColorMapped;
}

// Dead code: not in the PC executable
BOOL CResFNT::IsCompressed()
{
    return m_bRLE;
}

// Dead code: not in the PC executable
BOOL CResFNT::IsLoaded()
{
    return m_bServiced;
}

// Dead code: not in the PC executable
BOOL CResFNT::ReadUnmappedRLETGA()
{
    unsigned char* pSource = m_pTGAData;
    m_pTGAData = new unsigned char[m_nDataSize];
    if (m_pTGAData == NULL)
    {
        return FALSE;
    }

    int nRead = 0;
    unsigned long nWritten = 0;
    char nDepth = m_pHeader->nBitsPerPixel;
    if (nDepth == 24)
    {
        while (nWritten < m_nDataSize)
        {
            unsigned long nEnd = nWritten + 3 * ((pSource[nRead] & 0x7F) + 1);
            char cRepeat = pSource[nRead] & 0x80;
            nRead++;
            if (cRepeat)
            {
                for (; nWritten < nEnd; nWritten += 3)
                {
                    m_pTGAData[nWritten] = pSource[nRead];
                    m_pTGAData[nWritten + 1] = pSource[nRead + 1];
                    m_pTGAData[nWritten + 2] = pSource[nRead + 2];
                }
                nRead += 3;
            }
            else
            {
                for (; nWritten < nEnd; nWritten += 3)
                {
                    m_pTGAData[nWritten] = pSource[nRead];
                    m_pTGAData[nWritten + 1] = pSource[nRead + 1];
                    m_pTGAData[nWritten + 2] = pSource[nRead + 2];
                    nRead += 3;
                }
            }
        }
    }
    else if (nDepth == 32)
    {
        while (nWritten < m_nDataSize)
        {
            unsigned long nEnd = nWritten + 4 * ((pSource[nRead] & 0x7F) + 1);
            char cRepeat = pSource[nRead] & 0x80;
            nRead++;
            if (cRepeat)
            {
                for (; nWritten < nEnd; nWritten += 4)
                {
                    m_pTGAData[nWritten] = pSource[nRead];
                    m_pTGAData[nWritten + 1] = pSource[nRead + 1];
                    m_pTGAData[nWritten + 2] = pSource[nRead + 2];
                    m_pTGAData[nWritten + 3] = pSource[nRead + 3];
                }
                nRead += 4;
            }
            else
            {
                for (; nWritten < nEnd; nWritten += 4)
                {
                    m_pTGAData[nWritten] = pSource[nRead];
                    m_pTGAData[nWritten + 1] = pSource[nRead + 1];
                    m_pTGAData[nWritten + 2] = pSource[nRead + 2];
                    m_pTGAData[nWritten + 3] = pSource[nRead + 3];
                    nRead += 4;
                }
            }
        }
    }
    else
    {
        return FALSE;
    }

    m_bDataOwned = TRUE;
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CResFNT::OnResourceFreed()
{
    if (m_bDataOwned && m_pTGAData)
    {
        delete m_pTGAData;
    }

    m_bDataOwned = FALSE;
    m_bColorMapped = FALSE;
    m_bRLE = FALSE;
    m_bServiced = FALSE;
    m_nAllocSize = 0;
    m_nDataSize = 0;
    m_nRLESize = 0;
    m_pColorMap = NULL;
    m_pTGAData = NULL;
    m_pHeader = NULL;
    m_pFNTData = NULL;
    m_pFNTHeader = NULL;
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CResFNT::ReadColorMappedRLETGA()
{
    unsigned char* pSource = m_pTGAData;
    m_pTGAData = new unsigned char[m_nDataSize];
    if (m_pTGAData == NULL)
    {
        return FALSE;
    }

    unsigned long nRead = 0;
    unsigned long nWritten = 0;
    while (nWritten < m_nDataSize)
    {
        unsigned long nEnd = (pSource[nRead] & 0x7F) + nWritten + 1;
        if (pSource[nRead++] & 0x80)
        {
            char cValue = pSource[nRead];
            nRead++;
            for (; nWritten < nEnd; nWritten++)
            {
                m_pTGAData[nWritten] = cValue;
            }
        }
        else
        {
            for (; nWritten < nEnd; nRead++)
            {
                m_pTGAData[nWritten] = pSource[nRead];
                nWritten++;
            }
        }
    }

    m_bDataOwned = TRUE;
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CResFNT::OnResourceServiced()
{
    if (m_pResource == NULL)
    {
        return FALSE;
    }

    if (m_bServiced)
    {
        return TRUE;
    }

    if (m_pFNTHeader != NULL)
    {
        return FALSE;
    }
    if (m_pHeader != NULL)
    {
        return FALSE;
    }
    if (m_pFNTData != NULL)
    {
        return FALSE;
    }
    if (m_pTGAData != NULL)
    {
        return FALSE;
    }
    if (m_pColorMap != NULL)
    {
        return FALSE;
    }

    m_pHeader = (ExoTGAHeader_st*) m_pResource;
    m_pColorMap = (unsigned char*) m_pResource + m_pHeader->nIDLength + TGA_HEADER_SIZE;
    unsigned short nMapLength = m_pHeader->nColorMapLength;
    BOOL bResult;
    switch (m_pHeader->nImageType)
    {
    case TGA_IMAGE_COLOR_MAPPED:
        m_nDataSize = (m_pHeader->nBitsPerPixel >> 3) * m_pHeader->nHeight * m_pHeader->nWidth;
        m_pTGAData = m_pColorMap + nMapLength * (m_pHeader->nColorMapDepth >> 3);
        m_pFNTHeader = m_pTGAData + m_nDataSize;
        m_bColorMapped = TRUE;
        bResult = TRUE;
        break;
    case TGA_IMAGE_TRUE_COLOR:
        m_nDataSize = (m_pHeader->nBitsPerPixel >> 3) * m_pHeader->nHeight * m_pHeader->nWidth;
        m_pTGAData = m_pColorMap + nMapLength * (m_pHeader->nColorMapDepth >> 3);
        m_pFNTHeader = m_pTGAData + m_nDataSize;
        bResult = TRUE;
        break;
    case TGA_IMAGE_RLE_COLOR_MAPPED:
        m_nRLESize = m_nSize - nMapLength * (m_pHeader->nColorMapDepth >> 3) - m_pHeader->nIDLength - TGA_HEADER_SIZE;
        m_nDataSize = (m_pHeader->nBitsPerPixel >> 3) * m_pHeader->nHeight * m_pHeader->nWidth;
        m_pTGAData = m_pColorMap + nMapLength * (m_pHeader->nColorMapDepth >> 3);
        m_pFNTHeader = m_pTGAData + m_nRLESize;
        m_bColorMapped = TRUE;
        m_bRLE = TRUE;
        bResult = ReadColorMappedRLETGA();
        break;
    case TGA_IMAGE_RLE_TRUE_COLOR:
        m_nRLESize = m_nSize - nMapLength * (m_pHeader->nColorMapDepth >> 3) - m_pHeader->nIDLength - 18;
        m_nDataSize = (m_pHeader->nBitsPerPixel >> 3) * m_pHeader->nHeight * m_pHeader->nWidth;
        m_pTGAData = m_pColorMap + nMapLength * (m_pHeader->nColorMapDepth >> 3);
        m_pFNTHeader = m_pTGAData + m_nRLESize;
        m_bRLE = TRUE;
        bResult = ReadUnmappedRLETGA();
        break;
    default:
        m_pColorMap = 0;
        m_pHeader = NULL;
        return FALSE;
    }

    if (!bResult)
    {
        OnResourceFreed();
        return FALSE;
    }

    m_pFNTData = (unsigned long*)(m_pFNTHeader + FNT_FONT_INFO_OFFSET);
    m_bServiced = TRUE;
    return TRUE;
}

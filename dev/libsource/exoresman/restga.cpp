#include "exoresman.h"
// PC 0x00786240 GOG 0x00786010 Xbox 0x00339E20
CResTGA::CResTGA()
{
    m_bDataOwned = FALSE;
    m_bColorMapped = FALSE;
    m_bCompressed = FALSE;
    m_bLoaded = FALSE;
    m_nDataSize = 0;
    m_nRLESize = 0;
    m_pColorMap = NULL;
    m_pTGAData = NULL;
    m_pHeader = NULL;
    m_bAllocSuffix = TRUE;
}
// PC 0x00786280 GOG 0x00786050
CResTGA::~CResTGA()
{
}

// Dead code: not in the PC executable
BOOL CResTGA::CopyTGAData(unsigned char* pTGAData)
{
    if (!m_bLoaded)
    {
        return FALSE;
    }
    memcpy(pTGAData, m_pTGAData, m_nDataSize);
    return TRUE;
}
// PC 0x00786290 GOG 0x00786060 Xbox 0x00339E60
BOOL CResTGA::GetTGAAttrib(unsigned long* pnWidth, unsigned long* pnHeight, unsigned char* pnDepth)
{
    if (m_pHeader == NULL)
    {
        return FALSE;
    }

    *pnWidth = m_pHeader->nWidth;
    *pnHeight = m_pHeader->nHeight;
    *pnDepth = m_pHeader->nBitsPerPixel;
    return TRUE;
}
// PC 0x007862D0 GOG 0x007860A0 Xbox 0x00339EA0
BOOL CResTGA::OnResourceFreed()
{
    if (m_bDataOwned && m_pTGAData)
    {
        delete m_pTGAData;
    }

    m_bDataOwned = FALSE;
    m_bColorMapped = FALSE;
    m_bCompressed = FALSE;
    m_bLoaded = FALSE;
    m_nDataSize = 0;
    m_nRLESize = 0;
    m_pColorMap = NULL;
    m_pTGAData = NULL;
    m_pHeader = NULL;
    return TRUE;
}
// PC 0x00786310 GOG 0x007860E0 Xbox 0x00339EE0
BOOL CResTGA::ReadColorMappedRLETGA()
{
    unsigned char* pSource = m_pTGAData;
    m_pTGAData = new unsigned char[m_nDataSize + 10];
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
// PC 0x00786550 GOG 0x00786320 Xbox 0x0033A130
BOOL CResTGA::OnResourceServiced()
{
    if (m_pResource == NULL)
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
        m_nDataSize = m_nSize - nMapLength * (m_pHeader->nColorMapDepth >> 3) - m_pHeader->nIDLength - TGA_HEADER_SIZE;
        m_pTGAData = m_pColorMap + nMapLength * (m_pHeader->nColorMapDepth >> 3);
        m_bColorMapped = TRUE;
        bResult = TRUE;
        break;
    case TGA_IMAGE_TRUE_COLOR:
    case TGA_IMAGE_GRAYSCALE:
        m_nDataSize = m_nSize - nMapLength * (m_pHeader->nColorMapDepth >> 3) - m_pHeader->nIDLength - 18;
        m_pTGAData = m_pColorMap + nMapLength * (m_pHeader->nColorMapDepth >> 3);
        bResult = TRUE;
        break;
    case TGA_IMAGE_RLE_COLOR_MAPPED:
        m_nRLESize = m_nSize - nMapLength * (m_pHeader->nColorMapDepth >> 3) - m_pHeader->nIDLength - TGA_HEADER_SIZE;
        m_nDataSize = (m_pHeader->nBitsPerPixel >> 3) * m_pHeader->nHeight * m_pHeader->nWidth;
        m_pTGAData = m_pColorMap + nMapLength * (m_pHeader->nColorMapDepth >> 3);
        m_bColorMapped = TRUE;
        m_bCompressed = TRUE;
        bResult = ReadColorMappedRLETGA();
        break;
    case TGA_IMAGE_RLE_TRUE_COLOR:
        m_nRLESize = m_nSize - nMapLength * (m_pHeader->nColorMapDepth >> 3) - m_pHeader->nIDLength - 18;
        m_nDataSize = (m_pHeader->nBitsPerPixel >> 3) * m_pHeader->nHeight * m_pHeader->nWidth;
        m_pTGAData = m_pColorMap + nMapLength * (m_pHeader->nColorMapDepth >> 3);
        m_bCompressed = TRUE;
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
#ifndef _XBOX
    if (m_pHeader->nImageType != TGA_IMAGE_GRAYSCALE)
    {
        unsigned int nBytes = m_pHeader->nBitsPerPixel >> 3;
        unsigned long nPixels = m_pHeader->nWidth * m_pHeader->nHeight;
        unsigned char* pPixel = m_pTGAData;
        while (nPixels > 0)
        {
            unsigned char nTemp = pPixel[0];
            pPixel[0] = pPixel[2];
            pPixel[2] = nTemp;
            pPixel += nBytes;
            nPixels--;
        }
    }
#endif
    m_bLoaded = TRUE;
    return TRUE;
}
// PC 0x007863A0 GOG 0x00786170 Xbox 0x00339F70
BOOL CResTGA::ReadUnmappedRLETGA()
{
    unsigned char* pSource = m_pTGAData;
    m_pTGAData = new unsigned char[m_nDataSize + 10];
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
                for (; nWritten < nEnd; nWritten++)
                {
                    m_pTGAData[nWritten] = pSource[nRead];
                    nWritten++;
                    m_pTGAData[nWritten] = pSource[nRead + 1];
                    nWritten++;
                    m_pTGAData[nWritten] = pSource[nRead + 2];
                }
                nRead += 3;
            }
            else
            {
                while (nWritten < nEnd)
                {
                    m_pTGAData[nWritten] = pSource[nRead];
                    nWritten++;
                    nRead++;
                    m_pTGAData[nWritten] = pSource[nRead];
                    nWritten++;
                    nRead++;
                    m_pTGAData[nWritten] = pSource[nRead];
                    nWritten++;
                    nRead++;
                }
            }
        }
    }
    else if (nDepth == 32)
    {
        while (nWritten < m_nDataSize)
        {
            unsigned long nEnd = nWritten + 4 * (pSource[nRead] & 0x7F) + 4;
            char cRepeat = pSource[nRead] & 0x80;
            nRead++;
            if (cRepeat)
            {
                for (; nWritten < nEnd; nWritten++)
                {
                    m_pTGAData[nWritten] = pSource[nRead];
                    nWritten++;
                    m_pTGAData[nWritten] = pSource[nRead + 1];
                    nWritten++;
                    m_pTGAData[nWritten] = pSource[nRead + 2];
                    nWritten++;
                    m_pTGAData[nWritten] = pSource[nRead + 3];
                }
                nRead += 4;
            }
            else
            {
                while (nWritten < nEnd)
                {
                    m_pTGAData[nWritten] = pSource[nRead];
                    nWritten++;
                    nRead++;
                    m_pTGAData[nWritten] = pSource[nRead];
                    nWritten++;
                    nRead++;
                    m_pTGAData[nWritten] = pSource[nRead];
                    nWritten++;
                    nRead++;
                    m_pTGAData[nWritten] = pSource[nRead];
                    nWritten++;
                    nRead++;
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
unsigned char* CResTGA::GetTGAColorMapPtr()
{
    return m_pColorMap;
}
// PC 0x00786840 GOG 0x00786610 Xbox 0x0033A3E0
unsigned char* CResTGA::GetTGADataPtr()
{
    return m_pTGAData;
}

// Dead code: not in the PC executable
ExoTGAHeader_st* CResTGA::GetTGAHeaderPtr()
{
    return m_pHeader;
}
// PC 0x00786860 GOG 0x00786630 Xbox 0x0033A710
unsigned long CResTGA::GetTGASize()
{
    return m_nDataSize;
}

// Dead code: not in the PC executable
BOOL CResTGA::IsColorMapped()
{
    return m_bColorMapped;
}

// Dead code: not in the PC executable
BOOL CResTGA::IsCompressed()
{
    return m_bCompressed;
}

// Dead code: not in the PC executable
BOOL CResTGA::IsLoaded()
{
    return m_bLoaded;
}

// Dead code: not in the PC executable
BOOL CResTGA::Write(const CExoString& sFileName)
{
    CExoFile file(sFileName, RESTYPE_TGA, "wb");
    if (m_nDataSize == 0)
    {
        return FALSE;
    }
    if (!file.FileOpened())
    {
        return FALSE;
    }

    unsigned char* pData = new unsigned char[m_nDataSize];
    if (m_bLoaded)
    {
        memcpy(pData, m_pTGAData, m_nDataSize);
    }
#ifndef _XBOX
    if (m_pHeader->nImageType != TGA_IMAGE_GRAYSCALE)
    {
        unsigned int nBytes = m_pHeader->nBitsPerPixel >> 3;
        unsigned long nPixels = m_pHeader->nWidth * m_pHeader->nHeight;
        unsigned char* pPixel = pData + m_pHeader->nIDLength + 18 + m_pHeader->nColorMapLength * (m_pHeader->nColorMapDepth >> 3);
        while (nPixels > 0)
        {
            unsigned char nTemp = pPixel[0];
            pPixel[0] = pPixel[2];
            pPixel[2] = nTemp;
            pPixel += nBytes;
            nPixels--;
        }
    }
#endif
    file.Write(m_pHeader, TGA_HEADER_SIZE, 1);
    file.Write(pData, m_nDataSize, 1);
    delete[] pData;
    return TRUE;
}

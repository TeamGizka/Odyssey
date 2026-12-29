///////////////////////////////////////////////////////////////////////////////
//  pvrconv.cpp
//
//  Pictures stored in twiddled order, turned into rows.
///////////////////////////////////////////////////////////////////////////////

#define TWIDDLE_TABLE_SIZE      1024

static unsigned int g_nTwiddleTable[TWIDDLE_TABLE_SIZE];
static bool gTableReady = false;

// PC 0x00595910
void BuildTwiddleTable()
{
    for (unsigned int i = 0; i < TWIDDLE_TABLE_SIZE; i++)
    {
        // Spread the bits of the index: every other bit goes to the upper half
        unsigned int nEven = i;
        unsigned int nOdd = (nEven >> 1) & 0x55555555;
        unsigned int nSwap;
        nEven ^= nOdd << 1;
        nSwap = ((nEven >> 2) ^ nOdd) & 0x33333333;
        nOdd ^= nSwap;
        nEven ^= nSwap << 2;
        nSwap = ((nEven >> 4) ^ nOdd) & 0x0F0F0F0F;
        nOdd ^= nSwap;
        nEven ^= nSwap << 4;
        nSwap = ((nEven >> 8) ^ nOdd) & 0x00FF00FF;
        nOdd ^= nSwap;
        nEven ^= nSwap << 8;
        g_nTwiddleTable[i] = (nEven & 0xFFFF) | (nOdd << 16);
    }
}

// PC 0x00595990
int mipmapOffset(unsigned int nWidth, unsigned int nHeight, float fBytesPerPixel)
{
    if (nWidth == 1 || nHeight == 1)
        return (int)(nWidth * nHeight * fBytesPerPixel);
    return (int)(nWidth * nHeight * fBytesPerPixel) + mipmapOffset(nWidth >> 1, nHeight >> 1, fBytesPerPixel);
}

// PC 0x00595A40
char* PVR_ConvertTwiddledToBMP8(unsigned int nWidth, unsigned int nHeight, const char* pData, bool bMipMaps)
{
    char* pPicture = 0;
    if (!gTableReady)
    {
        BuildTwiddleTable();
        gTableReady = true;
    }
    if (bMipMaps && nWidth > 1 && nHeight > 1)
        pData += mipmapOffset(nWidth >> 1, nHeight >> 1, 1.0f);

    // The square blocks of the picture are twiddled, one after the other
    unsigned int nMask = (nWidth < nHeight ? nWidth : nHeight) - 1;
    int nBit = 1;
    int nShift = 0;
    while (nMask & nBit)
    {
        nBit <<= 1;
        nShift++;
    }

    const char* pSource = (const char*)pData;
    pPicture = new char[nWidth * nHeight];
    for (unsigned int nY = 0; nY < nHeight; nY++)
    {
        for (unsigned int nX = 0; nX < nWidth; nX++)
        {
            unsigned int nIndex = (g_nTwiddleTable[nY & nMask] << 1) | g_nTwiddleTable[nX & nMask] | (((nX | nY) & ~nMask) << nShift);
            pPicture[nY * nWidth + nX] = pSource[nIndex];
        }
    }
    return pPicture;
}

// PC 0x00595B60
unsigned short* PVR_ConvertTwiddledToBMP16(unsigned int nWidth, unsigned int nHeight, const char* pData, bool bMipMaps)
{
    unsigned short* pPicture = 0;
    if (!gTableReady)
    {
        BuildTwiddleTable();
        gTableReady = true;
    }
    if (bMipMaps && nWidth > 1 && nHeight > 1)
        pData += mipmapOffset(nWidth >> 1, nHeight >> 1, 2.0f);

    // The square blocks of the picture are twiddled, one after the other
    unsigned int nMask = (nWidth < nHeight ? nWidth : nHeight) - 1;
    int nBit = 1;
    int nShift = 0;
    while (nMask & nBit)
    {
        nBit <<= 1;
        nShift++;
    }

    const unsigned short* pSource = (const unsigned short*)pData;
    pPicture = new unsigned short[nWidth * nHeight];
    for (unsigned int nY = 0; nY < nHeight; nY++)
    {
        for (unsigned int nX = 0; nX < nWidth; nX++)
        {
            unsigned int nIndex = (g_nTwiddleTable[nY & nMask] << 1) | g_nTwiddleTable[nX & nMask] | (((nX | nY) & ~nMask) << nShift);
            pPicture[nY * nWidth + nX] = pSource[nIndex];
        }
    }
    return pPicture;
}

// PC 0x00595C80
unsigned int* PVR_ConvertTwiddledToBMP32(unsigned int nWidth, unsigned int nHeight, const char* pData, bool bMipMaps)
{
    unsigned int* pPicture = 0;
    if (!gTableReady)
    {
        BuildTwiddleTable();
        gTableReady = true;
    }
    if (bMipMaps && nWidth > 1 && nHeight > 1)
        pData += mipmapOffset(nWidth >> 1, nHeight >> 1, 4.0f);

    // The square blocks of the picture are twiddled, one after the other
    unsigned int nMask = (nWidth < nHeight ? nWidth : nHeight) - 1;
    int nBit = 1;
    int nShift = 0;
    while (nMask & nBit)
    {
        nBit <<= 1;
        nShift++;
    }

    const unsigned int* pSource = (const unsigned int*)pData;
    pPicture = new unsigned int[nWidth * nHeight];
    for (unsigned int nY = 0; nY < nHeight; nY++)
    {
        for (unsigned int nX = 0; nX < nWidth; nX++)
        {
            unsigned int nIndex = (g_nTwiddleTable[nY & nMask] << 1) | g_nTwiddleTable[nX & nMask] | (((nX | nY) & ~nMask) << nShift);
            pPicture[nY * nWidth + nX] = pSource[nIndex];
        }
    }
    return pPicture;
}

#define VQ_CODE_BOOK_SIZE       2048

// Every byte of the picture stands for a square of four pixels out of the code book ahead of it
unsigned short* PVR_ConvertVQToBMP(unsigned int nWidth, unsigned int nHeight, const char* pData, bool bMipMaps)
{
    unsigned short* pPicture = 0;
    if (!gTableReady)
    {
        BuildTwiddleTable();
        gTableReady = true;
    }
    const unsigned short* pCodeBook = (const unsigned short*)pData;
    unsigned int nSquaresX = nWidth >> 1;
    unsigned int nSquaresY = nHeight >> 1;
    unsigned int nOffset = VQ_CODE_BOOK_SIZE;
    if (bMipMaps)
        nOffset += mipmapOffset(nSquaresX, nSquaresY, 0.25f);

    unsigned int nMask = (nSquaresX < nSquaresY ? nSquaresX : nSquaresY) - 1;
    int nBit = 1;
    int nShift = 0;
    while (nMask & nBit)
    {
        nBit <<= 1;
        nShift++;
    }

    pPicture = new unsigned short[nWidth * nHeight];
    for (unsigned int nY = 0; nY < nSquaresY; nY++)
    {
        for (unsigned int nX = 0; nX < nSquaresX; nX++)
        {
            unsigned int nIndex = (g_nTwiddleTable[nY & nMask] << 1) | g_nTwiddleTable[nX & nMask] | (((nX | nY) & ~nMask) << nShift);
            const unsigned short* pCode = pCodeBook + (unsigned char)pData[nOffset + nIndex] * 4;
            unsigned short* pPixel = pPicture + nY * 2 * nWidth + nX * 2;
            pPixel[0] = pCode[0];
            pPixel[nWidth] = pCode[1];
            pPixel[1] = pCode[2];
            pPixel[nWidth + 1] = pCode[3];
        }
    }
    return pPicture;
}

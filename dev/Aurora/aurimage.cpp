#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../math3d/math3d.h"
#include "aurora.h"
#include "aurimage.h"

#define IMAGE_FORMAT_4444 9
#define FRACTAL_MAX_ITERATIONS 255

struct TiffHeader
{
    unsigned char nIDLength;
    unsigned char nColorMapType;
    unsigned char nImageType;
    unsigned char nCMapStart1;
    unsigned char nCMapStart2;
    unsigned char nCMapLength1;
    unsigned char nCMapLength2;
    unsigned char nCMapDepth;
    unsigned short nXOffset;
    unsigned short nYOffset;
    unsigned short nWidth;
    unsigned short nHeight;
    unsigned char nPixelDepth;
    unsigned char nImageDescriptor;
};

class Complex
{
public:
    float m_fReal;
    float m_fImaginary;

    Complex() {}
    Complex(float fReal, float fImaginary) : m_fReal(fReal), m_fImaginary(fImaginary) {}
};

void print(TiffHeader& header)
{
    printf(" %4d IDLength \n", header.nIDLength);
    printf(" %4d ColorMapType \n", header.nColorMapType);
    printf(" %4d ImageType \n", header.nImageType);
    printf(" %4d CMapStart1 \n", header.nCMapStart1);
    printf(" %4d CMapStart2 \n", header.nCMapStart2);
    printf(" %4d CMapLength1 \n", header.nCMapLength1);
    printf(" %4d CMapLength2 \n", header.nCMapLength2);
    printf(" %4d XOffset \n", header.nXOffset);
    printf(" %4d YOffset \n", header.nYOffset);
    printf(" %4d Width \n", header.nWidth);
    printf(" %4d Height \n", header.nHeight);
    printf(" %4d PixelDepth \n", header.nPixelDepth);
    printf(" %4d ImageDescriptor \n", header.nImageDescriptor);
    printf("\n");
}

// PC 0x00619420
void ImageFlipY(unsigned char* pImage, int nWidth, int nHeight, int nBPP)
{
    int nSize = nBPP * nHeight * nWidth;
    unsigned char* pBuffer = new unsigned char[nSize];
    int i;
    int j;

    for (i = 0; i < nHeight; i++)
    {
        for (j = 0; j < nWidth; j++)
        {
            memcpy(&pBuffer[nBPP * (j + nWidth * (nHeight - i - 1))],
                   &pImage[nBPP * (j + nWidth * i)], nBPP);
        }
    }
    memcpy(pImage, pBuffer, nSize);
    delete[] pBuffer;
}
// PC 0x00619500
void ImageFlipRB(unsigned char* pImage, int nWidth, int nHeight, int nBPP)
{
    int nSize;
    unsigned char* pPixel;

    if (nBPP >= 3)
    {
        nSize = nWidth * nHeight * nBPP;
        for (pPixel = pImage; pPixel - pImage < nSize; pPixel += nBPP)
        {
            unsigned char nTemp = pPixel[0];
            pPixel[0] = pPixel[2];
            pPixel[2] = nTemp;
        }
    }
}

int AurTextureSizeofDXTXImage(int nWidth, int nHeight, int nBlockSize, int nMipMaps, bool bAlign);
int AurTextureSizeofMipLevel(int nWidth, int nHeight, int nBlockSize);
//

unsigned char* ImageDup(unsigned char* pImage, int nWidth, int nHeight, int nBPP, BOOL bCompressed)
{
    int nSize;

    if (bCompressed)
    {
        nSize = ImageGetS3TCSize(nWidth, nHeight, nBPP);
    }
    else
    {
        nSize = nWidth * nHeight * nBPP;
    }

    unsigned char* pCopy = (unsigned char*)operator new(nSize);
    memcpy(pCopy, pImage, nSize);
    return pCopy;
}

int ImageGetS3TCSize(int nWidth, int nHeight, int nBPP)
{
    return AurTextureSizeofDXTXImage(nWidth, nHeight, nBPP == 4 ? 16 : 8, 0, false);
}

void ImageCopy(unsigned char* pDest, const unsigned char* pSource, int nWidth, int nHeight, int nBPP)
{
    memcpy(pDest, pSource, nWidth * nHeight * nBPP);
}

unsigned char* ImageCrop(unsigned char* pImage, int nWidth, int nHeight, int nBPP, int nX, int nY,
                         int nCropWidth, int nCropHeight)
{
    unsigned char* pCrop = new unsigned char[nCropWidth * nCropHeight * nBPP];

    for (int y = 0; y < nCropHeight; y++)
    {
        for (int x = 0; x < nCropWidth; x++)
        {
            for (int i = 0; i < nBPP; i++)
            {
                pCrop[(y * nCropWidth + x) * nBPP + i] =
                    pImage[((nY + y) * nWidth + nX + x) * nBPP + i];
            }
        }
    }
    return pCrop;
}

unsigned char* ImageScale(unsigned char* pImage, int nSrcWidth, int nSrcHeight, int nBPP, int nDestWidth,
                          int nDestHeight)
{
    int nSize = nDestHeight * nDestWidth * nBPP;

    if (nSize == 0)
    {
        return NULL;
    }

    unsigned char* pScaled = new unsigned char[nSize];
    unsigned int* pRow = new unsigned int[nDestWidth * nBPP];
    int nRowBytes = nDestWidth * nBPP * sizeof(unsigned int);
    memset(pRow, 0, nRowBytes);

    int nSrcY = 0;
    int nDestY = 0;
    int nSrcRemainingY = nSrcHeight;
    int nDestRemainingY = nDestHeight;

    while (nDestY < nDestHeight)
    {
        int nRows = nDestRemainingY < nSrcRemainingY ? nDestRemainingY : nSrcRemainingY;
        int nSrcX = 0;
        int nDestX = 0;
        int nSrcRemainingX = nSrcWidth;
        int nDestRemainingX = nDestWidth;

        while (nDestX < nDestWidth)
        {
            if (nDestRemainingX >= nSrcRemainingX)
            {
                for (int i = 0; i < nBPP; i++)
                {
                    pRow[nDestX * nBPP + i] +=
                        nRows * nSrcRemainingX * pImage[(nSrcY * nSrcWidth + nSrcX) * nBPP + i];
                }
                nDestRemainingX -= nSrcRemainingX;
                if (nDestRemainingX == 0)
                {
                    nDestRemainingX = nDestWidth;
                    nSrcX++;
                }
                nSrcRemainingX = nSrcWidth;
                nDestX++;
            }
            else
            {
                for (int i = 0; i < nBPP; i++)
                {
                    pRow[nDestX * nBPP + i] +=
                        nRows * nDestRemainingX * pImage[(nSrcY * nSrcWidth + nSrcX) * nBPP + i];
                }
                nSrcRemainingX -= nDestRemainingX;
                nDestRemainingX = nDestWidth;
                nSrcX++;
            }
        }
        if (nDestRemainingY >= nSrcRemainingY)
        {
            int nArea = nSrcWidth * nSrcHeight;

            for (nDestX = 0; nDestX < nDestWidth; nDestX++)
            {
                for (int i = 0; i < nBPP; i++)
                {
                    pScaled[(nDestY * nDestWidth + nDestX) * nBPP + i] =
                        (nArea / 2 + pRow[nDestX * nBPP + i]) / nArea;
                }
            }
            nDestRemainingY -= nSrcRemainingY;
            if (nDestRemainingY == 0)
            {
                nDestRemainingY = nDestHeight;
                nSrcY++;
            }
            nSrcRemainingY = nSrcHeight;
            nDestY++;
            memset(pRow, 0, nRowBytes);
        }
        else
        {
            nSrcRemainingY -= nDestRemainingY;
            nDestRemainingY = nDestHeight;
            nSrcY++;
        }
    }
    delete[] pRow;
    return pScaled;
}

unsigned char* ImageDownSampleToRequiredSize(int nWidth, int nHeight, unsigned char* pImage, int nFactor)
{
    int nNewWidth = nWidth / nFactor;
    int nNewHeight = nHeight / nFactor;

    g_nImagesDownSampled++;

    unsigned char* pDest = new unsigned char[nNewHeight * nNewWidth * 4];
    int anSum[4] = {0, 0, 0, 0};
    int anColor[4];

    for (int y = 0; y < nNewHeight; y++)
    {
        for (int x = 0; x < nNewWidth; x++)
        {
            for (int j = 0; j < nFactor; j++)
            {
                for (int i = 0; i < nFactor; i++)
                {
                    anSum[0] += pImage[((y * nWidth + x) * nFactor + j * nWidth + i) * 4];
                    anSum[1] += pImage[((y * nWidth + x) * nFactor + j * nWidth + i) * 4 + 1];
                    anSum[2] += pImage[((y * nWidth + x) * nFactor + j * nWidth + i) * 4 + 2];
                    anSum[3] += pImage[((y * nWidth + x) * nFactor + j * nWidth + i) * 4 + 3];
                }
            }
            anColor[0] = anSum[0] / (nFactor * nFactor);
            anColor[1] = anSum[1] / (nFactor * nFactor);
            anColor[2] = anSum[2] / (nFactor * nFactor);
            anColor[3] = anSum[3] / (nFactor * nFactor);
            pDest[(y * nNewWidth + x) * 4] = anColor[0];
            pDest[(y * nNewWidth + x) * 4 + 1] = anColor[1];
            pDest[(y * nNewWidth + x) * 4 + 2] = anColor[2];
            pDest[(y * nNewWidth + x) * 4 + 3] = anColor[3];
            for (int k = 0; k < 4; k++)
            {
                anSum[k] = 0;
            }
        }
    }
    return pDest;
}

unsigned char* ImageDownSample(int nWidth, int nHeight, int nBPP, unsigned char* pImage)
{
    int nNewWidth = nWidth / 2;
    int nNewHeight = nHeight / 2;

    g_nImagesDownSampled++;

    unsigned char* pDest = new unsigned char[nNewHeight * nNewWidth * nBPP];
    int i;

    if (nBPP == 3 || nBPP == 4 || nBPP == 1)
    {
        for (int y = 0; y < nNewHeight; y++)
        {
            for (int x = 0; x < nNewWidth; x++)
            {
                for (i = 0; i < nBPP; i++)
                {
                    pDest[(y * nNewWidth + x) * nBPP + i] =
                        (pImage[(2 * y * nWidth + 2 * x) * nBPP + i] +
                         pImage[(2 * y * nWidth + 2 * x + 1) * nBPP + i] +
                         pImage[((2 * y + 1) * nWidth + 2 * x) * nBPP + i] +
                         pImage[((2 * y + 1) * nWidth + 2 * x + 1) * nBPP + i]) / 4;
                }
            }
        }
    }
    else if (nBPP == 2)
    {
        for (int y = 0; y < nNewHeight; y++)
        {
            for (int x = 0; x < nNewWidth; x++)
            {
                for (i = 0; i < nBPP; i++)
                {
                    pDest[(y * nNewWidth + x) * nBPP + i] = 0;
                    pDest[(y * nNewWidth + x) * nBPP + i] |=
                        (((pImage[(2 * y * nWidth + 2 * x) * nBPP + i] & 0xF0) +
                          (pImage[(2 * y * nWidth + 2 * x + 1) * nBPP + i] & 0xF0) +
                          (pImage[((2 * y + 1) * nWidth + 2 * x) * nBPP + i] & 0xF0) +
                          (pImage[((2 * y + 1) * nWidth + 2 * x + 1) * nBPP + i] & 0xF0)) / 4) & 0xF0;
                    pDest[(y * nNewWidth + x) * nBPP + i] |=
                        (((pImage[(2 * y * nWidth + 2 * x) * nBPP + i] & 0x0F) +
                          (pImage[(2 * y * nWidth + 2 * x + 1) * nBPP + i] & 0x0F) +
                          (pImage[((2 * y + 1) * nWidth + 2 * x) * nBPP + i] & 0x0F) +
                          (pImage[((2 * y + 1) * nWidth + 2 * x + 1) * nBPP + i] & 0x0F)) / 4) & 0x0F;
                }
            }
        }
    }
    return pDest;
}

unsigned char* ImageDownSampleCompressed(int nWidth, int nHeight, int nBPP, unsigned char* pImage, int nLevel)
{
    unsigned char* pMipImage = NULL;

    while (nWidth != 0 || nHeight != 0)
    {
        if (nLevel == 0)
        {
            pMipImage = pImage;
        }
        if (nWidth == 0)
        {
            nWidth = 1;
        }
        if (nHeight == 0)
        {
            nHeight = 1;
        }
        pImage += AurTextureSizeofMipLevel(nWidth, nHeight, nBPP == 4 ? 16 : 8);
        nWidth >>= 1;
        nHeight >>= 1;
        nLevel--;
    }

    int nSize = pImage - pMipImage;
    unsigned char* pDest = new unsigned char[nSize];
    memcpy(pDest, pMipImage, nSize);
    return pDest;
}
// PC 0x00619550
void ImageGammaCorrect(int nWidth, int nHeight, int nBPP, unsigned char* pImage,
                       float fGamma)
{
    int nSize;
    int i;

    if (fGamma != 1.0f)
    {
        nSize = nHeight * nWidth * nBPP;
        for (i = 0; i < nSize; i++)
        {
            float fInverse = 1.0f / fGamma;
            pImage[i] =
                (unsigned char)(pow(pImage[i] * 0.003921569f, fInverse) *
                                255.0f);
        }
    }
}

// PC 0x0061A160
void ImageWriteTGA(char* sFileName, int nWidth, int nHeight, int nBPP,
                   unsigned char* pImage)
{
    TGAOutHeader header;
    int nSize;
    unsigned char* pBuffer;

    header.nIDLength = 0;
    header.nColorMapType = 0;
    header.nImageType = 2;
    header.nColorMapStartLow = 0;
    header.nColorMapStartHigh = 0;
    header.nColorMapLengthLow = 0;
    header.nColorMapLengthHigh = 0;
    header.nColorMapDepth = 0;
    header.nXOrigin = 0;
    header.nYOrigin = 0;
    header.nWidth = nWidth;
    header.nHeight = nHeight;
    header.nBitsPerPixel = 8 * nBPP;
    header.nDescriptor = 0;

    FILE* pFile = fopen(sFileName, "wb");
    fwrite(&header, sizeof(header), 1, pFile);
    nSize = nBPP * nHeight * nWidth;
    pBuffer = ImageDup(pImage, nWidth, nHeight, nBPP, FALSE);
    ImageFlipY(pBuffer, nWidth, nHeight, nBPP);
    ImageFlipRB(pBuffer, nWidth, nHeight, nBPP);
    fwrite(pBuffer, 1, nSize, pFile);
    operator delete(pBuffer);
    fclose(pFile);
}

void ImageWriteS3TC(FILE* pFile, int nWidth, int nHeight, int nBPP, float fScale, int nSize,
                    unsigned char* pImage)
{
    if (pFile == NULL)
    {
        return;
    }

    int nBlockBytes = nBPP == 4 ? 16 : 8;

    fwrite(&nWidth, 4, 1, pFile);
    fwrite(&nHeight, 4, 1, pFile);
    fwrite(&nBPP, 4, 1, pFile);
    fwrite(&nSize, 4, 1, pFile);
    fwrite(&fScale, 4, 1, pFile);
    fwrite(pImage, 1, nSize, pFile);

    unsigned char* pMipImage = pImage;
    int nMipWidth = nWidth >> 1;
    int nMipHeight = nHeight >> 1;

    while (nMipWidth != 0 || nMipHeight != 0)
    {
        if (nMipWidth == 0)
        {
            nMipWidth = 1;
        }
        if (nMipHeight == 0)
        {
            nMipHeight = 1;
        }
        pMipImage += nSize;
        nSize = AurTextureSizeofMipLevel(nMipWidth, nMipHeight, nBlockBytes);
        fwrite(pMipImage, 1, nSize, pFile);
        nMipWidth >>= 1;
        nMipHeight >>= 1;
    }
}

void ImageWrite16bit(FILE* pFile, unsigned char* pImage, int nWidth, int nHeight, float fScale, int nFormat)
{
    fwrite(&nWidth, 4, 1, pFile);
    fwrite(&nHeight, 4, 1, pFile);
    fwrite(&fScale, 4, 1, pFile);
    fwrite(&nFormat, 4, 1, pFile);
    fwrite(pImage, 1, nWidth * nHeight * 2, pFile);
}

void ImageWrite16bit(char* sFileName, unsigned char* pImage, int nWidth, int nHeight, float fScale, int nFormat)
{
    FILE* pFile = fopen(sFileName, "wb");

    ImageWrite16bit(pFile, pImage, nWidth, nHeight, fScale, nFormat);
    fclose(pFile);
}

unsigned char* ImageRead16bit(char* sFileName, int* pnWidth, int* pnHeight, float* pfScale, int* pnFormat)
{
    char sPath[256];
    FILE* pFile;
    unsigned char* pImage;

    safestrcpy(sPath, sFileName, sizeof(sPath));
    pFile = fopen(sPath, "rb");
    if (pFile == NULL)
    {
        strcat(sPath, ".4pc");
        pFile = fopen(sPath, "rb");
    }
    if (pFile == NULL)
    {
        return NULL;
    }
    fread(pnWidth, 4, 1, pFile);
    fread(pnHeight, 4, 1, pFile);
    fread(pfScale, 4, 1, pFile);
    fread(pnFormat, 4, 1, pFile);
    pImage = new unsigned char[*pnWidth * *pnHeight * 2];
    fread(pImage, 1, *pnWidth * *pnHeight * 2, pFile);
    fclose(pFile);
    return pImage;
}

int ImageRead16bitHeader(char* sFileName, int* pnWidth, int* pnHeight, float* pfScale, int* pnFormat)
{
    char sPath[256];
    FILE* pFile;

    safestrcpy(sPath, sFileName, sizeof(sPath));
    pFile = fopen(sPath, "rb");
    if (pFile == NULL)
    {
        strcat(sPath, ".4pc");
        pFile = fopen(sPath, "rb");
    }
    if (pFile == NULL)
    {
        return 0;
    }
    fread(pnWidth, 4, 1, pFile);
    fread(pnHeight, 4, 1, pFile);
    fread(pfScale, 4, 1, pFile);
    fread(pnFormat, 4, 1, pFile);
    fclose(pFile);
    return 1;
}

int ImageReadS3TCHeader(FILE* pFile, int* pnWidth, int* pnHeight, int* pnBPP, int* pnSize, float* pfScale)
{
    if (pFile == NULL)
    {
        return 0;
    }
    *pnSize = 0;
    *pnWidth = 0;
    *pnHeight = 0;
    *pnBPP = 0;
    *pfScale = -1.0f;
    fread(pnWidth, 4, 1, pFile);
    fread(pnHeight, 4, 1, pFile);
    fread(pnBPP, 4, 1, pFile);
    fread(pnSize, 4, 1, pFile);
    fread(pfScale, 4, 1, pFile);
    return 1;
}

int ImageReadS3TCHeader(char* sFileName, int* pnWidth, int* pnHeight, int* pnBPP, int* pnSize, float* pfScale)
{
    char sPath[256];
    FILE* pFile;

    if (sFileName == NULL || *sFileName == 0)
    {
        return 0;
    }
    *pnSize = 0;
    *pnWidth = 0;
    *pnHeight = 0;
    *pnBPP = 0;
    safesprintf(sPath, sizeof(sPath), "%s", sFileName);
    pFile = fopen(sPath, "rb");
    if (pFile == NULL)
    {
        safesprintf(sPath, sizeof(sPath), "%s.dds", sFileName);
        pFile = fopen(sPath, "rb");
    }
    if (pFile == NULL)
    {
        return 0;
    }
    ImageReadS3TCHeader(pFile, pnWidth, pnHeight, pnBPP, pnSize, pfScale);
    fclose(pFile);
    return 1;
}

unsigned char* ImageReadS3TC(FILE* pFile, int* pnWidth, int* pnHeight, int* pnBPP, int* pnSize, float* pfScale)
{
    if (pFile == NULL)
    {
        return NULL;
    }
    fread(pnWidth, 4, 1, pFile);
    fread(pnHeight, 4, 1, pFile);
    fread(pnBPP, 4, 1, pFile);
    fread(pnSize, 4, 1, pFile);
    fread(pfScale, 4, 1, pFile);

    int nBlockBytes = *pnBPP == 4 ? 16 : 8;
    int nImageSize = AurTextureSizeofDXTXImage(*pnWidth, *pnHeight, nBlockBytes, 0, false);

    if (nImageSize < *pnSize)
    {
        nImageSize = *pnSize;
    }

    unsigned char* pImage = new unsigned char[nImageSize];
    fread(pImage, 1, *pnSize, pFile);

    unsigned char* pMipImage = pImage;
    int nSize = *pnSize;
    int nWidth = *pnWidth >> 1;
    int nHeight = *pnHeight >> 1;

    while (nWidth != 0 || nHeight != 0)
    {
        if (nWidth == 0)
        {
            nWidth = 1;
        }
        if (nHeight == 0)
        {
            nHeight = 1;
        }
        pMipImage += nSize;
        nSize = AurTextureSizeofMipLevel(nWidth, nHeight, nBlockBytes);
        fread(pMipImage, 1, nSize, pFile);
        nWidth >>= 1;
        nHeight >>= 1;
    }
    return pImage;
}

unsigned char* ImageReadS3TC(char* sFileName, int* pnWidth, int* pnHeight, int* pnBPP, int* pnSize, float* pfScale)
{
    char sPath[256];
    FILE* pFile;
    unsigned char* pImage;

    if (sFileName == NULL || *sFileName == 0)
    {
        return NULL;
    }
    safesprintf(sPath, sizeof(sPath), "%s", sFileName);
    pFile = fopen(sPath, "rb");
    if (pFile == NULL)
    {
        safesprintf(sPath, sizeof(sPath), "%s.dds", sFileName);
        pFile = fopen(sPath, "rb");
    }
    if (pFile == NULL)
    {
        return NULL;
    }
    pImage = ImageReadS3TC(pFile, pnWidth, pnHeight, pnBPP, pnSize, pfScale);
    fclose(pFile);
    return pImage;
}

// PC 0x006195D0
int ImageReadTGAHeader(FILE* pFile, int* pnWidth, int* pnHeight, int* pnBPP)
{
    TGAHeader header;

    fread(&header, sizeof(header), 1, pFile);
    *pnWidth = header.nWidth;
    *pnHeight = header.nHeight;
    *pnBPP = header.nBitsPerPixel >> 3;
    return *pnBPP;
}
// PC 0x00619610
unsigned char* ImageReadTGAImage(FILE* pFile, int nWidth, int nHeight, int nBPP)
{
    unsigned char* pImage = new unsigned char[nBPP * nHeight * nWidth];

    fread(pImage, 1, nBPP * nHeight * nWidth, pFile);
    return pImage;
}
// PC 0x00619640
unsigned char* ImageReadTGA(char* sFileName, int* pnWidth, int* pnHeight,
                            int* pnBPP)
{
    FILE* pFile;
    unsigned char* pImage;
    char sPath[256];

    if (sFileName == NULL || *sFileName == 0)
    {
        return NULL;
    }
    safesprintf(sPath, sizeof(sPath), "%s", sFileName);
    pFile = fopen(sPath, "rb");
    if (pFile == NULL)
    {
        safesprintf(sPath, sizeof(sPath), "%s.tga", sFileName);
        pFile = fopen(sPath, "rb");
    }
    if (pFile == NULL)
    {
        return NULL;
    }
    ImageReadTGAHeader(pFile, pnWidth, pnHeight, pnBPP);
    pImage = ImageReadTGAImage(pFile, *pnWidth, *pnHeight, *pnBPP);
    fclose(pFile);
    ImageFlipRB(pImage, *pnWidth, *pnHeight, *pnBPP);
    return pImage;
}
unsigned char* ImageReadTGA(FILE* pFile, int* pnWidth, int* pnHeight, int* pnBPP)
{
    unsigned char* pImage;

    if (pFile == NULL)
    {
        return NULL;
    }
    ImageReadTGAHeader(pFile, pnWidth, pnHeight, pnBPP);
    pImage = ImageReadTGAImage(pFile, *pnWidth, *pnHeight, *pnBPP);
    ImageFlipRB(pImage, *pnWidth, *pnHeight, *pnBPP);
    return pImage;
}

// PC 0x00619760
unsigned char* ImageRead(char* sFileName, int* pnWidth, int* pnHeight,
                         int* pnBPP)
{
    return ImageReadTGA(sFileName, pnWidth, pnHeight, pnBPP);
}
unsigned char* ImageRead(FILE* pFile, int* pnWidth, int* pnHeight, int* pnBPP)
{
    return ImageReadTGA(pFile, pnWidth, pnHeight, pnBPP);
}

// PC 0x00619770
int ImageReadHeader(char* sFileName, int* pnWidth, int* pnHeight, int* pnBPP)
{
    char sPath[256];
    FILE* pFile;

    if (sFileName == NULL || *sFileName == 0)
    {
        return 0;
    }
    *pnWidth = 0;
    *pnHeight = 0;
    *pnBPP = 0;
    safesprintf(sPath, sizeof(sPath), "%s", sFileName);
    pFile = fopen(sPath, "rb");
    if (pFile == NULL)
    {
        safesprintf(sPath, sizeof(sPath), "%s.tga", sFileName);
        pFile = fopen(sPath, "rb");
    }
    if (pFile != NULL)
    {
        ImageReadTGAHeader(pFile, pnWidth, pnHeight, pnBPP);
        fclose(pFile);
        return 1;
    }
    return 0;
}

unsigned char* ImageReadProcessed(char* sFileName, int* pnWidth, int* pnHeight, char* sFormat, int* pnBPP,
                                  int* pnMipMaps, int* pnSize, int* pnFrames, float* pfScale, float* pfBias,
                                  char* sTXI)
{
    return NULL;
}

int ImageReadProcessedHeader(char* sFileName, int* pnWidth, int* pnHeight, char* sFormat, int* pnBPP,
                             int* pnMipMaps, float* pfScale, float* pfBias, char* sTXI)
{
    return 0;
}

unsigned char* ImageConvert32to16bit(unsigned char* pImage, int nWidth, int nHeight, int nBPP, int* pnFormat)
{
    unsigned char* pConverted = new unsigned char[nWidth * nHeight * 2];

    for (int y = 0; y < nHeight; y++)
    {
        for (int x = 0; x < nWidth; x++)
        {
            int nIndex = (y * nWidth + x) * nBPP;
            unsigned char nRed = pImage[nIndex];
            unsigned char nGreen = pImage[nIndex + 1];
            unsigned char nBlue = pImage[nIndex + 2];
            unsigned char nAlpha = nBPP == 3 ? 255 : pImage[nIndex + 3];

            pConverted[2 * (y * nWidth + x)] = (nBlue & 0xF0) | (nAlpha >> 4);
            pConverted[2 * (y * nWidth + x) + 1] = (nRed & 0xF0) | (nGreen >> 4);
        }
    }
    *pnFormat = IMAGE_FORMAT_4444;
    return pConverted;
}

void ImageFree(void* pImage, int nWidth, int nHeight, int nBPP)
{
    delete[] (unsigned char*)pImage;
}

Complex operator*(const Complex& a, const Complex& b)
{
    return Complex(a.m_fReal * b.m_fReal - a.m_fImaginary * b.m_fImaginary,
                   a.m_fReal * b.m_fImaginary + a.m_fImaginary * b.m_fReal);
}

Complex operator*(const Complex& a, float f)
{
    return Complex(a.m_fReal * f, a.m_fImaginary * f);
}

Complex operator+(const Complex& a, const Complex& b)
{
    return Complex(a.m_fReal + b.m_fReal, a.m_fImaginary + b.m_fImaginary);
}

float magnitudesqr(const Complex& a)
{
    return a.m_fReal * a.m_fReal + a.m_fImaginary * a.m_fImaginary;
}

int Mandelval(Complex c)
{
    int n;
    Complex z(0.0f, 0.0f);

    for (n = 0; n < FRACTAL_MAX_ITERATIONS && magnitudesqr(z) < 4.0f; n++)
    {
        z = z * z + c;
    }
    return n;
}

void ImageMandel(int nWidth, int nHeight, int nBPP, unsigned char* pImage, float fX, float fY, float fScale)
{
    unsigned char aColor[4] = {0, 0, 0, 255};
    Complex vCorner(fX - fScale, fY - fScale);
    float fSize = fScale + fScale;

    for (int nY = 0; nY < nHeight; nY++)
    {
        for (int nX = 0; nX < nWidth; nX++)
        {
            Complex vOffset((float)nX / nWidth * fSize, (float)nY / nHeight * fSize);
            int nIteration = Mandelval(vOffset + vCorner);

            aColor[0] = (unsigned char)((nIteration % 8) << 5);
            aColor[1] = (unsigned char)(((nIteration / 8) % 8) << 5);
            aColor[2] = (unsigned char)(((nIteration / 64) % 8) << 5);
            memcpy(&pImage[(nX + nY * nWidth) * nBPP], aColor, nBPP);
        }
    }
}

int Juliaval(Complex c, Complex z)
{
    int n;

    for (n = 0; n < FRACTAL_MAX_ITERATIONS && magnitudesqr(z) < 4.0f; n++)
    {
        z = z * z + c;
    }
    return n;
}

void ImageJulia(int nWidth, int nHeight, int nBPP, unsigned char* pImage, float fX, float fY)
{
    unsigned char aColor[4] = {0, 0, 0, 255};
    Complex vCorner(-2.0f, -2.0f);

    for (int nY = 0; nY < nHeight; nY++)
    {
        for (int nX = 0; nX < nWidth; nX++)
        {
            Complex vOffset((float)nX / nWidth * 4.0f, (float)nY / nHeight * 4.0f);
            int nIteration = Juliaval(Complex(fX, fY), vOffset + vCorner);

            aColor[0] = (unsigned char)((nIteration % 8) << 5);
            aColor[1] = (unsigned char)(((nIteration / 8) % 8) << 5);
            aColor[2] = (unsigned char)(((nIteration / 64) % 8) << 5);
            memcpy(&pImage[(nX + nY * nWidth) * nBPP], aColor, nBPP);
        }
    }
}
// PC 0x00619890
unsigned char ImageInterpolate(unsigned char* pImage, float fX, float fY,
                               int nWidth, int nHeight)
{
    int nX = (int)floor(fX);
    int nY = (int)floor(fY);
    float fXFraction = fX - nX;
    float fYFraction = fY - nY;
    int nNextX = (nX + 1) % nWidth;
    int nNextY = (nY + 1) % nHeight;
    float fValue =
        (pImage[nX + nY * nWidth] * (1.0f - fXFraction) +
         pImage[nNextX + nY * nWidth] * fXFraction) * (1.0f - fYFraction) +
        (pImage[nX + nNextY * nWidth] * (1.0f - fXFraction) +
         pImage[nNextX + nNextY * nWidth] * fXFraction) * fYFraction;
    int nResult;

    roundToInt(nResult, fValue);
    return (unsigned char)nResult;
}
// PC 0x006199B0
unsigned char* ImageBuildPerlin(int nSize, float fScale)
{
    unsigned char* pImage = new unsigned char[nSize * nSize];
    int i;

    for (i = 0; i < nSize * nSize; i++)
    {
        pImage[i] = (unsigned char)((rand() % 128 - 64) * fScale + 127.0f);
    }
    return pImage;
}
// PC 0x00619A10
unsigned char ImageGetPerlinPixel(unsigned char** ppImages, int nRow, int nColumn,
                        int nStart, int nLevels, int nSize)
{
    int nLevelSize = nStart;
    float fRow = (float)nRow / nSize;
    float fColumn = (float)nColumn / nSize;
    int nPixel = 0;

    for (int i = 0; i < nLevels; i++)
    {
        nPixel += ImageInterpolate(ppImages[i], nLevelSize * fRow,
                                    nLevelSize * fColumn, nLevelSize, nLevelSize) -
                  IMAGE_PERLIN_BIAS;
        nLevelSize *= 2;
    }
    return (unsigned char)nPixel + IMAGE_PERLIN_BIAS;
}
// PC 0x00619A90
float ImageGetAlphaMean(unsigned char* pImage, int nWidth, int nHeight,
                        int nBPP)
{
    float fSum;
    int nPixels;
    int i;

    if (nBPP < 4)
    {
        return 1.0f;
    }
    fSum = 0.0f;
    nPixels = nWidth * nHeight;
    for (i = 0; i < nPixels; i++)
    {
        fSum += pImage[nBPP * i + 3] * 0.003921569f;
    }
    return fSum / nPixels;
}
// PC 0x00619BB0
float ImageGetByteMean(unsigned char* pImage, int nWidth, int nHeight, int nBPP,
                       int nPitch)
{
    float fSum = 0.0f;
    int nRowSize = nWidth * nBPP;
    int i;
    int j;
    for (i = 0; i < nHeight; i++)
    {
        float fRowSum = 0.0f;

        for (j = 0; j < nRowSize; j++)
        {
            float fByte = pImage[i * nPitch + j];
            fRowSum += fByte;
        }
        fSum += fRowSum * 0.003921569f;
    }
    return fSum / (nHeight * nRowSize);
}
void ImageLowpassLowQualityBlur(unsigned char* pImage, unsigned char* pSource, int nWidth, int nHeight,
                                int nSection)
{
    static float filter[3][3] =
    {
        {0.0f, 0.1f, 0.0f},
        {0.1f, 0.5f, 0.1f},
        {0.0f, 0.1f, 0.0f}
    };
    int i;
    int j;
    int k;
    int l;

    for (i = nSection * nHeight / 3; i < (nSection + 1) * nHeight / 3; i++)
    {
        for (j = 0; j < nWidth; j++)
        {
            for (k = 0; k < 3; k++)
            {
                int nRow = (nHeight + i + k - 1) % nHeight;
                for (l = 0; l < 3; l++)
                {
                    if ((l != 0 && l != 2) || (k != 0 && k != 2))
                    {
                        pImage[i * nWidth + j] +=
                            (unsigned char)(pSource[nRow * nWidth +
                                                    (nWidth + j + l - 1) % nWidth] *
                                            filter[k][l]);
                    }
                }
            }
        }
    }
}

// PC 0x00619C80
void ImageLowpassLowQualityBlur2(unsigned char* pImage, int nWidth,
                                 int nHeight)
{
    static unsigned char* newimage = new unsigned char[nWidth * nHeight];
    static int oldheight = nHeight;
    static int oldwidth = nWidth;
    static unsigned char integerfilter[3][3] =
    {
        {0, 3, 0},
        {3, 1, 3},
        {0, 3, 0}
    };

    int i;
    int j;
    int k;
    int l;

    if (oldheight != nHeight || oldwidth != nWidth)
    {
        delete[] newimage;
        newimage = new unsigned char[nWidth * nHeight];
        oldheight = nHeight;
        oldwidth = nWidth;
    }
    memset(newimage, 0, nWidth * nHeight);
    for (i = 0; i < nHeight; i++)
    {
        for (j = 0; j < nWidth; j++)
        {
            for (k = 0; k < 3; k++)
            {
                int nRow = (nHeight + i + k - 1) % nHeight;
                for (l = 0; l < 3; l++)
                {
                    if ((l != 0 && l != 2) || (k != 0 && k != 2))
                    {
                        newimage[i * nWidth + j] +=
                            pImage[nRow * nWidth +
                                   (nWidth + j + l - 1) % nWidth] >>
                            integerfilter[k][l];
                    }
                }
            }
        }
    }
    memcpy(pImage, newimage, nWidth * nHeight);
}
void ImageLowpassBlur(unsigned char* pImage, int nWidth, int nHeight, int nBPP)
{
    static float filter[3][3] =
    {
        {0.025f, 0.1f, 0.025f},
        {0.1f, 0.5f, 0.1f},
        {0.025f, 0.1f, 0.025f}
    };
    int nSize = nWidth * nHeight * nBPP;
    unsigned char* newimage = new unsigned char[nSize];
    int i;
    int j;
    int k;
    int l;
    int m;

    memset(newimage, 0, nSize);
    for (i = 0; i < nHeight; i++)
    {
        for (j = 0; j < nWidth; j++)
        {
            for (k = 0; k < 3; k++)
            {
                int nRow = (nHeight + i + k - 1) % nHeight;
                for (l = 0; l < 3; l++)
                {
                    int nColumn = (nWidth + j + l - 1) % nWidth;
                    for (m = 0; m < nBPP; m++)
                    {
                        newimage[(i * nWidth + j) * nBPP + m] +=
                            (unsigned char)(pImage[(nRow * nWidth + nColumn) * nBPP + m] * filter[k][l]);
                    }
                }
            }
        }
    }
    memcpy(pImage, newimage, nSize);
    delete[] newimage;
}

unsigned char* ImageAddColorModulateAlpha(unsigned char* pImage, int nWidth, int nHeight, int nBPP,
                                          unsigned char nRed, unsigned char nGreen, unsigned char nBlue)
{
    if (nBPP < 4)
    {
        return pImage;
    }
    for (int y = 0; y < nHeight; y++)
    {
        for (int x = 0; x < nWidth; x++)
        {
            int nIndex = (y * nWidth + x) * nBPP;
            float fAlpha = pImage[nIndex + 3] / 255.0f;

            pImage[nIndex] = (unsigned char)(pImage[nIndex] * fAlpha + nRed * (1.0f - fAlpha));
            pImage[nIndex + 1] = (unsigned char)(pImage[nIndex + 1] * fAlpha + nGreen * (1.0f - fAlpha));
            pImage[nIndex + 2] = (unsigned char)(pImage[nIndex + 2] * fAlpha + nBlue * (1.0f - fAlpha));
            pImage[nIndex + 3] = 255;
        }
    }
    return pImage;
}

// PC 0x00619EC0
unsigned char* ImageGetSubImage(unsigned char* pImage, int nWidth, int nHeight,
                                int nBPP, int nX, int nY, int nSubWidth,
                                int nSubHeight)
{
    unsigned char* pSubImage = new unsigned char[nBPP * nSubWidth * nSubHeight];

    for (int y = 0; y < nSubHeight; y++)
    {
        for (int x = 0; x < nSubWidth; x++)
        {
            memcpy(pSubImage + (y * nSubWidth + x) * nBPP, pImage + ((y + nY) * nWidth + nX + x) * nBPP, nBPP);
        }
    }
    return pSubImage;
}
// PC 0x00619F90
void ImageFillAlpha(unsigned char* pImage, int nWidth, int nHeight, int nBPP,
                    const Vector& vColor)
{
    if (nBPP == 4)
    {
        for (int i = 0; i < nHeight; i++)
        {
            for (int j = 0; j < nWidth; j++)
            {
                int nOffset = 4 * (j + nWidth * i);
                float fPixelRed = pImage[nOffset];
                float fPixelGreen = pImage[nOffset + 1];
                float fPixelBlue = pImage[nOffset + 2];
                float fPixelAlpha = pImage[nOffset + 3];
                Vector vPixel;
                vPixel.m_fX = fPixelRed / 255.0f;
                vPixel.m_fY = fPixelGreen / 255.0f;
                vPixel.m_fZ = fPixelBlue / 255.0f;
                float fAlpha = fPixelAlpha / 255.0f;
                Vector vResult;
                vResult = fAlpha * vPixel + (1.0f - fAlpha) * vColor;
                int nRed, nGreen, nBlue;
                roundToInt(nRed, vResult.m_fX * 255.0f);
                roundToInt(nGreen, vResult.m_fY * 255.0f);
                roundToInt(nBlue, vResult.m_fZ * 255.0f);
                pImage[nOffset] = (unsigned char)nRed;
                pImage[nOffset + 1] = (unsigned char)nGreen;
                pImage[nOffset + 2] = (unsigned char)nBlue;
                pImage[nOffset + 3] = 255;
            }
        }
    }
}

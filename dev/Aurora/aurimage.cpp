#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../math3d/math3d.h"
#include "aurora.h"
#include "aurimage.h"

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

unsigned char* ImageDup(unsigned char* pImage, int nWidth, int nHeight, int nBPP, int bCompressed)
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
    fwrite(&header, 0x12, 1, pFile);
    nSize = nBPP * nHeight * nWidth;
    pBuffer = ImageDup(pImage, nWidth, nHeight, nBPP, 0);
    ImageFlipY(pBuffer, nWidth, nHeight, nBPP);
    ImageFlipRB(pBuffer, nWidth, nHeight, nBPP);
    fwrite(pBuffer, 1, nSize, pFile);
    operator delete(pBuffer);
    fclose(pFile);
}

// PC 0x006195D0
int ImageReadTGAHeader(FILE* pFile, int* pnWidth, int* pnHeight, int* pnBPP)
{
    TGAHeader header;

    fread(&header, 18, 1, pFile);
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
    safesprintf(sPath, 256, "%s", sFileName);
    pFile = fopen(sPath, "rb");
    if (pFile == NULL)
    {
        safesprintf(sPath, 256, "%s.tga", sFileName);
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
// PC 0x00619760
unsigned char* ImageRead(char* sFileName, int* pnWidth, int* pnHeight,
                         int* pnBPP)
{
    return ImageReadTGA(sFileName, pnWidth, pnHeight, pnBPP);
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
    safesprintf(sPath, 256, "%s", sFileName);
    pFile = fopen(sPath, "rb");
    if (pFile == NULL)
    {
        safesprintf(sPath, 256, "%s.tga", sFileName);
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

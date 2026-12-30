#ifndef AURIMAGE_H
#define AURIMAGE_H

#include <stdio.h>

class Vector;

unsigned char* ImageReadProcessed(char* sFileName, int* pnWidth, int* pnHeight, char* sFormat, int* pnBPP,
                                  int* pnMipMaps, int* pnSize, int* pnFrames, float* pfScale, float* pfBias,
                                  char* sTXI);
int ImageReadProcessedHeader(char* sFileName, int* pnWidth, int* pnHeight, char* sFormat, int* pnBPP,
                             int* pnMipMaps, float* pfScale, float* pfBias, char* sTXI);

#pragma pack(push, 1)
struct TGAHeader
{
    unsigned char nIDLength;
    unsigned char nColorMapType;
    unsigned char nImageType;
    unsigned short nColorMapStart;
    unsigned short nColorMapLength;
    unsigned char nColorMapDepth;
    unsigned short nXOrigin;
    unsigned short nYOrigin;
    unsigned short nWidth;
    unsigned short nHeight;
    unsigned char nBitsPerPixel;
    unsigned char nDescriptor;
};

struct TGAOutHeader
{
    unsigned char nIDLength;
    unsigned char nColorMapType;
    unsigned char nImageType;
    unsigned char nColorMapStartLow;
    unsigned char nColorMapStartHigh;
    unsigned char nColorMapLengthLow;
    unsigned char nColorMapLengthHigh;
    unsigned char nColorMapDepth;
    short nXOrigin;
    short nYOrigin;
    short nWidth;
    short nHeight;
    unsigned char nBitsPerPixel;
    unsigned char nDescriptor;
};
#pragma pack(pop)
#define IMAGE_PERLIN_BIAS 127

void ImageFlipY(unsigned char* pImage, int nWidth, int nHeight, int nBPP);
void ImageFlipRB(unsigned char* pImage, int nWidth, int nHeight, int nBPP);
unsigned char* ImageDup(unsigned char* pImage, int nWidth, int nHeight, int nBPP, BOOL bCompressed);
int ImageGetS3TCSize(int nWidth, int nHeight, int nBPP);
void ImageGammaCorrect(int nWidth, int nHeight, int nBPP, unsigned char* pImage, float fGamma);
int ImageReadTGAHeader(FILE* pFile, int* pnWidth, int* pnHeight, int* pnBPP);
unsigned char* ImageReadTGAImage(FILE* pFile, int nWidth, int nHeight, int nBPP);
unsigned char* ImageReadTGA(char* sFileName, int* pnWidth, int* pnHeight, int* pnBPP);
unsigned char* ImageReadTGA(FILE* pFile, int* pnWidth, int* pnHeight, int* pnBPP);
unsigned char* ImageRead(char* sFileName, int* pnWidth, int* pnHeight, int* pnBPP);
unsigned char* ImageRead(FILE* pFile, int* pnWidth, int* pnHeight, int* pnBPP);
int ImageReadHeader(char* sFileName, int* pnWidth, int* pnHeight, int* pnBPP);
unsigned char ImageInterpolate(unsigned char* pImage, float fX, float fY, int nWidth, int nHeight);
unsigned char* ImageBuildPerlin(int nSize, float fScale);
unsigned char ImageGetPerlinPixel(unsigned char** ppImages, int nRow, int nColumn, int nStart, int nLevels,
                                  int nSize);
float ImageGetAlphaMean(unsigned char* pImage, int nWidth, int nHeight, int nBPP);
float ImageGetByteMean(unsigned char* pImage, int nWidth, int nHeight, int nBPP, int nPitch);
void ImageLowpassLowQualityBlur(unsigned char* pImage, unsigned char* pSource, int nWidth, int nHeight, int nSection);
void ImageLowpassLowQualityBlur2(unsigned char* pImage, int nWidth, int nHeight);
void ImageLowpassBlur(unsigned char* pImage, int nWidth, int nHeight, int nBPP);
unsigned char* ImageGetSubImage(unsigned char* pImage, int nWidth, int nHeight, int nBPP, int nX, int nY,
                                int nSubWidth, int nSubHeight);
void ImageFillAlpha(unsigned char* pImage, int nWidth, int nHeight, int nBPP, const Vector& vColor);
void ImageWriteTGA(char* sFileName, int nWidth, int nHeight, int nBPP, unsigned char* pImage);
extern int g_nImagesDownSampled;

#endif

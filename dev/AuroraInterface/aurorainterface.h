#ifndef _AURORAINTERFACE_H_
#define _AURORAINTERFACE_H_

#include "exobase.h"
#include "exoresman.h"

#pragma pack(push, 1)
struct SResourceHelperInfo
{
    unsigned short nType;
    void* pOwner;
};
#pragma pack(pop)

class CResPVD : public CRes
{
public:
    CResPVD()
    {
        m_bAllocPrefix = TRUE;
    }
    virtual ~CResPVD();
};

class BinaryDataResource : public CResHelper<CResPVD, RESTYPE_PVD>
{
public:
    BOOL m_bLoaded;

    BinaryDataResource(const CResRef& cResRef);
    virtual ~BinaryDataResource();
    BOOL LoadBytes();
    void UnloadBytes();
    void* GetDataBytes();
    unsigned int GetDataSize();
};

class CAuroraTexture : public CResHelper<CResTGA, RESTYPE_TGA>
{
public:
    BOOL m_bLoaded;

    CAuroraTexture(CResRef cResRef, BOOL bAutoRequest);
    virtual ~CAuroraTexture();
    BOOL GetTextureAttrib(unsigned int* pnWidth, unsigned int* pnHeight, unsigned char* pnDepth);
    unsigned char* GetTextureDataPtr();
    unsigned int GetTextureDataSize();
    BOOL LoadTexture();
    void UnloadTexture();
    BOOL ReadTextureHeader(int* pnWidth, int* pnHeight, int* pnBytesPerPixel);
};

class CAuroraProcessedTexture : public CResHelper<CResTXB, RESTYPE_TXB>
{
public:
    CAuroraProcessedTexture(CResRef cResRef, BOOL bAutoRequest);
    virtual ~CAuroraProcessedTexture();
    BOOL GetProcessedTextureAttrib(int* pnWidth, int* pnHeight, char* pnEncoding, int* pnCompressedSize,
                                   int* pnDataSize, int* pnTXISize, int* pnTextureType, float* pfAlphaBlending,
                                   float* pfBumpMapScale, char* pnMipMapCount);
    unsigned char* GetProcessedTextureDataPtr();
    int GetProcessedTextureDataSize();
    unsigned char* GetProcessedTextureTXIPtr();
    int GetProcessedTextureTXISize();
    BOOL LoadTexture();
    void UnloadTexture();
    BOOL ReadProcessedTextureHeader(int* pnWidth, int* pnHeight, char* pnEncoding, int* pnCompressedSize,
                                    int* pnDataSize, float* pfAlphaBlending, float* pfBumpMapScale,
                                    char* pnMipMapCount);
};

class CAuroraVisibility : public CResHelper<CResVIS, RESTYPE_VIS>
{
public:
    BOOL m_bLoaded;

    CAuroraVisibility(CResRef cResRef, BOOL bAutoRequest);
    virtual ~CAuroraVisibility();
    unsigned int GetVisibilityDataSize();
    unsigned char* GetVisibilityDataPtr();
    BOOL LoadVisibility();
    void UnloadVisibility();
};

class CAuroraMAT : public CResHelper<CResMAT, RESTYPE_MAT>
{
public:
    BOOL m_bLoaded;

    CAuroraMAT(CResRef cResRef, BOOL bAutoRequest);
    virtual ~CAuroraMAT();
    unsigned int GetMATDataSize();
    unsigned char* GetMATDataPtr();
    BOOL LoadMAT();
    void UnloadMAT();
};

class CAuroraMAB : public CResHelper<CResMAB, RESTYPE_MAB>
{
public:
    BOOL m_bLoaded;

    CAuroraMAB(CResRef cResRef, BOOL bAutoRequest);
    virtual ~CAuroraMAB();
    unsigned int GetMABDataSize();
    unsigned char* GetMABDataPtr();
    BOOL LoadMAB();
    void UnloadMAB();
};

class CAuroraTXI : public CResHelper<CResTXI, RESTYPE_TXI>
{
public:
    BOOL m_bLoaded;

    CAuroraTXI(CResRef cResRef, BOOL bAutoRequest);
    virtual ~CAuroraTXI();
    unsigned int GetTXIDataSize();
    unsigned char* GetTXIDataPtr();
    BOOL LoadTXI();
    void UnloadTXI();
};

class CAuroraModelX : public CResHelper<CResMDX, RESTYPE_MDX>
{
public:
    CAuroraModelX(CResRef cResRef, BOOL bAutoRequest);
    virtual ~CAuroraModelX();
    BOOL Load();
    void Unload();
    unsigned int GetModelDataSize();
    unsigned char* GetModelDataPtr();
};

class CAuroraModel : public CResHelper<CResMDL, RESTYPE_MDL>
{
public:
    BOOL m_bLoaded;

    CAuroraModel(const CResRef& cResRef, BOOL bAutoRequest);
    virtual ~CAuroraModel();
    unsigned int GetModelDataSize();
    unsigned char* GetModelDataPtr();
    BOOL LoadModel();
    void UnloadModel();
};

#endif

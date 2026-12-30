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
    virtual ~CResPVD() {}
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
    BOOL GetTextureAttrib(unsigned long* pnWidth, unsigned long* pnHeight, unsigned char* pnDepth);
    unsigned char* GetTextureDataPtr();
    unsigned int GetTextureDataSize();
    BOOL CopyTextureData(unsigned char* pData);
    void PackAndSave(char* sFileName);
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
    int GetTextureSize();
    unsigned char* GetPtrToResHelperInfo();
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
    unsigned char* GetPtrToResHelperInfo();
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

class CAuroraInterface
{
public:
    static CExoLinkedList m_lstModel;

    static char* GetRIMDirectory()
    {
        return g_pExoResMan->m_sResourceImagePath.CStr();
    }
    static unsigned char* GetRaster(char* szName, int* pnWidth, int* pnHeight, int* pnBytesPerPixel);
    static void ReleaseRaster(void* pRaster, int nDataSize, int nTXISize, bool bProcessed, bool bCompressed,
                              bool b16Bit);
    static int ReadRasterHeader(char* szName, int* pnWidth, int* pnHeight, int* pnBytesPerPixel);
    static int ReadProcessedRasterHeader(char* szName, int* pnWidth, int* pnHeight, char* pnEncoding,
                                         int* pnCompressedSize, int* pnDataSize, float* pfAlphaBlending,
                                         float* pfBumpMapScale, char* pnMipMapCount);
    static int GetResourceImageFileState(char* szFileName);
    static BOOL ResourceImageFileExists(char* szFileName);
    static int RemoveResourceImageFile(char* szFileName);
    static BOOL AddResourceImageFile(char* szFileName, BOOL bBackgroundLoad);
    static unsigned int GetResourceImageFileSize(char* szFileName);
    static unsigned char* GetProcessedRaster(char* szName, int* pnWidth, int* pnHeight, char* pnEncoding,
                                             int* pnCompressedSize, int* pnDataSize, int* pnTXISize,
                                             int* pnTextureType, float* pfAlphaBlending, float* pfBumpMapScale,
                                             char* pnMipMapCount);
    static void* GetResource(char* szName, char* szExtension, int* pnSize, unsigned short* pnType);
    static void ReleaseResource(void* pResource, int nSize, unsigned short nType);
    static void RequestModel(char* szName);
    CAuroraInterface();
    ~CAuroraInterface();
    static unsigned short GetHighestPriorityTextureFormat(CResRef resRef, BOOL bTXB, BOOL bDDS, BOOL b4PC, BOOL bTGA);
};

extern "C"
{
extern char* (*AurGetResourceImagePath)();
extern int (*AurAddResourceImageFile)(char*, int);
extern int (*AurRemoveResourceImageFile)(char*);
extern int (*AurResourceImageFileState)(char*);
extern int (*AurResourceImageFileExists)(char*);
extern unsigned int (*AurGetResourceImageFileSize)(char*);
extern void* (*AurGetResource)(char*, char*, int*, unsigned short*);
extern void (*AurReleaseResource)(void*, int, unsigned short);
extern unsigned char* (*AurGetRaster)(char*, int*, int*, int*);
extern void (*AurReleaseRaster)(void*, int, int, bool, bool, bool);
extern int (*AurGetRasterHeader)(char*, int*, int*, int*);
extern unsigned char* (*AurGetProcessedRaster)(char*, int*, int*, char*, int*, int*, int*, int*, float*, float*,
                                               char*);
extern int (*AurGetProcessedRasterHeader)(char*, int*, int*, char*, int*, int*, float*, float*, char*);
}

int AurTextureSetDim(int nWidth, int nHeight);
int AurTextureSetMem(int nMem);

#endif

#ifndef AURTEXMAN_H
#define AURTEXMAN_H

#include "../math3d/math3d.h"
#include "aurlist.h"
#include "aurora.h"

namespace Aurora
{
enum AuroraTextureFormats
{
    TEXTURE_FORMAT_RGBA = 0,
    TEXTURE_FORMAT_RGB = 1,
    TEXTURE_FORMAT_LUMINANCE_ALPHA = 2,
    TEXTURE_FORMAT_LUMINANCE = 3, TEXTURE_FORMAT_BGRA = 4, TEXTURE_FORMAT_ALPHA = 5, TEXTURE_FORMAT_ALPHA_LUMINANCE = 6,
    TEXTURE_FORMAT_DXT1 = 7,
    TEXTURE_FORMAT_DXT5 = 8, TEXTURE_FORMAT_RGBA4 = 9
};
}

class CAurTextureBasic;
class CAurTexture;
class CAurScene;
int AurTextureSetAttributes(CAurTexture* pTexture, char* sField);

enum AuroraTextureClampFlags
{
    TEXTURE_CLAMP_S = 1,
    TEXTURE_CLAMP_T = 2
};

typedef struct
{
    unsigned char nz, ny, nx;
    unsigned char mag;
} Normal;
Normal* convertHeightFieldToNormalMap(unsigned char* pHeightField,
    int nWidth, int nHeight, int nRowWidth, int nRowCount, float fScale);
Normal* downSampleNormalMap(Normal* pSrc,
    int nWidth, int nHeight, int nDestWidth, int nDestHeight);

int BuildTextureNormalMap(unsigned char*, float, int&, int&, int, int, bool);
void AurTextureSetModeStatic();
void AurTextureSetModeDynamic();
int AurTextureSetDim(int nWidth, int nHeight);
void AurTextureMakeCurrent();
extern int usedtexturememory;
void AurTextureSuspendUpdates();
void AurTextureResumeUpdates();

void AurTextureEnableLowEndEnvMapping(Vector vColor);
void AurTextureDisableLowEndEnvMapping();
void AurTextureForceControllerUpdate();

void AurTextureAddRef(CAurTexture* pTexture);
void AurTextureRelease(CAurTexture* pTexture);
CAurTexture* AurTextureGet(const char* sName);
unsigned int AurTextureGetTID(CAurTexture* pTexture);
int AurTextureMessage(CAurTexture* pTexture, char* sMessage);
CAurTexture* AurTextureGet(char* sName, CAurTexture* pReference, char* sExtra,
                           int* pTXI, int nNumTXI);
char* AurTextureFind(char* sName, char* sExtra, int* pTXI, int nNumTXI);
void AurTextureBindTID(unsigned int nTextureID, bool bCubeMap);
short AurTextureCalculateHashID(char* sName, short nNumTXI, int* pTXI);
void InsertionSortTexture(CAurTextureBasic** ppTextures, int nCount);
void AurTextureUpdateCurrentFrame();
void AurSaveGameSnapshot(char* sFileName, int nSize, bool bSquare);
class TextureController;
int AurTextureSizeofDXTXImage(int nWidth, int nHeight, int nBlockSize, int nMipMaps, bool bAlign);
void AurTextureClearAll();
CAurTextureBasic* BinaryFindTexture(const char* sName);
void AurTextureFreeAll();
void InsertTexture(CAurTextureBasic* pTexture);
int AurTextureResetAll();
void AurTextureSetDynamicMemoryRatio(float fRatio);
int AurTextureSetMem(int nMem);
List<int>* AurTextureGetOrdering();
CAurTexture* AurTextureGetImpl(const char* sName, bool bSpecial);
int AurTextureGetMaxTexID();
bool AurTextureEnvMapDisabled();
void AurTextureRefreshAll();
int AurTextureReplaceTileReferences(CAurScene* pScene, const Vector& vPosition, char* sOldTexture, char* sNewTexture);

struct CAurFontInfo
{
    CAurFontInfo();
    ~CAurFontInfo();
    void ParseField(char* sField);

    int m_nNumChars;
    float m_fHeight;
    float m_fBaselineHeight;
    float m_fTextureWidth;
    float m_fSpacingR;
    float m_fSpacingB;
    List<Vector> m_lstUpperLeft;
    List<Vector> m_lstLowerRight;
};

struct TEXTUREMEMORYSTATS
{
    int m_nTotal;
    int m_nInterface;
    int m_nStatic;
    int m_nCubeMap;
    int m_nBumpMap;
};

void AurTextureMemCheck(List<CAurTextureBasic*>& lstTextures, int nBudget,
                        TEXTUREMEMORYSTATS* pStats, float fRatio);
void AurTextureBuildAndStoreAll();
void AurTextureCalculateNewTexMem(List<CAurTextureBasic*>& lstTextures,
                                  TEXTUREMEMORYSTATS* pStats);

unsigned char* AurGetImageWrapper(char* sFileName, int* pnWidth, int* pnHeight, int* pnBPP,
                                  int* pnCompressedSize, int* pnDataSize, int* pnTxiSize, int* pnMipMaps,
                                  Aurora::AuroraTextureFormats* pFormat, float* pfAlphaMean, float* pfByteMean,
                                  bool* pbProcessed, short* pnNumMipMaps, int bAllowCompression);
int AurTextureGetAvailableTextureMemory();

enum TXILoadedState
{
    TXI_NOT_LOADED = 0,
    TXI_LOADED = 1,
    TXI_MISSING = 2
};

class CAurTexture
{
public:
    virtual ~CAurTexture()
    {
    }
    virtual CAurTextureBasic* AsCAurTextureBasic() = 0;
    virtual void SetIsEnvironmentMapped(bool bMapped) = 0;
    virtual void SetAlphaMean(float fMean) = 0;
    virtual void SetByteMean(float fMean) = 0;
    virtual void SetBumpyShinyStyle(int nStyle) = 0;
    virtual bool IsBumpMap() const = 0;
    virtual bool IsCubeMap() const = 0;
    virtual bool IsDiffuseBumpMap() const = 0;
    virtual bool IsEnvironmentMapped() const = 0;
    virtual unsigned char IsFullyLoaded() const = 0;
    virtual unsigned char IsInvalid() const = 0;
    virtual bool IsNormalMap() const = 0;
    virtual bool IsNull() const = 0;
    virtual bool IsProcessed() const = 0;
    virtual bool IsSpecularBumpMap() const = 0;
    virtual bool IsAlphaMap() const = 0;
    virtual TXILoadedState IsTxiLoaded() const = 0;
    virtual bool IsDynamic() const = 0;
    virtual void SetIsDynamic(bool bDynamic) = 0;
    virtual CAurFontInfo* GetFontInfo() = 0;
    virtual unsigned char* GetImage() = 0;
    virtual char* GetName() const = 0;
    virtual float GetAlphaMean() const = 0;
    virtual float GetByteMean() const = 0;
    virtual int GetBumpyShinyStyle() const = 0;
    virtual int GetWidth() const = 0;
    virtual int GetHeight() const = 0;
    virtual int GetBPP() const = 0;
    virtual int GetNumMipMaps() const = 0;
    virtual int GetNumX() const = 0;
    virtual int GetNumY() const = 0;
    virtual int GetClamp() const = 0;
    virtual int GetCompressedSize() const = 0;
    virtual float GetEnvMapAlpha() const = 0;
    virtual int GetFileRange() const = 0;
    virtual unsigned char GetMipMap() const = 0;
    virtual int GetFilter() const = 0;
    virtual unsigned char GetMapTexelsToPixels() const = 0;
    virtual float GetBumpMapScaling() const = 0;
    virtual float GetBumpIntensity() const = 0;
    virtual float GetSpecularBumpIntensity() const = 0;
    virtual float GetDiffuseBumpIntensity() const = 0;
    virtual Vector GetSpecularColor() const = 0;
    virtual int GetCompressionFormat() const = 0;
    virtual int GetTxiSize() const = 0;
    virtual char* GetTxiData() = 0;
    virtual int GetTextureFormat() = 0;
    virtual void SetTextureFormat(Aurora::AuroraTextureFormats nFormat) = 0;
    virtual void SetTxiData(unsigned char* pData, int nSize) = 0;
    virtual void SetTxiLoaded(TXILoadedState nState) = 0;
    virtual int GetTIDIndex() const = 0;
    virtual void SetTIDIndex(int nIndex) = 0;
    virtual int glImage(bool bMipMaps, unsigned char* pImage) = 0;
    virtual void FreeImage() = 0;
    virtual void Bind() = 0;

    int m_nRefCount;
};

CAurTexture* AurTextureGetNULL();

class CAurTextureBasic : public CAurTexture
{
public:
    CAurTextureBasic(const char* sName, bool bSpecial);
    virtual ~CAurTextureBasic();
    virtual CAurTextureBasic* AsCAurTextureBasic()
    {
        return this;
    }
    virtual void SetIsEnvironmentMapped(bool bMapped);
    virtual void SetAlphaMean(float fMean);
    virtual void SetByteMean(float fMean);
    virtual void SetBumpyShinyStyle(int nStyle);
    virtual bool IsBumpMap() const;
    virtual bool IsCubeMap() const;
    virtual bool IsDiffuseBumpMap() const;
    virtual bool IsEnvironmentMapped() const;
    virtual unsigned char IsFullyLoaded() const;
    virtual unsigned char IsInvalid() const;
    virtual bool IsNormalMap() const;
    virtual bool IsNull() const;
    virtual bool IsProcessed() const;
    virtual bool IsSpecularBumpMap() const;
    virtual bool IsAlphaMap() const;
    virtual TXILoadedState IsTxiLoaded() const;
    virtual bool IsDynamic() const;
    virtual void SetIsDynamic(bool bDynamic);
    virtual CAurFontInfo* GetFontInfo()
    {
        return m_pFontInfo;
    }
    virtual unsigned char* GetImage() { return m_pImage; }
    virtual char* GetName() const
    {
        return (char*)m_sName;
    }
    virtual float GetAlphaMean() const
    {
        return m_fAlphaMean;
    }
    virtual float GetByteMean() const;
    virtual int GetBumpyShinyStyle() const
    {
        return m_nBumpyShinyStyle;
    }
    virtual int GetWidth() const;
    virtual int GetHeight() const;
    virtual int GetBPP() const;
    virtual int GetNumMipMaps() const;
    virtual int GetNumX() const;
    virtual int GetNumY() const;
    virtual int GetClamp() const;
    virtual int GetCompressedSize() const;
    virtual float GetEnvMapAlpha() const;
    virtual int GetFileRange() const;
    virtual unsigned char GetMipMap() const;
    virtual int GetFilter() const;
    virtual unsigned char GetMapTexelsToPixels() const;
    virtual float GetBumpMapScaling() const;
    virtual float GetBumpIntensity() const;
    virtual float GetSpecularBumpIntensity() const;
    virtual float GetDiffuseBumpIntensity() const;
    virtual Vector GetSpecularColor() const;
    virtual int GetCompressionFormat() const;
    virtual int GetTxiSize() const;
    virtual char* GetTxiData()
    {
        return m_pTxiData;
    }
    virtual int GetTextureFormat();
    virtual void SetTextureFormat(Aurora::AuroraTextureFormats nFormat);
    virtual void SetTxiData(unsigned char* pData, int nSize);
    virtual void SetTxiLoaded(TXILoadedState nState);
    virtual int GetTIDIndex() const;
    virtual void SetTIDIndex(int nIndex);
    virtual int glImage(bool bMipMaps, unsigned char* pImage);
    virtual void FreeImage();
    virtual void Bind();

    void Reset();
    void AddToOrderedLists();
    void RemoveFromOrderedLists();
    void BuildAndStoreTexture();
    bool VerifyTextureParameters();
    void AsNormalizeVectorCubeMap();
    void ConstructImage();
    unsigned char* LoadImageA();
    void ParseField(char* sField);
    void Init(char* sName);
    void AsShadowMap();
    void CalculateHashID();
    int CanDownSampleFurther();
    void CheckAttributes();
    void DownSample();
    void GetMemoryUsage(TEXTUREMEMORYSTATS* pStats);
    void SetNewDownSampleLevel(int nLevels);
    TextureController* GetController() { return m_pController; }

    static List<CAurTextureBasic*> m_OrderedTextureList;
    static List<CAurTextureBasic*> m_StaticTextureList;
    static List<CAurTextureBasic*> m_DynamicTextureList;
    static CAurTextureBasic* m_pNullTexture;
    static bool m_bLowEndEnvMapEnabled;
    static Vector m_vLowEndEnvMapColor;

    int m_nBumpyShinyStyle;
    float m_fBumpMapScaling;
    float m_fBumpIntensity;
    float m_fAlphaMean;
    float m_fByteMean;
    float m_fGamma;
    float m_fEnvMapAlpha;
    float m_fDiffuseBumpIntensity;
    float m_fSpecularBumpIntensity;
    TextureController* m_pController;
    CAurFontInfo* m_pFontInfo;
    unsigned int* m_pTextureIDs;
    unsigned char* m_pImage;
    char* m_pTxiData;
    Vector m_vSpecularColor;
    unsigned int m_nTextureID;
    int m_nCompressedSize;
    bool m_bCompressed;
    int m_nTxiSize;
    int m_nWidth;
    int m_nHeight;
    int m_nBPP;
    int m_nTextureFormat;
    char m_sName[32];
    short m_nDownsampleMax;
    short m_nDownsampleMin;
    short m_nLevel;
    short m_nUploadedLevels;
    short m_nClamp;
    short m_nNumX;
    short m_nNumY;
    short m_nFileRange;
    short m_nDefaultWidth;
    short m_nDefaultHeight;
    short m_nNumMipMaps;
    unsigned short m_nHashID;
    bool m_bTemporary;
    bool m_bDynamic;
    int m_nBumpType;
    bool m_bDiffuseBumpMap;
    bool m_bSpecularBumpMap;
    bool m_bEnvMapped;
    bool m_bIs3DTexture;
    bool m_bCubeMap;
    bool m_bMipMap;
    short m_nFilter;
    bool m_bMapTexelsToPixels;
    bool m_bIsCompressed;
    char m_bFullyLoaded;
    char m_bInvalid;
    char m_bSpecial;
    char m_bRasterAllocated;
    char m_bMemoryDirty;
    bool m_bProcessed;
    TXILoadedState m_nTxiLoaded;
    char m_bControllerDirty;
    char m_bCanDownSample;
    int m_nMemorySize;
};

extern List<CAurTextureBasic*> RefreshTextures;
CAurTexture* AurTextureGetNormalizationCubeMap();
TextureController* AurTextureGetController(CAurTexture* pTexture);
struct CAurFontInfo;
class CAurTexture;
struct FontVertex
{
    float m_fX;
    float m_fY;
    float m_fZ;
    unsigned int m_nColor;
    float m_fU;
    float m_fV;
};

extern int countbinds;
extern int currenttextime;
extern int texcurrentframe;


#endif

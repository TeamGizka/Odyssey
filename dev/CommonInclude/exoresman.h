#ifndef __EXORESMAN_H__
#define __EXORESMAN_H__



#define RESTYPE_BIK 2063


#define RESTYPE_JRL 2056


#define RESTYPE_CRE 2026
#define RESTYPE_UTC 2027
#define RESOURCE_IMAGE_FILE_NOT_FOUND 0
#define RESOURCE_IMAGE_FILE_LOADING   1
#define RESOURCE_IMAGE_FILE_READY     2
#define RESOURCE_IMAGE_FILE_LOADED    3

enum ExoResourceType
{
    RESTYPE_TGA = 3,
    RESTYPE_WAV = 4,
    RESTYPE_PLT = 6,
    RESTYPE_INI = 7,
    RESTYPE_MP3 = 8,

    RESTYPE_BMU = 8,

    RESTYPE_TXT = 10,
    RESTYPE_PVD = 11,

    RESTYPE_MDL = 2002,
    RESTYPE_NSS = 2009,
    RESTYPE_NCS = 2010,

    RESTYPE_MOD = 2011,
    RESTYPE_IFO = 2014,

    RESTYPE_WOK = 2016,
    RESTYPE_2DA = 2017,

    RESTYPE_TLK = 2018,
    RESTYPE_TXI = 2022,

    RESTYPE_GIT = 2023,

    RESTYPE_UTI = 2025,

    RESTYPE_DLG = 2029,
    RESTYPE_TRG = 2031,
    RESTYPE_DDS = 2033,
    RESTYPE_SND = 2034,
    RESTYPE_LTR = 2036,
    RESTYPE_GFF = 2037,

    RESTYPE_FAC = 2038,

    RESTYPE_UTP = 2044, RESTYPE_PLA = 2043, RESTYPE_FSM = 3022,
    RESTYPE_GUI = 2047,

    RESTYPE_UTM = 2051,
    RESTYPE_PWK = 2053,

    RESTYPE_SAV = 2057,
    RESTYPE_WAY = 2058,
    RESTYPE_4PC = 2059,
    RESTYPE_SSF = 2060,

    RESTYPE_NWM = 2062,
    RESTYPE_MINIGAME = 2064,
    RESTYPE_NDB = 2065,
    RESTYPE_LYT = 3000,
    RESTYPE_VIS = 3001,
    RESTYPE_RIM = 3002,
    RESTYPE_PTH = 3003,
    RESTYPE_LIP = 3004,
    RESTYPE_BIP = 3028,
    RESTYPE_TPC = 3018,
    RESTYPE_MAT = 3010,
    RESTYPE_MAB = 3011, RESTYPE_QST = 3012, RESTYPE_STO = 3013, RESTYPE_HEX = 3015,
    RESTYPE_MDX = 3016,
    RESTYPE_TXB = 3017, RESTYPE_ART = 3023, RESTYPE_XLS = 3026,
    RESTYPE_BIF = 9998, RESTYPE_KEY = 9999
};

#define RESTYPE_RSV 3009
#define LTR_FILE_TYPE                    0x2052544C
#define LTR_FILE_VERSION                 0x302E3156
#define RESTYPE_INVALID 0xFFFF

#define RESTYPE_BIC 2015
#define RESTYPE_RES 0
#define RESTYPE_BMP 1
#define RESTYPE_MVE 2
#define RESTYPE_WFX 5
#define RESTYPE_MPG 9
#define RESTYPE_PLH 2000
#define RESTYPE_TEX 2001
#define RESTYPE_THG 2003
#define RESTYPE_FNT 2005
#define RESTYPE_LUA 2007
#define RESTYPE_SLT 2008
#define RESTYPE_SET 2013
#define RESTYPE_ITM 2024
#define RESTYPE_PAL 2030
#define RESTYPE_ENC 2039
#define RESTYPE_CON 2040
#define RESTYPE_DOR 2041
#define RESTYPE_DFT 2045
#define RESTYPE_GIC 2046
#define RESTYPE_CSS 2048
#define RESTYPE_CCS 2049
#define RESTYPE_MER 2050
#define RESTYPE_DWK 2052
#define RESTYPE_GEN 2054
#define RESTYPE_HAK 2061
#define RESTYPE_XWB 2066
#define RESTYPE_XSB 2067
#define RESTYPE_BIN 2068
#define RESTYPE_XMV 3005
#define RESTYPE_WMA 3006
#define RESTYPE_CWD 3007
#define RESTYPE_PRO 3008
#define EXO2DA_FILE_TYPE                 0x20414432
#define EXO2DA_FILE_VERSION              0x302E3256
#define EXO2DA_FILE_VERSION_BINARY       0x622E3256
#define TGA_HEADER_SIZE                  18
#define RESREF_LENGTH               16
#define RESID_SOURCE_BIF                 0
#define RESID_SOURCE_RESOURCE_IMAGE      1
#define RESID_SOURCE_ENCAPSULATED        2
#define RESID_SOURCE_DIRECTORY           3
#define RESID_SOURCE_SHIFT               30
#define RESID_SOURCE_MASK                0xC0000000
#define RES_STATUS_FROM_RAW              0x0008
#define RES_STATUS_PINNED                0x0010
#define RES_STATUS_DEMANDED_IN_OLD_TABLE 0x0100
#define RES_STATUS_ORPHANED              0x0200
#define RES_FREE_CHUNK_SIZE              0x100000
#define RES_MIN_TOTAL_MEMORY             0x1000000
#define RES_HEADER_DATA_SIZE             10
#define RESTYPE_AOE 3009
#define RESTYPE_APL 3014
#define RESTYPE_CAM 3019
#define RESTYPE_SPT 3020
#define RESTYPE_STY 3021
#define RESTYPE_AMP 3024
#define RESTYPE_CWA 3025
#define RESTYPE_SPF 3027
#define RESTYPE_ABC 3029
#define RESTYPE_SBM 3030
#define RESTYPE_TTC 3031
#define RESTYPE_IDS 9996
#define RESTYPE_ERF 9997

class CResGFF;

#include "exobase.h"

const RESTYPE RESTYPE_ARE = 2012;

class CExoString;

class CResRef
{
public:
    CResRef();
    CResRef(unsigned char* pResRef, unsigned char nLength);
    CResRef(unsigned char* pResRef);
    CResRef(char* pString);
    CResRef(const CExoString& sString);
    unsigned char* GetResRef() const;
    char* GetResRefStr() const;
    void GetResRef(unsigned char* pResRef) const;
    void CopyToString(char* pString) const;

    void CopyToString(CExoString& sString) const;
    BOOL IsValid() const;
    unsigned char GetLength() const;
    BOOL operator==(const CResRef& other) const;
    BOOL operator==(char* pString) const;
    BOOL operator!=(char* pString) const;
    CResRef operator=(const CResRef& other);
    CResRef operator=(unsigned char* pResRef);
    CResRef operator=(char* pString);
    CResRef operator=(const CExoString& sString);
    CResRef operator+=(const CExoString& sString);
    BOOL operator!=(const CResRef& other) const;
    BOOL operator==(const CExoString& sString) const;
    BOOL operator!=(const CExoString& sString) const;
    int operator!();

    unsigned char m_resRef[RESREF_LENGTH];

    static char RETURN_BUFFER[17];
};





class CKeyTableEntry;






















class CRes
{
public:



    enum
    {
        FLAG_SERVICED = 0x4,
        RESID_TABLE_SHIFT = 14,
        RESID_TABLE_MASK = 0x3F
    };

    CRes();
    CRes(unsigned long nResId);
    virtual ~CRes();
    virtual void* Demand();







    virtual int GetFixedResourceSize()
    {
        return -1;
    }
    virtual int GetFixedResourceDataOffset()
    {
        return 0;
    }
    virtual BOOL OnResourceFreed()
    {
        return TRUE;
    }
    virtual BOOL OnResourceServiced()
    {
        return TRUE;
    }
    virtual int Release();

    void CancelRequest();
    void Dump(BOOL bFlag = FALSE);
    int GetDemands();
    int GetRequests();
    unsigned long GetID();
    void GetResRef(CResRef& cResRef, unsigned short& nType);
    BOOL ReadRaw(int nSize, char* pBuffer);
    unsigned int GetSize();
    void* GetData();
    BOOL Request();
    void SetID(unsigned long nResId);

    unsigned short m_nDemands;
    unsigned short m_nRequestCount;
    unsigned long m_nResId;
    unsigned long m_nFlags;
    void* m_pResource;
    CKeyTableEntry* m_pKeyEntry;
    unsigned long m_nSize;
    unsigned long m_nRefCount;



    BOOL m_bAllocPrefix;
    BOOL m_bAllocSuffix;
};











class CRes4PC : public CRes
{
public:
    CRes4PC();
    virtual ~CRes4PC();
    BOOL Copy4PCData(unsigned char* p4PCData);

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    BOOL Get4PCAttrib(unsigned long* pnWidth, unsigned long* pnHeight, float* pfAlpha,
                      int* pnFormat);
    unsigned char* Get4PCDataPtr();
    unsigned long* Get4PCHeaderPtr();
    unsigned long Get4PCSize();
    BOOL IsLoaded();

    BOOL m_bLoaded;
    int m_n4PCSize;
    unsigned char* m_p4PCData;
    unsigned long* m_pHeader;
};





class CResDDS : public CRes
{
public:
    CResDDS();
    virtual ~CResDDS();
    BOOL CopyDDSData(unsigned char* pDDSData);

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    BOOL GetDDSAttrib(unsigned long* pnWidth, unsigned long* pnHeight,
                      unsigned char* pnBpp, unsigned long* pnSize,
                      float* pfAlpha);
    unsigned char* GetDDSDataPtr();
    unsigned long* GetDDSHeaderPtr();
    int GetDDSSize();
    BOOL IsLoaded();

    BOOL m_bServiced;
    int m_nDDSSize;
    unsigned char* m_pDDSData;
    unsigned long* m_pHeader;
};

class CResLIP : public CRes
{
public:
    CResLIP();
    ~CResLIP();
    virtual BOOL OnResourceFreed();
    char* GetLIPDataPtr()
    {
        return m_pLIPData;
    }
    unsigned long GetLIPSize()
    {
        return m_nLIPSize;
    }
    BOOL IsLoaded()
    {
        return m_bLoaded;
    }
    virtual BOOL OnResourceServiced();

    BOOL m_bLoaded;
    unsigned long m_nLIPSize;
    char* m_pLIPData;
};

class CResBIP : public CRes
{
public:
    CResBIP();
    ~CResBIP();
    virtual BOOL OnResourceFreed();
    BOOL IsLoaded()
    {
        return m_bServiced;
    }
    virtual BOOL OnResourceServiced();
    void* GetLIPDataPtr();
    unsigned long GetLIPSize();

    BOOL m_bServiced;
    unsigned int m_nBIPSize;
    char* m_pBIPData;
};

#define RES_TYPE_LYT 3000

class CResLYT : public CRes
{
public:
    BOOL m_bLoaded;
    unsigned long m_nLYTSize;
    unsigned char* m_pLYTData;
    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();
    unsigned char* GetLYTDataPtr();
    int GetLYTSize();
    BOOL IsLoaded();
    CResLYT();
    ~CResLYT();
};

class CResMDX : public CRes
{
public:
    CResMDX();
    ~CResMDX();
    virtual BOOL OnResourceFreed();
    unsigned char* GetMDXDataPtr();
    unsigned long GetMDXSize();
    BOOL IsLoaded();
    virtual BOOL OnResourceServiced();

    BOOL m_bLoaded;
    unsigned long m_nMDXSize;
    unsigned char* m_pMDXData;
};


#define PLT_FILE_SIGNATURE 0x20544C50





class CResPLT : public CRes
{
public:
    CResPLT();
    virtual ~CResPLT();
    BOOL CopyPLTData(unsigned char* pPLTData);

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    BOOL GetPLTAttrib(unsigned long* pnWidth, unsigned long* pnHeight, unsigned long* pnLayers);
    unsigned char* GetPLTDataPtr();
    unsigned long* GetPLTHeaderPtr();
    unsigned long GetPLTSize();
    BOOL IsCompressed();
    BOOL IsLoaded();

private:
    BOOL ReadRLEPLT();

    BOOL m_bDecoded;
    BOOL m_bCompressed;
    BOOL m_bLoaded;
    unsigned long m_nPLTSize;
    unsigned long m_nDataSize;
    unsigned char* m_pPLTData;
    unsigned long* m_pPLTHeader;
};



enum TGARLEPacketMask
{
    TGA_RLE_COUNT_MASK = 0x7F,
    TGA_RLE_REPEAT_MASK = 0x80
};


enum TGAImageType
{
    TGA_IMAGE_COLOR_MAPPED = 1,
    TGA_IMAGE_TRUE_COLOR = 2,
    TGA_IMAGE_GRAYSCALE = 3,
    TGA_IMAGE_RLE_COLOR_MAPPED = 9,
    TGA_IMAGE_RLE_TRUE_COLOR = 10
};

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
#pragma pack(pop)

class CResTGA : public CRes
{
public:
    CResTGA();
    virtual ~CResTGA();
    BOOL CopyTGAData(unsigned char* pTGAData);

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    BOOL GetTGAAttrib(unsigned long* pnWidth, unsigned long* pnHeight, unsigned char* pnDepth);
    unsigned char* GetTGAColorMapPtr();
    unsigned char* GetTGADataPtr();
    TGAHeader* GetTGAHeaderPtr();
    unsigned long GetTGASize();
    BOOL IsColorMapped();
    BOOL IsCompressed();
    BOOL IsLoaded();

    BOOL ReadColorMappedRLETGA();
    BOOL ReadUnmappedRLETGA();
    BOOL Write(CExoString& sFileName);

    BOOL m_bDataOwned;
    BOOL m_bColorMapped;
    BOOL m_bCompressed;
    BOOL m_bLoaded;
    unsigned long m_nDataSize;
    unsigned long m_nRLESize;
    unsigned char* m_pColorMap;
    unsigned char* m_pTGAData;
    TGAHeader* m_pHeader;
};

#pragma pack(push, 1)
struct TPCHeader
{
    unsigned long m_nDataSize;
    float m_fAlphaBlending;
    unsigned short m_nWidth;
    unsigned short m_nHeight;
    unsigned char m_bEncodingGray : 1;
    unsigned char m_bEncodingRGB : 1;
    unsigned char m_bEncodingRGBA : 1;
    unsigned char m_nFormatUnused : 5;
    unsigned char m_nMipMapCount;
    unsigned char m_aReserved[114];
};
#pragma pack(pop)

class CResTPC : public CRes
{
public:

    enum TextureEncoding
    {
        TPC_ENCODING_SINGLE_CHANNEL = 1,
        TPC_ENCODING_RGB = 3,
        TPC_ENCODING_RGBA = 4
    };
    enum
    {
        TPC_COMPRESSED_BLOCK_DIMENSION = 4,
        TPC_COMPRESSED_RGB_BLOCK_SIZE = 8,
        TPC_COMPRESSED_RGBA_BLOCK_SIZE = 16,
        TPC_CUBE_FACE_COUNT = 6
    };

    CResTPC();
    virtual ~CResTPC();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    int GetTPCAttrib(int* pnWidth, int* pnHeight, char* pnFormat,
                     int* pnCompressedSize, int* pnUncompressedSize,
                     int* pnRemainingSize, float* pfAlphaBlending,
                     char* pnMipMapCount);
    unsigned char* GetTPCDataPtr();
    TPCHeader* GetTPCHeaderPtr();
    int GetTPCSize();
    unsigned char* GetTPCTXIPtr();
    int GetTPCTXISize();
    BOOL IsCompressed();
    BOOL IsLoaded();

    BOOL m_bCompressed;
    BOOL m_bLoaded;
    int m_nUncompressedSize;
    int m_nCompressedSize;
    int m_nTXISize;
    unsigned char* m_pData;
    TPCHeader* m_pHeader;
    unsigned char* m_pTXI;
};

#pragma pack(push, 1)
struct TXBHeader
{
    unsigned int m_nDataSize;
    float m_fAlphaBlending;
    unsigned short m_nWidth;
    unsigned short m_nHeight;
    unsigned char m_bEncodingGray : 1;
    unsigned char m_bEncodingRGB : 1;
    unsigned char m_bEncodingRGBA : 1;
    unsigned char m_nFormatUnused : 5;
    unsigned char m_nMipMapCount;
    unsigned char m_nTextureType;
    unsigned char m_bCompressed;
    float m_fBumpMapScale;
    unsigned char m_aReserved[108];
};
#pragma pack(pop)

class CResTXB : public CRes
{
public:
    CResTXB();
    virtual ~CResTXB();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    BOOL GetTXBAttrib(int* pnWidth, int* pnHeight, char* pnFormat,
                      int* pnCompressedSize, int* pnUncompressedSize,
                      int* pnRemainingSize, int* pnTextureType,
                      float* pfAlphaBlending, float* pfBumpMapScale,
                      char* pnMipMapCount);
    unsigned char* GetTXBDataPtr();
    TXBHeader* GetTXBHeaderPtr();
    int GetTXBSize();
    unsigned char* GetTXBTXIPtr();
    int GetTXBTXISize();
    BOOL IsCompressed();
    BOOL IsLoaded();

    BOOL m_bCompressed;
    BOOL m_bServiced;
    int m_nUncompressedSize;
    int m_nCompressedSize;
    int m_nTXISize;
    unsigned char* m_pData;
    TXBHeader* m_pHeader;
    unsigned char* m_pTXI;
};

class CResTXI : public CRes
{
public:
    CResTXI();
    virtual ~CResTXI();
    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();
    unsigned char* GetTXIDataPtr();
    unsigned long GetTXISize();
    BOOL IsLoaded();



    BOOL m_bLoaded;
    unsigned long m_nTXISize;
    unsigned char* m_pTXIData;
};

class CResVIS : public CRes
{
public:


    BOOL m_bLoaded;
    unsigned long m_nVISSize;
    unsigned char* m_pVISData;
    CResVIS();
    ~CResVIS();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();
    unsigned char* GetVISDataPtr();
    unsigned long GetVISSize();
    BOOL IsLoaded();
};



const unsigned long BMU_FILE_TYPE = 0x20554D42;
const unsigned long BMU_FILE_VERSION = 0x302E3156;
const unsigned long WAVE_RIFF_FILE_TYPE = 0x46464952;

#pragma pack(push, 1)
struct CBMUFileHeader
{
    unsigned long m_nFileType;
    unsigned long m_nVersion;
};

struct CLegacyWaveHeader
{
    unsigned char m_abHeader[470];
};
#pragma pack(pop)

class CResWave : public CRes
{
public:
    CResWave();
    CResWave(unsigned long nResId);
    virtual ~CResWave();
    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    static unsigned int GetWaveDataCount();
    BOOL CopyWaveData(unsigned char* pWaveData);
    unsigned char* GetWaveDataPtr();
    unsigned char* GetWaveFormatPtr();
    unsigned long GetWaveSize();
    BOOL IsLoaded();
    BOOL IsCompressed();

    static unsigned int m_snWaveDataCount;
    static float m_sfFudgeFactor;

    BOOL m_bCompressed;
    BOOL m_bLoaded;
    unsigned long m_nWaveSize;
    unsigned int m_nCompressedSize;
    unsigned char* m_pWaveData;
    unsigned char* m_pWaveFormat;
};










class CResMDL : public CRes
{
public:


    BOOL m_bServiced;
    unsigned long m_nMDLSize;
    unsigned char* m_pMDLData;
    CResMDL();
    virtual ~CResMDL();

    virtual BOOL OnResourceFreed();
    unsigned char* GetMDLDataPtr();
    unsigned long GetMDLSize();
    BOOL IsLoaded();
    virtual BOOL OnResourceServiced();
};

class CResNCS : public CRes
{
public:
    CResNCS();
    virtual ~CResNCS();
    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    char* GetNCSDataPtr();
    unsigned long GetNCSSize();
    BOOL IsLoaded();

    BOOL m_bLoaded;
    unsigned long m_nNCSSize;
    unsigned char* m_pNCSData;
};





class CResDWK : public CRes
{
public:
    CResDWK();
    virtual ~CResDWK();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    unsigned char* GetDWKDataPtr();
    unsigned long GetDWKSize();
    BOOL IsLoaded();

    BOOL m_bLoaded;
    unsigned long m_nDWKSize;
    unsigned char* m_pDWKData;
};

class CResMAT : public CRes
{
public:
    CResMAT();
    virtual ~CResMAT();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    unsigned char* GetMATDataPtr();
    unsigned int GetMATSize();
    BOOL IsLoaded();

    BOOL m_bServiced;
    unsigned int m_nMATSize;
    unsigned char* m_pMATData;
};

class CResMAB : public CRes
{
public:
    CResMAB();
    virtual ~CResMAB();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    unsigned char* GetMABDataPtr();
    unsigned int GetMABSize();
    BOOL IsLoaded();

    BOOL m_bServiced;
    unsigned int m_nMABSize;
    unsigned char* m_pMABData;
};






class CResSSF : public CRes
{
public:
    CResSSF();
    virtual ~CResSSF();
    BOOL IsLoaded();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    BOOL m_bServiced;
};






















template <class T, RESTYPE nResType> class CResHelper
{
public:
    CResHelper();
    virtual ~CResHelper();
    void SetResRef(const CResRef& cResRef, BOOL bRequest);

    const CResRef& GetResRef() const { return m_cResRef; }

    BOOL m_bRequested;
    T* m_pRes;
    CResRef m_cResRef;
};

template <class T, RESTYPE nResType> inline CResHelper<T, nResType>::CResHelper()
{
    m_pRes = NULL;
    m_cResRef = "";
    m_bRequested = FALSE;
}

template <class T, RESTYPE nResType> inline CResHelper<T, nResType>::~CResHelper()
{
    if (m_pRes != NULL)
    {
        if (m_bRequested)
        {
            m_pRes->CancelRequest();
            m_bRequested = FALSE;
        }

        if (g_pExoResMan->ReleaseResObject(m_pRes) == 0)
        {
            if (m_pRes != NULL)
            {
                delete m_pRes;
            }

            m_pRes = NULL;
        }
    }
}

template <class T, RESTYPE nResType> inline void CResHelper<T, nResType>::SetResRef(const CResRef& cResRef, BOOL bRequest)
{
    if (!(cResRef == m_cResRef))
    {
        if (m_pRes != NULL && m_cResRef != "")
        {
            if (m_bRequested)
            {
                m_pRes->CancelRequest();
            }

            if (g_pExoResMan->ReleaseResObject(m_pRes) == 0)
            {
                if (m_pRes != NULL)
                {
                    delete m_pRes;
                }

                m_pRes = NULL;
            }
        }

        if (cResRef == "")
        {
            m_pRes = NULL;
            m_cResRef = "";
        }
        else
        {
            T* pRes = (T*)g_pExoResMan->GetResObject(cResRef, nResType);

            if (pRes == NULL)
            {
                pRes = new T;
                g_pExoResMan->SetResObject(cResRef, nResType, pRes);
            }

            if (pRes != NULL)
            {
                m_pRes = pRes;

                if (bRequest)
                {
                    m_bRequested = TRUE;
                    pRes->Request();
                }

                m_cResRef = cResRef;
            }
        }
    }
}






class CExoString;
class Vector;
class Quaternion;

class CLYT : public CResHelper<CResLYT, RESTYPE_LYT>
{
public:
    CLYT();
    ~CLYT();

    int GetRoomCount();
    int GetTrackCount();
    int GetObstacleCount();
    int GetDoorHookCount();
    void UnloadLayout();
    void ClearParsedData();
    CResRef GetRoomName(int nRoom);
    Vector GetRoomPosition(int nRoom);
    CResRef GetTrackName(int nTrack);
    Vector GetTrackPosition(int nTrack);
    CResRef GetObstacleName(int nObstacle);
    Vector GetObstaclePosition(int nObstacle);
    void GetDoorHookName(int nDoorHook, CExoString& sName);
    void GetDoorHookRoomName(int nDoorHook, CExoString& sRoomName);
    Vector GetDoorHookPosition(int nDoorHook);
    Quaternion GetDoorHookOrientation(int nDoorHook);
    int GetDoorHookUniqueType(int nDoorHook);
    void GetAPLModelName(int nAPL, CExoString& sModelName);
    Vector GetAPLPosition(int nAPL);
    Quaternion GetAPLOrientation(int nAPL);
    BOOL LoadLayout(const CExoString& sLayout);
    BOOL LoadLayout(const CResRef& cResRef);
    BOOL LoadLayout(const CExoString& sLayout, char** ppData, int* pnSize);

    unsigned char m_aUnmapped[4];
    BOOL m_bLayoutLoaded;
    int m_nRoomCount;
    int m_nTrackCount;
    int m_nObstacleCount;
    int m_nDoorHookCount;
    int m_nAPLCount;
    CResRef* m_pRoomNames;
    CResRef* m_pTrackNames;
    CResRef* m_pObstacleNames;
    Vector* m_pRoomPositions;
    Vector* m_pTrackPositions;
    Vector* m_pObstaclePositions;
    CExoString* m_pDoorHookRoomNames;
    CExoString* m_pDoorHookNames;
    Vector* m_pDoorHookPositions;
    Quaternion* m_pDoorHookOrientations;
    int* m_pDoorHookIds;
    CExoString* m_pAPLModelNames;
    Vector* m_pAPLPositions;
    Quaternion* m_pAPLOrientations;
};





class CExoStringList;
class CRes;





class CKeyTableEntry
{
public:
    // PC 0x006601F0
    CKeyTableEntry()
    {
        m_pRes = NULL;
        m_nResId = 0;
    }

    CResRef m_resRef;
    CRes* m_pRes;


    unsigned long m_nResId;
    unsigned short m_nRefCount;
    RESTYPE m_nType;
};

class CExoPackedFile;



struct CExoKeyFileHeader
{
    unsigned long nFileType;
    unsigned long nVersion;
    unsigned long nBifCount;
    unsigned long nKeys;
    unsigned long nBifTableOffset;
    unsigned long nKeyTableOffset;
};


#define KEYFILE_KEYENTRY_SIZE 22
struct CExoKeyFileKeyEntry
{
    unsigned char szResRef[RESREF_LENGTH];
    RESTYPE nType;
    unsigned long nId;
};




struct CExoKeyFileBifEntry
{
    unsigned long nFileSize;
    unsigned long nNameOffset;
    unsigned short nNameSize;
    unsigned short nDrives;
};




struct CExoEncapsulatedFileHeader
{
    unsigned long nFileType;
    unsigned long nVersion;
    unsigned long nLanguageCount;
    unsigned long nLocalizedStringSize;
    unsigned long nEntryCount;
    unsigned long nLocalizedStringOffset;
    unsigned long nKeyListOffset;
    unsigned long nResourceListOffset;
    unsigned long nBuildYear;
    unsigned long nBuildDay;
    STRREF nDescriptionStrRef;
    unsigned int aReserved[29];
};


struct CExoEncapsulatedFileKey
{
    unsigned char szResRef[RESREF_LENGTH];
    unsigned long nResId;
    RESTYPE nResType;
    unsigned short nUnused;
};


struct CExoEncapsulatedFileResource
{
    int nOffset;
    unsigned long nSize;
};

class CExoKeyTable
{
public:


    enum { TABLE_ID_MASK = 0x0FFFFFFF };
    CExoKeyTable();
    ~CExoKeyTable();
    int GetEntryCount(BOOL bCountAll);
    BOOL GetTableIndex(unsigned long& nIndex, const CResRef& cResRef,
                                RESTYPE nType);
    unsigned long Hash(const CResRef& cResRef, RESTYPE nType);
    CKeyTableEntry* AllocateTable(unsigned long nTableEntries);
    CKeyTableEntry* AddKey(const CResRef& cNewResRef, RESTYPE nType,
                           unsigned long nNewResID, BOOL bPopulateEntry);
    CKeyTableEntry* FindKey(const CResRef& cResRef, RESTYPE nType);
    CKeyTableEntry* FindKey(CRes* pRes);
    CExoStringList* GetKeysOfType(RESTYPE nType);
    CRes* GetRes(const CResRef& cResRef, RESTYPE nType);
    unsigned long GetResID(const CResRef& cResRef, RESTYPE nType);
    BOOL GetTableEntry(unsigned long nIndex, CResRef& cResRef,
                       RESTYPE& nType);
    void DestroyTable();
    BOOL LocateBifFile(const CExoString& sFileName);
    BOOL AddDirectoryContents(BOOL bPopulateTable);
    BOOL AddEncapsulatedContents(BOOL bPopulateTable);
    BOOL AddResourceImageContents(BOOL bPopulateTable, BOOL bAutoRemove, BOOL bDetectChanges);
    BOOL FinishResourceImageContents(BOOL bPopulateTable);
    BOOL IsBackgroundLoadComplete();
    BOOL AddKeyTableContents(BOOL bPopulateTable);
    BOOL BuildNewTable(unsigned long nTableType, const CExoString& sName,
                      unsigned long nTableID, BOOL bPopulateTable, BOOL bBackgroundLoad,
                      BOOL bAutoRemove, BOOL bDetectChanges);
    void RebuildTable(BOOL bBackgroundLoad, BOOL bAutoRemove);

    BOOL m_bLoaded;
    BOOL m_bBackgroundLoad;
    int m_nReferenceCount;
    BOOL m_bAutoRemove;
    BOOL m_bExcludeFromSearches;
    unsigned long m_nPriority;
    unsigned long m_nTableEntries;
    CKeyTableEntry* m_pEntries;
    unsigned long m_nSearchs;
    unsigned long m_nWorstSearch;
    unsigned long m_nTableType;
    CExoString m_sName;
    CExoString m_sDirectory;
    unsigned long m_nTableID;
    unsigned long m_nNumPackedFiles;
    CExoPackedFile** m_pExoPackedFile;

    static unsigned long m_nCRC32[256];
};

#include "exoresfile.h"






















class CExoEncapsulatedFile : public CExoPackedFile
{
public:
    CExoEncapsulatedFile();

    virtual ~CExoEncapsulatedFile();

    virtual void AddRefCount();
    virtual BOOL CloseFile();
    virtual void DeleteRefCount();
    virtual unsigned long GetResourceSize(unsigned long nID);
    virtual BOOL Initialize();
    virtual BOOL OpenFile();
    virtual unsigned long ReadResource(unsigned long nID, void* pData,
                                       unsigned long nSize,
                                       unsigned long nDataOffset);
    virtual void ReadResourceAsync(unsigned long nID, void* pData,
                                   unsigned long nSize, unsigned long nDataOffset);
    virtual BOOL LoadHeader();
    virtual BOOL UnloadHeader();

    CExoString m_sDescription;
    CExoEncapsulatedFileHeader* m_pEncapsulatedHeader;
    CExoEncapsulatedFileResource* m_pResListEntry;
};











struct CExoResourceImageFileHeader
{
    unsigned long m_nFileType;
    unsigned long m_nFileVersion;
    unsigned long m_nReserved;
    unsigned long m_nEntryCount;
    unsigned long m_nEntryOffset;
};

struct CExoResourceImageFileEntry
{
    char m_szResRef[RESREF_LENGTH];
    RESTYPE m_nType;
    unsigned short m_nReserved;
    unsigned long m_nId;
    unsigned long m_nOffset;
    unsigned long m_nSize;
};

class CExoResourceImageFile : public CExoPackedFile
{
public:
    CExoResourceImageFile();

    virtual ~CExoResourceImageFile();

    virtual void AddRefCount();
    virtual BOOL CloseFile();
    virtual void DeleteRefCount();
    virtual unsigned long GetResourceSize(unsigned long nID);
    virtual BOOL Initialize();
    virtual BOOL OpenFile();
    virtual unsigned long ReadResource(unsigned long nID, void* pData,
                                       unsigned long nSize,
                                       unsigned long nDataOffset);
    virtual void ReadResourceAsync(unsigned long nID, void* pData,
                                   unsigned long nSize, unsigned long nDataOffset);
    virtual BOOL LoadHeader();
    virtual BOOL UnloadHeader();
    virtual BOOL OpenFileBackgroundLoad(BOOL bFlag);
    virtual BOOL CompleteBackgroundLoad();
    // PC 0x00661C20
    virtual BOOL IsBackgroundLoadComplete()
    {
        if (m_pExoFile == NULL)
        {
            return FALSE;
        }

        return m_pExoFile->ReadAsyncComplete(FALSE);
    }
    virtual void* GetResource(unsigned long nID);

    CExoResourceImageFileEntry* GetKeyList();
    CExoResourceImageFileHeader* GetHeader();

    CExoResourceImageFileEntry GetKeyListEntry(unsigned long nIndex);







    int m_nFakeReferences;
    BOOL m_bBackgroundLoading;
    unsigned char* m_pImageFile;
};












class CExoKeyTable;
class CExoString;
class CKeyTableEntry;
class CResRef;

class CExoFile;
class CExoStringList;




class CExoResMan
{
public:


    enum ResourceTableType
    {
        TABLE_NONE = 0,
        TABLE_KEY = 1,
        TABLE_DIRECTORY = 2,
        TABLE_ENCAPSULATED = 3,
        TABLE_RESOURCE_IMAGE = 4
    };



    enum ResourcePriority
    {
        PRIORITY_MODULE = 2
    };


    enum AsyncLoadState
    {
        ASYNC_IDLE = 0,
        ASYNC_LOAD_REQUESTED = 1,
        ASYNC_MODULE_LOADED = 2,
        ASYNC_MODULE_IMAGE_LOADED = 3,
        ASYNC_LOAD_FAILED = 4
    };



    enum ModuleResourceLoadedFlags
    {
        LOADED_CURRENT_GAME_RIM = 0x01,
        LOADED_MODULE_RIM = 0x02,
        LOADED_CURRENT_GAME_KEY = 0x04,
        LOADED_SAVE_GAME_RIM = 0x08,
        LOADED_MODULE_AREA_RIM = 0x10,
        LOADED_MODULE_ADX_RIM = 0x20
    };

    CExoResMan();
    ~CExoResMan();

    BOOL AddEncapsulatedResourceFile(const CExoString& sFileName,
                                     unsigned long nId);
    void AddFixedKeyTableFile(const CExoString& sFileName);
    BOOL AddKeyTable(const CExoString& sFileName, unsigned long nType,
                     BOOL bBackgroundLoad, unsigned long nPriority,
                     BOOL bAutoRemove, BOOL bDetectChanges);
    void AddResourceDirectory(const CExoString& sFileName);
    BOOL AddResourceImageFile(const CExoString& sFileName, BOOL bBackgroundLoad,
                              BOOL bAutoRemove = FALSE, BOOL bDetectChanges = TRUE);
    BOOL AddFakeResourceReference(const CExoString& sFileName);
    void AddResourceImageFilesAsync(const CExoString& sModuleName,
                                    BOOL bIsModule, BOOL bFromCurrentGame);
    void AsyncLoad();
    CExoString CacheResource(const CExoString& sFileName, RESTYPE nType);
    CExoString CacheResource(const CExoString& sFileName, RESTYPE nType,
                             int& nResult);
    int CancelRequest(CRes* pRes);
    BOOL CleanDirectory(CExoString sPath, BOOL bRecurse,
                        BOOL bRecurseClean);
    BOOL CreateDirectory2(CExoString sPath);
#ifdef _XBOX


    BOOL CreateSignatureFile(const CExoString& sFileName, RESTYPE nType,
                             unsigned long nSize, unsigned char* pSignature,
                             unsigned long nFlags);
    BOOL VerifySignatureFile(const CExoString& sFileName,
                             const unsigned char* pSignature);
    void WriteSignatureFile(const CExoString& sFileName,
                            const unsigned char* pSignature);


    BOOL VerifySignatureFile(const CExoString& sFileName, RESTYPE nType,
                             unsigned long nSize, unsigned long nFlags);




    void ReportMissingFile(const CExoString& sFileName, RESTYPE nType,
                           BOOL bFatal);
#endif


    BOOL CreateSignatureFile(const CExoString& sFileName, RESTYPE nType,
                             unsigned long nSize, unsigned long nFlags);
    void* Demand(CRes* pRes);
    void Dump(CRes* pRes, BOOL bFlag = FALSE);
    void DumpAll();
    void DumpTable(CExoLinkedList& lstTables);
    BOOL Exists(const CResRef& cResRef, RESTYPE nType,
                unsigned long* pnTableType);
    BOOL Exists(const CResRef& cResRef, RESTYPE nType,
                unsigned long nTableType);
    //
    BOOL Exists(CResRef cResRef, RESTYPE nType) { return Exists(cResRef, nType, (unsigned long*)NULL); }
    BOOL FileCopy(const CExoString& sSource, const CExoString& sDest,
                  unsigned short nSourceType, unsigned short nDestType);


    int FindModuleDownloadedPkg(const CExoString& sModuleName);
    BOOL Free(CRes* pRes, BOOL bFreeData);
    BOOL FreeChunk();
    void FreeResourceData(CRes* pRes);
    CExoLocString GetEncapsulatedFileDescription(const CExoString& sFileName);
    BOOL GetFreeDiskSpace(const CExoString& sPath,
                          unsigned __int64* pnFreeBytes);
    BOOL GetIsStaticType(RESTYPE nType);
    unsigned long GetResID(const CResRef& cResRef, RESTYPE nType);
    BOOL GetKeyEntry(const CResRef& cResRef, RESTYPE nType,
                     CExoKeyTable** ppTable, CKeyTableEntry** ppEntry);
    BOOL GetKeyEntryFromTable(CExoLinkedList& lstTables,
                              const CResRef& cResRef, RESTYPE nType,
                              CExoKeyTable** ppTable, CKeyTableEntry** ppEntry,
                              unsigned long nPriority);
    BOOL GetNewResRef(const CResRef& cResRef, RESTYPE nType,
                      CResRef& cNewResRef);
    CExoStringList* GetResOfType(RESTYPE nType, BOOL bEncapsulatedOnly);
    CExoStringList* GetResOfType(RESTYPE nType, CRes* pRes);
    CExoStringList* GetResOfType(RESTYPE nType);
    void AddRefCount(const CExoString& sName);
    int DeleteRefCount(const CExoString& sName);
    int GetRefCount(const CExoString& sName);
    CExoStringList* GetResOfTypeFromTable(
        CExoLinkedList& lstTables, RESTYPE nType);
    CRes* GetResObject(const CResRef& cResRef, RESTYPE nType);
    int GetResourcesInMemory(int* pnResources, int* pnKeys,
                             int* pnServicedSize, int* pnImageSize,
                             int* pnModelSize, int* pnModelDataSize,
                             int* pnTextureSize, int* pnWaveSize);
    void GetResRefFromFile(CResRef& cResRef, const CExoString& sFileName);
    RESTYPE GetResTypeFromFile(const CExoString& sFileName);
    CExoKeyTable* GetTable(CRes* pRes);
    int GetTableCount(CRes* pRes, BOOL bCountAll);
    unsigned long GetTotalPhysicalMemory();
    BOOL Malloc(CRes* pRes);
    BOOL NukeDirectory(CExoString sPath, BOOL bDeleteFiles, BOOL bRecurse);
    BOOL ReadRaw(CRes* pRes, int nSize, char* pBuffer);
    int Release(CRes* pRes);
    int ReleaseResObject(CRes* pRes);
    BOOL RemoveEncapsulatedResourceFile(const CExoString& sFileName);
    BOOL RemoveFile(CExoString sFileName, RESTYPE nType);
    BOOL RemoveFixedKeyTableFile(const CExoString& sFileName);
    BOOL RemoveKeyTable(const CExoString& sFileName, unsigned long nType);
    BOOL RemoveResourceDirectory(const CExoString& sFileName);
    int RemoveResourceImageFile(const CExoString& sFileName);
    BOOL RemoveFakeResourceReference(const CExoString& sFileName);
    void RemoveRimsToBeRemoved();
    void AddRimToBeRemoved(const CExoString& sFileName);
    CExoKeyTable* GetRimKeyTable(const CExoString& sFileName);
    int GetResourceImageFileState(const CExoString& sFileName);
    unsigned int GetResourceImageFileSize(const CExoString& sFileName);
    BOOL ResourceImageFileExists(CExoString& sFileName);
    void ResumeServicing();

    BOOL Request(CRes* pRes);

























    BOOL ServiceCurrentAsyncRes();
    BOOL ServiceFromDirectory(CRes* pRes, BOOL bAsync);
    BOOL ServiceFromDirectoryRaw(CRes* pRes, int nSize, char* pBuffer);
    BOOL ServiceFromEncapsulated(CRes* pRes, BOOL bAsync);
    BOOL ServiceFromEncapsulatedRaw(CRes* pRes, int nSize, char* pBuffer);
    BOOL ServiceFromImage(CRes* pRes, BOOL bAsync);
    BOOL ServiceFromImageRaw(CRes* pRes, int nSize, char* pBuffer);
    BOOL ServiceFromResFile(CRes* pRes, BOOL bAsync);
    BOOL ServiceFromResFileRaw(CRes* pRes, int nSize, char* pBuffer);
    void SetResObject(const CResRef& cResRef, RESTYPE nType, CRes* pRes);
    BOOL SetTotalResourceMemory(unsigned long nMemory);
    void SuspendServicing();
    void Update(unsigned long nTime);
    BOOL UpdateEncapsulatedResourceFile(const CExoString& sFileName);
    BOOL UpdateFixedKeyTableFile(const CExoString& sFileName);
    BOOL UpdateKeyTable(const CExoString& sFileName, unsigned long nType);
    BOOL UpdateResourceDirectory(const CExoString& sFileName);
    BOOL UpdateResourceImageFile(const CExoString& sFileName);
    int ValidateSignedResource(const CExoString& sFileName,
                               RESTYPE nType, unsigned long nSize,
                               unsigned long nFlags);
    BOOL WipeDirectory(CExoString sPath, BOOL bDeleteFiles,
                       BOOL bRemoveDirectory, BOOL bRecurseClean, BOOL bRecurse);

    unsigned long m_nTotalPhysicalMemory;
    unsigned int m_nMemoryLimit;
    unsigned int m_nAvailableMemory;
    unsigned int m_nUsedMemory;
    CExoLinkedList m_lstKeyTables;
    CExoLinkedList m_lstDirectories;
    CExoLinkedList m_lstEncapsulated;
    CExoLinkedList m_lstResourceImages;
    CExoLinkedList m_lstToBeFreed;
    CExoLinkedList m_lstRequests;
    CRes* m_pCurrentAsyncRes;
    CExoFile* m_pCurrentAsyncFile;
    BOOL m_bUpdateDisabled;
    CExoArrayList<CExoString> m_aRimsToBeRemoved;
    CExoString m_sResourceImagePath;
    static BOOL m_sbSupressMissingResources;
    int m_nFakeReferences;
};


void AsyncRimLoadThreadProc(void* pParameter);



extern CExoResMan* g_pExoResMan;

//

//
//
//
//
//
//

#endif

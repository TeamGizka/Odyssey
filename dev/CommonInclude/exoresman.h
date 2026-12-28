#ifndef __EXORESMAN_H__
#define __EXORESMAN_H__



#define RESTYPE_BIK 2063


#define RESTYPE_JRL 2056


#define RESTYPE_CRE 2026
#define RESTYPE_UTC 2027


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
    RESTYPE_TPC = 3007,
    RESTYPE_MAT = 3010,
    RESTYPE_MAB = 3011, RESTYPE_QST = 3012, RESTYPE_STO = 3013, RESTYPE_HEX = 3015,
    RESTYPE_MDX = 3016,
    RESTYPE_TXB = 3017, RESTYPE_ART = 3023, RESTYPE_XLS = 3026,
    RESTYPE_BIF = 9998, RESTYPE_KEY = 9999
};


#define RESTYPE_RSV 3009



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


const unsigned short RESTYPE_ARE = 2012;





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
    void GetResRef(unsigned char* pResRef);
    void CopyToString(char* pString) const;


    void CopyToString(CExoString& sString) const;
    BOOL IsValid() const;
    unsigned char GetLength() const;
    int operator==(const CResRef& other) const;
    int operator==(char* pString) const;
    int operator!=(char* pString) const;
    CResRef operator=(const CResRef& other);
    CResRef operator=(unsigned char* pResRef);
    CResRef operator=(char* pString);
    CResRef operator=(const CExoString& sString);
    CResRef operator+=(const CExoString& sString);
    int operator!=(const CResRef& other) const;
    int operator==(const CExoString& sString) const;
    int operator!();

    unsigned char m_resRef[16];


    static char RETURN_BUFFER[17];
    //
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
        return 1;
    }
    virtual BOOL OnResourceServiced()
    {
        return 1;
    }
    virtual int Release();

    void CancelRequest();
    void Dump(BOOL bFlag);
    int GetDemands();
    int GetRequests();
    unsigned int GetID();
    void GetResRef(CResRef& cResRef, unsigned short& nType);
    BOOL ReadRaw(int nSize, char* pBuffer);
    unsigned int GetSize();
    void* GetData();
    BOOL Request();
    void SetID(unsigned int nResId);

    unsigned short m_nDemands;
    unsigned short m_nRequestCount;
    unsigned int m_nResId;
    unsigned int m_nFlags;
    void* m_pResource;
    CKeyTableEntry* m_pKeyEntry;
    unsigned int m_nSize;
    unsigned int m_nRefCount;



    BOOL m_bAllocPrefix;
    BOOL m_bAllocSuffix;
};



class CRes2DA : public CRes
{
public:
    CRes2DA();
    virtual ~CRes2DA();
    unsigned int* Get2DAHeaderPtr();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    void* Get2DADataPtr();
    unsigned int Get2DASize();
    BOOL IsLoaded();

    BOOL m_bLoaded;
    unsigned int m_n2DASize;
    void* m_p2DAData;
    unsigned int m_p2DAHeader;
    BOOL m_bPacked;
};








class CRes4PC : public CRes
{
public:
    CRes4PC();
    virtual ~CRes4PC();
    BOOL Copy4PCData(unsigned char* p4PCData);

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    BOOL Get4PCAttrib(unsigned int* pnWidth, unsigned int* pnHeight, float* pfAlpha,
                      int* pnFormat);
    unsigned char* Get4PCDataPtr();
    unsigned int* Get4PCHeaderPtr();
    unsigned long Get4PCSize();
    BOOL IsLoaded();

    BOOL m_bLoaded;
    int m_n4PCSize;
    unsigned char* m_p4PCData;
    unsigned int* m_pHeader;
};





class CResDDS : public CRes
{
public:
    CResDDS();
    virtual ~CResDDS();
    BOOL CopyDDSData(unsigned char* pDDSData);

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    BOOL GetDDSAttrib(unsigned int* pnWidth, unsigned int* pnHeight,
                      unsigned char* pnBpp, unsigned int* pnSize,
                      float* pfAlpha);
    unsigned char* GetDDSDataPtr();
    unsigned int* GetDDSHeaderPtr();
    int GetDDSSize();
    BOOL IsLoaded();

    BOOL m_bServiced;
    int m_nDDSSize;
    unsigned char* m_pDDSData;
    unsigned int* m_pHeader;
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
    unsigned int GetLIPSize()
    {
        return m_nLIPSize;
    }
    BOOL IsLoaded()
    {
        return m_bLoaded;
    }
    virtual BOOL OnResourceServiced();

    BOOL m_bLoaded;
    unsigned int m_nLIPSize;
    char* m_pLIPData;
};

class CResBIP : public CRes
{
public:
    CResBIP();
    ~CResBIP();
    virtual BOOL OnResourceFreed();
    int IsLoaded()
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

#pragma pack(push, 1)

struct LTRHeader
{
    unsigned int m_nFileType;
    unsigned int m_nVersion;
    unsigned char m_nLetterCount;
};

#pragma pack(pop)

class CResLTR : public CRes
{
public:
    CResLTR();
    virtual ~CResLTR();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    LTRHeader* GetLTRHeaderPtr() { return m_pLTRData; }
    float*** GetStartTripleLetterProb() { return m_pppnLetterTable; }
    float*** GetMiddleTripleLetterProb() { return m_pppnLetterTable2; }
    float*** GetEndTripleLetterProb() { return m_pppnLetterTable3; }
    float** GetStartDoubleLetterProb() { return m_ppnLetterTable; }
    float* GetStartSingleLetterProb() { return m_pnLetterTable; }

    float*** m_pppnLetterTable;
    float*** m_pppnLetterTable2;
    float*** m_pppnLetterTable3;
    float** m_ppnLetterTable;
    float** m_ppnLetterTable2;
    float** m_ppnLetterTable3;
    float* m_pnLetterTable;
    float* m_pnLetterTable2;
    float* m_pnLetterTable3;
    LTRHeader* m_pLTRData;
    unsigned char* m_pData;
    unsigned int m_nDataSize;
    BOOL m_bServiced;
};


#define RES_TYPE_LYT 3000

class CResLYT : public CRes
{
public:
    BOOL m_bLoaded;
    unsigned int m_nLYTSize;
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
    unsigned int GetMDXSize();
    BOOL IsLoaded();
    virtual BOOL OnResourceServiced();

    BOOL m_bLoaded;
    unsigned int m_nMDXSize;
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

    BOOL GetPLTAttrib(unsigned int* pnWidth, unsigned int* pnHeight, unsigned int* pnReserved);
    unsigned char* GetPLTDataPtr();
    unsigned int* GetPLTHeaderPtr();
    unsigned int GetPLTSize();
    BOOL IsCompressed();
    BOOL IsLoaded();

private:
    BOOL ReadRLEPLT();

    BOOL m_bDecoded;
    BOOL m_bCompressed;
    BOOL m_bLoaded;
    unsigned int m_nPLTSize;
    unsigned int m_nDataSize;
    unsigned char* m_pPLTData;
    unsigned int* m_pPLTHeader;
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

    BOOL GetTGAAttrib(unsigned int* pnWidth, unsigned int* pnHeight, unsigned char* pnDepth);
    unsigned char* GetTGAColorMapPtr();
    unsigned char* GetTGADataPtr();
    TGAHeader* GetTGAHeaderPtr();
    unsigned int GetTGASize();
    BOOL IsColorMapped();
    BOOL IsCompressed();
    BOOL IsLoaded();

    BOOL ReadColorMappedRLETGA();
    BOOL ReadUnmappedRLETGA();
    BOOL Write(const CExoString& sFileName);

    BOOL m_bDataOwned;
    BOOL m_bColorMapped;
    BOOL m_bCompressed;
    BOOL m_bLoaded;
    unsigned int m_nDataSize;
    unsigned int m_nRLESize;
    unsigned char* m_pColorMap;
    unsigned char* m_pTGAData;
    TGAHeader* m_pHeader;
};

#pragma pack(push, 1)
struct TPCHeader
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

    int GetTXBAttrib(int* pnWidth, int* pnHeight, char* pnFormat,
                     int* pnCompressedSize, int* pnUncompressedSize,
                     int* pnRemainingSize, int* pnTextureType,
                     float* pfAlphaBlending, float* pfBumpMapScale,
                     char* pnMipMapCount);
    unsigned char* GetTXBDataPtr();
    TXBHeader* GetTXBHeaderPtr();
    int GetTXBSize();
    unsigned char* GetTXBTXIPtr();
    int GetTXBTXISize();
    int IsCompressed();
    int IsLoaded();

    BOOL m_bCompressed;
    BOOL m_bServiced;
    int m_nUncompressedSize;
    int m_nCompressedSize;
    int m_nRemainingSize;
    unsigned char* m_pData;
    TXBHeader* m_pHeader;
    unsigned char* m_pEnd;
};

class CResTXI : public CRes
{
public:
    CResTXI();
    virtual ~CResTXI();
    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();
    void* GetTXIDataPtr();
    unsigned int GetTXISize();
    BOOL IsLoaded();



    BOOL m_bLoaded;
    unsigned int m_nTXISize;
    unsigned char* m_pTXIData;
};

class CResVIS : public CRes
{
public:


    BOOL m_bLoaded;
    unsigned int m_nVISSize;
    unsigned char* m_pVISData;
    CResVIS();
    ~CResVIS();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();
    unsigned char* GetVISDataPtr();
    unsigned int GetVISSize();
    BOOL IsLoaded();
};



const unsigned int BMU_FILE_TYPE = 0x20554D42;
const unsigned int BMU_FILE_VERSION = 0x302E3156;
const unsigned int WAVE_RIFF_FILE_TYPE = 0x46464952;

#pragma pack(push, 1)
struct CBMUFileHeader
{
    unsigned int m_nFileType;
    unsigned int m_nVersion;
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
    virtual ~CResWave();
    unsigned int GetWaveSize();
    BOOL IsLoaded();
    BOOL IsCompressed();
    BOOL IsModifiedWav();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();
    BOOL CopyWaveData(unsigned char*);

#ifdef _XBOX

    void* GetData();
#else

    virtual void* GetData();
#endif

#ifdef _XBOX

    BOOL m_bCompressed;
    BOOL m_bLoaded;
    BOOL m_bModifiedWav;
    unsigned int m_nWaveSize;
#else
    BOOL m_bCompressed;
    BOOL m_bModifiedWav;
    BOOL m_bLoaded;
    unsigned int m_nWaveSize;
    int m_nUnknown38;
#endif
};

class CResMDL : public CRes
{
public:


    BOOL m_bServiced;
    unsigned int m_nMDLSize;
    unsigned char* m_pMDLData;
    CResMDL();
    virtual ~CResMDL();

    virtual BOOL OnResourceFreed();
    unsigned char* GetMDLDataPtr();
    unsigned int GetMDLSize();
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
    unsigned int GetNCSSize();
    BOOL IsLoaded();

    BOOL m_bLoaded;
    unsigned int m_nNCSSize;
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
    unsigned int GetDWKSize();
    BOOL IsLoaded();

    BOOL m_bLoaded;
    unsigned int m_nDWKSize;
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
    int IsLoaded();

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






















template <class T, unsigned short nResType> class CResHelper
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

template <class T, unsigned short nResType> inline CResHelper<T, nResType>::CResHelper()
{
    m_pRes = NULL;
    m_cResRef = "";
    m_bRequested = FALSE;
}

template <class T, unsigned short nResType> inline CResHelper<T, nResType>::~CResHelper()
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

template <class T, unsigned short nResType> inline void CResHelper<T, nResType>::SetResRef(const CResRef& cResRef, BOOL bRequest)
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




class CLIP : public CResHelper<CResLIP, RESTYPE_LIP>
{
public:
    CLIP();
    virtual ~CLIP();
    BOOL LoadLip(const CExoString& sLip);
    void UnloadLip();
    int GetNumVisemes();
    unsigned char* GetVisemeIndex(unsigned int nIndex);
    float GetAnimLength();
    float* GetTimeIndex(unsigned int nIndex);

    char* m_pLipData;
    BOOL m_bLipLoaded;
    int m_nNumVisemes;
    float m_AnimLength;
    unsigned char* m_pVisemes;
    float* m_pHeadMoves;
};

// The packed form of the same lip data.
class CBIP : public CResHelper<CResBIP, RESTYPE_BIP>
{
public:
    CBIP();
    virtual ~CBIP();
    BOOL LoadLip(CExoString sLip);
    void UnloadLip();
    int GetNumVisemes();
    unsigned char* GetVisemeIndex(unsigned int nIndex);
    float GetAnimLength();
    float* GetTimeIndex(unsigned int nIndex);

    char* m_pLipData;
    BOOL m_bLipLoaded;
    int m_nEntryCount;
    float m_AnimLength;
    unsigned char* m_pVisemes;
    float* m_pHeadMoves;
};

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
    int m_nAPLCount;                        // art placeables
    CResRef* m_pRoomNames;
    CResRef* m_pTrackNames;
    CResRef* m_pObstacleNames;
    Vector* m_pRoomPositions;
    Vector* m_pTrackPositions;
    Vector* m_pObstaclePositions;
    CExoString* m_pDoorHookNames;
    CExoString* m_pDoorHookTargets;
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


    unsigned int m_nResId;
    unsigned short m_nReserved;
    RESTYPE m_nType;
};

class CExoPackedFile;



struct CExoKeyFileHeader
{
    unsigned int nFileType;
    unsigned int nVersion;
    unsigned int nBifCount;
    unsigned int nKeyCount;
    unsigned int nBifTableOffset;
    unsigned int nKeyTableOffset;
};


#define KEYFILE_KEYENTRY_SIZE 22
struct CExoKeyFileKeyEntry
{
    unsigned char szResRef[16];
    unsigned short nType;
    unsigned int nId;
};




struct CExoKeyFileBifEntry
{
    unsigned int nFileSize;
    unsigned int nNameOffset;
    unsigned short nNameSize;
    unsigned short nDrives;
};




struct CExoEncapsulatedFileHeader
{
    unsigned int nFileType;
    unsigned int nVersion;
    unsigned int nLanguageCount;
    unsigned int nLocalizedStringSize;
    unsigned int nEntryCount;
    unsigned int nLocalizedStringOffset;
    unsigned int nKeyListOffset;
    unsigned int nResourceListOffset;
    unsigned int nBuildYear;
    unsigned int nBuildDay;
    unsigned int nDescriptionStrRef;
    unsigned int aReserved[29];
};


struct CExoEncapsulatedFileKey
{
    unsigned char szResRef[16];
    unsigned int nResId;
    unsigned short nResType;
    unsigned short nUnused;
};


struct CExoEncapsulatedFileResource
{
    int nOffset;
    unsigned int nSize;
};

class CExoKeyTable
{
public:


    enum { TABLE_ID_MASK = 0x0FFFFFFF };
    CExoKeyTable();
    ~CExoKeyTable();
    int GetEntryCount(BOOL bCountAll);
    BOOL GetTableIndex(unsigned int& nIndex, const CResRef& resRef,
                                RESTYPE nType);
    unsigned int Hash(const CResRef& resRef, RESTYPE nType);
    CKeyTableEntry* AllocateTable(unsigned int nSize);
    CKeyTableEntry* AddKey(const CResRef& resRef, unsigned short nType,
                           unsigned int nResId, int);
    CKeyTableEntry* FindKey(const CResRef& resRef, RESTYPE nType);
    CKeyTableEntry* FindKey(CRes* pRes);
    CExoStringList* GetKeysOfType(RESTYPE nType);
    CRes* GetRes(const CResRef& resRef, RESTYPE nType);
    unsigned int GetResID(const CResRef& resRef, RESTYPE nType);
    BOOL GetTableEntry(unsigned int nIndex, CResRef& resRef,
                       RESTYPE& nType);
    void DestroyTable();
    BOOL LocateBifFile(const CExoString& sFileName);
    BOOL AddDirectoryContents(BOOL bFlag);
    BOOL AddEncapsulatedContents(BOOL bFlag);
    BOOL AddResourceImageContents(BOOL bFlag, BOOL bAutoRemove, BOOL bReserved);
    BOOL FinishResourceImageContents(BOOL bFlag);
    BOOL IsBackgroundLoadComplete();
    BOOL AddKeyTableContents(BOOL bFlag);
    BOOL BuildNewTable(unsigned int nTableType, const CExoString& sName,
                      unsigned int nId, BOOL bFlag, BOOL bBackgroundLoad,
                      BOOL bAutoRemove, BOOL bReserved);
    void RebuildTable(BOOL bBackgroundLoad, BOOL bAutoRemove);

    BOOL m_bLoaded;
    BOOL m_bBackgroundLoad;
    int m_nReferenceCount;
    BOOL m_bAutoRemove;
    BOOL m_bExcludeFromSearches;
    unsigned int m_nPriority;
    unsigned int m_nTableEntries;
    CKeyTableEntry* m_pEntries;
    unsigned int m_nSearchs;
    unsigned int m_nWorstSearch;
    unsigned int m_nTableType;
    CExoString m_sName;
    CExoString m_sDirectory;
    unsigned int m_nTableID;
    unsigned int m_nNumPackedFiles;
    CExoPackedFile** m_pExoPackedFile;

    static unsigned int m_nCRC32[256];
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
    virtual unsigned int GetResourceSize(unsigned int nId);
    virtual BOOL Initialize();
    virtual BOOL OpenFile();
    virtual unsigned int ReadResource(unsigned int nId, void* pBuffer,
                                      unsigned int nSize,
                                      unsigned int nOffset);
    virtual void ReadResourceAsync(unsigned int nId, void* pBuffer,
                                   unsigned int nSize, unsigned int nOffset);
    virtual BOOL LoadHeader();
    virtual BOOL UnloadHeader();

    CExoString m_sDescription;
    CExoEncapsulatedFileHeader* m_pEncapsulatedHeader;
    CExoEncapsulatedFileResource* m_pResListEntry;
};













struct CExoResourceImageFileHeader
{
    unsigned char m_nFileHeader[12];
    unsigned int m_nEntryCount;
    unsigned int m_nEntryOffset;
};

struct CExoResourceImageFileEntry
{
    char m_szResRef[16];
    unsigned short m_nType;
    unsigned short m_nReserved;
    unsigned int m_nId;
    unsigned int m_nOffset;
    unsigned int m_nSize;
};

class CExoResourceImageFile : public CExoPackedFile
{
public:
    CExoResourceImageFile();

    virtual ~CExoResourceImageFile();

    virtual void AddRefCount();
    virtual BOOL CloseFile();
    virtual void DeleteRefCount();
    virtual unsigned int GetResourceSize(unsigned int nId);
    virtual BOOL Initialize();
    virtual BOOL OpenFile();
    virtual unsigned int ReadResource(unsigned int nId, void* pBuffer,
                                      unsigned int nSize,
                                      unsigned int nOffset);
    virtual void ReadResourceAsync(unsigned int nId, void* pBuffer,
                                   unsigned int nSize, unsigned int nOffset);
    virtual BOOL LoadHeader();
    virtual BOOL UnloadHeader();
    virtual int OpenFileBackgroundLoad(BOOL bFlag);
    virtual int CompleteBackgroundLoad();
    // PC 0x00661C20
    virtual int IsBackgroundLoadComplete()
    {
        if (m_pExoFile == NULL)
        {
            return FALSE;
        }

        return m_pExoFile->ReadAsyncComplete(FALSE);
    }
    virtual void* GetResource(unsigned int nId);

    CExoResourceImageFileEntry* GetKeyList();
    CExoResourceImageFileHeader* GetHeader();

    CExoResourceImageFileEntry GetKeyListEntry(unsigned int nIndex)
    {
        return ((CExoResourceImageFileEntry*)(m_pImageFile +
                                              ((CExoResourceImageFileHeader*)
                                                   m_pImageFile)
                                                  ->m_nEntryOffset))[nIndex];
    }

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
                                     unsigned int nId);
    void AddFixedKeyTableFile(const CExoString& sFileName);
    BOOL AddKeyTable(const CExoString& sFileName, unsigned int nType,
                     BOOL bBackgroundLoad, unsigned int nPriority,
                     BOOL bAutoRemove, BOOL bReserved);
    void AddResourceDirectory(const CExoString& sFileName);
    int AddResourceImageFile(const CExoString& sFileName, BOOL bBackgroundLoad,
                             BOOL bAutoRemove, BOOL bReserved);
    int AddFakeResourceReference(const CExoString& sFileName);
    void AddResourceImageFilesAsync(const CExoString& sModuleName,
                                    BOOL bIsModule, BOOL bFromCurrentGame);
    void AsyncLoad();
    CExoString CacheResource(const CExoString& sFileName, unsigned short nType);
    CExoString CacheResource(const CExoString& sFileName, unsigned short nType,
                             int& nResult);
    int CancelRequest(CRes* pRes);
    BOOL CleanDirectory(const CExoString& sPath, BOOL bRecurse,
                        BOOL bRecurseClean);
    BOOL CreateDirectory2(const CExoString& sPath);
#ifdef _XBOX


    BOOL CreateSignatureFile(const CExoString& sFileName, unsigned short nType,
                             unsigned int nSize, unsigned char* pSignature,
                             unsigned int nFlags);
    BOOL VerifySignatureFile(const CExoString& sFileName,
                             const unsigned char* pSignature);
    void WriteSignatureFile(const CExoString& sFileName,
                            const unsigned char* pSignature);


    BOOL VerifySignatureFile(const CExoString& sFileName, unsigned short nType,
                             unsigned int nSize, unsigned int nFlags);




    void ReportMissingFile(const CExoString& sFileName, unsigned short nType,
                           BOOL bFatal);
#endif


    BOOL CreateSignatureFile(const CExoString& sFileName, unsigned short nType,
                             unsigned int nSize, unsigned int nFlags);
    void* Demand(CRes* pRes);
    void Dump(CRes* pRes, BOOL bFlag);
    void DumpAll();
    void DumpTable(CExoLinkedList& lstTables);
    BOOL Exists(const CResRef& cResRef, RESTYPE nType,
                unsigned int* pnTableType);
    BOOL Exists(const CResRef& cResRef, RESTYPE nType,
                unsigned int nTableType);
    // Is there a resource of this name, in whatever table
    BOOL Exists(CResRef cResRef, unsigned short nType) { return Exists(cResRef, nType, (unsigned int*)NULL); }
    BOOL FileCopy(const CExoString& sSource, const CExoString& sDest,
                  unsigned short nSourceType, unsigned short nDestType);


    int FindModuleDownloadedPkg(const CExoString& sModuleName);
    BOOL Free(CRes* pRes, BOOL bFlag);
    BOOL FreeChunk();
    void FreeResourceData(CRes* pRes);
    CExoLocString GetEncapsulatedFileDescription(const CExoString& sFileName);
    BOOL GetFreeDiskSpace(const CExoString& sPath,
                          unsigned __int64* pnFreeBytes);
    BOOL GetIsStaticType(RESTYPE nType);
    unsigned int GetResID(const CResRef& cResRef, RESTYPE nType);
    BOOL GetKeyEntry(const CResRef& cResRef, unsigned short nType,
                     CExoKeyTable** ppTable, CKeyTableEntry** ppEntry);
    BOOL GetKeyEntryFromTable(CExoLinkedList& lstTables,
                              const CResRef& cResRef, unsigned short nType,
                              CExoKeyTable** ppTable, CKeyTableEntry** ppEntry,
                              unsigned int nId);
    BOOL GetNewResRef(const CResRef& cResRef, RESTYPE nType,
                      CResRef& cNewResRef);
    CExoStringList* GetResOfType(unsigned short nType, BOOL bEncapsulatedOnly);
    CExoStringList* GetResOfType(RESTYPE nType, CRes* pRes);
    CExoStringList* GetResOfType(unsigned short nType);
    void AddRefCount(const CExoString& sName);
    void DeleteRefCount(const CExoString& sName);
    int GetRefCount(const CExoString& sName);
    CExoStringList* GetResOfTypeFromTable(
        CExoLinkedList& lstTables, unsigned short nType);
    CRes* GetResObject(const CResRef& cResRef, RESTYPE nType);
    int GetResourcesInMemory(int* pnResources, int* pnKeys,
                             int* pnServicedSize, int* pnImageSize,
                             int* pnModelSize, int* pnModelDataSize,
                             int* pnTextureSize, int* pnWaveSize);
    void GetResRefFromFile(CResRef& cResRef, const CExoString& sFileName);
    unsigned short GetResTypeFromFile(const CExoString& sFileName);
    CExoKeyTable* GetTable(CRes* pRes);
    int GetTableCount(CRes* pRes, BOOL bCountAll);
    unsigned int GetTotalPhysicalMemory();
    BOOL Malloc(CRes* pRes);
    BOOL NukeDirectory(const CExoString& sPath, BOOL bDeleteFiles, BOOL bRecurse);
    BOOL ReadRaw(CRes* pRes, int nSize, char* pBuffer);
    int Release(CRes* pRes);
    int ReleaseResObject(CRes* pRes);
    BOOL RemoveEncapsulatedResourceFile(const CExoString& sFileName);
    BOOL RemoveFile(const CExoString& sFileName, RESTYPE nType);
    BOOL RemoveFixedKeyTableFile(const CExoString& sFileName);
    BOOL RemoveKeyTable(const CExoString& sFileName, unsigned int nType);
    BOOL RemoveResourceDirectory(const CExoString& sFileName);
    int RemoveResourceImageFile(const CExoString& sFileName);
    int RemoveFakeResourceReference(const CExoString& sFileName);
    void RemoveRimsToBeRemoved();
    void AddRimToBeRemoved(const CExoString& sFileName);
    CExoKeyTable* GetRimKeyTable(const CExoString& sFileName);
    int GetResourceImageFileState(const CExoString& sFileName);
    unsigned int GetResourceImageFileSize(const CExoString& sFileName);
    int ResourceImageFileExists(CExoString& sFileName);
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
    BOOL SetTotalResourceMemory(int nMemory);
    void SuspendServicing();
    void Update(unsigned int nTime);
    BOOL UpdateEncapsulatedResourceFile(const CExoString& sFileName);
    BOOL UpdateFixedKeyTableFile(const CExoString& sFileName);
    BOOL UpdateKeyTable(const CExoString& sFileName, unsigned int nType);
    BOOL UpdateResourceDirectory(const CExoString& sFileName);
    BOOL UpdateResourceImageFile(const CExoString& sFileName);
    int ValidateSignedResource(const CExoString& sFileName,
                               unsigned short nType, unsigned int nSize,
                               unsigned int nFlags);
    BOOL WipeDirectory(const CExoString& sPath, BOOL bDeleteFiles,
                       BOOL bRemoveDirectory, BOOL bRecurseClean, BOOL bRecurse);

    unsigned int m_nTotalPhysicalMemory;
    unsigned int m_nMemoryLimit;
    unsigned int m_nAvailableMemory;
    unsigned int m_nReserved;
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
    static int m_sbSupressMissingResources;
    int m_nFakeReferences;
};


void AsyncRimLoadThreadProc(void* pParameter);



extern CExoResMan* g_pExoResMan;

extern BOOL g_bModifiedSound;

#ifdef _XBOX



#define RESTYPE_TPC 3006
#endif

#endif

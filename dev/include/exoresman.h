#ifndef __EXORESMAN_H__
#define __EXORESMAN_H__



#define RESTYPE_BIK 2063


#define RESTYPE_JRL 2056



#define RESTYPE_UTC 2027


enum ExoResourceType
{
    RESTYPE_TGA = 3,
    RESTYPE_WAV = 4,
    RESTYPE_PLT = 6,

    RESTYPE_MP3 = 8,


    RESTYPE_BMU = 8,


    RESTYPE_TXT = 10,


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
    RESTYPE_DDS = 2033,
    RESTYPE_LTR = 2036,

    RESTYPE_FAC = 2038,

    RESTYPE_UTP = 2044,
    RESTYPE_GUI = 2047,

    RESTYPE_UTM = 2051,


    RESTYPE_SAV = 2057,
    RESTYPE_4PC = 2059,
    RESTYPE_SSF = 2060,


    RESTYPE_NWM = 2062,
    RESTYPE_LYT = 3000,
    RESTYPE_VIS = 3001,

    RESTYPE_RIM = 3002,

    RESTYPE_PTH = 3003,
    RESTYPE_LIP = 3004,
    RESTYPE_TPC = 3007,
    RESTYPE_MDX = 3008,

    RESTYPE_ERF = 9997,
    RESTYPE_BIF = 9998
};


#define RESTYPE_RSV 3009



#define RESTYPE_INVALID 0xFFFF


#define RESTYPE_BIC 2015

class CExoLinkedListInternal;
class CResGFF;

#include "exobase.h"

#define EXO2DA_FILE_TYPE 0x20414432
#define EXO2DA_FILE_VERSION 0x302E3256
#define LTR_FILE_TYPE 0x2052544C
#define LTR_FILE_VERSION 0x302E3156
#define RESREF_LENGTH 16
#define TGA_HEADER_SIZE 18
#define RESTYPE_RES 0
#define RESTYPE_BMP 1
#define RESTYPE_MVE 2
#define RESTYPE_INI 7
#define RESTYPE_MPG 9
#define RESTYPE_PLH 2000
#define RESTYPE_TEX 2001
#define RESTYPE_THG 2003
#define RESTYPE_LUA 2007
#define RESTYPE_SLT 2008
#define RESTYPE_SET 2013
#define RESTYPE_BTI 2024
#define RESTYPE_BTC 2026
#define RESTYPE_ITP 2030
#define RESTYPE_BTT 2031
#define RESTYPE_UTT 2032
#define RESTYPE_BTS 2034
#define RESTYPE_UTS 2035
#define RESTYPE_GFF 2037
#define RESTYPE_BTE 2039
#define RESTYPE_UTE 2040
#define RESTYPE_BTD 2041
#define RESTYPE_UTD 2042
#define RESTYPE_BTP 2043
#define RESTYPE_DFT 2045
#define RESTYPE_GIC 2046
#define RESTYPE_CSS 2048
#define RESTYPE_CCS 2049
#define RESTYPE_BTM 2050
#define RESTYPE_DWK 2052
#define RESTYPE_PWK 2053
#define RESTYPE_BTG 2054
#define RESTYPE_UTG 2055
#define RESTYPE_UTW 2058
#define RESTYPE_HAK 2061
#define RESTYPE_KEY 9999
#define RESTYPE_FNT 2005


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
    void CopyToString(char* pString) const;


    void CopyToString(CExoString& sString) const;
    BOOL IsValid() const;
    unsigned char GetLength() const;
    BOOL operator==(const CResRef& other) const;
    BOOL operator==(char* pString) const;
    BOOL operator!=(char* pString) const;
    BOOL operator!();
    CResRef operator=(const CResRef& other);
    CResRef operator=(unsigned char* pResRef);
    CResRef operator=(char* pString);
    CResRef operator=(const CExoString& sString);
    CResRef operator+=(const CExoString& sString);
    BOOL operator!=(const CResRef& other) const;
    BOOL operator!=(const CExoString& sString) const;

    unsigned char m_resRef[16];


    static char RETURN_BUFFERS[4][17];
    static int s_nCurBufferIndex;
    BOOL operator==(const CExoString& sString) const;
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






    // PC 0x00406590 GOG 0x00406560 Xbox 0x0017C400
    virtual int GetFixedResourceSize()
    {
        return -1;
    }
    virtual int GetFixedResourceDataOffset()  // PC 0x004065A0 GOG 0x00406570 Xbox 0x00316120
    {
        return 0;
    }
    virtual BOOL OnResourceFreed()  // PC 0x0065D0F0 GOG 0x0065CF00 Xbox 0x000A7970
    {
        return TRUE;
    }
    virtual BOOL OnResourceServiced()  // PC 0x0065D0F0 GOG 0x0065CF00 Xbox 0x000A7970
    {
        return TRUE;
    }

    void CancelRequest();
    void* Demand();
    void Dump(BOOL bFlag = FALSE);
    int GetDemands();
    int GetRequests();
    unsigned long GetID();
    void GetResRef(CResRef& cResRef, unsigned short& nType);
    BOOL ReadRaw(int nSize, char* pBuffer);
    int Release();
    int GetSize();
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



class CRes2DA : public CRes
{
public:
    CRes2DA();
    virtual ~CRes2DA();
    unsigned long* Get2DAHeaderPtr();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    unsigned char* Get2DADataPtr();
    unsigned long Get2DASize();
    BOOL IsLoaded();

    BOOL m_bLoaded;
    unsigned long m_n2DASize;
    unsigned char* m_p2DAData;
    unsigned long* m_p2DAHeader;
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
    char* GetLIPDataPtr();
    unsigned long GetLIPSize();
    BOOL IsLoaded();
    virtual BOOL OnResourceServiced();

    BOOL m_bLoaded;
    unsigned long m_nLIPSize;
    char* m_pLIPData;
};

#pragma pack(push, 1)

struct LTRHeader
{
    unsigned long m_nFileType;
    unsigned long m_nVersion;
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
    unsigned long m_nDataSize;
    BOOL m_bServiced;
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

    BOOL GetPLTAttrib(unsigned long* pnWidth, unsigned long* pnHeight, unsigned long* pnReserved);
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
struct ExoTGAHeader_st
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
    ExoTGAHeader_st* GetTGAHeaderPtr();
    unsigned long GetTGASize();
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
    unsigned long m_nDataSize;
    unsigned long m_nRLESize;
    unsigned char* m_pColorMap;
    unsigned char* m_pTGAData;
    ExoTGAHeader_st* m_pHeader;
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
    virtual ~CResWave();
    unsigned long GetWaveSize();
    BOOL IsLoaded();
    BOOL IsCompressed();
    BOOL IsModifiedWav();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

#ifdef _XBOX

    void* GetData();
#else

    virtual void* GetData();
#endif

#ifdef _XBOX

    BOOL m_bCompressed;
    BOOL m_bLoaded;
    BOOL m_bModifiedWav;
    unsigned long m_nWaveSize;
#else
    BOOL m_bCompressed;
    BOOL m_bModifiedWav;
    BOOL m_bLoaded;
    unsigned long m_nWaveSize;
    int m_nUnknown38;
#endif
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
        if (m_cResRef != "")
        {
            if (m_bRequested)
            {
                m_pRes->CancelRequest();
                m_bRequested = 0;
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



struct LIPHeader
{
    char m_szVersion[8];
    float m_fAnimLength;
    unsigned long m_nEntryCount;
};

class CLIP : public CResHelper<CResLIP, RESTYPE_LIP>
{
public:
    unsigned char m_aUnmapped[4];
    BOOL m_bLipLoaded;
    int m_nNumVisemes;
    float m_AnimLength;
    char* m_pLipData;

    virtual ~CLIP();
    float GetAnimLength();
    int GetVisemeIndex(unsigned long);
    float GetTimeIndex(unsigned long);
    CLIP();
    BOOL LoadLip(CExoString);
    int GetNumVisemes();
    int UnloadLip();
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
    int UnloadLayout();
    CResRef GetRoomName(int nRoom);
    Vector GetRoomPosition(int nRoom);
    CResRef GetTrackName(int nTrack);
    Vector GetTrackPosition(int nTrack);
    CResRef GetObstacleName(int nObstacle);
    Vector GetObstaclePosition(int nObstacle);
    BOOL LoadLayout(const CExoString& sLayout);
    BOOL LoadLayout(const CResRef& cResRef);
    void GetDoorHookName(int nDoorHook, CExoString& sName);
    void GetDoorHookRoomName(int nDoorHook, CExoString& sRoomName);
    Vector GetDoorHookPosition(int nDoorHook);
    Quaternion GetDoorHookOrientation(int nDoorHook);
    int GetDoorHookUniqueType(int nDoorHook);

    unsigned char m_aUnmapped[4];
    BOOL m_bLayoutLoaded;
    int m_nRoomCount;
    int m_nTrackCount;
    int m_nObstacleCount;
    int m_nDoorHookCount;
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
};





class CExoStringList;
class CRes;





class CKeyTableEntry
{
public:
#ifndef EXORESFILE_KEYTABLE
    CKeyTableEntry()
    {
        m_pRes = NULL;
        m_nResId = 0;
        m_sDirectory = "";
    }
#else
    CKeyTableEntry();
#endif

    CResRef m_resRef;
    CRes* m_pRes;



    unsigned long m_nResId;
    unsigned short m_nReserved;
    RESTYPE m_nType;
    CExoString m_sDirectory;
};

class CExoPackedFile;



struct CExoKeyFileHeader
{
    unsigned long nFileType;
    unsigned long nVersion;
    unsigned long nBifCount;
    unsigned long nKeyCount;
    unsigned long nBifTableOffset;
    unsigned long nKeyTableOffset;
};



struct CExoKeyFileKeyEntry
{
    unsigned char szResRef[16];
    unsigned short nType;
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
    unsigned long nDescriptionStrRef;
    unsigned char aReserved[116];
};


struct CExoEncapsulatedFileKey
{
    unsigned char szResRef[16];
    unsigned long nResId;
    unsigned short nResType;
    unsigned short nUnused;
};


struct CExoEncapsulatedFileResource
{
    unsigned long nOffset;
    unsigned long nSize;
};

class CExoKeyTable
{
public:


    enum { TABLE_ID_MASK = 0x0FFFFFFF };
    CExoKeyTable();
    ~CExoKeyTable();
    int GetEntryCount(BOOL bCountAll);
    BOOL GetTableIndex(unsigned long& nIndex, const CResRef& resRef,
                                RESTYPE nType);
    unsigned long Hash(const CResRef& resRef, RESTYPE nType);
    CKeyTableEntry* AllocateTable(unsigned long nSize);
    CKeyTableEntry* AddKey(const CResRef& resRef, unsigned short nType,
                           unsigned long nResId, BOOL, CExoString sDirectory);
    CKeyTableEntry* FindKey(const CResRef& resRef, RESTYPE nType);
    CExoStringList* GetKeysOfType(RESTYPE nType);
    CRes* GetRes(const CResRef& resRef, RESTYPE nType);
    unsigned long GetResID(const CResRef& resRef, RESTYPE nType);
    BOOL GetTableEntry(unsigned long nIndex, CResRef& resRef,
                       RESTYPE& nType);
    void DestroyTable();
    BOOL LocateBifFile(const CExoString& sFileName);
    BOOL AddDirectoryContents(BOOL bFlag = TRUE);
    BOOL AddEncapsulatedContents(BOOL bFlag = TRUE);
    BOOL AddResourceImageContents(BOOL bFlag);
    BOOL AddKeyTableContents(BOOL bFlag = TRUE);
    BOOL BuildNewTable(unsigned long nTableType, const CExoString& sName,
                       unsigned long nId, BOOL bFlag);
    void RebuildTable();

    BOOL m_bLoaded;
    BOOL m_bExcludeFromSearches;



    unsigned long m_nPriority;
    unsigned long m_nTableEntries;
    CKeyTableEntry* m_pEntries;
    unsigned long m_nSearchs;
    unsigned long m_nWorstSearch;
    unsigned long m_nTableType;
    CExoString m_sName;
    unsigned long m_nId;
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
    virtual void AddAsyncRefCount();
    virtual BOOL CloseFile();
    virtual int CloseAsyncFile();
    virtual void DeleteRefCount();
    virtual void DeleteAsyncRefCount();




    virtual unsigned long GetResourceSize(unsigned long nId);
    virtual BOOL Initialize();
    virtual BOOL OpenFile();
    virtual BOOL OpenAsyncFile();

    virtual unsigned long ReadResource(unsigned long nId, void* pBuffer,
                                       unsigned long nSize,
                                       unsigned long nOffset);
    virtual void ReadResourceAsync(unsigned long nId, void* pBuffer,
                                   unsigned long nSize, unsigned long nOffset);

    virtual BOOL LoadHeader(unsigned char nType);
    virtual BOOL UnloadHeader();



    CExoLocString m_lsDescription;
    CExoEncapsulatedFileHeader* m_pHeader;
    CExoEncapsulatedFileResource* m_pResourceList;




    unsigned char m_nFileType;
};













struct CExoResourceImageFileHeader
{
    unsigned char m_nFileHeader[12];
    unsigned long m_nEntryCount;
    unsigned long m_nEntryOffset;
};

struct CExoResourceImageFileEntry
{
    char m_szResRef[16];
    unsigned short m_nType;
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
    virtual void AddAsyncRefCount();
    virtual BOOL CloseFile();
    virtual int CloseAsyncFile();
    virtual void DeleteRefCount();
    virtual void DeleteAsyncRefCount();

    virtual unsigned long GetResourceSize(unsigned long nId);
    virtual BOOL Initialize();
    virtual BOOL OpenFile();
    virtual BOOL OpenAsyncFile();

    virtual unsigned long ReadResource(unsigned long nId, void* pBuffer,
                                       unsigned long nSize,
                                       unsigned long nOffset);
    virtual void ReadResourceAsync(unsigned long nId, void* pBuffer,
                                   unsigned long nSize, unsigned long nOffset);

    virtual BOOL LoadHeader(unsigned char);
    virtual BOOL UnloadHeader();


    virtual void* GetResource(unsigned long nId);
    CExoResourceImageFileEntry* GetKeyList();


    CExoResourceImageFileEntry GetKeyListEntry(unsigned long nIndex)
    {
        return ((CExoResourceImageFileEntry*)(m_pImageFile +
                                              ((CExoResourceImageFileHeader*)
                                                   m_pImageFile)
                                                  ->m_nEntryOffset))[nIndex];
    }
    CExoResourceImageFileHeader* GetHeader();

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
                     unsigned long nId);
    void AddResourceDirectory(const CExoString& sFileName);
    void AddResourceImageFile(const CExoString& sFileName);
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
                             unsigned long nSize, unsigned char* pSignature,
                             unsigned long nFlags);
    BOOL VerifySignatureFile(const CExoString& sFileName,
                             const unsigned char* pSignature);
    void WriteSignatureFile(const CExoString& sFileName,
                            const unsigned char* pSignature);


    BOOL VerifySignatureFile(const CExoString& sFileName, unsigned short nType,
                             unsigned long nSize, unsigned long nFlags);




    void ReportMissingFile(const CExoString& sFileName, unsigned short nType,
                           BOOL bFatal);
#endif


    BOOL CreateSignatureFile(const CExoString& sFileName, unsigned short nType,
                             unsigned long nSize, unsigned long nFlags);
    void* Demand(CRes* pRes);
    void Dump(CRes* pRes, BOOL bFlag = FALSE);
    void DumpAll();
    void DumpTable(CExoLinkedList<CExoKeyTable>& lstTables);
    BOOL Exists(const CResRef& cResRef, RESTYPE nType,
                unsigned long* pnTableType = NULL);
    BOOL Exists(const CResRef& cResRef, RESTYPE nType,
                unsigned long nTableType);
    BOOL FileCopy(const CExoString& sSource, const CExoString& sDest,
                  unsigned short nSourceType, unsigned short nDestType);


    int FindModuleDownloadedPkg(const CExoString& sModuleName);
    BOOL Free(CRes* pRes);
    BOOL FreeChunk();
    void FreeResourceData(CRes* pRes);
    CExoLocString GetEncapsulatedFileDescription(const CExoString& sFileName);
    BOOL GetFreeDiskSpace(const CExoString& sPath,
                          unsigned __int64* pnFreeBytes);
    BOOL GetIsStaticType(RESTYPE nType);
    BOOL GetKeyEntry(const CResRef& cResRef, unsigned short nType,
                     CExoKeyTable** ppTable, CKeyTableEntry** ppEntry);
    BOOL GetKeyEntryFromTable(CExoLinkedList<CExoKeyTable>& lstTables,
                              const CResRef& cResRef, unsigned short nType,
                              CExoKeyTable** ppTable, CKeyTableEntry** ppEntry,
                              unsigned long nId);
    BOOL GetNewResRef(const CResRef& cResRef, RESTYPE nType,
                      CResRef& cNewResRef);
    unsigned long GetResID(const CResRef& cResRef, RESTYPE nType);
    CExoStringList* GetResOfType(unsigned short nType, BOOL bEncapsulatedOnly);
    CExoStringList* GetResOfType(RESTYPE nType, CRes* pRes);
    CExoStringList* GetResOfTypeFromTable(
        CExoLinkedList<CExoKeyTable>& lstTables, unsigned short nType);
    CRes* GetResObject(const CResRef& cResRef, RESTYPE nType);
    int GetResourcesInMemory(int* pnResources, int* pnKeys,
                             int* pnServicedSize, int* pnImageSize,
                             int* pnModelSize, int* pnModelDataSize,
                             int* pnTextureSize, int* pnWaveSize);
    void GetResRefFromFile(CResRef& cResRef, const CExoString& sFileName);
    unsigned short GetResTypeFromFile(const CExoString& sFileName);
    CExoKeyTable* GetTable(CRes* pRes);
    int GetTableCount(CRes* pRes, BOOL bCountAll);
    unsigned long GetTotalPhysicalMemory();
    BOOL Malloc(CRes* pRes);
    BOOL NukeDirectory(const CExoString& sPath, BOOL bDeleteFiles = FALSE, BOOL bRecurse = FALSE);
    BOOL ReadRaw(CRes* pRes, int nSize, char* pBuffer);
    int Release(CRes* pRes);
    int ReleaseResObject(CRes* pRes);
    BOOL RemoveEncapsulatedResourceFile(const CExoString& sFileName);
    BOOL RemoveFile(const CExoString& sFileName, RESTYPE nType);
    BOOL RemoveFixedKeyTableFile(const CExoString& sFileName);
    BOOL RemoveKeyTable(const CExoString& sFileName, unsigned long nType);
    BOOL RemoveResourceDirectory(const CExoString& sFileName);
    BOOL RemoveResourceImageFile(const CExoString& sFileName);

    BOOL Request(CRes* pRes)
    {
        if (pRes == NULL)
        {
            return FALSE;
        }

        if (pRes->m_nFlags & 0x4)
        {
            return FALSE;
        }

        if (pRes->m_nRequestCount > 0)
        {
            pRes->m_nRequestCount++;
        }
        else
        {
            pRes->m_nRequestCount = 0;
            m_lstRequests.AddTail(pRes);
            pRes->m_nRequestCount++;
        }

        return TRUE;
    }

    void ResumeServicing();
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
    void Update(unsigned long nTime);
    BOOL UpdateEncapsulatedResourceFile(const CExoString& sFileName);
    BOOL UpdateFixedKeyTableFile(const CExoString& sFileName);
    BOOL UpdateKeyTable(const CExoString& sFileName, unsigned long nType);
    BOOL UpdateResourceDirectory(const CExoString& sFileName);
    BOOL UpdateResourceImageFile(const CExoString& sFileName);
    int ValidateSignedResource(const CExoString& sFileName,
                               unsigned short nType, unsigned long nSize,
                               unsigned long nFlags);
    BOOL WipeDirectory(const CExoString& sPath, BOOL bDeleteFiles,
                       BOOL bRemoveDirectory, BOOL bRecurseClean, BOOL bRecurse);

    unsigned long m_nTotalPhysicalMemory;
    int m_nMemoryLimit;
    int m_nAvailableMemory;
    unsigned long m_nUnknown0C;
    CExoLinkedList<CExoKeyTable> m_lstKeyTables;
    CExoLinkedList<CExoKeyTable> m_lstDirectories;
    CExoLinkedList<CExoKeyTable> m_lstEncapsulated;
    CExoLinkedList<CExoKeyTable> m_lstResourceImages;


    CExoLinkedList<CRes> m_lstToBeFreed;
    CExoLinkedList<CRes> m_lstRequests;
    CRes* m_pCurrentAsyncRes;
    CExoFile* m_pCurrentAsyncFile;
    BOOL m_bUpdateDisabled;
    unsigned char m_bCharGenImageLoaded : 1;
    unsigned char m_bMainMenuImageLoaded : 1;
    unsigned char m_nImageLoadedFlagsUnused : 6;
    void* m_hAsyncThread;
    unsigned long m_nAsyncThreadId;
    CExoCriticalSection m_csAsync;


    unsigned char m_nAsyncState;
    BOOL m_bExitAsyncThread;
    CExoString m_sAsyncModuleName;
    BOOL m_bAsyncIsModule;
    BOOL m_bAsyncFromCurrentGame;


    unsigned char m_nAsyncLoadedFlags;
    unsigned long SpaceUsedBySaveGames();
};


void AsyncRimLoadThreadProc(void* pParameter);



extern CExoResMan* g_pExoResMan;

extern BOOL g_bModifiedSound;

#ifdef _XBOX



#define RESTYPE_TPC 3006
#define XBOX_PAGE_SIZE 0x1000
#define ROUND_TO_XBOX_PAGES(nSize) (((nSize) + XBOX_PAGE_SIZE - 1) & ~(XBOX_PAGE_SIZE - 1))
#endif

#if defined(_XBOX) && defined(EXORESFILE_KEYTABLE)
template <> inline CExoArrayList<CExoString>::CExoArrayList(const CExoArrayList<CExoString>& list);
template <> inline CExoArrayList<CExoArrayList<CExoString> >::~CExoArrayList();
#endif

#endif

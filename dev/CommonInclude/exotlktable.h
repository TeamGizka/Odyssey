#ifndef __EXOTLKTABLE_H__
#define __EXOTLKTABLE_H__

#include "exobase.h"
#include "exoresman.h"

#define TLK_CUSTOMTOKEN_PREFIX     "CUSTOM"
#define TLK_CUSTOMTOKEN_PREFIX_LEN 6
#define TLK_CUSTOMTOKEN_INVALID    0xFFFFFFFF

// A talk table has a male and a female file.
#define TLK_NUM_GENDERS 2

// Number of cache entries added at a time when a gender's string cache is full.
#define TLK_CACHE_GROW_SIZE 50

struct STR_RES
{
    CExoString m_sString;
    int m_nSound;
};

struct TLK_FILE_HEADER
{
    unsigned int fileType;
    unsigned int versionNum;
    unsigned int LanguageType;
    unsigned int nStrEntries;
    unsigned int strEntriesOffset;
    unsigned int nReserved[3];
};

#pragma pack(push, 2)
// One string entry of a Jade talk table file: the sound is a number, the text an offset
// from the start of the file.
struct STR_RES_HEADER
{
    int nSound;
    unsigned int offsetToStr;
    unsigned short strSize;
};

// A string kept in memory after its first fetch, sorted by string reference.
struct STR_RES_CACHE
{
    unsigned int nStrRef;
    int nSound;
    char* pText;
    unsigned short nLength;
};
#pragma pack(pop)

class CTlkFile : public CExoFile
{
public:
    CTlkFile(const CExoString& sFileName);
    BOOL ReadHeader();
    unsigned int GetVersionNum() { return m_header.versionNum; }
    unsigned int GetStrEntriesOffset() { return m_header.strEntriesOffset; }
    unsigned int GetFileSize() { return m_nFileSize; }
    static const char* TLK_FILE_VERSION;
    static const unsigned int TLK_FILE_TYPE;

    TLK_FILE_HEADER m_header;
    unsigned int m_nFileSize;
};

class CTlkTableToken
{
public:
    unsigned int m_nHash;
    CExoString m_sToken;
    unsigned int m_nActionCode;
    unsigned int m_nStrRef[4];
    unsigned int m_nStrRefDefault;
};

class CTlkTableTokenCustom
{
public:
    unsigned int m_nNumber;
    CExoString m_sValue;
};

class CIniParser;

class CTlkTable
{
public:
    enum eInputDevice
    {
        INPUT_DEVICE_KEYBOARD = 0,
        INPUT_DEVICE_GAMEPAD = 1
    };

    static const unsigned char GENDER_MALE = 0;
    static const unsigned char GENDER_FEMALE = 1;
    static const unsigned int STRING_ID_MASK = 0x00FFFFFF;
    static const int CUSTOMTOKEN_RESERVED_END;
    static BOOL STRREF_ON;

    CTlkFile* m_pTlkFile[TLK_NUM_GENDERS];
    unsigned char m_currentGender;
    CTlkTableToken* m_pTokens;
    unsigned int m_nTokens;
    CTlkTableTokenCustom* m_pTokensCustom;
    unsigned int m_nTokensCustom;
    BOOL m_bRemove;
    STR_RES_CACHE* m_pCache[TLK_NUM_GENDERS];
    unsigned short m_nCacheEntries[TLK_NUM_GENDERS];
    unsigned short m_nCacheSize[TLK_NUM_GENDERS];
    unsigned int m_nLastStrRef;
    int m_nLastSound;
    CExoString m_sLastString;
    int m_nEvade;
    eInputDevice m_nDevice;

    CTlkTable(CIniParser& iniFile);

protected:
    virtual void GetTokenValue(const CTlkTableToken& cTlkTableToken, CExoString& sToken) {}
    virtual unsigned int GetGameVersion() { return 0; }
    virtual BOOL GetCombatStatus() { return FALSE; }
    virtual const char* GetAreaName() { return NULL; }
    virtual unsigned int GetAreaId() { return 0; }
    virtual int GetInputClass() { return 0; }

public:
    ~CTlkTable();
    BOOL OpenFile(const CExoString& sFileName);
    void SetCustomToken(int nCustomTokenNumber, const CExoString& sValue);
    void ClearCustomTokens();
    void SetEvade(int nEvade);
    void SetDevice(eInputDevice nDevice);
    void ResetCache();
    void ParseStrInternal(CExoString& sText);
    unsigned int GetLanguageVersion();
    BOOL ExoIsDBCSLeadByte(unsigned char c);
    char* RemapFontName(char* sFontName);
    CExoString GetSimpleString(unsigned long strId, BOOL bCache, unsigned char nGender);

    BOOL Fetch(unsigned int strId, STR_RES& strRes, unsigned char nGender, BOOL bParse, BOOL bCache)
    {
        m_currentGender = nGender;
        return FetchInternal(strId, strRes, bParse, bCache);
    }

    BOOL FetchInternal(unsigned int strId, STR_RES& strRes, BOOL bParse, BOOL bCache);

};

extern CTlkTable* g_pTlkTable;

#endif

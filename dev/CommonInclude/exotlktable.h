#ifndef __EXOTLKTABLE_H__
#define __EXOTLKTABLE_H__

class CExoFile;
#include "exobase.h"
#include "exoresman.h"

struct STR_RES
{
    CExoString m_sString;
    int m_nSound;
};

class CTlkFile : public CExoFile
{
public:
    CTlkFile(const CExoString& sResRef);
    int ReadHeader();

    static const unsigned long TLK_FILE_TYPE;

    static const char* TLK_FILE_VERSION;

    struct StringEntry
    {
        unsigned long m_nFlags;
        unsigned char m_resSound[16];
        unsigned long m_nVolumeVariance;
        unsigned long m_nPitchVariance;
        unsigned long m_nOffset;
        unsigned long m_nLength;
        float m_fSoundLength;
    };

    unsigned long m_nFileType;
    unsigned long m_nFileVersion;
    unsigned long m_nLanguageID;
    unsigned long m_nStringCount;
    unsigned long m_nStringEntriesOffset;
};

class CTlkTableToken
{
public:

    enum Type
    {
        GUI_STRING = 0, GENDER_STRING = 1, FULL_NAME = 2,
        FIRST_NAME = 3, LAST_NAME = 4, RACE_NAME = 5,
        RACE_NAME_LOWER = 6, SUBRACE_NAME = 7, CLASS_NAME = 8,
        CLASS_NAME_LOWER = 9, CLASS_LEVEL = 10, ALIGNMENT_NAME = 11,
        ALIGNMENT_NAME_LOWER = 12, ALIGNMENT_STRING = 14,
        YEAR = 15, HOUR = 16, MONTH = 17, TIME_OF_DAY = 18,
        PARSE_BEGIN = 19, PARSE_SKIP = 20, PARSE_EMPTY = 21,
        PARSE_END = 22, PLAYER_NAME = 23, CHARACTER = 24,
        INPUT_CONTROL = 25, MOUSE_BUTTON = 26
    };
    unsigned long m_nHash;
    CExoString m_sToken;
    int m_nType;
    unsigned long m_nStringRefs[4];
    unsigned long m_nTokenValue;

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

    CTlkTable(CIniParser& iniFile);
    virtual ~CTlkTable();
    int OpenFile(const CExoString& sFileName);
    CExoString GetSimpleString(unsigned int nStrRef, int bParseTokens, unsigned char nGender);
    void ClearCustomTokens();
    void SetCustomToken(int nToken, const CExoString& sValue);
    void SetEvade(int bEvade);
    void SetDevice(eInputDevice nDevice);
    int GetOverrideString(unsigned int nStrRef, CExoString& sString);
    void ParseStrInternal(CExoString& sText);
    void ResetCache();
    int FetchInternal(unsigned int nStrRef, STR_RES& strRes, int bParseTokens, int nFlags);
    int Fetch(unsigned int nStrRef, STR_RES& strRes, int bParseTokens, int nFlags, unsigned char nGender)
    {
        m_nCurGender = nGender;
        return FetchInternal(nStrRef, strRes, bParseTokens, nFlags);
    }

    void* m_pReserved04;
    void* m_pReserved08;
    unsigned char m_nCurGender;
    void* m_pCustomTokens;
    int m_nCustomTokenCount;
    int m_nReserved18;
    int m_nReserved1C;
    int m_nReserved20;
    CTlkFile* m_aFiles[2];
    unsigned short m_aFileFlags[2];
    unsigned short m_aFileLanguages[2];
    int m_nEvade;
    int m_nDevice;
    CExoString m_sFileName;
};

extern CTlkTable* g_pTlkTable;

#endif

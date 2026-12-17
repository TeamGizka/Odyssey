#ifndef _INIPARSER_H_
#define _INIPARSER_H_

///////////////////////////////////////////////////////////////////////////////
//  CIniParser
//
//  An .ini file held in memory: sections in brackets, "entry=value" lines.
///////////////////////////////////////////////////////////////////////////////

class CIniParser
{
public:
    CIniParser();
    ~CIniParser();

    char* LoadFile(const char* szFileName);
    char* LoadResource(const char* szResName, unsigned short nResType);
    int GetNextLine(char* szLine);
    char* GetLine(char* szLine);
    char* FindSection(const char* szSection, int bFromStart);
    char* FindEntry(char* szSection, char* szEntry, int bFromStart);
    int ReadIniEntryFromSection(char* szValue, char* szSection, char* szEntry, int nMaxLength);
    int ReadIniEntry(char* szValue, char* szFile, char* szSection, char* szEntry, int nMaxLength, int bFromStart);
    int GetNextSectionHeader(char* szHeader, char* szFrom, int nMaxLength, int bFromStart);
    int CountSectionHeaders(char* szFrom, int bFromStart);

    char* m_pBuffer;                        // +0
    char* m_pBufferEnd;                     // +4
    int m_bCarriageReturns;                 // +8, lines end in "\r\n"
};

#endif

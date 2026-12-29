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
    char* GetFirstLine();
    char* GetLine(char* szLine);
    char* GetNextLine(char* szLine);
    char* GetNextLineRaw(char* szLine);
    char* FindSection(const char* szSection, int bIgnoreCase);
    char* FindSectionLower(const char* szSection);
    char* FindEntry(char* szSection, char* szEntry, int bKeepCase);
    char* FindNextEntry(const char* szEntry);
    int ReadIniEntryFromSection(char* szValue, char* szSection, char* szEntry, int bKeepCase);
    int ReadIniEntry(char* szValue, char* szFile, char* szSection, char* szEntry, int bKeepCase, int bLoadFile);
    int GetNextSectionHeader(char* szHeader, char* szFile, int nStartLine, int bLoadFile);
    int CountSectionHeaders(char* szFile, int bLoadFile);
    int WriteIniEntry(char*, char*, char*, char*);

    char* m_pBuffer;                        // +0
    char* m_pBufferEnd;                     // +4
    int m_bNewLineOnly;                     // +8, lines end without a carriage return
};

#endif

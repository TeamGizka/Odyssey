#include "iniparser.h"
#include "exobase.h"
#include "exoresman.h"
#include <ctype.h>
#include <malloc.h>
#include <string.h>

#define INI_MAX_LINE_LENGTH    256
#define INI_MAX_ENTRY_LENGTH   1024
#define INI_COMMENT_CHARACTER  ';'
#define INI_SECTION_CHARACTER  '['
#define INI_VALUE_CHARACTER    '='

// PC 0x005A1A30
CIniParser::CIniParser()
{
    m_pBuffer = NULL;
}

// PC 0x0065BE70
CIniParser::~CIniParser()
{
    free(m_pBuffer);
}

// PC 0x0065BE80
char* CIniParser::LoadFile(const char* szFileName)
{
    CExoString sFileName;
    HANDLE hFile;

    if (g_pExoBase != NULL)
    {
        sFileName = g_pExoBase->GetExoAliasList()->ResolveFileName(szFileName, RESTYPE_INI, FALSE);
    }
    if (sFileName.IsEmpty())
    {
        hFile = CreateFile(szFileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    }
    else
    {
        hFile = CreateFile(sFileName.CStr(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    }

    if (hFile != INVALID_HANDLE_VALUE)
    {
        DWORD nSize = GetFileSize(hFile, NULL);

        if (nSize != INVALID_FILE_SIZE)
        {
            if (m_pBuffer != NULL)
            {
                free(m_pBuffer);
            }
            m_pBuffer = (char*)malloc(nSize + 1);
            if (m_pBuffer != NULL)
            {
                DWORD nBytesRead = 0;

                m_pBufferEnd = m_pBuffer + nSize + 1;
                BOOL bRead = ReadFile(hFile, m_pBuffer, nSize, &nBytesRead, NULL);

                if (hFile != INVALID_HANDLE_VALUE && (bRead == FALSE || nSize != nBytesRead))
                {
                    free(m_pBuffer);
                    m_pBuffer = NULL;
                }
                else
                {
                    m_pBuffer[nSize] = 0;
                    for (unsigned int nLast = nSize - 1; m_pBuffer[nLast] == '\n' || m_pBuffer[nLast] == '\r'; nLast--)
                    {
                        m_pBuffer[nLast] = 0;
                    }

                    char* pText = m_pBuffer;
                    char* pEnd = strstr(pText, "\r\n");

                    if (pEnd == NULL)
                    {
                        pEnd = strchr(pText, '\n');
                        m_bNewLineOnly = TRUE;
                    }
                    else
                    {
                        m_bNewLineOnly = FALSE;
                    }
                    while (pEnd != NULL)
                    {
                        if (pEnd != NULL)
                        {
                            *pEnd = 0;
                            pEnd++;
                        }
                        if (m_bNewLineOnly)
                        {
                            pEnd = strchr(pEnd, '\n');
                        }
                        else
                        {
                            pEnd = strstr(pEnd, "\r\n");
                        }
                    }
                }
            }
        }
        CloseHandle(hFile);
    }
    return m_pBuffer;
}

// PC 0x0065C070
char* CIniParser::LoadResource(const char* szResName, unsigned short nResType)
{
    CRes* pRes = new CRes;

    g_pExoResMan->SetResObject(CResRef(szResName), nResType, pRes);
    if (pRes->Demand() == NULL)
    {
        pRes->Release();
        if (g_pExoResMan->ReleaseResObject(pRes) == 0)
        {
            delete pRes;
            return NULL;
        }
    }

    unsigned int nSize = pRes->GetSize();

    if (m_pBuffer != NULL)
    {
        free(m_pBuffer);
    }
    m_pBuffer = (char*)malloc(nSize + 1);
    if (m_pBuffer != NULL)
    {
        m_pBufferEnd = m_pBuffer + nSize + 1;
        memcpy(m_pBuffer, pRes->GetData(), nSize);
        m_pBuffer[nSize] = 0;
        for (unsigned int nLast = nSize - 1; m_pBuffer[nLast] == '\n' || m_pBuffer[nLast] == '\r'; nLast--)
        {
            m_pBuffer[nLast] = 0;
        }

        char* pText = m_pBuffer;
        char* pEnd = strstr(pText, "\r\n");

        if (pEnd == NULL)
        {
            pEnd = strchr(pText, '\n');
            m_bNewLineOnly = TRUE;
        }
        else
        {
            m_bNewLineOnly = FALSE;
        }
        while (pEnd != NULL)
        {
            *pEnd = 0;
            pEnd++;
            if (m_bNewLineOnly)
            {
                pEnd = strchr(pEnd, '\n');
            }
            else
            {
                pEnd = strstr(pEnd, "\r\n");
            }
        }
    }
    pRes->Release();
    if (g_pExoResMan->ReleaseResObject(pRes) == 0)
    {
        delete pRes;
    }
    return m_pBuffer;
}

// PC 0x0065C260
char* CIniParser::GetNextLine(char* szLine)
{
    char* pLine = szLine;
    BOOL bFound = FALSE;

    while (!bFound && szLine != NULL)
    {
        while (pLine < m_pBufferEnd && isspace(*pLine))
        {
            pLine++;
        }
        if (pLine >= m_pBufferEnd)
        {
            return NULL;
        }
        if (*pLine != INI_COMMENT_CHARACTER)
        {
            bFound = TRUE;
        }
        else
        {
            while (pLine < m_pBufferEnd && *pLine != '\n')
            {
                pLine++;
            }
        }
    }
    return pLine;
}

char* CIniParser::GetNextLineRaw(char* szLine)
{
    if (m_bNewLineOnly)
    {
        szLine += strlen(szLine) + 1;
    }
    else
    {
        szLine += strlen(szLine) + 2;
    }
    if (szLine < m_pBufferEnd)
    {
        return GetNextLine(szLine);
    }
    return NULL;
}

// PC 0x0065C2D0
char* CIniParser::FindSection(const char* szSection, BOOL bIgnoreCase)
{
    char szLowerSection[INI_MAX_LINE_LENGTH];
    char szLowerLine[INI_MAX_LINE_LENGTH];
    const char* szFind = szSection;

    if (bIgnoreCase)
    {
        strncpy(szLowerSection, szSection, INI_MAX_LINE_LENGTH);
        szLowerSection[INI_MAX_LINE_LENGTH - 1] = 0;
        strlwr(szLowerSection);
        szFind = szLowerSection;
    }

    char* szLine = GetNextLine(m_pBuffer);
    BOOL bFound;

    do
    {
        if (szLine == NULL)
        {
            break;
        }
        strcpy(szLowerLine, szLine);
        strlwr(szLowerLine);
        bFound = szLowerLine[0] == INI_SECTION_CHARACTER && strstr(szLowerLine, szFind) != NULL;
        szLine = GetNextLineRaw(szLine);
    } while (!bFound);
    return szLine;
}

// PC 0x0065C3F0
char* CIniParser::FindEntry(char* szSection, char* szEntry, BOOL bKeepCase)
{
    static char sCaseEntry[INI_MAX_ENTRY_LENGTH];
    char* szLine = szSection;
    char* szCaseValue = sCaseEntry;

    strcpy(sCaseEntry, szLine);
    strlwr(szLine);

    char* pValue = strchr(szLine, INI_VALUE_CHARACTER);
    char* pEntry = strstr(szLine, szEntry);

    while (szLine != NULL && (pEntry == NULL || pEntry > pValue) && *szLine != INI_SECTION_CHARACTER)
    {
        szLine = GetNextLineRaw(szLine);
        if (szLine != NULL)
        {
            if (bKeepCase == TRUE)
            {
                strcpy(sCaseEntry, szLine);
            }
            strlwr(szLine);
            pValue = strchr(szLine, INI_VALUE_CHARACTER);
            pEntry = strstr(szLine, szEntry);
        }
    }

    if (szLine != NULL)
    {
        if (*szLine == INI_SECTION_CHARACTER)
        {
            szLine = NULL;
        }
        else if (bKeepCase == TRUE)
        {
            szCaseValue = strchr(sCaseEntry, INI_VALUE_CHARACTER);
            if (szCaseValue != NULL)
            {
                szCaseValue++;
                while (*szCaseValue == ' ')
                {
                    szCaseValue++;
                }
            }
        }
        else
        {
            szLine = strchr(szLine, INI_VALUE_CHARACTER);
            if (szLine != NULL)
            {
                szLine++;
                while (*szLine == ' ')
                {
                    szLine++;
                }
            }
        }
    }
    if (bKeepCase == TRUE)
    {
        return szCaseValue;
    }
    return szLine;
}

// PC 0x0065C550
int CIniParser::ReadIniEntryFromSection(char* szValue, char* szSection, char* szEntry, BOOL bKeepCase)
{
    int nResult = FALSE;

    *szValue = 0;
    if (m_pBuffer != NULL && szSection != NULL)
    {
        strlwr(szEntry);

        char* szFound = FindEntry(szSection, szEntry, bKeepCase);

        if (szFound != NULL)
        {
            strcpy(szValue, szFound);
            nResult = TRUE;
        }
    }
    return nResult;
}

// PC 0x0065C5B0
int CIniParser::ReadIniEntry(char* szValue, char* szFile, char* szSection, char* szEntry, BOOL bKeepCase, BOOL bLoadFile)
{
    int nResult = FALSE;

    if (bLoadFile)
    {
        LoadFile(szFile);
    }
    *szValue = 0;
    if (m_pBuffer != NULL)
    {
        strlwr(szSection);

        char* szFound = FindSection(szSection, FALSE);

        if (szFound != NULL)
        {
            strlwr(szEntry);
            szFound = FindEntry(szFound, szEntry, bKeepCase);
            if (szFound != NULL)
            {
                strcpy(szValue, szFound);
                nResult = TRUE;
            }
        }
    }
    if (bLoadFile)
    {
        free(m_pBuffer);
        m_pBuffer = NULL;
    }
    return nResult;
}

// PC 0x0065C650
int CIniParser::GetNextSectionHeader(char* szHeader, char* szFile, int nStartLine, BOOL bLoadFile)
{
    int nLine = 0;

    if (bLoadFile)
    {
        LoadFile(szFile);
    }
    if (m_pBuffer != NULL)
    {
        char* szLine = GetNextLine(m_pBuffer);

        for (int i = 0; szLine != NULL && i < nStartLine; i++)
        {
            szLine = GetNextLineRaw(szLine);
            nLine++;
        }
        while (szLine != NULL)
        {
            if (*szLine == INI_SECTION_CHARACTER)
            {
                memset(szHeader, 0, INI_MAX_LINE_LENGTH);
                strncpy(szHeader, szLine + 1, strlen(szLine) - 2);
                if (bLoadFile)
                {
                    free(m_pBuffer);
                    m_pBuffer = NULL;
                }
                return nLine + 1;
            }
            szLine = GetNextLineRaw(szLine);
            nLine++;
        }
        if (bLoadFile)
        {
            free(m_pBuffer);
            m_pBuffer = NULL;
        }
        *szHeader = 0;
        return nLine;
    }
    *szHeader = 0;
    return 0;
}

// PC 0x0065C7D0
int CIniParser::CountSectionHeaders(char* szFile, BOOL bLoadFile)
{
    int nSections = 0;

    if (bLoadFile)
    {
        LoadFile(szFile);
    }
    if (m_pBuffer != NULL)
    {
        char* szLine = GetNextLine(m_pBuffer);

        while (szLine != NULL)
        {
            if (*szLine == INI_SECTION_CHARACTER)
            {
                nSections++;
            }
            szLine = GetNextLineRaw(szLine);
        }
        if (bLoadFile)
        {
            free(m_pBuffer);
            m_pBuffer = NULL;
        }
        return nSections;
    }
    return 0;
}

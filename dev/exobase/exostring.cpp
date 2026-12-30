#include "exobase.h"
#include "exotlktable.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

char* CExoStringFormatBuffer = NULL;
int CExoStringFormatBufferSize = 0;
int CExoString::m_nNumUsedChars = 0;
int CExoString::m_nNumUsedExoStrings = 0;
int CExoString::m_nNextUnusedExoStringIndex = -1;
int CExoString::m_nDynamicFlag = 0;
int CExoString::m_nNumAllocs = 0;
int CExoString::m_nNumFrees = 0;
int CExoString::m_nNumNews = 0;
int CExoString::m_nNumDeletes = 0;
CRITICAL_SECTION CExoString::ExoStringCriticalSection;
char* const CExoString::cm_szEmptyString = "";
BOOL bCriticalSectionInitialized = FALSE;

// The use of the string storage in one line of text
char* CExoString::PrintInfo()
{
    static char sInfo[256];
    sprintf(sInfo, "DanH: %d/%d - +:%d  -:%d - +%d  -%d", m_nNumUsedChars, EXOSTRING_MAX_USED_CHARS, m_nNumAllocs, m_nNumFrees, m_nNumNews, m_nNumDeletes);
    return sInfo;
}

// The strings need no setup on the PC
void CExoString::InitExoString()
{
}

///////////////////////////////////////////////////////////////////////////////
// CExoString::CExoString
///////////////////////////////////////////////////////////////////////////////
// PC 0x00653480
CExoString::CExoString()
{
    m_sString = NULL;
    m_nBufferLength = 0;
    m_nExoStringIndex = GetNewExoStringIndex();
}

// The overloads of one parameter are kept in the order of their decorated names.
// PC 0x006534B0
CExoString::CExoString(const char* szString)
{
    m_sString = NULL;
    m_nBufferLength = 0;
    m_nExoStringIndex = GetNewExoStringIndex();

    if (szString != NULL)
    {
        int nLength = strlen(szString);
        if (nLength > 0)
        {
            int nSize = nLength + 1;
            if (EXOSTRING_MAX_USED_CHARS - m_nNumUsedChars >= nSize)
            {
                m_nBufferLength = nSize;
                m_sString = new char[nSize];
                if (m_sString != NULL)
                {
                    memcpy(m_sString, szString, m_nBufferLength);
                }
            }
        }
    }
}

// PC 0x00653540
CExoString::CExoString(const CExoString& sString)
{
    m_sString = NULL;
    m_nBufferLength = 0;
    m_nExoStringIndex = GetNewExoStringIndex();

    if (sString.m_sString == NULL)
    {
        return;
    }

    int nLength = strlen(sString.m_sString);
    if (nLength > 0)
    {
        int nSize = nLength + 1;
        if (EXOSTRING_MAX_USED_CHARS - m_nNumUsedChars >= nSize)
        {
            m_nBufferLength = nSize;
            m_sString = new char[nSize];
            memcpy(m_sString, sString.m_sString, m_nBufferLength);
        }
    }
}

// PC 0x006535D0
CExoString::CExoString(const char* szString, int nLength)
{
    m_nExoStringIndex = GetNewExoStringIndex();

    if (szString != NULL && nLength > 0 &&
        EXOSTRING_MAX_USED_CHARS - m_nNumUsedChars >= nLength + 1)
    {
        m_nBufferLength = nLength + 1;
        m_sString = new char[nLength + 1];
        strncpy(m_sString, szString, nLength);
        m_sString[nLength] = 0;
    }
    else
    {
        m_sString = NULL;
        m_nBufferLength = 0;
    }
}

// PC 0x00653650
CExoString::CExoString(int nValue)
{
    char szBuffer[36];

    m_nExoStringIndex = GetNewExoStringIndex();

    m_nBufferLength = sprintf(szBuffer, "%i", nValue) + 1;
    if (EXOSTRING_MAX_USED_CHARS - m_nNumUsedChars >= (int)m_nBufferLength)
    {
        m_sString = new char[m_nBufferLength];
        memcpy(m_sString, szBuffer, m_nBufferLength);
    }
    else
    {
        m_nBufferLength = 0;
        m_sString = NULL;
    }
}

CExoString::CExoString(float fValue, int nDecimals)
{
    char szBuffer[33];

    m_nExoStringIndex = GetNewExoStringIndex();

    m_nBufferLength = sprintf(szBuffer, "%f", fValue) + 1;
    if (EXOSTRING_MAX_USED_CHARS - m_nNumUsedChars >= (int)m_nBufferLength)
    {
        m_sString = new char[m_nBufferLength];
        memcpy(m_sString, szBuffer, m_nBufferLength);
    }
    else
    {
        m_nBufferLength = 0;
        m_sString = NULL;
    }
}

// PC 0x005A1A50
CExoString::~CExoString()
{
    if (m_sString != NULL)
    {
        delete[] m_sString;
    }
}

///////////////////////////////////////////////////////////////////////////////
// CExoString::operator=
///////////////////////////////////////////////////////////////////////////////
// PC 0x00653700
CExoString& CExoString::operator=(const CExoString& sString)
{
    if (this == &sString)
    {
        return *this;
    }

    unsigned int nLength = 0;
    if (sString.m_sString != NULL)
    {
        nLength = strlen(sString.m_sString);
    }

    if (m_sString != NULL && (nLength == 0 || nLength + 1 > m_nBufferLength))
    {
        delete[] m_sString;
        m_nBufferLength = 0;
        m_sString = NULL;
    }

    if (nLength > 0)
    {
        if (m_sString == NULL)
        {
            m_nBufferLength = nLength + 1;
            m_sString = new char[nLength + 1];
        }
        strcpy(m_sString, sString.m_sString);
    }
    else
    {
        if (m_sString != NULL)
        {
            delete[] m_sString;
            m_sString = NULL;
            m_nBufferLength = 0;
        }
    }
    return *this;
}

// PC 0x006537B0
CExoString& CExoString::operator=(const char* szString)
{
    unsigned int nLength = 0;
    if (szString != NULL)
    {
        nLength = strlen(szString);
    }

    if (m_sString != NULL && (szString == NULL || nLength + 1 > m_nBufferLength))
    {
        delete[] m_sString;
        m_nBufferLength = 0;
        m_sString = NULL;
    }

    if (szString != NULL && nLength > 0)
    {
        if (m_sString == NULL)
        {
            m_nBufferLength = nLength + 1;
            m_sString = new char[nLength + 1];
        }
        strcpy(m_sString, szString);
    }
    else
    {
        if (m_sString != NULL)
        {
            delete[] m_sString;
            m_sString = NULL;
            m_nBufferLength = 0;
        }
    }
    return *this;
}

///////////////////////////////////////////////////////////////////////////////
// CExoString comparisons
///////////////////////////////////////////////////////////////////////////////
// PC 0x00653860
BOOL CExoString::operator==(const CExoString& sString) const
{
    if (m_sString != NULL && sString.m_sString != NULL)
    {
        return strcmp(m_sString, sString.m_sString) == 0;
    }
    if (m_sString == NULL && sString.m_sString == NULL)
    {
        return TRUE;
    }
    if (m_sString != NULL && m_sString[0] == 0)
    {
        return TRUE;
    }
    if (sString.m_sString != NULL && sString.m_sString[0] == 0)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x006538E0
BOOL CExoString::operator==(const char* szString) const
{
    if (m_sString != NULL && szString != NULL)
    {
        return strcmp(m_sString, szString) == 0;
    }
    if (m_sString == NULL && szString == NULL)
    {
        return TRUE;
    }
    if (m_sString != NULL && m_sString[0] == 0)
    {
        return TRUE;
    }
    if (szString != NULL && szString[0] == 0)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00653960
BOOL CExoString::operator!=(const CExoString& sString) const
{
    if (m_sString != NULL && sString.m_sString != NULL)
    {
        return strcmp(m_sString, sString.m_sString) != 0;
    }
    if (m_sString != NULL && m_sString[0] != 0)
    {
        return TRUE;
    }
    if (sString.m_sString != NULL && sString.m_sString[0] != 0)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x006539E0
BOOL CExoString::operator!=(const char* szString) const
{
    if (m_sString != NULL)
    {
        if (szString != NULL)
        {
            return strcmp(m_sString, szString) != 0;
        }
        if (m_sString[0] == 0)
        {
            return FALSE;
        }
    }
    else
    {
        if (szString == NULL || szString[0] == 0)
        {
            return FALSE;
        }
    }
    return TRUE;
}

// PC 0x00653A60
BOOL CExoString::operator<(const CExoString& sString) const
{
    if (m_sString != NULL && sString.m_sString != NULL)
    {
        return strcmp(m_sString, sString.m_sString) < 0;
    }
    if (sString.m_sString != NULL && sString.m_sString[0] != 0)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00653AD0
BOOL CExoString::operator>(const CExoString& sString) const
{
    if (m_sString != NULL && sString.m_sString != NULL)
    {
        return strcmp(m_sString, sString.m_sString) > 0;
    }
    if (m_sString != NULL && m_sString[0] != 0)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00653B40
BOOL CExoString::operator>(const char* szString) const
{
    if (m_sString != NULL && szString != NULL)
    {
        return strcmp(m_sString, szString) > 0;
    }
    if (m_sString != NULL && m_sString[0] != 0)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00653BB0
BOOL CExoString::operator>=(const CExoString& sString) const
{
    if (m_sString != NULL && sString.m_sString != NULL)
    {
        return strcmp(m_sString, sString.m_sString) >= 0;
    }
    if ((m_sString != NULL || sString.m_sString != NULL) &&
        (sString.m_sString == NULL || sString.m_sString[0] != 0) &&
        m_sString == NULL)
    {
        return FALSE;
    }
    return TRUE;
}

BOOL CExoString::operator>=(const char* szString) const
{
    if (m_sString != NULL && szString != NULL)
    {
        return strcmp(m_sString, szString) >= 0;
    }
    if ((m_sString != NULL || szString != NULL) &&
        (szString == NULL || szString[0] != 0) &&
        m_sString == NULL)
    {
        return FALSE;
    }
    return TRUE;
}

// PC 0x00653C30
char CExoString::operator[](int nIndex) const
{
    if (nIndex >= 0 && m_sString != NULL && strlen(m_sString) > nIndex)
    {
        return m_sString[nIndex];
    }
    return 0;
}

///////////////////////////////////////////////////////////////////////////////
// CExoString::operator+
///////////////////////////////////////////////////////////////////////////////
// PC 0x00653C70
CExoString CExoString::operator+(const CExoString& sString) const
{
    CExoString sNew;
    int nOtherLength = sString.m_sString != NULL ? strlen(sString.m_sString) : 0;
    int nLength = m_sString != NULL ? strlen(m_sString) : 0;

    if (nOtherLength == 0)
    {
        if (nLength == 0)
        {
            return sNew;
        }
        sNew.m_nBufferLength = nLength + 1;
        sNew.m_sString = new char[sNew.m_nBufferLength];
        strcpy(sNew.m_sString, m_sString);
        return sNew;
    }

    if (nLength == 0)
    {
        sNew.m_nBufferLength = nOtherLength + 1;
        sNew.m_sString = new char[sNew.m_nBufferLength];
        strcpy(sNew.m_sString, sString.m_sString);
        return sNew;
    }

    sNew.m_nBufferLength = nLength + nOtherLength + 1;
    sNew.m_sString = new char[sNew.m_nBufferLength];
    strcpy(sNew.m_sString, m_sString);
    strcat(sNew.m_sString, sString.m_sString);
    return sNew;
}

// PC 0x00653E60
CExoString& CExoString::operator+=(const CExoString& sString)
{
    *this = *this + sString;
    return *this;
}

///////////////////////////////////////////////////////////////////////////////
// CExoString conversions
///////////////////////////////////////////////////////////////////////////////
// PC 0x00653ED0
int CExoString::AsINT() const
{
    if (m_sString != NULL)
    {
        return atoi(m_sString);
    }
    return 0;
}

// PC 0x00653EF0
float CExoString::AsFLOAT() const
{
    if (m_sString != NULL)
    {
        return atof(m_sString);
    }
    return 0.0f;
}

// PC 0x00653F10
char* CExoString::CStr() const
{
    if (m_sString == NULL)
    {
        return cm_szEmptyString;
    }
    return m_sString;
}

///////////////////////////////////////////////////////////////////////////////
// CExoString::Find
///////////////////////////////////////////////////////////////////////////////
// PC 0x00653F20
int CExoString::Find(const CExoString& sString) const
{
    if (m_sString != NULL && sString.m_sString != NULL)
    {
        char* szFound = strstr(m_sString, sString.m_sString);
        if (szFound != NULL)
        {
            return szFound - m_sString;
        }
    }
    return -1;
}

// PC 0x00653F50
int CExoString::Find(char cChar) const
{
    if (m_sString != NULL)
    {
        for (int i = 0; m_sString[i] != 0; i++)
        {
            if (m_sString[i] == cChar)
            {
                return i;
            }
        }
    }
    return -1;
}

// PC 0x00653F80
int CExoString::FindReverse(char cChar) const
{
    char* szPos = m_sString;
    if (szPos == NULL)
    {
        return -1;
    }

    int nPosition = 0;
    int nFound = -1;
    while (*szPos != 0)
    {
        if (*szPos == cChar)
        {
            nFound = nPosition;
        }
        nPosition++;
        szPos++;
    }
    return nFound;
}

int CExoString::FindNot(char cChar) const
{
    if (m_sString != NULL)
    {
        for (int i = 0; m_sString[i] != 0; i++)
        {
            if (m_sString[i] != cChar)
            {
                return i;
            }
        }
    }
    return -1;
}

///////////////////////////////////////////////////////////////////////////////
// CExoString::Format
///////////////////////////////////////////////////////////////////////////////
// PC 0x00653FC0
void CExoString::Format(char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);

    char* szBuffer = NULL;
    int nBufferSize = 0;
    int nLength;
    do
    {
        if (szBuffer != NULL)
        {
            delete[] szBuffer;
        }
        nBufferSize += 256;
        szBuffer = new char[nBufferSize];
        nLength = _vsnprintf(szBuffer, nBufferSize - 1, szFormat, args);
    } while (nLength < 0);

    if (m_sString != NULL && nLength + 1 > m_nBufferLength)
    {
        delete[] m_sString;
        m_nBufferLength = 0;
        m_sString = NULL;
    }
    if (m_sString == NULL)
    {
        m_nBufferLength = nLength + 1;
        m_sString = new char[nLength + 1];
    }
    memcpy(m_sString, szBuffer, nLength);
    m_sString[nLength] = 0;

    if (szBuffer != NULL)
    {
        delete[] szBuffer;
    }
}

// PC 0x00654070
void CExoString::DummyFormat(char* szFormat, ...)
{
    if (m_sString != NULL)
    {
        delete[] m_sString;
        m_nBufferLength = 0;
        m_sString = NULL;
    }
}

// PC 0x006540A0
int CExoString::GetLength() const
{
    if (m_sString != NULL)
    {
        return strlen(m_sString);
    }
    return 0;
}

///////////////////////////////////////////////////////////////////////////////
// CExoString::Insert
///////////////////////////////////////////////////////////////////////////////
// PC 0x006540C0
void CExoString::Insert(const CExoString& sString, int nPosition)
{
    if (sString.m_sString == NULL)
    {
        return;
    }

    int nLength = strlen(sString.m_sString);
    unsigned int nMyLength = GetLength();
    if (nLength != 0 && nPosition >= 0 && nMyLength > nPosition)
    {
        char* szNew = new char[nMyLength + nLength + 1];
        szNew[0] = 0;
        char* szOld = m_sString;
        m_sString = szNew;
        if (szOld != NULL)
        {
            strncpy(m_sString, szOld, nPosition);
        }
        m_sString[nPosition] = 0;
        strcat(m_sString, sString.m_sString);
        strcat(m_sString, szOld + nLength + nPosition);
        if (szOld != NULL)
        {
            delete[] szOld;
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
// CExoString substrings
///////////////////////////////////////////////////////////////////////////////
// PC 0x006541E0
CExoString CExoString::Left(int nCount) const
{
    CExoString sNew;
    if (m_sString == NULL)
    {
        return sNew;
    }

    int nLength = strlen(m_sString);
    if (nCount < 0)
    {
        return sNew;
    }
    if (nLength == 0)
    {
        return sNew;
    }
    unsigned int nCopyLength = nCount;
    if (nCopyLength > (unsigned int)nLength)
    {
        nCopyLength = nLength;
    }
    sNew.m_nBufferLength = nCopyLength + 1;
    sNew.m_sString = new char[nCopyLength + 1];
    memcpy(sNew.m_sString, m_sString, nCopyLength);
    sNew.m_sString[nCopyLength] = 0;
    return sNew;
}

// PC 0x00654320
CExoString CExoString::LowerCase() const
{
    CExoString sNew;
    if (m_sString == NULL)
    {
        return sNew;
    }

    sNew.m_nBufferLength = strlen(m_sString) + 1;
    sNew.m_sString = new char[sNew.m_nBufferLength];
    memcpy(sNew.m_sString, m_sString, sNew.m_nBufferLength);
    _strlwr(sNew.m_sString);
    return sNew;
}

// PC 0x00654410
CExoString CExoString::Right(int nCount) const
{
    CExoString sNew;
    if (m_sString == NULL)
    {
        return sNew;
    }

    int nLength = strlen(m_sString);
    if (nCount < 0)
    {
        return sNew;
    }
    if (nLength == 0)
    {
        return sNew;
    }
    unsigned int nCopyLength = nCount;
    if (nCopyLength > (unsigned int)nLength)
    {
        nCopyLength = nLength;
    }
    sNew.m_nBufferLength = nCopyLength + 1;
    sNew.m_sString = new char[nCopyLength + 1];
    memcpy(sNew.m_sString, m_sString + (nLength - nCopyLength), nCopyLength);
    sNew.m_sString[nCopyLength] = 0;
    return sNew;
}

// PC 0x00654550
CExoString CExoString::SubString(int nStart, int nCount) const
{
    CExoString sNew;
    if (m_sString == NULL)
    {
        return sNew;
    }

    unsigned int nLength = strlen(m_sString);
    if (nStart < 0 || nStart >= nLength)
    {
        return sNew;
    }
    if (nCount < 0)
    {
        nCount = nLength - nStart;
    }
    if (nStart + nCount > nLength)
    {
        nCount = nLength - nStart;
    }
    sNew.m_nBufferLength = nCount + 1;
    sNew.m_sString = new char[nCount + 1];
    memcpy(sNew.m_sString, m_sString + nStart, nCount);
    sNew.m_sString[nCount] = 0;
    return sNew;
}

// PC 0x00654690
CExoString CExoString::UpperCase() const
{
    CExoString sNew;
    if (m_sString == NULL)
    {
        return sNew;
    }

    sNew.m_nBufferLength = strlen(m_sString) + 1;
    sNew.m_sString = new char[sNew.m_nBufferLength];
    memcpy(sNew.m_sString, m_sString, sNew.m_nBufferLength);
    _strupr(sNew.m_sString);
    return sNew;
}

///////////////////////////////////////////////////////////////////////////////
// CExoString::CompareNoCase
///////////////////////////////////////////////////////////////////////////////
// PC 0x00654780
BOOL CExoString::CompareNoCase(const CExoString& sString) const
{
    if (sString.m_sString == NULL && m_sString == NULL)
    {
        return TRUE;
    }
    if (sString.m_sString == NULL || m_sString == NULL)
    {
        return FALSE;
    }
    return stricmp(sString.CStr(), m_sString) == 0;
}

// PC 0x006547C0
BOOL CExoString::ComparePrefixNoCase(const CExoString& sString, int nSize) const
{
    if (sString.m_sString == NULL && m_sString == NULL)
    {
        return TRUE;
    }
    if (sString.m_sString == NULL || m_sString == NULL)
    {
        return FALSE;
    }
    return strnicmp(sString.CStr(), m_sString, nSize) == 0;
}

BOOL CExoLocString::operator==(const CExoLocString& lsString) const
{
    if (m_dwStringRef == lsString.m_dwStringRef)
    {
        if (m_dwStringRef != STRREF_INVALID)
        {
            return TRUE;
        }
        return m_sString == lsString.m_sString;
    }

    CExoString sThis;
    CExoString sOther;
    if (m_dwStringRef == STRREF_INVALID)
    {
        sThis = m_sString;
    }
    else
    {
        sThis = g_pExoBase->GetTlkTable()->GetSimpleString(m_dwStringRef, m_nTlkFlags, 0);
    }
    if (lsString.m_dwStringRef == STRREF_INVALID)
    {
        sOther = lsString.m_sString;
    }
    else
    {
        sOther = g_pExoBase->GetTlkTable()->GetSimpleString(lsString.m_dwStringRef, lsString.m_nTlkFlags, 0);
    }
    return sThis == sOther;
}

///////////////////////////////////////////////////////////////////////////////
// CExoLocString
///////////////////////////////////////////////////////////////////////////////
// PC 0x00654810
BOOL CExoLocString::QuickCompare(const CExoLocString& lsString) const
{
    if (m_dwStringRef == lsString.m_dwStringRef)
    {
        if (m_dwStringRef != STRREF_INVALID)
        {
            return TRUE;
        }
        return m_sString == lsString.m_sString;
    }
    return FALSE;
}

// PC 0x00654960
CExoString CExoLocString::GetString(unsigned char nGender) const
{
    if (m_dwStringRef != STRREF_INVALID)
    {
        STR_RES strRes;
        CTlkTable* pTlkTable = g_pExoBase->GetTlkTable();
        pTlkTable->Fetch(m_dwStringRef, strRes, nGender, TRUE, m_nTlkFlags);

        return strRes.m_sString;
    }
    return m_sString;
}

// PC 0x00654840
CExoString CExoLocString::GetSound(unsigned char nGender) const
{
    CExoString sSound;
    if (m_dwStringRef != STRREF_INVALID)
    {
        STR_RES strRes;
        g_pExoBase->GetTlkTable()->Fetch(m_dwStringRef, strRes, nGender, FALSE, m_nTlkFlags);
        if (strRes.m_nSound != -1)
        {
            sSound.Format("%06d", strRes.m_nSound);
        }
    }
    return sSound;
}

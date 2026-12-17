#include <windows.h>
#include <ctype.h>
#include <string.h>
#include "ResName.h"

// PC 0x00A29E50
CResRef::CResRef()
{
    memset(m_resRef, 0, sizeof(m_resRef));
}

// PC 0x00A29E70
CResRef::CResRef(const void* pData, unsigned char nLength)
{
    if (pData != NULL)
    {
        if (nLength >= RESREF_LENGTH)
        {
            nLength = RESREF_LENGTH;
        }
        unsigned char nPadding = RESREF_LENGTH - nLength;
        memset(m_resRef + RESREF_LENGTH - nPadding, 0, nPadding);
        memcpy(m_resRef, pData, RESREF_LENGTH - nPadding);
    }
    else
    {
        memset(m_resRef, 0, sizeof(m_resRef));
    }
}

// PC 0x00A29EE0
void CResRef::GetString(ECBase::ECString& sValue) const
{
    char szResRef[RESREF_LENGTH + 1];
    memcpy(szResRef, m_resRef, RESREF_LENGTH);
    szResRef[RESREF_LENGTH] = '\0';
    sValue.FromAnsi(szResRef);
}

// PC 0x00A29F30
char* CResRef::GetResRef()
{
    return m_resRef;
}

// PC 0x00A29F40
char* CResRef::GetResRefStr() const
{
    memcpy(m_resRefLowerCase, m_resRef, RESREF_LENGTH);
    m_resRefLowerCase[RESREF_LENGTH] = '\0';
    return m_resRefLowerCase;
}

// PC 0x00A29F60
BOOL CResRef::IsValid() const
{
    return m_resRef[0] != '\0';
}

// PC 0x00A29F70
unsigned char CResRef::GetLength() const
{
    unsigned char nLength;
    for (nLength = 0; nLength < RESREF_LENGTH; nLength++)
    {
        if (m_resRef[nLength] == '\0')
        {
            break;
        }
    }
    return nLength;
}

// PC 0x00A29F90
BOOL CResRef::operator!=(const char* pName) const
{
    for (unsigned int nIndex = 0; nIndex < RESREF_LENGTH; nIndex++)
    {
        int nChar = tolower(pName[nIndex]);
        if (nChar != tolower((unsigned char)m_resRef[nIndex]))
        {
            return TRUE;
        }
        if (nChar == '\0')
        {
            break;
        }
    }
    return FALSE;
}

// PC 0x00A29FE0
BOOL CResRef::operator==(const CResRef& cResRef) const
{
    return memcmp(cResRef.m_resRef, m_resRef, RESREF_LENGTH) == 0;
}

// PC 0x00A2A090
CResRef CResRef::operator=(const CResRef& cResRef)
{
    for (int nIndex = 0; nIndex < RESREF_LENGTH; nIndex++)
    {
        m_resRef[nIndex] = (char)tolower((unsigned char)cResRef.m_resRef[nIndex]);
    }
    return *this;
}

// PC 0x00A2A0D0
CResRef CResRef::operator=(const char* pName)
{
    memset(m_resRef, 0, sizeof(m_resRef));
    if (pName != NULL)
    {
        for (unsigned int nIndex = 0; nIndex < RESREF_LENGTH; nIndex++)
        {
            char cChar = pName[nIndex];
            if (cChar == '\0')
            {
                break;
            }
            m_resRef[nIndex] = (char)tolower(cChar);
        }
    }
    return *this;
}

// PC 0x00A2A140
CResRef CResRef::operator=(const wchar_t* pName)
{
    memset(m_resRef, 0, sizeof(m_resRef));
    if (pName != NULL)
    {
        unsigned int nLength = wcslen(pName);
        for (unsigned int nIndex = 0; nIndex < RESREF_LENGTH && nIndex < nLength; nIndex++)
        {
            m_resRef[nIndex] = (char)tolower((char)pName[nIndex]);
        }
    }
    return *this;
}

// PC 0x00A2A1C0
CResRef::CResRef(const char* pName)
{
    *this = pName;
}

// PC 0x00A2A1E0
CResRef::CResRef(const wchar_t* pName)
{
    *this = pName;
}

// PC 0x00A2A200
BOOL CResRef::operator!=(const CResRef& cResRef) const
{
    return !(*this == cResRef);
}

// PC 0x00A2A220
CResRef CResRef::operator=(const ECBase::ECString& sName)
{
    unsigned int nLength = sName.size();
    memset(m_resRef, 0, sizeof(m_resRef));
    if (nLength > 0)
    {
        for (unsigned int nIndex = 0; nIndex < min((unsigned int)RESREF_LENGTH, nLength); nIndex++)
        {
            m_resRef[nIndex] = (char)tolower((char)sName.GetAt(nIndex));
        }
    }
    return *this;
}

// PC 0x00A2A2B0
CResRef::CResRef(const ECBase::ECString& sName)
{
    *this = sName;
}

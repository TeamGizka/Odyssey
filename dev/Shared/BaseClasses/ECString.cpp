#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <wchar.h>
#include <wctype.h>
#include <istream>
#include <ostream>

#include "ECString.h"
#include "CRC.h"
#include "ECDynArray.h"

namespace ECBase
{

static wchar_t s_szEmptyString[1];

const ECString ECString::s_sEmptyString;

// PC 0x004C0350
bool CompareCharactersNoCase(const wchar_t* a_szFirst, const wchar_t* a_szSecond, unsigned int a_nCount)
{
    for (unsigned int i = 0; i < a_nCount; i++)
    {
        wchar_t cFirst = a_szFirst[i];
        wchar_t cSecond = a_szSecond[i];
        if (cFirst != cSecond)
        {
            if (cFirst >= L'A' && cFirst <= L'Z')
            {
                cFirst += 32;
            }
            if (cSecond >= L'A' && cSecond <= L'Z')
            {
                cSecond += 32;
            }
            if (cFirst != cSecond)
            {
                return false;
            }
        }
    }
    return true;
}

// PC 0x004C0D90
ECString::ECString()
{
}

// PC 0x004C0DB0
ECString::~ECString()
{
}

// PC 0x004C2480
ECString::ECString(const wchar_t* a_szString)
{
    const wchar_t* szString = a_szString;
    if (szString == NULL)
    {
        szString = s_szEmptyString;
    }
    assign(szString, wcslen(szString));
}

// PC 0x004C4140
ECString::ECString(const char* a_szString)
{
    if (a_szString != NULL && a_szString[0] != 0)
    {
        std::string sString(a_szString);
        assign(sString.begin(), sString.end());
    }
}

// PC 0x004C2510
ECString::ECString(const ECString& a_sString)
    : std::wstring(a_sString)
{
}

// PC 0x004C2540
ECString::ECString(const wchar_t* a_szString, unsigned int a_nLength)
{
    if (a_szString == NULL)
    {
        a_szString = s_szEmptyString;
    }
    unsigned int nLength = a_nLength;
    for (unsigned int i = 0; i < a_nLength; i++)
    {
        if (a_szString[i] == 0)
        {
            nLength = i;
            break;
        }
    }
    assign(a_szString, nLength);
}

// PC 0x004C42B0
ECString::ECString(const char* a_szString, unsigned int a_nLength)
{
    if (a_szString != NULL && a_szString[0] != 0)
    {
        unsigned int nLength = a_nLength;
        for (unsigned int i = 0; i < a_nLength; i++)
        {
            if (a_szString[i] == 0)
            {
                nLength = i;
                break;
            }
        }
        std::string sString(a_szString, nLength);
        assign(sString.begin(), sString.end());
    }
}

// PC 0x004C2770
ECString::ECString(int a_nValue, const wchar_t* a_szFormat)
{
    wchar_t szBuffer[32];
    if (a_szFormat != NULL)
    {
        swprintf(szBuffer, 31, a_szFormat, a_nValue);
    }
    else
    {
        swprintf(szBuffer, 31, L"%ld", a_nValue);
    }
    assign(szBuffer, wcslen(szBuffer));
}

// PC 0x004C2840
ECString::ECString(unsigned int a_nValue, const wchar_t* a_szFormat)
{
    wchar_t szBuffer[32];
    if (a_szFormat != NULL)
    {
        swprintf(szBuffer, 31, a_szFormat, a_nValue);
    }
    else
    {
        swprintf(szBuffer, 31, L"%lu", a_nValue);
    }
    assign(szBuffer, wcslen(szBuffer));
}

// PC 0x004C2910
ECString::ECString(float a_fValue, const wchar_t* a_szFormat)
{
    wchar_t szBuffer[32];
    if (a_szFormat != NULL)
    {
        swprintf(szBuffer, 31, a_szFormat, (double)a_fValue);
    }
    else
    {
        swprintf(szBuffer, 31, L"%f", (double)a_fValue);
    }
    assign(szBuffer, wcslen(szBuffer));
}

// PC 0x004C29E0
ECString::ECString(double a_dValue, const wchar_t* a_szFormat)
{
    wchar_t szBuffer[32];
    if (a_szFormat != NULL)
    {
        swprintf(szBuffer, 31, a_szFormat, a_dValue);
    }
    else
    {
        swprintf(szBuffer, 31, L"%f", a_dValue);
    }
    assign(szBuffer, wcslen(szBuffer));
}

// PC 0x004C2AB0
ECString& ECString::operator=(const ECString& a_sString)
{
    assign(a_sString);
    return *this;
}

// PC 0x004C2AD0
ECString& ECString::operator=(const wchar_t* a_szString)
{
    const wchar_t* szString = a_szString;
    if (szString == NULL)
    {
        szString = s_szEmptyString;
    }
    assign(szString, wcslen(szString));
    return *this;
}

// PC 0x004C2B10
ECString& ECString::operator=(int a_nValue)
{
    wchar_t szBuffer[32];
    swprintf(szBuffer, 31, L"%ld", a_nValue);
    assign(szBuffer, wcslen(szBuffer));
    return *this;
}

// PC 0x004C2B80
ECString& ECString::operator=(float a_fValue)
{
    wchar_t szBuffer[32];
    swprintf(szBuffer, 31, L"%f", (double)a_fValue);
    assign(szBuffer, wcslen(szBuffer));
    return *this;
}

// PC 0x004C4430
void ECString::FromAnsi(const char* a_szString)
{
    if (a_szString == NULL || a_szString[0] == 0)
    {
        erase();
        return;
    }
    std::string sString(a_szString);
    assign(sString.begin(), sString.end());
}

// PC 0x004C2BF0
void ECString::FromUTF8(const char* a_szString)
{
    erase();
    if (a_szString != NULL && a_szString[0] != 0)
    {
        int nLength = (int)strlen(a_szString);
        if (nLength > 0)
        {
            int nWideLength = MultiByteToWideChar(CP_UTF8, 0, a_szString, nLength, NULL, 0);
            if (nWideLength > 0)
            {
                wchar_t* pBuffer = new wchar_t[nWideLength + 1];
                if (pBuffer != NULL)
                {
                    wmemset(pBuffer, 0, nWideLength + 1);
                    if (MultiByteToWideChar(CP_UTF8, 0, a_szString, nLength, pBuffer, nWideLength) > 0)
                    {
                        assign(pBuffer);
                    }
                    delete[] pBuffer;
                }
            }
        }
    }
}

// PC 0x004C2CC0
std::string ECString::ToUTF8() const
{
    std::string sResult;
    sResult.erase();
    if (c_str()[0] != 0)
    {
        int nLength = (int)size();
        if (nLength > 0)
        {
            int nUTF8Length = WideCharToMultiByte(CP_UTF8, 0, c_str(), nLength, NULL, 0, NULL, NULL);
            if (nUTF8Length > 0)
            {
                char* pBuffer = new char[nUTF8Length + 1];
                if (pBuffer != NULL)
                {
                    memset(pBuffer, 0, nUTF8Length + 1);
                    if (WideCharToMultiByte(CP_UTF8, 0, c_str(), nLength, pBuffer, nUTF8Length, NULL, NULL) > 0)
                    {
                        sResult.assign(pBuffer);
                    }
                    delete[] pBuffer;
                }
            }
        }
    }
    return sResult.c_str();
}

// PC 0x004C3AE0
std::string ECString::ToAnsi() const
{
    std::string sResult;
    int nLength = (int)size();
    sResult.resize(nLength);
    const wchar_t* szString = c_str();
    for (int i = 0; i < nLength; i++)
    {
        sResult[i] = (char)szString[i];
    }
    return sResult;
}

// PC 0x004C0950
int ECString::AsINT() const
{
    wchar_t* pEnd = (wchar_t*)c_str() + size();
    return wcstol(c_str(), &pEnd, 0);
}

// PC 0x004C0990
unsigned int ECString::AsUINT() const
{
    wchar_t* pEnd = (wchar_t*)c_str() + size();
    return wcstoul(c_str(), &pEnd, 0);
}

// PC 0x004C09D0
float ECString::AsFLOAT() const
{
    wchar_t* pEnd = (wchar_t*)c_str() + size();
    return (float)wcstod(c_str(), &pEnd);
}

// PC 0x004C0A10
unsigned __int64 ECString::AsUINT64() const
{
    wchar_t* pEnd = (wchar_t*)c_str() + size();
    return _wcstoui64(c_str(), &pEnd, 0);
}

// PC 0x004C0A50
bool ECString::CompareNoCase(const ECString& a_sString) const
{
    if (size() != a_sString.size())
    {
        return false;
    }
    return CompareCharactersNoCase(c_str(), a_sString.c_str(), size());
}

// PC 0x004C0AA0
bool ECString::CompareNoCase(const wchar_t* a_szString) const
{
    if (a_szString == NULL)
    {
        a_szString = s_szEmptyString;
    }
    if (size() != wcslen(a_szString))
    {
        return false;
    }
    return CompareCharactersNoCase(c_str(), a_szString, size());
}

// PC 0x004C0B00
bool ECString::ComparePrefixNoCase(const ECString& a_sString, unsigned int a_nSize) const
{
    if (size() < a_nSize)
    {
        if (size() == a_sString.size())
        {
            a_nSize = size();
        }
        else
        {
            return false;
        }
    }
    else if (a_sString.size() < a_nSize)
    {
        return false;
    }
    return CompareCharactersNoCase(c_str(), a_sString.c_str(), a_nSize);
}

// PC 0x004C0B60
bool ECString::ComparePrefixNoCase(const wchar_t* a_szString, unsigned int a_nSize) const
{
    if (a_szString == NULL)
    {
        a_szString = s_szEmptyString;
    }
    if (size() < a_nSize)
    {
        if (size() == wcslen(a_szString))
        {
            a_nSize = size();
        }
        else
        {
            return false;
        }
    }
    else if (wcslen(a_szString) < a_nSize)
    {
        return false;
    }
    return CompareCharactersNoCase(c_str(), a_szString, a_nSize);
}

// PC 0x004C2E50
bool ECString::ComparePrefix(const wchar_t* a_szString, unsigned int a_nSize) const
{
    if (a_szString == NULL)
    {
        a_szString = s_szEmptyString;
    }
    if (size() < a_nSize)
    {
        if (size() == wcslen(a_szString))
        {
            a_nSize = size();
        }
        else
        {
            return false;
        }
    }
    else if (wcslen(a_szString) < a_nSize)
    {
        return false;
    }
    return compare(0, a_nSize, std::wstring(a_szString), 0, a_nSize) == 0;
}

// PC 0x004C0EC0
bool ECString::ComparePostfix(const ECString& a_sString, unsigned int a_nSize) const
{
    if (size() < a_nSize)
    {
        if (size() == a_sString.size())
        {
            a_nSize = size();
        }
        else
        {
            return false;
        }
    }
    else if (a_sString.size() < a_nSize)
    {
        return false;
    }
    return compare(size() - a_nSize, a_nSize, a_sString, a_sString.size() - a_nSize, a_nSize) == 0;
}

// PC 0x004C0F10
bool ECString::ComparePostfixNoCase(const ECString& a_sString, unsigned int a_nSize) const
{
    if (size() < a_nSize)
    {
        if (size() == a_sString.size())
        {
            a_nSize = size();
        }
        else
        {
            return false;
        }
    }
    else if (a_sString.size() < a_nSize)
    {
        return false;
    }
    return CompareCharactersNoCase(c_str() + size() - a_nSize, a_sString.c_str() + a_sString.size() - a_nSize, a_nSize);
}

// PC 0x004C0DE0
bool ECString::operator==(const ECString& a_sString) const
{
    return compare(a_sString) == 0;
}

// PC 0x004C0E10
bool ECString::operator==(const wchar_t* a_szString) const
{
    const wchar_t* szString = a_szString;
    if (szString == NULL)
    {
        szString = s_szEmptyString;
    }
    return compare(szString) == 0;
}

// PC 0x004C0E50
bool ECString::operator!=(const ECString& a_sString) const
{
    return compare(a_sString) != 0;
}

// PC 0x004C0E80
bool ECString::operator!=(const wchar_t* a_szString) const
{
    const wchar_t* szString = a_szString;
    if (szString == NULL)
    {
        szString = s_szEmptyString;
    }
    return compare(szString) != 0;
}

// PC 0x004C1240
bool ECString::operator>(const ECString& a_sString) const
{
    return a_sString.compare(*this) < 0;
}

// PC 0x004C0F70
int ECString::Find(const ECString& a_sString, unsigned int a_nStart) const
{
    if (a_nStart > size())
    {
        return -1;
    }
    return (int)find(a_sString, a_nStart);
}

// PC 0x004C0FB0
int ECString::Find(const wchar_t* a_szString, unsigned int a_nStart) const
{
    const wchar_t* szString = a_szString;
    if (szString == NULL)
    {
        szString = s_szEmptyString;
    }
    if (a_nStart > size())
    {
        return -1;
    }
    return (int)find(szString, a_nStart);
}

// PC 0x004C1000
int ECString::Find(wchar_t a_cChar, unsigned int a_nStart) const
{
    if (a_nStart > size())
    {
        return -1;
    }
    return (int)find(a_cChar, a_nStart);
}

// PC 0x004C1030
int ECString::ReverseFind(const wchar_t* a_szString) const
{
    const wchar_t* szString = a_szString;
    if (szString == NULL)
    {
        szString = s_szEmptyString;
    }
    return (int)rfind(szString);
}

// PC 0x004C1070
int ECString::ReverseFind(wchar_t a_cChar) const
{
    return (int)rfind(a_cChar);
}

// PC 0x004C1090
int ECString::FindFirstOf(const wchar_t* a_szCharacters, unsigned int a_nStart) const
{
    return (int)find_first_of(a_szCharacters, a_nStart);
}

// PC 0x004C10C0
int ECString::FindFirstNotOf(const wchar_t* a_szCharacters, unsigned int a_nStart) const
{
    return (int)find_first_not_of(a_szCharacters, a_nStart);
}

// PC 0x004C10F0
int ECString::FindLastOf(const wchar_t* a_szCharacters, unsigned int a_nStart) const
{
    return (int)find_last_of(a_szCharacters, a_nStart);
}

// PC 0x004C1120
int ECString::FindLastNotOf(const wchar_t* a_szCharacters, unsigned int a_nStart) const
{
    return (int)find_last_not_of(a_szCharacters, a_nStart);
}

// PC 0x004C1150
unsigned int ECString::GetHash() const
{
    return ComputeCRC32(c_str(), size());
}

// PC 0x004C2F70
void ECString::Replace(unsigned int a_nStart, unsigned int a_nCount, const ECString& a_sString)
{
    replace(a_nStart, a_nCount, a_sString.c_str());
}

// PC 0x004C2FC0
int ECString::Replace(const ECString& a_sFind, const ECString& a_sReplace, unsigned int a_nStart)
{
    int nPosition = Find(a_sFind, a_nStart);
    if (nPosition != -1)
    {
        Replace(nPosition, a_sFind.size(), a_sReplace);
        return nPosition;
    }
    return -1;
}

// PC 0x004C3000
void ECString::ReplaceAll(const ECString& a_sFind, const ECString& a_sReplace)
{
    unsigned int nStart = 0;
    int nPosition;
    do
    {
        nPosition = Replace(a_sFind, a_sReplace, nStart);
        if (nPosition != -1)
        {
            nStart = nPosition + a_sReplace.size();
        }
    }
    while (nPosition != -1);
}

// PC 0x004C3030
void ECString::Format(const wchar_t* a_szFormat, ...)
{
    wchar_t szBuffer[1024];
    va_list args;
    va_start(args, a_szFormat);

    int nBufferSize = 1024;
    wchar_t* pBuffer = szBuffer;
    int nLength = _vscwprintf(a_szFormat, args);
    if (nLength > 1023)
    {
        nBufferSize = nLength + 1;
        pBuffer = new wchar_t[nBufferSize];
    }
    if (vswprintf(pBuffer, nBufferSize, a_szFormat, args) < 0)
    {
        return;
    }
    *this = pBuffer;
    if (pBuffer != szBuffer)
    {
        delete[] pBuffer;
    }
}

// PC 0x004C30F0
ECString ECString::Left(unsigned int a_nCount) const
{
    ECString sResult;
    unsigned int nCount = size();
    if (a_nCount < nCount)
    {
        nCount = a_nCount;
    }
    sResult.assign(substr(0, nCount));
    return sResult;
}

// PC 0x004C31A0
ECString ECString::Right(unsigned int a_nCount) const
{
    ECString sResult;
    unsigned int nSize = size();
    unsigned int nCount = a_nCount;
    if (nCount >= nSize)
    {
        nCount = nSize;
    }
    sResult.assign(substr(nSize - nCount));
    return sResult;
}

// PC 0x004C3250
ECString ECString::SubString(unsigned int a_nStart, unsigned int a_nCount) const
{
    ECString sResult;
    if (a_nStart <= size())
    {
        if (a_nCount > size() - a_nStart)
        {
            a_nCount = size() - a_nStart;
        }
        sResult.assign(substr(a_nStart, a_nCount));
    }
    return sResult;
}

// PC 0x004C3310
ECString ECString::Trim(const wchar_t* a_szCharacters) const
{
    int nStart = FindFirstNotOf(a_szCharacters);
    int nEnd = FindLastNotOf(a_szCharacters);
    return SubString(nStart, nEnd - nStart + 1);
}

// PC 0x004C3360
ECString ECString::operator+(const ECString& a_sString) const
{
    ECString sResult;
    sResult.reserve(size() + a_sString.size());
    sResult.assign(*this);
    sResult.append(a_sString);
    return sResult;
}

// PC 0x004C3420
ECString ECString::operator+(const wchar_t* a_szString) const
{
    if (a_szString == NULL)
    {
        a_szString = s_szEmptyString;
    }
    unsigned int nLength = wcslen(a_szString);
    ECString sResult;
    sResult.reserve(size() + nLength);
    sResult.assign(*this);
    sResult.append(a_szString);
    return sResult;
}

// PC 0x004C3510
ECString ECString::operator+(int a_nValue) const
{
    return *this + ECString(a_nValue);
}

// PC 0x004C3580
ECString ECString::operator+(unsigned int a_nValue) const
{
    return *this + ECString(a_nValue);
}

// PC 0x004C35F0
ECString operator+(const wchar_t* a_szLeft, const ECString& a_sRight)
{
    if (a_szLeft == NULL)
    {
        a_szLeft = s_szEmptyString;
    }
    ECString sResult;
    sResult.assign(a_szLeft + (const std::wstring&)a_sRight);
    return sResult;
}

// PC 0x004C25D0
void ECString::Insert(const ECString& a_sString, unsigned int a_nPosition)
{
    if (a_nPosition <= size())
    {
        insert(a_nPosition, a_sString);
    }
}

// PC 0x004C25F0
void ECString::Insert(const wchar_t* a_szString, unsigned int a_nPosition)
{
    const wchar_t* szString = a_szString;
    if (szString == NULL)
    {
        szString = s_szEmptyString;
    }
    if (a_nPosition <= size())
    {
        insert(a_nPosition, szString);
    }
}

// PC 0x004C36A0
ECString& ECString::operator+=(const ECString& a_sString)
{
    append(a_sString);
    return *this;
}

// PC 0x004C36C0
ECString& ECString::operator+=(const wchar_t* a_szString)
{
    const wchar_t* szString = a_szString;
    if (szString == NULL)
    {
        szString = s_szEmptyString;
    }
    append(szString);
    return *this;
}

// PC 0x004C3700
ECString& ECString::operator+=(int a_nValue)
{
    ECString sValue(a_nValue);
    return *this += sValue;
}

// PC 0x004C3780
ECString& ECString::operator+=(unsigned int a_nValue)
{
    ECString sValue(a_nValue);
    return *this += sValue;
}

// PC 0x004C3800
ECString ECString::UpperCase() const
{
    ECString sResult;
    sResult.resize(size());
    for (unsigned int i = 0; i < size(); i++)
    {
        wchar_t cChar = (*this)[i];
        if (cChar >= L'a' && cChar <= L'z')
        {
            cChar -= 32;
        }
        sResult[i] = cChar;
    }
    return sResult;
}

// PC 0x004C38E0
ECString& ECString::UpperCase(ECString& a_sResult) const
{
    a_sResult.resize(size());
    for (unsigned int i = 0; i < size(); i++)
    {
        wchar_t cChar = (*this)[i];
        if (cChar >= L'a' && cChar <= L'z')
        {
            cChar -= 32;
        }
        a_sResult[i] = cChar;
    }
    return a_sResult;
}

// PC 0x004C3970
ECString ECString::LowerCase() const
{
    ECString sResult;
    sResult.resize(size());
    for (unsigned int i = 0; i < size(); i++)
    {
        wchar_t cChar = (*this)[i];
        if (cChar >= L'A' && cChar <= L'Z')
        {
            cChar += 32;
        }
        sResult[i] = cChar;
    }
    return sResult;
}

// PC 0x004C3A50
ECString& ECString::LowerCase(ECString& a_sResult) const
{
    a_sResult.resize(size());
    for (unsigned int i = 0; i < size(); i++)
    {
        wchar_t cChar = (*this)[i];
        if (cChar >= L'A' && cChar <= L'Z')
        {
            cChar += 32;
        }
        a_sResult[i] = cChar;
    }
    return a_sResult;
}

// PC 0x004C3BC0
ECString ECString::GetAlphaNumeric() const
{
    wchar_t szBuffer[64];
    ECString sResult;
    unsigned int nLength = size();
    int nCount = 0;
    for (unsigned int i = 0; i < nLength; i++)
    {
        if (iswalnum((*this)[i]) || (*this)[i] == L'_')
        {
            szBuffer[nCount++] = (*this)[i];
            if (nCount > 62)
            {
                break;
            }
        }
    }
    szBuffer[nCount] = 0;
    sResult = szBuffer;
    return sResult;
}

// PC 0x004C3CF0
bool ECString::StripNonAlphaNumeric(bool a_bLowerCase, bool a_bAllowEmail, bool a_bAllowPunctuation)
{
    wchar_t szValid[128];
    bool bChanged = false;

    if (size() == 0)
    {
        return false;
    }

    unsigned int nLength = size();
    if (a_bLowerCase)
    {
        wcscpy(szValid, L"abcdefghijklmnopqrstuvwxyz0123456789'_-");
    }
    else
    {
        wcscpy(szValid, L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789");
    }
    if (a_bAllowEmail)
    {
        wcscat(szValid, L"@.");
    }
    if (a_bAllowPunctuation)
    {
        wcscat(szValid, L".',_- ");
    }

    for (unsigned int i = 0; i < nLength; i++)
    {
        if (a_bLowerCase)
        {
            if ((*this)[i] >= L'A' && (*this)[i] <= L'Z')
            {
                (*this)[i] = (*this)[i] + 32;
            }
        }

        if (wcschr(szValid, (*this)[i]) == NULL)
        {
            for (unsigned int j = i; j < nLength; j++)
            {
                (*this)[j] = (*this)[j + 1];
            }
            i--;
            nLength--;
            bChanged = true;
        }
    }

    if (bChanged)
    {
        resize(nLength);
    }
    return bChanged;
}

// PC 0x004C3F90
void ECString::Resize(unsigned int a_nLength)
{
    resize(a_nLength);
}

// PC 0x004C4BC0
std::wostream& ECString::Write(std::wostream& a_Stream) const
{
    return a_Stream << (const std::wstring&)*this;
}

// PC 0x004C4BE0
std::wistream& ECString::Read(std::wistream& a_Stream)
{
    if ((a_Stream >> (std::wstring&)*this).fail())
    {
        assign(L"");
    }
    return a_Stream;
}

// PC 0x004C4C20
void ECString::Split(const wchar_t* a_szDelimiters, ECDynArray<ECString>& a_aTokens) const
{
    unsigned int nStart = 0;
    for (int nPosition = FindFirstOf(a_szDelimiters, 0); nPosition != -1; nPosition = FindFirstOf(a_szDelimiters, nPosition + 1))
    {
        if (nStart < (unsigned int)nPosition)
        {
            a_aTokens.push_back(SubString(nStart, nPosition - nStart));
        }
        nStart = nPosition + 1;
    }
    if (nStart < size())
    {
        a_aTokens.push_back(SubString(nStart, npos));
    }
}

}

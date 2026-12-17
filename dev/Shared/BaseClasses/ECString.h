#ifndef ECSTRING_H
#define ECSTRING_H

#include <string>
#include <iosfwd>

namespace ECBase
{

template <class T> class ECDynArray;

class ECString : public std::wstring
{
public:
    ECString();
    ECString(const wchar_t* a_szString);
    ECString(const ECString& a_sString);
    ECString(const wchar_t* a_szString, unsigned int a_nLength);
    ECString(int a_nValue, const wchar_t* a_szFormat = NULL);
    ECString(unsigned int a_nValue, const wchar_t* a_szFormat = NULL);
    ECString(float a_fValue, const wchar_t* a_szFormat = NULL);
    ECString(double a_dValue, const wchar_t* a_szFormat = NULL);
    ECString(const char* a_szString);
    ECString(const char* a_szString, unsigned int a_nLength);
    ~ECString();

    static const ECString s_sEmptyString;

    ECString& operator=(const ECString& a_sString);
    ECString& operator=(const wchar_t* a_szString);
    ECString& operator=(int a_nValue);
    ECString& operator=(float a_fValue);

    bool operator==(const ECString& a_sString) const;
    bool operator<(const ECString& a_sString) const
    {
        return compare(a_sString) < 0;
    }
    bool operator==(const wchar_t* a_szString) const;
    bool operator!=(const ECString& a_sString) const;
    bool operator!=(const wchar_t* a_szString) const;
    bool operator>(const ECString& a_sString) const;

    ECString operator+(const ECString& a_sString) const;
    ECString operator+(const wchar_t* a_szString) const;
    ECString operator+(int a_nValue) const;
    ECString operator+(unsigned int a_nValue) const;
    ECString operator+(wchar_t a_cChar) const
    {
        ECString sResult(*this);
        sResult.append(1, a_cChar);
        return sResult;
    }
    friend ECString operator+(const wchar_t* a_szLeft, const ECString& a_sRight);

    ECString& operator+=(const ECString& a_sString);
    ECString& operator+=(const wchar_t* a_szString);
    ECString& operator+=(int a_nValue);
    ECString& operator+=(unsigned int a_nValue);

    const wchar_t* CStr() const
    {
        return c_str();
    }
    int GetLength() const
    {
        return (int)size();
    }
    wchar_t GetAt(unsigned int a_nIndex) const
    {
        if (a_nIndex <= size())
        {
            return c_str()[a_nIndex];
        }
        return 0;
    }
    bool IsEmpty() const
    {
        return empty();
    }

    int AsINT() const;
    unsigned int AsUINT() const;
    float AsFLOAT() const;
    unsigned __int64 AsUINT64() const;

    bool CompareNoCase(const ECString& a_sString) const;
    bool CompareNoCase(const wchar_t* a_szString) const;
    bool ComparePrefixNoCase(const ECString& a_sString, unsigned int a_nSize) const;
    bool ComparePrefixNoCase(const wchar_t* a_szString, unsigned int a_nSize) const;
    bool ComparePrefix(const wchar_t* a_szString, unsigned int a_nSize) const;
    bool ComparePostfix(const ECString& a_sString, unsigned int a_nSize) const;
    bool ComparePostfixNoCase(const ECString& a_sString, unsigned int a_nSize) const;

    int Find(const ECString& a_sString, unsigned int a_nStart = 0) const;
    int Find(const wchar_t* a_szString, unsigned int a_nStart = 0) const;
    int Find(wchar_t a_cChar, unsigned int a_nStart = 0) const;
    int ReverseFind(const wchar_t* a_szString) const;
    int ReverseFind(wchar_t a_cChar) const;
    int FindFirstOf(const wchar_t* a_szCharacters, unsigned int a_nStart = 0) const;
    int FindFirstNotOf(const wchar_t* a_szCharacters, unsigned int a_nStart = 0) const;
    int FindLastOf(const wchar_t* a_szCharacters, unsigned int a_nStart = npos) const;
    int FindLastNotOf(const wchar_t* a_szCharacters, unsigned int a_nStart = npos) const;

    unsigned int GetHash() const;

    void Insert(const ECString& a_sString, unsigned int a_nPosition);
    void Insert(const wchar_t* a_szString, unsigned int a_nPosition);

    void Replace(unsigned int a_nStart, unsigned int a_nCount, const ECString& a_sString);
    int Replace(const ECString& a_sFind, const ECString& a_sReplace, unsigned int a_nStart = 0);
    void ReplaceAll(const ECString& a_sFind, const ECString& a_sReplace);

    void Format(const wchar_t* a_szFormat, ...);

    ECString Left(unsigned int a_nCount) const;
    ECString Right(unsigned int a_nCount) const;
    ECString SubString(unsigned int a_nStart, unsigned int a_nCount) const;
    ECString Trim(const wchar_t* a_szCharacters) const;

    ECString UpperCase() const;
    ECString& UpperCase(ECString& a_sResult) const;
    ECString LowerCase() const;
    ECString& LowerCase(ECString& a_sResult) const;

    void FromUTF8(const char* a_szString);
    std::string ToUTF8() const;
    void FromAnsi(const char* a_szString);
    std::string ToAnsi() const;

    ECString GetAlphaNumeric() const;
    bool StripNonAlphaNumeric(bool a_bLowerCase, bool a_bAllowEmail, bool a_bAllowPunctuation);

    void Resize(unsigned int a_nLength);
    void Split(const wchar_t* a_szDelimiters, ECDynArray<ECString>& a_aTokens) const;

    std::wostream& Write(std::wostream& a_Stream) const;
    std::wistream& Read(std::wistream& a_Stream);
};

}

#endif // ECSTRING_H

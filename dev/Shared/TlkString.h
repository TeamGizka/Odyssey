#ifndef TLKSTRING_H
#define TLKSTRING_H

#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/BaseClasses/ECMap.h"

class TlkString
{
public:
    static const unsigned int STRREF_INVALID = 0xFFFFFFFF;

    TlkString();
    TlkString(unsigned int a_nStrRef);
    TlkString(const wchar_t* a_szString);
    TlkString(const TlkString& a_Other)
        : m_bResolved(a_Other.m_bResolved)
        , m_nStrRef(a_Other.m_nStrRef)
        , m_sString(a_Other.m_sString)
        , m_bFeminine(a_Other.m_bFeminine)
        , m_bValid(a_Other.m_bValid)
        , m_bHasString(a_Other.m_bHasString)
    {
    }

    TlkString& operator=(const TlkString& a_Other)
    {
        m_bResolved = a_Other.m_bResolved;
        m_nStrRef = a_Other.m_nStrRef;
        m_sString = a_Other.m_sString;
        m_bFeminine = a_Other.m_bFeminine;
        m_bValid = a_Other.m_bValid;
        m_bHasString = a_Other.m_bHasString;
        return *this;
    }
    TlkString& operator=(const ECBase::ECString& a_sString);
    TlkString& operator=(unsigned int a_nStrRef);

    bool operator==(const TlkString& a_Other) const;
    bool operator!=(const TlkString& a_Other) const;

    bool Reset();
    bool SetString(const ECBase::ECString& a_sString);
    void Resolve();
    bool IsValid() const;
    const ECBase::ECString& GetString() const;
    bool HasText() const;

    bool             m_bResolved;
    unsigned int     m_nStrRef;
    ECBase::ECString m_sString;
    bool             m_bFeminine;
    bool             m_bValid;
    bool             m_bHasString;
};

static ECBase::ECMap<unsigned int, TlkString> s_mStrRefStrings;
static ECBase::ECMap<unsigned int, TlkString> s_mStrRefOverrides;
static ECBase::ECMap<unsigned int, TlkString> s_mStrRefFeminineStrings;
static ECBase::ECMap<unsigned int, TlkString> s_mStrRefFeminineOverrides;

#endif // TLKSTRING_H

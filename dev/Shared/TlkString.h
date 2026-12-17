#ifndef TLKSTRING_H
#define TLKSTRING_H

#include "../Shared/BaseClasses/ECString.h"

class TlkString
{
public:
    TlkString();
    TlkString(unsigned int a_nStrRef);
    TlkString(const TlkString& a_Other)
        : m_bResolved(a_Other.m_bResolved)
        , m_nStrRef(a_Other.m_nStrRef)
        , m_sString(a_Other.m_sString)
        , m_bFeminine(a_Other.m_bFeminine)
        , m_bForceMasculine(a_Other.m_bForceMasculine)
        , m_bHasString(a_Other.m_bHasString)
    {
    }

    TlkString& operator=(const TlkString& a_Other)
    {
        m_bResolved = a_Other.m_bResolved;
        m_nStrRef = a_Other.m_nStrRef;
        m_sString = a_Other.m_sString;
        m_bFeminine = a_Other.m_bFeminine;
        m_bForceMasculine = a_Other.m_bForceMasculine;
        m_bHasString = a_Other.m_bHasString;
        return *this;
    }

    bool operator!=(const TlkString& a_Other) const;

    bool Reset();
    void SetStrRef(unsigned int a_nStrRef);
    void SetString(const ECBase::ECString& a_sString);
    void Resolve();
    const ECBase::ECString& GetString()
    {
        if (!m_bResolved)
        {
            Resolve();
        }
        return m_sString;
    }

    bool             m_bResolved;
    unsigned int     m_nStrRef;
    ECBase::ECString m_sString;
    bool             m_bFeminine;
    bool             m_bForceMasculine;
    bool             m_bHasString;
};

#endif // TLKSTRING_H

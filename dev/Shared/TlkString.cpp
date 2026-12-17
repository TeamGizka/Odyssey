#include "TlkString.h"
#include "tlktable.h"
#include "../game/clientcore/include/coptions.h"

using ECBase::ECString;

// PC 0x004D1B80
bool TlkString::Reset()
{
    m_nStrRef = STRREF_INVALID;
    m_sString = L"";
    m_bResolved = false;
    m_bFeminine = false;
    m_bValid = false;
    m_bHasString = false;
    return false;
}

// PC 0x004D1BB0
bool TlkString::SetString(const ECString& a_sString)
{
    m_sString = a_sString;
    m_bResolved = true;
    m_bValid = true;
    m_bHasString = true;
    return true;
}

// PC 0x004D1BD0
TlkString::TlkString()
{
    Reset();
}

// PC 0x004D1C30
TlkString& TlkString::operator=(const ECBase::ECString& a_sString)
{
    Reset();
    SetString(a_sString);
    return *this;
}

// PC 0x004D1C50
TlkString& TlkString::operator=(unsigned int a_nStrRef)
{
    Reset();
    m_nStrRef = a_nStrRef;
    return *this;
}

// PC 0x004D1C70
TlkString::TlkString(unsigned int a_nStrRef)
{
    *this = a_nStrRef;
}

// PC 0x004D1CD0
TlkString::TlkString(const wchar_t* a_szString)
{
    *this = ECString(a_szString);
}

// PC 0x004D1D50
void TlkString::Resolve()
{
    ECString sString;
    if (g_pTlkTable != NULL && g_pTlkTable->Fetch(m_nStrRef, sString, m_bFeminine))
    {
        m_sString = sString;
        if (g_pClientOptions != NULL && g_pClientOptions->m_attrShowStrRefs.GetValue())
        {
            if (m_nStrRef != STRREF_INVALID && m_nStrRef != 0 && m_sString.GetLength() != 0)
            {
                ECString sText(m_sString);
                m_sString.Format(L"{%u - %ls}", m_nStrRef, sText.c_str());
            }
        }
        m_bResolved = true;
        m_bValid = true;
    }
    else
    {
        m_sString = L"";
        m_bResolved = false;
        m_bValid = false;
    }
}

// PC 0x004D1E90
bool TlkString::IsValid() const
{
    if (!m_bResolved)
    {
        const_cast<TlkString*>(this)->Resolve();
    }
    return m_bValid;
}

// PC 0x004D1EB0
const ECString& TlkString::GetString() const
{
    if (!m_bResolved)
    {
        const_cast<TlkString*>(this)->Resolve();
    }
    return m_sString;
}

// PC 0x004D1ED0
bool TlkString::HasText() const
{
    return IsValid() && GetString().GetLength() != 0;
}

// PC 0x004D1F00
bool TlkString::operator==(const TlkString& a_Other) const
{
    if (a_Other.m_nStrRef == STRREF_INVALID || m_bHasString || a_Other.m_bHasString)
    {
        if (a_Other.m_bFeminine == m_bFeminine && a_Other.GetString() == GetString())
        {
            return true;
        }
    }
    else if (a_Other.m_nStrRef == m_nStrRef && a_Other.m_bFeminine == m_bFeminine)
    {
        return true;
    }
    return false;
}

// PC 0x004D1F60
bool TlkString::operator!=(const TlkString& a_Other) const
{
    return !(*this == a_Other);
}

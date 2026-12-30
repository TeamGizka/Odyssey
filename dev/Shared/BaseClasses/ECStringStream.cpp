#include "ECStringStream.h"

namespace ECBase
{

// PC 0x004D2640
ECStringStream::~ECStringStream()
{
}

// PC 0x004D2660
ECString ECStringStream::GetString() const
{
    ECString sResult;
    sResult = m_Stream.str().c_str();
    return sResult;
}

// PC 0x004D29A0
ECStringStream& ECStringStream::Get(wchar_t& a_cCharacter)
{
    m_Stream.get(a_cCharacter);
    return *this;
}

// PC 0x004D29C0
std::wistream::int_type ECStringStream::Peek()
{
    return m_Stream.peek();
}

// PC 0x004D29D0
bool ECStringStream::AtEnd()
{
    bool bAtEnd = true;
    if (!m_Stream.eof())
    {
        bAtEnd = Peek() == std::wistream::traits_type::eof();
    }
    return bAtEnd;
}

// PC 0x004D29F0
std::wistream& operator>>(std::wistream& a_Stream, unsigned char& a_nValue)
{
    int nValue = 0;
    a_Stream >> nValue;
    a_nValue = (unsigned char)nValue;
    return a_Stream;
}

// PC 0x004D2A20
ECStringStream::ECStringStream()
{
}

// PC 0x004D2A30
ECStringStream& ECStringStream::GetLine(ECString& a_sLine)
{
    std::getline(m_Stream, a_sLine);
    return *this;
}

}

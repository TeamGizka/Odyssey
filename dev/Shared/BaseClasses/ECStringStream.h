#ifndef ECSTRINGSTREAM_H
#define ECSTRINGSTREAM_H

#include <sstream>
#include "ECString.h"

namespace ECBase
{

class ECStringStream
{
public:
    ECStringStream();
    ~ECStringStream();

    ECStringStream& Reset(ECString a_sString)
    {
        m_Stream.clear();
        a_sString.Write(m_Stream);
        return *this;
    }

    ECStringStream& Reset(const wchar_t* a_szString)
    {
        m_Stream.clear();
        m_Stream << a_szString;
        return *this;
    }

    ECString GetString() const;
    ECStringStream& Get(wchar_t& a_cCharacter);
    std::wistream::int_type Peek();
    bool AtEnd();
    ECStringStream& GetLine(ECString& a_sLine);

    std::wstringstream m_Stream;
};

std::wistream& operator>>(std::wistream& a_Stream, unsigned char& a_nValue);

}

#endif // ECSTRINGSTREAM_H

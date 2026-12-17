#ifndef DATASTREAM_H
#define DATASTREAM_H

#include "../BaseClasses/ECString.h"

namespace Messages
{

class DataStream
{
public:
    virtual ~DataStream() {}
    virtual bool IsValid() const = 0;
    virtual void ReadFloat4(float* a_pfValues) = 0;
    virtual void ReadInt4(int* a_pnValues) = 0;
    virtual void ReadInt2(int* a_pnValues) = 0;
    virtual void ReadString(ECBase::ECString& a_sValue) = 0;
    virtual void ReadWideChar(wchar_t& a_cValue) = 0;
    virtual void ReadFloat(float& a_fValue) = 0;
    virtual void ReadUnsignedInt(unsigned int& a_nValue) = 0;
    virtual void ReadInt(int& a_nValue) = 0;
    virtual void ReadShort(short& a_nValue) = 0;
    virtual void ReadUnsignedShort(unsigned short& a_nValue) = 0;
    virtual void ReadChar(char& a_cValue) = 0;
    virtual void ReadBool(bool& a_bValue) = 0;
    virtual void ReadLine(ECBase::ECString& a_sValue) = 0;
};

}

#endif // DATASTREAM_H

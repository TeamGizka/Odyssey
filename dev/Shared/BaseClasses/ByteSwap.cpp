#include "ByteSwap.h"

namespace ECBase
{

// PC 0x004E9930
void ByteSwap(unsigned __int64* a_pValue)
{
    *a_pValue = ((*a_pValue & 0x00000000000000FF) << 56) | ((*a_pValue & 0x000000000000FF00) << 40) |
                ((*a_pValue & 0x0000000000FF0000) << 24) | ((*a_pValue & 0x00000000FF000000) << 8) |
                ((*a_pValue & 0x000000FF00000000) >> 8) | ((*a_pValue & 0x0000FF0000000000) >> 24) |
                ((*a_pValue & 0x00FF000000000000) >> 40) | ((*a_pValue & 0xFF00000000000000) >> 56);
}

// PC 0x004E99E0
void ByteSwap(unsigned int* a_pValue)
{
    *a_pValue = ((*a_pValue & 0x000000FF) << 24) | ((*a_pValue & 0x0000FF00) << 8) |
                ((*a_pValue & 0x00FF0000) >> 8) | ((*a_pValue & 0xFF000000) >> 24);
}

// PC 0x004E9A10
void ByteSwap(unsigned short* a_pValue)
{
    *a_pValue = ((*a_pValue & 0x00FF) << 8) | ((*a_pValue & 0xFF00) >> 8);
}

// PC 0x004E9A20
void ByteSwap(unsigned __int64* a_pValues, int a_nCount)
{
    for (int i = 0; i < a_nCount; ++i)
    {
        ByteSwap(a_pValues);
        ++a_pValues;
    }
}

// PC 0x004E9A50
void ByteSwap(__int64* a_pValues, int a_nCount)
{
    ByteSwap((unsigned __int64*)a_pValues, a_nCount);
}

void ByteSwap(double* a_pValues, int a_nCount)
{
    ByteSwap((unsigned __int64*)a_pValues, a_nCount);
}

// PC 0x004E9A60
void ByteSwap(unsigned int* a_pValues, int a_nCount)
{
    for (int i = 0; i < a_nCount; ++i)
    {
        ByteSwap(a_pValues);
        ++a_pValues;
    }
}

// PC 0x004E9A90
void ByteSwap(int* a_pValues, int a_nCount)
{
    ByteSwap((unsigned int*)a_pValues, a_nCount);
}

void ByteSwap(float* a_pValues, int a_nCount)
{
    ByteSwap((unsigned int*)a_pValues, a_nCount);
}

// PC 0x004E9AA0
void ByteSwap(unsigned short* a_pValues, int a_nCount)
{
    for (int i = 0; i < a_nCount; ++i)
    {
        ByteSwap(a_pValues);
        ++a_pValues;
    }
}

// PC 0x004E9AD0
void ByteSwap(short* a_pValues, int a_nCount)
{
    ByteSwap((unsigned short*)a_pValues, a_nCount);
}

void ByteSwap(wchar_t* a_pValues, int a_nCount)
{
    ByteSwap((unsigned short*)a_pValues, a_nCount);
}

}

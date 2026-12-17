#ifndef BYTESWAP_H
#define BYTESWAP_H

namespace ECBase
{

void ByteSwap(unsigned __int64* a_pValue);
void ByteSwap(unsigned int* a_pValue);
void ByteSwap(unsigned short* a_pValue);

void ByteSwap(unsigned __int64* a_pValues, int a_nCount);
void ByteSwap(__int64* a_pValues, int a_nCount);
void ByteSwap(double* a_pValues, int a_nCount);
void ByteSwap(unsigned int* a_pValues, int a_nCount);
void ByteSwap(int* a_pValues, int a_nCount);
void ByteSwap(float* a_pValues, int a_nCount);
void ByteSwap(unsigned short* a_pValues, int a_nCount);
void ByteSwap(short* a_pValues, int a_nCount);
void ByteSwap(wchar_t* a_pValues, int a_nCount);

}

#endif // BYTESWAP_H

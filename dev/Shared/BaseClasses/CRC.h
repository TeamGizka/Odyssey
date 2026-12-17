#ifndef CRC_H
#define CRC_H

namespace ECBase
{

unsigned int ComputeCRC32(const void* a_pData, unsigned int a_nSize);
unsigned int ComputeCRC32(const wchar_t* a_pData, unsigned int a_nLength);

}

#endif // CRC_H

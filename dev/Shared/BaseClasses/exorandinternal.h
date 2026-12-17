#ifndef EXORANDINTERNAL_H
#define EXORANDINTERNAL_H

#include <windows.h>
#include "ECString.h"

class CExoRandInternal
{
public:
    CExoRandInternal();
    ~CExoRandInternal();

    unsigned long Rand();
    void ReSeed(unsigned long nSeed0, unsigned long nSeed1, unsigned long nSeed2, unsigned long nSeed3);
    void Add(unsigned char* pData, int nLength);
    ECBase::ECString GetString(unsigned short nLength);
    void SignalEvent();
    void GenSeed();

    unsigned long  m_anState[4];
    unsigned long  m_anMask[4];
    unsigned long  m_anRightShift[4];
    unsigned long  m_anWidth[4];
    unsigned long  m_anLeftShift[4];
    unsigned long  m_anFeedbackShift[4];
    unsigned long  m_nCurrentSeed;
    unsigned char* m_pBuffer;
    unsigned short m_nBufferLength;
    LARGE_INTEGER  m_aClockSamples[4];
    unsigned long  m_nTickCount;
};

#endif // EXORANDINTERNAL_H

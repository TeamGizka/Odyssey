#ifndef _EXOSOUND_H_
#define _EXOSOUND_H_

#include "exobase.h"

#define SOUND_LIMITER_CATEGORIES 5

class CSoundBank;
class CWaveBank;

struct CSoundLimiterCategory
{
    unsigned int* m_pnHistory;
    unsigned int m_nHistoryIndex;
    unsigned int m_nCount;
    unsigned int m_nHistorySize;
    unsigned int m_nLimit;
};

class CSoundLimiter
{
public:
    void Update();
    void Increment(unsigned int nCategory);

    CSoundLimiterCategory m_aCategories[SOUND_LIMITER_CATEGORIES];
};

class CVOSoundBank
{
public:
    ~CVOSoundBank();

    CSoundBank* m_pSoundBank;
    CWaveBank* m_pWaveBank;
    unsigned int m_nReferences;
};

class CSoundSet
{
public:
    CSoundBank* m_pSoundBank;
    CWaveBank* m_pWaveBank;
    unsigned int m_nReferences;
    unsigned int m_nReserved;
    unsigned __int64 m_nLastUsed;
};

class CSoundBank
{
public:
    ~CSoundBank();
};

class CWaveBank
{
public:
    ~CWaveBank();
};

class CExoSound
{
public:
    void UnacquireVOSoundBank(CVOSoundBank** ppVOSoundBank);
    void UnacquireSoundSet(CSoundSet** ppSoundSet);
};

#endif

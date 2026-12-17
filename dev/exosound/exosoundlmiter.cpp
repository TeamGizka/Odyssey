#include "exosound.h"

// PC 0x00677A30
void CSoundLimiter::Update()
{
    for (int nCategory = 0; nCategory < SOUND_LIMITER_CATEGORIES; nCategory++)
    {
        CSoundLimiterCategory* pCategory = &m_aCategories[nCategory];
        if (++pCategory->m_nHistoryIndex == pCategory->m_nHistorySize)
        {
            pCategory->m_nHistoryIndex = 0;
        }
        pCategory->m_nCount -= pCategory->m_pnHistory[pCategory->m_nHistoryIndex];
        pCategory->m_pnHistory[pCategory->m_nHistoryIndex] = 0;
    }
}

// PC 0x00677AE0
void CSoundLimiter::Increment(unsigned int nCategory)
{
    if (nCategory < SOUND_LIMITER_CATEGORIES)
    {
        m_aCategories[nCategory].m_pnHistory[m_aCategories[nCategory].m_nHistoryIndex]++;
        m_aCategories[nCategory].m_nCount++;
    }
}

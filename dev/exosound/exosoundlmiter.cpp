#include "exosound.h"
#include "../Warriors/cappbase.h"
#include "../Warriors/ccampaign.h"
#include "../Warriors/cplayercreature.h"

// PC 0x00677940
CSoundLimiter::CSoundLimiter()
{
    m_aCategories[0].Init(15, 5);
    m_aCategories[1].Init(20, 2);
    m_aCategories[2].Init(20, 2);
    m_aCategories[3].Init(20, 2);
    m_aCategories[4].Init(20, 3);
}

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
void CSoundLimiter::Increment(unsigned long nCategory)
{
    if (nCategory < SOUND_LIMITER_CATEGORIES)
    {
        m_aCategories[nCategory].m_pnHistory[m_aCategories[nCategory].m_nHistoryIndex]++;
        m_aCategories[nCategory].m_nCount++;
    }
}

BOOL CSoundLimiter::UnderLimit(unsigned long nCategory)
{
    if (nCategory >= SOUND_LIMITER_CATEGORIES)
    {
        return TRUE;
    }
    return m_aCategories[nCategory].m_nCount < m_aCategories[nCategory].m_nLimit;
}

// PC 0x00677B10
BOOL CSoundLimiter::UnderLimit_WithCreatureCheck(unsigned long nCategory, CCreature* pCreature)
{
    if (pCreature != NULL)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pCreature->AsCPlayerCreature() != NULL)
        {
            return TRUE;
        }
        CObjectId oidTarget = pPlayer->m_cTargetingSystem.GetMainCombatTarget();
        if (oidTarget == pCreature->GetId() || pCreature->IsLarge())
        {
            return TRUE;
        }
    }
    if (nCategory >= SOUND_LIMITER_CATEGORIES)
    {
        return TRUE;
    }
    return m_aCategories[nCategory].m_nCount < m_aCategories[nCategory].m_nLimit;
}

int CSoundLimiter::GetTotal(unsigned long nCategory)
{
    if (nCategory >= SOUND_LIMITER_CATEGORIES)
    {
        return 0;
    }
    return m_aCategories[nCategory].m_nCount;
}

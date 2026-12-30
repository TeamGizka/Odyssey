#include "exosound.h"
#include "../Warriors/cappbase.h"
#include "../Warriors/ccampaign.h"
#include "../Warriors/cplayercreature.h"

// PC 0x00677900
CSoundLimiter_Category::CSoundLimiter_Category()
{
    m_nHistorySize = 0;
    m_nHistoryIndex = 0;
    m_nCount = 0;
    m_pnHistory = NULL;
    m_nLimit = 10;
}

// PC 0x00677920
CSoundLimiter_Category::~CSoundLimiter_Category()
{
    delete[] m_pnHistory;
    m_pnHistory = NULL;
}

void CSoundLimiter_Category::Init(unsigned long nHistorySize, unsigned long nLimit)
{
    m_nHistorySize = nHistorySize;
    m_pnHistory = new unsigned int[nHistorySize];
    m_nLimit = nLimit;
    memset(m_pnHistory, 0, nHistorySize * sizeof(unsigned int));
}

void CSoundLimiter_Category::AdvanceFrame()
{
    if (++m_nHistoryIndex == m_nHistorySize)
    {
        m_nHistoryIndex = 0;
    }
    m_nCount -= m_pnHistory[m_nHistoryIndex];
    m_pnHistory[m_nHistoryIndex] = 0;
}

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
        m_aCategories[nCategory].AdvanceFrame();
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
    return m_aCategories[nCategory].UnderLimit();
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
        CObjectId oidTarget = pPlayer->GetTargetingSystem()->GetMainCombatTarget();
        if (oidTarget == pCreature->GetId() || pCreature->IsLarge())
        {
            return TRUE;
        }
    }
    if (nCategory >= SOUND_LIMITER_CATEGORIES)
    {
        return TRUE;
    }
    return m_aCategories[nCategory].UnderLimit();
}

int CSoundLimiter::GetTotal(unsigned long nCategory)
{
    if (nCategory >= SOUND_LIMITER_CATEGORIES)
    {
        return 0;
    }
    return m_aCategories[nCategory].m_nCount;
}

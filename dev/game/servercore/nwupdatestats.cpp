#include "exobase.h"
#include "nwupdatestats.h"
#include <string.h>
// PC 0x005CAEA0  Xbox 0x002444D0
void CSWCreatureStatsUpdate::SetCombatInformation(CCombatInformation* pInfo)
{
    *m_pCombatInformation = *pInfo;
}

// Dead code: not in the PC executable
BOOL CSWCreatureStatsUpdate::HasFeat(unsigned short nFeat)
{
    for (int i = 0; i < m_lstFeats.num; i++)
    {
        if (m_lstFeats[i] == nFeat)
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x005CAF10  Xbox 0x00244540
CSWCreatureStatsUpdate::CSWCreatureStatsUpdate()
{
    m_nExperience = -20;
    m_nCurrentHP = -20;
    m_nMaxHP = -20;
    m_nStrengthBase = 0xEC;
    m_nDexterityBase = 0xEC;
    m_nConstitutionBase = 0xEC;
    m_nIntelligenceBase = 0xEC;
    m_nWisdomBase = 0xEC;
    m_nCharismaBase = 0xEC;
    m_nStrength = 0xEC;
    m_nDexterity = 0xEC;
    m_nConstitution = 0xEC;
    m_nIntelligence = 0xEC;
    m_nWisdom = 0xEC;
    m_nCharisma = 0xEC;
    m_nDexterityModifierBonus = -20;
    m_nArmorClass = -20;
    m_nStrengthBonus = -20;
    m_nDexterityBonus = -20;
    m_nConstitutionBonus = -20;
    m_nIntelligenceBonus = -20;
    m_nWisdomBonus = -20;
    m_nCharismaBonus = -20;
    m_nFortitudeSave = -20;
    m_nWillSave = -20;
    m_nReflexSave = -20;
    m_pSkillRanks = NULL;
    m_bUseMonkAttackTables = FALSE;
    m_pCombatInformation = new CCombatInformation;
    if (g_pRules->m_nNumSkills != 0)
    {
        m_pSkillRanks = new unsigned char[g_pRules->m_nNumSkills];
        memset(m_pSkillRanks, 0xEC, g_pRules->m_nNumSkills);
    }
}
// PC 0x005CB040  Xbox 0x00244670
CSWCreatureStatsUpdate::~CSWCreatureStatsUpdate()
{
    unsigned char* pBuffer = m_pSkillRanks;
    m_lstFeats.num = 0;
    m_lstBonusFeats.num = 0;
    if (pBuffer != 0)
    {
        delete pBuffer;
    }
    if (m_pCombatInformation != 0)
    {
        delete m_pCombatInformation;
        m_pCombatInformation = 0;
    }
    ClearEffectIcons();
}
// PC 0x005CAEB0  Xbox 0x002444E0
void CSWCreatureStatsUpdate::ClearEffectIcons()
{
    for (int i = m_lstEffectIcons.num - 1; i >= 0; i--)
    {
        if (m_lstEffectIcons[i] != NULL)
        {
            delete m_lstEffectIcons[i];
            m_lstEffectIcons[i] = NULL;
        }
        m_lstEffectIcons.DelIndex(i);
    }
}

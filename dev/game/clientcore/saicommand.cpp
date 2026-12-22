#include "cgameobject.h"
#include "saicommand.h"

// PC 0x00740CC0
unsigned int ThreatTable::GetEnemy(unsigned int nIndex)
{
    unsigned int oidEnemy = INVALID_OBJECT_ID;
    if (nIndex < size())
    {
        oidEnemy = (*this)[nIndex].m_oidEnemy;
    }
    return oidEnemy;
}

// PC 0x00740D10
float ThreatTable::GetThreatValue(unsigned int nIndex)
{
    float fThreat = 0.0f;
    if (nIndex < size())
    {
        ThreatEntry& cEntry = (*this)[nIndex];
        fThreat = cEntry.m_fProximityThreat + cEntry.m_fThreat;
    }
    return fThreat;
}

// PC 0x00740D70
int ThreatTable::FindEnemy(unsigned int oidEnemy)
{
    int nFound = -1;
    unsigned int nSize = size();
    for (unsigned int nIndex = 0; nIndex < nSize; nIndex++)
    {
        if ((*this)[nIndex].m_oidEnemy == oidEnemy)
        {
            nFound = nIndex;
        }
    }
    return nFound;
}

// PC 0x00740FA0
float ThreatTable::GetThreatValueByObjectID(unsigned int oidEnemy)
{
    float fThreat = 0.0f;
    int nIndex = FindEnemy(oidEnemy);
    if (nIndex != -1)
    {
        ThreatEntry& cEntry = (*this)[nIndex];
        fThreat = cEntry.m_fProximityThreat + cEntry.m_fThreat;
    }
    return fThreat;
}

// PC 0x00741900
void ThreatTable::ClearEnemy(unsigned int oidEnemy)
{
    int nIndex = FindEnemy(oidEnemy);
    if (nIndex != -1)
    {
        RemoveAt(nIndex);
    }
}

// PC 0x00741D80
void ThreatTable::UpdateThreat(unsigned int oidEnemy, float fThreatChange)
{
    unsigned int nSize = size();
    int nIndex = FindEnemy(oidEnemy);
    ThreatEntry* pEntry;
    if (nIndex != -1)
    {
        pEntry = &(*this)[nIndex];
        fThreatChange = pEntry->m_fThreat + fThreatChange;
        if (fThreatChange < 0.0)
        {
            fThreatChange = 0.0f;
        }
    }
    else
    {
        if (nSize == MAX_ENEMIES)
        {
            ThreatEntry& cLast = GetAt(MAX_ENEMIES - 1);
            float fLowest = cLast.m_fProximityThreat + cLast.m_fThreat;
            if (fThreatChange < fLowest)
            {
                return;
            }
        }
        SetSize(size() + 1);
        pEntry = &GetLast();
        pEntry->m_oidEnemy = oidEnemy;
        if (fThreatChange < 0.0)
        {
            fThreatChange = 0.0f;
        }
    }
    pEntry->m_fThreat = fThreatChange;
    Sort(ThreatEntryGreater());
    if (nSize > MAX_ENEMIES)
    {
        RemoveAt(nSize - 1);
    }
}

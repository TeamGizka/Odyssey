///////////////////////////////////////////////////////////////////////////////
//  cplayerstats.cpp
//
//  The statistics of the player: creatures defeated, synergies, and the
//  values the scripts keep.
///////////////////////////////////////////////////////////////////////////////

#include "cplayerstats.h"
#include "exo2da.h"
#include "crules.h"

#define DEATHCOUNTS_COLUMN_APPEARANCE   0
#define TWODA_DEFEATEDCREATURES     53

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// Dead code: not in the PC executable
BOOL CStatEntry::Save(CResGFF* pRes, CResStruct* pStruct)
{
    if (m_nRef != 0)
    {
        pRes->WriteFieldINT(pStruct, m_nRef, "Ref", 0);
    }
    if (m_nValue != 0)
    {
        return pRes->WriteFieldINT(pStruct, m_nValue, "Data", 0);
    }
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CStatEntry::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;
    m_nRef = pRes->ReadFieldINT(pStruct, "Ref", bSuccess, 0);
    m_nValue = pRes->ReadFieldINT(pStruct, "Data", bSuccess, 0);
    return TRUE;
}

BOOL CDefeatedCreature::Save(CResGFF* pRes, CResStruct* pStruct)
{
    pRes->WriteFieldINT(pStruct, m_nAppearance, "App", 0);
    return pRes->WriteFieldINT(pStruct, m_nCount, "Data", 0);
}

// Dead code: not in the PC executable
BOOL CDefeatedCreature::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;
    m_nAppearance = pRes->ReadFieldINT(pStruct, "App", bSuccess, 0);
    m_nCount = pRes->ReadFieldINT(pStruct, "Data", bSuccess, 0);
    return TRUE;
}

BOOL CSynergyStorage::Save(CResGFF* pRes, CResStruct* pStruct)
{
    pRes->WriteFieldINT(pStruct, m_nSynergy, "Syn", 0);
    return pRes->WriteFieldINT(pStruct, m_nCount, "Data", 0);
}

// Dead code: not in the PC executable
BOOL CSynergyStorage::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;
    m_nSynergy = pRes->ReadFieldINT(pStruct, "Syn", bSuccess, 0);
    m_nCount = pRes->ReadFieldINT(pStruct, "Data", bSuccess, 0);
    return TRUE;
}

// PC 0x00466480
CPlayerStats::CPlayerStats()
{
    m_nKills = 0;
    m_nRomance = 0;

    C2DA* p2DA = g_pRules->Get2DArrays()->Get2DA(TWODA_DEFEATEDCREATURES);
    EXOASSERT(p2DA != NULL);
    for (int i = 0; i < p2DA->GetNumRows(); i++)
    {
        CDefeatedCreature* pDefeated = new CDefeatedCreature;
        int nAppearance;
        pDefeated->m_nAppearance = p2DA->GetINTEntry(i, DEATHCOUNTS_COLUMN_APPEARANCE, &nAppearance) ? nAppearance : 0;
        pDefeated->m_nCount = 0;
        m_lDefeated.Add(pDefeated);
    }

    m_nHits = 0;
    m_nHitChances = 0;
    m_nSuccess = 0;
    m_nSuccessChances = 0;
    m_nHighScore = 0;
}

// PC 0x004665D0
void CPlayerStats::AddEntry(unsigned long nRef, int nValue)
{
    for (int i = 0; i < m_lStatEntries.num; i++)
    {
        if (m_lStatEntries[i]->m_nRef == nRef)
        {
            m_lStatEntries[i]->m_nValue = nValue;
            return;
        }
    }

    CStatEntry* pEntry = new CStatEntry;
    pEntry->m_nValue = nValue;
    pEntry->m_nRef = nRef;
    m_lStatEntries.Add(pEntry);
}

// PC 0x00466030
void CPlayerStats::RemoveEntry(unsigned long nRef)
{
    for (int i = 0; i < m_lStatEntries.num; i++)
    {
        if (m_lStatEntries[i]->m_nRef == nRef)
        {
            CStatEntry* pEntry = m_lStatEntries[i];
            m_lStatEntries.DelIndex(i);
            delete pEntry;
        }
    }
}

int CPlayerStats::GetAdditionalRows()
{
    int nRows = m_lStatEntries.num;
    for (int i = 0; i < m_lDefeated.num; i++)
    {
        if (m_lDefeated[i]->m_nCount > 0)
        {
            nRows++;
        }
    }
    return nRows;
}

// PC 0x004660C0
void CPlayerStats::IncrementDeathCounter(int nAppearance)
{
    m_nKills++;
    for (int i = 0; i < m_lDefeated.num; i++)
    {
        if (m_lDefeated[i]->m_nAppearance == nAppearance)
        {
            m_lDefeated[i]->m_nCount++;
        }
    }
}

void CPlayerStats::IncrementSynergyCounter(int nSynergy)
{
    for (int i = 0; i < m_lSynergies.num; i++)
    {
        if (m_lSynergies[i]->m_nSynergy == nSynergy)
        {
            m_lSynergies[i]->m_nCount++;
            return;
        }
    }

    CSynergyStorage* pSynergy = new CSynergyStorage;
    pSynergy->m_nCount = 1;
    pSynergy->m_nSynergy = nSynergy;
    m_lSynergies.Add(pSynergy);
}

// PC 0x00466140
BOOL CPlayerStats::Save(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cKillList;
    CResList cSynergyList;
    CResList cScriptList;
    CResStruct cKillStruct;
    CResStruct cSynergyStruct;
    CResStruct cScriptStruct;
    int i;

    pRes->WriteFieldINT(pStruct, m_nKills, "Kills", 0);
    pRes->WriteFieldINT(pStruct, m_nRomance, "Romance", 0);
    pRes->WriteFieldINT(pStruct, m_nHits, "Hits", 0);
    pRes->WriteFieldINT(pStruct, m_nHitChances, "HitChances", 0);
    pRes->WriteFieldINT(pStruct, m_nSuccess, "Success", 0);
    pRes->WriteFieldINT(pStruct, m_nSuccessChances, "SuccessChances", 0);
    pRes->WriteFieldINT(pStruct, m_nHighScore, "HighScore", 0);

    pRes->AddList(&cKillList, pStruct, "KillList");
    for (i = 0; i < m_lDefeated.num; i++)
    {
        if (m_lDefeated[i] != NULL)
        {
            pRes->AddListElement(&cKillStruct, &cKillList, 0);
            m_lDefeated[i]->Save(pRes, &cKillStruct);
        }
    }

    pRes->AddList(&cSynergyList, pStruct, "SynergyList");
    for (i = 0; i < m_lSynergies.num; i++)
    {
        if (m_lSynergies[i] != NULL)
        {
            pRes->AddListElement(&cSynergyStruct, &cSynergyList, 0);
            m_lSynergies[i]->Save(pRes, &cSynergyStruct);
        }
    }

    BOOL bResult = pRes->AddList(&cScriptList, pStruct, "ScriptList");
    for (i = 0; i < m_lStatEntries.num; i++)
    {
        if (m_lSynergies[i] != NULL)
        {
            pRes->AddListElement(&cScriptStruct, &cScriptList, 0);
            bResult = m_lSynergies[i]->Save(pRes, &cScriptStruct);
        }
    }

    return bResult;
}

// PC 0x004666B0
BOOL CPlayerStats::Load(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cList;
    CResStruct cElement;
    BOOL bSuccess;
    unsigned long nCount;
    unsigned int i;

    m_nKills = pRes->ReadFieldINT(pStruct, "Kills", bSuccess, 0);
    m_nRomance = pRes->ReadFieldINT(pStruct, "Romance", bSuccess, 0);
    m_nHits = pRes->ReadFieldINT(pStruct, "Hits", bSuccess, 0);
    m_nHitChances = pRes->ReadFieldINT(pStruct, "HitChances", bSuccess, 0);
    m_nSuccess = pRes->ReadFieldINT(pStruct, "Success", bSuccess, 0);
    m_nSuccessChances = pRes->ReadFieldINT(pStruct, "SuccessChances", bSuccess, 0);
    m_nHighScore = pRes->ReadFieldINT(pStruct, "HighScore", bSuccess, 0);

    if (pRes->GetList(&cList, pStruct, "KillList"))
    {
        nCount = pRes->GetListCount(&cList);
        for (i = 0; i < nCount; i++)
        {
            if (pRes->GetListElement(&cElement, &cList, i))
            {
                BOOL bFound;
                CDefeatedCreature* pDefeated = new CDefeatedCreature;
                pDefeated->m_nAppearance = pRes->ReadFieldINT(&cElement, "App", bFound, 0);
                pDefeated->m_nCount = pRes->ReadFieldINT(&cElement, "Data", bFound, 0);
                m_lDefeated.Add(pDefeated);
            }
        }
    }

    if (pRes->GetList(&cList, pStruct, "SynergyList"))
    {
        nCount = pRes->GetListCount(&cList);
        for (i = 0; i < nCount; i++)
        {
            if (pRes->GetListElement(&cElement, &cList, i))
            {
                BOOL bFound;
                CSynergyStorage* pSynergy = new CSynergyStorage;
                pSynergy->m_nSynergy = pRes->ReadFieldINT(&cElement, "Syn", bFound, 0);
                pSynergy->m_nCount = pRes->ReadFieldINT(&cElement, "Data", bFound, 0);
                m_lSynergies.Add(pSynergy);
            }
        }
    }

    if (pRes->GetList(&cList, pStruct, "ScriptList"))
    {
        nCount = pRes->GetListCount(&cList);
        for (i = 0; i < nCount; i++)
        {
            if (pRes->GetListElement(&cElement, &cList, i))
            {
                BOOL bFound;
                CStatEntry* pEntry = new CStatEntry;
                pEntry->m_nRef = pRes->ReadFieldINT(&cElement, "Ref", bFound, 0);
                pEntry->m_nValue = pRes->ReadFieldINT(&cElement, "Data", bFound, 0);
                m_lStatEntries.Add(pEntry);
            }
        }
    }

    return TRUE;
}

// PC 0x00466A70
void CPlayerStats::Clean()
{
    for (int i = 0; i < m_lDefeated.num; i++)
    {
        delete m_lDefeated[i];
    }
    m_lDefeated.SetSize(0);
}

#include "exobase.h"
#include "resgff.h"
#include "twodimarray.h"
#include "nwclass.h"
#include "twodimarrays.h"
#include "nwsparty.h"
#include "factionmanager.h"
#include "nwrules.h"
#include "nwsobject.h"
// PC 0x005AD1E0 GOG 0x005AD250 Xbox 0x00265360
CFactionManager::CFactionManager()
{
    m_pPlayer = NULL;
    m_pHostile1 = NULL;
    m_pHostile2 = NULL;
    m_pFriendly1 = NULL;
    m_pFriendly2 = NULL;
    m_pInsane = NULL;
    m_pNeutral = NULL;
    m_pFactionList = new CExoArrayList<CSWSFaction*>(0);
    m_nNPCFactionCount = 0;
    m_pNPCReputations = NULL;
}
// PC 0x005AD250 GOG 0x005AD2C0 Xbox 0x002653B0
CFactionManager::~CFactionManager()
{
    if (m_pFactionList != NULL)
    {
        for (int i = 0; i < m_pFactionList->num; i++)
        {
            CSWSFaction* pFaction = m_pFactionList->element[i];
            if (pFaction != NULL)
            {
                delete pFaction;
            }
        }
        delete m_pFactionList;
    }
    if (m_pNPCReputations != NULL)
    {
        delete m_pNPCReputations;
        m_pNPCReputations = NULL;
    }
}
// PC 0x005ACB80 GOG 0x005ACBF0 Xbox 0x00264D80
BOOL CFactionManager::GetIsNPCFaction(int nFaction)
{
    return nFaction >= 1 && nFaction <= m_nNPCFactionCount;
}
// PC 0x005ACBA0 GOG 0x005ACC10 Xbox 0x00264DA0
void CFactionManager::ResolveFactionName(const CExoString& sName,
                                         CSWSFaction* pFaction)
{
    if (sName.CompareNoCase("player"))
    {
        m_pPlayer = pFaction;
    }
    else if (sName.CompareNoCase("hostile_1"))
    {
        m_pHostile1 = pFaction;
    }
    else if (sName.CompareNoCase("friendly_1"))
    {
        m_pFriendly1 = pFaction;
    }
    else if (sName.CompareNoCase("hostile_2"))
    {
        m_pHostile2 = pFaction;
    }
    else if (sName.CompareNoCase("friendly_2"))
    {
        m_pFriendly2 = pFaction;
    }
    else if (sName.CompareNoCase("neutral"))
    {
        m_pNeutral = pFaction;
    }
    else if (sName.CompareNoCase("insane"))
    {
        m_pInsane = pFaction;
    }
}
// PC 0x005ACC70 GOG 0x005ACCE0 Xbox 0x00264E70
void CFactionManager::DeleteFaction(int nFaction)
{
    if (m_pFactionList != NULL)
    {
        CSWSFaction* pFaction = m_pFactionList->element[nFaction];
        if (pFaction != NULL)
        {
            delete pFaction;
            m_pFactionList->element[nFaction] = NULL;
        }
    }
}

// Dead code: not in the PC executable
int CFactionManager::GetFactionIdByName(const CExoString& sName)
{
    if (sName.CompareNoCase("hostile_1"))
    {
        return STANDARD_FACTION_HOSTILE_1;
    }
    if (sName.CompareNoCase("friendly_1"))
    {
        return STANDARD_FACTION_FRIENDLY_1;
    }
    if (sName.CompareNoCase("friendly_2"))
    {
        return STANDARD_FACTION_FRIENDLY_2;
    }
    if (sName.CompareNoCase("hostile_2"))
    {
        return STANDARD_FACTION_HOSTILE_2;
    }
    if (sName.CompareNoCase("neutral"))
    {
        return STANDARD_FACTION_NEUTRAL;
    }
    if (sName.CompareNoCase("hostile_2"))
    {
        return STANDARD_FACTION_INSANE;
    }

    if (m_pFactionList != NULL)
    {
        for (int i = 0; i < m_pFactionList->num; i++)
        {
            CSWSFaction* pFaction = m_pFactionList->element[i];
            if (pFaction != NULL && pFaction->m_sName == sName)
            {
                return i;
            }
        }
    }
    return 0;
}
// PC 0x005AD130 GOG 0x005AD1A0 Xbox 0x002652B0
BOOL CFactionManager::SaveReputations(CResGFF* pRes, CResList* pList)
{
    CResStruct stRep;
    unsigned long nElement = 0;
    for (int i = 0; i <= m_nNPCFactionCount; i++)
    {
        for (int j = 0; j <= m_nNPCFactionCount; j++)
        {
            int nReputation = GetNPCFactionReputation(j, i);
            if (nReputation != 100)
            {
                pRes->AddListElement(&stRep, pList, nElement);
                pRes->WriteFieldDWORD(&stRep, i, "FactionID1");
                pRes->WriteFieldDWORD(&stRep, j, "FactionID2");
                pRes->WriteFieldDWORD(&stRep, nReputation, "FactionRep");
                nElement++;
            }
        }
    }
    return TRUE;
}
// PC 0x005ACCB0 GOG 0x005ACD20 Xbox 0x00264EB0
CSWSFaction* CFactionManager::GetFaction(int nFaction)
{
    if (nFaction < 0 || nFaction >= m_pFactionList->num)
    {
        return NULL;
    }
    return m_pFactionList->element[nFaction];
}
// PC 0x005ACCD0 GOG 0x005ACD40 Xbox 0x00264ED0
void CFactionManager::SetNPCFactionReputation(int nFaction1, int nFaction2,
                                              int nReputation)
{
    if (nFaction2 >= 1 && nFaction2 <= m_nNPCFactionCount && nFaction1 >= 0 &&
        nFaction1 <= m_nNPCFactionCount)
    {
        if (nReputation > CSWSObject::REPUTATION_MAX)
        {
            nReputation = CSWSObject::REPUTATION_MAX;
        }
        else if (nReputation < 0)
        {
            nReputation = CSWSObject::REPUTATION_MIN;
        }
        int nIndex = nFaction1 * m_nNPCFactionCount + nFaction2 - 1;
        if (nIndex < m_pNPCReputations->num)
        {
            m_pNPCReputations->element[nIndex] = nReputation;
        }
    }
}
// PC 0x005ACD20 GOG 0x005ACD90 Xbox 0x00264F20
int CFactionManager::GetNPCFactionReputation(int nFaction1, int nFaction2)
{
    if (!GetIsNPCFaction(nFaction1) && !GetIsNPCFaction(nFaction2))
    {
        return 50;
    }
    if (GetIsNPCFaction(nFaction1) || !GetIsNPCFaction(nFaction2))
    {
        int nIndex = nFaction2 * m_nNPCFactionCount + nFaction1 - 1;
        if (nIndex >= 0 && nIndex < m_pNPCReputations->num)
        {
            return m_pNPCReputations->element[nIndex];
        }
        return 50;
    }
    return GetNPCFactionReputation(nFaction2, nFaction1);
}
// PC 0x005ACD90 GOG 0x005ACE00 Xbox 0x00264F90
BOOL CFactionManager::LoadFactions(BOOL bAppend)
{
    CExoString sName;
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    EXOXBOXASSERT(p2DArrays->m_pRepute);
    C2DA* pFactions = p2DArrays->m_pRepute;
    int nNumRows = pFactions->m_nNumRows;
    int i = 0;

    if (bAppend)
    {
        CExoArrayList<CSWSFaction*>* pFactionList = m_pFactionList;
        i = pFactionList->num;
    }
    for (; i < nNumRows; i++)
    {
        {
            CExoString sLabel("LABEL");
            pFactions->GetCExoStringEntry(i, sLabel, &sName);
        }
        CSWSFaction* pFaction = new CSWSFaction;
        pFaction->m_sName = sName;
        pFaction->m_bGlobal = TRUE;
        pFaction->m_nParentFactionId = -1;
        ResolveFactionName(sName, pFaction);
    }
    return TRUE;
}
// PC 0x005ACEC0 GOG 0x005ACF30 Xbox 0x00265080
BOOL CFactionManager::LoadFactionsFromSaveGame(CResGFF* pRes, CResList* pList)
{
    CResStruct stFaction;
    CExoString sName;
    BOOL bSuccess = TRUE;
    int nCount = pRes->GetListCount(pList);

    for (int i = 0; i < nCount && bSuccess; i++)
    {
        pRes->GetListElement(&stFaction, pList, i);
        {
            CExoString sDefault("");
            sName = pRes->ReadFieldCExoString(&stFaction, "FactionName",
                                              bSuccess, sDefault);
        }
        int nParentID =
            pRes->ReadFieldDWORD(&stFaction, "FactionParentID", bSuccess);
        BOOL bGlobal =
            pRes->ReadFieldWORD(&stFaction, "FactionGlobal", bSuccess);
        if (!bSuccess)
        {
            bGlobal = TRUE;
            bSuccess = TRUE;
        }
        CSWSFaction* pFaction = new CSWSFaction;
        pFaction->m_sName = sName;
        pFaction->m_bGlobal = bGlobal;
        pFaction->m_nParentFactionId = nParentID;
        ResolveFactionName(sName, pFaction);
    }
    BOOL bLoaded = LoadFactions(TRUE);
    return bSuccess && bLoaded;
}
// PC 0x005AD090 GOG 0x005AD100 Xbox 0x00265210
BOOL CFactionManager::SaveFactions(CResGFF* pRes, CResList* pList)
{
    CResStruct stFaction;
    for (int i = 0; i < m_nNPCFactionCount + 1; i++)
    {
        CSWSFaction* pFaction = GetFaction(i);
        pRes->AddListElement(&stFaction, pList, i);
        pRes->WriteFieldCExoString(&stFaction, pFaction->m_sName,
                                   "FactionName");
        pRes->WriteFieldDWORD(&stFaction, pFaction->m_nParentFactionId,
                              "FactionParentID");
        pRes->WriteFieldWORD(&stFaction, pFaction->m_bGlobal, "FactionGlobal");
    }
    return TRUE;
}
// PC 0x005AD2E0 GOG 0x005AD350 Xbox 0x00265440
BOOL CFactionManager::LoadReputations()
{
    int nEntries = m_nNPCFactionCount * (m_nNPCFactionCount + 1);
    BOOL bSuccess = TRUE;

    if (m_pNPCReputations != NULL)
    {
        delete m_pNPCReputations;
    }
    m_pNPCReputations = new CExoArrayList<int>(0);
    for (int i = 0; i < nEntries; i++)
    {
        m_pNPCReputations->Add(100);
    }
    m_pNPCReputations->SetSize(m_pNPCReputations->num);

#ifdef _XBOX
    CTwoDimArrays* pArraysForRepute = g_pRules->m_p2DArrays;
    EXOXBOXASSERT(pArraysForRepute->m_pRepute);
    C2DA* pRepute = pArraysForRepute->m_pRepute;
#else
    C2DA* pRepute = g_pRules->m_p2DArrays->m_pRepute;
#endif
    int nNumRows = pRepute->m_nNumRows;
    int nNumColumns = pRepute->m_nNumColumns;
    int nReputation;

    for (int nRow = 0; bSuccess && nRow <= nNumRows; nRow++)
    {
        for (int nColumn = 0; bSuccess && nColumn < nNumColumns; nColumn++)
        {
            bSuccess = pRepute->GetINTEntry(nRow, nColumn, &nReputation);
            SetNPCFactionReputation(nRow, nColumn, nReputation);
        }
    }
    return bSuccess;
}
// PC 0x005AD4E0 GOG 0x005AD550 Xbox 0x00265630
BOOL CFactionManager::LoadReputationsFromSaveGame(CResGFF* pRes, CResList* pList)
{
    BOOL bSuccess;
    CResStruct stRep;

    LoadReputations();
    bSuccess = TRUE;
    int nCount = pRes->GetListCount(pList);
    for (int i = 0; bSuccess && i <= nCount; i++)
    {
        pRes->GetListElement(&stRep, pList, i);
        int nFaction1 = pRes->ReadFieldDWORD(&stRep, "FactionID1", bSuccess);
        int nFaction2 = pRes->ReadFieldDWORD(&stRep, "FactionID2", bSuccess);
        int nReputation =
            pRes->ReadFieldDWORD(&stRep, "FactionRep", bSuccess);
        SetNPCFactionReputation(nFaction1, nFaction2, nReputation);
    }
    return bSuccess;
}
// PC 0x005AD5E0 GOG 0x005AD650 Xbox 0x00265730
void CFactionManager::CreateDefaultFactions()
{
    m_pPlayer = new CSWSFaction;
    m_pHostile1 = new CSWSFaction;
    m_pHostile2 = new CSWSFaction;
    m_pFriendly1 = new CSWSFaction;
    m_pFriendly2 = new CSWSFaction;
    m_pNeutral = new CSWSFaction;
    m_pInsane = new CSWSFaction;

    int nEntries = m_nNPCFactionCount * (m_nNPCFactionCount + 1);
    m_pNPCReputations = new CExoArrayList<int>(0);
    m_pNPCReputations->Add(0);
    for (int i = 1; i < nEntries; i++)
    {
        m_pNPCReputations->Add(100);
    }
    m_pNPCReputations->SetSize(m_pNPCReputations->num);
}

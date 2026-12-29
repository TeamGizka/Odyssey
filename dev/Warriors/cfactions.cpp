///////////////////////////////////////////////////////////////////////////////
//  cfactions.cpp
//
//  The reputations between the factions: the table of repute.2da, and the
//  reputations the game changed since.
///////////////////////////////////////////////////////////////////////////////

#include "cfactions.h"
#include "exobase.h"
#include "exo2da.h"
#include "resgff.h"

// PC 0x00455DB0
void CFactionsOverrideList::Clean()
{
    while (GetHeadPos())
    {
        delete (CFactionsOverride*)RemoveHead();
    }
}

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
//
//
//
//
//
//
//

// PC 0x00455DD0
void CFactions::Init()
{
    CExoString sValue;
    C2DA* pRepute = new C2DA("repute", FALSE);
    pRepute->Load2DArray();

    m_nNumFactions = pRepute->GetNumColumns();
    m_nNumOtherFactions = pRepute->GetNumRows();
    EXOWARNING(m_nNumFactions == m_nNumOtherFactions, NULL);

    // the first column holds the labels
    m_nNumFactions--;
    m_pReputations = new unsigned char[m_nNumFactions * m_nNumOtherFactions];

    for (int nFaction = 0; nFaction < m_nNumFactions; nFaction++)
    {
        for (int nOtherFaction = 0; nOtherFaction < m_nNumOtherFactions; nOtherFaction++)
        {
            int nValue;
            int nReputation = pRepute->GetINTEntry(nOtherFaction, nFaction + 1, &nValue) ? nValue : 0;
            m_pReputations[nOtherFaction * m_nNumFactions + nFaction] = nReputation;
        }
    }

    delete pRepute;
}

// PC 0x00455F10
void CFactions::Clean()
{
    delete[] m_pReputations;
    m_lOverrides.Clean();
}

// PC 0x00455F40
unsigned char CFactions::GetReputation(int nFaction, int nOtherFaction) const
{
    if (nFaction < 1 || nOtherFaction < 0)
    {
        return REPUTATION_NEUTRAL;
    }
    if (nFaction - 1 > m_nNumFactions || nOtherFaction > m_nNumOtherFactions)
    {
        return REPUTATION_NEUTRAL;
    }
    return m_pReputations[nOtherFaction * m_nNumFactions + nFaction - 1];
}

// PC 0x00455F90
void CFactions::SetReputation(int nFaction, int nOtherFaction, unsigned char nReputation)
{
    if (nFaction - 1 > m_nNumFactions || nOtherFaction > m_nNumOtherFactions)
    {
        return;
    }
    m_pReputations[nOtherFaction * m_nNumFactions + nFaction - 1] = nReputation;

    CFactionsOverride* pOverride = (CFactionsOverride*)m_lOverrides.GetHead();
    CExoLinkedListNode* pPosition = m_lOverrides.GetHeadPos();
    while (pOverride)
    {
        if (pOverride->m_nFaction == nFaction && pOverride->m_nOtherFaction == nOtherFaction)
        {
            pOverride->m_nReputation = nReputation;
            return;
        }
        pOverride = (CFactionsOverride*)m_lOverrides.GetNext(pPosition);
    }
    pOverride = new CFactionsOverride();
    pOverride->m_nFaction = nFaction;
    pOverride->m_nOtherFaction = nOtherFaction;
    pOverride->m_nReputation = nReputation;
    m_lOverrides.AddTail(pOverride);
}

int CFactions::GetFirstHostileFaction(int nFaction)
{
    for (int i = 1; i < m_nNumFactions; i++)
    {
        if (i != nFaction && m_pReputations[i * m_nNumFactions + nFaction - 1] == 0)
        {
            return i;
        }
    }
    return -1;
}

// PC 0x00456030
void CFactions::LoadOverrideList(CResGFF* pGFF)
{
    Clean();
    Init();

    CResStruct cTopStruct;
    CResStruct cFactionStruct;
    CResList cFactionList;
    BOOL bSuccess;

    if (!pGFF->GetTopLevelStruct(&cTopStruct))
    {
        return;
    }
    if (!pGFF->GetList(&cFactionList, &cTopStruct, "FactionList"))
    {
        return;
    }

    int nCount = pGFF->GetListCount(&cFactionList);
    for (int i = 0; i < nCount; i++)
    {
        if (!pGFF->GetListElement(&cFactionStruct, &cFactionList, i))
        {
            break;
        }
        int nFaction = pGFF->ReadFieldDWORD(&cFactionStruct, "FactionPC", bSuccess, 0);
        int nOtherFaction = pGFF->ReadFieldDWORD(&cFactionStruct, "FactionPCA", bSuccess, 0);
        unsigned char nReputation = pGFF->ReadFieldBYTE(&cFactionStruct, "FactionRep", bSuccess, 0);
        SetReputation(nFaction, nOtherFaction, nReputation);
    }
}

// PC 0x00456160
void CFactions::SaveOverrideList(CResGFF* pGFF)
{
    CResStruct cTopStruct;
    CResStruct cFactionStruct;
    CResList cFactionList;

    if (!pGFF->GetTopLevelStruct(&cTopStruct))
    {
        return;
    }
    if (!pGFF->AddList(&cFactionList, &cTopStruct, "FactionList"))
    {
        return;
    }

    CFactionsOverride* pOverride = (CFactionsOverride*)m_lOverrides.GetHead();
    CExoLinkedListNode* pPosition = m_lOverrides.GetHeadPos();
    while (pOverride)
    {
        if (!pGFF->AddListElement(&cFactionStruct, &cFactionList, 0))
        {
            break;
        }
        if (pOverride->m_nFaction)
        {
            pGFF->WriteFieldDWORD(&cFactionStruct, pOverride->m_nFaction, "FactionPC");
        }
        if (pOverride->m_nOtherFaction)
        {
            pGFF->WriteFieldDWORD(&cFactionStruct, pOverride->m_nOtherFaction, "FactionPCA");
        }
        unsigned char nReputation = pOverride->m_nReputation;
        if (nReputation)
        {
            pGFF->WriteFieldBYTE(&cFactionStruct, nReputation, "FactionRep");
        }
        pOverride = (CFactionsOverride*)m_lOverrides.GetNext(pPosition);
    }
}

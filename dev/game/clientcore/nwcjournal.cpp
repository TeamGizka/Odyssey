#include "exobase.h"
#include "nwcjournal.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "exotlktable.h"
#include "worldtimer.h"
#include "nwsplayer.h"
#include "clientexoappinternal.h"
#include "guiingame.h"
#include "nwmessage.h"
#include "swguiingame.h"

#include "nwcjournalinl.h"

const unsigned long CSWCJournal::STRREF_CSWCJOURNAL_QUESTENTRYADDED = 32296;
const unsigned long CSWCJournal::STRREF_CSWCJOURNAL_WORLDENTRYADDED = 0;
// PC 0x006CBC00 GOG 0x006CB900 Xbox 0x0008D0E0
void CSWCSortedJournalArrayList::SortList()
{
    int (CSWCSortedJournalArrayList::*pfnCompare)(int, int);
    if (m_nSortBy == SORT_BY_DATE)
    {
        pfnCompare = &CSWCSortedJournalArrayList::SortItemsByDate;
    }
    else if (m_nSortBy == SORT_BY_NAME)
    {
        pfnCompare = &CSWCSortedJournalArrayList::SortItemsByName;
    }
    else if (m_nSortBy == SORT_BY_PRIORITY)
    {
        pfnCompare = &CSWCSortedJournalArrayList::SortItemsByPriority;
    }
    else
    {
        pfnCompare = &CSWCSortedJournalArrayList::SortItemsByPlanet;
    }

    int nCount = m_lstEntries.num;
    for (int i = 0; i < nCount; i++)
    {
        int nBest = i;
        for (int j = i + 1; j < nCount; j++)
        {
            if ((this->*pfnCompare)(m_lstOrder.element[nBest],
                                    m_lstOrder.element[j]) < 0)
            {
                nBest = j;
            }
        }
        int* pOrder = m_lstOrder.element;
        int nSwap = pOrder[i];
        pOrder[i] = pOrder[nBest];
        m_lstOrder.element[nBest] = nSwap;
    }
    m_bHasChanged = TRUE;
}

CWorldJournalEntry::~CWorldJournalEntry()
{
}
// PC 0x006CB480 GOG 0x006CB180 Xbox 0x0008C760
void CSWCJournal::EnableSort()
{
    m_bSortEnabled = 1;
}
// PC 0x006CB490 GOG 0x006CB190 Xbox 0x0008C770
void CSWCJournal::DisableSort()
{
    m_bSortEnabled = 0;
}
// PC 0x006CB5A0 GOG 0x006CB2A0 Xbox 0x0008C810
int CSWCSortedJournalArrayList::SortItemsByDate(int nFirst, int nSecond)
{
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    return pApp->GetWorldTimer()->CompareWorldTimes(
        m_lstEntries[nFirst].m_nDate,
        m_lstEntries[nFirst].m_nTime,
        m_lstEntries[nSecond].m_nDate,
        m_lstEntries[nSecond].m_nTime);
}
// PC 0x006CB5E0 GOG 0x006CB2E0 Xbox 0x0008C850
int CSWCSortedJournalArrayList::SortItemsByName(int nFirst, int nSecond)
{
    CExoString sFirst;
    CExoString sSecond;
    int nLanguage = g_pAppManager->m_pClientExoApp->GetClientLanguage();
    m_lstEntries[nFirst].m_lsName.GetString(nLanguage, &sFirst, 0);
    m_lstEntries[nSecond].m_lsName.GetString(nLanguage, &sSecond, 0);
    if (sFirst < sSecond)
    {
        return 1;
    }
    if (sFirst > sSecond)
    {
        return -1;
    }
    return 0;
}
// PC 0x006CB720 GOG 0x006CB420 Xbox 0x0008C920
int CSWCSortedJournalArrayList::SortItemsByPriority(int nFirst, int nSecond)
{
    unsigned long nFirstPriority = m_lstEntries.element[nFirst].m_nPriority;
    unsigned long nSecondPriority = m_lstEntries.element[nSecond].m_nPriority;
    if (nFirstPriority > nSecondPriority)
    {
        return -1;
    }
    if (nFirstPriority < nSecondPriority)
    {
        return 1;
    }
    return SortItemsByDate(nFirst, nSecond);
}
// PC 0x006CB770 GOG 0x006CB470 Xbox 0x0008C970
int CSWCSortedJournalArrayList::SortItemsByPlanet(int nFirst, int nSecond)
{
    int nFirstPlanet = m_lstEntries.element[nFirst].m_nPlanetID;
    int nSecondPlanet = m_lstEntries.element[nSecond].m_nPlanetID;
    if (nFirstPlanet > nSecondPlanet)
    {
        return 1;
    }
    if (nFirstPlanet < nSecondPlanet)
    {
        return -1;
    }
    return SortItemsByDate(nFirst, nSecond);
}

// Dead code: not in the PC executable
void CSWCSortedJournalArrayList::UpdateEntry(int nIndex, const SJournalEntry& entry)
{
    m_lstEntries[nIndex].m_lsName = entry.m_lsName;
    m_lstEntries[nIndex].m_lsText = entry.m_lsText;
    m_lstEntries[nIndex].m_nDate = entry.m_nDate;
    m_lstEntries[nIndex].m_nTime = entry.m_nTime;
    m_lstEntries[nIndex].m_nState = entry.m_nState;
    m_lstEntries[nIndex].m_nPriority = entry.m_nPriority;
    m_lstEntries[nIndex].m_nPicture = entry.m_nPicture;
    m_lstEntries[nIndex].m_bCompleted = entry.m_bCompleted;
    m_lstEntries[nIndex].m_nPlotIndex = entry.m_nPlotIndex;
    m_lstEntries[nIndex].m_nPlanetID = entry.m_nPlanetID;
    m_lstEntries[nIndex].m_nXP = entry.m_nXP;
}
// PC 0x006CB7C0 GOG 0x006CB4C0 Xbox 0x0008C9C0
void CSWCJournal::Remove(const CExoString& sTag)
{
    int nActive = m_lstActive.m_lstEntries.num;
    for (int i = 0; i < nActive; i++)
    {
        if (m_lstActive.m_lstEntries.element[i].m_sPlotID == sTag)
        {
            m_lstActive.m_lstEntries.DelIndex(i);
            for (int j = 0; j < nActive; j++)
            {
                if (m_lstActive.m_lstOrder.element[j] == i)
                {
                    m_lstActive.m_lstOrder.DelIndex(j);
                    nActive = m_lstActive.m_lstOrder.num;
                }
                if (j != nActive)
                {
                    if (m_lstActive.m_lstOrder.element[j] > i)
                    {
                        m_lstActive.m_lstOrder.element[j]--;
                    }
                }
            }
            m_lstActive.m_bHasChanged = TRUE;
            return;
        }
    }
    int nDone = m_lstDone.m_lstEntries.num;
    for (int k = 0; k < nDone; k++)
    {
        if (m_lstDone.m_lstEntries.element[k].m_sPlotID == sTag)
        {
            m_lstDone.m_lstEntries.DelIndex(k);
            for (int m = 0; m < nDone; m++)
            {
                if (m_lstDone.m_lstOrder.element[m] == k)
                {
                    m_lstDone.m_lstOrder.DelIndex(m);
                    nDone = m_lstDone.m_lstOrder.num;
                }
                if (m != nDone)
                {
                    if (m_lstDone.m_lstOrder.element[m] > k)
                    {
                        int& nEntry = m_lstDone.m_lstOrder.element[m];
                        nEntry--;
                    }
                }
            }
            m_lstDone.m_bHasChanged = TRUE;
            return;
        }
    }
}
// PC 0x006CB930 GOG 0x006CB630 Xbox 0x0008CB30
void CSWCJournal::SetJournalPicture(const CExoString& sTag, int nPicture)
{
    int nDone = m_lstDone.m_lstEntries.num;
    for (int i = 0; i < nDone; i++)
    {
        if (m_lstDone.m_lstEntries[i].m_sPlotID == sTag)
        {
            m_lstDone.m_lstEntries[i].m_nPicture =
                (unsigned short)nPicture;
            m_lstDone.m_lstEntries[i].m_bNew = 1;
            m_lstDone.m_bHasChanged = TRUE;
            return;
        }
    }
    CExoArrayList<SJournalEntry>* pActive = &m_lstActive.m_lstEntries;
    int nActive = pActive->num;
    for (int j = 0; j < nActive; j++)
    {
        if (pActive->element[j].m_sPlotID == sTag)
        {
            pActive->element[j].m_nPicture = (unsigned short)nPicture;
            pActive->element[j].m_bNew = 1;
            m_lstActive.m_bHasChanged = TRUE;
            return;
        }
    }
}
// PC 0x006CB9E0 GOG 0x006CB6E0 Xbox 0x0008CBE0
CSWJournalEntry* CSWCJournal::GetActiveEntryAt(int nIndex)
{
    if (nIndex >= 0 && nIndex < m_lstActive.m_lstEntries.num)
    {
        return (CSWJournalEntry*)&m_lstActive.m_lstEntries
            [m_lstActive.m_lstOrder[nIndex]];
    }
    return 0;
}
// PC 0x006CBA10 GOG 0x006CB710 Xbox 0x0008CC10
CSWJournalEntry* CSWCJournal::GetDoneEntryAt(int nIndex)
{
    if (nIndex >= 0 && nIndex < m_lstDone.m_lstEntries.num)
    {
        return (CSWJournalEntry*)&m_lstDone.m_lstEntries
            [m_lstDone.m_lstOrder[nIndex]];
    }
    return 0;
}
// PC 0x005ED200 GOG 0x005ED1E0 Xbox 0x0015C390
int CSWCJournal::GetNumActiveEntries()
{
    return m_lstActive.m_lstEntries.num;
}
// PC 0x006CB4A0 GOG 0x006CB1A0 Xbox 0x0014A260
int CSWCJournal::GetNumDoneEntries()
{
    return m_lstDone.m_lstEntries.num;
}
// PC 0x006CBCE0 GOG 0x006CB9E0 Xbox 0x0008D630
void CSWCJournal::Add(SJournalEntry entry, unsigned short nFlags)
{
    int nDoneCount = m_lstDone.m_lstEntries.num;
    int i = 0;
    BOOL bDone = entry.m_bCompleted;
    BOOL bFound = FALSE;
    int nActiveCount = m_lstActive.m_lstEntries.num;
    SJournalEntry existing;
    CExoString sMessage;

    if (bDone == TRUE)
    {
        for (i = 0; i < nActiveCount && bFound == FALSE; i++)
        {
            if (m_lstActive.m_lstEntries.element[i].m_sPlotID ==
                entry.m_sPlotID)
            {
                existing = m_lstActive.m_lstEntries.element[i];
                Remove(entry.m_sPlotID);
                bFound = TRUE;
            }
        }
    }
    else
    {
        for (i = 0; i < nDoneCount && bFound == FALSE; i++)
        {
            if (m_lstDone.m_lstEntries.element[i].m_sPlotID == entry.m_sPlotID)
            {
                existing = m_lstDone.m_lstEntries.element[i];
                Remove(entry.m_sPlotID);
                bFound = TRUE;
            }
        }
    }
    if (bFound != FALSE)
    {
        existing.Update(entry, nFlags);
        entry = existing;
    }

    if (bDone == TRUE)
    {
        for (i = 0; i < nDoneCount; i++)
        {
            if (m_lstDone.m_lstEntries.element[i].m_sPlotID == entry.m_sPlotID)
            {
                m_lstDone.m_lstEntries[i].Update(entry, nFlags);
                if (m_bSortEnabled)
                {
                    m_lstDone.SortList();
                }
                return;
            }
        }
    }
    else
    {
        for (i = 0; i < nActiveCount; i++)
        {
            if (m_lstActive.m_lstEntries.element[i].m_sPlotID ==
                entry.m_sPlotID)
            {
                m_lstActive.m_lstEntries[i].Update(entry, nFlags);
                if (m_bSortEnabled)
                {
                    m_lstActive.SortList();
                }
                return;
            }
        }
    }

    if (bFound == FALSE && (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_NEW) == 0)
    {
        sMessage.Format(
            "Journal Crash! Partial Update on non-existant entry; plot:%s "
            "flags:%i",
            entry.m_sPlotID.CStr(), nFlags);
        EXOXBOXASSERT(0);
    }

    if (bDone == TRUE)
    {
        int nIndex = m_lstDone.m_lstEntries.num;
        m_lstDone.m_lstEntries.Add(entry);
        m_lstDone.m_lstOrder.Add(nIndex);
        if (m_bSortEnabled)
        {
            m_lstDone.SortList();
        }
    }
    else
    {
        int nIndex = m_lstActive.m_lstEntries.num;
        m_lstActive.m_lstEntries.Add(entry);
        m_lstActive.m_lstOrder.Add(nIndex);
        if (m_bSortEnabled)
        {
            m_lstActive.SortList();
        }
    }
}
// PC 0x006CC1D0 GOG 0x006CBED0 Xbox 0x0008DAF0
void CSWCJournal::ClearAll()
{
    m_lstDone.m_lstEntries.SetSize(0);
    m_lstDone.m_lstOrder.SetSize(0);
    m_lstActive.m_lstEntries.SetSize(0);
    m_lstActive.m_lstOrder.SetSize(0);
}
// PC 0x006CC270 GOG 0x006CBF70 Xbox 0x0008D1C0
void CSWCJournal::CallFullUpdateComplete()
{
    m_lstActive.SortList();
    m_lstDone.SortList();
}
// PC 0x006CC290 GOG 0x006CBF90 Xbox 0x0008D1E0
void CSWCJournal::SetActiveSortBy(int nSortBy)
{
    if (nSortBy == CSWCSortedJournalArrayList::SORT_BY_DATE ||
        nSortBy == CSWCSortedJournalArrayList::SORT_BY_NAME ||
        nSortBy == CSWCSortedJournalArrayList::SORT_BY_PRIORITY ||
        nSortBy == CSWCSortedJournalArrayList::SORT_BY_PLANET)
    {
        m_lstActive.m_nSortBy = nSortBy;
        if (m_bSortEnabled)
        {
            m_lstActive.SortList();
        }
    }
}
// PC 0x006CC2C0 GOG 0x006CBFC0 Xbox 0x0008D210
void CSWCJournal::SetDoneSortBy(int nSortBy)
{
    if (nSortBy == CSWCSortedJournalArrayList::SORT_BY_DATE ||
        nSortBy == CSWCSortedJournalArrayList::SORT_BY_NAME ||
        nSortBy == CSWCSortedJournalArrayList::SORT_BY_PRIORITY ||
        nSortBy == CSWCSortedJournalArrayList::SORT_BY_PLANET)
    {
        m_lstDone.m_nSortBy = nSortBy;
        if (m_bSortEnabled)
        {
            m_lstDone.SortList();
        }
    }
}

// Dead code: not in the PC executable
void CSWCJournal::SetJournalPageOpen()
{
    CSWCMessage* pMessage = g_pAppManager->m_pClientExoApp->GetSWCMessage();

    if (pMessage != NULL)
    {
        pMessage->SendPlayerToServerJournalMessage_QuestScreenOpen();
    }
}

// Dead code: not in the PC executable
void CSWCJournal::SetJournalPageClosed()
{
    CSWCMessage* pMessage = g_pAppManager->m_pClientExoApp->GetSWCMessage();

    if (pMessage != NULL)
    {
        pMessage->SendPlayerToServerJournalMessage_QuestScreenClosed();
    }
}
// PC 0x006CC2F0 GOG 0x006CBFF0 Xbox 0x0008DB40
void CSWCJournal::JournalUpdated(BOOL bFromServer, BOOL bActive,
                                 const CExoString& sMessage)
{
    if (g_pAppManager->m_pClientExoApp->GetLoadBarState() != 0 &&
        bFromServer != FALSE)
    {
        CSWCJournalPendingUpdate update;
        update.m_sTag = sMessage;
        update.m_bActive = bActive;
        m_lstPendingUpdates.Add(update);
    }
    else
    {
        CSWCCMessageData* pData = new CSWCCMessageData;
        pData->SetString(0, sMessage);
        {
            CExoString sEmpty("");
            CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
            pClient->AddFeedbackMessage(FEEDBACK_MESSAGE_JOURNAL_UPDATED, pData, sEmpty);
        }
        g_pAppManager->m_pClientExoApp->GetInGameGui()->UpdateStatus(0, 0);
        if (bActive != FALSE)
        {
            g_pAppManager->m_pClientExoApp->GetInGameGui()->UpdateStatus(102, 0);
        }
        else
        {
            g_pAppManager->m_pClientExoApp->GetInGameGui()->UpdateStatus(101, 0);
        }
        g_bOverrideJournalSortType = TRUE;
#ifdef _XBOX
        CExoIni cIni;
        CExoString sJournalPage;
        sJournalPage.Format("%d", bActive);
        {
            CExoString sKey("JournalPage");
            CExoString sSection("Profile");
            CExoString sFileName("d:\\swplayer.ini");
            cIni.WriteIniEntry(sJournalPage, sFileName, sSection, sKey);
        }
#endif
    }
}

// Dead code: not in the PC executable
void CSWCJournal::CheckForUpdates()
{
    if (g_pAppManager->m_pClientExoApp->GetLoadBarState() != 0)
    {
        return;
    }
    for (int i = 0; i < m_lstPendingUpdates.num; i++)
    {
        JournalUpdated(1, m_lstPendingUpdates[i].m_bActive,
                       m_lstPendingUpdates[i].m_sTag);
    }
    m_lstPendingUpdates.SetSize(0);
}
// PC 0x006CC470 GOG 0x006CC170 Xbox 0x0008DD00
CSWCWorldJournal::CSWCWorldJournal() : m_lstEntries(0), m_lstOrder(0)
{
    m_nSortBy = 0;
    m_bChanged = 0;
}
// PC 0x006CC4B0 GOG 0x006CC1B0 Xbox 0x0008DD20
CSWCWorldJournal::~CSWCWorldJournal()
{
}
// PC 0x006CC530 GOG 0x006CC230 Xbox 0x0008D240
void CSWCWorldJournal::DeleteEntryStrRef(unsigned long nStrRef)
{
    int nCount = m_lstEntries.num;
    for (int i = 0; i < nCount; i++)
    {
        if (m_lstEntries.element[i].m_bStringRef &&
            m_lstEntries.element[i].m_nIndex == nStrRef)
        {
            m_lstEntries.DelIndex(i);
            for (int j = 0; j < nCount; j++)
            {
                if (m_lstOrder.element[j] == i)
                {
                    m_lstOrder.DelIndex(j);
                    nCount = m_lstOrder.num;
                }
                if (j != nCount)
                {
                    if (m_lstOrder.element[j] > i)
                    {
                        m_lstOrder.element[j]--;
                    }
                }
            }
        }
    }
    m_bChanged = 1;
}
// PC 0x006CC5D0 GOG 0x006CC2D0 Xbox 0x0008D2E0
void CSWCWorldJournal::DeleteEntry(unsigned long nId)
{
    int nCount = m_lstEntries.num;
    for (int i = 0; i < nCount; i++)
    {
        if (!m_lstEntries.element[m_lstOrder.element[i]].m_bStringRef &&
            m_lstEntries.element[m_lstOrder.element[i]].m_nIndex == nId)
        {
            m_lstEntries.DelIndex(m_lstOrder.element[i]);
            int nRemoved = m_lstOrder.element[i];
            m_lstOrder.DelIndex(i);
            nCount = m_lstOrder.num;
            for (int j = 0; j < nCount; j++)
            {
                if (m_lstOrder[j] > nRemoved)
                {
                    m_lstOrder[j]--;
                }
            }
        }
    }
    m_bChanged = 1;
}
// PC 0x006CC670 GOG 0x006CC370 Xbox 0x0008E000
void CSWCWorldJournal::DeleteAllEntries()
{
    m_lstEntries.SetSize(0);
    m_lstOrder.SetSize(0);
    m_bChanged = 1;
}

// Dead code: not in the PC executable
void CSWCWorldJournal::SetSortBy(int nSortBy)
{
    if (nSortBy == 0 || nSortBy == 1)
    {
        m_nSortBy = nSortBy;
        SortList();
        m_bChanged = 1;
    }
}

// Dead code: not in the PC executable
SJournalEntry* CSWCWorldJournal::GetEntryAt(int nIndex)
{
    if (nIndex >= 0 && nIndex < m_lstOrder.num)
    {
        return (SJournalEntry*)&m_lstEntries[m_lstOrder[nIndex]];
    }
    return 0;
}

// Dead code: not in the PC executable
int CSWCWorldJournal::GetNumEntries()
{
    return m_lstEntries.num;
}

// Dead code: not in the PC executable
CSWCSortedJournalArrayList::CSWCSortedJournalArrayList()
    : m_lstEntries(0), m_lstOrder(0)
{
    m_nSortBy = SORT_BY_DATE;
    m_bHasChanged = FALSE;
}

// Dead code: not in the PC executable
SJournalEntry* CSWCSortedJournalArrayList::GetEntryAt(int nIndex)  // Xbox 0x0008CC10
{
    if (nIndex >= 0 && nIndex < m_lstEntries.num)
    {
        return &m_lstEntries[m_lstOrder[nIndex]];
    }
    return 0;
}
// PC 0x006CC6D0 GOG 0x006CC3D0 Xbox 0x0008D380
void CSWCWorldJournal::SortList()
{
    int (CSWCWorldJournal::*pfnCompare)(int, int, int);
    if (m_nSortBy == 0)
    {
        pfnCompare = &CSWCWorldJournal::SortItemsByDate;
    }
    else
    {
        pfnCompare = &CSWCWorldJournal::SortItemsByName;
    }

    int nCount = m_lstOrder.num;
    for (int i = 0; i < nCount; i++)
    {
        int nBest = i;
        for (int j = i + 1; j < nCount; j++)
        {
            if ((this->*pfnCompare)(m_lstOrder.element[nBest],
                                    m_lstOrder.element[j], 0) < 0)
            {
                nBest = j;
            }
        }
        int* pOrder = m_lstOrder.element;
        int nSwap = pOrder[i];
        pOrder[i] = pOrder[nBest];
        m_lstOrder.element[nBest] = nSwap;
    }
}
// PC 0x006CC790 GOG 0x006CC490 Xbox 0x0008E040
CSWCJournal::CSWCJournal()
    : m_lstPendingUpdates(0)
{
    m_bSortEnabled = 1;
}
// PC 0x006CBA40 GOG 0x006CB740 Xbox 0x0008CC40
int CSWCWorldJournal::SortItemsByDate(int nFirst, int nSecond, BOOL bNoTie)
{
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    CWorldJournalEntry* pSecond = &m_lstEntries[nSecond];
    CWorldJournalEntry* pFirst = &m_lstEntries[nFirst];
    int nResult = pApp->GetWorldTimer()->CompareWorldTimes(
        pFirst->m_nCalendarDay, pFirst->m_nTimeOfDay, pSecond->m_nCalendarDay,
        pSecond->m_nTimeOfDay);
    if (nResult == 0 && bNoTie == FALSE)
    {
        return SortItemsByName(nFirst, nSecond, 1);
    }
    return nResult;
}
// PC 0x006CBAA0 GOG 0x006CB7A0 Xbox 0x0008CCA0
int CSWCWorldJournal::SortItemsByName(int nFirst, int nSecond, BOOL bNoTie)
{
    if (m_lstEntries[nFirst].m_sTag <
        m_lstEntries[nSecond].m_sTag)
    {
        return 1;
    }
    if (m_lstEntries[nFirst].m_sTag >
        m_lstEntries[nSecond].m_sTag)
    {
        return -1;
    }
    if (bNoTie == FALSE)
    {
        return SortItemsByDate(nFirst, nSecond, 1);
    }
    return 0;
}
// PC 0x006CBB40 GOG 0x006CB840 Xbox 0x0008CD40
BOOL CSWCJournal::HasNewEntries()
{
    int nCount = m_lstActive.m_lstEntries.num;
    for (int i = 0; i < nCount; i++)
    {
        if (m_lstActive.m_lstEntries[i].m_bNew)
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x006CC800 GOG 0x006CC500 Xbox 0x0008DD40
void CSWCWorldJournal::AddEntryStrRef(unsigned long nNameStrRef,
                                      unsigned long nTextStrRef,
                                      unsigned long nCalendarDay,
                                      unsigned long nTimeOfDay)
{
    STR_RES strName;
    STR_RES strText;
    if (g_pTlkTable->Fetch(nNameStrRef, strName, CTlkTable::GENDER_MALE) == 0)
    {
        strName.m_sString = "";
    }
    if (g_pTlkTable->Fetch(nTextStrRef, strText, CTlkTable::GENDER_MALE) == 0)
    {
        strText.m_sString = "";
    }

    CWorldJournalEntry entry;
    entry.m_nIndex = nNameStrRef;
    entry.m_sText = strName.m_sString;
    entry.m_sTag = strText.m_sString;
    entry.m_nCalendarDay = nCalendarDay;
    entry.m_nTimeOfDay = nTimeOfDay;
    entry.m_bStringRef = 1;
    int nIndex = m_lstEntries.num;
    m_lstEntries.Add(entry);
    m_lstOrder.Add(nIndex);
    SortList();
    m_bChanged = 1;
}
// PC 0x006CC9D0 GOG 0x006CC6D0 Xbox 0x0008DEF0
void CSWCWorldJournal::AddEntry(unsigned long nId, const CExoString& sText,
                                const CExoString& sName,
                                unsigned long nCalendarDay,
                                unsigned long nTimeOfDay)
{
    CWorldJournalEntry entry;
    entry.m_nIndex = nId;
    entry.m_sText = sText;
    entry.m_sTag = sName;
    int nIndex = m_lstEntries.num;
    entry.m_nCalendarDay = nCalendarDay;
    entry.m_nTimeOfDay = nTimeOfDay;
    entry.m_bStringRef = 0;
    m_lstEntries.Add(entry);
    m_lstOrder.Add(nIndex);
    SortList();
    m_bChanged = 1;
}

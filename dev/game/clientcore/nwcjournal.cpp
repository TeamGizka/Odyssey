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

inline CSWCJournal::~CSWCJournal()
{
}

const unsigned long CSWCJournal::STRREF_CSWCJOURNAL_QUESTENTRYADDED = 32296;
const unsigned long CSWCJournal::STRREF_CSWCJOURNAL_WORLDENTRYADDED = 0;
// PC 0x00676530  Xbox 0x00091450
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
            if ((this->*pfnCompare)(m_lstOrder[nBest],
                                    m_lstOrder[j]) < 0)
            {
                nBest = j;
            }
        }
        int* pOrder = m_lstOrder.element;
        int nSwap = pOrder[i];
        pOrder[i] = pOrder[nBest];
        m_lstOrder[nBest] = nSwap;
    }
    m_bHasChanged = TRUE;
}

CWorldJournalEntry::~CWorldJournalEntry()
{
}
// PC 0x00675DB0  Xbox 0x00090780
void CSWCJournal::EnableSort()
{
    m_bSortEnabled = 1;
}
// PC 0x00675DC0  Xbox 0x00090790
void CSWCJournal::DisableSort()
{
    m_bSortEnabled = 0;
}
// PC 0x00675ED0  Xbox 0x00090BE0
int CSWCSortedJournalArrayList::SortItemsByDate(int nFirst, int nSecond)
{
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    return pApp->GetWorldTimer()->CompareWorldTimes(
        m_lstEntries[nFirst].m_nDate,
        m_lstEntries[nFirst].m_nTime,
        m_lstEntries[nSecond].m_nDate,
        m_lstEntries[nSecond].m_nTime);
}
// PC 0x00675F10  Xbox 0x00090C20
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
// PC 0x00676050  Xbox 0x00090D60
int CSWCSortedJournalArrayList::SortItemsByPriority(int nFirst, int nSecond)
{
    unsigned long nFirstPriority = m_lstEntries[nFirst].m_nPriority;
    unsigned long nSecondPriority = m_lstEntries[nSecond].m_nPriority;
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
// PC 0x006760A0  Xbox 0x00090DB0
int CSWCSortedJournalArrayList::SortItemsByPlanet(int nFirst, int nSecond)
{
    int nFirstPlanet = m_lstEntries[nFirst].m_nPlanetID;
    int nSecondPlanet = m_lstEntries[nSecond].m_nPlanetID;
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

// PC 0x006760F0  Xbox 0x00090E00
void CSWCJournal::Remove(const CExoString& sTag)
{
    int nActive = m_lstActive.m_lstEntries.num;
    for (int i = 0; i < nActive; i++)
    {
        if (m_lstActive.m_lstEntries[i].m_sPlotID == sTag)
        {
            m_lstActive.m_lstEntries.DelIndex(i);
            for (int j = 0; j < nActive; j++)
            {
                if (m_lstActive.m_lstOrder[j] == i)
                {
                    m_lstActive.m_lstOrder.DelIndex(j);
                    nActive = m_lstActive.m_lstOrder.num;
                }
                if (j != nActive)
                {
                    if (m_lstActive.m_lstOrder[j] > i)
                    {
                        m_lstActive.m_lstOrder[j]--;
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
        if (m_lstDone.m_lstEntries[k].m_sPlotID == sTag)
        {
            m_lstDone.m_lstEntries.DelIndex(k);
            for (int m = 0; m < nDone; m++)
            {
                if (m_lstDone.m_lstOrder[m] == k)
                {
                    m_lstDone.m_lstOrder.DelIndex(m);
                    nDone = m_lstDone.m_lstOrder.num;
                }
                if (m != nDone)
                {
                    if (m_lstDone.m_lstOrder[m] > k)
                    {
                        int& nEntry = m_lstDone.m_lstOrder[m];
                        nEntry--;
                    }
                }
            }
            m_lstDone.m_bHasChanged = TRUE;
            return;
        }
    }
}
// PC 0x00676260  Xbox 0x00090F70
void CSWCJournal::SetJournalPicture(const CExoString& sTag, int nPicture)
{
    int nDone = m_lstDone.m_lstEntries.num;
    for (int i = 0; i < nDone; i++)
    {
        if (m_lstDone.m_lstEntries[i].m_sPlotID == sTag)
        {
            m_lstDone.m_lstEntries[i].m_nPicture =
                nPicture;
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
            pActive->element[j].m_nPicture = nPicture;
            pActive->element[j].m_bNew = 1;
            m_lstActive.m_bHasChanged = TRUE;
            return;
        }
    }
}
// PC 0x00676310  Xbox 0x00091020
CSWJournalEntry* CSWCJournal::GetActiveEntryAt(int nIndex)
{
    if (nIndex >= 0 && nIndex < m_lstActive.m_lstEntries.num)
    {
        return (CSWJournalEntry*)&m_lstActive.m_lstEntries
            [m_lstActive.m_lstOrder[nIndex]];
    }
    return NULL;
}
// PC 0x00676340  Xbox 0x00091050
CSWJournalEntry* CSWCJournal::GetDoneEntryAt(int nIndex)
{
    if (nIndex >= 0 && nIndex < m_lstDone.m_lstEntries.num)
    {
        return (CSWJournalEntry*)&m_lstDone.m_lstEntries
            [m_lstDone.m_lstOrder[nIndex]];
    }
    return NULL;
}
// PC 0x005A4C50  Xbox 0x000907A0
int CSWCJournal::GetNumActiveEntries()
{
    return m_lstActive.m_lstEntries.num;
}
// PC 0x00675DD0
int CSWCJournal::GetNumDoneEntries()
{
    return m_lstDone.m_lstEntries.num;
}
// PC 0x00676610  Xbox 0x00091530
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
        for (i = 0; i < nActiveCount && !bFound; i++)
        {
            if (m_lstActive.m_lstEntries[i].m_sPlotID ==
                entry.m_sPlotID)
            {
                existing = m_lstActive.m_lstEntries[i];
                Remove(entry.m_sPlotID);
                bFound = TRUE;
            }
        }
    }
    else
    {
        for (i = 0; i < nDoneCount && !bFound; i++)
        {
            if (m_lstDone.m_lstEntries[i].m_sPlotID == entry.m_sPlotID)
            {
                existing = m_lstDone.m_lstEntries[i];
                Remove(entry.m_sPlotID);
                bFound = TRUE;
            }
        }
    }
    if (bFound)
    {
        existing.Update(entry, nFlags);
        entry = existing;
    }

    if (bDone == TRUE)
    {
        for (i = 0; i < nDoneCount; i++)
        {
            if (m_lstDone.m_lstEntries[i].m_sPlotID == entry.m_sPlotID)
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
            if (m_lstActive.m_lstEntries[i].m_sPlotID ==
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

    if (!bFound && !(nFlags & CSWSPlayerJournalQuestUpdates::QUEST_NEW))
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
// PC 0x00676B00  Xbox 0x00091A20
void CSWCJournal::ClearAll()
{
    m_lstDone.m_lstEntries.SetSize(0);
    m_lstDone.m_lstOrder.SetSize(0);
    m_lstActive.m_lstEntries.SetSize(0);
    m_lstActive.m_lstOrder.SetSize(0);
}
// PC 0x00676BA0  Xbox 0x00091AC0
void CSWCJournal::CallFullUpdateComplete()
{
    m_lstActive.SortList();
    m_lstDone.SortList();
}
// PC 0x00676BC0  Xbox 0x00091AE0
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
// PC 0x00676BF0  Xbox 0x00091B10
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
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage != NULL)
    {
        pMessage->SendPlayerToServerJournalMessage_QuestScreenOpen();
    }
}

// Dead code: not in the PC executable
void CSWCJournal::SetJournalPageClosed()
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage != NULL)
    {
        pMessage->SendPlayerToServerJournalMessage_QuestScreenClosed();
    }
}

// PC 0x00676C20  Xbox 0x00091B40
void CSWCJournal::JournalUpdated(BOOL bFromServer, BOOL bActive,
                                 const CExoString& sMessage)
{
    if (g_pAppManager->m_pClientExoApp->GetLoadBarState() &&
        bFromServer)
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
        g_pAppManager->m_pClientExoApp->GetInGameGui()->UpdateStatus(GUI_STATUS_JOURNAL, 0);
        if (bActive)
        {
            g_pAppManager->m_pClientExoApp->GetInGameGui()->UpdateStatus(11, 0);
        }
        else
        {
            g_pAppManager->m_pClientExoApp->GetInGameGui()->UpdateStatus(10, 0);
        }
        g_bOverrideJournalSortType = TRUE;
    }
}

// Dead code: not in the PC executable
void CSWCJournal::CheckForUpdates()
{
    if (g_pAppManager->GetClientExoApp()->GetLoadBarState())
    {
        return;
    }
    for (int i = 0; i < m_lstPendingUpdates.num; i++)
    {
        JournalUpdated(TRUE, m_lstPendingUpdates[i].m_bActive, m_lstPendingUpdates[i].m_sTag);
    }
    m_lstPendingUpdates.SetSize(0);
}

// PC 0x00676DA0  Xbox 0x00091D90
CSWCWorldJournal::CSWCWorldJournal() : m_lstEntries(0), m_lstOrder(0)
{
    m_nSortBy = 0;
    m_bChanged = 0;
}
// PC 0x00676DE0  Xbox 0x00091DE0
CSWCWorldJournal::~CSWCWorldJournal()
{
}
// PC 0x00676E60  Xbox 0x00091E60
void CSWCWorldJournal::DeleteEntryStrRef(STRREF nStrRef)
{
    int nCount = m_lstEntries.num;
    for (int i = 0; i < nCount; i++)
    {
        if (m_lstEntries[i].m_bStringRef &&
            m_lstEntries[i].m_nIndex == nStrRef)
        {
            m_lstEntries.DelIndex(i);
            for (int j = 0; j < nCount; j++)
            {
                if (m_lstOrder[j] == i)
                {
                    m_lstOrder.DelIndex(j);
                    nCount = m_lstOrder.num;
                }
                if (j != nCount)
                {
                    if (m_lstOrder[j] > i)
                    {
                        m_lstOrder[j]--;
                    }
                }
            }
        }
    }
    m_bChanged = 1;
}
// PC 0x00676F00  Xbox 0x00091F00
void CSWCWorldJournal::DeleteEntry(unsigned long nId)
{
    int nCount = m_lstEntries.num;
    for (int i = 0; i < nCount; i++)
    {
        if (!m_lstEntries[m_lstOrder[i]].m_bStringRef &&
            m_lstEntries[m_lstOrder[i]].m_nIndex == nId)
        {
            m_lstEntries.DelIndex(m_lstOrder[i]);
            int nRemoved = m_lstOrder[i];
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
// PC 0x00676FA0  Xbox 0x00091FA0
void CSWCWorldJournal::DeleteAllEntries()
{
    m_lstEntries.SetSize(0);
    m_lstOrder.SetSize(0);
    m_bChanged = 1;
}

// Dead code: not in the PC executable
void CSWCWorldJournal::SetSortBy(int nSortBy)
{
    if (nSortBy >= 0 && nSortBy <= 1)
    {
        m_nSortBy = nSortBy;
        SortList();
        m_bChanged = TRUE;
    }
}

// Dead code: not in the PC executable
CWorldJournalEntry* CSWCWorldJournal::GetEntryAt(int nIndex)
{
    if (nIndex < 0 || nIndex >= m_lstOrder.num)
    {
        return NULL;
    }
    return &m_lstEntries[m_lstOrder[nIndex]];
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
SJournalEntry* CSWCSortedJournalArrayList::GetEntryAt(int nIndex)
{
    if (nIndex >= 0 && nIndex < m_lstEntries.num)
    {
        return &m_lstEntries[m_lstOrder[nIndex]];
    }
    return NULL;
}
// PC 0x00677000  Xbox 0x00092000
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
            if ((this->*pfnCompare)(m_lstOrder[nBest],
                                    m_lstOrder[j], 0) < 0)
            {
                nBest = j;
            }
        }
        int* pOrder = m_lstOrder.element;
        int nSwap = pOrder[i];
        pOrder[i] = pOrder[nBest];
        m_lstOrder[nBest] = nSwap;
    }
}
// PC 0x006770C0  Xbox 0x000920C0
CSWCJournal::CSWCJournal()
    : m_lstPendingUpdates(0)
{
    m_bSortEnabled = 1;
}
// PC 0x00676370  Xbox 0x00091080
int CSWCWorldJournal::SortItemsByDate(int nFirst, int nSecond, BOOL bNoTie)
{
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    CWorldJournalEntry* pSecond = &m_lstEntries[nSecond];
    CWorldJournalEntry* pFirst = &m_lstEntries[nFirst];
    int nResult = pApp->GetWorldTimer()->CompareWorldTimes(
        pFirst->m_nCalendarDay, pFirst->m_nTimeOfDay, pSecond->m_nCalendarDay,
        pSecond->m_nTimeOfDay);
    if (nResult == 0 && !bNoTie)
    {
        return SortItemsByName(nFirst, nSecond, TRUE);
    }
    return nResult;
}
// PC 0x006763D0  Xbox 0x000910E0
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
    if (!bNoTie)
    {
        return SortItemsByDate(nFirst, nSecond, TRUE);
    }
    return 0;
}
// PC 0x00676470  Xbox 0x00091180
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
// PC 0x00677130  Xbox 0x00092130
void CSWCWorldJournal::AddEntryStrRef(STRREF nNameStrRef,
                                      STRREF nTextStrRef,
                                      unsigned long nCalendarDay,
                                      unsigned long nTimeOfDay)
{
    STR_RES strName;
    STR_RES strText;
    if (!g_pTlkTable->Fetch(nNameStrRef, strName, CTlkTable::GENDER_MALE))
    {
        strName.m_sString = "";
    }
    if (!g_pTlkTable->Fetch(nTextStrRef, strText, CTlkTable::GENDER_MALE))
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
// PC 0x00677300  Xbox 0x00092310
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

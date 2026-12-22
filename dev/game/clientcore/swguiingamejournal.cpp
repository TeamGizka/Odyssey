#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "exotlktable.h"
#include "swguiingame.h"

#include "swguiingame.h"
#include "nwclass.h"
#include "twodimarrays.h"
#include "twodimarray.h"
#include "guiingame.h"
#include "swparty.h"
#include "nwccreature.h"
#include "nwtlktable.h"
#include "resset.h"

int g_nJournalSortType = 0;
BOOL g_bOverrideJournalSortType = FALSE;

unsigned long CSWGuiInGameJournal::s_pnSortLabels[4] =
{
    32173, 32174, 32175, 32176
};
#ifdef _XBOX
static const unsigned long STRREF_SORTED_BY_DATE = 50676;
static const unsigned long STRREF_SORTED_BY_NAME = 234;
static const unsigned long STRREF_SORTED_BY_PLANET = 50679;
#endif
// PC 0x0069B540 GOG 0x0069B2F0 Xbox 0x000EF010
void CGuiInGame::SetJournalDone(BOOL bDone)
{
    m_bJournalDone = bDone;
}
// PC 0x00406600 GOG 0x004065D0
inline int CSWCJournal::GetDoneSortBy()
{
    return m_lstDone.m_nSortBy;
}

// Dead code: not in the PC executable
int CSWGuiInGameJournal::GetPreviousSortType()
{
    int nSortType = g_nJournalSortType - 1;
    if (nSortType == CSWCSortedJournalArrayList::SORT_BY_PRIORITY)
    {
        nSortType = CSWCSortedJournalArrayList::SORT_BY_NAME;
    }
    if (nSortType < CSWCSortedJournalArrayList::SORT_BY_DATE)
    {
        nSortType = CSWCSortedJournalArrayList::SORT_BY_PLANET;
    }
    return nSortType;
}
// PC 0x0069B560 GOG 0x0069B310 Xbox 0x000EF030
inline void CSWCJournal::ClearActiveHasChanged()
{
    m_lstActive.m_bHasChanged = FALSE;
}
// PC 0x0069B570 GOG 0x0069B320 Xbox 0x000EF040
inline void CSWCJournal::ClearDoneHasChanged()
{
    m_lstDone.m_bHasChanged = FALSE;
}
// PC 0x0069B580 GOG 0x0069B330 Xbox 0x000EF050
inline void CSWGuiJournalItemEntry::SetEncouraged(BOOL bEncouraged)
{
    if (m_bEncouraged != bEncouraged)
    {
        m_bEncouraged = bEncouraged;
        if (m_bEncouraged)
        {
            m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_BONUS;
            m_cBorder.m_cParams.m_fHilightAlpha = 0.5f;
            m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_BONUS;
        }
        else
        {
            m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
            m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
        }
    }
}
// PC 0x0069B930 GOG 0x0069B6E0 Xbox 0x000EF4E0
CSWGuiInGameJournal::CSWGuiInGameJournal(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    m_pLastSelectedItem = 0;
    m_pMessagesPanel = new CSWGuiInGameMessages(m_pManager);

#ifdef _XBOX
    StartLoadFromLayout("journal_x");
#else
    {
        CResRef cLayout("journal_p");
        StartLoadFromLayout(cLayout);
    }
#endif
#ifdef _XBOX
    InitControl(m_lblTitle, "LBL_TITLE", 1);
    InitControl(m_lbxItems, "LB_ITEMS", 1);
    InitControl(m_lblItemDescription, "LBL_ITEM_DESCRIPTION", 1);
    InitControl(m_lblFilter, "LBL_FILTER", 1);
    InitControl(m_lblSwapButton, "LBL_SWAPBUTTON", 1);
    InitControl(m_lblMessages, "LBL_MESSAGES", 1);
    InitControl(m_lblXButton, "LBL_XBUTTON", 1);
    InitControl(m_lblStart, "LBL_START", 1);
    InitControl(m_lblExit, "LBL_EXIT", 1);
    InitControl(m_lblImage, "LBLA_IMAGE", 1);
    InitControl(m_lblRAnalog, "LBL_RANALOG", 1);
    InitControl(m_alblBar[0], "LBL_BAR1", 1);
    InitControl(m_alblBar[1], "LBL_BAR2", 1);
    InitControl(m_alblBar[2], "LBL_BAR3", 1);
    InitControl(m_alblBar[3], "LBL_BAR4", 1);
    InitControl(m_alblBar[4], "LBL_BAR5", 1);
    InitControl(m_alblBar[5], "LBL_BAR6", 1);
    InitControl(m_lblCurrentView, "LBL_CURRENTVIEW", 1);
#else
    InitControl(m_lblTitle, "LBL_TITLE", 1);
    InitControl(m_lbxItems, "LB_ITEMS", 1);
    InitControl(m_lblItemDescription, "LBL_ITEM_DESCRIPTION", 1);
    InitControl(m_btnSwapText, "BTN_SWAPTEXT", 1);
    InitControl(m_btnExit, "BTN_EXIT", 1);
    InitControl(m_btnFilterTime, "BTN_FILTER_TIME", 1);
    InitControl(m_btnFilterName, "BTN_FILTER_NAME", 1);
    InitControl(m_btnFilterPlanet, "BTN_FILTER_PLANET", 1);
    InitControl(m_btnMessages, "BTN_MESSAGES", 1);
    InitControl(m_alblBar[0], "LBL_BAR1", 1);
    InitControl(m_alblBar[1], "LBL_BAR2", 1);
    InitControl(m_alblBar[2], "LBL_BAR3", 1);
    InitControl(m_alblBar[3], "LBL_BAR4", 1);
    InitControl(m_alblBar[4], "LBL_BAR5", 1);
#endif
    StopLoadFromLayout();

#ifdef _XBOX
    m_vTextColor = CGuiInGame::COLOR_NEW_TEXT;
    m_vHighlightColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
#endif
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lblItemDescription.m_pProtoItem;
#ifdef _XBOX
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel);
#else
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
#endif
    CSWGuiButton* pProto = (CSWGuiButton*)m_lbxItems.m_pProtoItem;
    pProto->m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
    pProto->m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
    pProto->m_cHilite.m_cParams.SetPulsingAlpha(1, 1, 0);

    CSWGuiListBox* pItems = &m_lbxItems;
    pItems->m_bShowScrollBar = 1;

#ifndef _XBOX
    CSWGuiButton* pSwapText = &m_btnSwapText;
    pSwapText->SetFocusable(0);
    pSwapText->AddEvent(CSWGuiControl::EVENT_SELECT, this,
                       (CSWGuiHandler)&CSWGuiPanel::OnYButtonPressed);
    CSWGuiButton* pExit = &m_btnExit;
    pExit->SetFocusable(0);
    pExit->AddEvent(CSWGuiControl::EVENT_SELECT, this,
                   (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);

    pItems->SetSelectOnLeftClick(1);

    m_btnFilterTime.SetFocusable(0);
    m_btnFilterTime.m_nIndex = CSWCSortedJournalArrayList::SORT_BY_DATE;
    m_btnFilterTime.AddEvent(CSWGuiControl::EVENT_SELECT, this,
                             (CSWGuiHandler)&CSWGuiInGameJournal::OnFilterPressed);
    m_btnFilterName.SetFocusable(0);
    m_btnFilterName.m_nIndex = CSWCSortedJournalArrayList::SORT_BY_NAME;
    m_btnFilterName.AddEvent(CSWGuiControl::EVENT_SELECT, this,
                             (CSWGuiHandler)&CSWGuiInGameJournal::OnFilterPressed);
    m_btnFilterPlanet.SetFocusable(0);
    m_btnFilterPlanet.m_nIndex = CSWCSortedJournalArrayList::SORT_BY_PLANET;
    m_btnFilterPlanet.AddEvent(CSWGuiControl::EVENT_SELECT, this,
                               (CSWGuiHandler)&CSWGuiInGameJournal::OnFilterPressed);
    CSWGuiButton* pMessages = &m_btnMessages;
    pMessages->SetFocusable(0);
    pMessages->AddEvent(CSWGuiControl::EVENT_SELECT, this,
                        (CSWGuiHandler)&CSWGuiPanel::OnXButtonPressed);
#endif
    SetActiveControl(pItems, 0);

#ifdef _XBOX
    CExoString sTitle;
    if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bJournalDone)
    {
        sTitle = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_COMPLETED_QUESTS_BY);
    }
    else
    {
        sTitle = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_ACTIVE_QUESTS_BY);
    }
    unsigned long nSortLabel = (unsigned long)-1;
    switch (g_nJournalSortType)
    {
    case 0:
        nSortLabel = STRREF_SORTED_BY_DATE;
        break;
    case 1:
        nSortLabel = STRREF_SORTED_BY_NAME;
        break;
    case 3:
        nSortLabel = STRREF_SORTED_BY_PLANET;
        break;
    }
    sTitle = sTitle + " " +
             g_pAppManager->GetClientExoApp()->GetGUIString(nSortLabel);
    m_lblCurrentView.m_cText.m_cParams.SetText(sTitle);
#else
    int nNextSort = g_nJournalSortType + 1;
    if (nNextSort >= 4)
    {
        nNextSort = 0;
    }
    UpdateFilterLabelHighlights();
    CExoString sSort = g_pTlkTable->GetSimpleString(STRREF_SORT) + " " +
                       g_pTlkTable->GetSimpleString(s_pnSortLabels[nNextSort]);
    if (g_pAppManager->GetClientExoApp()->GetInGameGui()->m_bJournalDone)
    {
        m_btnSwapText.m_cText.m_cParams.SetStrRef(STRREF_COMPLETED_QUESTS_BY);
    }
    else
    {
        m_btnSwapText.m_cText.m_cParams.SetStrRef(STRREF_ACTIVE_QUESTS_BY);
    }
#endif
    m_lblDescription.m_cText.m_cParams.SetText("");
}
// PC 0x0069B7C0 GOG 0x0069B570
CSWGuiInGameJournal::~CSWGuiInGameJournal()
{
    m_lblItemDescription.ClearItems();
    m_lbxItems.ClearItems();
    if (m_pMessagesPanel != 0)
    {
        delete m_pMessagesPanel;
        m_pMessagesPanel = 0;
    }
}
// PC 0x0069B640 GOG 0x0069B3F0
void CSWGuiInGameJournal::OnControlExited(CSWGuiControl* pControl)
{
    ((CSWGuiJournalItemEntry*)pControl)->SetEncouraged(0);
}
// PC 0x0069B650 GOG 0x0069B400 Xbox 0x000EF410
CSWJournalEntry* CSWGuiInGameJournal::GetQuestEntryAt(int nIndex)
{
    CSWCJournal* pJournal = g_pAppManager->m_pClientExoApp->GetQuestJournal();
    if (g_pAppManager->m_pClientExoApp->GetInGameGui()->m_bJournalDone)
    {
        if (nIndex < pJournal->GetNumDoneEntries())
        {
            return pJournal->GetDoneEntryAt(nIndex);
        }
        return 0;
    }
    if (nIndex >= pJournal->GetNumActiveEntries())
    {
        return 0;
    }
    return pJournal->GetActiveEntryAt(nIndex);
}
#ifndef _XBOX
// PC 0x0069B6C0 GOG 0x0069B470
void CSWGuiInGameJournal::UpdateFilterLabelHighlights()
{
    m_btnFilterTime.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnFilterName.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    m_btnFilterPlanet.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    switch (g_nJournalSortType)
    {
    case CSWCSortedJournalArrayList::SORT_BY_DATE:
        m_btnFilterTime.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        break;
    case CSWCSortedJournalArrayList::SORT_BY_NAME:
        m_btnFilterName.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        break;
    case CSWCSortedJournalArrayList::SORT_BY_PLANET:
        m_btnFilterPlanet.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        break;
    }
}
// PC 0x0069B740 GOG 0x0069B4F0
void CSWGuiInGameJournal::OnFilterPressed(CSWGuiControl* pControl)
{
    g_nJournalSortType = pControl->m_nIndex;
    CSWCJournal* pJournal = g_pAppManager->m_pClientExoApp->GetQuestJournal();
    void (CSWCJournal::*pfnSetSortBy)(int);
    if (g_pAppManager->m_pClientExoApp->GetInGameGui()->m_bJournalDone)
    {
        pfnSetSortBy = &CSWCJournal::SetDoneSortBy;
    }
    else
    {
        pfnSetSortBy = &CSWCJournal::SetActiveSortBy;
    }
    (pJournal->*pfnSetSortBy)(g_nJournalSortType);
    UpdateFilterLabelHighlights();
}

// Dead code: not in the PC executable
int CSWGuiInGameJournal::GetNextSortType()
{
    int nSortType = g_nJournalSortType + 1;
    if (nSortType == CSWCSortedJournalArrayList::SORT_BY_PRIORITY)
    {
        nSortType = CSWCSortedJournalArrayList::SORT_BY_PLANET;
    }
    if (nSortType > CSWCSortedJournalArrayList::SORT_BY_PLANET)
    {
        nSortType = CSWCSortedJournalArrayList::SORT_BY_DATE;
    }
    return nSortType;
}
#endif

// PC 0x0069C070 GOG 0x0069BE20 Xbox 0x000EFD30
void CSWGuiInGameJournal::OnControlEntered(CSWGuiControl* pControl)
{
    if (pControl != 0)
    {
        unsigned long nIndex =
            ((CSWGuiJournalItemEntry*)pControl)->m_nEntryIndex;
        m_lblItemDescription.ClearItems();
        CSWJournalEntry* pEntry = GetQuestEntryAt(nIndex);
        if (pEntry != 0)
        {
            m_aNewQuests.AddUnique(nIndex);
            CExoString sText;
            int nLanguage = g_pAppManager->m_pClientExoApp->GetClientLanguage();
            pEntry->m_lsText.GetString(nLanguage, &sText, 0);
            if (pEntry->m_nQuestRow != -1)
            {
                int nStrRef;
                {
                    CExoString sColumn("Name");
                    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                    EXOXBOXASSERT(p2DArrays->m_pJournal);
                    C2DA* pJournal2DA = p2DArrays->m_pJournal;
                    pJournal2DA->GetINTEntry(pEntry->m_nQuestRow, sColumn,
                                             &nStrRef);
                }
                sText = g_pTlkTable->GetSimpleString(nStrRef) + ":\n" + sText;
            }
            if (sText.Find('<', 0) != -1 || sText.Find('{', 0) != -1)
            {
                g_pSWTlkTable->ParseStr(
                    sText,
                    (CGameObject*)g_pAppManager->m_pClientExoApp->GetSWParty()->GetPlayerCharacter(),
                    0, 1);
            }
            m_lblDescription.m_cText.m_cParams.SetText(sText);
        }
    }
    CSWGuiExtent extent = m_lblDescription.m_cExtent;
    if (m_lblDescription.m_cText.m_cParams.m_sText.GetLength() > 0)
    {
        extent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        extent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    CSWGuiLabel* pDescription = &m_lblDescription;
    pDescription->SetExtent(extent);
    CSWGuiControl* pLabel = pDescription;
    m_lblItemDescription.AddControls(&pLabel, 1, 0, 0, 0);
    m_lblItemDescription.SetSelectedControl(pDescription, 0);
#ifdef _XBOX
    m_lblRAnalog.SetEnabledFlag(m_lblItemDescription.IsOversized());
#endif
}
// PC 0x0069C320 GOG 0x0069C0D0 Xbox 0x000F00A0
void CSWGuiInGameJournal::PopulateItemListBox()
{
    CSWCJournal* pJournal = g_pAppManager->m_pClientExoApp->GetQuestJournal();
    CExoString sText;
    int nLanguage = g_pAppManager->m_pClientExoApp->GetClientLanguage();
    CExoArrayList<CSWGuiControl*> aControls;
    CSWGuiListBox* pItems = &m_lbxItems;
    CSWGuiButton* pProto = (CSWGuiButton*)pItems->m_pProtoItem;
    CSWGuiExtent extent = pProto->m_cExtent;
    extent.m_nWidth =
        pItems->m_cItemExtent.m_nWidth - 2 * pItems->m_nPadding;

    int nIndex = 0;
    CSWJournalEntry* pEntry;
    while ((pEntry = GetQuestEntryAt(nIndex)) != 0)
    {
        CSWGuiJournalItemEntry* pItem = new CSWGuiJournalItemEntry;
        if (pItem != 0)
        {
            pItem->m_nEntryIndex = nIndex;
            pItem->Initialize(extent, pProto);
            pItem->AddEvent(
                0, this, (PFNGUIEVENT)&CSWGuiInGameJournal::OnControlEntered);
            pItem->AddEvent(
                1, this, (PFNGUIEVENT)&CSWGuiInGameJournal::OnControlExited);
            pEntry->m_lsName.GetString(nLanguage, &sText, 0);
            if (sText.Find('<', 0) != -1 || sText.Find('{', 0) != -1)
            {
                g_pSWTlkTable->ParseStr(
                    sText,
                    (CGameObject*)g_pAppManager->m_pClientExoApp->GetSWParty()->GetPlayerCharacter(),
                    0, 1);
            }
            pItem->m_cText.m_cParams.SetText(sText);
            if (pEntry->m_bNew)
            {
                pItem->SetEncouraged(1);
            }
            aControls.Add(pItem);
        }
        nIndex++;
    }

    pItems->AddControls(aControls, 1, 1, 0);
    if (m_pLastSelectedItem != 0)
    {
        m_pLastSelectedItem->SetActive(0);
    }
    if (aControls.num > 0)
    {
        pItems->SetSelectedControl(0, 0);
    }
    else
    {
        pItems->SetSelectedControl(-1, 0);
        m_lblDescription.m_cText.m_cParams.SetText("");
        OnControlEntered(0);
    }
    void (CSWCJournal::*pfnClearHasChanged)();
    if (g_pAppManager->m_pClientExoApp->GetInGameGui()->m_bJournalDone)
    {
        pfnClearHasChanged = &CSWCJournal::ClearDoneHasChanged;
    }
    else
    {
        pfnClearHasChanged = &CSWCJournal::ClearActiveHasChanged;
    }
    (pJournal->*pfnClearHasChanged)();
}
// PC 0x0069C670 GOG 0x0069C420 Xbox 0x000EFFD0
void CSWGuiInGameJournal::MarkNewQuestsObserved()
{
    for (int i = 0; i < m_aNewQuests.num; i++)
    {
        CSWJournalEntry* pEntry = GetQuestEntryAt(m_aNewQuests.element[i]);
        if (pEntry != 0)
        {
            pEntry->m_bNew = 0;
        }
    }
    m_aNewQuests.SetSize(0);
}
// PC 0x0069C6D0 GOG 0x0069C480 Xbox 0x000F03C0
void CSWGuiInGameJournal::Draw(float fElapsed)
{
    CSWCJournal* pJournal = g_pAppManager->m_pClientExoApp->GetQuestJournal();
    if ((!g_pAppManager->m_pClientExoApp->GetInGameGui()->m_bJournalDone &&
         pJournal->m_lstActive.m_bHasChanged != FALSE) ||
        (g_pAppManager->m_pClientExoApp->GetInGameGui()->m_bJournalDone &&
         pJournal->m_lstDone.m_bHasChanged != FALSE))
    {
        PopulateItemListBox();
    }
    return CSWGuiPanel::Draw(fElapsed);
}
// PC 0x0069C740 GOG 0x0069C4F0
#ifdef _XBOX
// Xbox 0x000F0430
void CSWGuiInGameJournal::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        if (m_pManager->PanelExists(m_pMessagesPanel))
        {
            return;
        }
        CSWCJournal* pJournal =
            g_pAppManager->GetClientExoApp()->GetQuestJournal();
        switch (nEvent)
        {
        case 42:
        {
            MarkNewQuestsObserved();
            BOOL bDone = g_pAppManager->m_pClientExoApp->GetInGameGui()->m_bJournalDone;
            int nSortBy;
            if (bDone)
            {
                nSortBy = pJournal->GetDoneSortBy();
            }
            else
            {
                nSortBy = pJournal->GetActiveSortBy();
            }
            nSortBy++;
            if (nSortBy == 2)
            {
                nSortBy = 3;
            }
            else if (nSortBy >= 4)
            {
                CClientExoApp* pClientApp = g_pAppManager->m_pClientExoApp;
                nSortBy = 0;
                bDone = !bDone;
                pClientApp->GetInGameGui()->SetJournalDone(bDone);
            }
            g_nJournalSortType = nSortBy;
            if (bDone)
            {
                pJournal->SetDoneSortBy(nSortBy);
            }
            else
            {
                pJournal->SetActiveSortBy(nSortBy);
            }
            PopulateItemListBox();
            CExoString sTitle;
            if (bDone)
            {
                sTitle = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_COMPLETED_QUESTS_BY);
            }
            else
            {
                sTitle = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_ACTIVE_QUESTS_BY);
            }
            unsigned long nSortLabel = (unsigned long)-1;
            switch (g_nJournalSortType)
            {
            case 0:
                nSortLabel = STRREF_SORTED_BY_DATE;
                break;
            case 1:
                nSortLabel = STRREF_SORTED_BY_NAME;
                break;
            case 3:
                nSortLabel = STRREF_SORTED_BY_PLANET;
                break;
            }
            sTitle = sTitle + " " +
                     g_pAppManager->GetClientExoApp()->GetGUIString(nSortLabel);
            m_lblCurrentView.m_cText.m_cParams.SetText(sTitle);
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
        }
        break;
        case 41:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            m_pManager->AddPanel(m_pMessagesPanel, CSWGuiManager::PANEL_MODE_FOREGROUND, 1);
            m_pManager->SendPanelToBack(m_pMessagesPanel);
            m_pManager->SendPanelToBack(this);
            break;
        case 40:
        case 45:
        case 46:
            if (g_pAppManager->GetClientExoApp()->GetInGameGui()->HideSWInGameGui() != 0)
            {
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
            }
            break;
        case 57:
            m_lblItemDescription.HandleInputEvent(GUIEVENT_UP, 1);
            break;
        case 58:
            m_lblItemDescription.HandleInputEvent(GUIEVENT_DOWN, 1);
            break;
        default:
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#else
void CSWGuiInGameJournal::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        if (m_pManager->PanelExists(m_pMessagesPanel))
        {
            return;
        }
        CSWCJournal* pJournal =
            g_pAppManager->GetClientExoApp()->GetQuestJournal();
        switch (nEvent)
        {
        case 42:
        {
            MarkNewQuestsObserved();
            BOOL bDone = g_pAppManager->GetClientExoApp()->GetInGameGui()->GetJournalDone();
            int nSortBy = bDone ? pJournal->GetDoneSortBy() : pJournal->GetActiveSortBy();
            CExoString sTitle;
            g_pAppManager->GetClientExoApp()->GetInGameGui()->SetJournalDone(!bDone);
            if (bDone)
            {
                pJournal->SetActiveSortBy(nSortBy);
                m_btnSwapText.m_cText.m_cParams.SetStrRef(STRREF_ACTIVE_QUESTS_BY);
            }
            else
            {
                pJournal->SetDoneSortBy(nSortBy);
                m_btnSwapText.m_cText.m_cParams.SetStrRef(STRREF_COMPLETED_QUESTS_BY);
            }
            PopulateItemListBox();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
        }
        break;
        case 41:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            m_pManager->AddPanel(m_pMessagesPanel, CSWGuiManager::PANEL_MODE_FOREGROUND, 1);
            m_pManager->SendPanelToBack(m_pMessagesPanel);
            m_pManager->SendPanelToBack(this);
            break;
        case 40:
        case 45:
        case 46:
        case 223:
            if (g_pAppManager->GetClientExoApp()->GetInGameGui()->HideSWInGameGui(
                    0) != 0)
            {
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, 1);
            }
            break;
        case 57:
            m_lblItemDescription.HandleInputEvent(GUIEVENT_UP, 1);
            break;
        case 58:
            m_lblItemDescription.HandleInputEvent(GUIEVENT_DOWN, 1);
            break;
        default:
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#endif
// PC 0x0069C9E0 GOG 0x0069C790
#ifdef _XBOX
void CSWGuiInGameJournal::OnPanelAdded()
{
    PopulateItemListBox();
}
#else
void CSWGuiInGameJournal::OnPanelAdded()
{
    CSWCJournal* pJournal = g_pAppManager->m_pClientExoApp->GetQuestJournal();
    int nSortType = g_nJournalSortType;
    if (g_bOverrideJournalSortType != FALSE)
    {
        nSortType = 0;
        g_bOverrideJournalSortType = FALSE;
    }
    void (CSWCJournal::*pfnSetSortBy)(int);
    if (g_pAppManager->m_pClientExoApp->GetInGameGui()->m_bJournalDone)
    {
        pfnSetSortBy = &CSWCJournal::SetDoneSortBy;
    }
    else
    {
        pfnSetSortBy = &CSWCJournal::SetActiveSortBy;
    }
    (pJournal->*pfnSetSortBy)(nSortType);
    PopulateItemListBox();
    m_btnExit.HandleMouseOver(0);
    CSWGuiPanel::OnPanelAdded();
}
#endif
// PC 0x0069CA60 GOG 0x0069C810
void CSWGuiInGameJournal::OnPanelRemoved()
{
    if (m_pManager->PanelExists(m_pMessagesPanel))
    {
        m_pMessagesPanel->SetToBeRemoved(0);
    }
    MarkNewQuestsObserved();
}

// Dead code: not in the PC executable
CResSET::CResSET()
{
    m_bServiced = FALSE;
    m_nSETSize = 0;
    m_pSection = NULL;
    m_nNumSections = 0;
}

// Dead code: not in the PC executable
CResSET::~CResSET()
{
}

// Dead code: not in the PC executable
BOOL CResSET::CopySETData(unsigned char* pSETData)
{
    if (m_bServiced == FALSE)
    {
        return FALSE;
    }
    memcpy(pSETData, m_pResource, m_nSETSize);
    return TRUE;
}

// Dead code: not in the PC executable
char* CResSET::GetSETDataPtr()
{
    return (char*)m_pResource;
}

// Dead code: not in the PC executable
unsigned long CResSET::GetSETSize()
{
    return m_nSETSize;
}

// Dead code: not in the PC executable
BOOL CResSET::IsLoaded()
{
    return m_bServiced;
}

// Dead code: not in the PC executable
BOOL CResSET::OnResourceFreed()
{
    unsigned long nSection;

    m_bServiced = FALSE;
    m_nSETSize = 0;
    if (m_pSection != NULL)
    {
        for (nSection = 0; nSection < m_nNumSections; nSection++)
        {
            if (m_pSection[nSection].m_pEntry != NULL)
            {
                delete[] m_pSection[nSection].m_pEntry;
            }
        }
        delete[] m_pSection;
        m_pSection = NULL;
    }
    m_nNumSections = 0;
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CResSET::OnResourceServiced()
{
    char szValue[256];

    if (m_pResource == NULL)
    {
        return FALSE;
    }
    if (m_bServiced != FALSE)
    {
        return TRUE;
    }

    m_nSETSize = m_nSize;
    if (CreateSectionTable() == 0)
    {
        return FALSE;
    }

    GetSectionEntryValue("GENERAL", "Type", szValue);
    if (strcmp(szValue, "SET") == 0)
    {
        GetSectionEntryValue("GENERAL", "Version", szValue);
        if (strcmp(szValue, "V1.0") == 0)
        {
            m_bServiced = TRUE;
            return TRUE;
        }
    }

    m_nSETSize = 0;
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CResSET::CreateSectionTable()
{
    char szLine[256];
    char* pLine;
    char* pEnd;
    char* pEOL;
    char* pCR;
    char* pEquals;
    char* pTrim;
    unsigned long nOffset;
    unsigned long nEntryOffset;
    unsigned long nNumSections;
    unsigned long nSection;
    unsigned long nNumEntries;
    unsigned long nEntry;
    BOOL bNewLine;

    pLine = (char*)m_pResource;
    nOffset = 0;
    nNumSections = 0;
    while (nOffset < m_nSETSize)
    {
        pLine = SkipWhiteSpace(pLine);
        if (*pLine == '[' && strchr(pLine, ']') != NULL)
        {
            nNumSections++;
        }
        pLine = GetNextLine(nOffset, &nOffset);
    }

    m_pSection = new SETSection[nNumSections];
    if (m_pSection == NULL)
    {
        return FALSE;
    }

    pLine = (char*)m_pResource;
    nOffset = 0;
    nSection = 0;
    while (nOffset < m_nSETSize)
    {
        pLine = SkipWhiteSpace(pLine);
        if (*pLine == '[' && (pEnd = strchr(pLine, ']')) != NULL)
        {
            *pEnd = '\0';
            m_pSection[nSection].m_sSection = pLine + 1;
            *pEnd = ']';

            nEntryOffset = nOffset;
            nNumEntries = 0;
            pLine = GetNextLine(nOffset, &nOffset);
            while (nOffset < m_nSETSize)
            {
                pLine = SkipWhiteSpace(pLine);
                if (*pLine == '[')
                {
                    break;
                }
                nNumEntries++;
                pLine = GetNextLine(nOffset, &nOffset);
            }

            m_pSection[nSection].m_pEntry = new SETEntry[nNumEntries];
            if (m_pSection[nSection].m_pEntry == NULL)
            {
                return FALSE;
            }

            nEntry = 0;
            pLine = GetNextLine(nEntryOffset, &nEntryOffset);
            while (nEntryOffset < m_nSETSize)
            {
                pLine = SkipWhiteSpace(pLine);
                if (*pLine == '[')
                {
                    break;
                }

                pEOL = strchr(pLine, '\n');
                pCR = strchr(pLine, '\r');
                bNewLine = TRUE;
                if (pCR < pEOL || pEOL == NULL)
                {
                    pEOL = pCR;
                    bNewLine = FALSE;
                }
                if (pEOL != NULL)
                {
                    *pEOL = '\0';
                }
                if (pEOL == NULL)
                {
                    strncpy(szLine, pLine, m_nSETSize - nEntryOffset);
                    szLine[m_nSETSize - nEntryOffset] = '\0';
                }
                else
                {
                    strcpy(szLine, pLine);
                }

                pEquals = strchr(szLine, '=');
                if (pEquals != NULL)
                {
                    *pEquals = '\0';
                    pTrim = pEquals - 1;
                    while (*pTrim == ' ' || *pTrim == '\t')
                    {
                        pTrim--;
                    }
                    pTrim = szLine;
                    while (*pTrim == ' ' || *pTrim == '\t')
                    {
                        pTrim++;
                    }
                    m_pSection[nSection].m_pEntry[nEntry].m_sEntry = pTrim;

                    if (pEOL == NULL)
                    {
                        strncpy(szLine, pLine, m_nSETSize - nEntryOffset);
                    }
                    else
                    {
                        strcpy(szLine, pLine);
                    }
                    pTrim = szLine + strlen(szLine) - 1;
                    while (*pTrim == ' ' || *pTrim == '\t')
                    {
                        pTrim--;
                    }
                    pTrim = strchr(szLine, '=') + 1;
                    while (*pTrim == ' ' || *pTrim == '\t')
                    {
                        pTrim++;
                    }
                    m_pSection[nSection].m_pEntry[nEntry].m_sValue = pTrim;
                    nEntry++;

                    if (pEOL != NULL)
                    {
                        if (bNewLine != FALSE)
                        {
                            *pEOL = '\n';
                        }
                        else
                        {
                            *pEOL = '\r';
                        }
                    }
                }
                pLine = GetNextLine(nEntryOffset, &nEntryOffset);
            }
            nOffset = nEntryOffset;

            if (nEntry != nNumEntries)
            {
                return FALSE;
            }
            m_pSection[nSection].m_nNumEntries = nNumEntries;
            nSection++;
        }
        else
        {
            pLine = GetNextLine(nOffset, &nOffset);
        }
    }

    if (nSection != nNumSections)
    {
        return FALSE;
    }
    m_nNumSections = nNumSections;
    return TRUE;
}

// Dead code: not in the PC executable
void CResSET::GetSectionEntryValue(char* szSection, char* szEntry, char* szValue)
{
    unsigned long nSection;
    unsigned long nEntry;

    for (nSection = 0; nSection < m_nNumSections; nSection++)
    {
        if (m_pSection[nSection].m_sSection == szSection)
        {
            break;
        }
    }
    if (nSection == m_nNumSections)
    {
        szValue[0] = '\0';
        return;
    }

    for (nEntry = 0; nEntry < m_pSection[nSection].m_nNumEntries; nEntry++)
    {
        if (m_pSection[nSection].m_pEntry[nEntry].m_sEntry == szEntry)
        {
            strcpy(szValue, m_pSection[nSection].m_pEntry[nEntry].m_sValue.CStr());
            break;
        }
    }
    if (nEntry == m_pSection[nSection].m_nNumEntries)
    {
        szValue[0] = '\0';
    }
}

// Dead code: not in the PC executable
char* CResSET::SkipWhiteSpace(char* pLine)
{
    while (*pLine == ' ' || *pLine == '\t')
    {
        pLine++;
    }
    return pLine;
}

// Dead code: not in the PC executable
char* CResSET::GetNextLine(unsigned long nOffsetStart, unsigned long* pOffsetEnd)
{
    char* pLine;

    pLine = (char*)m_pResource + nOffsetStart;
    while (nOffsetStart < m_nSETSize && *pLine != '\n' && *pLine != '\r')
    {
        nOffsetStart++;
        pLine++;
    }
    while (nOffsetStart < m_nSETSize && (*pLine == '\n' || *pLine == '\r'))
    {
        nOffsetStart++;
        pLine++;
    }
    *pOffsetEnd = nOffsetStart;
    return pLine;
}

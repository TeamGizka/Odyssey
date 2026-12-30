///////////////////////////////////////////////////////////////////////////////
//  cguijournal.cpp
//  The journal: the quests of the player and the tasks of each quest.
///////////////////////////////////////////////////////////////////////////////

#include "exoresman.h"

#include "cguimanager.h"
#include "cguijournal.h"
#include "cpanelingameloop.h"
#include "cguicollections.h"
#include "cpanelmessage.h"
#include "cpanelplayerstatus.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "cjournal.h"
#define STRREF_PRIMARY_QUESTS       371
#define STRREF_DESCRIPTION          373
#define STRREF_SIDE_QUESTS          372
#define STRREF_TASKS                374
#define STRREF_OR                   2090
#define STRREF_FILTER_ACTIVE        20461
#define STRREF_FILTER_MAIN          27364
#define STRREF_FILTER_SUBQUESTS     27370
#define STRREF_FILTER_COMPLETED     35742
#define STRREF_EXIT                 115254
#define STRREF_PLOT_ITEMS           128067
#define STRREF_HELP_FILTER          130128
#define STRREF_HELP_HISTORY         130129
#define STRREF_HELP_PLOT_ITEMS      130130
#define STRREF_HELP_BACK            130131
#define STRREF_HELP_JOURNAL         130268

const unsigned long CGuiJournal::m_aStrRefTopLabel[2] = { STRREF_PRIMARY_QUESTS, STRREF_DESCRIPTION };
const unsigned long CGuiJournal::m_aStrRefBottomLabel[2] = { STRREF_SIDE_QUESTS, STRREF_TASKS };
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

// PC 0x0052EF90
CGuiJournal::CGuiJournal(CManagerWarriors* pManager)
    : CGuiPanel(pManager),
      m_cRimLoader(0)
{
    m_nFilter = JOURNAL_FILTER_ACTIVE;
    m_pJournal = NULL;
    m_bTasksChanged = FALSE;

    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    m_pJournal = pPlayer->GetJournal();
    if (m_pJournal == NULL)
    {
        pManager->DeletePanel(PANEL_JOURNAL);
        return;
    }

    m_nGender = pPlayer->GetGender();
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CGuiJournal::OnRStickUp);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CGuiJournal::OnRStickDown);
    AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CGuiJournal::OnMouseMove);

    StartLoadFromLayout("lti_journal");
    InitControl(m_btnFilter, "ButtonFilter", TRUE);
    InitControl(m_btnReview, "ButtonReview", TRUE);
    InitControl(m_btnPlot, "ButtonPlot", TRUE);
    InitControl(m_btnExit, "ButtonExit", TRUE);
    if (g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        CGuiButton* pButton = m_btnExit.AsButton();
        pButton->m_cText.m_cParams.SetStrRef(STRREF_EXIT);
    }

    if (!Kiosk)
    {
        m_btnFilter.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiJournal::OnFilterChange);
        m_btnFilter.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiJournal::OnFilterChange);
        m_btnFilter.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiJournal::OnEnter);
        m_btnFilter.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiJournal::OnExit);
        if (!pPlayer->GetLevelUpDisabled())
        {
            m_btnReview.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiJournal::OnMessageButton);
            m_btnReview.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiJournal::OnMessageButton);
            m_btnReview.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiJournal::OnEnter);
            m_btnReview.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiJournal::OnExit);
            m_btnPlot.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiJournal::OnPlotButton);
            m_btnPlot.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CGuiJournal::OnPlotButton);
            m_btnPlot.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiJournal::OnEnter);
            m_btnPlot.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiJournal::OnExit);
        }
    }
    m_btnExit.AddEvent(GUIEVENT_ACTIVATE, pManager->GetPanel(PANEL_IN_GAME_LOOP), (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    m_btnExit.AddEvent(GUIEVENT_SELECT, pManager->GetPanel(PANEL_IN_GAME_LOOP), (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    m_btnExit.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiJournal::OnEnter);
    m_btnExit.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CGuiJournal::OnExit);

    CGuiListBox& cTasks = m_lbTasks;
    cTasks.SetActivateSelection(FALSE);
    cTasks.SetClickSelectItems(TRUE);
    m_lbQuests.SetClickSelectItems(TRUE);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CGuiJournal::OnListUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CGuiJournal::OnListDown);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CGuiJournal::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CGuiJournal::OnPageDown);
    CManagerWarriors* pWarriorsManager = pManager->AsWarriorsManager();
    pWarriorsManager->GetPanel(PANEL_HELP_BAR)->SetVisible(TRUE);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, pManager->GetPanel(PANEL_IN_GAME_LOOP), (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_JOURNAL);

    InitControl(m_lbQuests, "ListBoxQuests", TRUE);
    InitControl(cTasks, "ListBoxTasks", TRUE);
    InitControl(m_lblDescription, "LabelDescription", TRUE);
    InitControl(m_lbDesc, "ListboxDesc", TRUE);
    InitControl(m_lblFilter, "LabelFilter", TRUE);
    InitControl(m_lblLegend, "Llegend", TRUE);
    InitControl(m_lblJournal, "Ljou", TRUE);
    if (Kiosk)
    {
        m_btnFilter.AddEventFade(1.0f, 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_btnReview.AddEventFade(1.0f, 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_btnPlot.AddEventFade(1.0f, 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
    else if (pPlayer->GetLevelUpDisabled())
    {
        m_btnReview.AddEventFade(1.0f, 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_btnPlot.AddEventFade(1.0f, 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
    StopLoadFromLayout();

    CGuiLabel& cDescription = m_lblDescription;
    cDescription.m_bEnabled = FALSE;
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CGuiJournal::OnLeftRightButton);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CGuiJournal::OnLeftRightButton);
    m_bLoaded = TRUE;
    LoadJournal();
    SetActiveControl(&m_lbQuests, FALSE);
    m_lbQuests.SetActive(TRUE);
}

// PC 0x0052D460
void CGuiJournal::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnFilter)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_FILTER);
    }
    else if (pControl == &m_btnReview)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_HISTORY);
    }
    else if (pControl == &m_btnPlot)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_PLOT_ITEMS);
    }
    else if (pControl == &m_btnExit)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
    }
    else
    {
        CExoString sEmpty("");
        m_pManager->AsWarriorsManager()->SetHelpBarText(sEmpty);
    }
}

// PC 0x0052D590
void CGuiJournal::OnExit(CGuiControl* pControl, long nParam)
{
    CExoString sEmpty("");
    m_pManager->AsWarriorsManager()->SetHelpBarText(sEmpty);
}

// PC 0x0052D980
void CGuiJournal::OnListUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 2 || nParam == 3)
    {
        return;
    }

    int nFocus = 0;
    if (!m_lbQuests.GetActive())
    {
        if (m_lbTasks.GetActive())
        {
            nFocus = 1;
        }
        else if (m_btnFilter.GetActive())
        {
            nFocus = JOURNAL_BUTTON_FILTER;
        }
        else if (m_btnReview.GetActive())
        {
            nFocus = JOURNAL_BUTTON_REVIEW;
        }
        else if (m_btnPlot.GetActive())
        {
            nFocus = JOURNAL_BUTTON_PLOT;
        }
        else if (m_btnExit.GetActive())
        {
            nFocus = JOURNAL_BUTTON_EXIT;
        }
    }

    m_lbQuests.SetActive(FALSE);
    m_lbTasks.SetActive(FALSE);
    m_btnFilter.SetActive(FALSE);
    m_btnReview.SetActive(FALSE);
    m_btnPlot.SetActive(FALSE);
    m_btnExit.SetActive(FALSE);

    if (nFocus == 1)
    {
        m_bPassInputToControl = FALSE;
        if (m_lbTasks.GetSelectedItem() > 0)
        {
            m_lbTasks.SetActive(TRUE);
            m_bPassInputToControl = TRUE;
        }
        else
        {
            SetLastBottomButton();
        }
    }
    else if (nFocus == 0)
    {
        m_bPassInputToControl = FALSE;
        if (m_lbQuests.GetSelectedItem() > 0)
        {
            m_lbQuests.SetActive(TRUE);
            m_bPassInputToControl = TRUE;
        }
        else
        {
            SetLastBottomButton();
        }
    }
    else if (nFocus == JOURNAL_BUTTON_FILTER || nFocus == JOURNAL_BUTTON_REVIEW)
    {
        if (m_lbQuests.GetNumItems() == 0)
        {
            SetActiveControl(&m_lbTasks, TRUE);
            m_lbTasks.SetActive(TRUE);
        }
        else
        {
            SetActiveControl(&m_lbQuests, TRUE);
            m_lbQuests.SetActive(TRUE);
        }
    }
    else if (nFocus == JOURNAL_BUTTON_PLOT)
    {
        SetActiveControl(&m_lbTasks, TRUE);
        m_lbTasks.SetActive(TRUE);
    }
    else if (nFocus == JOURNAL_BUTTON_EXIT)
    {
        SetActiveControl(&m_lbTasks, TRUE);
        m_lbTasks.SetActive(TRUE);
    }
}

// PC 0x0052DB20
void CGuiJournal::OnListDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -2 || nParam == -3)
    {
        return;
    }

    int nFocus = 0;
    if (!m_lbQuests.GetActive())
    {
        if (m_lbTasks.GetActive())
        {
            nFocus = 1;
        }
        else if (m_btnFilter.GetActive())
        {
            nFocus = JOURNAL_BUTTON_FILTER;
        }
        else if (m_btnReview.GetActive())
        {
            nFocus = JOURNAL_BUTTON_REVIEW;
        }
        else if (m_btnPlot.GetActive())
        {
            nFocus = JOURNAL_BUTTON_PLOT;
        }
        else if (m_btnExit.GetActive())
        {
            nFocus = JOURNAL_BUTTON_EXIT;
        }
    }

    m_lbQuests.SetActive(FALSE);
    m_lbTasks.SetActive(FALSE);
    m_btnFilter.SetActive(FALSE);
    m_btnReview.SetActive(FALSE);
    m_btnPlot.SetActive(FALSE);
    m_btnExit.SetActive(FALSE);

    if (nFocus == 1)
    {
        m_bPassInputToControl = FALSE;
        if (m_lbTasks.GetSelectedItem() < m_lbTasks.GetNumItems() - 1)
        {
            m_lbTasks.SetActive(TRUE);
            m_bPassInputToControl = TRUE;
        }
        else
        {
            SetLastBottomButton();
        }
    }
    else if (nFocus == 0)
    {
        m_bPassInputToControl = FALSE;
        if (m_lbQuests.GetSelectedItem() < m_lbQuests.GetNumItems() - 1)
        {
            m_lbQuests.SetActive(TRUE);
            m_bPassInputToControl = TRUE;
        }
        else
        {
            SetLastBottomButton();
        }
    }
    else if (nFocus == JOURNAL_BUTTON_FILTER || nFocus == JOURNAL_BUTTON_REVIEW)
    {
        if (m_lbQuests.GetNumItems() == 0)
        {
            m_lbTasks.SetSelectedControl(0, TRUE);
            SetActiveControl(&m_lbTasks, FALSE);
            m_lbTasks.SetActive(TRUE);
        }
        else
        {
            m_lbQuests.SetSelectedControl(0, TRUE);
            SetActiveControl(&m_lbQuests, FALSE);
            m_lbQuests.SetActive(TRUE);
        }
    }
    else if (nFocus == JOURNAL_BUTTON_PLOT)
    {
        m_lbTasks.SetSelectedControl(0, TRUE);
        SetActiveControl(&m_lbTasks, TRUE);
        m_lbTasks.SetActive(TRUE);
    }
    else if (nFocus == JOURNAL_BUTTON_EXIT)
    {
        m_lbTasks.SetSelectedControl(0, TRUE);
        SetActiveControl(&m_lbTasks, TRUE);
        m_lbTasks.SetActive(TRUE);
    }
}

// PC 0x0052DD00
CGuiJournal::~CGuiJournal()
{
    if (m_pJournal != NULL)
    {
        int nViewed = m_lViewedQuests.num;
        for (int nQuest = 0; nQuest < nViewed; nQuest++)
        {
            CQuest* pQuest = m_pJournal->GetQuest(m_lViewedQuests[nQuest], TRUE);
            if (pQuest != NULL)
            {
                pQuest->m_bUpdated = FALSE;
            }
        }
    }
}

// PC 0x0052D600
void CGuiJournal::SetLastBottomButton()
{
    m_btnFilter.SetActive(TRUE);
    SetActiveControl(&m_btnFilter, TRUE);
}

//
//
//
//
//
//
// PC 0x0052D630
void CGuiJournal::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    if (!m_lbQuests.GetActive() && m_lbTasks.GetActive())
    {
        m_lbTasks.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
    }
    else
    {
        m_lbQuests.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
    }
}

// PC 0x0052D680
void CGuiJournal::OnPageDown(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    if (!m_lbQuests.GetActive() && m_lbTasks.GetActive())
    {
        m_lbTasks.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
    }
    else
    {
        m_lbQuests.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
    }
}

// PC 0x0052D6D0
void CGuiJournal::OnPanelAdded()
{
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS) != NULL)
    {
        ((CPanelPlayerStatus*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))->RemoveStatus(PLAYER_STATUS_JOURNAL_UPDATED);
        ((CPanelPlayerStatus*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))->RemoveStatus(PLAYER_STATUS_QUEST_COMPLETE);
    }
}

// PC 0x0052D720
void CGuiJournal::Update(float fElapsed)
{
    CGuiPanel::Update(fElapsed);
    if (m_bTasksChanged)
    {
        m_bTasksChanged = FALSE;
        m_lbQuests.GetSelectedControl();
    }
}

void CGuiJournal::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam < -1 || nParam > 1 || nParam > 0)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_JOURNAL);
    }
}

// PC 0x0052D750
void CGuiJournal::OnMessageButton(CGuiControl* pControl, long nParam)
{
    if ((nParam < -1 || nParam > 1 || nParam > 0) && E3 != BUILDTYPE_E3)
    {
        g_pAppBase->GetGuiManager()->ShowMessagePanel();
    }
}

// PC 0x0052D780
void CGuiJournal::OnPlotButton(CGuiControl* pControl, long nParam)
{
    if (nParam < -1 || nParam > 1 || nParam > 0)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_INVENTORY, 0);
        CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
        ((CPanelInventory*)pManager->GetPanel(PANEL_INVENTORY))->AddFilter(CPanelInventory::FILTER_PLOT);
        pManager = m_pManager->AsWarriorsManager();
        ((CPanelInventory*)pManager->GetPanel(PANEL_INVENTORY))->SetTitle(STRREF_PLOT_ITEMS);
    }
}

// PC 0x0052DFA0
void CGuiJournal::OnLeftRightButton(CGuiControl* pControl, long nParam)
{
    int nFocus = 0;
    if (m_lbQuests.GetActive())
    {
        nFocus = 0;
    }
    else if (m_lbTasks.GetActive())
    {
        nFocus = 1;
    }
    else if (m_btnFilter.GetActive())
    {
        nFocus = JOURNAL_BUTTON_FILTER;
    }
    else if (m_btnReview.GetActive())
    {
        nFocus = JOURNAL_BUTTON_REVIEW;
    }
    else if (m_btnPlot.GetActive())
    {
        nFocus = JOURNAL_BUTTON_PLOT;
    }
    else if (m_btnExit.GetActive())
    {
        nFocus = JOURNAL_BUTTON_EXIT;
    }

    if (nParam == 1)
    {
        m_lbQuests.SetActive(FALSE);
        m_lbTasks.SetActive(FALSE);
        m_btnFilter.SetActive(FALSE);
        m_btnReview.SetActive(FALSE);
        m_btnPlot.SetActive(FALSE);
        m_btnExit.SetActive(FALSE);
        switch (nFocus)
        {
            case 0:
                if (m_nFilter == JOURNAL_FILTER_COMPLETE)
                {
                    m_btnFilter.SetActive(TRUE);
                    SetActiveControl(&m_btnFilter, TRUE);
                }
                else
                {
                    FlagCurrentQuestAsViewed();
                    m_lbTasks.SetActive(TRUE);
                    SetActiveControl(&m_lbTasks, TRUE);
                }
                break;
            case 1:
                m_lbTasks.SetActive(TRUE);
                break;
            case JOURNAL_BUTTON_FILTER:
                m_nActiveButton = JOURNAL_BUTTON_REVIEW;
                m_btnReview.SetActive(TRUE);
                SetActiveControl(&m_btnReview, TRUE);
                break;
            case JOURNAL_BUTTON_REVIEW:
                m_nActiveButton = JOURNAL_BUTTON_PLOT;
                m_btnPlot.SetActive(TRUE);
                SetActiveControl(&m_btnPlot, TRUE);
                break;
            case JOURNAL_BUTTON_PLOT:
                m_nActiveButton = JOURNAL_BUTTON_EXIT;
                m_btnExit.SetActive(TRUE);
                SetActiveControl(&m_btnExit, TRUE);
                break;
            default:
                m_nActiveButton = JOURNAL_BUTTON_FILTER;
                SetLastBottomButton();
                break;
        }
    }
    else if (nParam == -1)
    {
        m_lbQuests.SetActive(FALSE);
        m_lbTasks.SetActive(FALSE);
        m_btnFilter.SetActive(FALSE);
        m_btnReview.SetActive(FALSE);
        m_btnPlot.SetActive(FALSE);
        m_btnExit.SetActive(FALSE);
        switch (nFocus)
        {
            case 0:
                m_lbQuests.SetActive(TRUE);
                break;
            case 1:
                m_lbQuests.SetActive(TRUE);
                SetActiveControl(&m_lbQuests, TRUE);
                break;
            case JOURNAL_BUTTON_FILTER:
                m_nActiveButton = JOURNAL_BUTTON_EXIT;
                m_btnExit.SetActive(TRUE);
                SetActiveControl(&m_btnExit, TRUE);
                break;
            case JOURNAL_BUTTON_REVIEW:
                m_nActiveButton = JOURNAL_BUTTON_FILTER;
                m_btnFilter.SetActive(TRUE);
                SetActiveControl(&m_btnFilter, TRUE);
                break;
            case JOURNAL_BUTTON_PLOT:
                m_nActiveButton = JOURNAL_BUTTON_REVIEW;
                m_btnReview.SetActive(TRUE);
                SetActiveControl(&m_btnReview, TRUE);
                break;
            default:
                m_nActiveButton = JOURNAL_BUTTON_PLOT;
                m_btnPlot.SetActive(TRUE);
                SetActiveControl(&m_btnPlot, TRUE);
                break;
        }
    }
}

// PC 0x0052E2A0
void CGuiJournal::OnMouseMove(CGuiControl* pControl, long nParam)
{
    if (pControl != NULL)
    {
        CGuiListBox* pListBox = pControl->AsCGuiListBox();
        if (pListBox != NULL && pListBox != m_pActiveControl && pControl != &m_lbQuests && pControl == &m_lbTasks)
        {
            FlagCurrentQuestAsViewed();
        }
    }
}

// PC 0x0052E2E0
void CGuiJournal::OnTaskSelect(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        CExoLocString lsTask;
        CExoLocString lsSeparator;
        CGuiLabel* pLabel = (CGuiLabel*)m_lbTasks.GetSelectedControl();
        int nSelected = m_lbTasks.GetSelectedItem();
        lsTask.SetString(pLabel->m_cText.m_cParams.m_sText);
        lsSeparator.SetStringRef(STRREF_OR);
        if (lsTask.GetString(m_nGender) == lsSeparator.GetString(0))
        {
            if (m_nSelectedTask > nSelected)
            {
                m_lbTasks.SetSelectedControl(nSelected - 1, FALSE);
            }
            else
            {
                m_lbTasks.SetSelectedControl(nSelected + 1, FALSE);
            }
            return;
        }
        m_nSelectedTask = nSelected;
        CExoLocString lsQuest;
        if (m_lbQuests.GetSelectedControl() != NULL)
        {
            CGuiLabel* pQuestLabel = (CGuiLabel*)m_lbQuests.GetSelectedControl();
            lsQuest.SetString(pQuestLabel->m_cText.m_cParams.m_sText);
        }
        CQuest* pQuest = m_pJournal->GetQuestByName(lsQuest);
        if (pQuest != NULL)
        {
            for (int nGroup = 0; nGroup < pQuest->m_lstTaskGroups.GetSize(); nGroup++)
            {
                CTaskGroup* pGroup = pQuest->GetTaskGroup(nGroup);
                if (pGroup != NULL && pGroup->m_bActive)
                {
                    for (int nTask = 0; nTask < pGroup->m_lstTasks.GetSize(); nTask++)
                    {
                        CTask* pTask = pGroup->GetTask(nTask);
                        if (pTask != NULL && pTask->m_lsName.GetString(m_nGender) == lsTask.GetString(m_nGender))
                        {
                            SetText(pTask->m_lsSummary.GetString(m_nGender));
                            break;
                        }
                    }
                }
            }
        }
    }
}

// PC 0x0052E680
void CGuiJournal::OnQuestSelect(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        CExoArrayList<CGuiControl*> lControls;
        CExoLocString lsQuest;
        CGuiExtent cExtent;
        CExoArrayList<CGuiControl*> lSeparators;
        if (m_pJournal == NULL)
        {
            return;
        }

        CGuiLabel* pQuestLabel = (CGuiLabel*)m_lbQuests.GetSelectedControl();
        lsQuest.SetString(pQuestLabel->m_cText.m_cParams.m_sText);

        CQuest* pQuest = m_pJournal->GetQuestByName(lsQuest);
        if (pQuest == NULL)
        {
            CExoString sError;
            sError.Format("Could not find quest %s.  Bad label on button!", lsQuest.GetString(m_nGender).CStr());
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sError.CStr());
            return;
        }

        m_nSelectedTask = 0;
        m_lbTasks.ClearItems();
        cExtent = m_lbTasks.m_cItemExtent;
        cExtent.m_nHeight = 25;
        CGuiLabelHilight* pProto = (CGuiLabelHilight*)m_lbTasks.GetProtoItem();
        int nGroups = pQuest->m_lstTaskGroups.num;
        lControls.SetSize(0);
        if (m_nFilter != JOURNAL_FILTER_COMPLETE)
        {
            for (int nGroup = 0; nGroup < nGroups; nGroup++)
            {
                CTaskGroup* pGroup = pQuest->GetTaskGroup(nGroup);
                if (pGroup->m_bActive && pGroup->IsComplete() != TRUE)
                {
                    int nTasks = pGroup->m_lstTasks.num;
                    int nCompleteTask = -1;
                    if (!pGroup->m_bANDGroup)
                    {
                        for (int nTask = 0; nTask < nTasks; nTask++)
                        {
                            CTask* pGroupTask = pGroup->GetTask(nTask);
                            if (pGroupTask->m_bComplete)
                            {
                                nCompleteTask = nTask;
                                break;
                            }
                        }
                    }
                    for (int nTask = 0; nTask < nTasks; nTask++)
                    {
                        if (nCompleteTask < 0 || nCompleteTask == nTask)
                        {
                            CTask* pTask = pGroup->GetTask(nTask);
                            if (!pTask->m_bComplete)
                            {
                                cExtent.m_nHeight = 25;
                                CGuiLabelHilight* pLabel = new CGuiLabelHilight();
                                pLabel->Initialize(cExtent, pProto);
                                pLabel->m_cText.m_cParams.SetText(pTask->m_lsName.GetString(m_nGender));
                                cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1);
                                if (pTask->m_bComplete)
                                {
                                    pLabel->m_cText.m_cParams.SetColor(Vector(0.0f, 0.0f, 1.0f));
                                }
                                pLabel->SetExtent(cExtent);
                                pLabel->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiJournal::OnTaskSelect);
                                lControls.Add(pLabel);
                                if (!pGroup->m_bANDGroup && nTask != nTasks - 1)
                                {
                                    CGuiLabelHilight* pSeparator = new CGuiLabelHilight();
                                    pSeparator->Initialize(cExtent, pProto);
                                    pSeparator->m_cText.m_cParams.SetStrRef(STRREF_OR);
                                    pSeparator->m_cText.SetAlignment(CGuiTextParams::ALIGNMENT_CENTER);
                                    cExtent.m_nHeight = pSeparator->m_cText.GetIdealHeight(-1);
                                    pSeparator->SetExtent(cExtent);
                                    pSeparator->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiJournal::OnTaskSelect);
                                    lSeparators.Add(pSeparator);
                                    lControls.Add(pSeparator);
                                }
                            }
                        }
                    }
                }
            }
        }

        SetText(pQuest->m_lsDescription.GetString(m_nGender));
        m_lbTasks.AddControls(lControls, TRUE, FALSE, TRUE, TRUE);
        for (int nSeparator = 0; nSeparator < lSeparators.num; nSeparator++)
        {
            CGuiControl* pSeparator = lSeparators[nSeparator];
            pSeparator->SetIgnoreMouse(TRUE);
        }
        m_bTasksChanged = TRUE;
    }
}
// PC 0x0052EC10
void CGuiJournal::LoadJournal()
{
    CExoArrayList<CGuiControl*> lControls;
    CGuiExtent cExtent;
    m_pJournal = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetJournal();
    if (m_pJournal == NULL)
    {
        return;
    }

    SetText(CExoString());
    unsigned int nStrRef;
    switch (m_nFilter)
    {
        case JOURNAL_FILTER_SIDE:
            nStrRef = STRREF_FILTER_MAIN;
            break;
        case JOURNAL_FILTER_MAIN:
            nStrRef = STRREF_FILTER_SUBQUESTS;
            break;
        case JOURNAL_FILTER_COMPLETE:
            nStrRef = STRREF_FILTER_COMPLETED;
            break;
        default:
            nStrRef = STRREF_FILTER_ACTIVE;
            break;
    }
    m_lblFilter.m_cText.m_cParams.SetStrRef(nStrRef);

    m_lbQuests.ClearItems();
    m_lbTasks.ClearItems();
    cExtent = m_lbQuests.m_cItemExtent;
    cExtent.m_nHeight = 25;
    CGuiLabelHilight* pProto = (CGuiLabelHilight*)m_lbQuests.GetProtoItem();
    int nQuests = m_pJournal->m_lstQuests.num;
    lControls.SetSize(0);
    for (int nQuest = nQuests - 1; nQuest >= 0; nQuest--)
    {
        CQuest* pQuest = m_pJournal->GetQuest(nQuest, TRUE);
        BOOL bHide;
        BOOL bFiltered;
        switch (m_nFilter)
        {
            case JOURNAL_FILTER_SIDE:
                bFiltered = pQuest->m_bComplete || pQuest->m_bMainQuest;
                bHide = !pQuest->m_bActive || pQuest->m_bComplete || bFiltered;
                break;
            case JOURNAL_FILTER_MAIN:
                bFiltered = pQuest->m_bComplete || !pQuest->m_bMainQuest;
                bHide = !pQuest->m_bActive || pQuest->m_bComplete || bFiltered;
                break;
            case JOURNAL_FILTER_COMPLETE:
                bHide = !pQuest->m_bComplete;
                break;
            default:
                bFiltered = pQuest->m_bComplete;
                bHide = !pQuest->m_bActive || pQuest->m_bComplete || bFiltered;
                break;
        }
        if (!bHide)
        {
            CExoString sName = pQuest->m_lsName.GetString(m_nGender);
            if (sName > NULL)
            {
                CGuiLabelHilight* pLabel = new CGuiLabelHilight();
                pLabel->Initialize(cExtent, pProto);
                pLabel->SetUserData(nQuest);
                CGuiTextParams* pParams = &pLabel->m_cText.m_cParams;
                pParams->SetText(sName);
                cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1);
                if (pQuest->m_bUpdated && !pQuest->m_bComplete)
                {
                    pParams->m_bHilightText = TRUE;
                    pLabel->SetExtent(cExtent);
                }
                else
                {
                    pLabel->SetExtent(cExtent);
                }
                pLabel->SetExtent(cExtent);
                pLabel->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CGuiJournal::OnQuestSelect);
                lControls.Add(pLabel);
            }
        }
    }
    m_lbQuests.AddControls(lControls, TRUE, FALSE, TRUE, TRUE);
    m_lbQuests.SetSelectedControl(0, FALSE);
}

// PC 0x0052D7E0
void CGuiJournal::OnRStickUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_UP, 1);
    }
}

// PC 0x0052D810
void CGuiJournal::OnRStickDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_DOWN, 1);
    }
}

// PC 0x0052EF50
void CGuiJournal::OnFilterChange(CGuiControl* pControl, long nParam)
{
    if (nParam != 1 && nParam != 3 && E3 != BUILDTYPE_E3)
    {
        m_nFilter = (m_nFilter + 1) % JOURNAL_NUM_FILTERS;
        LoadJournal();
    }
}

// PC 0x0052D840
void CGuiJournal::SetText(CExoString sText)
{
    m_lbDesc.ClearItems();
    CGuiExtent cExtent = m_lbDesc.m_cExtent;
    cExtent.m_nWidth -= m_lbDesc.m_cScrollBar.m_cExtent.m_nWidth;
    m_lblDescription.SetExtent(cExtent);
    m_lblDescription.m_cText.m_cParams.SetText(sText);
    int nHeight = m_lblDescription.m_cText.GetIdealHeight(-1) + 2;
    if (nHeight == 0)
    {
        nHeight = 1;
    }
    cExtent.m_nHeight = nHeight;
    m_lblDescription.SetExtent(cExtent);
    CGuiControl* pControl = &m_lblDescription;
    m_lbDesc.AddControls(&pControl, 1, FALSE, FALSE, FALSE, TRUE);
}

// PC 0x0052D930
void CGuiJournal::FlagCurrentQuestAsViewed()
{
    if (m_lbQuests.GetActive())
    {
        CGuiControl* pControl = m_lbQuests.GetSelectedControl();
        if (pControl != NULL)
        {
            CGuiLabelHilight* pLabel = pControl->AsLabelHilight();
            if (pLabel != NULL)
            {
                pLabel->m_cText.m_cParams.m_bHilightText = FALSE;
                CQuest* pQuest = m_pJournal->GetQuest(pLabel->GetUserData(), TRUE);
                if (pQuest != NULL)
                {
                    pQuest->m_bUpdated = FALSE;
                }
            }
        }
    }
}

void CGuiJournal::OnSort(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        m_bLoaded = !m_bLoaded;
        LoadJournal();
    }
}

void CGuiJournal::SortUpdatedControlsToTop(CExoArrayList<CGuiControl*>& lControls)
{
    int nControls = lControls.num;
    for (int i = 0; i < nControls; i++)
    {
        if (!lControls[i]->AsLabelHilight()->m_cText.m_cParams.m_bHilightText)
        {
            for (int j = i + 1; j < nControls; j++)
            {
                if (lControls[j]->AsLabelHilight()->m_cText.m_cParams.m_bHilightText)
                {
                    CGuiControl* pControl = lControls[i];
                    lControls[i] = lControls[j];
                    lControls[j] = pControl;
                }
            }
        }
    }
}

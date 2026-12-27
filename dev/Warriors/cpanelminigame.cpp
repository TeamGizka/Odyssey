///////////////////////////////////////////////////////////////////////////////
//  cpanelminigame.cpp
//
//  The page of the main menu that starts a flying mission already unlocked.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <stdlib.h>
#include "exobase.h"
#include "cpanelminigame.h"
#include "cguimanager.h"
#include "cpanelmenu.h"
#include "cpanelmgspecialselect.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cgameoptions.h"
#include "exo2da.h"

#define STRREF_HELP_BACK            130068
#define STRREF_HELP_SELECT          130069
#define STRREF_MISSION_LOCKED       49245
#define STRREF_MISSION_LOCKED_DESC  113184

// The mission 13 is not played: the 14th row stands in its place.
#define MG_MISSION_GROUP_UNUSED     13
#define MG_MISSION_GROUP_LAST       14

#define MINIGAME_ROW_HEIGHT         25

// PC 0x0056CC20
CPanelMinigame::CPanelMinigame(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    CGuiExtent cTitleExtent;
    CGuiExtent cScoreExtent;
    CExoArrayList<CGuiControl*> lTitles;
    CExoArrayList<CGuiControl*> lScores;

    StartLoadFromLayout("lti_minigames");
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelMinigame::OnBackButton);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CPanelMinigame::OnBackButton);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelMinigame::OnBackButton);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelMinigame::OnRStickUp);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelMinigame::OnRStickDown);
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    InitControl(m_lbMinigames, "ListBoxMiniGames", TRUE);
    m_lbMinigames.SetClickSelectItems(TRUE);
    InitControl(m_btnBack, "ButtonBack", TRUE);
    InitControl(m_btnSelect, "ButtonSelect", TRUE);
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMinigame::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMinigame::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMinigame::OnEnter);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelMinigame::OnExit);
    m_btnSelect.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMinigame::OnSelectButton);
    m_btnSelect.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMinigame::OnSelectButton);
    m_btnSelect.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMinigame::OnEnter);
    m_btnSelect.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelMinigame::OnExit);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelMinigame::OnListUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelMinigame::OnListDown);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelMinigame::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelMinigame::OnPageDown);
    CManagerWarriors* pWarriorsManager = pManager->AsWarriorsManager();
    if (pWarriorsManager->GetPanel(PANEL_HELP_BAR) == NULL)
    {
        pManager->NewPanel(PANEL_HELP_BAR, 0);
        pManager->GetPanel(PANEL_HELP_BAR)->m_fAlpha = 0.0f;
    }
    pWarriorsManager = pManager->AsWarriorsManager();
    CGuiPanel* pHelpBar = pWarriorsManager->GetPanel(PANEL_HELP_BAR);
    pHelpBar->m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    InitControl(m_lblDesc, "OptionsDescLabel", TRUE);
    InitControl(m_lbDesc, "ListDesc", TRUE);
    InitControl(m_lbScore, "ListScore", TRUE);
    InitControl(m_lblHeading, "LabelHeading", TRUE);
    InitControl(m_lblHigh, "LabelHigh", TRUE);
    StopLoadFromLayout();
    m_lblDesc.SetEnabledFlag(FALSE);
    m_lbMinigames.AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelMinigame::OnChangeItem);
    m_lbMinigames.AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelMinigame::OnChangeItem);

    if (g_pAppBase->GetCampaign()->m_pMiniGame)
    {
        g_pAppBase->GetCampaign()->DeleteMiniGame();
    }
    LoadMGGroupData();

    cTitleExtent = m_lbMinigames.m_cItemExtent;
    cScoreExtent = m_lbScore.m_cItemExtent;
    CGuiButton* pTitleProto = (CGuiButton*)m_lbMinigames.GetProtoItem();
    CGuiButton* pScoreProto = (CGuiButton*)m_lbScore.GetProtoItem();
    lTitles.SetSize(m_nMissions);
    lScores.SetSize(m_nMissions);
    CExoString sNoScore("---");
    for (int nMission = 0; nMission < m_nMissions; nMission++)
    {
        CGuiButton* pTitle = new CGuiButton;
        CGuiButton* pScore = new CGuiButton;
        pTitle->Initialize(cTitleExtent, pTitleProto);
        pScore->Initialize(cScoreExtent, pScoreProto);
        if (g_pAppBase->GetGameOptions()->GetMGUnlocked(m_pMissions[nMission].m_nGroup))
        {
            pTitle->m_cText.m_cParams.SetStrRef(m_pMissions[nMission].m_nTitleStrRef);
            int nScore = g_pAppBase->GetGameOptions()->GetMGHighScore(m_pMissions[nMission].m_nMissionGroup);
            if (nScore != -1)
            {
                pScore->m_cText.m_cParams.SetText(nScore);
            }
            else
            {
                pScore->m_cText.m_cParams.SetText(sNoScore);
            }
        }
        else
        {
            pTitle->m_cText.m_cParams.SetStrRef(STRREF_MISSION_LOCKED);
            pTitle->m_cEventScheduler.AddEventFade(1.0f, 0.3f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
            pScore->m_cText.m_cParams.SetText(sNoScore);
        }
        cTitleExtent.m_nHeight = MINIGAME_ROW_HEIGHT;
        pTitle->SetExtent(cTitleExtent);
        cScoreExtent.m_nHeight = MINIGAME_ROW_HEIGHT;
        pScore->SetExtent(cScoreExtent);
        pTitle->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMinigame::OnSelectButton);
        pTitle->AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelMinigame::OnSelectButton);
        pTitle->AddEvent(GUIEVENT_SELECT_UP, this, (PFNGUIEVENT)&CPanelMinigame::OnSelectButton);
        pTitle->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMinigame::OnChangeItem);
        pTitle->m_cText.m_cParams.SetAlignment((pTitle->m_cText.m_cParams.m_nAlignment & CGuiImageParams::ALIGNMENT_HORIZONTAL) | CGuiImageParams::ALIGNMENT_VCENTER);
        pScore->m_cText.SetAlignment((pScore->m_cText.m_cParams.m_nAlignment & CGuiImageParams::ALIGNMENT_HORIZONTAL) | CGuiImageParams::ALIGNMENT_VCENTER);
        lTitles[nMission] = pTitle;
        lScores[nMission] = pScore;
    }
    m_lbMinigames.AddControls(lTitles, TRUE, FALSE, FALSE, TRUE);
    m_lbMinigames.SetSelectedControl(0, FALSE);
    CGuiPanel::SetActiveControl(&m_btnSelect, FALSE);
    m_lbScore.AddControls(lScores, TRUE, FALSE, FALSE, TRUE);
    m_lbScore.SetSelectedControl(-1, FALSE);
    m_lbScore.SetMouseEnabled(FALSE);
    if (m_nMissions > 0)
    {
        OnChangeItem(&m_lbMinigames, -1);
    }
}


// PC 0x0056C2D0
void CPanelMinigame::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam < -1 || nParam > 1 || nParam > 0)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_MINIGAME);
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_MENU, 1);
        g_pAppBase->GetGuiManager()->GetPanel(PANEL_MENU)->SetVisible(TRUE);
        ((CPanelMenu*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_MENU))->ShowMenu(TRUE, 0.0f);
    }
}

// PC 0x0056C250
void CPanelMinigame::OnListUp(CGuiControl* pControl, long nParam)
{
    if (m_pActiveControl != &m_lbMinigames)
    {
        m_lbMinigames.HandleInputEvent(GUIEVENT_UP, nParam);
    }
}

// PC 0x0056C270
void CPanelMinigame::OnListDown(CGuiControl* pControl, long nParam)
{
    if (m_pActiveControl != &m_lbMinigames)
    {
        m_lbMinigames.HandleInputEvent(GUIEVENT_DOWN, nParam);
    }
}

// PC 0x0056C290
void CPanelMinigame::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbDesc.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
}

// PC 0x0056C2B0
void CPanelMinigame::OnPageDown(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbDesc.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
}

// PC 0x0056C350
void CPanelMinigame::OnRStickUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_UP, 1);
    }
}

// PC 0x0056C380
void CPanelMinigame::OnRStickDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_DOWN, 1);
    }
}

// PC 0x0056C180
void CPanelMinigame::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnBack)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
    }
    else if (pControl == &m_btnSelect)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SELECT);
    }
    else
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText("");
    }
}

void CPanelMinigame::OnExit(CGuiControl* pControl, long nParam)
{
}

// PC 0x0056C500
void CPanelMinigame::OnSelectButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        CMGMission& cMission = m_pMissions[m_lbMinigames.GetSelectedItem()];
        int nMissionGroup = cMission.m_nMissionGroup;
        if (nMissionGroup == MG_MISSION_GROUP_UNUSED)
        {
            nMissionGroup = MG_MISSION_GROUP_LAST;
        }
        if (g_pAppBase->GetGameOptions()->GetMGUnlocked(cMission.m_nGroup))
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_MINIGAME);
            g_pAppBase->m_cXbInput.SetActiveGamepad(g_pAppBase->m_cXbInput.m_cGUIInput.m_aActions[GUIACTION_GAMEPAD].m_nState, 0);
            CGameOptions* pGameOptions = g_pAppBase->GetGameOptions();
            int* pnWeapons = pGameOptions->m_anMGUnlocked;
            int nWeapons = 0;
            while (nWeapons < GAMEOPTIONS_NUM_MG_WEAPON_SLOTS && pnWeapons[nWeapons] != -1)
            {
                nWeapons++;
            }
            CExoString sNone;
            if (nWeapons >= GAMEOPTIONS_NUM_MG_WEAPON_SLOTS)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_MG_SPECIAL_SELECT, 0);
                CPanelMGSpecialSelect* pPanel = (CPanelMGSpecialSelect*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_MG_SPECIAL_SELECT);
                pPanel->SetMGData(nMissionGroup, sNone, sNone, false, -1, true);
            }
            else
            {
                g_pAppBase->GetCampaign()->ActivateMiniGame(nMissionGroup, sNone, sNone, false, -1, true, pnWeapons[0], pnWeapons[1], pnWeapons[2]);
            }
        }
        else
        {
            g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_ERROR);
        }
    }
}
// PC 0x0056C690
void CPanelMinigame::OnChangeItem(CGuiControl* pControl, long nParam)
{
    if (pControl->AsButton() || nParam == -1 || nParam == 1)
    {
        CGuiListBox* pList = pControl->AsCGuiListBox();
        CGuiButton* pButton;
        if (pList)
        {
            pButton = pList->GetSelectedControl()->AsButton();
        }
        else
        {
            pButton = pControl->AsButton();
            pList = pButton->m_pParent->AsCGuiListBox();
        }
        int nMission = pList->GetSelectedItem();
        if (nMission >= 0 && nMission < m_nMissions && nMission != m_lbScore.GetSelectedItem())
        {
            if (pButton->m_cText.m_cParams.m_nStrRef != STRREF_MISSION_LOCKED)
            {
                m_lblDesc.m_cText.m_cParams.SetStrRef(m_pMissions[nMission].m_nDescStrRef);
            }
            else
            {
                m_lblDesc.m_cText.m_cParams.SetStrRef(STRREF_MISSION_LOCKED_DESC);
            }
            m_lbDesc.ClearItems();
            CGuiExtent cExtent = m_lbDesc.m_cExtent;
            cExtent.m_nWidth -= m_lbDesc.m_cScrollBar.m_cExtent.m_nWidth;
            m_lblDesc.SetExtent(cExtent);
            int nHeight = m_lblDesc.m_cText.GetIdealHeight(-1);
            if (nHeight == 0)
            {
                nHeight = 1;
            }
            cExtent.m_nHeight = nHeight;
            m_lblDesc.SetExtent(cExtent);
            CGuiControl* pDesc = &m_lblDesc;
            m_lbDesc.AddControls(&pDesc, 1, FALSE, FALSE, FALSE, TRUE);
            if (nHeight > m_lbDesc.m_cExtent.m_nHeight)
            {
                m_lbDesc.SetItemsOversized(TRUE);
            }
            else
            {
                m_lbDesc.SetItemsOversized(FALSE);
            }
            CGuiListBox* pScore = &m_lbScore;
            pScore->SetTopVisibleItem(pList->m_nTopVisibleItem);
            m_lbScore.SetSelectedControl(nMission, FALSE);
        }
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0056C820
void CPanelMinigame::LoadMGGroupData()
{
    m_nMissions = 0;
    m_pMissions = NULL;
    C2DA* pMissions2DA = new C2DA("mggroups", FALSE);
    if (pMissions2DA)
    {
        if (pMissions2DA->Load2DArray())
        {
            m_nMissions = pMissions2DA->GetNumRows() - 1;
            m_pMissions = new CMGMission[m_nMissions];
            if (m_pMissions)
            {
                for (int nMission = 0; nMission < m_nMissions; nMission++)
                {
                    if (nMission != MG_MISSION_GROUP_UNUSED)
                    {
                        m_pMissions[nMission].m_nMissionGroup = nMission;
                        pMissions2DA->GetINTEntry(nMission, "TitleStrRef", &m_pMissions[nMission].m_nTitleStrRef);
                        pMissions2DA->GetINTEntry(nMission, "DescStrRef", &m_pMissions[nMission].m_nDescStrRef);
                        pMissions2DA->GetINTEntry(nMission, "Group", &m_pMissions[nMission].m_nGroup);
                        pMissions2DA->GetINTEntry(nMission, "GUISlot", &m_pMissions[nMission].m_nGUISlot);
                    }
                    else
                    {
                        m_pMissions[nMission].m_nMissionGroup = MG_MISSION_GROUP_LAST;
                        pMissions2DA->GetINTEntry(MG_MISSION_GROUP_LAST, "TitleStrRef", &m_pMissions[nMission].m_nTitleStrRef);
                        pMissions2DA->GetINTEntry(MG_MISSION_GROUP_LAST, "DescStrRef", &m_pMissions[nMission].m_nDescStrRef);
                        pMissions2DA->GetINTEntry(MG_MISSION_GROUP_LAST, "Group", &m_pMissions[nMission].m_nGroup);
                        pMissions2DA->GetINTEntry(MG_MISSION_GROUP_LAST, "GUISlot", &m_pMissions[nMission].m_nGUISlot);
                    }
                }
                qsort(m_pMissions, m_nMissions, sizeof(CMGMission), CompMission);
            }
            else
            {
                delete[] m_pMissions;
                m_nMissions = 0;
            }
        }
        else
        {
            EXOWARNING(FALSE, "CPanelMinigame::CPanelMinigame(): Could not load mggroups.2da");
        }
        delete pMissions2DA;
    }
    else
    {
        EXOWARNING(FALSE, "CPanelMinigame::CPanelMinigame(): Could not load mggroups.2da");
    }
}

// PC 0x0056C3C0
CPanelMinigame::~CPanelMinigame()
{
    delete[] m_pMissions;
    m_pMissions = NULL;
    CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
    if (pManager->GetPanel(PANEL_HELP_BAR))
    {
        pManager = m_pManager->AsWarriorsManager();
        CGuiPanel* pHelpBar = pManager->GetPanel(PANEL_HELP_BAR);
        pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
}

// PC 0x0056C3B0
int CPanelMinigame::CompMission(const void* pFirst, const void* pSecond)
{
    return ((const CMGMission*)pFirst)->m_nGUISlot - ((const CMGMission*)pSecond)->m_nGUISlot;
}

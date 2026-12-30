///////////////////////////////////////////////////////////////////////////////
//  cguiingameloop.cpp
//  The in-game ring: the tabs of the pages and the page of the current tab.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <stdio.h>
#include <math.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurrenderdx.h"
#include "cguimanager.h"
#include "cpanelingameloop.h"
#include "cpanele3disabled.h"
#include "cpanelplayerstatus.h"
#include "cworldmap.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "worldtimer.h"
#include "xbinput.h"
#include "cflashinggem.h"
#include "../script/script.h"

// The time one tab takes to scroll to the next, and the mark of a scroll
// that has started
#define INGAMELOOP_SCROLL_TIME      0.25f
#define INGAMELOOP_SCROLL_STARTED   0.0001f

// The mark of a scroll started by a trigger
#define INGAMELOOP_TRIGGER_SCROLL   0.125f

// The text of the notice over a page the demo builds do not allow
#define INGAMELOOP_DISABLED_SAVE    11561
#define INGAMELOOP_DISABLED_LOAD    11562
#define INGAMELOOP_DISABLED_MAP     11563
#define INGAMELOOP_DISABLED_STYLE   11564
#define INGAMELOOP_DISABLED_AMULET  11567

// The names of the tabs (the strrefs that tell the pages apart)
#define INGAMELOOP_TAB_MODULE_LOAD      0
#define INGAMELOOP_TAB_LOAD             112
#define INGAMELOOP_TAB_OPTIONS          116
#define INGAMELOOP_TAB_SAVE             128
#define INGAMELOOP_TAB_JOURNAL          192
#define INGAMELOOP_TAB_CHARACTER        4922
#define INGAMELOOP_TAB_LEVEL_UP         5618
#define INGAMELOOP_TAB_HENCHMEN         5661
#define INGAMELOOP_TAB_STYLE            5662
#define INGAMELOOP_TAB_MAP              6604
#define INGAMELOOP_TAB_AMULET           7948

// One tab of the ring: its name, its label and images, and its page
struct CInGameLoopTab
{
    STRREF m_nStrRef;
    CExoString m_sTag;
    CExoString m_sImage;
    CExoString m_sImageHilite;
    CGuiLabelHilight* m_pLabel;
    ePanelTypes m_nPanel;
};

static int g_nNumTabButtons = INGAMELOOP_NUM_TABS;

static CInGameLoopTab g_TabButtons[INGAMELOOP_NUM_TABS] =
{
    { INGAMELOOP_TAB_CHARACTER, "LabelTab1", "UI_TAB_CHA", "UI_TAB_CHA2", NULL, PANEL_CHARACTER_RECORD },
    { INGAMELOOP_TAB_STYLE, "LabelTab3", "UI_TAB_STY", "UI_TAB_STY2", NULL, PANEL_STYLE },
    { INGAMELOOP_TAB_HENCHMEN, "LabelTab4", "UI_TAB_ITE", "UI_TAB_ITE2", NULL, PANEL_HENCHMEN },
    { INGAMELOOP_TAB_AMULET, "LabelTab5", "UI_TAB_AMU", "UI_TAB_AMU2", NULL, PANEL_AMULET },
    { INGAMELOOP_TAB_JOURNAL, "LabelTab6", "UI_TAB_JOU", "UI_TAB_JOU2", NULL, PANEL_JOURNAL },
    { INGAMELOOP_TAB_MAP, "LabelTab7", "UI_TAB_MAP", "UI_TAB_MAP2", NULL, PANEL_WORLD_MAP },
    { INGAMELOOP_TAB_LOAD, "LabelTab8", "UI_TAB_LOA", "UI_TAB_LOA2", NULL, PANEL_LOAD },
    { INGAMELOOP_TAB_SAVE, "LabelTab9", "UI_TAB_SAV", "UI_TAB_SAV2", NULL, PANEL_SAVE },
    { INGAMELOOP_TAB_OPTIONS, "LabelTab10", "UI_TAB_OPT", "UI_TAB_OPT2", NULL, PANEL_OPTIONS }
};

#define NUM_TAB_BUTTONS (sizeof(g_TabButtons) / sizeof(g_TabButtons[0]))

int CPanelInGameLoop::m_iCurrentTab;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0052CBA0
CPanelInGameLoop::CPanelInGameLoop(CManagerWarriors* pManager)
    : CGuiPanel(pManager),
      m_cRimLoader(1)
{
    m_iCurrentTab = g_pAppBase->GetCampaign()->m_nInGameLoopTab;
    m_pManager->PlayGuiSound(GUI_SOUND_START);
    m_bLocked = FALSE;
    m_bWaitingForFade = TRUE;
    m_pManager->AsWarriorsManager()->SetFade(FALSE, 0.0f, 0.5f, Vector(0.0f, 0.0f, 0.0f));
}

// PC 0x0052CD30
CPanelInGameLoop::~CPanelInGameLoop()
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_E3_DISABLED);

    for (int nTab = 0; nTab < INGAMELOOP_NUM_TABS; nTab++)
    {
        delete g_TabButtons[nTab].m_pLabel;
    }

    if (m_sExitScript.GetLength() > 0)
    {
        g_pAppBase->GetVirtualMachine()->RunScript(&m_sExitScript, OBJECT_INVALID, FALSE);
    }

    if (g_pAppBase->GetCampaign() != NULL)
    {
        g_pAppBase->GetCampaign()->m_nInGameLoopTab = m_iCurrentTab;
    }

    CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
    if (pManager->GetPanel(PANEL_HELP_BAR) != NULL)
    {
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_HELP_BAR);
    }
}

// PC 0x0052CF60
void CPanelInGameLoop::CreatePanel()
{
    char szButton[32];

    StartLoadFromLayout("lti_ingametabs");
    InitControl(m_lblTabName, "LabelTabName", TRUE);

    AddEvent(GUIEVENT_LTRIGGER, this, (PFNGUIEVENT)&CPanelInGameLoop::OnLeftTrigger);
    AddEvent(GUIEVENT_RTRIGGER, this, (PFNGUIEVENT)&CPanelInGameLoop::OnRightTrigger);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    AddEvent(GUIACTION_MOUSE_RIGHT, this, (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);

    for (int nTab = 0; nTab < INGAMELOOP_NUM_TABS; nTab++)
    {
        g_TabButtons[nTab].m_pLabel = new CGuiLabelHilight;
        InitControl(*g_TabButtons[nTab].m_pLabel, g_TabButtons[nTab].m_sTag, TRUE);
        g_TabButtons[nTab].m_pLabel->m_cBorder.m_cParams.SetFillImage(g_TabButtons[nTab].m_sImage);
        g_TabButtons[nTab].m_pLabel->m_cHilite.m_cParams.SetFillImage(g_TabButtons[nTab].m_sImageHilite);
        g_TabButtons[nTab].m_pLabel->SetMouseClicks(FALSE);

        sprintf(szButton, "ButtonColl%i", nTab + 1);
        InitControl(m_abtnTabs[nTab], szButton, TRUE);
        m_abtnTabs[nTab].SetHilightOnOver(FALSE);
        m_abtnTabs[nTab].SetSelectable(FALSE);
        m_abtnTabs[nTab].AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelInGameLoop::OnMouseMove);
    }

    StopLoadFromLayout();
    SetActiveControl(g_TabButtons[0].m_pLabel, FALSE);

    if (E3 == BUILDTYPE_E3)
    {
        m_nSelectedTab = 8;
        m_iCurrentTab = 8;
    }
    else
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        int nPoints = pPlayer->m_nUnspentStylePoints;
        BOOL bDisabled = pPlayer->GetPolymorphed();
        BOOL bLevelUp = nPoints & (pPlayer != NULL) & !bDisabled & (m_sWorldMapArea.GetLength() <= 0);
        if (!m_bLocked & bLevelUp)
        {
            m_nSelectedTab = 0;
            m_iCurrentTab = 0;
        }
        else
        {
            m_nSelectedTab = m_iCurrentTab;
        }
    }

    m_fScrollTime = 0.0f;
    m_lblTabName.m_cText.m_cParams.SetStrRef(g_TabButtons[m_iCurrentTab].m_nStrRef);
    SetUpJournalPulse();
    CheckJournalTab();
    m_pManager->AsWarriorsManager()->NewPanel(PANEL_HELP_BAR, 0);
}

// Dead code: not in the PC executable
void CPanelInGameLoop::FreeFrameBufferTextures()
{
    extern BOOL g_bBeginScene;
    extern BOOL g_bDrawThisFrame;

    if (g_pAppBase && g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetCamera())
    {
        g_pAppBase->GetCampaign()->GetCamera()->FinishMultistageRender();
        if (g_bBeginScene)
        {
            D3DRender::EndScene(TRUE);
            g_bBeginScene = FALSE;
        }
        g_bDrawThisFrame = FALSE;
    }
    D3DRender::SetFrameBufferTexturesLoaded(false);
}

void CPanelInGameLoop::PostCreation()
{
}

// PC 0x0052C610
CGuiObject* CPanelInGameLoop::HitCheckMouse(int nX, int nY)
{
    CGuiObject* pObject = CGuiPanel::HitCheckMouse(nX, nY);
    if (pObject == NULL && GetCurrentPage() != NULL)
    {
        return GetCurrentPage()->HitCheckMouse(nX, nY);
    }
    return pObject;
}

// PC 0x0052C660
void CPanelInGameLoop::OnMouseMove(CGuiControl* pControl, long nParam)
{
    if (!m_bLocked && pControl != NULL && pControl != &m_abtnTabs[m_nSelectedTab])
    {
        m_nSelectedTab = -1;
        for (int nTab = 0; nTab < g_nNumTabButtons; nTab++)
        {
            if (pControl == &m_abtnTabs[nTab])
            {
                m_nSelectedTab = nTab;
                break;
            }
        }

        if (m_nSelectedTab < 0)
        {
            m_nSelectedTab = m_iCurrentTab;
        }
        else
        {
            SetActiveControl(g_TabButtons[m_nSelectedTab].m_pLabel, FALSE);
            MoveAndShowTabName(m_nSelectedTab);
            m_fScrollTime = 0.0f;
            CheckIfScrollingIsNeeded();
        }
    }
}

//
// PC 0x0052C760
void CPanelInGameLoop::Draw(float fElapsed)
{
    if (!m_bWaitingForFade)
    {
        CGuiPanel::Draw(fElapsed);

        if (m_nExitState != DELETE_ME)
        {
            if (m_fScrollTime >= INGAMELOOP_SCROLL_STARTED)
            {
                m_fScrollTime += fElapsed;
                if (m_fScrollTime >= INGAMELOOP_SCROLL_TIME)
                {
                    m_nSelectedTab = (m_nSelectedTab + 1) % g_nNumTabButtons;
                    SetActiveControl(g_TabButtons[m_nSelectedTab].m_pLabel, FALSE);
                    MoveAndShowTabName(m_nSelectedTab);
                    m_fScrollTime = INGAMELOOP_SCROLL_STARTED;
                }
            }

            if (m_fScrollTime <= -INGAMELOOP_SCROLL_STARTED)
            {
                m_fScrollTime -= fElapsed;
                if (fabs(m_fScrollTime) >= INGAMELOOP_SCROLL_TIME)
                {
                    m_nSelectedTab = (m_nSelectedTab - 1 + g_nNumTabButtons) % g_nNumTabButtons;
                    SetActiveControl(g_TabButtons[m_nSelectedTab].m_pLabel, FALSE);
                    MoveAndShowTabName(m_nSelectedTab);
                    m_fScrollTime = -INGAMELOOP_SCROLL_STARTED;
                }
            }

            if (m_fScrollDelay > 0.0f)
            {
                m_fScrollDelay -= fElapsed;
                if (m_fScrollDelay <= 0.0f)
                {
                    CheckIfScrollingIsNeeded();
                }
            }
        }
    }
}

// PC 0x0052B950
void CPanelInGameLoop::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_IN_GAME_LOOP);
        m_pManager->PlayGuiSound(GUI_SOUND_B_BUTTON);
    }
}

// PC 0x0052C8C0
void CPanelInGameLoop::Shutdown()
{
    DestroyPage(m_iCurrentTab);
}

// PC 0x0052B990
void CPanelInGameLoop::CreateCurrentPage()
{
    EXOASSERT(m_iCurrentTab >= 0);
    EXOASSERT(m_iCurrentTab < NUM_TAB_BUTTONS);

    m_lblTabName.m_cText.m_cParams.SetStrRef(g_TabButtons[m_iCurrentTab].m_nStrRef);

    BOOL bDisabled = FALSE;
    unsigned int nDescription = STRREF_INVALID;

    switch (g_TabButtons[m_iCurrentTab].m_nStrRef)
    {
    case INGAMELOOP_TAB_LOAD:
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOAD, 0);
        bDisabled = Kiosk;
        nDescription = INGAMELOOP_DISABLED_LOAD;
        break;
    case INGAMELOOP_TAB_SAVE:
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_SAVE, 0);
        bDisabled = (E3 || Kiosk);
        nDescription = INGAMELOOP_DISABLED_SAVE;
        break;
    case INGAMELOOP_TAB_OPTIONS:
        bDisabled = FALSE;
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
        break;
    case INGAMELOOP_TAB_JOURNAL:
        bDisabled = FALSE;
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_JOURNAL, 0);
        RemoveControl(&m_btnJournalPulse);
        break;
    case INGAMELOOP_TAB_MODULE_LOAD:
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_MODULE_LOAD, 0);
        bDisabled = E3;
        break;
    case INGAMELOOP_TAB_CHARACTER:
        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_CHARACTER_RECORD) == NULL)
        {
            bDisabled = FALSE;
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_CHARACTER_RECORD, 0);
        }
        break;
    case INGAMELOOP_TAB_LEVEL_UP:
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CHARACTER_LEVEL_UP, 0);
        bDisabled = (E3 == BUILDTYPE_E3);
        if (g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPolymorphed())
        {
            bDisabled = TRUE;
        }
        if (g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPolymorphed())
        {
            bDisabled = TRUE;
        }
        break;
    case INGAMELOOP_TAB_HENCHMEN:
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_HENCHMEN, 0);
        bDisabled = E3;
        if (g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPolymorphed())
        {
            bDisabled = TRUE;
        }
        break;
    case INGAMELOOP_TAB_STYLE:
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_STYLE, 0);
        bDisabled = E3;
        if (g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPolymorphed())
        {
            bDisabled = TRUE;
        }
        nDescription = INGAMELOOP_DISABLED_STYLE;
        break;
    case INGAMELOOP_TAB_AMULET:
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_AMULET, 0);
        bDisabled = Kiosk;
        if (g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPolymorphed())
        {
            bDisabled = TRUE;
        }
        nDescription = INGAMELOOP_DISABLED_AMULET;
        break;
    case INGAMELOOP_TAB_MAP:
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_WORLD_MAP, 0);
        bDisabled = E3;
        nDescription = INGAMELOOP_DISABLED_MAP;
        break;
    }

    if (bDisabled)
    {
        if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_E3_DISABLED) == NULL)
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_E3_DISABLED, 0);
        }
        else
        {
            m_pManager->BringPanelToFront(m_pManager->AsWarriorsManager()->GetPanel(PANEL_E3_DISABLED));
        }

        if (!g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPolymorphed())
        {
            m_pManager->AsWarriorsManager()->BringPanelToFront(m_pManager->AsWarriorsManager()->GetPanel(PANEL_E3_DISABLED));
            CPanelE3Disabled* pDisabled = (CPanelE3Disabled*)m_pManager->AsWarriorsManager()->GetPanel(PANEL_E3_DISABLED);
            pDisabled->SetDescription(nDescription, TRUE);
        }
        else
        {
            CPanelE3Disabled* pDisabled = (CPanelE3Disabled*)m_pManager->AsWarriorsManager()->GetPanel(PANEL_E3_DISABLED);
            pDisabled->SetDescription(STRREF_INVALID, TRUE);
        }
    }
    else if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_E3_DISABLED) != NULL)
    {
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_E3_DISABLED);
    }

    SetActiveControl(g_TabButtons[m_iCurrentTab].m_pLabel, FALSE);
}

// Dead code: not in the PC executable
int CPanelInGameLoop::GetCurrentPanelType()
{
    int nPanel = PANEL_NONE;
    switch (g_TabButtons[m_iCurrentTab].m_nStrRef)
    {
    case INGAMELOOP_TAB_LOAD:
        nPanel = PANEL_LOAD;
        break;
    case INGAMELOOP_TAB_SAVE:
        nPanel = PANEL_SAVE;
        break;
    case INGAMELOOP_TAB_OPTIONS:
        nPanel = PANEL_OPTIONS;
        break;
    case INGAMELOOP_TAB_JOURNAL:
        nPanel = PANEL_JOURNAL;
        break;
    case INGAMELOOP_TAB_MODULE_LOAD:
        nPanel = PANEL_MODULE_LOAD;
        break;
    case INGAMELOOP_TAB_LEVEL_UP:
        nPanel = PANEL_CHARACTER_LEVEL_UP;
        break;
    case INGAMELOOP_TAB_HENCHMEN:
        nPanel = PANEL_HENCHMEN;
        break;
    case INGAMELOOP_TAB_STYLE:
        nPanel = PANEL_STYLE;
        break;
    case INGAMELOOP_TAB_AMULET:
        nPanel = PANEL_AMULET;
        break;
    case INGAMELOOP_TAB_MAP:
        nPanel = PANEL_WORLD_MAP;
        break;
    }
    return nPanel;
}

// Dead code: not in the PC executable
void CPanelInGameLoop::ScrollPages(int nOldTab, int nNewTab, int nDirection)
{
    DestroyPage(m_iCurrentTab);
    m_iCurrentTab = nNewTab;
    CreateCurrentPage();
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

// PC 0x0052BE60
void CPanelInGameLoop::DestroyPage(int nTab)
{
    EXOASSERT(nTab >= 0);
    EXOASSERT(nTab < NUM_TAB_BUTTONS);

    switch (g_TabButtons[nTab].m_nStrRef)
    {
    case INGAMELOOP_TAB_LOAD:
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOAD);
        break;
    case INGAMELOOP_TAB_SAVE:
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_SAVE);
        break;
    case INGAMELOOP_TAB_OPTIONS:
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS);
        break;
    case INGAMELOOP_TAB_JOURNAL:
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_JOURNAL);
        break;
    case INGAMELOOP_TAB_MODULE_LOAD:
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_MODULE_LOAD);
        break;
    case INGAMELOOP_TAB_CHARACTER:
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CHARACTER_RECORD);
        break;
    case INGAMELOOP_TAB_HENCHMEN:
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_HENCHMEN);
        break;
    case INGAMELOOP_TAB_LEVEL_UP:
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CHARACTER_LEVEL_UP);
        break;
    case INGAMELOOP_TAB_STYLE:
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_STYLE);
        break;
    case INGAMELOOP_TAB_AMULET:
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_AMULET);
        break;
    case INGAMELOOP_TAB_MAP:
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_WORLD_MAP);
        break;
    }
}

// PC 0x0052C0F0
CGuiPanel* CPanelInGameLoop::GetCurrentPage()
{
    CGuiPanel* pPage = NULL;

    switch (g_TabButtons[m_iCurrentTab].m_nStrRef)
    {
    case INGAMELOOP_TAB_LOAD:
        pPage = g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOAD);
        break;
    case INGAMELOOP_TAB_SAVE:
        pPage = g_pAppBase->GetGuiManager()->GetPanel(PANEL_SAVE);
        break;
    case INGAMELOOP_TAB_OPTIONS:
        pPage = g_pAppBase->GetGuiManager()->GetPanel(PANEL_OPTIONS);
        break;
    case INGAMELOOP_TAB_JOURNAL:
        pPage = g_pAppBase->GetGuiManager()->GetPanel(PANEL_JOURNAL);
        break;
    case INGAMELOOP_TAB_MODULE_LOAD:
        pPage = g_pAppBase->GetGuiManager()->GetPanel(PANEL_MODULE_LOAD);
        break;
    case INGAMELOOP_TAB_CHARACTER:
        pPage = g_pAppBase->GetGuiManager()->GetPanel(PANEL_CHARACTER_RECORD);
        break;
    case INGAMELOOP_TAB_HENCHMEN:
        pPage = g_pAppBase->GetGuiManager()->GetPanel(PANEL_HENCHMEN);
        break;
    case INGAMELOOP_TAB_LEVEL_UP:
        pPage = g_pAppBase->GetGuiManager()->GetPanel(PANEL_CHARACTER_LEVEL_UP);
        break;
    case INGAMELOOP_TAB_STYLE:
        pPage = g_pAppBase->GetGuiManager()->GetPanel(PANEL_STYLE);
        break;
    case INGAMELOOP_TAB_AMULET:
        pPage = g_pAppBase->GetGuiManager()->GetPanel(PANEL_AMULET);
        break;
    case INGAMELOOP_TAB_MAP:
        pPage = g_pAppBase->GetGuiManager()->GetPanel(PANEL_WORLD_MAP);
        break;
    }
    return pPage;
}

// PC 0x0052C310
void CPanelInGameLoop::CheckIfScrollingIsNeeded()
{
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP) != NULL)
    {
        int nSelectedTab = m_nSelectedTab;
        if (nSelectedTab != m_iCurrentTab)
        {
            DestroyPage(m_iCurrentTab);
            m_iCurrentTab = nSelectedTab;
            CreateCurrentPage();
        }
    }
}

// PC 0x0052C8D0
void CPanelInGameLoop::OnLeftTrigger(CGuiControl* pControl, long nParam)
{
    if (!m_bLocked && m_fScrollTime != INGAMELOOP_TRIGGER_SCROLL)
    {
        if ((nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo) && g_MouseState->lZ == 0)
        {
            m_nSelectedTab = (m_nSelectedTab - 1 + g_nNumTabButtons) % g_nNumTabButtons;
            SetActiveControl(g_TabButtons[m_nSelectedTab].m_pLabel, FALSE);
            MoveAndShowTabName(m_nSelectedTab);
            m_fScrollDelay = 0.0f;
            m_fScrollTime = -INGAMELOOP_TRIGGER_SCROLL;
            CheckIfScrollingIsNeeded();
        }
        else
        {
            m_fScrollTime = 0.0f;
        }

        CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
        if (pManager->GetPanel(PANEL_CONFIRMATION) != NULL)
        {
            m_fScrollTime = 0.0f;
        }
    }
}

// PC 0x0052C9A0
void CPanelInGameLoop::OnRightTrigger(CGuiControl* pControl, long nParam)
{
    if (!m_bLocked && m_fScrollTime != -INGAMELOOP_TRIGGER_SCROLL)
    {
        if ((nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo) && g_MouseState->lZ == 0)
        {
            m_nSelectedTab = (m_nSelectedTab + 1 + g_nNumTabButtons) % g_nNumTabButtons;
            SetActiveControl(g_TabButtons[m_nSelectedTab].m_pLabel, FALSE);
            MoveAndShowTabName(m_nSelectedTab);
            m_fScrollDelay = 0.0f;
            m_fScrollTime = INGAMELOOP_TRIGGER_SCROLL;
            CheckIfScrollingIsNeeded();
        }
        else
        {
            m_fScrollTime = 0.0f;
        }

        CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
        if (pManager->GetPanel(PANEL_CONFIRMATION) != NULL)
        {
            m_fScrollTime = 0.0f;
        }
    }
}

// PC 0x0052C360
void CPanelInGameLoop::MoveAndShowTabName(int nTab)
{
    if (nTab >= 0 && nTab < g_nNumTabButtons)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_THUMBSTICK_SCROLLING);
        m_lblTabName.m_cText.m_cParams.SetStrRef(g_TabButtons[nTab].m_nStrRef);
    }
}

// PC 0x0052CA70
void CPanelInGameLoop::SetActivePage(ePanelTypes nPanel)
{
    int nPage = -1;
    for (int nTab = 0; nTab < g_nNumTabButtons; nTab++)
    {
        if (g_TabButtons[nTab].m_nPanel == nPanel)
        {
            nPage = nTab;
            break;
        }
    }

    if (m_bWaitingForFade)
    {
        m_iCurrentTab = nPage;
    }
    else if (nPage >= 0 && nPage != m_iCurrentTab)
    {
        DestroyPage(m_iCurrentTab);
        m_iCurrentTab = nPage;
        CreateCurrentPage();
        SetActiveControl(g_TabButtons[m_iCurrentTab].m_pLabel, FALSE);
        if (m_bLocked)
        {
            LockCurrentPage(m_bLocked);
        }
    }
    m_nSelectedTab = m_iCurrentTab;
}

// PC 0x0052C3B0
void CPanelInGameLoop::HandleInputEvent(int nEvent, long nParam)
{
    CGuiPanel::HandleInputEvent(nEvent, nParam);

    if (Kiosk)
    {
        g_pAppBase->GetWorldTimer()->SetSnapshotTime(1.0f);
    }

    if (GetCurrentPage() != NULL)
    {
        BOOL bPassToPage = TRUE;
        if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_E3_DISABLED) != NULL)
        {
            bPassToPage = FALSE;
        }
        if (m_fScrollTime != 0.0f)
        {
            bPassToPage = FALSE;
        }
        if (m_nSelectedTab != m_iCurrentTab)
        {
            bPassToPage = FALSE;
        }

        if ((((nEvent < GUIACTION_MOUSE_LEFT || nEvent > GUIACTION_WHEEL_DOWN) &&
              (nEvent < GUIEVENT_MOUSE_FIRST || nEvent > GUIEVENT_MOUSE_LAST) &&
              (nEvent < GUIEVENT_SELECT || nEvent > GUIEVENT_SELECT_UP)) ||
             (nEvent >= GUIACTION_MOUSE_LEFT && nEvent <= GUIACTION_WHEEL_DOWN)) &&
            bPassToPage)
        {
            GetCurrentPage()->HandleInputEvent(nEvent, nParam);
        }
    }
}

// PC 0x0052C480
void CPanelInGameLoop::LockCurrentPage(BOOL bLock)
{
    m_bLocked = bLock;
    if (!m_bWaitingForFade)
    {
        for (int nTab = 0; nTab < g_nNumTabButtons; nTab++)
        {
            if (bLock && nTab == m_iCurrentTab)
            {
                g_TabButtons[nTab].m_pLabel->m_bVisible = TRUE;
            }
            else
            {
                g_TabButtons[nTab].m_pLabel->m_bVisible = !bLock;
            }
        }
    }
}

//
// PC 0x0052C4F0
void CPanelInGameLoop::SetCurrentTab(int nTab)
{
    m_iCurrentTab = nTab;
    g_pAppBase->GetCampaign()->m_nInGameLoopTab = nTab;
}

// PC 0x0052C510
int CPanelInGameLoop::GetIndexOfPage(STRREF nStrRef)
{
    int nIndex = -1;
    for (int nTab = 0; nTab < g_nNumTabButtons; nTab++)
    {
        if (g_TabButtons[nTab].m_nStrRef == nStrRef)
        {
            nIndex = nTab;
            break;
        }
    }
    return nIndex;
}

// PC 0x0052C550
void CPanelInGameLoop::SetUpJournalPulse()
{
    if (!m_bLocked)
    {
        int nTab = GetIndexOfPage(INGAMELOOP_TAB_JOURNAL);
        if (nTab >= 0)
        {
            CGuiExtent cExtent = g_TabButtons[nTab].m_pLabel->m_cExtent;
            m_btnJournalPulse.SetExtent(cExtent);
            m_btnJournalPulse.m_cBorder.SetFillImage("ui_tab_jou3");
            m_btnJournalPulse.m_cBorder.m_cParams.SetPulsingAlpha(TRUE, TRUE, TRUE);
            CGuiButton* pPulse = &m_btnJournalPulse;
            pPulse->SetIgnoreMouse(TRUE);
            AddControl(pPulse);
        }
    }
}

void CPanelInGameLoop::CheckJournalTab()
{
    CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
    if (pManager->GetPanel(PANEL_PLAYER_STATUS) != NULL)
    {
        pManager = m_pManager->AsWarriorsManager();
        m_btnJournalPulse.m_bVisible = ((CPanelPlayerStatus*)pManager->GetPanel(PANEL_PLAYER_STATUS))->IsStatusActive(PLAYER_STATUS_JOURNAL_UPDATED);
    }
}

// PC 0x0052D2A0
void CPanelInGameLoop::Update(float fElapsed)
{
    if (m_bWaitingForFade && m_pManager->AsWarriorsManager()->IsFadeDone())
    {
        m_cRimLoader.CompleteLoad();
        m_pManager->AsWarriorsManager()->SetFade(TRUE, 0.5f, 0.5f, Vector(0.0f, 0.0f, 0.0f));
        SetStopsGameDrawing(TRUE);
        CreatePanel();
        CreateCurrentPage();

        if (g_TabButtons[m_iCurrentTab].m_nPanel == PANEL_WORLD_MAP)
        {
            CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
            CPanelWorldMap* pWorldMap = (CPanelWorldMap*)pManager->GetPanel(PANEL_WORLD_MAP);
            if (m_sWorldMapArea.GetLength() > 0 && pWorldMap != NULL)
            {
                pWorldMap->SetToArea(m_sWorldMapArea);
                pWorldMap->ShowWorldMap();
                m_bLocked = TRUE;
            }
        }

        m_bWaitingForFade = FALSE;
        if (m_bLocked)
        {
            LockCurrentPage(TRUE);
        }
    }
}

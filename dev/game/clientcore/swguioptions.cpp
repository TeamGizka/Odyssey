#if defined(_WIN32) && !defined(_XBOX)
#include <windows.h>
#else
#include "platform.h"
#endif
#include "exobase.h"
#include "aurora.h"
#include "aurinternal.h"
#include "twodimarray.h"
#include "exosoundinternal.h"
#include "nwsarea.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "clientexoappinternal.h"
#include "clientoptions.h"
#include "exobase.h"
#include "guiingame.h"
#include "swguioptions.h"
#include "swguiingame.h"
#define IS_VALID_RESOLUTION(nWidth, nHeight) \
    (((nWidth) == CClientExoAppInternal::VIDEO_FALLBACK_WIDTH && \
      (nHeight) == CClientExoAppInternal::VIDEO_FALLBACK_HEIGHT) || \
     ((nWidth) == CClientExoAppInternal::VIDEO_XGA_WIDTH && \
      (nHeight) == CClientExoAppInternal::VIDEO_XGA_HEIGHT) || \
     ((nWidth) == CClientExoAppInternal::VIDEO_SXGA_WIDTH && \
      ((nHeight) == CClientExoAppInternal::VIDEO_SXGA_4_3_HEIGHT || \
       (nHeight) == CClientExoAppInternal::VIDEO_SXGA_HEIGHT)) || \
     ((nWidth) == CClientExoAppInternal::VIDEO_UXGA_WIDTH && \
      (nHeight) == CClientExoAppInternal::VIDEO_UXGA_HEIGHT))

#include "swguiingamegameplay.h"
#include "swguiingameautopause.h"

#ifndef _XBOX
// Dead code: not in the PC executable
void CSWGuiOptionsGraphics::OnExitSlider(CSWGuiControl* pControl)
{
    CSWGuiImageParams* pParams = &pControl->AsSlider()->m_cImage.m_cParams;
    pParams->m_bPulsing = 0;
}
#endif

#ifndef _XBOX
// Dead code: not in the PC executable
void CSWGuiOptionsMouse::OnExitSlider(CSWGuiControl* pControl)
{
    CSWGuiImageParams* pParams = &pControl->AsSlider()->m_cImage.m_cParams;
    pParams->m_bPulsing = 0;
}
#endif

// Dead code: not in the PC executable
void CSWGuiOptionsMain::ClosePanel()
{
    g_pAppManager->GetClientExoApp()->SaveOptions();
}

#ifndef _XBOX
// Dead code: not in the PC executable
void CSWGuiOptionsFeedback::SetActiveButton(int nOption)
{
    if (nOption >= 0 && nOption < OPTION_COUNT)
    {
        m_lbOptions.SetActiveControl(m_lbOptions.GetControl(nOption), FALSE);
    }
}
#endif

#ifdef _XBOX


#define DOWNLOAD_DEMO_TIMEOUT 180000

void CSWGuiOptionsMain::OnDownload(CSWGuiControl* pControl)
{
    LD_DEMO cDemo;

    memset(&cDemo, 0, sizeof(cDemo));
    cDemo.dwID = LAUNCH_DATA_DEMO_ID;
    cDemo.dwRunmode = XLDEMO_RUNMODE_USERSELECTED;
    cDemo.dwTimeout = DOWNLOAD_DEMO_TIMEOUT;
    strcpy(cDemo.szLaunchedXBE, "d:\\SWRC\\default.xbe");
    strcpy(cDemo.szLauncherXBE, "d:\\default.xbe");
    XLaunchNewImage("d:\\SWRC\\default.xbe", (PLAUNCH_DATA)&cDemo);
}

CSWGuiOptionsMain::CSWGuiOptionsMain(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("optionsmain_x");
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    InitControl(m_btnOptions[0], "BTN_GAMEPLAY", TRUE);
    InitControl(m_btnOptions[1], "BTN_FEEDBACK", TRUE);
    InitControl(m_btnOptions[2], "BTN_AUTOPAUSE", TRUE);
    InitControl(m_btnOptions[3], "BTN_GRAPHICSSOUND", TRUE);
    InitControl(m_btnOptions[4], "BTN_DOWNLOAD", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblSelect, "LBL_SELECT", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblRAnalog, "LBL_RANALOG", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel);
    m_btnOptions[0].AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnGameplayOpt);
    m_btnOptions[1].AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnFeedbackOpt);
    m_btnOptions[2].AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnAutopauseOpt);
    m_btnOptions[3].AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnSoundOpt);
    m_btnOptions[4].AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnDownload);
    m_btnOptions[0].AddEvent(GUIEVENT_START_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnGameplayOpt);
    m_btnOptions[1].AddEvent(GUIEVENT_START_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnFeedbackOpt);
    m_btnOptions[2].AddEvent(GUIEVENT_START_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnAutopauseOpt);
    m_btnOptions[3].AddEvent(GUIEVENT_START_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnSoundOpt);
    for (int i = 0; i < NUM_OPTIONS; i++)
    {
        m_btnOptions[i].AddEvent(
            GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsMain::OnEnterSlot);
        m_btnOptions[i].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
        m_btnOptions[i].m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
        m_btnOptions[i].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, 1, 0);
    }
    CSWGuiPanel* pPanel = this; pPanel->SetActiveControl(&m_btnOptions[0], FALSE);
}
#else
CSWGuiOptionsMain::CSWGuiOptionsMain(CSWGuiManager* pManager)  // PC 0x00754360 GOG 0x00754170
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    StartLoadFromLayout("optionsmain");
    InitControl(m_btnOptions[0], "BTN_GAMEPLAY", TRUE);
    InitControl(m_btnOptions[1], "BTN_FEEDBACK", TRUE);
    InitControl(m_btnOptions[2], "BTN_AUTOPAUSE", TRUE);
    InitControl(m_btnOptions[3], "BTN_GRAPHICSSOUND", TRUE);
    InitControl(m_btnOptions[4], "BTN_DOWNLOAD", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblSelect, "LBL_SELECT", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblRAnalog, "LBL_RANALOG", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_btnOptions[0].AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnGameplayOpt);
    m_btnOptions[1].AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnFeedbackOpt);
    m_btnOptions[2].AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnAutopauseOpt);
    m_btnOptions[3].AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnSoundOpt);
    m_btnOptions[4].AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnDownloadOpt);
    m_btnOptions[0].AddEvent(GUIEVENT_START_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnGameplayOpt);
    m_btnOptions[1].AddEvent(GUIEVENT_START_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnFeedbackOpt);
    m_btnOptions[2].AddEvent(GUIEVENT_START_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnAutopauseOpt);
    m_btnOptions[3].AddEvent(GUIEVENT_START_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnSoundOpt);
    m_btnOptions[4].AddEvent(GUIEVENT_START_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnDownloadOpt);
    for (int i = 0; i < 5; i++)
    {
        m_btnOptions[i].AddEvent(
            GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsMain::OnEnterSlot);
        m_btnOptions[i].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
        m_btnOptions[i].m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
        m_btnOptions[i].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, 1, 0);
    }
    CSWGuiPanel* pPanel = this;
    pPanel->SetActiveControl(&m_btnOptions[0], FALSE);
#else
    StartLoadFromLayout("optionsmain_p");
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    InitControl(m_btnOptions[0], "BTN_GAMEPLAY", TRUE);
    InitControl(m_btnOptions[1], "BTN_FEEDBACK", TRUE);
    InitControl(m_btnOptions[2], "BTN_AUTOPAUSE", TRUE);
    InitControl(m_btnOptions[3], "BTN_GRAPHICS", TRUE);
    InitControl(m_btnOptions[4], "BTN_SOUND", TRUE);
    m_btnOptions[0].m_nIndex = STRREF_GAMEPLAY_DESCRIPTION;
    m_btnOptions[1].m_nIndex = STRREF_FEEDBACK_DESCRIPTION;
    m_btnOptions[2].m_nIndex = STRREF_AUTOPAUSE_DESCRIPTION;
    m_btnOptions[3].m_nIndex = STRREF_GRAPHICS_DESCRIPTION;
    m_btnOptions[4].m_nIndex = STRREF_SOUND_DESCRIPTION;
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    StopLoadFromLayout();
    CSWGuiButton* pBack = &m_btnBack;
    pBack->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    pBack->m_bFocusable = 0;
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_btnOptions[0].AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnGameplayOpt);
    m_btnOptions[1].AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnFeedbackOpt);
    m_btnOptions[2].AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnAutopauseOpt);
    m_btnOptions[3].AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnGraphicsOpt);
    m_btnOptions[4].AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnSoundOpt);
    m_btnOptions[0].AddEvent(GUIEVENT_START_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnGameplayOpt);
    m_btnOptions[1].AddEvent(GUIEVENT_START_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnFeedbackOpt);
    m_btnOptions[2].AddEvent(GUIEVENT_START_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnAutopauseOpt);
    m_btnOptions[3].AddEvent(GUIEVENT_START_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnGraphicsOpt);
    m_btnOptions[4].AddEvent(GUIEVENT_START_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiOptionsMain::OnSoundOpt);
    for (int i = 0; i < 6; i++)
    {
        m_btnOptions[i].AddEvent(
            GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsMain::OnEnterSlot);
        m_btnOptions[i].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
    }
    CSWGuiPanel* pPanel = this;
    pPanel->SetActiveControl(&m_btnOptions[0], FALSE);
#endif
}
#endif
#ifndef _XBOX
// PC 0x00759190 GOG 0x00758FB0
void CSWGuiOptionsMouse::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            m_pManager->PopModalPanel();
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
            break;
        case GUIEVENT_START_BUTTON:
            if (m_pActiveControl != NULL &&
                m_pActiveControl->AsButtonToggle() != NULL)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CHECKBOX_CHECK);
                CSWGuiButtonToggle* pToggle =
                    m_pActiveControl->AsButtonToggle();
                m_pActiveControl->AsButtonToggle()->SetSelected(
                    !pToggle->m_bIsSelected);
            }
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#endif

#ifdef _XBOX

void CSWGuiOptionsFeedback::OnRumble(CSWGuiControl* pControl)  // Xbox 0x0012D7F0
{
    if (pControl->m_bSelected != 0)
    {
        BOOL bRumble = (g_pAppManager->GetClientExoApp()->GetClientOptions()
                           ->m_bRumble == 0);
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bRumble = bRumble;
    }
}

void CSWGuiOptionsSound::OnMoveGammaSlider(CSWGuiControl* pControl)  // Xbox 0x0012D9D0
{
    int nValue = pControl->AsSlider()->m_nCurValue;
    g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nBrightness = nValue;
    g_pAurora->ResetGammaRamp(
        g_pAppManager->GetClientExoApp()->GetClientOptions()->GetGammaSetting(), FALSE);
}
#endif
// PC 0x0074D6F0 GOG 0x0074DC90
void CSWGuiOptionsMain::OnGameplayOpt(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWGuiInGameGameplay* pPanel = new CSWGuiInGameGameplay(GetManager());
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
// PC 0x0074D770 GOG 0x0074DD10
void CSWGuiOptionsMain::OnAutopauseOpt(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWGuiInGameAutoPause* pPanel = new CSWGuiInGameAutoPause(GetManager());
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
// PC 0x0074D7F0 GOG 0x0074DD90 Xbox 0x0012D450
void CSWGuiOptionsMain::SetDescription(unsigned long nStrRef)
{
#ifdef _XBOX
    CSWGuiTextParams* pParams = &m_lblDescription.m_cText.m_cParams;
    pParams->SetStrRef(nStrRef);
    CExoString sText(pParams->m_sText);
    CSWGuiListBox* pListBox = &m_lbDescription;
    pListBox->ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    pListBox->AddControls(&pControl, 1, 0, 0, 0);
    pListBox->SetSelectedControl(&m_lblDescription, FALSE);
    BOOL bShowScrollIcon = pListBox->m_nContentHeight + pListBox->m_nPadding >
                              pListBox->m_cItemExtent.m_nHeight &&
                          pListBox->m_lItems.num > 0 &&
                          pListBox->m_bHideScrollIcon == 0;
    m_lblRAnalog.SetVisible(bShowScrollIcon);
#else
    m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    CExoString sText(m_lblDescription.m_cText.m_cParams.m_sText);
    m_lbDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbDescription.AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    m_lbDescription.SetSelectedControl(&m_lblDescription, FALSE);
#endif
}
// PC 0x0074D900 GOG 0x0074DEA0
void CSWGuiOptionsFeedback::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            m_pManager->PopModalPanel();
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
            break;
        case GUIEVENT_START_BUTTON:
            if (m_pActiveControl != NULL &&
                m_pActiveControl->AsButtonToggle() != NULL)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CHECKBOX_CHECK);
                CSWGuiButtonToggle* pToggle =
                    m_pActiveControl->AsButtonToggle();
                m_pActiveControl->AsButtonToggle()->SetSelected(
                    !pToggle->m_bIsSelected);
            }
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x0074DA20 GOG 0x0074DFC0 Xbox 0x0012D6A0
void CSWGuiOptionsFeedback::OnHide(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        BOOL bHide = (g_pAppManager->GetClientExoApp()->GetClientOptions()
                         ->m_bHideUnequippable == 0);
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bHideUnequippable = bHide;
    }
}
// PC 0x0074DA70 GOG 0x0074E010 Xbox 0x0012D6F0
void CSWGuiOptionsFeedback::OnTutorial(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        BOOL bTutorial = (g_pAppManager->GetClientExoApp()->GetClientOptions()
                             ->m_bTutorialPopups == 0);
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bTutorialPopups = bTutorial;
    }
}
// PC 0x0074DAC0 GOG 0x0074E060 Xbox 0x0012D740
void CSWGuiOptionsFeedback::OnSubtitles(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        BOOL bSubtitles =
            (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bSubtitles ==
             0);
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bSubtitles = bSubtitles;
    }
}
// PC 0x0074DB10 GOG 0x0074E0B0 Xbox 0x0012D790
void CSWGuiOptionsFeedback::OnMiniMap(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        BOOL bMiniMap =
            (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bMiniMap ==
             0);
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bMiniMap = bMiniMap;
        g_pAppManager->GetClientExoApp()->GetInGameGui()->InitializeMap();
    }
}
// PC 0x0074DB70 GOG 0x0074E110 Xbox 0x0012D840
void CSWGuiOptionsFeedback::OnFloaty(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        BOOL bFloaty = (g_pAppManager->GetClientExoApp()->GetClientOptions()
                           ->m_bFloatingNumbers == 0);
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bFloatingNumbers = bFloaty;
    }
}
// PC 0x0074DBC0 GOG 0x0074E160 Xbox 0x0012D890
void CSWGuiOptionsFeedback::OnSummary(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        BOOL bSummary = (g_pAppManager->GetClientExoApp()->GetClientOptions()
                            ->m_bStatusSummary == 0);
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bStatusSummary = bSummary;
    }
}
#ifndef _XBOX
// PC 0x0074DC10 GOG 0x0074E1B0
void CSWGuiOptionsFeedback::OnHideInGameGUI(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        if (pOptions != NULL)
        {
            pOptions->m_bHideInGameGUI = ~pOptions->m_bHideInGameGUI;
        }
    }
}
#endif
// PC 0x0074DC50 GOG 0x0074E1F0
void CSWGuiOptionsFeedback::SetUpOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
#ifdef _XBOX
        BOOL bHide = pOptions->m_bHideUnequippable;
        CSWGuiButtonToggle* pToggle0 = m_aCheckboxes[0].AsButtonToggle();
        pToggle0->m_bIsSelected = bHide;
        BOOL bTutorial = pOptions->m_bTutorialPopups;
        CSWGuiButtonToggle* pToggle1 = m_aCheckboxes[1].AsButtonToggle();
        pToggle1->m_bIsSelected = bTutorial;
        BOOL bSubtitles = pOptions->m_bSubtitles;
        CSWGuiButtonToggle* pToggle2 = m_aCheckboxes[2].AsButtonToggle();
        pToggle2->m_bIsSelected = bSubtitles;
        BOOL bMiniMap = pOptions->m_bMiniMap;
        CSWGuiButtonToggle* pToggle3 = m_aCheckboxes[3].AsButtonToggle();
        pToggle3->m_bIsSelected = bMiniMap;
        BOOL bFloaty = pOptions->m_bFloatingNumbers;
        CSWGuiButtonToggle* pToggle5 = m_aCheckboxes[5].AsButtonToggle();
        pToggle5->m_bIsSelected = bFloaty;
        BOOL bRumble = pOptions->m_bRumble;
        CSWGuiButtonToggle* pToggle4 = m_aCheckboxes[4].AsButtonToggle();
        pToggle4->m_bIsSelected = bRumble;
        BOOL bSummary = pOptions->m_bStatusSummary;
        CSWGuiButtonToggle* pToggle6 = m_aCheckboxes[6].AsButtonToggle();
        pToggle6->m_bIsSelected = bSummary;
#else
        CSWGuiControl* pControl;
        CSWGuiButtonToggle* pToggle;
        BOOL bValue;
        pControl = m_lbOptions.GetControl(0);
        bValue = pOptions->m_bHideUnequippable;
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        pControl = m_lbOptions.GetControl(1);
        bValue = (pOptions->m_bTutorialPopups != 0);
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        pControl = m_lbOptions.GetControl(2);
        bValue = (pOptions->m_bSubtitles != 0);
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        pControl = m_lbOptions.GetControl(3);
        bValue = (pOptions->m_bMiniMap != 0);
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        pControl = m_lbOptions.GetControl(4);
        bValue = (pOptions->m_bFloatingNumbers != 0);
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        pControl = m_lbOptions.GetControl(5);
        bValue = (pOptions->m_bStatusSummary != 0);
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        pControl = m_lbOptions.GetControl(6);
        bValue = (pOptions->m_bHideInGameGUI != 0);
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
        pControl = m_lbOptions.GetControl(7);
        bValue = (pOptions->m_bEnableTooltips != 0);
        pToggle = pControl->AsButtonToggle();
        pToggle->m_bIsSelected = bValue;
#endif
    }
}
// PC 0x0074DE00 GOG 0x0074E3A0 Xbox 0x0012DD80
void CSWGuiOptionsFeedback::SetDescription(unsigned long nStrRef)
{
#ifdef _XBOX
    CSWGuiTextParams* pParams = &m_lblDescription.m_cText.m_cParams;
    pParams->SetStrRef(nStrRef);
    CExoString sText(pParams->m_sText);
    CSWGuiListBox* pListBox = &m_lbDescription;
    pListBox->ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    pListBox->AddControls(&pControl, 1, 0, 0, 0);
    pListBox->SetSelectedControl(&m_lblDescription, FALSE);
    BOOL bShowScrollIcon = pListBox->m_nContentHeight + pListBox->m_nPadding >
                              pListBox->m_cItemExtent.m_nHeight &&
                          pListBox->m_lItems.num > 0 &&
                          pListBox->m_bHideScrollIcon == 0;
    m_lblRAnalog.SetVisible(bShowScrollIcon);
#else
    m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    CExoString sText(m_lblDescription.m_cText.m_cParams.m_sText);
    m_lbDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbDescription.AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    m_lbDescription.SetSelectedControl(&m_lblDescription, FALSE);
#endif
}
#ifndef _XBOX
// PC 0x0074DF10 GOG 0x0074E4B0
void CSWGuiOptionsFeedback::OnEnableToolTips(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        if (pOptions != NULL)
        {
            pOptions->m_bEnableTooltips = ~pOptions->m_bEnableTooltips;
        }
    }
}
#endif

#ifndef _XBOX
void CSWGuiOptionsGraphics::HandleInputEvent(int nEvent, int nState)  // PC 0x0074DF50 GOG 0x0074E4F0
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            m_pManager->PopModalPanel();
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
            if (m_bReInitPending)
            {
                CExoIni cIni;
                CExoString sValue;
                {
                    BOOL bRead = cIni.ReadIniEntry(
                        sValue, ".\\swkotor2.ini", "Graphics Options",
                        "Disable Vertex Buffer Objects");
                    if (bRead && sValue.AsINT() == 1)
                    {
                        AurDisableVertexBufferObjects();
                    }
                }
                ReInitAurora(g_nScreenWidth, g_nScreenHeight, g_nBitsPerPixel,
                             g_pAurora->FullScreen(), TRUE);
                {
                    BOOL bRead = cIni.ReadIniEntry(sValue, ".\\swkotor2.ini",
                                                  "Graphics Options",
                                                  "Disable Write-Only VBO");
                    if (bRead)
                    {
                        if (sValue.AsINT() == 1)
                        {
                            AurDisableVertexBufferObjectsWriteOnly();
                        }
                        else
                        {
                            AurEnableVertexBufferObjectsWriteOnly();
                        }
                    }
                }
                m_bReInitPending = FALSE;
            }
            break;
        case GUIEVENT_START_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x0074E1B0 GOG 0x0074E750
void CSWGuiOptionsGraphics::OnMoveGammaSlider(CSWGuiControl* pControl)
{
    int nMax = pControl->AsSlider()->m_nMaxValue;
    int nValue = pControl->AsSlider()->m_nCurValue;
    int nGamma = min(nValue + GAMMA_SLIDER_OFFSET, GAMMA_SLIDER_MAX);
    float fGamma = 2.0f - (float)nGamma / nMax * 1.77f;
    g_pAurora->ResetGammaRamp(fGamma, FALSE);
    g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nBrightness = nValue;
}
#endif

#ifndef _XBOX
void CSWGuiOptionsGraphics::OnShadows(CSWGuiControl* pControl)  // PC 0x0074E220 GOG 0x0074E7C0
{
    if (pControl->m_bSelected)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        if (pOptions != NULL)
        {
            pOptions->SetShadows(pOptions->m_nShadows == 0);
            if (pOptions->m_nShadows == 0)
            {
                pOptions->SetSoftShadows(0);
            }
        }
    }
}
// PC 0x0074E270 GOG 0x0074E810
void CSWGuiOptionsGraphics::OnGrass(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
        BOOL bGrass = pOptions->m_nGrass;
        pClient->GetClientOptions()->SetGrass(bGrass == FALSE);
    }
}
// PC 0x0074E2B0 GOG 0x0074E850
void CSWGuiOptionsGraphics::SetDescription(unsigned long nStrRef)
{
    m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    CExoString sText(m_lblDescription.m_cText.m_cParams.m_sText);
    m_lbDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbDescription.AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    m_lbDescription.SetSelectedControl(&m_lblDescription, FALSE);
}
// PC 0x0074E3C0 GOG 0x0074E960
void CSWGuiOptionsGraphics::SetUpOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
        unsigned char nBrightness = pOptions->m_nBrightness;
        m_sldGamma.AsSlider()->SetCurValue(nBrightness);
        OnMoveGammaSlider(&m_sldGamma);
        if (pOptions->m_nSoftShadows != 0)
        {
            pOptions->SetShadows(1);
        }
        int nShadows = pOptions->m_nShadows;
        CSWGuiButtonToggle* pToggle = m_cbShadows.AsButtonToggle();
        pToggle->m_bIsSelected = nShadows;
        int nGrass = pOptions->m_nGrass;
        pToggle = m_cbGrass.AsButtonToggle();
        pToggle->m_bIsSelected = nGrass;
    }
}
// PC 0x0074E470 GOG 0x0074EA10
void CSWGuiOptionsGraphicsAdvanced::SetNewOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
        pOptions->SetAntiAlias(m_nAntiAlias);
        pOptions->SetTexQual(m_nTexQual);
        pOptions->SetFrameBuffer(m_bFrameBuffer);
        pOptions->SetAnisotropy(m_nAnisotropy);
        pOptions->SetVSync(m_bVSync);
        pOptions->SetSoftShadows(m_bSoftShadows);
        if (m_bSoftShadows)
        {
            pOptions->SetShadows(1);
        }
    }
}
// PC 0x0074E500 GOG 0x0074EAA0
void CSWGuiOptionsGraphicsAdvanced::SetTexQualText()
{
    int nStrRef;
    C2DA* p2DA = new C2DA("texpacks", FALSE);
    if (p2DA != NULL)
    {
        if (!p2DA->Load2DArray())
        {
            delete p2DA;
            return;
        }
        if (p2DA->m_nNumRows > 0)
        {
            BOOL bSuccess =
                p2DA->GetINTEntry(m_nTexQual, "StrrefName", &nStrRef);
            if (bSuccess)
            {
                m_btnTexQual.m_cText.m_cParams.SetStrRef(nStrRef);
            }
        }
        CSWGuiButton* pLeft = &m_btnTexQualLeft;
        pLeft->SetVisible(TRUE);
        m_btnTexQualRight.SetVisible(TRUE);
        if (m_nTexQual == 0)
        {
            pLeft->SetVisible(FALSE);
        }
        else if (m_nTexQual == 2)
        {
            m_btnTexQualRight.SetVisible(FALSE);
        }
        m_bChanged = TRUE;
        p2DA->Unload2DArray();
        delete p2DA;
    }
}
// PC 0x0074E650 GOG 0x0074EBF0
void CSWGuiOptionsGraphicsAdvanced::SetAntiAliasText()
{
    switch (m_nAntiAlias)
    {
    case 0:
        m_btnAntiAlias.m_cText.m_cParams.SetStrRef(STRREF_ANTIALIAS_OFF);
        break;
    case 2:
        m_btnAntiAlias.m_cText.m_cParams.SetStrRef(STRREF_ANTIALIAS_2X);
        break;
    case 4:
        m_btnAntiAlias.m_cText.m_cParams.SetStrRef(STRREF_ANTIALIAS_4X);
        break;
    case 6:
        m_btnAntiAlias.m_cText.m_cParams.SetStrRef(STRREF_ANTIALIAS_6X);
        break;
    case 8:
        m_btnAntiAlias.m_cText.m_cParams.SetStrRef(STRREF_ANTIALIAS_8X);
        break;
    }
    CSWGuiButton* pLeft = &m_btnAntiAliasLeft;
    pLeft->SetVisible(TRUE);
    CSWGuiButton* pRight = &m_btnAntiAliasRight;
    pRight->SetVisible(TRUE);
    if (m_nAntiAlias == 0)
    {
        pLeft->SetVisible(FALSE);
    }
    int nMax = 0;
    if (AurQueryAntiAliasingMode(2) != 0)
    {
        nMax = 2;
    }
    if (AurQueryAntiAliasingMode(4) != 0)
    {
        nMax = 4;
    }
    if (AurQueryAntiAliasingMode(6) != 0)
    {
        nMax = 6;
    }
    if (AurQueryAntiAliasingMode(8) != 0)
    {
        nMax = 8;
    }
    if (m_nAntiAlias == 8 || m_nAntiAlias >= nMax)
    {
        pRight->SetVisible(FALSE);
    }
    m_bChanged = TRUE;
}

BOOL CSWGuiOptionsGraphicsAdvanced::OnFrameBuffer(CSWGuiControl* pControl)  // PC 0x0074E750 GOG 0x0074D530
{
    BOOL bFrameBuffer = (m_bFrameBuffer == FALSE);
    m_bChanged = TRUE;
    m_bFrameBuffer = bFrameBuffer;
    return bFrameBuffer;
}

#ifndef _XBOX
#endif
// PC 0x0074E770 GOG 0x0074ECF0
void CSWGuiOptionsGraphicsAdvanced::SetAnisotropyText()
{
    switch (m_nAnisotropy)
    {
    case 1:
        m_btnAnisotropy.m_cText.m_cParams.SetStrRef(STRREF_ANISOTROPY_OFF);
        break;
    case 2:
        m_btnAnisotropy.m_cText.m_cParams.SetStrRef(STRREF_ANISOTROPY_2X);
        break;
    case 4:
        m_btnAnisotropy.m_cText.m_cParams.SetStrRef(STRREF_ANISOTROPY_4X);
        break;
    case 8:
        m_btnAnisotropy.m_cText.m_cParams.SetStrRef(STRREF_ANISOTROPY_8X);
        break;
    case 16:
        m_btnAnisotropy.m_cText.m_cParams.SetStrRef(STRREF_ANISOTROPY_16X);
        break;
    }
    m_btnAnisotropyLeft.SetVisible(TRUE);
    m_btnAnisotropyRight.SetVisible(TRUE);
    if (m_nAnisotropy <= 1)
    {
        m_btnAnisotropyLeft.SetVisible(FALSE);
    }
    else if (m_nAnisotropy >= AurQueryMaximumAnisotropy() ||
             m_nAnisotropy >= 16)
    {
        m_btnAnisotropyRight.SetVisible(FALSE);
    }
    m_bChanged = TRUE;
}
// PC 0x00750200 GOG 0x007507B0
void CSWGuiOptionsResolution::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            m_pManager->PopModalPanel();
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
            if (m_bResolutionChanged)
            {
                CExoIni cIni;
                CExoString sValue;
                {
                    BOOL bRead = cIni.ReadIniEntry(
                        sValue, ".\\swkotor2.ini", "Graphics Options",
                        "Disable Vertex Buffer Objects");
                    if (bRead && sValue.AsINT() == 1)
                    {
                        AurDisableVertexBufferObjects();
                    }
                }
                ReInitAurora(g_nScreenWidth, g_nScreenHeight, g_nBitsPerPixel,
                             g_pAurora->FullScreen(), TRUE);
                {
                    BOOL bRead = cIni.ReadIniEntry(sValue, ".\\swkotor2.ini",
                                                  "Graphics Options",
                                                  "Disable Write-Only VBO");
                    if (bRead)
                    {
                        if (sValue.AsINT() == 1)
                        {
                            AurDisableVertexBufferObjectsWriteOnly();
                        }
                        else
                        {
                            AurEnableVertexBufferObjectsWriteOnly();
                        }
                    }
                }
                m_bResolutionChanged = FALSE;
            }
            break;
        case GUIEVENT_A_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            OnResolutionChosen(NULL);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}

#endif  // PC 0x0074EFE0 GOG 0x0074F440

#ifndef _XBOX
// PC 0x0074E840 GOG 0x0074EDC0
void CSWGuiOptionsGraphicsAdvanced::OnSoftShadows(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        BOOL bSoftShadows = m_bSoftShadows;
        m_bChanged = TRUE;
        m_bSoftShadows = (bSoftShadows == FALSE);
    }
}
// PC 0x0074E870 GOG 0x0074D550
BOOL CSWGuiOptionsGraphicsAdvanced::OnVSync(CSWGuiControl* pControl)
{
    BOOL bVSync = (m_bVSync == FALSE);
    m_bVSync = bVSync;
    return bVSync;
}
// PC 0x0074E890 GOG 0x0074EDF0
void CSWGuiOptionsGraphicsAdvanced::SetDescription(unsigned long nStrRef)
{
    m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    CExoString sText(m_lblDescription.m_cText.m_cParams.m_sText);
    m_lbDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbDescription.AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    m_lbDescription.SetSelectedControl(&m_lblDescription, FALSE);
}
// PC 0x0074E990 GOG 0x0074EEF0
void CSWGuiOptionsGraphicsAdvanced::SetUpOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
        if (AurCheckFrameBufferModificationsAvailable())
        {
            int nFrameBuffer = pOptions->m_nFrameBuffer;
            m_bFrameBuffer = nFrameBuffer;
            CSWGuiButtonToggle* pToggle = m_cbFrameBuffer.AsButtonToggle();
            pToggle->m_bIsSelected = nFrameBuffer;
        }
        else
        {
            CSWGuiButtonToggle* pToggle = m_cbFrameBuffer.AsButtonToggle();
            pToggle->m_bIsSelected = 0;
            m_cbFrameBuffer.SetEnabled(FALSE);
            m_bFrameBuffer = FALSE;
        }
        int nAnisotropy = pOptions->m_nAnisotropy;
        m_nAnisotropy = nAnisotropy;
        if (AurCheckSoftShadowsAvailable())
        {
            int nSoftShadows = pOptions->m_nSoftShadows;
            m_bSoftShadows = nSoftShadows;
            CSWGuiButtonToggle* pToggle = m_cbSoftShadows.AsButtonToggle();
            pToggle->m_bIsSelected = nSoftShadows;
        }
        else
        {
            CSWGuiButtonToggle* pToggle = m_cbSoftShadows.AsButtonToggle();
            pToggle->m_bIsSelected = 0;
            m_cbSoftShadows.SetEnabled(FALSE);
            m_bSoftShadows = FALSE;
        }
        int nVSync = pOptions->m_nVSync;
        m_bVSync = nVSync;
        CSWGuiButtonToggle* pToggle = m_cbVSync.AsButtonToggle();
        pToggle->m_bIsSelected = nVSync;
        m_nAntiAlias = pOptions->m_nAntiAlias;
        m_nTexQual = pOptions->m_nTexQual;
    }
    SetAntiAliasText();
    SetAnisotropyText();
    C2DA* p2DA = new C2DA("texpacks", FALSE);
    if (p2DA != NULL)
    {
        if (!p2DA->Load2DArray())
        {
            delete p2DA;
            return;
        }
        m_nMaxTexQual = p2DA->m_nNumRows - 1;
        p2DA->Unload2DArray();
        delete p2DA;
        SetTexQualText();
    }
}
// PC 0x0074EBA0 GOG 0x0074D570
void CSWGuiOptionsGraphicsAdvanced::OnDiscardChanges(CSWGuiControl* pControl)
{
    m_bDiscard = TRUE;
    OnBButtonPressed(pControl);
}
void CSWGuiOptionsResolution::OnResolutionChosen(CSWGuiControl* pControl)  // PC 0x0074EBB0 GOG 0x0074F100
{
    if (pControl == NULL || pControl->m_bSelected)
    {
        DWORD nMode = m_lbResolutions.GetSelectedControl()->m_nIndex;
        DEVMODE cDevMode;
        memset(&cDevMode, 0, sizeof(cDevMode));
        cDevMode.dmSize = 156;
        if (EnumDisplaySettings(0, nMode, &cDevMode))
        {
            g_nDesiredFullScreenRefreshRate = cDevMode.dmDisplayFrequency;
        }
        if (g_pAppManager->GetClientExoApp()->SetVideoMode(nMode))
        {
            CExoString sValue;
            CExoIni cIni;
            sValue.Format("%d", g_nScreenWidth);
            cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options", "Width");
            sValue.Format("%d", g_nScreenHeight);
            cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options", "Height");
            sValue.Format("%d", g_nDesiredFullScreenRefreshRate);
            cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options", "RefreshRate");
        }
        m_pManager->PopModalPanel();
        m_bDeferredRemoval = 0;
        m_nExitState = EXITSTATE_DELETE;
        m_bResolutionChanged = TRUE;
        g_pGuiMan->ReloadPanels(g_nScreenWidth, g_nScreenHeight);
        g_pGuiMan->ReloadToolTipPanel();
    }
}
#endif
// PC 0x0074EEF0 GOG 0x0074D580 Xbox 0x0012D8E0
void CSWGuiOptionsSound::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_START_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            break;
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            m_pManager->PopModalPanel();
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}

void CSWGuiOptionsSound::OnMoveVolumeSlider(CSWGuiControl* pControl)  // Xbox 0x0012DA20
{
    int nMax = pControl->AsSlider()->m_nMaxValue;
    int nValue = pControl->AsSlider()->m_nCurValue;
#ifdef _XBOX
    float fVolume = (float)nValue / (float)nMax;
#else
    float fVolume = (double)nValue / (double)nMax;
#endif
    if (pControl == &m_sldMusic)
    {
        g_pExoSound->SetMusicVolume(fVolume, FALSE);
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMusicVolume =
            nValue;
    }
    else if (pControl == &m_sldVoice)
    {
        g_pExoSound->SetDialogVolume(fVolume);
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nVoiceVolume =
            nValue;
    }
    else if (pControl == &m_sldEffects)
    {
        g_pExoSound->SetSoundEffectVolume(fVolume);
        g_pAppManager->GetClientExoApp()->GetClientOptions()
            ->m_nSoundEffectsVolume = nValue;
    }
    else if (pControl == &m_sldMovie)
    {
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMovieVolume =
            nValue;
    }
}
// PC 0x00750470 GOG 0x0074F530 Xbox 0x0012E2E0
void CSWGuiOptionsSound::OnEnterSlider(CSWGuiControl* pControl)
{
#ifdef _XBOX
    BOOL bSlider = FALSE;
    if (pControl == &m_sldGamma)
    {
        SetDescription(STRREF_BRIGHTNESS_DESCRIPTION);
        bSlider = TRUE;
    }
    else if (pControl == &m_sldMusic)
    {
        SetDescription(STRREF_MUSIC_VOLUME_DESCRIPTION);
        bSlider = TRUE;
    }
    else if (pControl == &m_sldVoice)
    {
        SetDescription(STRREF_VOICE_VOLUME_DESCRIPTION);
        bSlider = TRUE;
    }
    else if (pControl == &m_sldEffects)
    {
        SetDescription(STRREF_EFFECTS_VOLUME_DESCRIPTION);
        bSlider = TRUE;
    }
    else if (pControl == &m_sldMovie)
    {
        SetDescription(STRREF_MOVIE_VOLUME_DESCRIPTION);
        bSlider = TRUE;
    }
    m_lblY.SetVisible(bSlider);
    m_lblDefault.SetVisible(bSlider);
#else
    SetDescription(pControl->m_nIndex);
#endif
    CSWGuiImageParams* pParams = &pControl->AsSlider()->m_cImage.m_cParams;
    pParams->m_bPulsing = 1;
}
// PC 0x0074F0D0 GOG 0x0074D670 Xbox 0x0012DC50
void CSWGuiOptionsSound::SetDescription(unsigned long nStrRef)
{
#ifdef _XBOX
    CSWGuiTextParams* pParams = &m_lblDescription.m_cText.m_cParams;
    pParams->SetStrRef(nStrRef);
    CExoString sText(pParams->m_sText);
    CSWGuiListBox* pListBox = &m_lbDescription;
    pListBox->ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    pListBox->AddControls(&pControl, 1, 0, 0, 0);
    pListBox->SetSelectedControl(&m_lblDescription, FALSE);
    BOOL bShowScrollIcon = pListBox->m_nContentHeight + pListBox->m_nPadding >
                              pListBox->m_cItemExtent.m_nHeight &&
                          pListBox->m_lItems.num > 0 &&
                          pListBox->m_bHideScrollIcon == 0;
    m_lblRAnalog.SetVisible(bShowScrollIcon);
#else
    m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    CExoString sText(m_lblDescription.m_cText.m_cParams.m_sText);
    m_lbDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbDescription.AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    m_lbDescription.SetSelectedControl(&m_lblDescription, FALSE);
#endif
}
// PC 0x007504A0 GOG 0x00750A20 Xbox 0x0012DB30
void CSWGuiOptionsSound::OnDefault(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
#ifdef _XBOX
        m_pManager->PlayGuiSound(pControl->m_nClickSound);
        CSWGuiControl* pSlider = &m_sldGamma;
        if (pControl == pSlider)
        {
            g_pAppManager->GetClientExoApp()->GetClientOptions()->SetDefaultGamma();
            pSlider->AsSlider()->SetCurValue(
                g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nBrightness);
            g_pAurora->ResetGammaRamp(
                g_pAppManager->GetClientExoApp()->GetClientOptions()->GetGammaSetting(), FALSE);
            return;
        }
        if (pControl == (pSlider = &m_sldMusic))
        {
            g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMusicVolume = 85;
            pSlider->AsSlider()->SetCurValue(85);
            OnMoveVolumeSlider(pSlider);
        }
        else if (pControl == (pSlider = &m_sldVoice))
        {
            g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nVoiceVolume = 85;
            pSlider->AsSlider()->SetCurValue(85);
            OnMoveVolumeSlider(pSlider);
        }
        else if (pControl == (pSlider = &m_sldEffects))
        {
            g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nSoundEffectsVolume = 85;
            pSlider->AsSlider()->SetCurValue(85);
            OnMoveVolumeSlider(pSlider);
        }
        else if (pControl == (pSlider = &m_sldMovie))
        {
            g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMovieVolume = 85;
            pSlider->AsSlider()->SetCurValue(85);
            OnMoveVolumeSlider(pSlider);
        }
#else
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->SetDefaultSoundOptions();
        SetUpOptions();
#endif
    }
}
// PC 0x0074F1E0 GOG 0x0074F560
void CSWGuiOptionsSound::SetUpOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
        m_sldMusic.SetCurValue(pOptions->m_nMusicVolume);
        m_sldVoice.SetCurValue(pOptions->m_nVoiceVolume);
        m_sldEffects.SetCurValue(pOptions->m_nSoundEffectsVolume);
        m_sldMovie.SetCurValue(pOptions->m_nMovieVolume);
        OnMoveVolumeSlider(&m_sldMusic);
        OnMoveVolumeSlider(&m_sldVoice);
        OnMoveVolumeSlider(&m_sldEffects);
        OnMoveVolumeSlider(&m_sldMovie);
    }
}
#ifndef _XBOX
// PC 0x007504D0 GOG 0x00750A50
void CSWGuiOptionsSoundAdvanced::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_START_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            break;
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            if (m_bDiscard)
            {
                m_bDiscard = FALSE;
            }
            else
            {
                SetNewOptions();
                if (m_bChanged)
                {
                    CClientOptions* pOptions =
                        g_pAppManager->GetClientExoApp()->GetClientOptions();
                    BOOL bForceSoftware = pOptions->m_bForceSoftware;
#ifndef _XBOX
                    g_pExoSound->ReInitialize(m_nEAXMode,
                                              bForceSoftware == 0);
#endif
                    CExoIni cIni;
                    CExoString sValue;
                    sValue.Format("%d", g_pExoSound->GetEAX());
                    {
                        cIni.WriteIniEntry(sValue, ".\\swkotor2.ini",
                                           "Sound Options", "EAX");
                    }
                    CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
                    unsigned char nEAX = g_pExoSound->GetEAX();
                    pApp->GetClientOptions()->m_nEAXMode = nEAX;
                    CClientOptions* pOptions2 =
                        g_pAppManager->GetClientExoApp()->GetClientOptions();
                    BOOL bSavedForceSoftware = pOptions2->m_bForceSoftware;
                    sValue.Format("%d", bSavedForceSoftware);
                    {
                        cIni.WriteIniEntry(sValue, ".\\swkotor2.ini",
                                           "Sound Options", "Force Software");
                    }
                }
            }
            m_bChanged = FALSE;
            m_pManager->PopModalPanel();
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x0074F270 GOG 0x0074F5F0
void CSWGuiOptionsSoundAdvanced::SetNewOptions()
{
    if (g_pAppManager->GetClientExoApp()->GetClientOptions() != NULL)
    {
        unsigned char nMode = m_nEAXMode;
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nEAXMode = nMode;
        BOOL bForceSoftware = m_bForceSoftware;
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bForceSoftware =
            bForceSoftware;
    }
}
// PC 0x007507C0 GOG 0x0074F640
void CSWGuiOptionsSoundAdvanced::OnEAXLeft(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (m_nEAXMode > 0)
        {
            m_nEAXMode--;
            SetEAXText();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            m_bChanged = TRUE;
        }
    }
}
// PC 0x00750800 GOG 0x0074F680
void CSWGuiOptionsSoundAdvanced::OnEAXRight(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        int nBest;
#ifdef _XBOX
        nBest = 3;
#else
        if (g_pExoSound->GetBestEAXAvailable() > 3)
        {
            nBest = 3;
        }
        else
        {
            nBest = g_pExoSound->GetBestEAXAvailable();
        }
#endif
        if (m_nEAXMode != nBest)
        {
            m_nEAXMode++;
            SetEAXText();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            m_bChanged = TRUE;
        }
    }
}
// PC 0x00750860 GOG 0x0074F6E0
void CSWGuiOptionsSoundAdvanced::OnForceSoftware(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        m_bForceSoftware = (m_bForceSoftware == FALSE);
        if (!m_bForceSoftware)
        {
            m_nEAXMode = 0;
            SetEAXText();
        }
        EnableEAXControls(m_bForceSoftware == FALSE);
        m_bChanged = TRUE;
    }
}
// PC 0x007508C0 GOG 0x0074F720
void CSWGuiOptionsSoundAdvanced::SetUpOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
        m_nEAXMode = pOptions->m_nEAXMode;
        SetEAXText();
        BOOL bForceSoftware = pOptions->m_bForceSoftware;
        m_bForceSoftware = bForceSoftware;
        CSWGuiButtonToggle* pToggle = m_cbForceSoftware.AsButtonToggle();
        pToggle->m_bIsSelected = bForceSoftware;
        EnableEAXControls(pOptions->m_bForceSoftware == 0);
    }
    m_bChanged = FALSE;
}
// PC 0x0074F2C0 GOG 0x0074D780
void CSWGuiOptionsSoundAdvanced::SetEAXText()
{
    CExoString sText;
    switch (m_nEAXMode)
    {
    case 0:
        m_btnEAX.m_cText.m_cParams.SetStrRef(STRREF_EAX_DISABLED);
        break;
    case 2:
        m_btnEAX.m_cText.m_cParams.SetStrRef(STRREF_EAX_2);
        break;
    case 3:
        m_btnEAX.m_cText.m_cParams.SetStrRef(STRREF_EAX_3);
        break;
    default:
        m_btnEAX.m_cText.m_cParams.SetStrRef(STRREF_EAX);
        break;
    }
    CSWGuiButton* pLeft = &m_btnEAXLeft;
    pLeft->SetVisible(TRUE);
    CSWGuiButton* pRight = &m_btnEAXRight;
    pRight->SetVisible(TRUE);
    int nBest;
#ifdef _XBOX
    nBest = 3;
#else
    if (g_pExoSound->GetBestEAXAvailable() > 3)
    {
        nBest = 3;
    }
    else
    {
        nBest = g_pExoSound->GetBestEAXAvailable();
    }
#endif
    if (m_nEAXMode == 0)
    {
        pLeft->SetVisible(FALSE);
    }
    if (m_nEAXMode == nBest)
    {
        pRight->SetVisible(FALSE);
    }
}
// PC 0x0074F3A0 GOG 0x0074D860
void CSWGuiOptionsSoundAdvanced::SetDescription(unsigned long nStrRef)
{
    m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    CExoString sText(m_lblDescription.m_cText.m_cParams.m_sText);
    m_lbDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbDescription.AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    m_lbDescription.SetSelectedControl(&m_lblDescription, FALSE);
}
// PC 0x0074F4B0 GOG 0x0074D970
void CSWGuiOptionsSoundAdvanced::EnableEAXControls(BOOL bEnable)
{
    m_btnEAX.SetEnabled(bEnable);
    Vector* pColor = &CGuiInGame::COLOR_NEW_TEXT;
    if (!bEnable)
    {
        pColor = &CGuiInGame::DISABLED_TEXT;
    }
    m_btnEAX.m_cText.m_cParams.SetColor(*pColor);
    m_btnEAXRight.SetEnabled(bEnable);
    m_btnEAXLeft.SetEnabled(bEnable);
}

// PC 0x0074F510 GOG 0x0074D9D0
void CSWGuiOptionsSoundAdvanced::OnEnterOption(CSWGuiControl* pControl)
{
    if (pControl == &m_cbForceSoftware)
    {
        SetDescription(STRREF_FORCE_SOFTWARE_DESCRIPTION);
        return;
    }
    if (pControl == &m_btnEAX || pControl == &m_btnEAXRight ||
        pControl == &m_btnEAXLeft)
    {
        SetDescription(STRREF_EAX_DESCRIPTION);
    }
}

// PC 0x0074F560 GOG 0x0074DA20
void CSWGuiOptionsSoundAdvanced::OnDiscardChanges(CSWGuiControl* pControl)
{
    m_bDiscard = TRUE;
    OnBButtonPressed(pControl);
}
#endif

// PC 0x0074F570 GOG 0x0074DA30 Xbox 0x0012DEB0
void CSWGuiOptionsCheckbox::SetExtent(const CSWGuiExtent& cExtent)
{
    CSWGuiExtent cBox;
    cBox.m_nLeft = cExtent.m_nLeft;
    cBox.m_nTop = cExtent.m_nTop;
    cBox.m_nWidth = 25;
    cBox.m_nHeight = 25;
    cBox.m_nTop += (cExtent.m_nHeight - cBox.m_nHeight) / 2 + 2;
    m_cBorder.SetExtent(cBox);
    m_cHilite.SetExtent(cBox);
    m_cToggleHilite.SetExtent(cBox);
    m_cToggleBorder.SetExtent(cBox);
    CSWGuiExtent cText = cExtent;
    cText.m_nLeft += 30;
    cText.m_nWidth -= 30;
    m_cText.SetExtent(cText);
    m_cExtent = cExtent;
}

// PC 0x0074F650 GOG 0x0074DB10 Xbox 0x0012DF90
void CSWGuiOptionsCheckbox::Draw(float fElapsed)
{
    CSWGuiTextParams* pParams;
    if (m_bActive)
    {
        pParams = &m_cText.m_cParams;
        pParams->SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        pParams->m_bPulsing = 1;
    }
#ifndef _XBOX
    else if (!m_bEnabled)
    {
        m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
    }
#endif
    else
    {
        pParams = &m_cText.m_cParams;
        pParams->SetColor(CGuiInGame::COLOR_NEW_TEXT);
        pParams->m_bPulsing = 0;
    }
    CSWGuiButtonToggle::Draw(fElapsed);
}

// PC 0x0074F6D0 GOG 0x0074DB90 Xbox 0x0012DFE0
void CSWGuiOptionsCheckbox::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    CSWGuiButtonToggle::Load(pGFF, cStruct);
    m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_TEXT;
    m_cToggleBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_TEXT;
    m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
    m_cToggleHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
}

#ifndef _XBOX
// PC 0x0074F770 GOG 0x00758FA0
void CSWGuiOptionsMouse::OnPanelAdded()
{
    CSWGuiPanel::OnPanelAdded();
}
// PC 0x0074F780 GOG 0x0074F7A0
void CSWGuiOptionsMouse::OnRevMouseButtons(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CExoString sValue;
        CExoIni cIni;
        BOOL bReverse = g_pAppManager->GetClientExoApp()->GetClientOptions()
                           ->m_bReverseMouseButtons;
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->m_bReverseMouseButtons = (bReverse == FALSE);
        int nReverse = g_pAppManager->GetClientExoApp()->GetClientOptions()
                           ->m_bReverseMouseButtons;
        sValue.Format("%d", nReverse);
        CExoString sKey("Reverse Mouse Buttons");
        CExoString sSection("Game Options");
        CExoString sFile(".\\swkotor2.ini");
        cIni.WriteIniEntry(sValue, sFile, sSection, sKey);
    }
}
// PC 0x00750940 GOG 0x0074F8F0
void CSWGuiOptionsMouse::OnEnterRevMouseButtons(CSWGuiControl* pControl)
{
    SetDescription(STRREF_REVERSE_BUTTONS_DESCRIPTION);
}
// PC 0x00750950 GOG 0x00750D80
void CSWGuiOptionsMouse::OnDefault(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->SetDefaultMouseOptions();
        SetUpOptions();
    }
}
#endif
// PC 0x00752430 GOG 0x007529A0
CSWGuiOptionsFeedback::CSWGuiOptionsFeedback(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    StartLoadFromLayout("optfeedback_x");
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_aCheckboxes[0], "CB_HIDE", TRUE);
    InitControl(m_aCheckboxes[1], "CB_TUTORIAL", TRUE);
    InitControl(m_aCheckboxes[2], "CB_SUBTITLES", TRUE);
    InitControl(m_aCheckboxes[3], "CB_MINIMAP", TRUE);
    InitControl(m_aCheckboxes[4], "CB_RUMBLE", TRUE);
    InitControl(m_aCheckboxes[5], "CB_FLOATY", TRUE);
    InitControl(m_aCheckboxes[6], "CB_SUMMARY", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblSelect, "LBL_SELECT", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblRAnalog, "LBL_RANALOG", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_aCheckboxes[0].AddEvent(GUIEVENT_A_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnHide);
    m_aCheckboxes[1].AddEvent(GUIEVENT_A_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnTutorial);
    m_aCheckboxes[2].AddEvent(GUIEVENT_A_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnSubtitles);
    m_aCheckboxes[3].AddEvent(GUIEVENT_A_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnMiniMap);
    m_aCheckboxes[4].AddEvent(GUIEVENT_A_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnRumble);
    m_aCheckboxes[5].AddEvent(GUIEVENT_A_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnFloaty);
    m_aCheckboxes[6].AddEvent(GUIEVENT_A_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnSummary);
    m_aCheckboxes[0].AddEvent(GUIEVENT_START_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnHide);
    m_aCheckboxes[1].AddEvent(GUIEVENT_START_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnTutorial);
    m_aCheckboxes[2].AddEvent(GUIEVENT_START_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnSubtitles);
    m_aCheckboxes[3].AddEvent(GUIEVENT_START_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnMiniMap);
    m_aCheckboxes[4].AddEvent(GUIEVENT_START_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnRumble);
    m_aCheckboxes[5].AddEvent(GUIEVENT_START_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnFloaty);
    m_aCheckboxes[6].AddEvent(GUIEVENT_START_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiOptionsFeedback::OnSummary);
    for (int i = 0; i < 7; i++)
    {
        m_aCheckboxes[i].AddEvent(
            GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnEnterSlot);
    }
    CSWGuiPanel* pPanel = this;
    pPanel->SetActiveControl(&m_aCheckboxes[0], FALSE);
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
        BOOL bHide = pOptions->m_bHideUnequippable;
        CSWGuiButtonToggle* pToggle0 = m_aCheckboxes[0].AsButtonToggle();
        pToggle0->m_bIsSelected = bHide;
        BOOL bTutorial = pOptions->m_bTutorialPopups;
        CSWGuiButtonToggle* pToggle1 = m_aCheckboxes[1].AsButtonToggle();
        pToggle1->m_bIsSelected = bTutorial;
        BOOL bSubtitles = pOptions->m_bSubtitles;
        CSWGuiButtonToggle* pToggle2 = m_aCheckboxes[2].AsButtonToggle();
        pToggle2->m_bIsSelected = bSubtitles;
        BOOL bMiniMap = pOptions->m_bMiniMap;
        CSWGuiButtonToggle* pToggle3 = m_aCheckboxes[3].AsButtonToggle();
        pToggle3->m_bIsSelected = bMiniMap;
        BOOL bFloaty = pOptions->m_bFloatingNumbers;
        CSWGuiButtonToggle* pToggle5 = m_aCheckboxes[5].AsButtonToggle();
        pToggle5->m_bIsSelected = bFloaty;
        BOOL bRumble = pOptions->m_bRumble;
        CSWGuiButtonToggle* pToggle4 = m_aCheckboxes[4].AsButtonToggle();
        pToggle4->m_bIsSelected = bRumble;
        BOOL bSummary = pOptions->m_bStatusSummary;
        CSWGuiButtonToggle* pToggle6 = m_aCheckboxes[6].AsButtonToggle();
        pToggle6->m_bIsSelected = bSummary;
    }
#else
    StartLoadFromLayout("optfeedback_p");
    InitControl(m_lbOptions, "LB_OPTIONS", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnDefault, "BTN_DEFAULT", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    StopLoadFromLayout();
    PopulateOptionsListbox();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    CSWGuiButton* pDefault = &m_btnDefault;
    pDefault->AddEvent(GUIEVENT_A_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiOptionsFeedback::OnDefault);
    pDefault->m_bFocusable = 0;
    pDefault->AddEvent(GUIEVENT_START_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiOptionsFeedback::OnDefault);
    CSWGuiButton* pBack = &m_btnBack;
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    SetActiveControl(&m_lbOptions, FALSE);
    SetActiveButton(OPTION_HIDE_UNEQUIPPABLE);
    SetUpOptions();
#endif
}
#ifndef _XBOX
// PC 0x0074E890 GOG 0x0074EDF0
void CSWGuiOptionsMouse::SetDescription(unsigned long nStrRef)
{
    m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
    CExoString sText(m_lblDescription.m_cText.m_cParams.m_sText);
    m_lbDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (sText.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbDescription.AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    m_lbDescription.SetSelectedControl(&m_lblDescription, FALSE);
}
// PC 0x0074F8D0 GOG 0x0074F900
void CSWGuiOptionsMouse::SetUpOptions()
{
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
        unsigned char nSensitivity = pOptions->m_nMouseSensitivity;
        m_sldMouseSen.AsSlider()->SetCurValue(nSensitivity);
        BOOL bReverse = pOptions->m_bReverseMouseButtons;
        CSWGuiButtonToggle* pToggle = m_cbRevButtons.AsButtonToggle();
        pToggle->m_bIsSelected = bReverse;
    }
}
// PC 0x0074F940 GOG 0x0074F970
void CSWGuiOptionsMouse::OnMoveMouseSenSlider(CSWGuiControl* pControl)
{
    pControl->AsSlider();
    int nValue = pControl->AsSlider()->m_nCurValue;
    g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMouseSensitivity =
        nValue;
}

// PC 0x0074F970 GOG 0x0074DC30
void CSWGuiOptionsMouse::OnEnterSlider(CSWGuiControl* pControl)
{
    if (pControl == &m_sldMouseSen)
    {
        SetDescription(STRREF_MOUSE_SENSITIVITY_DESCRIPTION);
    }
    CSWGuiImageParams* pParams = &pControl->AsSlider()->m_cImage.m_cParams;
    pParams->m_bPulsing = 1;
}
#endif

// PC 0x0074F9B0 GOG 0x0074DC70 Xbox 0x0012DB10
void CSWGuiOptionsSound::OnExitSlider(CSWGuiControl* pControl)
{
    CSWGuiImageParams* pParams = &pControl->AsSlider()->m_cImage.m_cParams;
    pParams->m_bPulsing = 0;
}
// PC 0x0074F9D0 GOG 0x0074F9A0
void CSWGuiOptionsMain::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_START_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            break;
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            g_pAppManager->GetClientExoApp()->EnableMainMenuIdleTimer();
            m_pManager->PopModalPanel();
#ifdef _XBOX
            m_pManager->RemovePanel(this);
#else
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
#endif
            ClosePanel();
            break;
        case GUIEVENT_RIGHT_STICK_UP:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_UP, 1);
            break;
        case GUIEVENT_RIGHT_STICK_DOWN:
            m_lbDescription.HandleInputEvent(GUIEVENT_DPAD_DOWN, 1);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}

#ifndef _XBOX
// Dead code: not in the PC executable
void CSWGuiOptionsMain::SetActiveButton(int nOption)
{
    if (nOption >= 0 && nOption < 6)
    {
        SetActiveControl(&m_btnOptions[nOption], FALSE);
    }
}
#endif
// PC 0x0074FAE0 GOG 0x0074FAB0
void CSWGuiOptionsMain::OnEnterSlot(CSWGuiControl* pControl)
{
#ifdef _XBOX
    int nSlot = -1;
    int i = 0;
    CSWGuiButton* pButton = m_btnOptions;
    do
    {
        if (nSlot != -1)
        {
            break;
        }
        if (pControl == pButton)
        {
            nSlot = i;
        }
        i++;
        pButton++;
    } while (i < 5);
    switch (nSlot)
    {
    case 0:
        SetDescription(STRREF_GAMEPLAY_DESCRIPTION);
        break;
    case 1:
        SetDescription(STRREF_FEEDBACK_DESCRIPTION);
        break;
    case 2:
        SetDescription(STRREF_AUTOPAUSE_DESCRIPTION);
        break;
    case 3:
        SetDescription(STRREF_SOUND_DESCRIPTION);
        break;
    case 4:
        SetDescription(STRREF_REPUBLIC_COMMANDO_DEMO);
        break;
    }
#else
    SetDescription(pControl->m_nIndex);
#endif
}

#ifndef _XBOX
CSWGuiOptionsFeedback::~CSWGuiOptionsFeedback()  // PC 0x0074FAF0 GOG 0x0074FAC0
{
}
#endif

#ifndef _XBOX
void CSWGuiOptionsFeedback::PopulateOptionsListbox()  // PC 0x007509A0 GOG 0x00750DD0
{
    CSWGuiControl* pProto = m_lbOptions.m_pProtoItem;
    CExoArrayList<CSWGuiControl*> lstControls;
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions == NULL)
    {
        return;
    }
    for (int i = 0; i < OPTION_COUNT; i++)
    {
        CSWGuiOptionsCheckbox* pCheckbox = new CSWGuiOptionsCheckbox;
        pCheckbox->Initialize(pProto->m_cExtent, (CSWGuiButtonToggle*)pProto);
        pCheckbox->AddEvent(GUIEVENT_MOUSE_ENTER, this,
                            (CSWGuiHandler)&CSWGuiOptionsFeedback::OnEnterSlot);
        switch (i)
        {
        case OPTION_HIDE_UNEQUIPPABLE:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_HIDE_UNEQUIPPABLE_LABEL);
            pCheckbox->m_nIndex = STRREF_HIDE_UNEQUIPPABLE_DESCRIPTION;
            pCheckbox->AddEvent(GUIEVENT_A_BUTTON, this,
                                (CSWGuiHandler)&CSWGuiOptionsFeedback::OnHide);
            pCheckbox->AddEvent(GUIEVENT_START_BUTTON, this,
                                (CSWGuiHandler)&CSWGuiOptionsFeedback::OnHide);
            break;
        case OPTION_TUTORIAL_POPUPS:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_TUTORIAL_POPUPS_LABEL);
            pCheckbox->m_nIndex = STRREF_TUTORIAL_POPUPS_DESCRIPTION;
            pCheckbox->AddEvent(
                GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnTutorial);
            pCheckbox->AddEvent(
                GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnTutorial);
            break;
        case OPTION_SUBTITLES:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_SUBTITLES_LABEL);
            pCheckbox->m_nIndex = STRREF_SUBTITLES_DESCRIPTION;
            pCheckbox->AddEvent(
                GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnSubtitles);
            pCheckbox->AddEvent(
                GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnSubtitles);
            break;
        case OPTION_MINI_MAP:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_MINI_MAP_LABEL);
            pCheckbox->m_nIndex = STRREF_MINI_MAP_DESCRIPTION;
            pCheckbox->AddEvent(
                GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnMiniMap);
            pCheckbox->AddEvent(
                GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnMiniMap);
            break;
        case OPTION_FLOATING_NUMBERS:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_FLOATING_NUMBERS_LABEL);
            pCheckbox->m_nIndex = STRREF_FLOATING_NUMBERS_DESCRIPTION;
            pCheckbox->AddEvent(
                GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnFloaty);
            pCheckbox->AddEvent(
                GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnFloaty);
            break;
        case OPTION_STATUS_SUMMARY:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_STATUS_SUMMARY_LABEL);
            pCheckbox->m_nIndex = STRREF_STATUS_SUMMARY_DESCRIPTION;
            pCheckbox->AddEvent(
                GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnSummary);
            pCheckbox->AddEvent(
                GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsFeedback::OnSummary);
            break;
        case OPTION_HIDE_IN_GAME_GUI:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_HIDE_IN_GAME_GUI_LABEL);
            pCheckbox->m_nIndex = STRREF_HIDE_IN_GAME_GUI_DESCRIPTION;
            pCheckbox->AddEvent(
                GUIEVENT_A_BUTTON, this,
                (CSWGuiHandler)&CSWGuiOptionsFeedback::OnHideInGameGUI);
            pCheckbox->AddEvent(
                GUIEVENT_START_BUTTON, this,
                (CSWGuiHandler)&CSWGuiOptionsFeedback::OnHideInGameGUI);
            break;
        case OPTION_ENABLE_TOOLTIPS:
            pCheckbox->m_cText.m_cParams.SetStrRef(STRREF_ENABLE_TOOLTIPS_LABEL);
            pCheckbox->m_nIndex = STRREF_ENABLE_TOOLTIPS_DESCRIPTION;
            pCheckbox->AddEvent(
                GUIEVENT_A_BUTTON, this,
                (CSWGuiHandler)&CSWGuiOptionsFeedback::OnEnableToolTips);
            pCheckbox->AddEvent(
                GUIEVENT_START_BUTTON, this,
                (CSWGuiHandler)&CSWGuiOptionsFeedback::OnEnableToolTips);
            break;
        }
        lstControls.Add(pCheckbox);
    }
    CSWGuiListBox* pList = &m_lbOptions;
    pList->ClearItems();
    pList->AddControls(lstControls, TRUE, TRUE, FALSE);
    pList->m_bLooping = 0;
}
#endif

#ifndef _XBOX
void CSWGuiOptionsGraphics::OnAdvanced(CSWGuiControl* pControl)  // PC 0x00752780 GOG 0x00752CF0
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWGuiOptionsGraphicsAdvanced* pPanel =
            new CSWGuiOptionsGraphicsAdvanced(GetManager(), this);
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
#endif

#ifndef _XBOX
void CSWGuiOptionsGraphics::OnResolution(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWGuiPanel* pPanel;
        if (m_bInGame)
        {
            CSWGuiMessageBox* pMessageBox =
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
            pMessageBox->SetAllowCancel(FALSE);
            pMessageBox->SetCallback(NULL, NULL, NULL);
            pMessageBox->SetMessage(STRREF_CANNOT_CHANGE_RESOLUTION);
            pPanel = pMessageBox;
        }
        else
        {
            CSWGuiOptionsResolution* pResolution = new CSWGuiOptionsResolution(GetManager());
            pResolution->CenterPanel();
            pPanel = pResolution;
        }
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
}
// PC 0x00750CD0 GOG 0x007511D0
CSWGuiOptionsGraphicsAdvanced::CSWGuiOptionsGraphicsAdvanced(
    CSWGuiManager* pManager, CSWGuiOptionsGraphics* pGraphics)
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("optgraphicadv_p");
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    InitControl(m_btnAntiAlias, "BTN_ANTIALIAS", TRUE);
    InitControl(m_btnAntiAliasLeft, "BTN_ANTIALIASLEFT", TRUE);
    InitControl(m_btnAntiAliasRight, "BTN_ANTIALIASRIGHT", TRUE);
    InitControl(m_btnTexQual, "BTN_TEXQUAL", TRUE);
    InitControl(m_btnTexQualLeft, "BTN_TEXQUALLEFT", TRUE);
    InitControl(m_btnTexQualRight, "BTN_TEXQUALRIGHT", TRUE);
    InitControl(m_cbFrameBuffer, "CB_FRAMEBUFF", TRUE);
    InitControl(m_btnAnisotropy, "BTN_ANISOTROPY", TRUE);
    InitControl(m_btnAnisotropyLeft, "BTN_ANISOTROPYLEFT", TRUE);
    InitControl(m_btnAnisotropyRight, "BTN_ANISOTROPYRIGHT", TRUE);
    InitControl(m_cbSoftShadows, "CB_SOFTSHADOWS", TRUE);
    InitControl(m_cbVSync, "CB_VSYNC", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    m_btnAntiAlias.m_nIndex = STRREF_ANTIALIAS_DESCRIPTION;
    m_btnAntiAliasLeft.m_nIndex = STRREF_ANTIALIAS_DESCRIPTION;
    m_btnAntiAliasRight.m_nIndex = STRREF_ANTIALIAS_DESCRIPTION;
    m_btnTexQual.m_nIndex = STRREF_TEXTURE_QUALITY_DESCRIPTION;
    m_btnTexQualLeft.m_nIndex = STRREF_TEXTURE_QUALITY_DESCRIPTION;
    m_btnTexQualRight.m_nIndex = STRREF_TEXTURE_QUALITY_DESCRIPTION;
    m_cbFrameBuffer.m_nIndex = STRREF_FRAME_BUFFER_DESCRIPTION;
    m_btnAnisotropy.m_nIndex = STRREF_ANISOTROPY_DESCRIPTION;
    m_btnAnisotropyLeft.m_nIndex = STRREF_ANISOTROPY_DESCRIPTION;
    m_btnAnisotropyRight.m_nIndex = STRREF_ANISOTROPY_DESCRIPTION;
    m_cbSoftShadows.m_nIndex = STRREF_SOFT_SHADOWS_DESCRIPTION;
    m_cbVSync.m_nIndex = STRREF_VSYNC_DESCRIPTION;
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnDefault, "BTN_DEFAULT", TRUE);
    InitControl(m_btnCancel, "BTN_CANCEL", TRUE);
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_btnAntiAlias.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnAntiAliasLeft.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnAntiAliasRight.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnTexQual.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnTexQualLeft.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnTexQualRight.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_cbFrameBuffer.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnAnisotropy.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnAnisotropyLeft.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnAnisotropyRight.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_cbSoftShadows.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_cbVSync.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnEnterSlot);
    m_btnAntiAliasLeft.AddEvent(
        GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnAntiAliasLeft);
    m_btnAntiAliasRight.AddEvent(
        GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnAntiAliasRight);
    m_btnTexQualLeft.AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnTexQualLeft);
    m_btnTexQualRight.AddEvent(
        GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnTexQualRight);
    m_btnAnisotropyLeft.AddEvent(
        GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnAnisotropyLeft);
    m_btnAnisotropyRight.AddEvent(
        GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnAnisotropyRight);
    m_cbFrameBuffer.AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnFrameBuffer);
    m_cbSoftShadows.AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnSoftShadows);
    m_cbVSync.AddEvent(GUIEVENT_A_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnVSync);
    SetUpOptions();
    CSWGuiButton* pBack = &m_btnBack;
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    CSWGuiButton* pDefault = &m_btnDefault;
    pDefault->m_bFocusable = 0;
    pDefault->AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnDefault);
    CSWGuiButton* pCancel = &m_btnCancel;
    pCancel->m_bFocusable = 0;
    pCancel->AddEvent(
        GUIEVENT_A_BUTTON, this,
        (CSWGuiHandler)&CSWGuiOptionsGraphicsAdvanced::OnDiscardChanges);
    SetActiveControl(&m_btnAntiAlias, FALSE);
    if (AurQueryAntiAliasingMode(2) == 0 && AurQueryAntiAliasingMode(4) == 0 &&
        AurQueryAntiAliasingMode(6) == 0 && AurQueryAntiAliasingMode(8) == 0)
    {
        m_btnAntiAlias.SetEnabled(FALSE);
        m_btnAntiAlias.m_cText.m_cParams.SetColor(CGuiInGame::DISABLED_TEXT);
        m_btnAntiAliasLeft.SetEnabled(FALSE);
        m_btnAntiAliasRight.SetEnabled(FALSE);
    }
    m_bDiscard = FALSE;
    m_bChanged = FALSE;
    m_pGraphics = pGraphics;
}
#endif
#ifndef _XBOX
// PC 0x007528D0 GOG 0x00751D70
CSWGuiOptionsSoundAdvanced::CSWGuiOptionsSoundAdvanced(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("optsoundadv_p");
    InitControl(m_cbForceSoftware, "CB_FORCESOFTWARE", TRUE);
    InitControl(m_btnEAX, "BTN_EAX", TRUE);
    InitControl(m_btnEAXRight, "BTN_EAXRIGHT", TRUE);
    InitControl(m_btnEAXLeft, "BTN_EAXLEFT", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnDefault, "BTN_DEFAULT", TRUE);
    InitControl(m_btnCancel, "BTN_CANCEL", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    m_cbForceSoftware.m_nIndex = STRREF_FORCE_SOFTWARE_DESCRIPTION;
    m_btnEAX.m_nIndex = STRREF_EAX_DESCRIPTION;
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_cbForceSoftware.AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnForceSoftware);
    m_cbForceSoftware.AddEvent(
        GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnForceSoftware);
    m_cbForceSoftware.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnEnterOption);
    m_btnEAXLeft.AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnEAXLeft);
    m_btnEAXLeft.AddEvent(
        GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnEAXLeft);
    m_btnEAXLeft.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnEnterOption);
    m_btnEAXRight.AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnEAXRight);
    m_btnEAXRight.AddEvent(
        GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnEAXRight);
    m_btnEAXRight.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnEnterOption);
    m_btnEAX.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnEnterOption);
    SetUpOptions();
    CSWGuiButton* pBack = &m_btnBack;
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    CSWGuiButton* pDefault = &m_btnDefault;
    pDefault->m_bFocusable = 0;
    pDefault->AddEvent(GUIEVENT_A_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnDefault);
    CSWGuiButton* pCancel = &m_btnCancel;
    pCancel->m_bFocusable = 0;
    pCancel->AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsSoundAdvanced::OnDiscardChanges);
    SetActiveControl(&m_cbForceSoftware, FALSE);
    m_bDiscard = FALSE;
}
#endif

#ifndef _XBOX
CSWGuiOptionsResolution::CSWGuiOptionsResolution(CSWGuiManager* pManager)  // PC 0x007517D0 GOG 0x007501D0
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("optresolution_p");
    InitControl(m_lblResolution, "LBL_RESOLUTION", TRUE);
    InitControl(m_lbResolutions, "LB_RESOLUTIONS", TRUE);
    InitControl(m_btnOk, "BTN_OK", TRUE);
    InitControl(m_btnCancel, "BTN_CANCEL", TRUE);
    StopLoadFromLayout();
    CSWGuiButton* pOk = &m_btnOk;
    pOk->AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsResolution::OnResolutionChosen);
    pOk->m_bFocusable = 0;
    CSWGuiButton* pCancel = &m_btnCancel;
    pCancel->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    pCancel->m_bFocusable = 0;
    CSWGuiListBox* pList = &m_lbResolutions;
    pList->SetSelectOnLeftClick(TRUE);
    SetActiveControl(pList, FALSE);
    CSWGuiButton* pSelected = NULL;
    unsigned long nMode = 0;
    CExoArrayList<CSWGuiControl*> lstControls;
    CExoString sText;
    DEVMODE cDevMode;
    memset(&cDevMode, 0, sizeof(cDevMode));
    cDevMode.dmSize = 156;
    CSWGuiControl* pProtoItem = m_lbResolutions.m_pProtoItem;
    if (pProtoItem != NULL)
    {
        CSWGuiButton* pProto = pProtoItem->AsButton();
        while (EnumDisplaySettings(0, nMode, &cDevMode))
        {
            if (cDevMode.dmDisplayFrequency ==
                    CAuroraInterface::VIDEO_REFRESH_DEFAULT ||
                cDevMode.dmDisplayFrequency ==
                    CAuroraInterface::VIDEO_REFRESH_DEFAULT_ALTERNATE)
            {
                if (cDevMode.dmBitsPerPel ==
                        CClientExoAppInternal::VIDEO_BITS_PER_PIXEL &&
                    IS_VALID_RESOLUTION(cDevMode.dmPelsWidth,
                                        cDevMode.dmPelsHeight))
                {
                    CSWGuiButton* pButton = new CSWGuiButton;
                    pButton->Initialize(pProto->m_cExtent, pProto);
                    sText.Format("%d x %d", cDevMode.dmPelsWidth,
                                 cDevMode.dmPelsHeight);
                    pButton->m_cText.m_cParams.SetText(sText);
                    pButton->m_nIndex = nMode;
                    pButton->AddEvent(
                        GUIEVENT_A_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiOptionsResolution::
                            OnResolutionChosen);
                    lstControls.Add(pButton);
                    if (cDevMode.dmPelsWidth == g_nScreenWidth &&
                        cDevMode.dmPelsHeight == g_nScreenHeight)
                    {
                        pSelected = pButton;
                    }
                }
            }
            else
            {
                if (cDevMode.dmBitsPerPel ==
                        CClientExoAppInternal::VIDEO_BITS_PER_PIXEL &&
                    cDevMode.dmDisplayFrequency >=
                        CClientExoAppInternal::VIDEO_REFRESH_RATE &&
                    IS_VALID_RESOLUTION(cDevMode.dmPelsWidth,
                                        cDevMode.dmPelsHeight) &&
                    (float)cDevMode.dmDisplayFrequency <=
                        (float)CClientExoAppInternal::VIDEO_MAX_STANDARD_REFRESH_RATE)
                {
                    CSWGuiButton* pButton = new CSWGuiButton;
                    pButton->Initialize(pProto->m_cExtent, pProto);
                    sText.Format("%d x %d @ %d Hz", cDevMode.dmPelsWidth,
                                 cDevMode.dmPelsHeight,
                                 cDevMode.dmDisplayFrequency);
                    pButton->m_cText.m_cParams.SetText(sText);
                    pButton->m_nIndex = nMode;
                    pButton->AddEvent(
                        GUIEVENT_A_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiOptionsResolution::
                            OnResolutionChosen);
                    lstControls.Add(pButton);
                    if (cDevMode.dmDisplayFrequency ==
                        g_nDesiredFullScreenRefreshRate)
                    {
                        if (cDevMode.dmPelsWidth == g_nScreenWidth &&
                            cDevMode.dmPelsHeight == g_nScreenHeight)
                        {
                            pSelected = pButton;
                        }
                    }
                }
            }
            nMode++;
        }
        m_lbResolutions.AddControls(lstControls, FALSE, TRUE, FALSE);
        if (pSelected != NULL)
        {
            m_lbResolutions.SetSelectedControl(pSelected, FALSE);
        }
    }
    m_bResolutionChanged = FALSE;
}
#endif
#ifndef _XBOX
// PC 0x00751E50 GOG 0x00750D40
void CSWGuiOptionsSoundAdvanced::OnDefault(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->SetDefaultAdvancedSoundOptions();
        SetUpOptions();
        m_bChanged = TRUE;
    }
}
#endif
#ifndef _XBOX
// PC 0x00751E90 GOG 0x00752400
CSWGuiOptionsMouse::CSWGuiOptionsMouse(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("optmouse_p");
    InitControl(m_sldMouseSen, "SLI_MOUSESEN", TRUE);
    InitControl(m_lblMouseSen, "LBL_MOUSESEN", TRUE);
    InitControl(m_cbRevButtons, "CB_REVBUTTONS", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnDefault, "BTN_DEFAULT", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_cbRevButtons.AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnRevMouseButtons);
    m_cbRevButtons.AddEvent(
        GUIEVENT_START_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnRevMouseButtons);
    m_cbRevButtons.AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnEnterRevMouseButtons);
    m_sldMouseSen.AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnMoveMouseSenSlider);
    m_sldMouseSen.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                           (CSWGuiHandler)&CSWGuiOptionsMouse::OnEnterSlider);
    m_sldMouseSen.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                           (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldMouseSen.AddEvent(
        GUIEVENT_DPAD_LEFT, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnMoveMouseSenSlider);
    m_sldMouseSen.AddEvent(
        GUIEVENT_DPAD_RIGHT, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnMoveMouseSenSlider);
    m_sldMouseSen.AddEvent(
        GUIEVENT_LEFT_STICK_LEFT, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnMoveMouseSenSlider);
    m_sldMouseSen.AddEvent(
        GUIEVENT_LEFT_STICK_RIGHT, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnMoveMouseSenSlider);
    m_sldMouseSen.m_nIndex = STRREF_MOUSE_SENSITIVITY_DESCRIPTION;
    m_lblMouseSen.m_nIndex = STRREF_MOUSE_SENSITIVITY_DESCRIPTION;
    m_cbRevButtons.m_nIndex = STRREF_REVERSE_BUTTONS_DESCRIPTION;
    CSWGuiButton* pBack = &m_btnBack;
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    CSWGuiButton* pDefault = &m_btnDefault;
    pDefault->m_bFocusable = 0;
    pDefault->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsMouse::OnDefault);
    SetActiveControl(&m_sldMouseSen, FALSE);
    SetUpOptions();
}
#endif
#ifndef _XBOX
// PC 0x0074FBE0 GOG 0x0074FBB0
void CSWGuiOptionsFeedback::OnDefault(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->SetDefaultFeedbackOptions();
        SetUpOptions();
    }
}
#endif
// PC 0x0074FC10 GOG 0x0074FBE0 Xbox 0x0012E220
void CSWGuiOptionsFeedback::OnEnterSlot(CSWGuiControl* pControl)
{
#ifdef _XBOX
    int nSlot = -1;
    int i = 0;
    CSWGuiOptionsCheckbox* pButton = m_aCheckboxes;
    do
    {
        if (nSlot != -1)
        {
            break;
        }
        if (pControl == pButton)
        {
            nSlot = i;
        }
        i++;
        pButton++;
    } while (i < 7);
    switch (nSlot)
    {
    case 0:
        SetDescription(STRREF_HIDE_UNEQUIPPABLE_DESCRIPTION);
        break;
    case 1:
        SetDescription(STRREF_TUTORIAL_POPUPS_DESCRIPTION);
        break;
    case 2:
        SetDescription(STRREF_SUBTITLES_DESCRIPTION);
        break;
    case 3:
        SetDescription(STRREF_MINI_MAP_DESCRIPTION);
        break;
    case 4:
        SetDescription(STRREF_VIBRATION_DESCRIPTION);
        break;
    case 5:
        SetDescription(STRREF_FLOATING_NUMBERS_DESCRIPTION);
        break;
    case 6:
        SetDescription(STRREF_STATUS_SUMMARY_DESCRIPTION);
        break;
    }
#else
    SetDescription(pControl->m_nIndex);
#endif
}
// PC 0x007542E0 GOG 0x007540F0
void CSWGuiOptionsMain::OnSoundOpt(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWGuiOptionsSound* pPanel = new CSWGuiOptionsSound(GetManager());
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}

#ifndef _XBOX
void CSWGuiOptionsGraphics::OnEnterSlot(CSWGuiControl* pControl)  // PC 0x0074FC20 GOG 0x0074FBF0
{
    SetDescription(pControl->m_nIndex);
}
// PC 0x0074FC30 GOG 0x0074FC00
void CSWGuiOptionsGraphics::OnEnterSlider(CSWGuiControl* pControl)
{
    if (pControl == &m_sldGamma)
    {
        SetDescription(STRREF_BRIGHTNESS_DESCRIPTION);
    }
    CSWGuiImageParams* pParams = &pControl->AsSlider()->m_cImage.m_cParams;
    pParams->m_bPulsing = 1;
}
// PC 0x0074FC70 GOG 0x0074FC40
void CSWGuiOptionsGraphics::OnDefault(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->SetDefaultGraphicsOptions();
        SetUpOptions();
    }
}
// PC 0x0074FCA0 GOG 0x0074FC70
void CSWGuiOptionsGraphicsAdvanced::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_START_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            break;
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            if (m_bDiscard)
            {
                m_bDiscard = FALSE;
            }
            else
            {
                SetNewOptions();
                if (m_bChanged)
                {
                    CExoIni cIni;
                    CExoString sValue;
                    {
                        BOOL bRead = cIni.ReadIniEntry(
                            sValue, ".\\swkotor2.ini", "Graphics Options",
                            "Disable Vertex Buffer Objects");
                        if (bRead && sValue.AsINT() == 1)
                        {
                            AurDisableVertexBufferObjects();
                        }
                    }
                    CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
                    pApp->GetClientOptions()->SetAntiAlias(m_nAntiAlias);
                    ReInitAurora(g_nScreenWidth, g_nScreenHeight,
                                 g_nBitsPerPixel, g_pAurora->FullScreen(), TRUE);
                    {
                        BOOL bRead = cIni.ReadIniEntry(sValue, ".\\swkotor2.ini",
                                                      "Graphics Options",
                                                      "Disable Write-Only VBO");
                        if (bRead)
                        {
                            if (sValue.AsINT() == 1)
                            {
                                AurDisableVertexBufferObjectsWriteOnly();
                            }
                            else
                            {
                                AurEnableVertexBufferObjectsWriteOnly();
                            }
                        }
                    }
                    m_bChanged = FALSE;
                }
            }
            m_bChanged = FALSE;
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            m_pManager->PopModalPanel();
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
            m_pGraphics->SetUpOptions();
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x0074FF50 GOG 0x0074FF20
void CSWGuiOptionsGraphicsAdvanced::OnEnterSlot(CSWGuiControl* pControl)
{
    SetDescription(pControl->m_nIndex);
}
// PC 0x0074FF60 GOG 0x0074FF30
void CSWGuiOptionsGraphicsAdvanced::OnDefault(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        CClientOptions* pOptions =
            g_pAppManager->GetClientExoApp()->GetClientOptions();
        pOptions->SetDefaultAdvancedGraphicsOptions();
        SetUpOptions();
    }
}
// PC 0x0074FF90 GOG 0x0074FF60
void CSWGuiOptionsGraphicsAdvanced::OnTexQualLeft(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (m_nTexQual > 0)
        {
            m_nTexQual--;
            SetTexQualText();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
        }
    }
}
// PC 0x0074FFD0 GOG 0x0074FFA0
void CSWGuiOptionsGraphicsAdvanced::OnTexQualRight(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (m_nTexQual <= m_nMaxTexQual)
        {
            m_nTexQual++;
            SetTexQualText();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
        }
    }
}
// PC 0x00750010 GOG 0x0074FFE0
void CSWGuiOptionsGraphicsAdvanced::OnAntiAliasLeft(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (m_nAntiAlias > 0)
        {
            BOOL bFound = FALSE;
            if (m_nAntiAlias >= 8)
            {
                m_nAntiAlias = 6;
                if (AurQueryAntiAliasingMode(6) != 0)
                {
                    bFound = TRUE;
                }
            }
            if (m_nAntiAlias >= 6 && !bFound)
            {
                m_nAntiAlias = 4;
                if (AurQueryAntiAliasingMode(4) != 0)
                {
                    bFound = TRUE;
                }
            }
            if (m_nAntiAlias >= 4 && !bFound)
            {
                m_nAntiAlias = 2;
                if (AurQueryAntiAliasingMode(2) != 0)
                {
                    bFound = TRUE;
                }
            }
            if (!bFound)
            {
                m_nAntiAlias = 0;
            }
            SetAntiAliasText();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
        }
    }
}
// PC 0x007500D0 GOG 0x007500A0
void CSWGuiOptionsGraphicsAdvanced::OnAntiAliasRight(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (m_nAntiAlias != 8)
        {
            int nAntiAlias = m_nAntiAlias;
            BOOL bFound = FALSE;
            if (nAntiAlias <= 0)
            {
                nAntiAlias = 2;
                if (AurQueryAntiAliasingMode(nAntiAlias) != 0)
                {
                    bFound = TRUE;
                }
            }
            if (nAntiAlias <= 2 && !bFound)
            {
                nAntiAlias = 4;
                if (AurQueryAntiAliasingMode(nAntiAlias) != 0)
                {
                    bFound = TRUE;
                }
            }
            if (nAntiAlias <= 4 && !bFound)
            {
                nAntiAlias = 6;
                if (AurQueryAntiAliasingMode(nAntiAlias) != 0)
                {
                    bFound = TRUE;
                }
            }
            if (nAntiAlias <= 6 && !bFound)
            {
                nAntiAlias = 8;
                if (AurQueryAntiAliasingMode(nAntiAlias) != 0)
                {
                    bFound = TRUE;
                }
            }
            if (bFound)
            {
                m_nAntiAlias = nAntiAlias;
            }
            SetAntiAliasText();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
        }
    }
}
// PC 0x00750170 GOG 0x00750140
void CSWGuiOptionsGraphicsAdvanced::OnAnisotropyLeft(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (m_nAnisotropy > 0)
        {
            int nAnisotropy = m_nAnisotropy / 2;
            m_nAnisotropy = nAnisotropy;
            if (nAnisotropy <= 0)
            {
                m_nAnisotropy = 1;
            }
            SetAnisotropyText();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
        }
    }
}
// PC 0x007501C0 GOG 0x00750190
void CSWGuiOptionsGraphicsAdvanced::OnAnisotropyRight(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        int nAnisotropy = m_nAnisotropy;
        if (nAnisotropy < AurQueryMaximumAnisotropy())
        {
            m_nAnisotropy = 2 * nAnisotropy;
            SetAnisotropyText();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
        }
    }
}
#endif
// PC 0x00752F60 GOG 0x00752DF0
void CSWGuiOptionsMain::OnFeedbackOpt(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWGuiOptionsFeedback* pPanel = new CSWGuiOptionsFeedback(GetManager());
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}

#ifndef _XBOX
CSWGuiOptionsGraphics::CSWGuiOptionsGraphics(CSWGuiManager* pManager, BOOL bInGame)  // PC 0x00752FE0 GOG 0x00752E70
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("optgraphics_p");
    InitControl(m_sldGamma, "SLI_GAMMA", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    InitControl(m_lblGamma, "LBL_GAMMA", TRUE);
    InitControl(m_btnResolution, "BTN_RESOLUTION", TRUE);
    InitControl(m_btnResolutionLeft, "BTN_RESOLUTIONLEFT", TRUE);
    InitControl(m_btnResolutionRight, "BTN_RESOLUTIONRIGHT", TRUE);
    InitControl(m_cbShadows, "CB_SHADOWS", TRUE);
    InitControl(m_cbGrass, "CB_GRASS", TRUE);
    InitControl(m_btnAdvanced, "BTN_ADVANCED", TRUE);
    m_sldGamma.m_nIndex = STRREF_BRIGHTNESS_DESCRIPTION;
    m_lblGamma.m_nIndex = STRREF_BRIGHTNESS_DESCRIPTION;
    m_btnResolution.m_nIndex = STRREF_RESOLUTION_DESCRIPTION;
    m_btnResolutionLeft.m_nIndex = STRREF_RESOLUTION_DESCRIPTION;
    m_btnResolutionRight.m_nIndex = STRREF_RESOLUTION_DESCRIPTION;
    m_cbShadows.m_nIndex = STRREF_SHADOWS_DESCRIPTION;
    m_cbGrass.m_nIndex = STRREF_GRASS_DESCRIPTION;
    m_btnAdvanced.m_nIndex = STRREF_ADVANCED_GRAPHICS_DESCRIPTION;
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnDefault, "BTN_DEFAULT", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_sldGamma.SetCurValue(57);
    m_sldGamma.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                        (CSWGuiHandler)&CSWGuiOptionsGraphics::OnEnterSlider);
    m_sldGamma.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldGamma.AddEvent(
        GUIEVENT_DPAD_LEFT, this, (CSWGuiHandler)&CSWGuiOptionsGraphics::OnMoveGammaSlider);
    m_sldGamma.AddEvent(
        GUIEVENT_DPAD_RIGHT, this, (CSWGuiHandler)&CSWGuiOptionsGraphics::OnMoveGammaSlider);
    m_sldGamma.AddEvent(
        GUIEVENT_LEFT_STICK_LEFT, this, (CSWGuiHandler)&CSWGuiOptionsGraphics::OnMoveGammaSlider);
    m_sldGamma.AddEvent(
        GUIEVENT_LEFT_STICK_RIGHT, this, (CSWGuiHandler)&CSWGuiOptionsGraphics::OnMoveGammaSlider);
    m_sldGamma.AddEvent(GUIEVENT_Y_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiOptionsGraphics::OnDefault);
    m_sldGamma.AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsGraphics::OnMoveGammaSlider);
    CSWGuiButton* pResolution = &m_btnResolution;
    pResolution->AddEvent(
        GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiOptionsGraphics::OnEnterSlot);
    m_cbShadows.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                         (CSWGuiHandler)&CSWGuiOptionsGraphics::OnEnterSlot);
    m_cbGrass.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                       (CSWGuiHandler)&CSWGuiOptionsGraphics::OnEnterSlot);
    pResolution->m_bFocusable = 0;
    pResolution->AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsGraphics::OnResolution);
    CSWGuiOptionsCheckbox* pShadows = &m_cbShadows;
    pShadows->m_bFocusable = 0;
    pShadows->AddEvent(GUIEVENT_A_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiOptionsGraphics::OnShadows);
    CSWGuiOptionsCheckbox* pGrass = &m_cbGrass;
    pGrass->m_bFocusable = 0;
    pGrass->AddEvent(GUIEVENT_A_BUTTON, this,
                     (CSWGuiHandler)&CSWGuiOptionsGraphics::OnGrass);
    SetUpOptions();
    CSWGuiButton* pBack = &m_btnBack;
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    CSWGuiButton* pDefault = &m_btnDefault;
    pDefault->m_bFocusable = 0;
    pDefault->AddEvent(GUIEVENT_A_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiOptionsGraphics::OnDefault);
    CSWGuiButton* pAdvanced = &m_btnAdvanced;
    pAdvanced->m_bFocusable = 0;
    pAdvanced->AddEvent(GUIEVENT_A_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiOptionsGraphics::OnAdvanced);
    SetActiveControl(&m_sldGamma, FALSE);
    m_bReInitPending = FALSE;
    m_bInGame = bInGame;
    if (bInGame)
    {
        m_btnResolution.m_cBorder.m_cParams.m_vColor = CGuiInGame::DISABLED_TEXT;
        m_btnResolution.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_GREEN);
        m_btnResolution.m_cHilite.m_cParams.m_vColor = CGuiInGame::DISABLED_TEXT;
    }
}
#endif
// PC 0x00753970 GOG 0x00753700 Xbox 0x0012E390
CSWGuiOptionsSound::CSWGuiOptionsSound(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    StartLoadFromLayout("optgraphics_x");
    InitControl(m_sldGamma, "SLI_GAMMA", TRUE);
    InitControl(m_sldMusic, "SLI_MUSIC", TRUE);
    InitControl(m_sldVoice, "SLI_VO", TRUE);
    InitControl(m_sldEffects, "SLI_FX", TRUE);
    InitControl(m_sldMovie, "SLI_MOVIE", TRUE);
    InitControl(m_lblGamma, "LBL_GAMMA", TRUE);
    InitControl(m_lblMusic, "LBL_MUSIC", TRUE);
    InitControl(m_lblVoice, "LBL_VO", TRUE);
    InitControl(m_lblEffects, "LBL_FX", TRUE);
    InitControl(m_lblMovie, "LBL_MOVIE", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblY, "LBL_Y", TRUE);
    InitControl(m_lblDefault, "LBL_DEFAULT", TRUE);
    InitControl(m_lblRAnalog, "LBL_RANALOG", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_sldGamma.SetCurValue(50);
    m_sldMusic.SetCurValue(50);
    m_sldVoice.SetCurValue(50);
    m_sldEffects.SetCurValue(50);
    m_sldMovie.SetCurValue(50);
    m_sldGamma.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldMusic.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldVoice.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldEffects.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldMovie.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldGamma.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldMusic.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldVoice.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldEffects.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldMovie.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldGamma.AddEvent(GUIEVENT_DPAD_LEFT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveGammaSlider);
    m_sldMusic.AddEvent(GUIEVENT_DPAD_LEFT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(GUIEVENT_DPAD_LEFT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(GUIEVENT_DPAD_LEFT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(GUIEVENT_DPAD_LEFT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldGamma.AddEvent(GUIEVENT_DPAD_RIGHT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveGammaSlider);
    m_sldMusic.AddEvent(GUIEVENT_DPAD_RIGHT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(GUIEVENT_DPAD_RIGHT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(GUIEVENT_DPAD_RIGHT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(GUIEVENT_DPAD_RIGHT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldGamma.AddEvent(GUIEVENT_LEFT_STICK_LEFT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveGammaSlider);
    m_sldMusic.AddEvent(GUIEVENT_LEFT_STICK_LEFT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(GUIEVENT_LEFT_STICK_LEFT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(GUIEVENT_LEFT_STICK_LEFT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(GUIEVENT_LEFT_STICK_LEFT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldGamma.AddEvent(GUIEVENT_LEFT_STICK_RIGHT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveGammaSlider);
    m_sldMusic.AddEvent(GUIEVENT_LEFT_STICK_RIGHT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(GUIEVENT_LEFT_STICK_RIGHT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(GUIEVENT_LEFT_STICK_RIGHT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(GUIEVENT_LEFT_STICK_RIGHT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldGamma.AddEvent(GUIEVENT_Y_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldMusic.AddEvent(GUIEVENT_Y_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldVoice.AddEvent(GUIEVENT_Y_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldEffects.AddEvent(GUIEVENT_Y_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldMovie.AddEvent(GUIEVENT_Y_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldGamma.SetCurValue(
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nBrightness);
    m_sldMusic.SetCurValue(
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMusicVolume);
    m_sldVoice.SetCurValue(
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nVoiceVolume);
    m_sldEffects.SetCurValue(
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nSoundEffectsVolume);
    m_sldMovie.SetCurValue(
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMovieVolume);
    OnMoveGammaSlider(&m_sldGamma);
    OnMoveVolumeSlider(&m_sldMusic);
    OnMoveVolumeSlider(&m_sldVoice);
    OnMoveVolumeSlider(&m_sldEffects);
    OnMoveVolumeSlider(&m_sldMovie);
    SetActiveControl(&m_sldGamma, FALSE);
#else
    StartLoadFromLayout("optsound_p");
    InitControl(m_sldMusic, "SLI_MUSIC", TRUE);
    InitControl(m_sldVoice, "SLI_VO", TRUE);
    InitControl(m_sldEffects, "SLI_FX", TRUE);
    InitControl(m_sldMovie, "SLI_MOVIE", TRUE);
    InitControl(m_lblMusic, "LBL_MUSIC", TRUE);
    InitControl(m_lblVoice, "LBL_VO", TRUE);
    InitControl(m_lblEffects, "LBL_FX", TRUE);
    InitControl(m_lblMovie, "LBL_MOVIE", TRUE);
    InitControl(m_btnAdvanced, "BTN_ADVANCED", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    m_sldMusic.m_nIndex = STRREF_MUSIC_VOLUME_DESCRIPTION;
    m_sldVoice.m_nIndex = STRREF_VOICE_VOLUME_DESCRIPTION;
    m_sldEffects.m_nIndex = STRREF_EFFECTS_VOLUME_DESCRIPTION;
    m_sldMovie.m_nIndex = STRREF_MOVIE_VOLUME_DESCRIPTION;
    m_btnAdvanced.m_nIndex = STRREF_ADVANCED_SOUND_DESCRIPTION;
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnDefault, "BTN_DEFAULT", TRUE);
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_sldMusic.SetCurValue(50);
    m_sldVoice.SetCurValue(50);
    m_sldEffects.SetCurValue(50);
    m_sldMovie.SetCurValue(50);
    m_sldMusic.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldVoice.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldEffects.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                          (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldMovie.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnEnterSlider);
    m_sldMusic.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldVoice.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldEffects.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                          (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldMovie.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldMusic.AddEvent(GUIEVENT_DPAD_LEFT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(GUIEVENT_DPAD_LEFT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(
        GUIEVENT_DPAD_LEFT, this, (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(GUIEVENT_DPAD_LEFT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMusic.AddEvent(GUIEVENT_DPAD_RIGHT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(GUIEVENT_DPAD_RIGHT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(
        GUIEVENT_DPAD_RIGHT, this, (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(GUIEVENT_DPAD_RIGHT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMusic.AddEvent(GUIEVENT_LEFT_STICK_LEFT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(GUIEVENT_LEFT_STICK_LEFT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(
        GUIEVENT_LEFT_STICK_LEFT, this, (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(GUIEVENT_LEFT_STICK_LEFT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMusic.AddEvent(GUIEVENT_LEFT_STICK_RIGHT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(GUIEVENT_LEFT_STICK_RIGHT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(
        GUIEVENT_LEFT_STICK_RIGHT, this, (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(GUIEVENT_LEFT_STICK_RIGHT, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMusic.AddEvent(GUIEVENT_Y_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldVoice.AddEvent(GUIEVENT_Y_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldEffects.AddEvent(GUIEVENT_Y_BUTTON, this,
                          (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldMovie.AddEvent(GUIEVENT_Y_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    m_sldMusic.AddEvent(GUIEVENT_A_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldVoice.AddEvent(GUIEVENT_A_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldEffects.AddEvent(
        GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_sldMovie.AddEvent(GUIEVENT_A_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiOptionsSound::OnMoveVolumeSlider);
    m_btnAdvanced.AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiOptionsSound::OnAdvanced);
    SetUpOptions();
    CSWGuiButton* pBack = &m_btnBack;
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    CSWGuiButton* pDefault = &m_btnDefault;
    pDefault->m_bFocusable = 0;
    pDefault->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiOptionsSound::OnDefault);
    SetActiveControl(&m_sldMusic, FALSE);
#endif
}

#ifndef _XBOX
// PC 0x00753870 GOG 0x00752D70
void CSWGuiOptionsSound::OnAdvanced(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWGuiOptionsSoundAdvanced* pPanel =
            new CSWGuiOptionsSoundAdvanced(GetManager());
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
#endif

#ifndef _XBOX
void CSWGuiOptionsMain::OnGraphicsOpt(CSWGuiControl* pControl)  // PC 0x007542E0 GOG 0x007540F0
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWGuiOptionsGraphics* pPanel = new CSWGuiOptionsGraphics(GetManager(), FALSE);
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
#endif

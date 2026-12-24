#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "swguiingameoptions.h"
#include "guiingame.h"
#include "swguisaveload.h"
#include "swguiingamegameplay.h"
#include "swguiingameautopause.h"
#include "swguioptions.h"
#include "swguicustompanel.h"
// PC 0x006AAAD0
void CSWGuiInGameOptions::OnPanelRemoved()
{
    SetActiveControl(NULL, FALSE);
#ifndef _XBOX
    CSWGuiPanel::OnPanelRemoved();
#endif
}
// PC 0x006AAAF0  Xbox 0x000DD870
void CSWGuiInGameOptions::OnLoadGame(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CClientExoApp* pClientApp = g_pAppManager->m_pClientExoApp;
        pClientApp->SaveOptions();
        CSWGuiSaveLoad* pPanel = new CSWGuiSaveLoad(GetManager(), FALSE, FALSE);
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
// PC 0x006AAB80  Xbox 0x000DD900
void CSWGuiInGameOptions::OnSaveGame(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CClientExoApp* pClientApp = g_pAppManager->m_pClientExoApp;
        pClientApp->SaveOptions();
        CSWGuiSaveLoad* pPanel = new CSWGuiSaveLoad(GetManager(), TRUE, FALSE);
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
// PC 0x006AAC10  Xbox 0x000DD990
void CSWGuiInGameOptions::OnGameplay(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWGuiInGameGameplay* pPanel = new CSWGuiInGameGameplay(GetManager());
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
// PC 0x006AAC90  Xbox 0x000DDA10
void CSWGuiInGameOptions::OnFeedback(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWGuiOptionsFeedback* pPanel = new CSWGuiOptionsFeedback(GetManager());
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
// PC 0x006AAD10  Xbox 0x000DDA90
void CSWGuiInGameOptions::OnAutopause(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWGuiInGameAutoPause* pPanel = new CSWGuiInGameAutoPause(GetManager());
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}

#ifndef _XBOX
void CSWGuiInGameOptions::OnGraphics(CSWGuiControl* pControl)  // PC 0x006AAD90
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWGuiOptionsGraphics* pPanel = new CSWGuiOptionsGraphics(GetManager());
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
#endif
// PC 0x006AAE10  Xbox 0x000DDB10
void CSWGuiInGameOptions::OnSound(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CSWGuiOptionsSound* pPanel = new CSWGuiOptionsSound(GetManager());
        m_pManager->AddPanel(pPanel, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
// PC 0x006AAE90  Xbox 0x000DDB90
void CSWGuiInGameOptions::ReallyQuit(CSWGuiControl* pControl)
{
    CGuiInGame* pInGameGui = g_pAppManager->m_pClientExoApp->GetInGameGui();
    if (pInGameGui->m_pMessageBox->m_bAccepted != 0)
    {
        g_pAppManager->m_pClientExoApp->SetEndGamePending(TRUE, 0.0f, TRUE);
    }
}
// PC 0x006AAEC0  Xbox 0x000DDBC0
void CSWGuiInGameOptions::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_START_BUTTON:
        case GUIEVENT_BACK_BUTTON:
#ifndef _XBOX
        case GUIEVENT_EXIT:
#endif
#ifdef _XBOX
            if (g_pAppManager->GetClientExoApp()->GetInGameGui()->HideSWInGameGui())
#else
            if (g_pAppManager->m_pClientExoApp->GetInGameGui()->HideSWInGameGui(
                    FALSE))
#endif
            {
#ifdef _XBOX
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME);
#else
                g_pAppManager->m_pClientExoApp->SetInputClass(INPUT_CLASS_GAME, TRUE);
#endif
            }
        case GUIEVENT_LEFT_TRIGGER:
        case GUIEVENT_RIGHT_TRIGGER:
            g_pAppManager->m_pClientExoApp->SaveOptions();
            break;
        default:
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006AB000  Xbox 0x000DDC50
void CSWGuiInGameOptions::SetDescription(unsigned long nStrRef)
{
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
    pListBox->AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    pListBox->SetSelectedControl(&m_lblDescription, FALSE);
    BOOL bShowScrollIcon = pListBox->m_nContentHeight + pListBox->m_nPadding >
                              pListBox->m_cItemExtent.m_nHeight &&
                          pListBox->m_lItems.num > 0 &&
                          pListBox->m_bHideScrollIcon == 0;
    m_lblScrollIcon.m_bVisible = bShowScrollIcon;
}
// PC 0x006AB140
void CSWGuiInGameOptions::OnPanelAdded()
{
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
#ifndef _XBOX
    CSWGuiControl* pControl = m_pManager->m_pMouseOverControl;
#endif
#ifndef _XBOX
    if (pControl != NULL && pControl->AsButton() != NULL)
    {
        int nSlot = -1;
        for (int i = 0; i < 8; i++)
        {
            if (pControl == &m_aOptions[i])
            {
                nSlot = i;
                break;
            }
        }
        if (nSlot >= 0 && nSlot < 8)
        {
            SetActiveControl(&m_aOptions[nSlot], FALSE);
        }
    }
#endif
    if (GetActiveControl() == NULL)
    {
        SetActiveControl(&m_aOptions[0], FALSE);
    }
}
// PC 0x006AB1B0  Xbox 0x000DDD90
void CSWGuiInGameOptions::OnQuit(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        g_pAppManager->m_pClientExoApp->SaveOptions();
        CSWGuiMessageBox* pMessageBox =
            g_pAppManager->m_pClientExoApp->GetInGameGui()->m_pMessageBox;
        pMessageBox->SetAllowCancel(TRUE);
        pMessageBox->SetCallback(
            this, (CSWGuiHandler)&CSWGuiInGameOptions::ReallyQuit, NULL);
        pMessageBox->SetMessage(STRREF_CONFIRM_QUIT);
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
}
// PC 0x006AB220  Xbox 0x000DDE00
void CSWGuiInGameOptions::OnEnterSlot(CSWGuiControl* pControl)
{
    int nSlot = -1;
    int i = 0;
    CSWGuiButton* pButton = m_aOptions;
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
#ifdef _XBOX
    } while (i < 7);
    switch (nSlot)
    {
    case 0:
        SetDescription(STRREF_DESC_LOAD_GAME);
        break;
    case 1:
        SetDescription(STRREF_DESC_SAVE_GAME);
        break;
    case 2:
        SetDescription(STRREF_DESC_GAMEPLAY);
        break;
    case 3:
        SetDescription(STRREF_DESC_FEEDBACK);
        break;
    case 4:
        SetDescription(STRREF_DESC_AUTOPAUSE);
        break;
    case 5:
        SetDescription(STRREF_DESC_SOUND);
        break;
    case 6:
        SetDescription(STRREF_DESC_QUIT);
        break;
    }
#else
    } while (i < 8);
    switch (nSlot)
    {
    case 0:
        SetDescription(STRREF_DESC_LOAD_GAME);
        break;
    case 1:
        SetDescription(STRREF_DESC_SAVE_GAME);
        break;
    case 2:
        SetDescription(STRREF_DESC_GAMEPLAY);
        break;
    case 3:
        SetDescription(STRREF_DESC_FEEDBACK);
        break;
    case 4:
        SetDescription(STRREF_DESC_AUTOPAUSE);
        break;
    case 5:
        SetDescription(STRREF_DESC_GRAPHICS);
        break;
    case 6:
        SetDescription(STRREF_DESC_SOUND);
        break;
    case 7:
        SetDescription(STRREF_DESC_QUIT);
        break;
    }
#endif
}
// Dead code: not in the PC executable
void CSWGuiInGameOptions::SetActiveButton(int nOption)
{
    if (nOption >= 0 && nOption < 8)
    {
        SetActiveControl(&m_aOptions[nOption], FALSE);
    }
}
// PC 0x006AB2F0  Xbox 0x000DDEC0
CSWGuiInGameOptions::CSWGuiInGameOptions(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("optionsingame");
#ifdef _XBOX
    InitControl(m_aOptions[0], "BTN_LOADGAME", TRUE);
    InitControl(m_aOptions[1], "BTN_SAVEGAME", TRUE);
    InitControl(m_aOptions[2], "BTN_GAMEPLAY", TRUE);
    InitControl(m_aOptions[3], "BTN_FEEDBACK", TRUE);
    InitControl(m_aOptions[4], "BTN_AUTOPAUSE", TRUE);
    InitControl(m_aOptions[5], "BTN_GRAPHICSSOUND", TRUE);
    InitControl(m_aOptions[6], "BTN_QUIT", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblSelect, "LBL_SELECT", TRUE);
    InitControl(m_lblStart, "LBL_START", TRUE);
    InitControl(m_lblExit, "LBL_EXIT", TRUE);
    InitControl(m_lblScrollIcon, "LBL_RANALOG", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_aOptions[0].AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameOptions::OnLoadGame);
    m_aOptions[1].AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameOptions::OnSaveGame);
    m_aOptions[2].AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameOptions::OnGameplay);
    m_aOptions[3].AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameOptions::OnFeedback);
    m_aOptions[4].AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameOptions::OnAutopause);
    m_aOptions[5].AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameOptions::OnSound);
    m_aOptions[6].AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameOptions::OnQuit);
    for (int i = 0; i < 7; i++)
    {
        m_aOptions[i].AddEvent(
            GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiInGameOptions::OnEnterSlot);
        m_aOptions[i].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
        m_aOptions[i].m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
        m_aOptions[i].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, 1, 0);
    }
    CSWGuiPanel* pPanel = this;
    pPanel->SetActiveControl(&m_aOptions[0], FALSE);
#else
    InitControl(m_aOptions[0], "BTN_LOADGAME", TRUE);
    InitControl(m_aOptions[1], "BTN_SAVEGAME", TRUE);
    InitControl(m_aOptions[2], "BTN_GAMEPLAY", TRUE);
    InitControl(m_aOptions[3], "BTN_FEEDBACK", TRUE);
    InitControl(m_aOptions[4], "BTN_AUTOPAUSE", TRUE);
    InitControl(m_aOptions[5], "BTN_GRAPHICS", TRUE);
    InitControl(m_aOptions[6], "BTN_SOUND", TRUE);
    InitControl(m_aOptions[7], "BTN_QUIT", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lbDescription, "LB_DESC", TRUE);
    m_lbDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
    InitControl(m_btnExit, "BTN_EXIT", TRUE);
    StopLoadFromLayout();
    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);
    m_aOptions[0].AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameOptions::OnLoadGame);
    m_aOptions[1].AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameOptions::OnSaveGame);
    m_aOptions[2].AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameOptions::OnGameplay);
    m_aOptions[3].AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameOptions::OnFeedback);
    m_aOptions[4].AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameOptions::OnAutopause);
#ifndef _XBOX
    m_aOptions[5].AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameOptions::OnGraphics);
#endif
    m_aOptions[6].AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameOptions::OnSound);
    m_aOptions[7].AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiInGameOptions::OnQuit);
    for (int i = 0; i < 8; i++)
    {
        m_aOptions[i].AddEvent(
            GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiInGameOptions::OnEnterSlot);
        m_aOptions[i].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
    }
    CSWGuiButton* pExit = &m_btnExit;
    pExit->m_bFocusable = 0;
    pExit->AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    CSWGuiPanel* pPanel = this;
    pPanel->SetActiveControl(&m_aOptions[0], FALSE);
#endif
}

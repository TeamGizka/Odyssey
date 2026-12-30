///////////////////////////////////////////////////////////////////////////////
//  cpanelload.cpp
//
//  The load game and save game panels.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "vmachinecommands.h"
#include "exoresman.h"
#include "../exosound/exosound.h"
#include "../CommonInclude/Lti/SettingsSerializer.h"
#include "../Aurora/aurora.h"
#include "cguimanager.h"
#include "cpanelingameloop.h"
#include "cguimessagebox.h"
#include "cpanelload.h"
#include "cpanelloadingscreen.h"
#include "cpanelmenu.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cgameoptions.h"
#include "cplayercreature.h"
#include "crebootinfo.h"
#include "cwartlktable.h"

// The most saves the save folder holds.
#define SAVE_MAX_GAMES              4096

// The files a save needs in the save folder.
#define SAVE_FILES_NEEDED           101

// The free room a save needs, and the room the player is told to make.
#define SAVE_FREE_BYTES             (25 * 1024 * 1024)
#define SAVE_FREE_BYTES_WANTED      (50 * 1024 * 1024)

// The save screen stays up at least this long, in milliseconds.
#define SAVE_SCREEN_TIME            3000
#define SAVE_SCREEN_STEPS           17

// The errors of a save file.
#define SAVE_ERROR_NONE             0
#define SAVE_ERROR_NO_IMAGE_FILE    1
#define SAVE_ERROR_WRITE_IMAGE      4

#define STRREF_HELP_LOAD            130086
#define STRREF_HELP_DELETE          130087
#define STRREF_HELP_BACK            130088
#define STRREF_HELP_RETURN          88618
#define STRREF_HELP_MASTER          130255
#define STRREF_HELP_LOAD_SORT       130666
#define STRREF_HELP_LOAD_GAMES      130072
#define STRREF_HELP_SAVE            130124
#define STRREF_HELP_SAVE_SORT       130122
#define STRREF_HELP_SAVE_LIST       130125
#define STRREF_HELP_SAVE_GAMES      130123
#define STRREF_EXIT                 115254
#define STRREF_LOAD_CONFIRM         118
#define STRREF_DELETE_CONFIRM       119
#define STRREF_EMPTY_SLOT           126
#define STRREF_OVERWRITE_CONFIRM    127
#define STRREF_SAVING               4065
#define STRREF_SAVE_DAMAGED         5664
#define STRREF_DISK_FULL            6174
#define STRREF_NO_SAVE_IN_COMBAT    52795
#define STRREF_SAVE_NAME            93204
#define STRREF_SAVES_FULL           111770
#define STRREF_TOO_MANY_FILES       122691
#define STRREF_MASTER_SAVE          130660

extern BOOL disablemipmapsonincomingtextures;
void AurDumpDelayFreedTexture(const char* sName);

// The order the saves are sorted in, by their time.
BOOL g_bTimeCompareAscending = TRUE;

// PC 0x00555C70
unsigned int packFileTime(FILETIME cFileTime)
{
    SYSTEMTIME cSystemTime;
    SYSTEMTIME cLocalTime;
    FileTimeToSystemTime(&cFileTime, &cSystemTime);
    SystemTimeToTzSpecificLocalTime(NULL, &cSystemTime, &cLocalTime);
    unsigned int nTime = cLocalTime.wYear - 22;
    nTime = (nTime << 4) | (cLocalTime.wMonth & 0xF);
    nTime = (nTime << 5) | (cLocalTime.wDay & 0x1F);
    nTime = (nTime << 5) | (cLocalTime.wHour & 0x1F);
    nTime = (nTime << 6) | (cLocalTime.wMinute & 0x3F);
    nTime = (nTime << 6) | (cLocalTime.wSecond & 0x3F);
    return nTime;
}

BOOL RemoveGame(CExoString& sSaveName)
{
    sSaveName.Format("SAVE:%s", sSaveName.CStr());
    return g_pExoResMan->NukeDirectory(sSaveName, TRUE, TRUE) != FALSE;
}

// PC 0x00559630
CPanelLoad::CPanelLoad(CManagerWarriors* pManager)
    : CGuiPanel((CGuiManager*)pManager)
{
    m_nBackPanel = PANEL_MENU;
    m_bInGame = true;
    m_fPictureDelay = 0.5f;
    m_bSortAscending = FALSE;
    m_bJadeMaster = false;

    StartLoadFromLayout("lti_mainload");
    if (!m_pManager->AsWarriorsManager()->IsGameSceneSaved())
    {
        InitControl(m_lblTitle, "TitleLabel", TRUE);
        CManagerWarriors* pGuiManager = m_pManager->AsWarriorsManager();
        CGuiPanel* pPanel = pGuiManager->GetPanel(PANEL_HELP_BAR);
        pPanel->m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
    InitControl(m_lbPlots, "ListboxPlots", TRUE);
    InitControl(m_lbGames, "ListboxGames", TRUE);
    InitControl(m_lblPicture, "LabelPicture", TRUE);

    PFNGUIEVENT pBackHandler;
    CManagerWarriors* pWarriorsManager = m_pManager->AsWarriorsManager();
    if (pWarriorsManager->GetPanel(PANEL_PLAYER_DEATH) != NULL || !m_pManager->AsWarriorsManager()->IsGameSceneSaved())
    {
        pBackHandler = (PFNGUIEVENT)&CPanelLoad::OnBackButton;
    }
    else
    {
        pBackHandler = (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton;
    }
    InitControl(m_btnLoad, "ButtonLoad", TRUE);
    m_btnLoad.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelLoad::OnSelectButton);
    m_btnLoad.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelLoad::OnSelectButton);
    m_btnLoad.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelLoad::OnEnter);
    m_btnLoad.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelLoad::OnExit);
    InitControl(m_btnBack, "ButtonBack", TRUE);
    CManagerWarriors* pGuiManager = g_pAppBase->GetGuiManager();
    if (pGuiManager->IsGameSceneSaved())
    {
        CGuiControl* pBack = &m_btnBack;
        CGuiButton* pButton = pBack->AsButton();
        pButton->m_cText.m_cParams.SetStrRef(STRREF_EXIT);
    }
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this, pBackHandler);
    m_btnBack.AddEvent(GUIEVENT_SELECT, this, pBackHandler);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelLoad::OnEnter);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelLoad::OnExit);
    InitControl(m_btnReverse, "RevButton", TRUE);
    m_btnReverse.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelLoad::OnSortButton);
    m_btnReverse.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelLoad::OnSortButton);
    m_btnReverse.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelLoad::OnEnter);
    m_btnReverse.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelLoad::OnExit);
    InitControl(m_btnDelete, "ButtonDelete", TRUE);
    m_btnDelete.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelLoad::OnDeleteButton);
    m_btnDelete.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelLoad::OnDeleteButton);
    m_btnDelete.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelLoad::OnEnter);
    m_btnDelete.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelLoad::OnExit);
    InitControl(m_btnMaster, "ButtonMaster", TRUE);
    m_btnMaster.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelLoad::OnMasterButton);
    m_btnMaster.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelLoad::OnMasterButton);
    m_btnMaster.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelLoad::OnEnter);
    m_btnMaster.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelLoad::OnExit);
    m_btnMaster.SetEnabledFlag(FALSE);
    m_lbGames.SetClickSelectItems(TRUE);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelLoad::OnListUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelLoad::OnListDown);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, pBackHandler);
    AddEvent(GUIEVENT_BACK, this, pBackHandler);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelLoad::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelLoad::OnPageDown);
    InitControl(m_lblNoGames, "LabelNoGames", TRUE);
    InitControl(m_lblLegend, "Llegend", TRUE);
    InitControl(m_lblMain, "Lmai", TRUE);
    StopLoadFromLayout();

    if (!Kiosk)
    {
        LoadGames(&m_lbGames, 0);
    }
    else
    {
        m_lblPicture.m_cBorder.m_cParams.SetFillImage("kioskload", FALSE);
    }
    if (m_lbGames.GetNumItems() <= 0)
    {
        m_btnDelete.AddEventFade(1.0f, 0.3f, 0.05f, 1.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_btnDelete.SetIgnoreMouse(TRUE);
        m_btnLoad.AddEventFade(1.0f, 0.3f, 0.05f, 1.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_btnLoad.SetIgnoreMouse(TRUE);
        SetActiveControl(&m_btnBack, FALSE);
    }
    else
    {
        SetActiveControl(&m_btnLoad, FALSE);
    }
    m_bPlotMode = false;
    SetPanelMode();
}

// PC 0x00555CE0
void CPanelLoad::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnLoad)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_LOAD);
    }
    else if (pControl == &m_btnDelete)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_DELETE);
    }
    else if (pControl == &m_btnBack)
    {
        if (m_pManager->AsWarriorsManager()->IsGameSceneSaved())
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_RETURN);
        }
        else
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
        }
    }
    else if (pControl == &m_btnMaster)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_MASTER);
    }
    else if (pControl == &m_btnReverse)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_LOAD_SORT);
    }
    else
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_LOAD_GAMES);
    }
}

// PC 0x00555DD0
void CPanelLoad::OnExit(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_LOAD_GAMES);
}

// PC 0x00555DF0
void CPanelLoad::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_lbGames.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
}

// PC 0x00555E10
void CPanelLoad::OnPageDown(CGuiControl* pControl, long nParam)
{
    m_lbGames.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
}

// PC 0x00555E30
void CPanelLoad::OnListUp(CGuiControl* pControl, long nParam)
{
    if (m_pActiveControl != &m_lbGames)
    {
        m_lbGames.HandleInputEvent(GUIEVENT_UP, nParam);
    }
}

// PC 0x00555E50
void CPanelLoad::OnListDown(CGuiControl* pControl, long nParam)
{
    if (m_pActiveControl != &m_lbGames)
    {
        m_lbGames.HandleInputEvent(GUIEVENT_DOWN, nParam);
    }
}

// PC 0x005586A0
void CPanelLoad::OnMasterButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pExoSound->Play2DOneShotCue("gui_button_a", SOUND_CUE_DEFAULT_FLAGS);
        pControl = m_lbGames.GetSelectedControl();
        if (pControl->AsButton() != NULL)
        {
            CGuiFilenameButton* pButton = (CGuiFilenameButton*)pControl;
            m_sSaveName = pButton->m_sSaveName;
            m_sDisplayName = pButton->m_cText.m_cParams.m_sText;
            m_bJadeMaster = true;
            OnLoadGameConfirmation(pControl, nParam);
        }
    }
}

// PC 0x00558770
void CPanelLoad::OnSelectButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pExoSound->Play2DOneShotCue("gui_button_a", SOUND_CUE_DEFAULT_FLAGS);
        if (pControl == &m_btnLoad)
        {
            pControl = m_lbGames.GetSelectedControl();
        }
        if (pControl != NULL && pControl->AsButton() != NULL)
        {
            CGuiFilenameButton* pButton = (CGuiFilenameButton*)pControl;
            m_sSaveName = pButton->m_sSaveName;
            m_sDisplayName = pButton->m_cText.m_cParams.m_sText;
            if (g_pAppBase->IsJadeMasterSave(m_sDisplayName))
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                CPanelConfirmation* pPanel = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                pPanel->SetTextLabel(STRREF_MASTER_SAVE);
                pPanel->HideCancelButton(TRUE);
                pPanel->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelLoad::OnErrorMessageConfirmation);
                pPanel->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelLoad::OnErrorMessageConfirmation);
                return;
            }
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            BOOL bPlaying = pPlayer != NULL && !pPlayer->GetStatus(STATUS_KNOCKED_DOWN) && !pPlayer->GetStatus(STATUS_STUNNED);
            if (g_pAppBase->GetGuiManager()->IsGameSceneSaved() && bPlaying)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                CPanelConfirmation* pPanel = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                g_pExoBase->GetTlkTable()->SetCustomToken(0, pButton->m_cText.m_cParams.m_sText);
                pPanel->SetTextLabel(STRREF_LOAD_CONFIRM);
                pPanel->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelLoad::OnLoadGameConfirmation);
                pPanel->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelLoad::OnLoadGameConfirmation);
                pPanel->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelLoad::OnLoadGameConfirmation);
            }
            else
            {
                OnLoadGameConfirmation(pControl, nParam);
            }
        }
    }
}

// PC 0x005579E0
void CPanelLoad::OnLoadGameConfirmation(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        CExoString sImage;
        sImage.Format("SAVE:%s\\SaveImage", m_sSaveName.CStr());
        sImage = g_pExoBase->GetExoAliasList()->ResolveFileName(sImage, RESTYPE_TGA, FALSE);
        int nError = CPanelSave::ValidateFile(sImage, FALSE);
        if (nError == SAVE_ERROR_NONE)
        {
            nError = CCampaign::CopyToInProgress(m_sSaveName, FALSE);
        }
        if (nError == SAVE_ERROR_NONE)
        {
            g_pAppBase->GetGameOptions()->SaveToDisk();
            g_pExoSound->SetMusicState(0, FALSE, TRUE);
            g_pExoSound->ActivateUpdateThread();
            BOOL bPresent = CPreventGameFromDrawing::m_nReferences == 0;
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
            ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(30);
            ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(0);
            ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel(STRREF_INVALID, TRUE);
            ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenSet(LOADINGSCREEN_SET_END_GAME);
            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN) != NULL)
            {
                UpdateScreen(FALSE, bPresent);
            }
            CRebootInfoLoadGame* pRebootInfo = new CRebootInfoLoadGame;
            pRebootInfo->SetSaveName(m_sSaveName);
            pRebootInfo->m_nBuildType = E3;
            pRebootInfo->SetGamepad(g_pAppBase->m_cXbInput.m_cGUIInput.GetActions()[GUIACTION_GAMEPAD].m_nState);
            bool bJadeMaster = m_bJadeMaster;
            pRebootInfo->m_bJadeMaster = bJadeMaster;
            pRebootInfo->m_nLoadMovie = g_pAppBase->GetCampaign()->GetLoadMovieID();
            pRebootInfo->SetScreenIndex(((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->GetScreenIndex());
            pRebootInfo->SetMovieIndex(((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_nMovieIndex);
            g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
            ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(1);
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_IN_GAME_LOOP);
            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN) != NULL)
            {
                UpdateScreen(FALSE, bPresent);
            }
        }
        else
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
            DisplayErrorMessage(nError, m_sDisplayName);
        }
        g_pExoSound->DeactivateUpdateThread();
    }
}

void CPanelLoad::OnErrorMessageConfirmation(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    }
}

// PC 0x00556D50
void CPanelLoad::DisplayErrorMessage(unsigned long nError, const CExoString& sSaveName)
{
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION) != NULL)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    }
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
    CPanelConfirmation* pPanel = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
    if (pPanel != NULL)
    {
        STR_RES cMessage;
        g_pExoBase->GetTlkTable()->SetCustomToken(0, sSaveName);
        switch (nError)
        {
            case SAVE_ERROR_NO_IMAGE_FILE:
                g_pExoBase->GetTlkTable()->Fetch(STRREF_SAVE_DAMAGED, cMessage, 0, TRUE, TRUE);
                break;
            case 2:
                g_pExoBase->GetTlkTable()->Fetch(STRREF_SAVE_DAMAGED, cMessage, 0, TRUE, TRUE);
                break;
            case 3:
                g_pExoBase->GetTlkTable()->Fetch(STRREF_SAVE_DAMAGED, cMessage, 0, TRUE, TRUE);
                break;
            case SAVE_ERROR_WRITE_IMAGE:
                g_pExoBase->GetTlkTable()->Fetch(STRREF_SAVE_DAMAGED, cMessage, 0, TRUE, TRUE);
                break;
        }
        pPanel->SetTextLabel(cMessage.m_sString);
        pPanel->HideCancelButton(TRUE);
    }
}

// PC 0x00555E70
void CPanelLoad::OnBackButton(CGuiControl* pControl, long nParam)
{
    if ((nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo) && !m_bInGame)
    {
        CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
        CGuiPanel* pPanel = pManager->GetPanel(PANEL_HELP_BAR);
        pPanel->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
        g_pExoSound->Play2DOneShotCue("gui_button_b", SOUND_CUE_DEFAULT_FLAGS);
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOAD);
        if (E3 == BUILDTYPE_KIOSK || E3 == BUILDTYPE_COVERMOUNT)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_MENU, 0);
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_E3_START, 0);
            ((CPanelMenu*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_MENU))->ShowTitleControls(FALSE);
        }
        else
        {
            g_pAppBase->GetGuiManager()->NewPanel((ePanelTypes)m_nBackPanel, 0);
            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_MENU) != NULL)
            {
                g_pAppBase->GetGuiManager()->GetPanel(PANEL_MENU)->SetVisible(TRUE);
                ((CPanelMenu*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_MENU))->ShowMenu(TRUE, 0.0f);
            }
        }
    }
}

// PC 0x00559540
void CPanelLoad::OnDeleteButton(CGuiControl* pControl, long nParam)
{
    if (E3 == BUILDTYPE_E3)
    {
        return;
    }
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (pControl->AsButton() != NULL)
        {
            if (pControl == &m_btnDelete)
            {
                CGuiListBox* pList = m_lbPlots.GetEnabled() ? &m_lbPlots : &m_lbGames;
                pControl = pList->GetSelectedControl();
            }
            if (pControl != NULL)
            {
                CGuiFilenameButton* pButton = (CGuiFilenameButton*)pControl;
                m_sFileName = pButton->m_sFileName;
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                CPanelConfirmation* pPanel = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                g_pExoBase->GetTlkTable()->SetCustomToken(0, pButton->m_cText.m_cParams.m_sText);
                pPanel->SetTextLabel(STRREF_DELETE_CONFIRM);
                pPanel->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelLoad::OnDeleteGameConfirmation);
                pPanel->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelLoad::OnDeleteGameConfirmation);
            }
        }
    }
}

// PC 0x00557D10
void CPanelLoad::SetPanelMode()
{
    m_lbPlots.SetEnabledFlag(m_bPlotMode);
    m_lbGames.SetEnabledFlag(!m_bPlotMode);
    m_lblReserved4908.SetEnabledFlag(m_bPlotMode);
    m_lblReserved4412.SetEnabledFlag(!m_bPlotMode);
    m_lblReserved2924.SetEnabledFlag(!m_bPlotMode);
    m_lblReserved3420.SetEnabledFlag(m_bPlotMode);
    CGuiControl* pList = m_bPlotMode ? &m_lbPlots : &m_lbGames;
    CGuiControl* pSelected = pList->AsListBox()->GetSelectedControl();
    OnEnterButton(pSelected, 0);
    if (m_bPlotMode)
    {
        m_btnDelete.AddEventFade(1.0f, 0.3f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
        if (Kiosk)
        {
            m_lblNoGames.m_bEnabled = FALSE;
        }
        else
        {
            m_lblNoGames.SetEnabledFlag(m_lbPlots.GetNumItems() <= 0);
        }
    }
    else
    {
        if (m_lbGames.GetNumItems() <= 0)
        {
            m_btnDelete.AddEventFade(1.0f, 0.3f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
        }
        if (Kiosk)
        {
            m_lblNoGames.m_bEnabled = FALSE;
        }
        else
        {
            m_lblNoGames.SetEnabledFlag(m_lbGames.GetNumItems() <= 0);
        }
    }
}

void CPanelLoad::OnPlotButton(CGuiControl* pControl, long nParam)
{
    g_pExoSound->Play2DOneShotCue("gui_button_a", SOUND_CUE_DEFAULT_FLAGS);
    m_bPlotMode = !m_bPlotMode;
    SetPanelMode();
}

// PC 0x005589C0
void CPanelLoad::LoadGames(CGuiListBox* pListBox, int nReserved)
{
    if (pListBox != NULL)
    {
        CExoArrayList<CGuiControl*> lSaves;
        CGuiExtent cExtent = pListBox->m_cItemExtent;
        CGuiButton* pProto = (CGuiButton*)pListBox->GetProtoItem();
        CExoString sFileName;
        CExoString sSearch("SAVE:\\*");
        WIN32_FIND_DATA cFindData;
        wchar_t szWideName[MAX_PATH * 2 + 2];
        sSearch = g_pExoBase->GetExoAliasList()->ResolveFileName(sSearch, RESTYPE_INVALID, FALSE);
        HANDLE hFind = FindFirstFile(sSearch.CStr(), &cFindData);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            BOOL bFound = TRUE;
            while (bFound == TRUE)
            {
                if (cFindData.cFileName[0] == '.')
                {
                    bFound = FindNextFile(hFind, &cFindData);
                    continue;
                }
                CGuiFilenameButton* pEntry = new CGuiFilenameButton;
                pEntry->Initialize(cExtent, pProto);
                sFileName = CExoString(cFindData.cFileName);
                int nLength = strlen(cFindData.cFileName);
                pEntry->SetUserData(packFileTime(cFindData.ftCreationTime));
                CGuiText* pText = &pEntry->m_cText;
                if (pText != NULL)
                {
                    CGuiTextParams* pParams = &pEntry->m_cText.m_cParams;
                    if (pParams != NULL)
                    {
                        pParams->SetText(sFileName);
                        if (g_pAppBase->IsJadeMasterSave(sFileName))
                        {
                            pParams->SetColor(Vector(1.0f, 0.0f, 0.0f));
                        }
                    }
                }
                MultiByteToWideChar(CP_UTF8, 0, sFileName.CStr(), nLength, szWideName, MAX_PATH * 2 + 2);
                szWideName[nLength] = 0;
                pEntry->SetFileName(szWideName);
                unsigned int nSlash = sFileName.FindReverse('\\');
                if (nSlash < sFileName.GetLength())
                {
                    sFileName.m_sString[nSlash] = 0;
                }
                pEntry->m_sSaveName = sFileName.CStr();
                if (nSlash < sFileName.GetLength())
                {
                    sFileName.m_sString[nSlash] = '\\';
                }
                cExtent.m_nHeight = 2 * pEntry->m_cBorder.m_cParams.GetBorderDim() + pText->GetIdealHeight(-1);
                pEntry->SetExtent(cExtent);
                pEntry->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelLoad::OnEnterButton);
                pEntry->AddEvent(GUIEVENT_SELECT_UP, this, (PFNGUIEVENT)&CPanelLoad::OnSelectButton);
                lSaves.Add(pEntry);
                bFound = FindNextFile(hFind, &cFindData);
            }
            FindClose(hFind);
        }
        CPanelSave::SortGames(lSaves, FALSE, m_bSortAscending);
        pListBox->AddControls(lSaves, TRUE, FALSE, FALSE, TRUE);
        pListBox->SetSelectedControl(0, FALSE);
    }
}

// PC 0x00556EC0
void CPanelLoad::OnEnterButton(CGuiControl* pControl, long nParam)
{
    if (Kiosk || m_fPictureDelay > 0.0f)
    {
        return;
    }
    if (pControl == NULL)
    {
        m_lblPicture.m_cBorder.m_cParams.SetFillImage("jadelogo", FALSE);
        return;
    }
    CExoString sSaveName = ((CGuiFilenameButton*)pControl->AsButton())->m_sSaveName;
    CExoString sImage;
    sImage.Format("SAVE:%s\\SaveImage", sSaveName.CStr());
    sImage = g_pExoBase->GetExoAliasList()->ResolveFileName(sImage, RESTYPE_TGA, FALSE);
    if (CPanelSave::ValidateFile(sImage, TRUE) == SAVE_ERROR_NONE)
    {
        m_lblPicture.m_cBorder.m_cParams.SetFillImage("", FALSE);
        disablemipmapsonincomingtextures = TRUE;
        AurDumpDelayFreedTexture("SaveImage");
        m_lblPicture.m_cBorder.m_cParams.SetFillImage("SaveImage", FALSE);
        disablemipmapsonincomingtextures = FALSE;
    }
    else
    {
        m_lblPicture.m_cBorder.m_cParams.SetFillImage("jadelogo", FALSE);
    }
}

// PC 0x00558DF0
void CPanelLoad::OnSortButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (pControl->AsButton() != NULL)
        {
            m_bSortAscending = !m_bSortAscending;
            LoadGames(&m_lbGames, 0);
            m_lbGames.SetSelectedControl(0, FALSE);
            if (m_lbGames.GetNumItems() <= 0)
            {
                m_btnDelete.m_cText.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
                m_lblPicture.m_cBorder.m_cParams.SetFillImage("jadelogo", FALSE);
            }
        }
    }
}

void CPanelLoad::LoadGamesFake(CGuiListBox* pListBox)
{
    CExoArrayList<CGuiControl*> lSaves;
    CGuiButton* pProto = (CGuiButton*)pListBox->GetProtoItem();
    CGuiExtent cExtent = pProto->m_cExtent;
    CGuiButton* pEntry = new CGuiButton();
    pEntry->Initialize(cExtent, pProto);
    pEntry->m_cText.m_cParams.SetText("Empty Slot");
    lSaves.Add(pEntry);
    pEntry = new CGuiButton();
    pEntry->Initialize(cExtent, pProto);
    pEntry->m_cText.m_cParams.SetText("Save 3 - 10h 4min 7lev");
    lSaves.Add(pEntry);
    pEntry = new CGuiButton();
    pEntry->Initialize(cExtent, pProto);
    pEntry->m_cText.m_cParams.SetText("Save 2 - 5h 22min 4lev");
    lSaves.Add(pEntry);
    pEntry = new CGuiButton();
    pEntry->Initialize(cExtent, pProto);
    pEntry->m_cText.m_cParams.SetText("Save 1 - 0h 56min 1lev");
    lSaves.Add(pEntry);
    pListBox->AddControls(lSaves, TRUE, FALSE, FALSE, TRUE);
    AurDumpDelayFreedTexture("fakesaveimage");
    m_lblPicture.m_cBorder.m_cParams.SetFillImage("fakesaveimage", FALSE);
}

// PC 0x00557080
void CPanelLoad::Update(float fElapsed)
{
    if (m_fPictureDelay > 0.0f)
    {
        m_fPictureDelay -= fElapsed;
        if (m_fPictureDelay <= 0.0f)
        {
            m_fPictureDelay = 0.0f;
            CGuiControl* pSelected = m_lbGames.GetSelectedControl();
            OnEnterButton(pSelected, 0);
            m_lblPicture.AddEventFade(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblPicture.AddEventFade(0.0f, 1.0f, 0.05f, 0.4f, 0.0f, GUI_EVENT_TYPE_APPEND);
        }
    }
    CGuiPanel::Update(fElapsed);
}

// PC 0x00556020
void CPanelSave::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnSave)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SAVE);
    }
    else if (pControl == &m_btnDelete)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_DELETE);
    }
    else if (pControl == &m_btnReverse)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SAVE_SORT);
    }
    else if (pControl == &m_btnReturn)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_RETURN);
    }
    else if (pControl == &m_lbGames)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SAVE_LIST);
    }
    else
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SAVE_GAMES);
    }
}

// PC 0x005560E0
void CPanelSave::OnExit(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SAVE_GAMES);
}

// PC 0x00556100
void CPanelSave::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_lbGames.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
}

// PC 0x00556120
void CPanelSave::OnPageDown(CGuiControl* pControl, long nParam)
{
    m_lbGames.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
}

// PC 0x00556140
void CPanelSave::OnListUp(CGuiControl* pControl, long nParam)
{
    if (m_pActiveControl != &m_lbGames)
    {
        m_lbGames.HandleInputEvent(GUIEVENT_UP, nParam);
    }
}

// PC 0x00556160
void CPanelSave::OnListDown(CGuiControl* pControl, long nParam)
{
    if (m_pActiveControl != &m_lbGames)
    {
        m_lbGames.HandleInputEvent(GUIEVENT_DOWN, nParam);
    }
}

// PC 0x00556180
void CPanelSave::OnLeft(CGuiControl* pControl, long nParam)
{
    if (nParam == -1)
    {
        if (m_pActiveControl == &m_lbGames)
        {
            SetActiveControl(&m_btnReturn, FALSE);
        }
        else if (m_pActiveControl == &m_btnSave)
        {
            SetActiveControl(&m_lbGames, FALSE);
        }
        else if (m_pActiveControl == &m_btnDelete)
        {
            SetActiveControl(&m_btnSave, FALSE);
        }
        else if (m_pActiveControl == &m_btnReverse)
        {
            SetActiveControl(&m_btnDelete, FALSE);
        }
        else if (m_pActiveControl == &m_btnReturn)
        {
            SetActiveControl(&m_btnReverse, FALSE);
        }
        else
        {
            SetActiveControl(&m_btnReturn, FALSE);
        }
    }
}

// PC 0x00556220
void CPanelSave::OnRight(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        if (m_pActiveControl == &m_lbGames)
        {
            SetActiveControl(&m_btnSave, FALSE);
        }
        else if (m_pActiveControl == &m_btnSave)
        {
            SetActiveControl(&m_btnDelete, FALSE);
        }
        else if (m_pActiveControl == &m_btnDelete)
        {
            SetActiveControl(&m_btnReverse, FALSE);
        }
        else if (m_pActiveControl == &m_btnReverse)
        {
            SetActiveControl(&m_btnReturn, FALSE);
        }
        else if (m_pActiveControl == &m_btnReturn)
        {
            SetActiveControl(&m_lbGames, FALSE);
        }
        else
        {
            SetActiveControl(&m_btnSave, FALSE);
        }
    }
}

// PC 0x00558EA0
CPanelSave::CPanelSave(CManagerWarriors* pManager)
    : CGuiPanel((CGuiManager*)pManager)
{
    CExoArrayList<CExoString> lReserved;
    CExoString sText;

    StartLoadFromLayout("lti_save");
    InitControl(m_lbGames, "ListboxGames", TRUE);
    InitControl(m_lblFeedback, "FeedbackLabel", TRUE);
    m_lblFeedback.m_bEnabled = FALSE;
    InitControl(m_lblPicture, "LabelPicture", TRUE);
    m_lbGames.SetClickSelectItems(TRUE);
    m_lbGames.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelSave::OnEnter);
    m_lbGames.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelSave::OnExit);
    InitControl(m_btnSave, "ButtonSave", TRUE);
    InitControl(m_btnDelete, "ButtonDelete", TRUE);
    InitControl(m_btnReverse, "ButtonRevOrder", TRUE);
    InitControl(m_btnReturn, "ButtonRtnToGame", TRUE);
    if (g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        CGuiControl* pReturn = &m_btnReturn;
        CGuiButton* pButton = pReturn->AsButton();
        pButton->m_cText.m_cParams.SetStrRef(STRREF_EXIT);
    }
    AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelSave::OnEnter);
    m_btnSave.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelSave::OnSelectButton);
    m_btnSave.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelSave::OnSelectButton);
    m_btnSave.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelSave::OnEnter);
    m_btnSave.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelSave::OnExit);
    m_btnDelete.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelSave::OnDeleteButton);
    m_btnDelete.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelSave::OnDeleteButton);
    m_btnDelete.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelSave::OnEnter);
    m_btnDelete.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelSave::OnExit);
    m_btnReverse.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelSave::OnSortButton);
    m_btnReverse.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelSave::OnSortButton);
    m_btnReverse.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelSave::OnEnter);
    m_btnReverse.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelSave::OnExit);
    m_btnReturn.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    m_btnReturn.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    m_btnReturn.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelSave::OnEnter);
    m_btnReturn.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelSave::OnExit);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelSave::OnListUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelSave::OnListDown);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelSave::OnLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelSave::OnRight);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelSave::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelSave::OnPageDown);
    CManagerWarriors* pGuiManager = ((CGuiManager*)pManager)->AsWarriorsManager();
    pGuiManager->GetPanel(PANEL_HELP_BAR)->SetVisible(TRUE);
    InitControl(m_lblLegend, "Llegend", TRUE);
    InitControl(m_lblSave, "Lsav", TRUE);
    StopLoadFromLayout();

    SetActiveControl(&m_lbGames, FALSE);
    BOOL bSortAscending = g_pAppBase->GetGameOptions()->m_bSaveGameSortAscending;
    m_bSortAscending = bSortAscending;
    m_bWarnFull = TRUE;
    if (Kiosk)
    {
        m_lblPicture.m_cBorder.m_cParams.SetFillImage("kiosksave", FALSE);
    }
    else
    {
        LoadGames(&m_lbGames);
    }
    SetActiveControl(&m_btnSave, FALSE);
}

// PC 0x00557120
CPanelSave::~CPanelSave()
{
    g_pAppBase->GetGameOptions()->m_bSaveGameSortAscending = m_bSortAscending;
}

// PC 0x005562F0
void CPanelSave::OnErrorMessageConfirmation(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    }
}

// PC 0x00557240
void CPanelSave::OnSelectButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pExoSound->Play2DOneShotCue("gui_button_a", SOUND_CUE_DEFAULT_FLAGS);
        if (pControl == &m_btnSave)
        {
            pControl = m_lbGames.GetSelectedControl();
            if (pControl == NULL)
            {
                return;
            }
        }
        if (pControl->AsButton() != NULL)
        {
            if (g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL && g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCombatState())
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                CPanelConfirmation* pPanel = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                pPanel->SetTextLabel(STRREF_NO_SAVE_IN_COMBAT);
                pPanel->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelSave::OnErrorMessageConfirmation);
                pPanel->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelSave::OnErrorMessageConfirmation);
                pPanel->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelSave::OnErrorMessageConfirmation);
                pPanel->HideCancelButton(TRUE);
                return;
            }
            CGuiFilenameButton* pButton = (CGuiFilenameButton*)pControl;
            m_sOldSaveName = pButton->m_sSaveName;
            m_sFileName = pButton->m_sFileName;
            CreateNewSaveName();
            unsigned int nStrRef;
            if (m_sOldSaveName.IsEmpty())
            {
                nStrRef = 0;
            }
            else
            {
                g_pExoBase->GetTlkTable()->SetCustomToken(0, pButton->m_cText.m_cParams.m_sText);
                nStrRef = STRREF_OVERWRITE_CONFIRM;
            }
            char szDrive[16];
            ULARGE_INTEGER nFreeBytes;
            SettingsSerializer::GetGameDrive(szDrive);
            GetDiskFreeSpaceEx(szDrive, &nFreeBytes, NULL, NULL);
            CExoString sSearch("SAVE:\\*");
            sSearch = g_pExoBase->GetExoAliasList()->ResolveFileName(sSearch, RESTYPE_INVALID, FALSE);
            WIN32_FIND_DATA cFindData;
            HANDLE hFind = FindFirstFile(sSearch.CStr(), &cFindData);
            int nNumFiles = 0;
            if (hFind != INVALID_HANDLE_VALUE)
            {
                do
                {
                    if (cFindData.cFileName[0] != '.')
                    {
                        nNumFiles++;
                    }
                }
                while (FindNextFile(hFind, &cFindData));
                FindClose(hFind);
            }
            if (nFreeBytes.QuadPart < SAVE_FREE_BYTES)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                int nNeeded = SAVE_FREE_BYTES_WANTED - nFreeBytes.LowPart;
                g_pExoBase->GetTlkTable()->SetCustomToken(0, CExoString(nNeeded));
                CPanelConfirmation* pPanel = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                pPanel->SetTextLabel(STRREF_DISK_FULL);
                pPanel->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelSave::OnDiskFullConfirm);
                pPanel->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelSave::OnDiskFullConfirm);
                return;
            }
            else if (nNumFiles + SAVE_FILES_NEEDED > SAVE_MAX_GAMES)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                g_pExoBase->GetTlkTable()->SetCustomToken(0, CExoString(nNumFiles + SAVE_FILES_NEEDED - SAVE_MAX_GAMES));
                CPanelConfirmation* pPanel = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                pPanel->SetTextLabel(STRREF_TOO_MANY_FILES);
                pPanel->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelSave::OnDiskFullConfirm);
                pPanel->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelSave::OnDiskFullConfirm);
                return;
            }
            else if (nStrRef > 0)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                CPanelConfirmation* pPanel = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                pPanel->SetTextLabel(nStrRef);
                pPanel->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelSave::OnSaveGameConfirmation);
                pPanel->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelSave::OnSaveGameConfirmation);
                pPanel->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelSave::OnSaveGameConfirmation);
            }
            else
            {
                OnSaveGameConfirmation(pControl, 1);
            }
        }
    }
}

// PC 0x00557F10
void CPanelSave::OnDeleteButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (pControl->AsButton() != NULL)
        {
            if (pControl == &m_btnDelete)
            {
                pControl = m_lbGames.GetSelectedControl();
            }
            CGuiFilenameButton* pButton = (CGuiFilenameButton*)pControl;
            m_sOldSaveName = pButton->m_sSaveName;
            m_sFileName = pButton->m_sFileName;
            if (!m_sOldSaveName.IsEmpty())
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                CPanelConfirmation* pPanel = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                g_pExoBase->GetTlkTable()->SetCustomToken(0, pButton->m_cText.m_cParams.m_sText);
                pPanel->SetTextLabel(STRREF_DELETE_CONFIRM);
                pPanel->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelSave::OnDeleteGameConfirmation);
                pPanel->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelSave::OnDeleteGameConfirmation);
                pPanel->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelSave::OnDeleteGameConfirmation);
            }
        }
    }
}

// The panel closes on its own, the handler has nothing left to do.
void CPanelSave::OnDiskFullConfirm(CGuiControl* pControl, long nParam)
{
}

// PC 0x00556320
void CPanelSave::OnSaveGameConfirmation(CGuiControl* pControl, long nParam)
{
    BOOL bPresent = CPreventGameFromDrawing::m_nReferences == 0;
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (g_pExoSound != NULL)
        {
            OutputDebugString("My Pause\n");
            g_pExoSound->Pause(TRUE);
            Sleep(250);
            OutputDebugString("Post Pause\n");
        }
        CCampaign* pCampaign = g_pAppBase->GetCampaign();
        if (!m_sOldSaveName.IsEmpty())
        {
            pCampaign->Delete(m_sFileName);
        }
        g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP)->SetVisible(FALSE);
        g_pAppBase->GetGuiManager()->GetPanel(PANEL_SAVE)->SetVisible(FALSE);
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_IN_GAME_LOOP);
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(20);
        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(0);
        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenIndex(0);
        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel(STRREF_SAVING, FALSE);
        unsigned __int64 nStart = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
        UpdateScreen(FALSE, bPresent);
        pCampaign->Save(m_sNewSaveName, SAVETYPE_NORMAL);
        int nWait = SAVE_SCREEN_TIME - (int)((g_pExoBase->GetExoTimers()->GetHighResolutionTimer() - nStart) / 1000);
        nWait = max(nWait, 0);
        for (int nStep = SAVE_SCREEN_STEPS; nStep > 0; nStep--)
        {
            ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->IncrementStep();
            UpdateScreen(FALSE, bPresent);
            int nSleep = nWait / nStep;
            Sleep(nSleep);
            nWait -= nSleep;
        }
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
        if (g_pExoSound != NULL)
        {
            OutputDebugString("My Resume\n");
            g_pExoSound->Resume();
            Sleep(50);
            OutputDebugString("Post Resume\n");
        }
    }
}

// PC 0x00557680
void CPanelSave::OnDeleteGameConfirmation(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        int nSelected = m_lbGames.GetSelectedItem();
        nSelected = min(nSelected, m_lbGames.GetNumItems() - 2);
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
        g_pAppBase->GetCampaign()->Delete(m_sFileName);
        LoadGames(&m_lbGames);
        m_lbGames.SetSelectedControl(nSelected, FALSE);
        if (m_lbGames.GetNumItems() <= 0)
        {
            m_btnDelete.m_cText.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblPicture.m_cBorder.m_cParams.SetFillImage("jadelogo", FALSE);
        }
    }
}

void CPanelSave::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pExoSound->Play2DOneShotCue("gui_button_b", SOUND_CUE_DEFAULT_FLAGS);
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_SAVE);
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_MENU, 0);
        ((CPanelMenu*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_MENU))->ShowMenu(TRUE, 0.0f);
    }
}

// PC 0x00557750
void CPanelSave::OnSortButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (pControl->AsButton() != NULL)
        {
            int nNumItems = m_lbGames.GetNumItems();
            int nSelected = m_lbGames.GetSelectedItem();
            if (nNumItems != SAVE_MAX_GAMES)
            {
                if (nSelected != 0)
                {
                    nSelected = nNumItems - nSelected;
                }
            }
            else
            {
                nSelected = SAVE_MAX_GAMES - 1 - nSelected;
            }
            m_bSortAscending = !m_bSortAscending;
            LoadGames(&m_lbGames);
            m_lbGames.SetSelectedControl(nSelected, FALSE);
            if (m_lbGames.GetNumItems() <= 0)
            {
                m_btnDelete.m_cText.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
                m_lblPicture.m_cBorder.m_cParams.SetFillImage("jadelogo", FALSE);
            }
        }
    }
}

// PC 0x00557820
void CPanelSave::OnEnterButton(CGuiControl* pControl, long nParam)
{
    if (pControl != NULL)
    {
        CGuiFilenameButton* pButton = (CGuiFilenameButton*)pControl->AsButton();
        CExoString sSaveName = pButton->m_sSaveName;
        if (sSaveName.GetLength() > 0)
        {
            CExoString sImage;
            sImage.Format("SAVE:%s\\SaveImage", sSaveName.CStr());
            sImage = g_pExoBase->GetExoAliasList()->ResolveFileName(sImage, RESTYPE_TGA, FALSE);
            if (ValidateFile(sImage, TRUE) == SAVE_ERROR_NONE)
            {
                m_lblPicture.m_cBorder.m_cParams.SetFillImage("", FALSE);
                disablemipmapsonincomingtextures = TRUE;
                AurDumpDelayFreedTexture("SaveImage");
                m_lblPicture.m_cBorder.m_cParams.SetFillImage("SaveImage", FALSE);
                disablemipmapsonincomingtextures = FALSE;
                return;
            }
        }
        m_lblPicture.m_cBorder.m_cParams.SetFillImage("jadelogo", FALSE);
    }
}

void CPanelSave::LoadGamesFake(CGuiListBox* pListBox)
{
    CExoArrayList<CGuiControl*> lSaves;
    CGuiButton* pProto = (CGuiButton*)pListBox->GetProtoItem();
    CGuiExtent cExtent = pProto->m_cExtent;
    CGuiButton* pEntry = new CGuiButton();
    pEntry->Initialize(cExtent, pProto);
    pEntry->m_cText.m_cParams.SetText("Empty Slot");
    lSaves.Add(pEntry);
    pEntry = new CGuiButton();
    pEntry->Initialize(cExtent, pProto);
    pEntry->m_cText.m_cParams.SetText("Save 3 - 10h 4min 7lev");
    lSaves.Add(pEntry);
    pEntry = new CGuiButton();
    pEntry->Initialize(cExtent, pProto);
    pEntry->m_cText.m_cParams.SetText("Save 2 - 5h 22min 4lev");
    lSaves.Add(pEntry);
    pEntry = new CGuiButton();
    pEntry->Initialize(cExtent, pProto);
    pEntry->m_cText.m_cParams.SetText("Save 1 - 0h 56min 1lev");
    lSaves.Add(pEntry);
    pListBox->AddControls(lSaves, TRUE, FALSE, FALSE, TRUE);
    AurDumpDelayFreedTexture("fakesaveimage");
    m_lblPicture.m_cBorder.m_cParams.SetFillImage("fakesaveimage", FALSE);
}

// PC 0x00556590
void CPanelSave::CreateNewSaveName()
{
    CExoString sSearch;
    int nHighest = 0;
    CExoString sFileName;
    STR_RES cPlayedTime;
    CExoString sSavePrefix;
    CExoString sAutoPrefix;
    CExoString sMasterPrefix;
    WIN32_FIND_DATA cFindData;
    int nLength;
    sSavePrefix = g_pExoBase->GetTlkTable()->GetSimpleString(STRREF_SAVE_NAME, TRUE, 0);
    sAutoPrefix = g_pExoBase->GetTlkTable()->GetSimpleString(STRREF_AUTO_SAVE, TRUE, 0);
    sMasterPrefix = "Msav";
    m_sNewSaveName = sSavePrefix;
    sSearch = CExoString("SAVE:\\*");
    sSearch = g_pExoBase->GetExoAliasList()->ResolveFileName(sSearch, RESTYPE_INVALID, FALSE);
    HANDLE hFind = FindFirstFile(sSearch.CStr(), &cFindData);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (cFindData.cFileName[0] != '.')
            {
                char szFileName[MAX_PATH * 2 + 1];
                char* pName = strrchr(cFindData.cFileName, '\\');
                if (pName != NULL)
                {
                    pName++;
                }
                else
                {
                    pName = cFindData.cFileName;
                }
                strcpy(szFileName, pName);
                sFileName = szFileName;
                nLength = sSavePrefix.GetLength();
                int nFound = sFileName.Find(sSavePrefix);
                if (nFound == -1)
                {
                    nFound = sFileName.Find(sAutoPrefix);
                    nLength = sAutoPrefix.GetLength();
                    if (nFound == -1)
                    {
                        nFound = sFileName.Find(sMasterPrefix);
                        nLength = sMasterPrefix.GetLength();
                    }
                }
                if (nFound >= 0)
                {
                    int nNumber = sFileName.SubString(nFound + nLength, -1).AsINT();
                    if (nNumber > nHighest)
                    {
                        nHighest = nNumber;
                    }
                }
            }
        }
        while (FindNextFile(hFind, &cFindData) == TRUE);
        FindClose(hFind);
    }
    nHighest++;
    m_sNewSaveName = m_sNewSaveName + " " + nHighest;
    unsigned long nHours;
    unsigned long nMinutes;
    unsigned long nSeconds;
    g_pAppBase->GetCampaign()->GetFormattedPlayedTime(&nHours, &nMinutes, &nSeconds);
    g_pExoBase->GetTlkTable()->SetCustomToken(0, CExoString(nHours));
    g_pExoBase->GetTlkTable()->SetCustomToken(1, CExoString(nMinutes));
    g_pExoBase->GetTlkTable()->SetCustomToken(2, CExoString(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetLevel()));
    g_pExoBase->GetTlkTable()->Fetch(STRREF_SAVE_PLAYED_TIME, cPlayedTime, 0, TRUE, TRUE);
    m_sNewSaveName = m_sNewSaveName + " " + cPlayedTime.m_sString;
}

// PC 0x00556B50
int ltiTimeCompare(const void* pFirst, const void* pSecond)
{
    unsigned int nFirst = (*(CGuiControl**)pFirst)->GetUserData();
    unsigned int nSecond = (*(CGuiControl**)pSecond)->GetUserData();
    if (nFirst < nSecond)
    {
        return g_bTimeCompareAscending ? -1 : 1;
    }
    if (nFirst > nSecond)
    {
        return g_bTimeCompareAscending ? 1 : -1;
    }
    return 0;
}

// PC 0x00556B90
int CPanelSave::ValidateFile(const CExoString& sFileName, BOOL bWriteImage)
{
    unsigned char* pData = NULL;
    unsigned long nSize;
    int nError = g_pAppBase->ReadCRCFile(sFileName, &pData, nSize, 0);
    if (nError != SAVE_ERROR_NONE)
    {
        return nError;
    }
    if (bWriteImage)
    {
        CExoString sImage("SCRATCH:SaveImage.tga");
        {
            CExoFile cFile(sImage, RESTYPE_INVALID, CExoFile::ACCESSMODE_WRITE, FALSE, FALSE);
            if (!cFile.FileOpened())
            {
                delete[] pData;
                return SAVE_ERROR_NO_IMAGE_FILE;
            }
            if (cFile.Write(pData, nSize, 1) != nSize)
            {
                delete[] pData;
                return SAVE_ERROR_WRITE_IMAGE;
            }
        }
        CExoKeyTable* pTable;
        CKeyTableEntry* pEntry;
        if (!g_pExoResMan->GetKeyEntry("SaveImage", RESTYPE_TGA, &pTable, &pEntry))
        {
            g_pExoResMan->AddResourceDirectory("SCRATCH:");
        }
    }
    if (pData != NULL)
    {
        delete[] pData;
        pData = NULL;
    }
    return SAVE_ERROR_NONE;
}

// PC 0x005579A0
void CPanelSave::SortGames(CExoArrayList<CGuiControl*>& lSaves, BOOL bSkipFirst, BOOL bAscending)
{
    g_bTimeCompareAscending = bAscending;
    if (bSkipFirst)
    {
        qsort(lSaves.element + 1, lSaves.GetSize() - 1, sizeof(CGuiControl*), ltiTimeCompare);
    }
    else
    {
        qsort(lSaves.element, lSaves.GetSize(), sizeof(CGuiControl*), ltiTimeCompare);
    }
}

// PC 0x00558010
void CPanelSave::LoadGames(CGuiListBox* pListBox)
{
    if (pListBox != NULL)
    {
        CExoString sAuto;
        CExoString sSearch;
        CExoArrayList<CGuiControl*> lSaves;
        CGuiExtent cExtent;
        WIN32_FIND_DATA cFindData;
        char szAuto[MAX_PATH + 1];
        char szFileName[MAX_PATH * 2 + 1];
        wchar_t szWideName[128];
        sAuto = g_pExoBase->GetTlkTable()->GetSimpleString(STRREF_AUTO_SAVE, TRUE, 0);
        strcpy(szAuto, sAuto.CStr());
        sSearch = CExoString("SAVE:\\*");
        sSearch = g_pExoBase->GetExoAliasList()->ResolveFileName(sSearch, RESTYPE_INVALID, FALSE);
        int nNumSaves = 0;
        HANDLE hFind = FindFirstFile(sSearch.CStr(), &cFindData);
        cExtent = m_lbGames.m_cItemExtent;
        CGuiButton* pProto = (CGuiButton*)m_lbGames.GetProtoItem();
        if (hFind != INVALID_HANDLE_VALUE)
        {
            BOOL bFound = TRUE;
            while (bFound == TRUE)
            {
                if (cFindData.cFileName[0] == '.')
                {
                    bFound = FindNextFile(hFind, &cFindData);
                    continue;
                }
                if (strncmp(cFindData.cFileName, szAuto, strlen(szAuto)) == 0)
                {
                    bFound = FindNextFile(hFind, &cFindData);
                    continue;
                }
                nNumSaves++;
                CGuiFilenameButton* pEntry = new CGuiFilenameButton;
                pEntry->Initialize(cExtent, pProto);
                strcpy(szFileName, cFindData.cFileName);
                int nLength = strlen(szFileName);
                pEntry->SetUserData(packFileTime(cFindData.ftCreationTime));
                CGuiText* pText = &pEntry->m_cText;
                if (pText != NULL)
                {
                    CGuiTextParams* pParams = &pEntry->m_cText.m_cParams;
                    if (pParams != NULL)
                    {
                        pParams->SetText(CExoString(szFileName, nLength));
                    }
                }
                MultiByteToWideChar(CP_UTF8, 0, szFileName, strlen(szFileName), szWideName, 128);
                szWideName[strlen(szFileName)] = 0;
                pEntry->SetFileName(szWideName);
                char* pSlash = strrchr(szFileName, '\\');
                if (pSlash != NULL)
                {
                    *pSlash = 0;
                }
                pEntry->m_sSaveName = szFileName;
                if (pSlash != NULL)
                {
                    *pSlash = '\\';
                }
                cExtent.m_nHeight = 2 * pEntry->m_cBorder.m_cParams.GetBorderDim() + pEntry->m_cText.GetIdealHeight(-1);
                pEntry->SetExtent(cExtent);
                pEntry->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelSave::OnSelectButton);
                pEntry->AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelSave::OnSelectButton);
                pEntry->AddEvent(GUIEVENT_X, this, (PFNGUIEVENT)&CPanelSave::OnDeleteButton);
                pEntry->AddEvent(GUIEVENT_Y, this, (PFNGUIEVENT)&CPanelSave::OnSortButton);
                pEntry->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelSave::OnEnterButton);
                pEntry->AddEvent(GUIEVENT_SELECT_UP, this, (PFNGUIEVENT)&CPanelSave::OnSelectButton);
                lSaves.Add(pEntry);
                bFound = FindNextFile(hFind, &cFindData);
            }
            FindClose(hFind);
        }
        if (nNumSaves < SAVE_MAX_GAMES)
        {
            m_lblFeedback.m_bEnabled = FALSE;
            CGuiFilenameButton* pEntry = new CGuiFilenameButton;
            pEntry->Initialize(cExtent, pProto);
            pEntry->m_cText.m_cParams.SetStrRef(STRREF_EMPTY_SLOT);
            cExtent.m_nHeight = pEntry->m_cText.GetIdealHeight(-1) + 2 * pEntry->m_cBorder.m_cParams.GetBorderDim();
            pEntry->SetExtent(cExtent);
            pEntry->AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelSave::OnSelectButton);
            pEntry->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelSave::OnSelectButton);
            pEntry->AddEvent(GUIEVENT_X, this, (PFNGUIEVENT)&CPanelSave::OnDeleteButton);
            pEntry->AddEvent(GUIEVENT_Y, this, (PFNGUIEVENT)&CPanelSave::OnSortButton);
            pEntry->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelSave::OnEnterButton);
            pEntry->AddEvent(GUIEVENT_SELECT_UP, this, (PFNGUIEVENT)&CPanelSave::OnSelectButton);
            lSaves.Insert(pEntry, 0);
        }
        else
        {
            m_lblFeedback.m_bEnabled = FALSE;
            if (m_bWarnFull)
            {
                m_bWarnFull = FALSE;
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                CPanelConfirmation* pPanel = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                pPanel->HideCancelButton(TRUE);
                pPanel->SetTextLabel(STRREF_SAVES_FULL);
            }
        }
        CPanelSave::SortGames(lSaves, nNumSaves < SAVE_MAX_GAMES, m_bSortAscending);
        m_lbGames.AddControls(lSaves, TRUE, FALSE, FALSE, TRUE);
        m_lbGames.SetSelectedControl(0, FALSE);
        CGuiControl* pSelected = m_lbGames.GetSelectedControl();
        OnEnterButton(pSelected, 0);
        if (nNumSaves <= 0)
        {
            m_btnDelete.m_cText.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
            return;
        }
        m_btnDelete.m_cText.m_cEventScheduler.AddEventFade(1.0f, 1.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
}

// PC 0x00559450
void CPanelLoad::OnDeleteGameConfirmation(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
        int nSelected;
        int nLast;
        if (m_lbPlots.GetEnabled())
        {
            nSelected = m_lbPlots.GetSelectedItem();
            nLast = m_lbPlots.GetNumItems();
        }
        else
        {
            nSelected = m_lbGames.GetSelectedItem();
            nLast = m_lbGames.GetNumItems();
        }
        nSelected = min(nSelected, nLast - 2);
        g_pAppBase->GetCampaign()->Delete(m_sFileName);
        LoadGames(&m_lbGames, 0);
        if (m_lbPlots.GetEnabled())
        {
            m_lbPlots.SetSelectedControl(nSelected, FALSE);
        }
        else
        {
            m_lbGames.SetSelectedControl(nSelected, FALSE);
        }
        if (m_lbGames.GetNumItems() <= 0)
        {
            m_btnDelete.AddEventFade(1.0f, 0.3f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblPicture.m_cBorder.m_cParams.SetFillImage("jadelogo", FALSE);
        }
    }
}

const int CPanelSave::MAXSAVESLOTS = 4096;
const int CPanelSave::MAXAUTOSAVESLOTS = 100;

BOOL CPanelSave::GetSaveGameTime(CGuiFilenameButton* pButton, FILETIME& cTime)
{
    FILETIME cAccessTime;
    FILETIME cWriteTime;
    CExoString sFileName;
    sFileName.Format("SAVE:%s", pButton->m_sSaveName.CStr());
    sFileName = g_pExoBase->GetExoAliasList()->ResolveFileName(sFileName, RESTYPE_INVALID, FALSE);
    HANDLE hFile = CreateFileA(sFileName.CStr(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        return FALSE;
    }
    GetFileTime(hFile, &cTime, &cAccessTime, &cWriteTime);
    CloseHandle(hFile);
    return TRUE;
}

short CPanelSave::CompareSaveGames(CGuiFilenameButton* pFirst, CGuiFilenameButton* pSecond)
{
    FILETIME cFirstTime;
    FILETIME cSecondTime;
    if (!GetSaveGameTime(pFirst, cFirstTime))
    {
        return -1;
    }
    if (!GetSaveGameTime(pSecond, cSecondTime))
    {
        return 1;
    }
    return CompareFileTime(&cFirstTime, &cSecondTime);
}

///////////////////////////////////////////////////////////////////////////////
//  cpaneloptions.cpp
//
//  The options panels: the main options list and its pages.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "exoresman.h"
#include "cguimanager.h"
#include "cpaneloptions.h"
#include "cpanelmenu.h"
#include "cpanelingameloop.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "cbehaviourcamera.h"
#include "cpanelloadingscreen.h"
#include "crebootinfo.h"
#include "../minigame/cminigame.h"
#include "cgameoptions.h"
#include "crules.h"
#include "vmachinecommands.h"
#include "../CommonInclude/exotlktable.h"
#include "cguimessagebox.h"
#include "../Aurora/aurora.h"
#include "../exosound/exosound.h"
#include "../CommonInclude/Lti/SettingsSerializer.h"
#include <stdlib.h>
#define STRREF_AUDIO_SETTINGS             132
#define STRREF_VIDEO_SETTINGS             133
#define STRREF_DIFFICULTY                 149
#define STRREF_FEEDBACK                   150
#define STRREF_CONTROL                    151
#define STRREF_QUIT_GAME                  26580
#define STRREF_CREDITS                    15709
#define STRREF_AUDIO_SETTINGS_DESC        129
#define STRREF_VIDEO_SETTINGS_DESC        130
#define STRREF_DIFFICULTY_DESC            152
#define STRREF_FEEDBACK_DESC              153
#define STRREF_CONTROL_DESC               154
#define STRREF_QUIT_GAME_DESC             26593
#define STRREF_CREDITS_DESC               33212
#define STRREF_SOUND_EFFECTS              135
#define STRREF_MUSIC                      136
#define STRREF_MOVIE                      137
#define STRREF_VOICE                      138
#define STRREF_REVERB                     130047
#define STRREF_SOUND_EFFECTS_DESC         139
#define STRREF_MUSIC_DESC                 140
#define STRREF_MOVIE_DESC                 141
#define STRREF_VOICE_DESC                 142
#define STRREF_REVERB_DESC                130051
#define STRREF_LETTERBOX_MOVIES           143
#define STRREF_LETTERBOX_CONVERSATION     144
#define STRREF_BRIGHTNESS                 166
#define STRREF_BRIGHTNESS_DESC            167
#define STRREF_STUDENT                    160
#define STRREF_MASTER                     161
#define STRREF_GRAND_MASTER               162
#define STRREF_JADE_MASTER                130201
#define STRREF_COMBAT_DIFFICULTY          155
#define STRREF_INC_DIFFICULTY             156
#define STRREF_MINIGAME_DIFFICULTY        164
#define STRREF_COMBAT_FEEDBACK            168
#define STRREF_MOVE_DISPLAY               169
#define STRREF_PLOT_NPC                   170
#define STRREF_SUBTITLES                  171
#define STRREF_EXPLORATION_STATS          11566
#define STRREF_VIBRATION                  43038
#define STRREF_SHOW_GORE                  74562
#define STRREF_VIBRATION_DESC             43039
#define STRREF_SUBTITLES_DESC             175
#define STRREF_SHOW_GORE_DESC             74563
#define STRREF_COMBAT_STUDENT_DESC        111492
#define STRREF_COMBAT_MASTER_DESC         111493
#define STRREF_COMBAT_GRAND_MASTER_DESC   111494
#define STRREF_MINIGAME_STUDENT_DESC      111495
#define STRREF_MINIGAME_MASTER_DESC       111496
#define STRREF_MINIGAME_GRAND_MASTER_DESC 111497
#define STRREF_JADE_MASTER_DESC           130202
#define STRREF_CONFIRM_EXIT_MINIGAME      16493
#define STRREF_DIFFICULTY_IN_COMBAT       28046
#define STRREF_DIFFICULTY_IN_MINIGAME     28047
#define STRREF_YES                        35200
#define STRREF_NO                         35201
#define STRREF_CONFIRM_QUIT_GAME          42620
#define STRREF_SUBTITLES_ALL              77529
#define STRREF_SUBTITLES_NO_MOVIES        129153
#define STRREF_SUBTITLES_DIALOG_ONLY      129154
#define STRREF_SUBTITLES_NONE             129155
#define STRREF_SUBTITLES_ALL_DESC         129156
#define STRREF_SUBTITLES_NO_MOVIES_DESC   129157
#define STRREF_SUBTITLES_DIALOG_ONLY_DESC 129158
#define STRREF_SUBTITLES_NONE_DESC        129159
#define STRREF_HELP_BACK                  88618
#define STRREF_QUIT_MINIGAME_DESC         111171
#define STRREF_EXIT                       115254
#define STRREF_HELP_ABORT                 130084
#define STRREF_HELP_MAIN_MENU             130088
#define STRREF_HELP_RESTORE_DEFAULT       130094
#define STRREF_HELP_CANCEL                130095
#define STRREF_HELP_ACCEPT                130114
#define STRREF_HELP_RESET                 130115
#define STRREF_HELP_CHANGE_DIFFICULTY     130116
#define STRREF_HELP_DEFAULT               130117
#define STRREF_HELP_CHANGE_SETTING        130118
#define STRREF_EVADE_BLOCK_BUTTON         130141
#define STRREF_EVADE_BOTH                 130142
#define STRREF_EVADE_DOUBLE_TAP           130144
#define STRREF_INVERT_MOUSE_Y             130147
#define STRREF_MOUSE_SENSITIVITY_X        130148
#define STRREF_MOUSE_SENSITIVITY_Y        130149
#define STRREF_EVADE_METHOD               130150
#define STRREF_CAMERA_DELAY               130151
#define STRREF_INVERT_MOUSE_Y_DESC        130152
#define STRREF_MOUSE_SENSITIVITY_X_DESC   130153
#define STRREF_MOUSE_SENSITIVITY_Y_DESC   130154
#define STRREF_EVADE_METHOD_DESC          130155
#define STRREF_CAMERA_DELAY_DESC          130156
#define STRREF_HELP_CUSTOMIZE_KEYBOARD    130157
#define STRREF_HELP_CUSTOMIZE_CONTROLLER  130158
#define STRREF_CONFIRM_CANCEL             130231
#define STRREF_PLAYING_JADE_MASTER        130282
#define STRREF_JADE_MASTER_NEW_GAME       130285
#define STRREF_JADE_MASTER_COMPLETE_GAME  130286
#define STRREF_CREDITS_DISABLED           130644

const STRREF CPanelOptions::aButtonStrRefOptions[NUM_OPTIONS_BUTTONS] =
{
    STRREF_AUDIO_SETTINGS, STRREF_VIDEO_SETTINGS, STRREF_DIFFICULTY, STRREF_FEEDBACK, STRREF_CONTROL, STRREF_QUIT_GAME, STRREF_CREDITS
};

const STRREF CPanelOptions::aButtonStrRefDescriptions[NUM_OPTIONS_BUTTONS] =
{
    STRREF_AUDIO_SETTINGS_DESC, STRREF_VIDEO_SETTINGS_DESC, STRREF_DIFFICULTY_DESC, STRREF_FEEDBACK_DESC, STRREF_CONTROL_DESC, STRREF_QUIT_GAME_DESC, STRREF_CREDITS_DESC
};

int CPanelOptions::iLastKnownIndex = 0;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00574530
CPanelOptions::CPanelOptions(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    CGuiExtent cExtent;
    CExoArrayList<CGuiControl*> lButtons;

    StartLoadFromLayout("lti_options");
    PFNGUIEVENT pBackHandler;
    if (m_pManager->AsWarriorsManager()->IsGameSceneSaved())
    {
        pBackHandler = (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton;
    }
    else
    {
        pBackHandler = (PFNGUIEVENT)&CPanelOptions::OnBackButton;
    }
    InitControl(m_btnBack, "ButtonBack", TRUE);
    if (g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        CGuiButton* pButton = m_btnBack.AsButton();
        pButton->m_cText.SetStrRef(STRREF_EXIT);
    }
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this, pBackHandler);
    m_btnBack.AddEvent(GUIEVENT_SELECT, this, pBackHandler);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptions::OnControlSelect);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelOptions::OnExit);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelOptions::OnListUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelOptions::OnListDown);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, pBackHandler);

    if (pManager->AsWarriorsManager()->IsGameSceneSaved())
    {
        CManagerWarriors* pWarriorsManager = pManager->AsWarriorsManager();
        CGuiPanel* pPanel = pWarriorsManager->GetPanel(PANEL_HELP_BAR);
        pPanel->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
    else
    {
        CManagerWarriors* pWarriorsManager = pManager->AsWarriorsManager();
        if (pWarriorsManager->GetPanel(PANEL_HELP_BAR) == NULL)
        {
            pManager->AsWarriorsManager()->NewPanel(PANEL_HELP_BAR, 0);
            pWarriorsManager = pManager->AsWarriorsManager();
            pWarriorsManager->GetPanel(PANEL_HELP_BAR)->SetAlpha(0.0f);
        }
    }

    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelOptions::OnBackButton);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CPanelOptions::OnBackButton);
    if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelOptions::OnBackButton);
        InitControl(m_lblTitle, "TitleLabel", TRUE);
    }

    if (E3 != BUILDTYPE_E3)
    {
        InitControl(m_lblDescription, "OptionsDescLabel", TRUE);
        InitControl(m_lbOptions, "OptionsListBox", TRUE);
        m_lbOptions.SetActivateSelection(FALSE);
        InitControl(m_lblLegend, "Llegend", TRUE);
        InitControl(m_lblOptions, "Lopt", TRUE);
    }
    else
    {
        m_pBackground->SetFillImage("ui_mm_optbke3");
    }
    StopLoadFromLayout();

    if (E3 != BUILDTYPE_E3)
    {
        SetActiveControl(&m_lbOptions, FALSE);
        cExtent = m_lbOptions.m_cItemExtent;
        CGuiControl* pProto = m_lbOptions.GetProtoItem();
        unsigned int nButtons = NUM_OPTIONS_BUTTONS_SHOWN;
        lButtons.SetSize(nButtons);

        unsigned int nButton = 0;
        for (int nOption = 0; nButton < nButtons; nOption++)
        {
            if (aButtonStrRefOptions[nOption] == STRREF_QUIT_GAME && !g_pAppBase->GetGuiManager()->IsGameSceneSaved() &&
                g_pAppBase->GetCampaign()->m_pMiniGame == NULL)
            {
                continue;
            }
            if (aButtonStrRefOptions[nOption] == STRREF_CREDITS && (g_pAppBase->GetGuiManager()->IsGameSceneSaved() == TRUE ||
                g_pAppBase->GetCampaign()->m_pMiniGame != NULL))
            {
                continue;
            }

            CGuiButton* pButton = new CGuiButton();
            pButton->Initialize(cExtent, (CGuiButton*)pProto);
            pButton->m_cText.m_cParams.SetStrRef(aButtonStrRefOptions[nOption]);
            cExtent.m_nHeight = 25;
            pButton->SetExtent(cExtent);
            if (Kiosk)
            {
                if (aButtonStrRefOptions[nOption] != STRREF_QUIT_GAME)
                {
                    pButton->AddEventFade(1.0f, 0.3f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
                }
                else
                {
                    pButton->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptions::OnSelectButton);
                }
                pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptions::OnControlSelect);
            }
            else
            {
                pButton->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptions::OnSelectButton);
                pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptions::OnControlSelect);
                pButton->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptions::OnSelectButton);
            }
            pButton->m_cText.SetAlignment((pButton->m_cText.m_cParams.m_nAlignment & CGuiImageParams::ALIGNMENT_HORIZONTAL) | CGuiImageParams::ALIGNMENT_VCENTER);
            lButtons[nButton] = pButton;
            nButton++;
            if (E3 == BUILDTYPE_E3 && aButtonStrRefOptions[nOption] != STRREF_QUIT_GAME)
            {
                pButton->m_cText.m_cParams.SetColor(Vector(0.5f, 0.5f, 0.5f));
            }
        }
        m_lbOptions.AddControls(lButtons, TRUE, FALSE, FALSE, TRUE);
        m_lbOptions.SetSelectedControl(iLastKnownIndex, FALSE);
    }
    CGuiManager::m_MouseInfo.ShowMouseCursor();
}

// PC 0x0056EF00
void CPanelOptions::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS);
        if (g_pAppBase->GetCampaign()->m_pMiniGame == NULL)
        {
            if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_MENU, 0);
                g_pAppBase->GetGuiManager()->GetPanel(PANEL_MENU)->SetVisible(TRUE);
                ((CPanelMenu*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_MENU))->ShowMenu(TRUE, 0.0f);
            }
        }
        else
        {
            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_PAUSED) != NULL)
            {
                g_pAppBase->GetGuiManager()->GetPanel(PANEL_PAUSED)->SetVisible(TRUE);
            }
            CGuiManager::m_MouseInfo.HideMouseCursor();
        }
    }
}

// PC 0x00573240
void CPanelOptions::OnSelectButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (pControl->AsButton() != NULL)
        {
            STRREF nStrRef = ((CGuiButton*)pControl)->m_cText.m_cParams.m_nStrRef;
            BOOL bClosePanel = !g_pAppBase->GetGuiManager()->IsGameSceneSaved();
            switch (nStrRef)
            {
                case STRREF_AUDIO_SETTINGS:
                    if (E3 != BUILDTYPE_E3)
                    {
                        if (bClosePanel)
                        {
                            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS);
                        }
                        g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS_AUDIO, 0);
                    }
                    break;
                case STRREF_VIDEO_SETTINGS:
                    if (E3 != BUILDTYPE_E3)
                    {
                        if (bClosePanel)
                        {
                            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS);
                        }
                        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CUSTOM_VIDEO, 0);
                    }
                    break;
                case STRREF_DIFFICULTY:
                    if (E3 != BUILDTYPE_E3 && !Kiosk)
                    {
                        if (bClosePanel)
                        {
                            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS);
                        }
                        g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS_DIFFICULTY, 0);
                    }
                    break;
                case STRREF_FEEDBACK:
                    if (E3 != BUILDTYPE_E3)
                    {
                        if (bClosePanel)
                        {
                            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS);
                        }
                        g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS_FEEDBACK, 0);
                    }
                    break;
                case STRREF_CONTROL:
                    if (E3 != BUILDTYPE_E3)
                    {
                        if (bClosePanel)
                        {
                            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS);
                        }
                        g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS_CONTROL, 0);
                    }
                    break;
                case STRREF_QUIT_GAME:
                    if (!E3 && !Kiosk)
                    {
                        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                        CPanelConfirmation* pConfirm = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                        EXOASSERT(pConfirm);
                        pConfirm->m_btnYes.m_cText.m_cParams.SetStrRef(STRREF_YES);
                        pConfirm->m_btnNo.m_cText.m_cParams.SetStrRef(STRREF_NO);

                        CMiniGame* pMiniGame = g_pAppBase->GetCampaign()->m_pMiniGame;
                        if (pMiniGame != NULL && pMiniGame->m_bFromMenu)
                        {
                            pConfirm->SetTextLabel(STRREF_CONFIRM_EXIT_MINIGAME);
                        }
                        else
                        {
                            pConfirm->SetTextLabel(STRREF_CONFIRM_QUIT_GAME);
                        }
                        pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptions::OnQuitConfirmation);
                        pConfirm->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelOptions::OnQuitConfirmation);
                        pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptions::OnQuitConfirmation);
                    }
                    else
                    {
                        m_pManager->AsWarriorsManager()->NewPanel(PANEL_E3_QUIT_GAME, 0);
                        CManagerWarriors* pWarriorsManager = m_pManager->AsWarriorsManager();
                        CGuiPanel* pQuitPanel = pWarriorsManager->GetPanel(PANEL_E3_QUIT_GAME);
                        pQuitPanel->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptions::OnQuitConfirmation);
                    }
                    break;

                case STRREF_CREDITS:
                    if (SettingsSerializer::GetSetting("Render", "NoMovies", 0, false, true))
                    {
                        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);

                        CPanelConfirmation* pConfirm = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                        EXOASSERT(pConfirm);
                        pConfirm->SetTextLabel(STRREF_CREDITS_DISABLED);
                        pConfirm->HideCancelButton(TRUE);
                    }
                    else
                    {
                        g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
                        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetMovieName("creditmovie");
                        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_bThreadedMovie = FALSE;
                        g_pAppBase->m_bPlayingMovie = TRUE;
                        UpdateScreen(FALSE, TRUE);
                        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
                        g_pAppBase->m_bPlayingMovie = FALSE;
                    }
                    CGuiManager::m_MouseInfo.ShowMouseCursor();
                    g_pAppBase->m_cXbInput.GetGUIInput(-1);
                    g_pAppBase->m_cXbInput.GetGUIInput(-1);
                    g_pExoSound->Pause(FALSE);
                    break;
            }
        }
    }
}

// PC 0x0056EFE0
void CPanelOptions::OnControlSelect(CGuiControl* pControl, long nParam)
{
    if (nParam > 0 && pControl->AsButton() != NULL)
    {
        if (pControl == &m_btnBack)
        {
            if (m_pManager->AsWarriorsManager()->IsGameSceneSaved())
            {
                m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_HELP_BACK);
            }
            else
            {
                m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_HELP_MAIN_MENU);
            }
            return;
        }

        SetActiveControl(&m_lbOptions, FALSE);
        int nSelected = m_lbOptions.GetSelectedItem();
        if (nSelected + 2 == NUM_OPTIONS_BUTTONS && !g_pAppBase->GetGuiManager()->IsGameSceneSaved())
        {
            if (g_pAppBase->GetCampaign()->m_pMiniGame == NULL)
            {
                m_lblDescription.m_cText.m_cParams.SetStrRef(aButtonStrRefDescriptions[nSelected + 1]);
            }
            else
            {
                m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_QUIT_MINIGAME_DESC);
            }
        }
        else
        {
            m_lblDescription.m_cText.m_cParams.SetStrRef(aButtonStrRefDescriptions[nSelected]);
        }
        iLastKnownIndex = nSelected;
    }
}

// PC 0x00570740
void CPanelOptions::OnListUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_bPassInputToControl = FALSE;
        if (pControl == &m_btnBack)
        {
            if (nParam == 1)
            {
                m_lbOptions.SetSelectedControl(m_lbOptions.GetNumItems() - 1, FALSE);
                SetActiveControl(&m_lbOptions, FALSE);
            }
        }
        else if (m_lbOptions.GetSelectedItem() == 0)
        {
            if (nParam == 1)
            {
                SetActiveControl(&m_btnBack, FALSE);
            }
        }
        else
        {
            m_bPassInputToControl = TRUE;
        }
    }
}

// PC 0x005707C0
void CPanelOptions::OnListDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_bPassInputToControl = FALSE;
        if (pControl == &m_btnBack)
        {
            if (nParam == -1)
            {
                m_lbOptions.SetSelectedControl(0, FALSE);
                SetActiveControl(&m_lbOptions, FALSE);
            }
        }
        else if (m_lbOptions.GetSelectedItem() == m_lbOptions.GetNumItems() - 1)
        {
            if (nParam == -1)
            {
                SetActiveControl(&m_btnBack, FALSE);
            }
        }
        else
        {
            m_bPassInputToControl = TRUE;
        }
    }
}

void CPanelOptions::OnEnter(CGuiControl* pControl, long nParam)
{
}

// PC 0x00570840
CPanelOptions::~CPanelOptions()
{
    g_pAppBase->GetGameOptions()->SaveToDisk();
    if (m_pManager->AsWarriorsManager()->IsGameSceneSaved())
    {
        CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
        CGuiPanel* pPanel = pManager->GetPanel(PANEL_HELP_BAR);
        if (pPanel->m_cEventScheduler.GetNumPendingEvents() == 0)
        {
            pManager = m_pManager->AsWarriorsManager();
            pPanel = pManager->GetPanel(PANEL_HELP_BAR);
        pPanel->m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND); } }
}

void CPanelOptions::OnYButton(CGuiControl* pControl, long nParam)
{
    if (E3)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_E3_QUIT_GAME, 0);
        m_pManager->AsWarriorsManager()->GetPanel(PANEL_E3_QUIT_GAME)->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptions::OnQuitConfirmation);
    }
    else
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pConfirm = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
        EXOASSERT(pConfirm);
        pConfirm->SetTextLabel(STRREF_CONFIRM_QUIT_GAME);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptions::OnQuitConfirmation);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelOptions::OnQuitConfirmation);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptions::OnQuitConfirmation);
    }
}

// PC 0x0056F0E0
void CPanelOptions::OnQuitConfirmation(CGuiControl* pControl, long nParam)
{
    if (SettingsSerializer::GetSetting("Debug", "AutoLoad", 0, false, true))
    {
        CRebootInfo* pRebootInfo = new CRebootInfo(REBOOT_TYPE_AUTO_LOAD);
        g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
    }
    else
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(1);
        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(0);
        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenSet(LOADINGSCREEN_SET_END_GAME);
        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel(STRREF_INVALID, TRUE);
        int nScreenIndex = ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->GetScreenIndex();
        int nMovieIndex = ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_nMovieIndex;
        CRebootInfoEndGame* pRebootInfo = new CRebootInfoEndGame;
        if (g_pAppBase->GetCampaign()->m_pMiniGame != NULL && g_pAppBase->GetCampaign()->m_pMiniGame->m_bFromMenu)
        {
            pRebootInfo->m_bFromMiniGame = TRUE;
        }
        if (g_pAppBase->GetCampaign()->m_pMiniGame != NULL)
        {
            g_pAppBase->GetCampaign()->m_pMiniGame->m_bEndGame = TRUE;
        }
        pRebootInfo->SetScreenIndex(nScreenIndex);
        pRebootInfo->SetMovieIndex(nMovieIndex);
        g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
    }
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_IN_GAME_LOOP);
}

const STRREF CPanelOptionsAudio::aButtonStrRefLabels[NUM_AUDIO_OPTIONS] =
{
    STRREF_SOUND_EFFECTS, STRREF_MUSIC, STRREF_MOVIE, STRREF_VOICE, STRREF_REVERB
};

// PC 0x00575650
CPanelOptionsAudio::CPanelOptionsAudio(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    CExoString sValue;
    CGuiExtent cLabelExtent;
    CGuiExtent cSliderExtent;
    CExoArrayList<CGuiControl*> lLabels;
    CExoArrayList<CGuiControl*> lSliders;

    StartLoadFromLayout("lti_opt_audio");
    InitControl(m_btnAccept, "ButtonAccept", TRUE);
    InitControl(m_btnCancel, "ButtonCancel", TRUE);
    InitControl(m_btnDefault, "ButtonDefault", TRUE);
    InitControl(m_lblArrowLeft, "ArrowLeft", TRUE);
    InitControl(m_lblArrowRight, "ArrowRight", TRUE);
    InitControl(m_lbLabels, "ListBoxLabels", TRUE);
    InitControl(m_lbSliders, "ListBoxSliders", TRUE);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnBackButton);
    m_btnAccept.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnBackButton);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnEnter);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnCancelButton);
    m_btnCancel.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnCancelButton);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnEnter);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnResetSlider);
    m_btnDefault.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnResetSlider);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnEnter);
    m_lblArrowLeft.SetMouseClicks(TRUE);
    m_lblArrowLeft.SetVisible(FALSE);
    m_lblArrowLeft.AddEvent(GUIEVENT_NONE, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnLeft);
    m_lblArrowLeft.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnEnter);
    m_lblArrowRight.SetMouseClicks(TRUE);
    m_lblArrowRight.SetVisible(FALSE);
    m_lblArrowRight.AddEvent(GUIEVENT_NONE, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnRight);
    m_lblArrowRight.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnEnter);
    m_lbLabels.SetActivateSelection(FALSE);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnListUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnListDown);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnRight);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnCancelButton);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnCancelButton);
    InitControl(m_lblTitle, "TitleLabel", TRUE);
    InitControl(m_lblDescription, "LabelDesc", TRUE);
    InitControl(m_lblLegend, "LabelLegend", TRUE);
    StopLoadFromLayout();

    SetActiveControl(&m_lbLabels, FALSE);
    cLabelExtent = m_lbLabels.m_cItemExtent;
    CGuiControl* pLabelProto = m_lbLabels.GetProtoItem();
    cSliderExtent = m_lbSliders.m_cItemExtent;
    CGuiControl* pSliderProto = m_lbSliders.GetProtoItem();
    int nPadding = m_lbSliders.m_nPadding;
    unsigned int nOptions = NUM_AUDIO_OPTIONS;
    lLabels.SetSize(nOptions);
    lSliders.SetSize(nOptions);

    for (unsigned int nIndex = 0; nIndex < nOptions; nIndex++)
    {
        CGuiLabelHilight* pLabel = new CGuiLabelHilight();
        CGuiSlider* pSlider;
        if (aButtonStrRefLabels[nIndex] == STRREF_REVERB)
        {
            pSlider = NULL;
        }
        else
        {
            pSlider = new CGuiSlider();
        }
        pLabel->Initialize(cLabelExtent, (CGuiLabelHilight*)pLabelProto);
        pLabel->m_cText.SetAlignment((pLabel->m_cText.m_cParams.m_nAlignment & CGuiImageParams::ALIGNMENT_HORIZONTAL) | CGuiImageParams::ALIGNMENT_VCENTER);
        if (pSlider != NULL)
        {
            pSlider->Initialize(cSliderExtent, (CGuiSlider*)pSliderProto);
            pSlider->SetMaxValue(100);
            switch (aButtonStrRefLabels[nIndex])
            {
                case STRREF_SOUND_EFFECTS:
                    pSlider->SetCurValue(g_pAppBase->GetGameOptions()->GetSoundFXVolume());
                    break;
                case STRREF_MUSIC:
                    pSlider->SetCurValue(g_pAppBase->GetGameOptions()->GetMusicVolume());
                    break;
                case STRREF_MOVIE:
                    pSlider->SetCurValue(g_pAppBase->GetGameOptions()->GetMovieVolume());
                    break;
                case STRREF_VOICE:
                    pSlider->SetCurValue(g_pAppBase->GetGameOptions()->GetVoiceVolume());
                    break;
            }
            sValue = pSlider->GetCurValue() * 100 / 100;
            g_pExoBase->GetTlkTable()->SetCustomToken(0, sValue);
        }
        else if (aButtonStrRefLabels[nIndex] == STRREF_REVERB)
        {
            CGuiLabel* pToggle = new CGuiLabel();
            CGuiExtent cToggleExtent = pSliderProto->m_cExtent;
            cToggleExtent.m_nTop = cLabelExtent.m_nTop;
            cToggleExtent.m_nHeight = 25;
            pToggle->Initialize(cToggleExtent, CGuiTextParams(),
                                CGuiBorderParams(CResRef(), CResRef(), CResRef(), GUI_BORDER_FILL_MODE_STRETCH, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0));
            pToggle->m_cText.m_cParams.SetStrRef(EnvironmentalFXEnabled ? STRREF_OPTION_ON : STRREF_OPTION_OFF);
            pToggle->m_cText.SetAlignment(CGuiTextParams::ALIGNMENT_CENTER);
            pToggle->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnEnter);
            lSliders[nIndex] = pToggle;
        }
        pLabel->m_cText.m_cParams.SetStrRef(aButtonStrRefLabels[nIndex]);
        cLabelExtent.m_nHeight = 25;
        pLabel->SetExtent(cLabelExtent);
        pLabel->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnEnter);
        lLabels[nIndex] = pLabel;
        if (pSlider != NULL)
        {
            cSliderExtent.m_nHeight = cLabelExtent.m_nHeight - nPadding;
            pSlider->SetExtent(cSliderExtent);
            pSlider->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnEnter);
            pSlider->AddEvent(GUIEVENT_SLIDER_CHANGED, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnScrollVal);
            lSliders[nIndex] = pSlider;
        }
    }
    m_lbLabels.AddControls(lLabels, TRUE, FALSE, FALSE, TRUE);
    m_lbSliders.AddControls(lSliders, TRUE, FALSE, FALSE, TRUE);
    m_lbLabels.SetSelectedControl(0, FALSE);
}

// PC 0x00574BB0
void CPanelOptionsAudio::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->PlayGuiSound(GUI_SOUND_A_BUTTON);
        OnSaveAndExit(pControl, nParam);
    }
}

// PC 0x005736A0
void CPanelOptionsAudio::OnCancelButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        ConfirmSaveChanges();
    }
}

const STRREF CPanelOptionsAudio::aButtonStrRefDescriptions[NUM_AUDIO_OPTIONS] =
{
    STRREF_SOUND_EFFECTS_DESC, STRREF_MUSIC_DESC, STRREF_MOVIE_DESC, STRREF_VOICE_DESC, STRREF_REVERB_DESC
};

// PC 0x0056F2C0
void CPanelOptionsAudio::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnAccept)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_HELP_ACCEPT);
        m_lblArrowLeft.m_bVisible = FALSE;
        m_lblArrowRight.m_bVisible = FALSE;
        m_lbSliders.SetSelectedControl(-1, FALSE);
        } else if (pControl == &m_btnCancel)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_HELP_CANCEL);
        m_lblArrowLeft.m_bVisible = FALSE;
        m_lblArrowRight.m_bVisible = FALSE;
        m_lbSliders.SetSelectedControl(-1, FALSE);
        } else if (pControl == &m_btnDefault)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_HELP_RESET);
        m_lblArrowLeft.m_bVisible = FALSE;
        m_lblArrowRight.m_bVisible = FALSE;
        m_lbSliders.SetSelectedControl(-1, FALSE);
    }
    else
    {
        CGuiListBox* pList;
        if (pControl->AsListBox() != NULL)
        {
            pList = pControl->AsListBox();
        }
        else
        {
            pList = pControl->m_pParent->AsCGuiListBox();
        }
        CGuiListBox* pOther = (pList == &m_lbLabels) ? &m_lbSliders : &m_lbLabels;
        int nSelected = pList->GetSelectedItem();
        pOther->SetSelectedControl(nSelected, FALSE);
        SetActiveControl(&m_lbLabels, FALSE);
        if (pControl->AsLabelHilight() != NULL)
        {
            m_lblDescription.m_cText.m_cParams.SetStrRef(aButtonStrRefDescriptions[nSelected]);
            CGuiExtent cExtent = m_lblArrowLeft.m_cExtent;
            CGuiExtent cSliderExtent = m_lbSliders.GetControl(nSelected)->m_cExtent;
            cSliderExtent.m_nLeft += m_lbSliders.m_cExtent.m_nLeft;
            cSliderExtent.m_nTop += m_lbSliders.m_cExtent.m_nTop;
            cExtent.m_nLeft = cSliderExtent.m_nLeft - cExtent.m_nWidth;
            cExtent.m_nTop = cSliderExtent.m_nTop;
            CGuiLabel* pArrow = &m_lblArrowLeft;
            pArrow->SetExtent(cExtent);
            pArrow->m_bVisible = TRUE;
            cExtent.m_nLeft = cSliderExtent.m_nLeft + cSliderExtent.m_nWidth;
            pArrow = &m_lblArrowRight;
            pArrow->SetExtent(cExtent);
            pArrow->m_bVisible = TRUE;
        }
    }
}

// PC 0x00570990
void CPanelOptionsAudio::OnListUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        if (m_pActiveControl != NULL && m_pActiveControl->AsCGuiListBox() != NULL)
        {
            m_bPassInputToControl = FALSE;
            if (m_lbLabels.GetSelectedItem() == 0)
            {
                if (nParam == 1)
                {
                    SetActiveControl(&m_btnAccept, FALSE);
                }
            }
            else
            {
                m_bPassInputToControl = TRUE;
            }
        }
        else if (nParam == 1)
        {
            m_lbLabels.SetSelectedControl(m_lbLabels.GetNumItems() - 1, TRUE);
            SetActiveControl(&m_lbLabels, FALSE);
        }
    }
}

// PC 0x00570A20
void CPanelOptionsAudio::OnListDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        if (m_pActiveControl != NULL && m_pActiveControl->AsCGuiListBox() != NULL)
        {
            m_bPassInputToControl = FALSE;
            if (m_lbLabels.GetSelectedItem() == m_lbLabels.GetNumItems() - 1)
            {
                if (nParam == -1)
                {
                    SetActiveControl(&m_btnAccept, FALSE);
                }
            }
            else
            {
                m_bPassInputToControl = TRUE;
            }
        }
        else if (nParam == -1)
        {
            m_lbLabels.SetSelectedControl(0, TRUE);
            SetActiveControl(&m_lbLabels, FALSE);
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00570AB0
void CPanelOptionsAudio::AdjustSlider(int nAmount, CGuiControl* pLabelControl, CGuiControl* pSliderControl)
{
    CExoString sValue;
    if (pLabelControl->AsLabelHilight() != NULL && pSliderControl->AsSlider() != NULL)
    {
        CGuiLabelHilight* pLabel = pLabelControl->AsLabelHilight();
        CGuiSlider* pSlider = pSliderControl->AsSlider();
        int nIndex;
        for (nIndex = 0; nIndex < m_lbSliders.GetNumItems(); nIndex++)
        {
            if (m_lbSliders.GetControl(nIndex) == pSliderControl)
            {
                break;
            }
        }
        EXOASSERT(nIndex < m_lbSliders.GetNumItems());
        pSlider->SetCurValue(pSlider->GetCurValue() + nAmount);
        sValue = pSlider->GetCurValue() * 100 / 100;
        g_pExoBase->GetTlkTable()->SetCustomToken(0, sValue);
        pLabel->m_cText.m_cParams.SetStrRef(aButtonStrRefLabels[nIndex]);
        switch (pLabel->m_cText.m_cParams.m_nStrRef)
        {
            case STRREF_SOUND_EFFECTS:
                g_pExoSound->SetSoundFXVolume((float)pSlider->GetCurValue() / 100.0f);
                break;
            case STRREF_MOVIE:
                g_pExoSound->SetSliderVolume((float)pSlider->GetCurValue() / 100.0f);
                break;
            case STRREF_MUSIC:
                g_pExoSound->SetMusicVolume((float)pSlider->GetCurValue() / 100.0f);
                break;
            case STRREF_VOICE:
                g_pExoSound->SetVoiceVolume((float)pSlider->GetCurValue() / 100.0f);
                break;
        }
        g_pExoSound->SetSliderVolume((float)pSlider->GetCurValue() / 100.0f);
        if (pSlider->GetCurValue() * 100 % 5 == 0)
        {
            g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_VOLUME_SLIDERS);
        }
    }
}

// PC 0x00570D20
void CPanelOptionsAudio::OnResetSlider(CGuiControl* pControl, long nParam)
{
    int nDefault = 0;
    for (int nIndex = 0; nIndex < m_lbSliders.GetNumItems(); nIndex++)
    {
        switch (m_lbLabels.GetControl(nIndex)->AsLabelHilight()->m_cText.m_cParams.m_nStrRef)
        {
            case STRREF_SOUND_EFFECTS:
                nDefault = 80;
                break;
            case STRREF_MUSIC:
                nDefault = 80;
                break;
            case STRREF_MOVIE:
                nDefault = 80;
                break;
            case STRREF_VOICE:
                nDefault = 80;
                break;
            case STRREF_REVERB:
                nDefault = 1;
                break;
        }
        if (m_lbSliders.GetControl(nIndex)->AsSlider() != NULL)
        {
            int nCurValue = m_lbSliders.GetControl(nIndex)->AsSlider()->GetCurValue();
            AdjustSlider(nDefault - nCurValue, m_lbLabels.GetControl(nIndex), m_lbSliders.GetControl(nIndex));
        }
        else
        {
            CGuiLabel* pLabel = m_lbSliders.GetControl(nIndex)->AsLabel();
            pLabel->m_cText.m_cParams.SetStrRef(nParam ? STRREF_OPTION_ON : STRREF_OPTION_OFF);
        }
    }
}

// PC 0x00570E20
void CPanelOptionsAudio::OnRight(CGuiControl* pControl, long nParam)
{
    static int nTimeBuffer = 0;
    CGuiControl* pActive = m_pActiveControl;
    if (pActive != NULL && pActive->AsListBox() != NULL)
    {
        if (nParam == 1 || nParam == 3)
        {
            CGuiLabel* pLabel = m_lbLabels.GetSelectedControl()->AsLabel();
            if (pLabel != NULL)
            {
                if (pLabel->m_cText.m_cParams.m_nStrRef == STRREF_REVERB)
                {
                    if (nParam == 1)
                    {
                        CGuiTextParams* pParams = &((CGuiLabel*)m_lbSliders.GetControl(m_lbLabels.GetSelectedItem()))->m_cText.m_cParams;
                        if (pParams->m_nStrRef == STRREF_OPTION_ON)
                        {
                            pParams->SetStrRef(STRREF_OPTION_OFF);
                        }
                        else
                        {
                            pParams->SetStrRef(STRREF_OPTION_ON);
                        }
                    }
                    return;
                }
                if (nParam == 3)
                {
                    if (nTimeBuffer >= 5)
                    {
                        nTimeBuffer = 0;
                    }
                    else
                    {
                        nTimeBuffer++;
                        return;
                    }
                }
                AdjustSlider(1, m_lbLabels.GetSelectedControl(), m_lbSliders.GetControl(m_lbLabels.GetSelectedItem()));
            }
        }
    }
}

// PC 0x00570F20
void CPanelOptionsAudio::OnLeft(CGuiControl* pControl, long nParam)
{
    static int nTimeBuffer = 0;
    CGuiControl* pActive = m_pActiveControl;
    if (pActive != NULL && pActive->AsListBox() != NULL)
    {
        if (nParam < 0)
        {
            nParam = -nParam;
        }
        if (nParam == 1 || nParam == 3)
        {
            CGuiLabel* pLabel = m_lbLabels.GetSelectedControl()->AsLabel();
            if (pLabel != NULL)
            {
                if (pLabel->m_cText.m_cParams.m_nStrRef == STRREF_REVERB)
                {
                    if (nParam == 1)
                    {
                        CGuiTextParams* pParams = &((CGuiLabel*)m_lbSliders.GetControl(m_lbLabels.GetSelectedItem()))->m_cText.m_cParams;
                        if (pParams->m_nStrRef == STRREF_OPTION_ON)
                        {
                            pParams->SetStrRef(STRREF_OPTION_OFF);
                        }
                        else
                        {
                            pParams->SetStrRef(STRREF_OPTION_ON);
                        }
                    }
                    return;
                }
                if (nParam == 3)
                {
                    if (nTimeBuffer >= 5)
                    {
                        nTimeBuffer = 0;
                    }
                    else
                    {
                        nTimeBuffer++;
                        return;
                    }
                }
                AdjustSlider(-1, m_lbLabels.GetSelectedControl(), m_lbSliders.GetControl(m_lbLabels.GetSelectedItem()));
            }
        }
    }
}

// PC 0x0056F440
void CPanelOptionsAudio::OnScrollVal(CGuiControl* pControl, long nParam)
{
    pControl->AsSlider();
    int nValue = nParam * 100 / 100;
    int nSelected = m_lbLabels.GetSelectedItem();
    CGuiLabelHilight* pLabel = m_lbLabels.GetControl(nSelected)->AsLabelHilight();
    g_pExoBase->GetTlkTable()->SetCustomToken(0, nValue);
    pLabel->m_cText.m_cParams.SetStrRef(aButtonStrRefLabels[nSelected]);
    switch (pLabel->m_cText.m_cParams.m_nStrRef)
    {
        case STRREF_SOUND_EFFECTS:
            g_pExoSound->SetSoundFXVolume((float)nParam / 100.0f);
            break;
        case STRREF_MOVIE:
            g_pExoSound->SetSliderVolume((float)nParam / 100.0f);
            break;
        case STRREF_MUSIC:
            g_pExoSound->SetMusicVolume((float)nParam / 100.0f);
            break;
        case STRREF_VOICE:
            g_pExoSound->SetVoiceVolume((float)nParam / 100.0f);
            break;
    }
    g_pExoSound->SetSliderVolume((float)nParam / 100.0f);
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

// PC 0x00571020
void CPanelOptionsAudio::ConfirmSaveChanges()
{
    BOOL bChanged = FALSE;
    for (int nIndex = 0; nIndex < m_lbSliders.GetNumItems(); nIndex++)
    {
        if (bChanged)
        {
            break;
        }
        unsigned int nValue;
        if (m_lbSliders.GetControl(nIndex)->AsLabel() != NULL)
        {
            nValue = m_lbSliders.GetControl(nIndex)->AsLabel()->m_cText.m_cParams.m_nStrRef == STRREF_OPTION_ON;
        }
        else
        {
            nValue = m_lbSliders.GetControl(nIndex)->AsSlider()->GetCurValue();
        }
        switch (m_lbLabels.GetControl(nIndex)->AsLabelHilight()->m_cText.m_cParams.m_nStrRef)
        {
            case STRREF_SOUND_EFFECTS:
                if (g_pAppBase->GetGameOptions()->GetSoundFXVolume() != nValue)
                {
                    bChanged = TRUE;
                }
                break;
            case STRREF_MUSIC:
                if (g_pAppBase->GetGameOptions()->GetMusicVolume() != nValue)
                {
                    bChanged = TRUE;
                }
                break;
            case STRREF_MOVIE:
                if (g_pAppBase->GetGameOptions()->GetMovieVolume() != nValue)
                {
                    bChanged = TRUE;
                }
                break;
            case STRREF_VOICE:
                if (g_pAppBase->GetGameOptions()->GetVoiceVolume() != nValue)
                {
                    bChanged = TRUE;
                }
                break;
            case STRREF_REVERB:
                if ((unsigned int)EnvironmentalFXEnabled != (nValue != 0))
                {
                    bChanged = TRUE;
                }
                break;
        }
    }
    if (bChanged)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pConfirm = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
        EXOASSERT(pConfirm);
        pConfirm->SetTextLabel(STRREF_CONFIRM_CANCEL);
        pConfirm->m_btnYes.m_cText.m_cParams.SetStrRef(STRREF_YES);
        pConfirm->m_btnNo.m_cText.m_cParams.SetStrRef(STRREF_NO);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnExitNoSave);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsAudio::OnExitNoSave);
    }
    else
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS_AUDIO);
        if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
        }
    }
}

// PC 0x005736D0
void CPanelOptionsAudio::OnSaveAndExit(CGuiControl* pControl, long nParam)
{
    WriteOptions();
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS_AUDIO);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
    }
}

const STRREF CPanelOptionsVideo::aButtonStrRefLabels[NUM_VIDEO_OPTIONS] =
{
    STRREF_BRIGHTNESS
};

const STRREF CPanelOptionsVideo::aButtonStrRefDescriptions[NUM_VIDEO_OPTIONS] =
{
    STRREF_BRIGHTNESS_DESC
};

// PC 0x00576C30
CPanelOptionsVideo::CPanelOptionsVideo(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_nScreenScroll = 0;
    CGuiExtent cToggleExtent;
    CGuiExtent cLabelExtent;
    CExoArrayList<CGuiControl*> lToggles;
    CExoArrayList<CGuiControl*> lLabels;

    StartLoadFromLayout("lti_opt_bright");
    InitControl(m_btnAccept, "ButtonAccept", TRUE);
    InitControl(m_btnCancel, "ButtonCancel", TRUE);
    InitControl(m_btnDefault, "ButtonDefault", TRUE);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnSaveAndExit);
    m_btnAccept.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnSaveAndExit);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnControlSelect);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnBackButton);
    m_btnCancel.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnBackButton);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnControlSelect);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnDefault);
    m_btnDefault.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnDefault);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnControlSelect);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnBackButton);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnBackButton);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnRight);
    InitControl(m_lblTitle, "TitleLabel", TRUE);
    InitControl(m_lbToggle, "ListBoxToggle", TRUE);
    InitControl(m_lbLabels, "ListBoxLabels", TRUE);
    InitControl(m_sldBright, "SliderBright", TRUE);
    InitControl(m_lblDescription, "LabelDesc", TRUE);
    InitControl(m_lblLegend, "LabelLegend", TRUE);
    InitControl(m_lblArrowLeft, "ArrowLeft", TRUE);
    InitControl(m_lblArrowRight, "ArrowRight", TRUE);
    m_lblArrowLeft.SetMouseClicks(TRUE);
    m_lblArrowLeft.SetHilightOnOver(TRUE);
    m_lblArrowLeft.AddEvent(GUIEVENT_NONE, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnLeft);
    m_lblArrowRight.SetMouseClicks(TRUE);
    m_lblArrowRight.SetHilightOnOver(TRUE);
    m_lblArrowRight.AddEvent(GUIEVENT_NONE, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnRight);
    AddEvent(GUIEVENT_SLIDER_CHANGED, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnScrollVal);
    m_lbLabels.AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnLeft);
    m_lbLabels.AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnRight);
    m_lbLabels.AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnDown);
    m_lbLabels.AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnDown);

    CExoString sScreen("lScreen");
    m_lScreens.SetSize(NUM_VIDEO_SCREENS);
    for (int nScreen = 0; nScreen < NUM_VIDEO_SCREENS; nScreen++)
    {
        CExoString sName(sScreen);
        sName = sName + (nScreen + 1);
        InitControl(m_lScreens[nScreen], sName, TRUE);
    }
    StopLoadFromLayout();

    SetActiveControl(&m_lbLabels, FALSE);
    cLabelExtent = m_lbLabels.m_cItemExtent;
    CGuiControl* pLabelProto = m_lbLabels.GetProtoItem();
    cToggleExtent = m_lbToggle.m_cItemExtent;
    CGuiControl* pToggleProto = m_lbToggle.GetProtoItem();
    int nPadding = m_lbToggle.m_nPadding;
    lLabels.SetSize(NUM_VIDEO_OPTIONS);
    lToggles.SetSize(NUM_VIDEO_OPTIONS - 1);

    for (unsigned int nIndex = 0; nIndex < NUM_VIDEO_OPTIONS; nIndex++)
    {
        CGuiLabelHilight* pLabel = new CGuiLabelHilight();
        pLabel->Initialize(cLabelExtent, (CGuiLabelHilight*)pLabelProto);
        pLabel->m_cText.m_cParams.SetStrRef(aButtonStrRefLabels[nIndex]);
        cLabelExtent.m_nHeight = 25;
        pLabel->SetExtent(cLabelExtent);
        pLabel->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnSelectButton);
        pLabel->AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnSelectButton);
        pLabel->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnControlSelect);
        m_btnAccept.SetMoveToControl(GUI_NAVIGATE_UP, pLabel);
        m_btnAccept.SetMoveToControl(GUI_NAVIGATE_DOWN, pLabel);
        m_btnCancel.SetMoveToControl(GUI_NAVIGATE_UP, pLabel);
        m_btnCancel.SetMoveToControl(GUI_NAVIGATE_DOWN, pLabel);
        m_btnDefault.SetMoveToControl(GUI_NAVIGATE_UP, pLabel);
        m_btnDefault.SetMoveToControl(GUI_NAVIGATE_DOWN, pLabel);
        pLabel->m_cText.SetAlignment((pLabel->m_cText.m_cParams.m_nAlignment & CGuiImageParams::ALIGNMENT_HORIZONTAL) | CGuiImageParams::ALIGNMENT_VCENTER);
        lLabels[nIndex] = pLabel;
        if (nIndex < (unsigned int)lToggles.num)
        {
            CGuiButtonToggle* pToggle = new CGuiButtonToggle();
            pToggle->Initialize(cToggleExtent, (CGuiButtonToggle*)pToggleProto);
            pToggle->m_bIsSelected = FALSE;
            pToggle->m_cText.m_cParams.SetStrRef(pToggle->m_bIsSelected ? STRREF_OPTION_ON : STRREF_OPTION_OFF);
            cToggleExtent.m_nHeight = cLabelExtent.m_nHeight - nPadding;
            pToggle->SetExtent(cToggleExtent);
            lToggles[nIndex] = pToggle;
        }
    }
    m_lbLabels.AddControls(lLabels, TRUE, FALSE, FALSE, TRUE);
    m_lbToggle.AddControls(lToggles, TRUE, FALSE, FALSE, TRUE);

    CGuiExtent cSliderExtent;
    int nItems = m_lbLabels.GetNumItems();
            for (int nIndex = 0; nIndex < nItems; nIndex++)
    {
        CGuiLabel* pItem = m_lbLabels.GetControl(nIndex)->AsLabel();
        if (pItem != NULL && pItem->m_cText.m_cParams.m_nStrRef == aButtonStrRefLabels[0])
        {
            cSliderExtent = pItem->m_cExtent;
            cSliderExtent.m_nTop += m_lbLabels.m_cExtent.m_nTop;
        }
    }
    cSliderExtent.m_nLeft = cToggleExtent.m_nLeft;
    cSliderExtent.m_nWidth = cToggleExtent.m_nWidth;
    m_sldBright.SetExtent(cSliderExtent);
    m_sldBright.SetMaxValue(100);

    float fGamma = g_pAppBase->GetGameOptions()->m_fGamma;
    float fMax = (float)m_sldBright.GetMaxValue();
    float fValue;
    if (fGamma < 1.0)
    {
        float fPercent = (fGamma - 0.1f) * (1.0f / 0.9f);
        fValue = fPercent * (fMax * 0.5f);
    }
    else
    {
        fValue = fMax * 0.5f + (((fGamma - 1.0f) * 0.5f) * (fMax * 0.5f));
    }
    fValue = fMax - fValue;
    m_sldBright.SetCurValue((int)fValue);
    m_lbLabels.SetSelectedControl(0, FALSE);
    InitScreensSetup();
}

// PC 0x0056F5B0
void CPanelOptionsAudio::OnExitNoSave(CGuiControl* pControl, long nParam)
{
    g_pExoSound->SetVoiceVolume((float)g_pAppBase->GetGameOptions()->GetVoiceVolume() / 100.0f);
    g_pExoSound->SetSoundFXVolume((float)g_pAppBase->GetGameOptions()->GetSoundFXVolume() / 100.0f);
    g_pExoSound->SetMusicVolume((float)g_pAppBase->GetGameOptions()->GetMusicVolume() / 100.0f);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS_AUDIO);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
    }
}

// PC 0x00571210
void CPanelOptionsAudio::WriteOptions()
{
    for (int nIndex = 0; nIndex < m_lbSliders.GetNumItems(); nIndex++)
    {
        unsigned int nValue;
        if (aButtonStrRefLabels[nIndex] == STRREF_REVERB)
        {
            nValue = m_lbSliders.GetControl(nIndex)->AsLabel()->m_cText.m_cParams.m_nStrRef == STRREF_OPTION_ON;
        }
        else
        {
            nValue = m_lbSliders.GetControl(nIndex)->AsSlider()->GetCurValue();
        }
        CGuiLabelHilight* pLabel = m_lbLabels.GetControl(nIndex)->AsLabelHilight();
        switch (pLabel->m_cText.m_cParams.m_nStrRef)
        {
            case STRREF_SOUND_EFFECTS:
                g_pAppBase->GetGameOptions()->m_nSoundFXVolume = nValue;
                break;
            case STRREF_MUSIC:
                g_pAppBase->GetGameOptions()->m_nMusicVolume = nValue;
                break;
            case STRREF_MOVIE:
                g_pAppBase->GetGameOptions()->m_nMovieVolume = nValue;
                break;
            case STRREF_VOICE:
                g_pAppBase->GetGameOptions()->m_nVoiceVolume = nValue;
                break;
            case STRREF_REVERB:
                EnvironmentalFXEnabled = nValue != 0;
                SettingsSerializer::WriteSetting("Sound", "EnviroFX", nValue, false);
                break;
        }
    }
}

// PC 0x00573730
void CPanelOptionsVideo::Draw(float fElapsed)
{
    CGuiPanel::Draw(fElapsed);
    CheckScreenScroll();
}

// PC 0x00571340
void CPanelOptionsVideo::OnDefault(CGuiControl* pControl, long nParam)
{
    OnResetSlider(pControl, nParam);
}

void CPanelOptionsVideo::OnResetSlider(CGuiControl* pControl, long nParam)
{
    float fMax = (float)m_sldBright.GetMaxValue();
    m_sldBright.SetCurValue((int)(fMax * 0.5f));
    AurSetGamma(1.0f);
}
//
//

// PC 0x00571390
void CPanelOptionsVideo::OnScrollVal(CGuiControl* pControl, long nParam)
{
    AdjustSlider(0, &m_sldBright);
}

// PC 0x00573750
void CPanelOptionsVideo::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        ConfirmSaveChanges();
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005713B0
void CPanelOptionsVideo::ConfirmSaveChanges()
{
    float fGamma = g_pAppBase->GetGameOptions()->m_fGamma;
    if (fGamma != AurGetGamma())
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pConfirm = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
        EXOASSERT(pConfirm);
        pConfirm->SetTextLabel(STRREF_CONFIRM_CANCEL);
        pConfirm->m_btnYes.m_cText.m_cParams.SetStrRef(STRREF_YES);
        pConfirm->m_btnNo.m_cText.m_cParams.SetStrRef(STRREF_NO);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnExitNoSave);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsVideo::OnExitNoSave);
    }
    else
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS_VIDEO);
        if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_CUSTOM_VIDEO, 0);
        }
    }
}

// PC 0x00573780
void CPanelOptionsVideo::OnSaveAndExit(CGuiControl* pControl, long nParam)
{
    WriteOptions();
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS_VIDEO);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CUSTOM_VIDEO, 0);
    }
}

// PC 0x0056F6B0
void CPanelOptionsVideo::OnExitNoSave(CGuiControl* pControl, long nParam)
{
    AurSetGamma(g_pAppBase->GetGameOptions()->m_fGamma);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS_VIDEO);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CUSTOM_VIDEO, 0);
    }
}

// PC 0x0056F720
void CPanelOptionsVideo::OnControlSelect(CGuiControl* pControl, long nParam)
{
    if (pControl->AsLabelHilight() != NULL)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(aButtonStrRefDescriptions[m_lbLabels.GetSelectedItem()]);
        SetActiveControl(&m_lbLabels, FALSE);
        } else if (pControl == &m_btnAccept)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_HELP_ACCEPT);
        m_lbLabels.SetSelectedControl(-1, FALSE);
        } else if (pControl == &m_btnCancel)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_HELP_CANCEL);
        m_lbLabels.SetSelectedControl(-1, FALSE);
        } else if (pControl == &m_btnDefault)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_HELP_RESET);
        m_lbLabels.SetSelectedControl(-1, FALSE);
        } else if (pControl->AsSlider() != NULL || pControl == &m_lblArrowLeft || pControl == &m_lblArrowRight)
    {
        m_lblDescription.m_cText.m_cParams.SetStrRef(aButtonStrRefDescriptions[0]);
        m_lbLabels.SetSelectedControl(0, FALSE);
        SetActiveControl(&m_lbLabels, FALSE);
    }
}

// PC 0x0056F810
void CPanelOptionsVideo::AdjustSlider(int nAmount, CGuiSlider* pSlider)
{
    static int nBuffer = 0;
    if (++nBuffer >= 5 && nAmount != 0)
    {
        pSlider->SetCurValue(pSlider->GetCurValue() + nAmount);
        nBuffer = 0;
    }
    AurGetGamma();
    float fValue = (float)m_sldBright.GetMaxValue() - (float)m_sldBright.GetCurValue();
    float fHalf = (float)m_sldBright.GetMaxValue() * 0.5f;
    float fGamma;
    if (fValue < fHalf)
    {
        fGamma = fValue / fHalf * 0.9f + 0.1f;
    }
    else
    {
        fGamma = (fValue - fHalf) / fHalf + (fValue - fHalf) / fHalf + 1.0f;
    }
    AurSetGamma(fGamma);
}

// PC 0x0056F8C0
void CPanelOptionsVideo::OnLeft(CGuiControl* pControl, long nParam)
{
    if (pControl->AsLabelHilight() != NULL || pControl->AsSlider() != NULL ||
        pControl == &m_lblArrowLeft || pControl == &m_lbLabels)
    {
        if (nParam == 1 || nParam == 3 || nParam == -1 || nParam == -3)
        {
            AdjustSlider(-1, &m_sldBright);
        }
    }
}

// PC 0x0056F920
void CPanelOptionsVideo::OnRight(CGuiControl* pControl, long nParam)
{
    if (pControl->AsLabelHilight() != NULL || pControl->AsSlider() != NULL ||
        pControl == &m_lblArrowRight || pControl == &m_lbLabels)
    {
        if (nParam == 1 || nParam == 3 || nParam == -1 || nParam == -3)
        {
            AdjustSlider(1, &m_sldBright);
        }
    }
}

// PC 0x0056F980
void CPanelOptionsVideo::OnDown(CGuiControl* pControl, long nParam)
{
    if (pControl->AsLabelHilight() != NULL || pControl->AsSlider() != NULL ||
        pControl == &m_lbLabels)
    {
        if (nParam == 1 || nParam == -1)
        {
            m_lbLabels.ClearAutoScroll();
            SetActiveControl(&m_btnAccept, FALSE);
        }
    }
}

void CPanelOptionsVideo::OnSelectButton(CGuiControl* pControl, long nParam)
{
}

// PC 0x005714B0
void CPanelOptionsVideo::WriteOptions()
{
    for (int nIndex = 0; nIndex < m_lbToggle.GetNumItems(); nIndex++)
    {
        BOOL bToggled = m_lbToggle.GetControl(nIndex)->AsButtonToggle()->m_bIsSelected;
        switch (m_lbLabels.GetControl(nIndex)->AsLabelHilight()->m_cText.m_cParams.m_nStrRef)
        {
            case STRREF_LETTERBOX_MOVIES:
                g_pAppBase->GetGameOptions()->m_bLetterboxMovies = bToggled;
                break;
            case STRREF_LETTERBOX_CONVERSATION:
                g_pAppBase->GetGameOptions()->m_bLetterboxConversation = bToggled;
                break;
        }
    }
    CGameOptions* pOptions = g_pAppBase->GetGameOptions();
    pOptions->m_fGamma = AurGetGamma();
    float fGamma = g_pAppBase->GetGameOptions()->m_fGamma;
    float fMax = (float)m_sldBright.GetMaxValue();
    float fValue;
    if (fGamma < 1.0)
    {
        float fPercent = (fGamma - 0.1f) * (1.0f / 0.9f);
        fValue = fPercent * (fMax * 0.5f);
    }
    else
    {
        float fPercent = (fGamma - 1.0f) * 0.5f;
        float fHalf = fMax * 0.5f;
        fPercent *= fHalf;
        fValue = fHalf + fPercent;
    }
    SettingsSerializer::WriteSetting("Render", "Brightness", (int)(fMax - fValue), false);
}

// Dead code: not in the PC executable
void CPanelOptionsVideo::OnOkButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_A_BUTTON);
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00571600
void CPanelOptionsVideo::InitScreensSetup()
{
    float fDelay = 2.0f;
    float fNext = 4.0f;
    C2DA* pScreens = g_pRules->Get2DArrays()->Get2DA(TWODA_OPTIONSCREENS);
    EXOASSERT(pScreens);
    CExoString sImage;
    m_nScreenScroll = rand() % pScreens->GetNumRows();
    for (int nScreen = 0; nScreen < NUM_VIDEO_SCREENS; nScreen++)
    {
        pScreens->GetCExoStringEntry(m_nScreenScroll, 1, &sImage);
        m_lScreens[nScreen].m_cBorder.m_cParams.SetFillImage(sImage);
        m_nScreenScroll++;
        m_nScreenScroll %= pScreens->GetNumRows();
        m_lScreens[nScreen].m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 1.0f, fDelay, GUI_EVENT_TYPE_REPLACE);
        fDelay = fNext + 3.0f;
        fNext = fDelay + 1.0f;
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

// PC 0x005717B0
void CPanelOptionsVideo::CheckScreenScroll()
{
    for (int nScreen = 0; nScreen < NUM_VIDEO_SCREENS; nScreen++)
    {
        if (m_lScreens[nScreen].m_cEventScheduler.GetNumPendingEvents() == 0)
        {
            C2DA* pScreens = g_pRules->Get2DArrays()->Get2DA(TWODA_OPTIONSCREENS);
            EXOASSERT(pScreens);
            CExoString sImage;
            m_lScreens[nScreen].m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, 1.0f, 1.0f, GUI_EVENT_TYPE_REPLACE);
            m_lScreens[nScreen].m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 1.0f, 14.0f, GUI_EVENT_TYPE_APPEND);
            pScreens->GetCExoStringEntry(m_nScreenScroll, 1, &sImage);
            m_lScreens[nScreen].m_cBorder.m_cParams.SetFillImage(sImage);
            m_nScreenScroll++;
            m_nScreenScroll = m_nScreenScroll % pScreens->GetNumRows();
        }
    }
}

const STRREF CPanelOptionsDifficulty::aStrRefDifficulty[NUM_DIFFICULTY_SETTINGS] =
{
    STRREF_STUDENT, STRREF_MASTER, STRREF_GRAND_MASTER, STRREF_JADE_MASTER
};

const STRREF CPanelOptionsDifficulty::aButtonStrRefLabels[NUM_DIFFICULTY_OPTIONS] =
{
    STRREF_COMBAT_DIFFICULTY, STRREF_MINIGAME_DIFFICULTY
};

const STRREF CPanelOptionsDifficulty::aButtonStrRefDescriptions[NUM_DIFFICULTY_OPTIONS * NUM_DIFFICULTY_SETTINGS] =
{
    STRREF_COMBAT_STUDENT_DESC, STRREF_COMBAT_MASTER_DESC, STRREF_COMBAT_GRAND_MASTER_DESC, STRREF_JADE_MASTER_DESC,
    STRREF_MINIGAME_STUDENT_DESC, STRREF_MINIGAME_MASTER_DESC, STRREF_MINIGAME_GRAND_MASTER_DESC, STRREF_JADE_MASTER_DESC
};

// PC 0x00574BF0
CPanelOptionsDifficulty::CPanelOptionsDifficulty(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    CGuiExtent cLabelExtent;
    CGuiExtent cSettingExtent;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    m_bDifficultyLocked = FALSE;
    CExoArrayList<CGuiControl*> lLabels;
    CExoArrayList<CGuiControl*> lSettings;

    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnBackButton);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnBackButton);
    AddEvent(GUIEVENT_X, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnX);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnBackButton);
    m_bDebugJadeMaster = FALSE;
    StartLoadFromLayout("lti_opt_diff");
    InitControl(m_btnAccept, "ButtonAccept", TRUE);
    InitControl(m_btnCancel, "ButtonCancel", TRUE);
    InitControl(m_btnDefault, "ButtonDefault", TRUE);
    InitControl(m_lblArrowLeft, "ArrowLeft", TRUE);
    InitControl(m_lblArrowRight, "ArrowRight", TRUE);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnOkButton);
    m_btnAccept.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnOkButton);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnEnter);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnExit);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnBackButton);
    m_btnCancel.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnBackButton);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnEnter);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnExit);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnX);
    m_btnDefault.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnX);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnEnter);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnExit);
    m_lblArrowLeft.SetMouseClicks(TRUE);
    m_lblArrowLeft.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnLeft);
    m_lblArrowLeft.SetVisible(FALSE);
    m_lblArrowRight.SetMouseClicks(TRUE);
    m_lblArrowRight.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnRight);
    m_lblArrowRight.SetVisible(FALSE);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnListUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnListDown);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnRight);
    AddEvent(GUIEVENT_MOUSE_WHEEL, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnMouseWheel);
    CManagerWarriors* pWarriorsManager = pManager->AsWarriorsManager();
    CGuiPanel* pHelpBar = pWarriorsManager->GetPanel(PANEL_HELP_BAR);
    pHelpBar->m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    InitControl(m_lblTitle, "TitleLabel", TRUE);
    InitControl(m_lbLabels, "ListBoxLabels", TRUE);
    InitControl(m_lbDifficulty, "ListBoxDiff", TRUE);
    InitControl(m_lblDescription, "LabelDesc", TRUE);
    InitControl(m_lblLegend, "LabelLegend", TRUE);
    m_lbLabels.SetActivateSelection(FALSE);
    m_lbDifficulty.SetActivateSelection(FALSE);
    if (m_bDifficultyLocked || (g_pAppBase->m_bJadeMasterMode && !m_bDebugJadeMaster))
    {
        m_btnAccept.m_cText.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_btnDefault.m_cText.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
    StopLoadFromLayout();

    cLabelExtent = m_lbLabels.m_cItemExtent;
    CGuiControl* pLabelProto = m_lbLabels.GetProtoItem();
    CGuiControl* pSettingProto = m_lbDifficulty.GetProtoItem();
    cSettingExtent = m_lbDifficulty.m_cItemExtent;
    unsigned int nOptions = NUM_DIFFICULTY_OPTIONS;
    lLabels.SetSize(nOptions);
    lSettings.SetSize(nOptions);
    for (unsigned int nIndex = 0; nIndex < nOptions; nIndex++)
    {
        CGuiLabelHilight* pLabel = new CGuiLabelHilight();
        CGuiLabel* pSetting = new CGuiLabel();
        pLabel->Initialize(cLabelExtent, (CGuiLabelHilight*)pLabelProto);
        pSetting->Initialize(cSettingExtent, (CGuiLabel*)pSettingProto);
        pSetting->SetHilightOnOver(TRUE);
        pSetting->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnEnter);
        int nSetting = 0;
        switch (aButtonStrRefLabels[nIndex])
        {
            case STRREF_COMBAT_DIFFICULTY:
                nSetting = g_pAppBase->GetGameOptions()->GetCombatDifficulty();
                break;
            case STRREF_INC_DIFFICULTY:
                nSetting = g_pAppBase->GetGameOptions()->m_nIncDifficulty;
                break;
            case STRREF_MINIGAME_DIFFICULTY:
                nSetting = g_pAppBase->GetGameOptions()->m_nMinigameDifficulty;
                if (nSetting > 2)
                {
                    nSetting = 2;
                }
                break;
        }
        if (aButtonStrRefLabels[nIndex] == STRREF_COMBAT_DIFFICULTY)
        {
            if (!m_bDebugJadeMaster)
            {
                if ((nSetting == GAME_DIFFICULTY_JADEMASTER && !g_pAppBase->m_bJadeMasterMode) || (nSetting != GAME_DIFFICULTY_JADEMASTER && g_pAppBase->m_bJadeMasterMode))
                {
                    pSetting->m_cText.m_cParams.m_fAlpha = 0.3f;
                }
            }
        }
        else if (nSetting == GAME_DIFFICULTY_JADEMASTER)
        {
            nSetting = 2;
        }
        pSetting->m_cText.m_cParams.SetStrRef(aStrRefDifficulty[nSetting]);
        pSetting->SetUserData(nSetting);
        pLabel->m_cText.m_cParams.SetStrRef(aButtonStrRefLabels[nIndex]);
        cLabelExtent.m_nHeight = 25;
        cSettingExtent.m_nHeight = 25;
        pLabel->SetExtent(cLabelExtent);
        pSetting->SetExtent(cSettingExtent);
        pLabel->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnEnter);
        pLabel->m_cText.m_cParams.SetAlignment((pLabel->m_cText.m_cParams.m_nAlignment & CGuiImageParams::ALIGNMENT_HORIZONTAL) | CGuiImageParams::ALIGNMENT_VCENTER);
        pSetting->m_cText.SetAlignment((pSetting->m_cText.m_cParams.m_nAlignment & CGuiImageParams::ALIGNMENT_HORIZONTAL) | CGuiImageParams::ALIGNMENT_VCENTER);
        lLabels[nIndex] = pLabel;
        lSettings[nIndex] = pSetting;
    }
    m_lbLabels.AddControls(lLabels, TRUE, FALSE, FALSE, TRUE);
    m_lbDifficulty.AddControls(lSettings, TRUE, FALSE, FALSE, TRUE);
    SetActiveControl(&m_lbLabels, FALSE);
    m_lbLabels.SetSelectedControl(0, FALSE);
}

// PC 0x005719C0
void CPanelOptionsDifficulty::AdjustSlider(int nAmount, CGuiControl* pControl)
{
    int nIndex = -1;
    if (pControl->AsLabelHilight() != NULL)
    {
        CGuiLabelHilight* pLabel = pControl->AsLabelHilight();
        STRREF nStrRef = pLabel->m_cText.m_cParams.m_nStrRef;
        int nItems = m_lbLabels.GetNumItems();
        for (int nItem = 0; nItem < nItems; nItem++)
        {
            if (m_lbLabels.GetControl(nItem) == pLabel)
            {
                nIndex = nItem;
                break;
            }
        }
        CGuiLabel* pSetting = (CGuiLabel*)m_lbDifficulty.GetControl(nIndex);
        if (pSetting != NULL)
        {
            int nSettings = 4;
            if (nStrRef != STRREF_COMBAT_DIFFICULTY)
            {
                nSettings = 3;
            }
            int nSetting = (pSetting->GetUserData() + nSettings + nAmount) % nSettings;
            m_lblDescription.m_cText.m_cParams.SetStrRef(aButtonStrRefDescriptions[nIndex * 4 + nSetting]);
            pSetting->m_cText.m_cParams.SetStrRef(aStrRefDifficulty[nSetting]);
            pSetting->SetUserData(nSetting);
            if (nStrRef == STRREF_COMBAT_DIFFICULTY)
            {
                if (nSetting == GAME_DIFFICULTY_JADEMASTER)
                {
                    if (m_bDebugJadeMaster)
                    {
                        pSetting->m_cText.m_cParams.m_fAlpha = 1.0f;
                    }
                    else
                    {
                        pSetting->m_cText.m_cParams.m_fAlpha = 0.3f;
                        if (m_btnAccept.m_cText.m_cParams.m_fAlpha > 0.3f)
                        {
                            m_btnAccept.m_cText.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
                        }
                    }
                    if (m_bDebugJadeMaster)
                    {
                        m_lblDescription.m_cText.m_cParams.SetText("Ability to change in and out of Jade Master difficulty is currently enabled for debugging purposes.");
                    }
                    else if (g_pAppBase->m_bJadeMasterMode)
                    {
                        m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_JADE_MASTER_ACTIVE);
                    }
                    else if (g_pAppBase->m_bJadeMasterSaveExists)
                    {
                        m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_JADE_MASTER_SAVED);
                    }
                    else
                    {
                        m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_JADE_MASTER_LOCKED);
                    }
                }
                else if (!g_pAppBase->m_bJadeMasterMode || m_bDebugJadeMaster)
                {
                    pSetting->m_cText.m_cParams.m_fAlpha = 1.0f;
                    if (m_btnAccept.m_cText.m_cParams.m_fAlpha < 1.0f)
                    {
                        m_btnAccept.m_cText.m_cEventScheduler.AddEventFade(0.3f, 1.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
                    }
                }
                else
                {
                    pSetting->m_cText.m_cParams.m_fAlpha = 0.3f;
                    if (m_btnAccept.m_cText.m_cParams.m_fAlpha > 0.3f)
                    {
                        m_btnAccept.m_cText.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
                        m_btnDefault.m_cText.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
                    }
                }
            }
        }
    }
}

// PC 0x005737E0
void CPanelOptionsDifficulty::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        ConfirmSaveChanges();
    }
}

// PC 0x0056F9E0
void CPanelOptionsDifficulty::OnExitNoSave(CGuiControl* pControl, long nParam)
{
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS_DIFFICULTY);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
    }
    CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
    CGuiPanel* pHelpBar = pManager->GetPanel(PANEL_HELP_BAR);
    pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
}

// PC 0x00573810
void CPanelOptionsDifficulty::OnSaveAndExit(CGuiControl* pControl, long nParam)
{
    WriteOptions();
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS_DIFFICULTY);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
    }
    CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
    CGuiPanel* pHelpBar = pManager->GetPanel(PANEL_HELP_BAR);
    pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
}

// PC 0x00573890
void CPanelOptionsDifficulty::OnOkButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (!g_pAppBase->m_bJadeMasterMode || m_bDebugJadeMaster)
        {
            if (m_btnAccept.m_cText.m_cParams.m_fAlpha < 1.0f)
            {
                if (g_pAppBase->m_bJadeMasterSaveExists)
                {
                    ShowMessage(STRREF_JADE_MASTER_NEW_GAME);
                }
                else
                {
                    ShowMessage(STRREF_JADE_MASTER_COMPLETE_GAME);
                }
            }
            else if (m_bDifficultyLocked)
            {
                if (g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCombatState())
                {
                    ShowMessage(STRREF_DIFFICULTY_IN_COMBAT);
                }
                else
                {
                    ShowMessage(STRREF_DIFFICULTY_IN_MINIGAME);
                }
            }
            else
            {
                OnSaveAndExit(pControl, nParam);
            }
        }
        else
        {
            ShowMessage(STRREF_JADE_MASTER_ACTIVE);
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00571CB0
void CPanelOptionsDifficulty::ConfirmSaveChanges()
{
    BOOL bChanged = FALSE;
    for (int nIndex = 0; nIndex < m_lbDifficulty.GetNumItems(); nIndex++)
    {
        CGuiControl* pControl = m_lbDifficulty.GetControl(nIndex);
        unsigned int nSetting = pControl->GetUserData();
        switch (m_lbLabels.GetControl(nIndex)->AsLabelHilight()->m_cText.m_cParams.m_nStrRef)
        {
            case STRREF_COMBAT_DIFFICULTY:
                if (g_pAppBase->GetGameOptions()->GetCombatDifficulty() != nSetting && (nSetting != GAME_DIFFICULTY_JADEMASTER || m_bDebugJadeMaster))
                {
                    bChanged = TRUE;
                }
                break;
            case STRREF_INC_DIFFICULTY:
                if (g_pAppBase->GetGameOptions()->m_nIncDifficulty != nSetting)
                {
                    bChanged = TRUE;
                }
                break;
            case STRREF_MINIGAME_DIFFICULTY:
                if (g_pAppBase->GetGameOptions()->m_nMinigameDifficulty != nSetting)
                {
                    bChanged = TRUE;
                }
                break;
        }
    }
    if (bChanged)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pConfirm = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
        EXOASSERT(pConfirm);
        pConfirm->SetTextLabel(STRREF_CONFIRM_CANCEL);
        pConfirm->m_btnYes.m_cText.m_cParams.SetStrRef(STRREF_YES);
        pConfirm->m_btnNo.m_cText.m_cParams.SetStrRef(STRREF_NO);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnExitNoSave);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsDifficulty::OnExitNoSave);
    }
    else
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS_DIFFICULTY);
        if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
        }
        CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
    CGuiPanel* pHelpBar = pManager->GetPanel(PANEL_HELP_BAR);
        pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
}

// PC 0x00571E70
void CPanelOptionsDifficulty::OnLeft(CGuiControl* pControl, long nParam)
{
    if ((nParam == -1 || nParam == (long)&CGuiManager::m_MouseInfo) && m_pActiveControl == &m_lbLabels)
    {
        if (!g_pAppBase->m_bJadeMasterMode || m_bDebugJadeMaster)
        {
            if (m_bDifficultyLocked)
            {
                if (g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCombatState())
                {
                    ShowMessage(STRREF_DIFFICULTY_IN_COMBAT);
                }
                else
                {
                    ShowMessage(STRREF_DIFFICULTY_IN_MINIGAME);
                }
            }
            else
            {
                AdjustSlider(-1, m_lbLabels.GetSelectedControl());
            }
        }
        else
        {
            ShowMessage(STRREF_JADE_MASTER_ACTIVE);
        }
    }
}

// PC 0x00571F10
void CPanelOptionsDifficulty::OnRight(CGuiControl* pControl, long nParam)
{
    if ((nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo) && m_pActiveControl == &m_lbLabels)
    {
        if (!g_pAppBase->m_bJadeMasterMode || m_bDebugJadeMaster)
        {
            if (m_bDifficultyLocked)
            {
                if (g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCombatState())
                {
                    ShowMessage(STRREF_DIFFICULTY_IN_COMBAT);
                }
                else
                {
                    ShowMessage(STRREF_DIFFICULTY_IN_MINIGAME);
                }
            }
            else
            {
                AdjustSlider(1, m_lbLabels.GetSelectedControl());
            }
        }
        else
        {
            ShowMessage(STRREF_JADE_MASTER_ACTIVE);
        }
    }
}

// PC 0x00571FB0
void CPanelOptionsDifficulty::OnMouseWheel(CGuiControl* pControl, long nParam)
{
    if (((CGuiMouseInfo*)nParam)->m_nWheel > 0)
    {
        OnRight(pControl, 1);
    }
    else
    {
        OnLeft(pControl, -1);
    }
}

// PC 0x00571FE0
void CPanelOptionsDifficulty::OnX(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_bDifficultyLocked || (g_pAppBase->m_bJadeMasterMode && !m_bDebugJadeMaster))
        {
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            STRREF nStrRef;
            if (!g_pAppBase->m_bJadeMasterMode || m_bDebugJadeMaster)
            {
                nStrRef = pPlayer->GetCombatState() ? STRREF_DIFFICULTY_IN_COMBAT : STRREF_DIFFICULTY_IN_MINIGAME;
            }
            else
            {
                nStrRef = STRREF_PLAYING_JADE_MASTER;
            }
            ShowMessage(nStrRef);
        }
        else
        {
            CGameOptions cDefaults;
            cDefaults.SetDefaults();
            for (int nIndex = 0; nIndex < m_lbDifficulty.GetNumItems(); nIndex++)
            {
                switch (m_lbLabels.GetControl(nIndex)->AsLabelHilight()->m_cText.m_cParams.m_nStrRef)
                {
                    case STRREF_COMBAT_DIFFICULTY:
                        m_lbDifficulty.GetControl(nIndex)->SetUserData(cDefaults.GetCombatDifficulty());
                        break;
                    case STRREF_MINIGAME_DIFFICULTY:
                        m_lbDifficulty.GetControl(nIndex)->SetUserData(cDefaults.m_nMinigameDifficulty);
                        break;
                }
                AdjustSlider(0, m_lbLabels.GetControl(nIndex));
            }
            int nSelected = m_lbLabels.GetSelectedItem();
            CGuiLabel* pSetting = (CGuiLabel*)m_lbDifficulty.GetControl(nSelected);
            unsigned int nSetting = pSetting->GetUserData();
            m_lblDescription.m_cText.m_cParams.SetStrRef(aButtonStrRefDescriptions[nSelected * 4 + nSetting]);
            if (nSelected == 0)
            {
                if (nSetting == GAME_DIFFICULTY_JADEMASTER)
                {
                    if (m_bDebugJadeMaster)
                    {
                        pSetting->m_cText.m_cParams.m_fAlpha = 1.0f;
                    }
                    else
                    {
                        pSetting->m_cText.m_cParams.m_fAlpha = 0.3f;
                    }
                    BOOL bSaveExists = g_pAppBase->m_bJadeMasterSaveExists;
                    if (bSaveExists || m_bDebugJadeMaster)
                    {
                        if (m_bDebugJadeMaster)
                        {
                            m_lblDescription.m_cText.m_cParams.SetText("Ability to change in and out of Jade Master difficulty is currently enabled for debugging purposes.");
                        }
                        else if (g_pAppBase->m_bJadeMasterMode)
                        {
                            m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_JADE_MASTER_ACTIVE);
                        }
                        else if (bSaveExists)
                        {
                            m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_JADE_MASTER_SAVED);
                        }
                        else
                        {
                            m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_JADE_MASTER_LOCKED);
                        }
                    }
                }
                else if (!g_pAppBase->m_bJadeMasterMode || m_bDebugJadeMaster)
                {
                    pSetting->m_cText.m_cParams.m_fAlpha = 1.0f;
                }
                else
                {
                    pSetting->m_cText.m_cParams.m_fAlpha = 0.3f;
                }
            }
        }
    }
}

// PC 0x005722B0
void CPanelOptionsDifficulty::OnEnter(CGuiControl* pControl, long nParam)
{
    CGuiListBox* pList = pControl->m_pParent->AsCGuiListBox();
    if (pList != NULL)
    {
        int nSelected = pList->GetSelectedItem();
        CGuiListBox* pOther = &m_lbLabels;
        if (pList == &m_lbLabels)
        {
            pOther = &m_lbDifficulty;
        }
        pOther->SetTopVisible(pList->m_nTopVisibleItem, false);
        pOther->SetSelectedControl(nSelected, FALSE);
        CGuiControl* pSetting = m_lbDifficulty.GetControl(nSelected);
        unsigned int nSetting = pSetting->GetUserData();
        m_lblDescription.m_cText.m_cParams.SetStrRef(aButtonStrRefDescriptions[nSelected * 4 + nSetting]);
        if (nSetting == GAME_DIFFICULTY_JADEMASTER && g_pAppBase->m_bJadeMasterSaveExists)
        {
            if (g_pAppBase->m_bJadeMasterMode)
            {
                m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_JADE_MASTER_ACTIVE);
            }
            else
            {
                m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_JADE_MASTER_SAVED);
            }
        }
        CGuiExtent cExtent = m_lblArrowLeft.m_cExtent;
        CGuiExtent cSettingExtent = pSetting->m_cExtent;
        cSettingExtent.m_nLeft += m_lbDifficulty.m_cExtent.m_nLeft;
        cSettingExtent.m_nTop += m_lbDifficulty.m_cExtent.m_nTop;
        cExtent.m_nTop = cSettingExtent.m_nTop;
        cExtent.m_nLeft = cSettingExtent.m_nLeft - cExtent.m_nWidth;
        m_lblArrowLeft.SetExtent(cExtent);
        m_lblArrowLeft.SetVisible(TRUE);
        cExtent.m_nLeft = cSettingExtent.m_nLeft + cSettingExtent.m_nWidth;
        m_lblArrowRight.SetExtent(cExtent);
        m_lblArrowRight.SetVisible(TRUE);
        SetActiveControl(&m_lbLabels, FALSE);
    }
    else
    {
        m_lblDescription.m_cText.m_cParams.SetText("");
        m_lblArrowLeft.m_bVisible = FALSE;
        m_lblArrowRight.m_bVisible = FALSE;
        m_lbDifficulty.SetSelectedControl(-1, FALSE);
    }
    if (pControl == &m_btnAccept)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ACCEPT);
    }
    else if (pControl == &m_btnDefault)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_RESTORE_DEFAULT);
    }
    else if (pControl == &m_btnCancel)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ABORT);
    }
    else
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_CHANGE_DIFFICULTY);
    }
}

void CPanelOptionsDifficulty::OnExit(CGuiControl* pControl, long nParam)
{
}

// PC 0x005724D0
void CPanelOptionsDifficulty::OnListUp(CGuiControl* pControl, long nParam)
{
    CGuiListBox* pList = pControl->AsListBox();
    if (pList == NULL)
    {
        pList = pControl->m_pParent->AsCGuiListBox();
    }
    if (nParam == 1 || nParam == 3)
    {
        m_bPassInputToControl = FALSE;
        if (pList == NULL)
        {
            if (nParam == 1)
            {
                m_lbLabels.SetSelectedControl(m_lbLabels.GetNumItems() - 1, FALSE);
                SetActiveControl(&m_lbLabels, FALSE);
            }
        }
        else if (m_lbLabels.GetSelectedItem() == 0)
        {
            if (nParam == 1)
            {
                SetActiveControl(&m_btnAccept, FALSE);
            }
        }
        else
        {
            m_bPassInputToControl = TRUE;
        }
    }
}

// PC 0x00572560
void CPanelOptionsDifficulty::OnListDown(CGuiControl* pControl, long nParam)
{
    CGuiListBox* pList = pControl->AsListBox();
    if (pList == NULL)
    {
        pList = pControl->m_pParent->AsCGuiListBox();
    }
    if (nParam == -1 || nParam == -3)
    {
        m_bPassInputToControl = FALSE;
        if (pList == NULL)
        {
            if (nParam == -1)
            {
                m_lbLabels.SetSelectedControl(0, FALSE);
                SetActiveControl(&m_lbLabels, FALSE);
            }
        }
        else if (m_lbLabels.GetSelectedItem() == m_lbLabels.GetNumItems() - 1)
        {
            if (nParam == -1)
            {
                SetActiveControl(&m_btnAccept, FALSE);
            }
        }
        else
        {
            m_bPassInputToControl = TRUE;
        }
    }
}

// PC 0x0056FA60
void CPanelOptionsDifficulty::ShowMessage(STRREF nStrRef)
{
    m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
    CPanelConfirmation* pConfirm = m_pManager->AsWarriorsManager()->GetConfirmation();
    pConfirm->HideCancelButton(TRUE);
    pConfirm->SetTextLabel(nStrRef);
}

// PC 0x005725F0
void CPanelOptionsDifficulty::WriteOptions()
{
    for (int nIndex = 0; nIndex < m_lbDifficulty.GetNumItems(); nIndex++)
    {
        CGuiControl* pControl = m_lbDifficulty.GetControl(nIndex);
        unsigned int nSetting = pControl->GetUserData();
        switch (m_lbLabels.GetControl(nIndex)->AsLabelHilight()->m_cText.m_cParams.m_nStrRef)
        {
            case STRREF_COMBAT_DIFFICULTY:
                if (nSetting != GAME_DIFFICULTY_JADEMASTER || m_bDebugJadeMaster)
                {
                    if (g_pAppBase->GetCampaign() != NULL)
                    {
                        g_pAppBase->GetCampaign()->OnDifficultyChange(nSetting);
                    }
                    g_pAppBase->GetGameOptions()->SetCombatDifficulty(nSetting);
                }
                break;
            case STRREF_INC_DIFFICULTY:
                g_pAppBase->GetGameOptions()->m_nIncDifficulty = nSetting;
                break;
            case STRREF_MINIGAME_DIFFICULTY:
                g_pAppBase->GetGameOptions()->SetMinigameDifficulty(nSetting);
                break;
        }
    }
}

const STRREF CPanelOptionsFeedback::aButtonStrRefLabels[NUM_FEEDBACK_OPTIONS] =
{
    STRREF_VIBRATION, STRREF_SUBTITLES, STRREF_SHOW_GORE
};

const STRREF CPanelOptionsFeedback::aButtonStrRefDescriptions[NUM_FEEDBACK_OPTIONS] =
{
    STRREF_VIBRATION_DESC, STRREF_SUBTITLES_DESC, STRREF_SHOW_GORE_DESC
};

// PC 0x00576200
CPanelOptionsFeedback::CPanelOptionsFeedback(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    CGuiExtent cToggleExtent;
    CGuiExtent cLabelExtent;
    CExoArrayList<CGuiControl*> lToggles;
    CExoArrayList<CGuiControl*> lLabels;

    StartLoadFromLayout("lti_opt_feed");
    InitControl(m_btnAccept, "ButtonAccept", TRUE);
    InitControl(m_btnCancel, "ButtonCancel", TRUE);
    InitControl(m_btnDefault, "ButtonDefault", TRUE);
    InitControl(m_lblArrowLeft, "ArrowLeft", TRUE);
    InitControl(m_lblArrowRight, "ArrowRight", TRUE);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnSelectButton);
    m_btnAccept.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnSelectButton);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnEnter);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnExit);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnBackButton);
    m_btnCancel.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnBackButton);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnEnter);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnExit);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnDefaultButton);
    m_btnDefault.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnDefaultButton);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnEnter);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnExit);
    m_lblArrowLeft.SetMouseClicks(TRUE);
    m_lblArrowLeft.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnLeft);
    m_lblArrowLeft.SetVisible(FALSE);
    m_lblArrowRight.SetMouseClicks(TRUE);
    m_lblArrowRight.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnRight);
    m_lblArrowRight.SetVisible(FALSE);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnListUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnListDown);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnRight);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnBackButton);
    CManagerWarriors* pWarriorsManager = pManager->AsWarriorsManager();
    CGuiPanel* pHelpBar = pWarriorsManager->GetPanel(PANEL_HELP_BAR);
    pHelpBar->m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnBackButton);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnBackButton);
    InitControl(m_lblTitle, "TitleLabel", TRUE);
    InitControl(m_lbToggle, "ListBoxToggle", TRUE);
    InitControl(m_lbLabels, "ListBoxLabels", TRUE);
    InitControl(m_lblDescription, "LabelDesc", TRUE);
    InitControl(m_lblLegend, "LabelLegend", TRUE);
    InitControl(m_lblSubtitle, "LabelSubtitle", TRUE);
    m_lbLabels.SetActivateSelection(FALSE);
    m_lbToggle.SetActivateSelection(FALSE);
    StopLoadFromLayout();

    SetActiveControl(&m_lbLabels, FALSE);
    cLabelExtent = m_lbLabels.m_cItemExtent;
    CGuiControl* pLabelProto = m_lbLabels.GetProtoItem();
    cToggleExtent = m_lbToggle.m_cItemExtent;
    CGuiControl* pToggleProto = m_lbToggle.GetProtoItem();
    CTlkFile* pTlkFile = g_pExoBase->GetTlkTable()->m_pTlkFile[0];
    unsigned int nOptions = NUM_FEEDBACK_OPTIONS;
    if (pTlkFile == NULL || pTlkFile->m_header.LanguageType != 0)
    {
        nOptions = NUM_FEEDBACK_OPTIONS - 1;
    }
    lLabels.SetSize(nOptions);
    lToggles.SetSize(nOptions);

    for (unsigned int nIndex = 0; nIndex < nOptions; nIndex++)
    {
        CGuiLabelHilight* pLabel = new CGuiLabelHilight();
        pLabel->Initialize(cLabelExtent, (CGuiLabelHilight*)pLabelProto);
        pLabel->m_cText.m_cParams.SetStrRef(aButtonStrRefLabels[nIndex]);
        cLabelExtent.m_nHeight = 25;
        pLabel->SetExtent(cLabelExtent);
        pLabel->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnEnter);
        pLabel->m_cText.SetAlignment((pLabel->m_cText.m_cParams.m_nAlignment & CGuiImageParams::ALIGNMENT_HORIZONTAL) | CGuiImageParams::ALIGNMENT_VCENTER);
        lLabels[nIndex] = pLabel;
        if (nIndex <= (unsigned int)lToggles.num)
        {
            CGuiButtonToggle* pToggle = new CGuiButtonToggle();
            pToggle->Initialize(cToggleExtent, (CGuiButtonToggle*)pToggleProto);
            BOOL bValue;
            switch (aButtonStrRefLabels[nIndex])
            {
                case STRREF_PLOT_NPC:
                    bValue = g_pAppBase->GetGameOptions()->m_bPlotNPC;
                    break;
                case STRREF_SUBTITLES:
                    bValue = g_pAppBase->GetGameOptions()->m_nSubtitles;
                    break;
                case STRREF_EXPLORATION_STATS:
                    bValue = !g_pAppBase->GetGameOptions()->GetHideStats();
                    break;
                case STRREF_VIBRATION:
                    bValue = g_pAppBase->GetGameOptions()->m_bRumble;
                    break;
                case STRREF_SHOW_GORE:
                    bValue = g_pAppBase->GetGameOptions()->m_bGore;
                    break;
                default:
                    bValue = FALSE;
                    break;
            }
            pToggle->m_bIsSelected = bValue;
            if (aButtonStrRefLabels[nIndex] != STRREF_SUBTITLES)
            {
                pToggle->m_cText.m_cParams.SetStrRef(bValue ? STRREF_OPTION_ON : STRREF_OPTION_OFF);
            }
            cToggleExtent.m_nHeight = 25;
            pToggle->SetExtent(cToggleExtent);
            pToggle->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnEnter);
            pToggle->m_cText.SetAlignment((pToggle->m_cText.m_cParams.m_nAlignment & CGuiImageParams::ALIGNMENT_HORIZONTAL) | CGuiImageParams::ALIGNMENT_VCENTER);
            lToggles[nIndex] = pToggle;
        }
        else if (aButtonStrRefLabels[nIndex] == STRREF_MOVE_DISPLAY)
        {
            pLabel->AddEvent(GUIEVENT_Y, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnExit);
        }
    }
    m_lbLabels.AddControls(lLabels, TRUE, FALSE, FALSE, TRUE);
    m_lbToggle.AddControls(lToggles, TRUE, FALSE, FALSE, TRUE);
    m_lblSubtitle.SetUserData(g_pAppBase->GetGameOptions()->m_nSubtitles);
    m_lblSubtitle.m_cText.SetAlignment((m_lblSubtitle.m_cText.m_cParams.m_nAlignment & CGuiImageParams::ALIGNMENT_HORIZONTAL) | CGuiImageParams::ALIGNMENT_VCENTER);
    ModSubtitleText(0);
    m_lbLabels.SetSelectedControl(0, FALSE);
}

// Dead code: not in the PC executable
void CPanelOptionsFeedback::ModDamageText(int nAmount)
{
}

// PC 0x00575620
void CPanelOptionsFeedback::OnSelectButton(CGuiControl* pControl, long nParam)
{
    CGuiControl* pSelected = m_lbLabels.GetSelectedControl();
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        OnSaveAndExit(pSelected, nParam);
    }
}

// PC 0x00573960
void CPanelOptionsFeedback::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        ConfirmSaveChanges();
    }
}

// Dead code: not in the PC executable
void CPanelOptionsFeedback::OnResetSlider(CGuiControl* pControl, long nParam)
{
}

// PC 0x0056FAA0
void CPanelOptionsFeedback::ModSubtitleText(int nAmount)
{
    int nSubtitle = (m_lblSubtitle.GetUserData() + nAmount) % 4;
    while (nSubtitle < 0)
    {
        nSubtitle += 4;
    }
    STRREF nText = 0;
    STRREF nDescription = 0;
    switch (nSubtitle)
    {
        case 0:
            nText = STRREF_SUBTITLES_ALL;
            nDescription = STRREF_SUBTITLES_ALL_DESC;
            break;
        case 1:
            nText = STRREF_SUBTITLES_NO_MOVIES;
            nDescription = STRREF_SUBTITLES_NO_MOVIES_DESC;
            break;
        case 2:
            nText = STRREF_SUBTITLES_DIALOG_ONLY;
            nDescription = STRREF_SUBTITLES_DIALOG_ONLY_DESC;
            break;
        case 3:
            nText = STRREF_SUBTITLES_NONE;
            nDescription = STRREF_SUBTITLES_NONE_DESC;
            break;
    }
    m_lblSubtitle.m_cText.m_cParams.SetStrRef(nText);
    m_lblSubtitle.SetUserData(nSubtitle);
    CGuiControl* pSelected = m_lbLabels.GetSelectedControl();
    if (pSelected != NULL)
    {
        CGuiLabelHilight* pLabel = pSelected->AsLabelHilight();
        if (pLabel != NULL && pLabel->m_cText.m_cParams.m_nStrRef == STRREF_SUBTITLES)
        {
            m_lblDescription.m_cText.m_cParams.SetStrRef(nDescription);
        }
    }
}

// PC 0x0056FB70
void CPanelOptionsFeedback::OnExitNoSave(CGuiControl* pControl, long nParam)
{
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS_FEEDBACK);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
    }
    CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
    CGuiPanel* pHelpBar = pManager->GetPanel(PANEL_HELP_BAR);
    pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
}

// PC 0x00573990
void CPanelOptionsFeedback::OnSaveAndExit(CGuiControl* pControl, long nParam)
{
    WriteOptions();
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS_FEEDBACK);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
    }
    CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
    CGuiPanel* pHelpBar = pManager->GetPanel(PANEL_HELP_BAR);
    pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
}

// PC 0x005726C0
void CPanelOptionsFeedback::OnEnter(CGuiControl* pControl, long nParam)
{
    CGuiExtent cExtent = m_lblArrowLeft.m_cExtent;
    CGuiExtent cTarget;
    BOOL bShowArrows = FALSE;
    if (pControl == &m_lbLabels || pControl->m_pParent == &m_lbLabels)
    {
        int nSelected = m_lbLabels.GetSelectedItem();
        CGuiLabelHilight* pLabel = pControl->AsLabelHilight();
        if (pLabel != NULL)
        {
            STRREF nStrRef = pLabel->m_cText.m_cParams.m_nStrRef;
            if (nStrRef == STRREF_SUBTITLES)
            {
                ModSubtitleText(0);
            }
            else if (nStrRef == STRREF_SHOW_GORE)
            {
                m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_SHOW_GORE_DESC);
            }
            else if (nStrRef == STRREF_VIBRATION)
            {
                m_lblDescription.m_cText.m_cParams.SetStrRef(STRREF_VIBRATION_DESC);
            }
        }
        if (nSelected < m_lbToggle.GetNumItems())
        {
            m_lbToggle.SetSelectedControl(nSelected, FALSE);
            cTarget = m_lbToggle.GetSelectedControl()->m_cExtent;
            cTarget.m_nLeft += m_lbToggle.m_cExtent.m_nLeft;
            cTarget.m_nTop += m_lbToggle.m_cExtent.m_nTop;
        }
        else
        {
            m_lbToggle.SetSelectedControl(-1, FALSE);
            cTarget = m_lblSubtitle.m_cExtent;
        }
        SetActiveControl(&m_lbLabels, FALSE);
        bShowArrows = TRUE;
    }
    else if (pControl == &m_lbToggle || pControl->m_pParent == &m_lbToggle)
    {
        m_lbLabels.SetSelectedControl(m_lbToggle.GetSelectedItem(), FALSE);
        SetActiveControl(&m_lbLabels, FALSE);
    }
    else if (pControl == &m_lblSubtitle)
    {
        m_lbLabels.SetSelectedControl(m_lbLabels.GetNumItems() - 1, FALSE);
        SetActiveControl(&m_lbLabels, FALSE);
    }
    else
    {
        m_lblArrowLeft.SetVisible(FALSE);
        m_lblArrowRight.SetVisible(FALSE);
        m_lbToggle.SetSelectedControl(-1, FALSE);
    }
    if (pControl == &m_btnAccept)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ACCEPT);
    }
    else if (pControl == &m_btnDefault)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_DEFAULT);
    }
    else if (pControl == &m_btnCancel)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ABORT);
    }
    else
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_CHANGE_SETTING);
    }
    if (bShowArrows)
    {
        cExtent.m_nTop = cTarget.m_nTop;
        cExtent.m_nLeft = cTarget.m_nLeft - cExtent.m_nWidth;
        m_lblArrowLeft.SetExtent(cExtent);
        m_lblArrowLeft.SetVisible(TRUE);
        cExtent.m_nLeft = cTarget.m_nLeft + cTarget.m_nWidth;
        m_lblArrowRight.SetExtent(cExtent);
        m_lblArrowRight.SetVisible(TRUE);
    }
}

void CPanelOptionsFeedback::OnExit(CGuiControl* pControl, long nParam)
{
}

// PC 0x0056FBF0
void CPanelOptionsFeedback::OnLeft(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        CGuiControl* pTarget;
        if (m_pActiveControl == &m_lbLabels)
        {
            pTarget = m_lbLabels.GetSelectedControl();
        }
        else
        {
            pTarget = pControl;
        }
        if (pTarget->AsLabelHilight() != NULL)
        {
            STRREF nStrRef = pTarget->AsLabelHilight()->m_cText.m_cParams.m_nStrRef;
            if (nStrRef == STRREF_SUBTITLES)
            {
                ModSubtitleText(3);
            }
            else if (nStrRef != STRREF_MOVE_DISPLAY)
            {
                CGuiButtonToggle* pToggle = (CGuiButtonToggle*)m_lbToggle.GetControl(m_lbLabels.GetSelectedItem());
                if (pToggle != NULL)
                {
                    pToggle->m_bIsSelected = !pToggle->m_bIsSelected;
                    pToggle->m_cText.m_cParams.SetStrRef(pToggle->m_bIsSelected ? STRREF_OPTION_ON : STRREF_OPTION_OFF);
                }
            }
        }
    }
}

// PC 0x0056FCA0
void CPanelOptionsFeedback::OnRight(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_pActiveControl == &m_lbLabels)
        {
            pControl = m_lbLabels.GetSelectedControl();
        }
        if (pControl->AsLabelHilight() != NULL)
        {
            STRREF nStrRef = pControl->AsLabelHilight()->m_cText.m_cParams.m_nStrRef;
            if (nStrRef == STRREF_SUBTITLES)
            {
                ModSubtitleText(1);
            }
            else if (nStrRef != STRREF_MOVE_DISPLAY)
            {
                CGuiButtonToggle* pToggle = (CGuiButtonToggle*)m_lbToggle.GetControl(m_lbLabels.GetSelectedItem());
                if (pToggle != NULL)
                {
                    pToggle->m_bIsSelected = !pToggle->m_bIsSelected;
                    pToggle->m_cText.m_cParams.SetStrRef(pToggle->m_bIsSelected ? STRREF_OPTION_ON : STRREF_OPTION_OFF);
                }
            }
        }
    }
}

// PC 0x005728F0
void CPanelOptionsFeedback::OnListUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_bPassInputToControl = FALSE;
        if (m_pActiveControl == &m_lbLabels)
        {
            if (m_lbLabels.GetSelectedItem() == 0)
            {
                if (nParam == 1)
                {
                    SetActiveControl(&m_btnAccept, FALSE);
                }
            }
            else
            {
                m_bPassInputToControl = TRUE;
            }
        }
        else if (nParam == 1)
        {
            m_lbLabels.SetSelectedControl(m_lbLabels.GetNumItems() - 1, FALSE);
            SetActiveControl(&m_lbLabels, FALSE);
        }
    }
}

// PC 0x00572970
void CPanelOptionsFeedback::OnListDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_bPassInputToControl = FALSE;
        if (m_pActiveControl == &m_lbLabels)
        {
            if (m_lbLabels.GetSelectedItem() == m_lbLabels.GetNumItems() - 1)
            {
                if (nParam == -1)
                {
                    SetActiveControl(&m_btnAccept, FALSE);
                }
            }
            else
            {
                m_bPassInputToControl = TRUE;
            }
        }
        else if (nParam == -1)
        {
            m_lbLabels.SetSelectedControl(0, FALSE);
            SetActiveControl(&m_lbLabels, FALSE);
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005729F0
void CPanelOptionsFeedback::ConfirmSaveChanges()
{
    BOOL bToggled = FALSE;
    int nSubtitles = 0;
    BOOL bChanged = FALSE;
    for (int nIndex = 0; nIndex < m_lbLabels.GetNumItems(); nIndex++)
    {
        STRREF nStrRef = m_lbLabels.GetControl(nIndex)->AsLabelHilight()->m_cText.m_cParams.m_nStrRef;
        switch (nStrRef)
        {
            case STRREF_COMBAT_FEEDBACK:
                break;
            case STRREF_SUBTITLES:
                nSubtitles = m_lblSubtitle.GetUserData();
                break;
            default:
                bToggled = m_lbToggle.GetControl(nIndex)->AsButtonToggle()->m_bIsSelected;
                break;
        }
        switch (nStrRef)
        {
            case STRREF_COMBAT_FEEDBACK:
                if (g_pAppBase->GetGameOptions()->m_nCombatFeedback != nSubtitles)
                {
                    bChanged = TRUE;
                }
                break;
            case STRREF_PLOT_NPC:
                if (g_pAppBase->GetGameOptions()->m_bPlotNPC != bToggled)
                {
                    bChanged = TRUE;
                }
                break;
            case STRREF_SUBTITLES:
                if (g_pAppBase->GetGameOptions()->m_nSubtitles != nSubtitles)
                {
                    bChanged = TRUE;
                }
                break;
            case STRREF_EXPLORATION_STATS:
                if (g_pAppBase->GetGameOptions()->GetHideStats() == bToggled)
                {
                    bChanged = TRUE;
                }
                break;
            case STRREF_VIBRATION:
                if (g_pAppBase->GetGameOptions()->m_bRumble != bToggled)
                {
                    bChanged = TRUE;
                }
                break;
            case STRREF_SHOW_GORE:
                if (g_pAppBase->GetGameOptions()->m_bGore != bToggled)
                {
                    bChanged = TRUE;
                }
                break;
        }
    }
    if (bChanged)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pConfirm = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
        EXOASSERT(pConfirm);
        pConfirm->SetTextLabel(STRREF_CONFIRM_CANCEL);
        pConfirm->m_btnYes.m_cText.m_cParams.SetStrRef(STRREF_YES);
        pConfirm->m_btnNo.m_cText.m_cParams.SetStrRef(STRREF_NO);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnExitNoSave);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsFeedback::OnExitNoSave);
    }
    else
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS_FEEDBACK);
        if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
        }
        CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
    CGuiPanel* pHelpBar = pManager->GetPanel(PANEL_HELP_BAR);
        pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
}

// PC 0x00572C40
void CPanelOptionsFeedback::OnDefaultButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        CGameOptions cDefaults;
        cDefaults.SetDefaults();
        int nItems = m_lbToggle.GetNumItems();
        for (int nIndex = 0; nIndex < nItems; nIndex++)
        {
            CGuiButtonToggle* pToggle = m_lbToggle.GetControl(nIndex)->AsButtonToggle();
            CGuiLabel* pLabel = m_lbLabels.GetControl(nIndex)->AsLabel();
            if (pToggle != NULL && pLabel != NULL)
            {
                switch (pLabel->m_cText.m_cParams.m_nStrRef)
                {
                    case STRREF_EXPLORATION_STATS:
                    {
                        BOOL bToggled = !cDefaults.GetHideStats();
                        pToggle->m_bIsSelected = bToggled;
                    }
                        break;
                    case STRREF_VIBRATION:
                        pToggle->m_bIsSelected = cDefaults.m_bRumble;
                        break;
                    case STRREF_SHOW_GORE:
                        pToggle->m_bIsSelected = cDefaults.m_bGore;
                        break;
                }
                if (aButtonStrRefLabels[nIndex] != STRREF_SUBTITLES)
                {
                    pToggle->m_cText.m_cParams.SetStrRef(pToggle->m_bIsSelected ? STRREF_OPTION_ON : STRREF_OPTION_OFF);
                }
            }
        }
        m_lblSubtitle.SetUserData(cDefaults.m_nSubtitles);
        ModSubtitleText(0);
    }
}

// PC 0x00572DF0
void CPanelOptionsFeedback::WriteOptions()
{
    for (int nIndex = 0; nIndex < m_lbToggle.GetNumItems(); nIndex++)
    {
        BOOL bToggled = m_lbToggle.GetControl(nIndex)->AsButtonToggle()->m_bIsSelected;
        switch (m_lbLabels.GetControl(nIndex)->AsLabelHilight()->m_cText.m_cParams.m_nStrRef)
        {
            case STRREF_COMBAT_FEEDBACK:
                g_pAppBase->GetGameOptions()->m_nCombatFeedback = bToggled;
                break;
            case STRREF_PLOT_NPC:
                g_pAppBase->GetGameOptions()->m_bPlotNPC = bToggled;
                break;
            case STRREF_SUBTITLES:
                g_pAppBase->GetGameOptions()->m_nSubtitles = bToggled;
                break;
            case STRREF_EXPLORATION_STATS:
                g_pAppBase->GetGameOptions()->m_bHideStats = !bToggled;
                break;
            case STRREF_SHOW_GORE:
            {
                int nLanguage;
                CTlkTable* pTlkTable = g_pExoBase->GetTlkTable();
                if (pTlkTable->m_pTlkFile[0])
                    nLanguage = pTlkTable->m_pTlkFile[0]->m_header.LanguageType;
                else
                    nLanguage = -1;
                if (nLanguage != 0)
                    bToggled = FALSE;
                g_pAppBase->GetGameOptions()->m_bGore = bToggled;
                break;
            }
            case STRREF_VIBRATION:
                g_pAppBase->GetGameOptions()->m_bRumble = bToggled;
                break;
        }
    }
    g_pAppBase->GetGameOptions()->m_nSubtitles = m_lblSubtitle.GetUserData();
}

// Dead code: not in the PC executable
void CPanelOptionsFeedback::OnOkButton(CGuiControl* pControl, long nParam)
{
}

// Dead code: not in the PC executable
void CPanelOptionsFeedback::OnControlSelect(CGuiControl* pControl, long nParam)
{
    if (nParam > 0 && pControl->AsLabelHilight() != NULL)
    {
        int nSelected = m_lbLabels.GetSelectedItem();
        if (nSelected != 0)
        {
            m_lblDescription.m_cText.m_cParams.SetStrRef(aButtonStrRefDescriptions[nSelected]);
        }
        else
        {
            ModSubtitleText(0);
        }
    }
}

// Dead code: not in the PC executable
void CPanelOptionsFeedback::AdjustSlider(int nAmount, CGuiSlider* pSlider)
{
    pSlider->SetCurValue(pSlider->GetCurValue() + nAmount);
}
const STRREF CPanelOptionsControl::s_aButtonStrRefLabels[NUM_CONTROL_OPTIONS] =
{
    STRREF_INVERT_MOUSE_Y, STRREF_MOUSE_SENSITIVITY_X, STRREF_MOUSE_SENSITIVITY_Y, STRREF_EVADE_METHOD, STRREF_CAMERA_DELAY
};

const STRREF CPanelOptionsControl::s_aButtonStrRefDescriptions[NUM_CONTROL_OPTIONS] =
{
    STRREF_INVERT_MOUSE_Y_DESC, STRREF_MOUSE_SENSITIVITY_X_DESC, STRREF_MOUSE_SENSITIVITY_Y_DESC, STRREF_EVADE_METHOD_DESC, STRREF_CAMERA_DELAY_DESC
};

// PC 0x00573A10
CPanelOptionsControl::CPanelOptionsControl(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    CGuiExtent cToggleExtent;
    CGuiExtent cLabelExtent;
    m_cInputSettings = g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings;
    CExoArrayList<CGuiControl*> lToggles;
    CExoArrayList<CGuiControl*> lLabels;

    StartLoadFromLayout("lti_opt_cont");
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelOptionsControl::OnBackButton);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CPanelOptionsControl::OnBackButton);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelOptionsControl::OnBackButton);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelOptionsControl::OnUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelOptionsControl::OnDown);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelOptionsControl::OnLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelOptionsControl::OnRight);
    InitControl(m_lblTitle, "TitleLabel", TRUE);
    InitControl(m_lbToggle, "ListBoxToggle", TRUE);
    InitControl(m_lbLabels, "ListBoxLabels", TRUE);
    InitControl(m_lblDescription, "LabelDesc", TRUE);
    InitControl(m_lblArrowLeft, "ArrowLeft", TRUE);
    m_lblArrowLeft.SetMouseClicks(TRUE);
    m_lblArrowLeft.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsControl::OnLeft);
    m_lblArrowLeft.SetVisible(FALSE);
    InitControl(m_lblArrowRight, "ArrowRight", TRUE);
    m_lblArrowRight.SetMouseClicks(TRUE);
    m_lblArrowRight.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsControl::OnRight);
    m_lblArrowRight.SetVisible(FALSE);
    InitControl(m_btnCancel, "ButtonCancel", TRUE);
    m_btnCancel.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsControl::OnBackButton);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsControl::OnBackButton);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsControl::OnControlSelect);
    InitControl(m_btnAccept, "ButtonAccept", TRUE);
    m_btnAccept.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsControl::OnOkButton);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsControl::OnOkButton);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsControl::OnControlSelect);
    InitControl(m_btnDefault, "ButtonDefault", TRUE);
    m_btnDefault.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsControl::OnDefault);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsControl::OnDefault);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsControl::OnControlSelect);
    InitControl(m_btnCont, "ButtonCont", TRUE);
    m_btnCont.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsControl::OnContScreen);
    m_btnCont.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsControl::OnContScreen);
    m_btnCont.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsControl::OnControlSelect);
    InitControl(m_btnKBMS, "ButtonKBMS", TRUE);
    m_btnKBMS.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsControl::OnKBMSScreen);
    m_btnKBMS.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsControl::OnKBMSScreen);
    m_btnKBMS.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsControl::OnControlSelect);
    SetActiveControl(&m_lbLabels, FALSE);

    cLabelExtent = m_lbLabels.m_cItemExtent;
    CGuiControl* pLabelProto = m_lbLabels.GetProtoItem();
    cToggleExtent = m_lbToggle.m_cItemExtent;
    CGuiControl* pToggleProto = m_lbToggle.GetProtoItem();
    int nPadding = m_lbToggle.m_nPadding;
    unsigned int nOptions = NUM_CONTROL_OPTIONS;
    lLabels.SetSize(nOptions);
    lToggles.SetSize(nOptions);

    for (unsigned int nIndex = 0; nIndex < nOptions; nIndex++)
    {
        CGuiLabelHilight* pLabel = new CGuiLabelHilight();
        pLabel->Initialize(cLabelExtent, (CGuiLabelHilight*)pLabelProto);
        STR_RES strRes;
        g_pExoBase->m_pTlkTable->Fetch(def_options[nIndex].m_nStrRef, strRes, 0, FALSE, TRUE);
        pLabel->m_cText.m_cParams.SetText(strRes.m_sString.CStr());
        cLabelExtent.m_nHeight = 25;
        pLabel->SetExtent(cLabelExtent);
        pLabel->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsControl::OnControlSelect);
        pLabel->m_cText.SetAlignment((pLabel->m_cText.m_cParams.m_nAlignment & CGuiImageParams::ALIGNMENT_HORIZONTAL) | CGuiImageParams::ALIGNMENT_VCENTER);
        lLabels[nIndex] = pLabel;
        if (nIndex < (unsigned int)lToggles.num)
        {
            CGuiLabel* pToggle = new CGuiLabel();
            pToggle->Initialize(cToggleExtent, (CGuiLabel*)pToggleProto);
            char sText[128];
            memset(sText, 0, sizeof(sText));
            GetOptionText(nIndex, sText);
            pToggle->m_cText.m_cParams.SetText(sText);
            cToggleExtent.m_nHeight = cLabelExtent.m_nHeight - nPadding;
            pToggle->SetExtent(cToggleExtent);
            pToggle->SetHilightOnOver(TRUE);
            pToggle->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelOptionsControl::OnControlSelect);
            lToggles[nIndex] = pToggle;
        }
    }
    StopLoadFromLayout();
    m_lbLabels.AddControls(lLabels, TRUE, FALSE, FALSE, TRUE);
    m_lbToggle.AddControls(lToggles, TRUE, FALSE, FALSE, TRUE);
    cLabelExtent.m_nLeft = cToggleExtent.m_nLeft;
    cLabelExtent.m_nTop = cToggleExtent.m_nTop + cToggleExtent.m_nHeight + nPadding + 30;
    cLabelExtent.m_nWidth = cToggleExtent.m_nWidth;
    m_lbLabels.SetSelectedControl(0, FALSE);
    SetActiveControl(&m_lbLabels, FALSE);
    CGuiPanel* pHelpBar = pManager->GetPanel(PANEL_HELP_BAR);
    pHelpBar->m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
}

// PC 0x0055D6B0
void CPanelOptionsControl::Draw(float fElapsed)
{
    CGuiPanel::Draw(fElapsed);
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00572F40
void CPanelOptionsControl::ConfirmSaveChanges()
{
    BOOL bChanged = FALSE;
    for (int nIndex = 0; nIndex < NUM_CONTROL_OPTIONS; nIndex++)
    {
        if (m_cInputSettings.m_anOptions[nIndex] != g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.m_anOptions[nIndex])
        {
            bChanged = TRUE;
        }
    }
    if (bChanged)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pConfirm = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
        EXOASSERT(pConfirm);
        pConfirm->SetTextLabel(STRREF_CONFIRM_CANCEL);
        pConfirm->m_btnYes.m_cText.m_cParams.SetStrRef(STRREF_YES);
        pConfirm->m_btnNo.m_cText.m_cParams.SetStrRef(STRREF_NO);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelOptionsControl::OnExitNoSave);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelOptionsControl::OnExitNoSave);
    }
    else
    {
        CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
    CGuiPanel* pHelpBar = pManager->GetPanel(PANEL_HELP_BAR);
        pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS_CONTROL);
        if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
        }
    }
}

// PC 0x005730B0
void CPanelOptionsControl::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        ConfirmSaveChanges();
    }
}

// PC 0x0056FD50
void CPanelOptionsControl::GetOptionText(int nOption, char* pText)
{
    STR_RES strRes;
    switch (nOption)
    {
        case INPUT_OPTION_INVERT_MOUSE_Y:
            if (m_cInputSettings.m_anOptions[INPUT_OPTION_INVERT_MOUSE_Y])
            {
                g_pExoBase->GetTlkTable()->Fetch(STRREF_OPTION_ON, strRes, 0, FALSE, TRUE);
            }
            else
            {
                g_pExoBase->GetTlkTable()->Fetch(STRREF_OPTION_OFF, strRes, 0, FALSE, TRUE);
            }
            strcpy(pText, strRes.m_sString.CStr());
            break;
        case INPUT_OPTION_MOUSE_SENSITIVITY:
            itoa(m_cInputSettings.m_anOptions[INPUT_OPTION_MOUSE_SENSITIVITY], pText, 10);
            break;
        case INPUT_OPTION_CONTROLLER_SENSITIVITY:
            itoa(m_cInputSettings.m_anOptions[INPUT_OPTION_CONTROLLER_SENSITIVITY], pText, 10);
            break;
        case INPUT_OPTION_EVADE_METHOD:
        {
            if (m_cInputSettings.m_anOptions[INPUT_OPTION_EVADE_METHOD] == EVADE_METHOD_DOUBLE_TAP)
            {
                g_pExoBase->GetTlkTable()->Fetch(STRREF_EVADE_DOUBLE_TAP, strRes, 0, FALSE, TRUE);
            }
            else if (m_cInputSettings.m_anOptions[INPUT_OPTION_EVADE_METHOD] == EVADE_METHOD_BLOCK_BUTTON)
            {
                g_pExoBase->GetTlkTable()->Fetch(STRREF_EVADE_BLOCK_BUTTON, strRes, 0, FALSE, TRUE);
            }
            else
            {
                g_pExoBase->GetTlkTable()->Fetch(STRREF_EVADE_BOTH, strRes, 0, FALSE, TRUE);
            }
            strcpy(pText, strRes.m_sString.CStr());
            break;
        }
        case INPUT_OPTION_CAMERA_DELAY:
            itoa(m_cInputSettings.m_anOptions[INPUT_OPTION_CAMERA_DELAY], pText, 10);
            break;
    }
}

// PC 0x0056FEB0
void CPanelOptionsControl::OnExitNoSave(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
    CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
    CGuiPanel* pHelpBar = pManager->GetPanel(PANEL_HELP_BAR);
    pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS_CONTROL);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
    }
}

// PC 0x0056FF50
void CPanelOptionsControl::OnSaveAndExit(CGuiControl* pControl, long nParam)
{
    CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
    CGuiPanel* pHelpBar = pManager->GetPanel(PANEL_HELP_BAR);
    pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    InputSettings* pSettings = &g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings;
    pSettings->CopyOptions(&m_cInputSettings);
    pSettings->Save();
    if (g_pAppBase->GetCampaign() != NULL)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL && pPlayer->GetCamTransitionManager() != NULL)
        {
            CCameraKingdom* pCamera = (CCameraKingdom*)pPlayer->GetCamTransitionManager()->GetExploreCamera();
            if (pCamera != NULL)
            {
                pCamera->m_fFollowDelay = (float)pSettings->m_anOptions[INPUT_OPTION_CAMERA_DELAY];
            }
        }
    }
    g_pExoBase->GetTlkTable()->SetEvade(pSettings->m_anOptions[INPUT_OPTION_EVADE_METHOD]);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS_CONTROL);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
    }
}

// PC 0x00570050
void CPanelOptionsControl::OnOkButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        OnSaveAndExit(pControl, nParam);
    }
}

// PC 0x00570070
void CPanelOptionsControl::OnControlSelect(CGuiControl* pControl, long nParam)
{
    CGuiListBox* pList = pControl->AsListBox();
    if (pList == NULL)
    {
        pList = pControl->m_pParent->AsCGuiListBox();
    }
    if (pList != NULL)
    {
        int nSelected = pList->GetSelectedItem();
        if (pList == &m_lbToggle)
        {
            m_lbLabels.SetSelectedControl(nSelected, FALSE);
            SetActiveControl(&m_lbLabels, FALSE);
        }
        else if (pList == &m_lbLabels)
        {
            m_lbToggle.SetSelectedControl(nSelected, FALSE);
            if (nSelected < 0)
            {
                m_lblDescription.m_cText.m_cParams.SetText("");
                m_lblArrowLeft.SetVisible(FALSE);
                m_lblArrowRight.SetVisible(FALSE);
            }
            else
            {
                m_lblDescription.m_cText.m_cParams.SetStrRef(s_aButtonStrRefDescriptions[nSelected]);
                m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_CHANGE_SETTING);
                CGuiExtent cExtent = m_lblArrowLeft.m_cExtent;
                CGuiExtent cToggleExtent = m_lbToggle.GetControl(nSelected)->m_cExtent;
                cToggleExtent.m_nLeft += m_lbToggle.m_cExtent.m_nLeft;
                cToggleExtent.m_nTop += m_lbToggle.m_cExtent.m_nTop;
                cExtent.m_nTop = cToggleExtent.m_nTop;
                cExtent.m_nLeft = cToggleExtent.m_nLeft - cExtent.m_nWidth;
                m_lblArrowLeft.SetExtent(cExtent);
                m_lblArrowLeft.SetVisible(TRUE);
                cExtent.m_nLeft = cToggleExtent.m_nLeft + cToggleExtent.m_nWidth;
                m_lblArrowRight.SetExtent(cExtent);
                m_lblArrowRight.SetVisible(TRUE);
            }
        }
    }
    else
    {
        m_lbLabels.SetSelectedControl(-1, FALSE);
        m_lbToggle.SetSelectedControl(-1, FALSE);
        m_lblDescription.m_cText.m_cParams.SetText("");
        m_lblArrowLeft.SetVisible(FALSE);
        m_lblArrowRight.SetVisible(FALSE);
        if (pControl == &m_btnKBMS)
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_CUSTOMIZE_KEYBOARD);
        }
        else if (pControl == &m_btnCont)
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_CUSTOMIZE_CONTROLLER);
        }
        else if (pControl == &m_btnAccept)
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ACCEPT);
        }
        else if (pControl == &m_btnCancel)
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ABORT);
        }
        else if (pControl == &m_btnDefault)
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_DEFAULT);
        }
    }
}

// PC 0x00570390
void CPanelOptionsControl::OnLeft(CGuiControl* pControl, long nParam)
{
    if ((nParam == -1 || nParam == (long)&CGuiManager::m_MouseInfo) && GetActiveControl() == &m_lbLabels)
    {
        int nSelected = m_lbLabels.GetSelectedItem();
        if (nSelected >= 0 && nSelected <= NUM_CONTROL_OPTIONS - 1)
        {
            if (--m_cInputSettings.m_anOptions[nSelected] < def_options[nSelected].m_nMin)
            {
                m_cInputSettings.m_anOptions[nSelected] = def_options[nSelected].m_nMax;
            }
        }
        char sText[128];
        memset(sText, 0, sizeof(sText));
        GetOptionText(m_lbLabels.GetSelectedItem(), sText);
        m_lbToggle.GetControl(nSelected)->AsLabel()->SetText(sText);
    }
}

// PC 0x005704C0
void CPanelOptionsControl::OnRight(CGuiControl* pControl, long nParam)
{
    if ((nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo) && GetActiveControl() == &m_lbLabels)
    {
        int nSelected = m_lbLabels.GetSelectedItem();
        if (nSelected >= 0 && nSelected <= NUM_CONTROL_OPTIONS - 1)
        {
            if (++m_cInputSettings.m_anOptions[nSelected] > def_options[nSelected].m_nMax)
            {
                m_cInputSettings.m_anOptions[nSelected] = def_options[nSelected].m_nMin;
            }
        }
        char sText[128];
        memset(sText, 0, sizeof(sText));
        GetOptionText(m_lbLabels.GetSelectedItem(), sText);
        m_lbToggle.GetControl(nSelected)->AsLabel()->SetText(sText);
    }
}

// PC 0x005705F0
void CPanelOptionsControl::OnKBMSScreen(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONTROL_DISPLAY, 0);
    }
}

void CPanelOptionsControl::WriteOptions()
{
    for (int nIndex = 0; nIndex < m_lbToggle.GetNumItems(); nIndex++)
    {
        BOOL bToggled = m_lbToggle.GetControl(nIndex)->AsButtonToggle()->m_bIsSelected;
        switch (nIndex)
        {
            case 0:
                g_pAppBase->GetGameOptions()->m_bInvertCameraX = bToggled;
                break;
            case 1:
                g_pAppBase->GetGameOptions()->m_bInvertCameraY = bToggled;
                break;
        }
    }
}

// PC 0x00570620
void CPanelOptionsControl::OnContScreen(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONTROLLER_DISPLAY, 0);
    }
}

// PC 0x00570650
void CPanelOptionsControl::OnDefault(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->PlayGuiSound(GUI_SOUND_A_BUTTON);
        m_cInputSettings.RestoreDefaultOptions();
        for (int nIndex = 0; nIndex < NUM_CONTROL_OPTIONS; nIndex++)
        {
            char sText[128];
            GetOptionText(nIndex, sText);
            CExoString sLabel(sText);
            CGuiLabel* pLabel = m_lbToggle.GetControl(nIndex)->AsLabel();
            pLabel->m_cText.m_cParams.SetText(sLabel);
        }
    }
}

// PC 0x005730E0
void CPanelOptionsControl::OnUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        if (m_pActiveControl != NULL && m_pActiveControl->AsCGuiListBox() != NULL)
        {
            m_bPassInputToControl = FALSE;
            if (m_lbLabels.GetSelectedItem() == 0)
            {
                if (nParam == 1)
                {
                    SetActiveControl(&m_btnAccept, FALSE);
                }
            }
            else
            {
                m_bPassInputToControl = TRUE;
            }
        }
        else if (nParam == 1 && m_pActiveControl == &m_btnKBMS)
        {
            m_lbLabels.SetSelectedControl(m_lbLabels.GetNumItems() - 1, TRUE);
            SetActiveControl(&m_lbLabels, FALSE);
        }
    }
}

// PC 0x00573170
void CPanelOptionsControl::OnDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        if (m_pActiveControl != NULL && m_pActiveControl->AsCGuiListBox() != NULL)
        {
            m_bPassInputToControl = FALSE;
            if (m_lbLabels.GetSelectedItem() == m_lbLabels.GetNumItems() - 1)
            {
                if (nParam == -1)
                {
                    SetActiveControl(&m_btnKBMS, FALSE);
                }
            }
            else
            {
                m_bPassInputToControl = TRUE;
            }
        }
        else if (nParam == -1 && m_pActiveControl != &m_btnKBMS && m_pActiveControl != &m_btnCont)
        {
            m_lbLabels.SetSelectedControl(0, TRUE);
            SetActiveControl(&m_lbLabels, FALSE);
        }
    }
}


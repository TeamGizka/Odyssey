///////////////////////////////////////////////////////////////////////////////
//  cpanelmenu.cpp
//  The main menu: the button list over the scene of the start rooms.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "exoresman.h"
#include "exo2da.h"
#include "exotlktable.h"
#include "Lti/SettingsSerializer.h"
#include "../exosound/exosound.h"
#include "cguimanager.h"
#include "cpanelmenu.h"
#include "cguimessagebox.h"
#include "cpanelhideload.h"
#include "cpanelload.h"
#include "cpanelloadingscreen.h"
#include "cappbase.h"
#include "cgameoptions.h"
#include "crebootinfo.h"
#include "croom.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/aurcamera.h"

// The resource image of the main menu
#define MENU_RESOURCE_IMAGE         "HD0:\\Data\\mmenu-a"

// The music of the main menu when it is entered from the game
#define MENU_MUSIC_STATE            9400

// The disk space the saved games need, and the files a save directory may hold
#define MENU_MIN_FREE_DISK_SPACE    26214400
#define MENU_FREE_DISK_SPACE_NEEDED 52428800
#define MENU_MAX_SAVE_FILES         4096
#define STRREF_CLICK_TO_BEGIN         110
#define STRREF_NEW_GAME               111
#define STRREF_LOAD_GAME              112
#define STRREF_MINIGAMES              114
#define STRREF_OPTIONS                116
#define STRREF_CONFIRM_NEW_GAME       122
#define STRREF_SAVE_GAME              128
#define STRREF_JOURNAL                192
#define STRREF_CHARACTER              345
#define STRREF_NEW_GAME_DESC          1564
#define STRREF_LOAD_GAME_DESC         1567
#define STRREF_MINIGAMES_DESC         1568
#define STRREF_OPTIONS_DESC           2102
#define STRREF_CHARACTER_RECORD       4922
#define STRREF_JIN_LIN                5560
#define STRREF_STYLES                 5662
#define STRREF_CREDITS                15709
#define STRREF_GAME_DEMOS             16590
#define STRREF_EXIT_DESC              26368
#define STRREF_CREDITS_DESC           33212
#define STRREF_NO_DISK_SPACE_MINIGAME 104773
#define STRREF_EXIT                   112745
#define STRREF_WEB_SITE               115425
#define STRREF_TRAILER                118806
#define STRREF_TRAILER_DESC           118807
#define STRREF_NO_DISK_SPACE          122686
#define STRREF_CONFIRM_QUIT           130248
#define STRREF_CREDITS_DISABLED       130644



CExoArrayList<CPanelMenu::CMenuItem> CPanelMenu::aButtonStrRefPreGame;
int CPanelMenu::m_nLastUsedButtonIndex = 0;

// The place of the title when the menu is shown and when it is hidden
static CGuiExtent s_cShowMenuTitle(54, 158, 256, 64);
static CGuiExtent s_cHideMenuTitle(134, 159, 372, 93);

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0056ADC0
CPanelMenu::CPanelMenu(CManagerWarriors* pManager, BOOL bSkipIntro)
    : CGuiPanel(pManager)
{
    m_bStartingNewGame = FALSE;

    CGuiExtent cExtent;
    CExoArrayList<CGuiControl*> lButtons;

    StartLoadFromLayout("maingame");

    pManager->NewPanel(PANEL_HELP_BAR, 0);
    pManager->GetPanel(PANEL_HELP_BAR)->SetVisible(TRUE);
    pManager->GetPanel(PANEL_HELP_BAR)->m_fAlpha = 0.0f;

    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMenu::OnSelectButton);
    AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelMenu::OnSelectButton);

    InitControl(m_lbButtons, "ListBoxButtons", TRUE);
    m_cListBackground = m_lbButtons.m_cBorder.m_cParams.m_cFillImage;
    InitControl(m_lblTitle, "TitleLabel", TRUE);
    InitControl(m_lblLegend, "LabelLegend", TRUE);
    InitControl(m_lblLegends, "Labellegends", TRUE);
    InitControl(m_lblHelp, "LabelHelp", TRUE);
    InitControl(m_cSceneView, "LabelScene", TRUE);
    InitControl(m_lblLogos, "LabelLogos", TRUE);

    m_cSceneView.SetExtent(CGuiExtent(0, 0, GUI_SCREEN_WIDTH, GUI_SCREEN_HEIGHT));

    CGuiExtent cHelpExtent = m_lblHelp.m_cExtent;
    cHelpExtent.m_nTop += 2;
    m_lblHelp.SetExtent(cHelpExtent);

    StopLoadFromLayout();

    m_pRoom = NULL;
    LoadRoom();
    InitMenuItems();

    int nHeight = 0;
    cExtent = m_lbButtons.m_cItemExtent;
    CGuiControl* pProto = m_lbButtons.GetProtoItem();
    const CExoArrayList<CMenuItem>& lItems = aButtonStrRefPreGame;
    unsigned int nItems = lItems.num;

    for (unsigned int nItem = 0; nItem < nItems; nItem++)
    {
        CGuiButton* pButton = new CGuiButton;

        pButton->Initialize(cExtent, (CGuiButton*)pProto);
        pButton->m_cText.SetStrRef(lItems[nItem].m_nStrRef);
        cExtent.m_nHeight = MENU_BUTTON_HEIGHT;
        pButton->SetExtent(cExtent);
        pButton->m_nClickSound = 0;
        pButton->m_nFocusSound = 4;
        pButton->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMenu::OnSelectButton);
        pButton->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMenu::OnSelectButton);
        pButton->AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelMenu::Exit);
        pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMenu::OnControlSelect);
        pButton->m_cText.SetAlignment((pButton->m_cText.m_cParams.m_nAlignment & CGuiImageParams::ALIGNMENT_HORIZONTAL) | CGuiImageParams::ALIGNMENT_VCENTER);
        lButtons.Add(pButton);
        pButton->SetUserData(nItem);
        nHeight += MENU_BUTTON_HEIGHT;
    }

    m_lbButtons.AddControls(lButtons, TRUE, FALSE, FALSE, TRUE);
    CGuiExtent cListExtent = m_lbButtons.m_cExtent;
    cListExtent.m_nHeight = nHeight;
    m_lbButtons.SetExtent(cListExtent);

    if (!Kiosk)
    {
        if (g_pAppBase->m_nMainMenuSelection < 0)
        {
            m_lbButtons.SetSelectedControl(0, FALSE);
        }
        else
        {
            m_lbButtons.SetSelectedControl(g_pAppBase->m_nMainMenuSelection, FALSE);
        }
    }
    else
    {
        m_lbButtons.SetSelectedControl(0, FALSE);
    }

    g_pAppBase->m_bInMainMenu = TRUE;
    m_bMenuShown = FALSE;
    ShowMenu(TRUE, 0.0f);
    m_bSkipIntro = bSkipIntro;
    m_bDiskSpaceChecked = FALSE;
}

// PC 0x0056A410
CPanelMenu::~CPanelMenu()
{
    aButtonStrRefPreGame.SetSize(0);

    CExoString sImage;
    sImage.Format(MENU_RESOURCE_IMAGE);
    if (g_pExoResMan->GetResourceImageFileState(sImage) == RESOURCE_IMAGE_FILE_LOADED)
    {
        g_pExoResMan->RemoveResourceImageFile(sImage);
    }
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_HELP_BAR);
}

// Dead code: not in the PC executable
BOOL CPanelMenu::IsRingPanel(STRREF nStrRef)
{
    switch (nStrRef)
    {
    case 0:
    case STRREF_LOAD_GAME:
    case STRREF_OPTIONS:
    case STRREF_SAVE_GAME:
    case STRREF_JOURNAL:
    case STRREF_CHARACTER_RECORD:
    case STRREF_JIN_LIN:
    case STRREF_STYLES:
        return TRUE;
    }
    return FALSE;
}

// Dead code: not in the PC executable
void CPanelMenu::ActivatePanel(STRREF nStrRef, BOOL bActivate)
{
    switch (nStrRef)
    {
    case 0:
        if (bActivate)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_MODULE_LOAD, 0);
        }
        else
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_MODULE_LOAD);
        }
        break;
    case STRREF_LOAD_GAME:
        if (bActivate)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOAD, 0);
            ((CPanelLoad*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOAD))->SetInGame(false);
        }
        else
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOAD);
        }
        break;
    case STRREF_OPTIONS:
        if (bActivate)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
        }
        else
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_OPTIONS);
        }
        break;
    case STRREF_SAVE_GAME:
        if (bActivate)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_SAVE, 0);
        }
        else
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_SAVE);
        }
        break;
    case STRREF_JOURNAL:
        if (bActivate)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_JOURNAL, 0);
        }
        else
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_JOURNAL);
        }
        break;
    case STRREF_CHARACTER_RECORD:
        if (bActivate)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_CHARACTER_RECORD, 0);
        }
        else
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CHARACTER_RECORD);
        }
        break;
    case STRREF_JIN_LIN:
        if (bActivate)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_AREA_MAP, 0);
        }
        else
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_AREA_MAP);
        }
        break;
    case STRREF_STYLES:
        if (bActivate)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_STYLE, 0);
        }
        else
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_STYLE);
        }
        break;
    case STRREF_CREDITS:
        if (bActivate)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
            ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetMovieName("creditmovie");
            ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_bThreadedMovie = FALSE;
            g_pAppBase->m_bPlayingMovie = TRUE;
            UpdateScreen(FALSE, TRUE);
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
            g_pAppBase->m_bPlayingMovie = FALSE;
        }
        break;
    }
}

// Dead code: not in the PC executable
void CPanelMenu::ActivateNextInRing(STRREF nStrRef, int nDirection)
{
}

// PC 0x0056A570
void CPanelMenu::OnSelectButton(CGuiControl* pControl, long nParam)
{
    CExoString sToken;
    if (nParam < -1 || nParam > 1)
    {
        nParam = 1;
    }
    if (nParam > 0)
    {
        g_pAppBase->m_nMainMenuSelection = m_lbButtons.GetSelectedItem();
        E3 = BUILDTYPE_NORMAL;

        if (pControl->AsButton() != NULL)
        {
            float fAlpha = m_lbButtons.m_cBorder.m_cParams.m_fHilightAlpha;
            if (fAlpha != 1.0f)
            {
                return;
            }

            switch (((CGuiButton*)pControl)->m_cText.m_cParams.m_nStrRef)
            {
            case STRREF_NEW_GAME:       // New Game
                StartNewGame();
                break;
            case STRREF_LOAD_GAME:       // Load Game
                SetVisible(FALSE);
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOAD, 0);
                ((CPanelLoad*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOAD))->SetInGame(false);
                break;
            case STRREF_SAVE_GAME:       // Save Game
                SetVisible(FALSE);
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_SAVE, 0);
                break;
            case STRREF_OPTIONS:       // Options
                SetVisible(FALSE);
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
                break;
            case STRREF_MINIGAMES:       // Play Mini-games
                SetVisible(FALSE);
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_MINIGAME, 0);
                break;
            case STRREF_JOURNAL:       // Journal
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_JOURNAL, 0);
                break;
            case 0:
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_MODULE_LOAD, 0);
                break;
            case STRREF_CHARACTER:       // Character
                break;
            case STRREF_STYLES:      // Styles
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_STYLE, 0);
                break;
            case STRREF_JIN_LIN:      // Jin Lin
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_AREA_MAP, 0);
                break;
            case STRREF_CHARACTER_RECORD:      // Character Record
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CHARACTER_SELECT, 0);
                break;
            case STRREF_CREDITS:     // Game Credits
                if (SettingsSerializer::GetSetting("Render", "NoMovies", 0, false, true))
                {
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                    CPanelConfirmation* pConfirmation = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                    EXOASSERT(pConfirmation != NULL);
                    pConfirmation->SetTextLabel(STRREF_CREDITS_DISABLED);
                    pConfirmation->HideCancelButton(TRUE);
                }
                else
                {
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
                    {
                        CExoString sMovie("creditmovie");
                        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetMovieName(sMovie);
                    }
                    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_bThreadedMovie = FALSE;
                    g_pAppBase->m_bPlayingMovie = TRUE;
                    UpdateScreen(FALSE, TRUE);
                    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
                    g_pAppBase->m_bPlayingMovie = FALSE;
                }
                g_pExoSound->Pause(FALSE);
                CGuiManager::m_MouseInfo.ShowMouseCursor();
                break;
            case STRREF_TRAILER:    // Play Trailer
                g_pAppBase->ActivateAttractMode();
                break;
            case STRREF_EXIT:    // Exit
                Exit(pControl, nParam);
                break;
            case STRREF_GAME_DEMOS:     // Game Demos
                g_pAppBase->SetRebootInfo(new CRebootInfoDemos, FALSE);
                break;
            default:
                return;
            }
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_START_SCENE);
        }
        else
        {
            if (!m_bMenuShown)
            {
                m_pManager->PlayGuiSound(GUI_SOUND_A_BUTTON);
                if (Kiosk)
                {
                    ShowMenu(TRUE, 0.25f);
                    return;
                }
                WIN32_FIND_DATA cFindData;
                HANDLE hFind = FindFirstFile("C:\\test\\JadeEmpire\\SavedGames\\*", &cFindData);
                int nFiles = 0;
                if (hFind != INVALID_HANDLE_VALUE)
                {
                    do
                    {
                        nFiles++;
                    }
                    while (FindNextFile(hFind, &cFindData));
                    FindClose(hFind);
                }
                ULARGE_INTEGER nFreeBytes;
                GetDiskFreeSpaceEx("C:\\", &nFreeBytes, NULL, NULL);
                if (!m_bDiskSpaceChecked && nFreeBytes.QuadPart < MENU_MIN_FREE_DISK_SPACE)
                {
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                    int nNeeded = MENU_FREE_DISK_SPACE_NEEDED - nFreeBytes.LowPart;
                    g_pExoBase->GetTlkTable()->SetCustomToken(0, CExoString(nNeeded));
                    CPanelConfirmation* pConfirmation = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                    pConfirmation->SetTextLabel(STRREF_NO_DISK_SPACE);
                    pConfirmation->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMenu::OnDiskFullConfirm);
                    m_bDiskSpaceChecked = TRUE;
                    return;
                }
                else if (!m_bDiskSpaceChecked && nFiles + CPanelSave::MAXAUTOSAVESLOTS + 1 > MENU_MAX_SAVE_FILES)
                {
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                    g_pExoBase->GetTlkTable()->SetCustomToken(0, CExoString(nFiles + CPanelSave::MAXAUTOSAVESLOTS + 1 - MENU_MAX_SAVE_FILES));
                    CPanelConfirmation* pConfirmation = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                    pConfirmation->SetTextLabel(STRREF_NO_DISK_SPACE_MINIGAME);
                    pConfirmation->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMenu::OnDiskFullConfirm);
                    m_bDiskSpaceChecked = TRUE;
                    return;
                }
                else if (E3)
                {
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_E3_START, 0);
                    ShowTitleControls(FALSE);
                }
                else
                {
                    ShowMenu(TRUE, 0.25f);
                }
            }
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

// PC 0x00569F60
void CPanelMenu::Exit(CGuiControl* pControl, long nParam)
{
    if (nParam < -1 || nParam > 1 || nParam > 0)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pConfirmation = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
        EXOASSERT(pConfirmation != NULL);
        pConfirmation->SetTextLabel(STRREF_CONFIRM_QUIT);
        pConfirmation->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMenu::OnQuitConfirmation);
        pConfirmation->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelMenu::OnQuitConfirmation);
        pConfirmation->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMenu::OnQuitConfirmation);
        pConfirmation->m_btnNo.AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelMenu::OnQuitCancel);
    }
}

// PC 0x005698B0
void CPanelMenu::OnQuitCancel(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        CGuiPanel* pConfirmation = g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
        g_pAppBase->GetGuiManager()->DeletePanel(pConfirmation);
    }
}

// PC 0x005698E0
void CPanelMenu::OnQuitConfirmation(CGuiControl* pControl, long nParam)
{
    g_pAppBase->SetRebootInfo(new CRebootInfo(REBOOT_TYPE_AUTO_LOAD), FALSE);
}

void CPanelMenu::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam >= 1)
    {
        g_pExoSound->Play2DOneShotCue("gui_button_b", SOUND_CUE_DEFAULT_FLAGS);
        if (m_bMenuShown)
        {
            ShowMenu(FALSE, 0.5f);
            m_lblLegend.m_cText.m_cParams.SetStrRef(STRREF_CLICK_TO_BEGIN);
            m_lblLegends.m_cText.m_cParams.SetStrRef(STRREF_CLICK_TO_BEGIN);
        }
    }
}

void CPanelMenu::OnStartAttractModeButton(CGuiControl* pControl, long nParam)
{
    if (nParam >= 1)
    {
        g_pAppBase->ActivateAttractMode();
    }
}

// PC 0x00569940
void CPanelMenu::OnNewGameConfirmation(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        CExoString sImage;
        sImage.Format(MENU_RESOURCE_IMAGE);
        if (g_pExoResMan->GetResourceImageFileState(sImage) != RESOURCE_IMAGE_FILE_LOADED)
        {
            g_pExoResMan->AddResourceImageFile(sImage, TRUE, TRUE, TRUE);
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_HIDE_LOAD, 0);
            CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
            CPanelHideLoad* pHideLoad = (CPanelHideLoad*)pManager->GetPanel(PANEL_HIDE_LOAD);
            pHideLoad->Run(1.5f, TRUE);
        }
        else
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_HIDE_LOAD, 0);
            CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
            CPanelHideLoad* pHideLoad = (CPanelHideLoad*)pManager->GetPanel(PANEL_HIDE_LOAD);
            pHideLoad->Run(0.25f, TRUE);
        }
        m_bStartingNewGame = TRUE;
    }
}

// PC 0x0056A020
void CPanelMenu::OnControlSelect(CGuiControl* pControl, long nParam)
{
    if (nParam > 0 && pControl->AsButton() != NULL)
    {
        int nItem = pControl->GetUserData();
        int nSelected = m_lbButtons.GetSelectedItem();
        const CExoArrayList<CMenuItem>& lItems = aButtonStrRefPreGame;
        m_lblHelp.m_cText.m_cParams.SetStrRef(lItems[nItem].m_nHelpStrRef);
        m_nLastUsedButtonIndex = nSelected;
    }
}

// PC 0x00569A40
void CPanelMenu::StartNewGame()
{
    if (g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pConfirmation = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
        pConfirmation->SetTextLabel(STRREF_CONFIRM_NEW_GAME);
        pConfirmation->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMenu::OnNewGameConfirmation);
        pConfirmation->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelMenu::OnNewGameConfirmation);
    }
    else
    {
        OnNewGameConfirmation(NULL, 1);
    }
}

// PC 0x0056A090
void CPanelMenu::ShowMenu(BOOL bShow, float fDelay)
{
    if (bShow != m_bMenuShown)
    {
        CGuiExtent cTitleExtent;
        float fListTo;
        float fListDelay;

        m_bMenuShown = bShow;
        float fListAlpha = m_lbButtons.m_cBorder.m_cParams.m_fHilightAlpha;
        if (bShow)
        {
            cTitleExtent = s_cShowMenuTitle;
            cTitleExtent.m_nTop = m_lbButtons.m_cExtent.m_nTop - cTitleExtent.m_nHeight;
            fListTo = 1.0f;
            SetActiveControl(&m_lbButtons, FALSE);
            fListDelay = fDelay;
        }
        else
        {
            cTitleExtent = s_cHideMenuTitle;
            fListTo = 0.0f;
            SetActiveControl(&m_lblTitle, FALSE);
            fListDelay = 0.0f;
        }

        float fHalfDelay = fDelay * 0.5f;
        m_lblTitle.AddEventFade(m_lblTitle.m_cBorder.m_cParams.m_fHilightAlpha, 0.0f, 0.05f, fHalfDelay, 0.0f, GUI_EVENT_TYPE_REPLACE);
        m_lblTitle.m_cEventScheduler.AddEventMove(m_lblTitle.m_cExtent, cTitleExtent, 0.0f, fHalfDelay, GUI_EVENT_TYPE_REPLACE);
        m_lblTitle.AddEventFade(0.0f, 1.0f, 0.05f, fHalfDelay, fHalfDelay, GUI_EVENT_TYPE_APPEND);
        m_lbButtons.AddEventFade(fListAlpha, fListTo, 0.01f, fDelay, fListDelay, GUI_EVENT_TYPE_REPLACE);

        if (!bShow)
        {
            m_lblHelp.m_cText.m_cParams.SetStrRef(STRREF_WEB_SITE);
        }
        else
        {
            OnControlSelect(m_lbButtons.GetSelectedControl(), 1);
        }

        m_lblLegend.SetVisible(!bShow);
        m_lblLegends.SetVisible(!bShow);
    }
}

// PC 0x0056ACD0
void CPanelMenu::InitMenuItems()
{
    aButtonStrRefPreGame.num = 0;
    if (Kiosk)
    {
        aButtonStrRefPreGame.Add(CMenuItem(STRREF_NEW_GAME, STRREF_NEW_GAME_DESC));         // New Game
        aButtonStrRefPreGame.Add(CMenuItem(STRREF_TRAILER, STRREF_TRAILER_DESC));    // Play Trailer
        aButtonStrRefPreGame.Add(CMenuItem(STRREF_EXIT, STRREF_EXIT_DESC));     // Exit
    }
    else
    {
        aButtonStrRefPreGame.Add(CMenuItem(STRREF_NEW_GAME, STRREF_NEW_GAME_DESC));         // New Game
        aButtonStrRefPreGame.Add(CMenuItem(STRREF_LOAD_GAME, STRREF_LOAD_GAME_DESC));         // Load Game
        aButtonStrRefPreGame.Add(CMenuItem(STRREF_MINIGAMES, STRREF_MINIGAMES_DESC));         // Play Mini-games
        aButtonStrRefPreGame.Add(CMenuItem(STRREF_OPTIONS, STRREF_OPTIONS_DESC));         // Options
        aButtonStrRefPreGame.Add(CMenuItem(STRREF_CREDITS, STRREF_CREDITS_DESC));      // Game Credits
        aButtonStrRefPreGame.Add(CMenuItem(STRREF_EXIT, STRREF_EXIT_DESC));     // Exit
    }
}

// PC 0x0056A240
void CPanelMenu::LoadRoom()
{
    CExoString sRoom = GetRoomToLoad();
    m_pRoom = NULL;
    CGuiScene* pScene = m_cSceneView.GetScene();
    if (pScene->LoadLayout(sRoom))
    {
        for (int nRoom = 0; nRoom < pScene->m_nRooms; nRoom++)
        {
            if (pScene->ActivateCameraParms(pScene->GetRooms() == NULL ? NULL : &pScene->m_pRooms[nRoom]))
            {
                m_pRoom = pScene->GetRooms() == NULL ? NULL : &pScene->m_pRooms[nRoom];
                return;
            }
        }
        Vector vCameraPosition(-28.169f, -29.261f, -15.276f);
        pScene->PointCameraAtPosition(Vector(-15.505f, -28.676f, 13.18f), 0.0f, &vCameraPosition);
        CAurCamera* pCamera = pScene->m_pCamera;
        CAurScene* pAurScene = pScene->m_pScene;
        pAurScene->SetSceneFocus(pCamera->GetPosition());
    }
}

// PC 0x00569AC0
void CPanelMenu::ShowTitleControls(BOOL bShow)
{
    m_lblTitle.SetVisible(bShow);
    m_lblHelp.SetVisible(bShow);
    m_lblLegend.SetVisible(bShow);
    m_lblLegends.SetVisible(bShow);
    m_lblLogos.SetVisible(bShow);
}

// PC 0x00569B30
void CPanelMenu::OnDiskFullConfirm(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        CRebootInfo* pRebootInfo = new CRebootInfo(REBOOT_TYPE_DISK_FULL);
        g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
    }
}

void CPanelMenu::KioskShowMenu()
{
    CRebootInfoNewGame* pNewGame = new CRebootInfoNewGame;
    pNewGame->m_nAppearance = 0;
    pNewGame->m_nGender = 1;
    pNewGame->SetGamepad(g_pAppBase->GetXbInput()->GetActiveGamepad(0));
    pNewGame->m_nBody = 100;
    pNewGame->m_nMind = 100;
    pNewGame->m_nSpirit = 100;
    pNewGame->m_nHealth = 100;
    pNewGame->m_nFocus = 100;
    pNewGame->m_nChi = 100;
    pNewGame->m_nStyle1 = 0;
    pNewGame->m_nStyle2 = 0;
    pNewGame->m_sName = CExoString("Zippy the Wonder Slug");
    g_pAppBase->SetRebootInfo(pNewGame, FALSE);
}

// PC 0x00569B90
void CPanelMenu::PostCreation()
{
    static BOOL boShown = FALSE;

    if (!boShown)
    {
        boShown = TRUE;
        if (!m_bSkipIntro)
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_ESRB, 0);
        }
        else
        {
            g_pExoSound->SetMusicState(MENU_MUSIC_STATE, FALSE, FALSE);
        }
    }
}

// PC 0x00569BE0
CExoString CPanelMenu::GetRoomToLoad()
{
    int nChapter = g_pAppBase->GetGameOptions()->m_nShellChapter;
    C2DA* p2DA = new C2DA("startrooms", FALSE);
    p2DA->Load2DArray();

    int nRows = p2DA->GetNumRows();
    if (nChapter > nRows)
    {
        nChapter = nRows;
    }
    nChapter--;

    CExoString sRoom;
    p2DA->GetCExoStringEntry(nChapter, 1, &sRoom);

    if (p2DA->GetINTEntry(nChapter, 2))
    {
        m_lbButtons.m_cBorder.SetFillImage(m_cListBackground);
    }
    else
    {
        m_lbButtons.m_cBorder.SetFillImage("");
    }

    if (Kiosk)
    {
        sRoom = "AUI2";
    }

    delete p2DA;
    return sRoom;
}

// PC 0x00569D50
void CPanelMenu::Update(float fElapsed)
{
    CGuiPanel::Update(fElapsed);

    if (m_bStartingNewGame)
    {
        CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
        if (pManager->GetPanel(PANEL_HIDE_LOAD) == NULL)
        {
            CExoString sImage;
            sImage.Format(MENU_RESOURCE_IMAGE);
            if (g_pExoResMan->GetResourceImageFileState(sImage) != RESOURCE_IMAGE_FILE_LOADED)
            {
                g_pExoResMan->AddResourceImageFile(sImage, FALSE, TRUE, TRUE);
            }
            g_pAppBase->GetGuiManager()->GetPanel(PANEL_MENU)->SetVisible(FALSE);
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_CHARACTER_SELECT, 0);
            m_bStartingNewGame = FALSE;
        }
    }
}

// PC 0x00569E60
void CPanelMenu::ReloadRoomParameters()
{
    if (m_pRoom == NULL || !m_cSceneView.GetScene()->ActivateCameraParms(m_pRoom))
    {
        m_pRoom = m_cSceneView.GetScene()->ActivateCameraParms();
    }
}

BOOL CPanelMenu::DemosExist()
{
    HANDLE hFile = CreateFile("d:\\demo\\default.xbe", GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_FLAG_NO_BUFFERING | FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        return FALSE;
    }
    CloseHandle(hFile);
    return TRUE;
}

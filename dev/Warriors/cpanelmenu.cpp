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



CExoArrayList<CPanelMenu::CMenuItem> CPanelMenu::aButtonStrRefPreGame;
int CPanelMenu::m_nLastUsedButtonIndex = 0;

// The place of the title when the menu is shown and when it is hidden
static int s_anTitleExtentShown[4] = { 54, 158, 256, 64 };
static int s_anTitleExtentHidden[4] = { 134, 159, 372, 93 };

// PC 0x0056ADC0
CPanelMenu::CPanelMenu(CManagerWarriors* pManager, int bSkipIntro)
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
    CGuiControl* pProto = m_lbButtons.m_pProtoItem;
    const CExoArrayList<CMenuItem>& lItems = aButtonStrRefPreGame;
    unsigned int nItems = lItems.num;

    for (unsigned int nItem = 0; nItem < nItems; nItem++)
    {
        CGuiButton* pButton = new CGuiButton;

        pButton->Initialize(cExtent, (CGuiButton*)pProto);
        pButton->m_cText.m_cParams.SetStrRef(lItems[nItem].m_nStrRef);
        cExtent.m_nHeight = MENU_BUTTON_HEIGHT;
        pButton->SetExtent(cExtent);
        pButton->m_nClickSound = 0;
        pButton->m_nFocusSound = 4;
        pButton->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMenu::OnSelectButton);
        pButton->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMenu::OnSelectButton);
        pButton->AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelMenu::Exit);
        pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMenu::OnControlSelect);
        pButton->m_cText.m_cParams.SetAlignment((pButton->m_cText.m_cParams.m_nAlignment & 7) | 0x10);
        lButtons.Add(pButton);
        pButton->m_nUserData = nItem;
        nHeight += MENU_BUTTON_HEIGHT;
    }

    m_lbButtons.AddControls(lButtons, TRUE, FALSE, FALSE, TRUE);
    CGuiExtent cListExtent(m_lbButtons.m_cExtent.m_nLeft, m_lbButtons.m_cExtent.m_nTop,
                           m_lbButtons.m_cExtent.m_nWidth, nHeight);
    m_lbButtons.SetExtent(cListExtent);

    if (Kiosk || g_pAppBase->m_nMainMenuSelection < 0)
    {
        m_lbButtons.SetSelectedControl(0, FALSE);
    }
    else
    {
        m_lbButtons.SetSelectedControl(g_pAppBase->m_nMainMenuSelection, FALSE);
    }

    g_pAppBase->m_bInMainMenu = TRUE;
    m_bMenuShown = FALSE;
    ShowMenu(TRUE, 0.0f);
    m_bSkipIntro = bSkipIntro;
    m_bDiskSpaceChecked = FALSE;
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
        g_pAppBase->m_nMainMenuSelection = m_lbButtons.m_nSelectedItem;
        E3 = FALSE;

        if (pControl->AsButton() != NULL)
        {
            if (m_lbButtons.m_cBorder.m_cParams.m_fHilightAlpha != 1.0f)
            {
                return;
            }

            switch (((CGuiButton*)pControl)->m_cText.m_cParams.m_nStrRef)
            {
            case 111:       // New Game
                StartNewGame();
                break;
            case 112:       // Load Game
                SetVisible(FALSE);
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOAD, 0);
                ((CPanelLoad*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOAD))->m_bInGame = false;
                break;
            case 128:       // Save Game
                SetVisible(FALSE);
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_SAVE, 0);
                break;
            case 116:       // Options
                SetVisible(FALSE);
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
                break;
            case 114:       // Play Mini-games
                SetVisible(FALSE);
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_MINIGAME, 0);
                break;
            case 192:       // Journal
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_JOURNAL, 0);
                break;
            case 0:
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_MODULE_LOAD, 0);
                break;
            case 345:       // Character
                break;
            case 5662:      // Styles
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_STYLE, 0);
                break;
            case 5560:      // Jin Lin
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_AREA_MAP, 0);
                break;
            case 4922:      // Character Record
                g_pAppBase->GetGuiManager()->DeletePanel(PANEL_TITLE_SCREEN);
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CHARACTER_SELECT, 0);
                break;
            case 15709:     // Game Credits
                if (SettingsSerializer::GetSetting("Render", "NoMovies", 0, false, true))
                {
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                    CPanelConfirmation* pConfirmation = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                    EXOASSERT(pConfirmation != NULL);
                    pConfirmation->SetTextLabel(130644);
                    pConfirmation->HideCancelButton(TRUE);
                }
                else
                {
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
                    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->AddMovie("creditmovie");
                    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_bThreadedMovie = FALSE;
                    g_pAppBase->m_bPlayingMovie = TRUE;
                    UpdateScreen(FALSE, TRUE);
                    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
                    g_pAppBase->m_bPlayingMovie = FALSE;
                }
                g_pExoSound->Pause(FALSE);
                CGuiManager::m_MouseInfo.ShowMouseCursor();
                break;
            case 118806:    // Play Trailer
                g_pAppBase->ActivateAttractMode();
                break;
            case 112745:    // Exit
                Exit(pControl, nParam);
                break;
            case 16590:     // Game Demos
                g_pAppBase->SetRebootInfo(new CRebootInfoDemos, FALSE);
                break;
            default:
                return;
            }
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_START_SCENE);
        }
        else
        {
            if (m_bMenuShown)
            {
                return;
            }
            m_pManager->PlayGuiSound(0);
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
                g_pExoBase->GetTlkTable()->SetCustomToken(0, CExoString((int)(MENU_FREE_DISK_SPACE_NEEDED - nFreeBytes.LowPart)));
                CPanelConfirmation* pConfirmation = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                pConfirmation->SetTextLabel(122686);
                pConfirmation->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMenu::OnDiskFullConfirm);
                m_bDiskSpaceChecked = TRUE;
            }
            else if (!m_bDiskSpaceChecked && nFiles + CPanelLoad::MAX_SAVE_GAMES + 1 > MENU_MAX_SAVE_FILES)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                g_pExoBase->GetTlkTable()->SetCustomToken(0, CExoString(nFiles + CPanelLoad::MAX_SAVE_GAMES + 1 - MENU_MAX_SAVE_FILES));
                CPanelConfirmation* pConfirmation = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
                pConfirmation->SetTextLabel(104773);
                pConfirmation->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMenu::OnDiskFullConfirm);
                m_bDiskSpaceChecked = TRUE;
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

// PC 0x0056A240
void CPanelMenu::LoadRoom()
{
    CExoString sRoom = GetRoomToLoad();
    m_pRoom = NULL;
    CGuiScene* pScene = m_cSceneView.m_pScene;
    if (pScene->LoadLayout(sRoom))
    {
        for (int nRoom = 0; nRoom < pScene->m_nRooms; nRoom++)
        {
            if (pScene->ActivateCameraParms(pScene->m_pRooms ? &pScene->m_pRooms[nRoom] : NULL))
            {
                m_pRoom = pScene->m_pRooms ? &pScene->m_pRooms[nRoom] : NULL;
                return;
            }
        }
        Vector vCameraPosition(-28.169f, -29.261f, -15.276f);
        pScene->PointCameraAtPosition(Vector(-15.505f, -28.676f, 13.18f), 0.0f, &vCameraPosition);
        CAurScene* pAurScene = pScene->m_pScene;
        pAurScene->SetSceneFocus(pScene->m_pCamera->GetPosition());
    }
}

// PC 0x0056ACD0
void CPanelMenu::InitMenuItems()
{
    CMenuItem cItem;
    aButtonStrRefPreGame.num = 0;
    cItem.m_nStrRef = 111;          // New Game
    cItem.m_nHelpStrRef = 1564;
    if (Kiosk)
    {
        aButtonStrRefPreGame.Add(cItem);
        cItem.m_nStrRef = 118806;   // Play Trailer
        cItem.m_nHelpStrRef = 118807;
    }
    else
    {
        aButtonStrRefPreGame.Add(cItem);
        cItem.m_nStrRef = 112;      // Load Game
        cItem.m_nHelpStrRef = 1567;
        aButtonStrRefPreGame.Add(cItem);
        cItem.m_nStrRef = 114;      // Play Mini-games
        cItem.m_nHelpStrRef = 1568;
        aButtonStrRefPreGame.Add(cItem);
        cItem.m_nStrRef = 116;      // Options
        cItem.m_nHelpStrRef = 2102;
        aButtonStrRefPreGame.Add(cItem);
        cItem.m_nStrRef = 15709;    // Game Credits
        cItem.m_nHelpStrRef = 33212;
    }
    aButtonStrRefPreGame.Add(cItem);
    cItem.m_nStrRef = 112745;       // Exit
    cItem.m_nHelpStrRef = 26368;
    aButtonStrRefPreGame.Add(cItem);
}

// PC 0x00569F60
void CPanelMenu::Exit(CGuiControl* pControl, long nParam)
{
    if (nParam < -1 || nParam > 1 || nParam > 0)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pConfirmation = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
        EXOASSERT(pConfirmation != NULL);
        pConfirmation->SetTextLabel(130248);
        pConfirmation->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMenu::OnQuitConfirmation);
        pConfirmation->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelMenu::OnQuitConfirmation);
        pConfirmation->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMenu::OnQuitConfirmation);
        pConfirmation->m_btnNo.AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelMenu::OnQuitCancel);
    }
}

// PC 0x0056A020
void CPanelMenu::OnControlSelect(CGuiControl* pControl, long nParam)
{
    if (nParam > 0 && pControl->AsButton() != NULL)
    {
        int nItem = pControl->m_nUserData;
        int nSelected = m_lbButtons.m_nSelectedItem;
        const CExoArrayList<CMenuItem>& lItems = aButtonStrRefPreGame;
        m_lblHelp.m_cText.m_cParams.SetStrRef(lItems[nItem].m_nHelpStrRef);
        m_nLastUsedButtonIndex = nSelected;
    }
}

// PC 0x0056A090
void CPanelMenu::ShowMenu(int bShow, float fDelay)
{
    if (bShow != m_bMenuShown)
    {
        float fListAlpha = m_lbButtons.m_cBorder.m_cParams.m_fHilightAlpha;
        CGuiExtent cTitleExtent;
        float fListTo;
        float fListDelay;

        m_bMenuShown = bShow;
        if (bShow)
        {
            cTitleExtent.m_nLeft = s_anTitleExtentShown[0];
            cTitleExtent.m_nTop = s_anTitleExtentShown[1];
            cTitleExtent.m_nWidth = s_anTitleExtentShown[2];
            cTitleExtent.m_nHeight = s_anTitleExtentShown[3];
            cTitleExtent.m_nTop = m_lbButtons.m_cExtent.m_nTop - s_anTitleExtentShown[3];
            fListTo = 1.0f;
            SetActiveControl(&m_lbButtons, FALSE);
            fListDelay = fDelay;
        }
        else
        {
            cTitleExtent.m_nLeft = s_anTitleExtentHidden[0];
            cTitleExtent.m_nTop = s_anTitleExtentHidden[1];
            cTitleExtent.m_nWidth = s_anTitleExtentHidden[2];
            cTitleExtent.m_nHeight = s_anTitleExtentHidden[3];
            fListTo = 0.0f;
            SetActiveControl(&m_lblTitle, FALSE);
            fListDelay = 0.0f;
        }

        float fHalfDelay = fDelay * 0.5f;
        m_lblTitle.m_cEventScheduler.AddEventFade(m_lblTitle.m_cBorder.m_cParams.m_fHilightAlpha, 0.0f, 0.05f, fHalfDelay, 0.0f, GUI_EVENT_TYPE_REPLACE);
        m_lblTitle.m_cEventScheduler.AddEventMove(m_lblTitle.m_cExtent, cTitleExtent, 0.0f, fHalfDelay, GUI_EVENT_TYPE_REPLACE);
        m_lblTitle.m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, fHalfDelay, fHalfDelay, GUI_EVENT_TYPE_APPEND);
        m_lbButtons.m_cEventScheduler.AddEventFade(fListAlpha, fListTo, 0.01f, fDelay, fListDelay, GUI_EVENT_TYPE_REPLACE);

        if (!bShow)
        {
            m_lblHelp.m_cText.m_cParams.SetStrRef(115425);
        }
        else
        {
            OnControlSelect(m_lbButtons.GetSelectedControl(), 1);
        }

        m_lblLegend.SetEnabledFlag(!bShow);
        m_lblLegends.SetEnabledFlag(!bShow);
    }
}

// PC 0x0056A410
CPanelMenu::~CPanelMenu()
{
    aButtonStrRefPreGame.SetSize(0);

    CExoString sImage;
    sImage.Format(MENU_RESOURCE_IMAGE);
    if (g_pExoResMan->GetResourceImageFileState(sImage) == CExoResMan::ASYNC_MODULE_IMAGE_LOADED)
    {
        g_pExoResMan->RemoveResourceImageFile(sImage);
    }
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_HELP_BAR);
}

// PC 0x00569A40
void CPanelMenu::StartNewGame()
{
    if (g_pAppBase->GetGuiManager()->m_bGameSceneSaved)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pConfirmation = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
        pConfirmation->SetTextLabel(122);
        pConfirmation->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMenu::OnNewGameConfirmation);
        pConfirmation->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelMenu::OnNewGameConfirmation);
    }
    else
    {
        OnNewGameConfirmation(NULL, 1);
    }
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

// PC 0x00569AC0
void CPanelMenu::ShowTitleControls(int bShow)
{
    m_lblTitle.SetEnabledFlag(bShow);
    m_lblHelp.SetEnabledFlag(bShow);
    m_lblLegend.SetEnabledFlag(bShow);
    m_lblLegends.SetEnabledFlag(bShow);
    m_lblLogos.SetEnabledFlag(bShow);
}

// PC 0x005698E0
void CPanelMenu::OnQuitConfirmation(CGuiControl* pControl, long nParam)
{
    g_pAppBase->SetRebootInfo(new CRebootInfo(REBOOT_TYPE_AUTO_LOAD), FALSE);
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

// PC 0x00569940
void CPanelMenu::OnNewGameConfirmation(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        CExoString sImage;
        sImage.Format(MENU_RESOURCE_IMAGE);
        if (g_pExoResMan->GetResourceImageFileState(sImage) != CExoResMan::ASYNC_MODULE_IMAGE_LOADED)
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
    int nRow = nChapter - 1;

    CExoString sRoom;
    p2DA->GetCExoStringEntry(nRow, 1, &sRoom);

    int bListBackground;
    if (p2DA->GetINTEntry(nRow, 2, &bListBackground) && bListBackground)
    {
        m_lbButtons.m_cBorder.m_cParams.SetFillImage(m_cListBackground);
    }
    else
    {
        m_lbButtons.m_cBorder.m_cParams.SetFillImage("");
    }

    if (Kiosk)
    {
        sRoom = "AUI2";
    }

    delete p2DA;
    return sRoom;
}

// PC 0x00569B90
void CPanelMenu::PostCreation()
{
    static int boShown = FALSE;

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
            if (g_pExoResMan->GetResourceImageFileState(sImage) != CExoResMan::ASYNC_MODULE_IMAGE_LOADED)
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
    if (m_pRoom == NULL || !m_cSceneView.m_pScene->ActivateCameraParms(m_pRoom))
    {
        m_pRoom = m_cSceneView.m_pScene->ActivateCameraParms();
    }
}

#include "swguimainmenu.h"
#include "aurcamera.h"
#include "partytables.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "exoresman.h"
#include "exobase.h"
#include "exotlktable.h"
#include "netlayer.h"
#include "nwmessage.h"
#include "serverexoapp.h"
#include "worldtimer.h"
#include "guiingame.h"
#include "swguiclassselection.h"
#include "swguisaveload.h"
#include "swguimainmenu.h"
#include "swguioptions.h"
#include "swguiportraitchargen.h"
#include "nwcanimbase.h"
#include "aurscene.h"

#define SWGUIMAINMENU_DEBUG 0

static inline void TraceMainMenu();

#define SWGUIMAINMENU_HOLD() TraceMainMenu()

#ifndef _XBOX
void CSWGuiMainMenu::Draw(float fElapsed)  // PC 0x0067AC10
{
    CSWGuiPanel::Draw(fElapsed);
    int nDrawCount = m_nDrawCount;
    if (nDrawCount > 4)
    {
        m_bReady = TRUE;
        return;
    }
    m_nDrawCount = ++nDrawCount;
}
#endif

#ifndef _XBOX
void CSWGuiMainMenu::LoadFromLayout(CSWGuiManager* pManager)  // PC 0x0067ACE0
{
    SWGUIMAINMENU_HOLD();
    {
        CResRef cLayout("mainmenu");
        StartLoadFromLayout(cLayout);
    }
#ifndef _XBOX
    m_bPositioned = 1;
#endif
    InitControl(m_lbModules, "LB_MODULES", TRUE);
    InitControl(m_btnExit, "BTN_EXIT", TRUE);
    InitControl(m_btnWarp, "BTN_WARP", TRUE);
    InitControl(m_view3D, "LBL_3DVIEW", TRUE);
    InitControl(m_btnNewGame, "BTN_NEWGAME", TRUE);
    InitControl(m_btnLoadGame, "BTN_LOADGAME", TRUE);
    InitControl(m_btnMovies, "BTN_MOVIES", TRUE);
    InitControl(m_btnOptions, "BTN_OPTIONS", TRUE);
    InitControl(m_lblNewContent, "LBL_NEWCONTENT", TRUE);
    InitControl(m_alblBackdrop[0], "LBL_GAMELOGO", TRUE);
    InitControl(m_alblBackdrop[1], "LBL_MENUBG", TRUE);
    StopLoadFromLayout();
}
#endif
// PC 0x0067AFB0  Xbox 0x000A05B0
void CSWGuiMainMenu::OnNewGamePicked(CSWGuiControl* pControl)
{
    SWGUIMAINMENU_HOLD();
#ifndef _XBOX
    if (m_nExitState != EXITSTATE_DELETE)
    {
        if (m_bReady)
#endif
        {
#ifdef _XBOX
            BOOL bSelected = pControl->m_bSelected;
            if (bSelected)
#else
            if (pControl->m_bSelected)
#endif
            {
                CSWPartyTable::ResetCurrentSessionStartTime();
                CExoIni cIni;
#ifdef _XBOX
                CExoString sStartModule;
                CExoString sModule;
                if (cIni.ReadIniEntry(sStartModule, "d:\\swplayer.ini", "Game Options",
                                      "NewCharStartLevel"))
                {
                    sModule = sStartModule;
                }
                else
                {
                    sModule = "END_M01AA";
                }
#else
                CExoString sUnused;
                CExoString sModule("END_M01AA");
#endif
                g_pExoResMan->AddResourceDirectory("MODULES:");
                if (!g_pExoResMan->Exists(sModule, RESTYPE_MOD) &&
                    !g_pExoResMan->Exists(sModule, RESTYPE_RIM))
                {
                    sModule = "END_M01AA";
                }
                g_pExoResMan->RemoveResourceDirectory("MODULES:");
                CSWGuiClassSelection* pSelection =
                    new CSWGuiClassSelection(m_pManager, sModule);
                m_pManager->AddPanel(pSelection, SWGUI_PANEL_FLAG_MODAL, TRUE);
                g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
                m_bDeferredRemoval = 0;
                m_nExitState = EXITSTATE_DELETE;
            }
        }
#ifndef _XBOX
    }
#endif
}
// PC 0x0067B1A0  Xbox 0x000A0820
void CSWGuiMainMenu::OnLoadSaveGame(CSWGuiControl* pControl)
{
    SWGUIMAINMENU_HOLD();
#ifndef _XBOX
    if (m_nExitState != EXITSTATE_DELETE)
    {
        if (m_bReady)
#endif
        {
#ifdef _XBOX
            BOOL bSelected = pControl->m_bSelected;
            if (bSelected)
#else
            if (pControl->m_bSelected)
#endif
            {
                CSWGuiSaveLoad* pSaveLoad = new CSWGuiSaveLoad(GetManager(), FALSE, TRUE);
                GetManager()->AddPanel(pSaveLoad, SWGUI_PANEL_FLAG_MODAL, TRUE);
                if (pSaveLoad->m_nExitState != EXITSTATE_DELETE)
                {
                    m_bDeferredRemoval = 0;
                    m_nExitState = EXITSTATE_DELETE;
                }
            }
        }
#ifndef _XBOX
    }
#endif
}
// PC 0x0067B250  Xbox 0x000A08C0
void CSWGuiMainMenu::OnMoviesPicked(CSWGuiControl* pControl)
{
    SWGUIMAINMENU_HOLD();
    CSWGuiTitleMovies* pMovies;
    CSWGuiTitleMovies* pNewMovies;
#ifndef _XBOX
    if (m_nExitState != EXITSTATE_DELETE)
    {
        if (m_bReady)
#endif
        {
#ifdef _XBOX
            BOOL bSelected = pControl->m_bSelected;
            if (bSelected)
#else
            if (pControl->m_bSelected)
#endif
            {
#ifdef _XBOX
                g_pAppManager->GetClientExoApp()->BusyWaitMenuMusic();
                pMovies = new CSWGuiTitleMovies(GetManager());
#else
                g_pAppManager->m_pClientExoApp->BusyWaitMenuMusic();
                pNewMovies = new CSWGuiTitleMovies(m_pManager);
                if (pNewMovies != NULL)
                {
                    pMovies = pNewMovies;
                }
                else
                {
                    pMovies = NULL;
                }
#endif
                m_pManager->AddPanel(pMovies, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
            }
        }
#ifndef _XBOX
    }
#endif
}
// PC 0x0067B2F0  Xbox 0x000A0950
void CSWGuiMainMenu::OnOptionsPicked(CSWGuiControl* pControl)
{
    SWGUIMAINMENU_HOLD();
    CSWGuiOptionsMain* pOptions;
    CSWGuiOptionsMain* pNewOptions;
    CSWGuiControl* pClickedControl;
#ifndef _XBOX
    if (m_nExitState != EXITSTATE_DELETE)
    {
        if (m_bReady)
#endif
        {
#ifdef _XBOX
            BOOL bSelected = pControl->m_bSelected;
            if (bSelected)
#else
            pClickedControl = pControl;
            if (pClickedControl->m_bSelected)
#endif
            {
#ifdef _XBOX
                pNewOptions = new CSWGuiOptionsMain(GetManager());
#else
                pNewOptions = new CSWGuiOptionsMain(m_pManager);
#endif
                if (pNewOptions != NULL)
                {
                    pOptions = pNewOptions;
                }
                else
                {
                    pOptions = NULL;
                }
                m_pManager->AddPanel(pOptions, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
            }
        }
#ifndef _XBOX
    }
#endif
}
// PC 0x0067B380  Xbox 0x000A09D0
void CSWGuiMainMenu::HandleInputEvent(int nEvent, int nState)
{
    SWGUIMAINMENU_HOLD();
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            if (m_nMenuState == 2)
            {
                m_lbModules.SetVisible(FALSE);
                m_view3D.SetVisible(TRUE);
                m_btnLoadGame.SetVisible(TRUE);
                m_btnMovies.SetVisible(TRUE);
                m_btnNewGame.SetVisible(TRUE);
                m_btnOptions.SetVisible(TRUE);
#ifdef _XBOX
                m_lblWarp.SetVisible(TRUE);
                m_lblY.SetVisible(TRUE);
#else
                m_btnExit.SetVisible(TRUE);
                m_btnWarp.SetVisible(TRUE);
#endif
                m_alblBackdrop[0].SetVisible(TRUE);
                m_alblBackdrop[1].SetVisible(TRUE);
                SetActiveControl(&m_btnNewGame, FALSE);
                m_nMenuState = 1;
            }
            break;
        case GUIEVENT_START_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x0067B450  Xbox 0x000A0AA0
void CSWGuiMainMenu::OnEnterButton(CSWGuiControl* pControl)
{
    SWGUIMAINMENU_HOLD();
    ((CSWGuiButton*)pControl)
        ->m_cText.m_cParams.SetColor(CGuiInGame::COLOR_YELLOW);
}
// PC 0x0067B470  Xbox 0x000A0AC0
void CSWGuiMainMenu::OnExitButton(CSWGuiControl* pControl)
{
    SWGUIMAINMENU_HOLD();
    ((CSWGuiButton*)pControl)
        ->m_cText.m_cParams.SetColor(CGuiInGame::COLOR_BLUE);
}

#ifdef _XBOX

#define SAVE_GAME_DRIVE 'U'
#define SAVE_GAME_BLOCKS_NEEDED 3202
void CSWGuiMainMenu::LaunchDashboard(CSWGuiControl* pControl)  // PC 0x0067B490  Xbox 0x000A0AE0
{
    LD_LAUNCH_DASHBOARD cLaunchData;

    if (!g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox->m_bAccepted)
    {
        cLaunchData.dwReason = XLD_LAUNCH_DASHBOARD_MEMORY;
        cLaunchData.dwContext = 0;
        cLaunchData.dwParameter1 = SAVE_GAME_DRIVE;
        cLaunchData.dwParameter2 = SAVE_GAME_BLOCKS_NEEDED;
        XLaunchNewImage(NULL, (PLAUNCH_DATA)&cLaunchData);
    }
}
#else
void CSWGuiMainMenu::LaunchDashboard(CSWGuiControl* pControl)  // PC 0x0067B490  Xbox 0x000A0AE0
{
    SWGUIMAINMENU_HOLD();
    g_pAppManager->m_pClientExoApp->ExitProgram();
}
// PC 0x0067B4A0
void CSWGuiMainMenu::OnQuitButtonPressed(CSWGuiControl* pControl)
{
    SWGUIMAINMENU_HOLD();
#ifndef _XBOX
    if (m_bReady)
#endif
    {
        if (m_nMenuState == 2)
        {
            HandleInputEvent(GUIEVENT_BACK_BUTTON, 1);
            return;
        }
        g_pAppManager->m_pClientExoApp->ExitProgram();
    }
}
#endif
// PC 0x0067B500  Xbox 0x000A0D70
CSWGuiMainMenu::~CSWGuiMainMenu()
{
    m_lbModules.ClearItems();
#ifdef _XBOX
    if (g_pExoResMan->Exists("MAINMENU", RESTYPE_RIM))
#else
    CResRef cMainMenu("MAINMENU");
    if (g_pExoResMan->Exists(cMainMenu, RESTYPE_RIM))
#endif
    {
        g_pExoResMan->m_bMainMenuImageLoaded = 1;
    }
}
// Dead code: not in the PC executable
void CSWGuiMainMenu::ClearListBox()
{
    m_lbModules.ClearItems();
}

#ifdef _XBOX

static BOOL s_bSaveSpaceChecked = FALSE;
// PC 0x0067B6C0  Xbox 0x000A1880
inline void CSWGuiMainMenu::OnPanelAdded()
{
    unsigned __int64 nFreeBytes;
    g_pExoResMan->GetFreeDiskSpace("SAVES:", &nFreeBytes);
    __int64 nFreeUnits = nFreeBytes >> 14;
    if (!s_bSaveSpaceChecked && nFreeUnits < 3202)
    {
        int nNeededUnits = abs((int)nFreeUnits - 3202);
        s_bSaveSpaceChecked = TRUE;
        CErrorMessageData cMessage;
        {
            CExoString sNeeded(nNeededUnits);
            g_pTlkTable->SetCustomToken(0, sNeeded);
        }
        cMessage.m_sMessage = g_pTlkTable->GetSimpleString(42141);
        g_pTlkTable->ParseStr(cMessage.m_sMessage);
        cMessage.m_bHideButtons = TRUE;
        cMessage.m_bAllowCancel = TRUE;
        cMessage.m_pCallbackObject = this;
        cMessage.m_pfnCallback = (CSWGuiHandler)&CSWGuiMainMenu::LaunchDashboard;
        DisplayErrorMessage(cMessage);
    }
}
#else
inline void CSWGuiMainMenu::OnPanelAdded()  // PC 0x0067B6C0  Xbox 0x000A1880
{
    unsigned __int64 nFreeBytes;
    g_pExoResMan->GetFreeDiskSpace("SAVES:", &nFreeBytes);
    __int64 nFreeUnits = nFreeBytes >> 14;
    __int64 nNeededUnits = 3200;
    CExoString sAutoSave;
    sAutoSave.Format("SAVES:%06d - %s", 1, "AUTOSAVE");
    BOOL bExists = g_pExoResMan->CreateDirectory2(sAutoSave) == FALSE;
    if (!bExists)
    {
        nNeededUnits = 4800;
        g_pExoResMan->NukeDirectory(sAutoSave, TRUE, TRUE);
    }
    nNeededUnits += 2;
    if (nNeededUnits > nFreeUnits)
    {
        float fNeededMB =
            (float)(int)((nNeededUnits - nFreeUnits) << 14) * 0.000001f;
        CGuiInGame* pInGame = g_pAppManager->GetClientExoApp()->GetInGameGui();
        CSWGuiMessageBox* pMessageBox = pInGame->m_pMessageBox;
        CExoString sMessage;
        CExoString sNeeded;
        sNeeded.Format("%2.3f", fNeededMB);
        g_pTlkTable->SetCustomToken(0, sNeeded);
        sMessage = g_pTlkTable->GetSimpleString(0xBB78);
        g_pTlkTable->ParseStr(sMessage);
        pMessageBox->SetAllowCancel(FALSE);
        pMessageBox->SetMessage(sMessage);
        pMessageBox->SetCallback(
            this, (CSWGuiHandler)&CSWGuiMainMenu::LaunchDashboard, NULL);
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
    else
    {
        g_pAppManager->GetClientExoApp()->ShowMouse(MOUSE_HIDE_ALL);
        return;
    }
}
#endif
// PC 0x0067B9D0
void CSWGuiMainMenu::OnModulePicked(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        CExoString sMessage;
        CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
        CSWPartyTable::ResetCurrentSessionStartTime();
        g_pAppManager->CreateServer(0);
        g_pAppManager->m_pClientExoApp->GetWorldTimer()->PauseWorldTimer();
        g_pAppManager->m_pServerExoApp->GetWorldTimer()->PauseWorldTimer();
        pClientExoApp->GetNetLayer()->StartConnectToSession(
            0, pClientExoApp->GetClientName(), "", 10,
            CNetLayer::CONNECTTYPE_PLAYER);
        pClientExoApp->GetSWCMessage()
            ->SendPlayerToServerStatus_RequestStatus();
        sMessage.Format("%c%s.%s %s", 's', "Module", "Load",
                        m_lstModules.element[m_lbModules.m_nSelectedItem].CStr());
        pClientExoApp->GetNetLayer()->SendMessageToPlayer(
            CNetLayer::PLAYERID_SERVER, (unsigned char*)sMessage.CStr(),
            sMessage.GetLength(), 0);
        pClientExoApp->SetPlayerCharacterName("test");
        pClientExoApp->SetInputClass(INPUT_CLASS_GAME, TRUE);
        pClientExoApp->DisableInput();
        pClientExoApp->SetLoadMusic(pClientExoApp->GetLoadMusicByModuleName(
            m_lstModules.element[m_lbModules.m_nSelectedItem]));
        pClientExoApp->SetLoadScreenByModuleName(m_lstModules.element[m_lbModules.m_nSelectedItem]);
        pClientExoApp->ShowLoadScreen(TRUE, TRUE, FALSE);
        pClientExoApp->SetLoadScreenHint(
            pClientExoApp->GetNextLoadScreenHintSTRREF(
                m_lstModules.element[m_lbModules.m_nSelectedItem], 0));
        DeleteModuleList();
        m_lbModules.ClearItems();
        m_bDeferredRemoval = 0;
        m_nExitState = EXITSTATE_DELETE;
        g_pAppManager->m_pClientExoApp->GetInGameGui()
            ->SetGlobalUnpauseableState(TRUE);
    }
}
// PC 0x0067B930
void CSWGuiMainMenu::DeleteModuleList()
{
    if (SWGUIMAINMENU_DEBUG)
    {
        CErrorMessageData cMessage;
    }
    while (m_lstModules.num > 0)
    {
        m_lstModules.DelIndex(0);
    }
    m_lstModules.SetSize(0);
    m_lstModules.num = 0;
}
// PC 0x0067BC40
void CSWGuiMainMenu::PopulateModules()
{
    CExoString sModule;
    CExoString sRim;
    CExoString sMod;
    CExoArrayList<CExoString> lstRims;
    CExoArrayList<CExoString> lstMods;
    CExoArrayList<CExoString> lstUnusedRims;
    CExoArrayList<CExoString> lstUnusedMods;
    CExoArrayList<CSWGuiControl*> lstControls;
    int nRim = 0;
    int nMod = 0;
    CSWGuiExtent cExtent = m_lbModules.m_cItemExtent;
    CExoString sUnused;

    g_pExoBase->GetDirectoryList(&lstMods, "MODULES:", RESTYPE_MOD, FALSE, 1);
    g_pExoBase->GetDirectoryList(&lstRims, "MODULES:", RESTYPE_RIM, FALSE, 1);

    CExoString sPath;
    for (int nPkg = 1; nPkg < CTlkTable::NUM_CONTENT_PKGS; nPkg++)
    {
        sPath.Format("live%d", nPkg);
        if (g_pExoBase->m_pcExoAliasList->GetAliasPath(sPath).GetLength() > 0)
        {
            sPath = sPath + ":modules";
            g_pExoBase->GetDirectoryList(&lstMods, sPath, RESTYPE_MOD, FALSE, 1);
            g_pExoBase->GetDirectoryList(&lstRims, sPath, RESTYPE_RIM, FALSE, 1);
        }
    }

    CSWGuiControl* pProtoItem = m_lbModules.m_pProtoItem;
    int nNumRims = lstRims.num;
    int nNumMods = lstMods.num;
    while (nRim < nNumRims || nMod < nNumMods)
    {
        if (nRim >= nNumRims)
        {
            sRim = CExoString("zzzzzzzz.zzz");
        }
        else
        {
            sRim = lstRims.element[nRim];
            int nFound = sRim.Find(CExoString("_s.rim"));
            if (nFound != -1)
            {
                nRim++;
                continue;
            }
        }
        if (nMod >= nNumMods)
        {
            sMod = CExoString("zzzzzzzz.zzz");
        }
        else
        {
            sMod = lstMods.element[nMod];
            int nFound = sMod.Find(CExoString("_s.rim"));
            if (nFound != -1)
            {
                nMod++;
                continue;
            }
        }

        sRim = sRim.SubString(0, sRim.GetLength() - 4);
        sMod = sMod.SubString(0, sMod.GetLength() - 4);
        if (sRim.LowerCase() <= sMod.LowerCase())
        {
            sModule = sRim;
            nRim++;
            if (sRim == sMod)
            {
                nMod++;
            }
        }
        else
        {
            sModule = sMod;
            nMod++;
        }

        CSWGuiButton* pButton = new CSWGuiButton();
        pButton->Initialize(cExtent, (CSWGuiButton*)pProtoItem);
        pButton->m_cText.m_cParams.SetText(sModule);
        cExtent.m_nHeight = pButton->m_cText.GetIdealHeight() +
                            2 * pButton->m_cBorder.m_cParams.GetBorderDim();
        pButton->SetExtent(cExtent);
        pButton->AddEvent(GUIEVENT_A_BUTTON, this,
                          (CSWGuiHandler)&CSWGuiMainMenu::OnModulePicked);
        pButton->AddEvent(GUIEVENT_START_BUTTON, this,
                          (CSWGuiHandler)&CSWGuiMainMenu::OnModulePicked);
        lstControls.Add(pButton);
        m_lstModules.Add(sModule);
    }

    m_lbModules.AddControls(lstControls, TRUE, FALSE, FALSE);
}
// PC 0x0067C3F0
void CSWGuiMainMenu::OnLoadGamePicked()
{
#ifndef _XBOX
    if (m_nExitState != EXITSTATE_DELETE)
    {
        if (m_bReady)
#endif
        {
            if (m_lbModules.m_lItems.num == 0)
            {
                PopulateModules();
            }
            m_lbModules.SetVisible(TRUE);
            m_view3D.SetVisible(FALSE);
            m_btnLoadGame.SetVisible(FALSE);
            m_btnMovies.SetVisible(FALSE);
            m_btnNewGame.SetVisible(FALSE);
            m_btnOptions.SetVisible(FALSE);
#ifdef _XBOX
            m_lblWarp.SetVisible(FALSE);
            m_lblY.SetVisible(FALSE);
#else
            m_btnExit.SetVisible(FALSE);
            m_btnWarp.SetVisible(FALSE);
#endif
            m_alblBackdrop[0].SetVisible(FALSE);
            m_alblBackdrop[1].SetVisible(FALSE);
            SetActiveControl(&m_lbModules, FALSE);
            m_lbModules.SetActiveControl(m_lbModules.GetControl(0), FALSE);
            m_nMenuState = 2;
        }
#ifndef _XBOX
    }
#endif
}
// PC 0x0067C4B0
void CSWGuiMainMenu::OnWarpButtonPressed(CSWGuiControl* pControl)
{
    OnLoadGamePicked();
}
// PC 0x0067C4C0  Xbox 0x000A10A0
CSWGuiMainMenu::CSWGuiMainMenu(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
#ifdef _XBOX
    if (g_pExoResMan->Exists("MAINMENU", RESTYPE_RIM))
    {
        g_pExoResMan->AddResourceImageFile("RIMSXBOX:MAINMENU");
    }
    if (g_pExoResMan->Exists("MAINMENUDX", RESTYPE_RIM))
    {
        g_pExoResMan->AddResourceImageFile("RIMSXBOX:MAINMENUDX");
    }
#else
    {
        CResRef cMainMenu("MAINMENU");
        if (g_pExoResMan->Exists(cMainMenu, RESTYPE_RIM))
        {
            g_pExoResMan->AddResourceImageFile("RIMS:MAINMENU");
        }
    }
#endif
    g_pExoResMan->m_bMainMenuImageLoaded = 0;
#ifdef _XBOX
    StartLoadFromLayout("mainmenu");
    InitControl(m_lbModules, "LB_MODULES", TRUE);
    InitControl(m_view3D, "LBL_3DVIEW", TRUE);
    InitControl(m_btnNewGame, "BTN_NEWGAME", TRUE);
    InitControl(m_btnLoadGame, "BTN_LOADGAME", TRUE);
    InitControl(m_btnMovies, "BTN_MOVIES", TRUE);
    InitControl(m_btnOptions, "BTN_OPTIONS", TRUE);
    InitControl(m_lblNewContent, "LBL_NEWCONTENT", TRUE);
    InitControl(m_lblWarp, "LBL_WARP", TRUE);
    InitControl(m_lblY, "LBL_Y", TRUE);
    InitControl(m_alblBackdrop[0], "LBL_GAMELOGO", TRUE);
    InitControl(m_alblBackdrop[1], "LBL_MENUBG", TRUE);
    StopLoadFromLayout();
    m_lblY.SetVisible(FALSE);
    m_lblWarp.SetVisible(FALSE);
#else
    LoadFromLayout(pManager);
    m_btnWarp.SetVisible(FALSE);
#endif
    m_lblNewContent.SetVisible(FALSE);
    m_lbModules.SetVisible(FALSE);
    m_btnNewGame.AddEvent(GUIEVENT_A_BUTTON, this,
                          (CSWGuiHandler)&CSWGuiMainMenu::OnNewGamePicked);
    m_btnLoadGame.AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiMainMenu::OnLoadSaveGame);
    m_btnMovies.AddEvent(GUIEVENT_A_BUTTON, this,
                         (CSWGuiHandler)&CSWGuiMainMenu::OnMoviesPicked);
    m_btnOptions.AddEvent(GUIEVENT_A_BUTTON, this,
                          (CSWGuiHandler)&CSWGuiMainMenu::OnOptionsPicked);
#ifndef _XBOX
    m_btnWarp.AddEvent(GUIEVENT_A_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiMainMenu::OnWarpButtonPressed);
    m_btnExit.AddEvent(GUIEVENT_A_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiMainMenu::OnQuitButtonPressed);
#endif
    m_btnNewGame.AddEvent(GUIEVENT_START_BUTTON, this,
                          (CSWGuiHandler)&CSWGuiMainMenu::OnNewGamePicked);
    m_btnLoadGame.AddEvent(GUIEVENT_START_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiMainMenu::OnLoadSaveGame);
    m_btnMovies.AddEvent(GUIEVENT_START_BUTTON, this,
                         (CSWGuiHandler)&CSWGuiMainMenu::OnMoviesPicked);
    m_btnOptions.AddEvent(GUIEVENT_START_BUTTON, this,
                          (CSWGuiHandler)&CSWGuiMainMenu::OnOptionsPicked);
#ifndef _XBOX
    m_btnWarp.AddEvent(GUIEVENT_START_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiMainMenu::OnWarpButtonPressed);
    m_btnExit.AddEvent(GUIEVENT_START_BUTTON, this,
                       (CSWGuiHandler)&CSWGuiMainMenu::OnQuitButtonPressed);
#endif
    m_btnNewGame.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                          (CSWGuiHandler)&CSWGuiMainMenu::OnEnterButton);
    m_btnLoadGame.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                           (CSWGuiHandler)&CSWGuiMainMenu::OnEnterButton);
    m_btnMovies.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                         (CSWGuiHandler)&CSWGuiMainMenu::OnEnterButton);
    m_btnOptions.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                          (CSWGuiHandler)&CSWGuiMainMenu::OnEnterButton);
#ifndef _XBOX
    m_btnWarp.AddEvent(GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiMainMenu::OnEnterButton);
    m_btnExit.AddEvent(GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiMainMenu::OnEnterButton);
#endif
    m_btnNewGame.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                          (CSWGuiHandler)&CSWGuiMainMenu::OnExitButton);
    m_btnLoadGame.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                           (CSWGuiHandler)&CSWGuiMainMenu::OnExitButton);
    m_btnMovies.AddEvent(GUIEVENT_MOUSE_EXIT, this, (CSWGuiHandler)&CSWGuiMainMenu::OnExitButton);
    m_btnOptions.AddEvent(GUIEVENT_MOUSE_EXIT, this,
                          (CSWGuiHandler)&CSWGuiMainMenu::OnExitButton);
#ifndef _XBOX
    m_btnWarp.AddEvent(GUIEVENT_MOUSE_EXIT, this, (CSWGuiHandler)&CSWGuiMainMenu::OnExitButton);
    m_btnExit.AddEvent(GUIEVENT_MOUSE_EXIT, this, (CSWGuiHandler)&CSWGuiMainMenu::OnExitButton);
#endif
    CAurCamera* pCamera = m_view3D.m_cScene.m_pCamera;
    CAurScene* pScene = m_view3D.m_cScene.m_pScene;
    if (g_bDo3DGUIs)
    {
        pScene->SpawnRoom("gui3D_room", Vector(), Quaternion(0, 0, 0, 1));
        CAurObject* pModel = m_view3D.m_cScene.AddModel("mainmenu", -1);
        if (pModel != NULL)
        {
            pModel->PlayAnimation("default", 1.0f, 0, 0);
#ifndef _XBOX
            pModel->Animate(1.0f);
#endif
            pCamera->AttachToObject(pModel, "camerahook", Gob::ATTACH_NORMAL);
            pCamera->SetViewAngle(22.726f);
        }
    }
    SetActiveControl(&m_btnNewGame, FALSE);
    m_nMenuState = 1;
#ifndef _XBOX
    g_pExoResMan->RemoveFile("HD0:GAMEINPROGRESS", 0x56);
#endif
    g_pExoResMan->CleanDirectory("GAMEINPROGRESS:", FALSE, FALSE);
#ifndef _XBOX
    g_pExoResMan->RemoveFile("HD0:CURRENTGAME", 0x56);
#endif
    g_pExoResMan->CleanDirectory("CURRENTGAME:", FALSE, FALSE);
    g_pExoResMan->CleanDirectory("REBOOTDATA:", FALSE, FALSE);
    g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
#ifndef _XBOX
    m_bReady = FALSE;
    m_nDrawCount = 0;
#endif
}

static inline void TraceMainMenu()
{
}

#ifdef _XBOX
// Xbox 0x000A0F40
void CSWGuiMainMenu::HandleErrorMessageExit(CSWGuiControl* pControl)
{
    if (m_lstErrorMessages[0].m_pfnCallback != NULL)
    {
        (m_lstErrorMessages[0].m_pCallbackObject->*m_lstErrorMessages[0].m_pfnCallback)(NULL);
    }
    m_lstErrorMessages.DelIndex(0);
    if (m_lstErrorMessages.num != 0)
    {
        DisplayCurrentErrorMessage();
    }
}
// Xbox 0x000A0F80
void CSWGuiMainMenu::DisplayCurrentErrorMessage()
{
    EXOXBOXASSERT(m_lstErrorMessages.num != 0);
    CGuiInGame* pInGame = g_pAppManager->GetClientExoApp()->GetInGameGui();
    CErrorMessageData* pMessage = &m_lstErrorMessages[0];
    CSWGuiMessageBox* pMessageBox = pInGame->m_pMessageBox;
    pMessageBox->SetAllowCancel(pMessage->m_bAllowCancel);
    if (pMessage->m_bHideButtons)
    {
        pMessageBox->HideButtons();
    }
    pMessageBox->SetMessage(pMessage->m_sMessage);
    pMessageBox->SetCallback(
        this, (CSWGuiHandler)&CSWGuiMainMenu::HandleErrorMessageExit, NULL);
    m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
}
// Xbox 0x000A1820
void CSWGuiMainMenu::DisplayErrorMessage(const CErrorMessageData& cMessage)
{
    m_lstErrorMessages.Add(cMessage);
    if (m_lstErrorMessages.num == 1)
    {
        DisplayCurrentErrorMessage();
    }
}
#endif

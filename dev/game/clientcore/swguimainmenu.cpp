#include "swguimainmenu.h"
#include "swguimusic.h"
#include "aurcamera.h"
#include "nwccreature.h"
#include "partytables.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "exoresman.h"
#include "exobase.h"
#include "exotlktable.h"
#include "netlayer.h"
#include "nwmessage.h"
#include "serverexoapp.h"
#include "nwsvartable.h"
#include "worldtimer.h"
#include "guiingame.h"
#include "swguiclassselection.h"
#include "swguisaveload.h"
#include "swguimainmenu.h"
#include "swguioptions.h"
#include "swguiportraitchargen.h"
#include "nwcanimbase.h"
#include "aurscene.h"
#include "aurmodel.h"
#include "clientoptions.h"
#include "nwccreaturestats.h"
#include "nwccreatureappearance.h"

#define SWGUIMAINMENU_DEBUG 0
#ifdef _XBOX
#include "exoinput.h"
#include "swmain.h"
#endif



static int s_nPreCacheStep = 0;

#ifdef _XBOX
#define MAINMENU_IDLE_MAX_FRAME_TIME 5.0f
#define MAINMENU_IDLE_TIMEOUT 60.0f

// Xbox 0x000A0120
void CSWGuiMainMenu::Draw(float fElapsed)
{
    if (fElapsed < MAINMENU_IDLE_MAX_FRAME_TIME)
    {
        m_fIdleTime += fElapsed;
    }
    if (m_bIdleTimerDisabled)
    {
        m_fIdleTime = 0.0f;
    }
    if (m_fIdleTime > MAINMENU_IDLE_TIMEOUT)
    {
        m_fIdleTime = 0.0f;
        g_pAppManager->GetClientExoApp()->ClearMainMenuPointer();
        g_pExoInput->StartAttemptedBind();
        g_pAppManager->GetClientExoApp()->DisplayStartScreen();
        m_bDeferredRemoval = 0;
        m_nExitState = EXITSTATE_DELETE;
    }
    CSWGuiPanel::Draw(fElapsed);
    int nDrawCount = m_nDrawCount;
    if (nDrawCount > 4)
    {
        m_bReady = TRUE;
        if (s_nPreCacheStep < 3)
        {
            if (s_nPreCacheStep == 0)
            {
                CExoString sCombat("HD0:combat");
                g_pExoResMan->CacheResource(sCombat, RESTYPE_ERF);
            }
            else if (s_nPreCacheStep == 1)
            {
                CExoString sFootsteps("HD0:footsteps");
                g_pExoResMan->CacheResource(sFootsteps, RESTYPE_ERF);
            }
            else if (s_nPreCacheStep == 2)
            {
                CExoString sWeapons("HD0:weapons");
                g_pExoResMan->CacheResource(sWeapons, RESTYPE_ERF);
            }
            s_nPreCacheStep++;
        }
        return;
    }
    m_nDrawCount = ++nDrawCount;
}
#endif

#ifndef _XBOX
void CSWGuiMainMenu::LoadFromLayout(CSWGuiManager* pManager)  // PC 0x006D08A0 GOG 0x006D0790
{
    CExoString sLayout;
    sLayout = "mainmenu8x6_p";
    if (sLayout.GetLength() > 0)
    {
        CResRef cLayout(sLayout);
        StartLoadFromLayout(cLayout);
        m_bPositioned = 1;
    }
    else
    {
        CResRef cLayout("mainmenu_p");
        StartLoadFromLayout(cLayout);
        m_bPositioned = 0;
    }
    InitControl(m_lbModules, "LB_MODULES", TRUE);
    InitControl(m_btnExit, "BTN_EXIT", TRUE);
    InitControl(m_btnWarp, "BTN_WARP", TRUE);
    InitControl(m_view3D, "LBL_3DVIEW", TRUE);
    InitControl(m_btnNewGame, "BTN_NEWGAME", TRUE);
    InitControl(m_btnLoadGame, "BTN_LOADGAME", TRUE);
    InitControl(m_btnMovies, "BTN_MOVIES", TRUE);
    InitControl(m_btnMusic, "BTN_MUSIC", TRUE);
    InitControl(m_btnOptions, "BTN_OPTIONS", TRUE);
    InitControl(m_lblNewContent, "LBL_NEWCONTENT", TRUE);
    InitControl(m_alblBackdrop[0], "LBL_GAMELOGO", TRUE);
    InitControl(m_alblBackdrop[1], "LBL_MENUBG", TRUE);
    StopLoadFromLayout();
}

void CSWGuiMainMenu::Draw(float fElapsed)  // PC 0x006D0C10 GOG 0x006D05A0
{
    CSWGuiPanel::Draw(fElapsed);
    int nDrawCount = m_nDrawCount;
    if (nDrawCount > 4)
    {
        m_bReady = TRUE;
        if (s_nPreCacheStep < 3)
        {
            if (s_nPreCacheStep == 0)
            {
                CExoString sCombat("HD0:combat");
                g_pExoResMan->CacheResource(sCombat, RESTYPE_ERF);
            }
            else if (s_nPreCacheStep == 1)
            {
                CExoString sFootsteps("HD0:footsteps");
                g_pExoResMan->CacheResource(sFootsteps, RESTYPE_ERF);
            }
            else if (s_nPreCacheStep == 2)
            {
                CExoString sWeapons("HD0:weapons");
                g_pExoResMan->CacheResource(sWeapons, RESTYPE_ERF);
            }
            s_nPreCacheStep++;
        }
        return;
    }
    m_nDrawCount = ++nDrawCount;
}
#endif
// PC 0x006D0D70 GOG 0x006D0B00
void CSWGuiMainMenu::OnNewGamePicked(CSWGuiControl* pControl)
{
    if (m_nExitState != EXITSTATE_DELETE)
    {
        if (m_bReady)
        {
            if (pControl->m_bSelected)
            {
                CSWPartyTable::ResetCurrentSessionStartTime();
                g_pAppManager->CreateServer(0);
                CExoIni cIni;
                CExoString sStartModule;
                CExoString sModule("001ebo");
#ifdef _XBOX
                if (cIni.ReadIniEntry(sStartModule, "d:\\swplayer.ini", "Game Options",
                                      "NewCharStartLevel"))
                {
                    sModule = sStartModule;
                }
#endif
                {
                    CExoString sEffects("HD0:effects");
                    g_pExoResMan->CacheResource(sEffects, RESTYPE_ERF);
                }
                g_pExoResMan->AddResourceDirectory("MODULES:");
                if (!g_pExoResMan->Exists(sModule, RESTYPE_MOD) &&
                    !g_pExoResMan->Exists(sModule, RESTYPE_RIM))
                {
                    sModule = "001ebo";
                }
                g_pExoResMan->RemoveResourceDirectory("MODULES:");
                CSWGuiClassSelection* pSelection =
                    new CSWGuiClassSelection(m_pManager, sModule);
                m_pManager->AddPanel(pSelection, SWGUI_PANEL_FLAG_MODAL, TRUE);
                g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
                m_bDeferredRemoval = 0;
                m_nExitState = EXITSTATE_DELETE;
                g_pAppManager->m_pClientExoApp->ClearMainMenuPointer();
            }
#ifndef _XBOX
            if (g_pAppManager->m_pClientExoApp->GetInGameGui() != NULL)
                g_pAppManager->m_pClientExoApp->GetInGameGui()->ResetTutorialWindowTracker();
#endif
        }
    }
}
// PC 0x006D0FF0 GOG 0x006D0D80 Xbox 0x000A04E0
void CSWGuiMainMenu::OnLoadSaveGame(CSWGuiControl* pControl)
{
    if (m_nExitState != EXITSTATE_DELETE)
    {
        if (m_bReady)
        {
            {
                CExoString sEffects("HD0:effects");
                g_pExoResMan->CacheResource(sEffects, RESTYPE_ERF);
            }
#ifdef _XBOX
            BOOL bSelected = pControl->m_bSelected;
            if (bSelected)
#else
            if (pControl->m_bSelected)
#endif
            {
                m_bIdleTimerDisabled = TRUE;
                CSWGuiSaveLoad* pSaveLoad = new CSWGuiSaveLoad(GetManager(), FALSE, TRUE);
                GetManager()->AddPanel(pSaveLoad, SWGUI_PANEL_FLAG_MODAL, TRUE);
                if (pSaveLoad->m_nExitState != EXITSTATE_DELETE)
                {
                    m_bDeferredRemoval = 0;
                    m_nExitState = EXITSTATE_DELETE;
                    g_pAppManager->m_pClientExoApp->ClearMainMenuPointer();
                }
            }
        }
    }
}
// PC 0x006D1110 GOG 0x006D0EA0
void CSWGuiMainMenu::OnMoviesPicked(CSWGuiControl* pControl)
{
    CSWGuiTitleMovies* pMovies;
#ifndef _XBOX
    CSWGuiTitleMovies* pNewMovies;
#endif
    if (m_nExitState != EXITSTATE_DELETE)
    {
        if (m_bReady)
        {
            if (pControl->m_bSelected)
            {
                g_pAppManager->m_pClientExoApp->BusyWaitMenuMusic();
                m_bIdleTimerDisabled = TRUE;
#ifdef _XBOX
                pMovies = new CSWGuiTitleMovies(m_pManager);
#else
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
    }
}
// PC 0x006D11C0 GOG 0x006D0F50
void CSWGuiMainMenu::OnMusicPicked(CSWGuiControl* pControl)
{
    BOOL bSelected = pControl->m_bSelected;
    if (bSelected)
    {
        g_pAppManager->m_pClientExoApp->BusyWaitMenuMusic();
        m_bIdleTimerDisabled = TRUE;
        CSWGuiTitleMusic* pMusic = new CSWGuiTitleMusic(GetManager());
        m_pManager->AddPanel(pMusic, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
// PC 0x006D1250 GOG 0x006D0FE0
void CSWGuiMainMenu::OnOptionsPicked(CSWGuiControl* pControl)
{
    CSWGuiOptionsMain* pOptions;
    if (m_nExitState != EXITSTATE_DELETE)
    {
        if (m_bReady)
        {
            if (pControl->m_bSelected)
            {
                m_bIdleTimerDisabled = TRUE;
                pOptions = new CSWGuiOptionsMain(GetManager());
                m_pManager->AddPanel(pOptions, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
            }
        }
    }
}
// PC 0x006D12F0 GOG 0x006D1080 Xbox 0x000A0740
void CSWGuiMainMenu::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
#ifdef _XBOX
        m_fIdleTime = 0.0f;
#endif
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
                m_btnMusic.SetVisible(TRUE);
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
// PC 0x006D13D0 GOG 0x006D1160 Xbox 0x000A0820
void CSWGuiMainMenu::OnEnterButton(CSWGuiControl* pControl)
{
#ifdef _XBOX
    ((CSWGuiButton*)pControl)
        ->m_cText.m_cParams.SetColor(CGuiInGame::COLOR_YELLOW);
#else
    ((CSWGuiButton*)pControl)
        ->m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
#endif
}

void CSWGuiMainMenu::OnExitButton(CSWGuiControl* pControl)
{
}

#ifdef _XBOX

#define SAVE_GAME_DRIVE 'U'
#define SAVE_GAME_BLOCKS_NEEDED 3202
void CSWGuiMainMenu::LaunchDashboard(CSWGuiControl* pControl)  // Xbox 0x000A0860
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
void CSWGuiMainMenu::LaunchDashboard(CSWGuiControl* pControl)  // PC 0x006D13F0 GOG 0x006D1180
{
    g_pAppManager->m_pClientExoApp->ExitProgram();
}
// PC 0x006D1400 GOG 0x006D1190
void CSWGuiMainMenu::OnQuitButtonPressed(CSWGuiControl* pControl)
{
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
// PC 0x006D1740 GOG 0x006D11F0 Xbox 0x000A0AD0
CSWGuiMainMenu::~CSWGuiMainMenu()
{
    if (m_pCreature != NULL)
    {
        delete m_pCreature;
        m_pCreature = NULL;
    }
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

inline void CSWGuiMainMenu::OnPanelAdded()  // Xbox 0x000A1C80
{
    unsigned __int64 nFreeBytes;
    g_pExoResMan->GetFreeDiskSpace("SAVES:", &nFreeBytes);
    __int64 nFreeUnits = nFreeBytes >> 14;
    if (!s_bSaveSpaceChecked && nFreeUnits < 3202)
    {
        int nNeededUnits = abs((int)nFreeUnits - 3202);
        s_bSaveSpaceChecked = FALSE;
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
void CSWGuiMainMenu::OnPanelAdded()  // PC 0x006D14C0 GOG 0x006D13F0
{
    unsigned __int64 nFreeBytes;
    g_pExoResMan->GetFreeDiskSpace("SAVES:", &nFreeBytes);
    __int64 nFreeUnits = nFreeBytes >> 14;
    __int64 nNeededUnits = 3200;
    CExoString sAutoSave;
    sAutoSave.Format("SAVES:%06d - %s", 1, "AUTOSAVE");
    if (SWGUIMAINMENU_DEBUG)
    {
        EXOLOG("CSWGuiMainMenu::OnPanelAdded() module %s\n", m_lstModules[0].CStr());
    }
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
        CGuiInGame* pInGame = g_pAppManager->m_pClientExoApp->GetInGameGui();
        CSWGuiMessageBox* pMessageBox = pInGame->m_pMessageBox;
        CExoString sMessage;
        CExoString sNeeded;
        sNeeded.Format("%2.3f", fNeededMB);
        g_pTlkTable->SetCustomToken(0, sNeeded);
        sMessage = g_pTlkTable->GetSimpleString(48737);
        g_pTlkTable->ParseStr(sMessage);
        pMessageBox->SetAllowCancel(FALSE);
        pMessageBox->SetMessage(sMessage);
        pMessageBox->SetCallback(
            this, (CSWGuiHandler)&CSWGuiMainMenu::LaunchDashboard, NULL);
        m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
    else
    {
        g_pAppManager->m_pClientExoApp->ShowMouse(MOUSE_HIDE_ALL);
        return;
    }
}
#endif
// PC 0x006D1A00 GOG 0x006D1700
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
        g_pAppManager->GetServerExoApp()->GetWorldTimer()->PauseWorldTimer();
#ifndef _XBOX
        char nPCLevel;
        g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()
            ->GetValueNumber("G_PC_LEVEL", nPCLevel);
        if (nPCLevel == 0)
        {
            g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()
                ->SetValueNumber("G_PC_LEVEL", 12);
            g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()
                ->SetValueNumber("G_PC_Align_Val", 70);
        }
#endif
        pClientExoApp->GetNetLayer()->StartConnectToSession(
            0, pClientExoApp->GetClientName(), "", 10,
            CNetLayer::CONNECTTYPE_PLAYER);
        pClientExoApp->GetSWCMessage()
            ->SendPlayerToServerStatus_RequestStatus();
        sMessage.Format("%c%s.%s %s", 's', "Module", "Load",
                        m_lstModules[m_lbModules.m_nSelectedItem].CStr());
        pClientExoApp->GetNetLayer()->SendMessageToPlayer(
            CNetLayer::PLAYERID_SERVER, (unsigned char*)sMessage.CStr(),
            sMessage.GetLength(), 0);
        pClientExoApp->SetPlayerCharacterName("test");
        pClientExoApp->SetInputClass(INPUT_CLASS_GAME, TRUE);
        pClientExoApp->DisableInput();
        pClientExoApp->SetLoadMusic(pClientExoApp->GetLoadMusicByModuleName(
            m_lstModules[m_lbModules.m_nSelectedItem]));
        pClientExoApp->SetLoadScreenByModuleName(m_lstModules[m_lbModules.m_nSelectedItem]);
        pClientExoApp->ShowLoadScreen(TRUE, TRUE, FALSE);
        pClientExoApp->SetLoadScreenHint(
            pClientExoApp->GetNextLoadScreenHintSTRREF(
                m_lstModules[m_lbModules.m_nSelectedItem], 0));
        DeleteModuleList();
        m_lbModules.ClearItems();
        m_bDeferredRemoval = 0;
        m_nExitState = EXITSTATE_DELETE;
#ifndef _XBOX
        g_pAppManager->m_pClientExoApp->ClearMainMenuPointer();
#endif
        g_pAppManager->m_pClientExoApp->GetInGameGui()
            ->SetGlobalUnpauseableState(TRUE);
    }
}
// PC 0x006D1960 GOG 0x006D1660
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
// PC 0x006D1D50 GOG 0x006D1A50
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
            sRim = lstRims[nRim];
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
            sMod = lstMods[nMod];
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
// PC 0x006D2500 GOG 0x006D2200
void CSWGuiMainMenu::OnLoadGamePicked()
{
#ifndef _XBOX
    if (m_nExitState != EXITSTATE_DELETE)
    {
        if (m_bReady)
#endif
        {
#ifndef _XBOX
            {
                CExoString sEffects("HD0:effects");
                g_pExoResMan->CacheResource(sEffects, RESTYPE_ERF);
            }
#endif
            if (m_lbModules.m_lItems.num == 0)
            {
                PopulateModules();
            }
            m_lbModules.SetVisible(TRUE);
            m_view3D.SetVisible(FALSE);
            m_btnLoadGame.SetVisible(FALSE);
            m_btnMovies.SetVisible(FALSE);
#ifndef _XBOX
            m_btnMusic.SetVisible(FALSE);
#endif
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
// PC 0x006D2640 GOG 0x006D2340
void CSWGuiMainMenu::OnWarpButtonPressed(CSWGuiControl* pControl)
{
    OnLoadGamePicked();
}
// PC 0x006D2650 GOG 0x006D2350 Xbox 0x000A0F90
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
    StartLoadFromLayout("mainmenu_x");
    InitControl(m_lbModules, "LB_MODULES", TRUE);
    InitControl(m_view3D, "LBL_3DVIEW", TRUE);
    InitControl(m_btnNewGame, "BTN_NEWGAME", TRUE);
    InitControl(m_btnLoadGame, "BTN_LOADGAME", TRUE);
    InitControl(m_btnMovies, "BTN_MOVIES", TRUE);
    InitControl(m_btnMusic, "BTN_MUSIC", TRUE);
    InitControl(m_btnOptions, "BTN_OPTIONS", TRUE);
    InitControl(m_lblNewContent, "LBL_NEWCONTENT", TRUE);
    InitControl(m_lblObsidianLogo, "LBL_OBSIDIANLOGO", TRUE);
    InitControl(m_lblObsidianBuild, "LBL_OBSIDIANBUILD", TRUE);
    char szBuild[256];
    sprintf(szBuild, "Build %s", g_sBuildNumber.CStr());
    {
        CExoString sBuild(szBuild);
        m_lblObsidianBuild.m_cText.m_cParams.SetText(sBuild);
    }
    InitControl(m_lblWarp, "LBL_WARP", TRUE);
    InitControl(m_lblY, "LBL_Y", TRUE);
    InitControl(m_alblBackdrop[0], "LBL_GAMELOGO", TRUE);
    InitControl(m_alblBackdrop[1], "LBL_MENUBG", TRUE);
    InitControl(m_alblBackdrop[0], "LBL_GAMELOGO", TRUE);
    StopLoadFromLayout();
    m_vButtonTextColor = m_btnNewGame.m_cText.m_cParams.m_vColor;
    m_lblObsidianLogo.SetVisible(FALSE);
    m_lblObsidianBuild.SetVisible(FALSE);
    m_lblY.SetVisible(FALSE);
    m_lblWarp.SetVisible(FALSE);
#else
    LoadFromLayout(pManager);
    m_lblBioWare.SetVisible(FALSE);
    m_lblLucasArts.SetVisible(FALSE);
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
    m_btnMusic.AddEvent(GUIEVENT_A_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiMainMenu::OnMusicPicked);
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
    m_btnMusic.AddEvent(GUIEVENT_START_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiMainMenu::OnMusicPicked);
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
    m_btnMusic.AddEvent(GUIEVENT_MOUSE_ENTER, this,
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
    m_btnMusic.AddEvent(GUIEVENT_MOUSE_EXIT, this, (CSWGuiHandler)&CSWGuiMainMenu::OnExitButton);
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
#ifdef _XBOX
        g_pAppManager->GetClientExoApp()->LoadOptions();
#else
        g_pAppManager->m_pClientExoApp->LoadOptions(TRUE);
#endif
        int nSithLord = g_pAppManager->m_pClientExoApp->GetClientOptions()->m_nCurSithLord;
        CExoString sModel;
        switch (nSithLord)
        {
        case 0:
            sModel = "mainmenu01";
            break;
        case 1:
            sModel = "mainmenu02";
            break;
        case 2:
            sModel = "mainmenu03";
            break;
        case 3:
            sModel = "mainmenu04";
            break;
        case 4:
            sModel = "mainmenu05";
            break;
        default:
            sModel = "mainmenu01";
            break;
        }
        CAurObject* pModel = m_view3D.m_cScene.AddModel(sModel, -1);
        if (pModel != NULL)
        {
            pModel->PlayAnimation("default", 1.0f, 0, 0);
            pModel->Animate(1.0f);
            pCamera->AttachToObject(pModel, "camerahook", Gob::ATTACH_NORMAL);
            pCamera->SetViewAngle(22.726f);
        }
        if (nSithLord == 4 && pModel != NULL)
        {
            m_pCreature = new CSWCCreature();
            CCAppearanceInfo cAppearance = *m_pCreature->GetAppearance();
            cAppearance.m_nGender =
                g_pAppManager->m_pClientExoApp->GetClientOptions()->m_nPCGender;
            cAppearance.m_nAppearance =
                g_pAppManager->m_pClientExoApp->GetClientOptions()->m_nAppearanceType;
            cAppearance.m_bUseBodyVariation = TRUE;
            cAppearance.m_nBodyVariation =
                g_pAppManager->m_pClientExoApp->GetClientOptions()->m_nBodyVariation;
            cAppearance.m_nTextureVar =
                g_pAppManager->m_pClientExoApp->GetClientOptions()->m_nTextureVariation;
            m_pCreature->GetStats()->m_nAppearance = cAppearance.m_nAppearance;
            m_pCreature->SetAppearance(&cAppearance, 3, TRUE);
            m_pCreature->AttachToScene(pScene);
            m_pCreature->SetOrientation(Vector(0.0f, -1.0f, 0.0f));
            m_pCreature->SetPosition(pModel->GetCutsceneDummyPosition());
            CAurObject* pGob = m_pCreature->GetAnimationBase()->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN);
            if (pGob != NULL)
                pGob->PlayAnimation("evil", 1.0f, Gob::ANIMATION_FLAG_OUT_OF_PLACE, 0.0f);
            pGob = m_pCreature->GetAnimationBase()->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD);
            if (pGob != NULL)
                pGob->PlayAnimation("evil", 1.0f, Gob::ANIMATION_FLAG_OUT_OF_PLACE, 0.0f);
        }
        else
        {
            m_pCreature = NULL;
        }
    }
    SetActiveControl(&m_btnNewGame, FALSE);
    m_nMenuState = 1;
    g_pExoResMan->RemoveFile("HD0:GAMEINPROGRESS", 0x56);
    g_pExoResMan->CleanDirectory("GAMEINPROGRESS:", FALSE, FALSE);
    g_pExoResMan->RemoveFile("HD0:CURRENTGAME", 0x56);
    g_pExoResMan->CleanDirectory("CURRENTGAME:", FALSE, FALSE);
    g_pExoResMan->CleanDirectory("REBOOTDATA:", FALSE, FALSE);
    g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
    m_bReady = FALSE;
    m_nDrawCount = 0;
#ifdef _XBOX
    m_fIdleTime = 0.0f;
#endif
    m_bIdleTimerDisabled = FALSE;
}

#ifdef _XBOX

void CSWGuiMainMenu::HandleErrorMessageExit(CSWGuiControl* pControl)
{
    m_bIdleTimerDisabled = FALSE;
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

void CSWGuiMainMenu::DisplayCurrentErrorMessage()  // Xbox 0x000A0E90
{
    m_bIdleTimerDisabled = TRUE;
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

void CSWGuiMainMenu::DisplayErrorMessage(const CErrorMessageData& cMessage)  // Xbox 0x000A1C30
{
    m_lstErrorMessages.Add(cMessage);
    if (m_lstErrorMessages.num == 1)
    {
        DisplayCurrentErrorMessage();
    }
}
#endif

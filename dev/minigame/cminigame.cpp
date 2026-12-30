#include "cminigame.h"
#include "mgobject.h"
#include "mgenemy.h"
#include "mgexplosion.h"
#include "mgpowerup.h"
#include "mgprojectile.h"
#include "mgweaponparams.h"
#include "cmgplayership.h"
#include "cmgmosquitoship.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurbehavior.h"
#include "../exobase/xbox_port/iniparser.h"
#include "../Warriors/cappbase.h"
#include "../Warriors/carea.h"
#include "../Warriors/cbehaviourcamera.h"
#include "../Warriors/ccampaign.h"
#include "../Warriors/cdtree.h"
#include "exo2da.h"
#include "exomovieplayer.h"
#include "../Warriors/cgameoptions.h"
#include "../Warriors/cgui.h"
#include "../Warriors/cguimanager.h"
#include "../Warriors/cmgingamestats.h"
#include "../Warriors/cpanelloadingscreen.h"
#include "../Warriors/croom.h"
#include "../Warriors/croomsurfacemesh.h"
#include "../Warriors/mgspecials.h"
//
//
//
//
//
//


#define TRIGGER_PRESSED                 1
#define TRIGGER_HELD                    3

//

// The planes of the view volume that bound the screen
//
//
//
//

#define MUSIC_STATE_MINIGAME_COMBAT     9000
#define MUSIC_STATE_MINIGAME_NORMAL     9050
#define MUSIC_STATE_MINIGAME_END        9400

// More damage than any object of the mini-game takes
//

// The time lines are named after their difficulty, 0 to 2
#define MG_MAX_DIFFICULTY               2

#define MG_SECOND_SHIP_DISTANCE         15.0f

CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

extern int g_nEmittersOldSort;
extern int minigamefix;

CMiniGame* g_pMiniGame = NULL;
float g_fMiniGameShipSpeedBase = 0.0f;
float g_fMiniGameShipSpeedIncrement = 0.0f;

static float s_fFadeTime = 0.0f;
static float s_fEndDelay = 0.0f;

#define MG_LOADING_SCREEN               ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))
#define MG_RANDOM_RANGE(fMinimum, fMaximum) \
    (((fMinimum) * 1000.0f + rand() % (int)(((fMaximum) - (fMinimum)) * 1000.0f)) / 1000.0f)

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x006831F0
CMiniGame::CMiniGame()
{
    m_bPaused = false;
    m_pPlayerShips = NULL;
    m_nNumPlayers = 0;
    m_pCamera = NULL;
    m_fNearClip = 0.1f;
    m_fFarClip = 100.0f;
    m_nCameraMode = 0;
    m_pVOSoundBank = NULL;
    m_pRooms = NULL;
    m_nNumRooms = 0;
    m_bTwoPlayers = FALSE;
    m_fPlaneHeight = 0.0f;
    m_fTargetPlaneHeight = 0.0f;
    m_sSaveName = "";
    m_bFromMenu = false;
    m_bEndGame = 0;
    g_pMiniGame = this;
    m_pCameraTracker = NULL;
    m_nEnemyPoints = 0;
    m_nFriendlyPoints = 0;
    m_nEnemiesToEnd = -1;
    m_nFriendliesToEnd = -1;
    m_bExiting = false;
    m_fShakeTime = 0.0f;
    m_fShakeDuration = 0.0f;
    m_fShakeStrength = 0.0f;
    m_bStopping = false;
    m_fBossDestroyedTime = 0.0f;
    m_nBossDestroyedStage = 0;
    m_bBossDestroyed = false;
    m_bEndMovieStarted = FALSE;
    m_bFrozen = false;
    m_fFreezeTime = 0.0f;
    m_fFreezeDuration = 0.0f;
    m_fFreezeFactor = 1.0f;
    m_nCombatMusic = 0;
    m_fFadeOutTime = 5.0f;
    CGuiManager::m_MouseInfo.HideMouseCursor();
}

// PC 0x00683480
CMiniGame::~CMiniGame()
{
    if (m_pRooms != NULL)
    {
        delete[] m_pRooms;
        m_pRooms = NULL;
    }

    if (m_pPlayerShips != NULL)
    {
        delete[] m_pPlayerShips;
        m_pPlayerShips = NULL;
    }

    UnloadResources();
}

// PC 0x006825C0
void CMiniGame::HandleInputEvent(const CActionTrigger** ppTriggers)
{
    BOOL bPaused = FALSE;

    if (g_pAppBase->GetGamePaused())
    {
        if (ppTriggers[0][MGACTION_OPTIONS].m_nState == TRIGGER_PRESSED)
        {
            CManagerWarriors* pGuiManager = g_pAppBase->GetGuiManager();

            pGuiManager->GetPanel(PANEL_PAUSED)->SetVisible(FALSE);
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
        }
        else if (ppTriggers[0][MGACTION_PAUSE].m_nState == TRIGGER_PRESSED)
        {
            CAppBase* pAppBase = g_pAppBase;

            pAppBase->m_bPauseRequested = FALSE;
            pAppBase->m_bUnpauseRequested = TRUE;
        }

        bPaused = TRUE;
    }

    if (!bPaused)
    {
        for (int nPlayer = 0; nPlayer < m_nNumPlayers; nPlayer++)
        {
            if (((m_pPlayerShips[nPlayer].IsAlive() && m_pPlayerShips[nPlayer].m_nState == MGOBJECT_STATE_ACTIVE) || m_pPlayerShips[nPlayer].IsInvulnerable()) && ppTriggers[nPlayer] != NULL)
            {
                m_pPlayerShips[nPlayer].HandleInputEvent(ppTriggers[nPlayer]);

                Vector vPosition = m_pPlayerShips[nPlayer].GetPosition();

                if (!m_bExiting)
                {
                    ClampToScreen(vPosition, m_pPlayerShips[nPlayer].m_fRadius);
                }

                m_pPlayerShips[nPlayer].SetPosition(vPosition);

                if (!m_bExiting)
                {
                    if (ppTriggers[nPlayer][MGACTION_FIRE_AIR].m_nState == TRIGGER_PRESSED)
                    {
                        m_pPlayerShips[nPlayer].FireAir();
                    }

                    if (ppTriggers[nPlayer][MGACTION_FIRE_AIR].m_nState == TRIGGER_HELD)
                    {
                        CMGWeaponParams* pWeaponParams = m_cObjManager.GetWeaponParams();

                        if (pWeaponParams[m_pPlayerShips[nPlayer].m_cWeaponStyle.GetWeapon(m_pPlayerShips[nPlayer].m_nAirLevel, MGWEAPONSTYLE_AIR)].m_nRapidFire != 0)
                        {
                            m_pPlayerShips[nPlayer].FireAir();
                        }
                    }

                    if (ppTriggers[nPlayer][MGACTION_FIRE_GROUND].m_nState == TRIGGER_PRESSED && CMGBomb::m_ReticleResRef != "" && m_pPlayerShips->m_cReticleResRef != "")
                    {
                        m_pPlayerShips[nPlayer].FireGround();
                    }

                    if (ppTriggers[nPlayer][MGACTION_FIRE_SPECIAL].m_nState == TRIGGER_PRESSED)
                    {
                        m_pPlayerShips[nPlayer].FireSpecial();
                    }

                    if (ppTriggers[nPlayer][MGACTION_PREVIOUS_SPECIAL].m_nState == TRIGGER_PRESSED)
                    {
                        m_pPlayerShips[nPlayer].SwitchSpecial(-1);

                        if (m_pSpecials != NULL)
                        {
                            m_pSpecials->Cycle(-1);
                        }
                    }

                    if (ppTriggers[nPlayer][MGACTION_NEXT_SPECIAL].m_nState == TRIGGER_PRESSED)
                    {
                        m_pPlayerShips[nPlayer].SwitchSpecial(1);

                        if (m_pSpecials != NULL)
                        {
                            m_pSpecials->Cycle(1);
                        }
                    }

                    if (ppTriggers[nPlayer][MGACTION_PAUSE].m_nState == TRIGGER_PRESSED)
                    {
                        CAppBase* pAppBase = g_pAppBase;

                        if (pAppBase->GetGamePaused())
                        {
                            pAppBase->m_bPauseRequested = FALSE;
                            pAppBase->m_bUnpauseRequested = TRUE;
                        }
                        else
                        {
                            pAppBase->m_bPauseRequested = TRUE;
                            pAppBase->m_bUnpauseRequested = TRUE;
                        }
                    }

                    if (ppTriggers[nPlayer][MGACTION_OPTIONS].m_nState == TRIGGER_PRESSED)
                    {
                        g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
                    }
                }
            }
        }
    }
}

// PC 0x006857A0
void CMiniGame::Go(int nMission, int nMissionGroup, int nWeapon1, int nWeapon2, bool bTwoPlayers, int nGamepad, bool bFromMenu, int* pnSpecials)
{
    int i;

    AurSetGobLODEnabled(false);
    minigamefix = 1;
    m_bTwoPlayers = bTwoPlayers;

    if (bTwoPlayers)
    {
        g_pAppBase->m_cXbInput.m_cMinigameInput.AllocActionsSec();
        g_pAppBase->m_cXbInput.SetActiveGamepad(nGamepad, 1);
    }

    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_RESERVED62);
    m_pCamera->SetBehavior(new CBehaviourCamera(m_pCamera->AsCAurObject()), true);
    MG_LOADING_SCREEN->IncrementStep();
    UpdateScreen(FALSE, TRUE);

    if (!LoadData(nMission, nMissionGroup))
    {
        EXOWARNING(FALSE, "CMiniGame::Go(): Could not load minigame data.");
        return;
    }

    for (i = 0; i < m_nNumPlayers; i++)
    {
        m_pPlayerShips[i].SetSpecials(pnSpecials);
    }

    MG_LOADING_SCREEN->IncrementStep();
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
    g_pAppBase->GetGuiManager()->ShowMGInGameStats();
    m_bFromMenu = bFromMenu;

    BOOL bHasSpecial = FALSE;

    for (i = 0; !bHasSpecial && i < MG_NUM_SPECIALS; i++)
    {
        bHasSpecial = pnSpecials[i] != MGWEAPON_NONE;
    }

    g_pAppBase->GetGuiManager()->NewPanel(PANEL_MG_SPECIALS, 0);
    m_pSpecials = (CMGSpecials*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_MG_SPECIALS);

    if (m_pSpecials != NULL)
    {
        m_pSpecials->SetIndices(pnSpecials);

        if (m_bFromMenu)
        {
            int nHighScore = g_pAppBase->GetGameOptions()->GetMGHighScore(m_nMission);

            if (nHighScore > -1)
            {
                m_pSpecials->SetHighScore(nHighScore);
            }
            else
            {
                m_pSpecials->SetHighScore(0);
            }
        }
    }

    g_pAppBase->GetGuiManager()->SetFade(FALSE, 0.0f, 0.0f, Vector(0.0f, 0.0f, 0.0f));
    g_pAppBase->GetGuiManager()->SetFade(TRUE, 2.0f, 2.0f, Vector(0.0f, 0.0f, 0.0f));
    g_nEmittersOldSort = 1;
}

// PC 0x006828A0
void CMiniGame::Stop()
{
    CGuiManager::m_MouseInfo.ShowMouseCursor();
    g_nEmittersOldSort = 0;
    EndCombatMusic();
    g_pExoSound->SetMusicState(MUSIC_STATE_MINIGAME_END, FALSE, FALSE);
    g_pAppBase->GetGameOptions()->SetMGHighScore(m_nMission, m_pPlayerShips->GetScorePoints());

    if (m_pPlayerShips->GetLives() == 0 && m_pPlayerShips->m_nNumDeaths > 0 && g_pAppBase->GetGuiManager()->GetPanel(PANEL_MG_DEATH) == NULL)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_MG_DEATH, 0);
        return;
    }

    if (!m_bFromMenu)
    {
        if (m_bEndGame)
        {
            CRebootInfoEndGame* pRebootInfo = new CRebootInfoEndGame();

            m_cStats.m_nScore = m_pPlayerShips->GetScorePoints();
            m_cStats.m_nNumDeaths = m_pPlayerShips->m_nNumDeaths;
            pRebootInfo->m_cMiniGameStats = m_cStats;
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
            MG_LOADING_SCREEN->SetScreenSet(0);
            pRebootInfo->SetScreenIndex(MG_LOADING_SCREEN->GetScreenIndex());
            MG_LOADING_SCREEN->UpdateLabel(STRREF_INVALID, TRUE);
            pRebootInfo->SetMovieIndex(MG_LOADING_SCREEN->m_nMovieIndex);
            MG_LOADING_SCREEN->SetSteps(1);
            MG_LOADING_SCREEN->SetCurrentStep(0);
            g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
        }
        else
        {
            CRebootInfoLoadGame* pRebootInfo = new CRebootInfoLoadGame();

            pRebootInfo->SetSaveName(m_sSaveName.CStr());
            pRebootInfo->SetGamepad(g_pAppBase->m_cXbInput.m_anActiveGamepads[0]);
            m_cStats.m_nScore = m_pPlayerShips->GetScorePoints();
            m_cStats.m_nNumDeaths = m_pPlayerShips->m_nNumDeaths;
            pRebootInfo->SetMiniGameStats(m_cStats);
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
            MG_LOADING_SCREEN->SetScreenSet(0);
            pRebootInfo->SetScreenIndex(MG_LOADING_SCREEN->GetScreenIndex());
            MG_LOADING_SCREEN->UpdateLabel(STRREF_INVALID, TRUE);
            pRebootInfo->SetMovieIndex(MG_LOADING_SCREEN->m_nMovieIndex);
            MG_LOADING_SCREEN->SetSteps(1);
            MG_LOADING_SCREEN->SetCurrentStep(0);
            g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
        }
    }
    else
    {
        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_MG_DEATH) != NULL)
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_MG_DEATH);
        }

        if (g_pAppBase->m_pRebootInfo == NULL)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
            MG_LOADING_SCREEN->SetSteps(0);
            MG_LOADING_SCREEN->SetCurrentStep(0);
            MG_LOADING_SCREEN->SetScreenSet(LOADINGSCREEN_SET_END_GAME);
            MG_LOADING_SCREEN->UpdateLabel(STRREF_INVALID, TRUE);

            CRebootInfoEndGame* pRebootInfo = new CRebootInfoEndGame();

            pRebootInfo->SetScreenIndex(MG_LOADING_SCREEN->GetScreenIndex());
            pRebootInfo->SetMovieIndex(MG_LOADING_SCREEN->m_nMovieIndex);
            g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_IN_GAME_LOOP);
            g_pAppBase->GetGuiManager()->SetFade(TRUE, 0.0f, 0.0f, Vector(1.0f, 1.0f, 1.0f));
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

// Dead code: not in the PC executable
void CMiniGame::Resume()
{
}

// PC 0x006835D0
BOOL CMiniGame::LoadLayoutInfo(CResRef& cLayout, CLYT* pLayout)
{
    bool bArtSettingsLoaded = true;
    CExoString sLayout;
    CArea cArea;

    cLayout.CopyToString(sLayout);
    pLayout->LoadLayout(sLayout);

    CIniParser cParser;

    if (cParser.LoadResource(cLayout.GetResRefStr(), RESTYPE_ART) != NULL)
    {
        cArea.DotArtLoadScene(cParser);
    }
    else
    {
        bArtSettingsLoaded = false;
    }

    m_nNumRooms = pLayout->GetRoomCount();

    if (m_nNumRooms == 0)
    {
        return FALSE;
    }

    int nRoom;

    m_pRooms = new CRoom[m_nNumRooms];

    for (nRoom = 0; nRoom < m_nNumRooms; nRoom++)
    {
        CExoString sRoom(pLayout->GetRoomName(nRoom).GetResRefStr());

        m_asRims[nRoom + 2] = sRoom;

        if (!sRoom.Right(1).CompareNoCase("_"))
        {
            if (g_pExoResMan->GetResourceImageFileState(CExoString("HD0:\\Data\\") + sRoom + CExoString("-a")) != RESOURCE_IMAGE_FILE_LOADED)
            {
                if (!g_pExoResMan->AddResourceImageFile(CExoString("HD0:\\Data\\") + sRoom + CExoString("-a"), FALSE, FALSE, TRUE))
                {
                    CExoString sWarning;

                    sWarning.Format("CMiniGame::LoadLayoutInfo(): Could Not Find RIM for '%s'. It may desirable for performance reasons.", pLayout->GetRoomName(nRoom).GetResRefStr());
                    EXOWARNING(FALSE, sWarning.CStr());
                }
            }
        }

        m_pRooms[nRoom].SetResRef(pLayout->GetRoomName(nRoom));
        m_pRooms[nRoom].SetPosition(pLayout->GetRoomPosition(nRoom));
        m_pRooms[nRoom].LoadWalkMesh();
        m_pRooms[nRoom].TransformToWorld();
        m_pRooms[nRoom].SpawnRoom(pLayout->GetRoomName(nRoom), pLayout->GetRoomPosition(nRoom), g_pScene);

        if (bArtSettingsLoaded)
        {
            cArea.DotArtLoadRoom(cParser, m_pRooms[nRoom]);
        }
    }

    MG_LOADING_SCREEN->IncrementStep();
    UpdateScreen(FALSE, TRUE);

    // A room whose name ends in '_' holds the walk mesh of the rooms named
    // like it
    CExoString sRoomName;
    CExoString sOtherName;

    for (nRoom = 0; nRoom < m_nNumRooms; nRoom++)
    {
        m_pRooms[nRoom].m_cResRef.CopyToString(sRoomName);

        if (sRoomName.Right(1) == "_")
        {
            m_pRooms[nRoom].SetWalkMeshRoom(m_pRooms[nRoom].GetAuroraRoom());
        }
        else
        {
            for (int nOther = 0; nOther < m_nNumRooms; nOther++)
            {
                m_pRooms[nOther].m_cResRef.CopyToString(sOtherName);

                if (sOtherName.Right(1) != "_")
                {
                    continue;
                }

                if (sOtherName.Find(sRoomName) < 0)
                {
                    continue;
                }

                m_pRooms[nRoom].SetWalkMeshRoom(m_pRooms[nOther].GetAuroraRoom());
                break;
            }
        }
    }

    for (nRoom = 0; nRoom < m_nNumRooms; nRoom++)
    {
        m_pRooms[nRoom].m_cResRef.CopyToString(sRoomName);

        CRoomSurfaceMesh* pWalkMesh = m_pRooms[nRoom].GetWalkMesh();

        pWalkMesh->SetTriangleCount(m_pRooms[nRoom].GetWalkMesh()->GetNumTriangles());
        m_pRooms[nRoom].GetWalkMesh()->CreateNewMaterialIDs();
    }

    m_pRooms->SetRoomSettings(this, NULL, FALSE, FALSE);
    MG_LOADING_SCREEN->IncrementStep();
    UpdateScreen(FALSE, TRUE);

    for (nRoom = 0; nRoom < m_nNumRooms; nRoom++)
    {
        m_pRooms[nRoom].CalculateBoundingData();
    }

    return TRUE;
}

// PC 0x00681980
bool CMiniGame::IsSaturated()
{
    return m_bFrozen;
}

// PC 0x00681990
void CMiniGame::GetSaturation(Vector& vColor, float& fSaturation)
{
    vColor.m_fX = 1.0f;
    vColor.m_fY = 1.0f;
    vColor.m_fZ = 1.0f;

    if (m_bFrozen)
    {
        fSaturation = m_fFreezeFactor;
    }
    else
    {
        fSaturation = 1.0f;
    }
}

// PC 0x00683E20
void CMiniGame::Update()
{
    int i;

    if (m_bPaused || m_pCamera == NULL)
    {
        return;
    }

    float fDeltaTime = g_pAppBase->GetFrameTime();

    if (m_bFrozen)
    {
        if (m_fFreezeTime >= m_fFreezeDuration)
        {
            m_bFrozen = false;
            g_pScene->SetSceneSpeed(1.0f, Scene::SCENE_SPEED_OBJECTS | Scene::SCENE_SPEED_ENVIRONMENT, TRUE);
        }
        else
        {
            m_fFreezeTime += fDeltaTime;
            m_fFreezeFactor = 1.0f - sin(m_fFreezeTime * (1.0f / m_fFreezeDuration) * PI) * 1.1f;

            if (m_fFreezeFactor < 0.01f)
            {
                m_fFreezeFactor = 0.01f;
            }

            g_pScene->SetSceneSpeed(m_fFreezeFactor, Scene::SCENE_SPEED_OBJECTS | Scene::SCENE_SPEED_ENVIRONMENT, TRUE);
            fDeltaTime *= m_fFreezeFactor;
        }
    }
    else
    {
        m_fFreezeFactor = 1.0f;
    }

    g_pAppBase->UpdateGlobalSaturationSetting();

    if (m_pPlayerShips->m_nState != MGOBJECT_STATE_DYING)
    {
        m_cTimeLine.Update(fDeltaTime);
    }

    for (i = 0; i < m_nNumPlayers; i++)
    {
        m_pPlayerShips[i].Scroll(fDeltaTime * m_fScrollSpeed);
        m_pPlayerShips[i].Update(fDeltaTime / m_fFreezeFactor);
    }

    m_cObjManager.Update(fDeltaTime);

    if (m_bFromMenu)
    {
        m_pSpecials->SetScore(m_pPlayerShips->GetScorePoints());
    }

    Vector vCamera = m_vCameraPosition;

    vCamera.m_fY += fDeltaTime * m_fScrollSpeed;

    if (vCamera.m_fZ < m_fTargetCameraHeight - 0.2)
    {
        vCamera.m_fZ += (m_fTargetCameraHeight - vCamera.m_fZ) * fDeltaTime;
    }
    else if (vCamera.m_fZ > m_fTargetCameraHeight + 0.2)
    {
        vCamera.m_fZ -= (vCamera.m_fZ - m_fTargetCameraHeight) * fDeltaTime;
    }
    else
    {
        vCamera.m_fZ = m_fTargetCameraHeight;
    }

    if (m_fShakeTime > 0.0f)
    {
        m_fShakeTime -= fDeltaTime;

        m_vShakeOffset = Vector(MG_RANDOM_RANGE(m_fShakeStrength * -0.5f, m_fShakeStrength * 0.5f),
                                MG_RANDOM_RANGE(m_fShakeStrength * -0.5f, m_fShakeStrength * 0.5f),
                                MG_RANDOM_RANGE(m_fShakeStrength * -0.5f, m_fShakeStrength * 0.5f)) * (m_fShakeTime / m_fShakeDuration);
    }
    else
    {
        m_vShakeOffset.m_fX = m_vShakeOffset.m_fY = m_vShakeOffset.m_fZ = 0.0f;
    }

    m_vCameraPosition = vCamera;
    m_pCamera->SetPosition(vCamera + m_vShakeOffset);

    float fHeight = m_pPlayerShips->GetPosition().m_fZ;
    float fNewHeight;
    bool bMoved = true;

    if (fHeight < m_fTargetPlaneHeight - 0.2)
    {
        fNewHeight = fHeight + (m_fTargetPlaneHeight - fHeight) * fDeltaTime;
    }
    else if (fHeight > m_fTargetPlaneHeight + 0.2)
    {
        fNewHeight = fHeight - (fHeight - m_fTargetPlaneHeight) * fDeltaTime;
    }
    else
    {
        m_fPlaneHeight = m_fTargetPlaneHeight;
        bMoved = false;
    }

    if (bMoved)
    {
        for (i = 0; i < m_nNumPlayers; i++)
        {
            Vector vPosition = m_pPlayerShips[i].GetPosition();

            vPosition.m_fZ = fNewHeight;
            m_pPlayerShips[i].SetPosition(vPosition);
        }
    }

    if (m_pCameraTracker != NULL)
    {
        m_pCameraTracker->SetPosition(Vector(vCamera.m_fX, vCamera.m_fY, vCamera.m_fZ - 30.0f));
    }

    if (m_fScrollSpeed < m_fTargetScrollSpeed - 1.0f)
    {
        m_fScrollSpeed += fDeltaTime * 10.0f;
    }
    else if (m_fScrollSpeed > m_fTargetScrollSpeed + 1.0f)
    {
        m_fScrollSpeed -= fDeltaTime * 10.0f;
    }
    else
    {
        m_fScrollSpeed = m_fTargetScrollSpeed;
    }

    if (m_bStopping)
    {
        FadeOut(fDeltaTime);

        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_MINIGAME) != NULL)
        {
            return;
        }
    }
    else
    {
        if (m_cTimeLine.IsDone() && m_cObjManager.m_nNumActiveEnemies == 0)
        {
            SetFreezeDuration(0.0f);

            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_TRANSITION) != NULL)
            {
                s_fEndDelay += fDeltaTime;
            }
            else
            {
                s_fEndDelay = 3.0f;
            }

            if (s_fEndDelay > 2.0f)
            {
                FadeOut(fDeltaTime);
                s_fEndDelay = 0.0f;
                m_bStopping = true;
            }
        }

        if (m_nEnemiesToEnd != -1 && m_nEnemyPoints >= m_nEnemiesToEnd)
        {
            m_cObjManager.DamageAll(MG_DESTROY_DAMAGE, false);
            FadeOut(fDeltaTime);
            m_bStopping = true;
        }

        if (m_nFriendliesToEnd != -1 && m_nFriendlyPoints >= m_nFriendliesToEnd)
        {
            FadeOut(fDeltaTime);
            m_bStopping = true;
        }
    }

    if (m_bBossDestroyed)
    {
        m_fBossDestroyedTime += fDeltaTime;

        if (m_fBossDestroyedTime >= 55.0 / 33.0 && m_nBossDestroyedStage == 0)
        {
            SetCameraShake(1.0f, 5.0f);
            m_nBossDestroyedStage = 1;
        }

        if (m_fBossDestroyedTime >= 155.0 / 33.0 && m_nBossDestroyedStage == 1)
        {
            SetCameraShake(1.5f, 8.0f);
            m_nBossDestroyedStage = 0;
            m_fBossDestroyedTime = 0.0f;
            m_bBossDestroyed = false;
        }
    }
}

// PC 0x00682DE0
void CMiniGame::FadeOut(float fDeltaTime)
{
    if (!m_bExiting)
    {
        g_pAppBase->GetGuiManager()->SetFade(FALSE, 0.0f, m_fFadeOutTime, Vector(0.0f, 0.0f, 0.0f));
        m_bExiting = true;
    }

    s_fFadeTime += fDeltaTime;

    if (s_fFadeTime >= m_fFadeOutTime)
    {
        if (m_cEndMovie != "" && !m_bEndMovieStarted)
        {
            m_bEndMovieStarted = g_pAppBase->GetMoviePlayer()->StartMovie(m_cEndMovie) == -1;

            if (!m_bEndMovieStarted)
            {
                Stop();
            }
        }
        else
        {
            Stop();
        }

        s_fFadeTime = 0.0f;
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

// Dead code: not in the PC executable
void CMiniGame::GetClipDist(float* pfNear, float* pfFar)
{
    if (pfNear != NULL)
    {
        *pfNear = m_fNearClip;
    }
    if (pfFar != NULL)
    {
        *pfFar = m_fFarClip;
    }
}

// PC 0x006819D0
void CMiniGame::SetClipDist(float fNear, float fFar)
{
    if (fNear > fFar)
    {
        EXOWARNING(FALSE, "The near clipping plane should be < far clipping plane.  Reversing values for now.");
        m_fNearClip = fFar;
        m_fFarClip = fNear;
    }
    else if (fNear < fFar)
    {
        m_fNearClip = fNear;
        m_fFarClip = fFar;
    }
    else
    {
        EXOWARNING(FALSE, "The near and far clipping plane cannot should not have the same value.  It's kinda useless.");
        m_fNearClip = fNear;
        m_fFarClip = fFar;
    }

    if (m_pCamera != NULL)
    {
        m_pCamera->SetClipDist(m_fNearClip, m_fFarClip);
    }
}

// PC 0x00681A80
void CMiniGame::SetCameraAngle(float fAngle)
{
    m_fCameraAngle = fAngle;
    m_vCameraOrientation = Vector(0.0f, fAngle, 0.0f);
    m_pCamera->SetOrientation(YawPitchRoll(m_vCameraOrientation.m_fX, m_vCameraOrientation.m_fY, m_vCameraOrientation.m_fZ));
}

// PC 0x00681B20
void CMiniGame::SetCameraPosition(Vector vPosition)
{
    m_vCameraStart = vPosition;
    m_pCamera->SetPosition(vPosition);
}

// Dead code: not in the PC executable
void CMiniGame::LoadResources()
{
    CExoString sImage("HD0:\\Data\\");
    sImage = sImage + CExoString(m_cResRef.GetResRefStr());
    g_pExoResMan->AddResourceImageFile(sImage, FALSE, FALSE, TRUE);
    sImage = sImage + "-a";
    g_pExoResMan->AddResourceImageFile(sImage, FALSE, FALSE, TRUE);
}

// PC 0x00681B70
void CMiniGame::UnloadResources()
{
    CExoString sRim("HD0:\\Data\\");

    sRim = sRim + m_cResRef.GetResRefStr();

    g_pExoResMan->RemoveResourceImageFile(sRim);

    sRim = sRim + "-a";

    g_pExoResMan->RemoveResourceImageFile(sRim);

    for (int nRim = 2; nRim < m_nNumRooms + 2; nRim++)
    {
        CExoString sRoom(m_asRims[nRim]);

        if (g_pExoResMan->RemoveResourceImageFile(CExoString("HD0:\\Data\\") + sRoom + CExoString("-a")))
        {
            sRim = "pass";
        }
        else
        {
            sRim = "fail";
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

// PC 0x006845E0
BOOL CMiniGame::LoadData(int nMission, int nMissionGroup)
{
    CResRef cReserved;
    CResRef cLayout;
    CResRef cCameraTracker;
    CExoArrayList<int> lstReserved1;
    CExoArrayList<int> lstReserved2;
    CExoString sReserved;
    Vector vStart;
    CResStruct cTopLevel;
    CResStruct cGlobals;
    CResList lstLevels;
    CResList lstShips;
    CResStruct cShip;
    CResStruct cLevel;
    CResList lstDamageBarks;
    CResStruct cDamageBark;
    BOOL bSuccess;
    BOOL bReticle;
    unsigned short nType;
    int i;

    g_pExoResMan->AddResourceImageFile("HD0:\\Data\\Minigame-a", FALSE, FALSE, TRUE);

    CResGFF* pGFF = new CResGFF(RESTYPE_MINIGAME, "MIN ", "FlyerMinigame");

    if (!pGFF->GetLoaded())
    {
        EXOASSERTMSG(FALSE, "FlyerMinigame.min not found");
        delete pGFF;
        return FALSE;
    }

    if (!pGFF->GetTopLevelStruct(&cTopLevel))
    {
        delete pGFF;
        return FALSE;
    }

    pGFF->GetResRef(m_cResRef, nType);

    if (!pGFF->GetStructFromStruct(&cGlobals, &cTopLevel, "Globals"))
    {
        delete pGFF;
        return FALSE;
    }

    g_fMiniGameShipSpeedBase = pGFF->ReadFieldFLOAT(&cGlobals, "SpeedBase", bSuccess, 0.0f);
    g_fMiniGameShipSpeedIncrement = pGFF->ReadFieldFLOAT(&cGlobals, "SpeedIncrement", bSuccess, 0.0f);
    MG_LOADING_SCREEN->IncrementStep();
    UpdateScreen(FALSE, TRUE);
    m_cEndMovie = "";

    if (!pGFF->GetList(&lstLevels, &cTopLevel, "Levels"))
    {
        delete pGFF;
        return FALSE;
    }

    m_nMission = nMission;
    m_nMissionGroup = nMissionGroup;

    if (!pGFF->GetListElement(&cLevel, &lstLevels, nMission))
    {
        delete pGFF;
        return FALSE;
    }

    m_cStats.SetResumeScript(pGFF->ReadFieldCResRef(&cLevel, "ResumeScript", bSuccess, ""));
    cLayout = pGFF->ReadFieldCResRef(&cLevel, "Layout", bSuccess, "");

    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    if (!bSuccess || !cLayout.IsValid())
    {
        EXOWARNING(FALSE, "CMiniGame::Load(): No Valid Layout For this Minigame!");
        delete pGFF;
        return FALSE;
    }

    for (i = 0; i < MG_NUM_REMOVED_RIMS; i++)
    {
        m_asRims[0] = CExoString("HD0:\\Data\\") + CExoString("AMG") + CExoString(i);
        if (m_asRims[0] == CExoString("HD0:\\Data\\") + CExoString(cLayout.GetResRefStr()))
        {
            continue;
        }
        if (g_pExoResMan->ResourceImageFileExists(m_asRims[0]))
        {
            g_pExoResMan->RemoveResourceImageFile(m_asRims[0]);
        }
        if (g_pExoResMan->ResourceImageFileExists(m_asRims[0] + CExoString("-a")))
        {
            g_pExoResMan->RemoveResourceImageFile(m_asRims[0] + CExoString("-a"));
        }
    }

    m_asRims[0] = CExoString("HD0:\\Data\\") + CExoString(cLayout.GetResRefStr());
    m_asRims[1] = CExoString("HD0:\\Data\\") + CExoString(cLayout.GetResRefStr()) + CExoString("-a");

    if (!g_pExoResMan->ResourceImageFileExists(m_asRims[0]) && !g_pExoResMan->AddResourceImageFile(m_asRims[0], FALSE, FALSE, TRUE))
    {
        EXOWARNING(FALSE, "CMiniGame::Load(): Could not find layout RIM");
    }

    if (!g_pExoResMan->ResourceImageFileExists(m_asRims[1]) && !g_pExoResMan->AddResourceImageFile(m_asRims[1], FALSE, FALSE, TRUE))
    {
        EXOWARNING(FALSE, "CMiniGame::Load(): Could not find layout -a RIM");
    }

    CLYT* pLayout = new CLYT();

    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    if (!LoadLayoutInfo(cLayout, pLayout))
    {
        EXOWARNING(FALSE, "CMiniGame::Load(): No rooms in this layout.");
        delete pGFF;
        return FALSE;
    }

    pLayout->UnloadLayout();
    delete pLayout;

    int nShip = pGFF->ReadFieldINT(&cLevel, "ShipIndex", bSuccess, -1);

    MG_LOADING_SCREEN->IncrementStep();
    UpdateScreen(FALSE, TRUE);
    CMGBomb::SetReticle(pGFF->ReadFieldCResRef(&cLevel, "ReticleModelBomb", bReticle, ""));

    CResRef cReticle = pGFF->ReadFieldCResRef(&cLevel, "ReticleModel", bReticle, "");

    if (!pGFF->GetList(&lstShips, &cTopLevel, "Ships"))
    {
        delete pGFF;
        return FALSE;
    }

    if (!pGFF->GetListElement(&cShip, &lstShips, nShip))
    {
        delete pGFF;
        return FALSE;
    }

    if (m_bTwoPlayers)
    {
        m_pPlayerShips = new CMGMosquitoShip[2];
        m_nNumPlayers = 2;
        m_pPlayerShips[0].SetGamepad(g_pAppBase->m_cXbInput.m_anActiveGamepads[0]);
        m_pPlayerShips[1].SetGamepad(g_pAppBase->m_cXbInput.m_anActiveGamepads[1]);
    }
    else
    {
        m_pPlayerShips = new CMGMosquitoShip[1];
        m_nNumPlayers = 1;
        m_pPlayerShips[0].SetGamepad(g_pAppBase->m_cXbInput.m_anActiveGamepads[0]);
    }

    //
    //
    //
    //
    //
    //
    for (i = 0; i < m_nNumPlayers; i++)
    {
        m_pPlayerShips[i].Load(pGFF, &cShip);
        m_pPlayerShips[i].SetPosition(vStart);

        if (bReticle)
        {
            if (!m_pPlayerShips[i].LoadReticle(cReticle))
            {
                EXOWARNING(FALSE, "CMiniGame::LoadData(): Couldn't read reticle model name");
            }
        }

        if (i > 0)
        {
            Vector vPosition = m_pPlayerShips[i - 1].GetPosition();

            vPosition.m_fX += MG_SECOND_SHIP_DISTANCE;
            m_pPlayerShips[i].SetPosition(vPosition);
        }
    }

    float fCameraAngle = pGFF->ReadFieldFLOAT(&cLevel, "CameraAngle", bSuccess, 0.0f);

    m_fCameraAngle = fCameraAngle;
    SetCameraAngle(fCameraAngle);
    SetCameraPosition(pGFF->ReadFieldVector(&cLevel, "CameraPosition", bSuccess, Vector(0.0f, 0.0f, 0.0f)));
    m_fTargetCameraHeight = GetCameraPosition().m_fZ;
    m_vCameraPosition = GetCameraPosition();

    SetClipDist(pGFF->ReadFieldFLOAT(&cLevel, "NearClip", bSuccess, 0.1f), pGFF->ReadFieldFLOAT(&cLevel, "FarClip", bSuccess, 100.0f));
    vStart = pGFF->ReadFieldVector(&cLevel, "PlayerStartPos", bSuccess, Vector(0.0f, 0.0f, 0.0f));
    m_fPlaneHeight = vStart.m_fZ;
    m_fTargetPlaneHeight = vStart.m_fZ;
    MG_LOADING_SCREEN->IncrementStep();
    UpdateScreen(FALSE, TRUE);
    m_fScrollSpeed = pGFF->ReadFieldFLOAT(&cLevel, "ScrollSpeed", bSuccess, 1.0f);
    m_fTargetScrollSpeed = m_fScrollSpeed;
    m_cMusic = pGFF->ReadFieldCResRef(&cLevel, "Music", bSuccess, "");
    m_nEnemiesToEnd = pGFF->ReadFieldINT(&cLevel, "EnemiesToEnd", bSuccess, -1);
    m_nFriendliesToEnd = pGFF->ReadFieldINT(&cLevel, "FriendliesToEnd", bSuccess, -1);
    MG_LOADING_SCREEN->IncrementStep();
    UpdateScreen(FALSE, TRUE);
    m_cTimeLine.Reset();
    m_cTimeLineResRef = pGFF->ReadFieldCResRef(&cLevel, "TimeLine", bSuccess, "");

    unsigned int nDifficulty = g_pAppBase->GetGameOptions()->m_nMinigameDifficulty;

    if (nDifficulty > MG_MAX_DIFFICULTY)
    {
        nDifficulty = MG_MAX_DIFFICULTY;
    }

    CExoString sTimeLine;

    sTimeLine.Format("%s%u", m_cTimeLineResRef.GetResRefStr(), nDifficulty);
    m_cTimeLine.ReadFromResource(sTimeLine.CStr());
    m_cObjManager.LoadParams();
    cCameraTracker = pGFF->ReadFieldCResRef(&cLevel, "CameraTracker", bSuccess, "");

    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    if (bSuccess)
    {
        m_pCameraTracker = NewCAurObject(cCameraTracker.GetResRefStr(), "", NULL, NULL, NULL);

        if (m_pCameraTracker != NULL)
        {
            m_pCameraTracker->AttachToScene(g_pScene, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);

            if (!m_pCameraTracker->PlayAnimation("default", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f, -1.0f, NULL))
            {
                EXOWARNING(FALSE, "MINIGAME - Camera tracker has no \"default\" animation");
            }
        }
    }

    g_pExoSound->SetNormalMusicState(MUSIC_STATE_MINIGAME_NORMAL);
    g_pExoSound->SetCombatMusicState(MUSIC_STATE_MINIGAME_COMBAT);
    g_pExoSound->StartMusic();
    m_sAmbientSound = pGFF->ReadFieldCExoString(&cLevel, "AmbientSound", bSuccess, "");
    g_pExoSound->Play2DCue(&m_cAmbientSound, m_sAmbientSound, SOUND_CUE_DEFAULT_FLAGS, FALSE, FALSE);
    MG_LOADING_SCREEN->IncrementStep();
    UpdateScreen(FALSE, TRUE);

    CResRef cVOBank = pGFF->ReadFieldCResRef(&cLevel, "VOBank", bSuccess, "");

    g_pExoSound->AcquireVOSoundBank(cVOBank.GetResRefStr(), &m_pVOSoundBank);

    if (pGFF->GetList(&lstDamageBarks, &cLevel, "DamageBarks"))
    {
        unsigned long nNumBarks = pGFF->GetListCount(&lstDamageBarks);

        for (unsigned long nBark = 0; nBark < nNumBarks; nBark++)
        {
            if (pGFF->GetListElement(&cDamageBark, &lstDamageBarks, nBark))
            {
                CMGDamageBark cBark;

                cBark.m_nPercent = pGFF->ReadFieldINT(&cDamageBark, "DamagePercent", bSuccess, 0);
                cBark.m_nStrRef = pGFF->ReadFieldDWORD(&cDamageBark, "DamageText", bSuccess, 0);
                m_lstDamageBarks.Add(cBark);
            }
        }
    }

    delete pGFF;
    return TRUE;
}

// PC 0x00681DB0
void CMiniGame::PlayVO(const CExoString& sSound)
{
    g_pExoSound->PlayVOCue(m_pVOSoundBank, &m_cVOCue, sSound);
}

// PC 0x00681DE0
void CMiniGame::SetFadeOutTime(float fTime)
{
    m_fFadeOutTime = fTime;

    if (fTime < 3.0f)
    {
        m_fFadeOutTime = 3.0f;
    }
}

// PC 0x00681E10
bool CMiniGame::InScreen(const Vector& vPosition, float fRadius)
{
    bool bInScreen = true;

    for (int nPlane = MG_PLANE_LEFT; nPlane < MG_NUM_FRUSTUM_PLANES; nPlane++)
    {
        Plane plane = m_pCamera->GetViewVolume(nPlane);

        if (plane.m_vNormal * vPosition + plane.m_fDistance - fRadius > 0.0f)
        {
            bInScreen = false;
            break;
        }
    }

    return bInScreen;
}

// PC 0x00681E90
bool CMiniGame::FullyInScreen(const Vector& vPosition, float fRadius)
{
    bool bInScreen = true;

    for (int nPlane = MG_PLANE_LEFT; nPlane < MG_NUM_FRUSTUM_PLANES; nPlane++)
    {
        Plane plane = m_pCamera->GetViewVolume(nPlane);

        if (plane.m_vNormal * vPosition + plane.m_fDistance + fRadius > 0.0f)
        {
            bInScreen = false;
            break;
        }
    }

    return bInScreen;
}

// PC 0x00681F10
void CMiniGame::ClampToScreen(Vector& vPosition, float fRadius)
{
    Plane plane;
    float fX;
    float fY;
    float fZ;

    plane = m_pCamera->GetViewVolume(MG_PLANE_LEFT);

    fZ = plane.m_vNormal.m_fZ * vPosition.m_fZ;
    fY = plane.m_vNormal.m_fY * vPosition.m_fY;

    if ((plane.m_vNormal.m_fX * vPosition.m_fX + fY + fZ) + plane.m_fDistance + fRadius > 0.0f)
    {
        vPosition.m_fX = MG_SOLVE_PLANE(fY, fZ, plane.m_fDistance + fRadius, plane.m_vNormal.m_fX);
    }

    plane = m_pCamera->GetViewVolume(MG_PLANE_RIGHT);

    fZ = plane.m_vNormal.m_fZ * vPosition.m_fZ;
    fY = plane.m_vNormal.m_fY * vPosition.m_fY;

    if ((plane.m_vNormal.m_fX * vPosition.m_fX + fY + fZ) + plane.m_fDistance + fRadius > 0.0f)
    {
        vPosition.m_fX = MG_SOLVE_PLANE(fY, fZ, plane.m_fDistance + fRadius, plane.m_vNormal.m_fX);
    }

    plane = m_pCamera->GetViewVolume(MG_PLANE_TOP);

    fZ = plane.m_vNormal.m_fZ * vPosition.m_fZ;
    fX = plane.m_vNormal.m_fX * vPosition.m_fX;

    if ((fX + plane.m_vNormal.m_fY * vPosition.m_fY + fZ) + plane.m_fDistance + fRadius > 0.0f)
    {
        vPosition.m_fY = MG_SOLVE_PLANE(fX, fZ, plane.m_fDistance + fRadius, plane.m_vNormal.m_fY);
    }

    plane = m_pCamera->GetViewVolume(MG_PLANE_BOTTOM);

    fZ = plane.m_vNormal.m_fZ * vPosition.m_fZ;
    fX = plane.m_vNormal.m_fX * vPosition.m_fX;

    if ((fX + plane.m_vNormal.m_fY * vPosition.m_fY + fZ) + plane.m_fDistance + fRadius > 0.0f)
    {
        vPosition.m_fY = MG_SOLVE_PLANE(fX, fZ, plane.m_fDistance + fRadius, plane.m_vNormal.m_fY);
    }
}

// PC 0x00682100
BOOL CMiniGame::CollidePlayer(CMGObject* pObject, int nPlayer)
{
    if (nPlayer <= -1 || nPlayer >= m_nNumPlayers || m_pPlayerShips[nPlayer].m_pModel == NULL)
    {
        return FALSE;
    }

    if (m_pPlayerShips[nPlayer].InRange(pObject))
    {
        return pObject->Collides(&m_pPlayerShips[nPlayer]);
    }

    return FALSE;
}

// PC 0x00682180
float CMiniGame::ComputeHeight(Vector vPosition, bool bWalkable)
{
    CRoom* pRoom = NULL;
    CRoomSurfaceMeshHitInfo cHitInfo(0xFFFFFFFF, REQUIREMENT_LIST_ALL);
    Vector vStart(vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ + 1000.0f);
    Vector vEnd(vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ - 1000.0f);

    for (int i = 0; i < m_nNumRooms; i++)
    {
        if (m_pRooms[i].CheckAABBWalkable(vStart, vEnd, cHitInfo, TRUE, TRUE))
        {
            pRoom = &m_pRooms[i];
            break;
        }
    }

    if (pRoom != NULL)
    {
        return pRoom->ComputeHeight(vPosition, bWalkable, FALSE);
    }

    return 0.0f;
}

// PC 0x006822A0
CMGProjectile* CMiniGame::SpawnWeapon(CMGWeaponDef nWeapon, Vector& vPosition, int nTeam, CMGElement eElement)
{
    return m_cObjManager.AddWeapon(nWeapon, vPosition, nTeam, eElement);
}

// PC 0x006822B0
CAurScene* CMiniGame::RSRGetScene()
{
    return g_pScene;
}

// PC 0x006822C0
void CMiniGame::AddAllegiancePoints(int nPoints)
{
    if (nPoints > 0)
    {
        m_nEnemyPoints += nPoints;
    }
    else if (nPoints < 0)
    {
        m_nFriendlyPoints -= nPoints;
        m_cStats.m_nNumFriendliesKilled++;
        return;
    }

    m_cStats.m_nNumEnemiesKilled++;
}

// PC 0x006822F0
void CMiniGame::SetCameraShake(float fDuration, float fStrength)
{
    m_fShakeDuration = fDuration;
    m_fShakeTime = fDuration;
    m_fShakeStrength = fStrength;

    for (int i = 0; i < m_nNumPlayers; i++)
    {
        g_pAppBase->m_cXbInput.SetRumble(RUMBLE_RIGHT_MOTOR, fStrength / 30.0f, (unsigned long)(fDuration * 1000.0f), m_pPlayerShips[i].m_nGamepad);
        g_pAppBase->m_cXbInput.SetRumble(RUMBLE_LEFT_MOTOR, fStrength / 30.0f, (unsigned long)(fDuration * 1000.0f), m_pPlayerShips[i].m_nGamepad);
    }
}

// PC 0x006823C0
void CMiniGame::SetFreezeDuration(float fDuration)
{
    m_bFrozen = true;
    m_fFreezeDuration = fDuration;
    m_fFreezeTime = 0.0f;
    m_fFreezeFactor = 1.0f;
}

int CMiniGame::GetMissionGroup(int nMission)
{
    int nMissionGroup;
    C2DA* p2DA = new C2DA("mggroups", FALSE);

    if (p2DA->Load2DArray())
    {
        if (!p2DA->GetINTEntry(nMission, 0, &nMissionGroup))
        {
            EXOWARNING(FALSE, "CMiniGame::GetMissionGroup(): Couldn't read INT entry");
            nMissionGroup = -1;
        }
    }
    else
    {
        EXOWARNING(FALSE, "CMiniGame::GetMissionGroup(): Couldn't load mggroups.2da");
        nMissionGroup = -1;
    }

    delete p2DA;
    return nMissionGroup;
}

// PC 0x006823F0
void CMiniGame::StopGracefully()
{
    CAppBase* pAppBase = g_pAppBase;

    pAppBase->m_bPauseRequested = FALSE;
    pAppBase->m_bUnpauseRequested = FALSE;
    m_bStopping = true;

    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION) != NULL)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    }
}

void CMiniGame::ConfirmExit(void* pControl, int nParam)
{
    g_pAppBase->GetCampaign()->m_pMiniGame->StopGracefully();
}

void CMiniGame::CancelExit(void* pControl, int nParam)
{
    g_pAppBase->m_bPauseRequested = FALSE;
    g_pAppBase->m_bUnpauseRequested = FALSE;
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
}

// PC 0x00682430
void CMiniGame::StartCombatMusic()
{
    if (m_nCombatMusic == 0)
    {
        g_pExoSound->SetMusicState(g_pExoSound->m_nCombatMusicState, FALSE, FALSE);
    }

    m_nCombatMusic++;
}

// PC 0x00682460
void CMiniGame::EndCombatMusic()
{
    if (m_nCombatMusic == 1)
    {
        g_pExoSound->StartMusic();
    }

    m_nCombatMusic--;
}

// PC 0x00682490
void CMiniGame::Restart()
{
    g_pAppBase->GetCampaign()->ActivateMiniGame(m_nMission, m_bFromMenu, m_pPlayerShips->m_anSpecials[0], m_pPlayerShips->m_anSpecials[1], m_pPlayerShips->m_anSpecials[2]);
}

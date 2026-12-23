#include "clientoptions.h"
#include "twodimarray.h"
#include "math3d.h"
#include "exobase.h"
#include "nwclass.h"
#include "twodimarrays.h"
#include "swguicustompanel.h"
#include "swparty.h"
#include "partytables.h"
#include "nwcobject.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "aurora.h"
#include <string.h>
#include "nwccreature.h"
#include "nwccreaturestats.h"
#include "nwccreatureappearance.h"
#include "nwsvartable.h"
#include "nwcmodule.h"
#include "nwcarea.h"

CExoString g_sUnlockedMovie;
float creaturewindintensity = 2.5f;
float KeyboardCameraRotationSpeed = -1.0f;
float KeyboardCameraRotationAccl = -1.0f;
float KeyboardCameraRotationDecel = -1.0f;

void AurSetVSyncState(bool bEnabled);
// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
CClientOptions::~CClientOptions()
{
}
// PC 0x0066A6C0 GOG 0x0066A460 Xbox 0x0005E330
void CClientOptions::SetCameraMode(unsigned char nMode)
{
    m_nCameraMode = nMode;
    if (nMode == CAMERA_MODE_BG || nMode == CAMERA_MODE_CHASE)
    {
        m_nPreviousCameraMode = nMode;
    }
    if (nMode == CAMERA_MODE_DIALOG)
    {
        g_ForceSight = false;
    }
}

// Dead code: not in the PC executable
void CClientOptions::ToggleCameraMode()
{
    if (m_nCameraMode == CAMERA_MODE_EQ)
    {
        SetCameraMode(m_nPreviousCameraMode);
    }
    else
    {
        SetCameraMode(CAMERA_MODE_EQ);
    }
}
#ifndef _XBOX
// Dead code: not in the PC executable
void CClientOptions::SetAlwaysRun(BOOL bAlwaysRun)
{
    if (m_bAlwaysRun != bAlwaysRun)
    {
        CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
        if (pMessage != NULL && pMessage->SendPlayerToServerInput_AlwaysRun(bAlwaysRun))
        {
            m_bAlwaysRun = bAlwaysRun;
        }
    }
}
#endif
// PC 0x0066A6E0 GOG 0x0066A480 Xbox 0x0005E350
void CClientOptions::SetFullScreenEnabled(BOOL bEnabled)
{
    if (bEnabled != m_bFullScreen)
    {
        g_nReInitializing = (bEnabled != FALSE) + 1;
        m_bFullScreen = bEnabled;
    }
}

// Dead code: not in the PC executable
void CClientOptions::SetShadowDetail(unsigned char nDetail)
{
    if (nDetail > OBJECT_SHADOWS_ALL || m_nObjectShadowMode == nDetail)
    {
        return;
    }

    m_nObjectShadowMode = nDetail;

    if (g_pAppManager->GetClientExoApp()->GetModule() != NULL)
    {
        CSWCArea* pArea = g_pAppManager->GetClientExoApp()->GetModule()->m_pArea;
        if (pArea != NULL)
        {
            for (int i = 0; i < pArea->m_lstObjectIds.num; i++)
            {
                CGameObject* pGameObject =
                    g_pAppManager->GetClientExoApp()->GetGameObject(pArea->m_lstObjectIds[i]);
                if (pGameObject == NULL)
                {
                    continue;
                }

                CSWCObject* pObject = pGameObject->AsSWCObject();
                if (pObject == NULL)
                {
                    continue;
                }

                if (pObject->AsSWCPlaceable() != NULL ||
                    (pObject->AsSWCCreature() != NULL &&
                     pObject->GetId() != g_pAppManager->GetClientExoApp()->GetPlayerCreatureId()))
                {
                    pObject->RemoveShadowBlob();
                    if (nDetail != OBJECT_SHADOWS_ALL)
                    {
                        pObject->ApplyShadowBlob();
                    }
                }
                else if (pObject->GetAnimationBase() != NULL)
                {
                    pObject->RemoveShadowBlob();
                }
            }
        }
    }

    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        pPlayer->RemoveShadowBlob();
        if (nDetail == 0)
        {
            pPlayer->ApplyShadowBlob();
        }
    }
}

// PC 0x0066A710 GOG 0x0066A4B0 Xbox 0x0005E3C0
void CClientOptions::SetAutoLevelUpNPCs(BOOL bEnabled)
{
    m_bAutoLevelUpNPCs = bEnabled;
    if (m_bAutoLevelUpNPCs)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
        if (pServerExoApp != NULL)
        {
            pServerExoApp->GetPartyTable()->AutoLevelUpNPCs();
        }
    }
}
#ifndef _XBOX
// PC 0x0066A750 GOG 0x0066A4F0
int CClientOptions::SaveOptions()
{
    CExoIni cIni;
    int i;
    BOOL bPlayerCreated = FALSE;
    CExoString sValue;
    sValue.Format("%d", m_bCombatMovement);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Combat Movement");
    sValue.Format("%d", m_bReverseMinigameYAxis);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Reverse Minigame YAxis");
    sValue.Format("%d", m_bReverseIngame);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Reverse Ingame YAxis");
    sValue.Format("%d", m_bReverseMouseButtons);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Reverse Mouse Buttons");
    sValue.Format("%d", m_bEnableScreenShot);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "EnableScreenShot");
    sValue.Format("%d", m_bAutoSave);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options", "AutoSave");
    sValue.Format("%d", m_bMouseLook);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options", "Mouse Look");
    sValue.Format("%d", m_bAutoLevelUpNPCs);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Auto Level Up NPCs");
    sValue.Format("%d", m_nDifficultyLevel);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Difficulty Level");
    sValue.Format("%d", m_nMouseSensitivity);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Mouse Sensitivity");
    sValue.Format("%d", m_bMouseTeleporting);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Enable Mouse Teleporting To Buttons");
    sValue.Format("%d", m_bStatusSummary);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Status Summary");
    sValue.Format("%d", m_bFloatingNumbers);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Floating Numbers");
    sValue.Format("%d", m_bMiniMap);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options", "Mini Map");
    sValue.Format("%d", m_bSubtitles);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options", "Subtitles");
    sValue.Format("%d", m_bTutorialPopups);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Tutorial Popups");
    sValue.Format("%d", m_bHideUnequippable);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Hide Unequippable");
    sValue.Format("%d", m_bUseSmallFonts);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Use Small Fonts");
    sValue.Format("%d", m_bHideInGameGUI);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Hide InGame GUI");
    char nGlobalValue = 0;
    CExoString sGlobal("GBL_MAIN_SITH_LORD");
    if (g_pAppManager->m_pServerExoApp != NULL)
    {
        g_pAppManager->m_pServerExoApp->GetGlobalVariableTable()
            ->GetValueNumber(sGlobal, nGlobalValue);
        sValue.Format("%d", nGlobalValue);
    }
    else
    {
        sValue.Format("%d", m_nCurSithLord);
    }
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "CurSithLord");
    sGlobal = "GBL_GAME_COMPLETE";
    if (g_pAppManager->m_pServerExoApp != NULL)
    {
        g_pAppManager->m_pServerExoApp->GetGlobalVariableTable()
            ->GetValueNumber(sGlobal, nGlobalValue);
        m_nGameCompleted = nGlobalValue;
        sValue.Format("%d", nGlobalValue);
    }
    else
    {
        sValue.Format("%d", m_nGameCompleted);
    }
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "GameCompleted");
    if (g_pAppManager->m_pServerExoApp == NULL)
    {
        sValue.Format("%d", m_nPCGender);
        cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                           "PCGender");
        sValue.Format("%d", m_nAppearanceType);
        cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                           "AppearanceType");
        sValue.Format("%d", m_nBodyVariation);
        cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                           "BodyVariation");
        sValue.Format("%d", m_nTextureVariation);
        cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                           "TextureVariation");
    }
    else
    {
        CSWCCreature* pPlayer =
            g_pAppManager->m_pClientExoApp->GetSWParty()->GetPlayerCharacter();
        if (pPlayer != NULL)
        {
            CSWSCreature* pServerCreature = pPlayer->GetServerCreature();
            if (pServerCreature != NULL && pServerCreature->m_bPlayerCreated)
            {
                bPlayerCreated = TRUE;
            }
        }
        if (pPlayer != NULL && (m_nGameCompleted > 2 || bPlayerCreated))
        {
            sValue.Format("%d", pPlayer->GetStats()->m_nGender);
            cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                               "PCGender");
            CCAppearanceInfo cAppearance = *pPlayer->GetAppearance();
            sValue.Format("%d", cAppearance.m_nAppearance);
            cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                               "AppearanceType");
            sValue.Format("%d", cAppearance.m_nBodyVariation);
            cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                               "BodyVariation");
            sValue.Format("%d", cAppearance.m_nTextureVar);
            cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                               "TextureVariation");
        }
        else
        {
            sValue.Format("%d", m_nPCGender);
            cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                               "PCGender");
            sValue.Format("%d", m_nAppearanceType);
            cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                               "AppearanceType");
            sValue.Format("%d", m_nBodyVariation);
            cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                               "BodyVariation");
            sValue.Format("%d", m_nTextureVariation);
            cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                               "TextureVariation");
        }
    }
    sValue.Format("%d", m_bAutopauseNewTargetSelected);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Autopause Options",
                       "New Target Selected");
    sValue.Format("%d", m_bAutopauseActionMenu);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Autopause Options",
                       "Action Menu");
    sValue.Format("%d", m_bAutopausePartyKilled);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Autopause Options",
                       "Party Killed");
    sValue.Format("%d", m_bAutopauseEnemySighted);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Autopause Options",
                       "Enemy Sighted");
    sValue.Format("%d", m_bAutopauseMineSighted);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Autopause Options",
                       "Mine Sighted");
    sValue.Format("%d", m_bAutopauseEndOfCombatRound);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Autopause Options",
                       "End Of Combat Round");
    sValue.Format("%d", m_nBrightness);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                       "Brightness");
    sValue.Format("%d", m_nShadows);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options", "Shadows");
    sValue.Format("%d", m_nSoftShadows);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                       "Soft Shadows");
    sValue.Format("%d", m_nGrass);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options", "Grass");
    sValue.Format("%d", m_nTexQual);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                       "Texture Quality");
    sValue.Format("%d", m_nAntiAlias);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                       "Anti Aliasing");
    sValue.Format("%d", m_nFrameBuffer);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                       "Frame Buffer");
    sValue.Format("%d", m_nAnisotropy);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                       "Anisotropy");
    sValue.Format("%d", m_nVSync);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options", "V-Sync");
    sValue.Format("%d", m_nMovieVolume);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Sound Options",
                       "Movie Volume");
    sValue.Format("%d", m_nSoundEffectsVolume);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Sound Options",
                       "Sound Effects Volume");
    sValue.Format("%d", m_nVoiceVolume);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Sound Options",
                       "Voiceover Volume");
    sValue.Format("%d", m_nMusicVolume);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Sound Options",
                       "Music Volume");
    CExoString sMovie;
    for (i = 0; i < 11; i++)
    {
        sMovie.Format("Movie%2d", i);
        sValue.Format("%d", m_aMoviesShown[i]);
        cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Movies Shown",
                           sMovie.CStr());
    }
    sValue.Format("%f", m_fKeyboardCameraDPS);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Keyboard Camera DPS");
    sValue.Format("%f", m_fKeyboardCameraAcceleration);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Keyboard Camera Acceleration");
    sValue.Format("%f", m_fKeyboardCameraDeceleration);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Keyboard Camera Deceleration");
    sValue.Format("%d", m_bEnableTooltips);
    cIni.WriteIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                       "Enable Tooltips");
    return 1;
}
#endif
// PC 0x0066CF00 GOG 0x0066CCA0 Xbox 0x0005E8D0
void CClientOptions::ApplySoundOptions()
{
    if (g_pExoSound != NULL)
    {
        g_pExoSound->SetMusicVolume(m_nMusicVolume * 0.01f, FALSE);
        g_pExoSound->SetDialogVolume(m_nVoiceVolume * 0.01f);
        g_pExoSound->SetSoundEffectVolume(m_nSoundEffectsVolume * 0.01f);
    }
}

void CClientOptions::SetMovieShown(const CExoString& sMovie, BOOL bShown)  // PC 0x0066CF70 GOG 0x0066CD10 Xbox 0x0005E940
{
    if (g_pRules == NULL || g_pRules->m_p2DArrays == NULL)
    {
        return;
    }

    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    EXOXBOXASSERT(p2DArrays->m_pMovies2DA);
    C2DA* pMovies = p2DArrays->m_pMovies2DA;
    int nRow = pMovies->GetRowIndex(sMovie);
    if (nRow < 0)
    {
        char* pDot = strrchr(sMovie.CStr(), '.');
        char* pSlash = strrchr(sMovie.CStr(), '\\');
        if (pDot == NULL || pSlash == NULL)
        {
            return;
        }
        unsigned int nLength = strlen(sMovie.CStr());
        int nDot = pDot - sMovie.CStr() + 1;
        int nSlash = pSlash - sMovie.CStr() + 1;
        CExoString sName = sMovie.Right(nLength - nSlash);
        sName = sName.Left(nDot - nSlash - 1);
        p2DArrays = g_pRules->m_p2DArrays;
#ifdef _XBOX
        nRow = (unsigned char)p2DArrays->GetMovies2DA()->GetRowIndex(sName);
#else
        pMovies = p2DArrays->m_pMovies2DA;
        nRow = (unsigned char)pMovies->GetRowIndex(sName);
#endif
        if (nRow < 0)
        {
            return;
        }
    }
    unsigned int nByte = (unsigned int)nRow >> 3;
    if (nByte >= 11)
    {
        return;
    }
    int nBit = nRow - 8 * nByte;
    if (bShown)
    {
        m_aMoviesShown[nByte] = (1 << nBit) | m_aMoviesShown[nByte];
    }
    else
    {
        m_aMoviesShown[nByte] = ~(1 << nBit) & m_aMoviesShown[nByte];
    }
    g_pAppManager->m_pClientExoApp->SaveOptions();
}
// PC 0x0066D130 GOG 0x0066CED0 Xbox 0x0005EAC0
int CClientOptions::GetMovieShown(const CResRef& sMovie)
{
    CExoString sName;
    sMovie.CopyToString(sName);
    if (sName.CompareNoCase(g_sUnlockedMovie))
    {
        return 1;
    }

    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    EXOXBOXASSERT(p2DArrays->m_pMovies2DA);
    C2DA* const pMovies = p2DArrays->m_pMovies2DA;
    int nRow = pMovies->GetRowIndex(sName);
    if (nRow < 0)
    {
        return 0;
    }
    unsigned char nByte = nRow / 8;
    if (nByte >= 11)
    {
        return 0;
    }
    unsigned char nBit = nRow - 8 * nByte;
    return m_aMoviesShown[nByte] & (1 << nBit);
}
// PC 0x0066D240 GOG 0x0066CFE0
void CClientOptions::SetDefaultGameplayOptions()
{
    m_bAutoLevelUpNPCs = 0;
    m_bMouseLook = 0;
    m_bAutoSave = 1;
    m_bReverseMinigameYAxis = 0;
    m_bReverseIngame = 0;
    m_bCombatMovement = 1;
    m_nDifficultyLevel = 1;
    m_nCurSithLord = 0;
    m_nGameCompleted = 0;
    m_nPCGender = 0;
    m_nAppearanceType = 0;
    m_nBodyVariation = 0;
    m_nTextureVariation = 0;
}
// PC 0x0066D270 GOG 0x0066D010
void CClientOptions::SetDefaultAutopauseOptions()
{
    m_bAutopauseEndOfCombatRound = 0;
    m_bAutopauseEnemySighted = 1;
    m_bAutopauseMineSighted = 0;
    m_bAutopausePartyKilled = 1;
    m_bAutopauseActionMenu = 0;
    m_bAutopauseNewTargetSelected = 1;
}
#ifndef _XBOX
// PC 0x0066D290 GOG 0x0066D030
void CClientOptions::SetDefaultAdvancedGraphicsOptions()
{
    m_nFrameBuffer = 1;
    m_nAnisotropy = 1;
    m_nTexCon = 1;
    m_nTexQual = 0;
    m_nVSync = 0;
    m_nAntiAlias = 0;
    m_nSoftShadows = 1;
}
#endif
// PC 0x0066D2B0 GOG 0x0066D050
void CClientOptions::SetDefaultSoundOptions()
{
    m_nMusicVolume = 85;
    m_nVoiceVolume = 85;
    m_nSoundEffectsVolume = 85;
    m_nMovieVolume = 85;
}
#ifndef _XBOX
// PC 0x0066D2C0 GOG 0x0066D060
int CClientOptions::SetDefaultAdvancedSoundOptions()
{
    int nEAXMode;
    if (g_pExoSound->GetBestEAXAvailable() > 3)
    {
        nEAXMode = 3;
        m_nEAXMode = 3;
    }
    else
    {
        nEAXMode = g_pExoSound->GetBestEAXAvailable();
        m_nEAXMode = nEAXMode;
    }
    m_bForceSoftware = 0;
    return nEAXMode;
}
#endif
// PC 0x0066D300 GOG 0x0066D0A0 Xbox 0x0005EC20
float CClientOptions::GetGammaSetting()
{
#ifdef _XBOX
    return m_fGammaMax - (m_nBrightness * 0.01f) * (m_fGammaMax - m_fGammaMin);
#else
    int nBrightness = m_nBrightness + GAMMA_BRIGHTNESS_OFFSET;
    if (nBrightness >= 100)
    {
        nBrightness = 100;
    }
    return m_fGammaMax - (m_fGammaMax - m_fGammaMin) * (nBrightness * 0.01f);
#endif
}
#ifndef _XBOX
// PC 0x0066D330 GOG 0x0066D0D0
float CClientOptions::GetMouseSenSetting()
{
    float fPercent = m_nMouseSensitivity * 0.01f;
    return fPercent * 45.0f + 10.0f;
}
// PC 0x0066D360 GOG 0x0066D100
float CClientOptions::GetCameraKeyboardDPS()
{
    if (KeyboardCameraRotationSpeed != -1.0f)
    {
        return KeyboardCameraRotationSpeed;
    }
    return m_fKeyboardCameraDPS;
}

// Dead code: not in the PC executable
void CClientOptions::SetCameraKeyboardDPS(float fDPS)
{
    if (KeyboardCameraRotationSpeed != -1.0f)
    {
        KeyboardCameraRotationSpeed = fDPS;
    }
    m_fKeyboardCameraDPS = fDPS;
}
// PC 0x0066D390 GOG 0x0066D130
float CClientOptions::GetCameraKeyboardAcceleration()
{
    if (KeyboardCameraRotationAccl != -1.0f)
    {
        return KeyboardCameraRotationAccl;
    }
    return m_fKeyboardCameraAcceleration;
}

// Dead code: not in the PC executable
void CClientOptions::SetCameraKeyboardAcceleration(float fAcceleration)
{
    if (KeyboardCameraRotationAccl != -1.0f)
    {
        KeyboardCameraRotationAccl = fAcceleration;
    }
    m_fKeyboardCameraAcceleration = fAcceleration;
}
// PC 0x0066D3C0 GOG 0x0066D160
float CClientOptions::GetCameraKeyboardDeceleration()
{
    if (KeyboardCameraRotationDecel != -1.0f)
    {
        return KeyboardCameraRotationDecel;
    }
    return m_fKeyboardCameraDeceleration;
}

// Dead code: not in the PC executable
void CClientOptions::SetCameraKeyboardDeceleration(float fDeceleration)
{
    if (KeyboardCameraRotationDecel != -1.0f)
    {
        KeyboardCameraRotationDecel = fDeceleration;
    }
    m_fKeyboardCameraDeceleration = fDeceleration;
}
// PC 0x0066D3F0 GOG 0x0066D190
void CClientOptions::SetEnableHardwareMouseCursor(BOOL bEnabled)
{
    if (g_pAppManager != NULL)
    {
        CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
        if (pClientExoApp != NULL)
        {
            if (bEnabled)
            {
                pClientExoApp->SetMouseMode(0);
            }
            else
            {
                pClientExoApp->SetMouseMode(1);
            }
            m_bHardwareMouseCursor = bEnabled;
        }
    }
}
// PC 0x0066D430 GOG 0x0066D1D0
void CClientOptions::SetShadows(unsigned long nShadows)
{
    m_nShadows = nShadows;
    if (nShadows != 0)
    {
        AurEnableShadows();
        return;
    }
    AurDisableShadows();
}
// PC 0x0066D450 GOG 0x0066D1F0
void CClientOptions::SetSoftShadows(unsigned long nSoftShadows)
{
    m_nSoftShadows = nSoftShadows;
    if (nSoftShadows != 0)
    {
        AurEnableSoftShadows();
        return;
    }
    AurDisableSoftShadows();
}
// PC 0x0066D470 GOG 0x0066D210
void CClientOptions::SetGrass(unsigned long nGrass)
{
    m_nGrass = nGrass;
    if (nGrass != 0)
    {
        AurDisableGrass();
    }
    else
    {
        AurEnableGrass();
    }
}

#ifndef _XBOX
void CClientOptions::SetAntiAlias(unsigned char nAntiAlias)  // PC 0x0066D490 GOG 0x0066D230
{
    m_nAntiAlias = nAntiAlias;
    AurSetAntiAliasingMode(nAntiAlias);
}
#endif
// PC 0x0066D4B0 GOG 0x0066D250
int CClientOptions::SetTexQual(unsigned char nTexQual)
{
    m_nTexQual = nTexQual;
    return g_pAppManager->m_pClientExoApp->SetTexturePack(nTexQual);
}

#ifndef _XBOX
void CClientOptions::SetFrameBuffer(unsigned long nFrameBuffer)  // PC 0x0066D4D0 GOG 0x0066D270
{
    CSWParty* pParty = g_pAppManager->m_pClientExoApp->GetSWParty();
    m_nFrameBuffer = nFrameBuffer;
    if (nFrameBuffer != 0)
    {
        AurEnableFrameBufferEffects();
        if (pParty != NULL)
        {
            for (unsigned char i = 0; i < pParty->m_nCharacters; i++)
            {
                CSWCCreature* pCreature = pParty->GetCharacter(i);
                if (pCreature != NULL &&
                    pCreature->HasVisualEffectApplied(8002) &&
                    (unsigned char)
                            AurCheckFrameBufferModificationsAvailable() != FALSE)
                {
                    pCreature->DeleteVisualEffect(8002);
                    Vector vOffset;
                    pCreature->AddVisualEffect(8000, FALSE, OBJECT_INVALID, OBJECT_INVALID,
                                               0, 0, vOffset);
                }
            }
        }
    }
    else
    {
        AurDisableFrameBufferEffects();
        if (pParty != NULL)
        {
            for (unsigned char i = 0; i < pParty->m_nCharacters; i++)
            {
                CSWCCreature* pCreature = pParty->GetCharacter(i);
                if (pCreature != NULL &&
                    pCreature->HasVisualEffectApplied(8000) &&
                    (unsigned char)
                            AurCheckFrameBufferModificationsAvailable() != FALSE)
                {
                    pCreature->DeleteVisualEffect(8000);
                    Vector vOffset;
                    pCreature->AddVisualEffect(8002, FALSE, OBJECT_INVALID, OBJECT_INVALID,
                                               0, 0, vOffset);
                }
            }
        }
    }
}
// PC 0x0066D640 GOG 0x0066D3E0
void CClientOptions::SetAnisotropy(unsigned long nAnisotropy)
{
    m_nAnisotropy = nAnisotropy;
    SetAnisotropicFilter(nAnisotropy);
}
// PC 0x0066D660 GOG 0x0066D400
void CClientOptions::SetVSync(unsigned long nVSync)
{
    m_nVSync = nVSync;
    if (nVSync != 0)
    {
        AurSetVSyncState(1);
    }
    else
    {
        AurSetVSyncState(0);
    }
}

// Dead code: not in the PC executable
void CClientOptions::SetToolTipTimeDelay(float fDelay)
{
    m_fToolTipDelay = fDelay;
    if (g_pGuiMan != NULL)
    {
        g_pGuiMan->m_fToolTipDelay = fDelay;
    }
}
#endif

// Dead code: not in the PC executable
void CClientOptions::SetUseSmallFonts(BOOL bSmallFonts)
{
    m_bUseSmallFonts = bSmallFonts;
    m_nFontMode = (bSmallFonts == FALSE) + 1;
    if (g_pGuiMan != NULL)
    {
#ifndef _XBOX
        g_pGuiMan->UpdateAllFonts();
#endif
    }
}
// PC 0x0066D690 GOG 0x0066D430
void CClientOptions::SetDefaultFeedbackOptions()
{
    m_bHideUnequippable = 0;
    m_bTutorialPopups = 1;
    m_bSubtitles = 1;
    m_bMiniMap = 1;
    m_bFloatingNumbers = 1;
    m_bStatusSummary = 1;
    m_bDialogSubtitles = 0;
    m_bTooltipHelp = 1;
    m_bUseSmallFonts = 0;
    m_bHideInGameGUI = 0;
    m_bEnableTooltips = 1;
    SetUseSmallFonts(m_bUseSmallFonts);
}
// PC 0x0066D6E0 GOG 0x0066D480
int CClientOptions::SetDefaultGraphicsOptions()
{
    m_nBrightness = 57;
    m_fGammaMin = 0.23f;
    m_fGammaMax = 2.0f;
    m_nShadows = 1;
    m_nGrass = 1;
    m_nScreenRes = 1;
    return 1;
}
// PC 0x0066D710 GOG 0x0066D4B0
void CClientOptions::SetDefaultMouseOptions()
{
    m_bReverseMouseButtons = FALSE;
    m_nMouseSensitivity = 44;
}

// Dead code: not in the PC executable
void CClientOptions::SetDefaultScreenShotOptions()
{
    m_bEnableScreenShot = 0;
}
// PC 0x0066D720 GOG 0x0066D4C0
void CClientOptions::SetDefaultKeyboardCamera()
{
    if (KeyboardCameraRotationSpeed != -1.0f)
    {
        KeyboardCameraRotationSpeed = 200.0f;
    }
    m_fKeyboardCameraDPS = 200.0f;
    if (KeyboardCameraRotationAccl != -1.0f)
    {
        KeyboardCameraRotationAccl = 500.0f;
    }
    m_fKeyboardCameraAcceleration = 500.0f;
    if (KeyboardCameraRotationDecel != -1.0f)
    {
        KeyboardCameraRotationDecel = 2000.0f;
    }
    m_fKeyboardCameraDeceleration = 2000.0f;
}

// Dead code: not in the PC executable
void CClientOptions::SetDefaultGamma()
{
    m_nBrightness = 57;
    m_fGammaMin = 0.23f;
    m_fGammaMax = 2.0f;
}

// Dead code: not in the PC executable
void CClientOptions::SetDefaultMouseSen()
{
    m_nMouseSensitivity = 44;
}
// PC 0x0066D7A0 GOG 0x0066D540
void CClientOptions::SetDefaultOptions()
{
    SetDefaultGameplayOptions();
    SetDefaultFeedbackOptions();
    SetDefaultAutopauseOptions();
    SetDefaultGraphicsOptions();
    SetDefaultAdvancedGraphicsOptions();
    SetDefaultSoundOptions();
    SetDefaultMouseOptions();
    m_bEnableScreenShot = 0;
    SetDefaultKeyboardCamera();
    memset(m_aMoviesShown, 0, sizeof(m_aMoviesShown));
    m_bEnableCheats = FALSE;
    m_nCheatFlags = 0;
    m_nDebugFlags = 0;
}
#ifndef _XBOX
CClientOptions::CClientOptions()  // PC 0x0066D8A0 GOG 0x0066D640
{
    m_nCameraMode = CClientOptions::CAMERA_MODE_ON_A_STICK;
    m_nPreviousCameraMode = 1;
    m_nAmbientSoundOptions = DEFAULT_AMBIENT_SOUND_OPTIONS;
    m_nHideFadeGeometryMode = 0;
    m_nGoreLevel = 2;
    m_bCameraShake = 1;
    m_bAlwaysRun = 0;
    m_bFullScreen = 0;
    m_bTimedEventDisplay = 1;
    m_bScreenEdgeCameraTurn = 1;
    m_nObjectShadowMode = OBJECT_SHADOWS_ALL;
    m_fCameraZoomSpeed = 3.0f;
    m_fCameraTurnSpeed = 1.0f;
    m_nNumShadowLights = 3;
    m_nActionFeedbackMode = 2;
    m_nCreatureWindMode = WIND_PLAYER;
    m_nFontMode = 2;
    m_fCameraFollowRate = 5.0f;
    m_fToolTipDelay = 1.0f;
    if (g_pGuiMan != NULL)
    {
#ifndef _XBOX
        g_pGuiMan->m_fToolTipDelay = 1.0f;
#endif
    }
    m_bEnableTooltips = 1;
    m_nCurSithLord = 0;
    m_nGameCompleted = 0;
    m_nPCGender = 0;
    m_nAppearanceType = 0;
    m_nBodyVariation = 0;
    m_nTextureVariation = 0;
    m_bMouseTeleporting = TRUE;
    SetDefaultOptions();
}
#endif
BOOL CClientOptions::LoadOptions(BOOL bSetAntiAliasing)  // PC 0x0066D930 GOG 0x0066D6D0
{
    SetDefaultOptions();
    CExoIni cIni;
    CExoString sValue;
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Difficulty Level"))
    {
        m_nDifficultyLevel = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Auto Level Up NPCs"))
    {
        SetAutoLevelUpNPCs(sValue.AsINT());
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Mouse Look"))
    {
        m_bMouseLook = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options", "AutoSave"))
    {
        m_bAutoSave = sValue.AsINT();
        BOOL bAutoSave = m_bAutoSave != 0;
        m_bAutoSave = bAutoSave;
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Reverse Minigame YAxis"))
    {
        m_bReverseMinigameYAxis = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Reverse Ingame YAxis"))
    {
        m_bReverseIngame = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Combat Movement"))
    {
        m_bCombatMovement = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Mouse Sensitivity"))
    {
        m_nMouseSensitivity = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Enable Mouse Teleporting To Buttons"))
    {
        m_bMouseTeleporting = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Hide Unequippable"))
    {
        m_bHideUnequippable = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Tutorial Popups"))
    {
        m_bTutorialPopups = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Subtitles"))
    {
        m_bSubtitles = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options", "Mini Map"))
    {
        m_bMiniMap = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Floating Numbers"))
    {
        m_bFloatingNumbers = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Status Summary"))
    {
        m_bStatusSummary = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Use Small Fonts"))
    {
        SetUseSmallFonts(sValue.AsINT());
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Hide InGame GUI"))
    {
        m_bHideInGameGUI = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "CurSithLord"))
    {
        m_nCurSithLord = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "GameCompleted"))
    {
        m_nGameCompleted = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "PCGender"))
    {
        m_nPCGender = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "AppearanceType"))
    {
        m_nAppearanceType = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "BodyVariation"))
    {
        m_nBodyVariation = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "TextureVariation"))
    {
        m_nTextureVariation = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Autopause Options",
                          "End Of Combat Round"))
    {
        m_bAutopauseEndOfCombatRound = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Autopause Options",
                          "Enemy Sighted"))
    {
        m_bAutopauseEnemySighted = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Autopause Options",
                          "Mine Sighted"))
    {
        m_bAutopauseMineSighted = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Autopause Options",
                          "Party Killed"))
    {
        m_bAutopausePartyKilled = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Autopause Options",
                          "Action Menu"))
    {
        m_bAutopauseActionMenu = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Autopause Options",
                          "New Target Selected"))
    {
        m_bAutopauseNewTargetSelected = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                          "Brightness"))
    {
        m_nBrightness = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                          "Shadows"))
    {
        SetShadows(sValue.AsINT());
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                          "AllowSoftShadows"))
    {
#ifndef _XBOX
        if (sValue.AsINT() == 1)
        {
            AurATIUnlockSoftShadowsForHotFix();
        }
#endif
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                          "Soft Shadows"))
    {
        SetSoftShadows(sValue.AsINT());
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                          "Grass"))
    {
        SetGrass(sValue.AsINT());
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                          "Texture Quality"))
    {
        unsigned char nTexQual = sValue.AsINT();
        m_nTexQual = nTexQual;
        CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
        pClientExoApp->SetTexturePack(nTexQual);
    }
    if (bSetAntiAliasing &&
        cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                          "Anti Aliasing"))
    {
        SetAntiAlias(sValue.AsINT());
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                          "Frame Buffer"))
    {
#ifndef _XBOX
        SetFrameBuffer(sValue.AsINT());
#endif
    }
    if (bSetAntiAliasing &&
        cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                          "Anisotropy"))
    {
        SetAnisotropy(sValue.AsINT());
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Graphics Options",
                          "V-Sync"))
    {
#ifndef _XBOX
        SetVSync(sValue.AsINT());
#endif
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Sound Options",
                          "Music Volume"))
    {
        m_nMusicVolume = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Sound Options",
                          "Voiceover Volume"))
    {
        m_nVoiceVolume = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Sound Options",
                          "Sound Effects Volume"))
    {
        m_nSoundEffectsVolume = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Sound Options",
                          "Movie Volume"))
    {
        m_nMovieVolume = sValue.AsINT();
    }
    ApplySoundOptions();
    CExoString sMovie;
    for (int i = 0; i < 11; i++)
    {
        sMovie.Format("Movie%2d", i);
        cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Movies Shown",
                          sMovie.CStr());
        m_aMoviesShown[i] = sValue.AsINT();
    }
    m_bEnableCheats = FALSE;
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "EnableCheats"))
    {
        m_bEnableCheats = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Keyboard Camera DPS"))
    {
        float fValue = sValue.AsFLOAT();
        if (KeyboardCameraRotationSpeed != -1.0f)
        {
            KeyboardCameraRotationSpeed = fValue;
        }
        m_fKeyboardCameraDPS = fValue;
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Keyboard Camera Acceleration"))
    {
        float fValue = sValue.AsFLOAT();
        if (KeyboardCameraRotationAccl != -1.0f)
        {
            KeyboardCameraRotationAccl = fValue;
        }
        m_fKeyboardCameraAcceleration = fValue;
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Keyboard Camera Deceleration"))
    {
        float fValue = sValue.AsFLOAT();
        if (KeyboardCameraRotationDecel != -1.0f)
        {
            KeyboardCameraRotationDecel = fValue;
        }
        m_fKeyboardCameraDeceleration = fValue;
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Enable Tooltips"))
    {
        m_bEnableTooltips = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "Reverse Mouse Buttons"))
    {
        m_bReverseMouseButtons = sValue.AsINT();
    }
    if (cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options",
                          "EnableScreenShot"))
    {
        m_bEnableScreenShot = sValue.AsINT();
    }
    return TRUE;
}
#endif

#ifdef _XBOX
#include "LaunchData.h"

struct SXboxGammaRange
{
    float m_fMin;
    float m_fMax;
    float m_fDefault;
};
static SXboxGammaRange s_aXboxGammaRange[3] =
{
    { 0.1f, 2.0f, 1.0f },
    { 0.1f, 2.0f, 1.0f },
    { 0.1f, 2.0f, 1.0f }
};

void CClientOptions::SetDefaultGamma()  // Xbox 0x0005EB90
{
    unsigned long nFlags = XGetVideoFlags();
    int nMode;
    if ((nFlags & XC_VIDEO_FLAGS_HDTV_480p) || (nFlags & XC_VIDEO_FLAGS_HDTV_720p) ||
        (nFlags & XC_VIDEO_FLAGS_HDTV_1080i))
    {
        nMode = 2;
    }
    else if ((nFlags & XC_VIDEO_FLAGS_WIDESCREEN) || (nFlags & XC_VIDEO_FLAGS_LETTERBOX))
    {
        nMode = 1;
    }
    else
    {
        nMode = 0;
    }
    float fMin = s_aXboxGammaRange[nMode].m_fMin;
    float fMax = s_aXboxGammaRange[nMode].m_fMax;
    m_nBrightness = (unsigned char)((s_aXboxGammaRange[nMode].m_fDefault - fMin) / (fMax - fMin) * 100.0f);
    m_fGammaMin = fMin;
    m_fGammaMax = fMax;
}

void CClientOptions::SetDefaultOptions()  // Xbox 0x0005F8F0
{
    m_bAutopauseMineSighted = 0;
    m_bAutopausePartyKilled = 1;
    m_bAutopauseActionMenu = 0;
    m_bPauseVertMenu = 0;
    m_bAutopauseNewTargetSelected = 1;
    m_nMusicVolume = 85;
    m_nVoiceVolume = 85;
    m_nSoundEffectsVolume = 85;
    m_nMovieVolume = 85;
    m_bAutoLevelUpNPCs = 0;
    m_bMouseLook = 0;
    m_bAutoSave = 1;
    m_bReverseMinigameYAxis = 0;
    m_bReverseIngame = 0;
    m_bCombatMovement = 1;
    m_bGuiFade = 1;
    m_bHideUnequippable = 0;
    m_bTutorialPopups = 1;
    m_bSubtitles = 1;
    m_bMiniMap = 1;
    m_bRumble = 1;
    m_bFloatingNumbers = 1;
    m_bStatusSummary = 1;
    m_bAutopauseEndOfCombatRound = 0;
    m_bAutopauseEnemySighted = 1;
    m_nDifficultyLevel = 1;
    m_nCheatFlags = 0;
    m_nDebugFlags = 0;
    SetDefaultGamma();
    memset(m_aMoviesShown, 0, sizeof(m_aMoviesShown));
}

void CClientOptions::LoadFromGFF(CResGFF* pGFF, CResStruct* pStruct)  // Xbox 0x0005F2C0
{
    BOOL bSuccess;

    unsigned char nDefault;
    unsigned char nDifficulty = m_nDifficultyLevel;
    m_nDifficultyLevel = pGFF->ReadFieldBYTE(pStruct, "Difficulty", bSuccess,
                                             nDifficulty);
    m_bAutoLevelUpNPCs =
        pGFF->ReadFieldBYTE(pStruct, "AutoLevel", bSuccess, m_bAutoLevelUpNPCs);
    m_bMouseLook =
        pGFF->ReadFieldBYTE(pStruct, "AutoCentre", bSuccess, m_bMouseLook);
    m_bAutoSave =
        pGFF->ReadFieldBYTE(pStruct, "AutoSave", bSuccess, m_bAutoSave);

    m_bReverseMinigameYAxis =
        pGFF->ReadFieldBYTE(pStruct, "Reverse", bSuccess, m_bReverseMinigameYAxis);
    m_bReverseIngame =
        pGFF->ReadFieldBYTE(pStruct, "ReverseIngame", bSuccess, m_bReverseIngame);
    m_bCombatMovement =
        pGFF->ReadFieldBYTE(pStruct, "CombatMove", bSuccess, m_bCombatMovement);
    m_bGuiFade =
        pGFF->ReadFieldBYTE(pStruct, "GuiFade", bSuccess, m_bGuiFade);
    m_bHideUnequippable =
        pGFF->ReadFieldBYTE(pStruct, "HideUnequippable", bSuccess, m_bHideUnequippable);
    m_bTutorialPopups =
        pGFF->ReadFieldBYTE(pStruct, "ShowTutorial", bSuccess, m_bTutorialPopups);
    m_bSubtitles =
        pGFF->ReadFieldBYTE(pStruct, "ShowSubtitles", bSuccess, m_bSubtitles);
    m_bMiniMap =
        pGFF->ReadFieldBYTE(pStruct, "ShowMiniMap", bSuccess, m_bMiniMap);
    m_bRumble =
        pGFF->ReadFieldBYTE(pStruct, "Rumble", bSuccess, m_bRumble);
    m_bFloatingNumbers =
        pGFF->ReadFieldBYTE(pStruct, "ShowFloaty", bSuccess, m_bFloatingNumbers);
    m_bStatusSummary =
        pGFF->ReadFieldBYTE(pStruct, "ShowSummary", bSuccess, m_bStatusSummary);
    m_bAutopauseEndOfCombatRound =
        pGFF->ReadFieldBYTE(pStruct, "PauseEndRound", bSuccess, m_bAutopauseEndOfCombatRound);
    m_bAutopauseEnemySighted =
        pGFF->ReadFieldBYTE(pStruct, "PauseEnemy", bSuccess, m_bAutopauseEnemySighted);
    m_bAutopauseMineSighted =
        pGFF->ReadFieldBYTE(pStruct, "PauseMine", bSuccess, m_bAutopauseMineSighted);
    m_bAutopausePartyKilled =
        pGFF->ReadFieldBYTE(pStruct, "PausePartyKilled", bSuccess, m_bAutopausePartyKilled);
    m_bAutopauseActionMenu =
        pGFF->ReadFieldBYTE(pStruct, "PauseHorzMenu", bSuccess, m_bAutopauseActionMenu);
    m_bPauseVertMenu =
        pGFF->ReadFieldBYTE(pStruct, "PauseVertMenu", bSuccess, m_bPauseVertMenu);
    m_bAutopauseNewTargetSelected =
        pGFF->ReadFieldBYTE(pStruct, "PauseTriggers", bSuccess, m_bAutopauseNewTargetSelected);
    nDefault = m_nBrightness;
    m_nBrightness = pGFF->ReadFieldBYTE(pStruct, "Gamma", bSuccess, nDefault);
    nDefault = m_nMusicVolume;
    m_nMusicVolume = pGFF->ReadFieldBYTE(pStruct, "VolumeMusic", bSuccess, nDefault);
    nDefault = m_nVoiceVolume;
    m_nVoiceVolume = pGFF->ReadFieldBYTE(pStruct, "VolumeVO", bSuccess, nDefault);
    nDefault = m_nSoundEffectsVolume;
    m_nSoundEffectsVolume = pGFF->ReadFieldBYTE(pStruct, "VolumeFX", bSuccess, nDefault);
    nDefault = m_nMovieVolume;
    m_nMovieVolume = pGFF->ReadFieldBYTE(pStruct, "VolumeMovie", bSuccess, nDefault);
    if (g_pExoSound != NULL)
    {
        g_pExoSound->SetMusicVolume(m_nMusicVolume * 0.01f, FALSE);
        g_pExoSound->SetDialogVolume(m_nVoiceVolume * 0.01f);
        g_pExoSound->SetSoundEffectVolume(m_nSoundEffectsVolume * 0.01f);
    }
    pGFF->ReadFieldVOID(pStruct, m_aMoviesShown, sizeof(m_aMoviesShown),
                        "MoviesShown", bSuccess, m_aMoviesShown);
    if (!bSuccess)
    {
        memset(m_aMoviesShown, 0, sizeof(m_aMoviesShown));
    }
    m_nCurSithLord = pGFF->ReadFieldBYTE(pStruct, "CurSithLord", bSuccess);
    m_nGameCompleted = pGFF->ReadFieldBYTE(pStruct, "GameCompleted", bSuccess);
    m_nUnlockedSongs = pGFF->ReadFieldDWORD(pStruct, "UnlockedSongs", bSuccess);
    m_nPCGender = pGFF->ReadFieldBYTE(pStruct, "PCGender", bSuccess);
    m_nAppearanceType = pGFF->ReadFieldWORD(pStruct, "AppearanceType", bSuccess);
    m_nBodyVariation = pGFF->ReadFieldBYTE(pStruct, "BodyVariation", bSuccess);
    m_nTextureVariation = pGFF->ReadFieldBYTE(pStruct, "TextureVariation", bSuccess);
}

void CClientOptions::SaveToGFF(CResGFF* pGFF, CResStruct* pStruct)  // Xbox 0x0005E400
{
    pGFF->WriteFieldBYTE(pStruct, m_nDifficultyLevel, "Difficulty");
    pGFF->WriteFieldBYTE(pStruct, m_bAutoLevelUpNPCs, "AutoLevel");
    pGFF->WriteFieldBYTE(pStruct, m_bMouseLook, "AutoCentre");
    pGFF->WriteFieldBYTE(pStruct, m_bAutoSave, "AutoSave");
    pGFF->WriteFieldBYTE(pStruct, m_bReverseMinigameYAxis, "Reverse");
    pGFF->WriteFieldBYTE(pStruct, m_bReverseIngame, "ReverseIngame");
    pGFF->WriteFieldBYTE(pStruct, m_bCombatMovement, "CombatMove");
    pGFF->WriteFieldBYTE(pStruct, m_bGuiFade, "GuiFade");
    pGFF->WriteFieldBYTE(pStruct, m_bHideUnequippable, "HideUnequippable");
    pGFF->WriteFieldBYTE(pStruct, m_bTutorialPopups, "ShowTutorial");
    pGFF->WriteFieldBYTE(pStruct, m_bSubtitles, "ShowSubtitles");
    pGFF->WriteFieldBYTE(pStruct, m_bMiniMap, "ShowMiniMap");
    pGFF->WriteFieldBYTE(pStruct, m_bRumble, "Rumble");
    pGFF->WriteFieldBYTE(pStruct, m_bFloatingNumbers, "ShowFloaty");
    pGFF->WriteFieldBYTE(pStruct, m_bStatusSummary, "ShowSummary");
    pGFF->WriteFieldBYTE(pStruct, m_bAutopauseEndOfCombatRound, "PauseEndRound");
    pGFF->WriteFieldBYTE(pStruct, m_bAutopauseEnemySighted, "PauseEnemy");
    pGFF->WriteFieldBYTE(pStruct, m_bAutopauseMineSighted, "PauseMine");
    pGFF->WriteFieldBYTE(pStruct, m_bAutopausePartyKilled, "PausePartyKilled");
    pGFF->WriteFieldBYTE(pStruct, m_bAutopauseActionMenu, "PauseHorzMenu");
    pGFF->WriteFieldBYTE(pStruct, m_bPauseVertMenu, "PauseVertMenu");
    pGFF->WriteFieldBYTE(pStruct, m_bAutopauseNewTargetSelected, "PauseTriggers");
    pGFF->WriteFieldBYTE(pStruct, m_nBrightness, "Gamma");
    pGFF->WriteFieldBYTE(pStruct, m_nMusicVolume, "VolumeMusic");
    pGFF->WriteFieldBYTE(pStruct, m_nVoiceVolume, "VolumeVO");
    pGFF->WriteFieldBYTE(pStruct, m_nSoundEffectsVolume, "VolumeFX");
    pGFF->WriteFieldBYTE(pStruct, m_nMovieVolume, "VolumeMovie");
    pGFF->WriteFieldVOID(pStruct, m_aMoviesShown, sizeof(m_aMoviesShown),
                         "MoviesShown");
    char nGlobalValue = 0;
    CExoString sGlobal("GBL_MAIN_SITH_LORD");
    if (g_pAppManager->GetServerExoApp() != NULL)
    {
        g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()
            ->GetValueNumber(sGlobal, nGlobalValue);
        pGFF->WriteFieldBYTE(pStruct, nGlobalValue, "CurSithLord");
    }
    else
    {
        pGFF->WriteFieldBYTE(pStruct, m_nCurSithLord, "CurSithLord");
    }
    sGlobal = "GBL_GAME_COMPLETE";
    if (g_pAppManager->GetServerExoApp() != NULL)
    {
        g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()
            ->GetValueNumber(sGlobal, nGlobalValue);
        m_nGameCompleted = nGlobalValue;
        pGFF->WriteFieldBYTE(pStruct, nGlobalValue, "GameCompleted");
    }
    else
    {
        pGFF->WriteFieldBYTE(pStruct, m_nGameCompleted, "GameCompleted");
    }
    pGFF->WriteFieldDWORD(pStruct, m_nUnlockedSongs, "UnlockedSongs");
    if (g_pAppManager->GetServerExoApp() == NULL)
    {
        pGFF->WriteFieldBYTE(pStruct, m_nPCGender, "PCGender");
        pGFF->WriteFieldWORD(pStruct, m_nAppearanceType, "AppearanceType");
        pGFF->WriteFieldBYTE(pStruct, m_nBodyVariation, "BodyVariation");
        pGFF->WriteFieldBYTE(pStruct, m_nTextureVariation, "TextureVariation");
    }
    else
    {
        CSWCCreature* pPlayer =
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
        BOOL bPlayerCreated = FALSE;
        if (pPlayer != NULL)
        {
            CSWSCreature* pServerCreature = pPlayer->GetServerCreature();
            if (pServerCreature != NULL && pServerCreature->m_bPlayerCreated)
            {
                bPlayerCreated = TRUE;
            }
        }
        if (pPlayer != NULL && (m_nGameCompleted > 2 || bPlayerCreated))
        {
            pGFF->WriteFieldBYTE(pStruct, pPlayer->GetStats()->m_nGender, "PCGender");
            CCAppearanceInfo cAppearance = *pPlayer->GetAppearance();
            pGFF->WriteFieldWORD(pStruct, cAppearance.m_nAppearance, "AppearanceType");
            pGFF->WriteFieldBYTE(pStruct, cAppearance.m_nBodyVariation, "BodyVariation");
            pGFF->WriteFieldBYTE(pStruct, cAppearance.m_nTextureVar, "TextureVariation");
        }
        else
        {
            pGFF->WriteFieldBYTE(pStruct, m_nPCGender, "PCGender");
            pGFF->WriteFieldWORD(pStruct, m_nAppearanceType, "AppearanceType");
            pGFF->WriteFieldBYTE(pStruct, m_nBodyVariation, "BodyVariation");
            pGFF->WriteFieldBYTE(pStruct, m_nTextureVariation, "TextureVariation");
        }
    }
}

void CClientOptions::GetOptionsData(KOTOR_LAUNCH_OPTIONS_DATA* pData)  // Xbox 0x0005ED60
{
    pData->m_nDifficultyOption = m_nDifficultyLevel;
    pData->m_bAutoLevelNPCs = m_bAutoLevelUpNPCs;
    pData->m_bAutoCentre = m_bMouseLook;
    pData->m_bAutoSave = m_bAutoSave;
    pData->m_bReverse = m_bReverseMinigameYAxis;
    pData->m_bReverseIngame = m_bReverseIngame;
    pData->m_bCombatMove = m_bCombatMovement;
    pData->m_bHideUnequippable = m_bHideUnequippable;
    pData->m_bShowTutorial = m_bTutorialPopups;
    pData->m_bShowSubtitles = m_bSubtitles;
    pData->m_bShowMiniMap = m_bMiniMap;
    pData->m_bRumble = m_bRumble;
    pData->m_bShowFloaty = m_bFloatingNumbers;
    pData->m_bShowSummary = m_bStatusSummary;
    pData->m_bEndRound = m_bAutopauseEndOfCombatRound;
    pData->m_bEnemySighted = m_bAutopauseEnemySighted;
    pData->m_bMineSighted = m_bAutopauseMineSighted;
    pData->m_bPartyKilled = m_bAutopausePartyKilled;
    pData->m_bUseHorzMenu = m_bAutopauseActionMenu;
    pData->m_bUseVertMenu = m_bPauseVertMenu;
    pData->m_bTrigger = m_bAutopauseNewTargetSelected;
    pData->m_nGamma = m_nBrightness;
    pData->m_nVolumeMusic = m_nMusicVolume;
    pData->m_nVolumeVO = m_nVoiceVolume;
    pData->m_nVolumeFX = m_nSoundEffectsVolume;
    pData->m_nVolumeMovie = m_nMovieVolume;
    pData->m_nCurSithLord = m_nCurSithLord;
    pData->m_nGameCompleted = m_nGameCompleted;
    pData->m_nUnlockedSongs = m_nUnlockedSongs;
    pData->m_nPCGender = m_nPCGender;
    pData->m_nAppearanceType = m_nAppearanceType;
    pData->m_nBodyVariation = m_nBodyVariation;
    pData->m_nTextureVariation = m_nTextureVariation;
    memcpy(pData->m_aMoviesShown, m_aMoviesShown, sizeof(m_aMoviesShown));
}

void CClientOptions::SetOptionsData(const KOTOR_LAUNCH_OPTIONS_DATA* pData)  // Xbox 0x0005EF30
{
    m_nDifficultyLevel = pData->m_nDifficultyOption;
    m_bAutoLevelUpNPCs = pData->m_bAutoLevelNPCs;
    m_bMouseLook = pData->m_bAutoCentre;
    m_bAutoSave = pData->m_bAutoSave;
    m_bReverseMinigameYAxis = pData->m_bReverse;
    m_bReverseIngame = pData->m_bReverseIngame;
    m_bCombatMovement = pData->m_bCombatMove;
    m_bHideUnequippable = pData->m_bHideUnequippable;
    m_bTutorialPopups = pData->m_bShowTutorial;
    m_bSubtitles = pData->m_bShowSubtitles;
    m_bMiniMap = pData->m_bShowMiniMap;
    m_bRumble = pData->m_bRumble;
    m_bFloatingNumbers = pData->m_bShowFloaty;
    m_bStatusSummary = pData->m_bShowSummary;
    m_bAutopauseEndOfCombatRound = pData->m_bEndRound;
    m_bAutopauseEnemySighted = pData->m_bEnemySighted;
    m_bAutopauseMineSighted = pData->m_bMineSighted;
    m_bAutopausePartyKilled = pData->m_bPartyKilled;
    m_bAutopauseActionMenu = pData->m_bUseHorzMenu;
    m_bPauseVertMenu = pData->m_bUseVertMenu;
    m_bAutopauseNewTargetSelected = pData->m_bTrigger;
    m_nBrightness = pData->m_nGamma;
    m_nMusicVolume = pData->m_nVolumeMusic;
    m_nVoiceVolume = pData->m_nVolumeVO;
    m_nSoundEffectsVolume = pData->m_nVolumeFX;
    m_nMovieVolume = pData->m_nVolumeMovie;
    m_nCurSithLord = pData->m_nCurSithLord;
    m_nGameCompleted = pData->m_nGameCompleted;
    m_nUnlockedSongs = pData->m_nUnlockedSongs;
    m_nPCGender = pData->m_nPCGender;
    m_nAppearanceType = pData->m_nAppearanceType;
    m_nBodyVariation = pData->m_nBodyVariation;
    m_nTextureVariation = pData->m_nTextureVariation;
    if (g_pExoSound != NULL)
    {
        g_pExoSound->SetMusicVolume(m_nMusicVolume * 0.01f, FALSE);
        g_pExoSound->SetDialogVolume(m_nVoiceVolume * 0.01f);
        g_pExoSound->SetSoundEffectVolume(m_nSoundEffectsVolume * 0.01f);
    }
    memcpy(m_aMoviesShown, pData->m_aMoviesShown, sizeof(m_aMoviesShown));
}
#endif

#ifdef _XBOX
#include "nwcmodule.h"
#include "nwcarea.h"
#include "aurrendergl.h"

void CClientOptions::SetHideFadeGeometryMode(unsigned char nMode)  // Xbox 0x0005E2D0
{
    if (m_nHideFadeGeometryMode != nMode)
    {
        if (g_pAppManager->GetClientExoApp()->GetModule() != NULL &&
            g_pAppManager->GetClientExoApp()->GetModule()->GetArea() != NULL)
        {
            g_pAppManager->GetClientExoApp()->GetModule()->GetArea()->SetHideFadeGeometryMode(nMode);
        }
        m_nHideFadeGeometryMode = nMode;
    }
}

void CClientOptions::SetNumShadowLights(unsigned char nLights)  // Xbox 0x0005E380
{
    if (m_nNumShadowLights != nLights)
    {
        m_nNumShadowLights = nLights;
        CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
        if (pModule != NULL && pModule->GetArea() != NULL)
        {
            pModule->GetArea()->m_bLightCountChanged = TRUE;
        }
    }
}

void CClientOptions::SetVSyncEnabled(BOOL bEnabled)  // Xbox 0x0005ED00
{
    m_bVSync = (bEnabled != FALSE);
}

void CClientOptions::SetAnisotropicFiltering(BOOL bEnabled)  // Xbox 0x0005ECE0
{
    m_bAnisotropicFiltering = (bEnabled != FALSE);
}

void CClientOptions::SetEnableShinyWater(BOOL bEnabled)  // Xbox 0x0005ED20
{
    m_bShinyWater = bEnabled;
}

void CClientOptions::SetTruform(BOOL bEnabled)  // Xbox 0x0005ED40
{
    m_bTruform = bEnabled;
}

void CClientOptions::SetAntiAlias(unsigned char nMode)  // Xbox 0x0005EC90
{
    switch (nMode)
    {
    case 0: m_nAntiAliasingMode = 0; break;
    case 1: m_nAntiAliasingMode = 1; break;
    case 2: m_nAntiAliasingMode = 2; break;
    case 3: m_nAntiAliasingMode = 3; break;
    case 4: m_nAntiAliasingMode = 4; break;
    default: m_nAntiAliasingMode = 0; break;
    }
}

void CClientOptions::SetEnableGrass(BOOL bEnabled)  // Xbox 0x0005EC40
{
    enablegrass = (bEnabled != FALSE);
    m_bGrass = bEnabled;
}

void CClientOptions::SetEnableFastGrass(BOOL bEnabled)  // Xbox 0x0005EC70
{
    m_bFastGrass = (bEnabled != FALSE);
}

BOOL CClientOptions::GetShinyWaterAvailable()  // Xbox 0x00316120
{
    return FALSE;
}
#endif

// Dead code: not in the PC executable  Xbox 0x0005F170
void CClientOptions::SetCreatureWindMode(unsigned char nMode)
{
    if (m_nCreatureWindMode != nMode)
    {
        CSWCObject* pObject;
        CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
        OBJECT_ID oidPlayer;
        if (pPlayer != NULL)
        {
            oidPlayer = pPlayer->GetId();
        }
        else
        {
            oidPlayer = CGameObjectArray::INVALIDOBJID;
        }
        if (g_pAppManager->GetClientExoApp()->GetModule() != NULL)
        {
            CSWCArea* pArea = g_pAppManager->GetClientExoApp()->GetModule()->GetArea();
            if (pArea != NULL)
            {
                for (int i = 0; i < pArea->m_lstObjectIds.num; i++)
                {
                    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
                    CGameObject* pGameObject = pClientExoApp->GetGameObject(pArea->m_lstObjectIds[i]);
                    if (pGameObject != NULL)
                    {
                        pObject = pGameObject->AsSWCObject();
#ifdef _XBOX
                        if (pObject != NULL && pObject->m_nObjectType == SW_OBJECT_TYPE_CREATURE &&
#else
                        if (pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE &&
#endif
                            pObject->m_nFadeState == CSWCObject::FADE_STATE_VISIBLE &&
                            oidPlayer != pObject->GetId())
                        {
                            switch (nMode)
                            {
                            case 0:
                            case WIND_PLAYER:
                                pObject->SetWind(FALSE, 0.0f);
                                break;
                            case WIND_ALL:
                                pObject->SetWind(TRUE, creaturewindintensity);
                                break;
                            }
                        }
                    }
                }
            }
        }
        if (pPlayer != NULL && pPlayer->m_nFadeState == CSWCObject::FADE_STATE_VISIBLE)
        {
            switch (nMode)
            {
            case 0:
                pObject->SetWind(FALSE, 0.0f);
                break;
            case WIND_PLAYER:
            case WIND_ALL:
                pObject->SetWind(TRUE, creaturewindintensity);
                break;
            }
        }
        m_nCreatureWindMode = nMode;
    }
}

#ifdef _XBOX

CClientOptions::CClientOptions()  // Xbox 0x0005F950
{
    m_nUnlockedSongs = 0;
    m_nCameraMode = CClientOptions::CAMERA_MODE_ON_A_STICK;
    m_nPreviousCameraMode = 1;
    m_nAmbientSoundOptions = DEFAULT_AMBIENT_SOUND_OPTIONS;
    m_nHideFadeGeometryMode = 0;
    m_nGoreLevel = 2;
    m_bTileBorderEnabled = 1;
    m_bAlwaysRun = 0;
    m_bDialogZoom = 1;
    m_bCameraShake = 1;
    m_bFullScreen = 0;
    m_bTimedEventDisplay = 1;
    m_bFloatyFeedback = 1;
    m_nObjectShadowMode = OBJECT_SHADOWS_ALL;
    m_fCameraZoomSpeed = 3.0f;
    m_fCameraTurnSpeed = 1.0f;
    m_nNumShadowLights = 3;
    m_nActionFeedbackMode = 2;
    m_nCreatureWindMode = WIND_ALL;
    m_nCurSithLord = 0;
    m_nGameCompleted = 0;
    m_nPCGender = 0;
    m_nAppearanceType = 0;
    m_nBodyVariation = 0;
    m_nTextureVariation = 0;
    SetDefaultOptions();
}
#endif
#if defined(_XBOX) && defined(_DEBUG)

#include "aurconsole.h"
#include <stdlib.h>

#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
void UnlockMovie(char* szArgs)
{
    g_sUnlockedMovie = szArgs;
}
#endif

#if defined(_XBOX) && defined(_DEBUG)
ConsoleFunc ConFUnlockMovie("UnlockMovie", UnlockMovie);

int setnumshadowlights(char* szArgs)
{
    if (g_pAppManager != NULL && g_pAppManager->GetClientExoApp() != NULL &&
        g_pAppManager->GetClientExoApp()->GetClientOptions() != NULL)
    {
        if (strlen(szArgs) > 0)
        {
            g_pAppManager->GetClientExoApp()->GetClientOptions()->SetNumShadowLights(
                atoi(szArgs));
        }
    }
    return g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nNumShadowLights;
}
ConsoleFunc ConFsetnumshadowlights("setnumshadowlights", setnumshadowlights);

#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* showallmovies(char* szArgs)
{
    CClientOptions* pOptions = g_pAppManager->GetClientExoApp()->GetClientOptions();
    for (int i = 0; i < 11; i++)
    {
        pOptions->m_aMoviesShown[i] = 0xff;
    }
    return "Success";
}
#endif

#if defined(_XBOX) && defined(_DEBUG)
ConsoleFunc ConFshowallmovies("showallmovies", showallmovies);

#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
int setcreaturewindmode(char* szArgs)
{
    if (g_pAppManager != NULL && g_pAppManager->GetClientExoApp() != NULL &&
        g_pAppManager->GetClientExoApp()->GetClientOptions() != NULL)
    {
        if (strlen(szArgs) > 0)
        {
            g_pAppManager->GetClientExoApp()->GetClientOptions()->SetCreatureWindMode(atoi(szArgs));
        }
    }
    return g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCreatureWindMode;
}
#endif

#if defined(_XBOX) && defined(_DEBUG)
ConsoleFunc ConFsetcreaturewindmode("setcreaturewindmode", setcreaturewindmode);
#endif

///////////////////////////////////////////////////////////////////////////////
//  cgameoptions.cpp
//  The options of the game: difficulty, sound, controller buttons and the
//  state of the minigames.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include "cgameoptions.h"
#include "exo2da.h"
#include "exotlktable.h"
#include "Lti/SettingsSerializer.h"
#include "../exoinput/inputclass.h"
#include "../Math3D/math3d.h"

// PC 0x00457BC0
CGameOptions::CGameOptions()
{
    memset(m_asButtonImages, 0, sizeof(m_asButtonImages));

    m_sFileName = "PERSISTENT:JadeGO.enc";
    m_nLoadResult = 0;

    m_asButtonImages[0] = "ui_button_a";
    m_asButtonImages[1] = "ui_button_b";
    m_asButtonImages[2] = "ui_button_x";
    m_asButtonImages[3] = "ui_button_y";
    m_asButtonImages[5] = "ui_button_white";
    m_asButtonImages[4] = "ui_button_black";
    m_asButtonImages[6] = "ui_LButton";
    m_asButtonImages[7] = "ui_RButton";

    SetControllerType(GAMEOPTIONS_CONTROLLER_TYPE_S);
    LoadFromDisk();
    LoadDamageModifiers();

    if (m_fGamma > 3.0f || m_fGamma < 0.1f)
    {
        m_fGamma = 1.0f;
    }
}

// PC 0x00457CE0
CGameOptions::~CGameOptions()
{
    SaveToDisk();
}

// PC 0x00457290
void CGameOptions::SetDefaults()
{
    char szName[32];
    int i;
    m_nSoundFXVolume = 80;
    m_nMusicVolume = 80;
    m_nVoiceVolume = 80;
    m_nMovieVolume = 80;
    m_bHeadphones = 0;
    m_bLetterboxMovies = 0;
    m_bLetterboxConversation = 0;
    m_fGamma = 1.0f;
    m_nCombatDifficulty = GAME_DIFFICULTY_NORMAL;
    m_nIncDifficulty = GAME_DIFFICULTY_NORMAL;
    m_nMinigameDifficulty = GAME_DIFFICULTY_NORMAL;
    m_nSavedCombatDifficulty = GAME_DIFFICULTY_NORMAL;
    m_nSavedMinigameDifficulty = GAME_DIFFICULTY_NORMAL;
    m_nCombatFeedback = 1;
    m_bPlotNPC = 1;
    m_nSubtitles = 2;
    if (!Kiosk && !CoverMount)
    {
        m_bRumble = TRUE;
    }
    else
    {
        m_bRumble = FALSE;
    }
    m_nMoveDisplay = 1;
    m_nMiniMapMode = 1;
    if (g_pExoBase->GetTlkTable()->m_pTlkFile[0] && g_pExoBase->GetTlkTable()->m_pTlkFile[0]->m_header.LanguageType == 0)
    {
        m_bGore = TRUE;
    }
    else
    {
        m_bGore = FALSE;
    }
    m_bAutoTargetLock = 0;
    m_nCombatControlScheme = 0;
    m_nExploreControlScheme = 0;
    m_bInvertCameraX = 0;
    m_bInvertCameraY = 0;
    for (i = 0; i < GAMEOPTIONS_NUM_BUTTONS; i++)
    {
        m_anButtonActions0[i] = -1;
    }
    SetActionForButton(GAMEOPTIONS_TYPE_EXPLORE, GAMEOPTIONS_BUTTON_A, GAMEOPTIONS_EXPLORE_EXPLORE);
    SetActionForButton(GAMEOPTIONS_TYPE_EXPLORE, GAMEOPTIONS_BUTTON_B, GAMEOPTIONS_EXPLORE_STAND_STILL);
    SetActionForButton(GAMEOPTIONS_TYPE_EXPLORE, GAMEOPTIONS_BUTTON_X, GAMEOPTIONS_EXPLORE_MINIMAP);
    SetActionForButton(GAMEOPTIONS_TYPE_EXPLORE, GAMEOPTIONS_BUTTON_Y, GAMEOPTIONS_EXPLORE_FOCUS);
    SetActionForButton(GAMEOPTIONS_TYPE_EXPLORE, GAMEOPTIONS_BUTTON_WHITE, GAMEOPTIONS_EXPLORE_CHI_HEAL);
    SetActionForButton(GAMEOPTIONS_TYPE_EXPLORE, GAMEOPTIONS_BUTTON_RIGHT_THUMB, GAMEOPTIONS_EXPLORE_HEAD_CAM);
    SetActionForButton(GAMEOPTIONS_TYPE_EXPLORE, GAMEOPTIONS_BUTTON_LEFT_TRIGGER, GAMEOPTIONS_EXPLORE_TARGET_LEFT);
    SetActionForButton(GAMEOPTIONS_TYPE_EXPLORE, GAMEOPTIONS_BUTTON_RIGHT_TRIGGER, GAMEOPTIONS_EXPLORE_TARGET_RIGHT);
    for (i = 0; i < GAMEOPTIONS_NUM_BUTTONS; i++)
    {
        m_anButtonActions1[i] = -1;
    }
    SetActionForButton(GAMEOPTIONS_TYPE_COMBAT, GAMEOPTIONS_BUTTON_A, GAMEOPTIONS_COMBAT_ATTACK);
    SetActionForButton(GAMEOPTIONS_TYPE_COMBAT, GAMEOPTIONS_BUTTON_B, GAMEOPTIONS_COMBAT_BLOCK);
    SetActionForButton(GAMEOPTIONS_TYPE_COMBAT, GAMEOPTIONS_BUTTON_X, GAMEOPTIONS_COMBAT_STRONG_ATTACK);
    SetActionForButton(GAMEOPTIONS_TYPE_COMBAT, GAMEOPTIONS_BUTTON_Y, GAMEOPTIONS_COMBAT_FOCUS);
    SetActionForButton(GAMEOPTIONS_TYPE_COMBAT, GAMEOPTIONS_BUTTON_WHITE, GAMEOPTIONS_COMBAT_CHI_HEAL);
    SetActionForButton(GAMEOPTIONS_TYPE_COMBAT, GAMEOPTIONS_BUTTON_BLACK, GAMEOPTIONS_COMBAT_CHI_STRIKE);
    SetActionForButton(GAMEOPTIONS_TYPE_COMBAT, GAMEOPTIONS_BUTTON_LEFT_TRIGGER, GAMEOPTIONS_COMBAT_TARGET_LEFT);
    SetActionForButton(GAMEOPTIONS_TYPE_COMBAT, GAMEOPTIONS_BUTTON_RIGHT_TRIGGER, GAMEOPTIONS_COMBAT_TARGET_RIGHT);
    m_nMGStatus = 0;
    for (i = 0; i < GAMEOPTIONS_NUM_MG_SPECIALS; i++)
    {
        sprintf(szName, "Special%i", i);
        m_anMGSpecial[i] = SettingsSerializer::GetSetting("Minigame", szName, -1, false, true);
    }
    for (i = 0; i < GAMEOPTIONS_NUM_MG_WEAPONS; i++)
    {
        sprintf(szName, "Unlocked%i", i);
        m_anMGUnlocked[i] = SettingsSerializer::GetSetting("Minigame", szName, -1, false, true);
    }
    for (i = 0; i < GAMEOPTIONS_NUM_MG_HIGHSCORES; i++)
    {
        m_anMGHighScore[i] = -1;
        sprintf(szName, "HighScore%i", i);
        m_anMGHighScore[i] = SettingsSerializer::GetSetting("Minigame", szName, -1, false, true);
    }
    m_bHideStats = FALSE;
    m_bSaveGameSortAscending = FALSE;
    m_nTechnicalHint = 0;
    m_nShellChapter = 1;
}

// PC 0x00457610
void CGameOptions::SaveToDisk()
{
    char szName[32];
    int i;

    if (Kiosk || CoverMount)
    {
        return;
    }

    CExoString sFileName = g_pExoBase->GetExoAliasList()->ResolveFileName(m_sFileName, RESTYPE_INVALID, FALSE);

    BOOL bJadeMaster = FALSE;
    if (m_nCombatDifficulty == GAME_DIFFICULTY_JADEMASTER)
    {
        bJadeMaster = TRUE;
        RestoreCombatDifficulty();
    }

    SettingsSerializer::WriteSetting("Sound", "SoundFXVolume", m_nSoundFXVolume, false);
    SettingsSerializer::WriteSetting("Sound", "MusicVolume", m_nMusicVolume, false);
    SettingsSerializer::WriteSetting("Sound", "MovieVolume", m_nMovieVolume, false);
    SettingsSerializer::WriteSetting("Sound", "VoiceVolume", m_nVoiceVolume, false);
    SettingsSerializer::WriteSetting("Difficulty", "Combat", m_nCombatDifficulty, false);
    SettingsSerializer::WriteSetting("Difficulty", "Minigame", m_nMinigameDifficulty, false);
    SettingsSerializer::WriteSetting("Feedback", "Subtitles", m_nSubtitles, false);
    SettingsSerializer::WriteSetting("Feedback", "Rumble", m_bRumble, false);
    SettingsSerializer::WriteSetting("Feedback", "MiniMapMode", m_nMiniMapMode, false);
    CTlkFile* pTlkFile = g_pExoBase->GetTlkTable()->m_pTlkFile[0];
    if (pTlkFile && pTlkFile->m_header.LanguageType == 0)
    {
        SettingsSerializer::WriteSetting("Feedback", "Gore", m_bGore, false);
    }

    SettingsSerializer::WriteSetting("Minigame", "MGStatus", m_nMGStatus, false);
    for (i = 0; i < GAMEOPTIONS_NUM_MG_SPECIALS; i++)
    {
        sprintf(szName, "Special%i", i);
        SettingsSerializer::WriteSetting("Minigame", szName, m_anMGSpecial[i], false);
    }
    for (i = 0; i < GAMEOPTIONS_NUM_MG_WEAPONS; i++)
    {
        sprintf(szName, "Unlocked%i", i);
        SettingsSerializer::WriteSetting("Minigame", szName, m_anMGUnlocked[i], false);
    }

    if (bJadeMaster)
    {
        SetMinigameDifficulty(GAME_DIFFICULTY_JADEMASTER);
        SetCombatDifficulty(GAME_DIFFICULTY_JADEMASTER);
    }
}

// PC 0x004578A0
void CGameOptions::LoadFromDisk()
{
    SetDefaults();

    m_nSoundFXVolume = SettingsSerializer::GetSetting("Sound", "SoundFXVolume", m_nSoundFXVolume, false, true);
    m_nMusicVolume = SettingsSerializer::GetSetting("Sound", "MusicVolume", m_nMusicVolume, false, true);
    m_nMovieVolume = SettingsSerializer::GetSetting("Sound", "MovieVolume", m_nMovieVolume, false, true);
    m_nVoiceVolume = SettingsSerializer::GetSetting("Sound", "VoiceVolume", m_nVoiceVolume, false, true);
    m_nCombatDifficulty = SettingsSerializer::GetSetting("Difficulty", "Combat", m_nCombatDifficulty, false, true);
    m_nMinigameDifficulty = SettingsSerializer::GetSetting("Difficulty", "Minigame", m_nMinigameDifficulty, false, true);
    m_nSavedMinigameDifficulty = m_nMinigameDifficulty;
    m_nSubtitles = SettingsSerializer::GetSetting("Feedback", "Subtitles", m_nSubtitles, false, true);
    m_bRumble = SettingsSerializer::GetSetting("Feedback", "Rumble", m_bRumble, false, true);
    m_nMiniMapMode = SettingsSerializer::GetSetting("Feedback", "MiniMapMode", m_nMiniMapMode, false, true);
    CTlkTable* pTlkTable = g_pExoBase->GetTlkTable();
    if (pTlkTable->m_pTlkFile[0] && pTlkTable->m_pTlkFile[0]->m_header.LanguageType == 0)
    {
        m_bGore = SettingsSerializer::GetSetting("Feedback", "Gore", m_bGore, false, true);
    }
    m_nShellChapter = SettingsSerializer::GetSetting("Game", "ShellChapter", m_nShellChapter, false, true);
    m_bSaveGameSortAscending = SettingsSerializer::GetSetting("Game", "SaveGameSortAscending", m_bSaveGameSortAscending, false, true);
    m_nMGStatus = SettingsSerializer::GetSetting("Minigame", "MGStatus", m_nMGStatus, false, true);

    if (SettingsSerializer::GetSetting("Sound", "NoSound", 0, false, true))
    {
        m_nSubtitles = 0;
    }
    m_nSavedCombatDifficulty = m_nCombatDifficulty;
}

// PC 0x00456D80
void CGameOptions::SetCombatDifficulty(unsigned long nDifficulty)
{
    if (nDifficulty == GAME_DIFFICULTY_JADEMASTER)
    {
        if (m_nCombatDifficulty != GAME_DIFFICULTY_JADEMASTER)
        {
            m_nSavedCombatDifficulty = m_nCombatDifficulty;
        }
    }
    else
    {
        m_nSavedCombatDifficulty = nDifficulty;
    }
    m_nCombatDifficulty = nDifficulty;
}

// PC 0x00456DB0
void CGameOptions::RestoreCombatDifficulty()
{
    m_nCombatDifficulty = m_nSavedCombatDifficulty;
    m_nMinigameDifficulty = m_nSavedMinigameDifficulty;
}

// PC 0x00456DD0
int CGameOptions::SetMinigameDifficulty(unsigned long nDifficulty)
{
    if (nDifficulty == GAME_DIFFICULTY_JADEMASTER)
    {
        if (m_nCombatDifficulty != GAME_DIFFICULTY_JADEMASTER)
        {
            m_nSavedMinigameDifficulty = m_nMinigameDifficulty;
            nDifficulty = GAME_DIFFICULTY_HARD;
        }
    }
    else
    {
        m_nSavedMinigameDifficulty = nDifficulty;
    }
    m_nMinigameDifficulty = nDifficulty;
    return m_nMinigameDifficulty;
}

// PC 0x00456E10
void CGameOptions::SetControllerType(int nType)
{
    switch (nType)
    {
    case GAMEOPTIONS_CONTROLLER_STANDARD:
        m_nControllerType = GAMEOPTIONS_CONTROLLER_STANDARD;
        m_cControllerLayout = "ctrl_stand";
        break;
    case GAMEOPTIONS_CONTROLLER_TYPE_S:
        m_nControllerType = GAMEOPTIONS_CONTROLLER_TYPE_S;
        m_cControllerLayout = "ctrl_stype";
        break;
    case GAMEOPTIONS_CONTROLLER_TYPE_S2:
        m_nControllerType = GAMEOPTIONS_CONTROLLER_TYPE_S2;
        m_cControllerLayout = "ctrl_stype";
        break;
    default:
        m_nControllerType = GAMEOPTIONS_CONTROLLER_TYPE_S3;
        m_cControllerLayout = "ctrl_stype";
        break;
    }
}

// PC 0x00456EA0
char* CGameOptions::GetImageForButton(int nButton)
{
    if (nButton < 0 || nButton >= GAMEOPTIONS_NUM_BUTTONS)
    {
        return "";
    }
    return m_asButtonImages[nButton];
}

// PC 0x00456EC0
void CGameOptions::SetActionForButton(unsigned long nType, int nButton, int nAction)
{
    if (nButton < 0 || nButton >= GAMEOPTIONS_NUM_BUTTONS)
    {
        return;
    }

    if (nType == 0)
    {
        if (nAction < 0 || nAction >= GAMEOPTIONS_NUM_BUTTONS)
        {
            m_anButtonActions0[nButton] = -1;
        }
        else
        {
            m_anButtonActions0[nButton] = nAction;
            m_anActionButtons0[nAction] = nButton;
        }
    }
    else if (nType == 1)
    {
        if (nAction < 0 || nAction >= GAMEOPTIONS_NUM_ACTIONS)
        {
            m_anButtonActions1[nButton] = -1;
        }
        else
        {
            m_anButtonActions1[nButton] = nAction;
            m_anActionButtons1[nAction] = nButton;
        }
    }
}

// PC 0x00456F40
BOOL CGameOptions::GetHideStats()
{
    if (Kiosk)
    {
        return FALSE;
    }
    return m_bHideStats;
}

void CGameOptions::SetButtonForAction(unsigned long nType, int nAction, int nButton)
{
    if (nButton < 0 || nButton >= GAMEOPTIONS_NUM_BUTTONS)
    {
        return;
    }

    if (nType == 0)
    {
        if (nAction < 0 || nAction >= GAMEOPTIONS_NUM_BUTTONS)
        {
            m_anButtonActions0[nButton] = -1;
        }
        else
        {
            m_anButtonActions0[nButton] = nAction;
            m_anActionButtons0[nAction] = nButton;
        }
    }
    else if (nType == 1)
    {
        if (nAction < 0 || nAction >= GAMEOPTIONS_NUM_ACTIONS)
        {
            m_anButtonActions1[nButton] = -1;
        }
        else
        {
            m_anButtonActions1[nButton] = nAction;
            m_anActionButtons1[nAction] = nButton;
        }
    }
}

// PC 0x00456F60
int CGameOptions::GetActionForButton(unsigned long nType, int nButton)
{
    if (nButton < 0 || nButton >= GAMEOPTIONS_NUM_BUTTONS)
    {
        return -1;
    }

    if (nType == 0)
    {
        return m_anButtonActions0[nButton];
    }
    if (nType == 1)
    {
        return m_anButtonActions1[nButton];
    }
    return -1;
}

// PC 0x00456FA0
int CGameOptions::GetInputIDForButton(unsigned long nType, int nButton)
{
    int nInputID;
    switch (nButton)
    {
    case GAMEOPTIONS_BUTTON_A:
        nInputID = CONTROL_A;
        break;
    case GAMEOPTIONS_BUTTON_B:
        nInputID = CONTROL_B;
        break;
    case GAMEOPTIONS_BUTTON_X:
        nInputID = CONTROL_X;
        break;
    case GAMEOPTIONS_BUTTON_Y:
        nInputID = CONTROL_Y;
        break;
    case GAMEOPTIONS_BUTTON_BLACK:
        nInputID = CONTROL_BLACK;
        break;
    case GAMEOPTIONS_BUTTON_WHITE:
        nInputID = CONTROL_WHITE;
        break;
    case GAMEOPTIONS_BUTTON_LEFT_TRIGGER:
        nInputID = CONTROL_LEFT_TRIGGER;
        break;
    case GAMEOPTIONS_BUTTON_RIGHT_TRIGGER:
        nInputID = CONTROL_RIGHT_TRIGGER;
        break;
    case GAMEOPTIONS_BUTTON_LEFT_THUMB:
        nInputID = CONTROL_LEFT_THUMB;
        break;
    case GAMEOPTIONS_BUTTON_RIGHT_THUMB:
        nInputID = CONTROL_RIGHT_THUMB;
        break;
    default:
        nInputID = -1;
        break;
    }
    return nInputID;
}

// PC 0x00457030
void CGameOptions::LoadDamageModifiers()
{
    CExoString sDamageToPC("DamageToPC");
    CExoString sDamageFromPC("DamageFromPC");
    CExoString sMinigame("Minigame");

    C2DA* p2DA = new C2DA("diffmodify", FALSE);
    if (p2DA && p2DA->Load2DArray())
    {
        for (int i = 0; i < GAMEOPTIONS_NUM_DIFFICULTIES; i++)
        {
            p2DA->GetFLOATEntry(i, sDamageToPC, &m_afDamageTakenModifier[i]);
            p2DA->GetFLOATEntry(i, sDamageFromPC, &m_afDamageGivenModifier[i]);
            p2DA->GetFLOATEntry(i, sMinigame, &m_afMinigameDamageModifier[i]);
        }
        delete p2DA;
    }
}

// PC 0x00457AB0
int CGameOptions::GetInputIDForAction(unsigned long nType, int nAction)
{
    return GetInputIDForButton(nType, GetButtonForAction(nType, nAction));
}

// No code of its own in the executable: the call is expanded
int CGameOptions::GetButtonForAction(unsigned long nType, int nAction)
{
    if (nType == 0 && nAction >= 0 && nAction < GAMEOPTIONS_NUM_BUTTONS)
    {
        return m_anActionButtons0[nAction];
    }
    else if (nType == 1 && nAction >= 0 && nAction < GAMEOPTIONS_NUM_ACTIONS)
    {
        return m_anActionButtons1[nAction];
    }
    return -1;
}

// PC 0x00457170
void CGameOptions::AddMGWeapon(int nWeapon)
{
    int nFree = -1;
    for (int i = 0; i < GAMEOPTIONS_NUM_MG_WEAPONS && nFree == -1; i++)
    {
        if (m_anMGUnlocked[i] == nWeapon)
        {
            break;
        }
        if (m_anMGUnlocked[i] == -1)
        {
            nFree = i;
        }
    }
    if (nFree != -1)
    {
        m_anMGUnlocked[nFree] = nWeapon;
    }
}

// PC 0x00457210
int CGameOptions::GetMGHighScore(int nMinigame)
{
    if (nMinigame >= 0 && nMinigame < GAMEOPTIONS_NUM_MG_HIGHSCORES)
    {
        return m_anMGHighScore[nMinigame];
    }
    return -1;
}

// PC 0x00457B10
BOOL CGameOptions::SetMGHighScore(int nMinigame, int nScore)
{
    char szName[32];
    BOOL bNewHighScore;

    if (nMinigame < 0 || nMinigame >= GAMEOPTIONS_NUM_MG_HIGHSCORES || m_anMGHighScore[nMinigame] >= nScore)
    {
        bNewHighScore = FALSE;
    }
    else
    {
        m_anMGHighScore[nMinigame] = nScore;
        sprintf(szName, "HighScore%i", nMinigame);
        SettingsSerializer::WriteSetting("Minigame", szName, nScore, false);
        bNewHighScore = TRUE;
    }

    SaveToDisk();
    return bNewHighScore;
}

// PC 0x00457B90
BOOL CGameOptions::SetMGLastMission(int nMission)
{
    if (nMission < 0 || nMission >= sizeof(m_nMGStatus) * 8)
    {
        return FALSE;
    }
    m_nMGStatus |= 1 << nMission;
    SaveToDisk();
    return TRUE;
}

// PC 0x00457230
BOOL CGameOptions::GetMGUnlocked(int nMission)
{
    if (SettingsSerializer::GetSetting("Debug", "MiniGamesUnlocked", 0, false, true))
    {
        return TRUE;
    }
    if (nMission < 0 || nMission >= sizeof(m_nMGStatus) * 8)
    {
        return FALSE;
    }
    return (m_nMGStatus & (1 << nMission)) != 0;
}

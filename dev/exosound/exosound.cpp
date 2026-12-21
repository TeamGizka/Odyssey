#include "exosound.h"
#include "../CommonInclude/exoresman.h"
#include "../CommonInclude/exo2da.h"
#include "../Warriors/cappbase.h"
#include "../Warriors/ccampaign.h"
#include "../Warriors/cplayercreature.h"
#include "../Warriors/cgameobject_soundsource.h"
#include "../Warriors/worldtimer.h"
#include "../Warriors/cgameoptions.h"
#include "../CommonInclude/Lti/SettingsSerializer.h"
#include <windows.h>
#include <objbase.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>

// The states of the music
#define MUSIC_STATE_FOCUS           3100
#define MUSIC_STATE_COMBAT          3300
#define MUSIC_STATE_COMBAT_END      5100
#define MUSIC_STATE_CUTSCENE        9400
#define MUSIC_STATE_DEFAULT         9450

// How long the change to the slow mode takes, in milliseconds
#define SLOWMODE_CHANGE_TIME        500

// The status bits of a sound that plays
#define SOUND_STATUS_PLAYING        0x1100

// The number of digits in the name of the lip data
#define LIP_NAME_LENGTH             6

// The window of the game and whether it is active
extern HWND g_hWnd;
extern int WindowActive;

// Starts the sound output
void SOUNDAPI_Init(HWND hWindow, bool bPriority);

bool g_bMuteAllSounds = false;
static bool g_bOutOfVoices = false;

// Set while the cues that were interrupted are played again
bool bPlayingWaitSounds = false;
int g_bAudioEnabled = TRUE;

// Set while a transition of the music is prepared
bool bSettingUpTransition = false;
bool EnvironmentalFXEnabled = true;
// PC 0x0066C0B0
CExoSound::CExoSound()
{
    m_bAudioStarted = FALSE;
    m_fListenerVolume = 1.0f;
    m_fMusicVolume = 1.0f;
    m_fSliderVolume = 1.0f;
    m_bRestartCues = true;
    m_lInterruptedCues.RemoveAll();
    m_lDelayedCues.RemoveAll();
    m_lReserved560.RemoveAll();
    m_lReserved572.RemoveAll();
    m_lOneShotSources.RemoveAll();
    m_cMusicCue.Init();
    m_cCutsceneCue.Init();
    m_nFadeOutSound = SOUND_INVALID;
    m_nTransitionSound = SOUND_INVALID;
    m_pMusicTransition = NULL;
    m_bFadeOut = false;
    m_nFadeOutStart = 0;
    m_nFadeOutEnd = 0;
    m_bFadeIn = false;
    m_nFadeInStart = 0;
    m_nFadeInEnd = 0;
    EnvironmentalFXEnabled = SettingsSerializer::GetSetting("Sound", "EnviroFX", 1, false, true) != 0;
    m_nNextMusicState = 0;
    m_nNormalMusicState = 0;
    m_bDisableMusicStateChanges = FALSE;
    m_pSoundCues = NULL;
    m_pSoundBanks = NULL;
    m_pWaveBanks = NULL;
    m_pBlankWaveBank = NULL;
    m_nNumSoundBanks = 0;
    m_nNumWaveBanks = 0;
    m_pEnvironments = NULL;
    m_nNumEnvironments = 0;
    m_pEnvironment = NULL;
    m_nAreaEnvironment = -1;
    m_nMusicState = 0;
    m_nCombatMusicState = MUSIC_STATE_COMBAT;
    m_fMicDistance = 0.0f;
    m_nReserved684 = 0;
    m_nPauseCount = 0;
    m_bAmbientPaused = FALSE;
    m_nMusicPauseCount = 0;
    m_bForceMusicState = TRUE;
    m_nEnvironment = 0;
    m_nSlowModeTimeOfDay = 0;
    m_nSlowModeCalendarDay = 0;
    m_bSlowModeStarting = FALSE;
    m_bSlowModeEnding = FALSE;
    m_bSlowMode = FALSE;
    m_nSlowModeTime = SLOWMODE_CHANGE_TIME;
    m_fSlowModePitch = 0.0f;
    m_fReserved800 = 0.1f;
    m_fReserved804 = 0.1f;
    m_fReserved808 = 0.1f;
    m_nObstructionVolume = -1000;
    m_fReserved816 = 0.3f;
    m_nObstructionTime = 0;
    m_nObstructionVoice = 0;
    m_nObstructionStep = -1500;
    m_nReserved792 = 0;
    m_nReserved796 = 0;
    m_nReserved1124 = -1;
    m_bUpdateThreadStopped = TRUE;
    m_bReserved832 = FALSE;
    m_nNumCutsceneLipLists = 0;
    m_pCutsceneLipLists = NULL;
    m_pCutsceneLipList = NULL;
    m_bCutsceneSoundReady = FALSE;
    if (!LoadSoundCueList())
        return;
    if (FAILED(CoInitialize(NULL)))
        return;

    if (SettingsSerializer::GetSetting("Sound", "NoSound", 0, false, true))
    {
        g_bMuteAllSounds = true;
        SOUNDAPI_SetNoSound(TRUE);
    }
    SOUNDAPI_Init(g_hWnd, true);
    SetListenerVolume(0.9f);
    m_nReserved556 = 0;
    memset(m_aVoices, 0, sizeof(m_aVoices));
    LoadEnvironmentalAudioPresets();
    m_bAudioStarted = TRUE;
    g_pExoSound = this;

    m_pBlankWaveBank = new CWaveBank;
    if (m_pBlankWaveBank != NULL)
    {
        m_pBlankWaveBank->SetName("Blank");
        m_pBlankWaveBank->Activate(FALSE, "", FALSE);
    }
    ActivateWaveBank("GUI", FALSE);
    ActivateSoundBank("GUI", FALSE);
    ActivateWaveBank("GUISTREAM", TRUE);
    ActivateSoundBank("GUISTREAM", TRUE);
    ActivateWaveBank("COMBATBANK", TRUE);
    ActivateSoundBank("COMBATBANK", TRUE);
    ActivateWaveBank("VFX", TRUE);
    ActivateSoundBank("VFX", TRUE);
    ActivateWaveBank("MUSICBANK", TRUE);
    ActivateSoundBank("MUSICBANK", TRUE);
    SetEnvironment(0);
}

// TODO 0x0066A950 CExoSound::LoadSoundCueList()

// PC 0x006695B0
void CExoSound::SetListenerVolume(float fVolume)
{
    m_fListenerVolume = __min(__max(fVolume, 0.0f), 1.0f);
}

// PC 0x00668D90
void CExoSound::LoadEnvironmentalAudioPresets()
{
    int nValue = 0;
    float fValue = 0.0f;
    if (m_pEnvironments != NULL)
    {
        delete[] m_pEnvironments;
        m_nNumEnvironments = 0;
    }
    C2DA* p2DA = new C2DA("EnvAudio", FALSE);
    if (p2DA != NULL && p2DA->Load2DArray())
    {
        m_nNumEnvironments = p2DA->GetNumRows();
        if (m_nNumEnvironments != 0)
        {
            m_pEnvironments = new CEnvironmentalAudioPreset[m_nNumEnvironments];
        }
        for (int i = 0; i < m_nNumEnvironments; i++)
        {
            p2DA->GetINTEntry(i, "lRoom", &nValue);
            m_pEnvironments[i].m_nRoom = nValue;
            p2DA->GetINTEntry(i, "lRoomHF", &nValue);
            m_pEnvironments[i].m_nRoomHF = nValue;
            p2DA->GetFLOATEntry(i, "flRoomRolloffFactor", &fValue);
            m_pEnvironments[i].m_fRoomRolloffFactor = fValue;
            p2DA->GetFLOATEntry(i, "flDecayTime", &fValue);
            m_pEnvironments[i].m_fDecayTime = fValue;
            p2DA->GetFLOATEntry(i, "flDecayHFRatio", &fValue);
            m_pEnvironments[i].m_fDecayHFRatio = fValue;
            p2DA->GetINTEntry(i, "lReflections", &nValue);
            m_pEnvironments[i].m_nReflections = nValue;
            p2DA->GetFLOATEntry(i, "flReflectionsDelay", &fValue);
            m_pEnvironments[i].m_fReflectionsDelay = fValue;
            p2DA->GetINTEntry(i, "lReverb", &nValue);
            m_pEnvironments[i].m_nReverb = nValue;
            p2DA->GetFLOATEntry(i, "flReverbDelay", &fValue);
            m_pEnvironments[i].m_fReverbDelay = fValue;
            p2DA->GetFLOATEntry(i, "flDiffusion", &fValue);
            m_pEnvironments[i].m_fDiffusion = fValue;
            p2DA->GetFLOATEntry(i, "flDensity", &fValue);
            m_pEnvironments[i].m_fDensity = fValue;
            p2DA->GetFLOATEntry(i, "flHFReference", &fValue);
            m_pEnvironments[i].m_fHFReference = fValue;
        }
        m_pEnvironment = NULL;
        p2DA->Unload2DArray();
        delete p2DA;
    }
}

// PC 0x00669600
void CExoSound::SetEnvironment(int nEnvironment)
{
    if (nEnvironment < m_nNumEnvironments)
    {
        if (nEnvironment == 0)
        {
            m_pEnvironment = NULL;
        }
        else if (EnvironmentalFXEnabled)
        {
            m_pEnvironment = &m_pEnvironments[nEnvironment];
        }
        m_nEnvironment = nEnvironment;
    }
}

// PC 0x0066D3A0
void CExoSound::DeactivateUpdateThread()
{
    m_bUpdateThreadStopped = TRUE;
    if (m_nMusicPauseCount == 0 && m_nNextMusicState != m_nNormalMusicState)
    {
        m_nNormalMusicState = m_nNextMusicState;
        if (m_nNextMusicState == 0 || m_fMusicVolume >= 0.0f)
        {
            SetInteractiveAudioVariable(0, m_nNextMusicState);
        }
    }
}

// PC 0x0066C7B0
void CExoSound::StartAudio()
{
    bool bRestartCues = m_bRestartCues;
    SetMusicVolume(g_pAppBase->GetGameOptions()->m_nMusicVolume * 0.01f);
    if (g_bAudioEnabled)
    {
        m_bRestartCues = false;
        if (bRestartCues)
        {
            int nNumCues = g_pExoSound->m_lInterruptedCues.num;
            int i;
            bPlayingWaitSounds = true;
            for (i = 0; i < nNumCues; i++)
            {
                CSoundDelay* pInterrupted = g_pExoSound->m_lInterruptedCues[i];
                if (pInterrupted != NULL)
                {
                    unsigned int nResult = 0;
                    _PCSoundCue* pCue = pInterrupted->m_pCue;
                    if (pCue != NULL)
                    {
                        pCue->m_pCueData->m_sName.CStr();
                        if (pInterrupted->m_pSoundBank->PlayCue(pInterrupted->m_pSource, pCue->m_pCueData->m_nCue, &pCue, FALSE, FALSE, nResult) && !pCue->m_pCueData->m_bLooping)
                        {
                            SOUNDAPI_SetNotification(pCue->m_nNotification, -1, pCue, pInterrupted->m_pSoundBank);
                        }
                    }
                }
            }
            bPlayingWaitSounds = false;
            for (i = 0; i < nNumCues; i++)
            {
                delete m_lInterruptedCues[i];
                m_lInterruptedCues[i] = NULL;
            }
            m_lInterruptedCues.RemoveAll();
        }
    }
}

// PC 0x00669650
void CExoSound::SetMusicVolume(float fVolume)
{
    if (m_bAudioStarted)
    {
        BOOL bWasOff = m_fMusicVolume == 0.0f;
        bool bTurnedOff = false;
        m_fMusicVolumeSetting = fVolume;
        m_fMusicVolume = fVolume;
        m_fMusicVolume = sqrtf(__min(__max(fVolume, 0.0f), 1.0f)) * 0.88f;
        if (m_fMusicVolume == 0.0f)
        {
            if (!bWasOff)
            {
                SetMusicState(m_nNormalMusicState, FALSE, FALSE);
                bTurnedOff = true;
            }
        }
        else if (bWasOff)
        {
            SetMusicState(m_nNormalMusicState, FALSE, FALSE);
        }
        int nVolume = (int)((1.0f - m_fMusicVolume) * SOUND_VOLUME_MUTE);
        if (nVolume > 0)
        {
            nVolume = 0;
        }
        for (unsigned int i = 0; i < m_nNumSoundBanks; i++)
        {
            CSoundBankData* pData = m_pSoundBanks[i].m_pData;
            if (pData != NULL)
            {
                for (unsigned int j = 0; j < pData->m_nNumCategories; j++)
                {
                    if (!_stricmp(pData->m_pCategories[j].m_szName, "Music"))
                    {
                        pData->m_pCategories[j].m_nVolume = nVolume;
                    }
                }
            }
        }
        if (!bTurnedOff)
        {
            _PCSoundCue* pCue = m_cMusicCue.m_pCue;
            if (pCue != NULL && pCue->m_nNotification != -1)
            {
                if (g_bMuteAllSounds)
                {
                    nVolume = SOUND_VOLUME_MUTE;
                }
                pCue->m_nVolume = nVolume;
                if (pCue->m_pVariation != NULL && pCue->m_pVariation->m_pProperties != NULL && pCue->m_pVariation->m_pProperties->m_bBoostVolume)
                {
                    nVolume += SOUND_VOLUME_BOOST;
                }
                SOUNDAPI_SetParam(pCue->m_nNotification, SOUND_PARAM_VOLUME, nVolume);
            }
        }
    }
}

// TODO 0x0066D600 CExoSound::PartialShutdown()

// PC 0x00439080
void CExoSound::ActivateUpdateThread()
{
    m_bUpdateThreadStopped = FALSE;
}

// PC 0x0066E0C0
void CExoSound::InitMusic(int bMiniGame)
{
    bool bTransition = false;
    if (!m_bAudioStarted)
        return;
    bool bSetVolume = true;
    bool bRestartCues = m_bRestartCues;
    SetMusicVolume(g_pAppBase->GetGameOptions()->GetMusicVolume() * 0.01f);
    m_bRestartCues = false;
    if (bMiniGame)
    {
        _PCSoundCue* pCue = m_cMusicCue.m_pCue;
        if (pCue != NULL && pCue->m_nNotification != SOUND_INVALID)
        {
            SOUNDAPI_Stop(pCue->m_nNotification);
            if (m_cMusicCue.m_pSoundBank != NULL && m_cMusicCue.m_pSoundBank->m_pData != NULL && m_cMusicCue.m_pSoundBank->m_pData->m_pWaveBankData != NULL)
            {
                if (m_cMusicCue.m_pSoundBank->m_pData->m_pWaveBankData->m_bStreamed && pCue->m_nNotification != SOUND_INVALID)
                {
                    SOUNDAPI_Stop(pCue->m_nNotification);
                    SOUNDAPI_Unload(pCue->m_nNotification);
                }
                pCue->m_nNotification = SOUND_INVALID;
                pCue->m_pWave->m_nSound = SOUND_INVALID;
                delete pCue;
                m_cMusicCue.m_pCue = NULL;
            }
        }
        SetMusicVariation(0);
        Play2DCue(&m_cMusicCue, "mg_music", -1, TRUE, FALSE);
    }
    else
    {
        if (m_nNormalMusicState == 0 && m_nNextMusicState == 0 && m_nMusicState == 0)
        {
            m_nNormalMusicState = MUSIC_STATE_DEFAULT;
            m_nNextMusicState = MUSIC_STATE_DEFAULT;
        }
        if (m_nMusicState != 0)
        {
            SetInteractiveAudioVariable(0, m_nMusicState);
        }
        else
        {
            CSoundBankData* pMusicBank = m_pSoundBanks[SOUND_BANK_MUSIC].m_pData;
            _PCSoundCue* pMusic = pMusicBank->m_lCues[0];
            CSoundCueBank* pCueBank = pMusic->m_pCueData;
            for (unsigned int j = 0; j < pCueBank->m_nNumTransitions; j++)
            {
                CSoundTransition* pTransition = &pCueBank->m_pTransitions[j];
                if (pTransition->m_nFromVariation == -1 && pTransition->m_nToVariation == 0)
                {
                    bTransition = true;
                    m_pMusicTransition = pTransition;
                    bSettingUpTransition = true;
                    break;
                }
            }

            // End what is left of the last transition
            if (m_nTransitionSound != SOUND_INVALID)
                m_nTransitionSound = SOUND_INVALID;
            if (m_bFadeOut)
            {
                if (m_nFadeOutSound != SOUND_INVALID)
                {
                    SOUNDAPI_Stop(m_nFadeOutSound);
                    SOUNDAPI_Unload(m_nFadeOutSound);
                    m_nFadeOutSound = SOUND_INVALID;
                }
                m_bFadeOut = false;
            }
            if (m_bFadeIn)
                m_bFadeIn = false;

            // The music that plays fades out or stops
            if (bTransition && m_pMusicTransition->m_nFadeOutTime != 0)
            {
                if (m_cMusicCue.m_pCue != NULL)
                {
                    m_nFadeOutSound = m_cMusicCue.m_pCue->m_nNotification;
                    m_nFadeOutStart = GetTickCount();
                    m_nFadeOutEnd = m_nFadeOutStart + m_pMusicTransition->m_nFadeOutTime;
                    m_cMusicCue.m_pCue->m_nNotification = SOUND_INVALID;
                    m_bFadeOut = true;
                }
            }
            else
            {
                _PCSoundCue* pCue = m_cMusicCue.m_pCue;
                if (pCue != NULL && pCue->m_nNotification != SOUND_INVALID)
                {
                    SOUNDAPI_Stop(pCue->m_nNotification);
                    if (m_cMusicCue.m_pSoundBank != NULL && m_cMusicCue.m_pSoundBank->m_pData != NULL && m_cMusicCue.m_pSoundBank->m_pData->m_pWaveBankData != NULL)
                    {
                        if (m_cMusicCue.m_pSoundBank->m_pData->m_pWaveBankData->m_bStreamed && pCue->m_nNotification != SOUND_INVALID)
                        {
                            SOUNDAPI_Stop(pCue->m_nNotification);
                            SOUNDAPI_Unload(pCue->m_nNotification);
                        }
                        pCue->m_nNotification = SOUND_INVALID;
                        pCue->m_pWave->m_nSound = SOUND_INVALID;
                        delete pCue;
                        m_cMusicCue.m_pCue = NULL;
                    }
                }
            }

            if (bTransition && m_pMusicTransition->m_nVariation != -1)
            {
                if (pMusic->m_pCueData != NULL)
                    pMusic->m_pCueData->m_bLooping = pMusic->m_pCueData->m_pVariations[m_pMusicTransition->m_nVariation].m_pProperties->m_nLoopCount == SOUND_LOOP_FOREVER;
                SetMusicVariation(m_pMusicTransition->m_nVariation);
                Play2DCue(&m_cMusicCue, "music", -1, TRUE, FALSE);
                SetMusicVariation(m_pMusicTransition->m_nToVariation);
                _PCSoundCue* pCue = m_cMusicCue.m_pCue;
                if (pCue->m_nNotification != SOUND_INVALID)
                {
                    m_nTransitionSound = pCue->m_nNotification;
                    SOUNDAPI_SetNotification(pCue->m_nNotification, -1, pCue, &m_pSoundBanks[SOUND_BANK_MUSIC]);
                }
            }
            else
            {
                if (pMusic->m_pCueData != NULL && pMusic->m_pCueData->m_pVariations[0].m_pProperties->m_nLoopCount == SOUND_LOOP_FOREVER)
                    pMusic->m_pCueData->m_bLooping = TRUE;
                SetMusicVariation(0);
                Play2DCue(&m_cMusicCue, "music", -1, TRUE, FALSE);
            }
            if (bTransition && m_pMusicTransition->m_nFadeInTime != 0 && m_pMusicTransition->m_nVariation == -1)
            {
                if (m_cMusicCue.m_pCue == NULL)
                    return;
                if (m_cMusicCue.m_pCue->m_nNotification != SOUND_INVALID)
                    SOUNDAPI_SetParam(m_cMusicCue.m_pCue->m_nNotification, SOUND_PARAM_VOLUME, SOUND_VOLUME_MUTE);
                m_nFadeInStart = GetTickCount();
                m_nFadeInEnd = m_nFadeInStart + m_pMusicTransition->m_nFadeInTime;
                m_bFadeIn = true;
                bSetVolume = false;
            }
        }
    }
    if (bSetVolume)
        SetMusicVolume(m_fMusicVolumeSetting);
    bSettingUpTransition = false;
    m_bRestartCues = true;
    if (WindowActive)
    {
        m_bRestartCues = false;
        if (bRestartCues)
        {
            int nNumCues = g_pExoSound->m_lInterruptedCues.num;
            int i;
            bPlayingWaitSounds = true;
            for (i = 0; i < nNumCues; i++)
            {
                CSoundDelay* pInterrupted = g_pExoSound->m_lInterruptedCues[i];
                if (pInterrupted != NULL)
                {
                    unsigned int nResult = 0;
                    _PCSoundCue* pCue = pInterrupted->m_pCue;
                    if (pCue != NULL)
                    {
                        pCue->m_pCueData->m_sName.CStr();
                        if (pInterrupted->m_pSoundBank->PlayCue(pInterrupted->m_pSource, pCue->m_pCueData->m_nCue, &pCue, FALSE, FALSE, nResult) && !pCue->m_pCueData->m_bLooping)
                        {
                            SOUNDAPI_SetNotification(pCue->m_nNotification, -1, pCue, pInterrupted->m_pSoundBank);
                        }
                    }
                }
            }
            bPlayingWaitSounds = false;
            for (i = 0; i < nNumCues; i++)
            {
                delete m_lInterruptedCues[i];
                m_lInterruptedCues[i] = NULL;
            }
            m_lInterruptedCues.RemoveAll();
        }
    }
}

// PC 0x0066CB10
BOOL CExoSound::Play2DCue(CSoundCue* pCue, const CExoString& sCue, unsigned int nVariation, int bPaused, int bCutscene)
{
    unsigned int nResult = 0;
    if (sCue.IsEmpty())
    {
        return FALSE;
    }
    if (!m_bAudioStarted)
    {
        return FALSE;
    }
    if (pCue == NULL)
    {
        return FALSE;
    }
    pCue->Init();
    CSoundCueBank* pCueBank = GetSoundCueBank(sCue);
    if (pCueBank != NULL)
    {
        CSoundBank* pSoundBank = g_pExoSound->GetSoundBank(pCueBank->m_nSoundBank);
        if (pSoundBank != NULL && pSoundBank->ActivateSoundAndWaveBanks() && (bPaused || pSoundBank->SelectSoundVariation(pCueBank->m_nCue, nVariation)))
        {
            DoXACTWork();
            pCue->m_pSoundBank = pSoundBank;
            pCue->m_nVariation = nVariation;
            pCue->m_nCue = pCueBank->m_nCue;
            _PCSoundCue* pPCCue = NULL;
            if (!pSoundBank->PlayCue(NULL, pCueBank->m_nCue, &pPCCue, bPaused, m_bSlowMode, nResult))
            {
                sCue.CStr();
                SOUNDAPI_LoadSoundFlags(0);
                pCue->Init();
                return nResult;
            }
            SOUNDAPI_LoadSoundFlags(0);
            pCue->m_pCue = pPCCue;
            if (bCutscene)
            {
                pSoundBank->RegisterCutsceneNotification(pCue->m_nCue);
                pCue->m_bCutsceneNotification = TRUE;
            }
            if (!bPaused)
            {
                Add2DSoundCue(pCue);
                SOUNDAPI_SetNotification(pPCCue->m_nNotification, -1, pPCCue, pSoundBank);
                int i;
                for (i = 0; i < m_l2DSoundCues.num; i++)
                {
                    if (m_l2DSoundCues[i] == pCue)
                    {
                        break;
                    }
                }
                if (m_l2DSoundCues[i]->m_bCutsceneNotification && m_l2DSoundCues[i]->m_nCutsceneLip == -1)
                {
                    g_pAppBase->GetCampaign()->CutsceneWaitOnSoundReady(FALSE);
                    m_l2DSoundCues[i]->m_nCutsceneLip++;
                    m_bCutsceneSoundReady = TRUE;
                    m_nReserved1076 = 0;
                }
                else
                {
                    if (m_l2DSoundCues[i]->m_bCutsceneNotification)
                    {
                        m_l2DSoundCues[i]->GetNextCutsceneLip();
                    }
                    m_l2DSoundCues[i]->StartLipSync();
                    if (m_l2DSoundCues[i]->m_bCutsceneNotification && m_pCutsceneLipList != NULL)
                    {
                        m_pCutsceneLipList->m_pLips->m_pBip = NULL;
                        m_pCutsceneLipList->m_pLips->m_pLip = NULL;
                    }
                }
            }
            pCue->m_bPlaying = TRUE;
        }
    }
    return nResult;
}

// PC 0x0066CFA0
void CExoSound::SetInteractiveAudioVariable(unsigned int nVariable, unsigned short nValue)
{
    if (!IsAudioStarted() || nVariable > 0xFFFE)
        return;
    if ((float)nValue > FLT_MAX || nVariable != 0)
        return;

    int nVariation = -1;
    bool bTransition = false;
    CSoundBankData* pMusicBank = m_pSoundBanks[SOUND_BANK_MUSIC].m_pData;
    _PCSoundCue* pMusic = pMusicBank->m_lCues[0];
    CSoundCueBank* pCueBank = pMusic->m_pCueData;
    int nNumVariations = pCueBank->m_nNumVariations;
    if (nValue != 0)
    {
        for (int i = 0; i < nNumVariations; i++)
        {
            CSoundVariation* pVariation = &pCueBank->m_pVariations[i];
            if (pVariation == NULL)
                return;
            if (nValue <= pVariation->m_nMaxValue && nValue >= pVariation->m_nMinValue)
            {
                nVariation = i;
                break;
            }
        }
    }
    for (unsigned int j = 0; j < pCueBank->m_nNumTransitions; j++)
    {
        CSoundTransition* pTransition = &pCueBank->m_pTransitions[j];
        if (pTransition->m_nFromVariation == m_nMusicVariation && pTransition->m_nToVariation == nVariation)
        {
            bTransition = true;
            m_pMusicTransition = pTransition;
            bSettingUpTransition = true;
            break;
        }
    }

    // End what is left of the last transition
    if (m_nTransitionSound != SOUND_INVALID)
        m_nTransitionSound = SOUND_INVALID;
    if (m_bFadeOut)
    {
        if (m_nFadeOutSound != SOUND_INVALID)
        {
            SOUNDAPI_Stop(m_nFadeOutSound);
            SOUNDAPI_Unload(m_nFadeOutSound);
            m_nFadeOutSound = SOUND_INVALID;
        }
        m_bFadeOut = false;
    }
    if (m_bFadeIn)
        m_bFadeIn = false;

    // The music that plays fades out or stops
    if (bTransition && m_pMusicTransition->m_nFadeOutTime != 0)
    {
        if (m_cMusicCue.m_pCue != NULL)
        {
            m_nFadeOutSound = m_cMusicCue.m_pCue->m_nNotification;
            m_nFadeOutStart = GetTickCount();
            m_nFadeOutEnd = m_nFadeOutStart + m_pMusicTransition->m_nFadeOutTime;
            m_cMusicCue.m_pCue->m_nNotification = SOUND_INVALID;
            m_bFadeOut = true;
        }
    }
    else
    {
        _PCSoundCue* pCue = m_cMusicCue.m_pCue;
        if (pCue != NULL && pCue->m_nNotification != SOUND_INVALID)
        {
            SOUNDAPI_Stop(pCue->m_nNotification);
            if (m_cMusicCue.m_pSoundBank != NULL && m_cMusicCue.m_pSoundBank->m_pData != NULL && m_cMusicCue.m_pSoundBank->m_pData->m_pWaveBankData != NULL)
            {
                if (m_cMusicCue.m_pSoundBank->m_pData->m_pWaveBankData->m_bStreamed)
                {
                    SOUNDAPI_Stop(pCue->m_nNotification);
                    SOUNDAPI_Unload(pCue->m_nNotification);
                }
                pCue->m_nNotification = SOUND_INVALID;
                pCue->m_pWave->m_nSound = SOUND_INVALID;
                delete pCue;
                m_cMusicCue.m_pCue = NULL;
            }
        }
    }

    if (nValue == 0)
    {
        SetMusicVariation(-1);
    }
    else if (nVariation != -1)
    {
        if (bTransition && m_pMusicTransition->m_nVariation != -1)
        {
            if (pMusic->m_pCueData != NULL)
                pMusic->m_pCueData->m_bLooping = pMusic->m_pCueData->m_pVariations[m_pMusicTransition->m_nVariation].m_pProperties->m_nLoopCount == SOUND_LOOP_FOREVER;
            SetMusicVariation(m_pMusicTransition->m_nVariation);
            Play2DCue(&m_cMusicCue, "music", -1, TRUE, FALSE);
            SetMusicVariation(m_pMusicTransition->m_nToVariation);
            _PCSoundCue* pCue = m_cMusicCue.m_pCue;
            if (pCue != NULL && pCue->m_nNotification != SOUND_INVALID)
            {
                m_nTransitionSound = pCue->m_nNotification;
                SOUNDAPI_SetNotification(pCue->m_nNotification, -1, pCue, &m_pSoundBanks[SOUND_BANK_MUSIC]);
            }
        }
        else
        {
            if (pMusic->m_pCueData != NULL && pMusic->m_pCueData->m_pVariations[nVariation].m_pProperties->m_nLoopCount == SOUND_LOOP_FOREVER)
                pMusic->m_pCueData->m_bLooping = TRUE;
            SetMusicVariation(nVariation);
            Play2DCue(&m_cMusicCue, pMusic->m_pCueData->m_sName, -1, TRUE, FALSE);
        }
        if (bTransition && m_pMusicTransition->m_nFadeInTime != 0 && m_pMusicTransition->m_nVariation == -1)
        {
            if (m_cMusicCue.m_pCue == NULL)
                return;
            if (m_cMusicCue.m_pCue->m_nNotification != SOUND_INVALID)
                SOUNDAPI_SetParam(m_cMusicCue.m_pCue->m_nNotification, SOUND_PARAM_VOLUME, SOUND_VOLUME_MUTE);
            m_nFadeInStart = GetTickCount();
            m_nFadeInEnd = m_nFadeInStart + m_pMusicTransition->m_nFadeInTime;
            m_bFadeIn = true;
        }
        else
        {
            SetMusicVolume(m_fMusicVolumeSetting);
        }
    }
    bSettingUpTransition = false;
}

// PC 0x00669280
void CExoSound::SetMusicState(unsigned short nState, int bImmediate, int bForce)
{
    if (!m_bDisableMusicStateChanges)
    {
        m_bForceMusicState = bForce;
        if (!bImmediate && nState != m_nNormalMusicState)
        {
            m_nNextMusicState = nState;
        }
    }
}

// PC 0x006692C0
void CExoSound::SetNormalMusicState(unsigned short nState)
{
    m_nMusicState = nState;
    if (m_nNormalMusicState != MUSIC_STATE_CUTSCENE && m_nNormalMusicState != m_nCombatMusicState && !m_bForceMusicState)
    {
        SetMusicState(nState, FALSE, FALSE);
    }
}

// PC 0x00669310
void CExoSound::SetCombatMusicState(unsigned short nState)
{
    if (m_nNormalMusicState == m_nCombatMusicState && !m_bForceMusicState)
    {
        SetMusicState(m_nCombatMusicState, FALSE, FALSE);
    }
    m_nCombatMusicState = nState;
}

// PC 0x0066F8C0
void CExoSound::StopCombatMusic(int bVictory)
{
    if (m_nNormalMusicState != m_nMusicState)
    {
        if (!m_bDisableMusicStateChanges)
        {
            if (!bVictory)
            {
                SetInteractiveAudioVariable(0, MUSIC_STATE_COMBAT_END);
                DoXACTWork();
            }
            else if (m_nNormalMusicState == MUSIC_STATE_FOCUS)
            {
                SetInteractiveAudioVariable(0, m_nCombatMusicState);
                DoXACTWork();
            }
        }
        SetMusicState(m_nMusicState, FALSE, FALSE);
    }
}

// TODO 0x0066E720 CExoSound::DoXACTWork()

// PC 0x00669360
CSoundCueBank* CExoSound::GetSoundCueBank(const CExoString& sCue)
{
    if (!m_bAudioStarted)
    {
        return NULL;
    }
    if (sCue.IsEmpty())
    {
        return NULL;
    }
    int nLow = 0;
    int nHigh = m_nNumSoundCues;
    while (nHigh > nLow)
    {
        int nMiddle = (nLow + nHigh) >> 1;
        int nCompare = _stricmp(m_pSoundCues[nMiddle].m_sName.CStr(), sCue.CStr());
        if (nCompare == 0)
        {
            return &m_pSoundCues[nMiddle];
        }
        if (nCompare < 0)
        {
            nLow = nMiddle + 1;
        }
        else
        {
            nHigh = nMiddle;
        }
    }
    return NULL;
}

// TODO 0x0066F940 CExoSound::Update(CAurCamera*, int)

// PC 0x00669CE0
void CExoSound::Pause(int bMusic)
{
    if (m_bAudioStarted)
    {
        _PCSoundCue* pMusicCue = m_cMusicCue.m_pCue;
        if (m_nPauseCount == 0)
        {
            SOUNDAPI_PauseAll(true);
        }
        if (!bMusic)
        {
            if (m_nMusicPauseCount == 0 && pMusicCue != NULL && pMusicCue->m_nNotification != -1)
            {
                SOUNDAPI_Pause(pMusicCue->m_nNotification, FALSE);
            }
        }
        else
        {
            if (m_nMusicPauseCount == 0 && pMusicCue != NULL && pMusicCue->m_nNotification != -1)
            {
                SOUNDAPI_Pause(pMusicCue->m_nNotification, TRUE);
            }
            m_nMusicPauseCount++;
        }
        m_nPauseCount++;
    }
}

// PC 0x00669D70
void CExoSound::Resume()
{
    if (m_bAudioStarted && !m_bReserved832)
    {
        if (--m_nPauseCount < 0)
        {
            m_nPauseCount = 0;
        }
        if (m_nPauseCount == 0)
        {
            SOUNDAPI_UpdateAllStreams();
            SOUNDAPI_UpdateAllStreams();
            SOUNDAPI_PauseAll(false);
        }
        if (m_nMusicPauseCount > 0)
        {
            m_nMusicPauseCount--;
        }
    }
}

// PC 0x006693F0
void CExoSound::SetListenerOrientation(Vector vFront, Vector vUp)
{
    if (m_bAudioStarted && (!equal(vFront, m_vListenerFront) || !equal(m_vListenerUp, vUp)))
    {
        m_vListenerFront = vFront;
        m_vListenerUp = vUp;
        _SOUND_VECTOR vSoundPosition;
        _SOUND_VECTOR vSoundVelocity;
        _SOUND_VECTOR vSoundFront;
        _SOUND_VECTOR vSoundUp;
        vSoundPosition.x = m_vListenerPosition.m_fX;
        vSoundPosition.y = m_vListenerPosition.m_fY;
        vSoundPosition.z = m_vListenerPosition.m_fZ;
        vSoundFront.x = vFront.m_fX;
        vSoundFront.y = vFront.m_fY;
        vSoundFront.z = vFront.m_fZ;
        vSoundUp.x = vUp.m_fX;
        vSoundUp.y = vUp.m_fY;
        vSoundUp.z = vUp.m_fZ;
        vSoundVelocity.x = 0.0f;
        vSoundVelocity.y = 0.0f;
        vSoundVelocity.z = 0.0f;
        SOUNDAPI_Set3DListener(vSoundPosition, vSoundVelocity, vSoundFront, vSoundUp, 1.0, 1.0, 1.0);
    }
}

// PC 0x00669560
void CExoSound::SetListenerPosition(Vector vPosition)
{
    if (m_bAudioStarted && !equal(m_vListenerPosition, vPosition))
    {
        m_vListenerPosition = vPosition;
        SOUNDAPI_Set3DListenerPos(vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ);
    }
}

// PC 0x00669830
void CExoSound::SetParameter(CSoundCue* pCue, CExoString sParameter, float fValue, unsigned short nTime)
{
    if (m_bAudioStarted && pCue != NULL && pCue->m_pCue != NULL)
    {
        BOOL bVolume = sParameter == "Volume";
        fValue = __min(__max(fValue, 0.0f), 1.0f);
        if (!bVolume || nTime == 0)
        {
            pCue->m_fVolume = fValue;
        }
        _PCSoundCue* pPCCue = pCue->m_pCue;
        char* szParameter = sParameter.CStr();
        if (pPCCue->m_nNotification != -1)
        {
            return;
        }
        if (pPCCue->m_pVariation == NULL)
        {
            return;
        }
        CSoundProperties* pProperties = pPCCue->m_pVariation->m_pProperties;
        if (!_stricmp(szParameter, "Pitch"))
        {
            if (pProperties != NULL && pProperties->m_nLoopCount == SOUND_LOOP_FOREVER && pProperties->m_nPitch != 0)
            {
                float fPitch = g_pExoSound->m_fSlowModePitch;
                unsigned int nFrequency = SOUNDAPI_GetParam(pPCCue->m_nNotification, SOUND_PARAM_BASE_FREQUENCY);
                SOUNDAPI_SetParam(pPCCue->m_nNotification, SOUND_PARAM_FREQUENCY, (int)((fPitch * (pProperties->m_nPitch / 16384.0f) + 1.0f) * nFrequency));
            }
        }
        else if (!_stricmp(szParameter, "Volume"))
        {
            int nVolume = (int)((1.0f - fValue) * SOUND_VOLUME_MUTE);
            if (pPCCue->m_nNotification != -1)
            {
                if (g_bMuteAllSounds)
                {
                    nVolume = SOUND_VOLUME_MUTE;
                }
                pPCCue->m_nVolume = nVolume;
                if (pPCCue->m_pVariation != NULL && pPCCue->m_pVariation->m_pProperties != NULL && pPCCue->m_pVariation->m_pProperties->m_bBoostVolume)
                {
                    nVolume += SOUND_VOLUME_BOOST;
                }
                SOUNDAPI_SetParam(pPCCue->m_nNotification, SOUND_PARAM_VOLUME, nVolume);
            }
        }
        if (bVolume)
        {
            pCue->m_fVolume = fValue;
        }
    }
}

// PC 0x0066B070
void CExoSound::SetSoundFXVolume(float fVolume)
{
    if (m_bAudioStarted)
    {
        m_fSoundFXVolume = sqrtf(__min(__max(fVolume, 0.0f), 1.0f));
        int nVolume = (int)((1.0f - m_fSoundFXVolume) * SOUND_VOLUME_MUTE);
        unsigned int i;
        for (i = 0; i < m_nNumSoundBanks; i++)
        {
            CSoundBankData* pData = m_pSoundBanks[i].m_pData;
            if (pData != NULL)
            {
                for (unsigned int j = 0; j < pData->m_nNumCategories; j++)
                {
                    if (!_stricmp(pData->m_pCategories[j].m_szName, "Effects") || !_stricmp(pData->m_pCategories[j].m_szName, "Peffects") || !_stricmp(pData->m_pCategories[j].m_szName, "ZGui"))
                    {
                        pData->m_pCategories[j].m_nVolume = nVolume;
                    }
                }
                unsigned int nNumCues = pData->m_lOneShotCues.num;
                for (unsigned int k = 0; k < nNumCues; k++)
                {
                    _PCSoundCue* pCue = pData->m_lOneShotCues[k];
                    if (pCue != NULL && pCue->m_pVariation != NULL)
                    {
                        CSoundProperties* pProperties = pCue->m_pVariation->m_pProperties;
                        if (pProperties != NULL)
                        {
                            int nCueVolume = pProperties->m_nVolume + pProperties->m_nVolumeChange;
                            if (pProperties->m_nCategory >= 0)
                            {
                                nCueVolume += pData->m_pCategories[pProperties->m_nCategory].m_nVolume;
                            }
                            if (nCueVolume > 0)
                            {
                                nCueVolume = 0;
                            }
                            pCue->m_nVolume = nCueVolume;
                            if (pProperties->m_bBoostVolume)
                            {
                                nCueVolume += SOUND_VOLUME_BOOST;
                            }
                            SOUNDAPI_SetParam(pCue->m_nNotification, SOUND_PARAM_VOLUME, nCueVolume);
                        }
                    }
                }
            }
        }
        unsigned int nNumSoundSets = m_lSoundSets.num;
        for (i = 0; i < nNumSoundSets; i++)
        {
            CSoundSet* pSoundSet = m_lSoundSets[i];
            if (pSoundSet != NULL && pSoundSet->m_pSoundBank != NULL)
            {
                CSoundBankData* pData = pSoundSet->m_pSoundBank->m_pData;
                if (pData != NULL)
                {
                    for (unsigned int j = 0; j < pData->m_nNumCategories; j++)
                    {
                        if (!_stricmp(pData->m_pCategories[j].m_szName, "Effects") || !_stricmp(pData->m_pCategories[j].m_szName, "Peffects") || !_stricmp(pData->m_pCategories[j].m_szName, "ZGui"))
                        {
                            pData->m_pCategories[j].m_nVolume = nVolume;
                        }
                    }
                }
            }
        }
        unsigned int nNumVOSoundBanks = m_lVOSoundBanks.num;
        for (i = 0; i < nNumVOSoundBanks; i++)
        {
            CVOSoundBank* pVOSoundBank = m_lVOSoundBanks[i];
            if (pVOSoundBank != NULL && pVOSoundBank->m_pSoundBank != NULL)
            {
                CSoundBankData* pData = pVOSoundBank->m_pSoundBank->m_pData;
                if (pData != NULL)
                {
                    for (unsigned int j = 0; j < pData->m_nNumCategories; j++)
                    {
                        if (!_stricmp(pData->m_pCategories[j].m_szName, "Effects") || !_stricmp(pData->m_pCategories[j].m_szName, "Peffects") || !_stricmp(pData->m_pCategories[j].m_szName, "ZGui"))
                        {
                            pData->m_pCategories[j].m_nVolume = nVolume;
                        }
                    }
                }
            }
        }
    }
}

// PC 0x0066B410
void CExoSound::SetVoiceVolume(float fVolume)
{
    if (m_bAudioStarted)
    {
        m_fVoiceVolume = sqrtf(__min(__max(fVolume, 0.0f), 1.0f)) * 0.95f;
        unsigned int i;
        for (i = 0; i < m_nNumSoundBanks; i++)
        {
            CSoundBankData* pData = m_pSoundBanks[i].m_pData;
            if (pData != NULL)
            {
                for (unsigned int j = 0; j < pData->m_nNumCategories; j++)
                {
                    if (!_stricmp(pData->m_pCategories[j].m_szName, "Dialog"))
                    {
                        pData->m_pCategories[j].m_nVolume = (int)((1.0f - m_fVoiceVolume) * SOUND_VOLUME_MUTE);
                        break;
                    }
                }
            }
        }
        unsigned int nNumSoundSets = m_lSoundSets.num;
        for (i = 0; i < nNumSoundSets; i++)
        {
            CSoundSet* pSoundSet = m_lSoundSets[i];
            if (pSoundSet != NULL && pSoundSet->m_pSoundBank != NULL)
            {
                CSoundBankData* pData = pSoundSet->m_pSoundBank->m_pData;
                if (pData != NULL)
                {
                    for (unsigned int j = 0; j < pData->m_nNumCategories; j++)
                    {
                        if (!_stricmp(pData->m_pCategories[j].m_szName, "Dialog"))
                        {
                            pData->m_pCategories[j].m_nVolume = (int)((1.0f - m_fVoiceVolume) * SOUND_VOLUME_MUTE);
                            break;
                        }
                    }
                }
            }
        }
        unsigned int nNumVOSoundBanks = m_lVOSoundBanks.num;
        for (i = 0; i < nNumVOSoundBanks; i++)
        {
            CVOSoundBank* pVOSoundBank = m_lVOSoundBanks[i];
            if (pVOSoundBank != NULL && pVOSoundBank->m_pSoundBank != NULL)
            {
                CSoundBankData* pData = pVOSoundBank->m_pSoundBank->m_pData;
                if (pData != NULL)
                {
                    for (unsigned int j = 0; j < pData->m_nNumCategories; j++)
                    {
                        if (!_stricmp(pData->m_pCategories[j].m_szName, "Dialog"))
                        {
                            pData->m_pCategories[j].m_nVolume = (int)((1.0f - m_fVoiceVolume) * SOUND_VOLUME_MUTE);
                            break;
                        }
                    }
                }
            }
        }
    }
}

// PC 0x0066B6F0
void CExoSound::SetSliderVolume(float fVolume)
{
    if (m_bAudioStarted)
    {
        m_fSliderVolume = __min(__max(fVolume, 0.0f), 1.0f);
        unsigned int i;
        for (i = 0; i < m_nNumSoundBanks; i++)
        {
            CSoundBankData* pData = m_pSoundBanks[i].m_pData;
            if (pData != NULL)
            {
                for (unsigned int j = 0; j < pData->m_nNumCategories; j++)
                {
                    if (!_stricmp(pData->m_pCategories[j].m_szName, "VolumeSlider"))
                    {
                        pData->m_pCategories[j].m_nVolume = (int)((1.0f - m_fSliderVolume) * SOUND_VOLUME_MUTE);
                        break;
                    }
                }
            }
        }
        unsigned int nNumSoundSets = m_lSoundSets.num;
        for (i = 0; i < nNumSoundSets; i++)
        {
            CSoundSet* pSoundSet = m_lSoundSets[i];
            if (pSoundSet != NULL && pSoundSet->m_pSoundBank != NULL)
            {
                CSoundBankData* pData = pSoundSet->m_pSoundBank->m_pData;
                if (pData != NULL)
                {
                    for (unsigned int j = 0; j < pData->m_nNumCategories; j++)
                    {
                        if (!_stricmp(pData->m_pCategories[j].m_szName, "VolumeSlider"))
                        {
                            pData->m_pCategories[j].m_nVolume = (int)((1.0f - m_fSliderVolume) * SOUND_VOLUME_MUTE);
                            break;
                        }
                    }
                }
            }
        }
        unsigned int nNumVOSoundBanks = m_lVOSoundBanks.num;
        for (i = 0; i < nNumVOSoundBanks; i++)
        {
            CVOSoundBank* pVOSoundBank = m_lVOSoundBanks[i];
            if (pVOSoundBank != NULL && pVOSoundBank->m_pSoundBank != NULL)
            {
                CSoundBankData* pData = pVOSoundBank->m_pSoundBank->m_pData;
                if (pData != NULL)
                {
                    for (unsigned int j = 0; j < pData->m_nNumCategories; j++)
                    {
                        if (!_stricmp(pData->m_pCategories[j].m_szName, "VolumeSlider"))
                        {
                            pData->m_pCategories[j].m_nVolume = (int)((1.0f - m_fSliderVolume) * SOUND_VOLUME_MUTE);
                            break;
                        }
                    }
                }
            }
        }
    }
}

// PC 0x0066F2F0
BOOL CExoSound::Play2DOneShotCue(const CExoString& sCue, unsigned long nVariation)
{
    unsigned int nResult = 0;
    if (sCue.IsEmpty())
    {
        return FALSE;
    }
    if (!m_bAudioStarted)
    {
        return FALSE;
    }
    CSoundCueBank* pCueBank = GetSoundCueBank(sCue);
    if (pCueBank == NULL)
    {
        return FALSE;
    }
    CSoundBank* pSoundBank = g_pExoSound->GetSoundBank(pCueBank->m_nSoundBank);
    if (pSoundBank == NULL)
    {
        return FALSE;
    }
    if (pSoundBank->ActivateSoundAndWaveBanks())
    {
        DoXACTWork();
        pSoundBank->PlayOneShotCue(NULL, pCueBank->m_nCue, nVariation, m_bSlowMode, nResult);
    }
    return nResult;
}

// PC 0x0066F390
void CExoSound::Play3DOneShotCue(const CExoString& sCue, Vector vPosition, unsigned long nVariation)
{
    if (!sCue.IsEmpty())
    {
        if (g_pAppBase->GetCampaign()->m_pMiniGame != NULL)
        {
            Play2DOneShotCue(sCue, nVariation);
        }
        CSoundSource* pSource = new CSoundSource;
        if (pSource != NULL)
        {
            pSource->UpdatePosition(vPosition);
            pSource->PlayOneShotCue(sCue, nVariation);
            if (pSource->m_pVoice == NULL)
            {
                delete pSource;
            }
            else
            {
                m_lOneShotSources.Add(pSource);
            }
        }
    }
}

// PC 0x0066CA80
void CExoSound::Add2DSoundCue(CSoundCue* pCue)
{
    unsigned int i;
    for (i = 0; i < (unsigned int)m_l2DSoundCues.num; i++)
    {
        if (m_l2DSoundCues[i] == NULL)
        {
            break;
        }
    }
    pCue->m_nSourceIndex = i;
    if (i >= (unsigned int)m_l2DSoundCues.num)
    {
        m_l2DSoundCues.Add(pCue);
    }
    else
    {
        m_l2DSoundCues[i] = pCue;
    }
}

// PC 0x0066CD70
BOOL CExoSound::Play3DCue(CSoundCue* pCue, const CExoString& sCue, Vector vPosition, unsigned int nVariation)
{
    if (sCue.IsEmpty())
    {
        return FALSE;
    }
    if (g_pAppBase->GetCampaign()->m_pMiniGame != NULL)
    {
        return Play2DCue(pCue, sCue, nVariation, FALSE, FALSE);
    }
    CSoundSource* pSource = new CSoundSource;
    if (pSource == NULL)
    {
        return FALSE;
    }
    pSource->UpdatePosition(vPosition);
    BOOL bPlaying = pSource->PlayCue(pCue, sCue, nVariation, -1.0f, FALSE);
    if (pSource->m_pVoice == NULL)
    {
        sCue.CStr();
        delete pSource;
    }
    if (!bPlaying)
    {
        sCue.CStr();
    }
    return bPlaying;
}

// PC 0x0066F490
BOOL CExoSound::PlayVOCue(CVOSoundBank* pVOSoundBank, CSoundCue* pCue, const CExoString& sVoiceOver)
{
    unsigned int nResult = 0;
    CExoString sName;
    if (sVoiceOver.IsEmpty())
    {
        return FALSE;
    }
    if (!m_bAudioStarted)
    {
        return FALSE;
    }
    if (pCue == NULL)
    {
        return FALSE;
    }
    if (pCue->m_pCue != NULL)
    {
        return FALSE;
    }
    pCue->Init();
    if (pVOSoundBank != NULL)
    {
        CSoundBank* pSoundBank = pVOSoundBank->m_pSoundBank;
        if (pSoundBank != NULL && pSoundBank->ActivateSoundAndWaveBanks())
        {
            sName = pVOSoundBank->m_pSoundBank->m_sName + sVoiceOver;
            sName = sName.LowerCase();
            int nCue = -1;
            if (g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL && g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender() == 1)
            {
                for (int i = 0; i < pSoundBank->m_pData->m_lCues.num; i++)
                {
                    if (!_stricmp(pSoundBank->m_pData->m_lCues[i]->m_pCueData->m_sName.CStr(), (sName + "f").CStr()))
                    {
                        nCue = i;
                        break;
                    }
                }
            }
            if (nCue == -1)
            {
                nCue = pSoundBank->GetCueIndex(sName);
            }
            if (nCue != -1 && pSoundBank->SelectSoundVariation(nCue, -1))
            {
                DoXACTWork();
                pCue->m_pVOSoundBank = pVOSoundBank;
                pCue->m_pSoundBank = pSoundBank;
                pCue->m_nCue = nCue;
                pCue->m_nVariation = -1;
                pCue->LoadLip(FALSE);
                _PCSoundCue* pPCCue = NULL;
                if (pSoundBank->PlayCue(NULL, nCue, &pPCCue, FALSE, m_bSlowMode, nResult))
                {
                    pCue->m_pCue = pPCCue;
                    SOUNDAPI_LoadSoundFlags(0);
                    Add2DSoundCue(pCue);
                    SOUNDAPI_SetNotification(pPCCue->m_nNotification, -1, pPCCue, pSoundBank);
                    int i;
                    for (i = 0; i < m_l2DSoundCues.num; i++)
                    {
                        if (m_l2DSoundCues[i] == pCue)
                        {
                            break;
                        }
                    }
                    if (m_l2DSoundCues[i]->m_bCutsceneNotification && m_l2DSoundCues[i]->m_nCutsceneLip == -1)
                    {
                        g_pAppBase->GetCampaign()->CutsceneWaitOnSoundReady(FALSE);
                        m_l2DSoundCues[i]->m_nCutsceneLip++;
                        m_bCutsceneSoundReady = TRUE;
                        m_nReserved1076 = 0;
                    }
                    else
                    {
                        if (m_l2DSoundCues[i]->m_bCutsceneNotification)
                        {
                            m_l2DSoundCues[i]->GetNextCutsceneLip();
                        }
                        m_l2DSoundCues[i]->StartLipSync();
                        if (m_l2DSoundCues[i]->m_bCutsceneNotification && m_pCutsceneLipList != NULL)
                        {
                            m_pCutsceneLipList->m_pLips->m_pBip = NULL;
                            m_pCutsceneLipList->m_pLips->m_pLip = NULL;
                        }
                    }
                    pCue->m_bPlaying = TRUE;
                    pVOSoundBank->m_nReferences++;
                }
                else
                {
                    SOUNDAPI_LoadSoundFlags(0);
                    pCue->Init();
                }
            }
        }
    }
    return nResult;
}

// PC 0x0066CE90
CSoundVoice* CExoSound::GetFreeVoice()
{
    if (!m_bAudioStarted)
    {
        return NULL;
    }
    int i;
    for (i = 0; i < SOUND_NUM_VOICES; i++)
    {
        if (m_aVoices[i].m_pSoundSource == NULL)
        {
            g_bOutOfVoices = false;
            return &m_aVoices[i];
        }
    }
    g_bOutOfVoices = true;
    for (i = 0; i < SOUND_NUM_VOICES; i++)
    {
        if ((m_aVoices[i].m_pSoundSource->m_pSoundCue == NULL || m_aVoices[i].m_pSoundSource->m_pSoundCue->m_pCue == NULL) && !m_aVoices[i].m_pSoundSource->m_bMuted)
        {
            CSoundVoice* pVoice = &m_aVoices[i];
            pVoice->m_pSoundSource->m_pSoundCue = NULL;
            pVoice->m_pSoundSource->ClearVoice(TRUE);
            return pVoice;
        }
    }
    for (i = 0; i < SOUND_NUM_VOICES; i++)
    {
        if (m_aVoices[i].m_pSoundSource->m_pSoundCue != NULL && m_aVoices[i].m_pSoundSource->m_pSoundCue->m_pCue != NULL && !(SOUNDAPI_GetStatus(m_aVoices[i].m_pSoundSource->m_pSoundCue->m_pCue->m_nNotification) & SOUND_STATUS_PLAYING))
        {
            CSoundVoice* pVoice = &m_aVoices[i];
            if (pVoice->m_pSoundSource->IsGameObject())
            {
                if (pVoice->m_pSoundSource->m_bMuted || pVoice->m_pSoundSource->GetCuesOutOfRangeMuted())
                {
                    g_pExoSound->AddToMutedLoopingList(pVoice->m_pSoundSource);
                }
                pVoice->m_pSoundSource->ClearVoice(TRUE);
                return pVoice;
            }
            delete pVoice->m_pSoundSource;
            pVoice->m_pSoundSource = NULL;
            return pVoice;
        }
    }
    return NULL;
}

// PC 0x0066C990
void CExoSound::AddToMutedLoopingList(CSoundSource* pSource)
{
    unsigned int i;
    for (i = 0; i < (unsigned int)m_lMutedLoopingSources.num; i++)
    {
        if (m_lMutedLoopingSources[i] == NULL)
        {
            break;
        }
    }
    pSource->m_nVoice = i;
    if (i >= (unsigned int)m_lMutedLoopingSources.num)
    {
        m_lMutedLoopingSources.Add(pSource);
    }
    else
    {
        m_lMutedLoopingSources[i] = pSource;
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0066B9C0
BOOL CExoSound::ActivateSoundBank(const CExoString& sBank, int bActivate)
{
    if (!IsAudioStarted())
    {
        return FALSE;
    }
    if (sBank.IsEmpty())
    {
        EXOWARNING(FALSE, "CExoSound::ActivateSoundBank() SoundBank doesnt exist");
        return FALSE;
    }
    //
    //
    //
    //
    //
    //
    //
    //
    int nLow = 0;
    int nHigh = m_nNumSoundBanks;
    while (nHigh > nLow)
    {
        int nMiddle = (nLow + nHigh) >> 1;
        CSoundBank* pSoundBank = GetSoundBank(nMiddle);
        int nCompare = _stricmp(pSoundBank->m_sName.CStr(), sBank.CStr());
        if (nCompare == 0)
        {
            pSoundBank->m_bActive = bActivate;
            return pSoundBank->Activate("", FALSE);
        }
        if (nCompare < 0)
        {
            nLow = nMiddle + 1;
        }
        else
        {
            nHigh = nMiddle;
        }
    }
    EXOWARNING(FALSE, "CExoSound::ActivateSoundBank() SoundBank doesnt exist");
    return FALSE;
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
// PC 0x0066BB40
BOOL CExoSound::ActivateWaveBank(const CExoString& sBank, int bActivate)
{
    if (!IsAudioStarted())
    {
        return FALSE;
    }
    if (sBank.IsEmpty())
    {
        EXOWARNING(FALSE, "CExoSound::ActivateWaveBank() WaveBank doesnt exist");
        return FALSE;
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
    int nLow = 0;
    int nHigh = m_nNumWaveBanks;
    while (nHigh > nLow)
    {
        int nMiddle = (nLow + nHigh) >> 1;
        CWaveBank* pWaveBank = GetWaveBank(nMiddle);
        if (pWaveBank == NULL)
        {
            return FALSE;
        }
        int nCompare = _stricmp(pWaveBank->m_sName.CStr(), sBank.CStr());
        if (nCompare == 0)
        {
            return pWaveBank->Activate(bActivate, "", FALSE);
        }
        if (nCompare < 0)
        {
            nLow = nMiddle + 1;
        }
        else
        {
            nHigh = nMiddle;
        }
    }
    EXOWARNING(FALSE, "CExoSound::ActivateWaveBank() WaveBank doesnt exist");
    return FALSE;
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
// PC 0x00669A90
CSoundBank* CExoSound::GetSoundBank(unsigned int nSoundBank)
{
    if (!m_bAudioStarted)
    {
        return NULL;
    }
    EXOASSERTMSG(nSoundBank < m_nNumSoundBanks, "CExoSound::GetSoundBank() SoundBank index out of range");
    return &m_pSoundBanks[nSoundBank];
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
// PC 0x00669AE0
CWaveBank* CExoSound::GetWaveBank(unsigned int nWaveBank)
{
    if (!m_bAudioStarted)
    {
        return NULL;
    }
    EXOASSERTMSG(nWaveBank < m_nNumWaveBanks, "CExoSound::GetWaveBank() WaveBank index out of range");
    return &m_pWaveBanks[nWaveBank];
}

// PC 0x00669B30
void CExoSound::ActivateSlowMode(float fPitch, int bFade, int bMusic)
{
    if (IsAudioStarted())
    {
        m_bSlowModeFade = bFade;
        m_bSlowMode = TRUE;
        m_fSlowModeTargetPitch = fPitch;
        if (!m_bSlowModeStarting)
        {
            if (m_bSlowModeEnding)
            {
                unsigned long nCalendarDay;
                unsigned long nTimeOfDay;
                unsigned long nElapsedDays;
                unsigned long nElapsedTime;
                g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
                g_pAppBase->GetWorldTimer()->SubtractWorldTimes(nCalendarDay, nTimeOfDay, m_nSlowModeCalendarDay, m_nSlowModeTimeOfDay, &nElapsedDays, &nElapsedTime);
                m_nSlowModeCalendarDay = nCalendarDay;
                m_nSlowModeTimeOfDay = nTimeOfDay;
                if (nElapsedTime < m_nSlowModeTime)
                {
                    m_nSlowModeTime = SLOWMODE_CHANGE_TIME - (m_nSlowModeTime - nElapsedTime);
                }
            }
            else
            {
                g_pAppBase->GetWorldTimer()->GetWorldTime(&m_nSlowModeCalendarDay, &m_nSlowModeTimeOfDay);
                m_nSlowModeTime = SLOWMODE_CHANGE_TIME;
            }
            m_bSlowModeStarting = TRUE;
            m_bSlowModeEnding = FALSE;
            if (bFade)
            {
                if (bMusic)
                {
                    SetMusicState(MUSIC_STATE_FOCUS, FALSE, FALSE);
                }
                CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
                if (pPlayer != NULL)
                {
                    pPlayer->m_cSoundSource.PlayOneShotCue("vfx_fnf_enterfocus", 2);
                }
            }
        }
    }
}

// PC 0x0066BCD0
void CExoSound::DeactivateSlowMode(int bFade, int bMusic)
{
    if (IsAudioStarted() && m_bSlowMode)
    {
        m_bSlowMode = FALSE;
        if (!m_bSlowModeEnding)
        {
            if (m_bSlowModeStarting)
            {
                unsigned long nCalendarDay;
                unsigned long nTimeOfDay;
                unsigned long nElapsedDays;
                unsigned long nElapsedTime;
                g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
                g_pAppBase->GetWorldTimer()->SubtractWorldTimes(nCalendarDay, nTimeOfDay, m_nSlowModeCalendarDay, m_nSlowModeTimeOfDay, &nElapsedDays, &nElapsedTime);
                m_nSlowModeCalendarDay = nCalendarDay;
                m_nSlowModeTimeOfDay = nTimeOfDay;
                if (nElapsedTime < m_nSlowModeTime)
                {
                    m_nSlowModeTime = SLOWMODE_CHANGE_TIME - (m_nSlowModeTime - nElapsedTime);
                }
            }
            else
            {
                g_pAppBase->GetWorldTimer()->GetWorldTime(&m_nSlowModeCalendarDay, &m_nSlowModeTimeOfDay);
                m_nSlowModeTime = SLOWMODE_CHANGE_TIME;
            }
            m_bSlowModeStarting = FALSE;
            m_bSlowModeEnding = TRUE;
            if (bFade)
            {
                if (bMusic && m_nNormalMusicState == MUSIC_STATE_FOCUS && m_nNextMusicState == MUSIC_STATE_FOCUS)
                {
                    StartCombatMusic();
                }
                CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
                if (pPlayer != NULL)
                {
                    pPlayer->m_cSoundSource.PlayOneShotCue("vfx_fnf_exitfocus", 2);
                }
            }
        }
    }
}

// PC 0x00669DD0
void CExoSound::PauseAmbient_Combat()
{
    if (m_bAudioStarted)
    {
        m_bAmbientPaused = TRUE;
    }
}

// PC 0x00669DF0
void CExoSound::ResumeAmbient_Combat()
{
    if (m_bAudioStarted)
    {
        m_bAmbientPaused = FALSE;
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
//
//
// PC 0x0066BE70
void CExoSound::RemoveFromMutedLoopingList(CSoundSource* pSource)
{
    if (pSource->m_nVoice >= 0)
    {
        if (m_lMutedLoopingSources[pSource->m_nVoice] == pSource)
        {
            m_lMutedLoopingSources[pSource->m_nVoice] = NULL;
            pSource->m_nVoice = -1;
        }
        else
        {
            EXOWARNING(FALSE, "CExoSound::RemoveFromMutedLoopingList()  CSoundSource doesn't match position on muted list");
            pSource->m_nVoice = -1;
        }
    }
}

// PC 0x0066CA20
void CExoSound::Stop2DCue(CSoundCue* pCue, int bImmediate)
{
    if (pCue != NULL && pCue->m_pSoundBank != NULL && pCue->m_bPlaying && m_l2DSoundCues[pCue->m_nSourceIndex] == pCue)
    {
        _PCSoundCue* pPCCue = pCue->m_pCue;
        pCue->m_pSoundBank->StopCue(pPCCue);
        pCue->m_bPlaying = FALSE;
        if (bImmediate)
        {
            Remove2DSoundCue(pCue->m_nSourceIndex);
            pCue->Init();
        }
    }
}

// PC 0x00669E10
void CExoSound::LoadCutsceneLipList(const CExoString& sArea)
{
    CResStruct cTopLevel;
    CResStruct cArea;
    CResStruct cCutscene;
    CResStruct cLip;
    CResList cCutscenes;
    CResList cLips;
    CResList cAreas;
    CExoString sUnused;
    int bSuccess;
    CResGFF* pGFF = new CResGFF(RESTYPE_GFF, "GFF ", "cutscenelips");
    if (pGFF == NULL)
    {
        return;
    }
    if (!pGFF->m_bLoaded)
    {
        delete pGFF;
        return;
    }
    if (pGFF->GetTopLevelStruct(&cTopLevel))
    {
        if (!pGFF->GetList(&cAreas, &cTopLevel, "Areas"))
        {
            delete pGFF;
            return;
        }
        for (unsigned int i = 0; i < pGFF->GetListCount(&cAreas); i++)
        {
            if (!pGFF->GetListElement(&cArea, &cAreas, i))
            {
                break;
            }
            if (pGFF->ReadFieldCExoString(&cArea, "Name", bSuccess, "") == sArea)
            {
                if (!pGFF->GetList(&cCutscenes, &cArea, "Cutscenes"))
                {
                    delete pGFF;
                    return;
                }
                m_nNumCutsceneLipLists = pGFF->GetListCount(&cCutscenes);
                m_pCutsceneLipLists = new CCutsceneLipList[m_nNumCutsceneLipLists];
                if (m_pCutsceneLipLists == NULL)
                {
                    delete pGFF;
                    return;
                }
                for (unsigned int j = 0; j < m_nNumCutsceneLipLists; j++)
                {
                    if (!pGFF->GetListElement(&cCutscene, &cCutscenes, j))
                    {
                        delete pGFF;
                        return;
                    }
                    m_pCutsceneLipLists[j].m_sName = pGFF->ReadFieldCExoString(&cCutscene, "Name", bSuccess, "");
                    if (!pGFF->GetList(&cLips, &cCutscene, "Lips"))
                    {
                        delete pGFF;
                        return;
                    }
                    m_pCutsceneLipLists[j].m_nNumLips = pGFF->GetListCount(&cLips);
                    if (m_pCutsceneLipLists[j].m_nNumLips != 0)
                    {
                        m_pCutsceneLipLists[j].m_pLips = new CCutsceneLip[m_pCutsceneLipLists[j].m_nNumLips];
                        if (m_pCutsceneLipLists[j].m_pLips == NULL)
                        {
                            delete pGFF;
                            return;
                        }
                        for (unsigned int k = 0; k < pGFF->GetListCount(&cLips); k++)
                        {
                            if (!pGFF->GetListElement(&cLip, &cLips, k))
                            {
                                delete pGFF;
                                return;
                            }
                            m_pCutsceneLipLists[j].m_pLips[k].m_nStrRef = pGFF->ReadFieldDWORD(&cLip, "Lip", bSuccess, 0);
                            m_pCutsceneLipLists[j].m_pLips[k].m_nLanguage = pGFF->ReadFieldBYTE(&cLip, "Alien", bSuccess, 0) == 1;
                            m_pCutsceneLipLists[j].m_pLips[k].m_sSpeaker = pGFF->ReadFieldCExoString(&cLip, "Speaker Tag", bSuccess, "");
                            m_pCutsceneLipLists[j].m_pLips[k].m_fTime = pGFF->ReadFieldFLOAT(&cLip, "Time", bSuccess, 0.0f);
                        }
                    }
                }
            }
        }
    }
    delete pGFF;
}

// PC 0x0066A3E0
BOOL CExoSound::LoadLip(const CExoString& sLip, int nLanguage, CLIP** ppLip, CBIP** ppBip)
{
    CExoString sName(sLip);
    if (nLanguage == 0 && g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender())
    {
        if (!g_pExoResMan->Exists(sLip + "f", RESTYPE_BIP) && !g_pExoResMan->Exists(sLip + "f", RESTYPE_LIP))
        {
            if (!g_pExoResMan->Exists(sLip, RESTYPE_BIP) && !g_pExoResMan->Exists(sLip, RESTYPE_LIP))
            {
                return FALSE;
            }
        }
        else
        {
            sName = sLip + "f";
        }
    }
    else if (!g_pExoResMan->Exists(sName.CStr(), RESTYPE_BIP) && !g_pExoResMan->Exists(sName.CStr(), RESTYPE_LIP))
    {
        return FALSE;
    }

    *ppBip = new CBIP;
    if (*ppBip != NULL && (*ppBip)->LoadLip(sName))
    {
        return TRUE;
    }
    if (*ppBip == NULL)
    {
        delete *ppBip;
        *ppBip = NULL;
    }

    *ppLip = new CLIP;
    if (*ppLip != NULL)
    {
        if ((*ppLip)->LoadLip(sName))
        {
            return TRUE;
        }
        if (*ppLip != NULL)
        {
            delete *ppLip;
            *ppLip = NULL;
        }
    }
    return FALSE;
}

// PC 0x0066A7A0
void CExoSound::GetCutsceneLip(unsigned int nLip, CLIP** ppLip, CBIP** ppBip, CExoString* pSpeaker)
{
    *ppLip = NULL;
    *ppBip = NULL;
    if (m_pCutsceneLipList != NULL && nLip < m_pCutsceneLipList->m_nNumLips)
    {
        *ppLip = m_pCutsceneLipList->m_pLips[nLip].m_pLip;
        *ppBip = m_pCutsceneLipList->m_pLips[nLip].m_pBip;
        *pSpeaker = m_pCutsceneLipList->m_pLips[nLip].m_sSpeaker;
    }
}

// PC 0x0066D3F0
void CExoSound::PlayCutsceneAudio(const CExoString& sSoundCue)
{
    CExoString sLip;
    m_pCutsceneLipList = NULL;
    for (unsigned int i = 0; i < m_nNumCutsceneLipLists; i++)
    {
        if (m_pCutsceneLipList != NULL)
        {
            break;
        }
        if (m_pCutsceneLipLists[i].m_sName == sSoundCue)
        {
            for (unsigned int j = 0; j < m_pCutsceneLipLists[i].m_nNumLips; j++)
            {
                CCutsceneLip* pLip = &m_pCutsceneLipLists[i].m_pLips[j];
                if (pLip != NULL)
                {
                    CExoString sStrRef(pLip->m_nStrRef);
                    while (strlen(sStrRef.CStr()) < LIP_NAME_LENGTH)
                    {
                        sStrRef = CExoString("0") + sStrRef;
                    }
                    LoadLip(sStrRef, pLip->m_nLanguage, &pLip->m_pLip, &pLip->m_pBip);
                }
            }
            m_pCutsceneLipList = &m_pCutsceneLipLists[i];
        }
    }
    m_cCutsceneCue.Stop(TRUE);
    Play2DCue(&m_cCutsceneCue, sSoundCue, -1, FALSE, TRUE);
}

// PC 0x00668C10
CSoundCueBank::~CSoundCueBank()
{
    if (m_nNumVariations != 0)
    {
        if (m_pVariations != NULL)
        {
            delete[] m_pVariations;
            m_pVariations = NULL;
        }
        m_nNumVariations = 0;
    }
    if (m_nNumTransitions != 0)
    {
        if (m_pTransitions != NULL)
        {
            delete[] (char*)m_pTransitions;
            m_pTransitions = NULL;
        }
        m_nNumTransitions = 0;
    }
}

void SoundLog(const char* szFormat, ...)
{
}

#include "exosound.h"
#include "../CommonInclude/exoresman.h"
#include "../CommonInclude/exo2da.h"
#include "../CommonInclude/lip.h"
#include "../Warriors/cappbase.h"
#include "../Warriors/ccampaign.h"
#include "../Warriors/cplayercreature.h"
#include "../Warriors/cgameobject_soundsource.h"
#include "../Warriors/worldtimer.h"
#include "carea.h"
#include "../Warriors/cresarea.h"
#include "../Warriors/cbehaviourcamera.h"
#include "../minigame/cminigame.h"
#include "../Aurora/aurcamera.h"
#include "../Warriors/cgameoptions.h"
#include "../CommonInclude/Lti/RenderSystem.h"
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
#define SLOWMODE_CHANGE_RATE        0.002

// The status bits of a sound that plays
#define SOUND_STATUS_PLAYING        0x1100

// How many updates the sound waits when the window is active again, and until when its volumes are set anew
#define WINDOW_RESUME_UPDATES       10
#define WINDOW_JITTER_UPDATES       20

// The listener stands at the head of the player
#define LISTENER_HEIGHT             1.8f
const float MINIGAME_LISTENER_DISTANCE = 30.0f;

// The times of the update, in milliseconds
#define SOUND_UNUSED_TIME           10000
#define SOUND_DELAY_UPDATE_TIME     1000
#define OBSTRUCTION_MAX_TIME        1000

// No object
#ifndef OBJECT_INVALID
#define OBJECT_INVALID              0xFFFFFFFF
#endif

// What the debug heap leaves in a block that was freed
#define FREED_MEMORY                0xFEEEFEEE

// Says which line of LoadSoundCueList did not get what it needs
#define LOG_CUE_LIST_FAIL()          RenderSystem::Log("LoadSoundCueList FAIL: Line:%i\n", __LINE__)

// The number of digits in the name of the lip data
#define LIP_NAME_LENGTH             6

// The window of the game and whether it is active
extern HWND g_hWnd;
extern int WindowActive;

// Starts the sound output
void SOUNDAPI_Init(HWND hWindow, bool bPriority);

// How long the window has been active again
int WindowPaused = 0;

// Set while a transition of the music is prepared
static bool bSettingUpTransition = false;

// Set while the cues that were interrupted are played again
bool bPlayingWaitSounds = false;

bool NoSoundFlag = false;
bool FreeSomeSounds = false;

// Set while the player talks
BOOL g_bInConversation = FALSE;

CRITICAL_SECTION ExoSoundCriticalSection;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// Whether a cue has a sound that plays; the cue may be NULL
static BOOL HasNotification(const _PCSoundCue* pCue)
{
    return pCue != NULL && pCue->m_nNotification != SOUND_INVALID;
}

void SoundLog(const char* szFormat, ...)
{
}

bool EnvironmentalFXEnabled = true;
// PC 0x0066C0B0
CExoSound::CExoSound()
{
    m_bAudioStarted = FALSE;
    m_fListenerVolume = 1.0f;
    m_fMusicVolume = 1.0f;
    m_fSliderVolume = 1.0f;
    m_bRestartCues = true;
    m_lInterruptedCues.SetSize(0);
    m_lDelayedCues.SetSize(0);
    m_lStreamedCues.SetSize(0);
    m_lStreamedCueBanks.SetSize(0);
    m_lOneShotSources.SetSize(0);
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
    m_bHeadphones = 0;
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
    m_fObstructionStrength = 0.1f;
    m_fOcclusionStrength = 0.1f;
    m_fExclusionStrength = 0.1f;
    m_nObstructionVolume = -1000;
    m_fObstructionLFRatio = 0.3f;
    m_nObstructionTime = 0;
    m_nObstructionVoice = 0;
    m_nObstructionStep = -1500;
    m_nNextEnvironment = 0;
    m_nEnvironmentTime = 0;
    m_hUpdateThread = -1;
    m_bUpdateThreadStopped = TRUE;
    m_bHoldPaused = FALSE;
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
        NoSoundFlag = true;
        SOUNDAPI_SetNoSound(TRUE);
    }
    SOUNDAPI_Init(g_hWnd, true);
    SetListenerVolume(0.9f);
    m_nLastDelayUpdate = 0;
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

// Dead code: not in the PC executable
CExoSound::~CExoSound()
{
    DeactivateUpdateThread();
    g_pExoSound->SetMusicState(0, FALSE, TRUE);
    SOUNDAPI_StopAll();
    m_nMusicPauseCount = 1;

    int i;
    unsigned int j;
    int nNumSources = m_lOneShotSources.GetSize();
    for (i = 0; i < nNumSources; i++)
    {
        if (m_lOneShotSources[i] != NULL)
        {
            delete m_lOneShotSources[i];
            m_lOneShotSources[i] = NULL;
        }
    }
    m_lOneShotSources.SetSize(0);

    for (i = 0; i < SOUND_NUM_VOICES; i++)
    {
        if (m_aVoices[i].m_pSoundSource != NULL)
        {
            m_aVoices[i].m_pSoundSource->m_pSoundCue = NULL;
            m_aVoices[i].m_pSoundSource = NULL;
        }
    }

    for (i = 0; i < m_lStreamedCues.GetSize(); i++)
    {
        if (m_lStreamedCues[i] != NULL)
        {
            m_lStreamedCueBanks[i]->StopCue(m_lStreamedCues[i]);
        }
        m_lStreamedCues[i] = NULL;
    }
    m_lStreamedCues.SetSize(0);
    m_lStreamedCueBanks.SetSize(0);

    if (m_pSoundBanks != NULL)
    {
        for (j = 0; j < m_nNumSoundBanks; j++)
            m_pSoundBanks[j].ShutDown();
    }
    if (m_pWaveBanks != NULL)
    {
        for (j = 0; j < m_nNumWaveBanks; j++)
            m_pWaveBanks[j].ShutDown();
    }

    for (i = 0; i < m_lMutedLoopingSources.GetSize(); i++)
    {
        delete m_lMutedLoopingSources[i];
        m_lMutedLoopingSources[i] = NULL;
    }
    m_lMutedLoopingSources.SetSize(0);
    for (i = 0; i < m_lSoundSets.GetSize(); i++)
    {
        delete m_lSoundSets[i];
        m_lSoundSets[i] = NULL;
    }
    m_lSoundSets.SetSize(0);
    for (i = 0; i < m_lVOSoundBanks.GetSize(); i++)
    {
        delete m_lVOSoundBanks[i];
        m_lVOSoundBanks[i] = NULL;
    }
    m_lVOSoundBanks.SetSize(0);
    for (i = 0; i < m_lDelayedCues.GetSize(); i++)
    {
        delete m_lDelayedCues[i];
        m_lDelayedCues[i] = NULL;
    }
    m_lDelayedCues.SetSize(0);
    for (i = 0; i < m_lInterruptedCues.GetSize(); i++)
    {
        delete m_lInterruptedCues[i];
        m_lInterruptedCues[i] = NULL;
    }
    m_lInterruptedCues.SetSize(0);

    if (m_pBlankWaveBank != NULL)
    {
        delete m_pBlankWaveBank;
        m_pBlankWaveBank = NULL;
    }
    if (m_pSoundBanks != NULL)
    {
        delete[] m_pSoundBanks;
        m_pSoundBanks = NULL;
    }
    if (m_pWaveBanks != NULL)
    {
        delete[] m_pWaveBanks;
        m_pWaveBanks = NULL;
    }
    if (m_pSoundCues != NULL)
    {
        delete[] m_pSoundCues;
        m_pSoundCues = NULL;
    }
    if (m_pEnvironments != NULL)
    {
        delete[] m_pEnvironments;
        m_pEnvironments = NULL;
    }
    if (m_pCutsceneLipLists != NULL)
    {
        delete[] m_pCutsceneLipLists->m_pLips;
        delete[] m_pCutsceneLipLists;
        m_pCutsceneLipLists = NULL;
    }
    memset(m_aVoices, 0, sizeof(m_aVoices));
    SOUNDAPI_Shutdown();
    m_bAudioStarted = FALSE;
}

// PC 0x0066C7B0
void CExoSound::StartAudio()
{
    bool bRestartCues = m_bRestartCues;
    SetMusicVolume(g_pAppBase->GetGameOptions()->m_nMusicVolume * 0.01f);
    if (WindowActive)
    {
        m_bRestartCues = false;
        if (bRestartCues)
        {
            int nNumCues = g_pExoSound->m_lInterruptedCues.GetSize();
            int i;
            bPlayingWaitSounds = true;
            for (i = 0; i < nNumCues; i++)
            {
                _PCSoundWait* pInterrupted = g_pExoSound->m_lInterruptedCues[i];
                if (pInterrupted != NULL)
                {
                    unsigned long nResult = 0;
                    _PCSoundCue* pCue = pInterrupted->m_pCue;
                    if (pCue != NULL)
                    {
                        pCue->m_pCueData->m_sName.CStr();
                        if (pInterrupted->m_pSoundBank->PlayCue(pInterrupted->m_pSource, pCue->m_pCueData->m_nCue, &pCue, FALSE, FALSE, nResult) && !pCue->m_pCueData->m_bLooping)
                        {
                            SOUNDAPI_SetNotification(pCue->m_nNotification, SOUND_NOTIFY_STOPPED, pCue, pInterrupted->m_pSoundBank);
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
            m_lInterruptedCues.SetSize(0);
        }
    }
}

// PC 0x0066D600
void CExoSound::PartialShutdown()
{
    g_pExoSound->SetMusicState(0, FALSE, TRUE);
    SOUNDAPI_StopAll();
    m_nMusicPauseCount = 1;
    DeactivateUpdateThread();

    int i;
    unsigned int j;
    int nNumSources = m_lOneShotSources.GetSize();
    for (i = 0; i < nNumSources; i++)
    {
        if (m_lOneShotSources[i] != NULL)
        {
            delete m_lOneShotSources[i];
            m_lOneShotSources[i] = NULL;
        }
    }
    m_lOneShotSources.SetSize(0);

    for (i = 0; i < SOUND_NUM_VOICES; i++)
    {
        if (m_aVoices[i].m_pSoundSource != NULL)
        {
            m_aVoices[i].m_pSoundSource->m_pSoundCue = NULL;
            m_aVoices[i].m_pSoundSource = NULL;
        }
    }

    unsigned int nNumCues = m_lStreamedCues.GetSize();
    for (j = 0; j < nNumCues; j++)
    {
        if (m_lStreamedCues[j] != NULL)
        {
            CSoundBank* pSoundBank = m_lStreamedCueBanks[j];
            _PCSoundCue* pCue = m_lStreamedCues[j];
            pSoundBank->StopCue(pCue);
        }
        m_lStreamedCues[j] = NULL;
    }
    m_lStreamedCues.SetSize(0);
    m_lStreamedCueBanks.SetSize(0);

    if (m_pSoundBanks != NULL)
    {
        for (j = 0; j < m_nNumSoundBanks; j++)
            m_pSoundBanks[j].ShutDown();
    }
    if (m_pWaveBanks != NULL)
    {
        for (j = 0; j < m_nNumWaveBanks; j++)
            m_pWaveBanks[j].ShutDown();
    }

    for (i = 0; i < m_lMutedLoopingSources.GetSize(); i++)
    {
        delete m_lMutedLoopingSources[i];
        m_lMutedLoopingSources[i] = NULL;
    }
    m_lMutedLoopingSources.SetSize(0);
    for (i = 0; i < m_lSoundSets.GetSize(); i++)
    {
        delete m_lSoundSets[i];
        m_lSoundSets[i] = NULL;
    }
    m_lSoundSets.SetSize(0);
    for (i = 0; i < m_lVOSoundBanks.GetSize(); i++)
    {
        delete m_lVOSoundBanks[i];
        m_lVOSoundBanks[i] = NULL;
    }
    m_lVOSoundBanks.SetSize(0);
    for (i = 0; i < m_lDelayedCues.GetSize(); i++)
    {
        delete m_lDelayedCues[i];
        m_lDelayedCues[i] = NULL;
    }
    m_lDelayedCues.SetSize(0);
    for (i = 0; i < m_lInterruptedCues.GetSize(); i++)
    {
        delete m_lInterruptedCues[i];
        m_lInterruptedCues[i] = NULL;
    }
    m_lInterruptedCues.SetSize(0);

    if (m_pBlankWaveBank != NULL)
    {
        delete m_pBlankWaveBank;
        m_pBlankWaveBank = NULL;
    }
    if (m_pSoundBanks != NULL)
    {
        delete[] m_pSoundBanks;
        m_pSoundBanks = NULL;
    }
    if (m_pWaveBanks != NULL)
    {
        delete[] m_pWaveBanks;
        m_pWaveBanks = NULL;
    }
    if (m_pSoundCues != NULL)
    {
        delete[] m_pSoundCues;
        m_pSoundCues = NULL;
    }
    SOUNDAPI_Shutdown();

    m_nNumSoundCues = 0;
    m_nNumSoundBanks = 0;
    m_nNumWaveBanks = 0;
    m_nMusicVariation = 0;
    m_nLastDelayUpdate = 0;
    m_bRestartCues = true;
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
    m_nNormalMusicState = 0;
    m_nNextMusicState = 0;
    m_nMusicState = 0;
    m_nCombatMusicState = MUSIC_STATE_COMBAT;
    m_nAreaEnvironment = -1;
    m_bDisableMusicStateChanges = FALSE;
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
    m_bHoldPaused = FALSE;
    m_nSlowModeTime = SLOWMODE_CHANGE_TIME;
    m_fSlowModePitch = 0.0f;
    m_fObstructionStrength = 0.1f;
    m_fOcclusionStrength = 0.1f;
    m_fExclusionStrength = 0.1f;
    m_nObstructionVolume = -1000;
    m_fObstructionLFRatio = 0.3f;
    m_nObstructionTime = 0;
    m_nObstructionVoice = 0;
    m_nObstructionStep = -1500;
    m_nNextEnvironment = 0;
    m_nEnvironmentTime = 0;
    m_nMusicVariation = -1;
    LoadSoundCueList();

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
    ActivateUpdateThread();
}

// PC 0x00439080
void CExoSound::ActivateUpdateThread()
{
    m_bUpdateThreadStopped = FALSE;
}

// PC 0x0066E0C0
void CExoSound::InitMusic(BOOL bMiniGame)
{
    bool bTransition = false;
    if (!m_bAudioStarted)
        return;
    bool bSetVolume = false;
    bool bRestartCues = m_bRestartCues;
    SetMusicVolume(g_pAppBase->GetGameOptions()->GetMusicVolume() * 0.01f);
    m_bRestartCues = false;
    if (bMiniGame)
    {
        _PCSoundCue* pCue = m_cMusicCue.m_pCue;
        if (pCue != NULL)
        {
            unsigned long nSound = pCue->m_nNotification;
            if (HasNotification(m_cMusicCue.m_pCue))
            {
                SOUNDAPI_Stop(nSound);
                BOOL bLoaded = m_cMusicCue.m_pSoundBank != NULL && m_cMusicCue.m_pSoundBank->m_pData != NULL && m_cMusicCue.m_pSoundBank->m_pData->m_pWaveBankData != NULL;
                if (bLoaded)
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
        SetMusicVariation(0);
        Play2DCue(&m_cMusicCue, "mg_music", SOUND_CUE_DEFAULT_FLAGS, TRUE, FALSE);
        bSetVolume = true;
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
            bSetVolume = true;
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
                    _PCSoundCue* pCue = m_cMusicCue.m_pCue;
                    pCue->m_nNotification = SOUND_INVALID;
                    m_bFadeOut = true;
                }
            }
            else
            {
                _PCSoundCue* pCue = m_cMusicCue.m_pCue;
                if (HasNotification(pCue))
                {
                    SOUNDAPI_Stop(pCue->m_nNotification);
                    BOOL bLoaded = m_cMusicCue.m_pSoundBank != NULL && m_cMusicCue.m_pSoundBank->m_pData != NULL && m_cMusicCue.m_pSoundBank->m_pData->m_pWaveBankData != NULL;
                    if (bLoaded)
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
                Play2DCue(&m_cMusicCue, "music", SOUND_CUE_DEFAULT_FLAGS, TRUE, FALSE);
                SetMusicVariation(m_pMusicTransition->m_nToVariation);
                _PCSoundCue* pCue = m_cMusicCue.m_pCue;
                if (pCue->m_nNotification != SOUND_INVALID)
                {
                    m_nTransitionSound = pCue->m_nNotification;
                    SOUNDAPI_SetNotification(m_cMusicCue.m_pCue->m_nNotification, SOUND_NOTIFY_STOPPED, pCue, &m_pSoundBanks[SOUND_BANK_MUSIC]);
                }
            }
            else
            {
                if (pMusic->m_pCueData != NULL && pMusic->m_pCueData->m_pVariations[0].m_pProperties->m_nLoopCount == SOUND_LOOP_FOREVER)
                    pMusic->m_pCueData->m_bLooping = TRUE;
                SetMusicVariation(0);
                Play2DCue(&m_cMusicCue, "music", SOUND_CUE_DEFAULT_FLAGS, TRUE, FALSE);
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
                bSetVolume = true;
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
            int nNumCues = g_pExoSound->m_lInterruptedCues.GetSize();
            int i;
            bPlayingWaitSounds = true;
            for (i = 0; i < nNumCues; i++)
            {
                _PCSoundWait* pInterrupted = g_pExoSound->m_lInterruptedCues[i];
                if (pInterrupted != NULL)
                {
                    unsigned long nResult = 0;
                    _PCSoundCue* pCue = pInterrupted->m_pCue;
                    if (pCue != NULL)
                    {
                        pCue->m_pCueData->m_sName.CStr();
                        if (pInterrupted->m_pSoundBank->PlayCue(pInterrupted->m_pSource, pCue->m_pCueData->m_nCue, &pCue, FALSE, FALSE, nResult) && !pCue->m_pCueData->m_bLooping)
                        {
                            SOUNDAPI_SetNotification(pCue->m_nNotification, SOUND_NOTIFY_STOPPED, pCue, pInterrupted->m_pSoundBank);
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
            m_lInterruptedCues.SetSize(0);
        }
    }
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

// PC 0x00669280
void CExoSound::SetMusicState(unsigned short nState, BOOL bImmediate, BOOL bForce)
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
    bool bCombatMusicPlaying = m_nNormalMusicState == m_nCombatMusicState && !m_bForceMusicState;
    if (bCombatMusicPlaying)
    {
        SetMusicState(m_nCombatMusicState, FALSE, FALSE);
    }
    m_nCombatMusicState = nState;
}

// PC 0x0066F8C0
void CExoSound::StopCombatMusic(BOOL bVictory)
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

// PC 0x0066A950
BOOL CExoSound::LoadSoundCueList()
{
    int nCue;
    char szSeparator[2] = { ',', 0 };
    char szLineEnd[2] = { '\r', 0 };
    CExoString sLine;

    CExoFile* pFile = new CExoFile("SOUND:cuesheet", RESTYPE_TXT, CExoFile::ACCESSMODE_READ, FALSE, FALSE);
    if (pFile == NULL) { LOG_CUE_LIST_FAIL(); return FALSE; }
    if (!pFile->FileOpened()) { LOG_CUE_LIST_FAIL(); delete pFile; return FALSE; }

    unsigned int nSize = pFile->GetSize();
    if (nSize == 0) { LOG_CUE_LIST_FAIL(); delete pFile; return FALSE; }

    // The whole text is read at once
    char* szText = new char[nSize];
    if (szText == NULL) { LOG_CUE_LIST_FAIL(); delete pFile; return FALSE; }


    if (pFile->Read(szText, 1, nSize) != nSize) { LOG_CUE_LIST_FAIL(); delete pFile; delete[] szText; return FALSE; }

    // The first line has the number of the banks
    char* szNumber = strtok(szText, szLineEnd);
    if (szNumber == NULL) { LOG_CUE_LIST_FAIL(); delete pFile; delete[] szText; return FALSE; }
    m_nNumSoundBanks = atoi(szNumber);
    if (m_nNumSoundBanks == 0) { LOG_CUE_LIST_FAIL(); delete pFile; delete[] szText; return FALSE; }

    // Each sound bank has its wave bank
    m_nNumWaveBanks = m_nNumSoundBanks;
    m_pWaveBanks = new CWaveBank[m_nNumWaveBanks];
    if (m_pWaveBanks == NULL) { LOG_CUE_LIST_FAIL(); delete pFile; delete[] szText; return FALSE; }




    m_pSoundBanks = new CSoundBank[m_nNumSoundBanks];
    if (m_pSoundBanks == NULL) { LOG_CUE_LIST_FAIL(); delete pFile; delete[] szText; return FALSE; }
    BOOL bSuccess = TRUE;
    // The names of the banks, one on each line
    unsigned int nBank;
    for (nBank = 0; bSuccess && nBank < m_nNumSoundBanks; nBank++)
    {
        char* szBank = strtok(NULL, szLineEnd) + 1;
        if (szBank == NULL) { LOG_CUE_LIST_FAIL(); delete pFile; delete[] szText; return FALSE; }

        m_pSoundBanks[nBank].SetName(CExoString(szBank));
        m_pWaveBanks[nBank].SetName(CExoString(szBank));

        // The sound bank plays the waves of its wave bank
        CSoundBankData* pData = m_pSoundBanks[nBank].GetData();
        pData->m_pWaveBankData = m_pWaveBanks[nBank].GetData();
        m_pSoundBanks[nBank].m_nIndex = nBank;
    }









    // The number of the cues
    szNumber = strtok(NULL, szLineEnd) + 1;
    if (szNumber == NULL) { LOG_CUE_LIST_FAIL(); delete pFile; delete[] szText; return FALSE; }
    m_nNumSoundCues = atoi(szNumber);
    if (m_nNumSoundCues == 0) { LOG_CUE_LIST_FAIL(); delete pFile; delete[] szText; return FALSE; }





    nCue = 0;
    m_pSoundCues = new CSoundCueBank[m_nNumSoundCues];
    if (m_pSoundCues == NULL) { LOG_CUE_LIST_FAIL(); delete pFile; delete[] szText; return FALSE; }
    memset(m_pSoundCues, 0, m_nNumSoundCues * sizeof(CSoundCueBank));

    // One cue on each line: its bank, its name and its index in the bank
    char* szCueBank = strtok(NULL, szSeparator);






    while (szCueBank != NULL && nCue < m_nNumSoundCues)
    {
        // The line feed is left of the line before
        szCueBank++;
        atoi(szCueBank);




        char* szCueName = strtok(NULL, szSeparator);
        if (szCueName == NULL) { LOG_CUE_LIST_FAIL(); delete pFile; delete[] szText; return FALSE; }

        char* szCueIndex = strtok(NULL, szLineEnd);
        if (szCueIndex == NULL) { LOG_CUE_LIST_FAIL(); delete pFile; delete[] szText; return FALSE; }
        m_pSoundCues[nCue].m_sName = szCueName;
        m_pSoundCues[nCue].m_nSoundBank = atoi(szCueBank);
        m_pSoundCues[nCue].m_nCue = atoi(szCueIndex);
        m_pSoundCues[nCue].m_fMaxDistance = 0.0f;
        m_pSoundCues[nCue].m_bLooping = FALSE;
        m_pSoundCues[nCue].m_nVariation = -1;
        m_pSoundCues[nCue].m_nLastVariation = 0;
        m_pSoundBanks[m_pSoundCues[nCue].m_nSoundBank].AddCue(&m_pSoundCues[nCue]);

        nCue++;
        if (nCue < m_nNumSoundCues)
            szCueBank = strtok(NULL, szSeparator);
    }

    delete pFile;
    delete[] szText;
    return TRUE;
}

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

// PC 0x0066F940
void CExoSound::Update(CAurCamera* pCamera, BOOL bPaused)
{
    static unsigned int counter = 0;
    counter++;

    // The sound stops while the window is not active and starts again some updates later
    if (!WindowActive)
    {
        if (m_nPauseCount == 0)
        {
            Pause(TRUE);
            WindowPaused = 1;
        }
    }
    else if (WindowPaused != 0)
    {
        if (WindowPaused < WINDOW_RESUME_UPDATES)
        {
            WindowPaused++;
            if (WindowPaused == WINDOW_RESUME_UPDATES)
            {
                if (m_nPauseCount != 0)
                    Resume();
                if (m_bRestartCues)
                    StartAudio();
                WindowPaused = WINDOW_RESUME_UPDATES;
            }
            else
            {
                SOUNDAPI_JitterVolumes();
            }
        }
        else
        {
            WindowPaused++;
            SOUNDAPI_JitterVolumes();
            if (WindowPaused == WINDOW_JITTER_UPDATES)
                WindowPaused = 0;
        }
    }

    BOOL bInConversation = FALSE;
    if (!m_bAudioStarted)
        return;

    m_cSoundLimiter.Update();
    if (m_nMusicPauseCount == 0 && m_nNextMusicState != m_nNormalMusicState)
    {
        m_nNormalMusicState = m_nNextMusicState;
        if (m_nNextMusicState == 0 || m_fMusicVolume >= 0.0f)
        {
            SetInteractiveAudioVariable(0, m_nNextMusicState);
        }
    }

    if (pCamera != NULL)
    {
        Quaternion qOrientation;
        qOrientation = pCamera->GetOrientation();
        Vector vFront;
        vFront = qOrientation.zdir();
        vFront.m_fX *= -1.0f;
        vFront.m_fY *= -1.0f;
        vFront.m_fZ *= -1.0f;
        Vector vUp;
        vUp = qOrientation.ydir();
        SetListenerOrientation(vFront, -vUp);

        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL)
        {
            Vector vListener(0.0f, 0.0f, 0.0f);
            Vector vPlayer = pPlayer->m_cPositional.GetPosition();
            vListener = pCamera->GetPosition();
            vPlayer.m_fZ += LISTENER_HEIGHT;
            unsigned long oidConversation = pPlayer->GetConversationOwner();
            bInConversation = oidConversation != OBJECT_INVALID;
            g_bInConversation = bInConversation;
            if (pCamera->GetBehavior(-1) != NULL && pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_CUTSCENE_CAMERA && !bInConversation)
            {
                vListener -= pCamera->GetOrientation().zdir() * m_fMicDistance;
            }
            else
            {
                vPlayer.m_fZ += LISTENER_HEIGHT;
                vListener = (vListener - vPlayer) / 2.0f + vPlayer;
            }
            SetListenerPosition(vListener);

            CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
            int nEnvironment = 0;
            if (pArea != NULL && pArea->m_nRoom != -1)
            {
                for (unsigned int i = 0; nEnvironment == 0 && i < pArea->GetNumberEnvironmentTriggerss(); i++)
                {
                    CSoundEnvironmentTrigger* pTrigger = pArea->GetSoundEnvironmentTriggers(i);
                    if (pTrigger->m_cGeometry.InTrigger(vPlayer))
                        nEnvironment = pTrigger->m_nIndex;
                }
                if (nEnvironment != m_nAreaEnvironment)
                {
                    m_nAreaEnvironment = nEnvironment;
                    pArea->ChangeSoundEnvironment(nEnvironment);
                }
            }
        }
        else if (g_pAppBase->GetCampaign()->m_pMiniGame != NULL)
        {
            CMiniGame* pMiniGame = g_pAppBase->GetCampaign()->m_pMiniGame;
            CMGMosquitoShip* pShip = pMiniGame->m_pPlayerShips;
            if (pShip != NULL)
            {
                Vector vShip = pShip->GetPosition();
                Vector vDirection = pCamera->GetPosition() - vShip;
                vDirection.Normalize();
                SetListenerPosition(vShip + vDirection * MINIGAME_LISTENER_DISTANCE);
            }
        }
    }

    DoXACTWork();
    if (m_nPauseCount == 0 && counter % 60 == 0)
    {
        unsigned long nTime = GetTickCount();
        int nNumCues = m_lStreamedCues.GetSize();
        for (int i = 0; i < nNumCues; i++)
        {
            CSoundBank* pSoundBank = m_lStreamedCueBanks[i];
            _PCSoundCue* pCue = m_lStreamedCues[i];
            if (pCue->m_pWave != NULL)
            {
                if (pCue->m_pWave->m_nSound == SOUND_INVALID)
                {
                    pSoundBank->StopCue(pCue);
                    m_lStreamedCues.DelIndex(i);
                    m_lStreamedCueBanks.DelIndex(i);
                    i--;
                    nNumCues--;
                }
                else if (pCue->m_pWave->m_nLastUsed + SOUND_UNUSED_TIME < nTime && !(SOUNDAPI_GetStatus(pCue->m_pWave->m_nSound) & SOUND_STATUS_PLAYING))
                {
                    pSoundBank->StopCue(pCue);
                    m_lStreamedCues.DelIndex(i);
                    m_lStreamedCueBanks.DelIndex(i);
                    i--;
                    nNumCues--;
                }
            }
        }

        nNumCues = m_lOneShotSources.GetSize();
        for (int j = 0; j < nNumCues; j++)
        {
            CSoundSource* pSource = m_lOneShotSources[j];
            if (pSource != NULL && pSource->m_pSoundCue != NULL)
            {
                if (pSource->m_pSoundCue->m_pCue != NULL && pSource->m_pSoundCue->m_pCue->m_nNotification != SOUND_INVALID)
                {
                    if (!(SOUNDAPI_GetStatus(pSource->m_pSoundCue->m_pCue->m_nNotification) & SOUND_STATUS_PLAYING))
                    {
                        pSource->ClearVoice(TRUE);
                        if (m_lOneShotSources.Contains(pSource))
                            m_lOneShotSources.Remove(pSource);
                        delete pSource;
                        break;
                    }
                }
                else
                {
                    pSource->ClearVoice(TRUE);
                    if (m_lOneShotSources.Contains(pSource))
                        m_lOneShotSources.Remove(pSource);
                    delete pSource;
                    break;
                }
            }
        }
    }

    // The sounds that fade out take two steps in each update
    int nNumFades = m_lSoundFades.GetSize();
    int i;
    for (i = 0; i < nNumFades; i++)
    {
        _PCWaveSlowStop* pFade = m_lSoundFades[i];
        if (pFade->m_nSteps > 1)
        {
            pFade->m_nSteps--;
            float fVolume = 1.0f - 1.0f / pFade->m_nSteps;
            int nVolume = SOUND_VOLUME_MUTE - (int)(fVolume * (1.0f - pFade->m_nVolume / (float)SOUND_VOLUME_MUTE) * SOUND_VOLUME_MUTE);
            SOUNDAPI_SetParam(pFade->m_nNotification, SOUND_PARAM_VOLUME, nVolume);
        }
        else
        {
            SOUNDAPI_SetParam(pFade->m_nNotification, SOUND_PARAM_VOLUME, SOUND_VOLUME_MUTE);
            SOUNDAPI_Stop(pFade->m_nNotification);
            SOUNDAPI_Unload(pFade->m_nNotification);
            m_lSoundFades.DelIndex(i);
            nNumFades--;
        }
    }
    nNumFades = m_lSoundFades.GetSize();
    for (i = 0; i < nNumFades; i++)
    {
        _PCWaveSlowStop* pFade = m_lSoundFades[i];
        if (pFade->m_nSteps > 1)
        {
            pFade->m_nSteps--;
            float fVolume = 1.0f - 1.0f / pFade->m_nSteps;
            int nVolume = SOUND_VOLUME_MUTE - (int)(fVolume * (1.0f - pFade->m_nVolume / (float)SOUND_VOLUME_MUTE) * SOUND_VOLUME_MUTE);
            SOUNDAPI_SetParam(pFade->m_nNotification, SOUND_PARAM_VOLUME, nVolume);
        }
        else
        {
            SOUNDAPI_SetParam(pFade->m_nNotification, SOUND_PARAM_VOLUME, SOUND_VOLUME_MUTE);
            SOUNDAPI_Stop(pFade->m_nNotification);
            SOUNDAPI_Unload(pFade->m_nNotification);
            m_lSoundFades.DelIndex(i);
            nNumFades--;
        }
    }
    if (m_bSlowModeStarting || m_bSlowModeEnding)
    {
        unsigned long nCalendarDay;
        unsigned long nTimeOfDay;
        unsigned long nElapsedDays;
        unsigned long nElapsedTime;
        g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
        g_pAppBase->GetWorldTimer()->SubtractWorldTimes(nCalendarDay, nTimeOfDay, m_nSlowModeCalendarDay, m_nSlowModeTimeOfDay, &nElapsedDays, &nElapsedTime);
        m_nSlowModeCalendarDay = nCalendarDay;
        m_nSlowModeTimeOfDay = nTimeOfDay;
        if (nElapsedTime > m_nSlowModeTime)
            m_nSlowModeTime = 0;
        else
            m_nSlowModeTime -= nElapsedTime;
        if (m_nSlowModeTime == 0)
        {
            if (m_bSlowModeStarting)
            {
                m_fSlowModePitch = 1.0f;
                m_bSlowModeStarting = FALSE;
            }
            else
            {
                m_fSlowModePitch = 0.0f;
                m_bSlowModeEnding = FALSE;
            }
        }
        else
        {
            double dPitch = m_nSlowModeTime * SLOWMODE_CHANGE_RATE;
            if (m_bSlowModeStarting)
                m_fSlowModePitch = 1.0 - dPitch;
            else
                m_fSlowModePitch = dPitch;
        }
        m_fSlowModePitch = m_fSlowModeTargetPitch * m_fSlowModePitch;

        for (int i = 0; i < SOUND_NUM_VOICES; i++)
        {
            CSoundSource* pSource = m_aVoices[i].m_pSoundSource;
            if (pSource != NULL)
                pSource->SlowModePitchShift();
        }
        for (int j = 0; j < m_l2DSoundCues.GetSize(); j++)
        {
            CSoundCue* pCue = m_l2DSoundCues[j];
            if (pCue != NULL)
                SetParameter(pCue, "Pitch", m_fSlowModePitch, 0);
        }
    }

    if (m_nPauseCount == 0)
    {
        unsigned int nVoice = m_nObstructionVoice;
        m_nObstructionTime = 0;
        for (int i = 0; i < SOUND_NUM_VOICES; i++)
        {
            if (nVoice >= SOUND_NUM_VOICES)
                nVoice = 0;
            CSoundSource* pSource = m_aVoices[nVoice].m_pSoundSource;
            if (pSource != NULL)
            {
                BOOL bWithinRange = pSource->GetWithinRangeOfListener();
                if (bWithinRange)
                {
                    if (m_nObstructionTime < OBSTRUCTION_MAX_TIME)
                    {
                        unsigned __int64 nStart = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
                        pSource->CalculateObstruction(bInConversation);
                        m_nObstructionTime += (unsigned int)(g_pExoBase->GetExoTimers()->GetHighResolutionTimer() - nStart);
                        if (m_nObstructionTime >= OBSTRUCTION_MAX_TIME)
                            m_nObstructionVoice = nVoice + 1;
                    }
                }
                if (bWithinRange || !pSource->m_bMuted)
                    pSource->HandleMute(bWithinRange);
            }
            nVoice++;
        }
        for (unsigned int j = 0; j < m_lMutedLoopingSources.GetSize(); j++)
        {
            CSoundSource* pSource = m_lMutedLoopingSources[j];
            if (pSource != NULL)
            {
                BOOL bWithinRange = pSource->GetWithinRangeOfListener();
                if (bWithinRange)
                    pSource->HandleMute(bWithinRange);
            }
        }
    }
}

// PC 0x0066E720
void CExoSound::DoXACTWork()
{
    if (!IsAudioStarted())
        return;

    static unsigned int counter = 0;
    counter++;
    SOUNDAPI_CommitDeferred3D();
    SOUNDAPI_UpdateAllStreams();
    if (!(counter & 1))
        SOUNDAPI_UpdateAllSamples();
    SOUNDAPI_UpdateNotifications();

    int nType = 0;
    _PCSoundCue* pCue = NULL;
    void* pUserData = NULL;
    unsigned long nSound;
    while ((nSound = SOUNDAPI_GetNotification(&nType, &pCue, &pUserData)) != SOUND_INVALID)
    {
        _PCSoundCue* pNotifyCue = pCue;
        CSoundBank* pNotifyBank = (CSoundBank*)pUserData;
        if (pNotifyCue == NULL || pNotifyCue == (_PCSoundCue*)FREED_MEMORY || pNotifyBank == NULL || pNotifyBank == (CSoundBank*)FREED_MEMORY)
            continue;

        CSoundBankData* pData = pNotifyBank->m_pData;
        BOOL bSearching;
        if (nType >= 0)
        {
            // The sound has started
            bSearching = TRUE;
            for (int i = 0; i < m_l2DSoundCues.num && bSearching; i++)
            {
                CSoundCue* pSoundCue = m_l2DSoundCues[i];
                if (pSoundCue != NULL && pSoundCue->m_pCue == pNotifyCue)
                {
                    CSoundBank* pSoundBank = pSoundCue->m_pSoundBank;
                    if (pSoundBank != NULL && pSoundBank->IsPrepared() && pSoundBank->m_pData == pData)
                    {
                        if (m_l2DSoundCues[i]->GetCutsceneNotification() && m_l2DSoundCues[i]->GetCutsceneLip() == -1)
                        {
                            g_pAppBase->GetCampaign()->CutsceneWaitOnSoundReady(FALSE);
                            m_l2DSoundCues[i]->m_nCutsceneLip++;
                            m_bCutsceneSoundReady = TRUE;
                            m_fCutsceneSoundTime = 0.0f;
                        }
                        else
                        {
                            if (m_l2DSoundCues[i]->GetCutsceneNotification())
                            {
                                m_l2DSoundCues[i]->GetNextCutsceneLip();
                            }
                            m_l2DSoundCues[i]->StartLipSync();
                            if (m_l2DSoundCues[i]->GetCutsceneNotification() && m_pCutsceneLipList != NULL)
                            {
                                m_pCutsceneLipList->m_pLips->m_pBip = NULL;
                                m_pCutsceneLipList->m_pLips->m_pLip = NULL;
                            }
                        }
                        bSearching = FALSE;
                    }
                }
            }
            for (unsigned int j = 0; j < SOUND_NUM_VOICES && bSearching; j++)
            {
                if (m_aVoices[j].m_pSoundSource != NULL && m_aVoices[j].m_pSoundSource->HandleNotification(pNotifyCue, nType))
                    bSearching = FALSE;
            }
        }
        else if (nType == SOUND_NOTIFY_STOPPED)
        {
            bSearching = TRUE;
            if (!pNotifyCue->m_bDelayed)
            {
                for (int i = 0; i < m_l2DSoundCues.num && bSearching; i++)
                {
                    CSoundCue* pSoundCue = m_l2DSoundCues[i];
                    if (pSoundCue != NULL && pSoundCue->m_pCue == pNotifyCue)
                    {
                        CSoundBank* pSoundBank = pSoundCue->m_pSoundBank;
                        if (pSoundCue->m_pVOSoundBank != NULL)
                            pSoundCue->m_pVOSoundBank->RemoveReference();
                        if (pSoundBank != NULL && pSoundBank->IsPrepared() && pSoundBank->m_pData == pData)
                        {
                            if (pSoundCue->m_bCutsceneNotification)
                            {
                                int nCue = pSoundCue->m_nCue;
                                pSoundCue->m_pSoundBank->UnRegisterCutsceneNotification(nCue);
                                m_bCutsceneSoundReady = FALSE;
                            }
                            m_l2DSoundCues[i]->DeleteLip();
                            m_l2DSoundCues[i] = NULL;
                            pSoundCue->Init();
                            bSearching = FALSE;
                        }
                    }
                }
                for (unsigned int j = 0; j < SOUND_NUM_VOICES && bSearching; j++)
                {
                    if (m_aVoices[j].m_pSoundSource != NULL && m_aVoices[j].m_pSoundSource->HandleNotification(pNotifyCue, nType))
                        bSearching = FALSE;
                }
            }

            if (nSound == m_nTransitionSound)
            {
                _PCSoundCue* pCue = m_cMusicCue.m_pCue;
                if (pCue != NULL && pCue->m_nNotification != SOUND_INVALID)
                {
                    SOUNDAPI_Stop(pCue->m_nNotification);
                    BOOL bLoaded = m_cMusicCue.m_pSoundBank != NULL && m_cMusicCue.m_pSoundBank->m_pData != NULL && m_cMusicCue.m_pSoundBank->m_pData->m_pWaveBankData != NULL;
                    if (bLoaded)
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
                if (m_pMusicTransition != NULL)
                {
                    CSoundBankData* pMusicBank = m_pSoundBanks[SOUND_BANK_MUSIC].m_pData;
                    _PCSoundCue* pMusic = pMusicBank->m_lCues[0];
                    if (pMusic != NULL && pMusic->m_pCueData != NULL && pMusic->m_pCueData->m_pVariations[0].m_pProperties->m_nLoopCount == SOUND_LOOP_FOREVER)
                        pMusic->m_pCueData->m_bLooping = TRUE;
                    SetMusicVariation(m_pMusicTransition->m_nToVariation);
                    Play2DCue(&m_cMusicCue, "music", SOUND_CUE_DEFAULT_FLAGS, TRUE, FALSE);
                    if (m_pMusicTransition->m_nFadeInTime != 0)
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
                if (m_nTransitionSound == m_nFadeOutSound)
                {
                    m_bFadeOut = false;
                    m_nFadeOutSound = SOUND_INVALID;
                }
                m_nTransitionSound = SOUND_INVALID;
            }
            else if (nSound != pNotifyCue->m_nNotification)
            {
                SOUNDAPI_Stop(nSound);
                SOUNDAPI_Unload(nSound);
            }
            else
            {
                pNotifyBank->StopCue(pNotifyCue);
            }

            for (int i = 0; i < m_lVOSoundBanks.num; i++)
            {
                CVOSoundBank* pVOSoundBank = m_lVOSoundBanks[i];
                if (pVOSoundBank != NULL && pVOSoundBank->m_nReferences == 0 && pData == pVOSoundBank->m_pSoundBank->m_pData)
                {
                    delete pVOSoundBank;
                    m_lVOSoundBanks[i] = NULL;
                    i = m_lVOSoundBanks.num;
                }
            }
        }
    }

    // The music that fades
    unsigned long nTime = GetTickCount();
    if (m_bFadeOut || m_bFadeIn)
    {
        if (m_bFadeOut)
        {
            if (nTime >= m_nFadeOutEnd)
            {
                if (m_nFadeOutSound != SOUND_INVALID)
                {
                    SOUNDAPI_Stop(m_nFadeOutSound);
                    SOUNDAPI_Unload(m_nFadeOutSound);
                    if (m_pMusicTransition->m_nToVariation == -1 && m_pMusicTransition->m_nVariation == -1)
                    {
                        delete m_cMusicCue.m_pCue;
                        m_cMusicCue.m_pCue = NULL;
                        SetMusicVariation(-1);
                    }
                    m_nFadeOutSound = SOUND_INVALID;
                }
                m_bFadeOut = false;
            }
            else
            {
                float fVolume = (1.0f - (float)(nTime - m_nFadeOutStart) / (float)(m_nFadeOutEnd - m_nFadeOutStart)) * m_fMusicVolumeSetting;
                fVolume = sqrt(__min(__max(fVolume, 0.0f), 1.0f));
                fVolume *= 0.88f;
                int nVolume = (int)((1.0f - fVolume) * SOUND_VOLUME_MUTE);
                if (nVolume > 0)
                    nVolume = 0;
                if (m_nFadeOutSound != SOUND_INVALID)
                {
                    if (NoSoundFlag)
                        nVolume = SOUND_VOLUME_MUTE;
                    SOUNDAPI_SetParam(m_nFadeOutSound, SOUND_PARAM_VOLUME, nVolume);
                }
            }
        }
        if (m_bFadeIn)
        {
            if (nTime >= m_nFadeInEnd)
            {
                SetMusicVolume(m_fMusicVolumeSetting);
                m_bFadeIn = false;
            }
            else
            {
                float fVolume = (float)(nTime - m_nFadeInStart) / (float)(m_nFadeInEnd - m_nFadeInStart) * m_fMusicVolumeSetting;
                fVolume = sqrt(__min(__max(fVolume, 0.0f), 1.0f));
                fVolume *= 0.88f;
                int nVolume = (int)((1.0f - fVolume) * SOUND_VOLUME_MUTE);
                if (nVolume > 0)
                    nVolume = 0;
                _PCSoundCue* pMusicCue = m_cMusicCue.m_pCue;
                if (pMusicCue == NULL)
                    return;
                if (pMusicCue->m_nNotification != SOUND_INVALID)
                {
                    if (pMusicCue->m_pVariation != NULL && pMusicCue->m_pVariation->m_pProperties != NULL && pMusicCue->m_pVariation->m_pProperties->m_bBoostVolume)
                        nVolume += SOUND_VOLUME_BOOST;
                    if (NoSoundFlag)
                        nVolume = SOUND_VOLUME_MUTE;
                    SOUNDAPI_SetParam(pMusicCue->m_nNotification, SOUND_PARAM_VOLUME, nVolume);
                }
            }
        }
        if (!m_bFadeOut && !m_bFadeIn && m_nTransitionSound == SOUND_INVALID && m_nFadeOutSound == SOUND_INVALID && !bSettingUpTransition)
            m_pMusicTransition = NULL;
    }

    // The cues that wait for their time: half of the delay and some of the other half
    if (m_nPauseCount == 0)
    {
        unsigned long nNow = GetTickCount();
        if (nNow - m_nLastDelayUpdate > SOUND_DELAY_UPDATE_TIME)
        {
            int nNumCues = g_pExoSound->m_lDelayedCues.num;
            m_nLastDelayUpdate = nNow;
            for (int i = 0; i < nNumCues; i++)
            {
                _PCSoundDelay* pDelay = g_pExoSound->m_lDelayedCues[i];
                if (pDelay != NULL && pDelay->m_nStart + pDelay->m_nDelay < nNow)
                {
                    unsigned long nResult = 0;
                    _PCSoundCue* pDelayedCue = pDelay->m_pCue;
                    if (pDelayedCue != NULL)
                    {
                        unsigned int nHalf;
                        if (pDelayedCue->m_nNotification == SOUND_INVALID)
                        {
                            if (pDelay->m_pSoundBank->PlayCue(pDelay->m_pSource, pDelayedCue->m_pCueData->m_nCue, &pDelayedCue, FALSE, FALSE, nResult))
                            {
                                pDelay->m_nLength = SOUNDAPI_GetParam(pDelayedCue->m_nNotification, SOUND_PARAM_LENGTH);
                                SOUNDAPI_SetNotification(pDelayedCue->m_nNotification, SOUND_NOTIFY_STOPPED, pDelayedCue, pDelay->m_pSoundBank);
                                pDelay->m_nStart = nNow;
                                nHalf = (int)(pDelay->m_nMaxDelay * 0.5f);
                                unsigned int nRest = pDelay->m_nMaxDelay - nHalf;
                                pDelay->m_nDelay = nHalf + (int)((rand() / (float)RAND_MAX) * nRest) + pDelay->m_nLength;
                            }
                        }
                        else
                        {
                            pDelay->m_nStart = nNow;
                            nHalf = (int)(pDelay->m_nMaxDelay * 0.5f);
                            unsigned int nRest = pDelay->m_nMaxDelay - nHalf;
                            pDelay->m_nDelay = nHalf + (int)((rand() / (float)RAND_MAX) * nRest) + pDelay->m_nLength;
                        }
                    }
                }
            }
        }
    }

    if (m_bCutsceneSoundReady)
    {
        m_fCutsceneSoundTime += g_pAppBase->m_fFrameTime;
        if (m_pCutsceneLipList != NULL)
        {
            if (m_fCutsceneSoundTime >= m_pCutsceneLipList->m_pLips[m_cCutsceneCue.m_nCutsceneLip].m_fTime)
            {
                m_cCutsceneCue.GetNextCutsceneLip();
                m_cCutsceneCue.StartLipSync();
            }
            if (m_cCutsceneCue.m_nCutsceneLip == m_pCutsceneLipList->m_nNumLips)
                m_bCutsceneSoundReady = FALSE;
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

// PC 0x006695B0
void CExoSound::SetListenerVolume(float fVolume)
{
    m_fListenerVolume = __min(__max(fVolume, 0.0f), 1.0f);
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

// PC 0x00669650
void CExoSound::SetMusicVolume(float fVolume)
{
    if (m_bAudioStarted)
    {
        float fMusicVolume = m_fMusicVolume;
        BOOL bWasOff = fMusicVolume == 0.0f;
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
                if (NoSoundFlag)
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

// PC 0x00669830
void CExoSound::SetParameter(CSoundCue* pCue, CExoString sParameter, float fValue, unsigned short nTime)
{
    if (!(m_bAudioStarted && pCue != NULL && pCue->m_pCue != NULL))
    {
        return;
    }
    BOOL bVolume = sParameter == "Volume";
    float fVolume = __min(__max(fValue, 0.0f), 1.0f);
    if (!bVolume || nTime == 0)
    {
        pCue->m_fVolume = fVolume;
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
    _PCSoundSound* pProperties = pPCCue->m_pVariation->m_pProperties;
    if (!_stricmp(szParameter, "Pitch"))
    {
        if (pProperties != NULL && pProperties->m_nLoopCount == SOUND_LOOP_FOREVER && pProperties->m_nPitch != 0)
        {
            float fPitch = g_pExoSound->m_fSlowModePitch;
            unsigned int nFrequency = SOUNDAPI_GetParam(pPCCue->m_nNotification, SOUND_PARAM_BASE_FREQUENCY);
            nFrequency = (int)((fPitch * (pProperties->m_nPitch / 16384.0f) + 1.0f) * nFrequency);
            SOUNDAPI_SetParam(pPCCue->m_nNotification, SOUND_PARAM_FREQUENCY, nFrequency);
        }
    }
    else if (!_stricmp(szParameter, "Volume"))
    {
        int nVolume = (int)((1.0f - fVolume) * SOUND_VOLUME_MUTE);
        if (pPCCue->m_nNotification != -1)
        {
            if (NoSoundFlag)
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
        pCue->m_fVolume = fVolume;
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
                unsigned int nNumCues = pData->m_lOneShotCues.GetSize();
                for (unsigned int k = 0; k < nNumCues; k++)
                {
                    _PCSoundCue* pCue = pData->m_lOneShotCues[k];
                    if (pCue != NULL && pCue->m_pVariation != NULL)
                    {
                        _PCSoundSound* pProperties = pCue->m_pVariation->m_pProperties;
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
        unsigned int nNumSoundSets = m_lSoundSets.GetSize();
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
                        int nCompare = _stricmp(pData->m_pCategories[j].m_szName, "Effects");
                        if (!nCompare || !_stricmp(pData->m_pCategories[j].m_szName, "Peffects") || !_stricmp(pData->m_pCategories[j].m_szName, "ZGui"))
                        {
                            pData->m_pCategories[j].m_nVolume = nVolume;
                        }
                    }
                }
            }
        }
        unsigned int nNumVOSoundBanks = m_lVOSoundBanks.GetSize();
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
        m_fVoiceVolume = sqrt(__min(__max(fVolume, 0.0f), 1.0f)) * 0.95f;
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
        unsigned int nNumSoundSets = m_lSoundSets.GetSize();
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
        unsigned int nNumVOSoundBanks = m_lVOSoundBanks.GetSize();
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
        unsigned int nNumSoundSets = m_lSoundSets.GetSize();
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
        unsigned int nNumVOSoundBanks = m_lVOSoundBanks.GetSize();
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
    unsigned long nResult = 0;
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

// PC 0x0066CB10
BOOL CExoSound::Play2DCue(CSoundCue* pCue, const CExoString& sCue, unsigned long nVariation, BOOL bPaused, BOOL bCutscene)
{
    unsigned long nResult = 0;
    _PCSoundCue* pPCCue;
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
            pCue->m_nCue = pCueBank->m_nCue;
            pCue->m_nVariation = nVariation;
            pPCCue = NULL;
            if (!pSoundBank->PlayCue(NULL, pCueBank->m_nCue, &pPCCue, bPaused, GetSlowMode(), nResult))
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
            }
            pCue->m_bCutsceneNotification = TRUE;
            if (!bPaused)
            {
                Add2DSoundCue(pCue);
                SOUNDAPI_SetNotification(pPCCue->m_nNotification, SOUND_NOTIFY_STOPPED, pPCCue, pSoundBank);
                int i;
                for (i = 0; i < m_l2DSoundCues.GetSize(); i++)
                {
                    if (pCue == m_l2DSoundCues[i])
                    {
                        break;
                    }
                }
                if (m_l2DSoundCues[i]->GetCutsceneNotification() && m_l2DSoundCues[i]->GetCutsceneLip() == -1)
                {
                    g_pAppBase->GetCampaign()->CutsceneWaitOnSoundReady(FALSE);
                    m_l2DSoundCues[i]->m_nCutsceneLip++;
                    m_bCutsceneSoundReady = TRUE;
                    m_fCutsceneSoundTime = 0.0f;
                }
                else
                {
                    if (m_l2DSoundCues[i]->GetCutsceneNotification())
                    {
                        m_l2DSoundCues[i]->GetNextCutsceneLip();
                    }
                    m_l2DSoundCues[i]->StartLipSync();
                    if (m_l2DSoundCues[i]->GetCutsceneNotification() && m_pCutsceneLipList != NULL)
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

// PC 0x0066CD70
BOOL CExoSound::Play3DCue(CSoundCue* pCue, const CExoString& sCue, Vector vPosition, unsigned long nVariation)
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
    CExoString sName;
    unsigned long nResult = 0;
    int nCue;
    _PCSoundCue* pPCCue;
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
            nCue = -1;
            if (g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL && g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender() == 1)
            {
                CSoundBankData* pData = pSoundBank->GetData();
                for (int i = 0; i < pData->m_lCues.GetSize(); i++)
                {
                    _PCSoundCue* pSoundCue = pData->m_lCues[i];
                    CExoString sFemale("f");
                    if (!_stricmp(pSoundCue->m_pCueData->m_sName.CStr(), (sName + sFemale).CStr()))
                    {
                        nCue = i;
                        break;
                    }
                }
            }
            if (nCue == -1)
            {
                CSoundBankData* pData = pSoundBank->GetData();
                for (int i = 0; i < pData->m_lCues.GetSize(); i++)
                {
                    _PCSoundCue* pSoundCue = pData->m_lCues[i];
                    if (!_stricmp(pSoundCue->m_pCueData->m_sName.CStr(), sName.CStr()))
                    {
                        nCue = i;
                        break;
                    }
                }
            }
            if (nCue == -1)
            {
                return nResult;
            }
            if (pSoundBank->SelectSoundVariation(nCue, -1))
            {
                DoXACTWork();
                pCue->m_pVOSoundBank = pVOSoundBank;
                pCue->m_pSoundBank = pSoundBank;
                pCue->m_nCue = nCue;
                pCue->m_nVariation = -1;
                pCue->LoadLip(FALSE);
                pPCCue = NULL;
                if (!(pSoundBank->PlayCue(NULL, nCue, &pPCCue, FALSE, GetSlowMode(), nResult)))
                {
                    SOUNDAPI_LoadSoundFlags(0);
                    pCue->Init();
                    return nResult;
                }
                pCue->m_pCue = pPCCue;
                SOUNDAPI_LoadSoundFlags(0);
                Add2DSoundCue(pCue);
                SOUNDAPI_SetNotification(pPCCue->m_nNotification, SOUND_NOTIFY_STOPPED, pPCCue, pSoundBank);
                int i;
                for (i = 0; i < m_l2DSoundCues.GetSize(); i++)
                {
                    if (pCue == m_l2DSoundCues[i])
                    {
                        break;
                    }
                }
                if (m_l2DSoundCues[i]->GetCutsceneNotification() && m_l2DSoundCues[i]->GetCutsceneLip() == -1)
                {
                    g_pAppBase->GetCampaign()->CutsceneWaitOnSoundReady(FALSE);
                    m_l2DSoundCues[i]->m_nCutsceneLip++;
                    m_bCutsceneSoundReady = TRUE;
                    m_fCutsceneSoundTime = 0.0f;
                }
                else
                {
                    if (m_l2DSoundCues[i]->GetCutsceneNotification())
                    {
                        m_l2DSoundCues[i]->GetNextCutsceneLip();
                    }
                    m_l2DSoundCues[i]->StartLipSync();
                    if (m_l2DSoundCues[i]->GetCutsceneNotification() && m_pCutsceneLipList != NULL)
                    {
                        m_pCutsceneLipList->m_pLips->m_pBip = NULL;
                        m_pCutsceneLipList->m_pLips->m_pLip = NULL;
                    }
                }
                pCue->m_bPlaying = TRUE;
                pVOSoundBank->m_nReferences++;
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
            FreeSomeSounds = false;
            return &m_aVoices[i];
        }
    }
    FreeSomeSounds = true;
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
    unsigned int i = 0;
    while (i < m_lMutedLoopingSources.GetSize() && m_lMutedLoopingSources[i] != NULL)
    {
        i++;
    }
    pSource->m_nVoice = i;
    if (i >= m_lMutedLoopingSources.GetSize())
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

// PC 0x0066B9C0
BOOL CExoSound::ActivateSoundBank(const CExoString& sBank, BOOL bActivate)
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

// PC 0x0066BB40
BOOL CExoSound::ActivateWaveBank(const CExoString& sBank, BOOL bActivate)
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

// PC 0x00669A90
CSoundBank* CExoSound::GetSoundBank(unsigned long nSoundBank)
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

// PC 0x00669AE0
CWaveBank* CExoSound::GetWaveBank(unsigned long nWaveBank)
{
    if (!m_bAudioStarted)
    {
        return NULL;
    }
    EXOASSERTMSG(nWaveBank < m_nNumWaveBanks, "CExoSound::GetWaveBank() WaveBank index out of range");
    return &m_pWaveBanks[nWaveBank];
}

// PC 0x00669B30
void CExoSound::ActivateSlowMode(float fPitch, BOOL bFade, BOOL bMusic)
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
                    pPlayer->m_cSoundSource.PlayOneShotCue("vfx_fnf_enterfocus", SOUND_CUE_ONE_SHOT);
                }
            }
        }
    }
}

// PC 0x0066BCD0
void CExoSound::DeactivateSlowMode(BOOL bFade, BOOL bMusic)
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
                    pPlayer->m_cSoundSource.PlayOneShotCue("vfx_fnf_exitfocus", SOUND_CUE_ONE_SHOT);
                }
            }
        }
    }
}

// PC 0x00669CE0
void CExoSound::Pause(BOOL bMusic)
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
    if (m_bAudioStarted && !m_bHoldPaused)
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

// Dead code: not in the PC executable
void CExoSound::Stats()
{
    CExoString sLine;
    unsigned int i;
    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "--------------");
    sLine.Format("SoundBanks : %d", m_nNumSoundBanks);
    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sLine.CStr());
    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "Active:");
    for (i = 0; i < m_nNumSoundBanks; i++)
    {
        if (m_pSoundBanks[i].m_pData && m_pSoundBanks[i].m_pData->m_pWaveBankData->m_bPrepared)
        {
            sLine.Format("%d:%s", i, m_pSoundBanks[i].m_sName.CStr());
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sLine.CStr());
        }
    }
    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "");
    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "InActive:");
    for (i = 0; i < m_nNumSoundBanks; i++)
    {
        if (!m_pSoundBanks[i].m_pData || !m_pSoundBanks[i].m_pData->m_pWaveBankData->m_bPrepared)
        {
            sLine.Format("%d:%s", i, m_pSoundBanks[i].m_sName.CStr());
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sLine.CStr());
        }
    }
    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "--------------");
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
void CExoSound::Stop2DCue(CSoundCue* pCue, BOOL bImmediate)
{
    if (pCue != NULL && pCue->m_pSoundBank != NULL && pCue->m_bPlaying)
    {
        unsigned int nIndex = pCue->m_nSourceIndex;
        if (m_l2DSoundCues[nIndex] != pCue)
        {
            return;
        }
        pCue->m_pSoundBank->StopCue(pCue->m_pCue);
        pCue->m_bPlaying = FALSE;
        if (bImmediate)
        {
            Remove2DSoundCue(pCue->m_nSourceIndex);
            pCue->Init();
        }
    }
}

// PC 0x0066BF20
void CExoSound::Remove2DSoundCue(unsigned long nCue)
{
    if (nCue != -1 && m_l2DSoundCues.num > (int)nCue)
    {
        m_l2DSoundCues[nCue] = NULL;
    }
}

// The PC has no headphones to look for
void CExoSound::HeadphoneSupport(BOOL bHeadphones)
{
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
    BOOL bSuccess;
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
    if (!pGFF->GetTopLevelStruct(&cTopLevel))
    {
        delete pGFF;
        return;
    }
    if (!pGFF->GetList(&cAreas, &cTopLevel, "Areas"))
    {
        delete pGFF;
        return;
    }
    for (unsigned int i = 0; i < pGFF->GetListCount(&cAreas); i++)
    {
        if (!pGFF->GetListElement(&cArea, &cAreas, i))
        {
            delete pGFF;
            return;
        }
        if (sArea == pGFF->ReadFieldCExoString(&cArea, "Name", bSuccess, ""))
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
                        m_pCutsceneLipLists[j].m_pLips[k].m_bAlien = pGFF->ReadFieldBYTE(&cLip, "Alien", bSuccess, 0) == 1;
                        m_pCutsceneLipLists[j].m_pLips[k].m_sSpeaker = pGFF->ReadFieldCExoString(&cLip, "Speaker Tag", bSuccess, "");
                        m_pCutsceneLipLists[j].m_pLips[k].m_fTime = pGFF->ReadFieldFLOAT(&cLip, "Time", bSuccess, 0.0f);
                    }
                }
            }
        }
    }
    delete pGFF;
}

// PC 0x0066A3E0
BOOL CExoSound::LoadLip(const CExoString& sLip, BOOL bAlien, CLIP** ppLip, CBIP** ppBip)
{
    CExoString sName(sLip);
    if (!bAlien && g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender())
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
void CExoSound::GetCutsceneLip(unsigned long nLip, CLIP** ppLip, CBIP** ppBip, CExoString* pSpeaker)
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

// PC 0x0066CA80
void CExoSound::Add2DSoundCue(CSoundCue* pCue)
{
    unsigned int i = 0;
    while (i < m_l2DSoundCues.GetSize() && m_l2DSoundCues[i] != NULL)
    {
        i++;
    }
    pCue->m_nSourceIndex = i;
    if (i >= m_l2DSoundCues.GetSize())
    {
        m_l2DSoundCues.Add(pCue);
    }
    else
    {
        m_l2DSoundCues[i] = pCue;
    }
}

// PC 0x0066CFA0
void CExoSound::SetInteractiveAudioVariable(unsigned long nVariable, unsigned short nValue)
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
        if (pCue != NULL)
        {
            unsigned long nSound = pCue->m_nNotification;
            if (HasNotification(m_cMusicCue.m_pCue))
            {
                SOUNDAPI_Stop(nSound);
                if (m_cMusicCue.m_pSoundBank != NULL && m_cMusicCue.m_pSoundBank->m_pData != NULL && m_cMusicCue.m_pSoundBank->m_pData->m_pWaveBankData != NULL)
                {
                    if (m_cMusicCue.m_pSoundBank->m_pData->m_pWaveBankData->m_bStreamed)
                    {
                        nSound = pCue->m_nNotification;
                        SOUNDAPI_Stop(nSound);
                        SOUNDAPI_Unload(pCue->m_nNotification);
                    }
                    pCue->m_nNotification = SOUND_INVALID;
                    pCue->m_pWave->m_nSound = SOUND_INVALID;
                    delete pCue;
                    m_cMusicCue.m_pCue = NULL;
                }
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
            Play2DCue(&m_cMusicCue, "music", SOUND_CUE_DEFAULT_FLAGS, TRUE, FALSE);
            SetMusicVariation(m_pMusicTransition->m_nToVariation);
            _PCSoundCue* pCue = m_cMusicCue.m_pCue;
            if (pCue != NULL)
            {
                unsigned long nSound = pCue->m_nNotification;
                if (HasNotification(m_cMusicCue.m_pCue))
                {
                    m_nTransitionSound = nSound;
                    SOUNDAPI_SetNotification(pCue->m_nNotification, SOUND_NOTIFY_STOPPED, pCue, &m_pSoundBanks[SOUND_BANK_MUSIC]);
                }
            }
        }
        else
        {
            if (pMusic->m_pCueData != NULL && pMusic->m_pCueData->m_pVariations[nVariation].m_pProperties->m_nLoopCount == SOUND_LOOP_FOREVER)
                pMusic->m_pCueData->m_bLooping = TRUE;
            SetMusicVariation(nVariation);
            Play2DCue(&m_cMusicCue, pMusic->m_pCueData->m_sName, SOUND_CUE_DEFAULT_FLAGS, TRUE, FALSE);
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
                    LoadLip(sStrRef, pLip->m_bAlien, &pLip->m_pLip, &pLip->m_pBip);
                }
            }
            m_pCutsceneLipList = &m_pCutsceneLipLists[i];
        }
    }
    m_cCutsceneCue.Stop(TRUE);
    Play2DCue(&m_cCutsceneCue, sSoundCue, SOUND_CUE_DEFAULT_FLAGS, FALSE, TRUE);
}

void CExoSound::Debug_NumberCuesPlaying(unsigned long* pn2DPlaying, unsigned long* pn2DStopped, unsigned long* pn3DPlaying, unsigned long* pn3DStopped)
{
    *pn3DStopped = 0;
    *pn3DPlaying = 0;
    *pn2DStopped = 0;
    *pn2DPlaying = m_cMusicCue.IsPlaying() != FALSE;
    unsigned long i;
    for (i = 0; i < m_l2DSoundCues.GetSize(); i++)
    {
        CSoundCue* pCue = m_l2DSoundCues[i];
        if (pCue != NULL && pCue->IsPlaying())
        {
            if (pCue->m_pSoundBank->m_bActive)
                (*pn2DPlaying)++;
            else
                (*pn2DStopped)++;
        }
    }
    for (i = 0; i < SOUND_NUM_VOICES; i++)
    {
        if (m_aVoices[i].m_pSoundSource != NULL)
            m_aVoices[i].m_pSoundSource->Debug_NumberCuesPlaying((unsigned long*)pn3DPlaying, (unsigned long*)pn3DStopped);
    }
}

// Dead code: not in the PC executable
DWORD WINAPI SoundUpdateThread(LPVOID pParameter)
{
    while (!g_pExoSound->m_bUpdateThreadStopped)
    {
        if (g_pAppBase->GetCampaign() != NULL)
        {
            g_pExoSound->Update(g_pAppBase->GetCampaign()->GetCamera(), FALSE);
        }
        Sleep(100);
    }
    g_pExoSound->m_bUpdateThreadStopped = TRUE;
    return 0;
}


#ifndef _EXOSOUND_H_
#define _EXOSOUND_H_

class CAurCamera;
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Warriors/cobjectid.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SOUND_LIMITER_CATEGORIES 5
#define SOUND_LIMITER_ATTACK 1

#define SOUND_VOLUME_MUTE               -10000
#define SOUND_VOLUME_BOOST              600
#define SOUND_FADE_STEPS                5
#define SOUND_LOOP_FOREVER              0xFFFF
#define SOUND_INVALID                   0xFFFFFFFF

// The flags a cue is played with
#define SOUND_CUE_DEFAULT_FLAGS         -1
#define SOUND_CUE_LOOP                  1
#define SOUND_CUE_ONE_SHOT              2

// The bank of the music
#define SOUND_BANK_MUSIC                54

// The parameters of a playing cue
#define SOUND_PARAM_VOLUME              1
#define SOUND_PARAM_FREQUENCY           3
#define SOUND_PARAM_BASE_FREQUENCY      4
#define SOUND_PARAM_LENGTH              5
#define SOUND_PARAM_POSITION            6

// The notification of a sound that has stopped
#define SOUND_NOTIFY_STOPPED            -1

class CSoundBank;
class CSoundCue;
class CVOSoundBank;
class CSoundSet;
class CCreature;
class CWaveBank;
struct CWaveBankData;
class CLIP;
class CBIP;
class Vector;

struct CSoundLimiterCategory
{
    // PC 0x00677900
    CSoundLimiterCategory()
    {
        m_nHistorySize = 0;
        m_nHistoryIndex = 0;
        m_nCount = 0;
        m_pnHistory = NULL;
        m_nLimit = 10;
    }
    // PC 0x00677920
    ~CSoundLimiterCategory()
    {
        delete[] m_pnHistory;
        m_pnHistory = NULL;
    }

    void Init(unsigned int nHistorySize, unsigned int nLimit)
    {
        m_nHistorySize = nHistorySize;
        m_pnHistory = new unsigned int[nHistorySize];
        m_nLimit = nLimit;
        memset(m_pnHistory, 0, nHistorySize * sizeof(unsigned int));
    }

    unsigned int* m_pnHistory;
    unsigned int m_nHistoryIndex;
    unsigned int m_nCount;
    unsigned int m_nHistorySize;
    unsigned int m_nLimit;
};

class CSoundLimiter
{
public:
    CSoundLimiter();
    void Update();
    void Increment(unsigned int nCategory);
    BOOL UnderLimit_WithCreatureCheck(unsigned int nCategory, CCreature* pCreature);
    int GetTotal(unsigned long);
    BOOL UnderLimit(unsigned long);

    CSoundLimiterCategory m_aCategories[SOUND_LIMITER_CATEGORIES];
};

struct _PCSoundCue;
class CSoundSource;

// A wave of the properties of a cue (44 bytes)
struct CSoundWave
{
    char m_szName[32];                      // +0
    CWaveBankData* m_pWaveBankData;         // +32
    unsigned int m_nWave;                   // +36, in the wave bank
    int m_nReserved40;                      // +40, not named yet
};

// The properties of a wave of a cue (356 bytes); a line of the bank file that starts with the letters given fills each group
struct CSoundProperties
{
    int m_nReserved0[4];                    // +0, "3", not named yet
    float m_fMinDistance;                   // +16
    float m_fMaxDistance;                   // +20
    float m_fReserved24;                    // +24, not named yet
    float m_fRolloff;                       // +28, name inferred: over the distance the volume falls by it
    float m_fReserved32;                    // +32, not named yet
    float m_fReserved36;                    // +36, not named yet
    int m_nPitchEnvelope[3];                // +40, "PE"
    int m_nPitchChange[7];                  // +52, "PI"
    int m_nVolumeCurve[7];                  // +80, "V"
    int m_nLowPass[9];                      // +108, "LP"
    int m_nAmplitude[7];                    // +144, "A"
    int m_nMultiFilter[6];                  // +172, "MF"
    char m_szMarker[32];                    // +196, "MA"
    int m_nMarker[2];                       // +228
    char m_szName[32];                      // +236
    int m_nCategory;                        // +268, -1 when it has none
    int m_nVolume;                          // +272
    int m_nVolumeChange;                    // +276, name inferred: added to the volume
    int m_nReserved280;                     // +280, not named yet
    int m_nReserved284;                     // +284, not named yet
    int m_nReserved288;                     // +288, not named yet
    int m_nReserved292;                     // +292, not named yet
    int m_nLastWave;                        // +296, the wave played last
    int m_nPitch;                           // +300
    int m_nReserved304;                     // +304, not named yet
    int m_nReserved308;                     // +308, not named yet
    int m_nReserved312;                     // +312, not named yet
    int m_nDelay;                           // +316, before it is played again
    int m_nLoadDelay;                       // +320, name inferred: given to SOUNDAPI_LoadSoundDelay
    int m_nLoopCount;                       // +324
    int m_nReserved328;                     // +328, not named yet
    int m_nNumWaves;                        // +332
    CSoundWave* m_pWaves;                   // +336
    int m_nWaveOrder;                       // +340
    bool m_bBoostVolume;                    // +344, name inferred: the volume is raised by six decibels
    bool m_b3D;                             // +345, name inferred: the distance counts only then
    bool m_bPitchEnvelope;                  // +346
    bool m_bPitchChange;                    // +347
    bool m_bVolumeChange;                   // +348
    bool m_bLowPass;                        // +349
    bool m_bAmplitude;                      // +350
    bool m_bMultiFilter;                    // +351
    bool m_bMarker;                         // +352
    bool m_bReserved353;                    // +353, not named yet
};

// How the music changes from one variation to another (24 bytes)
struct CSoundTransition
{
    int m_nFromVariation;                   // +0
    int m_nToVariation;                     // +4
    int m_nVariation;                       // +8, played between the two, -1 when there is none
    int m_nType;                            // +12
    unsigned long m_nFadeInTime;            // +16, in milliseconds
    unsigned long m_nFadeOutTime;           // +20
};

// One of the variations of a cue (48 bytes)
struct CSoundVariation
{
    char m_szName[32];                      // +0
    unsigned int m_nProperties;             // +32, in the sound bank
    CSoundProperties* m_pProperties;        // +36
    int m_nMaxValue;                        // +40, the values of the music state that select it
    int m_nMinValue;                        // +44
};

// A cue of the sound banks: its variations and its name (60 bytes)
class CSoundCueBank
{
public:
    // PC 0x00668BF0
    CSoundCueBank()
    {
        m_nNumVariations = 0;
        m_pVariations = NULL;
        m_nNumTransitions = 0;
        m_pTransitions = NULL;
    }
    ~CSoundCueBank();

    unsigned int m_nVariation;              // +0, the variation selected
    unsigned int m_nCue;                    // +4
    unsigned int m_nSoundBank;              // +8
    bool m_bReserved12;                     // +12, not named yet
    bool m_bTransitions;                    // +13
    int m_nVariationOrder;                  // +16
    int m_nNumVariations;                   // +20
    CSoundVariation* m_pVariations;         // +24
    int m_nLastVariation;                   // +28, the variation played last
    unsigned int m_nNumTransitions;         // +32
    CSoundTransition* m_pTransitions;       // +36, between the variations of the music
    CExoString m_sName;                     // +40
    float m_fMaxDistance;                   // +52
    BOOL m_bLooping;                         // +56
};

struct CWaveData;

struct _PCSoundCue
{
    CSoundCueBank* m_pCueData;              // +0
    CSoundVariation* m_pVariation;          // +4
    CWaveData* m_pWave;                     // +8
    unsigned long m_nNotification;          // +12
    int m_nVolume;                          // +16
    bool m_bReserved20;                     // +20, not named yet
    bool m_bDelayed;                        // +21
    bool m_bStreamed;                       // +22
    bool m_bOneShot;                        // +23, name inferred: a copy that is freed when it stops
};

// A cue that waits for its time
struct _PCSoundDelay
{
    CSoundBank* m_pSoundBank;               // +0
    CSoundSource* m_pSource;                // +4
    _PCSoundCue* m_pCue;                    // +8
    unsigned long m_nStart;                 // +12, when it was last played
    unsigned long m_nDelay;                 // +16
    unsigned long m_nMaxDelay;              // +20
    unsigned long m_nLength;                // +24, of the sound itself
};

// A cue that is played when the audio starts again
struct _PCSoundWait
{
    CSoundBank* m_pSoundBank;               // +0
    CSoundSource* m_pSource;                // +4
    _PCSoundCue* m_pCue;                    // +8
};

// A sound that fades out before it is stopped
struct CSoundFade
{
    unsigned long m_nNotification;          // +0
    unsigned int m_nSteps;                  // +4
    int m_nVolume;                          // +8
};

// A category of the cues of a bank and its volume (36 bytes)
struct CSoundCategory
{
    char m_szName[32];                      // +0
    int m_nVolume;                          // +32
};

// The cues a sound bank holds
struct CSoundBankData
{
    char m_szName[32];                      // +0
    CWaveBankData* m_pWaveBankData;         // +32
    unsigned int m_nNumCategories;          // +36
    CSoundCategory* m_pCategories;          // +40
    CExoArrayList<CSoundProperties*> m_lProperties; // +44
    CExoArrayList<_PCSoundCue*> m_lCues;    // +56
    CExoArrayList<_PCSoundCue*> m_lOneShotCues; // +68, name inferred: cues that are freed when they stop
    bool m_bReserved80;                     // +80, not named yet
    bool m_bReserved81;                     // +81, not named yet
};

// The waves a wave bank holds (44 bytes)
struct CWaveBankData
{
    unsigned char m_pReserved0[32];         // +0, not named yet
    unsigned int m_nNumWaves;               // +32
    struct CWaveData* m_pWaves;             // +36
    bool m_bStreamed;                       // +40, the waves are read from the file while they play
    bool m_bPrepared;                       // +41
};

// A wave of a wave bank (284 bytes)
struct CWaveData
{
    char m_szFileName[256];                 // +0
    short m_nReserved256;                   // +256, not named yet
    char m_nReserved258;                    // +258, not named yet
    char m_nReserved259;                    // +259, not named yet
    int m_nReserved260;                     // +260, not named yet
    int m_nReserved264;                     // +264, not named yet
    int m_nReserved268;                     // +268, not named yet
    int m_nReserved272;                     // +272, not named yet
    unsigned long m_nSound;                 // +276
    unsigned long m_nLastUsed;              // +280
};

class CWaveBank
{
public:
    CWaveBank();
    ~CWaveBank();

    BOOL Activate(BOOL bStreamed, const CExoString& sPath, BOOL bVoiceOver);
    void SetName(const CExoString& sName) { m_sName = sName; }
    CWaveBankData* GetData() { return m_pData; }
    void ShutDown();

    CWaveBankData* m_pData;                 // +0
    void* m_pBuffer;                        // +4
    FILE* m_pFile;                          // +8
    CExoString m_sName;                     // +12
    int m_nReserved24;                      // +24, not named yet
    BOOL m_bVoiceOver;                       // +28
    BOOL m_bPrepared;                        // +32, the voice data is ready to play
};

class CSoundBank
{
public:
    CSoundBank();
    ~CSoundBank();

    BOOL Activate(const CExoString& sPath, BOOL bVoiceOver);
    void SetName(const CExoString& sName) { m_sName = sName; }
    CSoundBankData* GetData() { return m_pData; }
    // PC 0x00668C90
    int IsPrepared()
    {
        if (m_pData) return m_pData->m_pWaveBankData->m_bPrepared;
        return FALSE;
    }
    void ShutDown();
    void AddCue(CSoundCueBank* pCueBank);

    BOOL ActivateSoundAndWaveBanks();
    BOOL SelectSoundVariation(unsigned int nCue, unsigned int nVariation);
    BOOL PlayCue(CSoundSource* pSource, unsigned int nCue, _PCSoundCue** ppCue, BOOL bMusic, BOOL bSlowMode, unsigned int& nResult);
    BOOL PlayOneShotCue(CSoundSource* pSource, unsigned int nCue, unsigned int nVariation, BOOL bSlowMode, unsigned int& nResult);
    void StopCue(_PCSoundCue* pCue);
    BOOL RegisterCutsceneNotification(unsigned int nCue);
    void UnRegisterCutsceneNotification(unsigned int nCue);
    BOOL RegisterNotification();

    // The index of the cue of this name, -1 when the bank has none
    int GetCueIndex(const CExoString& sCue)
    {
        for (int i = 0; i < m_pData->m_lCues.num; i++)
        {
            if (!_stricmp(m_pData->m_lCues[i]->m_pCueData->m_sName.CStr(), sCue.CStr()))
            {
                return i;
            }
        }
        return -1;
    }

    BOOL m_bActive;                          // +0
    int m_nIndex;                           // +4
    CSoundBankData* m_pData;                // +8
    BOOL m_bLoaded;                          // +12
    CExoString m_sName;                     // +16
    int m_nReserved28;                      // +28, not named yet
    BOOL m_bVoiceOver;                       // +32
};
class CVOSoundBank
{
public:
    CVOSoundBank()
    {
        m_nReferences = 0;
        m_pWaveBank = NULL;
        m_pSoundBank = NULL;
    }
    ~CVOSoundBank();

    BOOL Init(const CExoString& sConversation);
    BOOL IsPrepared()
    {
        if (m_pWaveBank)
            return m_pWaveBank->m_bPrepared;
        return FALSE;
    }

    void RemoveReference()
    {
        if (m_nReferences != 0)
        {
            m_nReferences--;
        }
    }

    CSoundBank* m_pSoundBank;
    CWaveBank* m_pWaveBank;
    unsigned int m_nReferences;
};

class CSoundSet
{
public:
    CSoundSet()
    {
        m_nReferences = 0;
        m_pWaveBank = NULL;
        m_pSoundBank = NULL;
    }
    ~CSoundSet();
//
//
//
//
//
//
//
//
//
//

    BOOL Init(const CExoString& sSoundSet);
    void DecrementRefCount();
    BOOL DelayShutdownTimeExpired();

    CSoundBank* m_pSoundBank;
    CWaveBank* m_pWaveBank;
    unsigned int m_nReferences;
    unsigned int m_nReserved;
    unsigned __int64 m_nLastUsed;
};

void SoundLog(const char* szFormat, ...);
bool SOUNDAPI_SetNotification(unsigned long nNotification, int nType, _PCSoundCue* pCue, void* pUserData);
unsigned int SOUNDAPI_GetParam(unsigned long nSound, int nParam);
void SOUNDAPI_SetParam(unsigned long nSound, int nParam, int nValue);
void SOUNDAPI_Stop(unsigned long nSound);
void SOUNDAPI_StopAll();
void SOUNDAPI_Shutdown();
void SOUNDAPI_SetNoSound(BOOL bNoSound);
void SOUNDAPI_Unload(unsigned long nSound);
void SOUNDAPI_PauseAll(bool bPause);
void SOUNDAPI_Pause(unsigned long nSound, bool bPause);
void SOUNDAPI_UpdateAllStreams();
unsigned long SOUNDAPI_Load(char* szFile, unsigned int nFlags, int nDuplicates, int nPriority);
unsigned long SOUNDAPI_Duplicate(unsigned long nSound, int nNewFlags, int nDuplicates, int nPriority);
unsigned long SOUNDAPI_Play(unsigned long nSound, bool bLoop, bool bMute);
bool SOUNDAPI_IsLoaded(unsigned long nSound);
void SOUNDAPI_LoadSoundDelay(int nDelay);
void SOUNDAPI_SetMinMaxDistance(unsigned long nSound, float fMinDistance, float fMaxDistance);
void SOUNDAPI_SetReverb(unsigned long nSound, struct _DSFXI3DL2Reverb* pReverb);
void SOUNDAPI_CommitDeferred3D();
void SOUNDAPI_UpdateAllSamples();
void SOUNDAPI_UpdateNotifications();
unsigned long SOUNDAPI_GetNotification(int* pnType, _PCSoundCue** ppCue, void** ppUserData);
void SOUNDAPI_JitterVolumes();
unsigned long SOUNDAPI_GetStatus(unsigned long nSound);
void SOUNDAPI_LoadSoundFlags(unsigned long nFlags);
// A vector as the sound library takes it
struct _SOUND_VECTOR
{
    float x;                                // +0
    float y;                                // +4
    float z;                                // +8
};

bool SOUNDAPI_Set3DListener(_SOUND_VECTOR vPosition, _SOUND_VECTOR vVelocity, _SOUND_VECTOR vFront, _SOUND_VECTOR vUp, double fDistanceFactor, double fDopplerFactor, double fRolloffFactor);
void SOUNDAPI_Set3DListenerPos(float fX, float fY, float fZ);
void SOUNDAPI_Set3DParam(unsigned long nSound, int nParam, float fX, float fY, float fZ, int nFlags);

// The voice a source plays through
struct CSoundVoice
{
    CSoundVoice() { m_pSoundSource = NULL; }

    CSoundSource* m_pSoundSource;           // +0
};

// The lip data of one line of a cutscene (32 bytes)
struct CCutsceneLip
{
    // PC 0x00668CB0
    CCutsceneLip()
    {
        m_nStrRef = 0;
        m_pBip = NULL;
        m_pLip = NULL;
        m_nLanguage = 0;
    }

    CExoString m_sSpeaker;                  // +0
    int m_nStrRef;                          // +12, name inferred: written with six digits it is the name of the lip data
    CBIP* m_pBip;                           // +16
    CLIP* m_pLip;                           // +20
    int m_nLanguage;                        // +24
    float m_fTime;                          // +28
};

// The lip data of a cutscene (20 bytes)
struct CCutsceneLipList
{
    // PC 0x00668CD0
    CCutsceneLipList()
    {
        m_pLips = NULL;
        m_nNumLips = 0;
    }

    CExoString m_sName;                     // +0
    unsigned int m_nNumLips;                // +12
    CCutsceneLip* m_pLips;                  // +16
};

struct _PCSoundCue;


// A sound cue: the declaration the game objects need (92 bytes).
class CSoundCue
{
public:
    CSoundCue();
    ~CSoundCue();

    void Init();
    void Stop(BOOL bImmediate);
    float GetMaxDistance(int* pOutOfRange);
    void Mute();
    void SetPosition(Vector vPosition);
    BOOL LoadLip(BOOL bNext);
    void SetLip(unsigned long nSpeakerId, const CExoString& sLip, int nLanguage) // PC 0x004D8E80
    {
        m_nSpeakerId = nSpeakerId;
        m_sLip = sLip;
        m_nLanguage = nLanguage;
        m_bNextLip = LoadLip(TRUE);
    }
    void StartLipSync();
    void DeleteLip();
    void GetNextCutsceneLip();
    int GetCutsceneNotification() { return m_bCutsceneNotification; } // name inferred
    unsigned int GetCutsceneLip() { return m_nCutsceneLip; } // name inferred
    unsigned int GetCue() { return m_nCue; } // name inferred
    BOOL IsPlaying() { return m_bPlaying; } // name inferred

    CSoundSource* m_pSource;                // +0
    CSoundBank* m_pSoundBank;               // +4
    _PCSoundCue* m_pCue;                    // +8
    unsigned int m_nCue;                    // +12
    BOOL m_bStarting;                        // +16, name inferred: tested with m_bPlaying before a cue is played
    BOOL m_bMuted;                           // +20
    BOOL m_bPlaying;                         // +24
    unsigned int m_nSourceIndex;            // +28, its place in the cues of its source
    CVOSoundBank* m_pVOSoundBank;           // +32
    float m_fVolume;                        // +36
    unsigned int m_nVariation;              // +40
    unsigned long m_nSpeakerId;             // +44
    CExoString m_sLip;                      // +48
    int m_nLanguage;                        // +60, name inferred: goes with the name of the lip data
    BOOL m_bCutsceneNotification;            // +64
    unsigned int m_nCutsceneLip;            // +68
    CLIP* m_pLip;                           // +72
    CBIP* m_pBip;                           // +76
    CLIP* m_pNextLip;                       // +80
    CBIP* m_pNextBip;                       // +84
    BOOL m_bNextLip;                         // +88
};

// An environment of the sound card (48 bytes)
struct CEnvironmentalAudioPreset
{
    int m_nRoom;                            // +0
    int m_nRoomHF;                          // +4
    float m_fRoomRolloffFactor;             // +8
    float m_fDecayTime;                     // +12
    float m_fDecayHFRatio;                  // +16
    int m_nReflections;                     // +20
    float m_fReflectionsDelay;              // +24
    int m_nReverb;                          // +28
    float m_fReverbDelay;                   // +32
    float m_fDiffusion;                     // +36
    float m_fDensity;                       // +40
    float m_fHFReference;                   // +44
};

#define SOUND_NUM_VOICES 128

class CExoSound
{
public:
    CExoSound();
    BOOL LoadSoundCueList();
    BOOL AcquireVOSoundBank(const CExoString& sConversation, CVOSoundBank** ppVOSoundBank);
    void UnacquireVOSoundBank(CVOSoundBank** ppVOSoundBank);
    BOOL PlayVOCue(CVOSoundBank* pVOSoundBank, CSoundCue* pSoundCue, const CExoString& sVoiceOver);
    void PlayCutsceneAudio(const CExoString& sSoundCue);
    void UnacquireSoundSet(CSoundSet** ppSoundSet);
    void AcquireSoundSet(const CExoString& sSoundSet, CSoundSet** ppSoundSet);
    void DoXACTWork();
    void Update(CAurCamera* pCamera, BOOL bPaused);
    void ActivateUpdateThread();
    void DeactivateUpdateThread();
    void SetListenerPosition(Vector vPosition);
    void SetListenerOrientation(Vector vFront, Vector vUp);
    void SetListenerVolume(float fVolume);
    CSoundCueBank* GetSoundCueBank(const CExoString& sCue);
    void SetParameter(CSoundCue* pCue, CExoString sParameter, float fValue, unsigned short nTime);
    CSoundBank* GetSoundBank(unsigned int nSoundBank);
    void InitMusic(BOOL bMiniGame);
    BOOL Play2DCue(CSoundCue* pCue, const CExoString& sCue, unsigned int nFlags, BOOL bPaused, BOOL bLooping);
    BOOL Play3DCue(CSoundCue* pCue, const CExoString& sCue, Vector vPosition, unsigned int nFlags);
    void LoadCutsceneLipList(const CExoString& sArea);
    void ActivateSlowMode(float fPitch, BOOL bFade, BOOL bImmediate);
    BOOL ActivateSoundBank(const CExoString& sBank, BOOL bActivate);
    BOOL ActivateWaveBank(const CExoString& sBank, BOOL bActivate);
    void DeactivateSlowMode(BOOL bFade, BOOL bImmediate);
    void Pause(BOOL bAll);
    void Resume();
    void HeadphoneSupport(BOOL bHeadphones);
    BOOL Play2DOneShotCue(const CExoString& sCue, unsigned long nFlags);
    void Play3DOneShotCue(const CExoString& sCue, Vector vPosition, unsigned long nFlags);
    void SetMusicVariation(int nVariation) { m_nMusicVariation = nVariation; }
    void SetMusicState(unsigned short nState, BOOL bImmediate, BOOL bForce);
    void SetNormalMusicState(unsigned short nState);
    void SetCombatMusicState(unsigned short nState);
    // PC 0x004E5FA0
    void StartMusic() { SetMusicState(m_nMusicState, FALSE, FALSE); }
    void SetEnvironment(int nEnvironment);
    void LoadEnvironmentalAudioPresets();
    void StartAudio();
    void PartialShutdown();
    void SetSoundFXVolume(float fVolume);
    void SetMusicVolume(float fVolume);
    void SetSliderVolume(float fVolume);
    void SetVoiceVolume(float fVolume);
    BOOL IsAudioStarted() { return m_bAudioStarted; }
    BOOL GetSlowMode() { return m_bSlowMode; } // name inferred
    BOOL LoadLip(const CExoString& sLip, int nLanguage, CLIP** ppLip, CBIP** ppBip);
    void GetCutsceneLip(unsigned int nLip, CLIP** ppLip, CBIP** ppBip, CExoString* pSpeaker);
    void Stop2DCue(CSoundCue* pCue, BOOL bImmediate);
    void RemoveFromMutedLoopingList(CSoundSource* pSource);
    void AddToMutedLoopingList(CSoundSource* pSource);
    CSoundVoice* GetFreeVoice();
    CWaveBank* GetWaveBank(unsigned int nWaveBank);
    void Add2DSoundCue(CSoundCue* pCue);
    // PC 0x0066BF20
    void Remove2DSoundCue(unsigned int nCue)
    {
        if (nCue != -1 && m_l2DSoundCues.num > (int)nCue)
        {
            m_l2DSoundCues[nCue] = NULL;
        }
    }
    void PauseAmbient_Combat();
    void ResumeAmbient_Combat();
    void StopCombatMusic(BOOL bVictory);
    void SetInteractiveAudioVariable(unsigned int nVariable, unsigned short nValue);
    void Debug_NumberCuesPlaying(unsigned long*, unsigned long*, unsigned long*, unsigned long*);
    void Stats();
    // PC 0x004E5FC0
    void StartCombatMusic() { SetMusicState(m_nCombatMusicState, FALSE, FALSE); }
    // PC 0x00676770
    Vector GetListenerPosition() { return m_vListenerPosition; }

    BOOL m_bUpdateThreadStopped;             // +0
    CSoundVoice m_aVoices[SOUND_NUM_VOICES]; // +4
    CExoArrayList<CSoundSource*> m_lMutedLoopingSources; // +516
    CExoArrayList<_PCSoundWait*> m_lInterruptedCues; // +528, name inferred: played again when the audio starts
    bool m_bRestartCues;                    // +540
    CExoArrayList<_PCSoundDelay*> m_lDelayedCues; // +544
    unsigned long m_nLastDelayUpdate;       // +556
    CExoArrayList<_PCSoundCue*> m_lReserved560; // +560, not named yet: these cues are not freed when they stop
    CExoArrayList<CSoundBank*> m_lReserved572; // +572, not named yet: the banks of the cues in m_lReserved560
    CExoArrayList<CSoundSource*> m_lOneShotSources; // +584
    CExoArrayList<CSoundFade*> m_lSoundFades; // +596
    BOOL m_bAudioStarted;                    // +608
    unsigned char m_pReserved612[4];        // +612, not named yet
    Vector m_vListenerPosition;             // +616
    Vector m_vListenerFront;                // +628
    Vector m_vListenerUp;                   // +640
    float m_fMicDistance;                   // +652, from the camera waypoint
    float m_fListenerVolume;                // +656
    float m_fVoiceVolume;                   // +660
    float m_fSoundFXVolume;                 // +664
    float m_fMusicVolume;                   // +668
    float m_fSliderVolume;                  // +672
    float m_fMusicVolumeSetting;            // +676, as it was set, before it is scaled
    unsigned short m_nNormalMusicState;     // +680
    unsigned short m_nNextMusicState;       // +682
    int m_nReserved684;                     // +684, not named yet
    CSoundCueBank* m_pSoundCues;            // +688
    unsigned int m_nNumSoundCues;           // +692
    CSoundBank* m_pSoundBanks;              // +696
    CWaveBank* m_pWaveBanks;                // +700
    CWaveBank* m_pBlankWaveBank;            // +704
    unsigned int m_nNumSoundBanks;          // +708
    unsigned int m_nNumWaveBanks;           // +712
    BOOL m_bSlowModeStarting;                // +716
    BOOL m_bSlowModeEnding;                  // +720
    BOOL m_bSlowMode;                        // +724
    unsigned long m_nSlowModeCalendarDay;   // +728
    unsigned long m_nSlowModeTimeOfDay;     // +732
    unsigned long m_nSlowModeTime;          // +736, the milliseconds the change takes
    float m_fSlowModePitch;                 // +740
    float m_fSlowModeTargetPitch;           // +744
    BOOL m_bSlowModeFade;                    // +748
    unsigned short m_nMusicState;           // +752
    unsigned short m_nCombatMusicState;     // +754
    int m_nMusicVariation;                  // +756
    unsigned char m_pReserved760[4];        // +760, not named yet
    int m_nPauseCount;                      // +764
    BOOL m_bAmbientPaused;                   // +768
    int m_nMusicPauseCount;                 // +772
    BOOL m_bForceMusicState;                 // +776
    BOOL m_bDisableMusicStateChanges;        // +780
    int m_nEnvironment;                     // +784
    int m_nAreaEnvironment;                 // +788, of the trigger the player stands in
    int m_nReserved792;                     // +792, not named yet
    int m_nReserved796;                     // +796, not named yet
    float m_fReserved800;                   // +800, not named yet
    float m_fReserved804;                   // +804, not named yet
    float m_fReserved808;                   // +808, not named yet
    int m_nObstructionVolume;               // +812
    float m_fReserved816;                   // +816, not named yet
    unsigned int m_nObstructionTime;        // +820, spent on the obstruction in this update
    unsigned int m_nObstructionVoice;       // +824, the voice the next update starts with
    int m_nObstructionStep;                 // +828
    BOOL m_bReserved832;                     // +832, not named yet: the sounds stay paused while it is set
    CExoArrayList<CSoundCue*> m_l2DSoundCues; // +836
    CSoundCue m_cMusicCue;                  // +848
    unsigned long m_nFadeOutSound;          // +940, the music that fades out
    unsigned long m_nTransitionSound;       // +944, the music whose end the next variation waits for
    CSoundTransition* m_pMusicTransition;   // +948
    bool m_bFadeOut;                        // +952
    unsigned long m_nFadeOutStart;          // +956
    unsigned long m_nFadeOutEnd;            // +960
    bool m_bFadeIn;                         // +964
    unsigned long m_nFadeInStart;           // +968
    unsigned long m_nFadeInEnd;             // +972
    CSoundCue m_cCutsceneCue;               // +976
    unsigned int m_nNumCutsceneLipLists;    // +1068
    BOOL m_bCutsceneSoundReady;              // +1072
    float m_fCutsceneSoundTime;             // +1076
    CCutsceneLipList* m_pCutsceneLipLists;  // +1080
    CCutsceneLipList* m_pCutsceneLipList;   // +1084, of the cutscene playing
    CEnvironmentalAudioPreset* m_pEnvironments; // +1088
    int m_nNumEnvironments;                 // +1092
    CEnvironmentalAudioPreset* m_pEnvironment; // +1096
    CExoArrayList<CSoundSet*> m_lSoundSets; // +1100
    CExoArrayList<CVOSoundBank*> m_lVOSoundBanks; // +1112
    int m_nReserved1124;                    // +1124, not named yet
    CSoundLimiter m_cSoundLimiter;          // +1128
    int m_nReserved1228;                    // +1228, not named yet
};

// A source of sounds in the world: the declaration the game objects need (48 bytes).
class CSoundSource
{
public:
    CSoundSource();

    // PC 0x006767D0
    virtual void UpdateMaxDistance(float fMaxDistance) { m_fMaxDistance = fMaxDistance; }
    virtual void AddSoundCue(CSoundCue* pCue);
    // PC 0x006767E0
    virtual CSoundCue* GetSoundCue(unsigned long nCue) { return m_pSoundCue; }
    virtual void RemoveSoundCue(unsigned long nCue);
    virtual void StopAllCues(BOOL bImmediate);
    virtual ~CSoundSource();
    virtual int HandleNotification(const _PCSoundCue* pCue, long nNotification);
    virtual void HandleMute(BOOL bMute);
    virtual BOOL GetCuesOutOfRangeMuted();
    virtual BOOL IsGameObject() { return FALSE; }
    virtual void SlowModePitchShift();
    virtual void Debug_NumberCuesPlaying(unsigned int* pPlaying, unsigned int* pTotal);

    void ClearVoice(BOOL bStop);
    BOOL GetWithinRangeOfListener();
    BOOL GetCueWithinRangeOfListener(CSoundCue* pCue);
    BOOL CheckNotication(const _PCSoundCue* pCue, long nNotification, CSoundCue* pSoundCue);
    void SetParameterControl(CSoundCue* pCue, CExoString sParameter, float fValue);
    void UpdatePosition(Vector vPosition);
    void CleanUp();
    void CalculateObstruction(BOOL bForce);
    BOOL AssignVoice();
    BOOL PlayCue(CSoundCue* pCue, const CExoString& sCue, unsigned long nFlags, float fVolume, BOOL bLoop);
    void PlayOneShotCue(const CExoString& sCue, unsigned long nFlags);
    void UnMuteSoundCue(CSoundCue* pCue);
    void StopCue(CSoundCue* pCue, BOOL bImmediate);

    BOOL m_bMuted;                           // +4
    CSoundVoice* m_pVoice;                  // +8
    float m_fMaxDistance;                   // +12
    int m_nVoice;                           // +16
    Vector m_vPosition;                     // +20
    CSoundCue* m_pSoundCue;                 // +32, the only cue of a plain source
    float m_fObstruction;                   // +36
    int m_nObstructionFade;                 // +40
    int m_nObstructionVolume;               // +44
};

extern CExoSound* g_pExoSound;
extern bool g_bMuteAllSounds;
extern bool EnvironmentalFXEnabled;
extern bool bPlayingWaitSounds;
extern BOOL g_bInConversation;

#endif

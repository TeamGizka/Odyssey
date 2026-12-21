#ifndef _EXOSOUND_H_
#define _EXOSOUND_H_

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Warriors/cobjectid.h"
#include <string.h>

#define SOUND_LIMITER_CATEGORIES 5
#define SOUND_LIMITER_ATTACK 1

#define SOUND_VOLUME_MUTE               -10000
#define SOUND_VOLUME_BOOST              600
#define SOUND_LOOP_FOREVER              0xFFFF

// The parameters of a playing cue
#define SOUND_PARAM_VOLUME              1
#define SOUND_PARAM_FREQUENCY           3
#define SOUND_PARAM_BASE_FREQUENCY      4
#define SOUND_PARAM_POSITION            6

class CSoundBank;
class CSoundCue;
class CCreature;
class CWaveBank;
class CLIP;
class CBIP;
class Vector;

struct CSoundLimiterCategory
{
    unsigned int* m_pnHistory;
    unsigned int m_nHistoryIndex;
    unsigned int m_nCount;
    unsigned int m_nHistorySize;
    unsigned int m_nLimit;
};

class CSoundLimiter
{
public:
    void Update();
    void Increment(unsigned int nCategory);
    BOOL UnderLimit_WithCreatureCheck(unsigned int nCategory, CCreature* pCreature);

    CSoundLimiterCategory m_aCategories[SOUND_LIMITER_CATEGORIES];
};

class CVOSoundBank
{
public:
    ~CVOSoundBank();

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
    CSoundBank* m_pSoundBank;
    CWaveBank* m_pWaveBank;
    unsigned int m_nReferences;
    unsigned int m_nReserved;
    unsigned __int64 m_nLastUsed;
};

struct _PCSoundCue;
class CSoundSource;

// The properties of a wave of a cue
struct CSoundProperties
{
    unsigned char m_pReserved0[20];         // +0, not named yet
    float m_fMaxDistance;                   // +20
    unsigned char m_pReserved24[276];       // +24, not named yet
    int m_nPitch;                           // +300
    unsigned char m_pReserved304[20];       // +304, not named yet
    int m_nLoopCount;                       // +324
    unsigned char m_pReserved328[16];       // +328, not named yet
    bool m_bBoostVolume;                    // +344, name inferred: the volume is raised by six decibels
    bool m_b3D;                             // +345, name inferred: the distance counts only then
};

// One of the variations of a cue (48 bytes)
struct CSoundVariation
{
    unsigned char m_pReserved0[36];         // +0, not named yet
    CSoundProperties* m_pProperties;        // +36
    unsigned char m_pReserved40[8];         // +40, not named yet
};

// What a cue of a sound bank is: its variations and its name
struct CSoundCueData
{
    unsigned char m_pReserved0[20];         // +0, not named yet
    int m_nNumVariations;                   // +20
    CSoundVariation* m_pVariations;         // +24
    unsigned char m_pReserved28[12];        // +28, not named yet
    CExoString m_sName;                     // +40
};

struct _PCSoundCue
{
    CSoundCueData* m_pCueData;              // +0
    CSoundVariation* m_pVariation;          // +4
    unsigned char m_pReserved8[4];          // +8, not named yet
    unsigned long m_nNotification;          // +12
    int m_nVolume;                          // +16
    bool m_bReserved20;                     // +20, not named yet
    bool m_bDelayed;                        // +21
};

// A cue that waits for its time
struct CSoundDelay
{
    unsigned char m_pReserved0[8];          // +0, not named yet
    _PCSoundCue* m_pCue;                    // +8
};

// The cues a sound bank holds
struct CSoundBankData
{
    unsigned char m_pReserved0[56];         // +0, not named yet
    CExoArrayList<_PCSoundCue*> m_lCues;    // +56
};

class CSoundBank
{
public:
    ~CSoundBank();

    BOOL ActivateSoundAndWaveBanks();
    BOOL SelectSoundVariation(unsigned int nCue, unsigned int nVariation);
    BOOL PlayCue(CSoundSource* pSource, unsigned int nCue, _PCSoundCue** ppCue, int bPaused, int bObstruction, unsigned int& nResult);
    void PlayOneShotCue(CSoundSource* pSource, unsigned int nCue, unsigned int nVariation, int bObstruction, unsigned int& nResult);
    void StopCue(_PCSoundCue* pCue);
    void RegisterCutsceneNotification(unsigned int nCue);
    void UnRegisterCutsceneNotification(unsigned int nCue);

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

    void* m_pXACTSoundBank;                 // +0
    unsigned char m_pReserved4[4];          // +4, not named yet
    CSoundBankData* m_pData;                // +8
    unsigned char m_pReserved12[4];         // +12, not named yet
    CExoString m_sName;                     // +16
    unsigned char m_pReserved28[8];         // +28, not named yet
};
void SoundLog(const char* szFormat, ...);
void SOUNDAPI_SetNotification(unsigned long nNotification, int nType, _PCSoundCue* pCue, void* pUserData);
unsigned int SOUNDAPI_GetParam(unsigned long nSound, int nParam);
void SOUNDAPI_SetParam(unsigned long nSound, int nParam, int nValue);
void SOUNDAPI_Set3DParam(unsigned long nSound, int nParam, float fX, float fY, float fZ, int nFlags);
class CWaveBank
{
public:
    ~CWaveBank();
    unsigned char m_pReserved0[32];         // +0, not named yet
    int m_bPrepared;                        // +32, the voice data is ready to play
};

// A cue of the sound banks by name
class CSoundCueBank
{
public:
    ~CSoundCueBank();

    unsigned char m_pReserved0[4];          // +0, not named yet
    unsigned int m_nCue;                    // +4
    unsigned int m_nSoundBank;              // +8
    unsigned char m_pReserved12[8];         // +12, not named yet
    int m_nNumVariations;                   // +20
    CSoundVariation* m_pVariations;         // +24
    unsigned char m_pReserved28[24];        // +28, not named yet
    float m_fMaxDistance;                   // +52
    int m_bLooping;                         // +56
};

struct CSoundVoice;

class CExoSound
{
public:
    void AcquireVOSoundBank(const CExoString& sConversation, CVOSoundBank** ppVOSoundBank);
    void UnacquireVOSoundBank(CVOSoundBank** ppVOSoundBank);
    void PlayVOCue(CVOSoundBank* pVOSoundBank, CSoundCue* pSoundCue, const CExoString& sVoiceOver);
    void PlayCutsceneAudio(const CExoString& sSoundCue);
    void UnacquireSoundSet(CSoundSet** ppSoundSet);
    BOOL AcquireSoundSet(const CExoString& sSoundSet, CSoundSet** ppSoundSet);
    void DoXACTWork();
    void ActivateUpdateThread();
    void DeactivateUpdateThread();
    void SetListenerPosition(Vector vPosition);
    void SetListenerVolume(float fVolume);
    CSoundCueBank* GetSoundCueBank(const CExoString& sCue);
    void SetParameter(CSoundCue* pCue, CExoString sParameter, float fValue, unsigned short nTime);
    CSoundBank* GetSoundBank(unsigned int nSoundBank);
    void InitMusic(int bMiniGame);
    BOOL Play2DCue(CSoundCue* pCue, const CExoString& sCue, unsigned int nFlags, int bPaused, int bLooping);
    BOOL Play3DCue(CSoundCue* pCue, const CExoString& sCue, Vector vPosition, unsigned int nFlags);
    void LoadCutsceneLipList(const CExoString& sArea);
    void ActivateSlowMode(float fPitch, int bFade, int bImmediate);
    BOOL ActivateSoundBank(const CExoString& sBank, int bActivate);
    BOOL ActivateWaveBank(const CExoString& sBank, int bActivate);
    void DeactivateSlowMode(int bFade, int bImmediate);
    void Pause(int bAll);
    void Resume();
    void Play2DOneShotCue(const CExoString& sCue, unsigned long nFlags);
    void Play3DOneShotCue(const CExoString& sCue, Vector vPosition, unsigned long nFlags);
    void SetMusicState(unsigned short nState, int bImmediate, int bForce);
    void SetNormalMusicState(unsigned short nState);
    void SetCombatMusicState(unsigned short nState);
    // PC 0x004E5FA0
    void StartMusic() { SetMusicState(m_nMusicState, FALSE, FALSE); }
    void SetEnvironment(int nEnvironment);
    void SetSoundFXVolume(float fVolume);
    void SetMusicVolume(float fVolume);
    void SetSliderVolume(float fVolume);
    void SetVoiceVolume(float fVolume);
    BOOL LoadLip(const CExoString& sLip, int nLanguage, CLIP** ppLip, CBIP** ppBip);
    void GetCutsceneLip(unsigned int nLip, CLIP** ppLip, CBIP** ppBip, CExoString* pSpeaker);
    void Stop2DCue(CSoundCue* pCue, int bImmediate);
    void RemoveFromMutedLoopingList(CSoundSource* pSource);
    void AddToMutedLoopingList(CSoundSource* pSource);
    CSoundVoice* GetFreeVoice();
    // PC 0x00676770
    Vector GetListenerPosition() { return m_vListenerPosition; }

    unsigned char m_pReserved0[544];        // +0, not named yet
    CExoArrayList<CSoundDelay*> m_lDelayedCues; // +544
    unsigned char m_pReserved556[52];       // +556, not named yet
    int m_bAudioStarted;                    // +608
    unsigned char m_pReserved612[4];        // +612, not named yet
    Vector m_vListenerPosition;             // +616
    unsigned char m_pReserved628[52];       // +628, not named yet
    unsigned short m_nNormalMusicState;     // +680
    unsigned char m_pReserved682[42];       // +682, not named yet
    int m_bObstruction;                     // +724
    unsigned char m_pReserved728[12];       // +728, not named yet
    float m_fSlowModePitch;                 // +740
    unsigned char m_pReserved744[8];        // +744, not named yet
    unsigned short m_nMusicState;           // +752
    unsigned short m_nCombatMusicState;     // +754
    unsigned char m_pReserved756[24];       // +756, not named yet
    int m_bDisableMusicStateChanges;        // +780
    unsigned char m_pReserved784[28];       // +784, not named yet
    int m_nObstructionVolume;               // +812
    unsigned char m_pReserved816[12];       // +816, not named yet
    int m_nObstructionStep;                 // +828
    unsigned char m_pReserved832[296];      // +832, not named yet
    CSoundLimiter m_cSoundLimiter;          // +1128
};

struct _PCSoundCue;


// A sound cue: the declaration the game objects need (92 bytes).
class CSoundCue
{
public:
    CSoundCue();
    ~CSoundCue();

    void Init();
    void Stop(int bImmediate);
    float GetMaxDistance(int* pOutOfRange);
    void Mute();
    void SetPosition(Vector vPosition);
    BOOL LoadLip(int bNext);
    void StartLipSync();
    void DeleteLip();
    void GetNextCutsceneLip();

    CSoundSource* m_pSource;                // +0
    CSoundBank* m_pSoundBank;               // +4
    _PCSoundCue* m_pCue;                    // +8
    unsigned int m_nCue;                    // +12
    int m_bStarting;                        // +16, name inferred: tested with m_bPlaying before a cue is played
    int m_bMuted;                           // +20
    int m_bPlaying;                         // +24
    unsigned int m_nSourceIndex;            // +28, its place in the cues of its source
    CVOSoundBank* m_pVOSoundBank;           // +32
    int m_nReserved36;                      // +36, not named yet
    unsigned int m_nVariation;              // +40
    unsigned long m_nSpeakerId;             // +44
    CExoString m_sLip;                      // +48
    int m_nLanguage;                        // +60, name inferred: goes with the name of the lip data
    int m_bCutsceneNotification;            // +64
    unsigned int m_nCutsceneLip;            // +68
    CLIP* m_pLip;                           // +72
    CBIP* m_pBip;                           // +76
    CLIP* m_pNextLip;                       // +80
    CBIP* m_pNextBip;                       // +84
    int m_bNextLip;                         // +88
};

// The voice a source plays through
struct CSoundVoice
{
    CSoundSource* m_pSoundSource;           // +0
};

// A source of sounds in the world: the declaration the game objects need (48 bytes).
class CSoundSource
{
public:
    CSoundSource();

    virtual void UpdateMaxDistance(float fMaxDistance);
    virtual void AddSoundCue(CSoundCue* pCue);
    virtual CSoundCue* GetSoundCue(unsigned long nCue);
    virtual void RemoveSoundCue(unsigned long nCue);
    virtual void StopAllCues(int bImmediate);
    virtual ~CSoundSource();
    virtual int HandleNotification(const _PCSoundCue* pCue, long nNotification);
    virtual void HandleMute(int bMute);
    virtual BOOL GetCuesOutOfRangeMuted();
    virtual BOOL IsGameObject();
    virtual void SlowModePitchShift();
    virtual void Debug_NumberCuesPlaying(unsigned int* pPlaying, unsigned int* pTotal);

    void ClearVoice(int bStop);
    BOOL GetWithinRangeOfListener();
    BOOL GetCueWithinRangeOfListener(CSoundCue* pCue);
    BOOL CheckNotication(const _PCSoundCue* pCue, long nNotification, CSoundCue* pSoundCue);
    void SetParameterControl(CSoundCue* pCue, CExoString sParameter, float fValue);
    void UpdatePosition(Vector vPosition);
    void CleanUp();
    void CalculateObstruction(int bForce);
    BOOL AssignVoice();
    BOOL PlayCue(CSoundCue* pCue, const CExoString& sCue, unsigned long nFlags, float fVolume, int bLoop);
    void PlayOneShotCue(const CExoString& sCue, unsigned long nFlags);
    void UnMuteSoundCue(CSoundCue* pCue);
    void StopCue(CSoundCue* pCue, int bImmediate);

    int m_bMuted;                           // +4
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

#endif

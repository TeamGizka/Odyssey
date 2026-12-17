#ifndef _EXOSOUND_H_
#define _EXOSOUND_H_

#include "exobase.h"

#define SOUND_LIMITER_CATEGORIES 5
#define SOUND_LIMITER_ATTACK 1

class CSoundBank;
class CCreature;
class CWaveBank;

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

class CSoundBank
{
public:
    ~CSoundBank();
};

class CWaveBank
{
public:
    ~CWaveBank();
};

class CExoSound
{
public:
    void UnacquireVOSoundBank(CVOSoundBank** ppVOSoundBank);
    void UnacquireSoundSet(CSoundSet** ppSoundSet);
    void ActivateSlowMode(float fPitch, int bFade, int bImmediate);
    void DeactivateSlowMode(int bFade, int bImmediate);
    void Pause(int bAll);
    void Resume();
    void Play2DOneShotCue(const CExoString& sCue, unsigned long nFlags);

    unsigned char m_pReserved0[780];        // +0, not named yet
    int m_bDisableMusicStateChanges;        // +780
    unsigned char m_pReserved784[344];      // +784, not named yet
    CSoundLimiter m_cSoundLimiter;          // +1128
};

struct _PCSoundCue;
class Vector;

// A sound cue: the declaration the game objects need (92 bytes); members not declared yet.
class CSoundCue
{
public:
    CSoundCue();
    ~CSoundCue();

    unsigned char m_pReserved0[24];         // +0, not named yet
    int m_bPlaying;                         // +24
    unsigned char m_pReserved28[64];        // +28, not named yet
};

// A source of sounds in the world: the declaration the game objects need (48 bytes).
class CSoundSource
{
public:
    CSoundSource();

    virtual void UpdateMaxDistance(float fMaxDistance);
    virtual int AddSoundCue(CSoundCue* pCue);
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
    void UpdatePosition(Vector vPosition);
    void CleanUp();
    void CalculateObstruction(int bForce);
    BOOL AssignVoice();
    BOOL PlayCue(CSoundCue* pCue, const CExoString& sCue, unsigned long nFlags, float fVolume, int bLoop);
    void PlayOneShotCue(const CExoString& sCue, unsigned long nFlags);
    void UnMuteSoundCue(CSoundCue* pCue);
    void StopCue(CSoundCue* pCue, int bImmediate);

    unsigned char m_pData[44];
};

extern CExoSound* g_pExoSound;

#endif

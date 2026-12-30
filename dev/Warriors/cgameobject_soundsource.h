#ifndef _CGAMEOBJECT_SOUNDSOURCE_H_
#define _CGAMEOBJECT_SOUNDSOURCE_H_

#include "exobase.h"
#include "../exosound/exosound.h"

// The entries of a sound set, the rows of soundset.2da
#define SOUNDSET_ENTRY_INVALID                      0
#define SOUNDSET_ENTRY_ATTACK                       1
#define SOUNDSET_ENTRY_BATTLECRY                    2
#define SOUNDSET_ENTRY_DEAD                         3
#define SOUNDSET_ENTRY_HIT                          4
#define SOUNDSET_ENTRY_SELECT                       5
#define SOUNDSET_ENTRY_BORED                        6
#define SOUNDSET_ENTRY_CHI                          7
#define SOUNDSET_ENTRY_FOCUS                        9
#define SOUNDSET_ENTRY_HEAL                         10
#define SOUNDSET_ENTRY_LOWHP                        11
#define SOUNDSET_ENTRY_POISONED                     12
#define SOUNDSET_ENTRY_KNOCKBACK                    13
#define SOUNDSET_ENTRY_EVADE                        14
#define SOUNDSET_ENTRY_RESIST                       16
#define SOUNDSET_ENTRY_FIRE                         17
#define SOUNDSET_ENTRY_PARALYZE                     18
#define SOUNDSET_ENTRY_PUKE                         19
#define SOUNDSET_ENTRY_FEAR                         20
#define SOUNDSET_ENTRY_VICTORY                      21
#define SOUNDSET_ENTRY_FOLLOWER_CONCERNED           22
#define SOUNDSET_ENTRY_FOLLOWER_ENDOFBATTLE         23
#define SOUNDSET_ENTRY_FOLLOWER_PLAYERDIED          24
#define SOUNDSET_ENTRY_FOLLOWER_STARTOFBATTLE       25
#define SOUNDSET_ENTRY_FOLLOWER_SUCCESSFULKILL      26
#define SOUNDSET_ENTRY_FOLLOWER_PLAYERSPECIALMOVE   27
#define SOUNDSET_ENTRY_ATTACK_NOEFFECTGIVEN         28
#define SOUNDSET_ENTRY_ATTACK_NOEFFECTRECEIVED      29
#define SOUNDSET_ENTRY_CRITICALHIT                  30

class CGameObject;
class CResGFF;
class CResStruct;

///////////////////////////////////////////////////////////////////////////////
//  CGameObject_SoundSource
//
//  The sound part of a game object: its sound set and the cues it plays.
///////////////////////////////////////////////////////////////////////////////

class CGameObject_SoundSource : public CSoundSource
{
public:
    CGameObject_SoundSource();

    virtual void UpdateMaxDistance(float fMaxDistance);
    virtual void AddSoundCue(CSoundCue* pCue);
    virtual CSoundCue* GetSoundCue(unsigned long nCue);
    virtual void RemoveSoundCue(unsigned long nCue);
    virtual void StopAllCues(BOOL bFade);
    virtual ~CGameObject_SoundSource();
    virtual BOOL HandleNotification(const _PCSoundCue* pCue, long nNotification);
    virtual void HandleMute(BOOL bUnmute);
    virtual BOOL GetCuesOutOfRangeMuted();
    virtual void SlowModePitchShift();
    virtual void Debug_NumberCuesPlaying(unsigned long* pPlaying, unsigned long* pTotal);

    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);

    void UpdatePosition();
    BOOL SetSoundSet(const CExoString& sSoundSet);
    void DisableSoundSet(unsigned long nDisable);
    void PlaySoundSet(const CExoString& sEntry, BOOL bInterrupt, int nPriority);
    void PlaySoundSet(int nEntry);
    BOOL PlayVOCue(CVOSoundBank* pVOSoundBank, CSoundCue* pCue, const CExoString& sCue, int* pOutOfRange);
    CSoundCue* PublicGetSoundCue(unsigned long nCue);
    int GetNumSoundCues();
    virtual BOOL IsGameObject() { return TRUE; }

    CGameObject* m_pParent;
    CSoundSet* m_pSoundSet;
    CExoArrayList<CSoundCue*> m_lSoundCues;
    CSoundCue m_cSoundSetCue;
    CSoundCue m_cVoiceCue;
    CSoundCue m_cOneShotCue;
    int m_nSoundSetPriority;                // +344, of the sound set entry playing
    int m_nSoundSetMask;                    // +348, the sound set entries allowed, one bit each
};

#endif

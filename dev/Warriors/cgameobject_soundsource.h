#ifndef _CGAMEOBJECT_SOUNDSOURCE_H_
#define _CGAMEOBJECT_SOUNDSOURCE_H_

#include "exobase.h"
#include "../exosound/exosound.h"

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
    virtual int AddSoundCue(CSoundCue* pCue);
    virtual CSoundCue* GetSoundCue(unsigned long nCue);
    virtual void RemoveSoundCue(unsigned long nCue);
    virtual void StopAllCues(int bImmediate);
    virtual ~CGameObject_SoundSource();
    virtual int HandleNotification(const _PCSoundCue* pCue, long nNotification);
    virtual void HandleMute(int bMute);
    virtual BOOL GetCuesOutOfRangeMuted();
    virtual void SlowModePitchShift();
    virtual void Debug_NumberCuesPlaying(unsigned int* pPlaying, unsigned int* pTotal);

    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);

    void UpdatePosition();
    BOOL SetSoundSet(const CExoString& sSoundSet);
    void DisableSoundSet(unsigned long nDisable);
    void PlaySoundSet(const CExoString& sEntry, int bInterrupt, int nPriority);
    void PlaySoundSet(int nEntry);
    BOOL PlayVOCue(CVOSoundBank* pBank, CSoundCue* pCue, const CExoString& sCue, int* pPlaying);
    CSoundCue* PublicGetSoundCue(unsigned long nCue);

    int GetNumSoundCues()
    {
        return m_lSoundCues.num;
    }

    CGameObject* m_pParent;
    CSoundSet* m_pSoundSet;
    CExoArrayList<CSoundCue*> m_lSoundCues;
    CSoundCue m_cSoundSetCue;
    CSoundCue m_cVoiceCue;
    CSoundCue m_cOneShotCue;
    int m_nSoundSetDisabled;
    int m_nLastSoundSetEntry;
};

#endif

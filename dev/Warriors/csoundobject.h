#ifndef _CSOUNDOBJECT_H_
#define _CSOUNDOBJECT_H_

#include "cgameobject.h"
#include "cgameobject_positional.h"
#include "cgameobject_soundsource.h"

class CArtPlaceable;

///////////////////////////////////////////////////////////////////////////////
//  CSoundObject
//
//  A sound placed in an area (576 bytes). Activating the object plays its
//  sound cue.
///////////////////////////////////////////////////////////////////////////////

class CSoundObject : public CGameObject
{
public:
    CSoundObject();
    virtual ~CSoundObject();

    virtual void Clean();
    virtual void Init();
    virtual void Update();
    virtual BOOL AIUpdate() { return TRUE; }
    virtual CSoundObject* AsCSoundObject() { return this; }
    virtual BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    virtual BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    virtual CGameObject_Positional* GetCGameObject_Positional() { return &m_cPositional; }
    virtual CGameObject_SoundSource* GetCGameObject_SoundSource() { return &m_cSoundSource; }
    virtual void CreateStaticCResObject();
    virtual void EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData,
                              unsigned long nCalendarDay, unsigned long nTimeOfDay);
    virtual void Activate();

    void SetPosition(const Vector& vPosition);
    void Stop();
    void EnableVisualization(int);
    void UpdateTimeOfDay();

    CGameObject_Positional m_cPositional;   // +64
    CGameObject_SoundSource m_cSoundSource; // +104
    BOOL m_bActive;                          // +456
    float m_fVolume;                        // +460
    CExoString m_sSoundCue;                 // +464
    CSoundCue m_cSoundCue;                  // +476
    BOOL m_bShowDebugModel;                  // +568
    CArtPlaceable* m_pDebugModel;           // +572
};

#endif

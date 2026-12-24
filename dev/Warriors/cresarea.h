#ifndef _CRESAREA_H_
#define _CRESAREA_H_

#include "cresstaticfile.h"
#include "ctriggergeometry.h"

///////////////////////////////////////////////////////////////////////////////
//  CAmbientSound
//
//  A sound cue of a sound environment (20 bytes).
///////////////////////////////////////////////////////////////////////////////

class CAmbientSound
{
public:
    CAmbientSound()
    {
        m_bActive = TRUE;
        m_bAttenuate = TRUE;
    }

    CExoString GetSoundCue() { return m_sSoundCue; }

    CExoString m_sSoundCue;                 // +0
    BOOL m_bAttenuate;                      // +12
    BOOL m_bActive;                         // +16
};

///////////////////////////////////////////////////////////////////////////////
//  CSoundEnvironment
//
//  The music, reverb and ambient sounds of a room of the area (40 bytes).
///////////////////////////////////////////////////////////////////////////////

class CSoundEnvironment
{
public:
    CSoundEnvironment()
    {
        m_pAmbientSounds = NULL;
        m_nAmbientSounds = 0;
    }
    ~CSoundEnvironment();

    CAmbientSound* GetAmbientSound(unsigned int nSound)
    {
        if (nSound < (unsigned int)m_nAmbientSounds)
        {
            return &m_pAmbientSounds[nSound];
        }
        return NULL;
    }
    int GetNumAmbientSounds() { return m_nAmbientSounds; } // name inferred

    CExoString m_sRoomName;                 // +0
    int m_nMusicState;                      // +12
    int m_nCombatMusicState;                // +16
    int m_nReserved20;                      // +20, not named yet
    int m_nReverb;                          // +24
    float m_fAttenuation;                   // +28
    CAmbientSound* m_pAmbientSounds;        // +32
    int m_nAmbientSounds;                   // +36
};

///////////////////////////////////////////////////////////////////////////////
//  CSoundEnvironmentTrigger
//
//  An outline that selects a sound environment (36 bytes).
///////////////////////////////////////////////////////////////////////////////

class CSoundEnvironmentTrigger
{
public:
    CTriggerGeometry m_cGeometry;           // +0
    unsigned long m_nIndex;                 // +32, the sound environment
};

///////////////////////////////////////////////////////////////////////////////
//  CResArea
//
//  The template resource of an area (ARE, 336 bytes).
///////////////////////////////////////////////////////////////////////////////

class CResArea : public CResStaticFile
{
public:
    CResArea() {}
    virtual ~CResArea();
    virtual BOOL ParseFile(void* pData);

    CResStaticScriptArray m_cScripts;       // +160
    CResRef m_cLayout;                      // +280
    CResRef m_cAreaMap;                     // +296
    int m_nAreaMapHeight;                   // +312
    int m_nAreaMapWidth;                    // +316
    CSoundEnvironment* m_pSoundEnvironments;            // +320
    int m_nSoundEnvironments;                           // +324
    CSoundEnvironmentTrigger* m_pEnvironmentTriggers;   // +328
    int m_nEnvironmentTriggers;                         // +332
};

#endif

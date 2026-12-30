#ifndef _CRESAREA_H_
#define _CRESAREA_H_

#include "cresstaticfile.h"
#include "ctriggergeometry.h"

//
//
//
//
//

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

//
//
//
//
//

class CSoundEnvironment
{
public:
    CSoundEnvironment();
    ~CSoundEnvironment();

    CAmbientSound* GetAmbientSound(unsigned int nSound)
    {
        if (nSound < (unsigned int)m_nAmbientSounds)
        {
            return &m_pAmbientSounds[nSound];
        }
        return NULL;
    }
    unsigned int GetNumAmbientSounds() { return m_nAmbientSounds; }

    CExoString m_sRoomName;                 // +0
    int m_nMusicState;                      // +12
    int m_nCombatMusicState;                // +16
    int m_nMusicDelay;                      // +20
    int m_nReverb;                          // +24
    float m_fAttenuation;                   // +28
    CAmbientSound* m_pAmbientSounds;        // +32
    unsigned int m_nAmbientSounds;          // +36
};

//
//
//
//
//

class CSoundEnvironmentTrigger
{
public:
    CTriggerGeometry m_cGeometry;           // +0
    unsigned long m_nIndex;                 // +32
};

//
//
//
//
//

class CResArea : public CResStaticFile
{
public:
    virtual ~CResArea();
    virtual BOOL ParseFile(void* pData);

    CResStaticScriptArray m_cScripts;                   // +160
    CResRef m_cLayout;                                  // +280
    CResRef m_cAreaMap;                                 // +296
    int m_nAreaMapHeight;                               // +312
    int m_nAreaMapWidth;                                // +316
    CSoundEnvironment* m_pSoundEnvironments;            // +320
    int m_nSoundEnvironments;                           // +324
    CSoundEnvironmentTrigger* m_pEnvironmentTriggers;   // +328
    int m_nEnvironmentTriggers;                         // +332
};

#endif

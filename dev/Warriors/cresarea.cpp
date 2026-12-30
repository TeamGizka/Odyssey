///////////////////////////////////////////////////////////////////////////////
//  cresarea.cpp
//
//  The template resource of an area (ARE): its layout, scripts, sound
//  environments and the outlines that select them.
///////////////////////////////////////////////////////////////////////////////

#include "cresarea.h"
#include "carea.h"

// PC 0x004A67E0
CResArea::~CResArea()
{
    if (m_pSoundEnvironments)
    {
        delete[] m_pSoundEnvironments;
        m_pSoundEnvironments = NULL;
        m_nSoundEnvironments = 0;
    }
    if (m_pEnvironmentTriggers)
    {
        delete[] m_pEnvironmentTriggers;
        m_pEnvironmentTriggers = NULL;
    }
    m_nEnvironmentTriggers = 0;
}

// PC 0x004A6130
BOOL CResArea::ParseFile(void* pData)
{
    BOOL bSuccess;
    CResStruct cTopLevel;
    CResStruct cScripts;
    BOOL bLoaded = m_bLoaded;
    if (!bLoaded)
    {
        return FALSE;
    }
    if (!GetTopLevelStruct(&cTopLevel))
    {
        return FALSE;
    }
    m_cLayout = ReadFieldCResRef(&cTopLevel, "Layout", bSuccess, "");

    if (!bSuccess)
    {
        return FALSE;
    }
    if (!GetStructFromStruct(&cScripts, &cTopLevel, "Scripts"))
    {
        return FALSE;
    }
    bSuccess = m_cScripts.SetScript(SCRIPT_AREA_ON_CREATE, this, &cScripts, "OnCreate");
    bSuccess = m_cScripts.SetScript(SCRIPT_AREA_ON_USER_DEFINED, this, &cScripts, "OnUserDefined");
    bSuccess = m_cScripts.SetScript(SCRIPT_AREA_ON_HEARTBEAT, this, &cScripts, "OnHeartBeat");

    // The sound environments: the first is the whole area's, the music of
    // the others defaults to it
    CResList cList;
    CResStruct cElement;
    m_nSoundEnvironments = 0;
    m_pSoundEnvironments = NULL;
    if (GetList(&cList, &cTopLevel, "SoundEnvironment"))
    {
        m_nSoundEnvironments = GetListCount(&cList);
        if (m_nSoundEnvironments)
        {
            m_pSoundEnvironments = new CSoundEnvironment[m_nSoundEnvironments];
        }
        for (int nEnvironment = 0; nEnvironment < m_nSoundEnvironments; nEnvironment++)
        {
            GetListElement(&cElement, &cList, nEnvironment);
            m_pSoundEnvironments[nEnvironment].m_sRoomName = ReadFieldCExoString(&cElement, "RoomName", bSuccess, "");
            m_pSoundEnvironments[nEnvironment].m_nMusicState = ReadFieldINT(&cElement, "MusicState", bSuccess, 0);
            m_pSoundEnvironments[nEnvironment].m_nCombatMusicState = ReadFieldINT(&cElement, "CombatMusicState", bSuccess, 0);
            if (nEnvironment != 0)
            {
                if (m_pSoundEnvironments[nEnvironment].m_nMusicState == 0)
                {
                    m_pSoundEnvironments[nEnvironment].m_nMusicState = m_pSoundEnvironments[0].m_nMusicState;
                }
                if (m_pSoundEnvironments[nEnvironment].m_nCombatMusicState == 0)
                {
                    m_pSoundEnvironments[nEnvironment].m_nCombatMusicState = m_pSoundEnvironments[0].m_nCombatMusicState;
                }
            }
            m_pSoundEnvironments[nEnvironment].m_nReverb = ReadFieldINT(&cElement, "Reverb", bSuccess, 0);
            m_pSoundEnvironments[nEnvironment].m_fAttenuation = ReadFieldFLOAT(&cElement, "Attenuation", bSuccess, 0.0f);
            m_pSoundEnvironments[nEnvironment].m_nAmbientSounds = 0;
            m_pSoundEnvironments[nEnvironment].m_pAmbientSounds = NULL;

            CResList cSounds;
            CResStruct cSound;
            m_pSoundEnvironments[nEnvironment].m_nAmbientSounds = 0;
            if (GetList(&cSounds, &cElement, "AmbientSoundsLis"))
            {
                m_pSoundEnvironments[nEnvironment].m_nAmbientSounds = GetListCount(&cSounds);
                m_pSoundEnvironments[nEnvironment].m_pAmbientSounds = NULL;
                if (m_pSoundEnvironments[nEnvironment].m_nAmbientSounds)
                {
                    m_pSoundEnvironments[nEnvironment].m_pAmbientSounds = new CAmbientSound[m_pSoundEnvironments[nEnvironment].m_nAmbientSounds];
                }
                else
                {
                    m_pSoundEnvironments[nEnvironment].m_pAmbientSounds = NULL;
                }

                for (unsigned long nSound = 0; nSound < m_pSoundEnvironments[nEnvironment].m_nAmbientSounds; nSound++)
                {
                    GetListElement(&cSound, &cSounds, nSound);
                    m_pSoundEnvironments[nEnvironment].m_pAmbientSounds[nSound].m_sSoundCue = ReadFieldCExoString(&cSound, "SoundCue", bSuccess, "");
                    m_pSoundEnvironments[nEnvironment].m_pAmbientSounds[nSound].m_bActive = ReadFieldBYTE(&cSound, "Active", bSuccess, 1);
                    m_pSoundEnvironments[nEnvironment].m_pAmbientSounds[nSound].m_bAttenuate = ReadFieldBYTE(&cSound, "Attenuate", bSuccess, 1);
                }
            }
            else
            {
                m_pSoundEnvironments[nEnvironment].m_pAmbientSounds = NULL;
                m_pSoundEnvironments[nEnvironment].m_nAmbientSounds = 0;
            }
        }
    }

    // The outlines that select a sound environment
    m_nEnvironmentTriggers = 0;
    m_pEnvironmentTriggers = NULL;
    if (GetList(&cList, &cTopLevel, "EnvironmentList"))
    {
        m_nEnvironmentTriggers = GetListCount(&cList);
        if (m_nEnvironmentTriggers)
        {
            m_pEnvironmentTriggers = new CSoundEnvironmentTrigger[m_nEnvironmentTriggers];
        }
        for (unsigned long nTrigger = 0; nTrigger < m_nEnvironmentTriggers; nTrigger++)
        {
            GetListElement(&cElement, &cList, nTrigger);
            m_pEnvironmentTriggers[nTrigger].m_nIndex = ReadFieldDWORD(&cElement, "Index", bSuccess, 0);
            m_pEnvironmentTriggers[nTrigger].m_cGeometry.Load(this, &cElement);
        }
    }

    m_nAreaMapWidth = ReadFieldINT(&cTopLevel, "AreaMapWidth", bSuccess, 512);
    m_nAreaMapHeight = ReadFieldINT(&cTopLevel, "AreaMapHeight", bSuccess, 256);
    m_cAreaMap = ReadFieldCResRef(&cTopLevel, "AreaMap", bSuccess, "");
    return TRUE;
}

// PC 0x004A6090
CSoundEnvironment::CSoundEnvironment()
{
    m_pAmbientSounds = NULL;
    m_nAmbientSounds = 0;
}

// PC 0x004A60B0
CSoundEnvironment::~CSoundEnvironment()
{
    delete[] m_pAmbientSounds;
    m_pAmbientSounds = NULL;
}

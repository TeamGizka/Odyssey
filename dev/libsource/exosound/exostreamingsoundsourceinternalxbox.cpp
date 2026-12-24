#include "exosoundinternal.h"
#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const int MAX_VOLUME = 127;

BOOL CExoStreamingSoundSourceInternal::IsPlaying()  // Xbox 0x00168B80
{
    return m_pStream->m_bPlaying;
}

BOOL CExoStreamingSoundSourceInternal::GetPlayFailed()  // Xbox 0x00168B90
{
    return m_pStream->m_bPlayFailed;
}

BOOL CExoStreamingSoundSourceInternal::IsDone()  // Xbox 0x00168B90
{
    return m_pStream->m_bPlayFailed;
}

BOOL CExoStreamingSoundSourceInternal::GetHasStartedStreaming()  // Xbox 0x00168BA0
{
    if (m_pStream != NULL)
    {
        return m_pStream->m_bHasStartedStreaming;
    }
    return FALSE;
}

CExoStreamingSoundSourceInternal::CExoStreamingSoundSourceInternal(CExoSoundInternal* pSoundInternal, BOOL bReservedStream)  // Xbox 0x00168BB0
{
    m_pSoundInternal = pSoundInternal;
    m_b3D = FALSE;
    m_bLooping = FALSE;
    m_bReservedStream = FALSE;
    m_nVolume = MAX_VOLUME;
    m_nPriorityGroup = CPriorityGroup::MUSIC_GROUP;
    m_pStream = NULL;
    m_pStream = new CExoXboxStream(pSoundInternal);
    m_nSourceId = m_pStream->m_nSourceId;
    m_vObstructionListenerPosition = Vector();
    m_nObstructionTime = 0;
    m_bStreamingMusicForMovie = FALSE;
    m_fOcclusion = 0.0f;
}

CExoStreamingSoundSourceInternal::~CExoStreamingSoundSourceInternal()  // Xbox 0x00168C70
{
    BOOL bPlaying = m_pStream->m_bPlaying;

    m_pSoundInternal->RemoveFromStreamingList(this);
    if (!bPlaying)
    {
        m_pStream->m_nMagic = bPlaying;
        if (m_pStream != NULL)
        {
            delete m_pStream;
        }
        m_pStream = NULL;
    }
    else
    {
        CExoXboxStreamCommand cCommand;
        cCommand.m_pStream = m_pStream;
        cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_DELETE;
        GetSoundInternal()->m_pStreamManager->QueueCommand(cCommand);
    }
}

void CExoStreamingSoundSourceInternal::SetLooping(BOOL bLooping)  // Xbox 0x00168D80
{
    BOOL bPlaying = m_pStream->m_bPlaying;
    m_bLooping = bLooping;
    if (!bPlaying)
    {
        m_pStream->SetLooping(bLooping);
        return;
    }

    CExoXboxStreamCommand cCommand;
    cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_SET_LOOPING;
    cCommand.m_pStream = m_pStream;
    if (bLooping)
    {
        cCommand.m_fParam1 = 1.0f;
    }
    GetSoundInternal()->m_pStreamManager->QueueCommand(cCommand);
}

void CExoStreamingSoundSourceInternal::Set3D(BOOL b3D)  // Xbox 0x00168E70
{
    BOOL bStopped = m_pStream->m_bStopped;
    BOOL bPlaying = m_pStream->m_bPlaying;

    if (bStopped)
    {
        m_b3D = b3D;
        if (!bPlaying)
        {
            m_pStream->Set3D(b3D);
            return;
        }

        CExoXboxStreamCommand cCommand;
        cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_SET_3D;
        cCommand.m_pStream = m_pStream;
        if (b3D)
        {
            cCommand.m_fParam1 = 1.0f;
        }
        GetSoundInternal()->m_pStreamManager->QueueCommand(cCommand);
    }
}

void CExoStreamingSoundSourceInternal::SetDistance(float fMaxVolumeDist, float fMinVolumeDist)  // Xbox 0x00168F30
{
    CExoXboxStream* pStream = m_pStream;
    BOOL bPlaying = pStream->m_bPlaying;
    m_fMaxVolumeDist = fMaxVolumeDist;
    m_fMinVolumeDist = fMinVolumeDist;
    if (!bPlaying)
    {
        pStream->m_fMaxVolumeDist = fMaxVolumeDist;
        pStream->m_fMinVolumeDist = fMinVolumeDist;
    }
}

void CExoStreamingSoundSourceInternal::SetVolume(unsigned char nVolume, BOOL bFade, float fScale)  // Xbox 0x00168F70
{
    BOOL bPlaying = m_pStream->m_bPlaying;

    if (!bFade)
    {
        m_nVolume = nVolume;
    }
    if (!bPlaying)
    {
        m_pStream->SetVolume(nVolume, bFade, fScale, FALSE);
        return;
    }

    CExoXboxStreamCommand cCommand;
    cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_SET_VOLUME;
    cCommand.m_pStream = m_pStream;
    cCommand.m_fParam1 = (float)nVolume;
    if (bFade)
    {
        cCommand.m_fParam2 = 1.0f;
    }
    cCommand.m_fParam3 = fScale;
    GetSoundInternal()->m_pStreamManager->QueueCommand(cCommand);
}

void CExoStreamingSoundSourceInternal::Stop(BOOL bCloseStream)  // Xbox 0x00169090
{
    BOOL bPlaying = m_pStream->m_bPlaying;

    m_pSoundInternal->RemoveFromStreamingList(this);
    if (!bPlaying)
    {
        m_pStream->Stop(bPlaying);
        return;
    }

    CExoXboxStreamCommand cCommand;
    cCommand.m_pStream = m_pStream;
    cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_STOP;
    GetSoundInternal()->m_pStreamManager->QueueCommand(cCommand);
}

void CExoStreamingSoundSourceInternal::FadeAndStop(unsigned long nFadeTime)  // Xbox 0x00169180
{
    BOOL bPlaying = m_pStream->m_bPlaying;
    if (bPlaying)
    {
        CExoXboxStreamCommand cCommand;
        cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_FADE_AND_STOP;
        cCommand.m_fParam1 = (float)nFadeTime;
        cCommand.m_pStream = m_pStream;
        GetSoundInternal()->m_pStreamManager->QueueCommand(cCommand);
    }
    m_nFadeDuration = nFadeTime;
}

void CExoStreamingSoundSourceInternal::Pause()  // Xbox 0x00169270
{
    BOOL bPlaying = m_pStream->m_bPlaying;
    if (!bPlaying)
    {
        m_pStream->Pause();
        return;
    }

    CExoXboxStreamCommand cCommand;
    cCommand.m_pStream = m_pStream;
    cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_PAUSE;
    GetSoundInternal()->m_pStreamManager->QueueCommand(cCommand);
}

void CExoStreamingSoundSourceInternal::Resume()  // Xbox 0x00169340
{
    BOOL bPlaying = m_pStream->m_bPlaying;
    if (!bPlaying)
    {
        m_pStream->Resume();
        return;
    }

    CExoXboxStreamCommand cCommand;
    cCommand.m_pStream = m_pStream;
    cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_RESUME;
    GetSoundInternal()->m_pStreamManager->QueueCommand(cCommand);
}

void CExoStreamingSoundSourceInternal::SetPosition(const Vector& vPosition)  // Xbox 0x00169410
{
    BOOL bPlaying = m_pStream->m_bPlaying;
    m_vPosition = vPosition;
    if (!bPlaying)
    {
        m_pStream->SetPosition(vPosition);
        return;
    }

    CExoXboxStreamCommand cCommand;
    cCommand.m_fParam1 = vPosition.m_fX;
    cCommand.m_fParam2 = vPosition.m_fY;
    cCommand.m_pStream = m_pStream;
    cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_SET_POSITION;
    cCommand.m_fParam3 = vPosition.m_fZ;
    GetSoundInternal()->m_pStreamManager->QueueCommand(cCommand);
}

void CExoStreamingSoundSourceInternal::DoObstructionWork()  // Xbox 0x00169520
{
    BOOL bPlaying = m_pStream->m_bPlaying;
    if (bPlaying)
    {
        CExoXboxStreamCommand cCommand;
        cCommand.m_pStream = m_pStream;
        cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_SET_OBSTRUCTION;
        cCommand.m_fParam1 = m_fOcclusion;
        GetSoundInternal()->m_pStreamManager->QueueCommand(cCommand);
    }
}

// Xbox 0x001695F0
void CExoStreamingSoundSourceInternal::SetPriorityGroup(unsigned char nPriorityGroup)
{
    BOOL bPlaying = m_pStream->m_bPlaying;
    CPriorityGroup* pGroup = GetSoundInternal()->GetPriorityGroup(nPriorityGroup);

    if (pGroup != NULL)
    {
        m_nPriorityGroup = nPriorityGroup;
    }
    else
    {
        pGroup = GetSoundInternal()->GetPriorityGroup(m_nPriorityGroup);
    }
    if (!bPlaying)
    {
        m_pStream->SetPriorityGroup(m_nPriorityGroup);
    }
    else
    {
        CExoXboxStreamCommand cCommand;
        cCommand.m_pStream = m_pStream;
        cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_SET_PRIORITY_GROUP;
        cCommand.m_fParam1 = (float)m_nPriorityGroup;
        GetSoundInternal()->m_pStreamManager->QueueCommand(cCommand);
    }
    if (pGroup != NULL)
    {
        float fMinVolumeDist = pGroup->m_fMinVolumeDist;
        m_fMaxVolumeDist = pGroup->m_fMaxVolumeDist;
        m_fMinVolumeDist = fMinVolumeDist;
    }
}

void CExoStreamingSoundSourceInternal::SetReverbEnabled(BOOL bEnabled)  // Xbox 0x00169720
{
    BOOL bPlaying = m_pStream->m_bPlaying;
    if (!bPlaying)
    {
        m_pStream->m_bReverbEnabled = bEnabled;
    }
}

BOOL CExoStreamingSoundSourceInternal::GetWithinRangeOfListener()  // Xbox 0x00169740
{
    if (!m_b3D)
    {
        return TRUE;
    }
    Vector vPosition = m_vPosition;
    Vector* pListenerPosition = &m_pSoundInternal->m_vListenerPosition;
    Vector vListenerPosition = *pListenerPosition;
    return magnitude(vListenerPosition - vPosition) <= m_fMinVolumeDist;
}

void CExoStreamingSoundSourceInternal::SetPitchVariance(float fVariance)  // Xbox 0x001697E0
{
    BOOL bPlaying = m_pStream->m_bPlaying;
    if (!bPlaying)
    {
        m_pStream->SetPitchVariance(fVariance);
        return;
    }

    CExoXboxStreamCommand cCommand;
    cCommand.m_pStream = m_pStream;
    cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_SET_PITCH_VARIANCE;
    cCommand.m_fParam1 = fVariance;
    GetSoundInternal()->m_pStreamManager->QueueCommand(cCommand);
}

void CExoStreamingSoundSourceInternal::SetFixedVariance(float fVariance)  // Xbox 0x001698D0
{
    BOOL bPlaying = m_pStream->m_bPlaying;
    if (!bPlaying)
    {
        m_pStream->SetFixedVariance(fVariance);
        return;
    }

    CExoXboxStreamCommand cCommand;
    cCommand.m_pStream = m_pStream;
    cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_SET_FIXED_VARIANCE;
    cCommand.m_fParam1 = fVariance;
    GetSoundInternal()->m_pStreamManager->QueueCommand(cCommand);
}

BOOL CExoStreamingSoundSourceInternal::Play(CResRef const& cResRef, unsigned short nResourceType, BOOL bVoice,  // Xbox 0x001699C0
                                            BOOL bMusic, BOOL bCached)
{
    BOOL bDirect;

    if (!cResRef.IsValid())
    {
        return FALSE;
    }

    BOOL bPlaying = m_pStream->m_bPlaying;
    m_resRef = cResRef;
    m_nResourceType = nResourceType;
    cResRef.CopyToString(m_sFileName);
    bDirect = (bVoice && bMusic && bCached);
    if (bDirect)
    {
        bVoice = FALSE;
        bCached = FALSE;
    }
    if (!bPlaying && bDirect && g_pAppManager->m_pClientExoApp != NULL &&
        g_pAppManager->m_pClientExoApp->IsMoviePlaying())
    {
        return FALSE;
    }
    if (bCached)
    {
        m_sFileName.Format("CACHE:STREAMMUSIC\\%s", m_sFileName.CStr());
    }
    else if (bMusic)
    {
        m_sFileName.Format("HD0:STREAMMUSIC\\%s", m_sFileName.CStr());
        m_sFileName = g_pExoResMan->CacheResource(m_sFileName, nResourceType);
    }
    else if (bVoice)
    {
        unsigned int nLength = m_sFileName.GetLength();
        if (nLength > 0)
        {
            unsigned int i;
            char szDirectory[4];

            i = 0;
            while (i < 3)
            {
                szDirectory[i] = m_sFileName[i];
                i++;
            }
            szDirectory[i] = 0;
            int nDirectory = atoi(szDirectory);
            if (stricmp(szDirectory, "gbl") == 0 || stricmp(szDirectory, "avo") == 0 ||
                stricmp(szDirectory, "000") == 0 || nDirectory > 0)
            {
                char szSubDirectory[32];

                for (; i < nLength - 3; i++)
                {
                    szSubDirectory[i - 3] = m_sFileName[i];
                }
                szSubDirectory[i - 3] = 0;
                m_sFileName.Format("HD0:STREAMVOICE\\%s\\%s\\%s", szDirectory, szSubDirectory,
                                   m_sFileName.CStr());
            }
            else
            {
                m_sFileName.Format("HD0:STREAMVOICE\\%s", m_sFileName.CStr());
            }
        }
        else
        {
            m_sFileName = "HD0:STREAMVOICE\\";
        }
    }
    else
    {
        m_sFileName.Format("HD0:STREAMSOUNDS\\%s", m_sFileName.CStr());
        m_sFileName = g_pExoResMan->CacheResource(m_sFileName, nResourceType);
    }
    m_sFileName = g_pExoBase->m_pcExoAliasList->ResolveFileName(m_sFileName, nResourceType);
    if (bDirect)
    {
        bVoice = TRUE;
        bCached = TRUE;
    }
    if (!bPlaying)
    {
        if ((m_b3D && GetWithinRangeOfListener()) || !m_b3D)
        {
            if (g_bSoundPaused)
            {
                GetSoundInternal()->GetPauseable(this);
            }
            m_pStream->m_bPlaying = TRUE;
            m_pStream->m_bPlayFailed = FALSE;

            CExoXboxStreamCommand cCommand;
            cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_PLAY;
            cCommand.m_pStream = m_pStream;
            cCommand.m_fParam1 = (float)nResourceType;
            cCommand.m_fParam2 = (float)bVoice;
            cCommand.m_fParam3 = (float)bMusic;
            cCommand.m_fParam4 = (float)bCached;
            cCommand.m_sFileName = m_sFileName;
            GetSoundInternal()->m_pStreamManager->QueueCommand(cCommand);
            GetSoundInternal()->AddToStreamingList(this);
            return TRUE;
        }
        if (m_bLooping)
        {
            GetSoundInternal()->AddToNonPlayingStreamingLoopingList(this);
        }
        return TRUE;
    }
    return FALSE;
}

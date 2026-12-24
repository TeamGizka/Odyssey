#include "exosoundinternal.h"
#include "exobase.h"
#include <math.h>
#include <stdlib.h>

static const int MAX_VOLUME = 127;
// PC 0x005DC300  Xbox 0x00155D70
BOOL CExoStreamingSoundSourceInternal::IsPlaying()
{
    return m_pStream->m_bPlaying;
}
// PC 0x0063E7F0  Xbox 0x00155D80
BOOL CExoStreamingSoundSourceInternal::GetPlayFailed()
{
    return m_pStream->m_bPlayFailed;
}
// Xbox 0x00155D90
BOOL CExoStreamingSoundSourceInternal::GetHasStartedStreaming()
{
    if (m_pStream != NULL)
    {
        return m_pStream->m_bHasStartedStreaming;
    }
    return FALSE;
}
// PC 0x005DBBE0  Xbox 0x00155DA0
CExoStreamingSoundSourceInternal::CExoStreamingSoundSourceInternal(CExoSoundInternal* pSoundInternal)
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
    m_fOcclusion = 0.0f;
}
// PC 0x005DBCA0  Xbox 0x00155E90
CExoStreamingSoundSourceInternal::~CExoStreamingSoundSourceInternal()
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
// PC 0x005DC330  Xbox 0x00155FA0
void CExoStreamingSoundSourceInternal::SetLooping(BOOL bLooping)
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
// Xbox 0x001560A0
void CExoStreamingSoundSourceInternal::Set3D(BOOL b3D)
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
// Xbox 0x00156170
void CExoStreamingSoundSourceInternal::SetDistance(float fMaxVolumeDist, float fMinVolumeDist)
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
// PC 0x005DC930  Xbox 0x001561B0
void CExoStreamingSoundSourceInternal::SetVolume(unsigned char nVolume, BOOL bFade, float fScale)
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
// PC 0x005DC380  Xbox 0x001562E0
void CExoStreamingSoundSourceInternal::Stop()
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
// PC 0x005DC480  Xbox 0x001563D0
void CExoStreamingSoundSourceInternal::FadeAndStop(unsigned long nFadeTime)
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
// PC 0x005DC3C0  Xbox 0x001564D0
void CExoStreamingSoundSourceInternal::Pause()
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
// PC 0x005DCDB0  Xbox 0x001565B0
void CExoStreamingSoundSourceInternal::Resume()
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
// Xbox 0x00156690
void CExoStreamingSoundSourceInternal::SetPosition(const Vector& vPosition)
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
// PC 0x004015A0  Xbox 0x001567B0
void CExoStreamingSoundSourceInternal::DoObstructionWork()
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
// PC 0x005DCD50  Xbox 0x00156890
void CExoStreamingSoundSourceInternal::SetPriorityGroup(unsigned char nPriorityGroup)
{
    CExoSoundInternal* pSoundInternal = m_pSoundInternal;
    CPriorityGroup* pGroup = &pSoundInternal->m_pPriorityGroups[nPriorityGroup];
    CExoXboxStream* pStream = m_pStream;
    BOOL bPlaying = pStream->m_bPlaying;

    if (pGroup != NULL)
    {
        m_nPriorityGroup = nPriorityGroup;
    }
    else
    {
        pGroup = &pSoundInternal->m_pPriorityGroups[m_nPriorityGroup];
    }
    if (!bPlaying)
    {
        pStream->SetPriorityGroup(m_nPriorityGroup);
    }
    else
    {
        CExoXboxStreamCommand cCommand;
        cCommand.m_pStream = m_pStream;
        cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_SET_PRIORITY_GROUP;
        cCommand.m_fParam1 = (float)m_nPriorityGroup;
        m_pSoundInternal->m_pStreamManager->QueueCommand(cCommand);
    }
    float fMinVolumeDist = pGroup->m_fMinVolumeDist;
    m_fMaxVolumeDist = pGroup->m_fMaxVolumeDist;
    m_fMinVolumeDist = fMinVolumeDist;
}
// Xbox 0x001569C0
void CExoStreamingSoundSourceInternal::SetReverbEnabled(BOOL bEnabled)
{
    BOOL bPlaying = m_pStream->m_bPlaying;
    if (!bPlaying)
    {
        m_pStream->m_bReverbEnabled = bEnabled;
    }
}
// PC 0x005DC4D0  Xbox 0x001569E0
BOOL CExoStreamingSoundSourceInternal::GetWithinRangeOfListener()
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
// Xbox 0x00156A80
void CExoStreamingSoundSourceInternal::SetPitchVariance(float fVariance)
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
// Xbox 0x00156B70
void CExoStreamingSoundSourceInternal::SetFixedVariance(float fVariance)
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
// PC 0x005DCA30  Xbox 0x00156C60
BOOL CExoStreamingSoundSourceInternal::Play(CResRef const& cResRef, unsigned short nResourceType, BOOL bVoice,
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
    if (bVoice && bMusic && bCached)
    {
        bDirect = TRUE;
        bVoice = FALSE;
        bCached = FALSE;
    }
    else
    {
        bDirect = FALSE;
    }
    if (bCached)
    {
        m_sFileName.Format("CACHE:STREAMMUSIC\\%s", m_sFileName.CStr());
    }
    else if (bMusic)
    {
        m_sFileName.Format("HD0:STREAMMUSIC\\%s", m_sFileName.CStr());
    }
    else if (bVoice)
    {

        if ((m_sFileName[0] == 'n' || m_sFileName[0] == 'N') && m_sFileName.GetLength() == 16 &&
            m_sFileName[1] != '_')
        {
            char szModule[8];
            char szDialog[8];
            int nChar;

            for (nChar = 0; nChar < 5; nChar++)
            {
                szModule[nChar] = m_sFileName[nChar + 1];
            }
            szModule[nChar] = '\0';
            for (nChar = 0; nChar < 6; nChar++)
            {
                szDialog[nChar] = m_sFileName[nChar + 6];
            }
            szDialog[nChar] = '\0';
            m_sFileName.Format("HD0:STREAMWAVES\\%s\\%s\\%s", szModule, szDialog, m_sFileName.CStr());
        }
        else
        {
            char szPrefix[12];
            int nChar;

            for (nChar = 0; nChar < 8; nChar++)
            {
                szPrefix[nChar] = m_sFileName[nChar];
            }
            szPrefix[nChar] = '\0';
            if (_stricmp(szPrefix, "n_gtrand") == 0)
            {
                m_sFileName.Format("Live1:Sound\\%s", m_sFileName.CStr());
            }
            else
            {
                m_sFileName.Format("HD0:STREAMWAVES\\%s", m_sFileName.CStr());
            }
        }
    }
    else
    {
        m_sFileName.Format("HD0:STREAMSOUNDS\\%s", m_sFileName.CStr());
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
                m_pSoundInternal->GetPauseable(this);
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
            m_pSoundInternal->m_pStreamManager->QueueCommand(cCommand);
            m_pSoundInternal->AddToStreamingList(this);
            return TRUE;
        }
        if (m_bLooping)
        {
            m_pSoundInternal->AddToNonPlayingStreamingLoopingList(this);
        }
        return TRUE;
    }
    return FALSE;
}

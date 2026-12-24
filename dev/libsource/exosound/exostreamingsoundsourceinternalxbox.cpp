#include "exosoundinternal.h"
#include "exobase.h"
#include <math.h>
#include <stdlib.h>

static const int MAX_VOLUME = 127;
// Xbox 0x00155170
CExoXboxStreamCommand::~CExoXboxStreamCommand()
{
}
// Xbox 0x001551C0
BOOL CExoXboxStreamManager::QueueCommand(CExoXboxStreamCommand cCommand)
{
    DWORD nNext = m_nCommandHead;
    DWORD nTail = m_nCommandTail;
    int nCommand = nNext;

    while (nCommand != nTail)
    {
        if (cCommand.m_pStream == m_aCommands[nCommand].m_pStream)
        {
            if (cCommand.m_nCommand != m_aCommands[nCommand].m_nCommand)
            {
                break;
            }
            if (cCommand.m_fParam1 == m_aCommands[nCommand].m_fParam1 &&
                cCommand.m_fParam2 == m_aCommands[nCommand].m_fParam2 &&
                cCommand.m_fParam3 == m_aCommands[nCommand].m_fParam3 &&
                cCommand.m_fParam4 == m_aCommands[nCommand].m_fParam4 &&
                cCommand.m_sFileName == m_aCommands[nCommand].m_sFileName)
            {
                return TRUE;
            }
        }
        if (--nCommand < 0)
        {
            nCommand = QUEUE_SIZE - 1;
        }
    }

    nNext++;
    if (nNext >= QUEUE_SIZE)
    {
        nNext = 0;
    }
    if (nNext == nTail)
    {
        return FALSE;
    }
    m_aCommands[nNext].m_nCommand = cCommand.m_nCommand;
    m_aCommands[nNext].m_fParam1 = cCommand.m_fParam1;
    m_aCommands[nNext].m_fParam2 = cCommand.m_fParam2;
    m_aCommands[nNext].m_fParam3 = cCommand.m_fParam3;
    m_aCommands[nNext].m_fParam4 = cCommand.m_fParam4;
    m_aCommands[nNext].m_sFileName = cCommand.m_sFileName;
    m_aCommands[nNext].m_pStream = cCommand.m_pStream;
    m_nCommandHead = nNext;
    return TRUE;
}
// Xbox 0x00155350
BOOL CExoXboxStreamManager::GetNextCommand(CExoXboxStreamCommand& cCommand)
{
    DWORD nNext = m_nCommandTail;
    if (m_nCommandHead == nNext)
    {
        cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_NONE;
        cCommand.m_pStream = NULL;
        return FALSE;
    }

    nNext++;
    if (nNext >= QUEUE_SIZE)
    {
        nNext = 0;
    }
    cCommand.m_nCommand = m_aCommands[nNext].m_nCommand;
    cCommand.m_fParam1 = m_aCommands[nNext].m_fParam1;
    cCommand.m_fParam2 = m_aCommands[nNext].m_fParam2;
    cCommand.m_fParam3 = m_aCommands[nNext].m_fParam3;
    cCommand.m_fParam4 = m_aCommands[nNext].m_fParam4;
    cCommand.m_sFileName = m_aCommands[nNext].m_sFileName;
    cCommand.m_pStream = m_aCommands[nNext].m_pStream;
    m_nCommandTail = nNext;
    return TRUE;
}
// Xbox 0x001553E0
BOOL CExoXboxStreamManager::QueueDeletedStream(CExoXboxStream* pStream)
{
    DWORD nNext = m_nDeletedHead;
    DWORD nTail = m_nDeletedTail;

    nNext++;
    if (nNext >= QUEUE_SIZE)
    {
        nNext = 0;
    }
    if (nNext == nTail)
    {
        return FALSE;
    }
    m_apDeletedStreams[nNext] = pStream;
    m_nDeletedHead = nNext;
    return TRUE;
}
// Xbox 0x00155420
BOOL CExoXboxStreamManager::GetNextDeletedStream(CExoXboxStream** ppStream)
{
    if (m_nDeletedHead == m_nDeletedTail)
    {
        *ppStream = NULL;
        return FALSE;
    }

    DWORD nNext = m_nDeletedTail + 1;
    if (nNext >= QUEUE_SIZE)
    {
        nNext = 0;
    }
    *ppStream = m_apDeletedStreams[nNext];
    m_apDeletedStreams[nNext] = NULL;
    m_nDeletedTail = nNext;
    return TRUE;
}
// Xbox 0x001554E0
CExoXboxStreamCommand::CExoXboxStreamCommand()
{
    m_nCommand = COMMAND_NONE;
    m_pStream = NULL;
    m_fParam1 = 0.0f;
    m_fParam2 = 0.0f;
    m_fParam3 = 0.0f;
    m_fParam4 = 0.0f;
    m_sFileName = "";
}
// Xbox 0x00155550
void CExoXboxStreamManager::ShutDown()
{
    CExoXboxStream* pStream = m_lstStreams.GetHead();

    while (m_lstStreams.GetHeadPos() != NULL)
    {
        pStream->Stop(FALSE);
        delete pStream;
        pStream = m_lstStreams.GetHead();
    }
}
// Xbox 0x001555A0
void CExoXboxStreamManager::RemoveStream(CExoXboxStream* pStream)
{
    CExoLinkedListNode* pPosition = m_lstStreams.GetHeadPos();
    CExoXboxStream* pListStream = m_lstStreams.GetHead();

    while (pPosition != NULL)
    {
        if (pStream == pListStream)
        {
            m_lstStreams.Remove(pPosition);
            return;
        }
        pListStream = m_lstStreams.GetNext(pPosition);
    }
}
// Xbox 0x001555F0
void CExoXboxStreamManager::ProcessCommand(CExoXboxStreamCommand cCommand)
{
    int nCommand = cCommand.m_nCommand;
    float fParam1 = cCommand.m_fParam1;
    float fParam2 = cCommand.m_fParam2;
    float fParam3 = cCommand.m_fParam3;
    float fParam4 = cCommand.m_fParam4;
    CExoString sFileName = cCommand.m_sFileName;
    CExoXboxStream* pStream = cCommand.m_pStream;

    switch (nCommand)
    {
    case CExoXboxStreamCommand::COMMAND_PLAY:
    {
        BOOL bListed = m_lstStreams.Contains(pStream);
        if (!bListed)
        {

            unsigned int nResult = pStream->Play(sFileName, (unsigned short)fParam1, (int)fParam2, (int)fParam3,
                                                 (int)fParam4, bListed);
            if (nResult > 0)
            {
                m_lstStreams.AddHead(pStream);
            }
            else
            {
                pStream->Stop(FALSE);
                pStream->m_bPlayFailed = TRUE;
            }
        }
        break;
    }
    case CExoXboxStreamCommand::COMMAND_DELETE:
    {
        if (m_lstStreams.Contains(pStream))
        {
            RemoveStream(pStream);
            pStream->m_bPlaying = FALSE;
            pStream->m_bPlayFailed = TRUE;
            pStream->Stop(FALSE);
        }
        pStream->m_nMagic = CExoXboxStream::STREAM_MAGIC;
        if (!pStream->m_bDeleted)
        {
            pStream->m_bDeleted = TRUE;
            pStream->Stop(FALSE);
            QueueDeletedStream(pStream);
        }
        break;
    }
    case CExoXboxStreamCommand::COMMAND_SET_LOOPING:
        if (m_lstStreams.Contains(pStream))
        {
            if (fParam1 == 1.0f)
            {
                pStream->SetLooping(TRUE);
            }
            else
            {
                pStream->SetLooping(FALSE);
            }
        }
        break;
    case CExoXboxStreamCommand::COMMAND_SET_3D:
        if (m_lstStreams.Contains(pStream))
        {
            if (fParam1 == 1.0f)
            {
                pStream->Set3D(1);
            }
            else
            {
                pStream->Set3D(0);
            }
        }
        break;
    case CExoXboxStreamCommand::COMMAND_SET_VOLUME:
        if (m_lstStreams.Contains(pStream))
        {
            unsigned char nVolume = (unsigned char)fParam1;
            BOOL bFade = FALSE;
            if (fParam2 == 1.0f)
            {
                bFade = TRUE;
            }
            pStream->SetVolume(nVolume, bFade, fParam3, FALSE);
        }
        break;
    case CExoXboxStreamCommand::COMMAND_STOP:
        if (m_lstStreams.Contains(pStream) && pStream->IsPlaying())
        {
            RemoveStream(pStream);
            pStream->Stop(FALSE);
        }
        break;
    case CExoXboxStreamCommand::COMMAND_PAUSE:
        if (m_lstStreams.Contains(pStream))
        {
            pStream->Pause();
        }
        break;
    case CExoXboxStreamCommand::COMMAND_RESUME:
        if (m_lstStreams.Contains(pStream))
        {
            pStream->Resume();
        }
        break;
    case CExoXboxStreamCommand::COMMAND_SET_POSITION:
        if (m_lstStreams.Contains(pStream))
        {
            Vector vPosition;
            vPosition.m_fX = fParam1;
            vPosition.m_fY = fParam2;
            vPosition.m_fZ = fParam3;
            pStream->SetPosition(vPosition);
        }
        break;
    case CExoXboxStreamCommand::COMMAND_FADE_AND_STOP:
        if (m_lstStreams.Contains(pStream))
        {
            pStream->FadeAndStop((unsigned long)fParam1);
        }
        break;
    case CExoXboxStreamCommand::COMMAND_SET_OBSTRUCTION:
        if (m_lstStreams.Contains(pStream))
        {
            pStream->SetObstruction(fParam1);
        }
        break;
    case CExoXboxStreamCommand::COMMAND_SET_PRIORITY_GROUP:
        if (m_lstStreams.Contains(pStream))
        {
            pStream->SetPriorityGroup((unsigned char)fParam1);
        }
        break;
    case CExoXboxStreamCommand::COMMAND_SET_PITCH_VARIANCE:
        if (m_lstStreams.Contains(pStream))
        {
            pStream->SetPitchVariance(fParam1);
        }
        break;
    case CExoXboxStreamCommand::COMMAND_SET_FIXED_VARIANCE:
        if (m_lstStreams.Contains(pStream))
        {
            pStream->SetFixedVariance(fParam1);
        }
        break;
    case CExoXboxStreamCommand::COMMAND_STOP_ALL:
    {
        CExoXboxStream* pPlaying = m_lstStreams.GetHead();
        while (m_lstStreams.GetHeadPos() != NULL)
        {
            RemoveStream(pPlaying);
            pPlaying->Stop(FALSE);
            pPlaying->m_bDeleted = TRUE;
            QueueDeletedStream(pPlaying);
        }
        break;
    }
    default:
        break;
    }
}
// Xbox 0x00155A50
void CExoXboxStreamManager::Update()
{
    float fVolumeScale = m_fVolumeScale;
    float fLastVolumeScale = m_fLastVolumeScale;
    m_fLastVolumeScale = fVolumeScale;

    CExoXboxStreamCommand cCommand;
    while (GetNextCommand(cCommand))
    {
        ProcessCommand(cCommand);
    }

    g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    DirectSoundDoWork();

    CExoLinkedListNode* pPosition = m_lstStreams.GetHeadPos();
    CExoXboxStream* pStream = m_lstStreams.GetHead();
    while (pPosition != NULL)
    {
        unsigned long nFadeDuration = pStream->m_nFadeDuration;
        BOOL bActive = pStream->IsActive();

        pStream->Process();
        if (fVolumeScale != fLastVolumeScale)
        {
            unsigned char nVolume = (unsigned char)pStream->m_nVolume;
            pStream->SetVolume(nVolume, FALSE, m_fVolumeScale, FALSE);
        }
        if (pStream->m_bLooping != TRUE && bActive != TRUE)
        {
            CExoXboxStream* pFinished = pStream;
            pStream = m_lstStreams.GetNext(pPosition);
            RemoveStream(pFinished);
            pFinished->Stop(FALSE);
        }
        else if (nFadeDuration != 0 && bActive == TRUE &&
                 nFadeDuration < (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000) -
                                     pStream->m_nFadeStartTime)
        {
            CExoXboxStream* pFinished = pStream;
            pStream = m_lstStreams.GetNext(pPosition);
            RemoveStream(pFinished);
            pFinished->Stop(FALSE);
        }
        else
        {
            pStream = m_lstStreams.GetNext(pPosition);
        }
    }
}
// Xbox 0x00155C50
static DWORD WINAPI ExoXboxStreamThread(LPVOID pParameter)
{
    CExoXboxStreamManager* pManager = (CExoXboxStreamManager*)pParameter;

    do
    {
        pManager->Update();
    } while (WaitForSingleObject(pManager->m_hEvent, CExoXboxStreamManager::UPDATE_INTERVAL) == WAIT_TIMEOUT);
    return 0;
}
// Xbox 0x00155C80
void CExoXboxStreamManager::Initialize()
{
    m_hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
    m_hThread = CreateThread(NULL, THREAD_STACK_SIZE, ExoXboxStreamThread, this, 0, NULL);
    m_nStartTime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000;
    m_nCommandHead = 0;
    m_nCommandTail = 0;
    m_nDeletedHead = 0;
    m_nDeletedTail = 0;
    m_fVolumeScale = 1.0f;
    m_fLastVolumeScale = 1.0f;
    m_fTargetVolumeScale = 1.0f;
}
// Xbox 0x00155D00
CExoXboxStreamManager::CExoXboxStreamManager(CExoSoundInternal* pSoundInternal)
{
    m_pSoundInternal = pSoundInternal;
    Initialize();
}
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

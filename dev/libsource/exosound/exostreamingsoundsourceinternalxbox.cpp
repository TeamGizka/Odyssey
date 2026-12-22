#include "exosoundinternal.h"
#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const int MAX_VOLUME = 127;

CExoXboxStreamCommand::~CExoXboxStreamCommand()
{
}

BOOL CExoXboxStreamManager::QueueCommand(CExoXboxStreamCommand cCommand)  // Xbox 0x00165F30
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

BOOL CExoXboxStreamManager::GetNextCommand(CExoXboxStreamCommand& cCommand)  // Xbox 0x00166070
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

BOOL CExoXboxStreamManager::QueueDeletedStream(CExoXboxStream* pStream)  // Xbox 0x00166100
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

BOOL CExoXboxStreamManager::GetNextDeletedStream(CExoXboxStream** ppStream)  // Xbox 0x00166140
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

CExoXboxStreamCommand::CExoXboxStreamCommand()  // Xbox 0x00166190
{
    m_nCommand = COMMAND_NONE;
    m_pStream = NULL;
    m_fParam1 = 0.0f;
    m_fParam2 = 0.0f;
    m_fParam3 = 0.0f;
    m_fParam4 = 0.0f;
    m_sFileName = "";
}

// Xbox 0x001661E0
void CExoXboxStreamManager::ShutDown()
{
    CExoLinkedListNode* pPosition = m_lstStreams.GetHeadPos();
    CExoXboxStream* pStream = m_lstStreams.GetHead();

    while (pPosition != NULL)
    {
        pStream->Stop(0);
        delete pStream;
        pStream = m_lstStreams.GetNext(pPosition);
    }
}

void CExoXboxStreamManager::RemoveStream(CExoXboxStream* pStream)  // Xbox 0x00166240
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

// Xbox 0x00166290
CExoXboxStreamManager::~CExoXboxStreamManager()
{
    if (m_hEvent != INVALID_HANDLE_VALUE)
    {
        SetEvent(m_hEvent);
    }
    if (m_hThread != INVALID_HANDLE_VALUE)
    {
        WaitForSingleObject(m_hThread, INFINITE);
        CloseHandle(m_hThread);
    }
    if (m_hEvent != INVALID_HANDLE_VALUE)
    {
        CloseHandle(m_hEvent);
    }
    ShutDown();
}

void CExoXboxStreamManager::ProcessCommand(CExoXboxStreamCommand cCommand)  // Xbox 0x00166310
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
        if (bListed == FALSE)
        {

            unsigned int nResult = pStream->Play(sFileName, (unsigned short)fParam1, (int)fParam2, (int)fParam3,
                                                 (int)fParam4, bListed);
            if (nResult > 0)
            {
                m_lstStreams.AddHead(pStream);
            }
            else
            {
                pStream->Stop(0);
                pStream->m_bPlayFailed = TRUE;
            }
        }
        break;
    }
    case CExoXboxStreamCommand::COMMAND_DELETE:
    {
        if (m_lstStreams.Contains(pStream) != 0)
        {
            RemoveStream(pStream);
            pStream->m_bPlaying = FALSE;
            pStream->m_bPlayFailed = TRUE;
            pStream->Stop(0);
        }
        pStream->m_nMagic = CExoXboxStream::STREAM_MAGIC;
        if (pStream->m_bDeleted == FALSE)
        {
            pStream->m_bDeleted = TRUE;
            pStream->Stop(0);
            QueueDeletedStream(pStream);
        }
        break;
    }
    case CExoXboxStreamCommand::COMMAND_SET_LOOPING:
        if (m_lstStreams.Contains(pStream) != 0)
        {
            if (fParam1 == 1.0f)
            {
                pStream->SetLooping(1);
            }
            else
            {
                pStream->SetLooping(0);
            }
        }
        break;
    case CExoXboxStreamCommand::COMMAND_SET_3D:
        if (m_lstStreams.Contains(pStream) != 0)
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
        if (m_lstStreams.Contains(pStream) != 0)
        {
            unsigned char nVolume = (unsigned char)fParam1;
            int nSliderMode = 0;
            if (fParam2 == 1.0f)
            {
                nSliderMode = 1;
            }
            pStream->SetVolume(nVolume, nSliderMode, fParam3, 0);
        }
        break;
    case CExoXboxStreamCommand::COMMAND_STOP:
        if (m_lstStreams.Contains(pStream) != 0 && pStream->IsPlaying())
        {
            RemoveStream(pStream);
            pStream->Stop(0);
        }
        break;
    case CExoXboxStreamCommand::COMMAND_PAUSE:
        if (m_lstStreams.Contains(pStream) != 0)
        {
            pStream->Pause();
        }
        break;
    case CExoXboxStreamCommand::COMMAND_RESUME:
        if (m_lstStreams.Contains(pStream) != 0)
        {
            pStream->Resume();
        }
        break;
    case CExoXboxStreamCommand::COMMAND_SET_POSITION:
        if (m_lstStreams.Contains(pStream) != 0)
        {
            Vector vPosition;
            vPosition.m_fX = fParam1;
            vPosition.m_fY = fParam2;
            vPosition.m_fZ = fParam3;
            pStream->SetPosition(vPosition);
        }
        break;
    case CExoXboxStreamCommand::COMMAND_FADE_AND_STOP:
        if (m_lstStreams.Contains(pStream) != 0)
        {
            pStream->FadeAndStop((unsigned long)fParam1);
        }
        break;
    case CExoXboxStreamCommand::COMMAND_SET_OBSTRUCTION:
        if (m_lstStreams.Contains(pStream) != 0)
        {
            pStream->SetObstruction(fParam1);
        }
        break;
    case CExoXboxStreamCommand::COMMAND_SET_PRIORITY_GROUP:
        if (m_lstStreams.Contains(pStream) != 0)
        {
            pStream->SetPriorityGroup((unsigned char)fParam1);
        }
        break;
    case CExoXboxStreamCommand::COMMAND_SET_PITCH_VARIANCE:
        if (m_lstStreams.Contains(pStream) != 0)
        {
            pStream->SetPitchVariance(fParam1);
        }
        break;
    case CExoXboxStreamCommand::COMMAND_SET_FIXED_VARIANCE:
        if (m_lstStreams.Contains(pStream) != 0)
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
            pPlaying->Stop(0);
            pPlaying->m_bDeleted = TRUE;
            QueueDeletedStream(pPlaying);
        }
        break;
    }
    default:
        break;
    }
}

void CExoXboxStreamManager::Update()  // Xbox 0x00166740
{
    float fVolumeScale = m_fVolumeScale;
    float fLastVolumeScale = m_fLastVolumeScale;
    m_fLastVolumeScale = fVolumeScale;

    CExoXboxStreamCommand cCommand;
    while (GetNextCommand(cCommand) != 0)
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
            pStream->SetVolume(nVolume, 0, m_fVolumeScale, 0);
        }
        if (pStream->m_bLooping != 1 && bActive != TRUE)
        {
            CExoXboxStream* pFinished = pStream;
            pStream = m_lstStreams.GetNext(pPosition);
            RemoveStream(pFinished);
            pFinished->Stop(0);
        }
        else if (nFadeDuration != 0 && bActive == TRUE &&
                 nFadeDuration < (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000) -
                                     pStream->m_nFadeStartTime)
        {
            CExoXboxStream* pFinished = pStream;
            pStream = m_lstStreams.GetNext(pPosition);
            RemoveStream(pFinished);
            pFinished->Stop(0);
        }
        else
        {
            pStream = m_lstStreams.GetNext(pPosition);
        }
    }
}

static DWORD WINAPI ExoXboxStreamThread(LPVOID pParameter)  // Xbox 0x00166930
{
    CExoXboxStreamManager* pManager = (CExoXboxStreamManager*)pParameter;

    do
    {
        pManager->Update();
    } while (WaitForSingleObject(pManager->m_hEvent, CExoXboxStreamManager::UPDATE_INTERVAL) == WAIT_TIMEOUT);
    return 0;
}

void CExoXboxStreamManager::Initialize()  // Xbox 0x00166960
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

CExoXboxStreamManager::CExoXboxStreamManager(CExoSoundInternal* pSoundInternal)  // Xbox 0x001669E0
{
    m_pSoundInternal = pSoundInternal;
    Initialize();
}

BOOL CExoStreamingSoundSourceInternal::IsPlaying()  // Xbox 0x00168B80
{
    return m_pStream->m_bPlaying;
}

int CExoStreamingSoundSourceInternal::GetPlayFailed()  // Xbox 0x00168B90
{
    return m_pStream->m_bPlayFailed;
}

BOOL CExoStreamingSoundSourceInternal::IsDone()  // Xbox 0x00168B90
{
    return m_pStream->m_bPlayFailed;
}

int CExoStreamingSoundSourceInternal::GetHasStartedStreaming()  // Xbox 0x00168BA0
{
    if (m_pStream != NULL)
    {
        return m_pStream->m_bHasStartedStreaming;
    }
    return 0;
}

CExoStreamingSoundSourceInternal::CExoStreamingSoundSourceInternal(CExoSoundInternal* pSoundInternal, BOOL bReservedStream)  // Xbox 0x00168BB0
{
    m_pSoundInternal = pSoundInternal;
    m_b3D = 0;
    m_bLooping = 0;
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
    int bPlaying = m_pStream->m_bPlaying;

    m_pSoundInternal->RemoveFromStreamingList(this);
    if (bPlaying == 0)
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
    int bPlaying = m_pStream->m_bPlaying;
    m_bLooping = bLooping;
    if (bPlaying == FALSE)
    {
        m_pStream->SetLooping(bLooping);
        return;
    }

    CExoXboxStreamCommand cCommand;
    cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_SET_LOOPING;
    cCommand.m_pStream = m_pStream;
    if (bLooping != FALSE)
    {
        cCommand.m_fParam1 = 1.0f;
    }
    GetSoundInternal()->m_pStreamManager->QueueCommand(cCommand);
}

void CExoStreamingSoundSourceInternal::Set3D(int b3D)  // Xbox 0x00168E70
{
    int bStopped = m_pStream->m_bStopped;
    BOOL bPlaying = m_pStream->m_bPlaying;

    if (bStopped != FALSE)
    {
        m_b3D = b3D;
        if (bPlaying == FALSE)
        {
            m_pStream->Set3D(b3D);
            return;
        }

        CExoXboxStreamCommand cCommand;
        cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_SET_3D;
        cCommand.m_pStream = m_pStream;
        if (b3D != 0)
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
    if (bPlaying == FALSE)
    {
        pStream->m_fMaxVolumeDist = fMaxVolumeDist;
        pStream->m_fMinVolumeDist = fMinVolumeDist;
    }
}

void CExoStreamingSoundSourceInternal::SetVolume(unsigned char nVolume, int nSliderMode, float fScale)  // Xbox 0x00168F70
{
    int bPlaying = m_pStream->m_bPlaying;

    if (nSliderMode == 0)
    {
        m_nVolume = nVolume;
    }
    if (bPlaying == FALSE)
    {
        m_pStream->SetVolume(nVolume, nSliderMode, fScale, 0);
        return;
    }

    CExoXboxStreamCommand cCommand;
    cCommand.m_nCommand = CExoXboxStreamCommand::COMMAND_SET_VOLUME;
    cCommand.m_pStream = m_pStream;
    cCommand.m_fParam1 = (float)nVolume;
    if (nSliderMode != 0)
    {
        cCommand.m_fParam2 = 1.0f;
    }
    cCommand.m_fParam3 = fScale;
    GetSoundInternal()->m_pStreamManager->QueueCommand(cCommand);
}

void CExoStreamingSoundSourceInternal::Stop(BOOL bCloseStream)  // Xbox 0x00169090
{
    int bPlaying = m_pStream->m_bPlaying;

    m_pSoundInternal->RemoveFromStreamingList(this);
    if (bPlaying == FALSE)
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
    int bPlaying = m_pStream->m_bPlaying;
    if (bPlaying != FALSE)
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
    int bPlaying = m_pStream->m_bPlaying;
    if (bPlaying == FALSE)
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
    int bPlaying = m_pStream->m_bPlaying;
    if (bPlaying == FALSE)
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
    int bPlaying = m_pStream->m_bPlaying;
    m_vPosition = vPosition;
    if (bPlaying == FALSE)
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
    int bPlaying = m_pStream->m_bPlaying;
    if (bPlaying != FALSE)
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
    int bPlaying = m_pStream->m_bPlaying;
    CPriorityGroup* pGroup = GetSoundInternal()->GetPriorityGroup(nPriorityGroup);

    if (pGroup != NULL)
    {
        m_nPriorityGroup = nPriorityGroup;
    }
    else
    {
        pGroup = GetSoundInternal()->GetPriorityGroup(m_nPriorityGroup);
    }
    if (bPlaying == FALSE)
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
    int bPlaying = m_pStream->m_bPlaying;
    if (bPlaying == FALSE)
    {
        m_pStream->m_bReverbEnabled = bEnabled;
    }
}

int CExoStreamingSoundSourceInternal::GetWithinRangeOfListener()  // Xbox 0x00169740
{
    if (m_b3D == 0)
    {
        return 1;
    }
    Vector vPosition = m_vPosition;
    Vector* pListenerPosition = &m_pSoundInternal->m_vListenerPosition;
    Vector vListenerPosition = *pListenerPosition;
    return magnitude(vListenerPosition - vPosition) <= m_fMinVolumeDist;
}

void CExoStreamingSoundSourceInternal::SetPitchVariance(float fVariance)  // Xbox 0x001697E0
{
    int bPlaying = m_pStream->m_bPlaying;
    if (bPlaying == FALSE)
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
    int bPlaying = m_pStream->m_bPlaying;
    if (bPlaying == FALSE)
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
    int bDirect;

    if (!cResRef.IsValid())
    {
        return FALSE;
    }

    BOOL bPlaying = m_pStream->m_bPlaying;
    m_resRef = cResRef;
    m_nResourceType = nResourceType;
    cResRef.CopyToString(m_sFileName);
    bDirect = (bVoice != FALSE && bMusic != FALSE && bCached != FALSE);
    if (bDirect != FALSE)
    {
        bVoice = FALSE;
        bCached = FALSE;
    }
    if (bPlaying == FALSE && bDirect != FALSE && g_pAppManager->m_pClientExoApp != NULL &&
        g_pAppManager->m_pClientExoApp->IsMoviePlaying() != 0)
    {
        return FALSE;
    }
    if (bCached != FALSE)
    {
        m_sFileName.Format("CACHE:STREAMMUSIC\\%s", m_sFileName.CStr());
    }
    else if (bMusic != FALSE)
    {
        m_sFileName.Format("HD0:STREAMMUSIC\\%s", m_sFileName.CStr());
        m_sFileName = g_pExoResMan->CacheResource(m_sFileName, nResourceType);
    }
    else if (bVoice != FALSE)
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
    if (bDirect != FALSE)
    {
        bVoice = TRUE;
        bCached = TRUE;
    }
    if (bPlaying == FALSE)
    {
        if ((m_b3D != 0 && GetWithinRangeOfListener()) || m_b3D == 0)
        {
            if (g_bSoundPaused != FALSE)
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
        if (m_bLooping != 0)
        {
            GetSoundInternal()->AddToNonPlayingStreamingLoopingList(this);
        }
        return TRUE;
    }
    return FALSE;
}

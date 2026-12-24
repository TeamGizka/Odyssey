#include "exosoundinternal.h"
#include "exobase.h"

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

// Xbox 0x001661E0
void CExoXboxStreamManager::ShutDown()
{
    CExoLinkedListNode* pPosition = m_lstStreams.GetHeadPos();
    CExoXboxStream* pStream = m_lstStreams.GetHead();

    while (pPosition != NULL)
    {
        pStream->Stop(FALSE);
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

void CExoXboxStreamManager::Update()  // Xbox 0x00166740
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

#include "exosoundinternal.h"
#include "exobase.h"
#include <math.h>
#include <stdlib.h>

enum { MAX_VOLUME = 127 };

DWORD CExoXboxStream::s_nFreePackets = 1;

CExoXboxStream::~CExoXboxStream()  // Xbox 0x00166A70
{
    if (m_pFileObject != NULL)
    {
        m_pFileObject->Release();
    }
    if (m_pStream != NULL)
    {
        m_pStream->Release();
    }
    if (m_pBuffer != NULL)
    {
        XPhysicalFree(m_pBuffer);
    }
    if (m_hFile != NULL)
    {
        CloseHandle(m_hFile);
    }
}

int CExoXboxStream::OpenWaveFile(XBOXADPCMWAVEFORMAT* pFormat, BOOL bCached)  // Xbox 0x00166AC0
{
    WAVEFORMATEX wfxFile;
    LPCWAVEFORMATEX pFileFormat = &wfxFile;

    if (m_pFileObject == NULL)
    {
        if (FAILED(XWaveFileCreateMediaObjectEx(m_sFileName.CStr(), m_hFile,
                                                (XWaveFileMediaObject**)&m_pFileObject)))
        {
            return 0;
        }
    }
    ((XWaveFileMediaObject*)m_pFileObject)->GetFormat(&pFileFormat);
    pFormat->wfx.cbSize = pFileFormat->cbSize;
    pFormat->wfx.nAvgBytesPerSec = pFileFormat->nAvgBytesPerSec;
    pFormat->wfx.nBlockAlign = pFileFormat->nBlockAlign;
    pFormat->wfx.nChannels = pFileFormat->nChannels;
    pFormat->wfx.nSamplesPerSec = pFileFormat->nSamplesPerSec;
    pFormat->wfx.wBitsPerSample = pFileFormat->wBitsPerSample;
    pFormat->wfx.wFormatTag = pFileFormat->wFormatTag;
    pFormat->wSamplesPerBlock = pFormat->wfx.wFormatTag == WAVE_FORMAT_XBOX_ADPCM ? 64 : 0;
    m_pFileObject->GetLength(&m_nFileLength);
    m_nResourceType = RESTYPE_WAV;
    return (int)((double)m_nFileLength * 1000.0 /
                 ((double)pFileFormat->wBitsPerSample * (double)pFileFormat->nSamplesPerSec *
                  (double)pFileFormat->nChannels * 0.125));
}

int CExoXboxStream::OpenWMAFile(XBOXADPCMWAVEFORMAT* pFormat)  // Xbox 0x00166BD0
{
    WMAXMOFileHeader cHeader;

    if (m_pFileObject != NULL)
    {
        m_pFileObject->Release();
        m_pFileObject = NULL;
    }
    if (FAILED(WmaCreateDecoder(m_sFileName.CStr(), NULL, FALSE, WMA_LOOKAHEAD_SIZE, NUM_PACKETS, 1,
                                &pFormat->wfx, &m_pFileObject)))
    {
        return 0;
    }
    ((XWmaFileMediaObject*)m_pFileObject)->GetFileHeader(&cHeader);
    m_nResourceType = EXOSOUND_RESTYPE_WMA;
    return cHeader.dwDuration;
}

DWORD CExoXboxStream::GetPacketSize(XBOXADPCMWAVEFORMAT* pFormat, BOOL bWMA)  // Xbox 0x00166C50
{
    DWORD nBytes = 0;
    DWORD nSize = 0;
    DWORD nAlignment = max(pFormat->wfx.nBlockAlign * 512, 2048);
    if (bWMA != FALSE)
    {
        nBytes = pFormat->wfx.nAvgBytesPerSec * 333 / 1000;
    }
    else
    {
        nBytes = pFormat->wfx.nAvgBytesPerSec * 666 / 1000;
    }
    nSize = max(nAlignment, nBytes);
    m_nBlockAlign = pFormat->wfx.nBlockAlign;
    return (nSize - 1 + nAlignment) / nAlignment * nAlignment;
}

int CExoXboxStream::GetPendingPackets(DWORD* pnPending)  // Xbox 0x00166CB0
{
    DWORD nPending = 0;
    BOOL bFree = FALSE;
    CExoXboxStreamPacket* pPacket = m_aPackets;

    for (int nPacket = NUM_PACKETS; nPacket != 0; nPacket--)
    {
        if (pPacket->m_nStatus == XMEDIAPACKET_STATUS_PENDING)
        {
            nPending++;
        }
        else
        {
            bFree = TRUE;
        }
        pPacket++;
    }
    *pnPending = nPending;
    return bFree;
}

HRESULT CExoXboxStream::ReadPacket(DWORD nPacket)  // Xbox 0x00166CE0
{
    XMEDIAPACKET cPacket;
    DWORD nCompleted;
    HRESULT hr;

    ZeroMemory(&cPacket, sizeof(cPacket));
    cPacket.pvBuffer = (unsigned char*)m_pBuffer + m_nPacketSize * nPacket;
    cPacket.dwMaxSize = m_nPacketSize;
    cPacket.pdwCompletedSize = &nCompleted;
    cPacket.pdwStatus = &m_aPackets[nPacket].m_nStatus;
    m_aPackets[nPacket].m_nState = PACKET_READ;
    hr = m_pFileObject->Process(NULL, &cPacket);
    m_nPacketsRead++;
    if (nCompleted < m_nPacketSize)
    {
        cPacket.dwMaxSize = nCompleted;
        m_aPackets[nPacket].m_nCompletedSize = nCompleted;
        if (m_bLooping != 0)
        {
            if (m_nResourceType == EXOSOUND_RESTYPE_WMA)
            {
                m_pFileObject->Flush();
            }
            else
            {
                m_pFileObject->Seek(0, FILE_BEGIN, NULL);
            }
        }
        else
        {
            m_aPackets[nPacket].m_nLastPacket = m_nPacketsRead;
            m_bEndOfFile = TRUE;
        }
    }
    if (FAILED(hr) && hr != E_PENDING)
    {
        m_aPackets[nPacket].m_nState = PACKET_FREE;
        m_aPackets[nPacket].m_nStatus = 0;
        m_aPackets[nPacket].m_nCompletedSize = m_nPacketSize;
    }
    return S_OK;
}

HRESULT CExoXboxStream::SubmitPacket(DWORD nPacket)  // Xbox 0x00166E00
{
    XMEDIAPACKET cPacket;
    HRESULT hr = S_OK;

    ZeroMemory(&cPacket, sizeof(cPacket));
    cPacket.pvBuffer = (unsigned char*)m_pBuffer + nPacket * m_nPacketSize;
    cPacket.dwMaxSize = m_aPackets[nPacket].m_nCompletedSize;
    cPacket.pdwStatus = &m_aPackets[nPacket].m_nStatus;
    m_nPacketsSubmitted++;
    if (m_aPackets[nPacket].m_nLastPacket > 0)
    {
        if (m_nPacketsSubmitted == m_aPackets[nPacket].m_nLastPacket)
        {
            m_aPackets[nPacket].m_nState = PACKET_FREE;
            if (cPacket.dwMaxSize > 0)
            {
                m_pStream->Process(&cPacket, NULL);
            }
            m_pStream->Discontinuity();
            m_aPackets[nPacket].m_nCompletedSize = m_nPacketSize;
            m_bFinished = TRUE;
            return S_OK;
        }
    }
    else
    {
        m_aPackets[nPacket].m_nState = PACKET_FREE;
        if (cPacket.dwMaxSize > 0)
        {
            hr = m_pStream->Process(&cPacket, NULL);
        }
        m_aPackets[nPacket].m_nCompletedSize = m_nPacketSize;
        if (FAILED(hr))
        {
            return hr;
        }
    }
    return S_OK;
}

void CExoXboxStream::SetLooping(BOOL bLooping)  // Xbox 0x00166F00
{
    m_bLooping = bLooping;
}

void CExoXboxStream::Set3D(int b3D)  // Xbox 0x00166F10
{
    m_b3D = b3D;
}

CExoXboxStream::CExoXboxStream(CExoSoundInternal* pSoundInternal)  // Xbox 0x00166F20
{
    m_bLooping = 0;
    m_pSoundInternal = pSoundInternal;
    m_nPausePosition = 0;
    m_nFadeDuration = 0;
    m_nFadeStartTime = 0;
    m_b3D = 0;
    m_nPriorityGroup = CPriorityGroup::MUSIC_GROUP;
    CPriorityGroup* pGroup = pSoundInternal->GetPriorityGroup(CPriorityGroup::MUSIC_GROUP);
    if (pGroup != NULL)
    {
        m_nPriorityVolume = pGroup->m_nVolume;
    }
    else
    {
        m_nPriorityVolume = MAX_VOLUME;
    }
    m_pFileObject = NULL;
    m_pStream = NULL;
    m_pBuffer = NULL;
    m_nFileLength = 0;
    m_nFilePosition = 0;
    m_bPaused = 0;
    m_hFile = NULL;
    m_bFinished = TRUE;
    int nSourceId = pSoundInternal->m_nNextSourceId++;
    m_fMaxVolumeDist = 1.0f;
    m_bPlaying = FALSE;
    m_bPlayFailed = FALSE;
    m_bStarting = FALSE;
    m_bDeleted = FALSE;
    m_nStartTime = 0;
    m_nSourceId = nSourceId;
    m_bStopped = TRUE;
    m_nMagic = STREAM_MAGIC;
    m_nVolume = MAX_VOLUME;
    m_fMinVolumeDist = 10.0f;
    m_bHasStartedStreaming = FALSE;
    m_bReverbEnabled = TRUE;
    m_fFixedVariance = 0.0f;
    m_fPitchVariance = 0.0f;
}

BOOL CExoXboxStream::CreateStream(XBOXADPCMWAVEFORMAT* pFormat, BOOL bWMA)  // Xbox 0x00167030
{
    DSMIXBINVOLUMEPAIR aMixBinVolumePairs[6];
    DSMIXBINS cMixBins;
    DSSTREAMDESC cStreamDesc;

    ZeroMemory(&cStreamDesc, sizeof(cStreamDesc));
    cStreamDesc.dwMaxAttachedPackets = NUM_PACKETS;
    cStreamDesc.lpwfxFormat = &pFormat->wfx;
    if (m_b3D != 0)
    {
        cStreamDesc.dwFlags |= DSSTREAMCAPS_CTRL3D;
    }
    else if (m_nPriorityGroup == 8 || m_nPriorityGroup == 9 || m_nPriorityGroup == 1 ||
             m_nPriorityGroup == CPriorityGroup::MUSIC_GROUP || m_nPriorityGroup == 4)
    {

        cStreamDesc.lpMixBins = &cMixBins;
        cMixBins.dwMixBinCount = 6;
        cMixBins.lpMixBinVolumePairs = aMixBinVolumePairs;
        aMixBinVolumePairs[0].dwMixBin = DSMIXBIN_FRONT_LEFT;
        aMixBinVolumePairs[0].lVolume = DSBVOLUME_MAX;
        aMixBinVolumePairs[1].dwMixBin = DSMIXBIN_FRONT_RIGHT;
        aMixBinVolumePairs[1].lVolume = DSBVOLUME_MAX;
        aMixBinVolumePairs[2].dwMixBin = DSMIXBIN_FRONT_CENTER;
        if (m_nPriorityGroup == 8 || m_nPriorityGroup == 9)
        {
            aMixBinVolumePairs[2].lVolume = DSBVOLUME_MAX;
        }
        else
        {
            aMixBinVolumePairs[2].lVolume = EXOSOUND_MIN_VOLUME;
        }
        aMixBinVolumePairs[3].dwMixBin = DSMIXBIN_LOW_FREQUENCY;
        aMixBinVolumePairs[3].lVolume = DSBVOLUME_MAX;
        aMixBinVolumePairs[4].dwMixBin = DSMIXBIN_BACK_LEFT;
        aMixBinVolumePairs[4].lVolume = -1204;
        aMixBinVolumePairs[5].dwMixBin = DSMIXBIN_BACK_RIGHT;
        aMixBinVolumePairs[5].lVolume = -1204;
    }
    if (m_pStream == NULL)
    {
        if (FAILED(DirectSoundCreateStream(&cStreamDesc, &m_pStream)))
        {
            return FALSE;
        }
    }
    if (m_b3D != 0 && m_pStream != NULL && m_bReverbEnabled == FALSE)
    {
        DSI3DL2BUFFER cSource;

        ZeroMemory(&cSource, sizeof(cSource));
        cSource.lRoomHF = DSBVOLUME_MIN;
        cSource.lRoom = DSBVOLUME_MIN;
        m_pStream->SetI3DL2Source(&cSource, DS3D_DEFERRED);
    }
    m_nPacketSize = GetPacketSize(pFormat, bWMA);
    return TRUE;
}

HRESULT CExoXboxStream::Process()  // Xbox 0x001671B0
{
    DWORD nPacket;
    DWORD nProcessed = 0;
    DWORD nPending = 0;
    DWORD nStatus;
    HRESULT hr;

    if (m_pFileObject == NULL)
    {
        return S_OK;
    }
    DirectSoundDoWork();
    if (m_bFinished != FALSE)
    {
        return S_OK;
    }
    if (m_bPaused != 0)
    {
        return S_OK;
    }
    if (FAILED(m_pFileObject->GetStatus(&nStatus)))
    {
        return E_FAIL;
    }
    if ((nStatus & XMO_STATUSF_ACCEPT_OUTPUT_DATA) == 0)
    {
        return S_OK;
    }
    GetPendingPackets(&nPending);
    s_nFreePackets = NUM_PACKETS - nPending;
    if (nPending != NUM_PACKETS)
    {
        for (nPacket = 0; nPacket < NUM_PACKETS; nPacket++)
        {
            if (m_aPackets[nPacket].m_nStatus != XMEDIAPACKET_STATUS_PENDING)
            {
                nProcessed++;
                if (m_aPackets[nPacket].m_nState == PACKET_FREE)
                {
                    if (m_bEndOfFile != FALSE)
                    {
                        m_aPackets[nPacket].m_nStatus = XMEDIAPACKET_STATUS_PENDING;
                    }
                    else
                    {
                        hr = ReadPacket(nPacket);
                        if (FAILED(hr))
                        {
                            return hr;
                        }
                        if (m_bFinished != FALSE)
                        {
                            return S_OK;
                        }
                    }
                }
                if (m_aPackets[nPacket].m_nState == PACKET_READ)
                {
                    hr = SubmitPacket(nPacket);
                    if (FAILED(hr))
                    {
                        return hr;
                    }
                }
                else if (m_aPackets[nPacket].m_nState != PACKET_FREE)
                {
                    m_aPackets[nPacket].m_nState = PACKET_FREE;
                }
                if (nProcessed >= s_nFreePackets)
                {
                    break;
                }
            }
        }
    }
    m_bStarting = FALSE;
    return S_OK;
}

BOOL CExoXboxStream::IsPlaying()  // Xbox 0x001672C0
{
    DWORD nStatus = 0;

    if (m_bPaused != 0)
    {
        return TRUE;
    }
    if (m_pSoundInternal != NULL && m_pSoundInternal->m_bInitialized != FALSE && m_pStream != NULL)
    {
        m_pStream->GetStatus(&nStatus);
        if ((nStatus & DSSTREAMSTATUS_PLAYING) != 0)
        {
            return TRUE;
        }
        if ((nStatus & DSSTREAMSTATUS_STARVED) != 0)
        {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL CExoXboxStream::IsActive()  // Xbox 0x00167310
{
    return IsPlaying() || m_bStarting != FALSE;
}

void CExoXboxStream::Stop(BOOL bKeepPlaying)  // Xbox 0x00167330
{
    if (m_pStream != NULL)
    {
        m_pStream->FlushEx(0, 0);
        m_pStream->Release();
        m_pStream = NULL;
    }
    if (m_pBuffer != NULL)
    {
        XPhysicalFree(m_pBuffer);
        m_pBuffer = NULL;
    }
    m_nResourceType = RESTYPE_INVALID;
    m_nFadeDuration = 0;
    m_nFadeStartTime = 0;
    m_nPausePosition = 0;
    m_bFinished = TRUE;
    m_bEndOfFile = TRUE;
    if (bKeepPlaying == FALSE)
    {
        m_bPlaying = FALSE;
    }
    m_bStarting = FALSE;
    m_nStartTime = 0;
    m_bHasStartedStreaming = FALSE;
    m_bStopped = TRUE;
    m_bPaused = 0;
}

void CExoXboxStream::FadeAndStop(unsigned long nFadeTime)  // Xbox 0x001673B0
{
    if (nFadeTime <= EXOSOUND_MIN_FADE_TIME)
    {
        Stop(0);
        return;
    }
    if (m_pStream != NULL)
    {
        m_nFadeStartTime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000;
        m_nFadeDuration = nFadeTime - EXOSOUND_MIN_FADE_TIME;

        DSENVELOPEDESC cEnvelope = { 0 };
        cEnvelope.dwEG = DSEG_AMPLITUDE;
        cEnvelope.dwMode = DSEG_MODE_ATTACK;
        cEnvelope.dwAttack = 0;

        float fSeconds = (float)nFadeTime * 0.001f;
        cEnvelope.dwRelease = (DWORD)(fSeconds * 93.75f);
        cEnvelope.dwSustain = 255;
        m_pStream->SetEG(&cEnvelope);
        m_pStream->Discontinuity();
        m_pStream->FlushEx(0, DSSTREAMFLUSHEX_ASYNC | DSSTREAMFLUSHEX_ENVELOPE);
    }
}

void CExoXboxStream::Pause()  // Xbox 0x001674B0
{
    if (m_pSoundInternal->m_bInitialized != FALSE)
    {
        if (m_pStream != NULL && m_bPaused == 0)
        {
            m_pStream->Pause(DSSTREAMPAUSE_PAUSE);
            m_bPaused = 1;
        }
    }
}

void CExoXboxStream::Resume()  // Xbox 0x001674E0
{
    if (m_bPaused != 0)
    {
        if (m_pStream != NULL)
        {
            m_pStream->Pause(DSSTREAMPAUSE_RESUME);
            m_bPaused = 0;
        }
    }
}

void CExoXboxStream::SetPosition(const Vector& vPosition)  // Xbox 0x00167510
{
    m_vPosition = vPosition;
    if (m_b3D != 0)
    {
        if (m_pStream != NULL)
        {
            m_pStream->SetPosition(vPosition.m_fX, vPosition.m_fZ, vPosition.m_fY, DS3D_DEFERRED);
        }
    }
}

void CExoXboxStream::SetObstruction(float fObstruction)  // Xbox 0x00167560
{
    if (m_pStream != NULL)
    {
        DSI3DL2BUFFER cSource;

        ZeroMemory(&cSource, sizeof(cSource));
        cSource.Obstruction.lHFLevel = (int)(fObstruction * -2000.0f);
        cSource.Obstruction.flLFRatio = fObstruction * 0.25f;
        if (m_bReverbEnabled == FALSE)
        {
            cSource.lRoom = DSBVOLUME_MIN;
            cSource.lRoomHF = DSBVOLUME_MIN;
        }
        m_pStream->SetI3DL2Source(&cSource, DS3D_IMMEDIATE);
    }
}

void CExoXboxStream::CalculatePitchVarianceFrequency()  // Xbox 0x001675E0
{
    if (rand() % 2 != 0)
    {
        float fVariance = m_fPitchVariance;
        unsigned long nRange = (unsigned long)(fVariance * m_nSampleRate);
        if (nRange != 0)
        {
            m_nPitchRate = rand() % nRange + m_nPitchRate;
        }
    }
    else
    {
        float fVariance = m_fPitchVariance;
        unsigned long nRange = (unsigned long)(fVariance * m_nSampleRate * 0.5f);
        if (nRange != 0)
        {
            m_nPitchRate -= rand() % nRange;
        }
    }
}

void CExoXboxStream::SetVolume(unsigned char nVolume, int nSliderMode, float fScale, BOOL bDirect)  // Xbox 0x00167680
{
    nVolume = ExoSoundClampVolume(nVolume);
    int nMode = nSliderMode;
    if (nSliderMode == 0)
    {
        m_nVolume = nVolume;
    }
    int nSliderType = m_pSoundInternal->GetSliderType(this);
    if (m_pSoundInternal->GetMutable(this) != 0 && nSliderMode == 0)
    {
        float fFirst = m_pSoundInternal->GetSliderVolume(nSliderType, 1);
        nMode = m_pSoundInternal->GetSliderVolume(nSliderType, 0) != fFirst;
    }
    float fSlider = m_pSoundInternal->GetSliderVolume(nSliderType, nMode);
    float fVolumeScale = (m_nPriorityGroup == 4 || m_nPriorityGroup == 21) ? fScale : 1.0f;
    int nLevel = nVolume;
    if (bDirect == FALSE)
    {
        float fVolume = (float)m_nPriorityVolume * (float)nVolume * fSlider;
        nLevel = (int)(fVolume * fVolumeScale * (1.0f / 127.0f));
    }
    long nMillibels = ExoSoundVolumeToMillibels((unsigned char)nLevel, EXOSOUND_MIN_VOLUME);
    if (m_pStream != NULL)
    {
        m_pStream->SetVolume(nMillibels);
    }
}

void CExoXboxStream::SetPriorityGroup(unsigned char nPriorityGroup)  // Xbox 0x00167780
{
    CPriorityGroup* pGroup = m_pSoundInternal->GetPriorityGroup(nPriorityGroup);
    if (pGroup != NULL)
    {
        m_nPriorityGroup = nPriorityGroup;
    }
    else
    {
        pGroup = m_pSoundInternal->GetPriorityGroup(m_nPriorityGroup);
        if (pGroup == NULL)
        {
            return;
        }
    }
    m_nPriorityVolume = pGroup->m_nVolume;
    SetVolume(m_nVolume, 0, 1.0f, 0);
    float fMinVolumeDist = pGroup->m_fMinVolumeDist;
    m_fMaxVolumeDist = pGroup->m_fMaxVolumeDist;
    m_fMinVolumeDist = fMinVolumeDist;
}

BOOL CExoXboxStream::SetFixedVariance(float fVariance)  // Xbox 0x001677F0
{
    if (fVariance <= 2.0f && fVariance >= 0.5f)
    {
        m_fFixedVariance = fVariance;
        m_fPitchVariance = 0.0f;
        unsigned long nFixedRate = (unsigned long)((float)m_nSampleRate * fVariance);
        m_nFixedRate = nFixedRate;
        if (m_pStream != NULL && (IsPlaying() || m_bHasStartedStreaming != FALSE))
        {
            m_pStream->SetFrequency(nFixedRate);
        }
        return TRUE;
    }
    return FALSE;
}

void CExoXboxStream::SetPitchVariance(float fVariance)  // Xbox 0x00167890
{
    float fPitchVariance = min(1.0f, max(0.0f, fVariance));

    m_fPitchVariance = fPitchVariance;
    m_fFixedVariance = 0.0f;
    CalculatePitchVarianceFrequency();
    unsigned long nPitchRate = m_nPitchRate;
    if (m_pStream != NULL && (IsPlaying() || m_bHasStartedStreaming != FALSE))
    {
        m_pStream->SetFrequency(nPitchRate);
    }
}

int CExoXboxStream::Play(const CExoString& sFileName, unsigned short nResourceType, BOOL bVoice, BOOL bMusic,  // Xbox 0x00167910
                         BOOL bCached, BOOL bPaused)
{
    XBOXADPCMWAVEFORMAT wfxFormat;
    BOOL bDirect = bVoice != FALSE && bMusic != FALSE && bCached != FALSE;

    if (bDirect)
    {
        bCached = FALSE;
    }
    if (sFileName == "")
    {
        return 0;
    }
    m_resRef = sFileName;
    m_sFileName = sFileName;
    Stop(1);
    if (m_hFile != NULL)
    {
        CloseHandle(m_hFile);
    }

    int nDuration;
    if (nResourceType == RESTYPE_WAV)
    {
        nDuration = OpenWaveFile(&wfxFormat, bCached);
    }
    else
    {
        nDuration = OpenWMAFile(&wfxFormat);
    }
    if (nDuration == 0)
    {
        return 0;
    }
    if (CreateStream(&wfxFormat, nResourceType == EXOSOUND_RESTYPE_WMA) == 0)
    {
        return 0;
    }
    m_bStopped = FALSE;
    SetPosition(m_vPosition);
    if (m_pBuffer == NULL)
    {
        m_pBuffer = XPhysicalAlloc(NUM_PACKETS * m_nPacketSize, MAXULONG_PTR, 0, PAGE_READWRITE | PAGE_NOCACHE);
        if (m_pBuffer == NULL)
        {
            return 0;
        }
    }
    CExoXboxStreamPacket* pPacket = m_aPackets;
    for (int nPacket = NUM_PACKETS; nPacket != 0; nPacket--)
    {
        pPacket->m_nCompletedSize = m_nPacketSize;
        pPacket->m_nStatus = 0;
        pPacket->m_nState = PACKET_FREE;
        pPacket->m_nLastPacket = 0;
        pPacket++;
    }
    m_bEndOfFile = FALSE;
    m_nPacketsRead = 0;
    m_nPacketsSubmitted = 0;
    SetVolume(m_nVolume, 0, m_pSoundInternal->m_fVolumeScale, bDirect);
    if (m_b3D != 0)
    {
        m_pStream->SetMinDistance(m_fMaxVolumeDist, DS3D_DEFERRED);
        m_pStream->SetMaxDistance(m_fMinVolumeDist, DS3D_DEFERRED);
    }
    m_bFinished = FALSE;
    m_bStarting = TRUE;
    m_bHasStartedStreaming = TRUE;
    m_bPlaying = TRUE;
    if (bPaused != FALSE)
    {
        Pause();
    }
    m_nSampleRate = wfxFormat.wfx.nSamplesPerSec;
    m_nPitchRate = wfxFormat.wfx.nSamplesPerSec;
    if (m_fPitchVariance != 0.0f)
    {
        CalculatePitchVarianceFrequency();
    }
    if (m_fFixedVariance != 0.0f)
    {
        m_nFixedRate = (unsigned long)((float)m_nSampleRate * m_fFixedVariance);
    }
    return nDuration;
}

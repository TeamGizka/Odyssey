///////////////////////////////////////////////////////////////////////////////
//  SoundAPI.cpp
//
//  The sound layer of the PC build: samples and streams over DirectSound,
//  their Ogg Vorbis and wave files.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include <stdio.h>
#include "SoundAPI.h"

// A sound is named by one number: its place in the table, its flags and its channel
#define SOUND_INVALID               0xFFFFFFFF
#define SOUND_FREED                 0xFEEEFEEE
#define SOUND_INDEX(n)              ((n) & 0xFFFF)
#define SOUND_FLAGS(n)              (((n) >> 16) & 0xFFF)
#define SOUND_CHANNEL(n)            ((n) >> 28)
#define MAKE_SOUND(nIndex, nFlags, nChannel)    (SOUND_INDEX(nIndex) | ((((nFlags) & 0xFFF) | ((nChannel) << 12)) << 16))

#define CHANNEL_MAX                 8
#define CHANNEL_ALL                 15

// The bit of s_nLoadSoundFlags that keeps the 3D sounds in software
#define SOUNDSYSTEM_SOFTWARE_3D     0x0004
// The bit that reads only the first second of a sample when it is loaded
#define SOUNDSYSTEM_LOAD_PART       0x0008

// Shorter sounds are not played as a pair, milliseconds
#define SOUND_MIN_3D_LENGTH         150

// What a delay in milliseconds takes of the data, in whole samples
#define SOUND_DELAY_BYTES(nDelay, nBytesPerSecond)      (((unsigned long)(long)(((nDelay) * 0.001f) * (nBytesPerSecond)) + 1) & 0xFFFFFFFE)

#define SOUNDFLAG_STATIC            0x0001
#define SOUNDFLAG_DUPLICATE         0x0002
#define SOUNDFLAG_STREAM            0x0004
#define SOUNDFLAG_OGG               0x000C
#define SOUNDFLAG_STEREO_PAIR       0x0010
#define SOUNDFLAG_SINGLE            0x0020
#define SOUNDFLAG_SHARED            0x0040
#define SOUNDFLAG_DUPLICATES        0x0080
#define SOUNDFLAG_READY             0x0080
#define SOUNDFLAG_PLAYING           0x0100
#define SOUNDFLAG_LOOP              0x0200
#define SOUNDFLAG_PAUSED            0x1000
#define SOUNDFLAG_ENDED             0x2000
#define SOUNDFLAG_WRAPPED           0x4000
#define SOUNDFLAG_LOADED            0x8000

#define MAX_SOUNDS                  256

#define SOUNDPARAM_VOLUME           1
#define SOUNDPARAM_PAN              2
#define SOUNDPARAM_FREQUENCY        3
#define SOUNDPARAM_BASE_FREQUENCY           4
#define SOUNDPARAM_LENGTH           5

#define SOUNDPARAM_3D_POSITION              6
#define SOUNDPARAM_3D_VELOCITY              7
#define SOUNDPARAM_3D_INSIDE_CONE_ANGLE     8
#define SOUNDPARAM_3D_OUTSIDE_CONE_ANGLE    9
#define SOUNDPARAM_3D_CONE_ORIENTATION      10
#define SOUNDPARAM_3D_CONE_OUTSIDE_VOLUME   11
#define SOUNDPARAM_3D_MIN_DISTANCE          12
#define SOUNDPARAM_3D_MAX_DISTANCE          13
#define SOUNDPARAM_3D_MODE                  14

#define SOUNDSTATUS_LOADED          0x0080
#define SOUNDSTATUS_PLAYING         0x0100
#define SOUNDSTATUS_LOOPING         0x0200
#define SOUNDSTATUS_STOPPED         0x0400
#define SOUNDSTATUS_PAUSED          0x1000

#define STEREO_PAIR_VOLUME          350
#define DEFAULT_FREQUENCY           44100
#define VOLUME_FADE_STEP            15
#define MIN_WATCH_TIME              1500

// How far the write cursor stands before the play cursor when a driver reports the same place for both
#define WRITE_CURSOR_LEAD           64

// Whether a place of a ring buffer lies between two others
#define IN_RING_RANGE(nPosition, nStart, nEnd, nSize)   \
    ((nEnd) > (nStart) ? ((nPosition) >= (nStart) && (nPosition) <= (nEnd)) : (((nPosition) >= (nStart) && (nPosition) <= (nSize)) || (nPosition) <= (nEnd)))

#define CHECK_DSOUND(call)          { HRESULT hResult = (call); if (hResult != DS_OK) DSoundError(hResult, __FILE__, __LINE__); }

///////////////////////////////////////////////////////////////////////////////
//  The Vorbis library, as far as the sounds use it
///////////////////////////////////////////////////////////////////////////////

struct vorbis_info
{
    int version;                            // +0
    int channels;                           // +4
    long rate;                              // +8
};

struct ov_callbacks
{
    size_t (*read_func)(void* ptr, size_t size, size_t nmemb, void* datasource);
    int (*seek_func)(void* datasource, __int64 offset, int whence);
    int (*close_func)(void* datasource);
    long (*tell_func)(void* datasource);
};

struct OggVorbis_File
{
    unsigned char m_pReserved0[72];         // +0
    vorbis_info* vi;                        // +72
    unsigned char m_pReserved76[644];       // +76
};

extern "C"
{
int ov_test_callbacks(void* datasource, OggVorbis_File* vf, char* initial, long ibytes, ov_callbacks callbacks);
int ov_test_open(OggVorbis_File* vf);
int ov_clear(OggVorbis_File* vf);
__int64 ov_pcm_total(OggVorbis_File* vf, int i);
int ov_pcm_seek(OggVorbis_File* vf, __int64 pos);
long ov_read(OggVorbis_File* vf, char* buffer, int length, int bigendianp, int word, int sgned, int* bitstream);
}

///////////////////////////////////////////////////////////////////////////////
//  The sounds
///////////////////////////////////////////////////////////////////////////////

// The file of an Ogg Vorbis sound, or its part of a larger file (20 bytes)
struct OggDataSource
{
    HANDLE m_hFile;                         // +0
    long m_nStart;                          // +4
    long m_nEnd;                            // +8
    int m_nReserved12;                      // +12, not named yet
    long m_nPosition;                       // +16
};

// 808 bytes
struct HSample
{
    IDirectSoundBuffer8** m_ppBuffers;      // +0, one for each channel
    unsigned long m_nFlags;                 // +4
    int m_nNumBuffers;                      // +8
    unsigned int m_nFrequency;              // +12, samples per second
    unsigned int m_nBytesPerSecond;         // +16
    int m_nVolume;                          // +20
    unsigned int m_nLength;                 // +24, milliseconds
    unsigned int m_nStartTime;              // +28
    IDirectSoundBuffer8** m_ppDuplicates;   // +32
    short m_nNumDuplicates;                 // +36
    unsigned short m_nDuplicatesUsed;       // +38, one bit for each duplicate
    HSample* m_pSource;                     // +40, the sound this one takes its buffers from
    HMMIO m_hWaveFile;                      // +44
    int m_nDataOffset;                      // +48, of the samples in the wave file
    unsigned int m_nStreamBufferSize;       // +52
    unsigned int m_nStreamPosition;         // +56
    unsigned int m_nStreamChunkSize;        // +60, what one update fills
    unsigned char* m_pStreamBuffer;         // +64
    OggDataSource m_cOggSource;             // +68
    OggVorbis_File m_cOggFile;              // +88
};

// 832 bytes; the front is a HSample
struct HStream
{
    IDirectSoundBuffer8** m_ppBuffers;
    unsigned long m_nFlags;
    int m_nNumBuffers;
    unsigned int m_nFrequency;
    unsigned int m_nBytesPerSecond;
    int m_nVolume;
    unsigned int m_nLength;
    unsigned int m_nStartTime;
    IDirectSoundBuffer8** m_ppDuplicates;
    short m_nNumDuplicates;
    unsigned short m_nDuplicatesUsed;
    HSample* m_pSource;
    HMMIO m_hWaveFile;
    int m_nDataOffset;
    unsigned int m_nStreamBufferSize;
    unsigned int m_nStreamPosition;
    unsigned int m_nStreamChunkSize;
    unsigned char* m_pStreamBuffer;
    OggDataSource m_cOggSource;
    OggVorbis_File m_cOggFile;
    unsigned long m_nNotifySound;           // +808
    bool m_bNotify;                         // +812
    int m_nReserved816;                     // +816, not named yet
    _PCSoundCue* m_pCue;                    // +820
    void* m_pUserData;                      // +824
    unsigned int m_nLeadTime;               // +828, silence before the sound, milliseconds
};

// A sound whose end is watched, or whose end is to be reported (24 bytes)
struct SoundNotification
{
    unsigned long m_nSound;                 // +0
    HSample* m_pSample;                     // +4
    int m_nType;                            // +8
    _PCSoundCue* m_pCue;                    // +12
    void* m_pUserData;                      // +16
    SoundNotification* m_pNext;             // +20
};

void DSoundPrint(const char* szFormat, ...);
void DSoundError(HRESULT hResult, char* szFile, int nLine);
HMMIO OpenWaveFile(char* szFile, WAVEFORMATEX* pFormat, DWORD* pnSize);
char* LoadWaveFile(char* szFile, WAVEFORMATEX* pFormat, DWORD* pnSize);
void UpdateStream(unsigned long nSound);
void UpdateSample(unsigned long nSound);
void SOUNDAPI_Stop(unsigned long nSound);

static CRITICAL_SECTION s_cCriticalSection = { 0 };
static DSCAPS s_cCaps = { 0 };
static HSample s_aSamples[MAX_SOUNDS] = { 0 };
static DS3DLISTENER s_cListener = { 0 };
static SoundNotification* s_pWatches = NULL;
static SoundNotification* s_pNotifications = NULL;
static HSample s_aDuplicates[MAX_SOUNDS] = { 0 };
static HStream s_aStreams[MAX_SOUNDS] = { 0 };
static IDirectSoundBuffer* s_pPrimaryBuffer = NULL;
int g_bNoSound = FALSE;
static IDirectSound8* s_pDirectSound = NULL;
static DWORD s_nSpeakerConfig = 0;
static unsigned long s_nLoadSoundFlags = 0;
static int s_nLoadSoundDelay = 0;
static int s_bPaused = FALSE;
static long s_nOggStart = 0;
static long s_nOggEnd = 0;
static int s_nOggReserved = 0;
static bool s_bStereoPair = false;
static IDirectSound3DListener8* s_pListener = NULL;

// PC 0x006704F0
size_t OggReadPart(void* pData, size_t nSize, size_t nCount, void* pDataSource)
{
    OggDataSource* pSource = (OggDataSource*)pDataSource;
    DWORD nRead = 0;
    DWORD nToRead = nCount * nSize;
    if ((unsigned long)pSource->m_nPosition >= (unsigned long)pSource->m_nEnd)
        return 0;
    if (pSource->m_nPosition + nToRead > (unsigned long)pSource->m_nEnd)
        nToRead = pSource->m_nEnd - pSource->m_nPosition;
    ReadFile(pSource->m_hFile, pData, nToRead, &nRead, NULL);
    pSource->m_nPosition += nRead;
    return nRead;
}

// PC 0x00670550
int OggSeekPart(void* pDataSource, __int64 nOffset, int nWhence)
{
    OggDataSource* pSource = (OggDataSource*)pDataSource;
    DWORD nMethod = FILE_BEGIN;
    long nPosition;
    if (nWhence == SEEK_SET)
    {
        nPosition = (long)nOffset + pSource->m_nStart;
    }
    else if (nWhence == SEEK_CUR)
    {
        nMethod = FILE_CURRENT;
        nPosition = (long)nOffset;
    }
    else
    {
        nPosition = (long)nOffset + pSource->m_nEnd;
    }
    pSource->m_nPosition = SetFilePointer(pSource->m_hFile, nPosition, NULL, nMethod);
    return pSource->m_nPosition != -1 ? 0 : -1;
}

// PC 0x006705A0
long OggTellPart(void* pDataSource)
{
    OggDataSource* pSource = (OggDataSource*)pDataSource;
    return SetFilePointer(pSource->m_hFile, 0, NULL, FILE_CURRENT) - pSource->m_nStart;
}

int OggClosePart(void* pDataSource)
{
    return 0;
}

// PC 0x006705C0
size_t OggRead(void* pData, size_t nSize, size_t nCount, void* pDataSource)
{
    OggDataSource* pSource = (OggDataSource*)pDataSource;
    DWORD nRead = 0;
    ReadFile(pSource->m_hFile, pData, nCount * nSize, &nRead, NULL);
    return nRead;
}

// PC 0x00670600
int OggSeek(void* pDataSource, __int64 nOffset, int nWhence)
{
    OggDataSource* pSource = (OggDataSource*)pDataSource;
    DWORD nMethod;
    if (nWhence == SEEK_SET)
        nMethod = FILE_BEGIN;
    else if (nWhence == SEEK_CUR)
        nMethod = FILE_CURRENT;
    else
        nMethod = FILE_END;
    return SetFilePointer(pSource->m_hFile, (long)nOffset, NULL, nMethod) != INVALID_SET_FILE_POINTER ? 0 : -1;
}

// PC 0x00670640
long OggTell(void* pDataSource)
{
    return SetFilePointer(((OggDataSource*)pDataSource)->m_hFile, 0, NULL, FILE_CURRENT);
}

int OggClose(void* pDataSource)
{
    return 0;
}

// PC 0x00670660
static char* LoadOggFile(const char* szFile, WAVEFORMATEX* pFormat, unsigned int* pnSize, unsigned int* pnBufferSize)
{
    OggDataSource cSource;
    OggVorbis_File cFile;
    ov_callbacks cCallbacks;

    cSource.m_hFile = CreateFile(szFile, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (cSource.m_hFile == INVALID_HANDLE_VALUE)
        return NULL;
    if (cSource.m_hFile == NULL)
        return NULL;
    cSource.m_nPosition = 0;
    if (s_nOggStart != 0)
    {
        cSource.m_nStart = s_nOggStart;
        cSource.m_nEnd = s_nOggEnd;
        cSource.m_nReserved12 = s_nOggReserved;
        cCallbacks.read_func = OggReadPart;
        cCallbacks.close_func = OggClosePart;
        cCallbacks.seek_func = OggSeekPart;
        cCallbacks.tell_func = OggTellPart;
        cSource.m_nPosition = SetFilePointer(cSource.m_hFile, s_nOggStart, NULL, FILE_BEGIN);
        s_nOggStart = 0;
        s_nOggEnd = 0;
        s_nOggReserved = 0;
    }
    else
    {
        cSource.m_nStart = 0;
        cSource.m_nEnd = 0;
        cSource.m_nReserved12 = 0;
        cCallbacks.read_func = OggRead;
        cCallbacks.close_func = OggClose;
        cCallbacks.seek_func = OggSeek;
        cCallbacks.tell_func = OggTell;
    }
    if (ov_test_callbacks(&cSource, &cFile, NULL, 0, cCallbacks) != 0)
    {
        CloseHandle(cSource.m_hFile);
        return NULL;
    }
    if (ov_test_open(&cFile) != 0)
    {
        CloseHandle(cSource.m_hFile);
        return NULL;
    }
    pFormat->wFormatTag = WAVE_FORMAT_PCM;
    pFormat->nChannels = cFile.vi->channels;
    pFormat->wBitsPerSample = 16;
    pFormat->nSamplesPerSec = cFile.vi->rate;
    pFormat->nAvgBytesPerSec = pFormat->nChannels * pFormat->nSamplesPerSec * 2;
    pFormat->nBlockAlign = pFormat->nChannels * 2;
    pFormat->cbSize = 0;
    unsigned int nSize;
    __int64 nTotal = ov_pcm_total(&cFile, -1);
    if (nTotal > 0)
    {
        nSize = (unsigned int)(nTotal * pFormat->nAvgBytesPerSec / pFormat->nSamplesPerSec);
        if (nSize == 0)
            nSize = pFormat->nAvgBytesPerSec * 5;
    }
    else
    {
        nSize = pFormat->nAvgBytesPerSec * 5;
    }
    *pnSize = nSize;
    *pnBufferSize = nSize;
    char* pData = new char[nSize];
    if (pData == NULL)
    {
        ov_clear(&cFile);
        CloseHandle(cSource.m_hFile);
        return NULL;
    }
    memset(pData, 0, nSize);
    if (g_bNoSound != TRUE)
    {
        unsigned int nRead = 0;
        int nBitStream = 0;
        int nCount;
        do
        {
            if (nRead >= nSize)
                break;
            nCount = ov_read(&cFile, pData + nRead, nSize - nRead, 0, 2, 1, &nBitStream);
            nRead += nCount;
        }
        while (nCount != 0);
    }
    ov_clear(&cFile);
    CloseHandle(cSource.m_hFile);
    return pData;
}

// PC 0x006708B0
static HSample* GetStreamingOrStaticHSample(unsigned long nSound, int* pnIndex, int* pnFlags, int* pnChannel)
{
    if (nSound == SOUND_INVALID || nSound == SOUND_FREED)
        return NULL;
    *pnChannel = SOUND_CHANNEL(nSound);
    *pnFlags = SOUND_FLAGS(nSound);
    *pnIndex = SOUND_INDEX(nSound);
    if (*pnChannel > CHANNEL_MAX && *pnChannel != CHANNEL_ALL)
        return NULL;
    if ((*pnFlags & SOUNDFLAG_STATIC) && *pnIndex < MAX_SOUNDS)
        return &s_aSamples[*pnIndex];
    if ((*pnFlags & SOUNDFLAG_STREAM) && *pnIndex < MAX_SOUNDS)
        return (HSample*)&s_aStreams[*pnIndex];
    if ((*pnFlags & SOUNDFLAG_DUPLICATE) && *pnIndex < MAX_SOUNDS)
        return &s_aDuplicates[*pnIndex];
    return NULL;
}

// PC 0x00670960
static unsigned long GetFreeSound(int nFlags, int* pnMax)
{
    int nIndex = 0;
    if (nFlags & SOUNDFLAG_STATIC)
    {
        if (g_bNoSound == TRUE)
        {
            while (s_aSamples[nIndex].m_nNumBuffers != 0)
                nIndex++;
        }
        else
        {
            while (s_aSamples[nIndex].m_ppBuffers != NULL)
                nIndex++;
        }
    }
    else if (nFlags & SOUNDFLAG_STREAM)
    {
        if (g_bNoSound == TRUE)
        {
            while (s_aStreams[nIndex].m_nNumBuffers != 0)
                nIndex++;
        }
        else
        {
            while (s_aStreams[nIndex].m_ppBuffers != NULL)
                nIndex++;
        }
    }
    else if (nFlags & SOUNDFLAG_DUPLICATE)
    {
        if (g_bNoSound == TRUE)
        {
            while (s_aDuplicates[nIndex].m_nNumBuffers != 0)
                nIndex++;
        }
        else
        {
            while (s_aDuplicates[nIndex].m_ppBuffers != NULL)
                nIndex++;
        }
    }
    else
    {
        *pnMax = -1;
        return SOUND_INVALID;
    }
    *pnMax = MAX_SOUNDS;
    return (nIndex & 0xFFFF) | ((nFlags & 0xFFF) << 16);
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00670A80
static int GetFreeBuffer(HSample* pSample)
{
    DWORD nValue;
    int nBuffer = 0;
    if (g_bNoSound == TRUE)
        return 0;
    int i;
    for (i = 0; i < pSample->m_nNumBuffers; i++)
    {
        CHECK_DSOUND(pSample->m_ppBuffers[i]->GetStatus(&nValue));
        if ((nValue & (DSBSTATUS_PLAYING | DSBSTATUS_LOOPING)) == 0)
            return i;
    }
    // All of them play: the one that is furthest
    DWORD nFurthest;
    for (i = 0; i < pSample->m_nNumBuffers; i++)
    {




        CHECK_DSOUND(pSample->m_ppBuffers[nBuffer]->GetCurrentPosition(&nValue, NULL));
        if (i == 0)
        {
            nFurthest = nValue;
            nBuffer = 0;
        }
        else if (nValue > nFurthest)
        {
            nFurthest = nValue;
            nBuffer = i;
        }
    }
    return nBuffer;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00670B40
static bool FillBuffer(IDirectSoundBuffer8* pBuffer, DWORD nOffset, char* pData, DWORD nBytes)
{
    void* pPart1 = NULL;
    void* pPart2 = NULL;
    DWORD nPart1 = 0;
    DWORD nPart2 = 0;
    HRESULT hResult = pBuffer->Lock(nOffset, nBytes, &pPart1, &nPart1, &pPart2, &nPart2, DSBLOCK_ENTIREBUFFER);
    if (hResult == DSERR_BUFFERLOST)
    {
        CHECK_DSOUND(pBuffer->Restore());
        void* pLost1 = NULL;
        void* pLost2 = NULL;
        DWORD nLost1 = 0;
        DWORD nLost2 = 0;
        if (SUCCEEDED(pBuffer->Lock(0, 0, &pLost1, &nLost1, &pLost2, &nLost2, DSBLOCK_ENTIREBUFFER)))
        {
            memset(pLost1, 0, nLost1);
            if (pLost2 != NULL)
                memset(pLost2, 0, nLost2);









            CHECK_DSOUND(pBuffer->Unlock(pLost1, nLost1, pLost2, nLost2));
        }
        hResult = pBuffer->Lock(nOffset, nBytes, &pPart1, &nPart1, &pPart2, &nPart2, DSBLOCK_ENTIREBUFFER);
    }
    if (hResult != DS_OK)


        DSoundError(hResult, __FILE__, __LINE__);
    if (SUCCEEDED(hResult))
    {
        memcpy(pPart1, pData, nPart1);
        if (pPart2 != NULL)
            memcpy(pPart2, pData + nPart1, nPart2);







        CHECK_DSOUND(pBuffer->Unlock(pPart1, nPart1, pPart2, nPart2));
        return true;
    }
    return false;
}

// PC 0x00670D10
void SOUNDAPI_SetNoSound(int bNoSound)
{
    g_bNoSound = bNoSound;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x006759D0
void SOUNDAPI_Init(HWND hWindow, bool bPriority)
{
    s_nLoadSoundFlags = 0;
    s_nLoadSoundDelay = 0;
    if (g_bNoSound != TRUE)
    {
        CHECK_DSOUND(DirectSoundCreate8(&DSDEVID_DefaultPlayback, &s_pDirectSound, NULL));
        memset(&s_cCaps, 0, sizeof(s_cCaps));
        s_cCaps.dwSize = sizeof(s_cCaps);



        CHECK_DSOUND(s_pDirectSound->GetCaps(&s_cCaps));


        CHECK_DSOUND(s_pDirectSound->GetSpeakerConfig(&s_nSpeakerConfig));


        CHECK_DSOUND(s_pDirectSound->SetCooperativeLevel(hWindow, bPriority ? DSSCL_EXCLUSIVE : DSSCL_NORMAL));
    }
    InitializeCriticalSection(&s_cCriticalSection);
    memset(s_aSamples, 0, sizeof(s_aSamples));
    memset(s_aDuplicates, 0, sizeof(s_aDuplicates));
    memset(s_aStreams, 0, sizeof(s_aStreams));
    if (g_bNoSound != TRUE)
    {
        DSBUFFERDESC cDesc;
        memset(&cDesc, 0, sizeof(cDesc));
        cDesc.dwSize = sizeof(cDesc);
        cDesc.dwFlags = DSBCAPS_PRIMARYBUFFER | DSBCAPS_CTRL3D | DSBCAPS_CTRLVOLUME;
        HRESULT hResult = s_pDirectSound->CreateSoundBuffer(&cDesc, &s_pPrimaryBuffer, NULL);
        if (SUCCEEDED(hResult))
        {













            CHECK_DSOUND(s_pPrimaryBuffer->Play(0, 0, DSBPLAY_LOOPING));




            CHECK_DSOUND(s_pPrimaryBuffer->QueryInterface(IID_IDirectSound3DListener8, (void**)&s_pListener));
            memset(&s_cListener, 0, sizeof(s_cListener));
            s_cListener.dwSize = sizeof(s_cListener);



            CHECK_DSOUND(s_pListener->GetAllParameters(&s_cListener));
            s_cListener.flDistanceFactor = 1.0f;
            s_cListener.vPosition.x = 0.0f;
            s_cListener.vPosition.y = 0.0f;
            s_cListener.vPosition.z = 0.0f;








            CHECK_DSOUND(s_pListener->SetAllParameters(&s_cListener, DS3D_IMMEDIATE));
        }
        else
        {



















































            DSoundError(hResult, __FILE__, __LINE__);
        }
    }
}

// PC 0x00670D20
void SOUNDAPI_Shutdown()
{
    if (g_bNoSound == TRUE)
    {
        EnterCriticalSection(&s_cCriticalSection);
        memset(s_aSamples, 0, sizeof(s_aSamples));
        memset(s_aDuplicates, 0, sizeof(s_aDuplicates));
        memset(s_aStreams, 0, sizeof(s_aStreams));
        LeaveCriticalSection(&s_cCriticalSection);
        return;
    }
    if (s_pDirectSound == NULL)
        return;
    int i;
    int j;
    EnterCriticalSection(&s_cCriticalSection);
    for (i = 0; i < MAX_SOUNDS; i++)
    {
        if (s_aSamples[i].m_ppBuffers != NULL)
        {
            for (j = 0; j < s_aSamples[i].m_nNumBuffers; j++)
            {
                if (s_aSamples[i].m_ppBuffers[j] != NULL)
                {
                    s_aSamples[i].m_ppBuffers[j]->Release();
                    s_aSamples[i].m_ppBuffers[j]->Release();
                }
            }
            delete s_aSamples[i].m_ppBuffers;
            s_aSamples[i].m_ppBuffers = NULL;
        }
    }
    memset(s_aSamples, 0, sizeof(s_aSamples));
    for (i = 0; i < MAX_SOUNDS; i++)
    {
        if (s_aDuplicates[i].m_ppBuffers != NULL)
        {
            for (j = 0; j < s_aDuplicates[i].m_nNumBuffers; j++)
            {
                if (s_aDuplicates[i].m_ppBuffers[j] != NULL)
                {
                    s_aDuplicates[i].m_ppBuffers[j]->Release();
                    s_aDuplicates[i].m_ppBuffers[j]->Release();
                }
            }
            delete s_aDuplicates[i].m_ppBuffers;
            s_aDuplicates[i].m_ppBuffers = NULL;
        }
    }
    memset(s_aDuplicates, 0, sizeof(s_aDuplicates));
    for (i = 0; i < MAX_SOUNDS; i++)
    {
        if (s_aStreams[i].m_ppBuffers != NULL)
        {
            delete s_aStreams[i].m_pStreamBuffer;
            if (s_aStreams[i].m_cOggSource.m_hFile != NULL)
            {
                ov_clear(&s_aStreams[i].m_cOggFile);
                CloseHandle(s_aStreams[i].m_cOggSource.m_hFile);
                s_aStreams[i].m_cOggSource.m_hFile = NULL;
            }
            if (s_aStreams[i].m_hWaveFile != NULL)
                mmioClose(s_aStreams[i].m_hWaveFile, 0);
            for (j = 0; j < s_aStreams[i].m_nNumBuffers; j++)
            {
                if (s_aStreams[i].m_ppBuffers[j] != NULL)
                {
                    s_aStreams[i].m_ppBuffers[j]->Release();
                    s_aStreams[i].m_ppBuffers[j]->Release();
                }
            }
            delete s_aStreams[i].m_ppBuffers;
            s_aStreams[i].m_ppBuffers = NULL;
        }
    }
    memset(s_aStreams, 0, sizeof(s_aStreams));
    LeaveCriticalSection(&s_cCriticalSection);
}

// PC 0x00670F10
unsigned long SOUNDAPI_GetDirectSound()
{
    return (unsigned long)s_pDirectSound;
}

// PC 0x00670F20
void SOUNDAPI_LoadSoundFlags(unsigned long nFlags)
{
    if (nFlags == 0)
        s_nLoadSoundFlags = 0;
    else
        s_nLoadSoundFlags |= nFlags;
}

// PC 0x00670F40
void SOUNDAPI_LoadSoundDelay(int nDelay)
{
    s_nLoadSoundDelay = nDelay;
}

// PC 0x00670F50
bool SOUNDAPI_IsLoaded(unsigned long nSound)
{
    int nIndex = 0;
    int nFlags = 0;
    int nChannel = 0;
    if (nSound == SOUND_INVALID)
        return false;
    HSample* pSample = GetStreamingOrStaticHSample(nSound, &nIndex, &nFlags, &nChannel);
    if (pSample == NULL)
        return false;
    if (g_bNoSound != TRUE && pSample->m_ppBuffers == NULL)
        return false;
    return true;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00670FB0
unsigned long SOUNDAPI_Load(char* szFile, unsigned int nFlags, int nDuplicates, int nPriority)
{
    char* pData = NULL;
    IDirectSoundBuffer* pBuffer;
    WAVEFORMATEX cFormat;
    DSBUFFERDESC cDesc;
    if (g_bNoSound == TRUE)
    {
        s_nLoadSoundFlags &= ~SOUNDSYSTEM_LOAD_PART;
        nFlags &= ~SOUNDFLAG_OGG;
        if (nFlags == 0)
            nFlags = SOUNDFLAG_STATIC;
    }
    else if (s_pDirectSound == NULL)
    {
        s_nLoadSoundDelay = 0;
        return SOUND_INVALID;
    }
    EnterCriticalSection(&s_cCriticalSection);
    int nMax;
    unsigned long nSound = GetFreeSound(nFlags, &nMax);
    if (nMax < 0)
    {
        LeaveCriticalSection(&s_cCriticalSection);
        s_nLoadSoundDelay = 0;
        return SOUND_INVALID;
    }
    int nIndex;
    int nSampleFlags;
    int nChannel;
    HSample* pSample = GetStreamingOrStaticHSample(nSound, &nIndex, &nSampleFlags, &nChannel);
    if (pSample == NULL)
    {
        LeaveCriticalSection(&s_cCriticalSection);
        s_nLoadSoundDelay = 0;
        return SOUND_INVALID;
    }
    memset(pSample, 0, sizeof(HSample));
    if (g_bNoSound != TRUE && nChannel >= nMax)
    {
        DSoundPrint("\t\tDSERROR! Too many sound effects, %s\r\n", szFile);
        LeaveCriticalSection(&s_cCriticalSection);
        s_nLoadSoundDelay = 0;
        return SOUND_INVALID;
    }
    DWORD nSize;
    unsigned int nTotal;
    pSample->m_nVolume = 0;
    if (nFlags & SOUNDFLAG_STREAM)
    {
        HStream* pStream = (HStream*)pSample;
        pStream->m_nLeadTime = s_nLoadSoundDelay;
        if (nDuplicates != SOUNDFLAG_SINGLE && (!(s_nLoadSoundFlags & SOUNDSYSTEM_SOFTWARE_3D) || !(nFlags & SOUNDFLAG_DUPLICATE)))
        {
            if (g_bNoSound != TRUE)
                delete pSample->m_ppBuffers;
            pSample->m_ppBuffers = NULL;
            pSample->m_nNumBuffers = 0;
            pSample->m_nFlags = 0;
            LeaveCriticalSection(&s_cCriticalSection);
            s_nLoadSoundDelay = 0;
            return SOUND_INVALID;
        }
        char cLast = szFile[strlen(szFile) - 1];
        if (cLast != 'g' && cLast != 'G')
        {
            pSample->m_nFlags |= SOUNDFLAG_STREAM;
            pSample->m_hWaveFile = OpenWaveFile(szFile, &cFormat, &nSize);
            if (pSample->m_hWaveFile == NULL)
            {
                if (g_bNoSound != TRUE)
                    delete pSample->m_ppBuffers;
                pSample->m_ppBuffers = NULL;
                pSample->m_nNumBuffers = 0;
                pSample->m_nFlags = 0;
                DSoundPrint("\t\tDSERROR! Unable to load Streaming WAV file %s!\r\n", szFile);
                LeaveCriticalSection(&s_cCriticalSection);
                s_nLoadSoundDelay = 0;
                return SOUND_INVALID;
            }
            nTotal = nSize;
        }
        else
        {
            nFlags |= SOUNDFLAG_OGG;
            pSample->m_nFlags |= SOUNDFLAG_OGG;
            pSample->m_cOggSource.m_hFile = CreateFile(szFile, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
            if (pSample->m_cOggSource.m_hFile == INVALID_HANDLE_VALUE)
                pSample->m_cOggSource.m_hFile = NULL;
            OggDataSource* pSource = &pSample->m_cOggSource;
            if (pSource->m_hFile == NULL)
            {
                if (g_bNoSound != TRUE)
                    delete pSample->m_ppBuffers;
                pSample->m_ppBuffers = NULL;
                pSample->m_nNumBuffers = 0;
                pSample->m_nFlags = 0;
                DSoundPrint("SoundAPI: Opening OGG stream failed on file(%s).\r\n", szFile);
                LeaveCriticalSection(&s_cCriticalSection);
                s_nLoadSoundDelay = 0;
                return SOUND_INVALID;
            }
            ov_callbacks cCallbacks;
            pSample->m_cOggSource.m_nPosition = 0;
            if (s_nOggStart != 0)
            {
                pSample->m_cOggSource.m_nStart = s_nOggStart;
                pSample->m_cOggSource.m_nEnd = s_nOggEnd;
                pSample->m_cOggSource.m_nReserved12 = s_nOggReserved;
                cCallbacks.read_func = OggReadPart;
                cCallbacks.close_func = OggClosePart;
                cCallbacks.seek_func = OggSeekPart;
                cCallbacks.tell_func = OggTellPart;
                unsigned long nStart = pSource->m_nStart;
                pSource->m_nPosition = SetFilePointer(pSource->m_hFile, nStart, NULL, FILE_BEGIN);
                s_nOggStart = 0;
                s_nOggEnd = 0;
                s_nOggReserved = 0;
            }
            else
            {
                pSample->m_cOggSource.m_nStart = 0;
                pSample->m_cOggSource.m_nEnd = 0;
                pSample->m_cOggSource.m_nReserved12 = 0;
                cCallbacks.read_func = OggRead;
                cCallbacks.close_func = OggClose;
                cCallbacks.seek_func = OggSeek;
                cCallbacks.tell_func = OggTell;
            }
            if (ov_test_callbacks(pSource, &pSample->m_cOggFile, NULL, 0, cCallbacks) != 0)
            {
                CloseHandle(pSource->m_hFile);
                if (g_bNoSound != TRUE)
                    delete pSample->m_ppBuffers;
                pSample->m_ppBuffers = NULL;
                pSample->m_nNumBuffers = 0;
                pSample->m_nFlags = 0;
                DSoundPrint("SoundAPI: Opening OGG callbacks failed on file(%s).\r\n", szFile);
                LeaveCriticalSection(&s_cCriticalSection);
                s_nLoadSoundDelay = 0;
                return SOUND_INVALID;
            }
            if (ov_test_open(&pSample->m_cOggFile) != 0)
            {
                CloseHandle(pSource->m_hFile);
                if (g_bNoSound != TRUE)
                    delete pSample->m_ppBuffers;
                pSample->m_ppBuffers = NULL;
                pSample->m_nNumBuffers = 0;
                pSample->m_nFlags = 0;
                DSoundPrint("SoundAPI: Fully opening OGG failed on file(%s).\r\n", szFile);
                LeaveCriticalSection(&s_cCriticalSection);
                s_nLoadSoundDelay = 0;
                return SOUND_INVALID;
            }
            cFormat.wFormatTag = WAVE_FORMAT_PCM;
            cFormat.nChannels = pSample->m_cOggFile.vi->channels;
            cFormat.wBitsPerSample = 16;
            cFormat.nSamplesPerSec = pSample->m_cOggFile.vi->rate;
            cFormat.nAvgBytesPerSec = cFormat.nChannels * cFormat.nSamplesPerSec * 2;
            cFormat.nBlockAlign = cFormat.nChannels * 2;
            cFormat.cbSize = 0;
            __int64 nLength = ov_pcm_total(&pSample->m_cOggFile, -1);
            if (nLength > 0)
            {
                nSize = (unsigned int)(nLength * cFormat.nAvgBytesPerSec / cFormat.nSamplesPerSec);
                if (nSize == 0)
                    nSize = cFormat.nAvgBytesPerSec * 10;
            }
            else
                nSize = cFormat.nAvgBytesPerSec * 10;
            nTotal = nSize;
        }
        if (pStream->m_nLeadTime != 0)
            nSize += SOUND_DELAY_BYTES(pStream->m_nLeadTime, cFormat.nAvgBytesPerSec);
        unsigned int nBufferSize = (unsigned int)(int)(3.0f * cFormat.nAvgBytesPerSec);
        bool bWhole = false;
        if (nBufferSize > nSize)
        {
            nBufferSize = nSize;
            bWhole = true;
        }
        pData = new char[nBufferSize];
        if (pData == NULL)
        {
            if (g_bNoSound != TRUE)
                delete pSample->m_ppBuffers;
            pSample->m_ppBuffers = NULL;
            pSample->m_nNumBuffers = 0;
            pSample->m_nFlags = 0;
            DSoundPrint("\t\tDSERROR! Unable to load(%s), cannot allocate buffer(%i)!\r\n", szFile, nBufferSize);
            LeaveCriticalSection(&s_cCriticalSection);
            s_nLoadSoundDelay = 0;
            return SOUND_INVALID;
        }
        memset(pData, 0, nBufferSize);
        if (g_bNoSound != TRUE)
        {
            if (nFlags & SOUNDFLAG_OGG)
            {
                unsigned int nRead = 0;
                int nLead = 0;
                int nBitStream = 0;
                if (pStream->m_nLeadTime != 0)
                {
                    nLead = SOUND_DELAY_BYTES(pStream->m_nLeadTime, cFormat.nAvgBytesPerSec);
                    memset(pData, 0, nLead);
                    nBufferSize -= nLead;
                }
                if (!bWhole)
                    nBufferSize = (int)(float)cFormat.nAvgBytesPerSec - nLead;
                if (nBufferSize > 0)
                {
                    char* pDest = pData + nLead;
                    int nCount;
                    do
                    {
                        if (nRead >= nBufferSize)
                            break;
                        nCount = ov_read(&pSample->m_cOggFile, pDest + nRead, nBufferSize - nRead, 0, 2, 1, &nBitStream);
                        nRead += nCount;
                    }
                    while (nCount != 0);
                }
            }
            else
            {
                pSample->m_nDataOffset = mmioSeek(pSample->m_hWaveFile, 0, SEEK_CUR);
                int nToRead = pSample->m_nStreamBufferSize;
                int nLead = 0;
                if (pStream->m_nLeadTime != 0)
                {
                    nLead = SOUND_DELAY_BYTES(pStream->m_nLeadTime, cFormat.nAvgBytesPerSec);
                    memset(pData, 0, nLead);
                    nToRead -= nLead;
                }
                int nPart = nToRead;
                if (!bWhole)
                    nPart = (int)(float)cFormat.nAvgBytesPerSec - nLead;
                if (nPart > 0)
                    mmioRead(pSample->m_hWaveFile, pData + nLead, nPart);
            }
        }
    }
    else
    {
        char cLast = szFile[strlen(szFile) - 1];
        if (s_nLoadSoundFlags & SOUNDSYSTEM_LOAD_PART)
        {
            bool bOgg = false;
            if (cLast != 'g' && cLast != 'G')
            {
                pSample->m_hWaveFile = OpenWaveFile(szFile, &cFormat, &nSize);
                if (pSample->m_hWaveFile == NULL)
                {
                    if (g_bNoSound != TRUE)
                        delete pSample->m_ppBuffers;
                    pSample->m_ppBuffers = NULL;
                    pSample->m_nNumBuffers = 0;
                    pSample->m_nFlags = 0;
                    DSoundPrint("\t\tDSERROR! Unable to load Streaming WAV file %s!\r\n", szFile);
                    LeaveCriticalSection(&s_cCriticalSection);
                    s_nLoadSoundDelay = 0;
                    return SOUND_INVALID;
                }
                nTotal = nSize;
            }
            else
            {
                bOgg = true;
                pSample->m_cOggSource.m_hFile = CreateFile(szFile, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
                if (pSample->m_cOggSource.m_hFile == INVALID_HANDLE_VALUE)
                    pSample->m_cOggSource.m_hFile = NULL;
                OggDataSource* pSource = &pSample->m_cOggSource;
                if (pSource->m_hFile == NULL)
                {
                    if (g_bNoSound != TRUE)
                        delete pSample->m_ppBuffers;
                    pSample->m_ppBuffers = NULL;
                    pSample->m_nNumBuffers = 0;
                    pSample->m_nFlags = 0;
                    DSoundPrint("SoundAPI: Opening OGG stream failed on file(%s).\r\n", szFile);
                    LeaveCriticalSection(&s_cCriticalSection);
                    s_nLoadSoundDelay = 0;
                    return SOUND_INVALID;
                }
                ov_callbacks cCallbacks;
                pSample->m_cOggSource.m_nPosition = 0;
                if (s_nOggStart != 0)
                {
                    pSample->m_cOggSource.m_nStart = s_nOggStart;
                    pSample->m_cOggSource.m_nEnd = s_nOggEnd;
                    pSample->m_cOggSource.m_nReserved12 = s_nOggReserved;
                    cCallbacks.read_func = OggReadPart;
                    cCallbacks.close_func = OggClosePart;
                    cCallbacks.seek_func = OggSeekPart;
                    cCallbacks.tell_func = OggTellPart;
                    unsigned long nStart = pSource->m_nStart;
                    pSource->m_nPosition = SetFilePointer(pSource->m_hFile, nStart, NULL, FILE_BEGIN);
                    s_nOggStart = 0;
                    s_nOggEnd = 0;
                    s_nOggReserved = 0;
                }
                else
                {
                    pSample->m_cOggSource.m_nStart = 0;
                    pSample->m_cOggSource.m_nEnd = 0;
                    pSample->m_cOggSource.m_nReserved12 = 0;
                    cCallbacks.read_func = OggRead;
                    cCallbacks.close_func = OggClose;
                    cCallbacks.seek_func = OggSeek;
                    cCallbacks.tell_func = OggTell;
                }
                if (ov_test_callbacks(pSource, &pSample->m_cOggFile, NULL, 0, cCallbacks) != 0)
                {
                    CloseHandle(pSource->m_hFile);
                    if (g_bNoSound != TRUE)
                        delete pSample->m_ppBuffers;
                    pSample->m_ppBuffers = NULL;
                    pSample->m_nNumBuffers = 0;
                    pSample->m_nFlags = 0;
                    DSoundPrint("SoundAPI: Opening OGG callbacks failed on file(%s).\r\n", szFile);
                    LeaveCriticalSection(&s_cCriticalSection);
                    s_nLoadSoundDelay = 0;
                    return SOUND_INVALID;
                }
                if (ov_test_open(&pSample->m_cOggFile) != 0)
                {
                    CloseHandle(pSource->m_hFile);
                    if (g_bNoSound != TRUE)
                        delete pSample->m_ppBuffers;
                    pSample->m_ppBuffers = NULL;
                    pSample->m_nNumBuffers = 0;
                    pSample->m_nFlags = 0;
                    DSoundPrint("SoundAPI: Fully opening OGG failed on file(%s).\r\n", szFile);
                    LeaveCriticalSection(&s_cCriticalSection);
                    s_nLoadSoundDelay = 0;
                    return SOUND_INVALID;
                }
                cFormat.wFormatTag = WAVE_FORMAT_PCM;
                cFormat.nChannels = pSample->m_cOggFile.vi->channels;
                cFormat.wBitsPerSample = 16;
                cFormat.nSamplesPerSec = pSample->m_cOggFile.vi->rate;
                cFormat.nAvgBytesPerSec = cFormat.nChannels * cFormat.nSamplesPerSec * 2;
                cFormat.nBlockAlign = cFormat.nChannels * 2;
                cFormat.cbSize = 0;
                __int64 nLength = ov_pcm_total(&pSample->m_cOggFile, -1);
                if (nLength > 0)
                {
                    nSize = (unsigned int)(nLength * cFormat.nAvgBytesPerSec / cFormat.nSamplesPerSec);
                    if (nSize == 0)
                        nSize = cFormat.nAvgBytesPerSec * 10;
                }
                else
                    nSize = cFormat.nAvgBytesPerSec * 10;
                nTotal = nSize;
            }
            pData = new char[nSize];
            if (pData == NULL)
            {
                if (g_bNoSound != TRUE)
                    delete pSample->m_ppBuffers;
                pSample->m_ppBuffers = NULL;
                pSample->m_nNumBuffers = 0;
                pSample->m_nFlags = 0;
                DSoundPrint("\t\tDSERROR! Unable to load(%s), cannot allocate buffer(%i)!\r\n", szFile, nSize);
                LeaveCriticalSection(&s_cCriticalSection);
                s_nLoadSoundDelay = 0;
                return SOUND_INVALID;
            }
            memset(pData, 0, nSize);
            if (g_bNoSound != TRUE)
            {
                unsigned int nPart = (int)(float)cFormat.nAvgBytesPerSec;
                if (bOgg)
                {
                    unsigned int nRead = 0;
                    int nBitStream = 0;
                    int nCount;
                    do
                    {
                        if (nRead >= nPart)
                            break;
                        nCount = ov_read(&pSample->m_cOggFile, pData + nRead, nPart - nRead, 0, 2, 1, &nBitStream);
                        nRead += nCount;
                    }
                    while (nCount != 0);
                }
                else
                {
                    pSample->m_nDataOffset = mmioSeek(pSample->m_hWaveFile, 0, SEEK_CUR);
                    mmioRead(pSample->m_hWaveFile, pData, nPart);
                }
            }
        }
        else if (cLast != 'g' && cLast != 'G')
        {
            pData = LoadWaveFile(szFile, &cFormat, &nSize);
            nTotal = nSize;
        }
        else
            pData = LoadOggFile(szFile, &cFormat, (unsigned int*)&nSize, &nTotal);
        if (s_nLoadSoundDelay != 0)
        {
            int nLead = SOUND_DELAY_BYTES((unsigned int)s_nLoadSoundDelay, cFormat.nAvgBytesPerSec);
            unsigned int nNewSize = nLead + nSize;
            char* pNewData = new char[nNewSize];
            memset(pNewData, 0, nNewSize);
            if (g_bNoSound != TRUE)
                memcpy(pNewData + nLead, pData, nSize);
            delete pData;
            pData = pNewData;
            nSize = nNewSize;
            nTotal = nNewSize;
        }
        if (pData == NULL)
        {
            if (g_bNoSound != TRUE)
                delete pSample->m_ppBuffers;
            pSample->m_ppBuffers = NULL;
            pSample->m_nNumBuffers = 0;
            pSample->m_nFlags = 0;
            DSoundPrint("\t\tDSERROR! Unable to load WAV file %s!\r\n", szFile);
            LeaveCriticalSection(&s_cCriticalSection);
            s_nLoadSoundDelay = 0;
            return SOUND_INVALID;
        }
    }
    pSample->m_nLength = (unsigned int)((nTotal * 1000.0f) / cFormat.nAvgBytesPerSec);
    if (pSample->m_nLength < SOUND_MIN_3D_LENGTH)
    {
        s_nLoadSoundFlags &= ~SOUNDSYSTEM_SOFTWARE_3D;
        nFlags &= ~SOUNDFLAG_STEREO_PAIR;
    }
    memset(&cDesc, 0, sizeof(cDesc));
    cDesc.dwSize = sizeof(cDesc);
    int nStream = nFlags & SOUNDFLAG_STREAM;
    if (nStream || (s_nLoadSoundFlags & SOUNDSYSTEM_LOAD_PART) || ((s_nLoadSoundFlags & SOUNDSYSTEM_SOFTWARE_3D) && (nFlags & SOUNDFLAG_DUPLICATE)))
        cDesc.dwFlags = DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLFREQUENCY | DSBCAPS_LOCSOFTWARE;
    else
        cDesc.dwFlags = DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLFREQUENCY | DSBCAPS_LOCDEFER;
    cDesc.dwBufferBytes = nSize;
    cDesc.lpwfxFormat = &cFormat;
    pSample->m_nFrequency = cFormat.nSamplesPerSec;
    pSample->m_nBytesPerSecond = cFormat.nAvgBytesPerSec;
    if (nFlags & SOUNDFLAG_DUPLICATE)
    {
        cDesc.dwFlags |= DSBCAPS_CTRL3D | DSBCAPS_MUTE3DATMAXDISTANCE;
        pSample->m_nFlags |= SOUNDFLAG_DUPLICATE;
        DWORD nSpeakers = s_nSpeakerConfig & 7;
        if (nSpeakers == DSSPEAKER_STEREO || nSpeakers == DSSPEAKER_HEADPHONE)
            cDesc.guid3DAlgorithm = DS3DALG_HRTF_LIGHT;
        else
            cDesc.guid3DAlgorithm = DS3DALG_DEFAULT;
    }
    else
    {
        cDesc.dwFlags |= DSBCAPS_CTRLPAN;
        pSample->m_nFlags |= SOUNDFLAG_STATIC;
    }
    if (g_bNoSound != TRUE)
    {
        pSample->m_ppDuplicates = NULL;
        pSample->m_nNumDuplicates = 0;
        pSample->m_nDuplicatesUsed = 0;
        pSample->m_pSource = NULL;
        if (nDuplicates == SOUNDFLAG_DUPLICATES && !(pSample->m_nFlags & SOUNDFLAG_STREAM))
        {
            pSample->m_nNumDuplicates = (short)nPriority;
            pSample->m_nDuplicatesUsed = 0;
            pSample->m_pSource = NULL;
            nDuplicates = SOUNDFLAG_SINGLE;
            nPriority = 1;
            pSample->m_ppDuplicates = (IDirectSoundBuffer8**)new char[pSample->m_nNumDuplicates * sizeof(IDirectSoundBuffer8*)];
            if (pSample->m_ppDuplicates == NULL)
            {
                pSample->m_nNumDuplicates = 0;
                pSample->m_nDuplicatesUsed = 0;
                pSample->m_pSource = NULL;
            }
            else
                memset(pSample->m_ppDuplicates, 0, pSample->m_nNumDuplicates * sizeof(IDirectSoundBuffer8*));
        }
    }
    if ((s_nLoadSoundFlags & SOUNDSYSTEM_SOFTWARE_3D) && (nFlags & SOUNDFLAG_DUPLICATE) && nDuplicates == SOUNDFLAG_SINGLE)
    {
        nDuplicates = SOUNDFLAG_SHARED;
        nPriority = 2;
    }
    if (nDuplicates == SOUNDFLAG_SINGLE)
    {
        pSample->m_nFlags |= SOUNDFLAG_SINGLE;
        pSample->m_nNumBuffers = 1;
    }
    else if (nDuplicates == SOUNDFLAG_SHARED)
    {
        pSample->m_nFlags |= SOUNDFLAG_SHARED;
        pSample->m_nNumBuffers = nPriority;
        if (pSample->m_nNumBuffers > CHANNEL_MAX)
            pSample->m_nNumBuffers = CHANNEL_MAX;
    }
    if (g_bNoSound != TRUE)
    {
        pSample->m_ppBuffers = (IDirectSoundBuffer8**)new char[pSample->m_nNumBuffers * sizeof(IDirectSoundBuffer8*)];
        if (pSample->m_ppBuffers == NULL)
        {
            memset(pSample, 0, sizeof(HSample));
            LeaveCriticalSection(&s_cCriticalSection);
            s_nLoadSoundDelay = 0;
            return SOUND_INVALID;
        }
        memset(pSample->m_ppBuffers, 0, pSample->m_nNumBuffers * sizeof(IDirectSoundBuffer8*));
    }
    if (nStream)
    {
        bool bWhole = false;
        unsigned int nBufferSize = (int)(cFormat.nAvgBytesPerSec * 3.0f);
        if (nBufferSize > nSize)
        {
            nBufferSize = nSize;
            bWhole = true;
        }
        pSample->m_nFlags &= ~SOUNDFLAG_STATIC;
        pSample->m_nFlags |= SOUNDFLAG_STREAM;
        if (bWhole)
        {
            // All of it is in the buffer: it becomes a sample
            if ((nFlags & SOUNDFLAG_OGG) && pSample->m_cOggSource.m_hFile != NULL)
            {
                ov_clear(&pSample->m_cOggFile);
                CloseHandle(pSample->m_cOggSource.m_hFile);
                pSample->m_cOggSource.m_hFile = NULL;
            }
            if (pSample->m_hWaveFile != NULL)
                mmioClose(pSample->m_hWaveFile, 0);
            int nNewMax;
            int nNewIndex;
            int nNewFlags = nFlags & ~SOUNDFLAG_OGG;
            int nNewChannel;
            if (nNewFlags == 0)
                nFlags = SOUNDFLAG_STATIC;
            else
                nFlags = nNewFlags;
            unsigned long nNewSound = GetFreeSound(nFlags, &nNewMax);
            HSample* pNewSample;
            if (nNewMax < 0)
            {
                if (g_bNoSound != TRUE)
                    delete pSample->m_ppBuffers;
                pSample->m_ppBuffers = NULL;
                pSample->m_nNumBuffers = 0;
                pSample->m_nFlags = 0;
                LeaveCriticalSection(&s_cCriticalSection);
                s_nLoadSoundDelay = 0;
                return SOUND_INVALID;
            }
            if ((pNewSample = GetStreamingOrStaticHSample(nNewSound, &nNewIndex, &nNewFlags, &nNewChannel)) == NULL)
            {
                if (g_bNoSound != TRUE)
                    delete pSample->m_ppBuffers;
                pSample->m_ppBuffers = NULL;
                pSample->m_nNumBuffers = 0;
                pSample->m_nFlags = 0;
                LeaveCriticalSection(&s_cCriticalSection);
                s_nLoadSoundDelay = 0;
                return SOUND_INVALID;
            }
            pNewSample->m_nNumBuffers = pSample->m_nNumBuffers;
            pNewSample->m_ppBuffers = pSample->m_ppBuffers;
            pNewSample->m_nFlags = pSample->m_nFlags;
            pNewSample->m_nBytesPerSecond = pSample->m_nBytesPerSecond;
            pNewSample->m_nFrequency = pSample->m_nFrequency;
            pNewSample->m_nVolume = pSample->m_nVolume;
            pNewSample->m_nLength = pSample->m_nLength;
            memset(pSample, 0, sizeof(HStream));
            pSample = pNewSample;
            nIndex = nNewIndex;
            pSample->m_nFlags &= ~SOUNDFLAG_OGG;
            if (nFlags == SOUNDFLAG_STATIC)
                pSample->m_nFlags |= SOUNDFLAG_STATIC;
            else
                pSample->m_nFlags |= SOUNDFLAG_DUPLICATE;
            cDesc.dwFlags &= ~DSBCAPS_LOCSOFTWARE;
            if ((s_nLoadSoundFlags & SOUNDSYSTEM_SOFTWARE_3D) && (nFlags & SOUNDFLAG_DUPLICATE))
                cDesc.dwFlags |= DSBCAPS_LOCSOFTWARE;
            else
                cDesc.dwFlags |= DSBCAPS_LOCDEFER;
        }
        else
        {
            cDesc.dwFlags |= DSBCAPS_GETCURRENTPOSITION2;
            cDesc.dwBufferBytes = nBufferSize;
        }
    }
    cDesc.dwFlags |= DSBCAPS_GETCURRENTPOSITION2;
    if (g_bNoSound != TRUE)
    {
        for (int i = 0; i < pSample->m_nNumBuffers; i++)
        {
            if (i == 1 && pSample->m_nNumBuffers == 2 && (s_nLoadSoundFlags & SOUNDSYSTEM_SOFTWARE_3D) && (nFlags & SOUNDFLAG_DUPLICATE))
                cDesc.dwFlags |= DSBCAPS_CTRLFX;
            HRESULT hResult = s_pDirectSound->CreateSoundBuffer(&cDesc, &pBuffer, NULL);
            if (hResult == DSERR_BUFFERTOOSMALL)
            {
                cDesc.dwFlags &= ~DSBCAPS_CTRLFX;
                hResult = s_pDirectSound->CreateSoundBuffer(&cDesc, &pBuffer, NULL);
            }
            if (hResult != DS_OK)
                DSoundError(hResult, __FILE__, __LINE__);


            CHECK_DSOUND(pBuffer->QueryInterface(IID_IDirectSoundBuffer8, (void**)&pSample->m_ppBuffers[i]));
            if (cDesc.dwFlags & DSBCAPS_CTRLFX)
            {
                DSEFFECTDESC cEffect;
                DWORD nEffectResult;
                memset(&cEffect, 0, sizeof(cEffect));
                cEffect.dwSize = sizeof(cEffect);
                cEffect.guidDSFXClass = GUID_DSFX_STANDARD_I3DL2REVERB;
                if (SUCCEEDED(pSample->m_ppBuffers[i]->SetFX(1, &cEffect, &nEffectResult)))
                {
                    nFlags |= SOUNDFLAG_STEREO_PAIR;
                    pSample->m_nFlags |= SOUNDFLAG_STEREO_PAIR;
                }
            }
            if (nFlags & SOUNDFLAG_STREAM)
            {
                FillBuffer(pSample->m_ppBuffers[i], 0, pData, cDesc.dwBufferBytes);
                pSample->m_nStreamPosition = (int)(float)cFormat.nAvgBytesPerSec;
                pSample->m_nStreamChunkSize = (int)(cFormat.nAvgBytesPerSec * 0.5f);
                pSample->m_nStreamBufferSize = cDesc.dwBufferBytes;
                if (i == 0)
                {
                    pSample->m_pStreamBuffer = (unsigned char*)new char[pSample->m_nStreamChunkSize];
                    if (pSample->m_pStreamBuffer == NULL)
                    {
                        delete pData;
                        delete pSample->m_ppBuffers;
                        pSample->m_ppBuffers = NULL;
                        pSample->m_nNumBuffers = 0;
                        pSample->m_nFlags = 0;
                        DSoundPrint("\t\tDSERROR! Unable to load %s! cannot allocate stream data(%i)\r\n", szFile, pSample->m_nStreamChunkSize);
                        LeaveCriticalSection(&s_cCriticalSection);
                        s_nLoadSoundDelay = 0;
                        return SOUND_INVALID;
                    }
                }
                memset(pSample->m_pStreamBuffer, 0, pSample->m_nStreamChunkSize);
            }
            else if (s_nLoadSoundFlags & SOUNDSYSTEM_LOAD_PART)
            {
                pSample->m_nStreamPosition = (int)(float)cFormat.nAvgBytesPerSec;
                pSample->m_nStreamChunkSize = (int)(cFormat.nAvgBytesPerSec * 0.5f);
                pSample->m_nStreamBufferSize = cDesc.dwBufferBytes;
                FillBuffer(pSample->m_ppBuffers[i], 0, pData, pSample->m_nStreamPosition);
                if (i == 0)
                {
                    pSample->m_pStreamBuffer = (unsigned char*)new char[pSample->m_nStreamChunkSize];
                    if (pSample->m_pStreamBuffer == NULL)
                    {
                        delete pData;
                        delete pSample->m_ppBuffers;
                        pSample->m_ppBuffers = NULL;
                        pSample->m_nNumBuffers = 0;
                        pSample->m_nFlags = 0;
                        DSoundPrint("\t\tDSERROR! Unable to load %s! cannot allocate stream data(%i)\r\n", szFile, pSample->m_nStreamChunkSize);
                        LeaveCriticalSection(&s_cCriticalSection);
                        s_nLoadSoundDelay = 0;
                        return SOUND_INVALID;
                    }
                }
                memset(pSample->m_pStreamBuffer, 0, pSample->m_nStreamChunkSize);
            }
            else
                FillBuffer(pSample->m_ppBuffers[i], 0, pData, nSize);
        }
        if (pSample->m_nNumDuplicates > 0)
        {
            IDirectSoundBuffer* pDuplicate;
            for (int j = 0; j < pSample->m_nNumDuplicates; j++)
            {
























































                HRESULT hResult = s_pDirectSound->DuplicateSoundBuffer(pSample->m_ppBuffers[0], &pDuplicate);
                if (hResult != DS_OK)
                    DSoundError(hResult, __FILE__, __LINE__);
                if (SUCCEEDED(hResult))
                {


                    CHECK_DSOUND(pDuplicate->QueryInterface(IID_IDirectSoundBuffer8, (void**)&pSample->m_ppDuplicates[j]));
                }
                else
                {
                    DSoundPrint("\t\tDSERROR! Unable to create Duplicate Sound Buffers(%s,%i,%i)\r\n", szFile, nIndex, nFlags);
                    pSample->m_ppDuplicates[j] = NULL;
                }
            }
        }
    }
    delete pData;
    pSample->m_nFlags |= SOUNDFLAG_READY;
    unsigned long nResult = MAKE_SOUND(nIndex, nFlags, CHANNEL_ALL);
    pSample->m_nStartTime = GetTickCount();
    if (nFlags & SOUNDFLAG_STREAM)
        pSample->m_nFlags |= SOUNDFLAG_LOADED;
    LeaveCriticalSection(&s_cCriticalSection);
    s_nLoadSoundDelay = 0;
    return nResult;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00672560
unsigned long SOUNDAPI_Duplicate(unsigned long nSound, int nNewFlags, int nDuplicates, int nPriority)
{
    int nMax = 0;
    if (g_bNoSound == TRUE)
        return SOUND_INVALID;
    EnterCriticalSection(&s_cCriticalSection);
    int nIndex;
    int nFlags;
    int nChannel;
    HSample* pSource = GetStreamingOrStaticHSample(nSound, &nIndex, &nFlags, &nChannel);
    if (nFlags & SOUNDFLAG_STREAM)
    {
        LeaveCriticalSection(&s_cCriticalSection);
        return SOUND_INVALID;
    }
    unsigned long nNewSound = GetFreeSound(nNewFlags, &nMax);
    if (nMax < 0)
    {
        LeaveCriticalSection(&s_cCriticalSection);
        return SOUND_INVALID;
    }
    int nNewIndex;
    int nSampleFlags;
    int nNewChannel;
    HSample* pSample = GetStreamingOrStaticHSample(nNewSound, &nNewIndex, &nSampleFlags, &nNewChannel);
    if (pSample == NULL)
    {
        LeaveCriticalSection(&s_cCriticalSection);
        return SOUND_INVALID;
    }
    *pSample = *pSource;
    pSample->m_ppDuplicates = NULL;
    pSample->m_nNumDuplicates = 0;
    pSample->m_nDuplicatesUsed = 0;
    pSample->m_pSource = NULL;
    pSample->m_pStreamBuffer = NULL;
    if (g_bNoSound != TRUE)
    {
        pSample->m_ppBuffers = (IDirectSoundBuffer8**)new char[pSample->m_nNumBuffers * sizeof(IDirectSoundBuffer8*)];
        if (pSample->m_ppBuffers == NULL)
        {
            memset(pSample, 0, sizeof(HSample));
            LeaveCriticalSection(&s_cCriticalSection);
            return SOUND_INVALID;
        }
        memset(pSample->m_ppBuffers, 0, pSample->m_nNumBuffers * sizeof(IDirectSoundBuffer8*));
    }
    pSample->m_nVolume = 0;
    if (g_bNoSound != TRUE)
    {
        HRESULT hResult;
        if ((nFlags & SOUNDFLAG_STEREO_PAIR) && pSource->m_nNumBuffers > 1)
        {
            int nDuplicate = -1;
            if (pSource->m_nNumDuplicates != 0)
            {
                for (int j = 0; j < pSource->m_nNumDuplicates; j++)
                {
                    if ((pSource->m_nDuplicatesUsed & (1 << j)) == 0)
                    {
                        nDuplicate = j;
                        break;
                    }
                }
            }
            if (nDuplicate != -1)
            {
                pSample->m_ppBuffers[0] = pSource->m_ppDuplicates[nDuplicate];
                pSample->m_pSource = pSource;
                pSource->m_nDuplicatesUsed |= 1 << nDuplicate;
            }
            else
            {
                IDirectSoundBuffer* pDuplicate;
                hResult = s_pDirectSound->DuplicateSoundBuffer(pSource->m_ppBuffers[0], &pDuplicate);
                if (hResult != DS_OK)
                    DSoundError(hResult, __FILE__, __LINE__);
                if (FAILED(hResult))
                {
                    delete pSample->m_ppBuffers;
                    pSample->m_ppBuffers = NULL;
                    pSample->m_nNumBuffers = 0;
                    pSample->m_nFlags = 0;
                    LeaveCriticalSection(&s_cCriticalSection);
                    return SOUND_INVALID;
                }







                CHECK_DSOUND(pDuplicate->QueryInterface(IID_IDirectSoundBuffer8, (void**)&pSample->m_ppBuffers[0]));
            }
            WAVEFORMATEX cFormat;






            CHECK_DSOUND(pSource->m_ppBuffers[1]->GetFormat(&cFormat, 18, NULL));
            DSBUFFERDESC cDescription;
            memset(&cDescription, 0, sizeof(cDescription));
            cDescription.dwSize = sizeof(cDescription);
            if ((s_nLoadSoundFlags & SOUNDSYSTEM_SOFTWARE_3D) && (nNewFlags & SOUNDFLAG_DUPLICATE))
                cDescription.dwFlags = DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLFREQUENCY | DSBCAPS_LOCSOFTWARE;
            else
                cDescription.dwFlags = DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLFREQUENCY | DSBCAPS_LOCDEFER;
            cDescription.dwBufferBytes = 0;
            cDescription.lpwfxFormat = &cFormat;
            if (nNewFlags & SOUNDFLAG_DUPLICATE)
            {
                cDescription.dwFlags |= DSBCAPS_CTRL3D | DSBCAPS_MUTE3DATMAXDISTANCE;
                DWORD nSpeakers = s_nSpeakerConfig & 7;
                if (nSpeakers == DSSPEAKER_STEREO || nSpeakers == DSSPEAKER_HEADPHONE)
                    cDescription.guid3DAlgorithm = DS3DALG_HRTF_LIGHT;
                else
                    cDescription.guid3DAlgorithm = DS3DALG_DEFAULT;
            }
            else
                cDescription.dwFlags |= DSBCAPS_CTRLPAN;
            cDescription.dwFlags |= DSBCAPS_GETCURRENTPOSITION2;

            void* pPart1 = NULL;
            void* pPart2 = NULL;
            DWORD nPart1 = 0;
            DWORD nPart2 = 0;
            hResult = pSource->m_ppBuffers[1]->Lock(0, 0, &pPart1, &nPart1, &pPart2, &nPart2, DSBLOCK_ENTIREBUFFER);
            if (hResult != DS_OK)















                DSoundError(hResult, __FILE__, __LINE__);
            if (FAILED(hResult))
            {
                delete pSample->m_ppBuffers;
                pSample->m_ppBuffers = NULL;
                pSample->m_nNumBuffers = 0;
                pSample->m_nFlags = 0;
                LeaveCriticalSection(&s_cCriticalSection);
                return SOUND_INVALID;
            }
            cDescription.dwBufferBytes = nPart1 + nPart2;







            CHECK_DSOUND(pSource->m_ppBuffers[1]->Unlock(pPart1, nPart1, pPart2, nPart2));

            IDirectSoundBuffer* pBuffer;
            cDescription.dwFlags |= DSBCAPS_CTRLFX;
            hResult = s_pDirectSound->CreateSoundBuffer(&cDescription, &pBuffer, NULL);
            if (hResult == DSERR_BUFFERTOOSMALL)
            {
                cDescription.dwFlags &= ~DSBCAPS_CTRLFX;
                hResult = s_pDirectSound->CreateSoundBuffer(&cDescription, &pBuffer, NULL);
            }
            if (hResult != DS_OK)
                DSoundError(hResult, __FILE__, __LINE__);
            if (FAILED(hResult))
            {
                delete pSample->m_ppBuffers;
                pSample->m_ppBuffers = NULL;
                pSample->m_nNumBuffers = 0;
                pSample->m_nFlags = 0;
                LeaveCriticalSection(&s_cCriticalSection);
            }





            CHECK_DSOUND(pBuffer->QueryInterface(IID_IDirectSoundBuffer8, (void**)&pSample->m_ppBuffers[1]));
            if (cDescription.dwFlags & DSBCAPS_CTRLFX)
            {
                DSEFFECTDESC cEffect;
                DWORD nEffectResult;
                memset(&cEffect, 0, sizeof(cEffect));
                cEffect.dwSize = sizeof(cEffect);
                cEffect.guidDSFXClass = GUID_DSFX_STANDARD_I3DL2REVERB;
                if (SUCCEEDED(pSample->m_ppBuffers[1]->SetFX(1, &cEffect, &nEffectResult)))
                    pSample->m_nFlags |= SOUNDFLAG_STEREO_PAIR;
            }

            char* pData = new char[cDescription.dwBufferBytes];
            hResult = pSource->m_ppBuffers[1]->Lock(0, 0, &pPart1, &nPart1, &pPart2, &nPart2, DSBLOCK_ENTIREBUFFER);
            if (hResult != DS_OK)
















                DSoundError(hResult, __FILE__, __LINE__);
            if (FAILED(hResult))
            {
                delete pSample->m_ppBuffers;
                pSample->m_ppBuffers = NULL;
                pSample->m_nNumBuffers = 0;
                pSample->m_nFlags = 0;
                LeaveCriticalSection(&s_cCriticalSection);
                return SOUND_INVALID;
            }
            memcpy(pData, pPart1, nPart1);
            if (pPart2 != NULL)
                memcpy(pData + nPart1, pPart2, nPart2);









            CHECK_DSOUND(pSource->m_ppBuffers[1]->Unlock(pPart1, nPart1, pPart2, nPart2));
            hResult = pSample->m_ppBuffers[1]->Lock(0, 0, &pPart1, &nPart1, &pPart2, &nPart2, DSBLOCK_ENTIREBUFFER);
            if (hResult != DS_OK)

                DSoundError(hResult, __FILE__, __LINE__);
            if (FAILED(hResult))
            {
                delete pSample->m_ppBuffers;
                pSample->m_ppBuffers = NULL;
                pSample->m_nNumBuffers = 0;
                pSample->m_nFlags = 0;
                LeaveCriticalSection(&s_cCriticalSection);
                return SOUND_INVALID;
            }
            memcpy(pPart1, pData, nPart1);
            if (pPart2 != NULL)
                memcpy(pPart2, pData + nPart1, nPart2);









            CHECK_DSOUND(pSample->m_ppBuffers[1]->Unlock(pPart1, nPart1, pPart2, nPart2));
            delete pData;
        }
        else
        {
            bool bShared = false;
            int i;
            if (pSource->m_nNumDuplicates != 0)
            {
                for (i = 0; i < pSample->m_nNumBuffers; i++)
                {
                    int nDuplicate = -1;
                    for (int j = 0; j < pSource->m_nNumDuplicates; j++)
                    {
                        if ((pSource->m_nDuplicatesUsed & (1 << j)) == 0)
                        {
                            nDuplicate = j;
                            break;
                        }
                    }
                    if (nDuplicate != -1)
                    {
                        bShared = true;
                        pSample->m_ppBuffers[i] = pSource->m_ppDuplicates[nDuplicate];
                        pSample->m_pSource = pSource;
                        pSource->m_nDuplicatesUsed |= 1 << nDuplicate;
                    }
                }
            }
            if (!bShared)
            {
                IDirectSoundBuffer* pDuplicate;
                for (i = 0; i < pSample->m_nNumBuffers; i++)
                {
                    IDirectSoundBuffer* pDuplicate;
                    hResult = s_pDirectSound->DuplicateSoundBuffer(pSource->m_ppBuffers[i], &pDuplicate);
                    if (hResult != DS_OK)


















                        DSoundError(hResult, __FILE__, __LINE__);
                    if (FAILED(hResult))
                    {
                        delete pSample->m_ppBuffers;
                        pSample->m_ppBuffers = NULL;
                        pSample->m_nNumBuffers = 0;
                        pSample->m_nFlags = 0;
                        LeaveCriticalSection(&s_cCriticalSection);
                        return SOUND_INVALID;
                    }







                    CHECK_DSOUND(pDuplicate->QueryInterface(IID_IDirectSoundBuffer8, (void**)&pSample->m_ppBuffers[i]));
                }
            }
        }
    }
    LeaveCriticalSection(&s_cCriticalSection);
    return nNewSound;
}

// PC 0x00672D10
void SOUNDAPI_Unload(unsigned long nSound)
{
    int nIndex = 0;
    int nFlags = 0;
    int nChannel = 0;
    if (nSound == SOUND_INVALID)
        return;
    HSample* pSample = GetStreamingOrStaticHSample(nSound, &nIndex, &nFlags, &nChannel);
    EnterCriticalSection(&s_cCriticalSection);
    if (pSample != NULL)
    {
        if (g_bNoSound != TRUE)
        {
            if (pSample->m_ppDuplicates != NULL)
            {
                for (int i = 0; i < pSample->m_nNumDuplicates; i++)
                {
                    if (pSample->m_ppDuplicates[i] != NULL && (pSample->m_nDuplicatesUsed & (1 << i)) == 0)
                    {
                        pSample->m_ppDuplicates[i]->Release();
                        pSample->m_ppDuplicates[i]->Release();
                    }
                }
                delete pSample->m_ppDuplicates;
                pSample->m_ppDuplicates = NULL;
                pSample->m_nNumDuplicates = 0;
                pSample->m_nDuplicatesUsed = 0;
            }
            if (pSample->m_pSource != NULL)
            {
                if (pSample->m_pSource->m_ppBuffers != NULL && pSample->m_pSource->m_nNumDuplicates != 0)
                {
                    for (int i = 0; i < pSample->m_nNumBuffers; i++)
                    {
                        for (int j = 0; j < pSample->m_pSource->m_nNumDuplicates; j++)
                        {
                            if (pSample->m_pSource->m_ppDuplicates[j] == pSample->m_ppBuffers[i])
                            {
                                pSample->m_pSource->m_nDuplicatesUsed &= ~(1 << j);
                                pSample->m_ppBuffers[i] = NULL;
                            }
                        }
                    }
                }
                pSample->m_pSource = NULL;
            }
            if (pSample->m_ppBuffers != NULL)
            {
                pSample->m_nFlags &= ~SOUNDFLAG_READY;
                for (int i = 0; i < pSample->m_nNumBuffers; i++)
                {
                    if (pSample->m_ppBuffers[i] != NULL)
                    {
                        pSample->m_ppBuffers[i]->Release();
                        pSample->m_ppBuffers[i]->Release();
                    }
                }
                if (nFlags & SOUNDFLAG_STREAM)
                {
                    delete pSample->m_pStreamBuffer;
                    if ((nFlags & SOUNDFLAG_OGG) && pSample->m_cOggSource.m_hFile != NULL)
                    {
                        ov_clear(&pSample->m_cOggFile);
                        CloseHandle(pSample->m_cOggSource.m_hFile);
                        pSample->m_cOggSource.m_hFile = NULL;
                    }
                    if (pSample->m_hWaveFile != NULL)
                    {
                        mmioClose(pSample->m_hWaveFile, 0);
                    }
                }
                delete pSample->m_ppBuffers;
                pSample->m_ppBuffers = NULL;
            }
        }
        if (nFlags & SOUNDFLAG_STREAM)
        {
            memset(pSample, 0, sizeof(HStream));
        }
        else
        {
            memset(pSample, 0, sizeof(HSample));
        }
    }
    LeaveCriticalSection(&s_cCriticalSection);
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00672EF0
unsigned long SOUNDAPI_Play(unsigned long nSound, bool bLoop, bool bMute)
{
    DWORD nPlayFlags = 0;
    int nIndex = 0;
    int nFlags = 0;
    int nChannel = 0;
    bool bFilled = false;
    if (nSound == SOUND_INVALID)
        return SOUND_INVALID;
    HSample* pSample = GetStreamingOrStaticHSample(nSound, &nIndex, &nFlags, &nChannel);
    if (pSample == NULL)
        return 0;
    if (g_bNoSound != TRUE && pSample->m_ppBuffers == NULL)
    {
        DSoundPrint("\t\tDSERROR! Sound type(%i)index(%i) not loaded!\r\n", nFlags, nIndex);
        return nSound;
    }
    if ((nFlags & SOUNDFLAG_STEREO_PAIR) && !s_bStereoPair)
    {
        s_bStereoPair = true;
        nSound = SOUNDAPI_Play(MAKE_SOUND(nIndex, nFlags, 0), bLoop, false);
        if (pSample->m_nNumBuffers > 1)
            SOUNDAPI_Play(MAKE_SOUND(nIndex, nFlags, 1), bLoop, false);
        s_bStereoPair = false;
        return nSound;
    }
    if (nChannel == CHANNEL_ALL)
    {
        if (pSample->m_nFlags & SOUNDFLAG_SHARED)
            nChannel = GetFreeBuffer(pSample);
        else
            nChannel = 0;
    }
    if (g_bNoSound != TRUE)
    {
        CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->Stop());

//
//
        CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->SetCurrentPosition(0));
        if (nFlags & SOUNDFLAG_STREAM)
        {
            if ((pSample->m_nFlags & SOUNDFLAG_LOADED) == 0)
            {
                pSample->m_nStreamPosition = 0;
                char* pData = new char[pSample->m_nStreamBufferSize];
                if (pData == NULL)
                {
                    DSoundPrint("\t\tDSERROR! Sound type(%i)index(%i) not playable(streamData(%i) not allocatable)\r\n", nFlags, nIndex, pSample->m_nStreamBufferSize);
                    return nSound;
                }
                memset(pData, 0, pSample->m_nStreamBufferSize);
                if (nFlags & SOUNDFLAG_OGG)
                {
                    ov_pcm_seek(&pSample->m_cOggFile, 0);
                    DWORD nSize = pSample->m_nStreamBufferSize;
                    DWORD nRead = 0;
                    int nBitStream = 0;
                    DWORD nLead = 0;
                    if (((HStream*)pSample)->m_nLeadTime != 0)
                    {
                        float fLead = ((HStream*)pSample)->m_nLeadTime * 0.001f;
                        nLead = (int)(fLead * pSample->m_nBytesPerSecond);
                        nLead = (nLead + 1) & ~1;
                        memset(pData, 0, nLead);
                        nSize -= nLead;
                    }
                    char* pRead = pData + nLead;
                    int nCount;
                    do
                    {
                        if (nRead >= nSize)
                            break;
                        nCount = ov_read(&pSample->m_cOggFile, pRead + nRead, nSize - nRead, 0, 2, 1, &nBitStream);
                        nRead += nCount;
                    } while (nCount != 0);
                    for (int i = 0; i < pSample->m_nNumBuffers; i++)
                    {
                        bFilled = FillBuffer(pSample->m_ppBuffers[i], 0, pData, pSample->m_nStreamBufferSize);
                        if (!bFilled)
                        {
                            DSoundPrint("\t\tDSERROR! Sound type(%i)index(%i) No sound data written!\r\n", nFlags, nIndex);
                            break;
                        }
                    }
                }
                else
                {
                    mmioSeek(pSample->m_hWaveFile, pSample->m_nDataOffset, SEEK_SET);
                    DWORD nSize = pSample->m_nStreamBufferSize;
                    DWORD nLead = 0;
                    if (((HStream*)pSample)->m_nLeadTime != 0)
                    {
                        float fLead = ((HStream*)pSample)->m_nLeadTime * 0.001f;
                        nLead = (int)(fLead * pSample->m_nBytesPerSecond);
                        nLead = (nLead + 1) & ~1;
                        memset(pData, 0, nLead);
                        nSize -= nLead;
                    }
                    mmioRead(pSample->m_hWaveFile, pData + nLead, nSize);
                    for (int i = 0; i < pSample->m_nNumBuffers; i++)
                    {
                        bFilled = FillBuffer(pSample->m_ppBuffers[i], 0, pData, pSample->m_nStreamBufferSize);
                        if (!bFilled)
                        {
                            DSoundPrint("\t\tDSERROR! Sound type(%i)index(%i) No sound data written!\r\n", nFlags, nIndex);
                            break;
                        }
                    }
                }
                delete pData;
                if (!bFilled)
                    return SOUND_INVALID;
            }
        }
        pSample->m_nFlags &= ~SOUNDFLAG_LOADED;
    }
    if ((nFlags & SOUNDFLAG_STREAM) || bLoop)
        nPlayFlags = DSBPLAY_LOOPING;
    if (g_bNoSound != TRUE)
    {
        if (bMute)
        {




























































//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//







            CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->SetVolume(DSBVOLUME_MIN));
        }
        HRESULT hResult = pSample->m_ppBuffers[nChannel]->Play(0, 0, nPlayFlags);
        if (hResult == DSERR_BUFFERLOST)
        {
            pSample->m_ppBuffers[nChannel]->Restore();
            void* pPart1 = NULL;
            void* pPart2 = NULL;
            DWORD nPart1 = 0;
            DWORD nPart2 = 0;
            if (SUCCEEDED(pSample->m_ppBuffers[nChannel]->Lock(0, 0, &pPart1, &nPart1, &pPart2, &nPart2, DSBLOCK_ENTIREBUFFER)))
            {
                memset(pPart1, 0, nPart1);
                if (pPart2 != NULL)
                    memset(pPart2, 0, nPart2);









                CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->Unlock(pPart1, nPart1, pPart2, nPart2));
            }
            return SOUND_INVALID;
        }
        if (hResult == DSERR_INVALIDCALL)
            return SOUND_INVALID;
        if (hResult != DS_OK)


            DSoundError(hResult, __FILE__, __LINE__);
    }
    pSample->m_nFlags |= (bLoop ? SOUNDFLAG_LOOP : 0) | SOUNDFLAG_PLAYING;
    pSample->m_nStartTime = GetTickCount();
    return MAKE_SOUND(nIndex, nFlags, nChannel);
}

// PC 0x00673470
static SoundNotification* AddNotification(unsigned long nSound)
{
    SoundNotification* pLast = s_pNotifications;
    if (pLast != NULL)
    {
        while (pLast->m_pNext != NULL)
            pLast = pLast->m_pNext;
        pLast->m_pNext = new SoundNotification;
        if (pLast->m_pNext == NULL)
            return NULL;
        pLast->m_pNext->m_nSound = nSound;
        pLast->m_pNext->m_pNext = NULL;
        pLast->m_pNext->m_pCue = NULL;
        pLast->m_pNext->m_pUserData = NULL;
        pLast->m_pNext->m_nType = 0;
        return pLast->m_pNext;
    }
    else
    {
        s_pNotifications = new SoundNotification;
        if (s_pNotifications == NULL)
            return NULL;
        s_pNotifications->m_pNext = NULL;
        s_pNotifications->m_pCue = NULL;
        s_pNotifications->m_pUserData = NULL;
        s_pNotifications->m_nType = 0;
        s_pNotifications->m_nSound = nSound;
        return s_pNotifications;
    }
}

// PC 0x006734F0
static void RemoveNotification(SoundNotification* pNotification)
{
    SoundNotification* pPrevious = NULL;
    SoundNotification* pCurrent = s_pNotifications;
    while (pCurrent != NULL)
    {
        if (pCurrent == pNotification)
        {
            if (pPrevious != NULL)
                pPrevious->m_pNext = pCurrent->m_pNext;
            if (pNotification == s_pNotifications)
                s_pNotifications = pNotification->m_pNext;
            delete pNotification;
            return;
        }
        pPrevious = pCurrent;
        pCurrent = pCurrent->m_pNext;
    }
}

// PC 0x00673530
static SoundNotification* AddWatch(unsigned long nSound)
{
    SoundNotification* pLast = s_pWatches;
    if (pLast != NULL)
    {
        while (pLast->m_pNext != NULL)
            pLast = pLast->m_pNext;
        pLast->m_pNext = new SoundNotification;
        if (pLast->m_pNext == NULL)
            return NULL;
        pLast->m_pNext->m_nSound = nSound;
        pLast->m_pNext->m_pNext = NULL;
        pLast->m_pNext->m_pCue = NULL;
        pLast->m_pNext->m_pUserData = NULL;
        pLast->m_pNext->m_nType = 0;
        return pLast->m_pNext;
    }
    else
    {
        s_pWatches = new SoundNotification;
        if (s_pWatches == NULL)
            return NULL;
        s_pWatches->m_pNext = NULL;
        s_pWatches->m_pCue = NULL;
        s_pWatches->m_pUserData = NULL;
        s_pWatches->m_nType = 0;
        s_pWatches->m_nSound = nSound;
        return s_pWatches;
    }
}

// PC 0x006735B0
static void RemoveWatch(SoundNotification* pWatch)
{
    SoundNotification* pPrevious = NULL;
    SoundNotification* pCurrent = s_pWatches;
    while (pCurrent != NULL)
    {
        if (pCurrent == pWatch)
        {
            if (pPrevious != NULL)
                pPrevious->m_pNext = pCurrent->m_pNext;
            if (pWatch == s_pWatches)
                s_pWatches = pWatch->m_pNext;
            delete pWatch;
            return;
        }
        pPrevious = pCurrent;
        pCurrent = pCurrent->m_pNext;
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x006735F0
void SOUNDAPI_UpdateNotifications()
{
    int nIndex = 0;
    int nFlags = 0;
    int nChannel = 0;
    SoundNotification* pWatch = s_pWatches;
    if (g_bNoSound != TRUE && s_pDirectSound == NULL)
        return;
    EnterCriticalSection(&s_cCriticalSection);
    while (pWatch != NULL)
    {
        if (pWatch->m_nSound == SOUND_FREED)
        {
            s_pWatches = NULL;
            OutputDebugString("\n\n\n******************SOUNDAPI: Set SoundWatches to NULL****************\n\n\n\n");
            break;
        }
        HSample* pSample = GetStreamingOrStaticHSample(pWatch->m_nSound, &nIndex, &nFlags, &nChannel);
        if (pSample == NULL)
        {
            RemoveWatch(pWatch);
            break;
        }
        if (g_bNoSound == TRUE)
        {
            if (pSample->m_nNumBuffers == 0)
            {
                RemoveWatch(pWatch);
                break;
            }
        }
        else if (pSample->m_ppBuffers == NULL)
        {
            OutputDebugString("SOUNDAPI: sound has buffers == NULL. Removing\n");
            RemoveWatch(pWatch);
            break;
        }
        if (nChannel != CHANNEL_ALL)
        {
            if (g_bNoSound == TRUE)
            {
                if (GetTickCount() > pSample->m_nLength + pSample->m_nStartTime)
                {
                    SoundNotification* pNotification = AddNotification(pWatch->m_nSound);
                    if (pNotification != NULL)
                    {
                        pNotification->m_pSample = pWatch->m_pSample;
                        pNotification->m_pCue = pWatch->m_pCue;
                        pNotification->m_pUserData = pWatch->m_pUserData;
                        pNotification->m_nType = -1;
                    }
                    RemoveWatch(pWatch);
                    break;
                }
            }
            else if (pSample->m_ppBuffers[nChannel] != NULL)
            {
                DWORD nPlay = 0;
                DWORD nWrite = 0;
                CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->GetCurrentPosition(&nPlay, &nWrite));
                if (nPlay == nWrite)
                {
                    DWORD nTime = GetTickCount();
                    unsigned int nLength = pSample->m_nLength;
                    if (nLength < MIN_WATCH_TIME)
                        nLength = MIN_WATCH_TIME;
                    if (nTime > nLength + pSample->m_nStartTime)
                    {
                        SoundNotification* pNotification = AddNotification(pWatch->m_nSound);
                        if (pNotification != NULL)
                        {
                            pNotification->m_pSample = pWatch->m_pSample;
                            pNotification->m_pCue = pWatch->m_pCue;
                            pNotification->m_pUserData = pWatch->m_pUserData;
                            pNotification->m_nType = -1;
                        }
                        RemoveWatch(pWatch);
                        break;
                    }
                }
            }
        }
        pWatch = pWatch->m_pNext;
    }
    LeaveCriticalSection(&s_cCriticalSection);
}

// PC 0x006737C0
bool SOUNDAPI_SetNotification(unsigned long nSound, int nType, _PCSoundCue* pCue, void* pUserData)
{
    int nIndex = 0;
    int nFlags = 0;
    int nChannel = 0;
    bool bResult = false;
    if (nSound == SOUND_INVALID)
        return false;
    HSample* pSample = GetStreamingOrStaticHSample(nSound, &nIndex, &nFlags, &nChannel);
    if (pSample == NULL)
        return false;
    if (g_bNoSound != TRUE && pSample->m_ppBuffers == NULL)
        return false;
    EnterCriticalSection(&s_cCriticalSection);
    if (nChannel != CHANNEL_ALL)
    {
        if (nType == 0)
        {
            SoundNotification* pNotification = AddNotification(nSound);
            if (pNotification != NULL)
            {
                pNotification->m_pCue = pCue;
                pNotification->m_pUserData = pUserData;
                pNotification->m_pSample = pSample;
                pNotification->m_nType = 0;
                bResult = true;
            }
        }
        else if (pSample->m_nFlags & SOUNDFLAG_STREAM)
        {
            if (g_bNoSound == TRUE)
            {
                SoundNotification* pWatch = AddWatch(nSound);
                if (pWatch != NULL)
                {
                    pWatch->m_pCue = pCue;
                    pWatch->m_pUserData = pUserData;
                    pWatch->m_pSample = pSample;
                    pWatch->m_nType = 0;
                    bResult = true;
                }
            }
            else
            {
                HStream* pStream = (HStream*)pSample;
                pStream->m_bNotify = true;
                pStream->m_nNotifySound = nSound;
                pStream->m_pCue = pCue;
                pStream->m_pUserData = pUserData;
                bResult = true;
            }
        }
        else
        {
            SoundNotification* pWatch = AddWatch(nSound);
            if (pWatch != NULL)
            {
                pWatch->m_pCue = pCue;
                pWatch->m_pUserData = pUserData;
                pWatch->m_pSample = pSample;
                pWatch->m_nType = 0;
                bResult = true;
            }
        }
    }
    LeaveCriticalSection(&s_cCriticalSection);
    return bResult;
}

// PC 0x006738F0
unsigned long SOUNDAPI_GetNotification(int* pnType, _PCSoundCue** ppCue, void** ppUserData)
{
    SoundNotification* pNotification = s_pNotifications;
    if (g_bNoSound != TRUE && s_pDirectSound == NULL)
        return SOUND_INVALID;
    EnterCriticalSection(&s_cCriticalSection);
    if (pNotification != NULL)
    {
        unsigned long nSound = pNotification->m_nSound;
        if (nSound != SOUND_INVALID && nSound != SOUND_FREED)
        {
            *pnType = pNotification->m_nType;
            if (ppCue != NULL)
                *ppCue = pNotification->m_pCue;
            if (ppUserData != NULL)
                *ppUserData = pNotification->m_pUserData;
            RemoveNotification(pNotification);
            LeaveCriticalSection(&s_cCriticalSection);
            return nSound;
        }
        LeaveCriticalSection(&s_cCriticalSection);
        if (ppCue != NULL)
            *ppCue = NULL;
        if (ppUserData != NULL)
            *ppUserData = NULL;
        *pnType = 0;
        s_pNotifications = NULL;
        return SOUND_INVALID;
    }
    LeaveCriticalSection(&s_cCriticalSection);
    *pnType = 0;
    if (ppCue != NULL)
        *ppCue = NULL;
    if (ppUserData != NULL)
        *ppUserData = NULL;
    return SOUND_INVALID;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x006739E0
void SOUNDAPI_SetParam(unsigned long nSound, int nParam, int nValue)
{
    int nIndex = 0;
    int nFlags = 0;
    int nChannel = 0;
    if (nSound == SOUND_INVALID)
        return;
    HSample* pSample = GetStreamingOrStaticHSample(nSound, &nIndex, &nFlags, &nChannel);
    if (pSample == NULL)
        return;
    if (g_bNoSound == TRUE)
    {
        if (nParam == SOUNDPARAM_VOLUME)
            pSample->m_nVolume = nValue;
        return;
    }
    if (pSample->m_ppBuffers == NULL)
        return;
    if ((nFlags & SOUNDFLAG_STEREO_PAIR) && !s_bStereoPair)
    {
        s_bStereoPair = true;
        SOUNDAPI_SetParam(MAKE_SOUND(nIndex, nFlags, 0), nParam, nValue);
        if (pSample->m_nNumBuffers > 1)
            SOUNDAPI_SetParam(MAKE_SOUND(nIndex, nFlags, 1), nParam, nValue);
        s_bStereoPair = false;
        return;
    }
    if (nChannel == CHANNEL_ALL)
    {
        for (int i = 0; i < pSample->m_nNumBuffers; i++)
            SOUNDAPI_SetParam(MAKE_SOUND(nIndex, nFlags, i), nParam, nValue);
        return;
    }
    if (nParam == SOUNDPARAM_VOLUME)
    {
        if (nValue > DSBVOLUME_MAX)
            nValue = DSBVOLUME_MAX;
        else if (nValue < DSBVOLUME_MIN)
            nValue = DSBVOLUME_MIN;
        pSample->m_nVolume = nValue;
        if (nFlags & SOUNDFLAG_STEREO_PAIR)
            nValue += STEREO_PAIR_VOLUME;
        if (nValue > DSBVOLUME_MAX)
            nValue = DSBVOLUME_MAX;
        CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->SetVolume(nValue));
    }
    else if (nParam == SOUNDPARAM_PAN)
    {
        if ((nFlags & SOUNDFLAG_DUPLICATE) == 0)
        {





            CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->SetPan(nValue));
        }
    }
    else if (nParam == SOUNDPARAM_FREQUENCY)
    {
        if (nValue > DSBFREQUENCY_MAX)
            nValue = DSBFREQUENCY_MAX;
        else if (nValue < DSBFREQUENCY_MIN)
            nValue = DSBFREQUENCY_MIN;


        CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->SetFrequency(nValue));
}
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00673BE0
unsigned int SOUNDAPI_GetParam(unsigned long nSound, int nParam)
{
    int nIndex = 0;
    int nFlags = 0;
    int nChannel = 0;
    HSample* pSample = NULL;
    if (nSound != SOUND_INVALID)
        pSample = GetStreamingOrStaticHSample(nSound, &nIndex, &nFlags, &nChannel);
    if (pSample == NULL)
        return 0;
    if (g_bNoSound != TRUE && pSample->m_ppBuffers == NULL)
        return 0;
    if (nChannel == CHANNEL_ALL)
        nChannel = 0;
    long nResult;
    if (nParam == SOUNDPARAM_VOLUME)
    {
        if (g_bNoSound == TRUE)
            return pSample->m_nVolume;
        CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->GetVolume(&nResult));
    }
    else if (nParam == SOUNDPARAM_PAN)
    {
        if ((nFlags & SOUNDFLAG_DUPLICATE) == 0)
        {
            if (g_bNoSound == TRUE)
                return 0;










            CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->GetPan(&nResult));
        }
    }
    else if (nParam == SOUNDPARAM_FREQUENCY)
    {
        if (g_bNoSound == TRUE)
            return DEFAULT_FREQUENCY;
        DWORD nFrequency;





        CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->GetFrequency(&nFrequency));
        return nFrequency;
    }
    else if (nParam == SOUNDPARAM_BASE_FREQUENCY)
    {
        return pSample->m_nFrequency;
    }
    else if (nParam == SOUNDPARAM_LENGTH)
    {
        return pSample->m_nLength;
    }
    return nResult;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00673D20
void SOUNDAPI_JitterVolumes()
{
    if (g_bNoSound == TRUE || s_pDirectSound == NULL)
        return;
    int i;
    int j;
    int nChange = GetTickCount() % 20 - 10;
    for (i = 0; i < MAX_SOUNDS; i++)
    {
        HSample* pSample = &s_aSamples[i];
        if (pSample->m_ppBuffers != NULL)
        {
            for (j = 0; j < pSample->m_nNumBuffers; j++)
            {
                int nVolume = pSample->m_nVolume - nChange;
                if (nVolume > DSBVOLUME_MAX)
                    nVolume = DSBVOLUME_MAX;
                else if (nVolume < DSBVOLUME_MIN)
                    nVolume = DSBVOLUME_MIN;
                CHECK_DSOUND(pSample->m_ppBuffers[0]->SetVolume(nVolume));
            }
        }
    }
    nChange = GetTickCount() % 20 - 10;
    for (i = 0; i < MAX_SOUNDS; i++)
    {
        HSample* pSample = &s_aDuplicates[i];
        if (pSample->m_ppBuffers != NULL)
        {
            for (j = 0; j < pSample->m_nNumBuffers; j++)
            {
                int nVolume = pSample->m_nVolume - nChange;
                if (nVolume > DSBVOLUME_MAX)
                    nVolume = DSBVOLUME_MAX;
                else if (nVolume < DSBVOLUME_MIN)
                    nVolume = DSBVOLUME_MIN;












                CHECK_DSOUND(pSample->m_ppBuffers[0]->SetVolume(nVolume));
            }
        }
    }
    nChange = GetTickCount() % 20 - 10;
    for (i = 0; i < MAX_SOUNDS; i++)
    {
        HStream* pSample = &s_aStreams[i];
        if (pSample->m_ppBuffers != NULL)
        {
            for (j = 0; j < pSample->m_nNumBuffers; j++)
            {
                int nVolume = pSample->m_nVolume - nChange;
                if (nVolume > DSBVOLUME_MAX)
                    nVolume = DSBVOLUME_MAX;
                else if (nVolume < DSBVOLUME_MIN)
                    nVolume = DSBVOLUME_MIN;












                CHECK_DSOUND(pSample->m_ppBuffers[0]->SetVolume(nVolume));
            }
        }
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00673EB0
void SOUNDAPI_PauseAll(bool bPause)
{
    DWORD nStatus;
    int i;
    int j;
    if (g_bNoSound == TRUE || s_pDirectSound == NULL)
        return;
    for (i = 0; i < MAX_SOUNDS; i++)
    {
        HSample* pSample = &s_aSamples[i];
        if (pSample->m_ppBuffers != NULL)
        {
            for (j = 0; j < pSample->m_nNumBuffers; j++)
            {
                if (bPause)
                {
                    pSample->m_ppBuffers[j]->GetStatus(&nStatus);
                    if (nStatus & DSBSTATUS_PLAYING)
                    {
                        pSample->m_ppBuffers[j]->SetVolume(DSBVOLUME_MIN);
                        pSample->m_nFlags |= SOUNDFLAG_PAUSED;
                        pSample->m_ppBuffers[j]->Stop();
                        pSample->m_nFlags |= SOUNDFLAG_PAUSED;
                    }
                }
                else if (pSample->m_nFlags & SOUNDFLAG_PAUSED)
                {
                    bool bLoop = (pSample->m_nFlags & SOUNDFLAG_LOOP) != 0;
                    CHECK_DSOUND(pSample->m_ppBuffers[0]->SetVolume(pSample->m_nVolume - VOLUME_FADE_STEP));


                    CHECK_DSOUND(pSample->m_ppBuffers[0]->Play(0, 0, bLoop ? DSBPLAY_LOOPING : 0));


                    CHECK_DSOUND(pSample->m_ppBuffers[0]->SetVolume(pSample->m_nVolume + VOLUME_FADE_STEP));
                    pSample->m_nFlags &= ~SOUNDFLAG_PAUSED;
                }
            }
        }
    }
    for (i = 0; i < MAX_SOUNDS; i++)
    {
        HSample* pSample = &s_aDuplicates[i];
        if (pSample->m_ppBuffers != NULL)
        {
            for (j = 0; j < pSample->m_nNumBuffers; j++)
            {
                if (bPause)
                {
                    pSample->m_ppBuffers[j]->GetStatus(&nStatus);
                    if (nStatus & DSBSTATUS_PLAYING)
                    {
                        pSample->m_ppBuffers[j]->SetVolume(DSBVOLUME_MIN);
                        pSample->m_nFlags |= SOUNDFLAG_PAUSED;
                        pSample->m_ppBuffers[j]->Stop();
                        pSample->m_nFlags |= SOUNDFLAG_PAUSED;
                    }
                }
                else if (pSample->m_nFlags & SOUNDFLAG_PAUSED)
                {
                    bool bLoop = (pSample->m_nFlags & SOUNDFLAG_LOOP) != 0;




















                    CHECK_DSOUND(pSample->m_ppBuffers[0]->SetVolume(pSample->m_nVolume - VOLUME_FADE_STEP));


                    CHECK_DSOUND(pSample->m_ppBuffers[0]->Play(0, 0, bLoop ? DSBPLAY_LOOPING : 0));


                    CHECK_DSOUND(pSample->m_ppBuffers[0]->SetVolume(pSample->m_nVolume + VOLUME_FADE_STEP));
                    pSample->m_nFlags &= ~SOUNDFLAG_PAUSED;
                }
            }
        }
    }
    for (i = 0; i < MAX_SOUNDS; i++)
    {
        HStream* pSample = &s_aStreams[i];
        if (pSample->m_ppBuffers != NULL)
        {
            for (j = 0; j < pSample->m_nNumBuffers; j++)
            {
                if (bPause)
                {
                    pSample->m_ppBuffers[j]->GetStatus(&nStatus);
                    if (nStatus & DSBSTATUS_PLAYING)
                    {
                        pSample->m_ppBuffers[j]->SetVolume(DSBVOLUME_MIN);
                        pSample->m_nFlags |= SOUNDFLAG_PAUSED;
                        pSample->m_ppBuffers[j]->Stop();
                        pSample->m_nFlags |= SOUNDFLAG_PAUSED;
                    }
                }
                else if (pSample->m_nFlags & SOUNDFLAG_PAUSED)
                {


















                    CHECK_DSOUND(pSample->m_ppBuffers[0]->SetVolume(pSample->m_nVolume - VOLUME_FADE_STEP));


                    CHECK_DSOUND(pSample->m_ppBuffers[0]->Play(0, 0, DSBPLAY_LOOPING));


                    CHECK_DSOUND(pSample->m_ppBuffers[0]->SetVolume(pSample->m_nVolume + VOLUME_FADE_STEP));
                    pSample->m_nFlags &= ~SOUNDFLAG_PAUSED;
                }
            }
        }
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00675C50
void SOUNDAPI_Pause(unsigned long nSound, bool bPause)
{
    int nIndex = 0;
    int nFlags = 0;
    int nChannel = 0;
    if (g_bNoSound == TRUE || nSound == SOUND_INVALID)
        return;
    HSample* pSample = GetStreamingOrStaticHSample(nSound, &nIndex, &nFlags, &nChannel);
    if (pSample == NULL || pSample->m_ppBuffers == NULL)
        return;
    if ((nFlags & SOUNDFLAG_STEREO_PAIR) && !s_bStereoPair)
    {
        s_bStereoPair = true;
        SOUNDAPI_Pause(MAKE_SOUND(nIndex, nFlags, 0), bPause);
        if (pSample->m_nNumBuffers > 1)
            SOUNDAPI_Pause(MAKE_SOUND(nIndex, nFlags, 1), bPause);
        s_bStereoPair = false;
        return;
    }
    DWORD nStatus;
    if (bPause)
    {
        if (nChannel == CHANNEL_ALL)
        {
            for (int i = 0; i < pSample->m_nNumBuffers; i++)
            {
                CHECK_DSOUND(pSample->m_ppBuffers[i]->GetStatus(&nStatus));
                if (nStatus & DSBSTATUS_PLAYING)
                    SOUNDAPI_Stop(MAKE_SOUND(nIndex, nFlags, i));
            }
        }
        else
        {







            CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->GetStatus(&nStatus));
            if (nStatus & DSBSTATUS_PLAYING)
            {
                pSample->m_ppBuffers[nChannel]->SetVolume(DSBVOLUME_MIN);
                pSample->m_nFlags |= SOUNDFLAG_PAUSED;



                CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->Stop());
            }
        }
        pSample->m_nFlags |= SOUNDFLAG_PAUSED;
    }
    else if (pSample->m_nFlags & SOUNDFLAG_PAUSED)
    {
        bool bLoop = (pSample->m_nFlags & SOUNDFLAG_LOOP) || (nFlags & SOUNDFLAG_STREAM);
        if (nChannel == CHANNEL_ALL)
        {








            CHECK_DSOUND(pSample->m_ppBuffers[0]->Play(0, 0, bLoop ? DSBPLAY_LOOPING : 0));
        }
        else
        {

            CHECK_DSOUND(pSample->m_ppBuffers[0]->SetVolume(pSample->m_nVolume - VOLUME_FADE_STEP));


            CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->Play(0, 0, bLoop ? DSBPLAY_LOOPING : 0));


            CHECK_DSOUND(pSample->m_ppBuffers[0]->SetVolume(pSample->m_nVolume + VOLUME_FADE_STEP));
        }
        pSample->m_nFlags &= ~SOUNDFLAG_PAUSED;
    }
}

// PC 0x00674210
void SOUNDAPI_StopAll()
{
    if (g_bNoSound != TRUE && s_pDirectSound == NULL)
        return;
    int i;
    int j;
    DWORD nStatus;
    EnterCriticalSection(&s_cCriticalSection);
    while (s_pWatches != NULL)
        RemoveWatch(s_pWatches);
    while (s_pNotifications != NULL)
        RemoveNotification(s_pNotifications);
    if (g_bNoSound != TRUE)
    {
        for (i = 0; i < MAX_SOUNDS; i++)
        {
            HSample* pSample = &s_aSamples[i];
            if (pSample->m_ppBuffers != NULL)
            {
                for (j = 0; j < pSample->m_nNumBuffers; j++)
                {
                    pSample->m_ppBuffers[j]->GetStatus(&nStatus);
                    if (nStatus & (DSBSTATUS_PLAYING | DSBSTATUS_LOOPING))
                        pSample->m_ppBuffers[j]->Stop();
                }
            }
        }
        for (i = 0; i < MAX_SOUNDS; i++)
        {
            HSample* pSample = &s_aDuplicates[i];
            if (pSample->m_ppBuffers != NULL)
            {
                for (j = 0; j < pSample->m_nNumBuffers; j++)
                {
                    pSample->m_ppBuffers[j]->GetStatus(&nStatus);
                    if (nStatus & (DSBSTATUS_PLAYING | DSBSTATUS_LOOPING))
                        pSample->m_ppBuffers[j]->Stop();
                }
            }
        }
        for (i = 0; i < MAX_SOUNDS; i++)
        {
            HStream* pSample = &s_aStreams[i];
            if (pSample->m_ppBuffers != NULL)
            {
                for (j = 0; j < pSample->m_nNumBuffers; j++)
                {
                    pSample->m_ppBuffers[j]->GetStatus(&nStatus);
                    if (nStatus & (DSBSTATUS_PLAYING | DSBSTATUS_LOOPING))
                        pSample->m_ppBuffers[j]->Stop();
                }
            }
        }
    }
    LeaveCriticalSection(&s_cCriticalSection);
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x006743E0
void SOUNDAPI_Stop(unsigned long nSound)
{
    int nIndex = 0;
    int nFlags = 0;
    int nChannel = 0;
    if (nSound == SOUND_INVALID)
        return;
    HSample* pSample = GetStreamingOrStaticHSample(nSound, &nIndex, &nFlags, &nChannel);
    if (pSample == NULL)
        return;
    if (g_bNoSound != TRUE && pSample->m_ppBuffers == NULL)
        return;
    if ((nFlags & SOUNDFLAG_STEREO_PAIR) && !s_bStereoPair)
    {
        s_bStereoPair = true;
        SOUNDAPI_Stop(MAKE_SOUND(nIndex, nFlags, 0));
        if (pSample->m_nNumBuffers > 1)
            SOUNDAPI_Stop(MAKE_SOUND(nIndex, nFlags, 1));
        s_bStereoPair = false;
        return;
    }
    if (nChannel == CHANNEL_ALL)
    {
        for (int i = 0; i < pSample->m_nNumBuffers; i++)
            SOUNDAPI_Stop(MAKE_SOUND(nIndex, nFlags, i));
    }
    else
    {
        if (g_bNoSound == TRUE)
            return;
        if (nChannel < pSample->m_nNumBuffers && pSample->m_ppBuffers[nChannel] != NULL)
        {
            CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->SetVolume(DSBVOLUME_MIN));


            CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->Stop());
        }
    }
    pSample->m_nFlags &= ~SOUNDFLAG_PLAYING;
}

// PC 0x00674550
unsigned long SOUNDAPI_GetStatus(unsigned long nSound)
{
    int nIndex = 0;
    int nFlags = 0;
    int nChannel = 0;
    DWORD nStatus = 0;
    unsigned long nResult = 0;
    if (nSound == SOUND_INVALID)
        return 0;
    HSample* pSample = GetStreamingOrStaticHSample(nSound, &nIndex, &nFlags, &nChannel);
    if (pSample == NULL)
        return 0;
    if (g_bNoSound != TRUE && pSample->m_ppBuffers == NULL)
        return 0;
    if (nChannel == CHANNEL_ALL)
        nChannel = 0;
    if (pSample->m_ppBuffers != NULL)
    {
        nResult = SOUNDSTATUS_LOADED;
        if (g_bNoSound == TRUE)
        {
            if (GetTickCount() > pSample->m_nStartTime + pSample->m_nLength)
            {
                if (pSample->m_nFlags & SOUNDFLAG_PAUSED)
                    nResult |= SOUNDSTATUS_PAUSED;
                else
                    nResult |= SOUNDSTATUS_STOPPED;
            }
            else
            {
                nResult |= SOUNDSTATUS_PLAYING;
                if (nStatus & DSBSTATUS_LOOPING)
                    nResult |= SOUNDSTATUS_LOOPING;
            }
        }
        else if (pSample->m_ppBuffers[nChannel] != NULL)
        {
            pSample->m_ppBuffers[nChannel]->GetStatus(&nStatus);
            if (nStatus & DSBSTATUS_PLAYING)
            {
                nResult |= SOUNDSTATUS_PLAYING;
                if (nStatus & DSBSTATUS_LOOPING)
                    nResult |= SOUNDSTATUS_LOOPING;
            }
            else if (pSample->m_nFlags & SOUNDFLAG_PAUSED)
                nResult |= SOUNDSTATUS_PAUSED;
            else
                nResult |= SOUNDSTATUS_STOPPED;
        }
    }
    return nResult;
}
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00674650
void SOUNDAPI_SetMinMaxDistance(unsigned long nSound, float fMinDistance, float fMaxDistance)
{
    int nIndex = 0;
    int nFlags = 0;
    int nChannel = 0;
    if (g_bNoSound == TRUE || nSound == SOUND_INVALID)
        return;
    HSample* pSample = GetStreamingOrStaticHSample(nSound, &nIndex, &nFlags, &nChannel);
    if (pSample == NULL || nChannel == CHANNEL_ALL || pSample->m_ppBuffers == NULL)
        return;
    if ((nFlags & SOUNDFLAG_STEREO_PAIR) && !s_bStereoPair)
    {
        s_bStereoPair = true;
        SOUNDAPI_SetMinMaxDistance(MAKE_SOUND(nIndex, nFlags, 0), fMinDistance, fMaxDistance);
        if (pSample->m_nNumBuffers > 1)
            SOUNDAPI_SetMinMaxDistance(MAKE_SOUND(nIndex, nFlags, 1), fMinDistance, fMaxDistance);
        s_bStereoPair = false;
        return;
    }
    if (nFlags & SOUNDFLAG_DUPLICATE)
    {
        IDirectSound3DBuffer8* p3DBuffer;
        CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->QueryInterface(IID_IDirectSound3DBuffer8, (void**)&p3DBuffer));
        if (p3DBuffer != NULL)
        {






            CHECK_DSOUND(p3DBuffer->SetMinDistance(fMinDistance, DS3D_IMMEDIATE));






            CHECK_DSOUND(p3DBuffer->SetMaxDistance(fMaxDistance, DS3D_IMMEDIATE));


            CHECK_DSOUND(p3DBuffer->Release());
        }
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x006747E0
void SOUNDAPI_Set3DParam(unsigned long nSound, int nParam, float fX, float fY, float fZ, int nValue)
{
    int nIndex = 0;
    int nFlags = 0;
    int nChannel = 0;
    if (g_bNoSound == TRUE || nSound == SOUND_INVALID)
        return;
    HSample* pSample = GetStreamingOrStaticHSample(nSound, &nIndex, &nFlags, &nChannel);
    if (pSample == NULL || nChannel == CHANNEL_ALL || pSample->m_ppBuffers == NULL)
        return;
    if ((nFlags & SOUNDFLAG_STEREO_PAIR) && !s_bStereoPair)
    {
        s_bStereoPair = true;
        SOUNDAPI_Set3DParam(MAKE_SOUND(nIndex, nFlags, 0), nParam, fX, fY, fZ, nValue);
        if (pSample->m_nNumBuffers > 1)
            SOUNDAPI_Set3DParam(MAKE_SOUND(nIndex, nFlags, 1), nParam, fX, fY, fZ, nValue);
        s_bStereoPair = false;
        return;
    }
    if (nFlags & SOUNDFLAG_DUPLICATE)
    {
        IDirectSound3DBuffer8* p3DBuffer;
        CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->QueryInterface(IID_IDirectSound3DBuffer8, (void**)&p3DBuffer));
        if (p3DBuffer != NULL)
        {
            if (nParam == SOUNDPARAM_3D_MODE)
            {
                if (nValue == 1)
                {






                    CHECK_DSOUND(p3DBuffer->SetMode(DS3DMODE_DISABLE, DS3D_IMMEDIATE));
                }
                else
                {





                    CHECK_DSOUND(p3DBuffer->SetMode(DS3DMODE_NORMAL, DS3D_IMMEDIATE));
                }
            }
            else
            {
                DS3DBUFFER cBuffer;
                memset(&cBuffer, 0, sizeof(cBuffer));
                cBuffer.dwSize = sizeof(cBuffer);

                CHECK_DSOUND(p3DBuffer->GetAllParameters(&cBuffer));
                switch (nParam)
                {
                    case SOUNDPARAM_3D_POSITION:
                        cBuffer.vPosition.x = fX;
                        cBuffer.vPosition.y = fY;
                        cBuffer.vPosition.z = fZ;
                        break;
                    case SOUNDPARAM_3D_VELOCITY:
                        cBuffer.vVelocity.x = fX;
                        cBuffer.vVelocity.y = fY;
                        cBuffer.vVelocity.z = fZ;
                        break;
                    case SOUNDPARAM_3D_INSIDE_CONE_ANGLE:
                        cBuffer.dwInsideConeAngle = nValue;
                        break;
                    case SOUNDPARAM_3D_OUTSIDE_CONE_ANGLE:
                        cBuffer.dwOutsideConeAngle = nValue;
                        break;
                    case SOUNDPARAM_3D_CONE_ORIENTATION:
                        cBuffer.vConeOrientation.x = fX;
                        cBuffer.vConeOrientation.y = fY;
                        cBuffer.vConeOrientation.z = fZ;
                        break;
                    case SOUNDPARAM_3D_CONE_OUTSIDE_VOLUME:
                        cBuffer.lConeOutsideVolume = nValue;
                        break;
                    case SOUNDPARAM_3D_MIN_DISTANCE:
                        cBuffer.flMinDistance = fX;
                        break;
                    case SOUNDPARAM_3D_MAX_DISTANCE:
                        cBuffer.flMaxDistance = fX;
                        break;
                }
                cBuffer.dwMode = DS3DMODE_NORMAL;









                CHECK_DSOUND(p3DBuffer->SetAllParameters(&cBuffer, DS3D_IMMEDIATE));
            }


            CHECK_DSOUND(p3DBuffer->Release());
        }
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00674AA0
bool SOUNDAPI_Set3DListener(_SOUND_VECTOR vPosition, _SOUND_VECTOR vVelocity, _SOUND_VECTOR vFront, _SOUND_VECTOR vUp, double fDistanceFactor, double fDopplerFactor, double fRolloffFactor)
{
    if (g_bNoSound != TRUE && s_pListener != NULL)
    {
        memset(&s_cListener, 0, sizeof(s_cListener));
        s_cListener.dwSize = sizeof(s_cListener);
        CHECK_DSOUND(s_pListener->GetAllParameters(&s_cListener));
        s_cListener.vPosition.x = vPosition.x;
        s_cListener.vPosition.y = vPosition.y;
        s_cListener.vPosition.z = vPosition.z;
        s_cListener.vVelocity.x = vVelocity.x;
        s_cListener.vVelocity.y = vVelocity.y;
        s_cListener.vVelocity.z = vVelocity.z;
        s_cListener.vOrientFront.x = vFront.x;
        s_cListener.vOrientFront.y = vFront.y;
        s_cListener.vOrientFront.z = vFront.z;
        s_cListener.vOrientTop.x = vUp.x;
        s_cListener.vOrientTop.y = vUp.y;
        s_cListener.vOrientTop.z = vUp.z;
        s_cListener.flDistanceFactor = (float)fDistanceFactor;
        s_cListener.flRolloffFactor = (float)fDopplerFactor;
        s_cListener.flDopplerFactor = (float)fRolloffFactor;
        HRESULT hResult = s_pListener->SetAllParameters(&s_cListener, DS3D_IMMEDIATE);
        if (hResult != DS_OK)









            DSoundError(hResult, __FILE__, __LINE__);
        if (FAILED(hResult))
            return false;
    }
    return true;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00674BC0
void SOUNDAPI_Set3DListenerPos(float fX, float fY, float fZ)
{
    if (g_bNoSound == TRUE || s_pListener == NULL)
        return;
    memset(&s_cListener, 0, sizeof(s_cListener));
    s_cListener.dwSize = sizeof(s_cListener);
    CHECK_DSOUND(s_pListener->GetAllParameters(&s_cListener));
    s_cListener.vPosition.x = fX;
    s_cListener.vPosition.y = fY;
    s_cListener.vPosition.z = fZ;







    CHECK_DSOUND(s_pListener->SetAllParameters(&s_cListener, DS3D_IMMEDIATE));
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00674C70
void SOUNDAPI_SetReverb(unsigned long nSound, DSFXI3DL2Reverb* pReverb)
{
    int nIndex = 0;
    int nFlags = 0;
    int nChannel = 0;
    IDirectSoundFXI3DL2Reverb8* pEffect = NULL;
    if (g_bNoSound == TRUE || nSound == SOUND_INVALID || pReverb == NULL)
        return;
    HSample* pSample = GetStreamingOrStaticHSample(nSound, &nIndex, &nFlags, &nChannel);
    if (pSample == NULL || pSample->m_ppBuffers == NULL)
        return;
    if ((nFlags & SOUNDFLAG_STEREO_PAIR) && pSample->m_nNumBuffers == 2 && pSample->m_ppBuffers[1] != NULL)
    {
        HRESULT hResult = pSample->m_ppBuffers[1]->GetObjectInPath(GUID_DSFX_STANDARD_I3DL2REVERB, 0, IID_IDirectSoundFXI3DL2Reverb8, (void**)&pEffect);
        if (hResult != DS_OK)
            DSoundError(hResult, __FILE__, __LINE__);
        if (SUCCEEDED(hResult) && pEffect != NULL)
        {





            CHECK_DSOUND(pEffect->SetAllParameters(pReverb));
            pEffect->Release();
        }
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00674D50
void UpdateStream(unsigned long nSound)
{
    int nIndex = 0;
    int nFlags = 0;
    int nChannel = 0;
    DWORD nPlay = 0;
    DWORD nWrite = 0;
    bool bJustEnded = false;
    if (g_bNoSound == TRUE || nSound == SOUND_INVALID)
        return;
    HStream* pSample = (HStream*)GetStreamingOrStaticHSample(nSound, &nIndex, &nFlags, &nChannel);
    if (pSample == NULL || nChannel == CHANNEL_ALL || (nFlags & SOUNDFLAG_STREAM) == 0 || pSample->m_ppBuffers == NULL)
        return;
    CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->GetCurrentPosition(&nPlay, &nWrite));
    if (nPlay == nWrite)
    {
        nWrite += WRITE_CURSOR_LEAD;
        if (nWrite > pSample->m_nStreamBufferSize)
            nWrite -= pSample->m_nStreamBufferSize;
    }
    if (pSample->m_nFlags & SOUNDFLAG_ENDED)
    {
        if (pSample->m_nFlags & SOUNDFLAG_WRAPPED)
        {
            if (nPlay <= pSample->m_nStreamPosition)
                pSample->m_nFlags &= ~SOUNDFLAG_WRAPPED;
        }
        else if (nPlay >= pSample->m_nStreamPosition)
        {
            SOUNDAPI_Stop(nSound);
            if (pSample->m_bNotify)
            {
                SoundNotification* pNotification = AddNotification(pSample->m_nNotifySound);
                if (pNotification != NULL)
                {
                    pNotification->m_pSample = (HSample*)pSample;
                    pNotification->m_pCue = pSample->m_pCue;
                    pNotification->m_pUserData = pSample->m_pUserData;
                    pNotification->m_nType = -1;
                }
            }
            pSample->m_nFlags &= ~(SOUNDFLAG_ENDED | SOUNDFLAG_WRAPPED);
            return;
        }
    }

    DWORD nOffset = pSample->m_nStreamPosition;
    DWORD nChunk = pSample->m_nStreamChunkSize;
    DWORD nEnd = nOffset + nChunk;
    if (nEnd >= pSample->m_nStreamBufferSize)
        nEnd -= pSample->m_nStreamBufferSize;
    if (IN_RING_RANGE(nPlay, nOffset, nEnd, pSample->m_nStreamBufferSize))
        return;
    if (IN_RING_RANGE(nOffset, nPlay, nWrite, pSample->m_nStreamBufferSize))
    {
        nOffset = nWrite + 4;
        nEnd = nOffset + nChunk;
        if (nEnd >= pSample->m_nStreamBufferSize)
            nEnd -= pSample->m_nStreamBufferSize;
    }
    if (IN_RING_RANGE(nEnd, nPlay, nWrite, pSample->m_nStreamBufferSize))
    {
        if (nPlay > nEnd)
            nChunk = nPlay - nOffset - 4;
        else
            nChunk = pSample->m_nStreamBufferSize - nOffset + nPlay - 4;
    }

    memset(pSample->m_pStreamBuffer, 0, pSample->m_nStreamChunkSize);
    if ((pSample->m_nFlags & SOUNDFLAG_ENDED) == 0)
    {
        if (nFlags & SOUNDFLAG_OGG)
        {
            DWORD nRead = 0;
            int nBitStream = 0;
            int nCount;
            do
            {
                if (nRead >= nChunk)
                    break;
                nCount = ov_read(&pSample->m_cOggFile, (char*)pSample->m_pStreamBuffer + nRead, nChunk - nRead, 0, 2, 1, &nBitStream);
                nRead += nCount;
            } while (nCount != 0);
            if (nRead < nChunk && (pSample->m_nFlags & SOUNDFLAG_LOOP))
            {
                ov_pcm_seek(&pSample->m_cOggFile, 0);
                do
                {
                    if (nRead >= nChunk)
                        break;
                    nCount = ov_read(&pSample->m_cOggFile, (char*)pSample->m_pStreamBuffer + nRead, nChunk - nRead, 0, 2, 1, &nBitStream);
                    nRead += nCount;
                } while (nCount != 0);
            }
            if (nRead == 0 && (pSample->m_nFlags & SOUNDFLAG_LOOP) == 0)
            {
                pSample->m_nFlags |= SOUNDFLAG_ENDED;
                memset(pSample->m_pStreamBuffer, 0, nChunk);
                bJustEnded = true;
            }
        }
        else
        {
            LONG nRead = mmioRead(pSample->m_hWaveFile, (HPSTR)pSample->m_pStreamBuffer, nChunk);
            if (nRead < (LONG)nChunk && (pSample->m_nFlags & SOUNDFLAG_LOOP))
            {
                mmioSeek(pSample->m_hWaveFile, pSample->m_nDataOffset, SEEK_SET);
                nRead = mmioRead(pSample->m_hWaveFile, (HPSTR)pSample->m_pStreamBuffer + nRead, nChunk - nRead);
            }
            if (nRead == 0 && (pSample->m_nFlags & SOUNDFLAG_LOOP) == 0)
            {
                pSample->m_nFlags |= SOUNDFLAG_ENDED;
                bJustEnded = true;
            }
        }
    }

    void* pPart1;
    void* pPart2;
    DWORD nPart1;
    DWORD nPart2;
    HRESULT hResult = pSample->m_ppBuffers[nChannel]->Lock(nOffset, nChunk, &pPart1, &nPart1, &pPart2, &nPart2, 0);
    if (hResult != DS_OK)
























































































































































































        DSoundError(hResult, __FILE__, __LINE__);
    if (hResult == DSERR_BUFFERLOST)
    {
        pSample->m_ppBuffers[nChannel]->Restore();
        void* pLost1 = NULL;
        void* pLost2 = NULL;
        DWORD nLost1 = 0;
        DWORD nLost2 = 0;
        if (SUCCEEDED(pSample->m_ppBuffers[nChannel]->Lock(0, 0, &pLost1, &nLost1, &pLost2, &nLost2, DSBLOCK_ENTIREBUFFER)))
        {
            memset(pLost1, 0, nLost1);
            if (pLost2 != NULL)
                memset(pLost2, 0, nLost2);











            CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->Unlock(pLost1, nLost1, pLost2, nLost2));
        }
        pSample->m_ppBuffers[nChannel]->Lock(nOffset, nChunk, &pPart1, &nPart1, &pPart2, &nPart2, 0);
    }
    if (pPart1 != NULL)
    {
        if (!bJustEnded && (pSample->m_nFlags & SOUNDFLAG_ENDED))
        {
            memset(pPart1, 0, nPart1);
            if (pPart2 != NULL)
                memset(pPart2, 0, nPart2);
            if (pSample->m_nStreamPosition < pSample->m_nStreamChunkSize)
                pSample->m_nStreamPosition += pSample->m_nStreamChunkSize;
            if (pSample->m_nStreamBufferSize - pSample->m_nStreamPosition < pSample->m_nStreamChunkSize)
                pSample->m_nStreamPosition += pSample->m_nStreamChunkSize;
        }
        else
        {
            pSample->m_nStreamPosition += nChunk;
            if (pSample->m_nStreamPosition >= pSample->m_nStreamBufferSize)
                pSample->m_nStreamPosition -= pSample->m_nStreamBufferSize;
            if ((pSample->m_nFlags & SOUNDFLAG_ENDED) && nPlay > pSample->m_nStreamPosition)
                pSample->m_nFlags |= SOUNDFLAG_WRAPPED;
            memcpy(pPart1, pSample->m_pStreamBuffer, nPart1);
            if (pPart2 != NULL)
                memcpy(pPart2, pSample->m_pStreamBuffer + nPart1, nPart2);
        }






































        CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->Unlock(pPart1, nPart1, pPart2, nPart2));
        if (nFlags & SOUNDFLAG_STEREO_PAIR)
        {
            hResult = pSample->m_ppBuffers[1]->Lock(nOffset, nChunk, &pPart1, &nPart1, &pPart2, &nPart2, 0);
            if (hResult != DS_OK)








                DSoundError(hResult, __FILE__, __LINE__);
            if (hResult == DSERR_BUFFERLOST)
            {
                pSample->m_ppBuffers[1]->Restore();
                void* pLost1 = NULL;
                void* pLost2 = NULL;
                DWORD nLost1 = 0;
                DWORD nLost2 = 0;
                if (SUCCEEDED(pSample->m_ppBuffers[nChannel]->Lock(0, 0, &pLost1, &nLost1, &pLost2, &nLost2, DSBLOCK_ENTIREBUFFER)))
                {
                    memset(pLost1, 0, nLost1);
                    if (pLost2 != NULL)
                        memset(pLost2, 0, nLost2);











                    CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->Unlock(pLost1, nLost1, pLost2, nLost2));
                }
                pSample->m_ppBuffers[1]->Lock(nOffset, nChunk, &pPart1, &nPart1, &pPart2, &nPart2, 0);
            }
            if (pPart1 != NULL)
            {
                if (!bJustEnded && (pSample->m_nFlags & SOUNDFLAG_ENDED))
                {
                    memset(pPart1, 0, nPart1);
                    if (pPart2 != NULL)
                        memset(pPart2, 0, nPart2);
                }
                else
                {
                    memcpy(pPart1, pSample->m_pStreamBuffer, nPart1);
                    if (pPart2 != NULL)
                        memcpy(pPart2, pSample->m_pStreamBuffer + nPart1, nPart2);
                }
























                CHECK_DSOUND(pSample->m_ppBuffers[1]->Unlock(pPart1, nPart1, pPart2, nPart2));
            }
        }
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00675460
void UpdateSample(unsigned long nSound)
{
    int nIndex = 0;
    int nFlags = 0;
    int nChannel = 0;
    DWORD nPlay = 0;
    DWORD nWrite = 0;
    if (g_bNoSound == TRUE || nSound == SOUND_INVALID)
        return;
    HSample* pSample = GetStreamingOrStaticHSample(nSound, &nIndex, &nFlags, &nChannel);
    if (pSample == NULL || nChannel == CHANNEL_ALL || (nFlags & SOUNDFLAG_STREAM) || pSample->m_ppBuffers == NULL || pSample->m_pStreamBuffer == NULL)
        return;
    CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->GetCurrentPosition(&nPlay, &nWrite));
    if (nPlay == nWrite)
    {
        nWrite += WRITE_CURSOR_LEAD;
        if (nWrite > pSample->m_nStreamBufferSize)
            nWrite -= pSample->m_nStreamBufferSize;
    }
    DWORD nOffset = pSample->m_nStreamPosition;
    DWORD nChunk = pSample->m_nStreamChunkSize;
    memset(pSample->m_pStreamBuffer, 0, nChunk);
    if (pSample->m_hWaveFile == NULL)
    {
        DWORD nRead = 0;
        int nBitStream = 0;
        int nCount;
        do
        {
            if (nRead >= nChunk)
                break;
            nCount = ov_read(&pSample->m_cOggFile, (char*)pSample->m_pStreamBuffer + nRead, nChunk - nRead, 0, 2, 1, &nBitStream);
            nRead += nCount;
        } while (nCount != 0);
        if (nRead == 0)
        {
            delete pSample->m_pStreamBuffer;
            pSample->m_pStreamBuffer = NULL;
            if (pSample->m_cOggSource.m_hFile != NULL)
            {
                ov_clear(&pSample->m_cOggFile);
                CloseHandle(pSample->m_cOggSource.m_hFile);
                pSample->m_cOggSource.m_hFile = NULL;
            }
            if (pSample->m_hWaveFile != NULL)
                mmioClose(pSample->m_hWaveFile, 0);
        }
    }
    else
    {
        if (mmioRead(pSample->m_hWaveFile, (HPSTR)pSample->m_pStreamBuffer, nChunk) == 0)
        {
            delete pSample->m_pStreamBuffer;
            pSample->m_pStreamBuffer = NULL;
            if (pSample->m_cOggSource.m_hFile != NULL)
            {
                ov_clear(&pSample->m_cOggFile);
                CloseHandle(pSample->m_cOggSource.m_hFile);
                pSample->m_cOggSource.m_hFile = NULL;
            }
            if (pSample->m_hWaveFile != NULL)
                mmioClose(pSample->m_hWaveFile, 0);
        }
    }
    if (pSample->m_pStreamBuffer == NULL)
        return;

    void* pPart1;
    void* pPart2;
    DWORD nPart1;
    DWORD nPart2;
    HRESULT hResult = pSample->m_ppBuffers[nChannel]->Lock(nOffset, nChunk, &pPart1, &nPart1, &pPart2, &nPart2, 0);
    if (hResult != DS_OK)













































































































        DSoundError(hResult, __FILE__, __LINE__);
    if (hResult == DSERR_BUFFERLOST)
    {
        pSample->m_ppBuffers[nChannel]->Restore();
        void* pLost1 = NULL;
        void* pLost2 = NULL;
        DWORD nLost1 = 0;
        DWORD nLost2 = 0;
        if (SUCCEEDED(pSample->m_ppBuffers[nChannel]->Lock(0, 0, &pLost1, &nLost1, &pLost2, &nLost2, DSBLOCK_ENTIREBUFFER)))
        {
            memset(pLost1, 0, nLost1);
            if (pLost2 != NULL)
                memset(pLost2, 0, nLost2);











            CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->Unlock(pLost1, nLost1, pLost2, nLost2));
        }
        pSample->m_ppBuffers[nChannel]->Lock(nOffset, nChunk, &pPart1, &nPart1, &pPart2, &nPart2, 0);
    }
    if (pPart1 != NULL)
    {
        pSample->m_nStreamPosition += nChunk;
        if (pSample->m_nStreamPosition >= pSample->m_nStreamBufferSize)
            pSample->m_nStreamPosition -= pSample->m_nStreamBufferSize;
        if ((pSample->m_nFlags & SOUNDFLAG_ENDED) && nPlay > pSample->m_nStreamPosition)
            pSample->m_nFlags |= SOUNDFLAG_WRAPPED;
        memcpy(pPart1, pSample->m_pStreamBuffer, nPart1);
        if (pPart2 != NULL)
            memcpy(pPart2, pSample->m_pStreamBuffer + nPart1, nPart2);





























        CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->Unlock(pPart1, nPart1, pPart2, nPart2));
        if ((nFlags & SOUNDFLAG_STEREO_PAIR) && pSample->m_nNumBuffers > 1)
        {
            hResult = pSample->m_ppBuffers[1]->Lock(nOffset, nChunk, &pPart1, &nPart1, &pPart2, &nPart2, 0);
            if (hResult != DS_OK)







                DSoundError(hResult, __FILE__, __LINE__);
            if (hResult == DSERR_BUFFERLOST)
            {
                pSample->m_ppBuffers[1]->Restore();
                void* pLost1 = NULL;
                void* pLost2 = NULL;
                DWORD nLost1 = 0;
                DWORD nLost2 = 0;
                if (SUCCEEDED(pSample->m_ppBuffers[nChannel]->Lock(0, 0, &pLost1, &nLost1, &pLost2, &nLost2, DSBLOCK_ENTIREBUFFER)))
                {
                    memset(pLost1, 0, nLost1);
                    if (pLost2 != NULL)
                        memset(pLost2, 0, nLost2);











                    CHECK_DSOUND(pSample->m_ppBuffers[nChannel]->Unlock(pLost1, nLost1, pLost2, nLost2));
                }
                pSample->m_ppBuffers[1]->Lock(nOffset, nChunk, &pPart1, &nPart1, &pPart2, &nPart2, 0);
            }
            if (pPart1 != NULL)
            {
                memcpy(pPart1, pSample->m_pStreamBuffer, nPart1);
                if (pPart2 != NULL)
                    memcpy(pPart2, pSample->m_pStreamBuffer + nPart1, nPart2);



















                CHECK_DSOUND(pSample->m_ppBuffers[1]->Unlock(pPart1, nPart1, pPart2, nPart2));
            }
        }
    }
}

// PC 0x00675EE0
void SOUNDAPI_UpdateAllStreams()
{
    DWORD nStatus;
    if (g_bNoSound == TRUE || s_pDirectSound == NULL)
        return;
    EnterCriticalSection(&s_cCriticalSection);
    for (int i = 0; i < MAX_SOUNDS; i++)
    {
        HStream* pSample = &s_aStreams[i];
        if (pSample->m_nNumBuffers != 0 && pSample->m_ppBuffers != NULL)
        {
            for (int j = 0; j < pSample->m_nNumBuffers; j++)
            {
                if ((pSample->m_nFlags & SOUNDFLAG_STEREO_PAIR) == 0 || j == 0)
                {
                    if (pSample->m_ppBuffers[j] != NULL)
                    {
                        pSample->m_ppBuffers[j]->GetStatus(&nStatus);
                        int nFlags = SOUNDFLAG_STREAM;
                        if (pSample->m_nFlags & SOUNDFLAG_DUPLICATE)
                            nFlags |= SOUNDFLAG_DUPLICATE;
                        if (pSample->m_nFlags & SOUNDFLAG_STEREO_PAIR)
                            nFlags |= SOUNDFLAG_STEREO_PAIR;
                        UpdateStream(MAKE_SOUND(i, nFlags, j));
                    }
                }
            }
        }
    }
    LeaveCriticalSection(&s_cCriticalSection);
}

// PC 0x00675FC0
void SOUNDAPI_UpdateAllSamples()
{
    DWORD nStatus;
    if (g_bNoSound == TRUE || s_pDirectSound == NULL)
        return;
    int j;
    int i;
    EnterCriticalSection(&s_cCriticalSection);
    for (i = 0; i < MAX_SOUNDS; i++)
    {
        HSample* pSample = &s_aSamples[i];
        if (pSample->m_nNumBuffers != 0 && pSample->m_ppBuffers != NULL && pSample->m_pStreamBuffer != NULL)
        {
            for (j = 0; j < pSample->m_nNumBuffers; j++)
            {
                if ((pSample->m_nFlags & SOUNDFLAG_STEREO_PAIR) == 0 || j == 0)
                {
                    if (pSample->m_ppBuffers[j] != NULL)
                    {
                        pSample->m_ppBuffers[j]->GetStatus(&nStatus);
                        UpdateSample(MAKE_SOUND(i, SOUNDFLAG_STATIC, j));
                    }
                }
            }
        }
    }
    for (i = 0; i < MAX_SOUNDS; i++)
    {
        HSample* pSample = &s_aDuplicates[i];
        if (pSample->m_nNumBuffers != 0 && pSample->m_ppBuffers != NULL && pSample->m_pStreamBuffer != NULL)
        {
            for (j = 0; j < pSample->m_nNumBuffers; j++)
            {
                if ((pSample->m_nFlags & SOUNDFLAG_STEREO_PAIR) == 0 || j == 0)
                {
                    if (pSample->m_ppBuffers[j] != NULL)
                    {
                        pSample->m_ppBuffers[j]->GetStatus(&nStatus);
                        int nFlags = SOUNDFLAG_DUPLICATE;
                        if (pSample->m_nFlags & SOUNDFLAG_STEREO_PAIR)
                            nFlags |= SOUNDFLAG_STEREO_PAIR;
                        UpdateSample(MAKE_SOUND(i, nFlags, j));
                    }
                }
            }
        }
    }
    LeaveCriticalSection(&s_cCriticalSection);
}

// Nothing is deferred on this platform
void SOUNDAPI_CommitDeferred3D()
{
}

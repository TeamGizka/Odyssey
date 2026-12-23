#ifndef __EXOSOUNDINTERNAL_H__
#define __EXOSOUNDINTERNAL_H__

#include "exobase.h"
#include "math3d.h"
#ifdef _XBOX
#include <xtl.h>
#include <dsound.h>
#else
#include "mss.h"
#endif
#include <stdio.h>
#include "exoresman.h"

#define CEXOSOUND_PLAYINGLIST 1
#define CEXOSOUND_DELAYEDONESHOTLIST 3

class CExoLinkedListInternal;
class CExoLinkedListNode;
class CExoSoundSourceInternal;
class CExoStreamingSoundSourceInternal;
class CExoStreamingSoundSource;

struct _EAXLISTENERPROPERTIES;


class CAllowedSoundProvider
{
public:
    int m_nProvider;
    float m_f2D3DBias;
    BOOL m_bHardware;
    int m_nEAX;
};
class CResRef;
class Vector;




#define EXOSOUND_RECENT_SOUND_DISTANCE 0.5f


class CPriorityGroup
{
public:

    static const int MUSIC_GROUP = 2;

    CPriorityGroup();

    // PC 0x004015A0 GOG 0x004015A0
    ~CPriorityGroup() {}



    unsigned char GetMaxPlaying();
    unsigned char GetPlaying();
    void SetVolumeDistances(float fMin, float fMax)
    {
        m_fMaxVolumeDist = fMax;
        m_fMinVolumeDist = fMin;
    }

    BOOL m_bInterrupt;
    unsigned char m_nMaxPlaying;
    unsigned char m_nPlaying;
    unsigned char m_nPriority;
    unsigned char m_nVolume;
    float m_fMinVolumeDist;
    float m_fMaxVolumeDist;
    float m_fPlaybackVariance;
    unsigned short m_nFadeTime;
};

#ifdef _XBOX


class C2DVoice
{
public:
    C2DVoice() : m_pSource(NULL), m_pBuffer(0), m_bReleasing(FALSE), m_bSourceGone(FALSE) {}

    CExoSoundSourceInternal* m_pSource;
    LPDIRECTSOUNDBUFFER m_pBuffer;


    BOOL m_bReleasing;

    BOOL m_bSourceGone;
};

class C3DVoice
{
public:
    C3DVoice() : m_pSource(NULL), m_pBuffer(0), m_bReleasing(FALSE), m_bSourceGone(FALSE) {}

    CExoSoundSourceInternal* m_pSource;
    LPDIRECTSOUNDBUFFER m_pBuffer;
    BOOL m_bReleasing;
    BOOL m_bSourceGone;
};

class CExoXboxStream;
class CExoXboxStreamManager;


#define EXOSOUND_MIN_VOLUME (-6400)

#define EXOSOUND_RESTYPE_WMA 11

#define EXOSOUND_MIN_FADE_TIME 100




long ExoSoundVolumeToMillibels(unsigned char nVolume, long nMinVolume);
unsigned char ExoSoundMillibelsToVolume(long nMillibels, long nMinVolume);

#define EXOSOUND_MAX_VOLUME 127

inline unsigned char ExoSoundClampVolume(int nVolume)
{
    if (nVolume > EXOSOUND_MAX_VOLUME)
    {
        return EXOSOUND_MAX_VOLUME;
    }
    return nVolume;
}



inline void ExoSoundCopyWaveFormat(XBOXADPCMWAVEFORMAT* pFormat, const WAVEFORMATEX* pFileFormat)
{
    pFormat->wfx.cbSize = pFileFormat->cbSize;
    pFormat->wfx.nAvgBytesPerSec = pFileFormat->nAvgBytesPerSec;
    pFormat->wfx.nBlockAlign = pFileFormat->nBlockAlign;
    pFormat->wfx.nChannels = pFileFormat->nChannels;
    pFormat->wfx.nSamplesPerSec = pFileFormat->nSamplesPerSec;
    pFormat->wfx.wBitsPerSample = pFileFormat->wBitsPerSample;
    pFormat->wfx.wFormatTag = pFileFormat->wFormatTag;
    pFormat->wSamplesPerBlock = pFileFormat->wFormatTag == WAVE_FORMAT_XBOX_ADPCM ? 64 : 0;
}
#else
class C2DVoice
{
public:
    C2DVoice() : m_pSource(NULL), m_hSample(0), m_bLocked(FALSE), m_nState(0) {}

    CExoSoundSourceInternal* m_pSource;
    HSAMPLE m_hSample;


    BOOL m_bLocked;

    int m_nState;
};

class C3DVoice
{
public:
    C3DVoice() : m_pSource(NULL), m_hSample(0), m_bLocked(FALSE), m_nState(0) {}

    CExoSoundSourceInternal* m_pSource;
    H3DSAMPLE m_hSample;


    BOOL m_bLocked;

    int m_nState;
};
#endif

class CExoSoundInternal
{
public:

#ifdef _XBOX

    static const DSI3DL2LISTENER CEXOSOUND_PRESETS[24];
#else
    static const _EAXLISTENERPROPERTIES CEXOSOUND_PRESETS[24];
#endif


    static const unsigned long RECENT_SOUND_TIME = 175;


    static const int MAX_VOICES = 64;
    static const int MIN_3D_VOICES = 16;
    static const int MIN_2D_VOICES = 24;



    enum OcclusionList
    {
        OCCLUSION_LIST_PLAYING = 1,
        OCCLUSION_LIST_STREAMING = 2
    };

    static const unsigned long OCCLUSION_TIME_BUDGET = 3;

#ifdef _XBOX


    BOOL m_bEnvironmentEffects;
    BOOL m_bInitialized;
    BOOL m_bMuted;
    unsigned char m_nCurrentEnvironment;
    float m_fVolumeScale;
    float m_fVolumeScaleStart;
    float m_fVolumeScaleTarget;
    int m_nDesiredEnvironment;
    float m_fDesiredAmbientScale;
    unsigned char m_n2DVoices;
    unsigned char m_n3DVoices;
    unsigned char m_nNumPriorityGroups;
    C2DVoice* m_p2DVoices;
    C3DVoice* m_p3DVoices;
    CExoLinkedList<CExoSoundSourceInternal> m_lstDelayedOneShotList;
    CExoLinkedList<CExoSoundSourceInternal> m_lstNonPlayingLooping;
    CExoLinkedList<CExoStreamingSoundSourceInternal>
        m_lstNonPlayingStreamingLooping;
    CExoLinkedList<CExoSoundSourceInternal> m_lstPlayingList;
    CExoLinkedList<CExoStreamingSoundSourceInternal> m_lstStreamingList;
    CExoLinkedList<CExoSoundSourceInternal> m_lstPendingDeletion;

    CExoLinkedList<C2DVoice> m_lstReleasing2DVoices;
    CExoLinkedList<C3DVoice> m_lstReleasing3DVoices;
    CPriorityGroup* m_pPriorityGroups;
    unsigned long m_nMuteStartTime;
    int m_nMuteFadeTime;
    int m_nNextSourceId;
    int m_nUnMuteFadeTime;
    float m_f2D3DBias;
    float m_fDialogVolume;
    float m_fReverbLevel;
    float m_fTempMusicVolume;
    float m_fTempSoundEffectVolume;
    float m_fTempDialogVolume;
    float m_fMusicVolume;
    float m_fSoundEffectVolume;
    Vector m_vListenerOrientation;
    Vector m_vListenerUp;
    Vector m_vListenerPosition;
    CExoLinkedListNode* m_pOcclusionPosition;
    int m_nOcclusionList;
    unsigned long m_nOcclusionIdleFrames;
    unsigned long m_nMaxOcclusionIdleFrames;
    unsigned long m_nMaxOcclusionTime;
    unsigned long m_nMaxObstructionQueries;
    unsigned long m_nMaxCachedObstructionFrameTime;
    unsigned long m_nOcclusionTimeBudget;
    unsigned long m_nOcclusionTime;
    unsigned long m_nObstructionQueries;
    int m_bDisplayOcclusionInfo;

    unsigned char m_aXboxUnmappedD4[0x200];

    CExoXboxStreamManager* m_pStreamManager;
    unsigned char m_aXboxUnmapped2D8[0x208];
    LPDIRECTSOUND m_pDirectSound;
    unsigned char m_aXboxUnmapped4E4[0xC];
    unsigned long m_nLastRenderTime;
    int m_anSoundMode[10];
    int m_nSoundMode;
#else
    BOOL m_bStreamingEnvironmentEffects;
    BOOL m_bNonStreamingEnvironmentEffects;
    BOOL m_bInitialized;
    BOOL m_bMuted;

    unsigned char m_nCurrentEnvironment;
    float m_fVolumeScale;
    float m_fVolumeScaleStart;
    float m_fVolumeScaleTarget;
    int m_nDesiredEnvironment;
    float m_fDesiredAmbientScale;
    unsigned char m_n2DVoices;
    unsigned char m_n3DVoices;

    unsigned char m_nNumPriorityGroups;
    C2DVoice* m_p2DVoices;
    C3DVoice* m_p3DVoices;
    CExoLinkedList<CExoSoundSourceInternal> m_lstDelayedOneShotList;
    CExoLinkedList<CExoSoundSourceInternal> m_lstNonPlayingLooping;
    CExoLinkedList<CExoStreamingSoundSourceInternal>
        m_lstNonPlayingStreamingLooping;
    CExoLinkedList<CExoSoundSourceInternal> m_lstPlayingList;
    CExoLinkedList<CExoStreamingSoundSourceInternal> m_lstStreamingList;

    CExoLinkedList<CExoSoundSourceInternal> m_lstPendingDeletion;
    CPriorityGroup* m_pPriorityGroups;
    unsigned long m_nMuteStartTime;
    int m_nMuteFadeTime;
    int m_nNextSourceId;
    int m_nUnMuteFadeTime;
    float m_f2D3DBias;
    float m_fDialogVolume;
    float m_fReverbLevel;
    float m_fTempMusicVolume;
    float m_fTempSoundEffectVolume;
    float m_fTempDialogVolume;
    float m_fMusicVolume;
    float m_fSoundEffectVolume;
    Vector m_vListenerOrientation;
    Vector m_vListenerUp;
    Vector m_vListenerPosition;
    CExoLinkedListNode* m_pOcclusionPosition;
    int m_nOcclusionList;

    unsigned long m_nOcclusionIdleFrames;
    unsigned long m_nMaxOcclusionIdleFrames;
    unsigned long m_nMaxOcclusionTime;
    unsigned long m_nMaxObstructionQueries;
    unsigned long m_nMaxCachedObstructionFrameTime;
    unsigned long m_nOcclusionTimeBudget;
    unsigned long m_nOcclusionTime;
    unsigned long m_nObstructionQueries;

    int m_bDisplayOcclusionInfo;

    CExoString m_s3DProviderName;
    CExoStringList m_lst3DProviderNames;

    CExoArrayList<HPROVIDER> m_a3DProviders;
    HPROVIDER m_h3DProvider;

    BOOL m_bHardware;
    int m_nEAX;
    int m_nBestEAXAvailable;

    CExoArrayList<CAllowedSoundProvider*> m_aProviderConfigurations;

    unsigned long m_nLastRenderTime;
    int m_anSoundMode[10];
    int m_nSoundMode;
    BOOL m_bPaused;


    CExoStreamingSoundSource* m_p3DOneShotStream;
#endif
    void SetListenerOrientation(Vector const&, Vector const&);
    Vector GetListenerOrientation();
    void SetListenerPosition(const Vector&);


    int GetDesiredEnvironment();



    float GetDesiredAmbientScale();


    void SetRollOffFactor(float fFactor);
    unsigned char GetNumber2DVoices();
    unsigned char GetNumber3DVoices();
    void Set2D3DBias(float fBias);
    float Get2D3DBias();
    Vector GetListenerPosition();
    void EnableStreamingEnvironmentEffects(BOOL bEnabled);
    void EnableNonStreamingEnvironmentEffects(BOOL bEnabled);
    int GetEAX();
    int GetBestEAXAvailable();
    void SetDesiredEnvironment(int nEnvironment);
    void SetDesiredAmbientScale(float fScale);
    int GetSoundMode();
    BOOL GetLostFocusPaused();
    unsigned char GetNumPriorityGroups() { return m_nNumPriorityGroups; }
    CPriorityGroup* GetPriorityGroup(unsigned char nGroup);
    float GetMusicVolume(BOOL bTemporary);
    float GetSoundEffectVolume(BOOL bTemporary);
    float GetDialogVolume(BOOL bTemporary);


    void SetEnvironment(unsigned char);
    void SetMusicVolume(float, BOOL, BOOL);
    void SetSoundEffectVolume(float, BOOL);
    void SetDialogVolume(float, BOOL);
    void MuteSound();
    void UnMuteSound();
    BOOL GetMutable(CExoSoundSourceInternal*);
    void Test2D3DBias();
#ifdef _XBOX
    BOOL GetMutable(CExoXboxStream*);
#else
    BOOL GetMutable(CExoStreamingSoundSourceInternal*);
#endif
    int GetSliderType(CExoSoundSourceInternal*);
#ifdef _XBOX
    int GetSliderType(CExoXboxStream*);
#else
    int GetSliderType(CExoStreamingSoundSourceInternal*);
#endif
    float GetSliderVolume(int, BOOL);
    BOOL GetPauseable(CExoSoundSourceInternal*);
    BOOL GetPauseable(CExoStreamingSoundSourceInternal*);
    void ShutDown();
    BOOL GetClosestRecentSound(Vector const&, Vector&, unsigned long&, float&);
    void PlaySourceOn3DVoice(CExoSoundSourceInternal*, C3DVoice*);
    void PlaySourceOn2DVoice(CExoSoundSourceInternal*, C2DVoice*);
    int PlayOneShotSound(CResRef const&, unsigned char, unsigned long,
                         unsigned char, float, float);
    int Play3DOneShotSound(CResRef const&, Vector, unsigned char, unsigned long,
                           unsigned char, float, float);
    CExoLinkedListNode* RemoveFromPlayingList(CExoSoundSourceInternal*);
    CExoLinkedListNode* RemoveFromNonPlayingLoopingList(
        CExoSoundSourceInternal*);
    CExoLinkedListNode* RemoveFromNonPlayingStreamingLoopingList(
        CExoStreamingSoundSourceInternal*);
    CExoLinkedListNode* RemoveFromDelayedOneShotList(CExoSoundSourceInternal*);
    CExoLinkedListNode* RemoveFromStreamingList(
        CExoStreamingSoundSourceInternal*);
    void AddToPlayingList(CExoSoundSourceInternal*);
    CExoLinkedListNode* AddToNonPlayingLoopingList(CExoSoundSourceInternal*);
    CExoLinkedListNode* AddToNonPlayingStreamingLoopingList(
        CExoStreamingSoundSourceInternal*);
    CExoLinkedListNode* AddToDelayedOneShotList(CExoSoundSourceInternal*);
    void LoadPriorityGroups();
    void InterruptPlayingSound(unsigned char);
    void InterruptPlayingStream(unsigned char);
    void ApplyNewVolume(BOOL);
    void StopAllOneShots();
#ifdef _XBOX
    int PauseAllSounds();
#else
    int PauseAllSounds(BOOL);
#endif
    int ResumeAllSounds();
    BOOL RemoveAllSounds();
    void PauseAllButStreamingMusicForMovie();
    void ResumeAllStreamingMusicForMovie();
#ifdef _XBOX
    void AddToStreamingList(CExoStreamingSoundSourceInternal*);
#else
    int AddToStreamingList(CExoStreamingSoundSourceInternal*);
#endif
    void SetSoundMode(int nMode, BOOL bMovie = FALSE);
    CExoSoundInternal();

    void OcclusionRender(unsigned long);
    C3DVoice* GetFree3DVoice(unsigned char);
    C2DVoice* GetFree2DVoice(unsigned char);
    ~CExoSoundInternal();
    void Render();

    void LoadProviderPreferences();
    void Enumerate3DProviders();
#ifdef _XBOX


    BOOL Initialize(const CExoString& s3DProvider, unsigned char n2DVoices, unsigned char n3DVoices);

    HRESULT LoadEffectsImage(const char* pszFileName);
    DWORD ParseWaveData(void* pWaveFile, XBOXADPCMWAVEFORMAT* pFormat, void** ppData);
    void DeleteStoppedStreams();
    void DetachReleasingVoices(CExoSoundSourceInternal*);
    int IsReleasing2DVoice(C2DVoice* pVoice);
    void AddReleasing2DVoice(C2DVoice* pVoice);
    void ForceRelease2DVoice(C2DVoice* pVoice);
    int IsReleasing3DVoice(C3DVoice* pVoice);
    void AddReleasing3DVoice(C3DVoice* pVoice);
    void ForceRelease3DVoice(C3DVoice* pVoice);


#endif
    void SetEnvironmentEffectLevel(float fLevel);
#ifdef _XBOX
    void SetSpeakerType(char nSpeakerType);
    void EnableEnvironmentEffects(BOOL bEnabled);
    LPDIRECTSOUND GetDirectSound();
#else
    BOOL Initialize(unsigned char, unsigned char, int, BOOL);
    int GetLatency();
    int GetCPUUsage();
    int GetNumber2DSamplesPlaying();
    int GetNumber3DSamplesPlaying();
    void SetSpeakerType(char nSpeakerType);
    char GetSpeakerType();
#endif
};




class CExoLinkedListNode;

class CExoSoundSourceInternal : public CResHelper<CResWave, RESTYPE_WAV>
{
public:


    enum SourceListType
    {
        LIST_NONE = 0,
        LIST_NONPLAYING_LOOPING = 2
    };

    virtual ~CExoSoundSourceInternal();
    BOOL IsPaused();
    BOOL Demand();
    BOOL Release();
    void DoObstructionWork();
    CExoSoundSourceInternal(CExoSoundInternal*);
    BOOL GetWithinRangeOfListener();
    BOOL IsPlaying();
    void SetLooping(BOOL);
    BOOL IsScalable();
    void Pause();
    void Resume();
    void ShutDownSource(bool bForce = false);
    void Stop();
    void SetPosition(Vector const&);
    void Set3D(BOOL);
    void SetOneShotDelay(unsigned long);
    void StoreRestartSoundPosition();
    void CalculatePitchVarianceFrequency();
    void CalculateFixedVarianceFrequency();

    unsigned int Play(BOOL, BOOL);
    void SetVolume(unsigned char, BOOL, float);
    BOOL SetFixedVariance(float);
    void SetPitchVariance(float);
    void SetPriorityGroup(unsigned char);




    BOOL GetPlayWhenFree();

    BOOL GetLooping();
    void SetDistance(float fMaxDistance, float fMinDistance);
    unsigned long GetOneShotDelay();
    unsigned long GetDelayStart();
    unsigned char GetVolume();
    // PC 0x007846A0 GOG 0x00784450
    BOOL GetRetryPlay() { return m_bRetryPlay; }



    BOOL m_b3D;
#ifdef _XBOX
    BOOL m_bStreaming;
#else
    BOOL m_bStreaming;
#endif
    BOOL m_bLooping;
    BOOL m_bPlayWhenFree;
    BOOL m_bRetryPlay;
    BOOL m_bDemanded;
    unsigned char m_nListType;

    unsigned char m_nPriorityGroup;
    C2DVoice* m_p2DVoice;
    C3DVoice* m_p3DVoice;
#ifdef _XBOX
    C2DVoice* m_pReleasing2DVoice;
    C3DVoice* m_pReleasing3DVoice;
#else
    int m_n2DVoiceIndex;
    int m_n3DVoiceIndex;
#endif
    CExoLinkedListNode* m_pListNode;
    CExoSoundInternal* m_pSoundInternal;
    unsigned long m_nSampleRate;
    unsigned long m_nDataSize;
    unsigned long m_nFixedRate;
    unsigned long m_nPitchRate;
    int m_nDuration;
    unsigned long m_nOneShotDelay;
    int m_nSourceId;
    unsigned long m_nOneShotDelayStart;
    float m_fFixedVariance;

    float m_fMinVolumeDist;
    float m_fMaxVolumeDist;
    float m_fPitchVariance;
    Vector m_vPosition;
#ifdef _XBOX
    unsigned char m_nGroupVolume;


    void* m_pData;
    DWORD m_nRestartPosition;
    int m_nVolume;
    XBOXADPCMWAVEFORMAT m_wfxFormat;
    Vector m_vObstructionListenerPosition;
    unsigned long m_nObstructionTime;
    float m_fObstruction;
#else
    unsigned char m_nGroupVolume;
    unsigned char m_nVolume;
    int m_nRestartPosition;


    Vector m_vObstructionListenerPosition;
    unsigned long m_nObstructionTime;


    float m_fObstruction;
#endif
};


#ifdef _XBOX
class CExoSoundInternal;








struct CExoXboxStreamPacket
{
    DWORD m_nStatus;
    DWORD m_nCompletedSize;
    DWORD m_nState;
    DWORD m_nLastPacket;
};

class CExoXboxStream
{
public:
    enum { NUM_PACKETS = 3 };
    enum
    {
        PACKET_FREE = 0xADEADCAB,
        PACKET_READ = 0xDEADDEAD
    };
    enum { STREAM_MAGIC = 0xBAADD00D };
    enum { WMA_LOOKAHEAD_SIZE = 0x10000 };

    CExoXboxStream(CExoSoundInternal* pSoundInternal);
    ~CExoXboxStream();

    int OpenWaveFile(XBOXADPCMWAVEFORMAT* pFormat, BOOL bCached);
    int OpenWMAFile(XBOXADPCMWAVEFORMAT* pFormat);
    DWORD GetPacketSize(XBOXADPCMWAVEFORMAT* pFormat, BOOL bWMA);
    BOOL GetPendingPackets(DWORD* pnPending);
    HRESULT ReadPacket(DWORD nPacket);
    HRESULT SubmitPacket(DWORD nPacket);
    void SetLooping(BOOL bLooping);
    void Set3D(BOOL b3D);
    BOOL CreateStream(XBOXADPCMWAVEFORMAT* pFormat, BOOL bWMA);
    HRESULT Process();
    BOOL IsPlaying();
    BOOL IsActive();
    void Stop(BOOL bKeepPlaying);
    void FadeAndStop(unsigned long nFadeTime);
    void Pause();
    void Resume();
    void SetPosition(const Vector& vPosition);
    void SetObstruction(float fObstruction);
    void CalculatePitchVarianceFrequency();
    void SetVolume(unsigned char nVolume, BOOL bFade, float fScale, BOOL bDirect);
    void SetPriorityGroup(unsigned char nPriorityGroup);
    BOOL SetFixedVariance(float fVariance);
    void SetPitchVariance(float fVariance);
    int Play(const CExoString& sFileName, unsigned short nResourceType, BOOL bVoice, BOOL bMusic, BOOL bCached,
             BOOL bPaused);

    static DWORD s_nFreePackets;

    BOOL m_bPlaying;
    BOOL m_bPlayFailed;
    DWORD m_nMagic;
    BOOL m_bStopped;
    unsigned char m_nPriorityVolume;
    int m_nStartTime;
    BOOL m_bStarting;
    BOOL m_bLooping;
    unsigned char m_nSliderType;
    unsigned char m_nPriorityGroup;
    CResRef m_resRef;
    BOOL m_bPlayRequested;
    CExoSoundInternal* m_pSoundInternal;
    CExoString m_sFileName;
    unsigned long m_nFadeDuration;
    int m_nSourceId;
    unsigned long m_nFadeStartTime;
    unsigned char m_aUnmapped50[0xC];
    int m_nPausePosition;
    BOOL m_bReverbChanged;
    BOOL m_bReverbEnabled;
    BOOL m_b3D;
    BOOL m_bPaused;
    BOOL m_bEndOfFile;
    BOOL m_bFinished;
    CExoXboxStreamPacket m_aPackets[NUM_PACKETS];
    DWORD m_nBlockAlign;
    DWORD m_nFileLength;
    DWORD m_nFilePosition;
    DWORD m_nPacketSize;
    DWORD m_nPacketsRead;
    DWORD m_nPacketsSubmitted;
    HANDLE m_hFile;
    LPDIRECTSOUNDSTREAM m_pStream;
    int m_nVolume;
    void* m_pBuffer;
    unsigned short m_nResourceType;
    Vector m_vPosition;
    XFileMediaObject* m_pFileObject;
    float m_fMaxVolumeDist;
    float m_fMinVolumeDist;
    BOOL m_bDeleted;
    DWORD m_nSampleRate;
    DWORD m_nFixedRate;
    DWORD m_nPitchRate;
    float m_fFixedVariance;
    float m_fPitchVariance;
    BOOL m_bHasStartedStreaming;
};


class CExoXboxStreamCommand
{
public:
    enum
    {
        COMMAND_NONE = 0,
        COMMAND_STOP_ALL = 1,
        COMMAND_PLAY = 10,
        COMMAND_DELETE = 11,
        COMMAND_SET_LOOPING = 12,
        COMMAND_SET_3D = 13,
        COMMAND_SET_VOLUME = 14,
        COMMAND_STOP = 15,
        COMMAND_PAUSE = 16,
        COMMAND_RESUME = 17,
        COMMAND_SET_POSITION = 18,
        COMMAND_FADE_AND_STOP = 19,
        COMMAND_SET_OBSTRUCTION = 20,
        COMMAND_SET_PRIORITY_GROUP = 21,
        COMMAND_SET_PITCH_VARIANCE = 22,
        COMMAND_SET_FIXED_VARIANCE = 23
    };

    CExoXboxStreamCommand();

    ~CExoXboxStreamCommand();

    int m_nCommand;
    CExoXboxStream* m_pStream;
    CExoString m_sFileName;
    float m_fParam1;
    float m_fParam2;
    float m_fParam3;
    float m_fParam4;
};




class CExoXboxStreamManager
{
public:
    enum { QUEUE_SIZE = 1024 };

    enum { UPDATE_INTERVAL = 33 };
    enum { THREAD_STACK_SIZE = 0x10000 };

    CExoXboxStreamManager(CExoSoundInternal* pSoundInternal);
    ~CExoXboxStreamManager();

    BOOL QueueCommand(CExoXboxStreamCommand cCommand);
    BOOL GetNextCommand(CExoXboxStreamCommand& cCommand);
    BOOL QueueDeletedStream(CExoXboxStream* pStream);
    BOOL GetNextDeletedStream(CExoXboxStream** ppStream);
    void ShutDown();
    void RemoveStream(CExoXboxStream* pStream);
    void ProcessCommand(CExoXboxStreamCommand cCommand);
    void Update();
    void Initialize();

    BOOL m_bShuttingDown;
    CExoLinkedList<CExoXboxStream> m_lstStreams;
    CExoSoundInternal* m_pSoundInternal;
    HANDLE m_hEvent;
    HANDLE m_hThread;
    float m_fVolumeScale;
    float m_fLastVolumeScale;
    float m_fTargetVolumeScale;
    unsigned long m_nStartTime;
    CExoXboxStreamCommand m_aCommands[QUEUE_SIZE];
    CExoXboxStream* m_apDeletedStreams[QUEUE_SIZE];
    DWORD m_nCommandHead;
    DWORD m_nCommandTail;
    DWORD m_nDeletedHead;
    DWORD m_nDeletedTail;
};



class CExoStreamingSoundSourceInternal
{
public:
    CExoXboxStream* m_pStream;
    CResRef m_resRef;
    CExoString m_sFileName;
    CExoSoundInternal* m_pSoundInternal;
    int m_nSourceId;
    unsigned short m_nResourceType;
    BOOL m_bLooping;
    unsigned char m_nPriorityGroup;
    BOOL m_b3D;
    BOOL m_bReservedStream;
    int m_nVolume;
    Vector m_vPosition;
    float m_fMaxVolumeDist;
    float m_fMinVolumeDist;
    Vector m_vObstructionListenerPosition;
    unsigned long m_nObstructionTime;
    float m_fOcclusion;
    unsigned long m_nFadeDuration;
    BOOL m_bStreamingMusicForMovie;

    unsigned char GetPriorityGroup();
    BOOL Get3D();
    BOOL GetLooping();
    CResRef GetFilePlaying();
    void Set3D(BOOL b3D);
    void SetDistance(float fMaxVolumeDist, float fMinVolumeDist);
    void SetPosition(const Vector& vPosition);
    CResRef& GetResRef();
    int GetResourceType();
    unsigned long GetFadeDuration() { return m_nFadeDuration; }
    unsigned char GetVolume(); CExoSoundInternal* GetSoundInternal() { return m_pSoundInternal; }
    CExoStreamingSoundSourceInternal(CExoSoundInternal* pSoundInternal, BOOL bReservedStream);
    ~CExoStreamingSoundSourceInternal();
    BOOL GetPlayFailed();
    BOOL IsPlaying();
    BOOL GetHasStartedStreaming();
    BOOL IsDone();
    void SetLooping(BOOL);
    void Stop(BOOL bCloseStream = FALSE);
    void Pause();
    void FadeAndStop(unsigned long);
    BOOL GetWithinRangeOfListener();
    void DoObstructionWork();
    void SetVolume(unsigned char, BOOL, float);
    BOOL Play(CResRef const&, unsigned short, BOOL, BOOL, BOOL);
    void SetPriorityGroup(unsigned char);
    void Resume();
    void SetReverbEnabled(BOOL bEnabled);
    void SetPitchVariance(float fVariance);
    void SetFixedVariance(float fVariance);
};

#else
class CExoSoundInternal;

class CExoStreamingSoundSourceInternal
{
public:

    enum { LEGACY_WAVE_HEADER_SIZE = 470 };

    HSTREAM m_hStream;
    BOOL m_bReservedStream;
    BOOL m_bLooping;
    unsigned char m_nPriorityGroup;
    CResRef m_resRef;
    BOOL m_bPlaying;
    CExoSoundInternal* m_pSoundInternal;
    CExoString m_sFileName;
    unsigned long m_nFadeDuration;
    int m_nSourceId;
    unsigned long m_nFadeStartTime;
    FILE* m_pFile;
    int m_nFileSize;
    int m_nPausePosition;
    unsigned short m_nResourceType;
    unsigned char m_nVolume;
    float m_fMinDistance;
    float m_fMaxDistance;
    unsigned char m_nPriorityVolume;
    float m_fVolume;
    BOOL m_b3D;
    Vector m_vPosition;
    BOOL m_bReverbEnabled;
    BOOL m_bReverbChanged;


    Vector m_vObstructionListenerPosition;
    unsigned long m_nObstructionTime;
    float m_fOcclusion;
    BOOL m_bStreamingMusicForMovie;
    int SetReverbEnabled(BOOL bEnabled);


    unsigned char GetPriorityGroup();
    BOOL Get3D();
    BOOL GetLooping();
    CResRef GetFilePlaying();
    void Set3D(BOOL b3D);
    void SetDistance(float fMinDistance, float fMaxDistance);
    void SetPosition(Vector vPosition);
    CResRef& GetResRef();
    int GetResourceType();
    unsigned long GetFadeDuration() { return m_nFadeDuration; }  // PC 0x007846A0 GOG 0x00784450
    unsigned long GetFadeStartTime();
    unsigned char GetVolume();
    CExoStreamingSoundSourceInternal(CExoSoundInternal* pSoundInternal,
                                     BOOL bReservedStream);
    ~CExoStreamingSoundSourceInternal();
    void InitializeSource();
    BOOL GetPlayFailed();
    BOOL IsPlaying();
    BOOL IsDone();
    void SetLooping(BOOL);
    BOOL IsScalable();
    void Stop(BOOL bCloseStream = FALSE);
    void Pause();
    void FadeAndStop(unsigned long);
    BOOL GetWithinRangeOfListener();
    void Update3DStream();
    void DoObstructionWork();
    void SetVolume(unsigned char, BOOL, float);
    BOOL Play(CResRef const&, unsigned short, BOOL, BOOL, BOOL);
    void SetPriorityGroup(unsigned char);
    void Resume();
};
#endif

extern BOOL g_bSoundPaused;
extern int g_totalStreamingHandlesAvailable;
extern int g_generalStreamingHandlesAvailable;
extern bool g_bVODebugEnabled;





template void CResHelper<CResWave, RESTYPE_WAV>::SetResRef(const CResRef&, int);

#ifdef _XBOX


inline BOOL CExoStreamingSoundSourceInternal::GetLooping()
{
    return m_bLooping;
}

inline BOOL CExoStreamingSoundSourceInternal::Get3D() { return m_b3D; }

inline BOOL CExoSoundSourceInternal::GetLooping() { return m_bLooping; }


inline float CExoSoundInternal::GetMusicVolume(BOOL bTemporary)
{
    if (bTemporary)
        return m_fTempMusicVolume;
    return m_fMusicVolume;
}

inline float CExoSoundInternal::GetSoundEffectVolume(BOOL bTemporary)
{
    if (bTemporary)
        return m_fTempSoundEffectVolume;
    return m_fSoundEffectVolume;
}

inline float CExoSoundInternal::GetDialogVolume(BOOL bTemporary)
{
    if (bTemporary)
        return m_fTempDialogVolume;
    return m_fDialogVolume;
}
#endif

#endif

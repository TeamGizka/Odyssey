#ifndef __SOUNDAPI_H__
#define __SOUNDAPI_H__
struct _PCSoundCue;

// How a sound is loaded
enum SOUNDAPI_TYPE
{
    SOUND_LOAD_2D                       = 1,
    SOUND_LOAD_3D                       = 2,
    SOUND_LOAD_2D_STREAMED              = 12,
    SOUND_LOAD_3D_STREAMED              = 14
};

// How many times a sound may play at once
enum SOUNDAPI_INSTANCES
{
    SOUND_INSTANCES_SINGLE              = 0x20,
    SOUND_INSTANCES_SHARED              = 0x40,
    SOUND_INSTANCES_DUPLICATES          = 0x80
};

// The parameters of a playing sound
enum SOUNDAPI_PARAMS
{
    SOUND_PARAM_VOLUME                  = 1,
    SOUND_PARAM_PAN,
    SOUND_PARAM_FREQUENCY,
    SOUND_PARAM_BASE_FREQUENCY,
    SOUND_PARAM_LENGTH
};

// The parameters of a sound in space
enum SOUNDAPI_3DPARAMS
{
    SOUND_PARAM_3D_POSITION             = 6,
    SOUND_PARAM_3D_VELOCITY,
    SOUND_PARAM_3D_INSIDE_CONE_ANGLE,
    SOUND_PARAM_3D_OUTSIDE_CONE_ANGLE,
    SOUND_PARAM_3D_CONE_ORIENTATION,
    SOUND_PARAM_3D_CONE_OUTSIDE_VOLUME,
    SOUND_PARAM_3D_MIN_DISTANCE,
    SOUND_PARAM_3D_MAX_DISTANCE,
    SOUND_PARAM_3D_MODE
};

bool SOUNDAPI_SetNotification(unsigned long nSound, int nType, _PCSoundCue* pCue, void* pUserData);
unsigned int SOUNDAPI_GetParam(unsigned long nSound, SOUNDAPI_PARAMS nParam);
void SOUNDAPI_SetParam(unsigned long nSound, SOUNDAPI_PARAMS nParam, long nValue);
void SOUNDAPI_Stop(unsigned long nSound);
void SOUNDAPI_StopAll();
void SOUNDAPI_Shutdown();
void SOUNDAPI_SetNoSound(BOOL bNoSound);
void SOUNDAPI_Unload(unsigned long nSound);
void SOUNDAPI_PauseAll(bool bPause);
void SOUNDAPI_Pause(unsigned long nSound, bool bPause);
void SOUNDAPI_UpdateAllStreams();
unsigned long SOUNDAPI_Load(const char* szFile, SOUNDAPI_TYPE nType, SOUNDAPI_INSTANCES nInstances, int nPriority);
unsigned long SOUNDAPI_DuplicateLoad(unsigned long nSound, SOUNDAPI_TYPE nNewType, SOUNDAPI_INSTANCES nInstances, int nPriority);
unsigned long SOUNDAPI_Play(unsigned long nSound, bool bLoop, bool bMute);
bool SOUNDAPI_IsLoaded(unsigned long nSound);
void SOUNDAPI_LoadSoundDelay(unsigned long nDelay);
void SOUNDAPI_SetMinMaxDistance(unsigned long nSound, float fMinDistance, float fMaxDistance);
void SOUNDAPI_SetReverb(unsigned long nSound, struct _DSFXI3DL2Reverb* pReverb);
void SOUNDAPI_CommitDeferred3D();
void SOUNDAPI_UpdateAllSamples();
void SOUNDAPI_UpdateNotifications();
unsigned long SOUNDAPI_GetNotification(int* pnType, _PCSoundCue** ppCue, void** ppUserData);
void SOUNDAPI_JitterVolumes();
unsigned long SOUNDAPI_GetStatus(unsigned long nSound);
void SOUNDAPI_LoadSoundFlags(unsigned long nFlags);
// A vector as the sound library takes it
struct _SOUND_VECTOR
{
    float x;                                // +0
    float y;                                // +4
    float z;                                // +8
};

bool SOUNDAPI_Set3DListener(_SOUND_VECTOR vPosition, _SOUND_VECTOR vVelocity, _SOUND_VECTOR vFront, _SOUND_VECTOR vUp, double fDistanceFactor, double fDopplerFactor, double fRolloffFactor);
void SOUNDAPI_Set3DListenerPos(float fX, float fY, float fZ);
void SOUNDAPI_Set3DParam(unsigned long nSound, SOUNDAPI_3DPARAMS nParam, float fX, float fY, float fZ, long nValue);
void SOUNDAPI_Init(HWND hWindow, bool bPriority);
unsigned long SOUNDAPI_GetDirectSound();
#endif

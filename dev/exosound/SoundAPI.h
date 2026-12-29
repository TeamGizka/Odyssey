#ifndef __SOUNDAPI_H__
#define __SOUNDAPI_H__

struct _PCSoundCue;

bool SOUNDAPI_SetNotification(unsigned long nNotification, int nType, _PCSoundCue* pCue, void* pUserData);
unsigned int SOUNDAPI_GetParam(unsigned long nSound, int nParam);
void SOUNDAPI_SetParam(unsigned long nSound, int nParam, int nValue);
void SOUNDAPI_Stop(unsigned long nSound);
void SOUNDAPI_StopAll();
void SOUNDAPI_Shutdown();
void SOUNDAPI_SetNoSound(BOOL bNoSound);
void SOUNDAPI_Unload(unsigned long nSound);
void SOUNDAPI_PauseAll(bool bPause);
void SOUNDAPI_Pause(unsigned long nSound, bool bPause);
void SOUNDAPI_UpdateAllStreams();
unsigned long SOUNDAPI_Load(char* szFile, unsigned int nFlags, int nDuplicates, int nPriority);
unsigned long SOUNDAPI_Duplicate(unsigned long nSound, int nNewFlags, int nDuplicates, int nPriority);
unsigned long SOUNDAPI_Play(unsigned long nSound, bool bLoop, bool bMute);
bool SOUNDAPI_IsLoaded(unsigned long nSound);
void SOUNDAPI_LoadSoundDelay(unsigned int nDelay);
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
void SOUNDAPI_Set3DParam(unsigned long nSound, int nParam, float fX, float fY, float fZ, int nFlags);

#endif

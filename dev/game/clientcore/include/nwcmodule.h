#ifndef __NWCMODULE_H__
#define __NWCMODULE_H__

class CAurCamera;
class CResRef;
class CSWCArea;
class CSWMiniGame;
class CAurObject;
#include "exobase.h"
#include "exoresman.h"
#include "math3d.h"
#include "nwsobject.h"
#include "swbehaviorcamera.h"

#define CAMERA_COLLISION_RAY_EPSILON 0.001f
#define CAMERA_COLLISION_DISTANCE_TOLERANCE 0.0001f

class CSWCModule : public CGameObject
{
public:

    enum CameraType
    {
        CAMERA_UNINITIALIZED = -1,
        CAMERA_ON_A_STICK = 3, CAMERA_FREE_LOOK = 5, CAMERA_NAVIGATE = 7
    };

    enum TimeOfDayState
    {
        TIME_DEFAULT = 0, TIME_DAY = 1, TIME_NIGHT = 2,
        TIME_DAWN = 3, TIME_DUSK = 4
    };

    enum CameraTurnPreference
    {
        CAMERA_TURN_PREFER_POSITIVE = 1, CAMERA_TURN_PREFER_NEGATIVE = 2
    };

    CSWCModule();
    virtual ~CSWCModule();
    virtual CSWCModule* AsSWCModule()  // PC 0x00698BD0 GOG 0x00698980 Xbox 0x0025DD00
    {
        return this;
    }

    void UnloadModule();
    int LoadModule();
#ifdef _XBOX
    CExoString GetModuleTitle() { return m_sModuleTitle; }
#else
    CExoString GetModuleTitle();
#endif
    void SetCameraFollow(OBJECT_ID oidTarget, BOOL bSnap);
    void TiltCamera(float fTilt);
    void AcclTiltCamera(float fTilt);
    void TurnCamera(float fTurn, float fTimeStep);
    void AcclTurnCamera(float fTurn, float fTimeStep);
    void ZoomCamera(float fZoom);
    void AdjustCameraClipRange(float fNearAdjust, float fFarAdjust);
    void ScrollCamera(Vector vScroll);
    int GetNextCameraPosition(float fTimeStep, Vector* pPosition);
    void SetTimeOfDayState(unsigned char nState, unsigned long nTime);
    void UpdateCameraModeChaseCam();
    void UpdateCameraModeBG();
    void UpdateCameraModeNormal();
    void UpdateCameraModeEQ(float fTimeStep);
    void LoadAnimatedCamera(const CResRef& cAnimatedCamera);
    void UnloadAnimatedCamera();
    float SetAnimatedCamera(unsigned short nAnimation, float fFieldOfView,
                            OBJECT_ID oidTarget);
    BOOL IsCameraAnimated();
    BOOL CanUpdate();
    void SetDialogCamera(BOOL bOldHitCheck);
    BOOL SetFreeLookCamera(OBJECT_ID oidTarget);
    int SetCombatCamera();
    BOOL SetNavigateCamera();
    int ShakeCamera(unsigned long nDelay, unsigned long nDuration);
    int BumpCamera(unsigned long nDelay);
    void UpdateCameraBumpAndShake(float fTimeDelta);
    BOOL ReAttachHAKFile();
    CSWMiniGame* GetMiniGame();
    void UpdateCameraFollow(float fTimeDelta);
    BOOL RestoreCamera();
    void UpdateCameraModeSW(float fTimeStep);
    int InterpolateDist(float fTarget, float fRate, float fTime);
    int InterpolateYaw(float fTarget, float fRate, float fTime);

    CAurCamera* GetCamera() { return m_pModuleCamera; }
    CSWCArea* GetArea() { return m_pArea; }
    unsigned char GetDawnHour() { return m_nDawnHour; }
    unsigned char GetDuskHour() { return m_nDuskHour; }
    float UpdateNormalCameraCollision(float fTimeDelta, float fZoom);
    float UpdatePushCameraCollision(float fTimeDelta, float fZoom);
    float UpdateCameraCollision(float fTimeDelta, float fZoom);
    BOOL FindClearView(float fTimeDelta, float* pfYaw, float* pfPitch);
    void Update(float fTimeDelta);

    int m_nCameraType;
    CExoString m_sModuleTitle;
    CResRef m_resHak;
    CResRef m_resStartMovie;
    CExoString m_sModuleName;
    CAurCamera* m_pModuleCamera;
    int m_nModuleCameraId;
    CSWCArea* m_pArea;
    Vector m_vPlayerPosition;
    Vector m_vCameraPosition;
    Vector m_vViewFollowOffset;
    OBJECT_ID m_oidCameraTarget;
    float m_fCameraDistance;
    float m_fCameraYaw;
    float m_fCameraPitch;
    BOOL m_bCameraMoved;
    BOOL m_bCameraFollowTurning;
    BOOL m_bCameraFollowPaused;
    BOOL m_bCameraCollisionChanged;
    char m_nCameraTurnPreference;
    float m_fCameraTilt;
    float m_fCameraTurn;
    float m_fCameraZoom;
    unsigned char m_nMinutesPerHour;
    int m_nTimeYear;
    int m_nTimeMonth;
    int m_nTimeDay;
    int m_nTimeHour;
    unsigned char m_nTimeOfDayState;
    float m_fTimeOfDay;
    float m_fTimeOfDayHours;

    unsigned char m_nDawnHour;
    unsigned char m_nDuskHour;
    int m_nCameraModeParam;
    int m_nCameraModeTime;
    int m_nCameraModeDelay;
    BOOL m_bCameraModePending;
    unsigned char m_nCameraMode;
    unsigned char m_nLastCameraMode;
    BOOL m_bCameraModeChanged;
    int m_nCameraShakeTime;
    int m_nCameraShakeAmount;
    int m_nCameraShakeDelay;
    int m_nCameraShakeLength;
    BOOL m_bCameraShakeChanged;
    unsigned long m_nCameraBumpTime;
    unsigned long m_nCameraBumpDelay;
    BOOL m_bCameraBumpChanged;
    BOOL m_bPlayerWasIdle;
    BOOL m_bCameraTurnChanged;
    BOOL m_bCameraZoomChanged;
    BOOL m_bCameraTiltChanged;
    CCameraSettings m_cameraSettings;
    CAurObject* m_pAnimatedCamera;
    CExoString m_sAnimatedCamera;
#ifdef _XBOX

    void SetCameraOffset(Vector vOffset) { m_vViewFollowOffset = vOffset; }
#endif
};

#endif

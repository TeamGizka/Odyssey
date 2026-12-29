#ifndef _CBEHAVIOURCAMERA_H_
#define _CBEHAVIOURCAMERA_H_

#include "exobase.h"
#include "../Aurora/aurbehavior.h"
#include "cobjectid.h"
#include "cgameobject.h"

class CActionTrigger;
class CAurCamera;
class CAurPart;
class CCutsceneCamera;
class CGameObject;
class CBezierTrack;
class CCameraParameters;
class CCamTransitionManager;
class CWalkHitInfo;

#define BEHAVIOUR_TYPE_CAMERA                   4200
#define BEHAVIOUR_TYPE_DIALOG_CAMERA            4205
#define BEHAVIOUR_TYPE_EXPLORE_CAMERA           4206
#define BEHAVIOUR_TYPE_COMBAT_CAMERA            4207
#define BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA    4209
#define BEHAVIOUR_TYPE_ORBIT_CAMERA             4210
#define BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA      4211
#define BEHAVIOUR_TYPE_FIXED_CAMERA             4212

// What the shake of a camera is made of
#define CAMERA_SHAKE_PERIOD             0.20943952f     // radians of the shake for each millisecond left
#define CAMERA_SHAKE_ANGLE              0.34906584f     // the largest turn, 20 degrees

// How a camera transition moves from its start to its end
#define CAMERA_BLEND_LINEAR             0
#define CAMERA_BLEND_SINE               1
#define CAMERA_BLEND_SQUARE             2
#define CAMERA_BLEND_SQUARE_ROOT        3

///////////////////////////////////////////////////////////////////////////////
//  CCameraShake
//
//  The shake a camera is given: its type, the wait before it and its length.
///////////////////////////////////////////////////////////////////////////////

class CCameraShake
{
public:
    CCameraShake()
    {
        m_nDuration = 0;
        m_nDelay = 0;
        m_nType = 0;
    }

    int m_nType;
    int m_nDelay;                           // +4, milliseconds
    int m_nDuration;                        // +8, milliseconds
};

///////////////////////////////////////////////////////////////////////////////
//  CBehaviourCamera
//
//  The base of the camera behaviours (56 bytes), virtual functions in table
//  order.
///////////////////////////////////////////////////////////////////////////////

class CBehaviourCamera : public CAurBehavior
{
public:
    // PC 0x00412450
    CBehaviourCamera(CAurObject* pObject)
        : CAurBehavior(pObject)
    {
        m_fShakeYaw = 0.0f;
        m_fShakePitch = 0.0f;
        m_pTransitionManager = NULL;
        m_vVelocity = Vector(0.0f, 0.0f, 0.0f);
    }
    virtual ~CBehaviourCamera();

    // PC 0x004124B0
    virtual int Control(float fTimeStep) { return CAurBehavior::Control(fTimeStep); }
    // PC 0x004124C0
    virtual int GetType() { return BEHAVIOUR_TYPE_CAMERA; }
    virtual void UpdateShake(float fTimeStep);
    virtual void ResetPosition() {}

    void Shake(int nShakeType, int nDelay, int nDuration);
    // PC 0x00501950
    BOOL IsShakeTimed() { return m_cShake.m_nDelay == 0 && m_cShake.m_nDuration != 0; }
    Vector InterpolatePosition(float fTimeStep, Vector vPosition, float fSpring, float fDamping);

    CCameraShake m_cShake;                  // +20
    float m_fShakePitch;                    // +32
    float m_fShakeYaw;                      // +36
    CCamTransitionManager* m_pTransitionManager; // +40, told when the camera goes
    Vector m_vVelocity;                     // +44, of the camera on its spring
};

///////////////////////////////////////////////////////////////////////////////
//  CCameraFirstPerson
//
//  The camera in the head of the player (84 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCameraFirstPerson : public CBehaviourCamera
{
public:
    CCameraFirstPerson(CAurObject* pCamera, CAurObject* pTarget);
    virtual ~CCameraFirstPerson();

    virtual int Control(float fTimeStep);
    // PC 0x0041E810
    virtual int GetType()
    {
        return BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA;
    }

    void HandleInput(float fMoveX, float fMoveY, float fTurn, float fLook, float fTimeStep);
    void Activate(float fYaw, float fPitch);
    void Deactivate();
    Vector GetPosition(float fTimeStep);
    float GetPitch(float, float, float);
    float GetYaw(float, float, float);

    void SetTarget(CAurObject* pTarget)
    {
        m_pTarget = NULL;
        m_pTarget = pTarget;
    }
    CAurObject* m_pTarget;                  // +56
    CAurObject* m_pCamera;                  // +60
    float m_fPitch;                         // +64
    float m_fYaw;                           // +68
    float m_fLastTurn;                      // +72, the input of the last frame
    float m_fLastLook;                      // +76
    BOOL m_bActive;                          // +80
};

///////////////////////////////////////////////////////////////////////////////
//  CFlyCamera
//
//  The free camera of the developers (76 bytes).
///////////////////////////////////////////////////////////////////////////////

class CFlyCamera : public CBehaviourCamera
{
public:
    CFlyCamera(CAurObject* pCamera, CAurObject* pTarget);
    virtual ~CFlyCamera();

    virtual int Control(float fTime) { return TRUE; }
    // PC 0x0041E820
    virtual int GetType()
    {
        return BEHAVIOUR_TYPE_FIXED_CAMERA;
    }

    void HandleInput(float fMoveForward, float fMoveSide, float fTurn, float fLook, float fTimeStep);
    void Activate(float, float);

    void SetTarget(CAurObject* pTarget)
    {
        m_pTarget = NULL;
        m_pTarget = pTarget;
    }
    CAurObject* m_pTarget;                  // +56
    CAurObject* m_pCamera;                  // +60
    float m_fPitch;                         // +64
    float m_fYaw;                           // +68
    BOOL m_bMoveVertical;                    // +72
};

///////////////////////////////////////////////////////////////////////////////
//  CCameraTrackFollower
//
//  The camera that follows its target along a bezier track (144 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCameraTrackFollower : public CBehaviourCamera
{
public:
    CCameraTrackFollower(CAurObject* pCamera, CAurObject* pTarget, CAurPart* pTargetPart);
    virtual ~CCameraTrackFollower();

    virtual int Control(float fTimeStep);
    // PC 0x0041E840
    virtual int GetType()
    {
        return BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA;
    }

    void GetCameraPointOnTrack(Vector* pPosition);
    void HandleInput(float fMoveX, float fMoveY, const CActionTrigger* pTrigger, float fTimeStep);
    void PointToTarget();
    Vector Activate(CCameraParameters* pParameters, CAurObject* pCamera, CAurObject* pTarget);
    void Reset();

    void SetTarget(CAurObject* pTarget)
    {
        m_pTarget = NULL;
        m_pTarget = pTarget;
    }
    SafePointer<CAurObject> m_pTarget;      // +56
    CAurObject* m_pCamera;                  // +60
    CAurPart* m_pTargetPart;                // +64
    Vector m_vReserved68;                   // +68, not named yet
    Vector m_vReserved80;                   // +80, not named yet
    Vector m_vTargetPosition;               // +92
    float m_fTargetHeight;                  // +104, added to the position of the target
    float m_fDistance;                      // +108, from the target to the track
    float m_fYaw;                           // +112
    float m_fPitch;                         // +116
    float m_fTimeStep;                      // +120
    Vector m_vReserved124;                  // +124, not named yet
    CCameraParameters* m_pParameters;       // +136
    CBezierTrack* m_pTrack;                 // +140
};

///////////////////////////////////////////////////////////////////////////////
//  CCameraTransition
//
//  The move of the camera from one behaviour to the next (160 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCameraTransition : public CBehaviourCamera
{
public:
    CCameraTransition(CAurObject* pCamera, CAurObject* pTarget);
    virtual ~CCameraTransition();

    virtual int Control(float fTimeStep);
    // PC 0x0041E850
    virtual int GetType()
    {
        return BEHAVIOUR_TYPE_ORBIT_CAMERA;
    }

    void Deactivate();
    float GetBlendFactor(float fTimeStep);
    void SetTransitionToHeadCam(BOOL bHeadCam);
    void PointToTarget(float fTimeStep);
    void Activate(Vector vPosition, CCameraParameters* pParameters, Vector& vTargetPosition, CAurObject* pCamera, CAurObject* pTarget);
    Vector GetPosition() { return m_vPosition; }

    void SetTarget(CAurObject* pTarget)
    {
        m_pTarget = NULL;
        m_pTarget = pTarget;
    }
    SafePointer<CAurObject> m_pTarget;      // +56
    CAurObject* m_pCamera;                  // +60
    CCameraParameters* m_pParameters;       // +64
    Vector m_vPosition;                     // +68, where the camera goes
    BOOL m_bActive;                          // +80
    int m_nReserved84;                      // +84, not named yet
    int m_nBlendType;                       // +88, CAMERA_BLEND_
    float m_fElapsed;                       // +92
    float m_fDuration;                      // +96
    Vector m_vMove;                         // +100, from the camera to its new position
    Vector m_vTargetMove;                   // +112, from the old target to the new one
    Vector m_vTargetPosition;               // +124
    float m_fTargetHeight;                  // +136
    float m_fYaw;                           // +140
    float m_fPitch;                         // +144
    BOOL m_bToHeadCam;                       // +148, the camera looks as the player does
    BOOL m_bFadeTarget;                      // +152, hide the target when the camera reaches it
    CBezierTrack* m_pTrack;                 // +156
};

// The camera moves in progress, flags of m_nState
#define CUTSCENE_CAMERA_TRUCK           0x00000001
#define CUTSCENE_CAMERA_DOLLY           0x00000002
#define CUTSCENE_CAMERA_BOOM            0x00000004
#define CUTSCENE_CAMERA_PAN             0x00000008
#define CUTSCENE_CAMERA_TILT            0x00000010
#define CUTSCENE_CAMERA_BANK            0x00000020
#define CUTSCENE_CAMERA_ZOOM            0x00000040
#define CUTSCENE_CAMERA_TARGET_POSITION 0x00000080
#define CUTSCENE_CAMERA_TARGET_OBJECT   0x00000100
#define CUTSCENE_CAMERA_MOVE            0x00000200
#define CUTSCENE_CAMERA_MOVE_TO_OBJECT  0x00000400
#define CUTSCENE_CAMERA_SET_ZOOM        0x00000800
#define CUTSCENE_CAMERA_ORIENTATION     0x00001000
#define CUTSCENE_CAMERA_ORBIT           0x00002000
#define CUTSCENE_CAMERA_SMOOTH_PATH     0x00004000

// How the camera turns to its target
#define CUTSCENE_TRACK_LOOK_AT          0
#define CUTSCENE_TRACK_KEEP_PITCH       1
#define CUTSCENE_TRACK_KEEP_YAW         2

#define CUTSCENE_SHOT_NONE              99

///////////////////////////////////////////////////////////////////////////////
//  CCutsceneMove, CCutsceneTurn
//
//  One move of the cutscene camera along a line (44 bytes), one change of an
//  angle (24 bytes).
///////////////////////////////////////////////////////////////////////////////

struct CCutsceneMove
{
    BOOL m_bSmooth;                          // +0
    float m_fTimeLeft;                      // +4
    float m_fTime;                          // +8
    float m_fAcceleration;                  // +12, of a smooth move
    float m_fSpeed;                         // +16
    Vector m_vDestination;                  // +20
    Vector m_vStart;                        // +32
};

struct CCutsceneTurn
{
    float m_fTimeLeft;                      // +0
    float m_fSpeed;                         // +4
    BOOL m_bSmooth;                          // +8
    float m_fTime;                          // +12
    float m_fAcceleration;                  // +16, of a smooth turn
    float m_fTurned;                        // +20
};

///////////////////////////////////////////////////////////////////////////////
//  CCutsceneSmoothPath
//
//  The camera waypoints a smooth move goes through (44 bytes).
///////////////////////////////////////////////////////////////////////////////

#define MAX_SMOOTH_PATH_WAYPOINTS       8

class CCutsceneSmoothPath
{
public:
    CCutsceneSmoothPath() { Reset(); }

    void Reset();
    Vector Update(float fTimeStep);
    void AddPath(CObjectId, CObjectId, CObjectId, CObjectId, CObjectId, CObjectId, CObjectId, CObjectId, float);
    void Clear();
    BOOL IsFinished() { return m_fElapsed >= m_fTime; }

    CObjectId m_oidWaypoints[MAX_SMOOTH_PATH_WAYPOINTS]; // +0
    int m_nNumWaypoints;                    // +32
    float m_fElapsed;                       // +36
    float m_fTime;                          // +40, for the whole path
};

///////////////////////////////////////////////////////////////////////////////
//  CCutsceneCommandQueue
//
//  The camera waypoints that wait for their time (40 bytes).
///////////////////////////////////////////////////////////////////////////////

struct CCutsceneCommand
{
    unsigned char m_nType;                  // +0
    CObjectId m_oidWaypoint;                // +4
    float m_fTime;                          // +8, seconds
};

class CCutsceneCommandQueue
{
public:
    CCutsceneCommandQueue(CCutsceneCamera* pCamera);
    ~CCutsceneCommandQueue();

    void AddWaypoint(CObjectId oidWaypoint, float fTime);
    void Update();
    void ClearCommandQueue();
    void AddWaypointCommand(CObjectId, float);

    CCutsceneCamera* m_pCamera;             // +0
    unsigned __int64 m_nStartTime;          // +8
    unsigned __int64 m_nNextTime;           // +16
    CExoLinkedList m_lCommands; // +24
};

///////////////////////////////////////////////////////////////////////////////
//  CCutsceneCamera
//
//  The camera behaviour of the cutscenes (640 bytes): the declaration the
//  script commands need.
///////////////////////////////////////////////////////////////////////////////

#define BEHAVIOUR_TYPE_CUTSCENE_CAMERA  4208

class CCutsceneCamera : public CBehaviourCamera
{
public:
    CCutsceneCamera(CAurObject* pCamera, CObjectId oidOwner);
    virtual ~CCutsceneCamera();

    virtual int Control(float fTimeStep);
    virtual int GetType() { return BEHAVIOUR_TYPE_CUTSCENE_CAMERA; }  // PC 0x00418700

    void SetPauseConversationStateOff(unsigned int nState);
    void SetPauseConversationStateOn(unsigned int nState);
    void SetDesiredTargetOrientation(Vector vTarget, int nTrackStyle);
    Vector GetIdealTargetPosition(CGameObject* pTarget, CGameObject* pTarget2, float fOffset);
    float GetHeadRadius(CGameObject* pObject);
    float GetBodyRadius(CGameObject* pObject);
    Vector GetHeadPosition(CGameObject* pObject, BOOL bAnimated);
    Vector GetBodyPosition(CGameObject* pObject, BOOL bAnimated);
    float GetEmphasisAngle(unsigned char nEmphasis);
    float GetUnitPlaneLength(unsigned char nEmphasis);
    float GetShotFraction(unsigned char nShotLength);
    float GetShotScale(unsigned char nShotLength);
    void PrintDialogShotDebug(CGameObject* pSpeaker, CGameObject* pListener, unsigned char nShotType, unsigned char nShotLength, unsigned char nEmphasis, float fHeight, BOOL bReactive, Vector& vTarget);
    void SetPseudoRandomParametersAlternate(unsigned char& nShotType, unsigned char& nShotLength, unsigned char& nEmphasis, float fDistance, float fHeight, CGameObject* pSpeaker, float fHeadHeight, BOOL bNewConversation, CGameObject* pListener);
    int CameraHitCheck(Vector& vStart, Vector& vEnd, Vector& vHit, CGameObject* pSpeaker, CGameObject* pListener, CObjectId oidTarget);
    BOOL ValidateShot(const Vector& vPosition, const Vector& vTarget, CGameObject* pSpeaker, CGameObject* pListener, int nMode, unsigned int nCheck);
    void Reset(CAurObject* pCamera, CObjectId oidOwner);
    void SetState(unsigned int nState)
    {
        m_nLastState = m_nState;
        m_nState |= nState;
    }
    void ClearState(unsigned int nState)
    {
        m_nLastState = m_nState;
        m_nState &= ~nState;
    }
    // [INFERRED] the image's Control keeps one compiler temporary where it reads the flag
    BOOL IsTargetValid() { return m_bTargetValid; }

    void TargetPosition(Vector vPosition, float fTime, BOOL bPauseConversation);
    bool TargetMidpoint(CObjectId oidTarget, CObjectId oidTarget2, float fTime, BOOL bPauseConversation);
    bool TargetObject(CObjectId oidTarget, float fTime, float fOffset, int nTrackStyle, BOOL bPauseConversation);
    void ClearTarget(BOOL bInstant);
    void MoveToPosition(Vector vPosition, float fOffset, float fTime, BOOL bPauseConversation, BOOL bSmooth);
    bool MoveToObject(CObjectId oidTarget, float fOffset, float fTime, BOOL bPauseConversation, BOOL bSmooth);
    void OrbitPosition(Vector vPosition, float fSpeed);
    bool OrbitObject(CObjectId oidTarget, float fSpeed);
    void StopOrbit();
    void Truck(float fDistance, float fTime, BOOL bPauseConversation, BOOL bSmooth);
    void Dolly(float fDistance, float fTime, BOOL bPauseConversation, BOOL bSmooth);
    void Boom(float fDistance, float fTime, BOOL bPauseConversation, BOOL bSmooth);
    void Pan(float fDegrees, float fTime, BOOL bPauseConversation, BOOL bInstant, BOOL bSmooth);
    void Tilt(float fDegrees, float fTime, BOOL bPauseConversation, BOOL bSmooth);
    void Bank(float fDegrees, float fTime, BOOL bPauseConversation, BOOL bSmooth);
    void Zoom(float fAmount, float fTime, BOOL bPauseConversation, BOOL bSmooth);
    void SetZoom(float fValue, float fTime, BOOL bPauseConversation, BOOL bSmooth);
    void Stop();
    void SetOrientation(Quaternion qOrientation, float fTime, BOOL bPauseConversation);
    void LoadCameraWaypoint(CObjectId oidCameraWaypoint, float fTime, BOOL bQueued, BOOL bSmooth);
    int DialogShotCamera(unsigned char nShotType, unsigned char nShotLength, unsigned char nEmphasis, float fHeight, BOOL bReactive, CObjectId oidSpeaker, CObjectId oidListener, int nMode, int nSide);
    Vector GetYawPitchRoll();
    float GetHeadBodyInterp(unsigned char);
    float GetOffCenterAngle(unsigned char);
    float GetScreenInterp(unsigned char);
    float GetSeperationAngle(unsigned char);
    BOOL HitCheckCreatures(Vector&, CWalkHitInfo*, CGameObject*, CGameObject*);
    void SetOrientation(Vector, float, int);
    void SetPseudoRandomParameters(unsigned char&, unsigned char&, unsigned char&, float, float, CGameObject*, float, int, CGameObject*);
    void SmoothPath(CObjectId, CObjectId, CObjectId, CObjectId, CObjectId, CObjectId, CObjectId, CObjectId, float, int);
    // PC 0x0047A150
    CObjectId GetSpeaker()
    {
        if (m_pOwner)
        {
            return CObjectId(m_pOwner->GetCGameObject_AI()->GetConversationSpeaker());
        }
        return CObjectId();
    }
    // PC 0x0047A1A0
    CObjectId GetListener()
    {
        if (m_pOwner)
        {
            return CObjectId(m_pOwner->GetCGameObject_AI()->GetConversationListener());
        }
        return CObjectId();
    }

    CAurCamera* m_pCamera;                  // +56
    CObjectId m_oidMoveTarget;              // +60
    CObjectId m_oidTarget;                  // +64
    CObjectId m_oidTarget2;                 // +68
    Quaternion m_qDesiredOrientation;       // +72
    Quaternion m_qStartOrientation;         // +88
    float m_fOrbitSpeed;                    // +104
    Vector m_vOrbitCenter;                  // +108
    Vector m_vOrbitDirection;               // +120
    float m_fTargetTime;                    // +132
    float m_fTargetElapsed;                 // +136
    Vector m_vTargetPosition;               // +140
    float m_fTargetOffset;                  // +152
    int m_nTrackStyle;                      // +156, CUTSCENE_TRACK_
    CCutsceneMove m_cMove;                  // +160
    unsigned int m_nLastState;              // +204
    unsigned int m_nState;                  // +208, CUTSCENE_CAMERA_
    CCutsceneMove m_cTruck;                 // +212
    CCutsceneMove m_cDolly;                 // +256
    CCutsceneMove m_cBoom;                  // +300
    float m_fPanTimeLeft;                   // +344
    float m_fPanSpeed;                      // +348
    BOOL m_bPanRelative;                     // +352
    BOOL m_bPanSmooth;                       // +356
    float m_fPanTime;                       // +360
    float m_fPanAcceleration;               // +364
    float m_fPanTurned;                     // +368
    CCutsceneTurn m_cTilt;                  // +372
    CCutsceneTurn m_cBank;                  // +396
    float m_fViewAngle;                     // +420, the view angle the cutscene restores
    CCutsceneTurn m_cZoom;                  // +424
    int m_nCameraMode;                      // +448
    CObjectId m_oidSpeaker;                 // +452
    CObjectId m_oidListener;                // +456
    CObjectId m_oidAxisSpeaker;             // +460, the two the axis was taken from
    CObjectId m_oidAxisListener;             // +464
    Vector m_vSpeakerPosition;                  // +468, the two at the last shot
    Vector m_vListenerPosition;                  // +480
    int m_nRandomSeed;                      // +492
    int m_nPauseCount;                      // +496, the moves the conversation waits for
    unsigned int m_nPauseState;             // +500, their flags
    CGameObject* m_pOwner;                  // +504, the owner of the conversation
    CCutsceneCommandQueue* m_pCommandQueue; // +508
    unsigned char m_nLastShotType;          // +512
    unsigned char m_nLastShotLength;        // +513
    unsigned char m_nLastEmphasis;          // +514
    BOOL m_bLastReactive;                     // +516, the last shot showed the listener
    int m_nRepeatedShots;                     // +520, times the last shot was kept
    int m_nShotSide;                     // +524, side of the axis, 1 or 2
    int m_nDialogSide;                      // +528
    CObjectId m_oidSideSpeaker;             // +532, the speaker the side was chosen for
    Vector m_vShotAxis;                  // +536, from the speaker to the listener
    Vector m_vCurrentTarget;                // +548
    BOOL m_bTargetValid;                     // +560
    BOOL m_bFallbackShot;                     // +564, a plain shot replaces a blocked one
    Vector m_vStartPosition;                // +568
    Quaternion m_qStartPose;                // +580
    CCutsceneSmoothPath m_cSmoothPath;      // +596
};

#endif

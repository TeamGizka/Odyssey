#ifndef _CBEHAVIORCUTSCENECAMERA_H_
#define _CBEHAVIORCUTSCENECAMERA_H_

#include "cbehaviourcamera.h"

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

#define DIALOGSHOT_SHOT_TWOSHOT         0
#define DIALOGSHOT_SHOT_OVERTHESHOULDER 1
#define DIALOGSHOT_SHOT_STANDARD        2
#define DIALOGSHOT_SHOT_POINTOFVIEW     3
#define DIALOGSHOT_SHOT_PROFILE         4
#define DIALOGSHOT_SHOT_AUTO            5
#define DIALOGSHOT_LENGTH_EXTREMECLOSEUP 0
#define DIALOGSHOT_LENGTH_CLOSEUP       1
#define DIALOGSHOT_LENGTH_CLOSE         2
#define DIALOGSHOT_LENGTH_MEDCLOSE      3
#define DIALOGSHOT_LENGTH_MEDIUM        4
#define DIALOGSHOT_LENGTH_MEDFULL       5
#define DIALOGSHOT_LENGTH_FULL          6
#define DIALOGSHOT_LENGTH_LONG          7
#define DIALOGSHOT_EMPHASIS_FULL        0
#define DIALOGSHOT_EMPHASIS_TWOTHIRDS   1
#define DIALOGSHOT_EMPHASIS_ONEHALF     2
#define DIALOGSHOT_SIDE_AUTO            0
#define DIALOGSHOT_SIDE_LEFT            1
#define DIALOGSHOT_SIDE_RIGHT           2
#define DIALOGSHOT_RANDOM               99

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
    CCutsceneSmoothPath();

    void Clear();
    Vector Update(float fTimeStep);
    void AddPath(CObjectId, CObjectId, CObjectId, CObjectId, CObjectId, CObjectId, CObjectId, CObjectId, float);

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

    void AddWaypointCommand(CObjectId oidWaypoint, float fTime);
    void Update();
    void ClearCommandQueue();

    // The camera of the queue and its commands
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

class CCutsceneCamera : public CBehaviourCamera
{
public:
    CCutsceneCamera(CAurObject* pCamera, CObjectId oidOwner);
    virtual ~CCutsceneCamera();

    virtual int Control(float fTimeStep);
    virtual int GetType() { return BEHAVIOUR_TYPE_CUTSCENE_CAMERA; }  // PC 0x00418700

    void SetPauseConversationStateOff(unsigned long nState);
    void SetPauseConversationStateOn(unsigned long nState);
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
    BOOL ValidateShot(const Vector& vPosition, const Vector& vTarget, CGameObject* pSpeaker, CGameObject* pListener, BOOL bAnimated, int nCheck);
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
    void Pan(float fDegrees, float fTime, BOOL bPauseConversation, BOOL bRelative, BOOL bSmooth);
    void Tilt(float fDegrees, float fTime, BOOL bPauseConversation, BOOL bSmooth);
    void Bank(float fDegrees, float fTime, BOOL bPauseConversation, BOOL bSmooth);
    void Zoom(float fAmount, float fTime, BOOL bPauseConversation, BOOL bSmooth);
    void SetZoom(float fValue, float fTime, BOOL bPauseConversation, BOOL bSmooth);
    void Stop();
    void SetOrientation(Quaternion qOrientation, float fTime, BOOL bPauseConversation);
    void LoadCameraWaypoint(CObjectId oidCameraWaypoint, float fTime, BOOL bQueued, BOOL bSmooth);
    BOOL DialogShotCamera(unsigned char nShotType, unsigned char nShotLength, unsigned char nEmphasis, float fHeight, BOOL bReactive, CObjectId oidSpeaker, CObjectId oidListener, BOOL bAnimated, int nSide);
    Vector GetYawPitchRoll();
    float GetHeadBodyInterp(unsigned char);
    float GetOffCenterAngle(unsigned char);
    float GetScreenInterp(unsigned char);
    float GetSeperationAngle(unsigned char);
    BOOL HitCheckCreatures(Vector&, CWalkHitInfo*, CGameObject*, CGameObject*);
    void SetOrientation(Vector, float, BOOL);
    void SetPseudoRandomParameters(unsigned char&, unsigned char&, unsigned char&, float, float, CGameObject*, float, BOOL, CGameObject*);
    void SmoothPath(CObjectId, CObjectId, CObjectId, CObjectId, CObjectId, CObjectId, CObjectId, CObjectId, float, BOOL);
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

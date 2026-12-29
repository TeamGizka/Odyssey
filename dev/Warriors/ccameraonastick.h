#ifndef _CCAMERAONASTICK_H_
#define _CCAMERAONASTICK_H_

#include "cbehaviourcamera.h"
#include "../Aurora/aurcamera.h"

#define BEHAVIOUR_TYPE_LOOSE_FOLLOW_CAMERA      4201
#define BEHAVIOUR_TYPE_ON_A_STICK_CAMERA        4202
#define BEHAVIOUR_TYPE_STATIC_TRACKER_CAMERA    4203
#define BEHAVIOUR_TYPE_FOLLOW_CAMERA            4204

#define CAMERA_STYLE_UNINITIALIZED              -1

///////////////////////////////////////////////////////////////////////////////
//  CCameraSettings
//
//  What a camera on a stick is made again from.
///////////////////////////////////////////////////////////////////////////////

class CCameraSettings
{
public:
    BOOL m_bValid;                          // +0
    CAurObject* m_pCamera;                  // +4
    SafePointer<CAurObject> m_pTarget;      // +8
    int m_nStyle;                           // +12
    int m_nHeightMode;                      // +16
    float m_fTargetHeight;                  // +20
};

///////////////////////////////////////////////////////////////////////////////
//  CCameraLooseFollow
//
//  The camera that lets its target move in the view and follows it when it
//  comes to the border.
///////////////////////////////////////////////////////////////////////////////

class CCameraLooseFollow : public CBehaviourCamera
{
public:
    CCameraLooseFollow(CAurObject* pCamera, CAurObject* pTarget);
    virtual ~CCameraLooseFollow();

    virtual int Control(float fTimeStep);
    virtual void Message(char* sMessage);
    virtual int GetType() { return BEHAVIOUR_TYPE_LOOSE_FOLLOW_CAMERA; }

    void CenterOnTarget();

    SafePointer<CAurObject> m_pTarget;      // +56
    CAurCamera* m_pCamera;                  // +60
    Vector m_vPosition;                     // +64, what the camera looks at
    Vector m_vTargetPosition;               // +76, where the view goes
    Vector m_vOffset;                       // +88
    float m_fDistance;                      // +100
    float m_fSpeed;                         // +104
    float m_fSpring;                        // +108
    float m_fYaw;                           // +112
    float m_fTurn;                          // +116
    float m_fPitch;                         // +120
    float m_fTilt;                          // +124
    float m_fClampYaw;                      // +128
    float m_fMinYaw;                        // +132
    float m_fMaxYaw;                        // +136
    float m_fClampPitch;                    // +140
    float m_fMinPitch;                      // +144
    float m_fMaxPitch;                      // +148
    float m_fClampDistance;                 // +152
    float m_fMinDistance;                   // +156
    float m_fMaxDistance;                   // +160
    float m_fViewBorder;                    // +164, from the side planes of the view
    float m_fReserved168;                   // +168, not named yet
    float m_fReserved172;                   // +172, not named yet
    BOOL m_bCenterOnTarget;                 // +176, asked for
    BOOL m_bCentering;                      // +180, on its way
    BOOL m_bTargetChanged;                  // +184
};

///////////////////////////////////////////////////////////////////////////////
//  CCameraOnAStick
//
//  The camera at a fixed distance behind its target, turned by the player.
//  Its numbers come from the camera styles table.
///////////////////////////////////////////////////////////////////////////////

class CCameraOnAStick : public CBehaviourCamera
{
public:
    CCameraOnAStick(CAurObject* pCamera, CAurObject* pTarget);
    CCameraOnAStick(CCameraSettings* pSettings);
    virtual ~CCameraOnAStick();

    virtual int Control(float fTimeStep);
    virtual void Message(char* sMessage);
    virtual int GetType() { return BEHAVIOUR_TYPE_ON_A_STICK_CAMERA; }

    void UpdateCameraStyle();
    void SetCameraStyle(int nStyle);
    int CameraFreeStyleControl(float fTimeStep);
    void SaveCameraSettings(CCameraSettings* pSettings);
    void ChangeTarget(CAurObject* pTarget, BOOL bSnap);

    SafePointer<CAurObject> m_pTarget;      // +56
    CAurObject* m_pCamera;                  // +60
    int m_nReserved64;                      // +64, not named yet
    int m_nReserved68;                      // +68, not named yet
    Quaternion m_qLastOrientation;          // +72
    Vector m_vLastPosition;                 // +88
    Vector m_vInitialPosition;              // +100
    Vector m_vDesiredPosition;              // +112
    int m_nStyle;                           // +124
    BOOL m_bResetToTargetOrientation;       // +128
    int m_nHeightMode;                      // +132
    float m_fTargetHeight;                  // +136, added to the position of the target
    float m_fDist;                          // +140
    float m_fSpeed;                         // +144
    float m_fMaximumDistance;               // +148
    float m_fPitch;                         // +152
    float m_fHeight;                        // +156
    BOOL m_bUsePlayerOrientation;           // +160
    Vector m_vPlayerOrientation;            // +164
    float m_fTiltSpeed;                     // +176
    float m_fTurn;                          // +180
    float m_fTilt;                          // +184
    float m_fDesiredPitch;                  // +188
};

///////////////////////////////////////////////////////////////////////////////
//  CCameraStaticTracker
//
//  The camera that stays at its place and turns to its target.
///////////////////////////////////////////////////////////////////////////////

class CCameraStaticTracker : public CBehaviourCamera
{
public:
    CCameraStaticTracker(CAurObject* pCamera, CAurObject* pTarget);
    CCameraStaticTracker(CAurObject* pCamera, CAurObject* pTarget, Vector vPosition);

    virtual int Control(float fTimeStep);
    virtual void Message(char* sMessage);
    virtual int GetType() { return BEHAVIOUR_TYPE_STATIC_TRACKER_CAMERA; }

    void Init();
    void PointToTarget(float fTimeStep);
    void SetPosition(Vector vPosition);
    void SetOffset(Vector vOffset);

    SafePointer<CAurObject> m_pTarget;      // +56
    Quaternion m_qOrientation;              // +60
    float m_fTrackSpeed;                    // +76
    float m_fMinPitch;                      // +80
    Vector m_vOffset;                       // +84
    BOOL m_bZoom;                           // +96, the view gets narrower with the distance
};

///////////////////////////////////////////////////////////////////////////////
//  CBehaviourCameraFollow
//
//  CAurBehaviorCameraFollow as a camera behaviour of the game.
///////////////////////////////////////////////////////////////////////////////

class CBehaviourCameraFollow : public CBehaviourCamera
{
public:
    CBehaviourCameraFollow(CAurObject* pCamera, CAurObject* pTarget);
    virtual ~CBehaviourCameraFollow();

    virtual int Control(float fTimeStep);
    virtual void Message(char* sMessage);
    virtual int GetType() { return BEHAVIOUR_TYPE_FOLLOW_CAMERA; }

    SafePointer<CAurObject> m_pTarget;      // +56
    Vector m_vPosition;                     // +60
    Vector m_vOffset;                       // +72
    float m_fDistance;                      // +84
    float m_fSpeed;                         // +88
    float m_fSpring;                        // +92
    float m_fYaw;                           // +96
    float m_fTurn;                          // +100
    float m_fPitch;                         // +104
    float m_fTilt;                          // +108
    float m_fClampYaw;                      // +112
    float m_fMinYaw;                        // +116
    float m_fMaxYaw;                        // +120
    float m_fClampPitch;                    // +124
    float m_fMinPitch;                      // +128
    float m_fMaxPitch;                      // +132
    float m_fClampDistance;                 // +136
    float m_fMinDistance;                   // +140
    float m_fMaxDistance;                   // +144
};

#endif

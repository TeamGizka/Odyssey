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
#define BEHAVIOUR_TYPE_CUTSCENE_CAMERA          4208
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
//  CCameraKingdom
//
//  The exploration camera (268 bytes): it follows its target on a spring and
//  the player turns it around.
///////////////////////////////////////////////////////////////////////////////

class CCameraKingdom : public CBehaviourCamera
{
public:
    CCameraKingdom(CAurObject* pCamera, CAurObject* pTarget, float fDistance, float fHeight);
    virtual ~CCameraKingdom();

    virtual int Control(float fTimeStep);
    // PC 0x0041E830
    virtual int GetType()
    {
        return BEHAVIOUR_TYPE_EXPLORE_CAMERA;
    }
    // PC 0x00422AD0
    virtual void ResetPosition()
    {
        SetDefaultCamPosition(FALSE);
    }

    float GetCameraGroundHeight(Vector& vPosition);
    void Reset();
    void PointToTarget(float fTimeStep);
    int CameraHitCheck(Vector& vStart, Vector& vEnd, Vector& vHit);
    BOOL HitCheckCreatures(Vector& vPosition, CWalkHitInfo* pHitInfo);
    void Get2DDistance(Vector& vFrom, Vector& vTo);
    Vector ClipCamera(Vector& vPosition);
    float GetDesiredCameraHeight(Vector vPosition, BOOL bFollow);
    Vector GetCameraPosition(Vector vPosition, BOOL bInstant);
    void OrbitCam(float fTurn, float fLook);
    void FinishOrbitCam(float fDegrees);
    void SetDefaultCamPosition(BOOL bInstant);
    void HandleInput(float fMoveX, float fMoveY, const CActionTrigger* pTrigger, float fTimeStep);
    void Activate(CCameraParameters* pParameters, CAurObject* pCamera, CAurObject* pTarget, BOOL bReset);

    // PC 0x004F2090
    void SetTarget(CAurObject* pTarget)
    {
        m_pTarget = NULL;
        m_pTarget = pTarget;
    }
    SafePointer<CAurObject> m_pTarget;      // +56
    CAurObject* m_pCamera;                  // +60
    float m_fTargetHeight;                  // +64, added to the position of the target
    float m_fHeightOffset;                  // +68
    Vector m_vTargetPosition;               // +72
    Vector m_vLastTargetPosition;           // +84
    Vector m_vReserved96;                   // +96, not named yet
    Vector m_vTargetDirection;              // +108
    Vector m_vLastTargetDirection;          // +120
    int m_nReserved132;                     // +132, not named yet
    BOOL m_bFixedHeight;                     // +136, the camera keeps to the ground, not to the target
    float m_fDesiredHeight;                 // +140
    float m_fHeight;                        // +144
    float m_fDesiredDistance;               // +148
    float m_fDistance;                      // +152
    float m_fYaw;                           // +156
    float m_fPitch;                         // +160
    int m_nReserved164;                     // +164, not named yet
    float m_fFollowDelay;                   // +168
    float m_fTurn;                          // +172, the input of the frame
    float m_fLook;                          // +176
    float m_fLastTurn;                      // +180, the input of the last frame
    float m_fLastLook;                      // +184
    float m_fOrbitSpeed;                    // +188
    float m_fOrbitDirection;                // +192
    float m_fGroundHeight;                  // +196, under the target
    float m_fCameraGroundHeight;            // +200
    float m_fMinDistance;                   // +204
    Vector m_vCameraOffset;                 // +208, from the target to the camera
    float m_fClipDistance;                  // +220
    BOOL m_bOrbiting;                        // +224
    BOOL m_bTargetMoving;                    // +228
    BOOL m_bClipped;                         // +232
    BOOL m_bTargetStrafing;                  // +236
    int m_nReserved240;                     // +240, not named yet
    CCameraParameters* m_pParameters;       // +244
    int m_nReserved248;                     // +248, not named yet
    int m_nOrbitTarget;                     // +252, 1 turn to the selected object, 2 turn behind the player
    Vector m_vOrbitPosition;                // +256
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

#endif

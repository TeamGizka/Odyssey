#ifndef _CBEHAVIOURCAMERA_H_
#define _CBEHAVIOURCAMERA_H_

#include "exobase.h"
#include "../Aurora/aurbehavior.h"
#include "cobjectid.h"
#include "cgameobject.h"

class CActionTrigger;

class CAurPart;
class CCutsceneCamera;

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

//
#define CAMERA_SHAKE_PERIOD             (TWO_PI / 30.0f)
#define CAMERA_SHAKE_ANGLE              (20.0f * DEG_TO_RAD)

//
#define CAMERA_BLEND_LINEAR             0
#define CAMERA_BLEND_SINE               1
#define CAMERA_BLEND_SQUARE             2
#define CAMERA_BLEND_SQUARE_ROOT        3

//
//
//
//
//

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
    int m_nDelay;                           // +4
    int m_nDuration;                        // +8
};

//
//
//
//
//
//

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

    CCameraShake m_cShake;                          // +20
    float m_fShakePitch;                            // +32
    float m_fShakeYaw;                              // +36
    CCamTransitionManager* m_pTransitionManager;    // +40
    Vector m_vVelocity;                             // +44
};

//
//
//
//
//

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
    float GetPitch(float fTimeStep, float fLook, float fPitch);
    float GetYaw(float fTimeStep, float fTurn, float fYaw);

    void SetTarget(CAurObject* pTarget)
    {
        m_pTarget = NULL;
        m_pTarget = pTarget;
    }
    CAurObject* m_pTarget;                  // +56
    CAurObject* m_pCamera;                  // +60
    float m_fPitch;                         // +64
    float m_fYaw;                           // +68
    float m_fLastTurn;                      // +72
    float m_fLastLook;                      // +76
    BOOL m_bActive;                         // +80
};

//
//
//
//
//

class CFlyCamera : public CBehaviourCamera
{
public:
    CFlyCamera(CAurObject* pCamera, CAurObject* pTarget);
    virtual ~CFlyCamera();

    virtual int Control(float fTime);
    // PC 0x0041E820
    virtual int GetType()
    {
        return BEHAVIOUR_TYPE_FIXED_CAMERA;
    }

    void HandleInput(float fMoveForward, float fMoveSide, float fTurn, float fLook, float fTimeStep);
    void Activate(float fYaw, float fPitch);

    void SetTarget(CAurObject* pTarget)
    {
        m_pTarget = NULL;
        m_pTarget = pTarget;
    }
    CAurObject* m_pTarget;                  // +56
    CAurObject* m_pCamera;                  // +60
    float m_fPitch;                         // +64
    float m_fYaw;                           // +68
    BOOL m_bMoveVertical;                   // +72
};

//
//
//
//
//
//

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
    float m_fTargetHeight;                  // +64
    float m_fHeightOffset;                  // +68
    Vector m_vTargetPosition;               // +72
    Vector m_vLastTargetPosition;           // +84
    Vector m_vNearWallPosition;             // +96
    Vector m_vTargetDirection;              // +108
    Vector m_vLastTargetDirection;          // +120
    BOOL m_bFirstUpdate;                    // +132
    BOOL m_bFixedHeight;                    // +136
    float m_fDesiredHeight;                 // +140
    float m_fHeight;                        // +144
    float m_fDesiredDistance;               // +148
    float m_fDistance;                      // +152
    float m_fYaw;                           // +156
    float m_fPitch;                         // +160
    BOOL m_bAutoPitch;                      // +164
    float m_fFollowDelay;                   // +168
    float m_fTurn;                          // +172
    float m_fLook;                          // +176
    float m_fLastTurn;                      // +180
    float m_fLastLook;                      // +184
    float m_fOrbitSpeed;                    // +188
    float m_fOrbitDirection;                // +192
    float m_fGroundHeight;                  // +196
    float m_fCameraGroundHeight;            // +200
    float m_fMinDistance;                   // +204
    Vector m_vCameraOffset;                 // +208
    float m_fClipDistance;                  // +220
    BOOL m_bOrbiting;                       // +224
    BOOL m_bTargetMoving;                   // +228
    BOOL m_bClipped;                        // +232
    BOOL m_bTargetStrafing;                 // +236
    BOOL m_bReset;                          // +240
    CCameraParameters* m_pParameters;       // +244
    BOOL m_bPlayerIdle;                     // +248
    int m_nOrbitTarget;                     // +252
    Vector m_vOrbitPosition;                // +256
};

//
//
//
//
//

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
    Vector m_vLastPosition;                 // +68
    Vector m_vLastTargetPosition;           // +80
    Vector m_vTargetPosition;               // +92
    float m_fTargetHeight;                  // +104
    float m_fDistance;                      // +108
    float m_fYaw;                           // +112
    float m_fPitch;                         // +116
    float m_fTimeStep;                      // +120
    Vector m_vTargetDirection;              // +124
    CCameraParameters* m_pParameters;       // +136
    CBezierTrack* m_pTrack;                 // +140
};

//
//
//
//
//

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
    Vector m_vPosition;                     // +68
    BOOL m_bActive;                         // +80
    int m_nBlendTime;                       // +84
    int m_nBlendType;                       // +88
    float m_fElapsed;                       // +92
    float m_fDuration;                      // +96
    Vector m_vMove;                         // +100
    Vector m_vTargetMove;                   // +112
    Vector m_vTargetPosition;               // +124
    float m_fTargetHeight;                  // +136
    float m_fYaw;                           // +140
    float m_fPitch;                         // +144
    BOOL m_bToHeadCam;                      // +148
    BOOL m_bFadeTarget;                     // +152
    CBezierTrack* m_pTrack;                 // +156
};

#endif

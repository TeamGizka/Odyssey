#ifndef _CCAMERAKINGDOM_H_
#define _CCAMERAKINGDOM_H_

#include "cbehaviourcamera.h"

class CWalkHitInfo;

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
    float Get2DDistance(Vector& vFrom, Vector& vTo);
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

#endif

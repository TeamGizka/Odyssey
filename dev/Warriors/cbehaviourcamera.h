#ifndef _CBEHAVIOURCAMERA_H_
#define _CBEHAVIOURCAMERA_H_

#include "../Aurora/aurbehavior.h"
#include "cobjectid.h"

class CAurCamera;

///////////////////////////////////////////////////////////////////////////////
//  CBehaviourCamera
//
//  The base of the camera behaviours: the declaration the script commands
//  need, virtual functions in table order.
///////////////////////////////////////////////////////////////////////////////

class CBehaviourCamera : public CAurBehavior
{
public:
    CBehaviourCamera(CAurObject* pObject);
    virtual ~CBehaviourCamera();

    virtual void UpdateShake(float fTimeStep);
    virtual void ResetPosition();

    void Shake(int nShakeType, int nDelay, int nDuration);
    BOOL IsShakeTimed() { return m_nShakeDelay == 0 && m_nShakeDuration != 0; }

    int m_nShakeType;                       // +20
    int m_nShakeDelay;                      // +24
    int m_nShakeDuration;                   // +28
    unsigned char m_pReserved32[24];        // +32, not named yet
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
    void TargetPosition(Vector vPosition, float fTime, int bPauseConversation);
    void TargetMidpoint(CObjectId oidTarget, CObjectId oidTarget2, float fTime, int bPauseConversation);
    void TargetObject(CObjectId oidTarget, float fTime, float fOffset, int nTrackStyle, int bPauseConversation);
    void ClearTarget(int bInstant);
    void MoveToPosition(Vector vPosition, float fOffset, float fTime, int bPauseConversation, int bSmooth);
    void MoveToObject(CObjectId oidTarget, float fOffset, float fTime, int bPauseConversation, int bSmooth);
    void OrbitPosition(Vector vPosition, float fSpeed);
    void OrbitObject(CObjectId oidTarget, float fSpeed);
    void StopOrbit();
    void Truck(float fDistance, float fTime, int bPauseConversation, int bSmooth);
    void Dolly(float fDistance, float fTime, int bPauseConversation, int bSmooth);
    void Boom(float fDistance, float fTime, int bPauseConversation, int bSmooth);
    void Pan(float fDegrees, float fTime, int bPauseConversation, int bInstant, int bSmooth);
    void Tilt(float fDegrees, float fTime, int bPauseConversation, int bSmooth);
    void Bank(float fDegrees, float fTime, int bPauseConversation, int bSmooth);
    void Zoom(float fAmount, float fTime, int bPauseConversation, int bSmooth);
    void SetZoom(float fValue, float fTime, int bPauseConversation, int bSmooth);
    void Stop();
    void SetOrientation(Quaternion qOrientation, float fTime, int bPauseConversation);
    void LoadCameraWaypoint(CObjectId oidCameraWaypoint, float fTime, int bQueued, int bSmooth);
    int DialogShotCamera(unsigned char nShotType, unsigned char nShotLength, unsigned char nEmphasis, float fHeight, int bReactive, CObjectId oidSpeaker, CObjectId oidListener, int nMode, int nSide);
    Vector GetYawPitchRoll();
    CObjectId GetSpeaker();
    CObjectId GetListener();

    CAurCamera* m_pCamera;                  // +56
    unsigned char m_pReserved60[360];       // +60, not named yet
    float m_fViewAngle;                     // +420, the view angle the cutscene restores
    unsigned char m_pReserved424[24];       // +424, not named yet
    int m_nCameraMode;                      // +448
    unsigned char m_pReserved452[76];       // +452, not named yet
    int m_nDialogSide;                      // +528
    unsigned char m_pReserved532[108];      // +532, not named yet
};

#endif

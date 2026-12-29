#ifndef _CPLAYERCONTROL_H_
#define _CPLAYERCONTROL_H_

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "cobjectid.h"

class CPlayerControlCamRelative;
class CCreature;
class CAurCamera;

///////////////////////////////////////////////////////////////////////////////
//  CPlayerControl
//  Moves the player with the stick (16 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPlayerControl
{
public:
    static const int WARDRIVE_FORWARD;
    static const int WARDRIVE_BACKWARD;
    static const int WARDRIVE_STRAFELEFT;
    static const int WARDRIVE_STRAFERIGHT;
    static const int WARDRIVE_TURN;
    static const int WARDRIVE_UP;
    static const int WARDRIVE_DOWN;

    CPlayerControl()
    {
        m_pPlayer = NULL;
        m_pCamera = NULL;
        m_bEnabled = FALSE;
    }
    CPlayerControl(CCreature* pPlayer, CAurCamera* pCamera);

    // PC 0x00611410
    virtual void SetPlayer(CCreature* pPlayer) { m_pPlayer = pPlayer; }
    // PC 0x00527F80
    virtual CCreature* GetPlayer() { return m_pPlayer; }
    virtual CPlayerControlCamRelative* AsCPlayerControlCamRelative() { return NULL; }
    virtual void UpDown(float fValue) {}
    virtual void LeftRight(float fValue) {}
    virtual void RunKey() {}
    virtual void MouseLeftRight(float fValue) {}
    virtual void MouseUpDown(float fValue) {}
    virtual int Control(float fTime) = 0;
    virtual void SetMaxSpeed(float fMaxSpeed) {}
    void SetEnabled(BOOL bEnabled);
    void Initialize();
    void SetCamera(CAurCamera* pCamera);

    CCreature* m_pPlayer;                   // +4
    CAurCamera* m_pCamera;                  // +8
    BOOL m_bEnabled;                         // +12
};

///////////////////////////////////////////////////////////////////////////////
//  CPlayerMoveState
//  Velocity and position of the player, the two halves of a Runge-Kutta step
//  (24 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPlayerMoveState
{
public:
    CPlayerMoveState() { m_vVelocity = m_vPosition = Vector(); }
    CPlayerMoveState(Vector vVelocity, Vector vPosition);

    Vector m_vVelocity;                     // +0
    Vector m_vPosition;                     // +12
};

///////////////////////////////////////////////////////////////////////////////
//  CPlayerControlCamRelative
//  Moves the player relative to the camera (164 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPlayerControlCamRelative : public CPlayerControl
{
public:
    CPlayerControlCamRelative();
    CPlayerControlCamRelative(const CObjectId& oidPlayer, CAurCamera* pCamera);

    // PC 0x0043F350
    virtual CPlayerControlCamRelative* AsCPlayerControlCamRelative() { return this; }
    virtual void UpDown(float fValue) { m_fUpDown = fValue; }  // PC 0x00463380
    // PC 0x0051B5A0
    virtual void LeftRight(float fValue) { m_fLeftRight = fValue; }
    virtual int Control(float fTime);
    virtual void SetMaxSpeed(float fMaxSpeed);
    virtual void SetPlayer(CObjectId oidPlayer) { m_oidPlayer = oidPlayer; }  // PC 0x00463390
    // PC 0x004633A0
    virtual const CObjectId& GetPlayerObjectId() { return m_oidPlayer; }

    void Clean();
    float GetMaxSpeed();
    float GetMaxAcceleration();
    Vector GetAcceleration(const Vector& vVelocity, const Vector& vDirection);
    int ControlExplore(float fTime);
    float GetAcceleration();
    void Init();
    void ResestInput();
    void SetAcceleration(float fAcceleration);

    float m_fUpDown;                        // +16, the input of the frame
    float m_fLeftRight;                     // +20
    int m_nReserved24;                      // +24, not named yet
    float m_fReserved28;                    // +28, not named yet
    float m_fReserved32;                    // +32, not named yet
    Vector m_vDirection;                    // +36, name inferred: where the stick points in the world
    Vector m_vReserved48;                   // +48, not named yet
    float m_fTurnSpeed;                     // +60, degrees a second
    float m_fTurnDirection;                 // +64, 1 or -1
    CPlayerMoveState m_cState;              // +68
    CPlayerMoveState m_cLastState;          // +92
    Vector m_vLastMoveInput;                // +116, the input of the last step
    CObjectId m_oidPlayer;                  // +128
    Vector m_vLastInput;                    // +132
    Vector m_vLastFacing;                   // +144, where the camera looked for the last input
    BOOL m_bCameraTransition;                // +156, the camera moves to its next behaviour
    BOOL m_bKeepFacing;                      // +160, name inferred: the input stays relative to m_vLastFacing
};

#endif

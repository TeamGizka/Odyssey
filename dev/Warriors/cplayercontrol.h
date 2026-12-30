#ifndef _CPLAYERCONTROL_H_
#define _CPLAYERCONTROL_H_

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "cobjectid.h"

class CPlayerControlCamRelative;
class CCreature;
class CAurCamera;

//
//
//
//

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
    virtual void SetPlayer(CCreature* pPlayer);
    // PC 0x00527F80
    virtual CCreature* GetPlayer() { return m_pPlayer; }
    virtual CPlayerControlCamRelative* AsCPlayerControlCamRelative() { return NULL; }
    virtual void UpDown(float fValue) {}
    virtual void LeftRight(float fValue) {}
    virtual void RunKey() {}
    virtual void MouseLeftRight(float fValue) {}
    virtual void MouseUpDown(float fValue) {}
    virtual BOOL Control(float fTime) = 0;
    virtual void SetMaxSpeed(float fMaxSpeed) {}
    void SetEnabled(BOOL bEnabled);
    void Initialize();
    void SetCamera(CAurCamera* pCamera);

    CCreature* m_pPlayer;                   // +4
    CAurCamera* m_pCamera;                  // +8
    BOOL m_bEnabled;                        // +12
};

//
//
//
//
//

class CPlayerMoveState
{
public:
    CPlayerMoveState() { m_vVelocity = m_vPosition = Vector(); }
    CPlayerMoveState(Vector vVelocity, Vector vPosition);

    Vector m_vVelocity;                     // +0
    Vector m_vPosition;                     // +12
};

//
//
//
//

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
    virtual BOOL Control(float fTime);
    virtual void SetMaxSpeed(float fMaxSpeed);
    virtual void SetPlayer(CObjectId oidPlayer) { m_oidPlayer = oidPlayer; }  // PC 0x00463390
    // PC 0x004633A0
    virtual const CObjectId& GetPlayerObjectId() { return m_oidPlayer; }

    void Init();
    float GetMaxSpeed();
    float GetMaxAcceleration();
    Vector GetAcceleration(const Vector& vVelocity, const Vector& vDirection);
    BOOL ControlExplore(float fTime);
    float GetAcceleration();
    //
    void ResestInput();
    void SetAcceleration(float fAcceleration);

    float m_fUpDown;                        // +16
    float m_fLeftRight;                     // +20
    BOOL m_bReversed;                       // +24
    float m_fNormalLeftRight;               // +28
    float m_fReversedLeftRight;             // +32
    Vector m_vDirection;                    // +36
    Vector m_vLastDirection;                // +48
    float m_fTurnSpeed;                     // +60
    float m_fTurnDirection;                 // +64
    CPlayerMoveState m_cState;              // +68
    CPlayerMoveState m_cLastState;          // +92
    Vector m_vLastMoveInput;                // +116
    CObjectId m_oidPlayer;                  // +128
    Vector m_vLastInput;                    // +132
    Vector m_vLastFacing;                   // +144
    BOOL m_bCameraTransition;               // +156
    BOOL m_bKeepFacing;                     // +160
};
extern const float COMBAT_FACING_ANGLE;
#endif

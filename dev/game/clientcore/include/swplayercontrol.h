#ifndef __SWPLAYERCONTROL_H__
#define __SWPLAYERCONTROL_H__

#define SWPLAYERCONTROL_TURN_EPSILON 0.1f
#define SWPLAYERCONTROL_STOP_SPEED 0.25
#define SWPLAYERCONTROL_FAST_SPEED 5000.0f
#define SWPLAYERCONTROL_FAST_DISPLACEMENT_SQUARED 0.001089f

#include "gameobjectarray.h"
#include <math.h>
#include "twodimarrays.h"
class CSWFeat;
class CSWRules;
class CTwoDimArrays;
class C2DA;
class CSWClass;
class CSWBaseItemArray;

extern CSWRules* g_pRules;

#include "twodimarray.h"
#include "exobase.h"
#include "math3d.h"
#include "SWAccelerationControlers.h"
#include "appmanager.h"
#include "clientexoapp.h"

class CAurCamera;

class CSWMGPhysicsState
{
public:
    CSWMGPhysicsState(const Vector& vValue = Vector(),  // PC 0x00617660 GOG 0x00617710 Xbox 0x0008EA00
                      const Vector& vRate = Vector())
    {
        m_vValue = vValue;
        m_vRate = vRate;
    }

    Vector m_vValue;
    Vector m_vRate;
};

#include "clientoptions.h"

class CSWPlayerControl
{
public:
    static const int SWDRIVE_FORWARD;
    static const int SWDRIVE_BACKWARD;
    static const int SWDRIVE_STRAFELEFT;
    static const int SWDRIVE_STRAFERIGHT;
    static const int SWDRIVE_TURN;
    static const int SWDRIVE_UP;
    static const int SWDRIVE_DOWN;
    CSWPlayerControl();
    CSWPlayerControl(unsigned long oidPlayer, CAurCamera* pCamera);
    // PC 0x005EE1C0 GOG 0x005EE1A0 Xbox 0x00149D70
    virtual void UpDown(float fValue)
    {
    }
    // PC 0x006CEEE0 GOG 0x006CEBE0 Xbox 0x0008F140
    virtual float GetUpDown()
    {
        return 0.0f;
    }
    // PC 0x005EE1C0 GOG 0x005EE1A0 Xbox 0x00149D70
    virtual void LeftRight(float fValue)
    {
    }
    // PC 0x006CEEE0 GOG 0x006CEBE0 Xbox 0x0008F140
    virtual float GetLeftRight()
    {
        return 0.0f;
    }

    virtual void SetPlayerWalking(BOOL bWalking)  // PC 0x005EE1C0 GOG 0x005EE1A0 Xbox 0x00149D70
    {
    }
    // PC 0x004065A0 GOG 0x00406570 Xbox 0x00316120
    virtual int GetPlayerWalking()
    {
        return 0;
    }
    // PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
    virtual void RunKey()
    {
    }
    // PC 0x006CEEE0 GOG 0x006CEBE0 Xbox 0x0008F140
    virtual float GetCurSpeed()
    {
        return 0.0f;
    }
    // PC 0x005EE1C0 GOG 0x005EE1A0 Xbox 0x00149D70
    virtual void MouseLeftRight(float fValue)
    {
    }
    // PC 0x005EE1C0 GOG 0x005EE1A0 Xbox 0x00149D70
    virtual void MouseUpDown(float fValue)
    {
    }
    // PC 0x006955A0 GOG 0x00695350 Xbox 0x0031ADD0
    virtual int Control(float fTimeStep)
    {
        return 0;
    }
    // PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
    virtual void ResetDriveAcceleration()
    {
    }

    CSWCCreature* GetPlayer()  // Xbox 0x0008ED90
    {
        return g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
            m_oidPlayer);
    }

#ifdef _XBOX
    int GetEnabled()
    {
        return m_bEnabled;
    }
#endif

    int Initialize();
    void SetEnabled(BOOL bEnabled);
    void SetPlayer(unsigned long oidPlayer);
    int SetCamera(CAurCamera* pCamera);

    unsigned long m_oidPlayer;
    CAurCamera* m_pCamera;
    BOOL m_bEnabled;
};

class CSWPlayerControlCamRelative : public CSWPlayerControl
{
public:
    CSWPlayerControlCamRelative();
    CSWPlayerControlCamRelative(unsigned long oidPlayer, CAurCamera* pCamera);
    void SetMaxSpeed(float fSpeed);
    void SetAcceleration(float fAcceleration);
#ifndef _XBOX
    void SetTurnVelocity(float fVelocity);
#endif
    // PC 0x006CEEF0 GOG 0x006CEBF0 Xbox 0x0008F150
    virtual void UpDown(float fValue)
    {
        m_fUpDown = fValue;
    }
    virtual float GetUpDown()  // PC 0x006CEF00 GOG 0x006CEC00 Xbox 0x0008F160
    {
        return m_fUpDown;
    }
    virtual void LeftRight(float fValue)  // PC 0x006CEF10 GOG 0x006CEC10 Xbox 0x0008F170
    {
        m_fLeftRight = fValue;
    }
    virtual float GetLeftRight()  // PC 0x006CEF20 GOG 0x006CEC20 Xbox 0x0008F180
    {
        return m_fLeftRight;
    }
    virtual void SetPlayerWalking(BOOL bWalking)  // PC 0x006CEF30 GOG 0x006CEC30 Xbox 0x0008F190
    {
        m_bPlayerWalking = bWalking;
    }
    virtual int GetPlayerWalking()  // PC 0x00406600 GOG 0x004065D0 Xbox 0x0015DF20
    {
        return m_bPlayerWalking;
    }
    virtual float GetCurSpeed()  // PC 0x006CEF40 GOG 0x006CEC40 Xbox 0x0008F1A0
    {
        float fForward = (float)fabs(m_stateB.m_vValue.m_fX);
        float fSideways = (float)fabs(m_stateB.m_vValue.m_fY);
        return fForward > fSideways ? fForward : fSideways;
    }
    virtual int Control(float fTimeStep);
    virtual void ResetDriveAcceleration();
    float GetAcceleration();

    void Init();
    float GetMaxSpeed();
    Vector GetAcceleration(CSWMGPhysicsState& state, const Vector& vTarget);

    float m_fUpDown;
    float m_fLeftRight;
    BOOL m_bPlayerWalking;
    Vector m_vFacing;
    Vector m_vDesiredFacing;
    float m_fTurnRate;
    float m_fMinTurnRate;
    float m_fMaxTurnRate;
    float m_fTurnDirection;
    CSWMGPhysicsState m_stateA;
    CSWMGPhysicsState m_stateB;
    Vector m_vTarget;
#ifndef _XBOX
    CSWRK4SplitAcceleration m_integrator;
#endif
};

#endif

#ifndef MOVEMENTCONTROLLER_H
#define MOVEMENTCONTROLLER_H

#include "../Shared/Math/Vector.h"
#include "cgameobject.h"
#include "pathfind.h"

class MovementAnimController;

enum
{
    MOVEMENT_MODE_NONE = 0,
    MOVEMENT_MODE_WALK = 1,
    MOVEMENT_MODE_RUN = 2,
    MOVEMENT_MODE_STOPPING = 3,
    MOVEMENT_MODE_TURNING = 4
};

class MovementController
{
public:
    MovementController();
    virtual ~MovementController();

    bool IsMoving() const;
    void SetCombatMovement(bool a_bCombatMovement);
    void SetMovementMode(int a_nMode);
    void SetDesiredDirection(const Math::Vector3f& a_vDirection);
    void Stop();

    Path* GetPath() const
    {
        return m_pPath;
    }
    int GetMovementMode() const
    {
        return m_nMovementMode;
    }
    bool GetDriveMode() const
    {
        return m_bDriveMode;
    }
    void SetActive(bool a_bActive)
    {
        m_bActive = a_bActive;
    }
    void ClearTarget()
    {
        m_oidTarget = INVALID_OBJECT_ID;
        m_bFollowTargetObject = false;
        m_vTargetPosition.x = 0.0f;
        m_vTargetPosition.y = 0.0f;
        m_vTargetPosition.z = 0.0f;
        m_bFaceTarget = false;
    }

    Path*                   m_pPath;
    Path*                   m_pPrimaryPath;
    Path*                   m_pSecondaryPath;
    bool                    m_bUsingSecondaryPath;
    PathRequest             m_PathRequest;
    MovementAnimController* m_pAnimController;
    bool                    m_bActive;
    bool                    m_bEnabled;
    bool                    m_bMoving;
    Math::Vector3f          m_vMoveDirection;
    Math::Vector3f          m_vDesiredDirection;
    Math::Vector3f          m_vOrientation;
    Math::Vector3f          m_vGroundNormal;
    Math::Vector3f          m_vTargetPosition;
    unsigned int            m_oidTarget;
    float                   m_fSpeedMultiplier;
    float                   m_fSlopeMultiplier;
    float                   m_fSpeedBonus;
    float                   m_fCurrentSpeed;
    float                   m_fTargetSpeed;
    float                   m_fRemainingDistance;
    unsigned short          m_nAppearanceType;
    int                     m_nMovementMode;
    bool                    m_bDriveMode;
    bool                    m_bHoldFacing;
    bool                    m_bRunning;
    bool                    m_bFollowTargetObject;
    bool                    m_bFaceTarget;
    bool                    m_bCombatMovement;
};

#endif

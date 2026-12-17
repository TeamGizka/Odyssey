#ifndef _CTARGETINGSYSTEM_H_
#define _CTARGETINGSYSTEM_H_

#include "exobase.h"
#include "cobjectid.h"

class CCreature;
class CGameObject;

///////////////////////////////////////////////////////////////////////////////
//  CTargetingSystem
//
//  The target a creature has selected and the visual effect that marks it.
///////////////////////////////////////////////////////////////////////////////

#define TARGET_VALIDITY_VALID   2

class CTargetingSystem
{
public:
    CTargetingSystem();

    void Init(CCreature* pCreature);
    void UnlockTarget();
    CObjectId GetMainCombatTarget();
    CObjectId GetBackgroundCombatTarget();
    int GetCombatTargetValidity(CCreature* pTarget, int bCheckRange);
    int LockTarget(CObjectId oidTarget);
    void SetMainCombatTarget(CObjectId oidTarget, int bForce);

    CObjectId m_oidTarget;                  // +0
    unsigned short m_nTargetType;           // +4
    int m_nReserved8;                       // +8, not named yet
    int m_nReserved12;                      // +12, not named yet
    int m_bTargetEffect;                    // +16
    int m_nReserved20;                      // +20, not named yet
    CObjectId m_oidLastTarget;              // +24
    int m_nReserved28;                      // +28, not named yet
    int m_nReserved32;                      // +32, not named yet
    int m_nReserved36;                      // +36, not named yet
    CCreature* m_pCreature;                 // +40
};

///////////////////////////////////////////////////////////////////////////////
//  CCreatureCollision
//
//  The combat collision state of a creature (48 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCreatureCollision
{
public:
    CCreatureCollision(CCreature* pCreature) : m_oidTarget(CObjectId::INVALID_OID)
    {
        m_pCreature = pCreature;
        m_bActive = FALSE;
        m_nHits = 0;
        m_nPart = -1;
        m_nDamage = 0;
        m_nAttack = 0;
        m_fTime = 0.0f;
        m_fDuration = 0.0f;
        m_fRadius = 0.0f;
        m_fHeight = 0.0f;
    }

    CCreature* m_pCreature;                 // +0
    CObjectId m_oidTarget;                  // +4
    int m_bActive;                          // +8
    int m_nHits;                            // +12
    int m_nPart;                            // +16
    int m_nDamage;                          // +20
    int m_nAttack;                          // +24
    int m_nReserved28;                      // +28, not named yet
    float m_fTime;                          // +32
    float m_fDuration;                      // +36
    float m_fRadius;                        // +40
    float m_fHeight;                        // +44
};

#endif

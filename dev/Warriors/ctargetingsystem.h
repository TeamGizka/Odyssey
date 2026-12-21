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

// The answers of GetCombatTargetValidity
#define TARGET_VALIDITY_NONE            0
#define TARGET_VALIDITY_OTHER_AREA      1
#define TARGET_VALIDITY_VALID           2
#define TARGET_VALIDITY_FRIENDLY        3
#define TARGET_VALIDITY_NEUTRAL         4
#define TARGET_VALIDITY_STEALTHED       5

// Which target the system holds
#define TARGET_TYPE_NONE                0
#define TARGET_TYPE_MAIN                1
#define TARGET_TYPE_BACKGROUND          2

// The targets a follower prefers
#define TARGET_CLASS_PLAYER_TARGET      1
#define TARGET_CLASS_OTHER              2

class CTargetingSystem
{
public:
    CTargetingSystem(); void SetTarget(CObjectId oidTarget, unsigned short nTargetType);

    void Init(CCreature* pCreature);
    BOOL UnlockTarget();
    BOOL HasLockedPlayer();
    CObjectId GetMainCombatTarget();
    CObjectId GetBackgroundCombatTarget();
    int GetCombatTargetValidity(CCreature* pTarget, int bCheckArea);
    BOOL LockTarget(CObjectId oidTarget);
    void SetMainCombatTarget(CObjectId oidTarget, int bForce);
    void SetBackgroundCombatTarget(CObjectId oidTarget);
    void SetHasCombatCookie(CObjectId oidTarget);
    void SetFavoredTargetClass(unsigned int nTargetClass);
    void VerifyTargetClass(int bClearTarget);
    void CheckForChangesInStatus();
    BOOL IsValidTargetClass(CCreature* pTarget);
    BOOL ShareSameCombatAreas(CCreature* pFirst, CCreature* pSecond);
    int IsValidSubAreaCombatTarget(CCreature* pTarget, int bCheckArea);
    void ResolveTargettingChanges();
    void FindNewTargetForPlayer(class CPlayerCreature* pPlayer);

    CObjectId m_oidTarget;                  // +0
    unsigned short m_nTargetType;           // +4
    int m_bStealthed;                       // +8
    int m_nReserved12;                      // +12, not named yet
    int m_bCombatCookie;                    // +16
    int m_nReserved20;                      // +20, not named yet
    CObjectId m_oidLastTarget;              // +24
    unsigned int m_nFavoredTargetClass;     // +28, TARGET_CLASS_
    int m_nTargetChangeDelay;               // +32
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

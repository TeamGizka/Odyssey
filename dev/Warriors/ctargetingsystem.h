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
#define TARGET_CLASS_NONE               0
#define TARGET_CLASS_PLAYER_TARGET      1
#define TARGET_CLASS_OTHER              2

class CTargetingSystem
{
public:
    CTargetingSystem();
    void SetTarget(CObjectId oidTarget, unsigned short nTargetType);

    void Init(CCreature* pCreature);
    BOOL VerifyTarget();
    BOOL SelectCombatTarget(BOOL bCheckArea);
    BOOL UnlockTarget();
    BOOL HasLockedPlayer();
    CObjectId GetMainCombatTarget();
    CObjectId GetBackgroundCombatTarget();
    int GetCombatTargetValidity(CCreature* pTarget, BOOL bCheckArea);
    BOOL LockTarget(CObjectId oidTarget);
    void SetMainCombatTarget(CObjectId oidTarget, BOOL bForce);
    void SetBackgroundCombatTarget(CObjectId oidTarget);
    void SetHasCombatCookie(CObjectId oidTarget);
    void SetFavoredTargetClass(unsigned long nTargetClass);
    void VerifyTargetClass(BOOL bClearTarget);
    void CheckForChangesInStatus();
    void CheckCombatCookie();
    BOOL IsValidTargetClass(CCreature* pTarget);
    BOOL ShareSameCombatAreas(CCreature* pFirst, CCreature* pSecond);
    int IsValidSubAreaCombatTarget(CCreature* pTarget, BOOL bCheckArea);
    void ResolveTargettingChanges();
    void FindNewTargetForPlayer(class CPlayerCreature* pPlayer);
    BOOL HasLockedTarget();
    BOOL IsCombatAlly(const CObjectId&, BOOL);
    void SetIsPlayerTarget(BOOL bIsPlayerTarget);

    CObjectId m_oidTarget;                  // +0
    unsigned short m_nTargetType;           // +4
    BOOL m_bStealthed;                       // +8
    int m_nReserved12;                      // +12, not named yet
    BOOL m_bCombatCookie;                    // +16
    int m_nReserved20;                      // +20, not named yet
    CObjectId m_oidLastTarget;              // +24
    unsigned int m_nFavoredTargetClass;     // +28, TARGET_CLASS_
    int m_nTargetChangeDelay;               // +32
    int m_nReserved36;                      // +36, not named yet
    CCreature* m_pCreature;                 // +40
};

#endif

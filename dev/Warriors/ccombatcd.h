#ifndef _CCOMBATCD_H_
#define _CCOMBATCD_H_

#include "exobase.h"
#include "cobjectid.h"

class CArtPlaceable;
class CCombat;
class CCreature;
class Vector;

#define COMBATCD_PLAYER_ENTRIES  15
#define COMBATCD_OTHER_ENTRIES   40

///////////////////////////////////////////////////////////////////////////////
//  CCombatCDElement
//
//  One attack that may still hit one target (32 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCombatCDElement
{
public:
    CCombatCDElement() { Init(); }

    // PC 0x00444EC0
    int Init()
    {
        m_oidAttacker = CObjectId::INVALID_ID;
        m_oidTarget = CObjectId::INVALID_ID;
        m_nAnimation = 0;
        m_nMove = -1;
        m_nStyle = 0;
        m_nStyleLevel = 1;
        m_bActive = FALSE;
        m_bEnabled = FALSE;
        return 0;
    }

    CObjectId m_oidAttacker;                // +0
    CObjectId m_oidTarget;                  // +4
    int m_nAnimation;                       // +8
    int m_nMove;                            // +12
    unsigned int m_nStyle;                  // +16
    unsigned char m_nStyleLevel;            // +20
    BOOL m_bActive;                          // +24
    BOOL m_bEnabled;                         // +28
};

///////////////////////////////////////////////////////////////////////////////
//  CCombatCD
//
//  The collision detection of the attacks in combat (1760 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCombatCD
{
public:
    CCombatCD(CCombat* pCombat);

    void Update();
    void StopCollisionCheck(CObjectId oidAttacker);
    void CollisionCheckAllInRange(CObjectId oidAttacker, int nAnimation, int nMove, unsigned long nStyle, unsigned char nStyleLevel);
    void AddPlayerCreatureToList(CObjectId oidAttacker, int nAnimation, int nMove, unsigned long nStyle, unsigned char nStyleLevel);
    void AddTargetsToList(CObjectId oidAttacker, unsigned long nTargets, CObjectId* pTargets, int nAnimation, int nMove, unsigned long nStyle, unsigned char nStyleLevel);
    void ResolvePendingPlayerCollisions();
    void ResolvePendingCreatureCollisions();
    void DoImpact(int nIndex, int nPart, CCombatCDElement* pElements);
    static CCombat* m_pCombatParent;
    static void ApplyAllDamageEffects(int nIndex, CCombatCDElement* pElements, const Vector& vPosition, BOOL bFacing, int nPart);
    static void ApplyAllDamageEffectsWork(const CObjectId& oidAttacker, const CObjectId& oidTarget, int nAnimation, int nStyle, int nMove, BOOL bDamage, const Vector& vPosition, BOOL bFacing, int nPart, int nDamageReaction, int nUnused, BOOL bNoArmor);
    static BOOL CheckFactionValidity(CCreature* pAttacker, CCreature* pTarget, int nAnimation, int nStyle, int nMove);
    static void ResolveKnockbackEffect(CCreature* pAttacker, CCreature* pTarget, int nAnimation, int nStyle);
    static void PlayBlockOrHitSound(CCreature* pTarget, CCreature* pAttacker, int nAnimation, unsigned long nStyle, BOOL bUnblockable);
    static void PlayPlaceableHitSound(CCreature* pAttacker, CArtPlaceable* pPlaceable, int nAnimation, unsigned long nStyle);
    void OutOfCombatCollisionCheck(CObjectId oidObject);

    CCombatCDElement m_aPlayerElements[COMBATCD_PLAYER_ENTRIES]; // +0
    CCombatCDElement m_aOtherElements[COMBATCD_OTHER_ENTRIES]; // +480
};

#endif

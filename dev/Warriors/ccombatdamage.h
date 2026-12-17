#ifndef _CCOMBATDAMAGE_H_
#define _CCOMBATDAMAGE_H_

#include "exobase.h"
#include "cobjectid.h"

class CCreature;

// The damage animations of a creature (the heavy one follows the light one)
#define DAMAGE_ANIMATION_TYPE_HIT           1
#define DAMAGE_ANIMATION_TYPE_BLOCK         13
#define DAMAGE_ANIMATION_HEAVY              2
#define DAMAGE_ANIMATION_STAGGER            4
#define DAMAGE_ANIMATION_FLINCH             10
#define DAMAGE_ANIMATION_RECOIL             12
#define DAMAGE_ANIMATION_FRONT              14
#define DAMAGE_ANIMATION_BACK               18
#define DAMAGE_ANIMATION_LEFT               22
#define DAMAGE_ANIMATION_RIGHT              26
#define DAMAGE_ANIMATION_BLOCK              72
#define DAMAGE_ANIMATION_BLOCK_FOCUS        73
#define DAMAGE_ANIMATION_BLOCK_LARGE        75
#define DAMAGE_ANIMATION_BLOCK_LARGE_FOCUS  76
#define DAMAGE_ANIMATION_KNOCKDOWN          158
#define DAMAGE_ANIMATION_KNOCKDOWN_BACK     162

///////////////////////////////////////////////////////////////////////////////
//  CKnockbackInfo
//
//  The knockback state of a creature (96 bytes).
///////////////////////////////////////////////////////////////////////////////

class CKnockbackInfo
{
public:
    CKnockbackInfo(CCreature* pCreature);

    void Clean();
    int ResolveOrientation(int bInstant);
    float GetTotalAnimLength();
    BOOL UseShortKnockback();
    void SetMoving(int bMoving);
    int ResolveKnockbackDirection(int nDirection);
    int ResolveKnockbackAnimation(int nAnimation);
    int ApplyKnockbackInRadius(float fRadius, int nDamage, int bAllies);

    unsigned char m_pReserved0[56];         // +0, not named yet
    CCreature* m_pCreature;                 // +56
    int m_nKnockbackType;                   // +60
    int m_nReserved64;                      // +64, not named yet
    int m_nGetUpAnimation;                  // +68
    int m_nKnockbackCount;                  // +72
    int m_nLandAnimation;                   // +76
    int m_bApplyKnockback;                  // +80
    int m_nReserved84;                      // +84, not named yet
    int m_bMoving;                          // +88
    int m_nReserved92;                      // +92, not named yet
};

#endif

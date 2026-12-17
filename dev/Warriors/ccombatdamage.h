#ifndef _CCOMBATDAMAGE_H_
#define _CCOMBATDAMAGE_H_

#include "exobase.h"
#include "cobjectid.h"

class CCreature;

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
    int m_nReserved80;                      // +80, not named yet
    int m_nReserved84;                      // +84, not named yet
    int m_bMoving;                          // +88
    int m_nReserved92;                      // +92, not named yet
};

#endif

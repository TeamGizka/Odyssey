#ifndef _CSTYLEANIMSTORAGE_H_
#define _CSTYLEANIMSTORAGE_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  CAnimMoveStorage
//
//  One animation of a style (204 bytes): a row of the style's animation
//  table (the *as.2da columns), loaded from the animation array image.
///////////////////////////////////////////////////////////////////////////////

class CAnimMoveStorage
{
public:
    CAnimMoveStorage();
    // PC 0x0046A510
    ~CAnimMoveStorage() {}

    CExoString m_sAnim;                     // +0, anim
    float m_fAnimSpeed;                     // +12, animspeed
    float m_fMinRange;                      // +16, minrange
    float m_fMaxRange;                      // +20, maxrange
    int m_nHealthDamage;                    // +24, hdamage
    int m_nChiDamage;                       // +28, cdamage
    int m_nFocusDamage;                     // +32, fdamage
    int m_nDrunkDamage;                     // +36, ddamage
    int m_nEnergyDamage;                    // +40, edamage
    CExoString m_sSwingSound;               // +44, swingsound
    int m_nHitSound;                        // +56, hitsound
    int m_nActiveParts;                     // +60, activeparts
    int m_nAIMoveType;                      // +64, aimovetype
    int m_nContinueAnim;                    // +68, continueanim
    int m_nRefractTime;                     // +72, refracttime
    int m_nTimeBuffer;                      // +76, timebuffer
    int m_nSpellId;                         // +80, spellid
    CResRef m_cImpactScript;                // +84, impactscript
    CExoString m_sReserved100;              // +100, not named yet
    int m_nNextMove;                        // +112, -1 when the move ends a chain
    float m_fEffectDuration;                // +116
    int m_nEffectParameter;                 // +120
    int m_nImpactEffect;                    // +124
    int m_nImpactCrust;                     // +128
    int m_nCrustEffect;                     // +132
    int m_bBreaksSlam;                      // +136
    int m_nWeaponStreak;                    // +140, the streak of the weapon during the move
    float m_fReserved144;                   // +144, not named yet
    int m_nReserved148;                     // +148, not named yet
    int m_nReserved152;                     // +152, not named yet
    int m_bUninterruptible; int m_bFixedSpeed; unsigned char m_pReserved164[24]; int m_bIgnoreTimeFactor; int m_nCameraBehavior; // +156, +160 (the style does not change the speed), +188, +192, no damage animation cuts it off; +160 not named yet
    int m_nDamageReaction;                  // +196
    int m_nKnockback;                       // +200
};

///////////////////////////////////////////////////////////////////////////////
//  CStyleAnimStorage
//
//  The animations of a style; a style that uses the shared animations
//  numbers its own after them.
///////////////////////////////////////////////////////////////////////////////

class CStyleAnimStorage
{
public:
    CStyleAnimStorage(int nStyle, int bUseShared);
    ~CStyleAnimStorage();

    CAnimMoveStorage* GetMoveByIndex(int nIndex);
    int LoadAnimArrayImage(unsigned char* pImage);

    CAnimMoveStorage* m_pMoves;             // +0
    int m_nNumMoves;                        // +4
    int m_nStyle;                           // +8
    int m_bUseShared;                       // +12
};

#endif

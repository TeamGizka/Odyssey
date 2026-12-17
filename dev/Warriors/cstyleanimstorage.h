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
    ~CAnimMoveStorage();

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
    int m_nReserved116;                     // +116, not named yet
    int m_nReserved120;                     // +120, not named yet
    int m_nReserved124;                     // +124, not named yet
    int m_nReserved128;                     // +128, not named yet
    int m_nReserved132;                     // +132, not named yet
    int m_bBreaksSlam;                      // +136
    int m_nReserved140;                     // +140, not named yet
    float m_fReserved144;                   // +144, not named yet
    int m_nReserved148;                     // +148, not named yet
    int m_nReserved152;                     // +152, not named yet
    unsigned char m_pReserved156[48];       // +156, not named yet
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

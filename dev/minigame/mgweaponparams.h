#ifndef _MGWEAPONPARAMS_H_
#define _MGWEAPONPARAMS_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  CMGWeaponParams
//
//  One row of the weapon table of the mini-game (132 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGWeaponParams
{
public:
    unsigned char m_pReserved0[80];         // +0, not named yet
    float m_fFireRate;                      // +80
    unsigned char m_pReserved84[48];        // +84, not named yet
};

#endif

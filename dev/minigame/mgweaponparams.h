#ifndef _MGWEAPONPARAMS_H_
#define _MGWEAPONPARAMS_H_

#include "exobase.h"

// The kinds of weapon, by the pool that holds their projectiles
enum CMGWeaponType
{
    MG_WEAPONTYPE_AIRROCKET = 0,
    MG_WEAPONTYPE_GROUNDROCKET = 1,
    MG_WEAPONTYPE_BOMB = 2,
    MG_WEAPONTYPE_FLAK = 3,
    MG_WEAPONTYPE_BARREL = 4,
    MG_WEAPONTYPE_MINE = 5,
    MG_WEAPONTYPE_HOMING = 7,
    MG_WEAPONTYPE_TRACKING = 8,
    MG_WEAPONTYPE_DAMAGEOVERTIME = 9,
    MG_WEAPONTYPE_FREEZE = 11,
    MG_WEAPONTYPE_HEALTHDRAIN = 12,
    MG_WEAPONTYPE_STRAIGHTROCKET = 13
};

///////////////////////////////////////////////////////////////////////////////
//  CMGWeaponParams
//
//  One row of the weapon table of the mini-game (132 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGWeaponParams
{
public:
    CExoString m_sModel;                    // +0
    int m_nWeaponDamage;                    // +12
    int m_nAreaDamage;                      // +16
    float m_fSpeed;                         // +20
    int m_nHitPoints;                       // +24
    int m_nPoints;                          // +28
    unsigned char m_pReserved32[24];        // +32, not named yet
    CExoString m_sExplosion;                // +56
    int m_nType;                            // +68, CMGWeaponType
    unsigned char m_pReserved72[8];         // +72, not named yet
    float m_fFireRate;                      // +80
    unsigned char m_pReserved84[32];        // +84, not named yet
    float m_fScale;                         // +116
    unsigned char m_pReserved120[12];       // +120, not named yet
};

#endif

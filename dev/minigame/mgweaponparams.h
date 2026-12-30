#ifndef _MGWEAPONPARAMS_H_
#define _MGWEAPONPARAMS_H_

#include "exobase.h"

#define MGWEAPON_NONE                   -1

#define MGWEAPONSTYLE_AIR               0
#define MGWEAPONSTYLE_GROUND            1

// The kinds of weapon, by the pool that holds their projectiles
enum CMGWeaponType
{
    MG_WEAPONTYPE_AIRROCKET = 0,
    MG_WEAPONTYPE_GROUNDROCKET = 1,
    MG_WEAPONTYPE_BOMB = 2,
    MG_WEAPONTYPE_FLAK = 3,
    MG_WEAPONTYPE_BARREL = 4,
    MG_WEAPONTYPE_MINE = 5,
    MG_WEAPONTYPE_EXPLOSION = 6,
    MG_WEAPONTYPE_HOMING = 7,
    MG_WEAPONTYPE_TRACKING = 8,
    MG_WEAPONTYPE_DAMAGEOVERTIME = 9,
    MG_WEAPONTYPE_INVISIBILITY = 10,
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
    float m_fDuration;                      // +12
    float m_fAcceleration;                  // +16
    float m_fSpeed;                         // +20
    int m_nHitPoints;                       // +24
    int m_nHitDamage;                       // +28
    CExoString m_sDeathSound;               // +32
    CExoString m_sFireSound;                // +44
    CExoString m_sExplosion;                // +56
    int m_nType;                            // +68, CMGWeaponType
    int m_nScorePoints;                     // +72
    BOOL m_bSpread;                         // +76
    float m_fFireRate;                      // +80
    int m_nRapidFire;                    // +84, 1: starts at a place of the time line
    CExoString m_sExplosionType;                     // +88
    CResRef m_cResRef;                      // +100, column 18
    float m_fScale;                         // +116
    STRREF m_nNameStrRef;                     // +120
    int m_nChiCost;                         // +124
    int m_nDescStrRef;                        // +128
};

#endif

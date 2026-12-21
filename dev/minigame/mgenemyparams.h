#ifndef _MGENEMYPARAMS_H_
#define _MGENEMYPARAMS_H_

#include "exobase.h"
#include "mgobject.h"

///////////////////////////////////////////////////////////////////////////////
//  CMGEnemyParams
//
//  One row of the enemy table of the mini-game (84 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGEnemyParams
{
public:
    CExoString m_sModel;                    // +0
    int m_nHitPoints;                       // +12
    int m_nPoints;                          // +16
    int m_nOrientation;                     // +20, how the model turns to its course
    CMGWeaponDef m_nPrimaryWeapon;          // +24
    CMGWeaponDef m_nSecondaryWeapon;        // +28
    CExoString m_sDeathSound;               // +32
    unsigned char m_pReserved44[4];         // +44, not named yet
    int m_nAllegiancePoints;                // +48
    CExoString m_sExplosion;                // +52
    float m_fScale;                         // +64
    CExoString m_sAmbientSound;             // +68
    CMGElement m_eElement;                  // +80
};

#endif

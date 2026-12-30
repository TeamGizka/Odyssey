#ifndef _MGENEMYPARAMS_H_
#define _MGENEMYPARAMS_H_

#include "exobase.h"
#include "mgobject.h"

//
//
//
//
//

class CMGEnemyParams
{
public:
    CExoString m_sModel;                    // +0
    int m_nHitPoints;                       // +12
    int m_nHitDamage;                       // +16
    int m_nOrientation;                     // +20
    CMGWeaponDef m_nPrimaryWeapon;          // +24
    CMGWeaponDef m_nSecondaryWeapon;        // +28
    CExoString m_sDeathSound;               // +32
    int m_nScorePoints;                     // +44
    int m_nAllegiancePoints;                // +48
    CExoString m_sExplosion;                // +52
    float m_fScale;                         // +64
    CExoString m_sAmbientSound;             // +68
    CMGElement m_eElement;                  // +80
};

#endif

#ifndef _CPROJECTILE_H_
#define _CPROJECTILE_H_

#include "cgameobject.h"

///////////////////////////////////////////////////////////////////////////////
//  CProjectile
//
//  A projectile in flight: the declaration the creature needs.
///////////////////////////////////////////////////////////////////////////////

class CProjectile : public CGameObject
{
public:
    CProjectile();

    void EndCurrentBehavior();

    virtual void CreateStaticCResObject();

    unsigned char m_pReserved64[704];       // +64, not named yet
    CAnimBase* m_pAnimBase;                 // +768
    unsigned char m_pReserved772[112];      // +772, not named yet
    CObjectId m_oidCreator;                 // +884
    unsigned char m_pReserved888[44];       // +888, not named yet
    float m_fTimeFactor;                    // +932
    unsigned char m_pReserved936[8];        // +936, not named yet
};

#endif

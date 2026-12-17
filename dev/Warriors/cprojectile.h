#ifndef _CPROJECTILE_H_
#define _CPROJECTILE_H_

#include "cgameobject.h"

///////////////////////////////////////////////////////////////////////////////
//  CProjectile
//
//  A projectile in flight: the declaration the creature needs.
///////////////////////////////////////////////////////////////////////////////

// The behaviours a projectile resolves from projectilebehaviors.2da
#define PROJECTILE_BEHAVIOR_STAT_BATTERY 7

class CProjectile : public CGameObject
{
public:
    CProjectile();

    void EndCurrentBehavior();
    int ResolveBehaviors(int nBehavior, const CObjectId& oidOwner, const CObjectId& oidTarget, float fStartSpeed, float fEndSpeed);

    virtual void CreateStaticCResObject();

    unsigned char m_pReserved64[684];       // +64, not named yet
    CObjectId m_oidHitObject;               // +748
    unsigned char m_pReserved752[12];       // +752, not named yet
    CObjectId m_oidTarget;                  // +764
    CAnimBase* m_pAnimBase;                 // +768
    unsigned char m_pReserved772[112];      // +772, not named yet
    CObjectId m_oidCreator;                 // +884
    CObjectId m_oidLastHit;                 // +888
    CObjectId m_oidLastBounce;              // +892
    unsigned char m_pReserved896[8];        // +896, not named yet
    CGameEffect* m_pImpactEffect;           // +904
    unsigned char m_pReserved908[24];       // +908, not named yet
    float m_fTimeFactor;                    // +932
    unsigned char m_pReserved936[8];        // +936, not named yet
};

#endif

#ifndef CCREATURE_H
#define CCREATURE_H

#include "cobject.h"

class CCCreature : public CCObject
{
public:
    int GetAttackRecoveryAnimation();
    int GetRecoveryAnimation();

    unsigned char m_aCreatureState[916];
    bool          m_bIsHero;
};

class CCWaypoint : public CCObject
{
public:
    unsigned char m_aWaypointState[428];
    void*         m_pMapNote;
};

class CCPlaceable : public CCObject
{
};

enum
{
    PROJECTILE_STATE_FIRED = 2
};

class CCProjectile : public CCObject
{
public:
    unsigned char m_aProjectileState[8];
    int           m_nState;
    unsigned char m_aFlightState[110];
    bool          m_bNotifyOwner;
};

#endif // CCREATURE_H

#ifndef _CMGPLAYERSHIP_H_
#define _CMGPLAYERSHIP_H_

#include "mgobject.h"

class CActionTrigger;
class CResGFF;
class CResStruct;

///////////////////////////////////////////////////////////////////////////////
//  CMGPlayerShip
//
//  The ship of a player: the declaration the other objects need (664 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGPlayerShip : public CMGObject
{
public:
    virtual void HandleInputEvent(const CActionTrigger* pTrigger) = 0;
    virtual void Load(CResGFF* pGFF, CResStruct* pStruct) = 0;
    virtual void FireAir() = 0;
    virtual void FireGround() = 0;
    virtual void FireSpecial() = 0;
    virtual Vector GetReticlePosition() = 0;
    virtual void PlayDamageAnimation() = 0;
    virtual void ResetShield() = 0;

    void AddScorePoints(int nPoints);
    void PowerUp(unsigned int nType);
    void SetReticleScale(float fScale);
    void SetModelScale(float fScale);

    unsigned char m_pReserved212[44];       // +212, not named yet
    bool m_bDead;                           // +256
    unsigned char m_pReserved257[139];      // +257, not named yet
    CResRef m_cReticleResRef;               // +396
    unsigned char m_pReserved412[248];      // +412, not named yet
    int m_nLives;                           // +660
};

#endif

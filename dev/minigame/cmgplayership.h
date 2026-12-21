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

    unsigned char m_pReserved212[44];       // +212, not named yet
    bool m_bDead;                           // +256
    unsigned char m_pReserved257[407];      // +257, not named yet
};

#endif

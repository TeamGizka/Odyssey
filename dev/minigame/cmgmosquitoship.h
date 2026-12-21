#ifndef _CMGMOSQUITOSHIP_H_
#define _CMGMOSQUITOSHIP_H_

#include "cmgplayership.h"

///////////////////////////////////////////////////////////////////////////////
//  CMGMosquitoShip: the ship every mission of the mini-game flies (664 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGMosquitoShip : public CMGPlayerShip
{
public:
    CMGMosquitoShip();

    virtual void FireAir();
    virtual void FireGround();
    virtual void FireSpecial();
    virtual Vector GetReticlePosition();
};

#endif

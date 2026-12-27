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

    virtual CMGObject* GetNext() { return NULL; }
    virtual int FireAir();
    virtual int FireGround();
    virtual int FireSpecial();
    virtual Vector GetReticlePosition();
};

#endif

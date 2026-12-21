#ifndef _CMGPLAYERSHIP_H_
#define _CMGPLAYERSHIP_H_

#include "mgobject.h"

///////////////////////////////////////////////////////////////////////////////
//  CMGPlayerShip
//
//  The ship of a player: the declaration the enemies need (664 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGPlayerShip : public CMGObject
{
public:
    unsigned char m_pReserved212[44];       // +212, not named yet
    bool m_bDead;                           // +256
    unsigned char m_pReserved257[407];      // +257, not named yet
};

#endif

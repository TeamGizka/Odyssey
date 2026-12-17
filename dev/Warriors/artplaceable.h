#ifndef _ARTPLACEABLE_H_
#define _ARTPLACEABLE_H_

#include "cgameobject.h"

class CTriggerList;

///////////////////////////////////////////////////////////////////////////////
//  CArtPlaceable
//
//  A placeable object of an area (1448 bytes): the declaration the creature
//  needs.
///////////////////////////////////////////////////////////////////////////////

class CArtPlaceable : public CGameObject
{
public:
    unsigned char m_pReserved64[1212];      // +64, not named yet
    CTriggerList* m_pTriggerList;           // +1276
    unsigned char m_pReserved1280[168];     // +1280, not named yet
};

#endif

#ifndef _CARTPLACEABLE_H_
#define _CARTPLACEABLE_H_

#include "cgameobject.h"

///////////////////////////////////////////////////////////////////////////////
//  CArtPlaceable
//
//  A placeable object (1448 bytes): the declaration the script commands need.
///////////////////////////////////////////////////////////////////////////////

class CArtPlaceable : public CGameObject
{
public:
    int CanUse(char* sUse);
    const CExoString& GetState();
    void CastSpell(int nSpellId, Vector vSourcePosition, CObjectId oidTarget, int nEffect, int nEffectParameter);
};

#endif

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
    static void RelinquishInput();
    int CanUse(char* sUse);
    const CExoString& GetState();
    const CExoString& GetPreviousState();
    const CExoString& GetUse(int bFirst);
    int Use(char* sUse, unsigned long oidUser, int bForce);
    void CastSpell(int nSpellId, Vector vSourcePosition, CObjectId oidTarget, int nEffect, int nEffectParameter);

    unsigned char m_pReserved64[1216];      // +64, not named yet
    int m_bTransparent;                     // +1280
};

#endif

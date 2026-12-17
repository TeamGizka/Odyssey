#ifndef _CAMULET_H_
#define _CAMULET_H_

#include "exobase.h"

class CPlayerCreature;

///////////////////////////////////////////////////////////////////////////////
//  CAmulet
//
//  The amulet of the player and the gems set in it: the declaration the
//  player creature needs (68 bytes); members not declared yet.
///////////////////////////////////////////////////////////////////////////////

class CAmulet
{
public:
    CAmulet();
    virtual ~CAmulet();

    void SetState(int nState);
    int GetGemCount(int nGem);

    unsigned char m_pData[64];
};

#endif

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

// the gem slots of the amulet
#define AMULET_NUM_SLOTS 10

class CGem;

class CAmulet
{
public:
    CAmulet();
    virtual ~CAmulet();

    void SetState(int nState);
    int GetGemCount(int nGem);
    void SetGem(CGem* pGem, int nSlot);

    unsigned char m_pReserved4[24];         // +4, not named yet
    CGem* m_pGems[AMULET_NUM_SLOTS];        // +28
};

#endif

#ifndef _CCAMPAIGN_H_
#define _CCAMPAIGN_H_

#include "exobase.h"
#include "cobjectstorage.h"

class CPlayerCreature;

///////////////////////////////////////////////////////////////////////////////
//  CCampaign
//
//  The running campaign: the declaration the game objects need.
///////////////////////////////////////////////////////////////////////////////

class CCampaign : public CObjectStorage
{
public:
    CPlayerCreature* GetPlayerCreature();

    unsigned char m_pReserved268[224];      // +268, not named yet
    unsigned long m_nHexGridSize;           // +492
};

#endif

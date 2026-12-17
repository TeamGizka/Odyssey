#ifndef _CCAMPAIGN_H_
#define _CCAMPAIGN_H_

#include "exobase.h"
#include "cobjectstorage.h"

class CPlayerCreature;
class CArea;

///////////////////////////////////////////////////////////////////////////////
//  CCampaign
//
//  The running campaign: the declaration the game objects need.
///////////////////////////////////////////////////////////////////////////////

class CCampaign : public CObjectStorage
{
public:
    CPlayerCreature* GetPlayerCreature();
    CArea* GetActiveArea();

    unsigned char m_pReserved268[148];      // +268, not named yet
    int m_nReserved416;                     // +416, not named yet
    unsigned char m_pReserved420[72];       // +420, not named yet
    unsigned long m_nHexGridSize;           // +492
};

#endif

#ifndef _CFACTIONS_H_
#define _CFACTIONS_H_

#include "exobase.h"

// A reputation below this is hostile
#define REPUTATION_NEUTRAL              50

///////////////////////////////////////////////////////////////////////////////
//  CFactions
//
//  The reputations between the factions (20 bytes).
///////////////////////////////////////////////////////////////////////////////

class CFactions
{
public:
    unsigned char GetReputation(int nFaction, int nOtherFaction) const;
    void SetReputation(int nFaction, int nOtherFaction, unsigned char nReputation);
    void SaveOverrideList(class CResGFF* pGFF);
    void LoadOverrideList(class CResGFF* pGFF);

    unsigned char m_pReserved0[20];         // +0, not named yet
};

#endif

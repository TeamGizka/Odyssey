#ifndef _CPLAYERSTATS_H_
#define _CPLAYERSTATS_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  CPlayerStats
//
//  The statistics the player has improved: the declaration the player
//  creature needs (64 bytes); members not declared yet.
///////////////////////////////////////////////////////////////////////////////

class CPlayerStats
{
public:
    CPlayerStats();
    ~CPlayerStats();

    void RemoveEntry(unsigned long nEntry);
    BOOL AddEntry(unsigned long nEntry, int nValue);
    void IncrementDeathCounter(int nAppearance);

    unsigned char m_pData[60];
    int m_nRomance;                     // +60
};

#endif

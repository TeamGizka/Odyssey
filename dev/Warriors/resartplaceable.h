#ifndef _RESARTPLACEABLE_H_
#define _RESARTPLACEABLE_H_

#include "exoresman.h"

///////////////////////////////////////////////////////////////////////////////
//  CResArtPlaceable
//
//  The template resource of an art placeable.
///////////////////////////////////////////////////////////////////////////////

class CResArtPlaceable : public CRes
{
public:
    CResArtPlaceable();
    ~CResArtPlaceable();

    unsigned char m_pReserved[160 - sizeof(CRes)];  // not named yet
    int m_nAppearance;                      // +160
};

#endif

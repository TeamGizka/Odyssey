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
    unsigned char m_pReserved164[28];       // +164, not named yet
    int m_nUseType;                         // +192
    unsigned char m_pReserved196[88];       // +196, not named yet
    CResRef m_cConversation;                // +284
};

#endif

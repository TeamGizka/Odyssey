#ifndef _CSTYLEDESCRIPTOR_H_
#define _CSTYLEDESCRIPTOR_H_

#include "exobase.h"

#define STYLEMAPPING_NUM_SLOTS 10

///////////////////////////////////////////////////////////////////////////////
//  CStyleMapping
//
//  The styles mapped to the style slots of the player.
///////////////////////////////////////////////////////////////////////////////

class CStyleMapping
{
public:
    CStyleMapping();

    int m_anStyle[STYLEMAPPING_NUM_SLOTS];  // +0
    int m_nCurrentSlot;                     // +40
};

#endif

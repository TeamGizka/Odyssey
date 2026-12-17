#ifndef _CDTREE_H_
#define _CDTREE_H_

#include "exobase.h"

class Part;

///////////////////////////////////////////////////////////////////////////////
//  CCdTree
//
//  The collision parts of a model (44 bytes): the declaration the creature
//  needs.
///////////////////////////////////////////////////////////////////////////////

class CCdTree
{
public:
    CCdTree();
    virtual ~CCdTree();

    unsigned char m_pReserved4[16];         // +4, not named yet
    Part** m_ppParts;                       // +20
    unsigned char m_pReserved24[20];        // +24, not named yet
};

#endif

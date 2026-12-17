#ifndef _CFOCUS_H_
#define _CFOCUS_H_

#include "exobase.h"

class CCreature;

///////////////////////////////////////////////////////////////////////////////
//  CFocus
//
//  The focus (slow time) state of a creature: the declaration the creature
//  needs (52 bytes); members not declared yet.
///////////////////////////////////////////////////////////////////////////////

class CFocus
{
public:
    CFocus();
    virtual ~CFocus();

    unsigned char m_pData[48];
};

#endif

#ifndef _CANIMBASEHEAD_H_
#define _CANIMBASEHEAD_H_

#include "canimbase.h"

///////////////////////////////////////////////////////////////////////////////
//  CAnimBaseHead
//
//  The animated models of a creature with a separate head (152 bytes): the
//  declaration the creature needs.
///////////////////////////////////////////////////////////////////////////////

class CAnimBaseHead : public CAnimBaseCreature
{
public:
    CAnimBaseHead();
    virtual ~CAnimBaseHead();

    unsigned char m_pReserved104[48];       // +104, not named yet
};

#endif

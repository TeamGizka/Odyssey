#ifndef _CHINT_H_
#define _CHINT_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  CHint
//
//  A hint posted to the hint system (8 bytes).
///////////////////////////////////////////////////////////////////////////////

class CHint
{
public:
    CHint();
    ~CHint();

    void Post(float fDelay);

    int m_nStrRef;                          // +0
    float m_fDelay;                         // +4
};

#endif

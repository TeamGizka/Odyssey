#ifndef _CHINT_H_
#define _CHINT_H_

#include "exobase.h"

//
//
//
//
//

class CHint
{
public:
    CHint();
    ~CHint();

    void Post(float fDelay);

    STRREF m_nStrRef;                       // +0
    float m_fDelay;                         // +4
};

#endif

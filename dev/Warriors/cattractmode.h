#ifndef _CATTRACTMODE_H_
#define _CATTRACTMODE_H_

#include "exobase.h"

//
//
//
//
//

class CAttractMode
{
public:
    CAttractMode();
    ~CAttractMode();

    CExoString GetLoadMovie();
    BOOL BeginAttractMode();

    CExoString m_sLoadMovie;                // +0
};

#endif

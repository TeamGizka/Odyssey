#ifndef _CATTRACTMODE_H_
#define _CATTRACTMODE_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  CAttractMode
//
//  The movie the game plays when nobody touches the main menu (12 bytes).
///////////////////////////////////////////////////////////////////////////////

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

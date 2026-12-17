#ifndef _CCAMERACOMBAT_H_
#define _CCAMERACOMBAT_H_

#include "exobase.h"
#include "cobjectid.h"

///////////////////////////////////////////////////////////////////////////////
//  CCameraCombat
//
//  The camera of the combat mode: the declaration the script commands need.
///////////////////////////////////////////////////////////////////////////////

class CCameraCombat
{
public:
    void SetTargets(const CObjectId& oidTarget1, const CObjectId& oidTarget2, int bInstant);
    void SetCombatCameraBehavior(int nBehavior, int bInstant);
};

#endif

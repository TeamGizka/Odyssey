#ifndef _WORLDTIMER_H_
#define _WORLDTIMER_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  CWorldTimer
//
//  The game clock: the declaration the game objects need.
///////////////////////////////////////////////////////////////////////////////

class CWorldTimer
{
public:
    unsigned __int64 GetSnapshotTime();
    unsigned __int64 GetSnapshotTimeDifference();
};

#endif

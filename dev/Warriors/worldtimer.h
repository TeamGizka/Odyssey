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
    static const unsigned long MILLISECONDS_PER_SECOND;

    void GetWorldTime(unsigned long* pCalendarDay, unsigned long* pTimeOfDay);
    int AddWorldTimes(unsigned long nCalendarDay1, unsigned long nTimeOfDay1, unsigned long nCalendarDay2, unsigned long nTimeOfDay2, unsigned long* pCalendarDay, unsigned long* pTimeOfDay);
    unsigned __int64 GetSnapshotTime();
    int CompareWorldTimes(unsigned long nCalendarDay1, unsigned long nTimeOfDay1, unsigned long nCalendarDay2, unsigned long nTimeOfDay2);
    unsigned long GetCalendarDayFromSeconds(float fSeconds);
    unsigned long GetTimeOfDayFromSeconds(float fSeconds);
    unsigned __int64 GetSnapshotTimeDifference();
};

#endif

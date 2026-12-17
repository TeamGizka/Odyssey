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
    static const unsigned long MAX_DAY;
    static const unsigned long MAX_MONTH;
    static const unsigned long MAX_YEAR;

    void GetWorldTime(unsigned long* pCalendarDay, unsigned long* pTimeOfDay);
    int AddWorldTimes(unsigned long nCalendarDay1, unsigned long nTimeOfDay1, unsigned long nCalendarDay2, unsigned long nTimeOfDay2, unsigned long* pCalendarDay, unsigned long* pTimeOfDay);
    unsigned __int64 GetSnapshotTime();
    int CompareWorldTimes(unsigned long nCalendarDay1, unsigned long nTimeOfDay1, unsigned long nCalendarDay2, unsigned long nTimeOfDay2);
    int SubtractWorldTimes(unsigned long nCalendarDay1, unsigned long nTimeOfDay1, unsigned long nCalendarDay2, unsigned long nTimeOfDay2, unsigned long* pCalendarDay, unsigned long* pTimeOfDay);
    unsigned long ConvertToCalendarDay(unsigned long nYear, unsigned long nMonth, unsigned long nDay);
    void SetWorldTime(unsigned long nCalendarDay, unsigned long nTimeOfDay, int bNotifyClients);
    void AdvanceToTime(int nHour, int nMinute, int nSecond, int nMillisecond);
    unsigned long GetCalendarDayFromSeconds(float fSeconds);
    unsigned long GetTimeOfDayFromSeconds(float fSeconds);
    unsigned __int64 GetSnapshotTimeDifference();
    unsigned long GetWorldTimeHour();
    unsigned long GetWorldTimeMinute();
    unsigned long GetWorldTimeSecond();
    unsigned long GetWorldTimeMillisecond();
    BOOL IsDay();
    BOOL IsNight();
    BOOL IsDawn();
    BOOL IsDusk();

    unsigned char m_pReserved0[52];         // +0, not named yet
    unsigned char m_nMinutesPerHour;        // +52
};

extern unsigned long g_nSecondsPerMinute;

#endif

#ifndef _WORLDTIMER_H_
#define _WORLDTIMER_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  CWorldTimer
//
//  The game clock (64 bytes): a calendar day and a time of day kept as an
//  offset from the snapshot time.
///////////////////////////////////////////////////////////////////////////////

class CWorldTimer
{
public:
    CWorldTimer();
    ~CWorldTimer();

    static const unsigned long MIN_YEAR;
    static const unsigned long DEFAULT_YEAR;
    static const unsigned long MAX_YEAR;
    static const unsigned long MIN_MONTH;
    static const unsigned long DEFAULT_MONTH;
    static const unsigned long MAX_MONTH;
    static const unsigned long MIN_DAY;
    static const unsigned long DEFAULT_DAY;
    static const unsigned long MAX_DAY;
    static const unsigned long MIN_HOUR;
    static const unsigned long DEFAULT_HOUR;
    static const unsigned long MAX_HOUR;
    static const unsigned long MIN_MINUTE;
    static const unsigned long DEFAULT_MINUTE;
    static const unsigned long MAX_MINUTE;
    static const unsigned long MIN_SECOND;
    static const unsigned long DEFAULT_SECOND;
    static const unsigned long MAX_SECOND;
    static const unsigned long MIN_MILLISECOND;
    static const unsigned long DEFAULT_MILLISECOND;
    static const unsigned long MAX_MILLISECOND;
    static const unsigned long DAWNSTART;
    static const unsigned long DAWNEND;
    static const unsigned long DUSKSTART;
    static const unsigned long DUSKEND;
    static const unsigned long MONTHS_IN_YEAR;
    static const unsigned long DAYS_IN_MONTH;
    static const unsigned long DAYS_IN_YEAR;
    static const unsigned long HOURS_IN_DAY;
    static const unsigned long SECONDS_IN_MINUTE;
    static const unsigned long SECONDS_IN_HOUR;
    static const unsigned long MILLISECONDS_IN_SECOND;
    static const unsigned long MILLISECONDS_IN_MINUTE;
    static const unsigned long MICROSECONDS_IN_MILLISECOND;
    static const unsigned long WORLD_TIME_INVALID;

    void SetSnapshotTime(float fScale);
    unsigned __int64 GetSnapshotTime();
    unsigned __int64 GetSnapshotTimeDifference();
    unsigned long ConvertToCalendarDay(unsigned long nYear, unsigned long nMonth, unsigned long nDay);
    unsigned long ConvertToTimeOfDay(unsigned long nHour, unsigned long nMinute, unsigned long nSecond,
                                     unsigned long nMillisecond);
    void SetWorldTime(unsigned long nCalendarDay, unsigned long nTimeOfDay, BOOL bUpdateSnapshot);
    void GetWorldTimeFromSnapshotTime(unsigned __int64 nSnapshotTime, unsigned long* pCalendarDay,
                                      unsigned long* pTimeOfDay);
    unsigned long AddWorldTimes(unsigned long nCalendarDay1, unsigned long nTimeOfDay1, unsigned long nCalendarDay2, unsigned long nTimeOfDay2, unsigned long* pCalendarDay, unsigned long* pTimeOfDay);
    int CompareWorldTimes(unsigned long nCalendarDay1, unsigned long nTimeOfDay1, unsigned long nCalendarDay2, unsigned long nTimeOfDay2);
    void UnpauseWorldTimer();
    unsigned long GetCalendarDayFromSeconds(float fSeconds);
    unsigned long GetTimeOfDayFromSeconds(float fSeconds);
    void GetWorldTime(unsigned long* pCalendarDay, unsigned long* pTimeOfDay);
    unsigned long SubtractWorldTimes(unsigned long nCalendarDay1, unsigned long nTimeOfDay1, unsigned long nCalendarDay2, unsigned long nTimeOfDay2, unsigned long* pCalendarDay, unsigned long* pTimeOfDay);
    void PauseWorldTimer();
    unsigned long GetWorldTimeHour();
    unsigned long GetWorldTimeMinute();
    unsigned long GetWorldTimeSecond();
    unsigned long GetWorldTimeMillisecond();
    void AdvanceToTime(int nHour, int nMinute, int nSecond, int nMillisecond);
    BOOL IsDay();
    BOOL IsDawn();
    BOOL IsDusk();
    BOOL IsNight();
    void ConvertFromCalendarDay(unsigned long nCalendarDay, unsigned long* pnYear, unsigned long* pnMonth, unsigned long* pnDay);
    void ConvertFromTimeOfDay(unsigned long nTimeOfDay, unsigned long* pnHour, unsigned long* pnMinute, unsigned long* pnSecond, unsigned long* pnMillisecond);
    unsigned long GetTimeDifferenceFromWorldTime(unsigned long nDay, unsigned long nTime);
    unsigned long GetWorldTimeCalendarDay();
    CExoString GetWorldTimeCalendarDayString();
    unsigned long GetWorldTimeDay();
    unsigned long GetWorldTimeMonth();
    unsigned long GetWorldTimeTimeOfDay();
    CExoString GetWorldTimeTimeOfDayString();
    unsigned long GetWorldTimeYear();
    void ResetTimer(CWorldTimer* pTimer);
    void SetFixedSnapshotRate(BOOL bFixed, int nRate);
    void SetMinutesPerHour(unsigned char nMinutesPerHour);
    void SetWorldTime(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, BOOL);
    CExoString TranslateWorldTimeToString(unsigned long, unsigned long);

    BOOL m_bFixedSnapshotRate;                   // +0
    int m_nFixedSnapshotRate;                   // +4
    unsigned __int64 m_nSnapshotTime;           // +8
    unsigned __int64 m_nLastTimer;              // +16
    unsigned __int64 m_nPreviousSnapshotTime;   // +24
    BOOL m_bPaused;                              // +32
    unsigned long m_nPausedCalendarDay;         // +36
    unsigned long m_nPausedTimeOfDay;           // +40
    unsigned long m_nCalendarDayAdjustment;         // +44
    unsigned long m_nTimeOfDayAdjustment;           // +48
    unsigned char m_nMinutesPerHour;            // +52
    unsigned long m_nMillisecondsPerDay;        // +56
    unsigned long m_nSecondsPerDay;             // +60
};

#endif

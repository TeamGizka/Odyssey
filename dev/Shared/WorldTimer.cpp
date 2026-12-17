#include <windows.h>
#include "WorldTimer.h"
#include "Utilities.h"
#include "MutableGFF.h"

enum
{
    GFF_STRUCT_TYPE_WORLD_TIMER = 0x54444C57,
    GFF_FIELD_CALENDAR_DAY = 16701,
    GFF_FIELD_TIME_OF_DAY = 16702
};

#define DEFAULT_YEAR 1340
#define DEFAULT_MONTH 6
#define DEFAULT_DAY 1
#define DEFAULT_HOUR 23
#define DEFAULT_MINUTE 59
#define DEFAULT_SECOND 56
#define DEFAULT_MILLISECOND 0
#define MIN_MONTH 1
#define MAX_MONTH 12
#define MIN_DAY 1
#define MAX_DAY 28
#define MAX_YEAR 32000
#define MAX_HOUR 23
#define MAX_MINUTE 59
#define MAX_SECOND 59
#define DAYS_IN_MONTH 28
#define DAYS_IN_YEAR 336
#define MILLISECONDS_IN_SECOND 1000
#define MILLISECONDS_IN_MINUTE 60000
#define MICROSECONDS_IN_MILLISECOND 1000
#define MICROSECONDS_IN_SECOND 1000000
#define MAX_ELAPSED_TIME 0.1f

namespace EC
{

// PC 0x00A358F0
double WorldTimer::UpdateWorldTimer()
{
    if (m_bPaused == true)
    {
        return 0.0;
    }
    __int64 nTime = Utilities::GetTimeStamp();
    if (nTime >= m_nLastTime)
    {
        m_fElapsedTime = (float)((double)(nTime - m_nLastTime) / 1000000.0);
    }
    float fElapsedTime = min(m_fElapsedTime, MAX_ELAPSED_TIME);
    m_nLastTime = nTime;
    m_fElapsedTime = m_fSnapshotScale * fElapsedTime;
    m_dTotalTime += m_fElapsedTime;
    return m_dTotalTime;
}

// PC 0x00A35980
float WorldTimer::GetTimeSinceUpdate()
{
    if (m_bPaused)
    {
        return 0.0f;
    }
    return (float)((double)(Utilities::GetTimeStamp() - m_nLastTime) / 1000000.0 * m_fSnapshotScale);
}

// PC 0x00A359E0
void WorldTimer::SetPaused(bool a_bPaused)
{
    if (a_bPaused == true)
    {
        m_bPaused = true;
        m_fElapsedTime = 0.0f;
    }
    else if (m_bPaused == true)
    {
        m_bPaused = false;
        m_nLastTime = Utilities::GetTimeStamp();
    }
}

// PC 0x00A35A10
void WorldTimer::SetSnapshotTime()
{
    UpdateWorldTimer();
    __int64 nSnapshotTime = m_nSnapshotTime;
    m_nPreviousSnapshotTime = nSnapshotTime;
    if (m_bFixedSnapshotRate == false)
    {
        m_nSnapshotTime = (__int64)(GetTotalTime() * 1000.0 * 1000.0);
    }
    else
    {
        m_nSnapshotTime = nSnapshotTime + MICROSECONDS_IN_SECOND / m_nFixedSnapshotRate;
    }
}

// PC 0x00A35A70
__int64 WorldTimer::GetSnapshotTime()
{
    return m_nSnapshotTime;
}

// PC 0x00A35A80
void WorldTimer::SetWorldTime(int a_nCalendarDay, int a_nTimeOfDay, bool a_bUpdateSnapshot)
{
    if (a_bUpdateSnapshot == true)
    {
        SetSnapshotTime();
    }
    __int64 nMilliseconds = GetSnapshotTime() / MICROSECONDS_IN_MILLISECOND;
    m_nCalendarDayOffset = a_nCalendarDay - (int)(nMilliseconds / m_nMillisecondsPerDay);
    m_nTimeOfDayOffset = a_nTimeOfDay - (int)(nMilliseconds % m_nMillisecondsPerDay);
    if (m_bPaused)
    {
        m_nPausedCalendarDay = a_nCalendarDay;
        m_nPausedTimeOfDay = a_nTimeOfDay;
    }
}

// PC 0x00A35AF0
void WorldTimer::GetWorldTime(int* a_pnCalendarDay, unsigned int* a_pnTimeOfDay)
{
    __int64 nSnapshotTime = GetSnapshotTime();
    if (m_bPaused == true)
    {
        *a_pnCalendarDay = m_nPausedCalendarDay;
        *a_pnTimeOfDay = m_nPausedTimeOfDay;
        return;
    }
    __int64 nMilliseconds = nSnapshotTime / MICROSECONDS_IN_MILLISECOND;
    int nCalendarDay = (int)(nMilliseconds / m_nMillisecondsPerDay) + m_nCalendarDayOffset;
    unsigned int nTimeOfDay = (unsigned int)(nMilliseconds % m_nMillisecondsPerDay) + m_nTimeOfDayOffset;
    while (nTimeOfDay > 0xFFFFFFFF - m_nMillisecondsPerDay)
    {
        --nCalendarDay;
        nTimeOfDay += m_nMillisecondsPerDay;
    }
    while (nTimeOfDay >= (unsigned int)m_nMillisecondsPerDay)
    {
        ++nCalendarDay;
        nTimeOfDay -= m_nMillisecondsPerDay;
    }
    *a_pnCalendarDay = nCalendarDay;
    *a_pnTimeOfDay = nTimeOfDay;
}

// PC 0x00A35B90
int WorldTimer::AddWorldTimes(int a_nDay1, int a_nTime1, int a_nDay2, int a_nTime2, int* a_pnDay, int* a_pnTime)
{
    if (a_nTime1 >= m_nMillisecondsPerDay || a_nTime2 >= m_nMillisecondsPerDay)
    {
        return -2;
    }
    int nDay = a_nDay1 + a_nDay2;
    int nTime = a_nTime1 + a_nTime2;
    if ((unsigned int)nTime >= (unsigned int)m_nMillisecondsPerDay)
    {
        ++nDay;
        nTime -= m_nMillisecondsPerDay;
    }
    *a_pnDay = nDay;
    *a_pnTime = nTime;
    return 0;
}

// PC 0x00A35BE0
int WorldTimer::CompareWorldTimes(int a_nDay1, int a_nTime1, int a_nDay2, int a_nTime2)
{
    if (a_nTime1 < 0 || a_nTime1 >= m_nMillisecondsPerDay || a_nTime2 < 0 || a_nTime2 >= m_nMillisecondsPerDay)
    {
        return -2;
    }
    if (a_nDay1 == a_nDay2)
    {
        if (a_nTime1 > a_nTime2)
        {
            return 1;
        }
        if (a_nTime1 < a_nTime2)
        {
            return -1;
        }
        return 0;
    }
    if (a_nDay1 > a_nDay2)
    {
        return 1;
    }
    return -1;
}

// PC 0x00A35C40
unsigned int WorldTimer::ConvertToCalendarDay(unsigned int a_nYear, unsigned int a_nMonth, unsigned int a_nDay) const
{
    unsigned int nCalendarDay;
    if (a_nYear <= MAX_YEAR)
    {
        nCalendarDay = DAYS_IN_YEAR * a_nYear;
    }
    else
    {
        nCalendarDay = DAYS_IN_YEAR * DEFAULT_YEAR;
    }
    if (a_nMonth >= MIN_MONTH && a_nMonth <= MAX_MONTH)
    {
        nCalendarDay += DAYS_IN_MONTH * (a_nMonth - 1);
    }
    else
    {
        nCalendarDay += DAYS_IN_MONTH * (DEFAULT_MONTH - 1);
    }
    if (a_nDay >= MIN_DAY && a_nDay <= MAX_DAY)
    {
        nCalendarDay += a_nDay - 1;
    }
    return nCalendarDay;
}

// PC 0x00A35C90
unsigned int WorldTimer::ConvertToTimeOfDay(unsigned int a_nHour, unsigned int a_nMinute, unsigned int a_nSecond, unsigned int a_nMillisecond)
{
    unsigned int nTimeOfDay;
    if (a_nHour <= MAX_HOUR)
    {
        nTimeOfDay = MILLISECONDS_IN_MINUTE * a_nHour * m_nMinutesPerHour;
    }
    else
    {
        nTimeOfDay = MILLISECONDS_IN_MINUTE * DEFAULT_HOUR * m_nMinutesPerHour;
    }
    if (a_nMinute <= MAX_MINUTE)
    {
        nTimeOfDay += MILLISECONDS_IN_MINUTE * a_nMinute;
    }
    else
    {
        nTimeOfDay += MILLISECONDS_IN_MINUTE * DEFAULT_MINUTE;
    }
    if (a_nSecond <= MAX_SECOND)
    {
        nTimeOfDay += MILLISECONDS_IN_SECOND * a_nSecond;
    }
    else
    {
        nTimeOfDay += MILLISECONDS_IN_SECOND * DEFAULT_SECOND;
    }
    return nTimeOfDay + a_nMillisecond;
}

// PC 0x00A35CF0
int WorldTimer::GetTimeOfDayFromSeconds(float a_fSeconds)
{
    if (a_fSeconds < 0.0f)
    {
        return 0;
    }
    float fSecondsPerDay = (float)m_nSecondsPerDay;
    if (a_fSeconds < fSecondsPerDay)
    {
        return (int)(a_fSeconds * 1000.0f);
    }
    float fTime = a_fSeconds;
    while (fTime >= fSecondsPerDay)
    {
        fTime -= fSecondsPerDay;
    }
    return (int)(fTime * 1000.0f);
}

// PC 0x00A35D80
int WorldTimer::GetCalendarDayFromSeconds(float a_fSeconds)
{
    float fSecondsPerDay = (float)m_nSecondsPerDay;
    if (a_fSeconds < fSecondsPerDay)
    {
        return 0;
    }
    int nCalendarDay = 0;
    float fTime = a_fSeconds;
    while (fTime >= fSecondsPerDay)
    {
        fTime -= fSecondsPerDay;
        ++nCalendarDay;
    }
    return nCalendarDay;
}

// PC 0x00A35DE0
void WorldTimer::PauseWorldTimer()
{
    if (m_bPaused == false)
    {
        int nCalendarDay;
        unsigned int nTimeOfDay;
        GetWorldTime(&nCalendarDay, &nTimeOfDay);
        m_nPausedCalendarDay = nCalendarDay;
        m_nPausedTimeOfDay = nTimeOfDay;
        SetPaused(true);
    }
}

// PC 0x00A35E20
void WorldTimer::UnpauseWorldTimer()
{
    if (m_bPaused == true)
    {
        SetWorldTime(m_nPausedCalendarDay, m_nPausedTimeOfDay, false);
        SetPaused(false);
    }
}

// PC 0x00A35E50
void WorldTimer::SetMinutesPerHour(unsigned char a_nMinutesPerHour)
{
    m_nMinutesPerHour = a_nMinutesPerHour;
    if (a_nMinutesPerHour == 0)
    {
        m_nMinutesPerHour = 1;
    }
    m_nSecondsPerDay = 1440 * m_nMinutesPerHour;
    m_nMillisecondsPerDay = 1440000 * m_nMinutesPerHour;
}

// PC 0x00A35E80
void WorldTimer::SetWorldTime(unsigned int a_nYear, unsigned int a_nMonth, unsigned int a_nDay, unsigned int a_nHour,
                              unsigned int a_nMinute, unsigned int a_nSecond, unsigned int a_nMillisecond, bool a_bUpdateSnapshot)
{
    unsigned int nCalendarDay = ConvertToCalendarDay(a_nYear, a_nMonth, a_nDay);
    unsigned int nTimeOfDay = ConvertToTimeOfDay(a_nHour, a_nMinute, a_nSecond, a_nMillisecond);
    SetWorldTime(nCalendarDay, nTimeOfDay, a_bUpdateSnapshot);
}

// PC 0x00A35ED0
int WorldTimer::SubtractWorldTimes(int a_nDay1, int a_nTime1, int a_nDay2, int a_nTime2, int* a_pnDay, unsigned int* a_pnTime)
{
    if (CompareWorldTimes(a_nDay1, a_nTime1, a_nDay2, a_nTime2) == -1)
    {
        return -2;
    }
    int nDay = a_nDay1 - a_nDay2;
    unsigned int nTime = a_nTime1 - a_nTime2;
    if (nTime >= (unsigned int)m_nMillisecondsPerDay)
    {
        --nDay;
        nTime += m_nMillisecondsPerDay;
    }
    *a_pnDay = nDay;
    *a_pnTime = nTime;
    return 0;
}

// PC 0x00A35F30
WorldTimer::WorldTimer()
{
    m_bFixedSnapshotRate = false;
    SetMinutesPerHour(5);
    m_nSnapshotTime = m_nLastTime;
    m_nPreviousSnapshotTime = m_nSnapshotTime;
    SetWorldTime(DEFAULT_YEAR, DEFAULT_MONTH, DEFAULT_DAY, DEFAULT_HOUR, DEFAULT_MINUTE, DEFAULT_SECOND, DEFAULT_MILLISECOND, false);
    m_fSnapshotScale = 1.0f;
    m_bPaused = false;
}

// PC 0x00A35FD0
void WorldTimer::SaveDataToGFF(MutableGFFStructInstance& a_Struct)
{
    int nCalendarDay;
    unsigned int nTimeOfDay;
    GetWorldTime(&nCalendarDay, &nTimeOfDay);
    a_Struct.WriteInt(GFF_FIELD_CALENDAR_DAY, nCalendarDay);
    a_Struct.WriteInt(GFF_FIELD_TIME_OF_DAY, (int&)nTimeOfDay);
}

// PC 0x00A36010
int WorldTimer::LoadDataFromGFF(MutableGFFStructInstance& a_Struct)
{
    int nCalendarDay = a_Struct.ReadInt(GFF_FIELD_CALENDAR_DAY, 0);
    int nTimeOfDay = a_Struct.ReadInt(GFF_FIELD_TIME_OF_DAY, 0);
    SetWorldTime(nCalendarDay, nTimeOfDay, false);
    SetSnapshotTime();
    SetSnapshotTime();
    return TRUE;
}

// PC 0x00A36080
unsigned int WorldTimer::AddStructDefinition(MutableGFF* a_pGFF)
{
    GFFStructDefinitionEntry definition;
    definition.m_nStructType = GFF_STRUCT_TYPE_WORLD_TIMER;
    definition.AddField(GFF_FIELD_CALENDAR_DAY, GFF_TYPE_INT32);
    definition.AddField(GFF_FIELD_TIME_OF_DAY, GFF_TYPE_INT32);
    return a_pGFF->ChangeStruct(definition);
}

}
